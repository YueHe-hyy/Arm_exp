#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
namespace motor_control {
constexpr double deg_to_rad = 3.14159265358979323846/180.0;
struct FrictionSettings {
    bool enabled = false;
    double coulomb_nm = 0.0;
    double velocity_smoothing_native = 0.01;
    double max_torque_nm = 0.0;
    double slew_rate_nm_s = 1.0;
    void validate(double motor_limit) const {
        if (!std::isfinite(coulomb_nm) || coulomb_nm<0 ||
            !std::isfinite(velocity_smoothing_native) || velocity_smoothing_native<=0 ||
            !std::isfinite(max_torque_nm) || max_torque_nm<0 || max_torque_nm>motor_limit ||
            coulomb_nm>max_torque_nm || !std::isfinite(slew_rate_nm_s) || slew_rate_nm_s<=0)
            throw std::invalid_argument("invalid motor-side friction configuration");
    }
};
struct FrictionFeedforward {
    double torque_nm = 0.0;
    void reset() { torque_nm=0.0; }
    double update(double reference_velocity_native, double scale, bool allowed,
                  const FrictionSettings& settings, double dt) {
        if (!allowed || !settings.enabled) { reset(); return 0.0; }
        const double target=std::clamp(scale,0.0,1.0)*std::clamp(
            settings.coulomb_nm*std::tanh(reference_velocity_native/settings.velocity_smoothing_native),
            -settings.max_torque_nm,settings.max_torque_nm);
        const double change=settings.slew_rate_nm_s*std::clamp(dt,0.0,0.02);
        torque_nm=std::clamp(target,torque_nm-change,torque_nm+change);
        return torque_nm;
    }
};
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
