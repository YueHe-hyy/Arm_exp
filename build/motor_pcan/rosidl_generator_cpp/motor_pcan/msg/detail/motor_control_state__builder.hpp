// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__BUILDER_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "motor_pcan/msg/detail/motor_control_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace motor_pcan
{

namespace msg
{

namespace builder
{

class Init_MotorControlState_feedback_age_sec
{
public:
  explicit Init_MotorControlState_feedback_age_sec(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  ::motor_pcan::msg::MotorControlState feedback_age_sec(::motor_pcan::msg::MotorControlState::_feedback_age_sec_type arg)
  {
    msg_.feedback_age_sec = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_feedback_torque_nm
{
public:
  explicit Init_MotorControlState_feedback_torque_nm(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_feedback_age_sec feedback_torque_nm(::motor_pcan::msg::MotorControlState::_feedback_torque_nm_type arg)
  {
    msg_.feedback_torque_nm = std::move(arg);
    return Init_MotorControlState_feedback_age_sec(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_modeled_total_torque_nm
{
public:
  explicit Init_MotorControlState_modeled_total_torque_nm(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_feedback_torque_nm modeled_total_torque_nm(::motor_pcan::msg::MotorControlState::_modeled_total_torque_nm_type arg)
  {
    msg_.modeled_total_torque_nm = std::move(arg);
    return Init_MotorControlState_feedback_torque_nm(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_gravity_feedforward_nm
{
public:
  explicit Init_MotorControlState_gravity_feedforward_nm(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_modeled_total_torque_nm gravity_feedforward_nm(::motor_pcan::msg::MotorControlState::_gravity_feedforward_nm_type arg)
  {
    msg_.gravity_feedforward_nm = std::move(arg);
    return Init_MotorControlState_modeled_total_torque_nm(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_motor_kd
{
public:
  explicit Init_MotorControlState_motor_kd(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_gravity_feedforward_nm motor_kd(::motor_pcan::msg::MotorControlState::_motor_kd_type arg)
  {
    msg_.motor_kd = std::move(arg);
    return Init_MotorControlState_gravity_feedforward_nm(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_velocity_feedback_native
{
public:
  explicit Init_MotorControlState_velocity_feedback_native(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_motor_kd velocity_feedback_native(::motor_pcan::msg::MotorControlState::_velocity_feedback_native_type arg)
  {
    msg_.velocity_feedback_native = std::move(arg);
    return Init_MotorControlState_motor_kd(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_velocity_command_native
{
public:
  explicit Init_MotorControlState_velocity_command_native(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_velocity_feedback_native velocity_command_native(::motor_pcan::msg::MotorControlState::_velocity_command_native_type arg)
  {
    msg_.velocity_command_native = std::move(arg);
    return Init_MotorControlState_velocity_feedback_native(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_enable_sequence
{
public:
  explicit Init_MotorControlState_enable_sequence(::motor_pcan::msg::MotorControlState & msg)
  : msg_(msg)
  {}
  Init_MotorControlState_velocity_command_native enable_sequence(::motor_pcan::msg::MotorControlState::_enable_sequence_type arg)
  {
    msg_.enable_sequence = std::move(arg);
    return Init_MotorControlState_velocity_command_native(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

class Init_MotorControlState_stamp
{
public:
  Init_MotorControlState_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MotorControlState_enable_sequence stamp(::motor_pcan::msg::MotorControlState::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_MotorControlState_enable_sequence(msg_);
  }

private:
  ::motor_pcan::msg::MotorControlState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::msg::MotorControlState>()
{
  return motor_pcan::msg::builder::Init_MotorControlState_stamp();
}

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__BUILDER_HPP_
