// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from arm_controller:msg/JointReference.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "arm_controller/msg/detail/joint_reference__rosidl_typesupport_introspection_c.h"
#include "arm_controller/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "arm_controller/msg/detail/joint_reference__functions.h"
#include "arm_controller/msg/detail/joint_reference__struct.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/time.h"
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  arm_controller__msg__JointReference__init(message_memory);
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_fini_function(void * message_memory)
{
  arm_controller__msg__JointReference__fini(message_memory);
}

size_t arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__size_function__JointReference__joint_angle(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_angle(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_angle(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__fetch_function__JointReference__joint_angle(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_angle(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__assign_function__JointReference__joint_angle(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_angle(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__size_function__JointReference__joint_velocity(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_velocity(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_velocity(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__fetch_function__JointReference__joint_velocity(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_velocity(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__assign_function__JointReference__joint_velocity(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_velocity(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

size_t arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__size_function__JointReference__joint_acceleration(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_acceleration(
  const void * untyped_member, size_t index)
{
  const double * member =
    (const double *)(untyped_member);
  return &member[index];
}

void * arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_acceleration(
  void * untyped_member, size_t index)
{
  double * member =
    (double *)(untyped_member);
  return &member[index];
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__fetch_function__JointReference__joint_acceleration(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const double * item =
    ((const double *)
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_acceleration(untyped_member, index));
  double * value =
    (double *)(untyped_value);
  *value = *item;
}

void arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__assign_function__JointReference__joint_acceleration(
  void * untyped_member, size_t index, const void * untyped_value)
{
  double * item =
    ((double *)
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_acceleration(untyped_member, index));
  const double * value =
    (const double *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_member_array[4] = {
  {
    "stamp",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__JointReference, stamp),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_angle",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__JointReference, joint_angle),  // bytes offset in struct
    NULL,  // default value
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__size_function__JointReference__joint_angle,  // size() function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_angle,  // get_const(index) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_angle,  // get(index) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__fetch_function__JointReference__joint_angle,  // fetch(index, &value) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__assign_function__JointReference__joint_angle,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_velocity",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__JointReference, joint_velocity),  // bytes offset in struct
    NULL,  // default value
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__size_function__JointReference__joint_velocity,  // size() function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_velocity,  // get_const(index) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_velocity,  // get(index) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__fetch_function__JointReference__joint_velocity,  // fetch(index, &value) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__assign_function__JointReference__joint_velocity,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "joint_acceleration",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_DOUBLE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(arm_controller__msg__JointReference, joint_acceleration),  // bytes offset in struct
    NULL,  // default value
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__size_function__JointReference__joint_acceleration,  // size() function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_const_function__JointReference__joint_acceleration,  // get_const(index) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__get_function__JointReference__joint_acceleration,  // get(index) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__fetch_function__JointReference__joint_acceleration,  // fetch(index, &value) function pointer
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__assign_function__JointReference__joint_acceleration,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_members = {
  "arm_controller__msg",  // message namespace
  "JointReference",  // message name
  4,  // number of fields
  sizeof(arm_controller__msg__JointReference),
  arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_member_array,  // message members
  arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_init_function,  // function to initialize message memory (memory has to be allocated)
  arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_type_support_handle = {
  0,
  &arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_arm_controller
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, arm_controller, msg, JointReference)() {
  arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, builtin_interfaces, msg, Time)();
  if (!arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_type_support_handle.typesupport_identifier) {
    arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &arm_controller__msg__JointReference__rosidl_typesupport_introspection_c__JointReference_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
