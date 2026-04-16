// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from msgs:msg/Jalan.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/jalan.hpp"


#ifndef MSGS__MSG__DETAIL__JALAN__STRUCT_HPP_
#define MSGS__MSG__DETAIL__JALAN__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__msgs__msg__Jalan __attribute__((deprecated))
#else
# define DEPRECATED__msgs__msg__Jalan __declspec(deprecated)
#endif

namespace msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Jalan_
{
  using Type = Jalan_<ContainerAllocator>;

  explicit Jalan_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = 0l;
      this->linear = 0.0f;
      this->angular = 0.0f;
      this->lateral = 0.0f;
    }
  }

  explicit Jalan_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = 0l;
      this->linear = 0.0f;
      this->angular = 0.0f;
      this->lateral = 0.0f;
    }
  }

  // field types and members
  using _mode_type =
    int32_t;
  _mode_type mode;
  using _linear_type =
    float;
  _linear_type linear;
  using _angular_type =
    float;
  _angular_type angular;
  using _lateral_type =
    float;
  _lateral_type lateral;

  // setters for named parameter idiom
  Type & set__mode(
    const int32_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__linear(
    const float & _arg)
  {
    this->linear = _arg;
    return *this;
  }
  Type & set__angular(
    const float & _arg)
  {
    this->angular = _arg;
    return *this;
  }
  Type & set__lateral(
    const float & _arg)
  {
    this->lateral = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    msgs::msg::Jalan_<ContainerAllocator> *;
  using ConstRawPtr =
    const msgs::msg::Jalan_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<msgs::msg::Jalan_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<msgs::msg::Jalan_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      msgs::msg::Jalan_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<msgs::msg::Jalan_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      msgs::msg::Jalan_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<msgs::msg::Jalan_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<msgs::msg::Jalan_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<msgs::msg::Jalan_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__msgs__msg__Jalan
    std::shared_ptr<msgs::msg::Jalan_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__msgs__msg__Jalan
    std::shared_ptr<msgs::msg::Jalan_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Jalan_ & other) const
  {
    if (this->mode != other.mode) {
      return false;
    }
    if (this->linear != other.linear) {
      return false;
    }
    if (this->angular != other.angular) {
      return false;
    }
    if (this->lateral != other.lateral) {
      return false;
    }
    return true;
  }
  bool operator!=(const Jalan_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Jalan_

// alias to use template instance with default allocator
using Jalan =
  msgs::msg::Jalan_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__JALAN__STRUCT_HPP_
