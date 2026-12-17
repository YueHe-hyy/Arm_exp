// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__STRUCT_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__STRUCT_HPP_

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
# define DEPRECATED__arm_controller__msg__WristTorqueBreakdown __attribute__((deprecated))
#else
# define DEPRECATED__arm_controller__msg__WristTorqueBreakdown __declspec(deprecated)
#endif

namespace arm_controller
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct WristTorqueBreakdown_
{
  using Type = WristTorqueBreakdown_<ContainerAllocator>;

  explicit WristTorqueBreakdown_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->m31_u1 = 0.0;
      this->m32_u2 = 0.0;
      this->m33_u3 = 0.0;
      this->coriolis = 0.0;
      this->gravity = 0.0;
      this->other_compensation = 0.0;
      this->before_controller_limit = 0.0;
      this->after_controller_limit = 0.0;
      this->fsm_compensation = 0.0;
      this->controller_command = 0.0;
    }
  }

  explicit WristTorqueBreakdown_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->m31_u1 = 0.0;
      this->m32_u2 = 0.0;
      this->m33_u3 = 0.0;
      this->coriolis = 0.0;
      this->gravity = 0.0;
      this->other_compensation = 0.0;
      this->before_controller_limit = 0.0;
      this->after_controller_limit = 0.0;
      this->fsm_compensation = 0.0;
      this->controller_command = 0.0;
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _m31_u1_type =
    double;
  _m31_u1_type m31_u1;
  using _m32_u2_type =
    double;
  _m32_u2_type m32_u2;
  using _m33_u3_type =
    double;
  _m33_u3_type m33_u3;
  using _coriolis_type =
    double;
  _coriolis_type coriolis;
  using _gravity_type =
    double;
  _gravity_type gravity;
  using _other_compensation_type =
    double;
  _other_compensation_type other_compensation;
  using _before_controller_limit_type =
    double;
  _before_controller_limit_type before_controller_limit;
  using _after_controller_limit_type =
    double;
  _after_controller_limit_type after_controller_limit;
  using _fsm_compensation_type =
    double;
  _fsm_compensation_type fsm_compensation;
  using _controller_command_type =
    double;
  _controller_command_type controller_command;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__m31_u1(
    const double & _arg)
  {
    this->m31_u1 = _arg;
    return *this;
  }
  Type & set__m32_u2(
    const double & _arg)
  {
    this->m32_u2 = _arg;
    return *this;
  }
  Type & set__m33_u3(
    const double & _arg)
  {
    this->m33_u3 = _arg;
    return *this;
  }
  Type & set__coriolis(
    const double & _arg)
  {
    this->coriolis = _arg;
    return *this;
  }
  Type & set__gravity(
    const double & _arg)
  {
    this->gravity = _arg;
    return *this;
  }
  Type & set__other_compensation(
    const double & _arg)
  {
    this->other_compensation = _arg;
    return *this;
  }
  Type & set__before_controller_limit(
    const double & _arg)
  {
    this->before_controller_limit = _arg;
    return *this;
  }
  Type & set__after_controller_limit(
    const double & _arg)
  {
    this->after_controller_limit = _arg;
    return *this;
  }
  Type & set__fsm_compensation(
    const double & _arg)
  {
    this->fsm_compensation = _arg;
    return *this;
  }
  Type & set__controller_command(
    const double & _arg)
  {
    this->controller_command = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator> *;
  using ConstRawPtr =
    const arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__arm_controller__msg__WristTorqueBreakdown
    std::shared_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__arm_controller__msg__WristTorqueBreakdown
    std::shared_ptr<arm_controller::msg::WristTorqueBreakdown_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const WristTorqueBreakdown_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->m31_u1 != other.m31_u1) {
      return false;
    }
    if (this->m32_u2 != other.m32_u2) {
      return false;
    }
    if (this->m33_u3 != other.m33_u3) {
      return false;
    }
    if (this->coriolis != other.coriolis) {
      return false;
    }
    if (this->gravity != other.gravity) {
      return false;
    }
    if (this->other_compensation != other.other_compensation) {
      return false;
    }
    if (this->before_controller_limit != other.before_controller_limit) {
      return false;
    }
    if (this->after_controller_limit != other.after_controller_limit) {
      return false;
    }
    if (this->fsm_compensation != other.fsm_compensation) {
      return false;
    }
    if (this->controller_command != other.controller_command) {
      return false;
    }
    return true;
  }
  bool operator!=(const WristTorqueBreakdown_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct WristTorqueBreakdown_

// alias to use template instance with default allocator
using WristTorqueBreakdown =
  arm_controller::msg::WristTorqueBreakdown_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace arm_controller

#endif  // ARM_CONTROLLER__MSG__DETAIL__WRIST_TORQUE_BREAKDOWN__STRUCT_HPP_
