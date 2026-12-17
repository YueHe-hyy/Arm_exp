// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from arm_controller:msg/MotionEvent.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__STRUCT_H_
#define ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__STRUCT_H_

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
// Member 'mode'
// Member 'event'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/MotionEvent in the package arm_controller.
/**
  * 控制器发布运动事件时的系统时间。
 */
typedef struct arm_controller__msg__MotionEvent
{
  builtin_interfaces__msg__Time stamp;
  rosidl_runtime_c__String mode;
  rosidl_runtime_c__String event;
  /// 事件发布时的关节侧 PD 增益，顺序为大臂、小臂、腕部。
  double kp[3];
  double kd[3];
} arm_controller__msg__MotionEvent;

// Struct for a sequence of arm_controller__msg__MotionEvent.
typedef struct arm_controller__msg__MotionEvent__Sequence
{
  arm_controller__msg__MotionEvent * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} arm_controller__msg__MotionEvent__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__STRUCT_H_
