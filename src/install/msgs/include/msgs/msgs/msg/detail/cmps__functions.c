// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from msgs:msg/Cmps.idl
// generated code does not contain a copyright notice
#include "msgs/msg/detail/cmps__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
msgs__msg__Cmps__init(msgs__msg__Cmps * msg)
{
  if (!msg) {
    return false;
  }
  // yaw
  // pitch
  // roll
  return true;
}

void
msgs__msg__Cmps__fini(msgs__msg__Cmps * msg)
{
  if (!msg) {
    return;
  }
  // yaw
  // pitch
  // roll
}

bool
msgs__msg__Cmps__are_equal(const msgs__msg__Cmps * lhs, const msgs__msg__Cmps * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // yaw
  if (lhs->yaw != rhs->yaw) {
    return false;
  }
  // pitch
  if (lhs->pitch != rhs->pitch) {
    return false;
  }
  // roll
  if (lhs->roll != rhs->roll) {
    return false;
  }
  return true;
}

bool
msgs__msg__Cmps__copy(
  const msgs__msg__Cmps * input,
  msgs__msg__Cmps * output)
{
  if (!input || !output) {
    return false;
  }
  // yaw
  output->yaw = input->yaw;
  // pitch
  output->pitch = input->pitch;
  // roll
  output->roll = input->roll;
  return true;
}

msgs__msg__Cmps *
msgs__msg__Cmps__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Cmps * msg = (msgs__msg__Cmps *)allocator.allocate(sizeof(msgs__msg__Cmps), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(msgs__msg__Cmps));
  bool success = msgs__msg__Cmps__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
msgs__msg__Cmps__destroy(msgs__msg__Cmps * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    msgs__msg__Cmps__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
msgs__msg__Cmps__Sequence__init(msgs__msg__Cmps__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Cmps * data = NULL;

  if (size) {
    data = (msgs__msg__Cmps *)allocator.zero_allocate(size, sizeof(msgs__msg__Cmps), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = msgs__msg__Cmps__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        msgs__msg__Cmps__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
msgs__msg__Cmps__Sequence__fini(msgs__msg__Cmps__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      msgs__msg__Cmps__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

msgs__msg__Cmps__Sequence *
msgs__msg__Cmps__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Cmps__Sequence * array = (msgs__msg__Cmps__Sequence *)allocator.allocate(sizeof(msgs__msg__Cmps__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = msgs__msg__Cmps__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
msgs__msg__Cmps__Sequence__destroy(msgs__msg__Cmps__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    msgs__msg__Cmps__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
msgs__msg__Cmps__Sequence__are_equal(const msgs__msg__Cmps__Sequence * lhs, const msgs__msg__Cmps__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!msgs__msg__Cmps__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
msgs__msg__Cmps__Sequence__copy(
  const msgs__msg__Cmps__Sequence * input,
  msgs__msg__Cmps__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(msgs__msg__Cmps);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    msgs__msg__Cmps * data =
      (msgs__msg__Cmps *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!msgs__msg__Cmps__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          msgs__msg__Cmps__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!msgs__msg__Cmps__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
