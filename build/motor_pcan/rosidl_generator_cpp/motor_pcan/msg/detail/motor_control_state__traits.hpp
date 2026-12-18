// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__TRAITS_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "motor_pcan/msg/detail/motor_control_state__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace motor_pcan
{

namespace msg
{

inline void to_flow_style_yaml(
  const MotorControlState & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: enable_sequence
  {
    out << "enable_sequence: ";
    rosidl_generator_traits::value_to_yaml(msg.enable_sequence, out);
    out << ", ";
  }

  // member: velocity_command_native
  {
    if (msg.velocity_command_native.size() == 0) {
      out << "velocity_command_native: []";
    } else {
      out << "velocity_command_native: [";
      size_t pending_items = msg.velocity_command_native.size();
      for (auto item : msg.velocity_command_native) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: velocity_feedback_native
  {
    if (msg.velocity_feedback_native.size() == 0) {
      out << "velocity_feedback_native: []";
    } else {
      out << "velocity_feedback_native: [";
      size_t pending_items = msg.velocity_feedback_native.size();
      for (auto item : msg.velocity_feedback_native) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: motor_kd
  {
    if (msg.motor_kd.size() == 0) {
      out << "motor_kd: []";
    } else {
      out << "motor_kd: [";
      size_t pending_items = msg.motor_kd.size();
      for (auto item : msg.motor_kd) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: gravity_feedforward_nm
  {
    if (msg.gravity_feedforward_nm.size() == 0) {
      out << "gravity_feedforward_nm: []";
    } else {
      out << "gravity_feedforward_nm: [";
      size_t pending_items = msg.gravity_feedforward_nm.size();
      for (auto item : msg.gravity_feedforward_nm) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: modeled_total_torque_nm
  {
    if (msg.modeled_total_torque_nm.size() == 0) {
      out << "modeled_total_torque_nm: []";
    } else {
      out << "modeled_total_torque_nm: [";
      size_t pending_items = msg.modeled_total_torque_nm.size();
      for (auto item : msg.modeled_total_torque_nm) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: feedback_torque_nm
  {
    if (msg.feedback_torque_nm.size() == 0) {
      out << "feedback_torque_nm: []";
    } else {
      out << "feedback_torque_nm: [";
      size_t pending_items = msg.feedback_torque_nm.size();
      for (auto item : msg.feedback_torque_nm) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: feedback_age_sec
  {
    if (msg.feedback_age_sec.size() == 0) {
      out << "feedback_age_sec: []";
    } else {
      out << "feedback_age_sec: [";
      size_t pending_items = msg.feedback_age_sec.size();
      for (auto item : msg.feedback_age_sec) {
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
  const MotorControlState & msg,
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

  // member: enable_sequence
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "enable_sequence: ";
    rosidl_generator_traits::value_to_yaml(msg.enable_sequence, out);
    out << "\n";
  }

  // member: velocity_command_native
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.velocity_command_native.size() == 0) {
      out << "velocity_command_native: []\n";
    } else {
      out << "velocity_command_native:\n";
      for (auto item : msg.velocity_command_native) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: velocity_feedback_native
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.velocity_feedback_native.size() == 0) {
      out << "velocity_feedback_native: []\n";
    } else {
      out << "velocity_feedback_native:\n";
      for (auto item : msg.velocity_feedback_native) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: motor_kd
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.motor_kd.size() == 0) {
      out << "motor_kd: []\n";
    } else {
      out << "motor_kd:\n";
      for (auto item : msg.motor_kd) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: gravity_feedforward_nm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.gravity_feedforward_nm.size() == 0) {
      out << "gravity_feedforward_nm: []\n";
    } else {
      out << "gravity_feedforward_nm:\n";
      for (auto item : msg.gravity_feedforward_nm) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: modeled_total_torque_nm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.modeled_total_torque_nm.size() == 0) {
      out << "modeled_total_torque_nm: []\n";
    } else {
      out << "modeled_total_torque_nm:\n";
      for (auto item : msg.modeled_total_torque_nm) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: feedback_torque_nm
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.feedback_torque_nm.size() == 0) {
      out << "feedback_torque_nm: []\n";
    } else {
      out << "feedback_torque_nm:\n";
      for (auto item : msg.feedback_torque_nm) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: feedback_age_sec
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.feedback_age_sec.size() == 0) {
      out << "feedback_age_sec: []\n";
    } else {
      out << "feedback_age_sec:\n";
      for (auto item : msg.feedback_age_sec) {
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

inline std::string to_yaml(const MotorControlState & msg, bool use_flow_style = false)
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
  const motor_pcan::msg::MotorControlState & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::msg::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::msg::MotorControlState & msg)
{
  return motor_pcan::msg::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::msg::MotorControlState>()
{
  return "motor_pcan::msg::MotorControlState";
}

template<>
inline const char * name<motor_pcan::msg::MotorControlState>()
{
  return "motor_pcan/msg/MotorControlState";
}

template<>
struct has_fixed_size<motor_pcan::msg::MotorControlState>
  : std::integral_constant<bool, has_fixed_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct has_bounded_size<motor_pcan::msg::MotorControlState>
  : std::integral_constant<bool, has_bounded_size<builtin_interfaces::msg::Time>::value> {};

template<>
struct is_message<motor_pcan::msg::MotorControlState>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__TRAITS_HPP_
