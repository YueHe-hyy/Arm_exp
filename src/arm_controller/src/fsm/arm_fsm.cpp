#include "arm_controller/arm_fsm.hpp"
#include "arm_controller/fsm/states.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace arm_controller
{
ArmFsm::ArmFsm(Settings settings)
    : settings_(std::move(settings)),
      states_{makeWaitFeedback(), makeHold(), makeMovingJoint(), makeMovingCartesian(), makeFault(), makeFrictionCalibration()}
{
    // 启动时进入 WaitFeedback，等待驱动发布第一帧状态。
    current().enter({mode_}, makeStateInput());
}

StateInput ArmFsm::makeStateInput() const
{
    const auto elapsed = feedback_stamp_ && trajectory_start_stamp_
        ? *feedback_stamp_ - *trajectory_start_stamp_ : std::chrono::nanoseconds::zero();
    const bool usable_feedback = last_feedback_received_at_ && feedback_within_limits_;
    return {joint_position_, joint_velocity_, settings_, usable_feedback, elapsed,
        std::nullopt, last_feedback_received_at_.value_or(TimePoint{})};
}

State& ArmFsm::current()
{
    return *states_[static_cast<std::size_t>(mode_)];
}

void ArmFsm::transition(const Transition& target, const StateInput& data)
{
    auto& next = *states_[static_cast<std::size_t>(target.next)];
    // Prepare before committing so a failed plan leaves the current state intact.
    next.prepare(data);
    // Keep load compensation and measurement-derivative history across ordinary
    // HOLD/motion transitions, including replans. Calibration and session/fault
    // boundaries must start with clean controller history.
    const auto ordinary = [](Mode mode) {
        return mode==Mode::Hold || mode==Mode::MovingJoint || mode==Mode::MovingCartesian;
    };
    if (!ordinary(mode_) || !ordinary(target.next)) {
        for (auto& pid : position_pid_) pid.reset();
        dynamics_filtered_velocity_=data.joint_velocity;
    }
    // 同一运动状态重规划时，prepare 已替换轨迹，不能再退出并清空它。
    if (target.next != mode_)
        current().exit();
    const auto mode_before_transition = mode_;
    mode_ = target.next;
    trajectory_start_stamp_.reset();
    if (target.next == Mode::Fault || target.next == Mode::WaitFeedback ||
        mode_before_transition == Mode::Fault || mode_before_transition == Mode::WaitFeedback)
    {
        last_output_at_.reset();
        takeover_started_at_.reset();
        last_velocity_command_.setZero();
    }
    next.enter(target, data);
    if (mode_ != Mode::Fault)
        fault_reason_.clear();
}

void ArmFsm::fault(const std::string& reason)
{
    if (mode_ == Mode::Fault)
        return;
    fault_reason_ = reason;
    transition({Mode::Fault}, makeStateInput());
}

void ArmFsm::receive(const Joints& position, const Joints& velocity,
                     std::chrono::nanoseconds stamp, TimePoint received_at)
{
    joint_position_ = position;
    joint_velocity_ = velocity;
    // 反馈时钟回拨时，以新时间戳重新建立轨迹时间基准。
    if (feedback_stamp_ && stamp < *feedback_stamp_)
    {
        for (auto& pid : position_pid_) pid.reset();
        trajectory_start_stamp_.reset();
        last_output_at_.reset();
        takeover_started_at_.reset();
        last_velocity_command_.setZero();
    }
    feedback_stamp_ = stamp;
    last_feedback_received_at_ = received_at;
    //反馈值有没有超过关节限位，超过就进入故障状态
    const auto violation = jointLimitViolation(position, settings_.joint_limits);
    feedback_within_limits_ = !violation;
    if (violation)
        fault("joint feedback: " + *violation);
}

void ArmFsm::checkFeedbackTimeout(TimePoint now)
{
    if (mode_ == Mode::WaitFeedback || !last_feedback_received_at_ ||
        now - *last_feedback_received_at_ < std::chrono::duration<double>(settings_.feedback_timeout))
        return;

    // 超时后等待新反馈，避免用旧位置复位。
    last_feedback_received_at_.reset();
    fault("joint feedback timed out");
}

// 服务同步得到状态转换结果。规划失败时返回错误原因。
RequestResult ArmFsm::request(Event event, const MotionTargets* targets)
{
    auto data = makeStateInput();
    const auto target = current().checkTransitions(event, data);
    if (!target)
        return {false, std::string("request not allowed in ") + modeName(mode_)};
    const bool motion_request = event == Event::MoveJoint || event == Event::MoveCartesian || event == Event::CalibrateFriction;
    if (motion_request && (mode_ == Mode::MovingJoint || mode_ == Mode::MovingCartesian))
        data.motion_start = current().run(data);
    // 仅把本次请求读到的目标交给规划器，现有轨迹不受参数修改影响。
    Settings request_settings = settings_;
    if (motion_request && targets)
        request_settings.targets = *targets;
    const StateInput request_input{data.joint_position, data.joint_velocity, request_settings,
        data.feedback_within_limits, data.trajectory_elapsed, data.motion_start, data.feedback_received_at};

    try
    {
        transition(*target, request_input);
        return {true, modeName(mode_)};
    }
    catch (const std::exception& error)
    {
        return {false, error.what()};
    }
}

// 每个周期先处理状态转换，再按当前状态计算控制输出。
std::optional<ControlOutput> ArmFsm::step()
{
    // 进入运动后的第一帧反馈定义轨迹零点。
    if (!trajectory_start_stamp_ &&
        (mode_ == Mode::MovingJoint || mode_ == Mode::MovingCartesian || mode_ == Mode::FrictionCalibration))
        trajectory_start_stamp_ = feedback_stamp_;
    const auto data = makeStateInput();
    if (const auto target = current().checkTransitions(Event::Tick, data))
        transition(*target, data);
    const auto reference = current().run(data);
    if (!reference)
        return std::nullopt;

    // Temporarily disabled for commissioning: keep position correction active.
    // const Joints error = reference->position - data.joint_position;
    // if ((error.cwiseAbs().array() > settings_.max_tracking_error_deg.array()).any())
    // {
    //     fault("tracking error exceeds velocity controller limit");
    //     return std::nullopt;
    // }
    const auto now = data.feedback_received_at;
    if (!takeover_started_at_) takeover_started_at_ = now;
    const double elapsed = std::chrono::duration<double>(now - *takeover_started_at_).count();
    const double blend = std::clamp(elapsed / settings_.takeover_sec, 0.0, 1.0);
    const double dt = last_output_at_ ? std::clamp(
        std::chrono::duration<double>(now - *last_output_at_).count(), 0.0, settings_.dt * 2.0) : 0.0;
    // Friction calibration always keeps the established velocity controller.
    const bool dynamic=settings_.use_dynamics && mode_!=Mode::FrictionCalibration;
    Joints dynamic_request=Joints::Zero();
    if (dynamic) {
        if (!last_output_at_) dynamics_filtered_velocity_=data.joint_velocity;
        else dynamics_filtered_velocity_+=settings_.dynamics_velocity_filter_alpha*
            (data.joint_velocity-dynamics_filtered_velocity_);
        Joints correction=settings_.dynamics_kp.cwiseProduct(reference->position-data.joint_position)+
            settings_.dynamics_kd.cwiseProduct(reference->velocity-dynamics_filtered_velocity_);
        correction=correction.cwiseMax(-settings_.max_acceleration_deg_s2).cwiseMin(settings_.max_acceleration_deg_s2);
        const Joints g=gravityTorque(data.joint_position,settings_.dynamics.gravity);
        const Joints extra=inverseDynamics(data.joint_position,dynamics_filtered_velocity_,
            reference->acceleration+correction,settings_.dynamics)-g;
        // Native MIT Kd*(v_cmd-v_meas) supplies extra torque. Gravity and friction
        // retain their existing driver path; no driver/protocol changes required.
        dynamic_request=data.joint_velocity+torqueVelocityOffset(extra,settings_.kd,
            settings_.mapping_slopes,settings_.mapping_coupling);
    }
    Joints velocity;
    for (Eigen::Index i = 0; i < 3; ++i)
    {
        const double change = settings_.max_acceleration_deg_s2(i) * dt;
        if (blend<1.0 || mode_ == Mode::FrictionCalibration) position_pid_[i].integral = 0.0;
        if (blend<1.0) position_pid_[i].reset();
        const double requested=dynamic ? dynamic_request(i) : position_pid_[i].update(reference->position(i),data.joint_position(i),
            reference->velocity(i),settings_.kp(i),(blend<1.0 || mode_ == Mode::FrictionCalibration) ? 0.0 : settings_.ki(i),
            settings_.position_kd(i),settings_.integral_limit_deg_s(i),
            settings_.max_velocity_deg_s(i),settings_.derivative_filter_alpha(i),dt,settings_.integral_separation_deg(i));
        velocity(i)=std::clamp(blend*std::clamp(requested,-settings_.max_velocity_deg_s(i),settings_.max_velocity_deg_s(i)),last_velocity_command_(i)-change,last_velocity_command_(i)+change);
    }
    const Joints gravity = blend * gravityTorque(data.joint_position, dynamic ? settings_.dynamics.gravity : settings_.gravity);
    last_velocity_command_ = velocity;
    last_output_at_ = now;
    return ControlOutput{gravity, velocity, settings_.kd, *reference, blend};
}

const char* modeName(Mode mode)
{
    switch (mode)
    {
        case Mode::WaitFeedback: return "WAIT_FEEDBACK";
        case Mode::Hold: return "HOLD";
        case Mode::MovingJoint: return "MOVING_JOINT";
        case Mode::MovingCartesian: return "MOVING_CARTESIAN";
        case Mode::Fault: return "FAULT";
        case Mode::FrictionCalibration: return "FRICTION_CALIBRATION";
        case Mode::Count: break;
    }
    return "UNKNOWN";
}
}
