// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from motor_pcan:msg/ArmState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_STATE__STRUCT_H_
#define MOTOR_PCAN__MSG__DETAIL__ARM_STATE__STRUCT_H_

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

/// Struct defined in msg/ArmState in the package motor_pcan.
/**
  * 关节顺序：达妙大臂、高擎小臂、AK40-10 腕部。位置为度，速度为度/秒。
 */
typedef struct motor_pcan__msg__ArmState
{
  builtin_interfaces__msg__Time stamp;
  float joint_angle[3];
  float joint_velocity[3];
  /// Increments on every explicit enable; controller must recapture HOLD.
  uint64_t enable_sequence;
} motor_pcan__msg__ArmState;

// Struct for a sequence of motor_pcan__msg__ArmState.
typedef struct motor_pcan__msg__ArmState__Sequence
{
  motor_pcan__msg__ArmState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__msg__ArmState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_STATE__STRUCT_H_
