// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from msgs:msg/Lengan.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/lengan.hpp"


#ifndef MSGS__MSG__DETAIL__LENGAN__TRAITS_HPP_
#define MSGS__MSG__DETAIL__LENGAN__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "msgs/msg/detail/lengan__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const Lengan & msg,
  std::ostream & out)
{
  out << "{";
  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: sudutputar
  {
    out << "sudutputar: ";
    rosidl_generator_traits::value_to_yaml(msg.sudutputar, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Lengan & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: sudutputar
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "sudutputar: ";
    rosidl_generator_traits::value_to_yaml(msg.sudutputar, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Lengan & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace msgs

namespace rosidl_generator_traits
{

[[deprecated("use msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const msgs::msg::Lengan & msg,
  std::ostream & out, size_t indentation = 0)
{
  msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const msgs::msg::Lengan & msg)
{
  return msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<msgs::msg::Lengan>()
{
  return "msgs::msg::Lengan";
}

template<>
inline const char * name<msgs::msg::Lengan>()
{
  return "msgs/msg/Lengan";
}

template<>
struct has_fixed_size<msgs::msg::Lengan>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<msgs::msg::Lengan>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<msgs::msg::Lengan>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // MSGS__MSG__DETAIL__LENGAN__TRAITS_HPP_
