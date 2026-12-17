// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from motor_pcan:msg/MotorState.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__STRUCT_HPP_
#define MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__STRUCT_HPP_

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
# define DEPRECATED__motor_pcan__msg__MotorState __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__msg__MotorState __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MotorState_
{
  using Type = MotorState_<ContainerAllocator>;

  explicit MotorState_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->online = false;
      this->enabled = false;
      this->drive_state = 0;
      this->position = 0.0f;
      this->velocity = 0.0f;
      this->torque = 0.0f;
      this->mos_temperature = 0.0f;
      this->coil_temperature = 0.0f;
    }
  }

  explicit MotorState_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->online = false;
      this->enabled = false;
      this->drive_state = 0;
      this->position = 0.0f;
      this->velocity = 0.0f;
      this->torque = 0.0f;
      this->mos_temperature = 0.0f;
      this->coil_temperature = 0.0f;
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _online_type =
    bool;
  _online_type online;
  using _enabled_type =
    bool;
  _enabled_type enabled;
  using _drive_state_type =
    uint8_t;
  _drive_state_type drive_state;
  using _position_type =
    float;
  _position_type position;
  using _velocity_type =
    float;
  _velocity_type velocity;
  using _torque_type =
    float;
  _torque_type torque;
  using _mos_temperature_type =
    float;
  _mos_temperature_type mos_temperature;
  using _coil_temperature_type =
    float;
  _coil_temperature_type coil_temperature;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__online(
    const bool & _arg)
  {
    this->online = _arg;
    return *this;
  }
  Type & set__enabled(
    const bool & _arg)
  {
    this->enabled = _arg;
    return *this;
  }
  Type & set__drive_state(
    const uint8_t & _arg)
  {
    this->drive_state = _arg;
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
  Type & set__mos_temperature(
    const float & _arg)
  {
    this->mos_temperature = _arg;
    return *this;
  }
  Type & set__coil_temperature(
    const float & _arg)
  {
    this->coil_temperature = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    motor_pcan::msg::MotorState_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::msg::MotorState_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::msg::MotorState_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::msg::MotorState_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::MotorState_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::MotorState_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::msg::MotorState_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::msg::MotorState_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::msg::MotorState_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::msg::MotorState_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__msg__MotorState
    std::shared_ptr<motor_pcan::msg::MotorState_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__msg__MotorState
    std::shared_ptr<motor_pcan::msg::MotorState_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MotorState_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->online != other.online) {
      return false;
    }
    if (this->enabled != other.enabled) {
      return false;
    }
    if (this->drive_state != other.drive_state) {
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
    if (this->mos_temperature != other.mos_temperature) {
      return false;
    }
    if (this->coil_temperature != other.coil_temperature) {
      return false;
    }
    return true;
  }
  bool operator!=(const MotorState_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MotorState_

// alias to use template instance with default allocator
using MotorState =
  motor_pcan::msg::MotorState_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__MSG__DETAIL__MOTOR_STATE__STRUCT_HPP_
