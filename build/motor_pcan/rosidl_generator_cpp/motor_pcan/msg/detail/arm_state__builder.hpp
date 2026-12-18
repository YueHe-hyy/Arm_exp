// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from motor_pcan:msg/ArmState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_STATE__BUILDER_HPP_
#define MOTOR_PCAN__MSG__DETAIL__ARM_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "motor_pcan/msg/detail/arm_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace motor_pcan
{

namespace msg
{

namespace builder
{

class Init_ArmState_enable_sequence
{
public:
  explicit Init_ArmState_enable_sequence(::motor_pcan::msg::ArmState & msg)
  : msg_(msg)
  {}
  ::motor_pcan::msg::ArmState enable_sequence(::motor_pcan::msg::ArmState::_enable_sequence_type arg)
  {
    msg_.enable_sequence = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::msg::ArmState msg_;
};

class Init_ArmState_joint_velocity
{
public:
  explicit Init_ArmState_joint_velocity(::motor_pcan::msg::ArmState & msg)
  : msg_(msg)
  {}
  Init_ArmState_enable_sequence joint_velocity(::motor_pcan::msg::ArmState::_joint_velocity_type arg)
  {
    msg_.joint_velocity = std::move(arg);
    return Init_ArmState_enable_sequence(msg_);
  }

private:
  ::motor_pcan::msg::ArmState msg_;
};

class Init_ArmState_joint_angle
{
public:
  explicit Init_ArmState_joint_angle(::motor_pcan::msg::ArmState & msg)
  : msg_(msg)
  {}
  Init_ArmState_joint_velocity joint_angle(::motor_pcan::msg::ArmState::_joint_angle_type arg)
  {
    msg_.joint_angle = std::move(arg);
    return Init_ArmState_joint_velocity(msg_);
  }

private:
  ::motor_pcan::msg::ArmState msg_;
};

class Init_ArmState_stamp
{
public:
  Init_ArmState_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_ArmState_joint_angle stamp(::motor_pcan::msg::ArmState::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_ArmState_joint_angle(msg_);
  }

private:
  ::motor_pcan::msg::ArmState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::msg::ArmState>()
{
  return motor_pcan::msg::builder::Init_ArmState_stamp();
}

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_STATE__BUILDER_HPP_
