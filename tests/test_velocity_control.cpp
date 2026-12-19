#include "arm_controller/arm_fsm.hpp"
#include "motor_pcan/motor/velocity_gravity.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>
using namespace arm_controller;
int main() {
    motor_control::Mapping map{135.0/2.397,-145.0/.511,-125.0/2.289,.7948};
    const std::array<double,3> qdot{12,-7,9},tau{2,1,.2};
    const auto speed=map.velocity(qdot),force=map.torque(tau);
    const double joint_power=(tau[0]*qdot[0]+tau[1]*qdot[1]+tau[2]*qdot[2])*motor_control::deg_to_rad;
    const double motor_power=force[0]*speed[0]+force[1]*speed[1]*2*3.14159265358979323846+force[2]*speed[2];
    assert(std::abs(joint_power-motor_power)<1e-12);
    GravityModel gravity;
    // Physical motor direction includes belt coupling, even when only the big joint moves.
    const auto coupled=map.velocity({10.,0.,0.});
    assert(coupled[1]<0 && coupled[2]==0);
    motor_control::FrictionSettings fs{true,.52,.002,.52,5.2};
    fs.validate(3.0);
    motor_control::FrictionFeedforward ff;
    assert(ff.update(coupled[1],1,true,fs,0)==0); // first command never jumps
    double previous=0;
    for(int i=0;i<40;++i) {
        const double v=ff.update(coupled[1],1,true,fs,.005);
        assert(v<=0 && std::abs(v)<=.52 && std::abs(v-previous)<=.026+1e-12);
        previous=v;
    }
    assert(std::abs(ff.torque_nm+.52)<1e-9);
    for(int i=0;i<40;++i) ff.update(.02,1,true,fs,.005);
    assert(ff.torque_nm>.519); // reversal follows the motor, not joint-coordinate sign
    assert(ff.update(.02,1,false,fs,.005)==0); // identification bypass also clears history
    for(int i=0;i<40;++i) ff.update(-.02,.5,true,fs,.005);
    assert(std::abs(ff.torque_nm+.26)<1e-8); // takeover scale
    for(int i=0;i<40;++i) ff.update(0,1,true,fs,.005);
    assert(ff.torque_nm==0); // HOLD does not maintain a friction offset
    motor_control::FrictionSettings wrist_fs{true,.05,.01,.05,.5};
    wrist_fs.validate(3.0);
    const auto wrist_speed=map.velocity({0.,0.,3.});
    for(int i=0;i<40;++i) ff.update(wrist_speed[2],1,true,wrist_fs,.005);
    assert(ff.torque_nm<-.049 && std::abs(ff.torque_nm)<=.05);
    wrist_fs.enabled=false;
    assert(ff.update(1,1,true,wrist_fs,.005)==0);
    fs.velocity_smoothing_native=0;
    bool invalid_friction=false;
    try { fs.validate(3.0); } catch(const std::invalid_argument&) { invalid_friction=true; }
    assert(invalid_friction);
    const Joints zero=gravityTorque(Joints::Zero(),gravity);
    const double expected=9.81*(.252*.153859+(.263+.431)*.32+.263*.219637+.431*.24+.431*.055048);
    assert(std::abs(zero(0)-expected)<1e-10);
    assert(std::abs(gravityTorque(Joints(90,0,0),gravity)(2)-9.81*.431*.005990)<1e-10);
    Settings settings;
    settings.joint_limits={Joints(-180,-180,-180),Joints(180,180,180)};
    settings.targets={Joints(5,0,0),2.0,Target{.30,-.18,-90,.20,.8,.5}};
    ArmFsm fsm(settings);
    const auto begin=Clock::now();
    auto update=[&](double seconds,Joints q=Joints::Zero(),Joints v=Joints::Zero()) {
        auto stamp=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(seconds));
        fsm.receive(q,v,stamp,begin+stamp);
        return fsm.step();
    };
    auto first=update(0);assert(first);assert(fsm.mode()==Mode::Hold);
    assert(first->velocity.isZero());assert(first->torque.isZero());
    auto hold=update(.5);assert(hold);assert((hold->torque-zero).norm()<1e-9);
    auto correction=update(.505,Joints(-1,0,0));assert(correction);
    assert(correction->velocity(0)>0 && correction->velocity(0)<=settings.max_acceleration_deg_s2(0)*.005+1e-9);
    assert(fsm.request(Event::MoveJoint).success);
    auto moving=update(.510);assert(moving);
    moving=update(.610);assert(moving && moving->reference.position(0)>-1);
    // Time sampling and terminal HOLD use the unchanged planner's endpoint.
    auto finish=update(2.510,Joints(5,0,0));assert(finish && fsm.mode()==Mode::Hold);
    assert((finish->reference.position-Joints(5,0,0)).norm()<1e-9);
    // Large tracking error no longer faults; correction remains rate/speed limited.
    auto error=update(2.515,Joints(-50,0,0));assert(error && fsm.mode()==Mode::Hold);
    assert(error->velocity(0)>0 && error->velocity(0)<=settings.max_acceleration_deg_s2(0)*.005+1e-9);
    fsm.checkFeedbackTimeout(begin+std::chrono::seconds(4));assert(fsm.mode()==Mode::Fault && !fsm.step());
    assert(!update(4.0,Joints(-50,0,0))); // Restore feedback before resetting a timeout fault.
    assert(fsm.request(Event::ResetFault).success); // node additionally gates disable acknowledgement
    auto resumed=update(4.005,Joints(-50,0,0));assert(resumed && resumed->velocity.isZero() && resumed->torque.isZero());
    fsm.restartFeedbackSession();
    auto recaptured=update(4.01,Joints(10,0,0));assert(recaptured && recaptured->reference.position(0)==10);
    update(4.02,Joints::Zero(),Joints(std::numeric_limits<double>::quiet_NaN(),0,0));
    assert(fsm.mode()==Mode::Fault && !fsm.step());
    const auto trajectory=planJointMove(Reference{Joints::Zero()},Joints(5,-3,2),1.0,.005);
    assert(trajectory.size()==201 && (trajectory.back().position-Joints(5,-3,2)).norm()<1e-12);
    // R1-style integral removes a persistent offset and is bounded.
    Settings integral_settings=settings;
    integral_settings.kp.setZero();
    integral_settings.ki=Joints(.01,0,0);
    integral_settings.integral_limit_deg_s=Joints(.1,.1,.1);
    ArmFsm integral_fsm(integral_settings);
    auto integral_update=[&](double seconds, const Joints& q) {
        const auto stamp=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(seconds));
        integral_fsm.receive(q,Joints::Zero(),stamp,begin+stamp);
        return integral_fsm.step();
    };
    assert(integral_update(0,Joints::Zero()));
    assert(integral_update(.5,Joints::Zero()));
    auto integral_out=integral_update(.505,Joints(-1,0,0));
    assert(integral_out && std::abs(integral_out->velocity(0)-.005)<1e-9);
    for(int i=2;i<=100;++i) integral_out=integral_update(.5+i*.005,Joints(-1,0,0));
    assert(std::abs(integral_out->velocity(0)-.1)<1e-9);
    integral_fsm.setTuning(Joints::Zero(),Joints(2,1,.2)); // Tuning changes clear PID history.
    integral_out=integral_update(1.005,Joints::Zero());
    assert(integral_out && integral_out->velocity.isZero());
    PositionPid pid;
    assert(pid.update(0,0,0,0,0,10,1,100,0,.005)==0);
    assert(std::abs(pid.update(0,1,0,0,0,10,1,100,0,.005)+20)<1e-9);
    // A target jump alone does not kick the measurement derivative.
    assert(pid.update(20,1,0,0,0,10,1,100,0,.005)==0);
    pid.reset();
    pid.update(0,0,0,0,0,10,1,100,.2,.005);
    assert(std::abs(pid.update(0,1,0,0,0,10,1,100,.2,.005)+4)<1e-9);
    pid.reset();
    assert(std::abs(pid.update(1,0,0,0,.01,0,1,100,0,.005)-.005)<1e-9);
    pid.reset();
    assert(std::abs(pid.update(1,0,0,0,.01,0,1,100,0,.010)-.010)<1e-9);
    std::cout<<"velocity controller, planner, gravity, safety and transmission tests passed\n";
    for(double speed : {3.,6.,10.}) for(double end : {30.,-30.}) {
        const auto sweep=planFrictionSweep(Joints::Zero(),2,end,speed,1.,.005);
        assert(std::abs(sweep.back().position(2)-end)<1e-9);
        assert(sweep.front().velocity.isZero() && sweep.back().velocity.isZero(1e-9));
        assert(sweep.front().acceleration.isZero() && sweep.back().acceleration.isZero(1e-9));
        int flat=0;
        for(const auto& p:sweep) {
            assert(p.position(0)==0 && p.position(1)==0);
            assert(p.position(2)>=std::min(0.,end)-1e-9 && p.position(2)<=std::max(0.,end)+1e-9);
            assert(std::abs(p.velocity(2))<=speed+1e-9);
            assert(std::abs(p.acceleration(2))<=1.5*speed+1e-9);
            if(std::abs(std::abs(p.velocity(2))-speed)<1e-9 && std::abs(p.acceleration(2))<1e-9)++flat;
        }
        assert(flat>=200);
        // Independent central difference checks for the advertised velocity and acceleration.
        for(std::size_t i=1;i+1<sweep.size()-1;++i) {
            assert(std::abs((sweep[i+1].position(2)-sweep[i-1].position(2))/.01-sweep[i].velocity(2))<.002);
            // Ramp joins are C1 in velocity; a stencil across the jerk change has O(dt) error.
            assert(std::abs((sweep[i+1].velocity(2)-sweep[i-1].velocity(2))/.01-sweep[i].acceleration(2))<.008*speed+.001);
        }
    }
    bool rejected=false;
    try { planFrictionSweep(Joints::Zero(),2,1,10,1,.005); }
    catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);
    ArmFsm calibration(settings);
    auto tick=[&](double t, const Joints& q=Joints::Zero()) {
        auto stamp=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(t));
        calibration.receive(q,Joints::Zero(),stamp,begin+stamp);
        return calibration.step();
    };
    assert(tick(0)); assert(tick(.5));
    assert(calibration.request(Event::CalibrateFriction).success);
    assert(calibration.mode()==Mode::FrictionCalibration);
    assert(tick(.505));
    auto sweep_middle=tick(2.505);
    assert(sweep_middle && std::abs(sweep_middle->reference.velocity(2)-3)<1e-9);
    assert(sweep_middle->reference.position(0)==0 && sweep_middle->reference.position(1)==0);
    assert(!calibration.request(Event::CalibrateFriction).success);
    assert(calibration.request(Event::Idle).success && calibration.mode()==Mode::Hold);
    MotionTargets invalid=settings.targets; invalid.calibration_end_deg=300;
    assert(!calibration.request(Event::CalibrateFriction,&invalid).success && calibration.mode()==Mode::Hold);
    assert(calibration.request(Event::CalibrateFriction).success);
    assert(tick(3));
    assert(tick(14,Joints(0,0,30)) && calibration.mode()==Mode::Hold);
    assert(calibration.request(Event::MoveJoint).success);
    std::cout<<"friction calibration profile, bounds, interruption and endpoint checks passed\n";
    // Infer I from output minus reference velocity with P/D disabled. This
    // exercises real FSM transitions rather than only testing a reset predicate.
    {
    Settings continuity=settings;
    continuity.kp.setZero();
    continuity.ki.setConstant(.1);
    continuity.position_kd.setZero();
    continuity.takeover_sec=.005;
    continuity.max_velocity_deg_s.setConstant(1e6);
    continuity.max_acceleration_deg_s2.setConstant(1e9);
    const Joints home(120,-120,0), measured=home-Joints::Ones();
    continuity.targets.joint_position=home;
    continuity.targets.joint_duration=.05;
    ArmFsm integral_fsm(continuity);
    auto advance=[&](double t,const Joints& q) {
        auto stamp=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(t));
        integral_fsm.receive(q,Joints::Zero(),stamp,begin+stamp);
        return integral_fsm.step();
    };
    auto integral_of=[](const ControlOutput& o)->Joints {return o.velocity-o.reference.velocity;};
    assert(advance(0,home));
    assert(advance(.005,home));
    auto held=advance(.01,measured);
    assert(held && integral_of(*held).minCoeff()>.04);
    Joints old_integral=integral_of(*held);
    assert(integral_fsm.request(Event::MoveJoint).success);
    auto moving=advance(.015,measured);
    assert(moving && (integral_of(*moving)-old_integral).norm()<1e-8); // zero initial error
    old_integral=integral_of(*moving);
    assert(integral_fsm.request(Event::MoveJoint).success); // same-state replan
    auto replanned=advance(.02,measured);
    assert(replanned && (integral_of(*replanned)-old_integral).norm()<1e-8);
    auto before_hold=advance(.065,measured);
    assert(before_hold && integral_fsm.mode()==Mode::MovingJoint);
    old_integral=integral_of(*before_hold);
    auto after_hold=advance(.075,measured);
    assert(after_hold && integral_fsm.mode()==Mode::Hold);
    assert((integral_of(*after_hold)-(old_integral+Joints::Constant(.1))).norm()<1e-8);
    old_integral=integral_of(*after_hold);
    assert(integral_fsm.request(Event::MoveCartesian).success);
    auto cartesian=advance(.08,measured);
    assert(cartesian && (integral_of(*cartesian)-old_integral).norm()<1e-6);
    assert(integral_fsm.request(Event::Idle).success);
    old_integral=integral_of(*cartesian);
    auto idle=advance(.085,measured);
    assert(idle && (integral_of(*idle)-old_integral).norm()<1e-6);
    assert(integral_fsm.request(Event::CalibrateFriction).success);
    auto calibrating=advance(.09,measured);
    assert(calibrating && integral_of(*calibrating).norm()<1e-8);
    assert(integral_fsm.request(Event::Idle).success);
    auto after_calibration=advance(.095,measured);
    assert(after_calibration && integral_of(*after_calibration).norm()<1e-8);
    // Build integral again, then verify fault recovery starts clean.
    assert(advance(.1,measured-Joints::Ones()));
    assert(!advance(.105,Joints(182,0,0)));
    assert(integral_fsm.mode()==Mode::Fault);
    assert(!advance(.11,measured-Joints::Ones()));
    assert(integral_fsm.request(Event::ResetFault).success);
    auto recovered=advance(.115,measured-Joints::Ones());
    assert(recovered && integral_of(*recovered).norm()<1e-8);
    std::cout<<"PID continuity across HOLD, motion and replans; calibration/fault resets passed\n";
    }
    {
        PositionPid separated;
        auto run=[&](double error,double dt=.01) {
            return separated.update(error,0,3,2,.1,0,10,1000,0,dt,10);
        };
        assert(std::abs(run(5)-13.5)<1e-12); // P=10, I=.5, FF=3
        assert(std::abs(run(12)-27)<1e-12 && std::abs(separated.integral-.5)<1e-12);
        assert(std::abs(run(-12)+21)<1e-12 && std::abs(separated.integral-.5)<1e-12);
        assert(std::abs(run(12,0)-27)<1e-12); // No hidden I on a zero-dt tick.
        assert(std::abs(run(10)-24.5)<1e-12); // Boundary included, resume from .5.
        assert(std::abs(run(-10)+16.5)<1e-12 && std::abs(separated.integral-.5)<1e-12);
        for(int i=0;i<100;++i) run(10);
        assert(separated.integral==10);
        assert(std::abs(run(10.001)-(3+2*10.001))<1e-12 && separated.integral==10);
        assert(std::abs(run(-1)-(3-2+9.9))<1e-12); // Stored I survives, then unwinds.
        separated.update(1,0,0,0,0,0,10,1000,0,.01,10);
        assert(separated.integral==0); // Calibration/Ki=0 still clears I.

        Settings band_settings=settings;
        band_settings.kp.setZero();
        band_settings.ki.setConstant(.1);
        band_settings.takeover_sec=.005;
        band_settings.integral_separation_deg=Joints(.5,10,10);
        ArmFsm band_fsm(band_settings);
        auto band_tick=[&](double t,const Joints& q) {
            const auto stamp=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(t));
            band_fsm.receive(q,Joints::Zero(),stamp,begin+stamp);
            return band_fsm.step();
        };
        assert(band_tick(0,Joints::Zero()));
        assert(band_tick(.005,Joints::Zero()));
        auto outside=band_tick(.01,Joints(-1,-1,-11));
        assert(outside && (outside->velocity-Joints(0,.05,0)).norm()<1e-10);
        auto boundary=band_tick(.015,Joints(-1,-1,-10));
        assert(boundary && (boundary->velocity-Joints(0,.1,.5)).norm()<1e-10);
        std::cout<<"Integral separation: both signs, boundary, frozen memory, limits and independent FSM axes passed\n";
    }
}
