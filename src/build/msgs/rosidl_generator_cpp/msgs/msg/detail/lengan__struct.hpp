// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from msgs:msg/Lengan.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/lengan.hpp"


#ifndef MSGS__MSG__DETAIL__LENGAN__STRUCT_HPP_
#define MSGS__MSG__DETAIL__LENGAN__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__msgs__msg__Lengan __attribute__((deprecated))
#else
# define DEPRECATED__msgs__msg__Lengan __declspec(deprecated)
#endif

namespace msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Lengan_
{
  using Type = Lengan_<ContainerAllocator>;

  explicit Lengan_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = 0l;
      this->sudutputar = 0l;
    }
  }

  explicit Lengan_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->mode = 0l;
      this->sudutputar = 0l;
    }
  }

  // field types and members
  using _mode_type =
    int32_t;
  _mode_type mode;
  using _sudutputar_type =
    int32_t;
  _sudutputar_type sudutputar;

  // setters for named parameter idiom
  Type & set__mode(
    const int32_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__sudutputar(
    const int32_t & _arg)
  {
    this->sudutputar = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    msgs::msg::Lengan_<ContainerAllocator> *;
  using ConstRawPtr =
    const msgs::msg::Lengan_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<msgs::msg::Lengan_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<msgs::msg::Lengan_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      msgs::msg::Lengan_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<msgs::msg::Lengan_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      msgs::msg::Lengan_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<msgs::msg::Lengan_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<msgs::msg::Lengan_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<msgs::msg::Lengan_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__msgs__msg__Lengan
    std::shared_ptr<msgs::msg::Lengan_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__msgs__msg__Lengan
    std::shared_ptr<msgs::msg::Lengan_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Lengan_ & other) const
  {
    if (this->mode != other.mode) {
      return false;
    }
    if (this->sudutputar != other.sudutputar) {
      return false;
    }
    return true;
  }
  bool operator!=(const Lengan_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Lengan_

// alias to use template instance with default allocator
using Lengan =
  msgs::msg::Lengan_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__LENGAN__STRUCT_HPP_
