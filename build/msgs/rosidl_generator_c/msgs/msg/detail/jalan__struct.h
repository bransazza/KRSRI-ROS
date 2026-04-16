// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from msgs:msg/Jalan.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/jalan.h"


#ifndef MSGS__MSG__DETAIL__JALAN__STRUCT_H_
#define MSGS__MSG__DETAIL__JALAN__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

/// Struct defined in msg/Jalan in the package msgs.
typedef struct msgs__msg__Jalan
{
  int32_t mode;
  float linear;
  float angular;
  float lateral;
} msgs__msg__Jalan;

// Struct for a sequence of msgs__msg__Jalan.
typedef struct msgs__msg__Jalan__Sequence
{
  msgs__msg__Jalan * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} msgs__msg__Jalan__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MSGS__MSG__DETAIL__JALAN__STRUCT_H_
