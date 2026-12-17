#include "arm_controller/fsm/states.hpp"

namespace arm_controller
{
namespace
{
class MovingCartesianState final : public MovingState
{
    // 规划经过目标上方接近点的轨迹，最后到达目标位姿。
    Trajectory plan(const StateInput& input) const override
    {
        const auto start = input.motion_start.value_or(Reference{input.joint_position});
        return planTarget(start, input.settings.targets.cartesian, input.settings.dt);
    }
};
}

std::unique_ptr<State> makeMovingCartesian() { return std::make_unique<MovingCartesianState>(); }
}
