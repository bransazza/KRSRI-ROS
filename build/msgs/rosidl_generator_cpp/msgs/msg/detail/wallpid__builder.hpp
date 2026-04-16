// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from msgs:msg/Wallpid.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/wallpid.hpp"


#ifndef MSGS__MSG__DETAIL__WALLPID__BUILDER_HPP_
#define MSGS__MSG__DETAIL__WALLPID__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "msgs/msg/detail/wallpid__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace msgs
{

namespace msg
{

namespace builder
{

class Init_Wallpid_right
{
public:
  explicit Init_Wallpid_right(::msgs::msg::Wallpid & msg)
  : msg_(msg)
  {}
  ::msgs::msg::Wallpid right(::msgs::msg::Wallpid::_right_type arg)
  {
    msg_.right = std::move(arg);
    return std::move(msg_);
  }

private:
  ::msgs::msg::Wallpid msg_;
};

class Init_Wallpid_left
{
public:
  Init_Wallpid_left()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Wallpid_right left(::msgs::msg::Wallpid::_left_type arg)
  {
    msg_.left = std::move(arg);
    return Init_Wallpid_right(msg_);
  }

private:
  ::msgs::msg::Wallpid msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::msgs::msg::Wallpid>()
{
  return msgs::msg::builder::Init_Wallpid_left();
}

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__WALLPID__BUILDER_HPP_
