// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__STRUCT_H_
#define MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'motor_name'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/ArmCommand in the package motor_pcan.
/**
  * 三自由度顺序与各控制数组下标一致。
 */
typedef struct motor_pcan__msg__ArmCommand
{
  rosidl_runtime_c__String motor_name[3];
  float joint_angle[3];
  float joint_velocity[3];
  float joint_torque[3];
} motor_pcan__msg__ArmCommand;

// Struct for a sequence of motor_pcan__msg__ArmCommand.
typedef struct motor_pcan__msg__ArmCommand__Sequence
{
  motor_pcan__msg__ArmCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__msg__ArmCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__STRUCT_H_
