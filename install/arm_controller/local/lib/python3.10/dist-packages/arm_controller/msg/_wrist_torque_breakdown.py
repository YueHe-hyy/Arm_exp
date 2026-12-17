# generated from rosidl_generator_py/resource/_idl.py.em
# with input from arm_controller:msg/WristTorqueBreakdown.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_WristTorqueBreakdown(type):
    """Metaclass of message 'WristTorqueBreakdown'."""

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
            module = import_type_support('arm_controller')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'arm_controller.msg.WristTorqueBreakdown')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__wrist_torque_breakdown
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__wrist_torque_breakdown
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__wrist_torque_breakdown
            cls._TYPE_SUPPORT = module.type_support_msg__msg__wrist_torque_breakdown
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__wrist_torque_breakdown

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


class WristTorqueBreakdown(metaclass=Metaclass_WristTorqueBreakdown):
    """Message class 'WristTorqueBreakdown'."""

    __slots__ = [
        '_stamp',
        '_m31_u1',
        '_m32_u2',
        '_m33_u3',
        '_coriolis',
        '_gravity',
        '_other_compensation',
        '_before_controller_limit',
        '_after_controller_limit',
        '_fsm_compensation',
        '_controller_command',
    ]

    _fields_and_field_types = {
        'stamp': 'builtin_interfaces/Time',
        'm31_u1': 'double',
        'm32_u2': 'double',
        'm33_u3': 'double',
        'coriolis': 'double',
        'gravity': 'double',
        'other_compensation': 'double',
        'before_controller_limit': 'double',
        'after_controller_limit': 'double',
        'fsm_compensation': 'double',
        'controller_command': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Time'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from builtin_interfaces.msg import Time
        self.stamp = kwargs.get('stamp', Time())
        self.m31_u1 = kwargs.get('m31_u1', float())
        self.m32_u2 = kwargs.get('m32_u2', float())
        self.m33_u3 = kwargs.get('m33_u3', float())
        self.coriolis = kwargs.get('coriolis', float())
        self.gravity = kwargs.get('gravity', float())
        self.other_compensation = kwargs.get('other_compensation', float())
        self.before_controller_limit = kwargs.get('before_controller_limit', float())
        self.after_controller_limit = kwargs.get('after_controller_limit', float())
        self.fsm_compensation = kwargs.get('fsm_compensation', float())
        self.controller_command = kwargs.get('controller_command', float())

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
        if self.m31_u1 != other.m31_u1:
            return False
        if self.m32_u2 != other.m32_u2:
            return False
        if self.m33_u3 != other.m33_u3:
            return False
        if self.coriolis != other.coriolis:
            return False
        if self.gravity != other.gravity:
            return False
        if self.other_compensation != other.other_compensation:
            return False
        if self.before_controller_limit != other.before_controller_limit:
            return False
        if self.after_controller_limit != other.after_controller_limit:
            return False
        if self.fsm_compensation != other.fsm_compensation:
            return False
        if self.controller_command != other.controller_command:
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
    def m31_u1(self):
        """Message field 'm31_u1'."""
        return self._m31_u1

    @m31_u1.setter
    def m31_u1(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'm31_u1' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'm31_u1' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._m31_u1 = value

    @builtins.property
    def m32_u2(self):
        """Message field 'm32_u2'."""
        return self._m32_u2

    @m32_u2.setter
    def m32_u2(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'm32_u2' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'm32_u2' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._m32_u2 = value

    @builtins.property
    def m33_u3(self):
        """Message field 'm33_u3'."""
        return self._m33_u3

    @m33_u3.setter
    def m33_u3(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'm33_u3' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'm33_u3' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._m33_u3 = value

    @builtins.property
    def coriolis(self):
        """Message field 'coriolis'."""
        return self._coriolis

    @coriolis.setter
    def coriolis(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'coriolis' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'coriolis' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._coriolis = value

    @builtins.property
    def gravity(self):
        """Message field 'gravity'."""
        return self._gravity

    @gravity.setter
    def gravity(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'gravity' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'gravity' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._gravity = value

    @builtins.property
    def other_compensation(self):
        """Message field 'other_compensation'."""
        return self._other_compensation

    @other_compensation.setter
    def other_compensation(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'other_compensation' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'other_compensation' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._other_compensation = value

    @builtins.property
    def before_controller_limit(self):
        """Message field 'before_controller_limit'."""
        return self._before_controller_limit

    @before_controller_limit.setter
    def before_controller_limit(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'before_controller_limit' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'before_controller_limit' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._before_controller_limit = value

    @builtins.property
    def after_controller_limit(self):
        """Message field 'after_controller_limit'."""
        return self._after_controller_limit

    @after_controller_limit.setter
    def after_controller_limit(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'after_controller_limit' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'after_controller_limit' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._after_controller_limit = value

    @builtins.property
    def fsm_compensation(self):
        """Message field 'fsm_compensation'."""
        return self._fsm_compensation

    @fsm_compensation.setter
    def fsm_compensation(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'fsm_compensation' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'fsm_compensation' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._fsm_compensation = value

    @builtins.property
    def controller_command(self):
        """Message field 'controller_command'."""
        return self._controller_command

    @controller_command.setter
    def controller_command(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'controller_command' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'controller_command' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._controller_command = value
