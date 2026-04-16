// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from msgs:msg/Detection.idl
// generated code does not contain a copyright notice

// IWYU pragma: private, include "msgs/msg/detection.h"


#ifndef MSGS__MSG__DETAIL__DETECTION__STRUCT_H_
#define MSGS__MSG__DETAIL__DETECTION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Constants defined in the message

// Include directives for member types
// Member 'label'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/Detection in the package msgs.
typedef struct msgs__msg__Detection
{
  rosidl_runtime_c__String label;
  float confidence;
  int32_t x;
  int32_t y;
  int32_t w;
  int32_t h;
  int32_t cx;
  int32_t cy;
} msgs__msg__Detection;

// Struct for a sequence of msgs__msg__Detection.
typedef struct msgs__msg__Detection__Sequence
{
  msgs__msg__Detection * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} msgs__msg__Detection__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // MSGS__MSG__DETAIL__DETECTION__STRUCT_H_
