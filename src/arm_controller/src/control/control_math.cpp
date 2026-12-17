#include "arm_controller/control_math.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

namespace arm_controller
{
namespace
{
constexpr double kDegreesToRadians = 3.14159265358979323846 / 180.0;
constexpr double kRadiansToDegrees = 1.0 / kDegreesToRadians;
constexpr double g = 9.81;
constexpr double L1 = 0.320;
constexpr double L2 = 0.240;
constexpr double L3 = 0.122;
constexpr double kMaxTrajectorySteps = 1000000;

constexpr std::array<const char*, 3> kJointNames{"Big", "Small", "Wrist"};

// 计入起点和终点，并限制采样规模，避免配置异常时过量分配。
int sampleCount(double duration, double dt)
{
    const double steps = std::ceil(duration / dt);
    if (!std::isfinite(steps) || steps < 1 || steps > kMaxTrajectorySteps)
        throw std::invalid_argument("invalid trajectory sample count");
    return static_cast<int>(steps) + 1;
}
}

std::optional<std::string> jointLimitViolation(const Joints& position, const JointLimits& limits)
{
    // 编码器噪声与标定端点落在限位边界上时，允许 1.0° 的容差，避免边界误报越界。
    constexpr double kJointLimitToleranceDeg = 1.0;
    for (std::size_t joint = 0; joint < kJointNames.size(); ++joint)
    {
        const double angle = position(joint);
        const double minimum = limits.minimum_deg(joint);
        const double maximum = limits.maximum_deg(joint);
        if (angle < minimum - kJointLimitToleranceDeg || angle > maximum + kJointLimitToleranceDeg)
        {
            return std::string(kJointNames[joint]) + " position " + std::to_string(angle) +
                " deg outside [" + std::to_string(minimum) + ", " +
                std::to_string(maximum) + "] deg";
        }
    }
    return std::nullopt;
}

void validateTrajectoryJointLimits(const Trajectory& trajectory, const JointLimits& limits)
{
    for (std::size_t index = 0; index < trajectory.size(); ++index)
    {
        if (const auto violation = jointLimitViolation(trajectory[index].position, limits))
            throw std::invalid_argument("trajectory sample " + std::to_string(index) + ": " + *violation);
    }
}

// 规划三个末端路点：当前点、目标正上方的接近点和目标点。
// 两段时长独立指定；逐点求 IK 后，在关节空间用共享的路点速度和加速度
// 构造分段五次多项式，从而保证段连接处 q、qdot、qddot 连续。
Trajectory planTarget(const Reference& start_deg, const Target& target, double control_dt)
{
    const std::vector<double> segment_duration{target.approach_duration, target.target_duration};
    for (double duration : segment_duration)
    {
        if (!std::isfinite(duration) || duration <= 0.0)
            throw std::invalid_argument("trajectory segment durations must be positive");
    }

    constexpr int waypoint_count = 3;

    // 把等价角度展开到上一关节路点附近，避免跨周期时指令跳变。
    auto unwrap = [](double value, double near) {
        return near + std::remainder(value - near, 360.0 * kDegreesToRadians);
    };
    std::vector<Joints> waypoints;
    waypoints.reserve(waypoint_count);
    // 逆运动学与后续轨迹插值在本函数内部使用弧度。
    waypoints.push_back(start_deg.position * kDegreesToRadians);
    const double yaw = target.yaw_deg * kDegreesToRadians;

    // 每个末端路点分别求肘上、肘下两组 IK，选择离上一个关节路点最近
    // 的分支，避免关节角在路点之间突然切换构型。
    for (int index = 1; index < waypoint_count; ++index)
    {
        const double x = target.x;
        const double z = (index == 1 ? target.z + target.approach_height : target.z);
        const double wx = x - L3 * std::cos(yaw);
        const double wz = z - L3 * std::sin(yaw);
        const double raw_c2 =
            (wx * wx + wz * wz - L1 * L1 - L2 * L2) / (2.0 * L1 * L2);
        if (!std::isfinite(raw_c2) || raw_c2 < -1.0 - 1e-8 || raw_c2 > 1.0 + 1e-8)
            throw std::invalid_argument("grasp trajectory waypoint is outside arm workspace");
        const double c2 = std::clamp(raw_c2, -1.0, 1.0);
        const Joints previous = waypoints.back();
        Joints best = Joints::Zero();
        double best_cost = std::numeric_limits<double>::infinity();
        for (double sign : {-1.0, 1.0})
        {
            const double q2 = sign * std::acos(c2);
            const double q1 = std::atan2(wz, wx) -
                std::atan2(L2 * std::sin(q2), L1 + L2 * std::cos(q2));
            const Joints candidate{
                unwrap(q1, previous(0)),
                unwrap(q2, previous(1)),
                unwrap(yaw - q1 - q2, previous(2))};
            const double cost = std::pow(candidate(0) - previous(0), 2) +
                std::pow(candidate(1) - previous(1), 2) +
                std::pow(candidate(2) - previous(2), 2);
            if (cost < best_cost) { best = candidate; best_cost = cost; }
        }
        waypoints.push_back(best);
    }

    double total_duration = 0.0;
    for (double duration : segment_duration) total_duration += duration;
    const int sample_count = sampleCount(total_duration, control_dt);

    std::vector<Eigen::Vector3d> waypoint_velocity(waypoint_count, Eigen::Vector3d::Zero());
    std::vector<Eigen::Vector3d> waypoint_acceleration(waypoint_count, Eigen::Vector3d::Zero());
    waypoint_velocity.front() = start_deg.velocity * kDegreesToRadians;
    waypoint_acceleration.front() = start_deg.acceleration * kDegreesToRadians;
    for (int index = 1; index < waypoint_count - 1; ++index)
    {
        const double previous_duration = segment_duration[index - 1];
        const double next_duration = segment_duration[index];
        const Eigen::Vector3d previous_slope =
            (waypoints[index] - waypoints[index - 1]) /
            previous_duration;
        const Eigen::Vector3d next_slope =
            (waypoints[index + 1] - waypoints[index]) /
            next_duration;
        for (int joint = 0; joint < 3; ++joint)
        {
            const double incoming = previous_slope(joint);
            const double outgoing = next_slope(joint);
            // 同向时带速度通过路点，反向或一侧静止时令路点速度为零。
            if ((incoming > 0.0 && outgoing > 0.0) ||
                (incoming < 0.0 && outgoing < 0.0))
            {
                waypoint_velocity[index](joint) = 0.5 * (incoming + outgoing);
            }
        }
        waypoint_acceleration[index] =
            2.0 / (previous_duration + next_duration) *
            (next_slope - previous_slope);
    }

    Trajectory trajectory;
    trajectory.reserve(sample_count);

    // 每一段用两端的 q、qdot、qddot 六个边界条件确定五次多项式。
    for (int index = 0; index < sample_count; ++index)
    {
        const double global_time = std::min(index * control_dt, total_duration);
        int segment = 0;
        double segment_start_time = 0.0;
        while (segment + 1 < waypoint_count - 1 &&
               global_time > segment_start_time + segment_duration[segment])
        {
            segment_start_time += segment_duration[segment];
            ++segment;
        }
        const double T = segment_duration[segment];
        const double t = std::clamp(global_time - segment_start_time, 0.0, T);
        const Eigen::Vector3d start = waypoints[segment];
        const Eigen::Vector3d h = waypoints[segment + 1] - start;
        const Eigen::Vector3d& v0 = waypoint_velocity[segment];
        const Eigen::Vector3d& v1 = waypoint_velocity[segment + 1];
        const Eigen::Vector3d& a0 = waypoint_acceleration[segment];
        const Eigen::Vector3d& a1 = waypoint_acceleration[segment + 1];
        const Eigen::Vector3d b3 =
            (20.0 * h - (8.0 * v1 + 12.0 * v0) * T - (3.0 * a0 - a1) * T * T) /
            (2.0 * std::pow(T, 3));
        const Eigen::Vector3d b4 =
            (-30.0 * h + (14.0 * v1 + 16.0 * v0) * T + (3.0 * a0 - 2.0 * a1) * T * T) /
            (2.0 * std::pow(T, 4));
        const Eigen::Vector3d b5 =
            (12.0 * h - (6.0 * v1 + 6.0 * v0) * T + (-a0 + a1) * T * T) /
            (2.0 * std::pow(T, 5));
        const Eigen::Vector3d q = start + v0 * t + 0.5 * a0 * t * t +
            b3 * std::pow(t, 3) + b4 * std::pow(t, 4) + b5 * std::pow(t, 5);
        const Eigen::Vector3d dq = v0 + a0 * t + 3.0 * b3 * t * t +
            4.0 * b4 * std::pow(t, 3) + 5.0 * b5 * std::pow(t, 4);
        const Eigen::Vector3d ddq = a0 + 6.0 * b3 * t + 12.0 * b4 * t * t +
            20.0 * b5 * std::pow(t, 3);
        trajectory.push_back({
            q * kRadiansToDegrees, dq * kRadiansToDegrees, ddq * kRadiansToDegrees});
    }

    return trajectory;
}

// 在度制关节空间规划从给定参考点到静止目标的五次轨迹。
Trajectory planJointMove(const Reference& start, const Joints& end, double duration, double control_dt)
{
    if (!end.allFinite())
        throw std::invalid_argument("joint target angles must be finite");
    if (!std::isfinite(duration) || duration <= 0.0)
        throw std::invalid_argument("joint move duration must be positive");
    const int sample_count = sampleCount(duration, control_dt);
    Trajectory trajectory;
    trajectory.reserve(sample_count);

    const Joints h = end - start.position;
    const Joints& v0 = start.velocity;
    const Joints& a0 = start.acceleration;
    const double T = duration;
    const Joints b3 = (20.0 * h - 12.0 * v0 * T - 3.0 * a0 * T * T) / (2.0 * std::pow(T, 3));
    const Joints b4 = (-30.0 * h + 16.0 * v0 * T + 3.0 * a0 * T * T) / (2.0 * std::pow(T, 4));
    const Joints b5 = (12.0 * h - 6.0 * v0 * T - a0 * T * T) / (2.0 * std::pow(T, 5));
    for (int index = 0; index < sample_count; ++index)
    {
        const double t = std::min(index * control_dt, T);
        const Joints q = start.position + v0 * t + 0.5 * a0 * t * t +
            b3 * std::pow(t, 3) + b4 * std::pow(t, 4) + b5 * std::pow(t, 5);
        const Joints dq = v0 + a0 * t + 3.0 * b3 * std::pow(t, 2) +
            4.0 * b4 * std::pow(t, 3) + 5.0 * b5 * std::pow(t, 4);
        const Joints ddq = a0 + 6.0 * b3 * t + 12.0 * b4 * std::pow(t, 2) +
            20.0 * b5 * std::pow(t, 3);
        trajectory.push_back({q, dq, ddq});
    }
    // 直接使用指定终点，避免多项式舍入让恰好位于限位上的终点微量越界。
    trajectory.back() = Reference{end};
    return trajectory;
}

// Computed-torque model:
//   tau = M(q) * (qdd_ref + Kp*e + Kd*edot)
//       + C(q, qdot) + G(q) + D*qdot + tau_motion.
// 质量和质心/惯量来自 arm.xml 的 <inertial> 元素（真机需重新标定）。
Joints computedTorque(const Joints& angles_deg, const Joints& velocity_deg_per_s,
                      const Reference& reference, const Joints& kp, const Joints& kd,
                      const Joints& motion_torque_feedforward_nm,
                      const Joints& friction_compensation_nm, double small_friction_deadband_deg_s,
                      double big_friction_deadband_deg_s, const SmallMotorInertia& small_motor_inertia,
                      double wrist_friction_deadband_deg_s, WristTorqueBreakdown* wrist_breakdown)
{
    // PD 反馈与前馈先用度制计算，再将动力学输入统一转换为弧度制。
    const Joints angles = angles_deg * kDegreesToRadians;
    const Joints velocity = velocity_deg_per_s * kDegreesToRadians;
    const Joints reference_acceleration = reference.acceleration * kDegreesToRadians;
    const Joints feedback_acceleration = (
        kp.cwiseProduct(reference.position - angles_deg) +
        kd.cwiseProduct(reference.velocity - velocity_deg_per_s)) * kDegreesToRadians;
    // 三段实测总质量，单位 kg。
    constexpr double xml_m1 = 0.252;
    constexpr double xml_m2 = 0.263;
    constexpr double xml_m3 = 0.431;
    constexpr double xml_lc1 =0.153859; //0.1287239561;
    constexpr double xml_lc2 = 0.219637;//0.1188441713;
    // 腕部质心在运动平面内的连杆方向和正向横向分量，单位 m。
    constexpr double wrist_com_along = 0.070850;
    constexpr double wrist_com_offset = -0.003484;
    // 沿用原模型的质心和回转半径，按模型质量缩放绕质心惯量（kg·m²）。
    constexpr double xml_i1 = 0.004573773;
    constexpr double xml_i2 = 0.001013357;
    constexpr double xml_i3 = 0.000696050;	
    constexpr double xml_armature = 0.0;
    constexpr double xml_damping = 0.0;

    // 由各连杆的线速度、角速度雅可比和惯性参数构造质量矩阵。
    const auto mass_matrix = [&](const Eigen::Vector3d& angles) {
        const double q1 = angles(0);
        const double q12 = angles(0) + angles(1);
        const double q123 = q12 + angles(2);
        const double wrist_com_dx = -wrist_com_along * std::sin(q123) -
            wrist_com_offset * std::cos(q123);
        const double wrist_com_dz = wrist_com_along * std::cos(q123) -
            wrist_com_offset * std::sin(q123);

        Eigen::Matrix3d jv1 = Eigen::Matrix3d::Zero();
        jv1(0, 0) = -xml_lc1 * std::sin(q1);
        jv1(1, 0) = xml_lc1 * std::cos(q1);

        Eigen::Matrix3d jv2 = Eigen::Matrix3d::Zero();
        jv2(0, 0) = -L1 * std::sin(q1) - xml_lc2 * std::sin(q12);
        jv2(0, 1) = -xml_lc2 * std::sin(q12);
        jv2(1, 0) = L1 * std::cos(q1) + xml_lc2 * std::cos(q12);
        jv2(1, 1) = xml_lc2 * std::cos(q12);

        Eigen::Matrix3d jv3 = Eigen::Matrix3d::Zero();
        jv3(0, 0) = -L1 * std::sin(q1) - L2 * std::sin(q12) + wrist_com_dx;
        jv3(0, 1) = -L2 * std::sin(q12) + wrist_com_dx;
        jv3(0, 2) = wrist_com_dx;
        jv3(1, 0) = L1 * std::cos(q1) + L2 * std::cos(q12) +
            wrist_com_dz;
        jv3(1, 1) = L2 * std::cos(q12) + wrist_com_dz;
        jv3(1, 2) = wrist_com_dz;

        const Eigen::Vector3d jw1(1.0, 0.0, 0.0);
        const Eigen::Vector3d jw2(1.0, 1.0, 0.0);
        const Eigen::Vector3d jw3(1.0, 1.0, 1.0);
        Eigen::Matrix3d result =
            xml_m1 * jv1.transpose() * jv1 + xml_i1 * jw1 * jw1.transpose() +
            xml_m2 * jv2.transpose() * jv2 + xml_i2 * jw2 * jw2.transpose() +
            xml_m3 * jv3.transpose() * jv3 + xml_i3 * jw3 * jw3.transpose();
        result.diagonal().array() += xml_armature;
        return result;
    };

    Eigen::Matrix3d mass = mass_matrix(angles);
    // 达妙转子经减速器和角度标定折算到大臂关节轴的惯量，单位 kg·m²。
    constexpr double big_motor_reflected_inertia = 0.02995;
    mass(0, 0) += big_motor_reflected_inertia;

    // 高擎输出轴速度与 qdot_small + ratio * qdot_big 成正比。
    // 转子动能折算为常数惯量矩阵，因此只更新 M，无需修改 M 的位置导数。
    const double rotor_to_joint = small_motor_inertia.reduction / small_motor_inertia.joint_rad_per_output_rad;
    const double reflected = small_motor_inertia.rotor_kg_m2 * rotor_to_joint * rotor_to_joint;
    const Eigen::Vector2d coupled_axes(small_motor_inertia.big_to_small_ratio, 1.0);
    mass.topLeftCorner<2, 2>() += reflected * coupled_axes * coupled_axes.transpose();

    // 腕关节电机转子惯量 (97.35 g·cm² = 9.735e-6 kg·m²) 经 10:1 减速比平方折算到腕关节输出轴，单位 kg·m²。
    constexpr double wrist_rotor_kg_m2 = 97.35 * 1e-7;
    constexpr double wrist_reduction = 10.0;
    constexpr double wrist_reflected_inertia =
        wrist_rotor_kg_m2 * wrist_reduction * wrist_reduction; // 9.735e-4 kg·m²
    // 保留现有折算项，但按本轮实验只去除转子惯量对小臂/腕部交叉项的贡献。
    const Eigen::Vector3d wrist_coupled_axes(1.0, 1.0, 1.0);
    mass += wrist_reflected_inertia * (wrist_coupled_axes * wrist_coupled_axes.transpose());
    // 惯性矩阵必须对称：M32 与 M23 同时去除 0.0009735 kg·m²。
    mass(2, 1) -= wrist_reflected_inertia;
    mass(1, 2) -= wrist_reflected_inertia;

    // 临时拟合：保留 M(q) 的角度变化，仅缩放腕部相关元素。
    // 基准姿态处的旧值依次约为 0.006503、0.010198、0.003838 kg·m²。
    constexpr double wrist_m31_scale = 0.003427 / 0.006503;
    constexpr double wrist_m32_scale = 0.006388 / 0.010198;
    constexpr double wrist_m33_scale = 0.002521 / 0.003838;
    mass(2, 0) *= wrist_m31_scale;
    mass(0, 2) = mass(2, 0);
    mass(2, 1) *= wrist_m32_scale;
    mass(1, 2) = mass(2, 1);
    mass(2, 2) *= wrist_m33_scale;

    // Christoffel construction of the Coriolis/centrifugal vector.
    constexpr double derivative_step = 1e-6;
    Eigen::Matrix3d mass_derivative[3];
    for (int coordinate = 0; coordinate < 3; ++coordinate)
    {
        Eigen::Vector3d plus = angles;
        Eigen::Vector3d minus = angles;
        plus(coordinate) += derivative_step;
        minus(coordinate) -= derivative_step;
        mass_derivative[coordinate] =
            (mass_matrix(plus) - mass_matrix(minus)) / (2.0 * derivative_step);
        // 拟合缩放了随角度变化的交叉惯量，其导数也必须同步缩放。
        mass_derivative[coordinate](2, 0) *= wrist_m31_scale;
        mass_derivative[coordinate](0, 2) *= wrist_m31_scale;
        mass_derivative[coordinate](2, 1) *= wrist_m32_scale;
        mass_derivative[coordinate](1, 2) *= wrist_m32_scale;
    }
    Eigen::Vector3d coriolis = Eigen::Vector3d::Zero();
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            for (int k = 0; k < 3; ++k)
                coriolis(i) += 0.5 *
                    (mass_derivative[k](i, j) + mass_derivative[j](i, k) -
                     mass_derivative[i](j, k)) * velocity(j) * velocity(k);

    const double q1 = angles(0);
    const double q12 = angles(0) + angles(1);
    const double q123 = q12 + angles(2);
    const double wrist_gravity_arm = wrist_com_along * std::cos(q123) -
        wrist_com_offset * std::sin(q123);
    Eigen::Vector3d gravity;
    gravity(0) = g * (
        xml_m1 * xml_lc1 * std::cos(q1) +
        xml_m2 * (L1 * std::cos(q1) + xml_lc2 * std::cos(q12)) +
        xml_m3 * (L1 * std::cos(q1) + L2 * std::cos(q12) +
                  wrist_gravity_arm));
    gravity(1) = g * (
        xml_m2 * xml_lc2 * std::cos(q12) +
        xml_m3 * (L2 * std::cos(q12) + wrist_gravity_arm));
    gravity(2) = g * xml_m3 * wrist_gravity_arm;

    // 按参考速度方向逐渐加上运动补偿，静止参考的补偿为零。
    constexpr double full_feedforward_speed_deg_s = 5.0;
    const Joints motion_scale = (reference.velocity / full_feedforward_speed_deg_s)
        .cwiseMax(-1.0).cwiseMin(1.0);
    // 完整惯性矩阵同时作用于规划加速度前馈和三轴 PD 纠偏。
    Eigen::Vector3d torque = mass * (reference_acceleration + feedback_acceleration) +
        coriolis + gravity + xml_damping * velocity
        + motion_torque_feedforward_nm.cwiseProduct(motion_scale);
    // 各轴略过零速附近的反馈抖动，超过各自死区后按实测关节速度方向补偿。
    const Joints friction_deadband(
        big_friction_deadband_deg_s, small_friction_deadband_deg_s, wrist_friction_deadband_deg_s);
    for (Eigen::Index i = 0; i < 3; ++i)
    {
        const double v = velocity_deg_per_s(i);
        const double threshold = friction_deadband(i);
        const double direction = (v > threshold) ? 1.0 : ((v < -threshold) ? -1.0 : 0.0);
        torque(i) += direction * friction_compensation_nm(i);
    }
    if (wrist_breakdown)
    {
        const Joints u = reference_acceleration + feedback_acceleration;
        wrist_breakdown->m31_u1 = mass(2, 0) * u(0);
        wrist_breakdown->m32_u2 = mass(2, 1) * u(1);
        wrist_breakdown->m33_u3 = mass(2, 2) * u(2);
        wrist_breakdown->coriolis = coriolis(2);
        wrist_breakdown->gravity = gravity(2);
        wrist_breakdown->other_compensation = torque(2) -
            (wrist_breakdown->m31_u1 + wrist_breakdown->m32_u2 + wrist_breakdown->m33_u3 +
             wrist_breakdown->coriolis + wrist_breakdown->gravity);
        wrist_breakdown->before_controller_limit = torque(2);
    }
    // 控制器统一限幅，驱动层再按各电机的力矩上限处理。
    torque = torque.cwiseMax(-20.0).cwiseMin(20.0);
    if (wrist_breakdown)
        wrist_breakdown->after_controller_limit = torque(2);
    return torque;
}
}
