#include "arm_controller/fsm/states.hpp"

#include <algorithm>
#include <cmath>

namespace arm_controller
{
namespace
{
class MovingJointState final : public MovingState
{
    // 从当前参考点或实测位置出发，规划到本次请求的关节目标。
    Trajectory plan(const StateInput& input) const override
    {
        const auto start = input.motion_start.value_or(Reference{input.joint_position});
        return planJointMove(start, input.settings.targets.joint_position,
            input.settings.targets.joint_duration, input.settings.dt);
    }


};
}

std::unique_ptr<State> makeMovingJoint() { return std::make_unique<MovingJointState>(); }
}
