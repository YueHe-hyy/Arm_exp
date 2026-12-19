#include "arm_controller/fsm/states.hpp"
#include <cmath>
#include <stdexcept>
namespace arm_controller {
namespace {
class FrictionCalibrationState final : public MovingState {
    Trajectory plan(const StateInput& input) const override {
        const auto& t=input.settings.targets;
        if (!input.feedback_within_limits || input.joint_velocity.cwiseAbs().maxCoeff()>10.0)
            throw std::invalid_argument("friction calibration requires fresh, nearly stationary feedback");
        if (t.calibration_axis<0 || t.calibration_axis>2)
            throw std::invalid_argument("calibration axis must be 0, 1 or 2");
        if (t.calibration_speed_deg_s>input.settings.max_velocity_deg_s(t.calibration_axis) ||
            1.5*t.calibration_speed_deg_s/t.calibration_ramp_sec>
                input.settings.max_acceleration_deg_s2(t.calibration_axis))
            throw std::invalid_argument("calibration profile exceeds controller speed/acceleration limits");
        return planFrictionSweep(input.joint_position,t.calibration_axis,t.calibration_end_deg,
            t.calibration_speed_deg_s,t.calibration_ramp_sec,input.settings.dt);
    }
};
}
std::unique_ptr<State> makeFrictionCalibration() { return std::make_unique<FrictionCalibrationState>(); }
}
