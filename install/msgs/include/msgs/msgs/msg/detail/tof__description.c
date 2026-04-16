// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from msgs:msg/Tof.idl
// generated code does not contain a copyright notice

#include "msgs/msg/detail/tof__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_msgs
const rosidl_type_hash_t *
msgs__msg__Tof__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x7f, 0x95, 0xc9, 0x81, 0x5d, 0xb3, 0xad, 0xde,
      0xa2, 0x76, 0x3a, 0x0f, 0xa0, 0xcd, 0xf9, 0x7b,
      0xdd, 0x12, 0x08, 0x50, 0x4f, 0x55, 0x36, 0x69,
      0x82, 0x71, 0x68, 0x6a, 0x4b, 0x2d, 0x46, 0x63,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char msgs__msg__Tof__TYPE_NAME[] = "msgs/msg/Tof";

// Define type names, field names, and default values
static char msgs__msg__Tof__FIELD_NAME__front[] = "front";
static char msgs__msg__Tof__FIELD_NAME__back[] = "back";

static rosidl_runtime_c__type_description__Field msgs__msg__Tof__FIELDS[] = {
  {
    {msgs__msg__Tof__FIELD_NAME__front, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Tof__FIELD_NAME__back, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
msgs__msg__Tof__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {msgs__msg__Tof__TYPE_NAME, 12, 12},
      {msgs__msg__Tof__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "float32 front\n"
  "float32 back";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
msgs__msg__Tof__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {msgs__msg__Tof__TYPE_NAME, 12, 12},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 26, 26},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
msgs__msg__Tof__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *msgs__msg__Tof__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
