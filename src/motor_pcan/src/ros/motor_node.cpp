#include "motor_pcan/ros/motor_node.hpp"

#include <algorithm>
#include <cmath>
#include <memory>
#include <stdexcept>
#include <thread>
#include "motor_pcan/motor/velocity_gravity.hpp"

namespace 
{
constexpr double kDegToRad = 3.14159265358979323846 / 180.0;

struct JointCalibration {
  double joint_deg_per_motor_unit;
};

struct BigSmallCalibration {
  JointCalibration big;
  JointCalibration small;
  double big_to_small_ratio;
};

BigSmallCalibration readBigSmallCalibration(const rclcpp::Node &node)
{
  const auto parameters = node.get_parameters({
      "joint_mapping.big.motor_endpoints_rad",
      "joint_mapping.big.joint_endpoints_deg",
      "joint_mapping.small.motor_endpoints_turn",
      "joint_mapping.small.joint_endpoints_deg",
      "joint_mapping.small.big_to_small_compensation_ratio"});
  const auto &big_motor = parameters[0].as_double_array();
  const auto &big_joint = parameters[1].as_double_array();
  const auto &small_motor = parameters[2].as_double_array();
  const auto &small_joint = parameters[3].as_double_array();
  return {
      {(big_joint[1] - big_joint[0]) / (big_motor[1] - big_motor[0])},
      {(small_joint[1] - small_joint[0]) / (small_motor[1] - small_motor[0])},
      parameters[4].as_double()};
}

// 达妙电机状态码 → 可读名称，用于故障日志。
const char *DamiaoStateName(DamiaoMotorState state) {
  switch (state) {
    case DAMIAO_STATE_DISABLED:       return "disabled";
    case DAMIAO_STATE_ENABLED:        return "enabled";
    case DAMIAO_STATE_OVERVOLTAGE:    return "overvoltage";
    case DAMIAO_STATE_UNDERVOLTAGE:   return "undervoltage";
    case DAMIAO_STATE_OVERCURRENT:    return "overcurrent";
    case DAMIAO_STATE_MOS_OVER_TEMP:  return "MOS over-temp";
    case DAMIAO_STATE_COIL_OVER_TEMP: return "coil over-temp";
    case DAMIAO_STATE_COMM_LOSS:      return "comm loss";
    case DAMIAO_STATE_OVERLOAD:       return "overload";
    default:                          return "unknown";
  }
}
}

/**
 * @brief 由ROS定时器统一检查三个PCAN通道并执行故障恢复。
 *
 * 定时器周期由can_check_period_ms配置。每个电机先调用UpdateConnection刷新
 * 连接flag，再维护通道并读flag判断总线是否已从Bus-Off恢复。
 */
void MotorNode::check_can_status() 
{
  // One callback: feedback/command watchdog, then CAN connection status.

  bool stop=false;
  {
    std::scoped_lock lock(damiao_mutex_,htdw_mutex_,cubemars_mutex_);
    const auto now=SteadyClock::now();
    if (stop_retry_pending_ && now>=next_stop_retry_) stop=true;
    const bool active=startup_frames_sent_ || calibration_mode_;
    if (active && tx_failed_.exchange(false)) stop=true;
    if (active && !feedback_fresh() && enabled_at_ &&
        now-*enabled_at_>std::chrono::duration<double>(feedback_timeout_sec_)) stop=true;
    if (startup_frames_sent_ && !calibration_mode_ && enabled_at_) {
      const auto since=last_command_.value_or(*enabled_at_);
      if (now-since>std::chrono::duration<double>(command_timeout_sec_)) stop=true;
    }
    if (active && (std::abs(damiao_big_joint.rx_W)>10.0 ||
        std::abs(htdw_small_joint.state.velocity)>2.0 ||
        std::abs(cubemars_wrist_joint.state.velocity)>45.5)) stop=true;
    if (active && (damiao_big_joint.connected>=DAMIAO_STATE_OVERVOLTAGE ||
        htdw_small_joint.state.fault!=0 || cubemars_wrist_joint.state.fault!=0)) stop=true;
  }
  if (stop) {
    RCLCPP_ERROR_THROTTLE(get_logger(),*get_clock(),1000,"Driver safety stop: feedback/command timeout, drive fault, or CAN send failure");
    disable_motors();
  }

  bool damiao_connected;
  DamiaoMotorState damiao_state;
  bool htdw_connected;
  uint8_t htdw_fault;
  bool cubemars_connected;
  uint8_t cubemars_fault;
  bool dm4310_connected;
  DamiaoMotorState dm4310_state;
  {
    std::lock_guard<std::mutex> lock(damiao_mutex_);
    DamiaoMotor_UpdateConnection(&damiao_big_joint);
    damiao_connected = damiao_big_joint.flag.connected;
    damiao_state = damiao_big_joint.connected;
  }
  {
    std::lock_guard<std::mutex> lock(htdw_mutex_);
    HTDWMotor_UpdateConnection(&htdw_small_joint);
    htdw_connected = htdw_small_joint.connected;
    htdw_fault = htdw_small_joint.state.fault;
  }
  {
    std::lock_guard<std::mutex> lock(cubemars_mutex_);
    AKMotor_UpdateConnection(&cubemars_wrist_joint);
    cubemars_connected = cubemars_wrist_joint.connected;
    cubemars_fault = cubemars_wrist_joint.state.fault;
  }
  {
    std::lock_guard<std::mutex> lock(dm4310_mutex_);
    DamiaoMotor_UpdateConnection(&dm4310_joint);
    dm4310_connected = dm4310_joint.flag.connected;
    dm4310_state = dm4310_joint.connected;
  }

  const auto can_status = transport_->maintain();

  // 在线→离线：把故障写入日志，并失能该电机停止力矩输出。
  if (damiao_connected != damiao_was_connected_) {
    damiao_was_connected_ = damiao_connected;
    if (damiao_connected) {
      RCLCPP_INFO(get_logger(), "Damiao motor online");
    } else {
      RCLCPP_WARN(get_logger(),
                  "Damiao motor offline: drive state %s (0x%X), CAN status 0x%x",
                  DamiaoStateName(damiao_state),
                  static_cast<unsigned int>(damiao_state), can_status);
      std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_);
      if (calibration_mode_) {
        calibration_mode_ = false;
        startup_frames_sent_ = false;
      }
      if (!DamiaoMotor_Disable(&damiao_big_joint))
        RCLCPP_WARN(get_logger(), "Damiao: disable after fault failed");
    }
  }
  if (htdw_connected != htdw_was_connected_) {
    htdw_was_connected_ = htdw_connected;
    if (htdw_connected) {
      RCLCPP_INFO(get_logger(), "HTDW motor online");
    } else {
      RCLCPP_WARN(get_logger(), "HTDW motor offline: fault 0x%X, CAN status 0x%x",
                  static_cast<unsigned int>(htdw_fault), can_status);
      std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_);
      if (calibration_mode_) {
        calibration_mode_ = false;
        startup_frames_sent_ = false;
      }
      if (!HTDWMotor_Stop(&htdw_small_joint))
        RCLCPP_WARN(get_logger(), "HTDW: stop after fault failed");
    }
  }
  if (cubemars_connected != cubemars_was_connected_) {
    cubemars_was_connected_ = cubemars_connected;
    if (cubemars_connected) {
      RCLCPP_INFO(get_logger(), "CubeMars motor online");
    } else {
      RCLCPP_WARN(get_logger(), "CubeMars motor offline: fault 0x%X, CAN status 0x%x",static_cast<unsigned int>(cubemars_fault), can_status);
      std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_);
      if (calibration_mode_) {
        calibration_mode_ = false;
        startup_frames_sent_ = false;
      }
      if (!AKMotor_ExitControlMode(&cubemars_wrist_joint))
        RCLCPP_WARN(get_logger(), "CubeMars: exit control mode after fault failed");
    }
  }
  if (dm4310_connected != dm4310_was_connected_) {
    dm4310_was_connected_ = dm4310_connected;
    if (dm4310_connected) {
      RCLCPP_INFO(get_logger(), "DM4310 motor online");
    } else {
      RCLCPP_WARN(get_logger(),
                  "DM4310 motor offline: drive state %s (0x%X), CAN status 0x%x",
                  DamiaoStateName(dm4310_state),
                  static_cast<unsigned int>(dm4310_state), can_status);
      std::lock_guard<std::mutex> lock(dm4310_mutex_);
      if (!DamiaoMotor_Disable(&dm4310_joint))
        RCLCPP_WARN(get_logger(), "DM4310: disable after fault failed");
    }
  }

  if (can_status) RCLCPP_WARN(get_logger(), "CAN status 0x%x", can_status);
}

/**
 * @brief 停止 PCAN 接收线程并等待线程退出。
 */
MotorNode::~MotorNode() {
  receiving_ = false;
  if (dji_control_thread_.joinable()) dji_control_thread_.join();
  if (receive_thread_.joinable())
    receive_thread_.join();
  feedback_publish_cv_.notify_all();
  if (feedback_publish_thread_.joinable()) feedback_publish_thread_.join();
}

/**
 * @brief 通过唯一的 SocketCAN 接口发送一帧 CAN 帧。
 * @param id CAN 标识符，ID 大于 0x7FF 时发送扩展帧。
 * @param data 指向待发送数据的指针。
 * @param len 数据长度，最大为 8 字节。
 *
 * @return 发送结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool MotorNode::write_frame(uint32_t id, const uint8_t *data, uint8_t len) {
  const auto status = transport_->write(id, data, len);
  if (status != 0) {
    tx_failed_=true;
    RCLCPP_ERROR_THROTTLE(get_logger(), *get_clock(), 1000,
                           "CAN write failed (0x%x)", status);
  }
  return status == 0;
}

/**
 * @brief 从唯一 SocketCAN 接口读取帧，并按 CAN ID 分发给三台电机。
 *
 * 单总线三台电机共用一个接收线程，各 Process 函数内部按自己的 ID 过滤，
 * 因此把每一帧同时交给三个解析器即可。
 */
void MotorNode::receive_frames() {
  while (receiving_) {
    // 事件驱动：阻塞等数据（最多 100ms），替代空轮询。
    if (!transport_->wait_readable(20)) continue;
    CanFrame frame;
    uint32_t status{};
    const auto result = transport_->read(frame, status);
    if (result == PcanTransport::ReadResult::empty) {
      continue;
    }
    if (result == PcanTransport::ReadResult::overrun) {
      RCLCPP_WARN(get_logger(), "CAN receive overrun (0x%x)", status);
      continue;
    }
    if (result == PcanTransport::ReadResult::error) {
      RCLCPP_WARN(get_logger(), "CAN read status 0x%x", status);
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      continue;
    }
    if (result == PcanTransport::ReadResult::frame) {
      const auto received_at = this->now();
      std::optional<std::size_t> motion_feedback;
      // 按 CAN ID 分发到对应电机；反馈都是标准帧，扩展帧不处理。
      if (frame.extended)
        continue;
      const uint32_t id = frame.id;
      if (id == damiao_big_joint.mst_id) {
        // 达妙大臂与 DM4310 共用 master 反馈 ID，按 data[0]&0x0F 的从机号区分。
        std::scoped_lock lock(damiao_mutex_, dm4310_mutex_);
        const auto before=damiao_big_joint.rx_count;
        Process_Damiao_Motor_Frame(id, frame.data, frame.length, &damiao_big_joint);
        if (damiao_big_joint.rx_count!=before) {
          motion_feedback = 0;
          last_feedback_[0]=SteadyClock::now();
          axis_receive_stamp_[0]=received_at;
          capture_enable_origin(0,damiao_big_joint.rx_Pos);
        }
        Process_Damiao_Motor_Frame(id, frame.data, frame.length, &dm4310_joint);
      } else if (id == (static_cast<uint32_t>(htdw_small_joint.id) << 8U)) {
        std::lock_guard<std::mutex> lock(htdw_mutex_);
        const auto before=htdw_small_joint.state_rx_count;
        if (HTDWMotor_ProcessFrame(&htdw_small_joint, id, false, frame.data, frame.length) &&
            htdw_small_joint.state_rx_count!=before) {
          motion_feedback = 1;
          last_feedback_[1]=SteadyClock::now();
          axis_receive_stamp_[1]=received_at;
          capture_enable_origin(1,htdw_small_joint.state.position);
        }
      } else if (id == cubemars_wrist_joint.id) {
        std::lock_guard<std::mutex> lock(cubemars_mutex_);
        if (AKMotor_ProcessFrame(&cubemars_wrist_joint, id, false, frame.data, frame.length)) {
          motion_feedback = 2;
          last_feedback_[2]=SteadyClock::now();
          axis_receive_stamp_[2]=received_at;
          capture_enable_origin(2,cubemars_wrist_joint.state.position);
        }
      } else if (id == DJI_CAN_STDID_FEEDBACK_BASE+5U) {
        std::lock_guard<std::mutex> lock(dji_mutex_);
        if (dji_axis_)
          Process_DJI_Frame(id,false,frame.data,frame.length,dji_axis_.get());
      }
      // Axis locks above have been released. Only arm motion frames can publish a set.
      if (motion_feedback)
        queue_axis_feedback(*motion_feedback, received_at);
    }
  }
}

/**
 * @brief 接收机械臂力矩命令，并按各电机协议发送力矩控制帧。
 * @param command 三个关节的目标力矩，下标0为达妙大臂，下标1为高擎小臂，
 * 下标2为CubeMars AK40-10腕部。
 */
void MotorNode::command_callback(const ArmCommand &command)
{
  if (command.control_mode!=ArmCommand::VELOCITY_GRAVITY) {
    RCLCPP_ERROR_THROTTLE(get_logger(),*get_clock(),1000,"Rejected legacy/unknown arm command mode");
    disable_motors();
    return;
  }
  for (std::size_t i=0;i<3;++i) {
    if (command.friction_scale<0 || command.friction_scale>1 ||
        command.motor_kd[i]<=0 || command.motor_kd[i]>(i==1?100.0:5.0)) {
      RCLCPP_ERROR(get_logger(),"Invalid velocity/gravity command; disabling motors");
      disable_motors();
      return;
    }
  }
  // Reject delayed DDS samples. Controller and driver must share synchronized ROS time.
  const auto age=(now()-rclcpp::Time(command.stamp)).seconds();
  if (age < -command_timeout_sec_ || age > command_timeout_sec_) {
    RCLCPP_ERROR(get_logger(),"Stale command or unsynchronized ROS clocks");
    disable_motors();
    return;
  }
  const auto calibration=readBigSmallCalibration(*this);
  const auto wm=get_parameter("joint_mapping.wrist.motor_endpoints_rad").as_double_array();
  const auto wj=get_parameter("joint_mapping.wrist.joint_endpoints_deg").as_double_array();
  const motor_control::Mapping mapping{calibration.big.joint_deg_per_motor_unit,
    calibration.small.joint_deg_per_motor_unit,(wj[1]-wj[0])/(wm[1]-wm[0]),calibration.big_to_small_ratio};
  auto velocity=mapping.velocity({command.joint_velocity[0],command.joint_velocity[1],command.joint_velocity[2]});
  auto torque=mapping.torque({command.joint_torque[0],command.joint_torque[1],command.joint_torque[2]});
  const auto reference_velocity=mapping.velocity({command.reference_joint_velocity[0],command.reference_joint_velocity[1],command.reference_joint_velocity[2]});
  bool success=true;
  {
    std::scoped_lock lock(damiao_mutex_,htdw_mutex_,cubemars_mutex_);
    if (command.enable_sequence!=enable_sequence_ || calibration_mode_ || !startup_feedback_ready() || !feedback_fresh() || stop_retry_pending_)
      return;
    const std::array<double,3> limits{damiao_big_joint_torque_limit_,htdw_small_joint_torque_limit_,cubemars_wrist_joint_torque_limit_};
    const std::array<double,3> speed_limits{10.0,2.0,45.5};
    const std::array<double,3> measured{damiao_big_joint.rx_W,htdw_small_joint.state.velocity,cubemars_wrist_joint.state.velocity};
    const auto tick=SteadyClock::now();
    const double dt=last_command_ ? std::chrono::duration<double>(tick-*last_command_).count() : 0.0;
    std::array<double,3> friction_torque{};
    std::array<double,3> gravity{};
    for (std::size_t i=0;i<3;++i) {
      if (std::abs(measured[i])>speed_limits[i]) {
        tx_failed_=true;
        return;
      }
      gravity[i]=std::clamp(torque[i],-limits[i],limits[i]);
      friction_torque[i]=friction_[i].update(reference_velocity[i],command.friction_scale,
        command.friction_allowed,friction_settings_[i],dt);
      torque[i]=std::clamp(gravity[i]+friction_torque[i],-limits[i],limits[i]);
      // Record the contribution actually left after feedforward clipping.
      friction_torque[i]=torque[i]-gravity[i];
      // Only clamp feedforward torque above; damping torque is not software-limited.
      velocity[i]=std::clamp(velocity[i],-speed_limits[i],speed_limits[i]);
    }
    damiao_big_joint.Pos=damiao_big_joint.rx_Pos;
    damiao_big_joint.W=static_cast<float>(velocity[0]);
    damiao_big_joint.T=static_cast<float>(torque[0]);
    damiao_big_joint.K_P=0;
    damiao_big_joint.K_W=command.motor_kd[0];
    success=DamiaoMotor_Transmit(&damiao_big_joint);
    // Evaluate all sends even if an earlier send fails, then latch whole-arm disable.
    success=HTDWMotor_TransmitVelocityGravity(&htdw_small_joint,htdw_small_joint.state.position,
      velocity[1],command.motor_kd[1],torque[1]) && success;
    success=AKMotor_TransmitVelocityGravity(&cubemars_wrist_joint,velocity[2],command.motor_kd[2],torque[2]) && success;
    if (success) {
      last_command_=SteadyClock::now();
      motor_pcan::msg::MotorControlState diagnostic;
      diagnostic.stamp=now();
      diagnostic.enable_sequence=enable_sequence_;
      diagnostic.velocity_command_native=velocity;
      diagnostic.velocity_feedback_native=measured;
      diagnostic.gravity_feedforward_nm=gravity;
      diagnostic.friction_feedforward_nm=friction_torque;
      diagnostic.total_feedforward_nm=torque;
      diagnostic.feedback_torque_nm={damiao_big_joint.rx_T,htdw_small_joint.state.torque,cubemars_wrist_joint.state.torque};
      for (std::size_t i=0;i<3;++i) {
        diagnostic.motor_kd[i]=command.motor_kd[i];
        diagnostic.modeled_total_torque_nm[i]=command.motor_kd[i]*(velocity[i]-measured[i])+torque[i];
        diagnostic.feedback_age_sec[i]=std::chrono::duration<double>(*last_command_-last_feedback_[i]).count();
      }
      motor_control_publisher_->publish(diagnostic);
    }
  }
  if (!success) disable_motors();
}

bool MotorNode::feedback_fresh() const
{
  const auto now=SteadyClock::now();
  for (const auto stamp:last_feedback_)
    if (stamp==SteadyClock::time_point{} ||
        std::chrono::duration<double>(now-stamp).count()>feedback_timeout_sec_) return false;
  return true;
}



/**
 * @brief 发布机械臂三个自由度的角度和角速度。
 *
 * CAN接收线程准备单轴最新反馈，独立发布线程负责ROS publish。
 * 首次使能标定齐全时交接三轴缓存，之后每次只交接当前轴，不等其他轴更新。
 * 小臂先保留未扣除大臂联动的角度，由控制器统一使用最新两轴缓存换算。
 */
void MotorNode::queue_axis_feedback(std::size_t axis, const rclcpp::Time &received_at) {
  ArmState state;
  state.stamp = received_at;

  {
    std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_);
    if (calibration_mode_ || !startup_feedback_ready() || !feedback_fresh())
      return;
    const auto calibration = readBigSmallCalibration(*this);
    const auto wrist_motor = get_parameter("joint_mapping.wrist.motor_endpoints_rad").as_double_array();
    const auto wrist_joint = get_parameter("joint_mapping.wrist.joint_endpoints_deg").as_double_array();
    const auto wrist_slope = (wrist_joint[1] - wrist_joint[0]) / (wrist_motor[1] - wrist_motor[0]);
    state.enable_sequence=enable_sequence_;
    const auto origin=enable_origin_.snapshot();
    if (!origin) return;
    const auto &big = calibration.big;
    const auto &small = calibration.small;
    const double big_velocity = damiao_big_joint.rx_W * big.joint_deg_per_motor_unit;
    const double small_motor_velocity = htdw_small_joint.state.velocity * small.joint_deg_per_motor_unit;

    const auto angles=motor_control::jointPositionFromOrigin(
      {damiao_big_joint.rx_Pos,htdw_small_joint.state.position,cubemars_wrist_joint.state.position},
      *origin,{big.joint_deg_per_motor_unit,small.joint_deg_per_motor_unit,wrist_slope},calibration.big_to_small_ratio);
    state.joint_angle[0] = angles[0];
    state.joint_velocity[0] = big_velocity;
    // Undo the helper's coupling subtraction; controller applies it to its latest cache.
    state.joint_angle[1] = angles[1] + calibration.big_to_small_ratio * (angles[0]-135.0);
    state.joint_velocity[1] = small_motor_velocity;
    state.joint_angle[2] = angles[2];
    state.joint_velocity[2] = cubemars_wrist_joint.state.velocity * wrist_slope;
    {
      std::lock_guard<std::mutex> pending_lock(feedback_publish_mutex_);
      for (std::size_t i=0;i<3;++i) {
        if (initial_feedback_published_ && i!=axis) continue;
        motor_pcan::msg::AxisFeedback feedback;
        feedback.stamp=axis_receive_stamp_[i];
        feedback.enable_sequence=state.enable_sequence;
        feedback.axis=static_cast<uint8_t>(i);
        feedback.angle_deg=state.joint_angle[i];
        feedback.velocity_deg_s=state.joint_velocity[i];
        feedback.big_to_small_ratio=calibration.big_to_small_ratio;
        pending_feedback_[i]=feedback;
      }
      initial_feedback_published_=true;
    }
  }
  feedback_publish_cv_.notify_one();
}

void MotorNode::publish_feedback() {
  while (receiving_) {
    std::array<std::optional<motor_pcan::msg::AxisFeedback>,3> pending;
    {
      std::unique_lock<std::mutex> lock(feedback_publish_mutex_);
      feedback_publish_cv_.wait(lock,[this] {
        return !receiving_ || pending_feedback_[0] || pending_feedback_[1] || pending_feedback_[2];
      });
      if (!receiving_) return;
      pending.swap(pending_feedback_);
    }
    for (const auto &feedback:pending)
      if (feedback) arm_state_publisher_->publish(*feedback);
  }
}

std::array<uint32_t, 3> MotorNode::feedback_counts() const
{
  return {damiao_big_joint.rx_count, htdw_small_joint.state_rx_count,
          cubemars_wrist_joint.state_rx_count};
}

bool MotorNode::startup_feedback_ready() const
{
  const auto counts = feedback_counts();
  return startup_frames_sent_ && enable_origin_.snapshot().has_value() &&
         counts[0] != feedback_before_enable_[0] &&
         counts[1] != feedback_before_enable_[1] &&
         counts[2] != feedback_before_enable_[2];
}

void MotorNode::capture_enable_origin(std::size_t axis,double raw)
{
  if (enable_origin_.capture(axis,raw))
    RCLCPP_INFO(get_logger(),"Enable origin captured: axis=%zu raw=%+.9f -> joint=%+.2f deg",
      axis,raw,motor_control::EnableOrigin::home_deg[axis]);
}

bool MotorNode::enable_motors()
{
  if (stop_retry_pending_) return false;
  RCLCPP_INFO(get_logger(), "Enabling the joint motors");

  bool dm4310_ok = false;
  {
    std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_, dm4310_mutex_);

    // DM4310 使能后自由（零力矩），move 服务才进位置环锁住。
    dm4310_joint.ctrl_mode = DAMIAO_CTRL_MIT;
    dm4310_joint.Pos = 0.0f;
    dm4310_joint.W = 0.0f;
    dm4310_joint.T = 0.0f;
    dm4310_joint.K_P = 0.0f;
    dm4310_joint.K_W = 0.0f;
    dm4310_ok = DamiaoMotor_Enable(&dm4310_joint) &&
                DamiaoMotor_Transmit(&dm4310_joint);
    if (!dm4310_ok) {
      RCLCPP_WARN(get_logger(), "DM4310: failed to enable or send free command");
      startup_frames_sent_=false;
      stop_retry_pending_=true;
      next_stop_retry_=SteadyClock::now();
      return false;
    }

    // Every explicit enable starts a new calibration session at the known pose.
    startup_frames_sent_=false;
    feedback_before_enable_ = feedback_counts();
    initial_feedback_published_=false;
    enable_origin_.begin();
    enabled_at_=SteadyClock::now();
    last_command_.reset();
    for (auto& f:friction_) f.reset();
    tx_failed_=false;
    ++enable_sequence_;

    damiao_big_joint.ctrl_mode = DAMIAO_CTRL_MIT;
    damiao_big_joint.Pos = 0.0f;
    damiao_big_joint.W = 0.0f;
    damiao_big_joint.T = 0.0f;
    damiao_big_joint.K_P = 0.0f;
    damiao_big_joint.K_W = 0.0f;
    const bool damiao_ok = DamiaoMotor_Enable(&damiao_big_joint) &&
                           DamiaoMotor_Transmit(&damiao_big_joint);
    if (!damiao_ok)
      RCLCPP_WARN(get_logger(), "Damiao: failed to send enable or startup zero-torque command");

    const bool htdw_ok = HTDWMotor_SetFeedbackPeriod(&htdw_small_joint, htdw_feedback_period_ms_) &&
                         HTDWMotor_TransmitTorque(&htdw_small_joint, 0.0f);
    if (!htdw_ok)
      RCLCPP_WARN(get_logger(), "HTDW: failed to configure feedback or send startup zero-torque command");

    const bool cubemars_ok = AKMotor_EnterControlMode(&cubemars_wrist_joint) &&
                             AKMotor_TransmitTorque(&cubemars_wrist_joint, 0.0f);
    if (!cubemars_ok)
      RCLCPP_WARN(get_logger(), "CubeMars: failed to enter control mode or send startup zero-torque command");

    startup_frames_sent_ = damiao_ok && htdw_ok && cubemars_ok;
    if (!startup_frames_sent_) {
      stop_retry_pending_=true;
      next_stop_retry_=SteadyClock::now();
      return false;
    }
  }

  // 检查一次：等三轴都收到新反馈（最多 1s），超时则返回 false 给 enable 服务。
  constexpr int kReadyTimeoutMs = 100;
  constexpr int kPollMs = 10;
  for (int waited = 0; waited < kReadyTimeoutMs; waited += kPollMs) 
  {
    {
      std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_);
      if (startup_feedback_ready()) {
        enabled_at_=SteadyClock::now(); // handshake time does not consume command grace period
        return dm4310_ok;
      }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(kPollMs));
  }

  RCLCPP_WARN(get_logger(),
              "Enable failed: three joints did not report feedback within %d ms",
              kReadyTimeoutMs);
  disable_motors();
  return false;
}

/**
 * @brief 失能三个关节电机。
 *
 * - 达妙大臂：发送失能命令（0xFD），并清除运动指令。
 * - 高擎小臂：进入停止模式，三相悬空，保留周期状态回传。
 * - CubeMars 腕部：退出电机控制模式（0xFD）。
 */
bool MotorNode::disable_motors() 
{
  RCLCPP_INFO(get_logger(), "Disabling the joint motors");

  std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_, dm4310_mutex_, dji_mutex_);
  calibration_mode_ = false;
  startup_frames_sent_ = false;
  last_command_.reset();
  enabled_at_.reset();
  for (auto& f:friction_) f.reset();
  enable_origin_.cancel(); // A new enable session must capture fresh origins.
  const bool damiao_ok = DamiaoMotor_Disable(&damiao_big_joint);
  if (!damiao_ok)
    RCLCPP_WARN(get_logger(), "Damiao: failed to send disable command");
  const bool htdw_ok = HTDWMotor_Stop(&htdw_small_joint);
  if (!htdw_ok)
    RCLCPP_WARN(get_logger(), "HTDW: failed to send stop-mode command");
  const bool cubemars_ok = AKMotor_ExitControlMode(&cubemars_wrist_joint);
  if (!cubemars_ok)
    RCLCPP_WARN(get_logger(), "CubeMars: failed to exit control mode");
  const bool dm4310_ok = DamiaoMotor_Disable(&dm4310_joint);
  if (!dm4310_ok)
    RCLCPP_WARN(get_logger(), "DM4310: failed to send disable command");
  // Native DJI idle mode produces zero current in the regular periodic sender.
  if (dji_axis_) dji_axis_->Motor.mode=MOTOR_IDLE;
  const bool success=damiao_ok && htdw_ok && cubemars_ok && dm4310_ok;
  stop_retry_pending_=!success;
  next_stop_retry_=SteadyClock::now()+std::chrono::seconds(1);
  return success;
}

// 标定模式与正常力矩指令互斥，启用时周期发送三轴的零力矩帧。
void MotorNode::set_calibration_mode(
    bool enabled, std_srvs::srv::SetBool::Response &response)
{
  std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_);
  if (enabled == calibration_mode_) {
    response.success = true;
    response.message = enabled ? "calibration mode already on" : "calibration mode already off";
    return;
  }
  for (auto& f:friction_) f.reset();

  if (!enabled) {
    calibration_mode_ = false;
    startup_frames_sent_ = false;
    enabled_at_.reset();
    response.success = true;
    response.message = "calibration mode off: zero-torque keepalive stopped";
    return;
  }

  damiao_big_joint.ctrl_mode = DAMIAO_CTRL_MIT;
  damiao_big_joint.Pos = 0.0f;
  damiao_big_joint.W = 0.0f;
  damiao_big_joint.T = 0.0f;
  damiao_big_joint.K_P = 0.0f;
  damiao_big_joint.K_W = 0.0f;

  const bool big_ok = DamiaoMotor_Enable(&damiao_big_joint) &&
                      DamiaoMotor_Transmit(&damiao_big_joint);
  const bool wrist_ok = AKMotor_EnterControlMode(&cubemars_wrist_joint) &&
                        AKMotor_TransmitTorque(&cubemars_wrist_joint, 0.0f);
  const bool small_ok =
      (htdw_small_joint.feedback_config_sent ||
       HTDWMotor_SetFeedbackPeriod(&htdw_small_joint, htdw_feedback_period_ms_)) &&
      HTDWMotor_TransmitTorque(&htdw_small_joint, 0.0f);
  if (!big_ok || !small_ok || !wrist_ok) {
    const bool big_disabled = DamiaoMotor_Disable(&damiao_big_joint);
    const bool small_stopped = HTDWMotor_Stop(&htdw_small_joint);
    const bool wrist_disabled = AKMotor_ExitControlMode(&cubemars_wrist_joint);
    startup_frames_sent_ = false;
    response.success = false;
    response.message = big_disabled && small_stopped && wrist_disabled
        ? "calibration startup failed; disable frames sent"
        : "calibration startup failed; could not send all disable frames";
    return;
  }

  calibration_mode_ = true;
  startup_frames_sent_=false;
  enabled_at_=SteadyClock::now();
  last_command_.reset();
  tx_failed_=false;
  response.success = true;
  response.message = "calibration mode on: big joint, small joint and wrist zero-torque keepalive enabled";
}

/**
 * @brief 标定模式下周期发送大臂的零力矩 MIT 帧，用于保活并保持自由。
 *
 * 仅在 calibration_mode_ 为真且大臂处于 MIT 模式时发送；字段在进入标定
 * 模式时已清零，因此发送的是零力矩帧。正常控制模式下不发送，避免与
 * arm_controller 的命令帧冲突。
 */
void MotorNode::damiao_big_transmit()
{
  std::lock_guard<std::mutex> lock(damiao_mutex_);
  if (!calibration_mode_)
    return;
  if (damiao_big_joint.ctrl_mode != DAMIAO_CTRL_MIT)
    return;
  DamiaoMotor_Transmit(&damiao_big_joint);
}

// 标定期间周期向高擎小臂发送零力矩指令。
void MotorNode::htdw_small_transmit()
{
  std::lock_guard<std::mutex> lock(htdw_mutex_);
  if (!calibration_mode_)
    return;
  HTDWMotor_TransmitTorque(&htdw_small_joint, 0.0f);
}

/**
 * @brief 标定模式下周期发送 CubeMars 的零力矩 MIT 帧，用于保活并保持自由。
 *
 * 仅在 calibration_mode_ 为真时发送零位置/零速度/零力矩的 MIT 命令，
 * 避免 CubeMars 因通信超时退出控制模式。正常控制模式下不发送。
 */
void MotorNode::cubemars_transmit()
{
  std::lock_guard<std::mutex> lock(cubemars_mutex_);
  if (!calibration_mode_)
    return;
  AKMotor_TransmitTorque(&cubemars_wrist_joint, 0.0f);
}

/**
 * @brief 更新 DM4310 的位置环目标和增益，由周期定时器发送。
 */
void MotorNode::dm4310_move(const motor_pcan::srv::Dm4310Move::Request& request,
                           motor_pcan::srv::Dm4310Move::Response& response)
{
  std::lock_guard<std::mutex> lock(dm4310_mutex_);
  if (dm4310_joint.ctrl_mode != DAMIAO_CTRL_MIT)
  {
    response.success = false;
    response.message = "DM4310 is not enabled";
    return;
  }
  const double encoder_target = dm4310_zero_offset_rad_ + request.target_deg * kDegToRad;
  const float kp = request.override_gains ? request.kp : dm4310_kp_;
  const float kd = request.override_gains ? request.kd : dm4310_kd_;
  const auto& limit = dm4310_joint.limit;
  if (encoder_target < limit.p_min || encoder_target > limit.p_max) {
    response.success = false;
    response.message = "DM4310 encoder target is outside the MIT position range";
    return;
  }
  if (kp < limit.kp_min || kp > limit.kp_max || kd < limit.kd_min || kd > limit.kd_max) {
    response.success = false;
    response.message = "DM4310 gains must be within the MIT Kp/Kd ranges";
    return;
  }

  dm4310_joint.Pos = static_cast<float>(encoder_target);
  dm4310_joint.W = 0.0f;
  dm4310_joint.T = 0.0f;
  dm4310_joint.K_P = kp;
  dm4310_joint.K_W = kd;
  response.success = true;
  response.message = "DM4310 target and gains accepted for periodic transmission";
  RCLCPP_INFO(get_logger(), "DM4310 target accepted: relative=%+.2f deg, encoder=%+.3f rad, Kp=%.2f, Kd=%.2f",
              request.target_deg, encoder_target, kp, kd);
}

/**
 * @brief 同行打印四台电机的反馈位置、速度及其关节侧解算结果。
 *
 * 单位用各电机的原生单位：达妙为弧度/弧度每秒/N·m，高擎为圈/圈每秒/N·m，
 * CubeMars 为弧度/弧度每秒/N·m。周期由 raw_feedback_period_ms 控制（默认 500ms）。
 */
void MotorNode::log_raw_feedback()
{
  // Auxiliary feedback is available even before the three arm axes are enabled.
  {
    std::lock_guard<std::mutex> lock(dji_mutex_);
    if (dji_axis_) {
      const auto &motor = dji_axis_->Motor;
      if (motor.data.feedback_initialized) {
        RCLCPP_INFO(get_logger(),
            "joint M2006 ID5 target=%+.3f deg angle=%+.3f deg error=%+.3f deg "
            "speed=%+.3f rpm current_raw=%+.0f command_raw=%+.0f mode=%d frames=%u",
            motor.PosTar, motor.PosMea, motor.PosTar - motor.PosMea,
            motor.SpeedMea, motor.CurMea, motor.CurTar,
            static_cast<int>(motor.mode), motor.data.rx_count);
      } else {
        RCLCPP_INFO(get_logger(), "M2006 ID5 waiting for encoder feedback");
      }
    }
  }
  std::scoped_lock lock(damiao_mutex_, htdw_mutex_, cubemars_mutex_, dm4310_mutex_);

  const auto origin=enable_origin_.snapshot();
  if (!origin) {
    RCLCPP_INFO(get_logger(),"Awaiting enable origin: big raw_pos=%+.6f rad (frames=%u), small raw_pos=%+.6f turn (frames=%u), wrist raw_pos=%+.6f rad (frames=%u); joint angles not calibrated",
      damiao_big_joint.rx_Pos,damiao_big_joint.rx_count,htdw_small_joint.state.position,htdw_small_joint.state_rx_count,
      cubemars_wrist_joint.state.position,cubemars_wrist_joint.state_rx_count);
    return;
  }

  const auto calibration = readBigSmallCalibration(*this);
  const auto wrist_motor = get_parameter("joint_mapping.wrist.motor_endpoints_rad").as_double_array();
  const auto wrist_joint = get_parameter("joint_mapping.wrist.joint_endpoints_deg").as_double_array();
  const auto wrist_slope = (wrist_joint[1] - wrist_joint[0]) / (wrist_motor[1] - wrist_motor[0]);

  const auto &big = calibration.big;
  const auto &small = calibration.small;
  const auto angles=motor_control::jointPositionFromOrigin(
      {damiao_big_joint.rx_Pos,htdw_small_joint.state.position,cubemars_wrist_joint.state.position},
      *origin,{big.joint_deg_per_motor_unit,small.joint_deg_per_motor_unit,wrist_slope},calibration.big_to_small_ratio);
  const double big_angle=angles[0];
  const double big_velocity = damiao_big_joint.rx_W * big.joint_deg_per_motor_unit;
  const double small_angle=angles[1];
  const double small_velocity = htdw_small_joint.state.velocity * small.joint_deg_per_motor_unit
      - calibration.big_to_small_ratio * big_velocity;
  const double wrist_angle=angles[2];
  const double wrist_velocity = cubemars_wrist_joint.state.velocity * wrist_slope;

  if (damiao_big_joint.rx_count != 0U) {
    RCLCPP_INFO(get_logger(),
        "joint 大臂   raw_pos=%+.4f rad raw_vel=%+.4f rad/s | "
        "angle=%+8.2f deg vel=%+8.2f deg/s tor=%+8.3f N·m temp=%.0f℃",
        damiao_big_joint.Data.PosRaw, damiao_big_joint.rx_W,
        big_angle, big_velocity, damiao_big_joint.rx_T, damiao_big_joint.rx_Tmos);
  } else {
    RCLCPP_INFO(get_logger(), "大臂 waiting for encoder feedback");
  }
  if (dm4310_joint.rx_count != 0U) {
    const double relative_deg = (dm4310_joint.rx_Pos - dm4310_zero_offset_rad_) / kDegToRad;
    RCLCPP_INFO(get_logger(),
        "joint DM4310 raw_pos=%+.4f rad raw_vel=%+.4f rad/s | "
        "angle=%+8.2f deg vel=%+8.2f deg/s tor=%+8.3f N·m temp=%.0f℃",
        dm4310_joint.Data.PosRaw, dm4310_joint.rx_W,
        relative_deg, dm4310_joint.rx_W / kDegToRad, dm4310_joint.rx_T, dm4310_joint.rx_Tmos);
  } else {
    RCLCPP_INFO(get_logger(), "DM4310 waiting for encoder feedback");
  }
  if (htdw_small_joint.state_rx_count != 0U && damiao_big_joint.rx_count != 0U) {
    RCLCPP_INFO(get_logger(),
        "joint 小臂   raw_pos=%+.4f turn raw_vel=%+.4f turn/s | "
        "angle=%+8.2f deg vel=%+8.2f deg/s tor=%+8.3f N·m temp=%d℃",
        htdw_small_joint.state.position, htdw_small_joint.state.velocity,
        small_angle, small_velocity, htdw_small_joint.state.torque,
        static_cast<int>(htdw_small_joint.state.temperature));
  } else if (htdw_small_joint.state_rx_count != 0U) {
    RCLCPP_INFO(get_logger(),
        "joint 小臂   raw_pos=%+.4f turn raw_vel=%+.4f turn/s | waiting for 大臂 feedback",
        htdw_small_joint.state.position, htdw_small_joint.state.velocity);
  } else {
    RCLCPP_INFO(get_logger(), "小臂 waiting for encoder feedback");
  }
  if (cubemars_wrist_joint.state_rx_count != 0U) {
    RCLCPP_INFO(get_logger(),
        "joint 腕部   raw_pos=%+.4f rad raw_vel=%+.4f rad/s | "
        "angle=%+8.2f deg vel=%+8.2f deg/s tor=%+8.3f N·m temp=%d℃",
        cubemars_wrist_joint.state.position, cubemars_wrist_joint.state.velocity,
        wrist_angle, wrist_velocity, cubemars_wrist_joint.state.torque,
        static_cast<int>(cubemars_wrist_joint.state.temperature));
  } else {
    RCLCPP_INFO(get_logger(), "腕部 waiting for encoder feedback");
  }
}
