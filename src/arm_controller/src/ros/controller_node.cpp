#include "arm_controller/arm_controller.hpp"

#include "rcl_interfaces/msg/parameter_descriptor.hpp"

#include <cmath>
#include <stdexcept>

using namespace arm_controller;
using namespace std::chrono_literals;

namespace
{
constexpr char kFeedbackTopic[] = "motor_node/arm/axis_feedback";
constexpr char kCommandTopic[] = "motor_node/arm/command";
constexpr char kDisableService[] = "motor_node/disable";

bool isMotion(Mode mode)
{
    return mode == Mode::MovingJoint || mode == Mode::MovingCartesian || mode == Mode::FrictionCalibration;
}
}

ArmController::ArmController()
    : Node("arm_controller_node"), fsm_(readSettings())
{
    feedback_group_=create_callback_group(rclcpp::CallbackGroupType::MutuallyExclusive,false);
    rclcpp::SubscriptionOptions feedback_options;
    feedback_options.callback_group=feedback_group_;
    state_subscriber_ = create_subscription<motor_pcan::msg::AxisFeedback>(
        kFeedbackTopic, rclcpp::SensorDataQoS().keep_last(3),
        [this](const motor_pcan::msg::AxisFeedback& message) { onAxisFeedback(message); }, feedback_options);
    state_publisher_=create_publisher<motor_pcan::msg::ArmState>("motor_node/arm/state",rclcpp::SensorDataQoS());
    command_publisher_ = create_publisher<motor_pcan::msg::ArmCommand>(kCommandTopic, 1);
    reference_publisher_ = create_publisher<arm_controller::msg::JointReference>(
        "~/joint_reference", rclcpp::SensorDataQoS());
    motion_event_publisher_ = create_publisher<arm_controller::msg::MotionEvent>("~/motion_event", 32);
    wrist_breakdown_publisher_ = create_publisher<arm_controller::msg::WristTorqueBreakdown>(
        "~/wrist_torque_breakdown", rclcpp::SensorDataQoS());

    // 将 Trigger 服务映射为状态机事件，统一处理应答。
    const auto bind_service = [this](const char* name, Event event) {
        return create_service<Trigger>(name,
            [this, event](const Trigger::Request::SharedPtr, Trigger::Response::SharedPtr response) {
                onRequest(event, *response);
            });
    };
    move_joint_service_ = bind_service("~/move_joint", Event::MoveJoint);
    calibration_service_ = bind_service("~/calibrate_friction", Event::CalibrateFriction);
    move_cartesian_service_ = bind_service("~/move_cartesian", Event::MoveCartesian);
    idle_service_ = bind_service("~/idle", Event::Idle);
    reset_fault_service_ = bind_service("~/reset_fault", Event::ResetFault);
    disable_client_ = create_client<Trigger>(kDisableService);

    control_period_ns_=std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(get_parameter("control_dt").as_double())).count();
    axis_feedback_timeout_=get_parameter("feedback_timeout").as_double();
    control_timer_=create_wall_timer(std::chrono::nanoseconds(control_period_ns_),[this]{onControlTick();});
    // Watchdog cadence is independent of the 5ms trajectory/PID control period.
    feedback_watchdog_timer_ = create_wall_timer(std::chrono::milliseconds(100), [this] { onFeedbackWatchdog(); });
    // 运行时更新位置外环和MIT阻尼增益：ros2 param set 触发，校验后写入状态机。
    param_callback_ = add_on_set_parameters_callback(
        [this](const std::vector<rclcpp::Parameter>& params) { return onParameterChange(params); });
    RCLCPP_INFO(get_logger(), "Controller=%s; FSM started in %s",
        get_parameter("controller_type").as_string().c_str(),modeName(fsm_.mode()));
    feedback_executor_=std::make_unique<rclcpp::executors::SingleThreadedExecutor>();
    feedback_executor_->add_callback_group(feedback_group_,get_node_base_interface());
    feedback_thread_=std::thread([this]{feedback_executor_->spin();});
}

ArmController::~ArmController()
{
    feedback_executor_->cancel();
    if (feedback_thread_.joinable()) feedback_thread_.join();
}

Settings ArmController::readSettings()
{
    rcl_interfaces::msg::ParameterDescriptor descriptor;
    // 控制周期用于轨迹采样和反馈时间戳对齐。
    descriptor.read_only = true;
    const auto read = [this, &descriptor](const char* name, double default_value, bool read_only = true) {
        auto desc = descriptor;
        desc.read_only = read_only;
        const double value = declare_parameter<double>(name, default_value, desc);
        return value;
    };
    // 目标参数允许在运行时通过 ros2 param load 更新。
    declare_parameter<double>("joint_target.big_deg", 120.0);
    declare_parameter<double>("joint_target.small_deg", -120.0);
    declare_parameter<double>("joint_target.wrist_deg", 0.0);
    declare_parameter<double>("joint_target.duration", 1.0);
    declare_parameter<int>("friction_calibration.axis", 2);
    declare_parameter<double>("friction_calibration.end_deg", 30.0);
    declare_parameter<double>("friction_calibration.speed_deg_s", 3.0);
    declare_parameter<double>("friction_calibration.ramp_sec", 1.0);
    declare_parameter<double>("cartesian_target.x", 0.30);
    declare_parameter<double>("cartesian_target.z", -0.186);
    declare_parameter<double>("cartesian_target.yaw_deg", -90.0);
    declare_parameter<double>("cartesian_target.approach_height", 0.20);
    declare_parameter<double>("cartesian_target.approach_duration", 0.8);
    declare_parameter<double>("cartesian_target.target_duration", 0.5);

    Settings settings;
    const auto controller=declare_parameter<std::string>("controller_type","velocity",descriptor);
    if (controller!="velocity" && controller!="dynamics")
        throw std::invalid_argument("controller_type must be velocity or dynamics");
    settings.use_dynamics=controller=="dynamics";
    settings.targets = readMotionTargets();
    settings.dynamics_velocity_filter_alpha=read("dynamics.velocity_filter_alpha",0.2);
    settings.mapping_coupling=read("dynamics.mapping.big_to_small_ratio",0.7948);
    settings.dt = read("control_dt", 0.005);
    settings.feedback_timeout = read("feedback_timeout", 0.10);
    settings.takeover_sec = read("takeover_sec", 0.5);
    const std::array<const char*,3> names{"big", "small", "wrist"};
    for (std::size_t i=0; i<3; ++i)
    {
        const auto prefix = std::string("velocity_controller.") + names[i];
        settings.kp(i) = read((prefix+".position_gain").c_str(), 2.0, false);
        settings.ki(i) = read((prefix+".integral_gain").c_str(), 0.0);
        settings.integral_limit_deg_s(i) = read((prefix+".integral_limit_deg_s").c_str(), 5.0);
        settings.integral_separation_deg(i) = read((prefix+".integral_separation_deg").c_str(), 10.0);
        settings.position_kd(i) = read((prefix+".derivative_gain").c_str(), 0.0);
        settings.derivative_filter_alpha(i) = read((prefix+".derivative_filter_alpha").c_str(), 0.2);
        settings.kd(i) = read((prefix+".motor_kd").c_str(), i==2 ? 0.2 : 1.0, false);
        settings.max_velocity_deg_s(i) = read((prefix+".max_velocity_deg_s").c_str(), i==2 ? 90.0 : 60.0);
        settings.max_acceleration_deg_s2(i) = read((prefix+".max_acceleration_deg_s2").c_str(), i==2 ? 180.0 : 120.0);
        settings.max_tracking_error_deg(i) = read((prefix+".max_tracking_error_deg").c_str(), i==2 ? 45.0 : 30.0);
        const auto limit = std::string("joint_limits.")+names[i];
        settings.joint_limits.minimum_deg(i)=read((limit+".min_deg").c_str(), i==0 ? 0.0 : i==1 ? -145.0 : -125.0);
        settings.joint_limits.maximum_deg(i)=read((limit+".max_deg").c_str(), i==0 ? 135.0 : i==1 ? 145.0 : 125.0);
        const auto gp = std::string("gravity.")+names[i];
        settings.gravity.mass_kg(i)=read((gp+".mass_kg").c_str(), settings.gravity.mass_kg(i));
        settings.gravity.com_along_m(i)=read((gp+".com_along_m").c_str(), settings.gravity.com_along_m(i));
        settings.gravity.com_offset_m(i)=read((gp+".com_offset_m").c_str(), settings.gravity.com_offset_m(i));
        const auto dp=std::string("dynamics.")+names[i];
        settings.dynamics.gravity.mass_kg(i)=read((dp+".mass_kg").c_str(),settings.dynamics.gravity.mass_kg(i));
        settings.dynamics.gravity.com_along_m(i)=read((dp+".com_along_m").c_str(),settings.dynamics.gravity.com_along_m(i));
        settings.dynamics.gravity.com_offset_m(i)=read((dp+".com_offset_m").c_str(),settings.dynamics.gravity.com_offset_m(i));
        settings.dynamics.inertia_com_kg_m2(i)=read((dp+".inertia_com_kg_m2").c_str(),settings.dynamics.inertia_com_kg_m2(i));
        settings.dynamics_kp(i)=read((dp+".kp").c_str(),settings.dynamics_kp(i));
        settings.dynamics_kd(i)=read((dp+".kd").c_str(),settings.dynamics_kd(i));
        settings.mapping_slopes(i)=read((std::string("dynamics.mapping.")+names[i]+"_slope").c_str(),settings.mapping_slopes(i));
    }
    settings.gravity.acceleration=read("gravity.acceleration",9.81);
    settings.dynamics.gravity.acceleration=settings.gravity.acceleration;
    if ((settings.dynamics.gravity.mass_kg.array()<=0).any() ||
        (settings.dynamics.inertia_com_kg_m2.array()<=0).any() ||
        (settings.dynamics_kp.array()<0).any() || (settings.dynamics_kd.array()<0).any() ||
        (settings.mapping_slopes.array()==0).any() ||
        settings.dynamics_velocity_filter_alpha<=0 || settings.dynamics_velocity_filter_alpha>1)
        throw std::invalid_argument("invalid dynamics model, gains or motor mapping");
    if (settings.dt < 1e-6 || settings.feedback_timeout <= 0 || settings.takeover_sec <= 0 ||
        (settings.kp.array()<0).any() || (settings.kd.array()<=0).any() ||
        (settings.ki.array()<0).any() || (settings.integral_limit_deg_s.array()<=0).any() ||
        (settings.integral_separation_deg.array()<=0).any() ||
        (settings.position_kd.array()<0).any() ||
        (settings.derivative_filter_alpha.array()<0).any() ||
        (settings.derivative_filter_alpha.array()>1).any() ||
        settings.kd(0)>5 || settings.kd(1)>100 || settings.kd(2)>5 ||
        (settings.max_velocity_deg_s.array()<=0).any() ||
        (settings.max_acceleration_deg_s2.array()<=0).any() ||
        (settings.max_tracking_error_deg.array()<=0).any() ||
        (settings.gravity.mass_kg.array()<0).any() || settings.gravity.acceleration<0 ||
        (settings.joint_limits.minimum_deg.array()>=settings.joint_limits.maximum_deg.array()).any())
        throw std::invalid_argument("invalid velocity controller, gravity, or joint limit configuration");
    return settings;
}

rcl_interfaces::msg::SetParametersResult ArmController::onParameterChange(
    const std::vector<rclcpp::Parameter>& params)
{
    rcl_interfaces::msg::SetParametersResult result;
    result.successful = true;
    Joints kp=fsm_.kp(), kd=fsm_.kd();
    const std::array<const char*,3> names{"big","small","wrist"};
    for (const auto& param:params)
        for (std::size_t i=0;i<3;++i)
        {
            const auto prefix=std::string("velocity_controller.")+names[i];
            const bool is_kp=param.get_name()==prefix+".position_gain";
            const bool is_kd=param.get_name()==prefix+".motor_kd";
            if (!is_kp && !is_kd) continue;
            if (param.get_type()!=rclcpp::ParameterType::PARAMETER_DOUBLE ||
                param.as_double()<0 ||
                (is_kd && (param.as_double()<=0 || param.as_double()>(i==1?100.0:5.0))))
            {
                result.successful=false;
                result.reason="position_gain >= 0; motor_kd must be positive and within protocol range";
                return result;
            }
            (is_kp ? kp : kd)(i)=param.as_double();
        }
    fsm_.setTuning(kp,kd);
    return result;
}

MotionTargets ArmController::readMotionTargets() const
{
    const auto value = [this](const char* name) { return get_parameter(name).as_double(); };
    return {{value("joint_target.big_deg"), value("joint_target.small_deg"),
             value("joint_target.wrist_deg")},
            value("joint_target.duration"),
            {value("cartesian_target.x"), value("cartesian_target.z"),
             value("cartesian_target.yaw_deg"), value("cartesian_target.approach_height"),
             value("cartesian_target.approach_duration"), value("cartesian_target.target_duration")},
            static_cast<int>(get_parameter("friction_calibration.axis").as_int()),
            value("friction_calibration.end_deg"), value("friction_calibration.speed_deg_s"),
            value("friction_calibration.ramp_sec")};
}

void ArmController::onAxisFeedback(const motor_pcan::msg::AxisFeedback& message)
{
    if (message.axis>=3) return;
    std::lock_guard<std::mutex> lock(feedback_mutex_);
    if (cached_sequence_ && message.enable_sequence<*cached_sequence_) return;
    if (!cached_sequence_ || message.enable_sequence!=*cached_sequence_) {
        axis_feedback_={};
        cached_sequence_=message.enable_sequence;
        feedback_epoch_ns_=rclcpp::Time(message.stamp).nanoseconds();
    }
    const auto &old=axis_feedback_[message.axis];
    if (old && rclcpp::Time(message.stamp)<rclcpp::Time(old->stamp)) return;
    axis_feedback_[message.axis]=message;
}

void ArmController::onControlTick()
{
    motor_pcan::msg::ArmState state;
    state.stamp=this->now();
    {
        std::lock_guard<std::mutex> lock(feedback_mutex_);
        // Only initial acquisition needs all axes. Later ticks reuse each axis's latest sample.
        for (const auto &feedback:axis_feedback_) {
            if (!feedback) return;
            const double age=(rclcpp::Time(state.stamp)-rclcpp::Time(feedback->stamp)).seconds();
            if (age<0 || age>axis_feedback_timeout_) return;
        }
        state.enable_sequence=*cached_sequence_;
        for (std::size_t i=0;i<3;++i) {
            const auto &feedback=*axis_feedback_[i];
            state.joint_angle[i]=feedback.angle_deg;
            state.joint_velocity[i]=feedback.velocity_deg_s;
            state.feedback_stamp[i]=feedback.stamp;
            const auto elapsed=rclcpp::Time(feedback.stamp).nanoseconds()-*feedback_epoch_ns_;
            state.feedback_tick[i]=static_cast<int64_t>(std::llround(static_cast<double>(elapsed)/control_period_ns_));
        }
        const double ratio=axis_feedback_[1]->big_to_small_ratio;
        state.joint_angle[1]-=ratio*(state.joint_angle[0]-135.0);
        state.joint_velocity[1]-=ratio*state.joint_velocity[0];
    }
    state_publisher_->publish(state);
    onRobotState(state);
}

void ArmController::onRobotState(const motor_pcan::msg::ArmState& message)
{
    if (!enable_sequence_ || *enable_sequence_!=message.enable_sequence) {
        // FAULT still requires reset_fault; successful re-enable only refreshes feedback.
        if (fsm_.mode()!=Mode::Fault) {
            if (isMotion(fsm_.mode()))
                publishMotionEvent(fsm_.mode(), "interrupted", rclcpp::Clock(RCL_SYSTEM_TIME).now());
            fsm_.restartFeedbackSession();
        }
        enable_sequence_=message.enable_sequence;
    }
    const auto previous = fsm_.mode();
    // 保留驱动反馈的单位，位置用度，速度用度/秒。
    const Joints position(message.joint_angle[0], message.joint_angle[1], message.joint_angle[2]);
    const Joints velocity(message.joint_velocity[0], message.joint_velocity[1], message.joint_velocity[2]);
    const auto received_at = Clock::now();
    const auto stamp = std::chrono::nanoseconds(rclcpp::Time(message.stamp).nanoseconds());
    // Fixed-period control uses current tick time; original axis times remain in feedback_stamp.
    fsm_.receive(position, velocity, stamp, received_at);
    const auto output = fsm_.step();
    // FAULT suppresses output.
    reportTransition(previous);
    if (!output)
        return;

    // 按大臂、小臂、腕部的顺序填写速度、重力和原生阻尼。
    motor_pcan::msg::ArmCommand command;
    command.motor_name = {"big", "small", "wrist"};
    command.enable_sequence = enable_sequence_.value_or(0);
    command.control_mode = motor_pcan::msg::ArmCommand::VELOCITY_GRAVITY;
    command.stamp = this->now();
    command.friction_scale = static_cast<float>(output->friction_scale);
    command.friction_allowed = fsm_.mode()!=Mode::FrictionCalibration;
    for (std::size_t i = 0; i < command.joint_torque.size(); ++i)
    {
        command.joint_torque[i] = static_cast<float>(output->torque(i));
        command.joint_angle[i] = static_cast<float>(output->reference.position(i));
        command.joint_velocity[i] = static_cast<float>(output->velocity(i));
        command.motor_kd[i] = static_cast<float>(output->damping(i));
        command.reference_joint_velocity[i] = static_cast<float>(output->reference.velocity(i));
    }
    command_publisher_->publish(command);

    // 发完力矩后发布同一控制节拍使用的参考值，供采集节点对比。
    arm_controller::msg::JointReference reference;
    reference.stamp = message.stamp;
    for (std::size_t i = 0; i < reference.joint_angle.size(); ++i)
    {
        reference.joint_angle[i] = output->reference.position(i);
        reference.joint_velocity[i] = output->reference.velocity(i);
        reference.joint_acceleration[i] = output->reference.acceleration(i);
    }
    reference_publisher_->publish(reference);
    // Legacy topic retained for plot compatibility: inertial fields stay zero.
    arm_controller::msg::WristTorqueBreakdown diagnostic;
    diagnostic.stamp = message.stamp;
    diagnostic.gravity = output->torque(2);
    diagnostic.before_controller_limit = output->torque(2);
    diagnostic.after_controller_limit = output->torque(2);
    diagnostic.controller_command = output->torque(2);
    wrist_breakdown_publisher_->publish(diagnostic);
}

void ArmController::onRequest(Event event, Trigger::Response& response)
{
    const auto previous = fsm_.mode();
    // 等待失能服务应答后，再由状态机判断反馈位置是否已回到允许范围。
    if (event == Event::ResetFault && previous == Mode::Fault && !disable_acknowledged_)
    {
        response.success = false;
        response.message = "waiting for motor disable service acknowledgement";
        return;
    }
    const auto targets = (event == Event::MoveJoint || event == Event::MoveCartesian || event == Event::CalibrateFriction)
        ? std::optional<MotionTargets>(readMotionTargets()) : std::nullopt;
    const auto result = fsm_.request(event, targets ? &*targets : nullptr);
    response.success = result.success;
    response.message = result.message;
    reportTransition(previous, result.success ? std::optional<Event>(event) : std::nullopt);
}

void ArmController::onFeedbackWatchdog()
{
    const auto previous = fsm_.mode();
    const auto now = Clock::now();
    fsm_.checkFeedbackTimeout(now);
    reportTransition(previous);
    if (fsm_.mode() == Mode::Fault)
        requestDisable(now);
}

void ArmController::reportTransition(Mode previous, std::optional<Event> accepted_request)
{
    const auto current = fsm_.mode();
    const bool new_motion = accepted_request == Event::MoveJoint || accepted_request == Event::MoveCartesian || accepted_request == Event::CalibrateFriction;
    if (new_motion || (isMotion(previous) && previous != current))
    {
        const auto stamp = rclcpp::Clock(RCL_SYSTEM_TIME).now();
        if (isMotion(previous))
        {
            const char* outcome = current == Mode::Fault ? "fault" :
                new_motion ? "replanned" : accepted_request == Event::Idle ? "interrupted" : "completed";
            publishMotionEvent(previous, outcome, stamp);
        }
        if (new_motion)
            publishMotionEvent(current, "started", stamp);
    }
    if (previous == current)
        return;
    if (current == Mode::Fault)
    {
        disable_acknowledged_ = false;
        next_disable_attempt_ = Clock::now();
        RCLCPP_ERROR(get_logger(), "%s -> FAULT: %s", modeName(previous), fsm_.faultReason().c_str());
    }
    else
    {
        RCLCPP_INFO(get_logger(), "%s -> %s", modeName(previous), modeName(current));
    }
}

void ArmController::publishMotionEvent(Mode mode, const char* event, const rclcpp::Time& stamp)
{
    arm_controller::msg::MotionEvent message;
    message.stamp = stamp;
    message.mode = modeName(mode);
    message.event = event;
    const auto& kp = fsm_.kp();
    const auto& kd = fsm_.kd();
    message.kp = {kp[0], kp[1], kp[2]};
    message.kd = {kd[0], kd[1], kd[2]};
    motion_event_publisher_->publish(message);
}

void ArmController::requestDisable(TimePoint now)
{
    if (disable_acknowledged_ || now < next_disable_attempt_)
        return;
    // 每秒最多尝试一次，重试前清理未应答的请求。
    next_disable_attempt_ = now + 1s;
    if (disable_request_id_)
    {
        disable_client_->remove_pending_request(*disable_request_id_);
        disable_request_id_.reset();
        RCLCPP_WARN(get_logger(), "Motor disable service did not reply, retrying");
    }
    if (!disable_client_->service_is_ready())
    {
        RCLCPP_WARN(get_logger(), "Motor disable service is unavailable");
        return;
    }
    try
    {
        disable_request_id_ = disable_client_->async_send_request(
            std::make_shared<Trigger::Request>(),
            [this](rclcpp::Client<Trigger>::SharedFuture future) {
                disable_request_id_.reset();
                disable_acknowledged_ = future.get()->success;
                if (!disable_acknowledged_)
                    RCLCPP_WARN(get_logger(), "Motor disable service rejected the request");
            }).request_id;
    }
    catch (const std::exception& error)
    {
        RCLCPP_WARN(get_logger(), "Could not request motor disable: %s", error.what());
    }
}
