// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__STRUCT_H_
#define ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__STRUCT_H_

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

/// Struct defined in msg/WristTorqueBreakdown in the package arm_controller.
/**
  * 与同一控制拍的 JointReference 使用相同的反馈时间戳。
 */
typedef struct arm_controller__msg__WristTorqueBreakdown
{
  builtin_interfaces__msg__Time stamp;
  /// 单位均为关节侧 N·m；u = 规划加速度 + 三轴 PD 纠偏加速度。
  double m31_u1;
  double m32_u2;
  double m33_u3;
  double coriolis;
  double gravity;
  /// 控制器内部其他项：阻尼、运动前馈、摩擦补偿。
  double other_compensation;
  double before_controller_limit;
  double after_controller_limit;
  /// 状态机附加补偿（含腕部积分）；最终控制器命令，驱动层可能再次限幅。
  double fsm_compensation;
  double controller_command;
} arm_controller__msg__WristTorqueBreakdown;

// Struct for a sequence of arm_controller__msg__WristTorqueBreakdown.
typedef struct arm_controller__msg__WristTorqueBreakdown__Sequence
{
  arm_controller__msg__WristTorqueBreakdown * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} arm_controller__msg__WristTorqueBreakdown__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__STRUCT_H_
