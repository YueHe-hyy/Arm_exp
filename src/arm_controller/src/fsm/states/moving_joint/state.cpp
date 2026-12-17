#include "arm_controller/fsm/states.hpp"

#include <algorithm>
#include <cmath>

namespace arm_controller
{
namespace
{
class MovingJointState final : public MovingState
{
    void enter(const Transition&, const StateInput& input) override
    {
        startup_.reset();
        const auto& config = input.settings.big_joint_startup;
        const double position = input.joint_position(0);
        const double error = input.settings.targets.joint_position(0) - position;
        // 运动中重规划承接原轨迹，无需再次补偿起步。
        if (config.torque_nm > 0.0 && !input.motion_start &&
            std::abs(error) > config.movement_threshold_deg)
        {
            startup_ = Startup{position, std::copysign(1.0, error), input.feedback_received_at};
        }
    }

    void exit() override
    {
        startup_.reset();
        MovingState::exit();
    }

    void addTorqueCompensation(Joints& torque, const StateInput& input) override
    {
        if (!startup_)
            return;

        auto& startup = *startup_;
        const auto& config = input.settings.big_joint_startup;
        const double elapsed = std::chrono::duration<double>(
            input.feedback_received_at - startup.started_at).count();
        if (elapsed >= config.max_duration_sec)
        {
            startup_.reset();
            return;
        }

        // 沿目标方向移动后开始撤掉补偿，即使关节回弹也不会再次加上。
        if (!startup.release_at_sec &&
            (input.joint_position(0) - startup.position_deg) * startup.direction >= config.movement_threshold_deg)
        {
            startup.release_at_sec = elapsed;
        }

        const double ramp = config.ramp_duration_sec;
        const auto timeScale = [&](double age) {
            return std::clamp(std::min(age, config.max_duration_sec - age) / ramp, 0.0, 1.0);
        };
        double scale = timeScale(elapsed);
        if (startup.release_at_sec)
        {
            const double release = *startup.release_at_sec;
            const double remaining = std::max(0.0, 1.0 - (elapsed - release) / ramp);
            scale = std::min(scale, timeScale(release) * remaining);
        }
        torque(0) += startup.direction * config.torque_nm * scale;
    }

    // 从当前参考点或实测位置出发，规划到本次请求的关节目标。
    Trajectory plan(const StateInput& input) const override
    {
        const auto start = input.motion_start.value_or(Reference{input.joint_position});
        return planJointMove(start, input.settings.targets.joint_position,
            input.settings.targets.joint_duration, input.settings.dt);
    }

    struct Startup
    {
        double position_deg;
        double direction;
        TimePoint started_at;
        std::optional<double> release_at_sec = std::nullopt;
    };
    std::optional<Startup> startup_;
};
}

std::unique_ptr<State> makeMovingJoint() { return std::make_unique<MovingJointState>(); }
}
