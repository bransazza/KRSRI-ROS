// generated from rosidl_generator_c/resource/idl__description.c.em
// with input from msgs:msg/Jalan.idl
// generated code does not contain a copyright notice

#include "msgs/msg/detail/jalan__functions.h"

ROSIDL_GENERATOR_C_PUBLIC_msgs
const rosidl_type_hash_t *
msgs__msg__Jalan__get_type_hash(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_type_hash_t hash = {1, {
      0x2a, 0xc2, 0xc7, 0xaa, 0x1c, 0x5f, 0xf4, 0xdd,
      0x19, 0x23, 0xd9, 0x59, 0xe0, 0xec, 0xef, 0x9c,
      0xaf, 0x5a, 0xe4, 0x2b, 0xcc, 0xc5, 0x1d, 0x1c,
      0xfb, 0x77, 0x2a, 0xad, 0x6e, 0x6e, 0xd2, 0xa5,
    }};
  return &hash;
}

#include <assert.h>
#include <string.h>

// Include directives for referenced types

// Hashes for external referenced types
#ifndef NDEBUG
#endif

static char msgs__msg__Jalan__TYPE_NAME[] = "msgs/msg/Jalan";

// Define type names, field names, and default values
static char msgs__msg__Jalan__FIELD_NAME__mode[] = "mode";
static char msgs__msg__Jalan__FIELD_NAME__linear[] = "linear";
static char msgs__msg__Jalan__FIELD_NAME__angular[] = "angular";
static char msgs__msg__Jalan__FIELD_NAME__lateral[] = "lateral";

static rosidl_runtime_c__type_description__Field msgs__msg__Jalan__FIELDS[] = {
  {
    {msgs__msg__Jalan__FIELD_NAME__mode, 4, 4},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_INT32,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Jalan__FIELD_NAME__linear, 6, 6},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Jalan__FIELD_NAME__angular, 7, 7},
    {
      rosidl_runtime_c__type_description__FieldType__FIELD_TYPE_FLOAT,
      0,
      0,
      {NULL, 0, 0},
    },
    {NULL, 0, 0},
  },
  {
    {msgs__msg__Jalan__FIELD_NAME__lateral, 7, 7},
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
msgs__msg__Jalan__get_type_description(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static bool constructed = false;
  static const rosidl_runtime_c__type_description__TypeDescription description = {
    {
      {msgs__msg__Jalan__TYPE_NAME, 14, 14},
      {msgs__msg__Jalan__FIELDS, 4, 4},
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
  "\n"
  "float32 linear\n"
  "float32 angular\n"
  "float32 lateral";

static char msg_encoding[] = "msg";

// Define all individual source functions

const rosidl_runtime_c__type_description__TypeSource *
msgs__msg__Jalan__get_individual_type_description_source(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static const rosidl_runtime_c__type_description__TypeSource source = {
    {msgs__msg__Jalan__TYPE_NAME, 14, 14},
    {msg_encoding, 3, 3},
    {toplevel_type_raw_source, 58, 58},
  };
  return &source;
}

const rosidl_runtime_c__type_description__TypeSource__Sequence *
msgs__msg__Jalan__get_type_description_sources(
  const rosidl_message_type_support_t * type_support)
{
  (void)type_support;
  static rosidl_runtime_c__type_description__TypeSource sources[1];
  static const rosidl_runtime_c__type_description__TypeSource__Sequence source_sequence = {sources, 1, 1};
  static bool constructed = false;
  if (!constructed) {
    sources[0] = *msgs__msg__Jalan__get_individual_type_description_source(NULL),
    constructed = true;
  }
  return &source_sequence;
}
