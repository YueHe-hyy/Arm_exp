// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from arm_controller:msg/WristTorqueBreakdown.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "arm_controller/msg/detail/wrist_torque_breakdown__struct.h"
#include "arm_controller/msg/detail/wrist_torque_breakdown__functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool builtin_interfaces__msg__time__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * builtin_interfaces__msg__time__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool arm_controller__msg__wrist_torque_breakdown__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[64];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("arm_controller.msg._wrist_torque_breakdown.WristTorqueBreakdown", full_classname_dest, 63) == 0);
  }
  arm_controller__msg__WristTorqueBreakdown * ros_message = _ros_message;
  {  // stamp
    PyObject * field = PyObject_GetAttrString(_pymsg, "stamp");
    if (!field) {
      return false;
    }
    if (!builtin_interfaces__msg__time__convert_from_py(field, &ros_message->stamp)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // m31_u1
    PyObject * field = PyObject_GetAttrString(_pymsg, "m31_u1");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->m31_u1 = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // m32_u2
    PyObject * field = PyObject_GetAttrString(_pymsg, "m32_u2");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->m32_u2 = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // m33_u3
    PyObject * field = PyObject_GetAttrString(_pymsg, "m33_u3");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->m33_u3 = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // coriolis
    PyObject * field = PyObject_GetAttrString(_pymsg, "coriolis");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->coriolis = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // gravity
    PyObject * field = PyObject_GetAttrString(_pymsg, "gravity");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->gravity = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // other_compensation
    PyObject * field = PyObject_GetAttrString(_pymsg, "other_compensation");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->other_compensation = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // before_controller_limit
    PyObject * field = PyObject_GetAttrString(_pymsg, "before_controller_limit");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->before_controller_limit = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // after_controller_limit
    PyObject * field = PyObject_GetAttrString(_pymsg, "after_controller_limit");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->after_controller_limit = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // fsm_compensation
    PyObject * field = PyObject_GetAttrString(_pymsg, "fsm_compensation");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->fsm_compensation = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // controller_command
    PyObject * field = PyObject_GetAttrString(_pymsg, "controller_command");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->controller_command = PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * arm_controller__msg__wrist_torque_breakdown__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of WristTorqueBreakdown */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("arm_controller.msg._wrist_torque_breakdown");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "WristTorqueBreakdown");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  arm_controller__msg__WristTorqueBreakdown * ros_message = (arm_controller__msg__WristTorqueBreakdown *)raw_ros_message;
  {  // stamp
    PyObject * field = NULL;
    field = builtin_interfaces__msg__time__convert_to_py(&ros_message->stamp);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "stamp", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // m31_u1
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->m31_u1);
    {
      int rc = PyObject_SetAttrString(_pymessage, "m31_u1", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // m32_u2
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->m32_u2);
    {
      int rc = PyObject_SetAttrString(_pymessage, "m32_u2", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // m33_u3
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->m33_u3);
    {
      int rc = PyObject_SetAttrString(_pymessage, "m33_u3", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // coriolis
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->coriolis);
    {
      int rc = PyObject_SetAttrString(_pymessage, "coriolis", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // gravity
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->gravity);
    {
      int rc = PyObject_SetAttrString(_pymessage, "gravity", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // other_compensation
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->other_compensation);
    {
      int rc = PyObject_SetAttrString(_pymessage, "other_compensation", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // before_controller_limit
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->before_controller_limit);
    {
      int rc = PyObject_SetAttrString(_pymessage, "before_controller_limit", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // after_controller_limit
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->after_controller_limit);
    {
      int rc = PyObject_SetAttrString(_pymessage, "after_controller_limit", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // fsm_compensation
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->fsm_compensation);
    {
      int rc = PyObject_SetAttrString(_pymessage, "fsm_compensation", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // controller_command
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->controller_command);
    {
      int rc = PyObject_SetAttrString(_pymessage, "controller_command", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
