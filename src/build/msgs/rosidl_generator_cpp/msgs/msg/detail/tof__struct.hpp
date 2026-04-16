// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from msgs:msg/Tof.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/tof.hpp"


#ifndef MSGS__MSG__DETAIL__TOF__STRUCT_HPP_
#define MSGS__MSG__DETAIL__TOF__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__msgs__msg__Tof __attribute__((deprecated))
#else
# define DEPRECATED__msgs__msg__Tof __declspec(deprecated)
#endif

namespace msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Tof_
{
  using Type = Tof_<ContainerAllocator>;

  explicit Tof_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->front = 0.0f;
      this->back = 0.0f;
    }
  }

  explicit Tof_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->front = 0.0f;
      this->back = 0.0f;
    }
  }

  // field types and members
  using _front_type =
    float;
  _front_type front;
  using _back_type =
    float;
  _back_type back;

  // setters for named parameter idiom
  Type & set__front(
    const float & _arg)
  {
    this->front = _arg;
    return *this;
  }
  Type & set__back(
    const float & _arg)
  {
    this->back = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    msgs::msg::Tof_<ContainerAllocator> *;
  using ConstRawPtr =
    const msgs::msg::Tof_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<msgs::msg::Tof_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<msgs::msg::Tof_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      msgs::msg::Tof_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<msgs::msg::Tof_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      msgs::msg::Tof_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<msgs::msg::Tof_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<msgs::msg::Tof_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<msgs::msg::Tof_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__msgs__msg__Tof
    std::shared_ptr<msgs::msg::Tof_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__msgs__msg__Tof
    std::shared_ptr<msgs::msg::Tof_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Tof_ & other) const
  {
    if (this->front != other.front) {
      return false;
    }
    if (this->back != other.back) {
      return false;
    }
    return true;
  }
  bool operator!=(const Tof_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Tof_

// alias to use template instance with default allocator
using Tof =
  msgs::msg::Tof_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__TOF__STRUCT_HPP_
