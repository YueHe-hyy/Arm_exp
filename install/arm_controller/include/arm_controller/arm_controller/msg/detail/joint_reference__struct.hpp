// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from arm_controller:msg/JointReference.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__STRUCT_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__STRUCT_HPP_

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
# define DEPRECATED__arm_controller__msg__JointReference __attribute__((deprecated))
#else
# define DEPRECATED__arm_controller__msg__JointReference __declspec(deprecated)
#endif

namespace arm_controller
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct JointReference_
{
  using Type = JointReference_<ContainerAllocator>;

  explicit JointReference_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<double, 3>::iterator, double>(this->joint_angle.begin(), this->joint_angle.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->joint_velocity.begin(), this->joint_velocity.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->joint_acceleration.begin(), this->joint_acceleration.end(), 0.0);
    }
  }

  explicit JointReference_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    joint_angle(_alloc),
    joint_velocity(_alloc),
    joint_acceleration(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      std::fill<typename std::array<double, 3>::iterator, double>(this->joint_angle.begin(), this->joint_angle.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->joint_velocity.begin(), this->joint_velocity.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->joint_acceleration.begin(), this->joint_acceleration.end(), 0.0);
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _joint_angle_type =
    std::array<double, 3>;
  _joint_angle_type joint_angle;
  using _joint_velocity_type =
    std::array<double, 3>;
  _joint_velocity_type joint_velocity;
  using _joint_acceleration_type =
    std::array<double, 3>;
  _joint_acceleration_type joint_acceleration;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__joint_angle(
    const std::array<double, 3> & _arg)
  {
    this->joint_angle = _arg;
    return *this;
  }
  Type & set__joint_velocity(
    const std::array<double, 3> & _arg)
  {
    this->joint_velocity = _arg;
    return *this;
  }
  Type & set__joint_acceleration(
    const std::array<double, 3> & _arg)
  {
    this->joint_acceleration = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    arm_controller::msg::JointReference_<ContainerAllocator> *;
  using ConstRawPtr =
    const arm_controller::msg::JointReference_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<arm_controller::msg::JointReference_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<arm_controller::msg::JointReference_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      arm_controller::msg::JointReference_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<arm_controller::msg::JointReference_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      arm_controller::msg::JointReference_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<arm_controller::msg::JointReference_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<arm_controller::msg::JointReference_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<arm_controller::msg::JointReference_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__arm_controller__msg__JointReference
    std::shared_ptr<arm_controller::msg::JointReference_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__arm_controller__msg__JointReference
    std::shared_ptr<arm_controller::msg::JointReference_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const JointReference_ & other) const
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
    if (this->joint_acceleration != other.joint_acceleration) {
      return false;
    }
    return true;
  }
  bool operator!=(const JointReference_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct JointReference_

// alias to use template instance with default allocator
using JointReference =
  arm_controller::msg::JointReference_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace arm_controller

#endif  // ARM_CONTROLLER__MSG__DETAIL__JOINT_REFERENCE__STRUCT_HPP_
