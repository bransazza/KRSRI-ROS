// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from msgs:msg/Jalan.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/jalan.hpp"


#ifndef MSGS__MSG__DETAIL__JALAN__BUILDER_HPP_
#define MSGS__MSG__DETAIL__JALAN__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "msgs/msg/detail/jalan__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace msgs
{

namespace msg
{

namespace builder
{

class Init_Jalan_lateral
{
public:
  explicit Init_Jalan_lateral(::msgs::msg::Jalan & msg)
  : msg_(msg)
  {}
  ::msgs::msg::Jalan lateral(::msgs::msg::Jalan::_lateral_type arg)
  {
    msg_.lateral = std::move(arg);
    return std::move(msg_);
  }

private:
  ::msgs::msg::Jalan msg_;
};

class Init_Jalan_angular
{
public:
  explicit Init_Jalan_angular(::msgs::msg::Jalan & msg)
  : msg_(msg)
  {}
  Init_Jalan_lateral angular(::msgs::msg::Jalan::_angular_type arg)
  {
    msg_.angular = std::move(arg);
    return Init_Jalan_lateral(msg_);
  }

private:
  ::msgs::msg::Jalan msg_;
};

class Init_Jalan_linear
{
public:
  explicit Init_Jalan_linear(::msgs::msg::Jalan & msg)
  : msg_(msg)
  {}
  Init_Jalan_angular linear(::msgs::msg::Jalan::_linear_type arg)
  {
    msg_.linear = std::move(arg);
    return Init_Jalan_angular(msg_);
  }

private:
  ::msgs::msg::Jalan msg_;
};

class Init_Jalan_mode
{
public:
  Init_Jalan_mode()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Jalan_linear mode(::msgs::msg::Jalan::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_Jalan_linear(msg_);
  }

private:
  ::msgs::msg::Jalan msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::msgs::msg::Jalan>()
{
  return msgs::msg::builder::Init_Jalan_mode();
}

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__JALAN__BUILDER_HPP_
