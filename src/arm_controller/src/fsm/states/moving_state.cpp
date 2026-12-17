#include "arm_controller/fsm/states.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace arm_controller
{
void MovingState::prepare(const StateInput& input)
{
    // 确认规划器返回了采样点，再保存轨迹供 run() 使用。
    auto trajectory = plan(input);
    if (trajectory.empty())
    {
        throw std::invalid_argument("trajectory contains no samples");
    }
    validateTrajectoryJointLimits(trajectory, input.settings.joint_limits);
    trajectory_ = std::move(trajectory);
}

void MovingState::exit() { trajectory_.clear(); }

std::size_t MovingState::sampleIndex(const StateInput& input) const
{
    // 参考点与用于计算力矩的同一帧反馈时间对齐。
    const auto period = std::chrono::round<std::chrono::nanoseconds>(std::chrono::duration<double>(input.settings.dt));
    const auto step = input.trajectory_elapsed / period;
    const auto last = static_cast<decltype(input.trajectory_elapsed)::rep>(trajectory_.size() - 1);
    return static_cast<std::size_t>(std::clamp(step, decltype(last){0}, last));
}

std::optional<Transition> MovingState::checkTransitions(Event event, const StateInput& input) const
{
    // 中断时保持反馈位置，正常结束时保持轨迹终点。
    if (event == Event::MoveJoint)
        return Transition{Mode::MovingJoint};
    if (event == Event::MoveCartesian)
        return Transition{Mode::MovingCartesian};
    if (event == Event::Idle)
        return Transition{Mode::Hold, input.joint_position};
    if (event == Event::Tick && sampleIndex(input) == trajectory_.size() - 1)
        return Transition{Mode::Hold, trajectory_.back().position, true};
    return std::nullopt;
}

std::optional<Reference> MovingState::run(const StateInput& input) const
{
    return trajectory_[sampleIndex(input)];
}

bool MovingState::inTrajectoryTail(const StateInput& input) const
{
    const auto period = std::chrono::round<std::chrono::nanoseconds>(
        std::chrono::duration<double>(input.settings.dt));
    const auto remaining = period * static_cast<std::chrono::nanoseconds::rep>(
        trajectory_.size() - 1) - input.trajectory_elapsed;
    return remaining <= std::chrono::duration<double>(input.settings.wrist_hold_integral.tail_duration_sec);
}
}
