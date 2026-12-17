// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from motor_pcan:msg/MitCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__STRUCT_H_
#define MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'MIT'.
enum
{
  motor_pcan__msg__MitCommand__MIT = 1
};

/// Constant 'MIT_POS'.
enum
{
  motor_pcan__msg__MitCommand__MIT_POS = 2
};

/// Constant 'MIT_POS_SPD'.
enum
{
  motor_pcan__msg__MitCommand__MIT_POS_SPD = 3
};

/// Struct defined in msg/MitCommand in the package motor_pcan.
typedef struct motor_pcan__msg__MitCommand
{
  uint8_t mode;
  float position;
  float velocity;
  float torque;
  float kp;
  float kd;
} motor_pcan__msg__MitCommand;

// Struct for a sequence of motor_pcan__msg__MitCommand.
typedef struct motor_pcan__msg__MitCommand__Sequence
{
  motor_pcan__msg__MitCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__msg__MitCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__STRUCT_H_
