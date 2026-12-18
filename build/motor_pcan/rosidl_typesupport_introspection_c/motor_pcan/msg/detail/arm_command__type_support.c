// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "motor_pcan/msg/detail/arm_command__rosidl_typesupport_introspection_c.h"
#include "motor_pcan/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "motor_pcan/msg/detail/arm_command__functions.h"
#include "motor_pcan/msg/detail/arm_command__struct.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/time.h"
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__rosidl_typesupport_introspection_c.h"
// Member `motor_name`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  motor_pcan__msg__ArmCommand__init(message_memory);
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_fini_function(void * message_memory)
{
  motor_pcan__msg__ArmCommand__fini(message_memory);
}

size_t motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__motor_name(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__motor_name(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__String * member =
    (const rosidl_runtime_c__String *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__motor_name(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__String * member =
    (rosidl_runtime_c__String *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__motor_name(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const rosidl_runtime_c__String * item =
    ((const rosidl_runtime_c__String *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__motor_name(untyped_member, index));
  rosidl_runtime_c__String * value =
    (rosidl_runtime_c__String *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__motor_name(
  void * untyped_member, size_t index, const void * untyped_value)
{
  rosidl_runtime_c__String * item =
    ((rosidl_runtime_c__String *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__motor_name(untyped_member, index));
  const rosidl_runtime_c__String * value =
    (const rosidl_runtime_c__String *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__joint_angle(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_angle(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_angle(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__joint_angle(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_angle(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__joint_angle(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_angle(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__joint_velocity(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_velocity(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_velocity(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__joint_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_velocity(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__joint_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_velocity(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__joint_torque(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_torque(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_torque(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__joint_torque(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_torque(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__joint_torque(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_torque(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__motor_kd(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__motor_kd(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__motor_kd(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__motor_kd(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__motor_kd(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__motor_kd(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__motor_kd(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_member_array[8] = {
  {
    "enable_sequence",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, enable_sequence),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "control_mode",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, control_mode),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "stamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, stamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motor_name",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, motor_name),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__motor_name,  // size() function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__motor_name,  // get_const(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__motor_name,  // get(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__motor_name,  // fetch(index, &value) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__motor_name,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_angle",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, joint_angle),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__joint_angle,  // size() function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_angle,  // get_const(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_angle,  // get(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__joint_angle,  // fetch(index, &value) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__joint_angle,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_velocity",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, joint_velocity),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__joint_velocity,  // size() function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_velocity,  // get_const(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_velocity,  // get(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__joint_velocity,  // fetch(index, &value) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__joint_velocity,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_torque",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, joint_torque),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__joint_torque,  // size() function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__joint_torque,  // get_const(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__joint_torque,  // get(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__joint_torque,  // fetch(index, &value) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__joint_torque,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motor_kd",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__ArmCommand, motor_kd),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__size_function__ArmCommand__motor_kd,  // size() function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_const_function__ArmCommand__motor_kd,  // get_const(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__get_function__ArmCommand__motor_kd,  // get(index) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__fetch_function__ArmCommand__motor_kd,  // fetch(index, &value) function pointer
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__assign_function__ArmCommand__motor_kd,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_members = {
  "motor_pcan__msg",  // message namespace
  "ArmCommand",  // message name
  8,  // number of fields
  sizeof(motor_pcan__msg__ArmCommand),
  motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_member_array,  // message members
  motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_init_function,  // function to initialize message memory (memory has to be allocated)
  motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_type_support_handle = {
  0,
  &motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_motor_pcan
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, motor_pcan, msg, ArmCommand)() {
  motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_member_array[2].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Time)();
  if (!motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_type_support_handle.typesupport_identifier) {
    motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &motor_pcan__msg__ArmCommand__rosidl_typesupport_introspection_c__ArmCommand_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
