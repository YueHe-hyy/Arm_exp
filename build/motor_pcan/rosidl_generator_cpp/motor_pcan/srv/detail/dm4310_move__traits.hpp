// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from motor_pcan:srv/Dm4310Move.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__TRAITS_HPP_
#define MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "motor_pcan/srv/detail/dm4310_move__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace motor_pcan
{

namespace srv
{

inline void to_flow_style_yaml(
  const Dm4310Move_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: target_deg
  {
    out << "target_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.target_deg, out);
    out << ", ";
  }

  // member: override_gains
  {
    out << "override_gains: ";
    rosidl_generator_traits::value_to_yaml(msg.override_gains, out);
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
  const Dm4310Move_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: target_deg
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_deg: ";
    rosidl_generator_traits::value_to_yaml(msg.target_deg, out);
    out << "\n";
  }

  // member: override_gains
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "override_gains: ";
    rosidl_generator_traits::value_to_yaml(msg.override_gains, out);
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

inline std::string to_yaml(const Dm4310Move_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace motor_pcan

namespace rosidl_generator_traits
{

[[deprecated("use motor_pcan::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const motor_pcan::srv::Dm4310Move_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::srv::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::srv::Dm4310Move_Request & msg)
{
  return motor_pcan::srv::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::srv::Dm4310Move_Request>()
{
  return "motor_pcan::srv::Dm4310Move_Request";
}

template<>
inline const char * name<motor_pcan::srv::Dm4310Move_Request>()
{
  return "motor_pcan/srv/Dm4310Move_Request";
}

template<>
struct has_fixed_size<motor_pcan::srv::Dm4310Move_Request>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<motor_pcan::srv::Dm4310Move_Request>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<motor_pcan::srv::Dm4310Move_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace motor_pcan
{

namespace srv
{

inline void to_flow_style_yaml(
  const Dm4310Move_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: message
  {
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Dm4310Move_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << "\n";
  }

  // member: message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Dm4310Move_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace motor_pcan

namespace rosidl_generator_traits
{

[[deprecated("use motor_pcan::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const motor_pcan::srv::Dm4310Move_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  motor_pcan::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use motor_pcan::srv::to_yaml() instead")]]
inline std::string to_yaml(const motor_pcan::srv::Dm4310Move_Response & msg)
{
  return motor_pcan::srv::to_yaml(msg);
}

template<>
inline const char * data_type<motor_pcan::srv::Dm4310Move_Response>()
{
  return "motor_pcan::srv::Dm4310Move_Response";
}

template<>
inline const char * name<motor_pcan::srv::Dm4310Move_Response>()
{
  return "motor_pcan/srv/Dm4310Move_Response";
}

template<>
struct has_fixed_size<motor_pcan::srv::Dm4310Move_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<motor_pcan::srv::Dm4310Move_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<motor_pcan::srv::Dm4310Move_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<motor_pcan::srv::Dm4310Move>()
{
  return "motor_pcan::srv::Dm4310Move";
}

template<>
inline const char * name<motor_pcan::srv::Dm4310Move>()
{
  return "motor_pcan/srv/Dm4310Move";
}

template<>
struct has_fixed_size<motor_pcan::srv::Dm4310Move>
  : std::integral_constant<
    bool,
    has_fixed_size<motor_pcan::srv::Dm4310Move_Request>::value &&
    has_fixed_size<motor_pcan::srv::Dm4310Move_Response>::value
  >
{
};

template<>
struct has_bounded_size<motor_pcan::srv::Dm4310Move>
  : std::integral_constant<
    bool,
    has_bounded_size<motor_pcan::srv::Dm4310Move_Request>::value &&
    has_bounded_size<motor_pcan::srv::Dm4310Move_Response>::value
  >
{
};

template<>
struct is_service<motor_pcan::srv::Dm4310Move>
  : std::true_type
{
};

template<>
struct is_service_request<motor_pcan::srv::Dm4310Move_Request>
  : std::true_type
{
};

template<>
struct is_service_response<motor_pcan::srv::Dm4310Move_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__TRAITS_HPP_
