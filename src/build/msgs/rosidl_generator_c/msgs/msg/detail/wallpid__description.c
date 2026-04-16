// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from msgs:msg/Wallpid.idl
// generated code does not contain a copyright notice

#include "msgs/msg/detail/wallpid__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_msgs
const rosidl_type_hash_t *
msgs__msg__Wallpid__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xe4, 0x24, 0x99, 0xb8, 0xf2, 0x65, 0x2a, 0xac,
      0x90, 0x0b, 0x00, 0xdb, 0x1b, 0x67, 0x8a, 0xc5,
      0xff, 0xaf, 0xcc, 0xbe, 0xee, 0x51, 0x20, 0xd2,
      0x56, 0xe5, 0x60, 0x6b, 0x60, 0xc7, 0xb2, 0x02,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char msgs__msg__Wallpid__TYPE_NAME[] = "msgs/msg/Wallpid";

// Define type names, field names, and default values
static char msgs__msg__Wallpid__FIELD_NAME__left[] = "left";
static char msgs__msg__Wallpid__FIELD_NAME__right[] = "right";

static rosidl_runtime_c__type_description__Field msgs__msg__Wallpid__FIELDS[] = {
  {
    {msgs__msg__Wallpid__FIELD_NAME__left, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      3,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Wallpid__FIELD_NAME__right, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT_ARRAY,
      3,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
};

const rosidl_runtime_c__type_description__TypeDescription *
msgs__msg__Wallpid__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {msgs__msg__Wallpid__TYPE_NAME, 16, 16},
      {msgs__msg__Wallpid__FIELDS, 2, 2},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "float32[3] left\n"
  "float32[3] right";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
msgs__msg__Wallpid__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {msgs__msg__Wallpid__TYPE_NAME, 16, 16},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 32, 32},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
msgs__msg__Wallpid__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *msgs__msg__Wallpid__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
