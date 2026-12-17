// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from motor_pcan:msg/MotorState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__TRAITS_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "motor_pcan/msg/detail/motor_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace motor_pcan
{

namespace msg
{

inline void to_flow_style_yaml(
  const MotorState & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: online
  {
    out << "online: ";
    rosidl_generator_traits::value_to_yaml(msg.online, out);
    out << ", ";
  }

  // member: enabled
  {
    out << "enabled: ";
    rosidl_generator_traits::value_to_yaml(msg.enabled, out);
    out << ", ";
  }

  // member: drive_state
  {
    out << "drive_state: ";
    rosidl_generator_traits::value_to_yaml(msg.drive_state, out);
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

  // member: mos_temperature
  {
    out << "mos_temperature: ";
    rosidl_generator_traits::value_to_yaml(msg.mos_temperature, out);
    out << ", ";
  }

  // member: coil_temperature
  {
    out << "coil_temperature: ";
    rosidl_generator_traits::value_to_yaml(msg.coil_temperature, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const MotorState & msg,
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

  // member: online
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "online: ";
    rosidl_generator_traits::value_to_yaml(msg.online, out);
    out << "\n";
  }

  // member: enabled
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enabled: ";
    rosidl_generator_traits::value_to_yaml(msg.enabled, out);
    out << "\n";
  }

  // member: drive_state
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "drive_state: ";
    rosidl_generator_traits::value_to_yaml(msg.drive_state, out);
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

  // member: mos_temperature
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mos_temperature: ";
    rosidl_generator_traits::value_to_yaml(msg.mos_temperature, out);
    out << "\n";
  }

  // member: coil_temperature
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "coil_temperature: ";
    rosidl_generator_traits::value_to_yaml(msg.coil_temperature, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const MotorState & msg, bool use_flow_style = false)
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
  const motor_pcan::msg::MotorState & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::msg::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::msg::MotorState & msg)
{
  return motor_pcan::msg::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::msg::MotorState>()
{
  return "motor_pcan::msg::MotorState";
}

template<>
inline const char * name<motor_pcan::msg::MotorState>()
{
  return "motor_pcan/msg/MotorState";
}

template<>
struct has_fixed_size<motor_pcan::msg::MotorState>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<motor_pcan::msg::MotorState>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<motor_pcan::msg::MotorState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__TRAITS_HPP_
