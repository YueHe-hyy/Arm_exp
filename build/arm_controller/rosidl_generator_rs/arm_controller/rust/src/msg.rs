#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to arm_controller__msg__JointReference
/// 原始关节反馈的发布时间，用于与 ArmState 配对。

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct JointReference {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::JointReference::default())
  }
}

impl rosidl_runtime_rs::Message for JointReference {
  type RmwMsg = super::msg::rmw::JointReference;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        joint_acceleration: msg.joint_acceleration,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        joint_acceleration: msg.joint_acceleration,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      joint_angle: msg.joint_angle,
      joint_velocity: msg.joint_velocity,
      joint_acceleration: msg.joint_acceleration,
    }
  }
}


// Corresponds to arm_controller__msg__WristTorqueBreakdown
/// 与同一控制拍的 JointReference 使用相同的反馈时间戳。

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct WristTorqueBreakdown {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::WristTorqueBreakdown::default())
  }
}

impl rosidl_runtime_rs::Message for WristTorqueBreakdown {
  type RmwMsg = super::msg::rmw::WristTorqueBreakdown;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        m31_u1: msg.m31_u1,
        m32_u2: msg.m32_u2,
        m33_u3: msg.m33_u3,
        coriolis: msg.coriolis,
        gravity: msg.gravity,
        other_compensation: msg.other_compensation,
        before_controller_limit: msg.before_controller_limit,
        after_controller_limit: msg.after_controller_limit,
        fsm_compensation: msg.fsm_compensation,
        controller_command: msg.controller_command,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
      m31_u1: msg.m31_u1,
      m32_u2: msg.m32_u2,
      m33_u3: msg.m33_u3,
      coriolis: msg.coriolis,
      gravity: msg.gravity,
      other_compensation: msg.other_compensation,
      before_controller_limit: msg.before_controller_limit,
      after_controller_limit: msg.after_controller_limit,
      fsm_compensation: msg.fsm_compensation,
      controller_command: msg.controller_command,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      m31_u1: msg.m31_u1,
      m32_u2: msg.m32_u2,
      m33_u3: msg.m33_u3,
      coriolis: msg.coriolis,
      gravity: msg.gravity,
      other_compensation: msg.other_compensation,
      before_controller_limit: msg.before_controller_limit,
      after_controller_limit: msg.after_controller_limit,
      fsm_compensation: msg.fsm_compensation,
      controller_command: msg.controller_command,
    }
  }
}


// Corresponds to arm_controller__msg__MotionEvent
/// 控制器发布运动事件时的系统时间。

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotionEvent {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub mode: std::string::String,


    // This member is not documented.
    #[allow(missing_docs)]
    pub event: std::string::String,

    /// 事件发布时的关节侧 PD 增益，顺序为大臂、小臂、腕部。
    pub kp: [f64; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub kd: [f64; 3],

}



impl Default for MotionEvent {
  fn default() -> Self {
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MotionEvent::default())
  }
}

impl rosidl_runtime_rs::Message for MotionEvent {
  type RmwMsg = super::msg::rmw::MotionEvent;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        mode: msg.mode.as_str().into(),
        event: msg.event.as_str().into(),
        kp: msg.kp,
        kd: msg.kd,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
        mode: msg.mode.as_str().into(),
        event: msg.event.as_str().into(),
        kp: msg.kp,
        kd: msg.kd,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      mode: msg.mode.to_string(),
      event: msg.event.to_string(),
      kp: msg.kp,
      kd: msg.kd,
    }
  }
}


