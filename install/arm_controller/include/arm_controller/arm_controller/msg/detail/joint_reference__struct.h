// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from arm_controller:msg/JointReference.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__STRUCT_H_
#define ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"

/// Struct defined in msg/JointReference in the package arm_controller.
/**
  * 原始关节反馈的发布时间，用于与 ArmState 配对。
 */
typedef struct arm_controller__msg__JointReference
{
  builtin_interfaces__msg__Time stamp;
  /// 关节顺序为大臂、小臂、腕部。单位分别为度、度/秒、度/秒²。
  double joint_angle[3];
  double joint_velocity[3];
  double joint_acceleration[3];
} arm_controller__msg__JointReference;

// Struct for a sequence of arm_controller__msg__JointReference.
typedef struct arm_controller__msg__JointReference__Sequence
{
  arm_controller__msg__JointReference * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} arm_controller__msg__JointReference__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__STRUCT_H_
