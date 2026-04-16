// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from msgs:msg/Wallpid.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "msgs/msg/detail/wallpid__functions.h"
#include "msgs/msg/detail/wallpid__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace msgs
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void Wallpid_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) msgs::msg::Wallpid(_init);
}

void Wallpid_fini_function(void * message_memory)
{
  auto typed_message = static_cast<msgs::msg::Wallpid *>(message_memory);
  typed_message->~Wallpid();
}

size_t size_function__Wallpid__left(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__Wallpid__left(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__Wallpid__left(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__Wallpid__left(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__Wallpid__left(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__Wallpid__left(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__Wallpid__left(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

size_t size_function__Wallpid__right(const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * get_const_function__Wallpid__right(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void * get_function__Wallpid__right(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::array<float, 3> *>(untyped_member);
  return &member[index];
}

void fetch_function__Wallpid__right(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const float *>(
    get_const_function__Wallpid__right(untyped_member, index));
  auto & value = *reinterpret_cast<float *>(untyped_value);
  value = item;
}

void assign_function__Wallpid__right(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<float *>(
    get_function__Wallpid__right(untyped_member, index));
  const auto & value = *reinterpret_cast<const float *>(untyped_value);
  item = value;
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember Wallpid_message_member_array[2] = {
  {
    "left",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(msgs::msg::Wallpid, left),  // bytes offset in struct
    nullptr,  // default value
    size_function__Wallpid__left,  // size() function pointer
    get_const_function__Wallpid__left,  // get_const(index) function pointer
    get_function__Wallpid__left,  // get(index) function pointer
    fetch_function__Wallpid__left,  // fetch(index, &value) function pointer
    assign_function__Wallpid__left,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "right",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is key
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(msgs::msg::Wallpid, right),  // bytes offset in struct
    nullptr,  // default value
    size_function__Wallpid__right,  // size() function pointer
    get_const_function__Wallpid__right,  // get_const(index) function pointer
    get_function__Wallpid__right,  // get(index) function pointer
    fetch_function__Wallpid__right,  // fetch(index, &value) function pointer
    assign_function__Wallpid__right,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers Wallpid_message_members = {
  "msgs::msg",  // message namespace
  "Wallpid",  // message name
  2,  // number of fields
  sizeof(msgs::msg::Wallpid),
  false,  // has_any_key_member_
  Wallpid_message_member_array,  // message members
  Wallpid_init_function,  // function to initialize message memory (memory has to be allocated)
  Wallpid_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t Wallpid_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &Wallpid_message_members,
  get_message_typesupport_handle_function,
  &msgs__msg__Wallpid__get_type_hash,
  &msgs__msg__Wallpid__get_type_description,
  &msgs__msg__Wallpid__get_type_description_sources,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<msgs::msg::Wallpid>()
{
  return &::msgs::msg::rosidl_typesupport_introspection_cpp::Wallpid_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, msgs, msg, Wallpid)() {
  return &::msgs::msg::rosidl_typesupport_introspection_cpp::Wallpid_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
