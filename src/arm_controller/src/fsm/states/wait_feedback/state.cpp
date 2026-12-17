#include "arm_controller/fsm/states.hpp"

namespace arm_controller
{
namespace
{
// 启动时等待驱动确认三轴回包后发布的关节状态。
class WaitFeedbackState final : public State
{
    std::optional<Transition> checkTransitions(Event event, const StateInput& input) const override
    {
        // 首次收到限位内的反馈后进入保持，并捕获反馈位置。
        if (event == Event::Tick && input.feedback_within_limits)
            return Transition{Mode::Hold, input.joint_position};
        return std::nullopt;
    }

    // 等待期间没有关节参考值，因此控制器不发布力矩。
    std::optional<Reference> run(const StateInput&) const override { return std::nullopt; }
};
}

std::unique_ptr<State> makeWaitFeedback() { return std::make_unique<WaitFeedbackState>(); }
}
