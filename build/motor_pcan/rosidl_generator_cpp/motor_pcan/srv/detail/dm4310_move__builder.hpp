// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from motor_pcan:srv/Dm4310Move.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__BUILDER_HPP_
#define MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "motor_pcan/srv/detail/dm4310_move__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace motor_pcan
{

namespace srv
{

namespace builder
{

class Init_Dm4310Move_Request_kd
{
public:
  explicit Init_Dm4310Move_Request_kd(::motor_pcan::srv::Dm4310Move_Request & msg)
  : msg_(msg)
  {}
  ::motor_pcan::srv::Dm4310Move_Request kd(::motor_pcan::srv::Dm4310Move_Request::_kd_type arg)
  {
    msg_.kd = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::srv::Dm4310Move_Request msg_;
};

class Init_Dm4310Move_Request_kp
{
public:
  explicit Init_Dm4310Move_Request_kp(::motor_pcan::srv::Dm4310Move_Request & msg)
  : msg_(msg)
  {}
  Init_Dm4310Move_Request_kd kp(::motor_pcan::srv::Dm4310Move_Request::_kp_type arg)
  {
    msg_.kp = std::move(arg);
    return Init_Dm4310Move_Request_kd(msg_);
  }

private:
  ::motor_pcan::srv::Dm4310Move_Request msg_;
};

class Init_Dm4310Move_Request_override_gains
{
public:
  explicit Init_Dm4310Move_Request_override_gains(::motor_pcan::srv::Dm4310Move_Request & msg)
  : msg_(msg)
  {}
  Init_Dm4310Move_Request_kp override_gains(::motor_pcan::srv::Dm4310Move_Request::_override_gains_type arg)
  {
    msg_.override_gains = std::move(arg);
    return Init_Dm4310Move_Request_kp(msg_);
  }

private:
  ::motor_pcan::srv::Dm4310Move_Request msg_;
};

class Init_Dm4310Move_Request_target_deg
{
public:
  Init_Dm4310Move_Request_target_deg()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Dm4310Move_Request_override_gains target_deg(::motor_pcan::srv::Dm4310Move_Request::_target_deg_type arg)
  {
    msg_.target_deg = std::move(arg);
    return Init_Dm4310Move_Request_override_gains(msg_);
  }

private:
  ::motor_pcan::srv::Dm4310Move_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::srv::Dm4310Move_Request>()
{
  return motor_pcan::srv::builder::Init_Dm4310Move_Request_target_deg();
}

}  // namespace motor_pcan


namespace motor_pcan
{

namespace srv
{

namespace builder
{

class Init_Dm4310Move_Response_message
{
public:
  explicit Init_Dm4310Move_Response_message(::motor_pcan::srv::Dm4310Move_Response & msg)
  : msg_(msg)
  {}
  ::motor_pcan::srv::Dm4310Move_Response message(::motor_pcan::srv::Dm4310Move_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::motor_pcan::srv::Dm4310Move_Response msg_;
};

class Init_Dm4310Move_Response_success
{
public:
  Init_Dm4310Move_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Dm4310Move_Response_message success(::motor_pcan::srv::Dm4310Move_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_Dm4310Move_Response_message(msg_);
  }

private:
  ::motor_pcan::srv::Dm4310Move_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::motor_pcan::srv::Dm4310Move_Response>()
{
  return motor_pcan::srv::builder::Init_Dm4310Move_Response_success();
}

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__BUILDER_HPP_
