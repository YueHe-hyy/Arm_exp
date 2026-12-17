// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from motor_pcan:srv/Dm4310Move.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__STRUCT_H_
#define MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Struct defined in srv/Dm4310Move in the package motor_pcan.
typedef struct motor_pcan__srv__Dm4310Move_Request
{
  float target_deg;
  /// 为 true 时使用请求中的增益，否则使用 motor.yaml 中的默认增益。
  bool override_gains;
  float kp;
  float kd;
} motor_pcan__srv__Dm4310Move_Request;

// Struct for a sequence of motor_pcan__srv__Dm4310Move_Request.
typedef struct motor_pcan__srv__Dm4310Move_Request__Sequence
{
  motor_pcan__srv__Dm4310Move_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__srv__Dm4310Move_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/Dm4310Move in the package motor_pcan.
typedef struct motor_pcan__srv__Dm4310Move_Response
{
  bool success;
  rosidl_runtime_c__String message;
} motor_pcan__srv__Dm4310Move_Response;

// Struct for a sequence of motor_pcan__srv__Dm4310Move_Response.
typedef struct motor_pcan__srv__Dm4310Move_Response__Sequence
{
  motor_pcan__srv__Dm4310Move_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} motor_pcan__srv__Dm4310Move_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__STRUCT_H_
