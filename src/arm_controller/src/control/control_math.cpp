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
constexpr double L1 = 0.320;
constexpr double L2 = 0.240;
constexpr double L3 = 0.122;
constexpr double kMaxTrajectorySteps = 1000000;

constexpr std::array<const char*, 3> kJointNames{"Big", "Small", "Wrist"};

// 计入起点和终点，并限制采样规模，避免配置异常时过量分配。
int sampleCount(double duration, double dt)
{
    const double steps = std::ceil(duration / dt);
    if (steps < 1 || steps > kMaxTrajectorySteps)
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
        if (duration <= 0.0)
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
        if (raw_c2 < -1.0 - 1e-8 || raw_c2 > 1.0 + 1e-8)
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

Trajectory planFrictionSweep(const Joints& start, int axis, double end_deg,
    double speed, double ramp, double dt)
{
    if (axis<0 || axis>2 || speed<=0 || ramp<=0 ||
        dt<=0)
        throw std::invalid_argument("invalid friction calibration profile");
    const double distance=std::abs(end_deg-start(axis));
    const double cruise=distance/speed-ramp;
    if (cruise<1.0)
        throw std::invalid_argument("calibration requires at least 1 second of constant speed; increase travel or reduce speed/ramp");
    const double duration=2*ramp+cruise;
    const int count=sampleCount(duration,dt);
    const double direction=end_deg>start(axis)?1.0:-1.0;
    // Cubic smoothstep velocity: zero acceleration at both ends of each ramp.
    const auto ramp_position=[&](double t) {
        const double u=t/ramp;
        return speed*ramp*(u*u*u-0.5*u*u*u*u);
    };
    Trajectory result;
    result.reserve(count);
    for(int i=0;i<count;++i) {
        const double t=std::min(i*dt,duration);
        double p,v,a;
        if(t<ramp) {
            const double u=t/ramp;
            p=ramp_position(t); v=speed*(3*u*u-2*u*u*u); a=speed/ramp*(6*u-6*u*u);
        } else if(t<=ramp+cruise) {
            p=0.5*speed*ramp+speed*(t-ramp); v=speed; a=0;
        } else {
            const double remaining=duration-t,u=remaining/ramp;
            p=distance-ramp_position(remaining); v=speed*(3*u*u-2*u*u*u); a=-speed/ramp*(6*u-6*u*u);
        }
        Reference point{start};
        point.position(axis)+=direction*p;
        point.velocity(axis)=direction*v;
        point.acceleration(axis)=direction*a;
        result.push_back(point);
    }
    return result;
}

// 在度制关节空间规划从给定参考点到静止目标的五次轨迹。
Trajectory planJointMove(const Reference& start, const Joints& end, double duration, double control_dt)
{
    if (duration <= 0.0)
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

// No inertia, Coriolis, friction, or fitted matrix scaling in this controller.
Joints gravityTorque(const Joints& angles_deg, const GravityModel& model)
{
    const Joints phi = Joints(angles_deg(0), angles_deg(0) + angles_deg(1),
        angles_deg.sum()) * kDegreesToRadians;
    const Joints arm = model.com_along_m.cwiseProduct(phi.array().cos().matrix()) -
        model.com_offset_m.cwiseProduct(phi.array().sin().matrix());
    const auto& m = model.mass_kg;
    return model.acceleration * Joints(
        m(0)*arm(0) + (m(1)+m(2))*L1*std::cos(phi(0)) +
        m(1)*arm(1) + m(2)*L2*std::cos(phi(1)) + m(2)*arm(2),
        m(1)*arm(1) + m(2)*L2*std::cos(phi(1)) + m(2)*arm(2),
        m(2)*arm(2));
}
Joints inverseDynamics(const Joints& q,const Joints& dq,const Joints& ddq,const DynamicsModel& model)
{
    using V2=Eigen::Vector2d;
    std::array<V2,3> origin{V2::Zero(),V2::Zero(),V2::Zero()};
    std::array<V2,3> acceleration=origin;
    Joints phi,omega,alpha;
    for (int i=0;i<3;++i) {
        phi(i)=q.head(i+1).sum()*kDegreesToRadians;
        omega(i)=dq.head(i+1).sum()*kDegreesToRadians;
        alpha(i)=ddq.head(i+1).sum()*kDegreesToRadians;
        if (i>0) {
            const double length=i==1 ? L1 : L2;
            const V2 arm=length*V2(std::cos(phi(i-1)),std::sin(phi(i-1)));
            origin[i]=origin[i-1]+arm;
            acceleration[i]=acceleration[i-1]+alpha(i-1)*V2(-arm.y(),arm.x())-
                omega(i-1)*omega(i-1)*arm;
        }
    }
    Joints torque=Joints::Zero();
    for (int i=0;i<3;++i) {
        const double c=std::cos(phi(i)),s=std::sin(phi(i));
        const V2 arm(c*model.gravity.com_along_m(i)-s*model.gravity.com_offset_m(i),
            s*model.gravity.com_along_m(i)+c*model.gravity.com_offset_m(i));
        const V2 force=model.gravity.mass_kg(i)*(acceleration[i]+
            alpha(i)*V2(-arm.y(),arm.x())-omega(i)*omega(i)*arm+
            V2(0,model.gravity.acceleration));
        for (int j=0;j<=i;++j) {
            const V2 lever=origin[i]+arm-origin[j];
            torque(j)+=model.inertia_com_kg_m2(i)*alpha(i)+lever.x()*force.y()-lever.y()*force.x();
        }
    }
    return torque;
}

Joints torqueVelocityOffset(const Joints& torque,const Joints& kd,const Joints& slope,double coupling)
{
    const Joints motor_torque((torque(0)-coupling*torque(1))*slope(0)*kDegreesToRadians,
        torque(1)*slope(1)/360.0,torque(2)*slope(2)*kDegreesToRadians);
    const Joints motor_velocity=motor_torque.cwiseQuotient(kd);
    const double big=slope(0)*motor_velocity(0);
    return Joints(big,slope(1)*motor_velocity(1)-coupling*big,slope(2)*motor_velocity(2));
}

}
