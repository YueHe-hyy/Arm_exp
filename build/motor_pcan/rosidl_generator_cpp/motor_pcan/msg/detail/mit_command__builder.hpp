// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from motor_pcan:msg/MitCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__BUILDER_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "motor_pcan/msg/detail/mit_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace motor_pcan
{

namespace msg
{

namespace builder
{

class Init_MitCommand_kd
{
public:
  explicit Init_MitCommand_kd(::motor_pcan::msg::MitCommand & msg)
  : msg_(msg)
  {}
  ::motor_pcan::msg::MitCommand kd(::motor_pcan::msg::MitCommand::_kd_type arg)
  {
    msg_.kd = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::msg::MitCommand msg_;
};

class Init_MitCommand_kp
{
public:
  explicit Init_MitCommand_kp(::motor_pcan::msg::MitCommand & msg)
  : msg_(msg)
  {}
  Init_MitCommand_kd kp(::motor_pcan::msg::MitCommand::_kp_type arg)
  {
    msg_.kp = std::move(arg);
    return Init_MitCommand_kd(msg_);
  }

private:
  ::motor_pcan::msg::MitCommand msg_;
};

class Init_MitCommand_torque
{
public:
  explicit Init_MitCommand_torque(::motor_pcan::msg::MitCommand & msg)
  : msg_(msg)
  {}
  Init_MitCommand_kp torque(::motor_pcan::msg::MitCommand::_torque_type arg)
  {
    msg_.torque = std::move(arg);
    return Init_MitCommand_kp(msg_);
  }

private:
  ::motor_pcan::msg::MitCommand msg_;
};

class Init_MitCommand_velocity
{
public:
  explicit Init_MitCommand_velocity(::motor_pcan::msg::MitCommand & msg)
  : msg_(msg)
  {}
  Init_MitCommand_torque velocity(::motor_pcan::msg::MitCommand::_velocity_type arg)
  {
    msg_.velocity = std::move(arg);
    return Init_MitCommand_torque(msg_);
  }

private:
  ::motor_pcan::msg::MitCommand msg_;
};

class Init_MitCommand_position
{
public:
  explicit Init_MitCommand_position(::motor_pcan::msg::MitCommand & msg)
  : msg_(msg)
  {}
  Init_MitCommand_velocity position(::motor_pcan::msg::MitCommand::_position_type arg)
  {
    msg_.position = std::move(arg);
    return Init_MitCommand_velocity(msg_);
  }

private:
  ::motor_pcan::msg::MitCommand msg_;
};

class Init_MitCommand_mode
{
public:
  Init_MitCommand_mode()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MitCommand_position mode(::motor_pcan::msg::MitCommand::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_MitCommand_position(msg_);
  }

private:
  ::motor_pcan::msg::MitCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::msg::MitCommand>()
{
  return motor_pcan::msg::builder::Init_MitCommand_mode();
}

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__BUILDER_HPP_
