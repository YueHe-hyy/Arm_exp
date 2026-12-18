#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
namespace motor_control {
constexpr double deg_to_rad = 3.14159265358979323846/180.0;
struct Mapping {
    double big_deg_per_rad;
    double small_deg_per_turn;
    double wrist_deg_per_rad;
    double big_to_small;
    std::array<double,3> velocity(const std::array<double,3>& qdot) const {
        return {qdot[0]/big_deg_per_rad,
            (qdot[1]+big_to_small*qdot[0])/small_deg_per_turn,
            qdot[2]/wrist_deg_per_rad};
    }
    // Jacobian transpose: preserve power tau_joint.qdot = tau_motor.thetadot.
    std::array<double,3> torque(const std::array<double,3>& tau) const {
        return {(tau[0]-big_to_small*tau[1])*big_deg_per_rad*deg_to_rad,
            tau[1]*small_deg_per_turn/360.0,
            tau[2]*wrist_deg_per_rad*deg_to_rad};
    }
};
inline double boundedVelocity(double desired, double measured, double kd,
    double feedforward, double torque_limit, double speed_limit) {
    // Bound modeled TOTAL motor torque, not just the feedforward field.
    const double total=std::clamp(kd*(desired-measured)+feedforward,-torque_limit,torque_limit);
    return std::clamp(measured+(total-feedforward)/kd,-speed_limit,speed_limit);
}
}
