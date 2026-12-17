// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from motor_pcan:msg/MitCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__STRUCT_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__motor_pcan__msg__MitCommand __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__msg__MitCommand __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MitCommand_
{
  using Type = MitCommand_<ContainerAllocator>;

  explicit MitCommand_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = 0;
      this->position = 0.0f;
      this->velocity = 0.0f;
      this->torque = 0.0f;
      this->kp = 0.0f;
      this->kd = 0.0f;
    }
  }

  explicit MitCommand_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = 0;
      this->position = 0.0f;
      this->velocity = 0.0f;
      this->torque = 0.0f;
      this->kp = 0.0f;
      this->kd = 0.0f;
    }
  }

  // field types and members
  using _mode_type =
    uint8_t;
  _mode_type mode;
  using _position_type =
    float;
  _position_type position;
  using _velocity_type =
    float;
  _velocity_type velocity;
  using _torque_type =
    float;
  _torque_type torque;
  using _kp_type =
    float;
  _kp_type kp;
  using _kd_type =
    float;
  _kd_type kd;

  // setters for named parameter idiom
  Type & set__mode(
    const uint8_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__position(
    const float & _arg)
  {
    this->position = _arg;
    return *this;
  }
  Type & set__velocity(
    const float & _arg)
  {
    this->velocity = _arg;
    return *this;
  }
  Type & set__torque(
    const float & _arg)
  {
    this->torque = _arg;
    return *this;
  }
  Type & set__kp(
    const float & _arg)
  {
    this->kp = _arg;
    return *this;
  }
  Type & set__kd(
    const float & _arg)
  {
    this->kd = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t MIT =
    1u;
  static constexpr uint8_t MIT_POS =
    2u;
  static constexpr uint8_t MIT_POS_SPD =
    3u;

  // pointer types
  using RawPtr =
    motor_pcan::msg::MitCommand_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::msg::MitCommand_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::MitCommand_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::MitCommand_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__msg__MitCommand
    std::shared_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__msg__MitCommand
    std::shared_ptr<motor_pcan::msg::MitCommand_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MitCommand_ & other) const
  {
    if (this->mode != other.mode) {
      return false;
    }
    if (this->position != other.position) {
      return false;
    }
    if (this->velocity != other.velocity) {
      return false;
    }
    if (this->torque != other.torque) {
      return false;
    }
    if (this->kp != other.kp) {
      return false;
    }
    if (this->kd != other.kd) {
      return false;
    }
    return true;
  }
  bool operator!=(const MitCommand_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MitCommand_

// alias to use template instance with default allocator
using MitCommand =
  motor_pcan::msg::MitCommand_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MitCommand_<ContainerAllocator>::MIT;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MitCommand_<ContainerAllocator>::MIT_POS;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t MitCommand_<ContainerAllocator>::MIT_POS_SPD;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__MIT_COMMAND__STRUCT_HPP_
