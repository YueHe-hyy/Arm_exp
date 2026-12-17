// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice
#include "arm_controller/msg/detail/wrist_torque_breakdown__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
arm_controller__msg__WristTorqueBreakdown__init(arm_controller__msg__WristTorqueBreakdown * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    arm_controller__msg__WristTorqueBreakdown__fini(msg);
    return false;
  }
  // m31_u1
  // m32_u2
  // m33_u3
  // coriolis
  // gravity
  // other_compensation
  // before_controller_limit
  // after_controller_limit
  // fsm_compensation
  // controller_command
  return true;
}

void
arm_controller__msg__WristTorqueBreakdown__fini(arm_controller__msg__WristTorqueBreakdown * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // m31_u1
  // m32_u2
  // m33_u3
  // coriolis
  // gravity
  // other_compensation
  // before_controller_limit
  // after_controller_limit
  // fsm_compensation
  // controller_command
}

bool
arm_controller__msg__WristTorqueBreakdown__are_equal(const arm_controller__msg__WristTorqueBreakdown * lhs, const arm_controller__msg__WristTorqueBreakdown * rhs)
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
  // m31_u1
  if (lhs->m31_u1 != rhs->m31_u1) {
    return false;
  }
  // m32_u2
  if (lhs->m32_u2 != rhs->m32_u2) {
    return false;
  }
  // m33_u3
  if (lhs->m33_u3 != rhs->m33_u3) {
    return false;
  }
  // coriolis
  if (lhs->coriolis != rhs->coriolis) {
    return false;
  }
  // gravity
  if (lhs->gravity != rhs->gravity) {
    return false;
  }
  // other_compensation
  if (lhs->other_compensation != rhs->other_compensation) {
    return false;
  }
  // before_controller_limit
  if (lhs->before_controller_limit != rhs->before_controller_limit) {
    return false;
  }
  // after_controller_limit
  if (lhs->after_controller_limit != rhs->after_controller_limit) {
    return false;
  }
  // fsm_compensation
  if (lhs->fsm_compensation != rhs->fsm_compensation) {
    return false;
  }
  // controller_command
  if (lhs->controller_command != rhs->controller_command) {
    return false;
  }
  return true;
}

bool
arm_controller__msg__WristTorqueBreakdown__copy(
  const arm_controller__msg__WristTorqueBreakdown * input,
  arm_controller__msg__WristTorqueBreakdown * output)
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
  // m31_u1
  output->m31_u1 = input->m31_u1;
  // m32_u2
  output->m32_u2 = input->m32_u2;
  // m33_u3
  output->m33_u3 = input->m33_u3;
  // coriolis
  output->coriolis = input->coriolis;
  // gravity
  output->gravity = input->gravity;
  // other_compensation
  output->other_compensation = input->other_compensation;
  // before_controller_limit
  output->before_controller_limit = input->before_controller_limit;
  // after_controller_limit
  output->after_controller_limit = input->after_controller_limit;
  // fsm_compensation
  output->fsm_compensation = input->fsm_compensation;
  // controller_command
  output->controller_command = input->controller_command;
  return true;
}

arm_controller__msg__WristTorqueBreakdown *
arm_controller__msg__WristTorqueBreakdown__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__WristTorqueBreakdown * msg = (arm_controller__msg__WristTorqueBreakdown *)allocator.allocate(sizeof(arm_controller__msg__WristTorqueBreakdown), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(arm_controller__msg__WristTorqueBreakdown));
  bool success = arm_controller__msg__WristTorqueBreakdown__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
arm_controller__msg__WristTorqueBreakdown__destroy(arm_controller__msg__WristTorqueBreakdown * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    arm_controller__msg__WristTorqueBreakdown__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
arm_controller__msg__WristTorqueBreakdown__Sequence__init(arm_controller__msg__WristTorqueBreakdown__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__WristTorqueBreakdown * data = NULL;

  if (size) {
    data = (arm_controller__msg__WristTorqueBreakdown *)allocator.zero_allocate(size, sizeof(arm_controller__msg__WristTorqueBreakdown), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = arm_controller__msg__WristTorqueBreakdown__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        arm_controller__msg__WristTorqueBreakdown__fini(&data[i - 1]);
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
arm_controller__msg__WristTorqueBreakdown__Sequence__fini(arm_controller__msg__WristTorqueBreakdown__Sequence * array)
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
      arm_controller__msg__WristTorqueBreakdown__fini(&array->data[i]);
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

arm_controller__msg__WristTorqueBreakdown__Sequence *
arm_controller__msg__WristTorqueBreakdown__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  arm_controller__msg__WristTorqueBreakdown__Sequence * array = (arm_controller__msg__WristTorqueBreakdown__Sequence *)allocator.allocate(sizeof(arm_controller__msg__WristTorqueBreakdown__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = arm_controller__msg__WristTorqueBreakdown__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
arm_controller__msg__WristTorqueBreakdown__Sequence__destroy(arm_controller__msg__WristTorqueBreakdown__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    arm_controller__msg__WristTorqueBreakdown__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
arm_controller__msg__WristTorqueBreakdown__Sequence__are_equal(const arm_controller__msg__WristTorqueBreakdown__Sequence * lhs, const arm_controller__msg__WristTorqueBreakdown__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!arm_controller__msg__WristTorqueBreakdown__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
arm_controller__msg__WristTorqueBreakdown__Sequence__copy(
  const arm_controller__msg__WristTorqueBreakdown__Sequence * input,
  arm_controller__msg__WristTorqueBreakdown__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(arm_controller__msg__WristTorqueBreakdown);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    arm_controller__msg__WristTorqueBreakdown * data =
      (arm_controller__msg__WristTorqueBreakdown *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!arm_controller__msg__WristTorqueBreakdown__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          arm_controller__msg__WristTorqueBreakdown__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!arm_controller__msg__WristTorqueBreakdown__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
