// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__TRAITS_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "arm_controller/msg/detail/wrist_torque_breakdown__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace arm_controller
{

namespace msg
{

inline void to_flow_style_yaml(
  const WristTorqueBreakdown & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: m31_u1
  {
    out << "m31_u1: ";
    rosidl_generator_traits::value_to_yaml(msg.m31_u1, out);
    out << ", ";
  }

  // member: m32_u2
  {
    out << "m32_u2: ";
    rosidl_generator_traits::value_to_yaml(msg.m32_u2, out);
    out << ", ";
  }

  // member: m33_u3
  {
    out << "m33_u3: ";
    rosidl_generator_traits::value_to_yaml(msg.m33_u3, out);
    out << ", ";
  }

  // member: coriolis
  {
    out << "coriolis: ";
    rosidl_generator_traits::value_to_yaml(msg.coriolis, out);
    out << ", ";
  }

  // member: gravity
  {
    out << "gravity: ";
    rosidl_generator_traits::value_to_yaml(msg.gravity, out);
    out << ", ";
  }

  // member: other_compensation
  {
    out << "other_compensation: ";
    rosidl_generator_traits::value_to_yaml(msg.other_compensation, out);
    out << ", ";
  }

  // member: before_controller_limit
  {
    out << "before_controller_limit: ";
    rosidl_generator_traits::value_to_yaml(msg.before_controller_limit, out);
    out << ", ";
  }

  // member: after_controller_limit
  {
    out << "after_controller_limit: ";
    rosidl_generator_traits::value_to_yaml(msg.after_controller_limit, out);
    out << ", ";
  }

  // member: fsm_compensation
  {
    out << "fsm_compensation: ";
    rosidl_generator_traits::value_to_yaml(msg.fsm_compensation, out);
    out << ", ";
  }

  // member: controller_command
  {
    out << "controller_command: ";
    rosidl_generator_traits::value_to_yaml(msg.controller_command, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const WristTorqueBreakdown & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: stamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stamp:\n";
    to_block_style_yaml(msg.stamp, out, indentation + 2);
  }

  // member: m31_u1
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "m31_u1: ";
    rosidl_generator_traits::value_to_yaml(msg.m31_u1, out);
    out << "\n";
  }

  // member: m32_u2
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "m32_u2: ";
    rosidl_generator_traits::value_to_yaml(msg.m32_u2, out);
    out << "\n";
  }

  // member: m33_u3
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "m33_u3: ";
    rosidl_generator_traits::value_to_yaml(msg.m33_u3, out);
    out << "\n";
  }

  // member: coriolis
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "coriolis: ";
    rosidl_generator_traits::value_to_yaml(msg.coriolis, out);
    out << "\n";
  }

  // member: gravity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "gravity: ";
    rosidl_generator_traits::value_to_yaml(msg.gravity, out);
    out << "\n";
  }

  // member: other_compensation
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "other_compensation: ";
    rosidl_generator_traits::value_to_yaml(msg.other_compensation, out);
    out << "\n";
  }

  // member: before_controller_limit
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "before_controller_limit: ";
    rosidl_generator_traits::value_to_yaml(msg.before_controller_limit, out);
    out << "\n";
  }

  // member: after_controller_limit
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "after_controller_limit: ";
    rosidl_generator_traits::value_to_yaml(msg.after_controller_limit, out);
    out << "\n";
  }

  // member: fsm_compensation
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "fsm_compensation: ";
    rosidl_generator_traits::value_to_yaml(msg.fsm_compensation, out);
    out << "\n";
  }

  // member: controller_command
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "controller_command: ";
    rosidl_generator_traits::value_to_yaml(msg.controller_command, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const WristTorqueBreakdown & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace arm_controller

namespace rosidl_generator_traits
{

[[deprecated("use arm_controller::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const arm_controller::msg::WristTorqueBreakdown & msg,
  std::ostream & out, size_t indentation = 0)
{
  arm_controller::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use arm_controller::msg::to_yaml() instead")]]
inline std::string to_yaml(const arm_controller::msg::WristTorqueBreakdown & msg)
{
  return arm_controller::msg::to_yaml(msg);
}

template<>
inline const char * data_type<arm_controller::msg::WristTorqueBreakdown>()
{
  return "arm_controller::msg::WristTorqueBreakdown";
}

template<>
inline const char * name<arm_controller::msg::WristTorqueBreakdown>()
{
  return "arm_controller/msg/WristTorqueBreakdown";
}

template<>
struct has_fixed_size<arm_controller::msg::WristTorqueBreakdown>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<arm_controller::msg::WristTorqueBreakdown>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<arm_controller::msg::WristTorqueBreakdown>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__TRAITS_HPP_
