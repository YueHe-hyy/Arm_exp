#include "arm_controller/fsm/states.hpp"

namespace arm_controller
{
namespace
{
class HoldState final : public State
{
    // 保持目标来自状态转换，可以是反馈位置，也可以是轨迹终点。
    void enter(const Transition& transition, const StateInput&) override
    {
        position_ = transition.hold_position.value();
    }

    std::optional<Transition> checkTransitions(Event event, const StateInput& input) const override
    {
        switch (event)
        {
            case Event::CalibrateFriction: return Transition{Mode::FrictionCalibration};
            case Event::MoveJoint: return Transition{Mode::MovingJoint};
            case Event::MoveCartesian: return Transition{Mode::MovingCartesian};
            // 保持期间调用 idle 会重新捕获反馈位置。
            case Event::Idle: return Transition{Mode::Hold, input.joint_position};
            default: return std::nullopt;
        }
    }

    // 位置参考固定，参考速度和加速度使用默认零值。
    std::optional<Reference> run(const StateInput&) const override { return Reference{position_}; }

    Joints position_ = Joints::Zero();
};
}

std::unique_ptr<State> makeHold() { return std::make_unique<HoldState>(); }
}
