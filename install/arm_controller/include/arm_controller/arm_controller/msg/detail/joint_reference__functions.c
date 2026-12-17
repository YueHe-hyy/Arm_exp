// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from arm_controller:msg/JointReference.idl
// generated code does not contain a copyright notice
#include "arm_controller/msg/detail/joint_reference__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
arm_controller__msg__JointReference__init(arm_controller__msg__JointReference * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    arm_controller__msg__JointReference__fini(msg);
    return false;
  }
  // joint_angle
  // joint_velocity
  // joint_acceleration
  return true;
}

void
arm_controller__msg__JointReference__fini(arm_controller__msg__JointReference * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // joint_angle
  // joint_velocity
  // joint_acceleration
}

bool
arm_controller__msg__JointReference__are_equal(const arm_controller__msg__JointReference * lhs, const arm_controller__msg__JointReference * rhs)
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
  // joint_angle
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->joint_angle[i] != rhs->joint_angle[i]) {
      return false;
    }
  }
  // joint_velocity
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->joint_velocity[i] != rhs->joint_velocity[i]) {
      return false;
    }
  }
  // joint_acceleration
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->joint_acceleration[i] != rhs->joint_acceleration[i]) {
      return false;
    }
  }
  return true;
}

bool
arm_controller__msg__JointReference__copy(
  const arm_controller__msg__JointReference * input,
  arm_controller__msg__JointReference * output)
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
  // joint_angle
  for (size_t i = 0; i < 3; ++i) {
    output->joint_angle[i] = input->joint_angle[i];
  }
  // joint_velocity
  for (size_t i = 0; i < 3; ++i) {
    output->joint_velocity[i] = input->joint_velocity[i];
  }
  // joint_acceleration
  for (size_t i = 0; i < 3; ++i) {
    output->joint_acceleration[i] = input->joint_acceleration[i];
  }
  return true;
}

arm_controller__msg__JointReference *
arm_controller__msg__JointReference__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__JointReference * msg = (arm_controller__msg__JointReference *)allocator.allocate(sizeof(arm_controller__msg__JointReference), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(arm_controller__msg__JointReference));
  bool success = arm_controller__msg__JointReference__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
arm_controller__msg__JointReference__destroy(arm_controller__msg__JointReference * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    arm_controller__msg__JointReference__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
arm_controller__msg__JointReference__Sequence__init(arm_controller__msg__JointReference__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__JointReference * data = NULL;

  if (size) {
    data = (arm_controller__msg__JointReference *)allocator.zero_allocate(size, sizeof(arm_controller__msg__JointReference), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = arm_controller__msg__JointReference__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        arm_controller__msg__JointReference__fini(&data[i - 1]);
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
arm_controller__msg__JointReference__Sequence__fini(arm_controller__msg__JointReference__Sequence * array)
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
      arm_controller__msg__JointReference__fini(&array->data[i]);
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

arm_controller__msg__JointReference__Sequence *
arm_controller__msg__JointReference__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__JointReference__Sequence * array = (arm_controller__msg__JointReference__Sequence *)allocator.allocate(sizeof(arm_controller__msg__JointReference__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = arm_controller__msg__JointReference__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
arm_controller__msg__JointReference__Sequence__destroy(arm_controller__msg__JointReference__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    arm_controller__msg__JointReference__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
arm_controller__msg__JointReference__Sequence__are_equal(const arm_controller__msg__JointReference__Sequence * lhs, const arm_controller__msg__JointReference__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!arm_controller__msg__JointReference__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
arm_controller__msg__JointReference__Sequence__copy(
  const arm_controller__msg__JointReference__Sequence * input,
  arm_controller__msg__JointReference__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(arm_controller__msg__JointReference);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    arm_controller__msg__JointReference * data =
      (arm_controller__msg__JointReference *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!arm_controller__msg__JointReference__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          arm_controller__msg__JointReference__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!arm_controller__msg__JointReference__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
