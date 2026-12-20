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
  dji_axis_->Motor.PosTar=static_cast<float>(request.target_deg);
  dji_axis_->Motor.mode=MOTOR_POSITION;
  response.success=true;
  response.message="DJI position target accepted; hold until stop";
}
