// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from arm_controller:msg/MotionEvent.idl
// generated code does not contain a copyright notice
#include "arm_controller/msg/detail/motion_event__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"
// Member `mode`
// Member `event`
#include "rosidl_runtime_c/string_functions.h"

bool
arm_controller__msg__MotionEvent__init(arm_controller__msg__MotionEvent * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    arm_controller__msg__MotionEvent__fini(msg);
    return false;
  }
  // mode
  if (!rosidl_runtime_c__String__init(&msg->mode)) {
    arm_controller__msg__MotionEvent__fini(msg);
    return false;
  }
  // event
  if (!rosidl_runtime_c__String__init(&msg->event)) {
    arm_controller__msg__MotionEvent__fini(msg);
    return false;
  }
  // kp
  // kd
  return true;
}

void
arm_controller__msg__MotionEvent__fini(arm_controller__msg__MotionEvent * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // mode
  rosidl_runtime_c__String__fini(&msg->mode);
  // event
  rosidl_runtime_c__String__fini(&msg->event);
  // kp
  // kd
}

bool
arm_controller__msg__MotionEvent__are_equal(const arm_controller__msg__MotionEvent * lhs, const arm_controller__msg__MotionEvent * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->stamp), &(rhs->stamp)))
  {
    return false;
  }
  // mode
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->mode), &(rhs->mode)))
  {
    return false;
  }
  // event
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->event), &(rhs->event)))
  {
    return false;
  }
  // kp
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->kp[i] != rhs->kp[i]) {
      return false;
    }
  }
  // kd
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->kd[i] != rhs->kd[i]) {
      return false;
    }
  }
  return true;
}

bool
arm_controller__msg__MotionEvent__copy(
  const arm_controller__msg__MotionEvent * input,
  arm_controller__msg__MotionEvent * output)
{
  if (!input || !output) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->stamp), &(output->stamp)))
  {
    return false;
  }
  // mode
  if (!rosidl_runtime_c__String__copy(
      &(input->mode), &(output->mode)))
  {
    return false;
  }
  // event
  if (!rosidl_runtime_c__String__copy(
      &(input->event), &(output->event)))
  {
    return false;
  }
  // kp
  for (size_t i = 0; i < 3; ++i) {
    output->kp[i] = input->kp[i];
  }
  // kd
  for (size_t i = 0; i < 3; ++i) {
    output->kd[i] = input->kd[i];
  }
  return true;
}

arm_controller__msg__MotionEvent *
arm_controller__msg__MotionEvent__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__MotionEvent * msg = (arm_controller__msg__MotionEvent *)allocator.allocate(sizeof(arm_controller__msg__MotionEvent), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(arm_controller__msg__MotionEvent));
  bool success = arm_controller__msg__MotionEvent__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
arm_controller__msg__MotionEvent__destroy(arm_controller__msg__MotionEvent * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    arm_controller__msg__MotionEvent__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
arm_controller__msg__MotionEvent__Sequence__init(arm_controller__msg__MotionEvent__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__MotionEvent * data = NULL;

  if (size) {
    data = (arm_controller__msg__MotionEvent *)allocator.zero_allocate(size, sizeof(arm_controller__msg__MotionEvent), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = arm_controller__msg__MotionEvent__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        arm_controller__msg__MotionEvent__fini(&data[i - 1]);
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
arm_controller__msg__MotionEvent__Sequence__fini(arm_controller__msg__MotionEvent__Sequence * array)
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
      arm_controller__msg__MotionEvent__fini(&array->data[i]);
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

arm_controller__msg__MotionEvent__Sequence *
arm_controller__msg__MotionEvent__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__MotionEvent__Sequence * array = (arm_controller__msg__MotionEvent__Sequence *)allocator.allocate(sizeof(arm_controller__msg__MotionEvent__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = arm_controller__msg__MotionEvent__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
arm_controller__msg__MotionEvent__Sequence__destroy(arm_controller__msg__MotionEvent__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    arm_controller__msg__MotionEvent__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
arm_controller__msg__MotionEvent__Sequence__are_equal(const arm_controller__msg__MotionEvent__Sequence * lhs, const arm_controller__msg__MotionEvent__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!arm_controller__msg__MotionEvent__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
arm_controller__msg__MotionEvent__Sequence__copy(
  const arm_controller__msg__MotionEvent__Sequence * input,
  arm_controller__msg__MotionEvent__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(arm_controller__msg__MotionEvent);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    arm_controller__msg__MotionEvent * data =
      (arm_controller__msg__MotionEvent *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!arm_controller__msg__MotionEvent__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          arm_controller__msg__MotionEvent__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!arm_controller__msg__MotionEvent__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
