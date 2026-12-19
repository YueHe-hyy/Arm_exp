#include "motor_pcan/ros/motor_node.hpp"

void MotorNode::initialize_auxiliary_timer()
{
  const int period_ms=declare_parameter<int>("auxiliary_control_period_ms",5);
  if (period_ms<2 || period_ms>20)
    throw std::invalid_argument("auxiliary_control_period_ms must be between 2 and 20 ms");
  const bool enabled=declare_parameter<bool>("dji_auxiliary.enabled",true);
  motor_control::DjiPositionAxis::Settings settings;
  const auto read=[this](const char* suffix,double value) {
    return declare_parameter<double>(std::string("dji_auxiliary.")+suffix,value);
  };
  settings.position_kp=read("position_kp",settings.position_kp);
  settings.position_ki=read("position_ki",settings.position_ki);
  settings.position_kd=read("position_kd",settings.position_kd);
  settings.position_integral_limit=read("position_integral_limit",settings.position_integral_limit);
  settings.speed_kp=read("speed_kp",settings.speed_kp);
  settings.speed_ki=read("speed_ki",settings.speed_ki);
  settings.speed_kd=read("speed_kd",settings.speed_kd);
  settings.speed_integral_limit=read("speed_integral_limit",settings.speed_integral_limit);
  settings.max_speed_rpm=read("max_speed_rpm",settings.max_speed_rpm);
  settings.max_current_raw=read("max_current_raw",settings.max_current_raw);
  settings.min_deg=read("min_deg",settings.min_deg);
  settings.max_deg=read("max_deg",settings.max_deg);
  settings.feedback_timeout_sec=read("feedback_timeout_sec",settings.feedback_timeout_sec);
  if (enabled) {
    dji_axis_=std::make_unique<motor_control::DjiPositionAxis>(settings);
    dji_sending_=true;
    dji_last_tick_=SteadyClock::now();
    RCLCPP_INFO(get_logger(),"M2006 ID5 startup position target=0 deg; auxiliary period=%d ms",period_ms);
  }
  auxiliary_timer_=create_wall_timer(std::chrono::milliseconds(period_ms),[this] {
    // One callback, both auxiliary motors at 5ms. Locks also serialize PID updates.
    std::scoped_lock lock(dm4310_mutex_,dji_mutex_);

    // Bottom DM4310: its drive runs MIT position control; send current target fields.
    if (dm4310_joint.ctrl_mode==DAMIAO_CTRL_MIT)
      DamiaoMotor_Transmit(&dm4310_joint);

    // M2006 ID5: the host runs position -> speed -> current each callback.
    if (!dji_axis_ || !dji_sending_) return;
    const auto now=SteadyClock::now();
    const double now_sec=std::chrono::duration<double>(now.time_since_epoch()).count();
    const double dt=dji_last_tick_ ? std::chrono::duration<double>(now-*dji_last_tick_).count() : 0.0;
    dji_last_tick_=now;
    const auto current=dji_axis_->update(now_sec,dt);
    const auto data=motor_control::DjiPositionAxis::pack(current);
    if (!write_frame(motor_control::DjiPositionAxis::command_id,data.data(),data.size())) {
      dji_axis_->stop(); // Subsequent callbacks retry zero, not the old target.
      return;
    }
    if (!dji_axis_->active()) {
      dji_sending_=false;
      dji_last_tick_.reset();
    }
  },callback_group_);
}
