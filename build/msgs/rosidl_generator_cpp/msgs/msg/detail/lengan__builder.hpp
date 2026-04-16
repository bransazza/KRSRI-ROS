// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from msgs:msg/Lengan.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/lengan.hpp"


#ifndef MSGS__MSG__DETAIL__LENGAN__BUILDER_HPP_
#define MSGS__MSG__DETAIL__LENGAN__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "msgs/msg/detail/lengan__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace msgs
{

namespace msg
{

namespace builder
{

class Init_Lengan_sudutputar
{
public:
  explicit Init_Lengan_sudutputar(::msgs::msg::Lengan & msg)
  : msg_(msg)
  {}
  ::msgs::msg::Lengan sudutputar(::msgs::msg::Lengan::_sudutputar_type arg)
  {
    msg_.sudutputar = std::move(arg);
    return std::move(msg_);
  }

private:
  ::msgs::msg::Lengan msg_;
};

class Init_Lengan_mode
{
public:
  Init_Lengan_mode()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Lengan_sudutputar mode(::msgs::msg::Lengan::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_Lengan_sudutputar(msg_);
  }

private:
  ::msgs::msg::Lengan msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::msgs::msg::Lengan>()
{
  return msgs::msg::builder::Init_Lengan_mode();
}

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__LENGAN__BUILDER_HPP_
