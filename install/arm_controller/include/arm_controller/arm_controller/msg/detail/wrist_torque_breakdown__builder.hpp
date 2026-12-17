// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__BUILDER_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "arm_controller/msg/detail/wrist_torque_breakdown__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace arm_controller
{

namespace msg
{

namespace builder
{

class Init_WristTorqueBreakdown_controller_command
{
public:
  explicit Init_WristTorqueBreakdown_controller_command(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  ::arm_controller::msg::WristTorqueBreakdown controller_command(::arm_controller::msg::WristTorqueBreakdown::_controller_command_type arg)
  {
    msg_.controller_command = std::move(arg);
    return std::move(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_fsm_compensation
{
public:
  explicit Init_WristTorqueBreakdown_fsm_compensation(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_controller_command fsm_compensation(::arm_controller::msg::WristTorqueBreakdown::_fsm_compensation_type arg)
  {
    msg_.fsm_compensation = std::move(arg);
    return Init_WristTorqueBreakdown_controller_command(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_after_controller_limit
{
public:
  explicit Init_WristTorqueBreakdown_after_controller_limit(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_fsm_compensation after_controller_limit(::arm_controller::msg::WristTorqueBreakdown::_after_controller_limit_type arg)
  {
    msg_.after_controller_limit = std::move(arg);
    return Init_WristTorqueBreakdown_fsm_compensation(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_before_controller_limit
{
public:
  explicit Init_WristTorqueBreakdown_before_controller_limit(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_after_controller_limit before_controller_limit(::arm_controller::msg::WristTorqueBreakdown::_before_controller_limit_type arg)
  {
    msg_.before_controller_limit = std::move(arg);
    return Init_WristTorqueBreakdown_after_controller_limit(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_other_compensation
{
public:
  explicit Init_WristTorqueBreakdown_other_compensation(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_before_controller_limit other_compensation(::arm_controller::msg::WristTorqueBreakdown::_other_compensation_type arg)
  {
    msg_.other_compensation = std::move(arg);
    return Init_WristTorqueBreakdown_before_controller_limit(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_gravity
{
public:
  explicit Init_WristTorqueBreakdown_gravity(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_other_compensation gravity(::arm_controller::msg::WristTorqueBreakdown::_gravity_type arg)
  {
    msg_.gravity = std::move(arg);
    return Init_WristTorqueBreakdown_other_compensation(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_coriolis
{
public:
  explicit Init_WristTorqueBreakdown_coriolis(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_gravity coriolis(::arm_controller::msg::WristTorqueBreakdown::_coriolis_type arg)
  {
    msg_.coriolis = std::move(arg);
    return Init_WristTorqueBreakdown_gravity(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_m33_u3
{
public:
  explicit Init_WristTorqueBreakdown_m33_u3(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_coriolis m33_u3(::arm_controller::msg::WristTorqueBreakdown::_m33_u3_type arg)
  {
    msg_.m33_u3 = std::move(arg);
    return Init_WristTorqueBreakdown_coriolis(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_m32_u2
{
public:
  explicit Init_WristTorqueBreakdown_m32_u2(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_m33_u3 m32_u2(::arm_controller::msg::WristTorqueBreakdown::_m32_u2_type arg)
  {
    msg_.m32_u2 = std::move(arg);
    return Init_WristTorqueBreakdown_m33_u3(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_m31_u1
{
public:
  explicit Init_WristTorqueBreakdown_m31_u1(::arm_controller::msg::WristTorqueBreakdown & msg)
  : msg_(msg)
  {}
  Init_WristTorqueBreakdown_m32_u2 m31_u1(::arm_controller::msg::WristTorqueBreakdown::_m31_u1_type arg)
  {
    msg_.m31_u1 = std::move(arg);
    return Init_WristTorqueBreakdown_m32_u2(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

class Init_WristTorqueBreakdown_stamp
{
public:
  Init_WristTorqueBreakdown_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_WristTorqueBreakdown_m31_u1 stamp(::arm_controller::msg::WristTorqueBreakdown::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_WristTorqueBreakdown_m31_u1(msg_);
  }

private:
  ::arm_controller::msg::WristTorqueBreakdown msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::arm_controller::msg::WristTorqueBreakdown>()
{
  return arm_controller::msg::builder::Init_WristTorqueBreakdown_stamp();
}

}  // namespace arm_controller

#endif  // ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__BUILDER_HPP_
