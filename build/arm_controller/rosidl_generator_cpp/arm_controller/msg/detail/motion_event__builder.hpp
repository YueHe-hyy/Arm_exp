// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from arm_controller:msg/MotionEvent.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__BUILDER_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "arm_controller/msg/detail/motion_event__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace arm_controller
{

namespace msg
{

namespace builder
{

class Init_MotionEvent_kd
{
public:
  explicit Init_MotionEvent_kd(::arm_controller::msg::MotionEvent & msg)
  : msg_(msg)
  {}
  ::arm_controller::msg::MotionEvent kd(::arm_controller::msg::MotionEvent::_kd_type arg)
  {
    msg_.kd = std::move(arg);
    return std::move(msg_);
  }

private:
  ::arm_controller::msg::MotionEvent msg_;
};

class Init_MotionEvent_kp
{
public:
  explicit Init_MotionEvent_kp(::arm_controller::msg::MotionEvent & msg)
  : msg_(msg)
  {}
  Init_MotionEvent_kd kp(::arm_controller::msg::MotionEvent::_kp_type arg)
  {
    msg_.kp = std::move(arg);
    return Init_MotionEvent_kd(msg_);
  }

private:
  ::arm_controller::msg::MotionEvent msg_;
};

class Init_MotionEvent_event
{
public:
  explicit Init_MotionEvent_event(::arm_controller::msg::MotionEvent & msg)
  : msg_(msg)
  {}
  Init_MotionEvent_kp event(::arm_controller::msg::MotionEvent::_event_type arg)
  {
    msg_.event = std::move(arg);
    return Init_MotionEvent_kp(msg_);
  }

private:
  ::arm_controller::msg::MotionEvent msg_;
};

class Init_MotionEvent_mode
{
public:
  explicit Init_MotionEvent_mode(::arm_controller::msg::MotionEvent & msg)
  : msg_(msg)
  {}
  Init_MotionEvent_event mode(::arm_controller::msg::MotionEvent::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_MotionEvent_event(msg_);
  }

private:
  ::arm_controller::msg::MotionEvent msg_;
};

class Init_MotionEvent_stamp
{
public:
  Init_MotionEvent_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MotionEvent_mode stamp(::arm_controller::msg::MotionEvent::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_MotionEvent_mode(msg_);
  }

private:
  ::arm_controller::msg::MotionEvent msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::arm_controller::msg::MotionEvent>()
{
  return arm_controller::msg::builder::Init_MotionEvent_stamp();
}

}  // namespace arm_controller

#endif  // ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__BUILDER_HPP_
