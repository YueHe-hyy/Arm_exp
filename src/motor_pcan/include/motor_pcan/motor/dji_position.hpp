#pragma once
#include "motor_pcan/motor/DJI_Motor.h"
#include <stdexcept>
#include <initializer_list>

namespace motor_control {
// Configuration only; receive/control/send use the reference C driver directly.
struct DjiPositionSettings {
    static constexpr uint32_t feedback_id=0x205, command_id=0x1ff;
    // 2027R1_upper/System/Config.c: M2006 wrist/suction position axis.
    double position_kp = 90, position_ki = 0, position_kd = 100;
    double position_integral_limit = 0;
    double speed_kp = 90, speed_ki = .5, speed_kd = .002;
    double speed_integral_limit = 2000;
    double max_speed_rpm = 100;
    double max_current_raw = 8000; // raw units, not amperes
    double min_deg = -360;
    double max_deg = 360;
    double feedback_timeout_sec = .1;
    void configure(DJIMotor& motor,uint16_t period_ms) const {
        if (position_kp<=0 ||
            speed_kp<=0 ||
            max_speed_rpm<=0 ||
            max_current_raw<=0 || max_current_raw>DJI_MOTOR_2006_SPEED_PID_LIMIT ||
            min_deg>=max_deg ||
            min_deg>0 || max_deg<0 ||
            feedback_timeout_sec<=0)
            throw std::invalid_argument("invalid M2006 position controller settings");
        for (double value : {position_ki,position_kd,position_integral_limit,
                             speed_ki,speed_kd,speed_integral_limit})
            if (value<0) throw std::invalid_argument("invalid DJI PID parameter");
        DJI_Motor_Init(&motor,DJI_MOTOR_TYPE_2006,5);
        motor.PID.PosPID={};
        motor.PID.SpeedPID={};
        motor.PID.PosPID.Kp=static_cast<float>(position_kp);
        motor.PID.PosPID.Ki=static_cast<float>(position_ki);
        motor.PID.PosPID.Kd=static_cast<float>(position_kd);
        motor.PID.PosPID.LimitIntegral=static_cast<float>(position_integral_limit);
        motor.PID.PosPID.LimitOutput=static_cast<float>(max_speed_rpm);
        motor.PID.SpeedPID.Kp=static_cast<float>(speed_kp);
        motor.PID.SpeedPID.Ki=static_cast<float>(speed_ki);
        motor.PID.SpeedPID.Kd=static_cast<float>(speed_kd);
        motor.PID.SpeedPID.LimitIntegral=static_cast<float>(speed_integral_limit);
        motor.PID.SpeedPID.LimitOutput=static_cast<float>(max_current_raw);
        motor.PID.PosPID.flag.BasePeriodMs=motor.PID.SpeedPID.flag.BasePeriodMs=10;
        // Startup position mode has a fixed software target of 0; no homing move
        // and no copying measured position into the target.
        motor.Motor.mode=MOTOR_POSITION;
        motor.PID.PosPID.flag.ActualPeriodMs=motor.PID.SpeedPID.flag.ActualPeriodMs=period_ms;
    }
};
}
