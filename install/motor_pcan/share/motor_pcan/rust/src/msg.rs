#[cfg(feature = "serde")]
use serde::{Deserialize, Serialize};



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
/// 三自由度顺序与各控制数组下标一致。

#[cfg_attr(feature = "serde", derive(Deserialize, Serialize))]
#[derive(Clone, Debug, PartialEq, PartialOrd)]
pub struct ArmCommand {

    // This member is not documented.
    #[allow(missing_docs)]
    pub motor_name: [std::string::String; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_angle: [f32; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_velocity: [f32; 3],


    // This member is not documented.
    #[allow(missing_docs)]
    pub joint_torque: [f32; 3],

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
        motor_name: msg.motor_name
          .map(|elem| elem.as_str().into()),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        joint_torque: msg.joint_torque,
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        motor_name: msg.motor_name
          .iter()
          .map(|elem| elem.as_str().into())
          .collect::<Vec<_>>()
          .try_into()
          .unwrap(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
        joint_torque: msg.joint_torque,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      motor_name: msg.motor_name
        .map(|elem| elem.to_string()),
      joint_angle: msg.joint_angle,
      joint_velocity: msg.joint_velocity,
      joint_torque: msg.joint_torque,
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
      }),
      std::borrow::Cow::Borrowed(msg) => std::borrow::Cow::Owned(Self::RmwMsg {
        stamp: builtin_interfaces::msg::Time::into_rmw_message(std::borrow::Cow::Borrowed(&msg.stamp)).into_owned(),
        joint_angle: msg.joint_angle,
        joint_velocity: msg.joint_velocity,
      })
    }
  }

  fn from_rmw_message(msg: Self::RmwMsg) -> Self {
    Self {
      stamp: builtin_interfaces::msg::Time::from_rmw_message(msg.stamp),
      joint_angle: msg.joint_angle,
      joint_velocity: msg.joint_velocity,
    }
  }
}


