#include "motor_pcan/ros/motor_node.hpp"

void MotorNode::initialize_auxiliary_timer()
{
  const int period_ms=declare_parameter<int>("auxiliary_control_period_ms",5);
  if (period_ms<2 || period_ms>20)
    throw std::invalid_argument("auxiliary_control_period_ms must be between 2 and 20 ms");
  const bool enabled=declare_parameter<bool>("dji_auxiliary.enabled",true);
  if (enabled) {
    dji_axis_=std::make_unique<DJIMotor>();
    DJI_Motor_Init(dji_axis_.get(),DJI_MOTOR_TYPE_2006,5);
    auto& position=dji_axis_->PID.PosPID;
    auto& speed=dji_axis_->PID.SpeedPID;
    position={}; speed={};
    // Same M2006 position-axis tuning as 2027R1_upper/System/Config.c.
    position.Kp=declare_parameter<double>("dji_auxiliary.position_kp",90.0);
    position.Ki=declare_parameter<double>("dji_auxiliary.position_ki",0.0);
    position.Kd=declare_parameter<double>("dji_auxiliary.position_kd",100.0);
    position.LimitIntegral=declare_parameter<double>("dji_auxiliary.position_integral_limit",0.0);
    position.LimitOutput=declare_parameter<double>("dji_auxiliary.max_speed_rpm",100.0);
    speed.Kp=declare_parameter<double>("dji_auxiliary.speed_kp",90.0);
    speed.Ki=declare_parameter<double>("dji_auxiliary.speed_ki",0.5);
    speed.Kd=declare_parameter<double>("dji_auxiliary.speed_kd",0.002);
    speed.LimitIntegral=declare_parameter<double>("dji_auxiliary.speed_integral_limit",2000.0);
    speed.LimitOutput=declare_parameter<double>("dji_auxiliary.max_current_raw",8000.0);
    position.flag.BasePeriodMs=speed.flag.BasePeriodMs=10;
    position.flag.ActualPeriodMs=speed.flag.ActualPeriodMs=static_cast<uint16_t>(period_ms);
    dji_axis_->Motor.mode=MOTOR_POSITION;
    dji_axis_->Motor.PosTar=0;
    RCLCPP_INFO(get_logger(),"M2006 ID5 startup position target=0 deg; auxiliary period=%d ms",period_ms);
  }
  auxiliary_timer_=create_wall_timer(std::chrono::milliseconds(period_ms),[this] {
    // One callback, both auxiliary motors at 5ms. Locks also serialize PID updates.
    std::scoped_lock lock(dm4310_mutex_,dji_mutex_);

    // Bottom DM4310: its drive runs MIT position control; send current target fields.
    if (dm4310_joint.ctrl_mode==DAMIAO_CTRL_MIT)
      DamiaoMotor_Transmit(&dm4310_joint);

    // M2006 ID5: the host runs position -> speed -> current each callback.
    if (!dji_axis_) return;
    // PID uses the configured 5ms period; no receive timestamp or elapsed-time wrapper.
    DJIMotor_Control_Update(dji_axis_.get());
    DJI_Can_Set(DJI_CAN_MOTOR_GROUP_5_8,
        [](void* context,uint16_t id,const uint8_t* data,uint8_t length) {
          return static_cast<MotorNode*>(context)->write_frame(id,data,length);
        },this,static_cast<int16_t>(dji_axis_->Motor.CurTar),0,0,0);
  },callback_group_);
}
