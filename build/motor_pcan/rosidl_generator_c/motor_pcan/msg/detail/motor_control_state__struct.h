// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__STRUCT_H_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__STRUCT_H_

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

/// Struct defined in msg/MotorControlState in the package motor_pcan.
typedef struct motor_pcan__msg__MotorControlState
{
  builtin_interfaces__msg__Time stamp;
  uint64_t enable_sequence;
  /// Axis order: big rad/s, small turn/s, wrist rad/s.
  double velocity_command_native[3];
  double velocity_feedback_native[3];
  double motor_kd[3];
  double gravity_feedforward_nm[3];
  double modeled_total_torque_nm[3];
  double feedback_torque_nm[3];
  double feedback_age_sec[3];
} motor_pcan__msg__MotorControlState;

// Struct for a sequence of motor_pcan__msg__MotorControlState.
typedef struct motor_pcan__msg__MotorControlState__Sequence
{
  motor_pcan__msg__MotorControlState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__msg__MotorControlState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__STRUCT_H_
