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
  if (request.target_deg<dji_settings_.min_deg || request.target_deg>dji_settings_.max_deg) {
    response.success=false;
    response.message="DJI target is outside the configured position range";
    return;
  }
  dji_axis_->Motor.PosTar=static_cast<float>(request.target_deg);
  dji_axis_->Motor.mode=MOTOR_POSITION;
  Pid_ResetState(&dji_axis_->PID.PosPID,dji_axis_->Motor.PosMea);
  Pid_ResetState(&dji_axis_->PID.SpeedPID,dji_axis_->Motor.SpeedMea);
  dji_sending_=true;
  response.success=true;
  response.message="DJI position target accepted; hold until stop";
}

bool MotorNode::dji_stop_locked()
{
  if (!dji_axis_) return true;
  dji_axis_->Motor.mode=MOTOR_IDLE;
  dji_axis_->Motor.CurTar=0;
  Pid_ResetState(&dji_axis_->PID.PosPID,dji_axis_->Motor.PosMea);
  Pid_ResetState(&dji_axis_->PID.SpeedPID,dji_axis_->Motor.SpeedMea);
  if (!dji_sending_) return true;
  const std::array<uint8_t,8> data{};
  const bool success=write_frame(motor_control::DjiPositionSettings::command_id,data.data(),data.size());
  if (success) {
    dji_sending_=false;
  }
  return success;
}
