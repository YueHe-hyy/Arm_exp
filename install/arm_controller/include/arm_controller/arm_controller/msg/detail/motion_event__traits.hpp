// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from arm_controller:msg/MotionEvent.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__TRAITS_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "arm_controller/msg/detail/motion_event__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace arm_controller
{

namespace msg
{

inline void to_flow_style_yaml(
  const MotionEvent & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: event
  {
    out << "event: ";
    rosidl_generator_traits::value_to_yaml(msg.event, out);
    out << ", ";
  }

  // member: kp
  {
    if (msg.kp.size() == 0) {
      out << "kp: []";
    } else {
      out << "kp: [";
      size_t pending_items = msg.kp.size();
      for (auto item : msg.kp) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: kd
  {
    if (msg.kd.size() == 0) {
      out << "kd: []";
    } else {
      out << "kd: [";
      size_t pending_items = msg.kd.size();
      for (auto item : msg.kd) {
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
  const MotionEvent & msg,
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

  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: event
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "event: ";
    rosidl_generator_traits::value_to_yaml(msg.event, out);
    out << "\n";
  }

  // member: kp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.kp.size() == 0) {
      out << "kp: []\n";
    } else {
      out << "kp:\n";
      for (auto item : msg.kp) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: kd
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.kd.size() == 0) {
      out << "kd: []\n";
    } else {
      out << "kd:\n";
      for (auto item : msg.kd) {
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

inline std::string to_yaml(const MotionEvent & msg, bool use_flow_style = false)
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
  const arm_controller::msg::MotionEvent & msg,
  std::ostream & out, size_t indentation = 0)
{
  arm_controller::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use arm_controller::msg::to_yaml() instead")]]
inline std::string to_yaml(const arm_controller::msg::MotionEvent & msg)
{
  return arm_controller::msg::to_yaml(msg);
}

template<>
inline const char * data_type<arm_controller::msg::MotionEvent>()
{
  return "arm_controller::msg::MotionEvent";
}

template<>
inline const char * name<arm_controller::msg::MotionEvent>()
{
  return "arm_controller/msg/MotionEvent";
}

template<>
struct has_fixed_size<arm_controller::msg::MotionEvent>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<arm_controller::msg::MotionEvent>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<arm_controller::msg::MotionEvent>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__TRAITS_HPP_
