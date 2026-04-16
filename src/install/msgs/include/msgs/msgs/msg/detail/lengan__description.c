// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from msgs:msg/Lengan.idl
// generated code does not contain a copyright notice

#include "msgs/msg/detail/lengan__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_msgs
const rosidl_type_hash_t *
msgs__msg__Lengan__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x4c, 0x34, 0xac, 0x92, 0x72, 0xa6, 0xa6, 0x33,
      0x84, 0x2b, 0x0f, 0x3a, 0x8c, 0x50, 0xa2, 0x28,
      0x78, 0xb8, 0xd3, 0xa5, 0x2e, 0x6e, 0x7a, 0xd3,
      0xbd, 0x8b, 0x4b, 0xc1, 0x06, 0x70, 0x14, 0xe5,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char msgs__msg__Lengan__TYPE_NAME[] = "msgs/msg/Lengan";

// Define type names, field names, and default values
static char msgs__msg__Lengan__FIELD_NAME__mode[] = "mode";
static char msgs__msg__Lengan__FIELD_NAME__sudutputar[] = "sudutputar";

static rosidl_runtime_c__type_description__Field msgs__msg__Lengan__FIELDS[] = {
  {
    {msgs__msg__Lengan__FIELD_NAME__mode, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Lengan__FIELD_NAME__sudutputar, 10, 10},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
msgs__msg__Lengan__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {msgs__msg__Lengan__TYPE_NAME, 15, 15},
      {msgs__msg__Lengan__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "int32 mode\n"
  "int32 sudutputar";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
msgs__msg__Lengan__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {msgs__msg__Lengan__TYPE_NAME, 15, 15},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 27, 27},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
msgs__msg__Lengan__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *msgs__msg__Lengan__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
