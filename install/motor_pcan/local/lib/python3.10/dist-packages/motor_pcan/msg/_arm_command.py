# generated from rosidl_generator_py/resource/_idl.py.em
# with input from motor_pcan:msg/ArmCommand.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

# Member 'joint_angle'
# Member 'joint_velocity'
# Member 'joint_torque'
import numpy  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_ArmCommand(type):
    """Metaclass of message 'ArmCommand'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('motor_pcan')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'motor_pcan.msg.ArmCommand')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__arm_command
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__arm_command
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__arm_command
            cls._TYPE_SUPPORT = module.type_support_msg__msg__arm_command
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__arm_command

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class ArmCommand(metaclass=Metaclass_ArmCommand):
    """Message class 'ArmCommand'."""

    __slots__ = [
        '_motor_name',
        '_joint_angle',
        '_joint_velocity',
        '_joint_torque',
    ]

    _fields_and_field_types = {
        'motor_name': 'string[3]',
        'joint_angle': 'float[3]',
        'joint_velocity': 'float[3]',
        'joint_torque': 'float[3]',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.Array(rosidl_parser.definition.UnboundedString(), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('float'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('float'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('float'), 3),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.motor_name = kwargs.get(
            'motor_name',
            [str() for x in range(3)]
        )
        if 'joint_angle' not in kwargs:
            self.joint_angle = numpy.zeros(3, dtype=numpy.float32)
        else:
            self.joint_angle = kwargs.get('joint_angle')
        if 'joint_velocity' not in kwargs:
            self.joint_velocity = numpy.zeros(3, dtype=numpy.float32)
        else:
            self.joint_velocity = kwargs.get('joint_velocity')
        if 'joint_torque' not in kwargs:
            self.joint_torque = numpy.zeros(3, dtype=numpy.float32)
        else:
            self.joint_torque = kwargs.get('joint_torque')

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.motor_name != other.motor_name:
            return False
        if any(self.joint_angle != other.joint_angle):
            return False
        if any(self.joint_velocity != other.joint_velocity):
            return False
        if any(self.joint_torque != other.joint_torque):
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def motor_name(self):
        """Message field 'motor_name'."""
        return self._motor_name

    @motor_name.setter
    def motor_name(self, value):
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 len(value) == 3 and
                 all(isinstance(v, str) for v in value) and
                 True), \
                "The 'motor_name' field must be a set or sequence with length 3 and each value of type 'str'"
        self._motor_name = value

    @builtins.property
    def joint_angle(self):
        """Message field 'joint_angle'."""
        return self._joint_angle

    @joint_angle.setter
    def joint_angle(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float32, \
                "The 'joint_angle' numpy.ndarray() must have the dtype of 'numpy.float32'"
            assert value.size == 3, \
                "The 'joint_angle' numpy.ndarray() must have a size of 3"
            self._joint_angle = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 len(value) == 3 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -3.402823466e+38 or val > 3.402823466e+38) or math.isinf(val) for val in value)), \
                "The 'joint_angle' field must be a set or sequence with length 3 and each value of type 'float' and each float in [-340282346600000016151267322115014000640.000000, 340282346600000016151267322115014000640.000000]"
        self._joint_angle = numpy.array(value, dtype=numpy.float32)

    @builtins.property
    def joint_velocity(self):
        """Message field 'joint_velocity'."""
        return self._joint_velocity

    @joint_velocity.setter
    def joint_velocity(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float32, \
                "The 'joint_velocity' numpy.ndarray() must have the dtype of 'numpy.float32'"
            assert value.size == 3, \
                "The 'joint_velocity' numpy.ndarray() must have a size of 3"
            self._joint_velocity = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 len(value) == 3 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -3.402823466e+38 or val > 3.402823466e+38) or math.isinf(val) for val in value)), \
                "The 'joint_velocity' field must be a set or sequence with length 3 and each value of type 'float' and each float in [-340282346600000016151267322115014000640.000000, 340282346600000016151267322115014000640.000000]"
        self._joint_velocity = numpy.array(value, dtype=numpy.float32)

    @builtins.property
    def joint_torque(self):
        """Message field 'joint_torque'."""
        return self._joint_torque

    @joint_torque.setter
    def joint_torque(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float32, \
                "The 'joint_torque' numpy.ndarray() must have the dtype of 'numpy.float32'"
            assert value.size == 3, \
                "The 'joint_torque' numpy.ndarray() must have a size of 3"
            self._joint_torque = value
            return
        if __debug__:
            from collections.abc import Sequence
            from collections.abc import Set
            from collections import UserList
            from collections import UserString
            assert \
                ((isinstance(value, Sequence) or
                  isinstance(value, Set) or
                  isinstance(value, UserList)) and
                 not isinstance(value, str) and
                 not isinstance(value, UserString) and
                 len(value) == 3 and
                 all(isinstance(v, float) for v in value) and
                 all(not (val < -3.402823466e+38 or val > 3.402823466e+38) or math.isinf(val) for val in value)), \
                "The 'joint_torque' field must be a set or sequence with length 3 and each value of type 'float' and each float in [-340282346600000016151267322115014000640.000000, 340282346600000016151267322115014000640.000000]"
        self._joint_torque = numpy.array(value, dtype=numpy.float32)
