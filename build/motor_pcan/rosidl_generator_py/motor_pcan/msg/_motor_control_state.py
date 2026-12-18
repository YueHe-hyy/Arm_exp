# generated from rosidl_generator_py/resource/_idl.py.em
# with input from motor_pcan:msg/MotorControlState.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

# Member 'velocity_command_native'
# Member 'velocity_feedback_native'
# Member 'motor_kd'
# Member 'gravity_feedforward_nm'
# Member 'modeled_total_torque_nm'
# Member 'feedback_torque_nm'
# Member 'feedback_age_sec'
import numpy  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_MotorControlState(type):
    """Metaclass of message 'MotorControlState'."""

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
                'motor_pcan.msg.MotorControlState')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__motor_control_state
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__motor_control_state
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__motor_control_state
            cls._TYPE_SUPPORT = module.type_support_msg__msg__motor_control_state
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__motor_control_state

            from builtin_interfaces.msg import Time
            if Time.__class__._TYPE_SUPPORT is None:
                Time.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class MotorControlState(metaclass=Metaclass_MotorControlState):
    """Message class 'MotorControlState'."""

    __slots__ = [
        '_stamp',
        '_enable_sequence',
        '_velocity_command_native',
        '_velocity_feedback_native',
        '_motor_kd',
        '_gravity_feedforward_nm',
        '_modeled_total_torque_nm',
        '_feedback_torque_nm',
        '_feedback_age_sec',
    ]

    _fields_and_field_types = {
        'stamp': 'builtin_interfaces/Time',
        'enable_sequence': 'uint64',
        'velocity_command_native': 'double[3]',
        'velocity_feedback_native': 'double[3]',
        'motor_kd': 'double[3]',
        'gravity_feedforward_nm': 'double[3]',
        'modeled_total_torque_nm': 'double[3]',
        'feedback_torque_nm': 'double[3]',
        'feedback_age_sec': 'double[3]',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Time'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint64'),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
        rosidl_parser.definition.Array(rosidl_parser.definition.BasicType('double'), 3),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from builtin_interfaces.msg import Time
        self.stamp = kwargs.get('stamp', Time())
        self.enable_sequence = kwargs.get('enable_sequence', int())
        if 'velocity_command_native' not in kwargs:
            self.velocity_command_native = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.velocity_command_native = kwargs.get('velocity_command_native')
        if 'velocity_feedback_native' not in kwargs:
            self.velocity_feedback_native = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.velocity_feedback_native = kwargs.get('velocity_feedback_native')
        if 'motor_kd' not in kwargs:
            self.motor_kd = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.motor_kd = kwargs.get('motor_kd')
        if 'gravity_feedforward_nm' not in kwargs:
            self.gravity_feedforward_nm = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.gravity_feedforward_nm = kwargs.get('gravity_feedforward_nm')
        if 'modeled_total_torque_nm' not in kwargs:
            self.modeled_total_torque_nm = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.modeled_total_torque_nm = kwargs.get('modeled_total_torque_nm')
        if 'feedback_torque_nm' not in kwargs:
            self.feedback_torque_nm = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.feedback_torque_nm = kwargs.get('feedback_torque_nm')
        if 'feedback_age_sec' not in kwargs:
            self.feedback_age_sec = numpy.zeros(3, dtype=numpy.float64)
        else:
            self.feedback_age_sec = kwargs.get('feedback_age_sec')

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
        if self.stamp != other.stamp:
            return False
        if self.enable_sequence != other.enable_sequence:
            return False
        if any(self.velocity_command_native != other.velocity_command_native):
            return False
        if any(self.velocity_feedback_native != other.velocity_feedback_native):
            return False
        if any(self.motor_kd != other.motor_kd):
            return False
        if any(self.gravity_feedforward_nm != other.gravity_feedforward_nm):
            return False
        if any(self.modeled_total_torque_nm != other.modeled_total_torque_nm):
            return False
        if any(self.feedback_torque_nm != other.feedback_torque_nm):
            return False
        if any(self.feedback_age_sec != other.feedback_age_sec):
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def stamp(self):
        """Message field 'stamp'."""
        return self._stamp

    @stamp.setter
    def stamp(self, value):
        if __debug__:
            from builtin_interfaces.msg import Time
            assert \
                isinstance(value, Time), \
                "The 'stamp' field must be a sub message of type 'Time'"
        self._stamp = value

    @builtins.property
    def enable_sequence(self):
        """Message field 'enable_sequence'."""
        return self._enable_sequence

    @enable_sequence.setter
    def enable_sequence(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'enable_sequence' field must be of type 'int'"
            assert value >= 0 and value < 18446744073709551616, \
                "The 'enable_sequence' field must be an unsigned integer in [0, 18446744073709551615]"
        self._enable_sequence = value

    @builtins.property
    def velocity_command_native(self):
        """Message field 'velocity_command_native'."""
        return self._velocity_command_native

    @velocity_command_native.setter
    def velocity_command_native(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'velocity_command_native' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'velocity_command_native' numpy.ndarray() must have a size of 3"
            self._velocity_command_native = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'velocity_command_native' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._velocity_command_native = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def velocity_feedback_native(self):
        """Message field 'velocity_feedback_native'."""
        return self._velocity_feedback_native

    @velocity_feedback_native.setter
    def velocity_feedback_native(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'velocity_feedback_native' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'velocity_feedback_native' numpy.ndarray() must have a size of 3"
            self._velocity_feedback_native = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'velocity_feedback_native' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._velocity_feedback_native = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def motor_kd(self):
        """Message field 'motor_kd'."""
        return self._motor_kd

    @motor_kd.setter
    def motor_kd(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'motor_kd' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'motor_kd' numpy.ndarray() must have a size of 3"
            self._motor_kd = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'motor_kd' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._motor_kd = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def gravity_feedforward_nm(self):
        """Message field 'gravity_feedforward_nm'."""
        return self._gravity_feedforward_nm

    @gravity_feedforward_nm.setter
    def gravity_feedforward_nm(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'gravity_feedforward_nm' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'gravity_feedforward_nm' numpy.ndarray() must have a size of 3"
            self._gravity_feedforward_nm = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'gravity_feedforward_nm' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._gravity_feedforward_nm = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def modeled_total_torque_nm(self):
        """Message field 'modeled_total_torque_nm'."""
        return self._modeled_total_torque_nm

    @modeled_total_torque_nm.setter
    def modeled_total_torque_nm(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'modeled_total_torque_nm' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'modeled_total_torque_nm' numpy.ndarray() must have a size of 3"
            self._modeled_total_torque_nm = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'modeled_total_torque_nm' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._modeled_total_torque_nm = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def feedback_torque_nm(self):
        """Message field 'feedback_torque_nm'."""
        return self._feedback_torque_nm

    @feedback_torque_nm.setter
    def feedback_torque_nm(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'feedback_torque_nm' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'feedback_torque_nm' numpy.ndarray() must have a size of 3"
            self._feedback_torque_nm = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'feedback_torque_nm' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._feedback_torque_nm = numpy.array(value, dtype=numpy.float64)

    @builtins.property
    def feedback_age_sec(self):
        """Message field 'feedback_age_sec'."""
        return self._feedback_age_sec

    @feedback_age_sec.setter
    def feedback_age_sec(self, value):
        if isinstance(value, numpy.ndarray):
            assert value.dtype == numpy.float64, \
                "The 'feedback_age_sec' numpy.ndarray() must have the dtype of 'numpy.float64'"
            assert value.size == 3, \
                "The 'feedback_age_sec' numpy.ndarray() must have a size of 3"
            self._feedback_age_sec = value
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
                 all(not (val < -1.7976931348623157e+308 or val > 1.7976931348623157e+308) or math.isinf(val) for val in value)), \
                "The 'feedback_age_sec' field must be a set or sequence with length 3 and each value of type 'float' and each double in [-179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000, 179769313486231570814527423731704356798070567525844996598917476803157260780028538760589558632766878171540458953514382464234321326889464182768467546703537516986049910576551282076245490090389328944075868508455133942304583236903222948165808559332123348274797826204144723168738177180919299881250404026184124858368.000000]"
        self._feedback_age_sec = numpy.array(value, dtype=numpy.float64)
