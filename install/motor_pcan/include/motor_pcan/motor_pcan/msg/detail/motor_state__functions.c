// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from motor_pcan:msg/MotorState.idl
// generated code does not contain a copyright notice
#include "motor_pcan/msg/detail/motor_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
motor_pcan__msg__MotorState__init(motor_pcan__msg__MotorState * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    motor_pcan__msg__MotorState__fini(msg);
    return false;
  }
  // online
  // enabled
  // drive_state
  // position
  // velocity
  // torque
  // mos_temperature
  // coil_temperature
  return true;
}

void
motor_pcan__msg__MotorState__fini(motor_pcan__msg__MotorState * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // online
  // enabled
  // drive_state
  // position
  // velocity
  // torque
  // mos_temperature
  // coil_temperature
}

bool
motor_pcan__msg__MotorState__are_equal(const motor_pcan__msg__MotorState * lhs, const motor_pcan__msg__MotorState * rhs)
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
  // online
  if (lhs->online != rhs->online) {
    return false;
  }
  // enabled
  if (lhs->enabled != rhs->enabled) {
    return false;
  }
  // drive_state
  if (lhs->drive_state != rhs->drive_state) {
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
  // mos_temperature
  if (lhs->mos_temperature != rhs->mos_temperature) {
    return false;
  }
  // coil_temperature
  if (lhs->coil_temperature != rhs->coil_temperature) {
    return false;
  }
  return true;
}

bool
motor_pcan__msg__MotorState__copy(
  const motor_pcan__msg__MotorState * input,
  motor_pcan__msg__MotorState * output)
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
  // online
  output->online = input->online;
  // enabled
  output->enabled = input->enabled;
  // drive_state
  output->drive_state = input->drive_state;
  // position
  output->position = input->position;
  // velocity
  output->velocity = input->velocity;
  // torque
  output->torque = input->torque;
  // mos_temperature
  output->mos_temperature = input->mos_temperature;
  // coil_temperature
  output->coil_temperature = input->coil_temperature;
  return true;
}

motor_pcan__msg__MotorState *
motor_pcan__msg__MotorState__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MotorState * msg = (motor_pcan__msg__MotorState *)allocator.allocate(sizeof(motor_pcan__msg__MotorState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(motor_pcan__msg__MotorState));
  bool success = motor_pcan__msg__MotorState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
motor_pcan__msg__MotorState__destroy(motor_pcan__msg__MotorState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    motor_pcan__msg__MotorState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
motor_pcan__msg__MotorState__Sequence__init(motor_pcan__msg__MotorState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MotorState * data = NULL;

  if (size) {
    data = (motor_pcan__msg__MotorState *)allocator.zero_allocate(size, sizeof(motor_pcan__msg__MotorState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = motor_pcan__msg__MotorState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        motor_pcan__msg__MotorState__fini(&data[i - 1]);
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
motor_pcan__msg__MotorState__Sequence__fini(motor_pcan__msg__MotorState__Sequence * array)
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
      motor_pcan__msg__MotorState__fini(&array->data[i]);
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

motor_pcan__msg__MotorState__Sequence *
motor_pcan__msg__MotorState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MotorState__Sequence * array = (motor_pcan__msg__MotorState__Sequence *)allocator.allocate(sizeof(motor_pcan__msg__MotorState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = motor_pcan__msg__MotorState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
motor_pcan__msg__MotorState__Sequence__destroy(motor_pcan__msg__MotorState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    motor_pcan__msg__MotorState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
motor_pcan__msg__MotorState__Sequence__are_equal(const motor_pcan__msg__MotorState__Sequence * lhs, const motor_pcan__msg__MotorState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!motor_pcan__msg__MotorState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
motor_pcan__msg__MotorState__Sequence__copy(
  const motor_pcan__msg__MotorState__Sequence * input,
  motor_pcan__msg__MotorState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(motor_pcan__msg__MotorState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    motor_pcan__msg__MotorState * data =
      (motor_pcan__msg__MotorState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!motor_pcan__msg__MotorState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          motor_pcan__msg__MotorState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!motor_pcan__msg__MotorState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
