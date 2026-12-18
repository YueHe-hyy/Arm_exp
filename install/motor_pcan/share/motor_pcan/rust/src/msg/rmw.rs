#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__MotorControlState() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__msg__MotorControlState__init(msg: *mut MotorControlState) -> bool;
    fn motor_pcan__msg__MotorControlState__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MotorControlState>, size: usize) -> bool;
    fn motor_pcan__msg__MotorControlState__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MotorControlState>);
    fn motor_pcan__msg__MotorControlState__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MotorControlState>, out_seq: *mut rosidl_runtime_rs::Sequence<MotorControlState>) -> bool;
}

// Corresponds to motor_pcan__msg__MotorControlState
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorControlState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enable_sequence: u64,

    /// Axis order: big rad/s, small turn/s, wrist rad/s.
    pub velocity_command_native: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub velocity_feedback_native: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_kd: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub gravity_feedforward_nm: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub modeled_total_torque_nm: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub feedback_torque_nm: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub feedback_age_sec: [f64; 3],

}



impl Default for MotorControlState {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__msg__MotorControlState__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__msg__MotorControlState__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MotorControlState {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MotorControlState__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MotorControlState__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MotorControlState__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MotorControlState {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MotorControlState where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/msg/MotorControlState";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__MotorControlState() }
  }
}


#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__MitCommand() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__msg__MitCommand__init(msg: *mut MitCommand) -> bool;
    fn motor_pcan__msg__MitCommand__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MitCommand>, size: usize) -> bool;
    fn motor_pcan__msg__MitCommand__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MitCommand>);
    fn motor_pcan__msg__MitCommand__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MitCommand>, out_seq: *mut rosidl_runtime_rs::Sequence<MitCommand>) -> bool;
}

// Corresponds to motor_pcan__msg__MitCommand
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MitCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub position: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub velocity: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub torque: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub kp: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub kd: f32,

}

impl MitCommand {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const MIT: u8 = 1;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const MIT_POS: u8 = 2;


    // This constant is not documented.
    #[allow(missing_docs)]
    pub const MIT_POS_SPD: u8 = 3;

}


impl Default for MitCommand {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__msg__MitCommand__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__msg__MitCommand__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MitCommand {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MitCommand__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MitCommand__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MitCommand__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MitCommand {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MitCommand where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/msg/MitCommand";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__MitCommand() }
  }
}


#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__MotorState() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__msg__MotorState__init(msg: *mut MotorState) -> bool;
    fn motor_pcan__msg__MotorState__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MotorState>, size: usize) -> bool;
    fn motor_pcan__msg__MotorState__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MotorState>);
    fn motor_pcan__msg__MotorState__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MotorState>, out_seq: *mut rosidl_runtime_rs::Sequence<MotorState>) -> bool;
}

// Corresponds to motor_pcan__msg__MotorState
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub online: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub enabled: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub drive_state: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub position: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub velocity: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub torque: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mos_temperature: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub coil_temperature: f32,

}



impl Default for MotorState {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__msg__MotorState__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__msg__MotorState__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MotorState {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MotorState__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MotorState__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__MotorState__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MotorState {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MotorState where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/msg/MotorState";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__MotorState() }
  }
}


#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__ArmCommand() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__msg__ArmCommand__init(msg: *mut ArmCommand) -> bool;
    fn motor_pcan__msg__ArmCommand__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ArmCommand>, size: usize) -> bool;
    fn motor_pcan__msg__ArmCommand__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ArmCommand>);
    fn motor_pcan__msg__ArmCommand__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ArmCommand>, out_seq: *mut rosidl_runtime_rs::Sequence<ArmCommand>) -> bool;
}

// Corresponds to motor_pcan__msg__ArmCommand
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// ABI changed: rebuild motor_pcan, arm_controller and arm_telemetry together.

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ArmCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub enable_sequence: u64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub control_mode: u8,


    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_name: [rosidl_runtime_rs::String; 3],

    /// reference position, deg (telemetry; motor Kp is zero)
    pub joint_angle: [f32; 3],

    /// corrected joint velocity command, deg/s
    pub joint_velocity: [f32; 3],

    /// joint-side gravity feedforward only, N*m
    pub joint_torque: [f32; 3],

    /// native motor MIT damping units
    pub motor_kd: [f32; 3],

}

impl ArmCommand {

    // This constant is not documented.
    #[allow(missing_docs)]
    pub const VELOCITY_GRAVITY: u8 = 1;

}


impl Default for ArmCommand {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__msg__ArmCommand__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__msg__ArmCommand__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ArmCommand {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__ArmCommand__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__ArmCommand__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__ArmCommand__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ArmCommand {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ArmCommand where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/msg/ArmCommand";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__ArmCommand() }
  }
}


#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__ArmState() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__msg__ArmState__init(msg: *mut ArmState) -> bool;
    fn motor_pcan__msg__ArmState__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<ArmState>, size: usize) -> bool;
    fn motor_pcan__msg__ArmState__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<ArmState>);
    fn motor_pcan__msg__ArmState__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<ArmState>, out_seq: *mut rosidl_runtime_rs::Sequence<ArmState>) -> bool;
}

// Corresponds to motor_pcan__msg__ArmState
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 关节顺序：达妙大臂、高擎小臂、AK40-10 腕部。位置为度，速度为度/秒。

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ArmState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_angle: [f32; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_velocity: [f32; 3],

    /// Increments on every explicit enable; controller must recapture HOLD.
    pub enable_sequence: u64,

}



impl Default for ArmState {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__msg__ArmState__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__msg__ArmState__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for ArmState {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__ArmState__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__ArmState__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__msg__ArmState__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for ArmState {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for ArmState where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/msg/ArmState";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__msg__ArmState() }
  }
}


