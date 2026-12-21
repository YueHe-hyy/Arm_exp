#include "arm_controller/arm_fsm.hpp"
#include "motor_pcan/motor/velocity_gravity.hpp"
#include <cassert>
#include <iostream>
using namespace arm_controller;
constexpr double rad=3.14159265358979323846/180;
Eigen::Matrix3d matrix(const Joints& q,const DynamicsModel& m) {
 auto g=inverseDynamics(q,Joints::Zero(),Joints::Zero(),m);
 Eigen::Matrix3d M;
 for(int i=0;i<3;++i) { Joints a=Joints::Zero();a(i)=1/rad;M.col(i)=inverseDynamics(q,Joints::Zero(),a,m)-g; }
 return M;
}
int main() {
 DynamicsModel model;
 for(const auto& q:{Joints(90,-120,20),Joints(120,-90,40),Joints(105,-105,0)}) {
  auto g=inverseDynamics(q,Joints::Zero(),Joints::Zero(),model);
  assert((g-gravityTorque(q,model.gravity)).norm()<1e-12);
  auto M=matrix(q,model);
  assert((M-M.transpose()).norm()<1e-12);
  assert(Eigen::SelfAdjointEigenSolver<Eigen::Matrix3d>(M).eigenvalues().minCoeff()>0);
  Joints v(12,-8,15),a(-20,30,-10);
  Joints cv=inverseDynamics(q,v,Joints::Zero(),model)-g;
  assert((inverseDynamics(q,v,a,model)-g-cv-M*(a*rad)).norm()<1e-12);
  const double h=1e-5;
  Eigen::Matrix3d dM=(matrix(q+h*v,model)-matrix(q-h*v,model))/(2*h);
  assert(std::abs((v*rad).dot(cv)-.5*(v*rad).dot(dM*(v*rad)))<1e-8);
 }
 Settings settings;
 settings.joint_limits={Joints(0,-145,-125),Joints(135,145,125)};
 settings.targets.joint_position=Joints(105,-105,20);settings.targets.joint_duration=3;
 settings.targets.cartesian={.3,-.18,-90,.2,.8,.5};
 settings.targets.calibration_axis=2;settings.targets.calibration_end_deg=30;
 settings.targets.calibration_speed_deg_s=3;settings.targets.calibration_ramp_sec=1;
 settings.kd=Joints(5,5,.2);settings.takeover_sec=.1;
 Settings ds=settings;ds.use_dynamics=true;
 ArmFsm vf(settings),df(ds);
 auto tick=[&](ArmFsm& f,double t){auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(t));f.receive(Joints(105,-105,20),Joints::Zero(),ns,TimePoint{}+ns);return f.step();};
 auto start=tick(df,0);assert(start && start->torque.norm()==0 && start->velocity.norm()==0);
 auto half=tick(df,.05);assert(half && (half->torque-.5*gravityTorque(Joints(105,-105,20),ds.dynamics.gravity)).norm()<1e-12);
 tick(vf,0);tick(df,.1);tick(vf,.1);
 assert(df.request(Event::CalibrateFriction).success && vf.request(Event::CalibrateFriction).success);
 for(double t=.105;t<1;t+=.005) {
  auto x=tick(df,t),y=tick(vf,t);assert(x && y);
  assert((x->velocity-y->velocity).norm()<1e-12 && (x->torque-y->torque).norm()<1e-12);
 }
 // Dynamics uses torque directly, even if the velocity-controller limits are tiny.
 Settings limited=ds;limited.max_velocity_deg_s.setConstant(.001);
 limited.max_acceleration_deg_s2.setConstant(.001);limited.takeover_sec=.005;
 ArmFsm lf(limited);
 auto limit_tick=[&](double t,const Joints& q){auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(t));lf.receive(q,Joints::Zero(),ns,TimePoint{}+ns);return lf.step();};
 limit_tick(0,Joints(105,-105,20));
 const Joints q(100,-100,10),goal(105,-105,20);
 auto output=limit_tick(.005,q);assert(output && output->pure_torque);
 assert(output->damping.norm()==0 && output->velocity.norm()==0);
 const Joints u=limited.dynamics_kp.cwiseProduct(goal-q);
 assert((output->torque-inverseDynamics(q,Joints::Zero(),u,limited.dynamics)).norm()<1e-12);
 assert(std::abs(output->torque(2)-gravityTorque(q,limited.dynamics.gravity)(2))>1e-3);
 // Ordinary HOLD/MOVE transitions retain histories; calibration explicitly returns PD mode.
 assert(!vf.step()->pure_torque);
 assert(!df.step()->pure_torque);
 std::cout<<"Dynamics gravity, SPD, acceleration linearity, energy, pure torque, zero native gains, takeover and calibration checks passed\n";
}

