// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from msgs:msg/Detection.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/detection.hpp"


#ifndef MSGS__MSG__DETAIL__DETECTION__BUILDER_HPP_
#define MSGS__MSG__DETAIL__DETECTION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "msgs/msg/detail/detection__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace msgs
{

namespace msg
{

namespace builder
{

class Init_Detection_cy
{
public:
  explicit Init_Detection_cy(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  ::msgs::msg::Detection cy(::msgs::msg::Detection::_cy_type arg)
  {
    msg_.cy = std::move(arg);
    return std::move(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_cx
{
public:
  explicit Init_Detection_cx(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_cy cx(::msgs::msg::Detection::_cx_type arg)
  {
    msg_.cx = std::move(arg);
    return Init_Detection_cy(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_h
{
public:
  explicit Init_Detection_h(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_cx h(::msgs::msg::Detection::_h_type arg)
  {
    msg_.h = std::move(arg);
    return Init_Detection_cx(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_w
{
public:
  explicit Init_Detection_w(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_h w(::msgs::msg::Detection::_w_type arg)
  {
    msg_.w = std::move(arg);
    return Init_Detection_h(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_y
{
public:
  explicit Init_Detection_y(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_w y(::msgs::msg::Detection::_y_type arg)
  {
    msg_.y = std::move(arg);
    return Init_Detection_w(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_x
{
public:
  explicit Init_Detection_x(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_y x(::msgs::msg::Detection::_x_type arg)
  {
    msg_.x = std::move(arg);
    return Init_Detection_y(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_confidence
{
public:
  explicit Init_Detection_confidence(::msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_x confidence(::msgs::msg::Detection::_confidence_type arg)
  {
    msg_.confidence = std::move(arg);
    return Init_Detection_x(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

class Init_Detection_label
{
public:
  Init_Detection_label()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Detection_confidence label(::msgs::msg::Detection::_label_type arg)
  {
    msg_.label = std::move(arg);
    return Init_Detection_confidence(msg_);
  }

private:
  ::msgs::msg::Detection msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::msgs::msg::Detection>()
{
  return msgs::msg::builder::Init_Detection_label();
}

}  // namespace msgs

#endif  // MSGS__MSG__DETAIL__DETECTION__BUILDER_HPP_
