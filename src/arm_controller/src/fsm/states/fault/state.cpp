#include "arm_controller/fsm/states.hpp"

namespace arm_controller
{
namespace
{
// 反馈越界或超时后维持故障状态，等待显式复位。
class FaultState final : public State
{
    std::optional<Transition> checkTransitions(Event event, const StateInput& input) const override
    {
        // 复位后以恢复的反馈位置为保持目标。
        if (event == Event::ResetFault && input.feedback_within_limits)
            return Transition{Mode::Hold, input.joint_position};
        return std::nullopt;
    }

    // 故障期间不提供参考值，ROS 节点负责请求驱动失能。
    std::optional<Reference> run(const StateInput&) const override { return std::nullopt; }
};
}

std::unique_ptr<State> makeFault() { return std::make_unique<FaultState>(); }
}
