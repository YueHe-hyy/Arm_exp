// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__STRUCT_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__STRUCT_HPP_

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
# define DEPRECATED__motor_pcan__msg__MotorControlState __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__msg__MotorControlState __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MotorControlState_
{
  using Type = MotorControlState_<ContainerAllocator>;

  explicit MotorControlState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->enable_sequence = 0ull;
      std::fill<typename std::array<double, 3>::iterator, double>(this->velocity_command_native.begin(), this->velocity_command_native.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->velocity_feedback_native.begin(), this->velocity_feedback_native.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->motor_kd.begin(), this->motor_kd.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->gravity_feedforward_nm.begin(), this->gravity_feedforward_nm.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->modeled_total_torque_nm.begin(), this->modeled_total_torque_nm.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->feedback_torque_nm.begin(), this->feedback_torque_nm.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->feedback_age_sec.begin(), this->feedback_age_sec.end(), 0.0);
    }
  }

  explicit MotorControlState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    velocity_command_native(_alloc),
    velocity_feedback_native(_alloc),
    motor_kd(_alloc),
    gravity_feedforward_nm(_alloc),
    modeled_total_torque_nm(_alloc),
    feedback_torque_nm(_alloc),
    feedback_age_sec(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->enable_sequence = 0ull;
      std::fill<typename std::array<double, 3>::iterator, double>(this->velocity_command_native.begin(), this->velocity_command_native.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->velocity_feedback_native.begin(), this->velocity_feedback_native.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->motor_kd.begin(), this->motor_kd.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->gravity_feedforward_nm.begin(), this->gravity_feedforward_nm.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->modeled_total_torque_nm.begin(), this->modeled_total_torque_nm.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->feedback_torque_nm.begin(), this->feedback_torque_nm.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->feedback_age_sec.begin(), this->feedback_age_sec.end(), 0.0);
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _enable_sequence_type =
    uint64_t;
  _enable_sequence_type enable_sequence;
  using _velocity_command_native_type =
    std::array<double, 3>;
  _velocity_command_native_type velocity_command_native;
  using _velocity_feedback_native_type =
    std::array<double, 3>;
  _velocity_feedback_native_type velocity_feedback_native;
  using _motor_kd_type =
    std::array<double, 3>;
  _motor_kd_type motor_kd;
  using _gravity_feedforward_nm_type =
    std::array<double, 3>;
  _gravity_feedforward_nm_type gravity_feedforward_nm;
  using _modeled_total_torque_nm_type =
    std::array<double, 3>;
  _modeled_total_torque_nm_type modeled_total_torque_nm;
  using _feedback_torque_nm_type =
    std::array<double, 3>;
  _feedback_torque_nm_type feedback_torque_nm;
  using _feedback_age_sec_type =
    std::array<double, 3>;
  _feedback_age_sec_type feedback_age_sec;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__enable_sequence(
    const uint64_t & _arg)
  {
    this->enable_sequence = _arg;
    return *this;
  }
  Type & set__velocity_command_native(
    const std::array<double, 3> & _arg)
  {
    this->velocity_command_native = _arg;
    return *this;
  }
  Type & set__velocity_feedback_native(
    const std::array<double, 3> & _arg)
  {
    this->velocity_feedback_native = _arg;
    return *this;
  }
  Type & set__motor_kd(
    const std::array<double, 3> & _arg)
  {
    this->motor_kd = _arg;
    return *this;
  }
  Type & set__gravity_feedforward_nm(
    const std::array<double, 3> & _arg)
  {
    this->gravity_feedforward_nm = _arg;
    return *this;
  }
  Type & set__modeled_total_torque_nm(
    const std::array<double, 3> & _arg)
  {
    this->modeled_total_torque_nm = _arg;
    return *this;
  }
  Type & set__feedback_torque_nm(
    const std::array<double, 3> & _arg)
  {
    this->feedback_torque_nm = _arg;
    return *this;
  }
  Type & set__feedback_age_sec(
    const std::array<double, 3> & _arg)
  {
    this->feedback_age_sec = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    motor_pcan::msg::MotorControlState_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::msg::MotorControlState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::MotorControlState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::MotorControlState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__msg__MotorControlState
    std::shared_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__msg__MotorControlState
    std::shared_ptr<motor_pcan::msg::MotorControlState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MotorControlState_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->enable_sequence != other.enable_sequence) {
      return false;
    }
    if (this->velocity_command_native != other.velocity_command_native) {
      return false;
    }
    if (this->velocity_feedback_native != other.velocity_feedback_native) {
      return false;
    }
    if (this->motor_kd != other.motor_kd) {
      return false;
    }
    if (this->gravity_feedforward_nm != other.gravity_feedforward_nm) {
      return false;
    }
    if (this->modeled_total_torque_nm != other.modeled_total_torque_nm) {
      return false;
    }
    if (this->feedback_torque_nm != other.feedback_torque_nm) {
      return false;
    }
    if (this->feedback_age_sec != other.feedback_age_sec) {
      return false;
    }
    return true;
  }
  bool operator!=(const MotorControlState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MotorControlState_

// alias to use template instance with default allocator
using MotorControlState =
  motor_pcan::msg::MotorControlState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_CONTROL_STATE__STRUCT_HPP_
