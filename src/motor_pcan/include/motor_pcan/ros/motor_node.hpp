#pragma once

#include "motor_pcan/can/pcan_transport.h"
#include "motor_pcan/msg/arm_command.hpp"
#include "motor_pcan/msg/arm_state.hpp"
#include "motor_pcan/msg/motor_control_state.hpp"
#include "motor_pcan/motor/velocity_gravity.hpp"
#include "motor_pcan/motor/enable_origin.hpp"
#include "motor_pcan/srv/dm4310_move.hpp"
#include "motor_pcan/srv/dji_move.hpp"
#include "motor_pcan/motor/dji_position.hpp"
#include <rclcpp/rclcpp.hpp>
#include <std_srvs/srv/set_bool.hpp>
#include <std_srvs/srv/trigger.hpp>

extern "C" {
#include "motor_pcan/motor/AK_Motor.h"
#include "motor_pcan/motor/DM_Motor.h"
#include "motor_pcan/motor/HTDW_Motor.h"
}

#include <chrono>
#include <cmath>
#include <stdexcept>
#include <atomic>
#include <array>
#include <cstdint>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
#include <optional>

class MotorNode : public rclcpp::Node {
public:
  MotorNode();
  ~MotorNode() override;

private:
  using ArmCommand = motor_pcan::msg::ArmCommand;
  using ArmState = motor_pcan::msg::ArmState;

  bool write_frame(uint32_t id, const uint8_t *data, uint8_t len);
  bool enable_motors();
  // Caller holds all three motor mutexes.
  std::array<uint32_t, 3> feedback_counts() const;
  bool startup_feedback_ready() const;
  void capture_enable_origin(std::size_t axis,double raw,double received_at);
  bool feedback_fresh() const; // caller holds all three axis mutexes
  void control_watchdog();
  bool disable_motors();
  void command_callback(const ArmCommand &command);
  void receive_frames();
  void publish_arm_state();
  void check_can_status();
  void dm4310_transmit();
  void dji_transmit();
  bool dji_stop_locked(); // caller holds dji_mutex_
  void dji_move(const motor_pcan::srv::DjiMove::Request& request,
                motor_pcan::srv::DjiMove::Response& response);
  void set_calibration_mode(bool enabled, std_srvs::srv::SetBool::Response &response);
  void damiao_big_transmit();
  void htdw_small_transmit();
  void cubemars_transmit();
  void dm4310_move(const motor_pcan::srv::Dm4310Move::Request& request,
                   motor_pcan::srv::Dm4310Move::Response& response);
  void log_raw_feedback();

  std::unique_ptr<PcanTransport> transport_{};
  DamiaoMotor damiao_big_joint{};
  float damiao_big_joint_torque_limit_{};
  HTDWMotor htdw_small_joint{};
  float htdw_small_joint_torque_limit_{};
  uint16_t htdw_feedback_period_ms_{};
  AKMotor cubemars_wrist_joint{};
  float cubemars_wrist_joint_torque_limit_{};
  DamiaoMotor dm4310_joint{};
  float dm4310_kp_{};
  float dm4310_kd_{};
  float dm4310_zero_offset_rad_{};
  std::mutex damiao_mutex_{};
  std::mutex htdw_mutex_{};
  std::mutex cubemars_mutex_{};
  std::mutex dm4310_mutex_{};
  std::mutex dji_mutex_{};
  // Intentionally never constructed at startup (M2006, ID5). No automatic enable/home.
  std::unique_ptr<motor_control::DjiPositionAxis> dji_axis_{};
  bool dji_sending_=false;
  std::optional<std::chrono::steady_clock::time_point> dji_last_tick_;
  rclcpp::Service<motor_pcan::srv::DjiMove>::SharedPtr dji_move_service_{};
  rclcpp::TimerBase::SharedPtr dji_timer_{};
  std::atomic_bool receiving_{true};
  std::thread receive_thread_{};
  rclcpp::Publisher<ArmState>::SharedPtr arm_state_publisher_{};
  rclcpp::Publisher<motor_pcan::msg::MotorControlState>::SharedPtr motor_control_publisher_{};
  rclcpp::Subscription<ArmCommand>::SharedPtr arm_command_subscription_{};
  rclcpp::TimerBase::SharedPtr state_publish_timer_{};
  rclcpp::TimerBase::SharedPtr can_check_timer_{};
  rclcpp::CallbackGroup::SharedPtr callback_group_{};
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr enable_service_{};
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr disable_service_{};
  rclcpp::Service<motor_pcan::srv::Dm4310Move>::SharedPtr dm4310_move_service_{};
  rclcpp::Service<std_srvs::srv::SetBool>::SharedPtr calibration_mode_service_{};
  rclcpp::TimerBase::SharedPtr dm4310_transmit_timer_{};
  rclcpp::TimerBase::SharedPtr damiao_big_transmit_timer_{};
  rclcpp::TimerBase::SharedPtr htdw_small_transmit_timer_{};
  rclcpp::TimerBase::SharedPtr cubemars_transmit_timer_{};
  rclcpp::TimerBase::SharedPtr raw_feedback_timer_{};
  using SteadyClock = std::chrono::steady_clock;
  std::array<SteadyClock::time_point,3> last_feedback_{};
  std::optional<SteadyClock::time_point> last_command_;
  std::optional<SteadyClock::time_point> enabled_at_;
  std::atomic_bool tx_failed_{false};
  bool stop_retry_pending_{false};
  SteadyClock::time_point next_stop_retry_{};
  uint64_t enable_sequence_{0};
  rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr parameter_guard_{};
  double feedback_timeout_sec_{0.1};
  double command_timeout_sec_{0.1};
  rclcpp::TimerBase::SharedPtr control_watchdog_timer_{};
  bool calibration_mode_{false};
  bool startup_frames_sent_{false};
  std::array<motor_control::FrictionSettings,3> friction_settings_{};
  std::array<motor_control::FrictionFeedforward,3> friction_{};
  std::array<uint32_t, 3> feedback_before_enable_{};
  motor_control::EnableOrigin enable_origin_;
  bool damiao_was_connected_{false};
  bool htdw_was_connected_{false};
  bool cubemars_was_connected_{false};
  bool dm4310_was_connected_{false};
};

inline MotorNode::MotorNode() : Node("motor_node") {
  declare_parameter<std::vector<double>>("joint_mapping.big.motor_endpoints_rad", {2.417, 0.02});
  declare_parameter<std::vector<double>>("joint_mapping.big.joint_endpoints_deg", {135.0, 0.0});
  declare_parameter<std::vector<double>>("joint_mapping.small.motor_endpoints_turn", {0.04, -0.471});
  declare_parameter<std::vector<double>>("joint_mapping.small.joint_endpoints_deg", {-145.0, 0.0});
  declare_parameter<double>("joint_mapping.small.big_to_small_compensation_ratio", 0.7948);
  declare_parameter<std::vector<double>>("joint_mapping.wrist.motor_endpoints_rad", {0.035, 2.324});
  declare_parameter<std::vector<double>>("joint_mapping.wrist.joint_endpoints_deg", {125.0, 0.0});

  DamiaoMotor_Init(
      &damiao_big_joint,
      DAMIAO_MOTOR_TYPE_DM_J4340_2EC,
      0,
      static_cast<uint16_t>(declare_parameter<int>("damiao_big_joint.motor_id", 1)));
  damiao_big_joint.mst_id = static_cast<uint16_t>(
      declare_parameter<int>("damiao_big_joint.feedback_id", 0x11));
  damiao_big_joint_torque_limit_ = static_cast<float>(
      declare_parameter<double>("damiao_big_joint.torque_limit", 1.0));
  damiao_big_joint.send_context = this;
  damiao_big_joint.send = [](void *context, uint16_t can_id, const uint8_t *data, uint8_t len) {
    return static_cast<MotorNode *>(context)->write_frame(can_id, data, len);
  };
  HTDWMotor_Init(
      &htdw_small_joint,
      static_cast<uint8_t>(declare_parameter<int>("htdw_small_joint.motor_id", 4)),
      HTDW_MOTOR_M4530_02);
  htdw_small_joint_torque_limit_ = static_cast<float>(
      declare_parameter<double>("htdw_small_joint.torque_limit", 0.60));
  htdw_small_joint.send_context = this;
  htdw_small_joint.send = [](void *context, uint32_t can_id, const uint8_t *data, uint8_t len) {
    return static_cast<MotorNode *>(context)->write_frame(can_id, data, len);
  };
  AKMotor_Init(
      &cubemars_wrist_joint,
      static_cast<uint8_t>(declare_parameter<int>("cubemars_wrist_joint.motor_id", 3)));
  cubemars_wrist_joint_torque_limit_ = static_cast<float>(
      declare_parameter<double>("cubemars_wrist_joint.torque_limit", 0.25));
  cubemars_wrist_joint.send_context = this;
  cubemars_wrist_joint.send = [](void *context, uint32_t can_id,
                                 const uint8_t *data, uint8_t len) {
    return static_cast<MotorNode *>(context)->write_frame(can_id, data, len);
  };
  DamiaoMotor_Init(
      &dm4310_joint,
      DAMIAO_MOTOR_TYPE_DM4310,
      0,
      static_cast<uint16_t>(declare_parameter<int>("dm4310_joint.motor_id", 2)));
  dm4310_joint.send_context = this;
  dm4310_joint.send = [](void *context, uint16_t can_id, const uint8_t *data, uint8_t len) {
    return static_cast<MotorNode *>(context)->write_frame(can_id, data, len);
  };
  dm4310_kp_ = static_cast<float>(declare_parameter<double>("dm4310_joint.kp", 40.0));
  dm4310_kd_ = static_cast<float>(declare_parameter<double>("dm4310_joint.kd", 4.0));
  dm4310_zero_offset_rad_ =
      static_cast<float>(declare_parameter<double>("dm4310_joint.zero_offset_rad", -1.765));
  transport_ = std::make_unique<PcanTransport>(
      declare_parameter<std::string>("can_interface", "can0"));
  htdw_feedback_period_ms_ = static_cast<uint16_t>(
      declare_parameter<int>("htdw_small_joint.feedback_period_ms", 10));
  callback_group_ = create_callback_group(rclcpp::CallbackGroupType::Reentrant);
  motor_control_publisher_=create_publisher<motor_pcan::msg::MotorControlState>("~/arm/motor_control",rclcpp::SensorDataQoS());
  arm_state_publisher_ = create_publisher<ArmState>("~/arm/state", rclcpp::SensorDataQoS());
  rclcpp::SubscriptionOptions subscription_options;
  subscription_options.callback_group = callback_group_;
  arm_command_subscription_ = create_subscription<ArmCommand>(
      "~/arm/command", rclcpp::QoS(1),
      [this](const ArmCommand &msg) {
        command_callback(msg);
      }, subscription_options);
  enable_service_ = create_service<std_srvs::srv::Trigger>(
      "~/enable",
      [this](const std::shared_ptr<std_srvs::srv::Trigger::Request>,
              std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
        response->success = enable_motors();
        response->message = response->success
            ? "motors enabled; three joints reported feedback"
            : "enable failed: three joints did not report feedback";
      });
  disable_service_ = create_service<std_srvs::srv::Trigger>(
      "~/disable",
      [this](const std::shared_ptr<std_srvs::srv::Trigger::Request>,
              std::shared_ptr<std_srvs::srv::Trigger::Response> response) {
        response->success = disable_motors();
        response->message = response->success
            ? "motor disable frames sent"
            : "failed to send one or more motor disable frames";
      });
  dm4310_move_service_ = create_service<motor_pcan::srv::Dm4310Move>(
      "~/dm4310/move",
      [this](const std::shared_ptr<motor_pcan::srv::Dm4310Move::Request> request,
             std::shared_ptr<motor_pcan::srv::Dm4310Move::Response> response) {
        dm4310_move(*request, *response);
      });
  calibration_mode_service_ = create_service<std_srvs::srv::SetBool>(
      "~/set_calibration_mode",
      [this](const std::shared_ptr<std_srvs::srv::SetBool::Request> request,
             std::shared_ptr<std_srvs::srv::SetBool::Response> response) {
        set_calibration_mode(request->data, *response);
      });
  dm4310_transmit_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("dm4310_joint.transmit_period_ms", 10)),
      [this] { dm4310_transmit(); }, callback_group_);
  dji_move_service_=create_service<motor_pcan::srv::DjiMove>("~/dji/move",
      [this](const std::shared_ptr<motor_pcan::srv::DjiMove::Request> request,
             std::shared_ptr<motor_pcan::srv::DjiMove::Response> response) {
        dji_move(*request,*response);
      });
  // A dormant callback: a null motor never emits CAN frames, even zero-current frames.
  dji_timer_=create_wall_timer(std::chrono::milliseconds(2),[this]{dji_transmit();},callback_group_);
  damiao_big_transmit_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("damiao_big_joint.transmit_period_ms", 10)),
      [this] { damiao_big_transmit(); }, callback_group_);
  htdw_small_transmit_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("htdw_small_joint.transmit_period_ms", 10)),
      [this] { htdw_small_transmit(); }, callback_group_);
  cubemars_transmit_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("cubemars_wrist_joint.transmit_period_ms", 10)),
      [this] { cubemars_transmit(); }, callback_group_);
  raw_feedback_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("raw_feedback_period_ms", 500)),
      [this] { log_raw_feedback(); }, callback_group_);
  state_publish_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("state_publish_period_ms", 10)),
      [this] { publish_arm_state(); }, callback_group_);
  can_check_timer_ = create_wall_timer(
      std::chrono::milliseconds(
          declare_parameter<int>("can_check_period_ms", 100)),
      [this] { check_can_status(); }, callback_group_);
  feedback_timeout_sec_=declare_parameter<double>("feedback_timeout_sec",0.1);
  command_timeout_sec_=declare_parameter<double>("command_timeout_sec",0.1);
  const std::array<std::string,3> friction_axes{"big","small","wrist"};
  const std::array<double,3> friction_limits{damiao_big_joint_torque_limit_,htdw_small_joint_torque_limit_,cubemars_wrist_joint_torque_limit_};
  for (std::size_t i=0;i<3;++i) {
    const auto prefix=std::string("friction_compensation.")+friction_axes[i];
    auto& f=friction_settings_[i];
    f.enabled=declare_parameter<bool>(prefix+".enabled",false);
    f.coulomb_nm=declare_parameter<double>(prefix+".coulomb_nm",0.0);
    f.velocity_smoothing_native=declare_parameter<double>(prefix+".velocity_smoothing_native",0.01);
    f.max_torque_nm=declare_parameter<double>(prefix+".max_torque_nm",0.0);
    f.slew_rate_nm_s=declare_parameter<double>(prefix+".slew_rate_nm_s",1.0);
    f.validate(friction_limits[i]);
  }
  if (!std::isfinite(feedback_timeout_sec_) || feedback_timeout_sec_<=0 ||
      !std::isfinite(command_timeout_sec_) || command_timeout_sec_<=0)
    throw std::invalid_argument("driver timeouts must be positive and finite");
  // Validate mappings once; parameters are frozen after construction to avoid partial calibration changes.
  for (const auto& axis : {"big", "small", "wrist"}) {
    const auto prefix=std::string("joint_mapping.")+axis;
    const auto motor=get_parameter(prefix+(std::string(axis)=="small"?".motor_endpoints_turn":".motor_endpoints_rad")).as_double_array();
    const auto joint=get_parameter(prefix+".joint_endpoints_deg").as_double_array();
    if (motor.size()!=2 || joint.size()!=2 || !std::isfinite(motor[0]) || !std::isfinite(motor[1]) ||
        !std::isfinite(joint[0]) || !std::isfinite(joint[1]) || motor[0]==motor[1] || joint[0]==joint[1])
      throw std::invalid_argument("invalid joint calibration endpoints");
  }
  if (!std::isfinite(get_parameter("joint_mapping.small.big_to_small_compensation_ratio").as_double()) ||
      !std::isfinite(damiao_big_joint_torque_limit_) || damiao_big_joint_torque_limit_<=0 || damiao_big_joint_torque_limit_>28 ||
      !std::isfinite(htdw_small_joint_torque_limit_) || htdw_small_joint_torque_limit_<=0 || htdw_small_joint_torque_limit_>10 ||
      !std::isfinite(cubemars_wrist_joint_torque_limit_) || cubemars_wrist_joint_torque_limit_<=0 || cubemars_wrist_joint_torque_limit_>5)
    throw std::invalid_argument("invalid transmission ratio or motor torque limit");
  control_watchdog_timer_=create_wall_timer(std::chrono::milliseconds(5),[this]{control_watchdog();});
  parameter_guard_=add_on_set_parameters_callback([](const std::vector<rclcpp::Parameter>& params) {
    rcl_interfaces::msg::SetParametersResult result;
    result.successful=params.empty();
    result.reason="Driver calibration/limits require restart; live partial changes are rejected";
    return result;
  });
  receive_thread_ = std::thread(&MotorNode::receive_frames, this);
}
