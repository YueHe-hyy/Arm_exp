// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "motor_pcan/msg/detail/arm_command__struct.hpp"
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

void ArmCommand_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) motor_pcan::msg::ArmCommand(_init);
}

void ArmCommand_fini_function(void * message_memory)
{
  auto typed_message = static_cast<motor_pcan::msg::ArmCommand *>(message_memory);
  typed_message->~ArmCommand();
}

size_t size_function__ArmCommand__motor_name(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__ArmCommand__motor_name(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<std::string, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__ArmCommand__motor_name(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<std::string, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__ArmCommand__motor_name(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__ArmCommand__motor_name(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__ArmCommand__motor_name(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__ArmCommand__motor_name(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

size_t size_function__ArmCommand__joint_angle(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__ArmCommand__joint_angle(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__ArmCommand__joint_angle(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__ArmCommand__joint_angle(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__ArmCommand__joint_angle(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__ArmCommand__joint_angle(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__ArmCommand__joint_angle(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__ArmCommand__joint_velocity(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__ArmCommand__joint_velocity(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__ArmCommand__joint_velocity(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__ArmCommand__joint_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__ArmCommand__joint_velocity(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__ArmCommand__joint_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__ArmCommand__joint_velocity(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__ArmCommand__joint_torque(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__ArmCommand__joint_torque(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__ArmCommand__joint_torque(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__ArmCommand__joint_torque(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__ArmCommand__joint_torque(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__ArmCommand__joint_torque(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__ArmCommand__joint_torque(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__ArmCommand__motor_kd(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__ArmCommand__motor_kd(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__ArmCommand__motor_kd(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__ArmCommand__motor_kd(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__ArmCommand__motor_kd(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__ArmCommand__motor_kd(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__ArmCommand__motor_kd(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember ArmCommand_message_member_array[8] = {
  {
    "enable_sequence",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, enable_sequence),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "control_mode",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, control_mode),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "stamp",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<builtin_interfaces::msg::Time>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, stamp),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "motor_name",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, motor_name),  // bytes offset in struct
    nullptr,  // default value
    size_function__ArmCommand__motor_name,  // size() function pointer
    get_const_function__ArmCommand__motor_name,  // get_const(index) function pointer
    get_function__ArmCommand__motor_name,  // get(index) function pointer
    fetch_function__ArmCommand__motor_name,  // fetch(index, &value) function pointer
    assign_function__ArmCommand__motor_name,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "joint_angle",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, joint_angle),  // bytes offset in struct
    nullptr,  // default value
    size_function__ArmCommand__joint_angle,  // size() function pointer
    get_const_function__ArmCommand__joint_angle,  // get_const(index) function pointer
    get_function__ArmCommand__joint_angle,  // get(index) function pointer
    fetch_function__ArmCommand__joint_angle,  // fetch(index, &value) function pointer
    assign_function__ArmCommand__joint_angle,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "joint_velocity",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, joint_velocity),  // bytes offset in struct
    nullptr,  // default value
    size_function__ArmCommand__joint_velocity,  // size() function pointer
    get_const_function__ArmCommand__joint_velocity,  // get_const(index) function pointer
    get_function__ArmCommand__joint_velocity,  // get(index) function pointer
    fetch_function__ArmCommand__joint_velocity,  // fetch(index, &value) function pointer
    assign_function__ArmCommand__joint_velocity,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "joint_torque",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, joint_torque),  // bytes offset in struct
    nullptr,  // default value
    size_function__ArmCommand__joint_torque,  // size() function pointer
    get_const_function__ArmCommand__joint_torque,  // get_const(index) function pointer
    get_function__ArmCommand__joint_torque,  // get(index) function pointer
    fetch_function__ArmCommand__joint_torque,  // fetch(index, &value) function pointer
    assign_function__ArmCommand__joint_torque,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "motor_kd",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan::msg::ArmCommand, motor_kd),  // bytes offset in struct
    nullptr,  // default value
    size_function__ArmCommand__motor_kd,  // size() function pointer
    get_const_function__ArmCommand__motor_kd,  // get_const(index) function pointer
    get_function__ArmCommand__motor_kd,  // get(index) function pointer
    fetch_function__ArmCommand__motor_kd,  // fetch(index, &value) function pointer
    assign_function__ArmCommand__motor_kd,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers ArmCommand_message_members = {
  "motor_pcan::msg",  // message namespace
  "ArmCommand",  // message name
  8,  // number of fields
  sizeof(motor_pcan::msg::ArmCommand),
  ArmCommand_message_member_array,  // message members
  ArmCommand_init_function,  // function to initialize message memory (memory has to be allocated)
  ArmCommand_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t ArmCommand_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &ArmCommand_message_members,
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
get_message_type_support_handle<motor_pcan::msg::ArmCommand>()
{
  return &::motor_pcan::msg::rosidl_typesupport_introspection_cpp::ArmCommand_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, motor_pcan, msg, ArmCommand)() {
  return &::motor_pcan::msg::rosidl_typesupport_introspection_cpp::ArmCommand_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
