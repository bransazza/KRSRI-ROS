// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from msgs:msg/Cmps.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/cmps.hpp"


#ifndef MSGS__MSG__DETAIL__CMPS__BUILDER_HPP_
#define MSGS__MSG__DETAIL__CMPS__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "msgs/msg/detail/cmps__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace msgs
{

namespace msg
{

namespace builder
{

class Init_Cmps_roll
{
public:
  explicit Init_Cmps_roll(::msgs::msg::Cmps & msg)
  : msg_(msg)
  {}
  ::msgs::msg::Cmps roll(::msgs::msg::Cmps::_roll_type arg)
  {
    msg_.roll = std::move(arg);
    return std::move(msg_);
  }

private:
  ::msgs::msg::Cmps msg_;
};

class Init_Cmps_pitch
{
public:
  explicit Init_Cmps_pitch(::msgs::msg::Cmps & msg)
  : msg_(msg)
  {}
  Init_Cmps_roll pitch(::msgs::msg::Cmps::_pitch_type arg)
  {
    msg_.pitch = std::move(arg);
    return Init_Cmps_roll(msg_);
  }

private:
  ::msgs::msg::Cmps msg_;
};

class Init_Cmps_yaw
{
public:
  Init_Cmps_yaw()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Cmps_pitch yaw(::msgs::msg::Cmps::_yaw_type arg)
  {
    msg_.yaw = std::move(arg);
    return Init_Cmps_pitch(msg_);
  }

private:
  ::msgs::msg::Cmps msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::msgs::msg::Cmps>()
{
  return msgs::msg::builder::Init_Cmps_yaw();
}

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__CMPS__BUILDER_HPP_
