// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from arm_controller:msg/MotionEvent.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "arm_controller/msg/detail/motion_event__rosidl_typesupport_introspection_c.h"
#include "arm_controller/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "arm_controller/msg/detail/motion_event__functions.h"
#include "arm_controller/msg/detail/motion_event__struct.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/time.h"
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__rosidl_typesupport_introspection_c.h"
// Member `mode`
// Member `event`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  arm_controller__msg__MotionEvent__init(message_memory);
}

void arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_fini_function(void * message_memory)
{
  arm_controller__msg__MotionEvent__fini(message_memory);
}

size_t arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__size_function__MotionEvent__kp(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_const_function__MotionEvent__kp(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_function__MotionEvent__kp(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__fetch_function__MotionEvent__kp(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_const_function__MotionEvent__kp(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__assign_function__MotionEvent__kp(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_function__MotionEvent__kp(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__size_function__MotionEvent__kd(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_const_function__MotionEvent__kd(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_function__MotionEvent__kd(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__fetch_function__MotionEvent__kd(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_const_function__MotionEvent__kd(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__assign_function__MotionEvent__kd(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_function__MotionEvent__kd(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_member_array[5] = {
  {
    "stamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__MotionEvent, stamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "mode",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__MotionEvent, mode),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "event",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__MotionEvent, event),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "kp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__MotionEvent, kp),  // bytes offset in struct
    NULL,  // default value
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__size_function__MotionEvent__kp,  // size() function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_const_function__MotionEvent__kp,  // get_const(index) function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_function__MotionEvent__kp,  // get(index) function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__fetch_function__MotionEvent__kp,  // fetch(index, &value) function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__assign_function__MotionEvent__kp,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "kd",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__MotionEvent, kd),  // bytes offset in struct
    NULL,  // default value
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__size_function__MotionEvent__kd,  // size() function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_const_function__MotionEvent__kd,  // get_const(index) function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__get_function__MotionEvent__kd,  // get(index) function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__fetch_function__MotionEvent__kd,  // fetch(index, &value) function pointer
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__assign_function__MotionEvent__kd,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_members = {
  "arm_controller__msg",  // message namespace
  "MotionEvent",  // message name
  5,  // number of fields
  sizeof(arm_controller__msg__MotionEvent),
  arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_member_array,  // message members
  arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_init_function,  // function to initialize message memory (memory has to be allocated)
  arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_type_support_handle = {
  0,
  &arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_arm_controller
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, arm_controller, msg, MotionEvent)() {
  arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Time)();
  if (!arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_type_support_handle.typesupport_identifier) {
    arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &arm_controller__msg__MotionEvent__rosidl_typesupport_introspection_c__MotionEvent_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
