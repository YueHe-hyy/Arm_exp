// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from motor_pcan:msg/MotorState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__STRUCT_H_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__STRUCT_H_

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

/// Struct defined in msg/MotorState in the package motor_pcan.
typedef struct motor_pcan__msg__MotorState
{
  builtin_interfaces__msg__Time stamp;
  bool online;
  bool enabled;
  uint8_t drive_state;
  float position;
  float velocity;
  float torque;
  float mos_temperature;
  float coil_temperature;
} motor_pcan__msg__MotorState;

// Struct for a sequence of motor_pcan__msg__MotorState.
typedef struct motor_pcan__msg__MotorState__Sequence
{
  motor_pcan__msg__MotorState * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__msg__MotorState__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__STRUCT_H_
