#include "arm_controller/arm_fsm.hpp"
namespace arm_controller {
// Adapt FSM configuration to the standalone controller APIs. No control law here.
ControlOutput ArmFsm::computeControl(const Reference& ref,const StateInput& data,double dt,double blend) {
    const auto& s=settings_;
    if(s.use_dynamics && mode_!=Mode::FrictionCalibration) {
        const dynamics::Settings config{s.dynamics,s.dynamics_kp,s.dynamics_kd,s.dynamics_velocity_filter_alpha};
        return {dynamics_controller_.update(data.joint_position,data.joint_velocity,ref,config,blend),
            Joints::Zero(),Joints::Zero(),ref,blend,true};
    }
    const pd::Settings config{s.kp,s.ki,s.position_kd,s.integral_limit_deg_s,s.integral_separation_deg,
        s.derivative_filter_alpha,s.max_velocity_deg_s,s.max_acceleration_deg_s2,s.kd,s.gravity};
    const auto out=pd_controller_.update(data.joint_position,ref,config,dt,blend,mode_==Mode::FrictionCalibration);
    return {out.torque,out.velocity,out.damping,ref,blend,false};
}
}
