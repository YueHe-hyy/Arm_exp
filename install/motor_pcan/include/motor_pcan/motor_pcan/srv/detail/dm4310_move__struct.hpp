// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from motor_pcan:srv/Dm4310Move.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__STRUCT_HPP_
#define MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__motor_pcan__srv__Dm4310Move_Request __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__srv__Dm4310Move_Request __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct Dm4310Move_Request_
{
  using Type = Dm4310Move_Request_<ContainerAllocator>;

  explicit Dm4310Move_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->target_deg = 0.0f;
      this->override_gains = false;
      this->kp = 0.0f;
      this->kd = 0.0f;
    }
  }

  explicit Dm4310Move_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->target_deg = 0.0f;
      this->override_gains = false;
      this->kp = 0.0f;
      this->kd = 0.0f;
    }
  }

  // field types and members
  using _target_deg_type =
    float;
  _target_deg_type target_deg;
  using _override_gains_type =
    bool;
  _override_gains_type override_gains;
  using _kp_type =
    float;
  _kp_type kp;
  using _kd_type =
    float;
  _kd_type kd;

  // setters for named parameter idiom
  Type & set__target_deg(
    const float & _arg)
  {
    this->target_deg = _arg;
    return *this;
  }
  Type & set__override_gains(
    const bool & _arg)
  {
    this->override_gains = _arg;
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

  // pointer types
  using RawPtr =
    motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__srv__Dm4310Move_Request
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__srv__Dm4310Move_Request
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Dm4310Move_Request_ & other) const
  {
    if (this->target_deg != other.target_deg) {
      return false;
    }
    if (this->override_gains != other.override_gains) {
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
  bool operator!=(const Dm4310Move_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Dm4310Move_Request_

// alias to use template instance with default allocator
using Dm4310Move_Request =
  motor_pcan::srv::Dm4310Move_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace motor_pcan


#ifndef _WIN32
# define DEPRECATED__motor_pcan__srv__Dm4310Move_Response __attribute__((deprecated))
#else
# define DEPRECATED__motor_pcan__srv__Dm4310Move_Response __declspec(deprecated)
#endif

namespace motor_pcan
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct Dm4310Move_Response_
{
  using Type = Dm4310Move_Response_<ContainerAllocator>;

  explicit Dm4310Move_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  explicit Dm4310Move_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : message(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  // field types and members
  using _success_type =
    bool;
  _success_type success;
  using _message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _message_type message;

  // setters for named parameter idiom
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->message = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__motor_pcan__srv__Dm4310Move_Response
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__motor_pcan__srv__Dm4310Move_Response
    std::shared_ptr<motor_pcan::srv::Dm4310Move_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Dm4310Move_Response_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    return true;
  }
  bool operator!=(const Dm4310Move_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Dm4310Move_Response_

// alias to use template instance with default allocator
using Dm4310Move_Response =
  motor_pcan::srv::Dm4310Move_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace motor_pcan

namespace motor_pcan
{

namespace srv
{

struct Dm4310Move
{
  using Request = motor_pcan::srv::Dm4310Move_Request;
  using Response = motor_pcan::srv::Dm4310Move_Response;
};

}  // namespace srv

}  // namespace motor_pcan

#endif  // MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__STRUCT_HPP_
