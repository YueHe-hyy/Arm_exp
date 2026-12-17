// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from motor_pcan:msg/MitCommand.idl
// generated code does not contain a copyright notice
#include "motor_pcan/msg/detail/mit_command__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
motor_pcan__msg__MitCommand__init(motor_pcan__msg__MitCommand * msg)
{
  if (!msg) {
    return false;
  }
  // mode
  // position
  // velocity
  // torque
  // kp
  // kd
  return true;
}

void
motor_pcan__msg__MitCommand__fini(motor_pcan__msg__MitCommand * msg)
{
  if (!msg) {
    return;
  }
  // mode
  // position
  // velocity
  // torque
  // kp
  // kd
}

bool
motor_pcan__msg__MitCommand__are_equal(const motor_pcan__msg__MitCommand * lhs, const motor_pcan__msg__MitCommand * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  // position
  if (lhs->position != rhs->position) {
    return false;
  }
  // velocity
  if (lhs->velocity != rhs->velocity) {
    return false;
  }
  // torque
  if (lhs->torque != rhs->torque) {
    return false;
  }
  // kp
  if (lhs->kp != rhs->kp) {
    return false;
  }
  // kd
  if (lhs->kd != rhs->kd) {
    return false;
  }
  return true;
}

bool
motor_pcan__msg__MitCommand__copy(
  const motor_pcan__msg__MitCommand * input,
  motor_pcan__msg__MitCommand * output)
{
  if (!input || !output) {
    return false;
  }
  // mode
  output->mode = input->mode;
  // position
  output->position = input->position;
  // velocity
  output->velocity = input->velocity;
  // torque
  output->torque = input->torque;
  // kp
  output->kp = input->kp;
  // kd
  output->kd = input->kd;
  return true;
}

motor_pcan__msg__MitCommand *
motor_pcan__msg__MitCommand__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MitCommand * msg = (motor_pcan__msg__MitCommand *)allocator.allocate(sizeof(motor_pcan__msg__MitCommand), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(motor_pcan__msg__MitCommand));
  bool success = motor_pcan__msg__MitCommand__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
motor_pcan__msg__MitCommand__destroy(motor_pcan__msg__MitCommand * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    motor_pcan__msg__MitCommand__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
motor_pcan__msg__MitCommand__Sequence__init(motor_pcan__msg__MitCommand__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MitCommand * data = NULL;

  if (size) {
    data = (motor_pcan__msg__MitCommand *)allocator.zero_allocate(size, sizeof(motor_pcan__msg__MitCommand), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = motor_pcan__msg__MitCommand__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        motor_pcan__msg__MitCommand__fini(&data[i - 1]);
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
motor_pcan__msg__MitCommand__Sequence__fini(motor_pcan__msg__MitCommand__Sequence * array)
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
      motor_pcan__msg__MitCommand__fini(&array->data[i]);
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

motor_pcan__msg__MitCommand__Sequence *
motor_pcan__msg__MitCommand__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MitCommand__Sequence * array = (motor_pcan__msg__MitCommand__Sequence *)allocator.allocate(sizeof(motor_pcan__msg__MitCommand__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = motor_pcan__msg__MitCommand__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
motor_pcan__msg__MitCommand__Sequence__destroy(motor_pcan__msg__MitCommand__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    motor_pcan__msg__MitCommand__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
motor_pcan__msg__MitCommand__Sequence__are_equal(const motor_pcan__msg__MitCommand__Sequence * lhs, const motor_pcan__msg__MitCommand__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!motor_pcan__msg__MitCommand__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
motor_pcan__msg__MitCommand__Sequence__copy(
  const motor_pcan__msg__MitCommand__Sequence * input,
  motor_pcan__msg__MitCommand__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(motor_pcan__msg__MitCommand);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    motor_pcan__msg__MitCommand * data =
      (motor_pcan__msg__MitCommand *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!motor_pcan__msg__MitCommand__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          motor_pcan__msg__MitCommand__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!motor_pcan__msg__MitCommand__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
