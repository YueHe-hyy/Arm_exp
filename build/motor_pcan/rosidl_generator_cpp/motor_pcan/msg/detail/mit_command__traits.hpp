// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from motor_pcan:msg/MitCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__TRAITS_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "motor_pcan/msg/detail/mit_command__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace motor_pcan
{

namespace msg
{

inline void to_flow_style_yaml(
  const MitCommand & msg,
  std::ostream & out)
{
  out << "{";
  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: position
  {
    out << "position: ";
    rosidl_generator_traits::value_to_yaml(msg.position, out);
    out << ", ";
  }

  // member: velocity
  {
    out << "velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.velocity, out);
    out << ", ";
  }

  // member: torque
  {
    out << "torque: ";
    rosidl_generator_traits::value_to_yaml(msg.torque, out);
    out << ", ";
  }

  // member: kp
  {
    out << "kp: ";
    rosidl_generator_traits::value_to_yaml(msg.kp, out);
    out << ", ";
  }

  // member: kd
  {
    out << "kd: ";
    rosidl_generator_traits::value_to_yaml(msg.kd, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const MitCommand & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: position
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "position: ";
    rosidl_generator_traits::value_to_yaml(msg.position, out);
    out << "\n";
  }

  // member: velocity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "velocity: ";
    rosidl_generator_traits::value_to_yaml(msg.velocity, out);
    out << "\n";
  }

  // member: torque
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "torque: ";
    rosidl_generator_traits::value_to_yaml(msg.torque, out);
    out << "\n";
  }

  // member: kp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "kp: ";
    rosidl_generator_traits::value_to_yaml(msg.kp, out);
    out << "\n";
  }

  // member: kd
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "kd: ";
    rosidl_generator_traits::value_to_yaml(msg.kd, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const MitCommand & msg, bool use_flow_style = false)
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
  const motor_pcan::msg::MitCommand & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::msg::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::msg::MitCommand & msg)
{
  return motor_pcan::msg::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::msg::MitCommand>()
{
  return "motor_pcan::msg::MitCommand";
}

template<>
inline const char * name<motor_pcan::msg::MitCommand>()
{
  return "motor_pcan/msg/MitCommand";
}

template<>
struct has_fixed_size<motor_pcan::msg::MitCommand>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<motor_pcan::msg::MitCommand>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<motor_pcan::msg::MitCommand>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__TRAITS_HPP_
