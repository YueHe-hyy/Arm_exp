// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__STRUCT_HPP_
#define MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__motor_pcan__msg__ArmCommand __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__msg__ArmCommand __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct ArmCommand_
{
  using Type = ArmCommand_<ContainerAllocator>;

  explicit ArmCommand_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 3>::iterator, std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>(this->motor_name.begin(), this->motor_name.end(), "");
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_angle.begin(), this->joint_angle.end(), 0.0f);
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_velocity.begin(), this->joint_velocity.end(), 0.0f);
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_torque.begin(), this->joint_torque.end(), 0.0f);
    }
  }

  explicit ArmCommand_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : motor_name(_alloc),
    joint_angle(_alloc),
    joint_velocity(_alloc),
    joint_torque(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 3>::iterator, std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>(this->motor_name.begin(), this->motor_name.end(), "");
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_angle.begin(), this->joint_angle.end(), 0.0f);
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_velocity.begin(), this->joint_velocity.end(), 0.0f);
      std::fill<typename std::array<float, 3>::iterator, float>(this->joint_torque.begin(), this->joint_torque.end(), 0.0f);
    }
  }

  // field types and members
  using _motor_name_type =
    std::array<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 3>;
  _motor_name_type motor_name;
  using _joint_angle_type =
    std::array<float, 3>;
  _joint_angle_type joint_angle;
  using _joint_velocity_type =
    std::array<float, 3>;
  _joint_velocity_type joint_velocity;
  using _joint_torque_type =
    std::array<float, 3>;
  _joint_torque_type joint_torque;

  // setters for named parameter idiom
  Type & set__motor_name(
    const std::array<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, 3> & _arg)
  {
    this->motor_name = _arg;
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
  Type & set__joint_torque(
    const std::array<float, 3> & _arg)
  {
    this->joint_torque = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    motor_pcan::msg::ArmCommand_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::msg::ArmCommand_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::ArmCommand_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::ArmCommand_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__msg__ArmCommand
    std::shared_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__msg__ArmCommand
    std::shared_ptr<motor_pcan::msg::ArmCommand_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const ArmCommand_ & other) const
  {
    if (this->motor_name != other.motor_name) {
      return false;
    }
    if (this->joint_angle != other.joint_angle) {
      return false;
    }
    if (this->joint_velocity != other.joint_velocity) {
      return false;
    }
    if (this->joint_torque != other.joint_torque) {
      return false;
    }
    return true;
  }
  bool operator!=(const ArmCommand_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct ArmCommand_

// alias to use template instance with default allocator
using ArmCommand =
  motor_pcan::msg::ArmCommand_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__ARM_COMMAND__STRUCT_HPP_
