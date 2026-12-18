#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



// Corresponds to motor_pcan__msg__MotorControlState

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorControlState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MotorControlState::default())
  }
}

impl rosidl_runtime_rs::Message for MotorControlState {
  type RmwMsg = super::msg::rmw::MotorControlState;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        enable_sequence: msg.enable_sequence,
        velocity_command_native: msg.velocity_command_native,
        velocity_feedback_native: msg.velocity_feedback_native,
        motor_kd: msg.motor_kd,
        gravity_feedforward_nm: msg.gravity_feedforward_nm,
        modeled_total_torque_nm: msg.modeled_total_torque_nm,
        feedback_torque_nm: msg.feedback_torque_nm,
        feedback_age_sec: msg.feedback_age_sec,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
      enable_sequence: msg.enable_sequence,
        velocity_command_native: msg.velocity_command_native,
        velocity_feedback_native: msg.velocity_feedback_native,
        motor_kd: msg.motor_kd,
        gravity_feedforward_nm: msg.gravity_feedforward_nm,
        modeled_total_torque_nm: msg.modeled_total_torque_nm,
        feedback_torque_nm: msg.feedback_torque_nm,
        feedback_age_sec: msg.feedback_age_sec,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      enable_sequence: msg.enable_sequence,
      velocity_command_native: msg.velocity_command_native,
      velocity_feedback_native: msg.velocity_feedback_native,
      motor_kd: msg.motor_kd,
      gravity_feedforward_nm: msg.gravity_feedforward_nm,
      modeled_total_torque_nm: msg.modeled_total_torque_nm,
      feedback_torque_nm: msg.feedback_torque_nm,
      feedback_age_sec: msg.feedback_age_sec,
    }
  }
}


// Corresponds to motor_pcan__msg__MitCommand

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MitCommand::default())
  }
}

impl rosidl_runtime_rs::Message for MitCommand {
  type RmwMsg = super::msg::rmw::MitCommand;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        mode: msg.mode,
        position: msg.position,
        velocity: msg.velocity,
        torque: msg.torque,
        kp: msg.kp,
        kd: msg.kd,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      mode: msg.mode,
      position: msg.position,
      velocity: msg.velocity,
      torque: msg.torque,
      kp: msg.kp,
      kd: msg.kd,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      mode: msg.mode,
      position: msg.position,
      velocity: msg.velocity,
      torque: msg.torque,
      kp: msg.kp,
      kd: msg.kd,
    }
  }
}


// Corresponds to motor_pcan__msg__MotorState

// This struct is not documented.
#[allow(missing_docs)]

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct MotorState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::MotorState::default())
  }
}

impl rosidl_runtime_rs::Message for MotorState {
  type RmwMsg = super::msg::rmw::MotorState;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        online: msg.online,
        enabled: msg.enabled,
        drive_state: msg.drive_state,
        position: msg.position,
        velocity: msg.velocity,
        torque: msg.torque,
        mos_temperature: msg.mos_temperature,
        coil_temperature: msg.coil_temperature,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
      online: msg.online,
      enabled: msg.enabled,
      drive_state: msg.drive_state,
      position: msg.position,
      velocity: msg.velocity,
      torque: msg.torque,
      mos_temperature: msg.mos_temperature,
      coil_temperature: msg.coil_temperature,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      online: msg.online,
      enabled: msg.enabled,
      drive_state: msg.drive_state,
      position: msg.position,
      velocity: msg.velocity,
      torque: msg.torque,
      mos_temperature: msg.mos_temperature,
      coil_temperature: msg.coil_temperature,
    }
  }
}


// Corresponds to motor_pcan__msg__ArmCommand
/// ABI changed: rebuild motor_pcan, arm_controller and arm_telemetry together.

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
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
    pub stamp: builtin_interfaces::msg::Time,


    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_name: [std::string::String; 3],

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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ArmCommand::default())
  }
}

impl rosidl_runtime_rs::Message for ArmCommand {
  type RmwMsg = super::msg::rmw::ArmCommand;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        enable_sequence: msg.enable_sequence,
        control_mode: msg.control_mode,
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        motor_name: msg.motor_name
          .map(|elem| elem.as_str().into()),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        joint_torque: msg.joint_torque,
        motor_kd: msg.motor_kd,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
      enable_sequence: msg.enable_sequence,
      control_mode: msg.control_mode,
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
        motor_name: msg.motor_name
          .iter()
          .map(|elem| elem.as_str().into())
          .collect::<Vec<_>>()
          .try_into()
          .unwrap(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        joint_torque: msg.joint_torque,
        motor_kd: msg.motor_kd,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      enable_sequence: msg.enable_sequence,
      control_mode: msg.control_mode,
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      motor_name: msg.motor_name
        .map(|elem| elem.to_string()),
      joint_angle: msg.joint_angle,
      joint_velocity: msg.joint_velocity,
      joint_torque: msg.joint_torque,
      motor_kd: msg.motor_kd,
    }
  }
}


// Corresponds to motor_pcan__msg__ArmState
/// 关节顺序：达妙大臂、高擎小臂、AK40-10 腕部。位置为度，速度为度/秒。

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ArmState {

    // This member is not documented.
    #[allow(missing_docs)]
    pub stamp: builtin_interfaces::msg::Time,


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
    <Self as rosidl_runtime_rs::Message>::from_rmw_message(super::msg::rmw::ArmState::default())
  }
}

impl rosidl_runtime_rs::Message for ArmState {
  type RmwMsg = super::msg::rmw::ArmState;

  fn into_rmw_message(msg_cow: std::borrow::Cow<'_, Self>) -> std::borrow::Cow<'_, Self::RmwMsg> {
    match msg_cow {
      std::borrow::Cow::Owned(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Owned(msg.stamp)).into_owned(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        enable_sequence: msg.enable_sequence,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
      enable_sequence: msg.enable_sequence,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      joint_angle: msg.joint_angle,
      joint_velocity: msg.joint_velocity,
      enable_sequence: msg.enable_sequence,
    }
  }
}


