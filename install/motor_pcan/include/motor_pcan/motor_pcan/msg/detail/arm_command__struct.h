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

/// Constant 'VELOCITY_GRAVITY'.
enum
{
  motor_pcan__msg__ArmCommand__VELOCITY_GRAVITY = 1
};

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"
// Member 'motor_name'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/ArmCommand in the package motor_pcan.
/**
  * ABI changed: rebuild motor_pcan, arm_controller and arm_telemetry together.
 */
typedef struct motor_pcan__msg__ArmCommand
{
  uint64_t enable_sequence;
  uint8_t control_mode;
  builtin_interfaces__msg__Time stamp;
  rosidl_runtime_c__String motor_name[3];
  /// reference position, deg (telemetry; motor Kp is zero)
  float joint_angle[3];
  /// corrected joint velocity command, deg/s
  float joint_velocity[3];
  /// joint-side gravity feedforward only, N*m
  float joint_torque[3];
  /// native motor MIT damping units
  float motor_kd[3];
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
