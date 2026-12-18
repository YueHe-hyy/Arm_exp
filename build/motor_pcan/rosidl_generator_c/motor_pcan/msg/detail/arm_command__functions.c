// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from motor_pcan:msg/ArmCommand.idl
// generated code does not contain a copyright notice
#include "motor_pcan/msg/detail/arm_command__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"
// Member `motor_name`
#include "rosidl_runtime_c/string_functions.h"

bool
motor_pcan__msg__ArmCommand__init(motor_pcan__msg__ArmCommand * msg)
{
  if (!msg) {
    return false;
  }
  // enable_sequence
  // control_mode
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    motor_pcan__msg__ArmCommand__fini(msg);
    return false;
  }
  // motor_name
  for (size_t i = 0; i < 3; ++i) {
    if (!rosidl_runtime_c__String__init(&msg->motor_name[i])) {
      motor_pcan__msg__ArmCommand__fini(msg);
      return false;
    }
  }
  // joint_angle
  // joint_velocity
  // joint_torque
  // motor_kd
  return true;
}

void
motor_pcan__msg__ArmCommand__fini(motor_pcan__msg__ArmCommand * msg)
{
  if (!msg) {
    return;
  }
  // enable_sequence
  // control_mode
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // motor_name
  for (size_t i = 0; i < 3; ++i) {
    rosidl_runtime_c__String__fini(&msg->motor_name[i]);
  }
  // joint_angle
  // joint_velocity
  // joint_torque
  // motor_kd
}

bool
motor_pcan__msg__ArmCommand__are_equal(const motor_pcan__msg__ArmCommand * lhs, const motor_pcan__msg__ArmCommand * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // enable_sequence
  if (lhs->enable_sequence != rhs->enable_sequence) {
    return false;
  }
  // control_mode
  if (lhs->control_mode != rhs->control_mode) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->stamp), &(rhs->stamp)))
  {
    return false;
  }
  // motor_name
  for (size_t i = 0; i < 3; ++i) {
    if (!rosidl_runtime_c__String__are_equal(
        &(lhs->motor_name[i]), &(rhs->motor_name[i])))
    {
      return false;
    }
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
  // joint_torque
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->joint_torque[i] != rhs->joint_torque[i]) {
      return false;
    }
  }
  // motor_kd
  for (size_t i = 0; i < 3; ++i) {
    if (lhs->motor_kd[i] != rhs->motor_kd[i]) {
      return false;
    }
  }
  return true;
}

bool
motor_pcan__msg__ArmCommand__copy(
  const motor_pcan__msg__ArmCommand * input,
  motor_pcan__msg__ArmCommand * output)
{
  if (!input || !output) {
    return false;
  }
  // enable_sequence
  output->enable_sequence = input->enable_sequence;
  // control_mode
  output->control_mode = input->control_mode;
  // stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->stamp), &(output->stamp)))
  {
    return false;
  }
  // motor_name
  for (size_t i = 0; i < 3; ++i) {
    if (!rosidl_runtime_c__String__copy(
        &(input->motor_name[i]), &(output->motor_name[i])))
    {
      return false;
    }
  }
  // joint_angle
  for (size_t i = 0; i < 3; ++i) {
    output->joint_angle[i] = input->joint_angle[i];
  }
  // joint_velocity
  for (size_t i = 0; i < 3; ++i) {
    output->joint_velocity[i] = input->joint_velocity[i];
  }
  // joint_torque
  for (size_t i = 0; i < 3; ++i) {
    output->joint_torque[i] = input->joint_torque[i];
  }
  // motor_kd
  for (size_t i = 0; i < 3; ++i) {
    output->motor_kd[i] = input->motor_kd[i];
  }
  return true;
}

motor_pcan__msg__ArmCommand *
motor_pcan__msg__ArmCommand__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__ArmCommand * msg = (motor_pcan__msg__ArmCommand *)allocator.allocate(sizeof(motor_pcan__msg__ArmCommand), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(motor_pcan__msg__ArmCommand));
  bool success = motor_pcan__msg__ArmCommand__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
motor_pcan__msg__ArmCommand__destroy(motor_pcan__msg__ArmCommand * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    motor_pcan__msg__ArmCommand__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
motor_pcan__msg__ArmCommand__Sequence__init(motor_pcan__msg__ArmCommand__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__ArmCommand * data = NULL;

  if (size) {
    data = (motor_pcan__msg__ArmCommand *)allocator.zero_allocate(size, sizeof(motor_pcan__msg__ArmCommand), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = motor_pcan__msg__ArmCommand__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        motor_pcan__msg__ArmCommand__fini(&data[i - 1]);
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
motor_pcan__msg__ArmCommand__Sequence__fini(motor_pcan__msg__ArmCommand__Sequence * array)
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
      motor_pcan__msg__ArmCommand__fini(&array->data[i]);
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

motor_pcan__msg__ArmCommand__Sequence *
motor_pcan__msg__ArmCommand__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  motor_pcan__msg__ArmCommand__Sequence * array = (motor_pcan__msg__ArmCommand__Sequence *)allocator.allocate(sizeof(motor_pcan__msg__ArmCommand__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = motor_pcan__msg__ArmCommand__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
motor_pcan__msg__ArmCommand__Sequence__destroy(motor_pcan__msg__ArmCommand__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    motor_pcan__msg__ArmCommand__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
motor_pcan__msg__ArmCommand__Sequence__are_equal(const motor_pcan__msg__ArmCommand__Sequence * lhs, const motor_pcan__msg__ArmCommand__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!motor_pcan__msg__ArmCommand__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
motor_pcan__msg__ArmCommand__Sequence__copy(
  const motor_pcan__msg__ArmCommand__Sequence * input,
  motor_pcan__msg__ArmCommand__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(motor_pcan__msg__ArmCommand);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    motor_pcan__msg__ArmCommand * data =
      (motor_pcan__msg__ArmCommand *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!motor_pcan__msg__ArmCommand__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          motor_pcan__msg__ArmCommand__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!motor_pcan__msg__ArmCommand__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
