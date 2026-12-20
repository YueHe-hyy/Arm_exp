#include "motor_pcan/ros/motor_node.hpp"

void MotorNode::initialize_auxiliary_timer()
{
  const int period_ms=declare_parameter<int>("auxiliary_control_period_ms",10);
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
    position.flag.ActualPeriodMs=speed.flag.ActualPeriodMs=1;
    dji_axis_->Motor.mode=MOTOR_POSITION;
    dji_axis_->Motor.PosTar=0;
    RCLCPP_INFO(get_logger(),"M2006 ID5 startup position target=0 deg; control thread period=1 ms");
  }
  auxiliary_timer_=create_wall_timer(std::chrono::milliseconds(period_ms),[this] {
    std::lock_guard<std::mutex> lock(dm4310_mutex_);
    if (dm4310_joint.ctrl_mode==DAMIAO_CTRL_MIT)
      DamiaoMotor_Transmit(&dm4310_joint);
  },callback_group_);
}

void MotorNode::run_dji_control()
{
  auto next=std::chrono::steady_clock::now();
  while (receiving_) {
    int16_t current;
    {
      std::lock_guard<std::mutex> lock(dji_mutex_);
      DJIMotor_Control_Update(dji_axis_.get());
      current=static_cast<int16_t>(dji_axis_->Motor.CurTar);
    }
    // Send outside the feedback lock; ROS only updates the target/mode.
    DJI_Can_Set(DJI_CAN_MOTOR_GROUP_5_8,
        [](void* context,uint16_t id,const uint8_t* data,uint8_t length) {
          return static_cast<MotorNode*>(context)->write_frame(id,data,length);
        },this,current,0,0,0);
    next+=std::chrono::milliseconds(1);
    const auto now=std::chrono::steady_clock::now();
    if (next<=now) next=now+std::chrono::milliseconds(1); // No catch-up burst.
    std::this_thread::sleep_until(next);
  }
  DJI_Can_Set(DJI_CAN_MOTOR_GROUP_5_8,
      [](void* context,uint16_t id,const uint8_t* data,uint8_t length) {
        return static_cast<MotorNode*>(context)->write_frame(id,data,length);
      },this,0,0,0,0);
}
