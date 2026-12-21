"""Exercise the real motor command callback with transport/ROS stubs."""
from pathlib import Path
import subprocess
import sys
import tempfile
ROOT = Path(__file__).resolve().parents[1]
s = (ROOT/'src/motor_pcan/src/ros/motor_node.cpp').read_text(encoding='utf-8-sig')
a = s.index('void MotorNode::command_callback(')
b = s.index('\nbool MotorNode::feedback_fresh()', a)
callback = s[a:b]
prefix = r'''
#include "motor_pcan/motor/velocity_gravity.hpp"
#include <cassert>
#include <chrono>
#include <memory>
#include <mutex>
#include <optional>
#include <vector>
#include <cstdint>
#define RCLCPP_ERROR(...) ((void)0)
#define RCLCPP_ERROR_THROTTLE(...) ((void)0)
namespace rclcpp {
struct Time { double t; Time(double v):t(v){} Time operator-(Time b)const{return Time(t-b.t);}double seconds()const{return t;} };
}
struct ArmCommand {
 static constexpr uint8_t VELOCITY_GRAVITY=1,PURE_TORQUE=2;
 uint8_t control_mode=1;uint64_t enable_sequence=1;double stamp=1,friction_scale=1;bool friction_allowed=true;
 std::array<double,3> joint_velocity{},joint_torque{},motor_kd{5,5,.2},reference_joint_velocity{10,10,10};
};
namespace motor_pcan::msg {
struct MotorControlState {
 rclcpp::Time stamp{0};uint64_t enable_sequence=0;
 std::array<double,3> velocity_command_native{},velocity_feedback_native{},motor_kd{},gravity_feedforward_nm{},friction_feedforward_nm{},total_feedforward_nm{},feedback_torque_nm{},modeled_total_torque_nm{},feedback_age_sec{};
};
}
struct Big {double Pos=0,W=0,T=0,K_P=0,K_W=0,rx_Pos=0,rx_W=0,rx_T=0;};
struct Other {struct State {double position=0,velocity=0,torque=0;} state;};
struct Sent {double velocity,kd,torque;};
std::vector<Sent> sends;
bool DamiaoMotor_Transmit(Big* b){assert(b->K_P==0);sends.push_back({b->W,b->K_W,b->T});return true;}
bool HTDWMotor_TransmitVelocityGravity(Other*,double,double v,double kd,double t){sends.push_back({v,kd,t});return true;}
bool AKMotor_TransmitVelocityGravity(Other*,double v,double kd,double t){sends.push_back({v,kd,t});return true;}
struct Publisher {motor_pcan::msg::MotorControlState latest;void publish(const motor_pcan::msg::MotorControlState& s){latest=s;}};
struct Calibration {struct Axis {double joint_deg_per_motor_unit;};Axis big{-57.32},small{286.15};double big_to_small_ratio=.7948;};
class MotorNode {public:
 using SteadyClock=std::chrono::steady_clock;
 double command_timeout_sec_=.1,damiao_big_joint_torque_limit_=6,htdw_small_joint_torque_limit_=3,cubemars_wrist_joint_torque_limit_=3;
 Big damiao_big_joint;Other htdw_small_joint,cubemars_wrist_joint;
 std::mutex damiao_mutex_,htdw_mutex_,cubemars_mutex_;
 bool calibration_mode_=false,stop_retry_pending_=false,tx_failed_=false;int disabled=0;uint64_t enable_sequence_=1;
 std::optional<SteadyClock::time_point> last_command_=SteadyClock::now()-std::chrono::milliseconds(10);
 std::array<SteadyClock::time_point,3> last_feedback_{SteadyClock::now(),SteadyClock::now(),SteadyClock::now()};
 std::array<motor_control::FrictionFeedforward,3> friction_;
 std::array<motor_control::FrictionSettings,3> friction_settings_;
 std::shared_ptr<Publisher> motor_control_publisher_=std::make_shared<Publisher>();
 bool startup_feedback_ready(){return true;}bool feedback_fresh(){return true;}
 void disable_motors(){++disabled;}
 rclcpp::Time now(){return rclcpp::Time(1);}
 struct Param {double as_double(){return 57.32;}};Param get_parameter(const char*){return {};}
 void command_callback(const ArmCommand&);
};
Calibration readBigSmallCalibration(MotorNode&){return {};}
'''
main=r'''
int main(){
 MotorNode n;
 for(auto& f:n.friction_settings_) f={true,.05,.01,.05,100};
 ArmCommand c;c.control_mode=ArmCommand::PURE_TORQUE;c.motor_kd={0,0,0};c.joint_torque={-10,.4,.2};
 n.command_callback(c);assert(n.disabled==0 && sends.size()==3);
 const motor_control::Mapping mapping{-57.32,286.15,57.32,.7948};
 const auto mapped=mapping.torque(c.joint_torque);
 for(int i=0;i<3;++i){
  assert(sends[i].kd==0 && sends[i].velocity==0);
  const double expected=mapped[i]+n.friction_[i].torque_nm;
  assert(std::abs(sends[i].torque-expected)<2e-6);
  assert(std::abs(n.motor_control_publisher_->latest.modeled_total_torque_nm[i]-expected)<1e-9);
 }
 assert(sends[0].torque>6); // Complete dynamics torque is not the PD gravity-only cap.
 sends.clear();c.joint_velocity[2]=1;n.command_callback(c);assert(n.disabled==1 && sends.empty());
 c.joint_velocity[2]=0;c.motor_kd[2]=.2;n.command_callback(c);assert(n.disabled==2 && sends.empty());
 c.motor_kd={5,5,.2};c.control_mode=ArmCommand::VELOCITY_GRAVITY;
 n.command_callback(c);assert(sends.size()==3 && n.disabled==2);
 assert(sends[0].kd==5 && std::abs(sends[0].torque)<=6);
 sends.clear();c.control_mode=99;n.command_callback(c);assert(n.disabled==3 && sends.empty());
 c.control_mode=ArmCommand::PURE_TORQUE;c.motor_kd={0,0,0};c.enable_sequence=2;
 n.command_callback(c);assert(sends.empty());
 c.enable_sequence=1;c.stamp=.5;n.command_callback(c);assert(n.disabled==4 && sends.empty());
}
'''
with tempfile.TemporaryDirectory(prefix='arm-command-check-') as tmp:
    cpp=Path(tmp)/'check.cpp';exe=Path(tmp)/('check.exe' if sys.platform=='win32' else 'check')
    cpp.write_text(prefix+callback+main,encoding='utf-8')
    subprocess.run([*(sys.argv[1:] or ['c++']),'-std=c++17','-pthread','-I'+str(ROOT/'src/motor_pcan/include'),str(cpp),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
print('Motor callback pure-torque/PD routing, mapping, friction, zero gains and stale/session rejection passed')
