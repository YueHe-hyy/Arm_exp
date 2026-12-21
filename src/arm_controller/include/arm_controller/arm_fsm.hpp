#pragma once

#include "arm_controller/control_math.hpp"
#include "arm_controller/position_pid.hpp"

#include <array>
#include <chrono>
#include <memory>
#include <optional>
#include <string>

namespace arm_controller
{
using Clock = std::chrono::steady_clock;
using TimePoint = Clock::time_point;
// Mode 表示当前状态，Event 表示一次控制节拍或服务请求。
enum class Mode { WaitFeedback, Hold, MovingJoint, MovingCartesian, Fault, FrictionCalibration, Count };
enum class Event { Tick, MoveJoint, MoveCartesian, Idle, ResetFault, CalibrateFriction };

struct MotionTargets
{
    Joints joint_position;
    double joint_duration;
    Target cartesian;
    int calibration_axis = 2;
    double calibration_end_deg = 30.0;
    double calibration_speed_deg_s = 3.0;
    double calibration_ramp_sec = 1.0;
};

struct Settings
{
    MotionTargets targets;
    double dt = 0.005;
    Joints kp{2.0, 2.0, 2.0}; // position error deg -> velocity deg/s; s^-1
    Joints ki{0.0, 0.0, 0.0}; // R1-style integral increment at the 10 ms base period
    Joints position_kd{0.0, 0.0, 0.0}; // software derivative, distinct from MIT Kd
    Joints derivative_filter_alpha{0.2, 0.2, 0.2};
    Joints integral_limit_deg_s{5.0, 5.0, 5.0};
    Joints integral_separation_deg{10.0, 10.0, 10.0};
    Joints kd{1.0, 1.0, 0.2}; // motor-native MIT velocity gains, not old computed-torque Kd
    JointLimits joint_limits;
    double feedback_timeout = 0.10;
    Joints max_velocity_deg_s{60.0, 60.0, 90.0};
    Joints max_acceleration_deg_s2{120.0, 120.0, 180.0};
    Joints max_tracking_error_deg{30.0, 30.0, 45.0};
    double takeover_sec = 0.5;
    GravityModel gravity;
    bool use_dynamics = false;
    DynamicsModel dynamics;
    Joints dynamics_kp{100.0,144.0,64.0}; // acceleration feedback s^-2
    Joints dynamics_kd{20.0,24.0,16.0}; // acceleration feedback s^-1
    double dynamics_velocity_filter_alpha = 0.2;
    Joints mapping_slopes{56.3204005006258,-283.757338551859,-54.608999563128};
    double mapping_coupling = 0.7948;
};

// 状态提出切换请求。进入 Hold 时，转换请求同时携带保持位置。
struct Transition
{
    Mode next;
    std::optional<Joints> hold_position = std::nullopt;
};

// 状态机为本次事件提供最新反馈、控制参数和时间。
struct StateInput
{
    const Joints& joint_position; // 实测关节位置，度。
    const Joints& joint_velocity; // 实测关节速度，度/秒。
    const Settings& settings;
    bool feedback_within_limits; // 最近一帧的位置在限位内，且未被看门狗判为超时。
    std::chrono::nanoseconds trajectory_elapsed; // 由反馈消息时间戳计算。
    std::optional<Reference> motion_start = std::nullopt; // 运动中重规划时承接的参考点。
    TimePoint feedback_received_at{}; // 本机单调时钟，用于限制补偿的持续时间。
};

// 各状态判断转换条件，并在控制周期给出关节参考值。
class State
{
public:
    virtual ~State() = default;
    virtual std::optional<Transition> checkTransitions(Event, const StateInput&) const = 0;
    // 退出旧状态前准备新状态，例如规划轨迹。准备失败时保留旧状态。
    virtual void prepare(const StateInput&) {}
    virtual void enter(const Transition&, const StateInput&) {}
    virtual void exit() {}
    // 返回空值时，本周期不生成力矩命令。
    virtual std::optional<Reference> run(const StateInput&) const = 0;
};

struct RequestResult
{
    bool success;
    std::string message;
};

struct ControlOutput
{
    Joints torque; // joint-side gravity feedforward only
    Joints velocity; // corrected, limited velocity command in deg/s
    Joints damping; // motor-native MIT Kd
    Reference reference;
    double friction_scale = 0.0; // share the gravity/velocity takeover blend
};

// 统一管理各状态、最新反馈、关节限位和力矩输出。
class ArmFsm
{
public:
    // 保存控制参数，创建各状态对象并进入初始状态。
    explicit ArmFsm(Settings settings);
    // 更新反馈与对齐节拍，收到越界位置就进入故障状态。
    void receive(const Joints& position, const Joints& velocity,
                 std::chrono::nanoseconds stamp, TimePoint received_at);
    // 由独立定时器检查反馈是否中断。
    void checkFeedbackTimeout(TimePoint now);
    // 处理服务事件，返回请求是否成功及对应说明。
    RequestResult request(Event event, const MotionTargets* targets = nullptr);
    // 返回该节拍的力矩和用于计算它的参考值，空值表示没有力矩命令。
    std::optional<ControlOutput> step();
    // 查询当前状态。
    void restartFeedbackSession()
    {
        transition({Mode::WaitFeedback}, makeStateInput());
        feedback_stamp_.reset();
        last_feedback_received_at_.reset();
        feedback_within_limits_=false;
    }
    Mode mode() const { return mode_; }
    // 获取当前故障原因。离开故障状态时清空。
    const std::string& faultReason() const { return fault_reason_; }
    const Joints& kp() const { return settings_.kp; }
    const Joints& kd() const { return settings_.kd; }
    void setTuning(const Joints& position_gain, const Joints& motor_damping)
    {
        if (settings_.kp != position_gain || settings_.kd != motor_damping)
            for (auto& pid : position_pid_) pid.reset();
        settings_.kp = position_gain; settings_.kd = motor_damping;
    }

private:
    // 组装本次事件所需的数据和反馈限位状态。
    StateInput makeStateInput() const;
    // 根据 mode_ 取得当前状态对象。
    State& current();
    // 准备目标状态，成功后依次退出旧状态、更新 mode_、进入新状态。
    void transition(const Transition& target, const StateInput& input);
    // 记录故障原因并切换到故障状态。已在故障状态时保留原原因。
    void fault(const std::string& reason);


    // 启动时传入的控制配置。
    Settings settings_;
    // 分别保存最近收到的关节位置和速度。
    Joints joint_position_ = Joints::Zero();
    Joints joint_velocity_ = Joints::Zero();
    bool feedback_within_limits_ = false;
    std::optional<TimePoint> last_feedback_received_at_;
    // 最近一帧的对齐节拍。空值表示尚未收到反馈。
    std::optional<std::chrono::nanoseconds> feedback_stamp_;
    std::optional<std::chrono::nanoseconds> trajectory_start_stamp_;
    Joints last_velocity_command_ = Joints::Zero();
    Joints dynamics_filtered_velocity_ = Joints::Zero();
    std::array<PositionPid,3> position_pid_;
    std::optional<TimePoint> last_output_at_;
    std::optional<TimePoint> takeover_started_at_;
    // 当前状态。启动后先等待关节反馈。
    Mode mode_ = Mode::WaitFeedback;
    // 本次进入故障状态的原因。
    std::string fault_reason_;
    // 按 Mode 的枚举值索引并持有各状态对象，Count 用来确定数组长度。
    std::array<std::unique_ptr<State>, static_cast<std::size_t>(Mode::Count)> states_;
};

const char* modeName(Mode mode);
}
