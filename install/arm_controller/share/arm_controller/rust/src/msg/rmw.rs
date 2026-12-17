#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};


#[link(name = "arm_controller__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__arm_controller__msg__JointReference() -> *const std::ffi::c_void;
}

#[link(name = "arm_controller__rosidl_generator_c")]
extern "C" {
    fn arm_controller__msg__JointReference__init(msg: *mut JointReference) -> bool;
    fn arm_controller__msg__JointReference__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<JointReference>, size: usize) -> bool;
    fn arm_controller__msg__JointReference__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<JointReference>);
    fn arm_controller__msg__JointReference__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<JointReference>, out_seq: *mut rosidl_runtime_rs::Sequence<JointReference>) -> bool;
}

// Corresponds to arm_controller__msg__JointReference
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 原始关节反馈的发布时间，用于与 ArmState 配对。

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JointReference {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,

    /// 关节顺序为大臂、小臂、腕部。单位分别为度、度/秒、度/秒²。
    pub joint_angle: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_velocity: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_acceleration: [f64; 3],

}



impl Default for JointReference {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !arm_controller__msg__JointReference__init(&mut msg as *mut _) {
        panic!("Call to arm_controller__msg__JointReference__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for JointReference {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__JointReference__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__JointReference__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__JointReference__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for JointReference {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for JointReference where Self: Sized {
  const TYPE_NAME: &'static str = "arm_controller/msg/JointReference";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__arm_controller__msg__JointReference() }
  }
}


#[link(name = "arm_controller__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__arm_controller__msg__WristTorqueBreakdown() -> *const std::ffi::c_void;
}

#[link(name = "arm_controller__rosidl_generator_c")]
extern "C" {
    fn arm_controller__msg__WristTorqueBreakdown__init(msg: *mut WristTorqueBreakdown) -> bool;
    fn arm_controller__msg__WristTorqueBreakdown__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<WristTorqueBreakdown>, size: usize) -> bool;
    fn arm_controller__msg__WristTorqueBreakdown__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<WristTorqueBreakdown>);
    fn arm_controller__msg__WristTorqueBreakdown__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<WristTorqueBreakdown>, out_seq: *mut rosidl_runtime_rs::Sequence<WristTorqueBreakdown>) -> bool;
}

// Corresponds to arm_controller__msg__WristTorqueBreakdown
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 与同一控制拍的 JointReference 使用相同的反馈时间戳。

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct WristTorqueBreakdown {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,

    /// 单位均为关节侧 N·m；u = 规划加速度 + 三轴 PD 纠偏加速度。
    pub m31_u1: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub m32_u2: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub m33_u3: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub coriolis: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub gravity: f64,

    /// 控制器内部其他项：阻尼、运动前馈、摩擦补偿。
    pub other_compensation: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub before_controller_limit: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub after_controller_limit: f64,

    /// 状态机附加补偿（含腕部积分）；最终控制器命令，驱动层可能再次限幅。
    pub fsm_compensation: f64,


    // This member is not documented.
    #[allow(missing_docs)]
    pub controller_command: f64,

}



impl Default for WristTorqueBreakdown {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !arm_controller__msg__WristTorqueBreakdown__init(&mut msg as *mut _) {
        panic!("Call to arm_controller__msg__WristTorqueBreakdown__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for WristTorqueBreakdown {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__WristTorqueBreakdown__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__WristTorqueBreakdown__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__WristTorqueBreakdown__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for WristTorqueBreakdown {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for WristTorqueBreakdown where Self: Sized {
  const TYPE_NAME: &'static str = "arm_controller/msg/WristTorqueBreakdown";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__arm_controller__msg__WristTorqueBreakdown() }
  }
}


#[link(name = "arm_controller__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__arm_controller__msg__MotionEvent() -> *const std::ffi::c_void;
}

#[link(name = "arm_controller__rosidl_generator_c")]
extern "C" {
    fn arm_controller__msg__MotionEvent__init(msg: *mut MotionEvent) -> bool;
    fn arm_controller__msg__MotionEvent__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<MotionEvent>, size: usize) -> bool;
    fn arm_controller__msg__MotionEvent__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<MotionEvent>);
    fn arm_controller__msg__MotionEvent__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<MotionEvent>, out_seq: *mut rosidl_runtime_rs::Sequence<MotionEvent>) -> bool;
}

// Corresponds to arm_controller__msg__MotionEvent
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]

/// 控制器发布运动事件时的系统时间。

#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotionEvent {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::rmw::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: rosidl_runtime_rs::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub event: rosidl_runtime_rs::String,

    /// 事件发布时的关节侧 PD 增益，顺序为大臂、小臂、腕部。
    pub kp: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub kd: [f64; 3],

}



impl Default for MotionEvent {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !arm_controller__msg__MotionEvent__init(&mut msg as *mut _) {
        panic!("Call to arm_controller__msg__MotionEvent__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for MotionEvent {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__MotionEvent__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__MotionEvent__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { arm_controller__msg__MotionEvent__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for MotionEvent {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for MotionEvent where Self: Sized {
  const TYPE_NAME: &'static str = "arm_controller/msg/MotionEvent";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__arm_controller__msg__MotionEvent() }
  }
}


