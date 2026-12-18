// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from motor_pcan:msg/MotorControlState.idl
// generated code does not contain a copyright notice
#include "motor_pcan/msg/detail/motor_control_state__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"

bool
motor_pcan__msg__MotorControlState__init(motor_pcan__msg__MotorControlState * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    motor_pcan__msg__MotorControlState__fini(msg);
    return false;
  }
  // enable_sequence
  // velocity_command_native
  // velocity_feedback_native
  // motor_kd
  // gravity_feedforward_nm
  // modeled_total_torque_nm
  // feedback_torque_nm
  // feedback_age_sec
  return true;
}

void
motor_pcan__msg__MotorControlState__fini(motor_pcan__msg__MotorControlState * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // enable_sequence
  // velocity_command_native
  // velocity_feedback_native
  // motor_kd
  // gravity_feedforward_nm
  // modeled_total_torque_nm
  // feedback_torque_nm
  // feedback_age_sec
}

bool
motor_pcan__msg__MotorControlState__are_equal(const motor_pcan__msg__MotorControlState * lhs, const motor_pcan__msg__MotorControlState * rhs)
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
  // enable_sequence
  if (lhs->enable_sequence != rhs->enable_sequence) {
    return false;
  }
  // velocity_command_native
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->velocity_command_native[i] != rhs->velocity_command_native[i]) {
      return false;
    }
  }
  // velocity_feedback_native
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->velocity_feedback_native[i] != rhs->velocity_feedback_native[i]) {
      return false;
    }
  }
  // motor_kd
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->motor_kd[i] != rhs->motor_kd[i]) {
      return false;
    }
  }
  // gravity_feedforward_nm
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->gravity_feedforward_nm[i] != rhs->gravity_feedforward_nm[i]) {
      return false;
    }
  }
  // modeled_total_torque_nm
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->modeled_total_torque_nm[i] != rhs->modeled_total_torque_nm[i]) {
      return false;
    }
  }
  // feedback_torque_nm
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->feedback_torque_nm[i] != rhs->feedback_torque_nm[i]) {
      return false;
    }
  }
  // feedback_age_sec
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->feedback_age_sec[i] != rhs->feedback_age_sec[i]) {
      return false;
    }
  }
  return true;
}

bool
motor_pcan__msg__MotorControlState__copy(
  const motor_pcan__msg__MotorControlState * input,
  motor_pcan__msg__MotorControlState * output)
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
  // enable_sequence
  output->enable_sequence = input->enable_sequence;
  // velocity_command_native
  for (size_t i = 0; i < 3; ++i) {
    output->velocity_command_native[i] = input->velocity_command_native[i];
  }
  // velocity_feedback_native
  for (size_t i = 0; i < 3; ++i) {
    output->velocity_feedback_native[i] = input->velocity_feedback_native[i];
  }
  // motor_kd
  for (size_t i = 0; i < 3; ++i) {
    output->motor_kd[i] = input->motor_kd[i];
  }
  // gravity_feedforward_nm
  for (size_t i = 0; i < 3; ++i) {
    output->gravity_feedforward_nm[i] = input->gravity_feedforward_nm[i];
  }
  // modeled_total_torque_nm
  for (size_t i = 0; i < 3; ++i) {
    output->modeled_total_torque_nm[i] = input->modeled_total_torque_nm[i];
  }
  // feedback_torque_nm
  for (size_t i = 0; i < 3; ++i) {
    output->feedback_torque_nm[i] = input->feedback_torque_nm[i];
  }
  // feedback_age_sec
  for (size_t i = 0; i < 3; ++i) {
    output->feedback_age_sec[i] = input->feedback_age_sec[i];
  }
  return true;
}

motor_pcan__msg__MotorControlState *
motor_pcan__msg__MotorControlState__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MotorControlState * msg = (motor_pcan__msg__MotorControlState *)allocator.allocate(sizeof(motor_pcan__msg__MotorControlState), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(motor_pcan__msg__MotorControlState));
  bool success = motor_pcan__msg__MotorControlState__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
motor_pcan__msg__MotorControlState__destroy(motor_pcan__msg__MotorControlState * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    motor_pcan__msg__MotorControlState__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
motor_pcan__msg__MotorControlState__Sequence__init(motor_pcan__msg__MotorControlState__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MotorControlState * data = NULL;

  if (size) {
    data = (motor_pcan__msg__MotorControlState *)allocator.zero_allocate(size, sizeof(motor_pcan__msg__MotorControlState), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = motor_pcan__msg__MotorControlState__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        motor_pcan__msg__MotorControlState__fini(&data[i - 1]);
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
motor_pcan__msg__MotorControlState__Sequence__fini(motor_pcan__msg__MotorControlState__Sequence * array)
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
      motor_pcan__msg__MotorControlState__fini(&array->data[i]);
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

motor_pcan__msg__MotorControlState__Sequence *
motor_pcan__msg__MotorControlState__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__MotorControlState__Sequence * array = (motor_pcan__msg__MotorControlState__Sequence *)allocator.allocate(sizeof(motor_pcan__msg__MotorControlState__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = motor_pcan__msg__MotorControlState__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
motor_pcan__msg__MotorControlState__Sequence__destroy(motor_pcan__msg__MotorControlState__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    motor_pcan__msg__MotorControlState__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
motor_pcan__msg__MotorControlState__Sequence__are_equal(const motor_pcan__msg__MotorControlState__Sequence * lhs, const motor_pcan__msg__MotorControlState__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!motor_pcan__msg__MotorControlState__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
motor_pcan__msg__MotorControlState__Sequence__copy(
  const motor_pcan__msg__MotorControlState__Sequence * input,
  motor_pcan__msg__MotorControlState__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(motor_pcan__msg__MotorControlState);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    motor_pcan__msg__MotorControlState * data =
      (motor_pcan__msg__MotorControlState *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!motor_pcan__msg__MotorControlState__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          motor_pcan__msg__MotorControlState__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!motor_pcan__msg__MotorControlState__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
