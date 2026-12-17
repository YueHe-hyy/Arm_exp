#include "arm_controller/arm_controller.hpp"

#include "rcl_interfaces/msg/parameter_descriptor.hpp"

#include <cmath>
#include <stdexcept>

using namespace arm_controller;
using namespace std::chrono_literals;

namespace
{
constexpr char kFeedbackTopic[] = "/motor_node/arm/state";
constexpr char kCommandTopic[] = "/motor_node/arm/command";
constexpr char kDisableService[] = "/motor_node/disable";

bool isMotion(Mode mode)
{
    return mode == Mode::MovingJoint || mode == Mode::MovingCartesian;
}
}

ArmController::ArmController()
    : Node("arm_controller_node"), fsm_(readSettings())
{
    state_subscriber_ = create_subscription<motor_pcan::msg::ArmState>(
        kFeedbackTopic, rclcpp::SensorDataQoS(),
        [this](const motor_pcan::msg::ArmState& message) { onRobotState(message); });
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
    move_cartesian_service_ = bind_service("~/move_cartesian", Event::MoveCartesian);
    idle_service_ = bind_service("~/idle", Event::Idle);
    reset_fault_service_ = bind_service("~/reset_fault", Event::ResetFault);
    disable_client_ = create_client<Trigger>(kDisableService);

    // 定时器检查反馈超时并处理驱动失能，力矩计算由反馈回调触发。
    const auto dt = std::chrono::duration<double>(get_parameter("control_dt").as_double());
    control_period_ = std::chrono::round<std::chrono::nanoseconds>(dt);
    feedback_watchdog_timer_ = create_wall_timer(control_period_, [this] { onFeedbackWatchdog(); });
    // 运行时更新 PD 增益：ros2 param set 触发，校验后写入状态机。
    param_callback_ = add_on_set_parameters_callback(
        [this](const std::vector<rclcpp::Parameter>& params) { return onParameterChange(params); });
    RCLCPP_INFO(get_logger(), "FSM started in %s", modeName(fsm_.mode()));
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
        if (!std::isfinite(value))
            throw std::invalid_argument(std::string(name) + " must be finite");
        return value;
    };
    // 目标参数允许在运行时通过 ros2 param load 更新。
    declare_parameter<double>("joint_target.big_deg", 120.0);
    declare_parameter<double>("joint_target.small_deg", -120.0);
    declare_parameter<double>("joint_target.wrist_deg", 0.0);
    declare_parameter<double>("joint_target.duration", 1.0);
    declare_parameter<double>("cartesian_target.x", 0.30);
    declare_parameter<double>("cartesian_target.z", -0.186);
    declare_parameter<double>("cartesian_target.yaw_deg", -90.0);
    declare_parameter<double>("cartesian_target.approach_height", 0.20);
    declare_parameter<double>("cartesian_target.approach_duration", 0.8);
    declare_parameter<double>("cartesian_target.target_duration", 0.5);

    // 兼容旧配置：未指定单轴增益时使用原来的共用增益。
    const double shared_kp = read("computed_torque_kp", 25.0);
    const double shared_kd = read("computed_torque_kd", 10.0);
    const BigJointStartupCompensation startup_defaults;
    const SmallMotorInertia inertia_defaults;
    const WristHoldIntegral integral_defaults;
    const Settings settings{
        readMotionTargets(),
        read("control_dt", 0.01),
        {read("computed_torque_gains.big.kp", shared_kp, false),
         read("computed_torque_gains.small.kp", shared_kp, false),
         read("computed_torque_gains.wrist.kp", shared_kp, false)},
        {read("computed_torque_gains.big.kd", shared_kd, false),
         read("computed_torque_gains.small.kd", shared_kd, false),
         read("computed_torque_gains.wrist.kd", shared_kd, false)},
        {{read("joint_limits.big.min_deg", 0.0),
          read("joint_limits.small.min_deg", -145.0),
          read("joint_limits.wrist.min_deg", -125.0)},
         {read("joint_limits.big.max_deg", 135.0),
          read("joint_limits.small.max_deg", 145.0),
          read("joint_limits.wrist.max_deg", 125.0)}},
        read("feedback_timeout", 0.10),
        {read("motion_torque_feedforward.big_nm", 0.05),
         read("motion_torque_feedforward.small_nm", 0.03),
         read("motion_torque_feedforward.wrist_nm", 0.0)},
        {read("friction_compensation.big_nm", 0.0),
         read("friction_compensation.small_nm", 0.0),
         read("friction_compensation.wrist_nm", 0.0)},
        {read("big_joint_startup.torque_nm", startup_defaults.torque_nm),
         read("big_joint_startup.max_duration_sec", startup_defaults.max_duration_sec),
         read("big_joint_startup.ramp_duration_sec", startup_defaults.ramp_duration_sec),
         read("big_joint_startup.movement_threshold_deg", startup_defaults.movement_threshold_deg)},
        read("friction_compensation.small_deadband_deg_s", 0.0),
        read("friction_compensation.big_deadband_deg_s", 0.0),
        {read("small_motor_inertia.rotor_kg_m2", inertia_defaults.rotor_kg_m2),
         read("small_motor_inertia.reduction", inertia_defaults.reduction),
         read("small_motor_inertia.joint_rad_per_output_rad", inertia_defaults.joint_rad_per_output_rad),
         read("small_motor_inertia.big_to_small_ratio", inertia_defaults.big_to_small_ratio)},
        read("friction_compensation.wrist_deadband_deg_s", 0.0),
        {read("wrist_hold_integral.ki_nm_per_deg_sec", integral_defaults.ki_nm_per_deg_sec),
         read("wrist_hold_integral.max_torque_nm", integral_defaults.max_torque_nm),
         read("wrist_hold_integral.error_deadband_deg", integral_defaults.error_deadband_deg),
         read("wrist_hold_integral.settle_speed_deg_s", integral_defaults.settle_speed_deg_s),
         read("wrist_hold_integral.tail_duration_sec", integral_defaults.tail_duration_sec)}};
    if (settings.feedback_timeout <= 0.0)
        throw std::invalid_argument("feedback_timeout must be positive");
    if ((settings.joint_limits.minimum_deg.array() >= settings.joint_limits.maximum_deg.array()).any())
        throw std::invalid_argument("joint_limits min_deg must be less than max_deg for each joint");
    if (settings.dt < 1e-9)
        throw std::invalid_argument("control_dt must be at least 1 ns");
    if ((settings.motion_torque_feedforward_nm.array() < 0.0).any())
        throw std::invalid_argument("motion torque feedforward magnitudes must be nonnegative");
    if ((settings.friction_compensation_nm.array() < 0.0).any())
        throw std::invalid_argument("friction compensation magnitudes must be nonnegative");
    if (settings.small_friction_deadband_deg_s < 0.0)
        throw std::invalid_argument("friction_compensation.small_deadband_deg_s must be nonnegative");
    if (settings.big_friction_deadband_deg_s < 0.0)
        throw std::invalid_argument("friction_compensation.big_deadband_deg_s must be nonnegative");
    if (settings.wrist_friction_deadband_deg_s < 0.0)
        throw std::invalid_argument("friction_compensation.wrist_deadband_deg_s must be nonnegative");
    const auto& integral = settings.wrist_hold_integral;
    if (integral.ki_nm_per_deg_sec < 0.0 || integral.max_torque_nm < 0.0 ||
        integral.error_deadband_deg < 0.0 || integral.settle_speed_deg_s < 0.0 ||
        integral.tail_duration_sec < 0.0)
        throw std::invalid_argument("wrist_hold_integral parameters must be nonnegative");
    const auto& inertia = settings.small_motor_inertia;
    if (inertia.rotor_kg_m2 < 0.0 || inertia.reduction <= 0.0 || inertia.joint_rad_per_output_rad <= 0.0)
        throw std::invalid_argument("small_motor_inertia requires nonnegative inertia and positive transmission ratios");
    const auto& startup = settings.big_joint_startup;
    if (startup.torque_nm < 0.0 || startup.movement_threshold_deg <= 0.0)
        throw std::invalid_argument("big_joint_startup requires nonnegative torque and positive movement threshold");
    if (startup.ramp_duration_sec <= 0.0 || startup.ramp_duration_sec > startup.max_duration_sec / 2.0)
        throw std::invalid_argument("big_joint_startup ramp duration must be positive and fit twice in max duration");
    return settings;
}

rcl_interfaces::msg::SetParametersResult ArmController::onParameterChange(
    const std::vector<rclcpp::Parameter>& params)
{
    constexpr std::array<const char*, 6> gain_names{
        "computed_torque_gains.big.kp", "computed_torque_gains.small.kp", "computed_torque_gains.wrist.kp",
        "computed_torque_gains.big.kd", "computed_torque_gains.small.kd", "computed_torque_gains.wrist.kd"};
    rcl_interfaces::msg::SetParametersResult result;
    result.successful = true;
    std::array<double, gain_names.size()> gains{};
    bool gains_changed = false;
    for (std::size_t i = 0; i < gain_names.size(); ++i)
    {
        gains[i] = get_parameter(gain_names[i]).as_double();
        for (const auto& param : params)
        {
            if (param.get_name() != gain_names[i])
                continue;
            if (param.get_type() != rclcpp::ParameterType::PARAMETER_DOUBLE ||
                !std::isfinite(param.as_double()) || param.as_double() < 0.0)
            {
                result.successful = false;
                result.reason = param.get_name() + " must be a finite, nonnegative double";
                return result;
            }
            gains[i] = param.as_double();
            gains_changed = true;
        }
    }
    if (gains_changed)
    {
        const auto value = [this](const char* name) { return get_parameter(name).as_double(); };
        fsm_.setTuning({gains[0], gains[1], gains[2]}, {gains[3], gains[4], gains[5]},
            {value("motion_torque_feedforward.big_nm"), value("motion_torque_feedforward.small_nm"),
             value("motion_torque_feedforward.wrist_nm")},
            {value("friction_compensation.big_nm"), value("friction_compensation.small_nm"),
             value("friction_compensation.wrist_nm")},
            value("friction_compensation.small_deadband_deg_s"), value("friction_compensation.big_deadband_deg_s"),
            value("friction_compensation.wrist_deadband_deg_s"));
    }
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
             value("cartesian_target.approach_duration"), value("cartesian_target.target_duration")}};
}

void ArmController::onRobotState(const motor_pcan::msg::ArmState& message)
{
    const auto previous = fsm_.mode();
    // 保留驱动反馈的单位，位置用度，速度用度/秒。
    const Joints position(message.joint_angle[0], message.joint_angle[1], message.joint_angle[2]);
    const Joints velocity(message.joint_velocity[0], message.joint_velocity[1], message.joint_velocity[2]);
    const auto received_at = Clock::now();
    const auto stamp = std::chrono::nanoseconds(rclcpp::Time(message.stamp).nanoseconds());
    auto control_tick = stamp;
    if (last_control_tick_ && stamp >= *last_control_tick_)
    {
        const auto elapsed = stamp - *last_control_tick_;
        if (elapsed < control_period_)
        {
            // 拍间的消息仍更新反馈并检查限位，但不重复计算力矩。
            fsm_.receive(position, velocity, *last_control_tick_, received_at);
            reportTransition(previous);
            return;
        }
        // 向下对齐到控制节拍，多跨了几拍时直接使用最新节拍。
        control_tick -= elapsed % control_period_;
    }
    // 首帧或时间回拨时，直接用当前时间戳重新定相。
    last_control_tick_ = control_tick;
    fsm_.receive(position, velocity, control_tick, received_at);
    const auto output = fsm_.step();
    //falut 禁止下发
    reportTransition(previous);
    if (!output)
        return;

    // 按大臂、小臂、腕部的顺序填入力矩命令。
    motor_pcan::msg::ArmCommand command;
    command.motor_name = {"big", "small", "wrist"};
    for (std::size_t i = 0; i < command.joint_torque.size(); ++i)
        command.joint_torque[i] = static_cast<float>(output->torque(i));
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
    const auto& breakdown = output->wrist_breakdown;
    arm_controller::msg::WristTorqueBreakdown diagnostic;
    diagnostic.stamp = message.stamp;
    diagnostic.m31_u1 = breakdown.m31_u1;
    diagnostic.m32_u2 = breakdown.m32_u2;
    diagnostic.m33_u3 = breakdown.m33_u3;
    diagnostic.coriolis = breakdown.coriolis;
    diagnostic.gravity = breakdown.gravity;
    diagnostic.other_compensation = breakdown.other_compensation;
    diagnostic.before_controller_limit = breakdown.before_controller_limit;
    diagnostic.after_controller_limit = breakdown.after_controller_limit;
    diagnostic.fsm_compensation = breakdown.fsm_compensation;
    diagnostic.controller_command = breakdown.controller_command;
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
    const auto targets = (event == Event::MoveJoint || event == Event::MoveCartesian)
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
    const bool new_motion = accepted_request == Event::MoveJoint || accepted_request == Event::MoveCartesian;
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
