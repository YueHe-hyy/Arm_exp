// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from arm_controller:msg/MotionEvent.idl
// generated code does not contain a copyright notice

#ifndef ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__STRUCT_HPP_
#define ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__STRUCT_HPP_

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
# define DEPRECATED__arm_controller__msg__MotionEvent __attribute__((deprecated))
#else
# define DEPRECATED__arm_controller__msg__MotionEvent __declspec(deprecated)
#endif

namespace arm_controller
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct MotionEvent_
{
  using Type = MotionEvent_<ContainerAllocator>;

  explicit MotionEvent_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = "";
      this->event = "";
      std::fill<typename std::array<double, 3>::iterator, double>(this->kp.begin(), this->kp.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->kd.begin(), this->kd.end(), 0.0);
    }
  }

  explicit MotionEvent_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    mode(_alloc),
    event(_alloc),
    kp(_alloc),
    kd(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = "";
      this->event = "";
      std::fill<typename std::array<double, 3>::iterator, double>(this->kp.begin(), this->kp.end(), 0.0);
      std::fill<typename std::array<double, 3>::iterator, double>(this->kd.begin(), this->kd.end(), 0.0);
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _mode_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _mode_type mode;
  using _event_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _event_type event;
  using _kp_type =
    std::array<double, 3>;
  _kp_type kp;
  using _kd_type =
    std::array<double, 3>;
  _kd_type kd;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__mode(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__event(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->event = _arg;
    return *this;
  }
  Type & set__kp(
    const std::array<double, 3> & _arg)
  {
    this->kp = _arg;
    return *this;
  }
  Type & set__kd(
    const std::array<double, 3> & _arg)
  {
    this->kd = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    arm_controller::msg::MotionEvent_<ContainerAllocator> *;
  using ConstRawPtr =
    const arm_controller::msg::MotionEvent_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      arm_controller::msg::MotionEvent_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      arm_controller::msg::MotionEvent_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__arm_controller__msg__MotionEvent
    std::shared_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__arm_controller__msg__MotionEvent
    std::shared_ptr<arm_controller::msg::MotionEvent_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const MotionEvent_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->mode != other.mode) {
      return false;
    }
    if (this->event != other.event) {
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
  bool operator!=(const MotionEvent_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct MotionEvent_

// alias to use template instance with default allocator
using MotionEvent =
  arm_controller::msg::MotionEvent_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace arm_controller

#endif  // ARM_CONTROLLER__MSG__DETAIL__MOTION_EVENT__STRUCT_HPP_
