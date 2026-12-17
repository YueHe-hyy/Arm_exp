// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice
#include "arm_controller/msg/detail/wrist_torque_breakdown__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "arm_controller/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "arm_controller/msg/detail/wrist_torque_breakdown__struct.h"
#include "arm_controller/msg/detail/wrist_torque_breakdown__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "builtin_interfaces/msg/detail/time__functions.h"  // stamp

// forward declare type support functions
ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_arm_controller
size_t get_serialized_size_builtin_interfaces__msg__Time(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_arm_controller
size_t max_serialized_size_builtin_interfaces__msg__Time(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_arm_controller
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time)();


using _WristTorqueBreakdown__ros_msg_type = arm_controller__msg__WristTorqueBreakdown;

static bool _WristTorqueBreakdown__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _WristTorqueBreakdown__ros_msg_type * ros_message = static_cast<const _WristTorqueBreakdown__ros_msg_type *>(untyped_ros_message);
  // Field name: stamp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->stamp, cdr))
    {
      return false;
    }
  }

  // Field name: m31_u1
  {
    cdr << ros_message->m31_u1;
  }

  // Field name: m32_u2
  {
    cdr << ros_message->m32_u2;
  }

  // Field name: m33_u3
  {
    cdr << ros_message->m33_u3;
  }

  // Field name: coriolis
  {
    cdr << ros_message->coriolis;
  }

  // Field name: gravity
  {
    cdr << ros_message->gravity;
  }

  // Field name: other_compensation
  {
    cdr << ros_message->other_compensation;
  }

  // Field name: before_controller_limit
  {
    cdr << ros_message->before_controller_limit;
  }

  // Field name: after_controller_limit
  {
    cdr << ros_message->after_controller_limit;
  }

  // Field name: fsm_compensation
  {
    cdr << ros_message->fsm_compensation;
  }

  // Field name: controller_command
  {
    cdr << ros_message->controller_command;
  }

  return true;
}

static bool _WristTorqueBreakdown__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _WristTorqueBreakdown__ros_msg_type * ros_message = static_cast<_WristTorqueBreakdown__ros_msg_type *>(untyped_ros_message);
  // Field name: stamp
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, builtin_interfaces, msg, Time
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->stamp))
    {
      return false;
    }
  }

  // Field name: m31_u1
  {
    cdr >> ros_message->m31_u1;
  }

  // Field name: m32_u2
  {
    cdr >> ros_message->m32_u2;
  }

  // Field name: m33_u3
  {
    cdr >> ros_message->m33_u3;
  }

  // Field name: coriolis
  {
    cdr >> ros_message->coriolis;
  }

  // Field name: gravity
  {
    cdr >> ros_message->gravity;
  }

  // Field name: other_compensation
  {
    cdr >> ros_message->other_compensation;
  }

  // Field name: before_controller_limit
  {
    cdr >> ros_message->before_controller_limit;
  }

  // Field name: after_controller_limit
  {
    cdr >> ros_message->after_controller_limit;
  }

  // Field name: fsm_compensation
  {
    cdr >> ros_message->fsm_compensation;
  }

  // Field name: controller_command
  {
    cdr >> ros_message->controller_command;
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_arm_controller
size_t get_serialized_size_arm_controller__msg__WristTorqueBreakdown(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _WristTorqueBreakdown__ros_msg_type * ros_message = static_cast<const _WristTorqueBreakdown__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name stamp

  current_alignment += get_serialized_size_builtin_interfaces__msg__Time(
    &(ros_message->stamp), current_alignment);
  // field.name m31_u1
  {
    size_t item_size = sizeof(ros_message->m31_u1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name m32_u2
  {
    size_t item_size = sizeof(ros_message->m32_u2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name m33_u3
  {
    size_t item_size = sizeof(ros_message->m33_u3);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name coriolis
  {
    size_t item_size = sizeof(ros_message->coriolis);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name gravity
  {
    size_t item_size = sizeof(ros_message->gravity);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name other_compensation
  {
    size_t item_size = sizeof(ros_message->other_compensation);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name before_controller_limit
  {
    size_t item_size = sizeof(ros_message->before_controller_limit);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name after_controller_limit
  {
    size_t item_size = sizeof(ros_message->after_controller_limit);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name fsm_compensation
  {
    size_t item_size = sizeof(ros_message->fsm_compensation);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name controller_command
  {
    size_t item_size = sizeof(ros_message->controller_command);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

static uint32_t _WristTorqueBreakdown__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_arm_controller__msg__WristTorqueBreakdown(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_arm_controller
size_t max_serialized_size_arm_controller__msg__WristTorqueBreakdown(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // member: stamp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_builtin_interfaces__msg__Time(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: m31_u1
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: m32_u2
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: m33_u3
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: coriolis
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: gravity
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: other_compensation
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: before_controller_limit
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: after_controller_limit
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: fsm_compensation
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }
  // member: controller_command
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = arm_controller__msg__WristTorqueBreakdown;
    is_plain =
      (
      offsetof(DataType, controller_command) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _WristTorqueBreakdown__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_arm_controller__msg__WristTorqueBreakdown(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_WristTorqueBreakdown = {
  "arm_controller::msg",
  "WristTorqueBreakdown",
  _WristTorqueBreakdown__cdr_serialize,
  _WristTorqueBreakdown__cdr_deserialize,
  _WristTorqueBreakdown__get_serialized_size,
  _WristTorqueBreakdown__max_serialized_size
};

static rosidl_message_type_support_t _WristTorqueBreakdown__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_WristTorqueBreakdown,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, arm_controller, msg, WristTorqueBreakdown)() {
  return &_WristTorqueBreakdown__type_support;
}

#if defined(__cplusplus)
}
#endif
