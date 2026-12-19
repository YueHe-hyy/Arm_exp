#include "motor_pcan/ros/motor_node.hpp"

void MotorNode::dji_move(const motor_pcan::srv::DjiMove::Request& request,
                         motor_pcan::srv::DjiMove::Response& response)
{
  std::lock_guard<std::mutex> lock(dji_mutex_);
  if (!dji_axis_) {
    response.success=false;
    response.message="M2006 ID5 disabled in startup configuration; no CAN frame sent";
    return;
  }
  const double now_sec=std::chrono::duration<double>(SteadyClock::now().time_since_epoch()).count();
  if (!dji_axis_->move(request.target_deg,now_sec)) {
    response.success=false;
    response.message="DJI target rejected: invalid target, stale feedback, or lost encoder tracking";
    return;
  }
  dji_last_tick_=SteadyClock::now();
  dji_sending_=true;
  response.success=true;
  response.message="DJI position target accepted; hold until stop";
}

bool MotorNode::dji_stop_locked()
{
  if (!dji_axis_) return true;
  dji_axis_->stop();
  if (!dji_sending_) return true;
  const auto data=motor_control::DjiPositionAxis::pack(0);
  const bool success=write_frame(motor_control::DjiPositionAxis::command_id,data.data(),data.size());
  if (success) {
    dji_sending_=false;
    dji_last_tick_.reset();
  }
  return success;
}
