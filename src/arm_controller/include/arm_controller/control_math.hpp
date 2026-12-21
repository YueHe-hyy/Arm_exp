#pragma once

#include "arm_pd_controller/controller.hpp"
#include "arm_dynamics_controller/controller.hpp"
#include <optional>
#include <string>
#include <vector>

namespace arm_controller
{
// 末端目标位姿、接近高度和两段运动时长。坐标与高度单位为米。
struct Target
{
    double x;
    double z;
    double yaw_deg;
    double approach_height;
    double approach_duration;
    double target_duration;
};

// 按控制周期采样的关节参考序列。
using Trajectory = std::vector<Reference>;

struct JointLimits
{
    Joints minimum_deg;
    Joints maximum_deg;
};

// 返回第一个超出机械角度范围的关节及其限位，范围端点可用。
std::optional<std::string> jointLimitViolation(const Joints& position, const JointLimits& limits);
// 逐点检查规划轨迹中的关节位置，越界时报告采样下标并拒绝轨迹。
void validateTrajectoryJointLimits(const Trajectory& trajectory, const JointLimits& limits);

// 规划器接收并返回度制关节量。
Trajectory planTarget(const Reference& start, const Target& target, double dt);
Trajectory planJointMove(const Reference& start, const Joints& end, double duration, double dt);
Trajectory planFrictionSweep(const Joints& start, int axis, double end_deg,
    double speed_deg_s, double ramp_sec, double dt);

}
