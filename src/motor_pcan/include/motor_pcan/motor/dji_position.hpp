#pragma once

#include "motor_pcan/motor/DJI_Motor.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <stdexcept>

namespace motor_control {
// M2006/C610, ID 5, on the existing CAN bus. No I/O or global initialization here.
// Protocol and 36:1 conversion follow 2027R1_upper/BSP/Motor/DJI_Motor.{h,c}.
class DjiPositionAxis {
public:
    static constexpr uint32_t feedback_id = 0x205;
    static constexpr uint32_t command_id = 0x1ff;
    struct Settings {
        double position_kp = 0; // output rpm / output deg; must be explicitly tuned
        double speed_kp = 0;    // raw current command / output rpm
        double max_speed_rpm = 10;
        double max_current_raw = 1000; // raw units; reference driver's M2006 ceiling is 8000
        double min_deg = -360;
        double max_deg = 360;
        double feedback_timeout_sec = .1;
    };
    explicit DjiPositionAxis(const Settings& settings) : settings_(settings) {
        if (!std::isfinite(settings.position_kp) || settings.position_kp<=0 ||
            !std::isfinite(settings.speed_kp) || settings.speed_kp<=0 ||
            !std::isfinite(settings.max_speed_rpm) || settings.max_speed_rpm<=0 ||
            !std::isfinite(settings.max_current_raw) || settings.max_current_raw<=0 || settings.max_current_raw>DJI_MOTOR_2006_SPEED_PID_LIMIT ||
            !std::isfinite(settings.min_deg) || !std::isfinite(settings.max_deg) || settings.min_deg>=settings.max_deg ||
            !std::isfinite(settings.feedback_timeout_sec) || settings.feedback_timeout_sec<=0)
            throw std::invalid_argument("invalid M2006 position controller settings");
        DJI_Motor_Init(&motor_,DJI_MOTOR_TYPE_2006,5);
        motor_.PID.PosPID={};
        motor_.PID.SpeedPID={};
        motor_.PID.PosPID.Kp=static_cast<float>(settings.position_kp);
        motor_.PID.PosPID.LimitOutput=static_cast<float>(settings.max_speed_rpm);
        motor_.PID.SpeedPID.Kp=static_cast<float>(settings.speed_kp);
        motor_.PID.SpeedPID.LimitOutput=static_cast<float>(settings.max_current_raw);
        motor_.PID.PosPID.flag.BasePeriodMs=motor_.PID.SpeedPID.flag.BasePeriodMs=10;
    }
    bool receive(uint32_t id, const uint8_t* data, uint8_t length, double now) {
        if (id!=feedback_id || !data || length!=8 || !std::isfinite(now)) return false;
        const uint16_t encoder=(static_cast<uint16_t>(data[0])<<8)|data[1];
        if (encoder>=8192) return false;
        if (feedback_initialized_) {
            // Missed turns cannot be recovered from a single-turn encoder. Latch invalid.
            if (now<last_feedback_ || now-last_feedback_>settings_.feedback_timeout_sec) {
                position_valid_=false;
                stop();
            }
        } else {
            // Software origin only; never move to find a mechanical zero.
            feedback_initialized_=true;
        }
        Process_DJI_Frame(id,false,data,length,&motor_);
        last_feedback_=now;
        return true;
    }
    bool move(double target_deg, double now) {
        if (!ready(now) || !std::isfinite(target_deg) || target_deg<settings_.min_deg || target_deg>settings_.max_deg)
            return false;
        motor_.Motor.PosTar=static_cast<float>(target_deg);
        Pid_ResetState(&motor_.PID.PosPID,motor_.Motor.PosMea);
        Pid_ResetState(&motor_.PID.SpeedPID,motor_.Motor.SpeedMea);
        motor_.Motor.mode=MOTOR_POSITION;
        active_=true;
        return true;
    }
    void stop() {
        active_=false;
        motor_.Motor.mode=MOTOR_IDLE;
        motor_.Motor.CurTar=0;
        Pid_ResetState(&motor_.PID.PosPID,motor_.Motor.PosMea);
        Pid_ResetState(&motor_.PID.SpeedPID,motor_.Motor.SpeedMea);
    }
    int16_t update(double now, double dt) {
        if (!active_ || !ready(now) || !std::isfinite(dt) || dt<=0 || dt>.02) {
            stop();
            return 0;
        }
        const auto ms=static_cast<uint16_t>(std::clamp(std::lround(dt*1000),1L,20L));
        motor_.PID.PosPID.flag.ActualPeriodMs=motor_.PID.SpeedPID.flag.ActualPeriodMs=ms;
        DJIMotor_Control_Update(&motor_);
        const double current=motor_.Motor.CurTar;
        if (!std::isfinite(current)) { stop(); return 0; }
        return static_cast<int16_t>(std::clamp(current,-settings_.max_current_raw,settings_.max_current_raw));
    }
    static std::array<uint8_t,8> pack(int16_t current) {
        std::array<uint8_t,8> data{};
        DJI_PackCurrents(data.data(),current,0,0,0);
        // ID5 is slot 0 of 0x1FF. Slots 6..8 are zero: this node must own the group.
        return data;
    }
    bool ready(double now) const {
        return feedback_initialized_ && position_valid_ && std::isfinite(now) &&
            now>=last_feedback_ && now-last_feedback_<=settings_.feedback_timeout_sec;
    }
    bool active() const { return active_; }
    double position_deg() const { return motor_.Motor.PosMea; }
    double speed_rpm() const { return motor_.Motor.SpeedMea; }
private:
    Settings settings_;
    DJIMotor motor_{};
    bool feedback_initialized_=false;
    bool position_valid_=true;
    bool active_=false;
    double last_feedback_=0;
};
}
