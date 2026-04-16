// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from msgs:msg/Wallpid.idl
// generated code does not contain a copyright notice
#include "msgs/msg/detail/wallpid__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
msgs__msg__Wallpid__init(msgs__msg__Wallpid * msg)
{
  if (!msg) {
    return false;
  }
  // left
  // right
  return true;
}

void
msgs__msg__Wallpid__fini(msgs__msg__Wallpid * msg)
{
  if (!msg) {
    return;
  }
  // left
  // right
}

bool
msgs__msg__Wallpid__are_equal(const msgs__msg__Wallpid * lhs, const msgs__msg__Wallpid * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // left
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->left[i] != rhs->left[i]) {
      return false;
    }
  }
  // right
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->right[i] != rhs->right[i]) {
      return false;
    }
  }
  return true;
}

bool
msgs__msg__Wallpid__copy(
  const msgs__msg__Wallpid * input,
  msgs__msg__Wallpid * output)
{
  if (!input || !output) {
    return false;
  }
  // left
  for (size_t i = 0; i < 3; ++i) {
    output->left[i] = input->left[i];
  }
  // right
  for (size_t i = 0; i < 3; ++i) {
    output->right[i] = input->right[i];
  }
  return true;
}

msgs__msg__Wallpid *
msgs__msg__Wallpid__create(void)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Wallpid * msg = (msgs__msg__Wallpid *)allocator.allocate(sizeof(msgs__msg__Wallpid), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(msgs__msg__Wallpid));
  bool success = msgs__msg__Wallpid__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
msgs__msg__Wallpid__destroy(msgs__msg__Wallpid * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    msgs__msg__Wallpid__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
msgs__msg__Wallpid__Sequence__init(msgs__msg__Wallpid__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Wallpid * data = NULL;

  if (size) {
    data = (msgs__msg__Wallpid *)allocator.zero_allocate(size, sizeof(msgs__msg__Wallpid), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = msgs__msg__Wallpid__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        msgs__msg__Wallpid__fini(&data[i - 1]);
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
msgs__msg__Wallpid__Sequence__fini(msgs__msg__Wallpid__Sequence * array)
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
      msgs__msg__Wallpid__fini(&array->data[i]);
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

msgs__msg__Wallpid__Sequence *
msgs__msg__Wallpid__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  msgs__msg__Wallpid__Sequence * array = (msgs__msg__Wallpid__Sequence *)allocator.allocate(sizeof(msgs__msg__Wallpid__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = msgs__msg__Wallpid__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
msgs__msg__Wallpid__Sequence__destroy(msgs__msg__Wallpid__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    msgs__msg__Wallpid__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
msgs__msg__Wallpid__Sequence__are_equal(const msgs__msg__Wallpid__Sequence * lhs, const msgs__msg__Wallpid__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!msgs__msg__Wallpid__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
msgs__msg__Wallpid__Sequence__copy(
  const msgs__msg__Wallpid__Sequence * input,
  msgs__msg__Wallpid__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(msgs__msg__Wallpid);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    msgs__msg__Wallpid * data =
      (msgs__msg__Wallpid *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!msgs__msg__Wallpid__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          msgs__msg__Wallpid__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!msgs__msg__Wallpid__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
