// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__TRAITS_HPP_
#define MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "motor_pcan/msg/detail/arm_command__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace motor_pcan
{

namespace msg
{

inline void to_flow_style_yaml(
  const ArmCommand & msg,
  std::ostream & out)
{
  out << "{";
  // member: motor_name
  {
    if (msg.motor_name.size() == 0) {
      out << "motor_name: []";
    } else {
      out << "motor_name: [";
      size_t pending_items = msg.motor_name.size();
      for (auto item : msg.motor_name) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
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

  // member: joint_torque
  {
    if (msg.joint_torque.size() == 0) {
      out << "joint_torque: []";
    } else {
      out << "joint_torque: [";
      size_t pending_items = msg.joint_torque.size();
      for (auto item : msg.joint_torque) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const ArmCommand & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: motor_name
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.motor_name.size() == 0) {
      out << "motor_name: []\n";
    } else {
      out << "motor_name:\n";
      for (auto item : msg.motor_name) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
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

  // member: joint_torque
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.joint_torque.size() == 0) {
      out << "joint_torque: []\n";
    } else {
      out << "joint_torque:\n";
      for (auto item : msg.joint_torque) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const ArmCommand & msg, bool use_flow_style = false)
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
  const motor_pcan::msg::ArmCommand & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::msg::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::msg::ArmCommand & msg)
{
  return motor_pcan::msg::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::msg::ArmCommand>()
{
  return "motor_pcan::msg::ArmCommand";
}

template<>
inline const char * name<motor_pcan::msg::ArmCommand>()
{
  return "motor_pcan/msg/ArmCommand";
}

template<>
struct has_fixed_size<motor_pcan::msg::ArmCommand>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<motor_pcan::msg::ArmCommand>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<motor_pcan::msg::ArmCommand>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__TRAITS_HPP_
