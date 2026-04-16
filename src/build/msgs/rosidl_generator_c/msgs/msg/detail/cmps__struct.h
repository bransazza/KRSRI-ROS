// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from msgs:msg/Cmps.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/cmps.h"


#ifndef MSGS__MSG__DETAIL__CMPS__STRUCT_H_
#define MSGS__MSG__DETAIL__CMPS__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/Cmps in the package msgs.
typedef struct msgs__msg__Cmps
{
  float yaw;
  float pitch;
  float roll;
} msgs__msg__Cmps;

// Struct for a sequence of msgs__msg__Cmps.
typedef struct msgs__msg__Cmps__Sequence
{
  msgs__msg__Cmps * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} msgs__msg__Cmps__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MSGS__MSG__DETAIL__CMPS__STRUCT_H_
