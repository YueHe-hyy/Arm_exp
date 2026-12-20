"""Compile actual cache/control and publisher-loop bodies without a ROS installation."""
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def function(path, name):
    text = path.read_text(encoding="utf-8-sig")
    start = text.index("void " + name + "(")
    opening = text.index("{", start)
    depth = 1
    end = opening + 1
    while depth:
        depth += (text[end] == "{") - (text[end] == "}")
        end += 1
    return text[start:end]


prefix = r'''
#include <array>
#include <optional>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <thread>
#include <memory>
#include <vector>
#include <cassert>
#include <cmath>
#include <cstdint>
namespace rclcpp {
struct Time { int64_t n=0; Time()=default; Time(int64_t v):n(v){}
 int64_t nanoseconds()const{return n;} double seconds()const{return n/1e9;}
 Time operator-(const Time& t)const{return Time(n-t.n);} bool operator<(const Time& t)const{return n<t.n;}
}; }
namespace motor_pcan::msg {
struct AxisFeedback {rclcpp::Time stamp;uint64_t enable_sequence=1;uint8_t axis=0;
 double angle_deg=0,velocity_deg_s=0,big_to_small_ratio=.7948;};
struct ArmState {rclcpp::Time stamp;uint64_t enable_sequence=0;
 std::array<double,3> joint_angle{},joint_velocity{};
 std::array<rclcpp::Time,3> feedback_stamp{};std::array<int64_t,3> feedback_tick{};};
}
template<class T> struct Publisher {
 std::vector<T> messages;std::vector<std::thread::id> threads;
 void publish(const T& t){messages.push_back(t);threads.push_back(std::this_thread::get_id());}
};
class ArmController {public:
 std::mutex feedback_mutex_;
 std::array<std::optional<motor_pcan::msg::AxisFeedback>,3> axis_feedback_{};
 std::optional<uint64_t> cached_sequence_;std::optional<int64_t> feedback_epoch_ns_;
 int64_t control_period_ns_=5000000;double axis_feedback_timeout_=.1;
 std::shared_ptr<Publisher<motor_pcan::msg::ArmState>> state_publisher_=std::make_shared<Publisher<motor_pcan::msg::ArmState>>();
 int64_t clock_ns=0;int calls=0;rclcpp::Time now(){return rclcpp::Time(clock_ns);}
 void onRobotState(const motor_pcan::msg::ArmState&){++calls;}
 void onAxisFeedback(const motor_pcan::msg::AxisFeedback&);
 void onControlTick();
};
class MotorNode {public:
 std::atomic_bool receiving_{true};std::mutex feedback_publish_mutex_;
 std::condition_variable feedback_publish_cv_;
 std::array<std::optional<motor_pcan::msg::AxisFeedback>,3> pending_feedback_{};
 std::shared_ptr<Publisher<motor_pcan::msg::AxisFeedback>> arm_state_publisher_=std::make_shared<Publisher<motor_pcan::msg::AxisFeedback>>();
 void publish_feedback();
};
'''

main = r'''
int main(){
 ArmController c;
 auto send=[&](int axis,int64_t stamp,double angle,uint64_t session=1){
  motor_pcan::msg::AxisFeedback m;m.axis=axis;m.stamp=stamp;m.angle_deg=angle;
  m.enable_sequence=session;c.onAxisFeedback(m);
 };
 send(0,0,135);c.onControlTick();assert(c.calls==0);
 send(1,2000000,-145);send(2,4000000,125);
 c.clock_ns=5000000;c.onControlTick();assert(c.calls==1);
 auto s=c.state_publisher_->messages.back();
 assert(s.feedback_tick[1]==0 && s.feedback_tick[2]==1);
 assert(s.feedback_stamp[1].nanoseconds()==2000000);
 assert(s.feedback_stamp[2].nanoseconds()==4000000);
 c.clock_ns=10000000;c.onControlTick();assert(c.calls==2); // no new CAN frame required
 send(0,11000000,120);c.clock_ns=15000000;c.onControlTick();
 assert(c.calls==3);assert(std::abs(c.state_publisher_->messages.back().joint_angle[1]-(-145+.7948*15))<1e-8);
 send(0,10000000,99);assert(c.axis_feedback_[0]->angle_deg==120); // old frame
 c.clock_ns=103000001;c.onControlTick();assert(c.calls==3); // stale individual axis
 send(0,104000000,135,2);c.clock_ns=105000000;c.onControlTick();assert(c.calls==3);
 send(1,104000000,-145,1);assert(!c.axis_feedback_[1]); // old enable session
 send(1,104000000,-145,2);send(2,104000000,125,2);c.onControlTick();assert(c.calls==4);
 send(2,110000000,125,2);c.onControlTick();assert(c.calls==4); // future timestamp
 MotorNode n;
 motor_pcan::msg::AxisFeedback m;m.axis=1;m.angle_deg=1;
 n.pending_feedback_[1]=m;m.angle_deg=2;n.pending_feedback_[1]=m; // newest pending sample
 const auto caller=std::this_thread::get_id();
 std::thread publisher([&]{n.publish_feedback();});
 // Acquire/release the pending mutex until the worker has consumed its slot.
 for(;;){std::unique_lock<std::mutex> lock(n.feedback_publish_mutex_);
  if(!n.pending_feedback_[1])break;lock.unlock();std::this_thread::yield();}
 n.receiving_=false;n.feedback_publish_cv_.notify_all();publisher.join();
 assert(n.arm_state_publisher_->messages.size()==1);
 assert(n.arm_state_publisher_->messages[0].angle_deg==2);
 assert(n.arm_state_publisher_->threads[0]!=caller);
}
'''

controller = ROOT / "src/arm_controller/src/ros/controller_node.cpp"
driver = ROOT / "src/motor_pcan/src/ros/motor_node.cpp"
source = prefix + function(controller, "ArmController::onAxisFeedback")
source += function(controller, "ArmController::onControlTick")
source += function(driver, "MotorNode::publish_feedback") + main
with tempfile.TemporaryDirectory(prefix="arm-feedback-check-") as tmp:
    cpp = Path(tmp) / "check.cpp"
    exe = Path(tmp) / ("check.exe" if sys.platform == "win32" else "check")
    cpp.write_text(source, encoding="utf-8")
    compiler = sys.argv[1:] or ["c++"]
    subprocess.run([*compiler, "-std=c++17", "-pthread", str(cpp), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
print("Feedback timing, stale/session rejection, coupling and separate publisher thread passed")
