#pragma once
#include <Eigen/Dense>
#include <array>
#include "arm_pd_controller/position_pid.hpp"
namespace arm_controller {
using Joints = Eigen::Vector3d;
struct Reference
{
    Joints position;
    Joints velocity = Joints::Zero();
    Joints acceleration = Joints::Zero();
};

struct GravityModel
{
    Joints mass_kg{0.252, 0.263, 0.431};
    // Wrist effective COM: Dec 19 bidirectional sweep fit (see docs).
    Joints com_along_m{0.153859, 0.219637, 0.055048};
    Joints com_offset_m{0.0, 0.0, -0.005990};
    double acceleration = 9.81;
};
inline Joints gravityTorque(const Joints& angles_deg, const GravityModel& model)
{
    const Joints phi = Joints(angles_deg(0), angles_deg(0) + angles_deg(1),
        angles_deg.sum()) * (3.14159265358979323846/180.0);
    const Joints arm = model.com_along_m.cwiseProduct(phi.array().cos().matrix()) -
        model.com_offset_m.cwiseProduct(phi.array().sin().matrix());
    const auto& m = model.mass_kg;
    return model.acceleration * Joints(
        m(0)*arm(0) + (m(1)+m(2))*0.320*std::cos(phi(0)) +
        m(1)*arm(1) + m(2)*0.240*std::cos(phi(1)) + m(2)*arm(2),
        m(1)*arm(1) + m(2)*0.240*std::cos(phi(1)) + m(2)*arm(2),
        m(2)*arm(2));
}

namespace pd {
struct Settings {
    Joints kp, ki, kd, integral_limit, integral_separation, derivative_alpha;
    Joints max_velocity, max_acceleration, motor_kd;
    GravityModel gravity;
};
struct Output { Joints torque, velocity, damping; };
// Existing software position PID -> MIT velocity damping + gravity feedforward.
class Controller {
    std::array<PositionPid,3> pid_;
    Joints last_velocity_=Joints::Zero();
public:
    void reset() { for(auto& p:pid_) p.reset(); last_velocity_.setZero(); }
    void resetPid() { for(auto& p:pid_) p.reset(); }
    Output update(const Joints& q,const Reference& ref,const Settings& s,
                  double dt,double blend,bool calibration) {
        Joints velocity;
        for(int i=0;i<3;++i) {
            if(blend<1.0 || calibration) pid_[i].integral=0;
            if(blend<1.0) pid_[i].reset();
            const double request=pid_[i].update(ref.position(i),q(i),ref.velocity(i),
                s.kp(i),(blend<1 || calibration)?0:s.ki(i),s.kd(i),s.integral_limit(i),
                s.max_velocity(i),s.derivative_alpha(i),dt,s.integral_separation(i));
            const double change=s.max_acceleration(i)*dt;
            velocity(i)=std::clamp(blend*request,last_velocity_(i)-change,last_velocity_(i)+change);
        }
        last_velocity_=velocity;
        return {blend*gravityTorque(q,s.gravity),velocity,s.motor_kd};
    }
};
}
}
