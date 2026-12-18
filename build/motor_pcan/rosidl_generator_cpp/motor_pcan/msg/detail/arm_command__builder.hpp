// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__BUILDER_HPP_
#define MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "motor_pcan/msg/detail/arm_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace motor_pcan
{

namespace msg
{

namespace builder
{

class Init_ArmCommand_motor_kd
{
public:
  explicit Init_ArmCommand_motor_kd(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  ::motor_pcan::msg::ArmCommand motor_kd(::motor_pcan::msg::ArmCommand::_motor_kd_type arg)
  {
    msg_.motor_kd = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_joint_torque
{
public:
  explicit Init_ArmCommand_joint_torque(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_motor_kd joint_torque(::motor_pcan::msg::ArmCommand::_joint_torque_type arg)
  {
    msg_.joint_torque = std::move(arg);
    return Init_ArmCommand_motor_kd(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_joint_velocity
{
public:
  explicit Init_ArmCommand_joint_velocity(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_joint_torque joint_velocity(::motor_pcan::msg::ArmCommand::_joint_velocity_type arg)
  {
    msg_.joint_velocity = std::move(arg);
    return Init_ArmCommand_joint_torque(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_joint_angle
{
public:
  explicit Init_ArmCommand_joint_angle(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_joint_velocity joint_angle(::motor_pcan::msg::ArmCommand::_joint_angle_type arg)
  {
    msg_.joint_angle = std::move(arg);
    return Init_ArmCommand_joint_velocity(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_motor_name
{
public:
  explicit Init_ArmCommand_motor_name(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_joint_angle motor_name(::motor_pcan::msg::ArmCommand::_motor_name_type arg)
  {
    msg_.motor_name = std::move(arg);
    return Init_ArmCommand_joint_angle(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_stamp
{
public:
  explicit Init_ArmCommand_stamp(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_motor_name stamp(::motor_pcan::msg::ArmCommand::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_ArmCommand_motor_name(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_control_mode
{
public:
  explicit Init_ArmCommand_control_mode(::motor_pcan::msg::ArmCommand & msg)
  : msg_(msg)
  {}
  Init_ArmCommand_stamp control_mode(::motor_pcan::msg::ArmCommand::_control_mode_type arg)
  {
    msg_.control_mode = std::move(arg);
    return Init_ArmCommand_stamp(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

class Init_ArmCommand_enable_sequence
{
public:
  Init_ArmCommand_enable_sequence()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmCommand_control_mode enable_sequence(::motor_pcan::msg::ArmCommand::_enable_sequence_type arg)
  {
    msg_.enable_sequence = std::move(arg);
    return Init_ArmCommand_control_mode(msg_);
  }

private:
  ::motor_pcan::msg::ArmCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::msg::ArmCommand>()
{
  return motor_pcan::msg::builder::Init_ArmCommand_enable_sequence();
}

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__BUILDER_HPP_
