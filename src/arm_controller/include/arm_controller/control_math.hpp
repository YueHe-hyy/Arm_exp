#pragma once

#include <Eigen/Dense>
#include <optional>
#include <string>
#include <vector>

namespace arm_controller
{
// 向量按大臂、小臂、腕部排列，位置用度、速度用度/秒、加速度用度/秒²。
using Joints = Eigen::Vector3d;

// 目标关节位置、速度和加速度。保持时，参考速度和加速度默认为零。
struct Reference
{
    Joints position;
    Joints velocity = Joints::Zero();
    Joints acceleration = Joints::Zero();
};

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

struct SmallMotorInertia
{
    double rotor_kg_m2 = 0.0;
    double reduction = 30.0;
    double joint_rad_per_output_rad = 0.7882148293107197;
    double big_to_small_ratio = 0.800;
};
struct WristTorqueBreakdown
{
    double m31_u1 = 0.0, m32_u2 = 0.0, m33_u3 = 0.0;
    double coriolis = 0.0, gravity = 0.0, other_compensation = 0.0;
    double before_controller_limit = 0.0, after_controller_limit = 0.0;
    double fsm_compensation = 0.0, controller_command = 0.0;
};
// 根据实测状态和参考值计算三轴力矩，单位为 N·m。
Joints computedTorque(const Joints& angles_deg, const Joints& velocity_deg_per_s,
                      const Reference& reference, const Joints& kp, const Joints& kd,
                      const Joints& motion_torque_feedforward_nm = Joints::Zero(),
                      const Joints& friction_compensation_nm = Joints::Zero(),
                      double small_friction_deadband_deg_s = 0.0,
                      double big_friction_deadband_deg_s = 0.0,
                      const SmallMotorInertia& small_motor_inertia = {},
                      double wrist_friction_deadband_deg_s = 0.0,
                      WristTorqueBreakdown* wrist_breakdown = nullptr);
}
