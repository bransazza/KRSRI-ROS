// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from msgs:msg/Tof.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/tof.hpp"


#ifndef MSGS__MSG__DETAIL__TOF__BUILDER_HPP_
#define MSGS__MSG__DETAIL__TOF__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "msgs/msg/detail/tof__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace msgs
{

namespace msg
{

namespace builder
{

class Init_Tof_back
{
public:
  explicit Init_Tof_back(::msgs::msg::Tof & msg)
  : msg_(msg)
  {}
  ::msgs::msg::Tof back(::msgs::msg::Tof::_back_type arg)
  {
    msg_.back = std::move(arg);
    return std::move(msg_);
  }

private:
  ::msgs::msg::Tof msg_;
};

class Init_Tof_front
{
public:
  Init_Tof_front()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Tof_back front(::msgs::msg::Tof::_front_type arg)
  {
    msg_.front = std::move(arg);
    return Init_Tof_back(msg_);
  }

private:
  ::msgs::msg::Tof msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::msgs::msg::Tof>()
{
  return msgs::msg::builder::Init_Tof_front();
}

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__TOF__BUILDER_HPP_
