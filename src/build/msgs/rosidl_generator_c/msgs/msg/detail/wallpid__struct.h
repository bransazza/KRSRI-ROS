// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from msgs:msg/Wallpid.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/wallpid.h"


#ifndef MSGS__MSG__DETAIL__WALLPID__STRUCT_H_
#define MSGS__MSG__DETAIL__WALLPID__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/Wallpid in the package msgs.
typedef struct msgs__msg__Wallpid
{
  float left[3];
  float right[3];
} msgs__msg__Wallpid;

// Struct for a sequence of msgs__msg__Wallpid.
typedef struct msgs__msg__Wallpid__Sequence
{
  msgs__msg__Wallpid * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} msgs__msg__Wallpid__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MSGS__MSG__DETAIL__WALLPID__STRUCT_H_
