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
      states_{makeWaitFeedback(), makeHold(), makeMovingJoint(), makeMovingCartesian(), makeFault()}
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
    // 同一运动状态重规划时，prepare 已替换轨迹，不能再退出并清空它。
    if (target.next != mode_)
        current().exit();
    mode_ = target.next;
    trajectory_start_stamp_.reset();
    if (!target.preserve_wrist_integral)
        resetWristIntegral();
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
        trajectory_start_stamp_.reset();
        resetWristIntegral();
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
    const bool motion_request = event == Event::MoveJoint || event == Event::MoveCartesian;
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
        (mode_ == Mode::MovingJoint || mode_ == Mode::MovingCartesian))
        trajectory_start_stamp_ = feedback_stamp_;
    const auto data = makeStateInput();
    if (const auto target = current().checkTransitions(Event::Tick, data))
        transition(*target, data);
    const auto reference = current().run(data);
    if (!reference)
        return std::nullopt;

    WristTorqueBreakdown wrist_breakdown;
    auto torque = computedTorque(data.joint_position, data.joint_velocity, *reference, settings_.kp, settings_.kd,
                                settings_.motion_torque_feedforward_nm, settings_.friction_compensation_nm,
                                settings_.small_friction_deadband_deg_s, settings_.big_friction_deadband_deg_s,
                                settings_.small_motor_inertia, settings_.wrist_friction_deadband_deg_s,
                                &wrist_breakdown);
    current().addTorqueCompensation(torque, data);
    torque(2) += wristIntegralTorque(data, *reference);
    wrist_breakdown.controller_command = torque(2);
    wrist_breakdown.fsm_compensation = torque(2) - wrist_breakdown.after_controller_limit;
    return ControlOutput{torque, *reference, wrist_breakdown};
}

void ArmFsm::resetWristIntegral()
{
    wrist_integral_nm_ = 0.0;
    last_wrist_integral_sample_.reset();
}

double ArmFsm::wristIntegralTorque(const StateInput& input, const Reference& reference)
{
    const auto& config = settings_.wrist_hold_integral;
    if (config.ki_nm_per_deg_sec == 0.0 || config.max_torque_nm == 0.0 ||
        !input.feedback_within_limits || (mode_ != Mode::Hold && !current().inTrajectoryTail(input)))
    {
        resetWristIntegral();
        return 0.0;
    }

    constexpr Eigen::Index wrist = 2;
    const auto now = input.feedback_received_at;
    const bool low_speed = std::abs(reference.velocity(wrist)) <= config.settle_speed_deg_s &&
                           std::abs(input.joint_velocity(wrist)) <= config.settle_speed_deg_s;
    if (!low_speed)
    {
        last_wrist_integral_sample_.reset();
        return wrist_integral_nm_;
    }

    if (last_wrist_integral_sample_ && now <= *last_wrist_integral_sample_)
        return wrist_integral_nm_;

    const double dt = last_wrist_integral_sample_ ?
        std::chrono::duration<double>(now - *last_wrist_integral_sample_).count() : 0.0;
    last_wrist_integral_sample_ = now;
    const double error_deg = reference.position(wrist) - input.joint_position(wrist);
    // 反馈间隔过长时跳过本次累计，误差在死区内时保留已有补偿。
    if (dt < settings_.feedback_timeout && std::abs(error_deg) > config.error_deadband_deg)
        wrist_integral_nm_ = std::clamp(wrist_integral_nm_ + config.ki_nm_per_deg_sec * error_deg * dt,
                                       -config.max_torque_nm, config.max_torque_nm);
    return wrist_integral_nm_;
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
        case Mode::Count: break;
    }
    return "UNKNOWN";
}
}
