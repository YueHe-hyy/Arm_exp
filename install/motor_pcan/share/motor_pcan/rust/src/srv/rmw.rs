#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__srv__Dm4310Move_Request() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__srv__Dm4310Move_Request__init(msg: *mut Dm4310Move_Request) -> bool;
    fn motor_pcan__srv__Dm4310Move_Request__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Dm4310Move_Request>, size: usize) -> bool;
    fn motor_pcan__srv__Dm4310Move_Request__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Dm4310Move_Request>);
    fn motor_pcan__srv__Dm4310Move_Request__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Dm4310Move_Request>, out_seq: *mut rosidl_runtime_rs::Sequence<Dm4310Move_Request>) -> bool;
}

// Corresponds to motor_pcan__srv__Dm4310Move_Request
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Dm4310Move_Request {

    // This member is not documented.
    #[allow(missing_docs)]
    pub target_deg: f32,

    /// 为 true 时使用请求中的增益，否则使用 motor.yaml 中的默认增益。
    pub override_gains: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub kp: f32,


    // This member is not documented.
    #[allow(missing_docs)]
    pub kd: f32,

}



impl Default for Dm4310Move_Request {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__srv__Dm4310Move_Request__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__srv__Dm4310Move_Request__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Dm4310Move_Request {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__srv__Dm4310Move_Request__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__srv__Dm4310Move_Request__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__srv__Dm4310Move_Request__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Dm4310Move_Request {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Dm4310Move_Request where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/srv/Dm4310Move_Request";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__srv__Dm4310Move_Request() }
  }
}


#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__srv__Dm4310Move_Response() -> *const std::ffi::c_void;
}

#[link(name = "motor_pcan__rosidl_generator_c")]
extern "C" {
    fn motor_pcan__srv__Dm4310Move_Response__init(msg: *mut Dm4310Move_Response) -> bool;
    fn motor_pcan__srv__Dm4310Move_Response__Sequence__init(seq: *mut rosidl_runtime_rs::Sequence<Dm4310Move_Response>, size: usize) -> bool;
    fn motor_pcan__srv__Dm4310Move_Response__Sequence__fini(seq: *mut rosidl_runtime_rs::Sequence<Dm4310Move_Response>);
    fn motor_pcan__srv__Dm4310Move_Response__Sequence__copy(in_seq: &rosidl_runtime_rs::Sequence<Dm4310Move_Response>, out_seq: *mut rosidl_runtime_rs::Sequence<Dm4310Move_Response>) -> bool;
}

// Corresponds to motor_pcan__srv__Dm4310Move_Response
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]


// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Dm4310Move_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub success: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub message: rosidl_runtime_rs::String,

}



impl Default for Dm4310Move_Response {
  fn default() -> Self {
    unsafe {
      let mut msg = std::mem::zeroed();
      if !motor_pcan__srv__Dm4310Move_Response__init(&mut msg as *mut _) {
        panic!("Call to motor_pcan__srv__Dm4310Move_Response__init() failed");
      }
      msg
    }
  }
}

impl rosidl_runtime_rs::SequenceAlloc for Dm4310Move_Response {
  fn sequence_init(seq: &mut rosidl_runtime_rs::Sequence<Self>, size: usize) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__srv__Dm4310Move_Response__Sequence__init(seq as *mut _, size) }
  }
  fn sequence_fini(seq: &mut rosidl_runtime_rs::Sequence<Self>) {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__srv__Dm4310Move_Response__Sequence__fini(seq as *mut _) }
  }
  fn sequence_copy(in_seq: &rosidl_runtime_rs::Sequence<Self>, out_seq: &mut rosidl_runtime_rs::Sequence<Self>) -> bool {
    // SAFETY: This is safe since the pointer is guaranteed to be valid/initialized.
    unsafe { motor_pcan__srv__Dm4310Move_Response__Sequence__copy(in_seq, out_seq as *mut _) }
  }
}

impl rosidl_runtime_rs::Message for Dm4310Move_Response {
  type RmwMsg = Self;
  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> { msg_cow }
  fn from_rmw_message(msg: Self::RmwMsg) -> Self { msg }
}

impl rosidl_runtime_rs::RmwMessage for Dm4310Move_Response where Self: Sized {
  const TYPE_NAME: &'static str = "motor_pcan/srv/Dm4310Move_Response";
  fn get_type_support() -> *const std::ffi::c_void {
    // SAFETY: No preconditions for this function.
    unsafe { rosidl_typesupport_c__get_message_type_support_handle__motor_pcan__srv__Dm4310Move_Response() }
  }
}






#[link(name = "motor_pcan__rosidl_typesupport_c")]
extern "C" {
    fn rosidl_typesupport_c__get_service_type_support_handle__motor_pcan__srv__Dm4310Move() -> *const std::ffi::c_void;
}

// Corresponds to motor_pcan__srv__Dm4310Move
#[allow(missing_docs, non_camel_case_types)]
pub struct Dm4310Move;

impl rosidl_runtime_rs::Service for Dm4310Move {
    type Request = Dm4310Move_Request;
    type Response = Dm4310Move_Response;

    fn get_type_support() -> *const std::ffi::c_void {
        // SAFETY: No preconditions for this function.
        unsafe { rosidl_typesupport_c__get_service_type_support_handle__motor_pcan__srv__Dm4310Move() }
    }
}


