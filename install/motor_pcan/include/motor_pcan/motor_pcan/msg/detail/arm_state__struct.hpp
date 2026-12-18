// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from motor_pcan:msg/ArmState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_STATE__STRUCT_HPP_
#define MOTOR_PCAN__MSG__DETAIL__ARM_STATE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__motor_pcan__msg__ArmState __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__msg__ArmState __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ArmState_
{
  using Type = ArmState_<ContainerAllocator>;

  explicit ArmState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_angle.begin(), this->joint_angle.end(), 0.0f);
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_velocity.begin(), this->joint_velocity.end(), 0.0f);
      this->enable_sequence = 0ull;
    }
  }

  explicit ArmState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    joint_angle(_alloc),
    joint_velocity(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_angle.begin(), this->joint_angle.end(), 0.0f);
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_velocity.begin(), this->joint_velocity.end(), 0.0f);
      this->enable_sequence = 0ull;
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _joint_angle_type =
    std::array<float, 3>;
  _joint_angle_type joint_angle;
  using _joint_velocity_type =
    std::array<float, 3>;
  _joint_velocity_type joint_velocity;
  using _enable_sequence_type =
    uint64_t;
  _enable_sequence_type enable_sequence;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__joint_angle(
    const std::array<float, 3> & _arg)
  {
    this->joint_angle = _arg;
    return *this;
  }
  Type & set__joint_velocity(
    const std::array<float, 3> & _arg)
  {
    this->joint_velocity = _arg;
    return *this;
  }
  Type & set__enable_sequence(
    const uint64_t & _arg)
  {
    this->enable_sequence = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    motor_pcan::msg::ArmState_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::msg::ArmState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::msg::ArmState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::msg::ArmState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::ArmState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::ArmState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::ArmState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::ArmState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::msg::ArmState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::msg::ArmState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__msg__ArmState
    std::shared_ptr<motor_pcan::msg::ArmState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__msg__ArmState
    std::shared_ptr<motor_pcan::msg::ArmState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ArmState_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->joint_angle != other.joint_angle) {
      return false;
    }
    if (this->joint_velocity != other.joint_velocity) {
      return false;
    }
    if (this->enable_sequence != other.enable_sequence) {
      return false;
    }
    return true;
  }
  bool operator!=(const ArmState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ArmState_

// alias to use template instance with default allocator
using ArmState =
  motor_pcan::msg::ArmState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_STATE__STRUCT_HPP_
