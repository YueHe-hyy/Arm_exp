// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "motor_pcan/msg/detail/motor_control_state__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace motor_pcan
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void MotorControlState_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) motor_pcan::msg::MotorControlState(_init);
}

void MotorControlState_fini_function(void * message_memory)
{
  auto typed_message = static_cast<motor_pcan::msg::MotorControlState *>(message_memory);
  typed_message->~MotorControlState();
}

size_t size_function__MotorControlState__velocity_command_native(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__velocity_command_native(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__velocity_command_native(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__velocity_command_native(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__velocity_command_native(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__velocity_command_native(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__velocity_command_native(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__MotorControlState__velocity_feedback_native(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__velocity_feedback_native(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__velocity_feedback_native(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__velocity_feedback_native(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__velocity_feedback_native(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__velocity_feedback_native(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__velocity_feedback_native(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__MotorControlState__motor_kd(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__motor_kd(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__motor_kd(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__motor_kd(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__motor_kd(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__motor_kd(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__motor_kd(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__MotorControlState__gravity_feedforward_nm(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__gravity_feedforward_nm(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__gravity_feedforward_nm(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__gravity_feedforward_nm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__gravity_feedforward_nm(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__gravity_feedforward_nm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__gravity_feedforward_nm(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__MotorControlState__modeled_total_torque_nm(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__modeled_total_torque_nm(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__modeled_total_torque_nm(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__modeled_total_torque_nm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__modeled_total_torque_nm(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__modeled_total_torque_nm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__modeled_total_torque_nm(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__MotorControlState__feedback_torque_nm(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__feedback_torque_nm(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__feedback_torque_nm(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__feedback_torque_nm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__feedback_torque_nm(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__feedback_torque_nm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__feedback_torque_nm(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

size_t size_function__MotorControlState__feedback_age_sec(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__MotorControlState__feedback_age_sec(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__MotorControlState__feedback_age_sec(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<double, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__MotorControlState__feedback_age_sec(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const double *>(
    get_const_function__MotorControlState__feedback_age_sec(untyped_member, index));
  auto & value = *reinterpret_cast<double *>(untyped_value);
  value = item;
}

void assign_function__MotorControlState__feedback_age_sec(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<double *>(
    get_function__MotorControlState__feedback_age_sec(untyped_member, index));
  const auto & value = *reinterpret_cast<const double *>(untyped_value);
  item = value;
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember MotorControlState_message_member_array[9] = {
  {
    "stamp",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<builtin_interfaces::msg::Time>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, stamp),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "enable_sequence",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, enable_sequence),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "velocity_command_native",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, velocity_command_native),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__velocity_command_native,  // size() function pointer
    get_const_function__MotorControlState__velocity_command_native,  // get_const(index) function pointer
    get_function__MotorControlState__velocity_command_native,  // get(index) function pointer
    fetch_function__MotorControlState__velocity_command_native,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__velocity_command_native,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "velocity_feedback_native",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, velocity_feedback_native),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__velocity_feedback_native,  // size() function pointer
    get_const_function__MotorControlState__velocity_feedback_native,  // get_const(index) function pointer
    get_function__MotorControlState__velocity_feedback_native,  // get(index) function pointer
    fetch_function__MotorControlState__velocity_feedback_native,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__velocity_feedback_native,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "motor_kd",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, motor_kd),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__motor_kd,  // size() function pointer
    get_const_function__MotorControlState__motor_kd,  // get_const(index) function pointer
    get_function__MotorControlState__motor_kd,  // get(index) function pointer
    fetch_function__MotorControlState__motor_kd,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__motor_kd,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "gravity_feedforward_nm",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, gravity_feedforward_nm),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__gravity_feedforward_nm,  // size() function pointer
    get_const_function__MotorControlState__gravity_feedforward_nm,  // get_const(index) function pointer
    get_function__MotorControlState__gravity_feedforward_nm,  // get(index) function pointer
    fetch_function__MotorControlState__gravity_feedforward_nm,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__gravity_feedforward_nm,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "modeled_total_torque_nm",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, modeled_total_torque_nm),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__modeled_total_torque_nm,  // size() function pointer
    get_const_function__MotorControlState__modeled_total_torque_nm,  // get_const(index) function pointer
    get_function__MotorControlState__modeled_total_torque_nm,  // get(index) function pointer
    fetch_function__MotorControlState__modeled_total_torque_nm,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__modeled_total_torque_nm,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "feedback_torque_nm",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, feedback_torque_nm),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__feedback_torque_nm,  // size() function pointer
    get_const_function__MotorControlState__feedback_torque_nm,  // get_const(index) function pointer
    get_function__MotorControlState__feedback_torque_nm,  // get(index) function pointer
    fetch_function__MotorControlState__feedback_torque_nm,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__feedback_torque_nm,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "feedback_age_sec",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::MotorControlState, feedback_age_sec),  // bytes offset in struct
    nullptr,  // default value
    size_function__MotorControlState__feedback_age_sec,  // size() function pointer
    get_const_function__MotorControlState__feedback_age_sec,  // get_const(index) function pointer
    get_function__MotorControlState__feedback_age_sec,  // get(index) function pointer
    fetch_function__MotorControlState__feedback_age_sec,  // fetch(index, &value) function pointer
    assign_function__MotorControlState__feedback_age_sec,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers MotorControlState_message_members = {
  "motor_pcan::msg",  // message namespace
  "MotorControlState",  // message name
  9,  // number of fields
  sizeof(motor_pcan::msg::MotorControlState),
  MotorControlState_message_member_array,  // message members
  MotorControlState_init_function,  // function to initialize message memory (memory has to be allocated)
  MotorControlState_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t MotorControlState_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &MotorControlState_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace motor_pcan


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<motor_pcan::msg::MotorControlState>()
{
  return &::motor_pcan::msg::rosidl_typesupport_introspection_cpp::MotorControlState_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, motor_pcan, msg, MotorControlState)() {
  return &::motor_pcan::msg::rosidl_typesupport_introspection_cpp::MotorControlState_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
