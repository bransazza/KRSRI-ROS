// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from msgs:msg/Cmps.idl
// generated code does not contain a copyright notice

#include "msgs/msg/detail/cmps__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_msgs
const rosidl_type_hash_t *
msgs__msg__Cmps__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0xf0, 0x48, 0x34, 0x21, 0xbf, 0x0a, 0x9c, 0x70,
      0xd4, 0x26, 0x1b, 0x33, 0xbe, 0x81, 0x98, 0x10,
      0x14, 0x8f, 0xf7, 0x9e, 0x9a, 0x84, 0x5f, 0x84,
      0x67, 0x6d, 0xcd, 0xd9, 0x80, 0x12, 0xbf, 0xcf,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char msgs__msg__Cmps__TYPE_NAME[] = "msgs/msg/Cmps";

// Define type names, field names, and default values
static char msgs__msg__Cmps__FIELD_NAME__yaw[] = "yaw";
static char msgs__msg__Cmps__FIELD_NAME__pitch[] = "pitch";
static char msgs__msg__Cmps__FIELD_NAME__roll[] = "roll";

static rosidl_runtime_c__type_description__Field msgs__msg__Cmps__FIELDS[] = {
  {
    {msgs__msg__Cmps__FIELD_NAME__yaw, 3, 3},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Cmps__FIELD_NAME__pitch, 5, 5},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Cmps__FIELD_NAME__roll, 4, 4},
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
msgs__msg__Cmps__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {msgs__msg__Cmps__TYPE_NAME, 13, 13},
      {msgs__msg__Cmps__FIELDS, 3, 3},
    },
    {NULL, 0, 0},
  };
  if (!constructed) {
    constructed = true;
  }
  return &description;
}

static char toplevel_type_raw_source[] =
  "float32 yaw\n"
  "float32 pitch\n"
  "float32 roll";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
msgs__msg__Cmps__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {msgs__msg__Cmps__TYPE_NAME, 13, 13},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 38, 38},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
msgs__msg__Cmps__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *msgs__msg__Cmps__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
