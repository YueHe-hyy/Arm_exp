#pragma once
#include <algorithm>
#include <cmath>

namespace arm_controller {
// Adapted from 2027R1_upper Common/PID.c: discrete PID with a 10 ms base period.
// Input: joint degrees. Output: joint deg/s. Feedforward is added before output limiting.
struct PositionPid {
    double integral = 0.0;
    double previous_measurement = 0.0;
    double previous_error = 0.0;
    double previous_derivative = 0.0;
    bool initialized = false;

    void reset() { *this = PositionPid{}; }
    double update(double target, double measured, double feedforward, double kp,
                  double ki, double kd, double integral_limit, double output_limit,
                  double alpha, double dt, double integral_separation_deg = 10.0) {
        const double error = target-measured;
        const bool use_integral = ki!=0.0 && std::abs(error)<=integral_separation_deg;
        if (!initialized) {
            previous_measurement=measured;
            previous_error=error;
            initialized=true;
        }
        if (dt<=0.0) return std::clamp(feedforward+kp*error+(use_integral ? integral : 0.0),-output_limit,output_limit);
        const double ratio=dt/0.010;
        // Outside the band: freeze memory AND omit I from the output. Do not
        // erase the load compensation retained across ordinary FSM transitions.
        integral=ki==0.0 ? 0.0 : std::clamp(
            integral+(use_integral ? error*ki*ratio : 0.0),-integral_limit,integral_limit);
        // Derivative on measurement avoids a derivative kick when the target changes.
        double derivative=-(measured-previous_measurement)*kd/ratio;
        if (alpha>0.0 && alpha<=1.0)
            derivative=alpha*derivative+(1.0-alpha)*previous_derivative;
        previous_measurement=measured;
        previous_error=error;
        previous_derivative=derivative;
        return std::clamp(kp*error+(use_integral ? integral : 0.0)+derivative+feedforward,-output_limit,output_limit);
    }
};
}
