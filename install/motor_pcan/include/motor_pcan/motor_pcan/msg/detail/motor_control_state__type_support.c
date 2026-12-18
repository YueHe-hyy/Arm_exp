// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "motor_pcan/msg/detail/motor_control_state__rosidl_typesupport_introspection_c.h"
#include "motor_pcan/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "motor_pcan/msg/detail/motor_control_state__functions.h"
#include "motor_pcan/msg/detail/motor_control_state__struct.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/time.h"
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  motor_pcan__msg__MotorControlState__init(message_memory);
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_fini_function(void * message_memory)
{
  motor_pcan__msg__MotorControlState__fini(message_memory);
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__velocity_command_native(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__velocity_command_native(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__velocity_command_native(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__velocity_command_native(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__velocity_command_native(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__velocity_command_native(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__velocity_command_native(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__velocity_feedback_native(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__velocity_feedback_native(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__velocity_feedback_native(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__velocity_feedback_native(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__velocity_feedback_native(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__velocity_feedback_native(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__velocity_feedback_native(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__motor_kd(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__motor_kd(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__motor_kd(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__motor_kd(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__motor_kd(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__motor_kd(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__motor_kd(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__gravity_feedforward_nm(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__gravity_feedforward_nm(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__gravity_feedforward_nm(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__gravity_feedforward_nm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__gravity_feedforward_nm(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__gravity_feedforward_nm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__gravity_feedforward_nm(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__modeled_total_torque_nm(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__modeled_total_torque_nm(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__modeled_total_torque_nm(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__modeled_total_torque_nm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__modeled_total_torque_nm(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__modeled_total_torque_nm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__modeled_total_torque_nm(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__feedback_torque_nm(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__feedback_torque_nm(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__feedback_torque_nm(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__feedback_torque_nm(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__feedback_torque_nm(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__feedback_torque_nm(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__feedback_torque_nm(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__feedback_age_sec(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__feedback_age_sec(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__feedback_age_sec(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__feedback_age_sec(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__feedback_age_sec(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__feedback_age_sec(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__feedback_age_sec(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_member_array[9] = {
  {
    "stamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, stamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "enable_sequence",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT64,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, enable_sequence),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "velocity_command_native",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, velocity_command_native),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__velocity_command_native,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__velocity_command_native,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__velocity_command_native,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__velocity_command_native,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__velocity_command_native,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "velocity_feedback_native",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, velocity_feedback_native),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__velocity_feedback_native,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__velocity_feedback_native,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__velocity_feedback_native,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__velocity_feedback_native,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__velocity_feedback_native,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "motor_kd",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, motor_kd),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__motor_kd,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__motor_kd,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__motor_kd,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__motor_kd,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__motor_kd,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "gravity_feedforward_nm",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, gravity_feedforward_nm),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__gravity_feedforward_nm,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__gravity_feedforward_nm,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__gravity_feedforward_nm,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__gravity_feedforward_nm,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__gravity_feedforward_nm,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "modeled_total_torque_nm",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, modeled_total_torque_nm),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__modeled_total_torque_nm,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__modeled_total_torque_nm,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__modeled_total_torque_nm,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__modeled_total_torque_nm,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__modeled_total_torque_nm,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "feedback_torque_nm",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, feedback_torque_nm),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__feedback_torque_nm,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__feedback_torque_nm,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__feedback_torque_nm,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__feedback_torque_nm,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__feedback_torque_nm,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "feedback_age_sec",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(motor_pcan__msg__MotorControlState, feedback_age_sec),  // bytes offset in struct
    NULL,  // default value
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__size_function__MotorControlState__feedback_age_sec,  // size() function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_const_function__MotorControlState__feedback_age_sec,  // get_const(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__get_function__MotorControlState__feedback_age_sec,  // get(index) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__fetch_function__MotorControlState__feedback_age_sec,  // fetch(index, &value) function pointer
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__assign_function__MotorControlState__feedback_age_sec,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_members = {
  "motor_pcan__msg",  // message namespace
  "MotorControlState",  // message name
  9,  // number of fields
  sizeof(motor_pcan__msg__MotorControlState),
  motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_member_array,  // message members
  motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_init_function,  // function to initialize message memory (memory has to be allocated)
  motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_type_support_handle = {
  0,
  &motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_motor_pcan
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, motor_pcan, msg, MotorControlState)() {
  motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Time)();
  if (!motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_type_support_handle.typesupport_identifier) {
    motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &motor_pcan__msg__MotorControlState__rosidl_typesupport_introspection_c__MotorControlState_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
