// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from msgs:msg/Tof.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/tof.h"


#ifndef MSGS__MSG__DETAIL__TOF__STRUCT_H_
#define MSGS__MSG__DETAIL__TOF__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/Tof in the package msgs.
typedef struct msgs__msg__Tof
{
  float front;
  float back;
} msgs__msg__Tof;

// Struct for a sequence of msgs__msg__Tof.
typedef struct msgs__msg__Tof__Sequence
{
  msgs__msg__Tof * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} msgs__msg__Tof__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MSGS__MSG__DETAIL__TOF__STRUCT_H_
