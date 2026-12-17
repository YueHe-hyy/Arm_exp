// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from motor_pcan:srv/Dm4310Move.idl
// generated code does not contain a copyright notice

#ifndef MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__FUNCTIONS_H_
#define MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "motor_pcan/msg/rosidl_generator_c__visibility_control.h"

#include "motor_pcan/srv/detail/dm4310_move__struct.h"

/// Initialize srv/Dm4310Move message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * motor_pcan__srv__Dm4310Move_Request
 * )) before or use
 * motor_pcan__srv__Dm4310Move_Request__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Request__init(motor_pcan__srv__Dm4310Move_Request * msg);

/// Finalize srv/Dm4310Move message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Request__fini(motor_pcan__srv__Dm4310Move_Request * msg);

/// Create srv/Dm4310Move message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * motor_pcan__srv__Dm4310Move_Request__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
motor_pcan__srv__Dm4310Move_Request *
motor_pcan__srv__Dm4310Move_Request__create();

/// Destroy srv/Dm4310Move message.
/**
 * It calls
 * motor_pcan__srv__Dm4310Move_Request__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Request__destroy(motor_pcan__srv__Dm4310Move_Request * msg);

/// Check for srv/Dm4310Move message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Request__are_equal(const motor_pcan__srv__Dm4310Move_Request * lhs, const motor_pcan__srv__Dm4310Move_Request * rhs);

/// Copy a srv/Dm4310Move message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Request__copy(
  const motor_pcan__srv__Dm4310Move_Request * input,
  motor_pcan__srv__Dm4310Move_Request * output);

/// Initialize array of srv/Dm4310Move messages.
/**
 * It allocates the memory for the number of elements and calls
 * motor_pcan__srv__Dm4310Move_Request__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Request__Sequence__init(motor_pcan__srv__Dm4310Move_Request__Sequence * array, size_t size);

/// Finalize array of srv/Dm4310Move messages.
/**
 * It calls
 * motor_pcan__srv__Dm4310Move_Request__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Request__Sequence__fini(motor_pcan__srv__Dm4310Move_Request__Sequence * array);

/// Create array of srv/Dm4310Move messages.
/**
 * It allocates the memory for the array and calls
 * motor_pcan__srv__Dm4310Move_Request__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
motor_pcan__srv__Dm4310Move_Request__Sequence *
motor_pcan__srv__Dm4310Move_Request__Sequence__create(size_t size);

/// Destroy array of srv/Dm4310Move messages.
/**
 * It calls
 * motor_pcan__srv__Dm4310Move_Request__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Request__Sequence__destroy(motor_pcan__srv__Dm4310Move_Request__Sequence * array);

/// Check for srv/Dm4310Move message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Request__Sequence__are_equal(const motor_pcan__srv__Dm4310Move_Request__Sequence * lhs, const motor_pcan__srv__Dm4310Move_Request__Sequence * rhs);

/// Copy an array of srv/Dm4310Move messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Request__Sequence__copy(
  const motor_pcan__srv__Dm4310Move_Request__Sequence * input,
  motor_pcan__srv__Dm4310Move_Request__Sequence * output);

/// Initialize srv/Dm4310Move message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * motor_pcan__srv__Dm4310Move_Response
 * )) before or use
 * motor_pcan__srv__Dm4310Move_Response__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Response__init(motor_pcan__srv__Dm4310Move_Response * msg);

/// Finalize srv/Dm4310Move message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Response__fini(motor_pcan__srv__Dm4310Move_Response * msg);

/// Create srv/Dm4310Move message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * motor_pcan__srv__Dm4310Move_Response__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
motor_pcan__srv__Dm4310Move_Response *
motor_pcan__srv__Dm4310Move_Response__create();

/// Destroy srv/Dm4310Move message.
/**
 * It calls
 * motor_pcan__srv__Dm4310Move_Response__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Response__destroy(motor_pcan__srv__Dm4310Move_Response * msg);

/// Check for srv/Dm4310Move message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Response__are_equal(const motor_pcan__srv__Dm4310Move_Response * lhs, const motor_pcan__srv__Dm4310Move_Response * rhs);

/// Copy a srv/Dm4310Move message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Response__copy(
  const motor_pcan__srv__Dm4310Move_Response * input,
  motor_pcan__srv__Dm4310Move_Response * output);

/// Initialize array of srv/Dm4310Move messages.
/**
 * It allocates the memory for the number of elements and calls
 * motor_pcan__srv__Dm4310Move_Response__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Response__Sequence__init(motor_pcan__srv__Dm4310Move_Response__Sequence * array, size_t size);

/// Finalize array of srv/Dm4310Move messages.
/**
 * It calls
 * motor_pcan__srv__Dm4310Move_Response__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Response__Sequence__fini(motor_pcan__srv__Dm4310Move_Response__Sequence * array);

/// Create array of srv/Dm4310Move messages.
/**
 * It allocates the memory for the array and calls
 * motor_pcan__srv__Dm4310Move_Response__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
motor_pcan__srv__Dm4310Move_Response__Sequence *
motor_pcan__srv__Dm4310Move_Response__Sequence__create(size_t size);

/// Destroy array of srv/Dm4310Move messages.
/**
 * It calls
 * motor_pcan__srv__Dm4310Move_Response__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
void
motor_pcan__srv__Dm4310Move_Response__Sequence__destroy(motor_pcan__srv__Dm4310Move_Response__Sequence * array);

/// Check for srv/Dm4310Move message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Response__Sequence__are_equal(const motor_pcan__srv__Dm4310Move_Response__Sequence * lhs, const motor_pcan__srv__Dm4310Move_Response__Sequence * rhs);

/// Copy an array of srv/Dm4310Move messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_motor_pcan
bool
motor_pcan__srv__Dm4310Move_Response__Sequence__copy(
  const motor_pcan__srv__Dm4310Move_Response__Sequence * input,
  motor_pcan__srv__Dm4310Move_Response__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // MOTOR_PCAN__SRV__DETAIL__DM4310_MOVE__FUNCTIONS_H_
