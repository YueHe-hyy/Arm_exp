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
Trajectory planFrictionSweep(const Joints& start, int axis, double end_deg,
    double speed_deg_s, double ramp_sec, double dt);

// Gravity only. Joint angles in degrees; masses/COM in SI units.
struct GravityModel
{
    Joints mass_kg{0.252, 0.263, 0.431};
    // Wrist effective COM: Dec 19 bidirectional sweep fit (see docs).
    Joints com_along_m{0.153859, 0.219637, 0.055048};
    Joints com_offset_m{0.0, 0.0, -0.005990};
    double acceleration = 9.81;
};
Joints gravityTorque(const Joints& angles_deg, const GravityModel& model);
// Prior-constrained planar rigid-body candidate. Inertia is about each COM,
// parallel to its joint axis; no legacy matrix scaling or motor rotor add-ons.
struct DynamicsModel
{
    GravityModel gravity{Joints{0.246127,0.352242,0.590735},
        Joints{0.149983,0.240000,0.033667},
        Joints{0.000420,-0.005204,-0.005644},9.81};
    Joints inertia_com_kg_m2{0.004571,0.001000,0.000685};
};
// q in deg, dq in deg/s, ddq in deg/s^2; joint-side torques in N*m.
Joints inverseDynamics(const Joints& q,const Joints& dq,const Joints& ddq,const DynamicsModel& model);
// Convert desired extra joint torque to the existing MIT damping velocity offset.
// Mapping: big/wrist deg/rad, small deg/turn. Kd uses the driver's native units.
Joints torqueVelocityOffset(const Joints& torque,const Joints& motor_kd,
    const Joints& mapping_slopes,double coupling);

}
