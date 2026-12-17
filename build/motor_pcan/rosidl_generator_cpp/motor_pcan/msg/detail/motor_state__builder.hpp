// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from motor_pcan:msg/MotorState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__BUILDER_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "motor_pcan/msg/detail/motor_state__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace motor_pcan
{

namespace msg
{

namespace builder
{

class Init_MotorState_coil_temperature
{
public:
  explicit Init_MotorState_coil_temperature(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  ::motor_pcan::msg::MotorState coil_temperature(::motor_pcan::msg::MotorState::_coil_temperature_type arg)
  {
    msg_.coil_temperature = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_mos_temperature
{
public:
  explicit Init_MotorState_mos_temperature(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_coil_temperature mos_temperature(::motor_pcan::msg::MotorState::_mos_temperature_type arg)
  {
    msg_.mos_temperature = std::move(arg);
    return Init_MotorState_coil_temperature(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_torque
{
public:
  explicit Init_MotorState_torque(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_mos_temperature torque(::motor_pcan::msg::MotorState::_torque_type arg)
  {
    msg_.torque = std::move(arg);
    return Init_MotorState_mos_temperature(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_velocity
{
public:
  explicit Init_MotorState_velocity(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_torque velocity(::motor_pcan::msg::MotorState::_velocity_type arg)
  {
    msg_.velocity = std::move(arg);
    return Init_MotorState_torque(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_position
{
public:
  explicit Init_MotorState_position(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_velocity position(::motor_pcan::msg::MotorState::_position_type arg)
  {
    msg_.position = std::move(arg);
    return Init_MotorState_velocity(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_drive_state
{
public:
  explicit Init_MotorState_drive_state(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_position drive_state(::motor_pcan::msg::MotorState::_drive_state_type arg)
  {
    msg_.drive_state = std::move(arg);
    return Init_MotorState_position(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_enabled
{
public:
  explicit Init_MotorState_enabled(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_drive_state enabled(::motor_pcan::msg::MotorState::_enabled_type arg)
  {
    msg_.enabled = std::move(arg);
    return Init_MotorState_drive_state(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_online
{
public:
  explicit Init_MotorState_online(::motor_pcan::msg::MotorState & msg)
  : msg_(msg)
  {}
  Init_MotorState_enabled online(::motor_pcan::msg::MotorState::_online_type arg)
  {
    msg_.online = std::move(arg);
    return Init_MotorState_enabled(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

class Init_MotorState_stamp
{
public:
  Init_MotorState_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MotorState_online stamp(::motor_pcan::msg::MotorState::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_MotorState_online(msg_);
  }

private:
  ::motor_pcan::msg::MotorState msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::msg::MotorState>()
{
  return motor_pcan::msg::builder::Init_MotorState_stamp();
}

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__BUILDER_HPP_
