// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from motor_pcan:msg/ArmState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_STATE__TRAITS_HPP_
#define MOTOR_PCAN__MSG__DETAIL__ARM_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "motor_pcan/msg/detail/arm_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace motor_pcan
{

namespace msg
{

inline void to_flow_style_yaml(
  const ArmState & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: joint_angle
  {
    if (msg.joint_angle.size() == 0) {
      out << "joint_angle: []";
    } else {
      out << "joint_angle: [";
      size_t pending_items = msg.joint_angle.size();
      for (auto item : msg.joint_angle) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: joint_velocity
  {
    if (msg.joint_velocity.size() == 0) {
      out << "joint_velocity: []";
    } else {
      out << "joint_velocity: [";
      size_t pending_items = msg.joint_velocity.size();
      for (auto item : msg.joint_velocity) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: enable_sequence
  {
    out << "enable_sequence: ";
    rosidl_generator_traits::value_to_yaml(msg.enable_sequence, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ArmState & msg,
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

  // member: joint_angle
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_angle.size() == 0) {
      out << "joint_angle: []\n";
    } else {
      out << "joint_angle:\n";
      for (auto item : msg.joint_angle) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: joint_velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_velocity.size() == 0) {
      out << "joint_velocity: []\n";
    } else {
      out << "joint_velocity:\n";
      for (auto item : msg.joint_velocity) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: enable_sequence
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enable_sequence: ";
    rosidl_generator_traits::value_to_yaml(msg.enable_sequence, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ArmState & msg, bool use_flow_style = false)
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

}  // namespace motor_pcan

namespace rosidl_generator_traits
{

[[deprecated("use motor_pcan::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const motor_pcan::msg::ArmState & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::msg::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::msg::ArmState & msg)
{
  return motor_pcan::msg::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::msg::ArmState>()
{
  return "motor_pcan::msg::ArmState";
}

template<>
inline const char * name<motor_pcan::msg::ArmState>()
{
  return "motor_pcan/msg/ArmState";
}

template<>
struct has_fixed_size<motor_pcan::msg::ArmState>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<motor_pcan::msg::ArmState>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<motor_pcan::msg::ArmState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_STATE__TRAITS_HPP_
