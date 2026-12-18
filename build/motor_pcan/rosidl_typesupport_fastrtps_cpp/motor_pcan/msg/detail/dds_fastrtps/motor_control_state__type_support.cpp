// generated from rosidl_typesupport_fastrtps_cpp/resource/idl__type_support.cpp.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice
#include "motor_pcan/msg/detail/motor_control_state__rosidl_typesupport_fastrtps_cpp.hpp"
#include "motor_pcan/msg/detail/motor_control_state__struct.hpp"

#include <limits>
#include <stdexcept>
#include <string>
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_fastrtps_cpp/identifier.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_fastrtps_cpp/wstring_conversion.hpp"
#include "fastcdr/Cdr.h"


// forward declaration of message dependencies and their conversion functions
namespace builtin_interfaces
{
namespace msg
{
namespace typesupport_fastrtps_cpp
{
bool cdr_serialize(
  const builtin_interfaces::msg::Time &,
  eprosima::fastcdr::Cdr &);
bool cdr_deserialize(
  eprosima::fastcdr::Cdr &,
  builtin_interfaces::msg::Time &);
size_t get_serialized_size(
  const builtin_interfaces::msg::Time &,
  size_t current_alignment);
size_t
max_serialized_size_Time(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);
}  // namespace typesupport_fastrtps_cpp
}  // namespace msg
}  // namespace builtin_interfaces


namespace motor_pcan
{

namespace msg
{

namespace typesupport_fastrtps_cpp
{

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_motor_pcan
cdr_serialize(
  const motor_pcan::msg::MotorControlState & ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  // Member: stamp
  builtin_interfaces::msg::typesupport_fastrtps_cpp::cdr_serialize(
    ros_message.stamp,
    cdr);
  // Member: enable_sequence
  cdr << ros_message.enable_sequence;
  // Member: velocity_command_native
  {
    cdr << ros_message.velocity_command_native;
  }
  // Member: velocity_feedback_native
  {
    cdr << ros_message.velocity_feedback_native;
  }
  // Member: motor_kd
  {
    cdr << ros_message.motor_kd;
  }
  // Member: gravity_feedforward_nm
  {
    cdr << ros_message.gravity_feedforward_nm;
  }
  // Member: modeled_total_torque_nm
  {
    cdr << ros_message.modeled_total_torque_nm;
  }
  // Member: feedback_torque_nm
  {
    cdr << ros_message.feedback_torque_nm;
  }
  // Member: feedback_age_sec
  {
    cdr << ros_message.feedback_age_sec;
  }
  return true;
}

bool
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_motor_pcan
cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  motor_pcan::msg::MotorControlState & ros_message)
{
  // Member: stamp
  builtin_interfaces::msg::typesupport_fastrtps_cpp::cdr_deserialize(
    cdr, ros_message.stamp);

  // Member: enable_sequence
  cdr >> ros_message.enable_sequence;

  // Member: velocity_command_native
  {
    cdr >> ros_message.velocity_command_native;
  }

  // Member: velocity_feedback_native
  {
    cdr >> ros_message.velocity_feedback_native;
  }

  // Member: motor_kd
  {
    cdr >> ros_message.motor_kd;
  }

  // Member: gravity_feedforward_nm
  {
    cdr >> ros_message.gravity_feedforward_nm;
  }

  // Member: modeled_total_torque_nm
  {
    cdr >> ros_message.modeled_total_torque_nm;
  }

  // Member: feedback_torque_nm
  {
    cdr >> ros_message.feedback_torque_nm;
  }

  // Member: feedback_age_sec
  {
    cdr >> ros_message.feedback_age_sec;
  }

  return true;
}  // NOLINT(readability/fn_size)

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_motor_pcan
get_serialized_size(
  const motor_pcan::msg::MotorControlState & ros_message,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // Member: stamp

  current_alignment +=
    builtin_interfaces::msg::typesupport_fastrtps_cpp::get_serialized_size(
    ros_message.stamp, current_alignment);
  // Member: enable_sequence
  {
    size_t item_size = sizeof(ros_message.enable_sequence);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: velocity_command_native
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.velocity_command_native[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: velocity_feedback_native
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.velocity_feedback_native[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: motor_kd
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.motor_kd[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: gravity_feedforward_nm
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.gravity_feedforward_nm[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: modeled_total_torque_nm
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.modeled_total_torque_nm[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: feedback_torque_nm
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.feedback_torque_nm[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // Member: feedback_age_sec
  {
    size_t array_size = 3;
    size_t item_size = sizeof(ros_message.feedback_age_sec[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

size_t
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_PUBLIC_motor_pcan
max_serialized_size_MotorControlState(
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


  // Member: stamp
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size =
        builtin_interfaces::msg::typesupport_fastrtps_cpp::max_serialized_size_Time(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }

  // Member: enable_sequence
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: velocity_command_native
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: velocity_feedback_native
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: motor_kd
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: gravity_feedforward_nm
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: modeled_total_torque_nm
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: feedback_torque_nm
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  // Member: feedback_age_sec
  {
    size_t array_size = 3;

    last_member_size = array_size * sizeof(uint64_t);
    current_alignment += array_size * sizeof(uint64_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint64_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = motor_pcan::msg::MotorControlState;
    is_plain =
      (
      offsetof(DataType, feedback_age_sec) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static bool _MotorControlState__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  auto typed_message =
    static_cast<const motor_pcan::msg::MotorControlState *>(
    untyped_ros_message);
  return cdr_serialize(*typed_message, cdr);
}

static bool _MotorControlState__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  auto typed_message =
    static_cast<motor_pcan::msg::MotorControlState *>(
    untyped_ros_message);
  return cdr_deserialize(cdr, *typed_message);
}

static uint32_t _MotorControlState__get_serialized_size(
  const void * untyped_ros_message)
{
  auto typed_message =
    static_cast<const motor_pcan::msg::MotorControlState *>(
    untyped_ros_message);
  return static_cast<uint32_t>(get_serialized_size(*typed_message, 0));
}

static size_t _MotorControlState__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_MotorControlState(full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}

static message_type_support_callbacks_t _MotorControlState__callbacks = {
  "motor_pcan::msg",
  "MotorControlState",
  _MotorControlState__cdr_serialize,
  _MotorControlState__cdr_deserialize,
  _MotorControlState__get_serialized_size,
  _MotorControlState__max_serialized_size
};

static rosidl_message_type_support_t _MotorControlState__handle = {
  rosidl_typesupport_fastrtps_cpp::typesupport_identifier,
  &_MotorControlState__callbacks,
  get_message_typesupport_handle_function,
};

}  // namespace typesupport_fastrtps_cpp

}  // namespace msg

}  // namespace motor_pcan

namespace rosidl_typesupport_fastrtps_cpp
{

template<>
ROSIDL_TYPESUPPORT_FASTRTPS_CPP_EXPORT_motor_pcan
const rosidl_message_type_support_t *
get_message_type_support_handle<motor_pcan::msg::MotorControlState>()
{
  return &motor_pcan::msg::typesupport_fastrtps_cpp::_MotorControlState__handle;
}

}  // namespace rosidl_typesupport_fastrtps_cpp

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_cpp, motor_pcan, msg, MotorControlState)() {
  return &motor_pcan::msg::typesupport_fastrtps_cpp::_MotorControlState__handle;
}

#ifdef __cplusplus
}
#endif
