// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from msgs:msg/Wallpid.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "msgs/msg/detail/wallpid__rosidl_typesupport_introspection_c.h"
#include "msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "msgs/msg/detail/wallpid__functions.h"
#include "msgs/msg/detail/wallpid__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  msgs__msg__Wallpid__init(message_memory);
}

void msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_fini_function(void * message_memory)
{
  msgs__msg__Wallpid__fini(message_memory);
}

size_t msgs__msg__Wallpid__rosidl_typesupport_introspection_c__size_function__Wallpid__left(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_const_function__Wallpid__left(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_function__Wallpid__left(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void msgs__msg__Wallpid__rosidl_typesupport_introspection_c__fetch_function__Wallpid__left(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_const_function__Wallpid__left(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void msgs__msg__Wallpid__rosidl_typesupport_introspection_c__assign_function__Wallpid__left(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_function__Wallpid__left(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

size_t msgs__msg__Wallpid__rosidl_typesupport_introspection_c__size_function__Wallpid__right(
  const void * untyped_member)
{
  (void)untyped_member;
  return 3;
}

const void * msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_const_function__Wallpid__right(
  const void * untyped_member, size_t index)
{
  const float * member =
    (const float *)(untyped_member);
  return &member[index];
}

void * msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_function__Wallpid__right(
  void * untyped_member, size_t index)
{
  float * member =
    (float *)(untyped_member);
  return &member[index];
}

void msgs__msg__Wallpid__rosidl_typesupport_introspection_c__fetch_function__Wallpid__right(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const float * item =
    ((const float *)
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_const_function__Wallpid__right(untyped_member, index));
  float * value =
    (float *)(untyped_value);
  *value = *item;
}

void msgs__msg__Wallpid__rosidl_typesupport_introspection_c__assign_function__Wallpid__right(
  void * untyped_member, size_t index, const void * untyped_value)
{
  float * item =
    ((float *)
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_function__Wallpid__right(untyped_member, index));
  const float * value =
    (const float *)(untyped_value);
  *item = *value;
}

static rosidl_typesupport_introspection_c__MessageMember msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_member_array[2] = {
  {
    "left",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(msgs__msg__Wallpid, left),  // bytes offset in struct
    NULL,  // default value
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__size_function__Wallpid__left,  // size() function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_const_function__Wallpid__left,  // get_const(index) function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_function__Wallpid__left,  // get(index) function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__fetch_function__Wallpid__left,  // fetch(index, &value) function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__assign_function__Wallpid__left,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "right",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_FLOAT,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is key
    true,  // is array
    3,  // array size
    false,  // is upper bound
    offsetof(msgs__msg__Wallpid, right),  // bytes offset in struct
    NULL,  // default value
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__size_function__Wallpid__right,  // size() function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_const_function__Wallpid__right,  // get_const(index) function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__get_function__Wallpid__right,  // get(index) function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__fetch_function__Wallpid__right,  // fetch(index, &value) function pointer
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__assign_function__Wallpid__right,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_members = {
  "msgs__msg",  // message namespace
  "Wallpid",  // message name
  2,  // number of fields
  sizeof(msgs__msg__Wallpid),
  false,  // has_any_key_member_
  msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_member_array,  // message members
  msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_init_function,  // function to initialize message memory (memory has to be allocated)
  msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_type_support_handle = {
  0,
  &msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_members,
  get_message_typesupport_handle_function,
  &msgs__msg__Wallpid__get_type_hash,
  &msgs__msg__Wallpid__get_type_description,
  &msgs__msg__Wallpid__get_type_description_sources,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, msgs, msg, Wallpid)() {
  if (!msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_type_support_handle.typesupport_identifier) {
    msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &msgs__msg__Wallpid__rosidl_typesupport_introspection_c__Wallpid_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
