// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from msgs:msg/Lengan.idl
// generated code does not contain a copyright notice
#include "msgs/msg/detail/lengan__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
msgs__msg__Lengan__init(msgs__msg__Lengan * msg)
{
  if (!msg) {
    return false;
  }
  // mode
  // sudutputar
  return true;
}

void
msgs__msg__Lengan__fini(msgs__msg__Lengan * msg)
{
  if (!msg) {
    return;
  }
  // mode
  // sudutputar
}

bool
msgs__msg__Lengan__are_equal(const msgs__msg__Lengan * lhs, const msgs__msg__Lengan * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  // sudutputar
  if (lhs->sudutputar != rhs->sudutputar) {
    return false;
  }
  return true;
}

bool
msgs__msg__Lengan__copy(
  const msgs__msg__Lengan * input,
  msgs__msg__Lengan * output)
{
  if (!input || !output) {
    return false;
  }
  // mode
  output->mode = input->mode;
  // sudutputar
  output->sudutputar = input->sudutputar;
  return true;
}

msgs__msg__Lengan *
msgs__msg__Lengan__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Lengan * msg = (msgs__msg__Lengan *)allocator.allocate(sizeof(msgs__msg__Lengan), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(msgs__msg__Lengan));
  bool success = msgs__msg__Lengan__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
msgs__msg__Lengan__destroy(msgs__msg__Lengan * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    msgs__msg__Lengan__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
msgs__msg__Lengan__Sequence__init(msgs__msg__Lengan__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Lengan * data = NULL;

  if (size) {
    data = (msgs__msg__Lengan *)allocator.zero_allocate(size, sizeof(msgs__msg__Lengan), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = msgs__msg__Lengan__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        msgs__msg__Lengan__fini(&data[i - 1]);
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
msgs__msg__Lengan__Sequence__fini(msgs__msg__Lengan__Sequence * array)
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
      msgs__msg__Lengan__fini(&array->data[i]);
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

msgs__msg__Lengan__Sequence *
msgs__msg__Lengan__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Lengan__Sequence * array = (msgs__msg__Lengan__Sequence *)allocator.allocate(sizeof(msgs__msg__Lengan__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = msgs__msg__Lengan__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
msgs__msg__Lengan__Sequence__destroy(msgs__msg__Lengan__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    msgs__msg__Lengan__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
msgs__msg__Lengan__Sequence__are_equal(const msgs__msg__Lengan__Sequence * lhs, const msgs__msg__Lengan__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!msgs__msg__Lengan__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
msgs__msg__Lengan__Sequence__copy(
  const msgs__msg__Lengan__Sequence * input,
  msgs__msg__Lengan__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(msgs__msg__Lengan);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    msgs__msg__Lengan * data =
      (msgs__msg__Lengan *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!msgs__msg__Lengan__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          msgs__msg__Lengan__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!msgs__msg__Lengan__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
