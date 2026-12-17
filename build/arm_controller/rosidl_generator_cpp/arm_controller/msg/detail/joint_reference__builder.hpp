// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from arm_controller:msg/JointReference.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__BUILDER_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "arm_controller/msg/detail/joint_reference__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace arm_controller
{

namespace msg
{

namespace builder
{

class Init_JointReference_joint_acceleration
{
public:
  explicit Init_JointReference_joint_acceleration(::arm_controller::msg::JointReference & msg)
  : msg_(msg)
  {}
  ::arm_controller::msg::JointReference joint_acceleration(::arm_controller::msg::JointReference::_joint_acceleration_type arg)
  {
    msg_.joint_acceleration = std::move(arg);
    return std::move(msg_);
  }

private:
  ::arm_controller::msg::JointReference msg_;
};

class Init_JointReference_joint_velocity
{
public:
  explicit Init_JointReference_joint_velocity(::arm_controller::msg::JointReference & msg)
  : msg_(msg)
  {}
  Init_JointReference_joint_acceleration joint_velocity(::arm_controller::msg::JointReference::_joint_velocity_type arg)
  {
    msg_.joint_velocity = std::move(arg);
    return Init_JointReference_joint_acceleration(msg_);
  }

private:
  ::arm_controller::msg::JointReference msg_;
};

class Init_JointReference_joint_angle
{
public:
  explicit Init_JointReference_joint_angle(::arm_controller::msg::JointReference & msg)
  : msg_(msg)
  {}
  Init_JointReference_joint_velocity joint_angle(::arm_controller::msg::JointReference::_joint_angle_type arg)
  {
    msg_.joint_angle = std::move(arg);
    return Init_JointReference_joint_velocity(msg_);
  }

private:
  ::arm_controller::msg::JointReference msg_;
};

class Init_JointReference_stamp
{
public:
  Init_JointReference_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_JointReference_joint_angle stamp(::arm_controller::msg::JointReference::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_JointReference_joint_angle(msg_);
  }

private:
  ::arm_controller::msg::JointReference msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::arm_controller::msg::JointReference>()
{
  return arm_controller::msg::builder::Init_JointReference_stamp();
}

}  // namespace arm_controller

#endif  // ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__BUILDER_HPP_
