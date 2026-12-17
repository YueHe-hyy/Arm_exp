#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};




// Corresponds to motor_pcan__srv__Dm4310Move_Request

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::Dm4310Move_Request::default())
  }
}

impl rosidl_runtime_rs::Message for Dm4310Move_Request {
  type RmwMsg = super::srv::rmw::Dm4310Move_Request;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        target_deg: msg.target_deg,
        override_gains: msg.override_gains,
        kp: msg.kp,
        kd: msg.kd,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      target_deg: msg.target_deg,
      override_gains: msg.override_gains,
      kp: msg.kp,
      kd: msg.kd,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      target_deg: msg.target_deg,
      override_gains: msg.override_gains,
      kp: msg.kp,
      kd: msg.kd,
    }
  }
}


// Corresponds to motor_pcan__srv__Dm4310Move_Response

// This struct is not documented.
#[allow(missing_docs)]

#[allow(non_camel_case_types)]
#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct Dm4310Move_Response {

    // This member is not documented.
    #[allow(missing_docs)]
    pub success: bool,


    // This member is not documented.
    #[allow(missing_docs)]
    pub message: std::string::String,

}



impl Default for Dm4310Move_Response {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::srv::rmw::Dm4310Move_Response::default())
  }
}

impl rosidl_runtime_rs::Message for Dm4310Move_Response {
  type RmwMsg = super::srv::rmw::Dm4310Move_Response;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        success: msg.success,
        message: msg.message.as_str().into(),
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      success: msg.success,
        message: msg.message.as_str().into(),
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      success: msg.success,
      message: msg.message.to_string(),
    }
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


