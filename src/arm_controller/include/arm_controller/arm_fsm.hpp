#pragma once

#include "arm_controller/control_math.hpp"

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
enum class Mode { WaitFeedback, Hold, MovingJoint, MovingCartesian, Fault, Count };
enum class Event { Tick, MoveJoint, MoveCartesian, Idle, ResetFault };

struct MotionTargets
{
    Joints joint_position;
    double joint_duration;
    Target cartesian;
};

struct BigJointStartupCompensation
{
    double torque_nm = 0.0;
    double max_duration_sec = 0.20;
    double ramp_duration_sec = 0.04;
    double movement_threshold_deg = 0.20;
};

struct WristHoldIntegral
{
    double ki_nm_per_deg_sec = 0.0;
    double max_torque_nm = 0.10;
    double error_deadband_deg = 0.5;
    double settle_speed_deg_s = 6.0;
    double tail_duration_sec = 0.15;
};

struct Settings
{
    MotionTargets targets;
    double dt;
    Joints kp;
    Joints kd;
    JointLimits joint_limits;
    double feedback_timeout; // 秒，仅由看门狗检查。
    Joints motion_torque_feedforward_nm = Joints::Zero();
    Joints friction_compensation_nm = Joints::Zero();
    BigJointStartupCompensation big_joint_startup;
    double small_friction_deadband_deg_s = 0.0;
    double big_friction_deadband_deg_s = 0.0;
    SmallMotorInertia small_motor_inertia{};
    double wrist_friction_deadband_deg_s = 0.0;
    WristHoldIntegral wrist_hold_integral{};
};

// 状态提出切换请求。进入 Hold 时，转换请求同时携带保持位置。
struct Transition
{
    Mode next;
    std::optional<Joints> hold_position = std::nullopt;
    bool preserve_wrist_integral = false;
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
    virtual bool inTrajectoryTail(const StateInput&) const { return false; }
    virtual void addTorqueCompensation(Joints&, const StateInput&) {}
};

struct RequestResult
{
    bool success;
    std::string message;
};

struct ControlOutput
{
    Joints torque;
    Reference reference;
    WristTorqueBreakdown wrist_breakdown;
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
    Mode mode() const { return mode_; }
    // 获取当前故障原因。离开故障状态时清空。
    const std::string& faultReason() const { return fault_reason_; }
    const Joints& kp() const { return settings_.kp; }
    const Joints& kd() const { return settings_.kd; }
    // 运行时更新可调控制参数（增益、前馈、摩擦），供 ros2 param set 实时调参。
    void setTuning(const Joints& kp, const Joints& kd,
                   const Joints& motion_torque_feedforward_nm,
                   const Joints& friction_compensation_nm,
                   double small_friction_deadband_deg_s,
                   double big_friction_deadband_deg_s,
                   double wrist_friction_deadband_deg_s)
    {
        settings_.kp = kp;
        settings_.kd = kd;
        settings_.motion_torque_feedforward_nm = motion_torque_feedforward_nm;
        settings_.friction_compensation_nm = friction_compensation_nm;
        settings_.small_friction_deadband_deg_s = small_friction_deadband_deg_s;
        settings_.big_friction_deadband_deg_s = big_friction_deadband_deg_s;
        settings_.wrist_friction_deadband_deg_s = wrist_friction_deadband_deg_s;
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
    void resetWristIntegral();
    double wristIntegralTorque(const StateInput& input, const Reference& reference);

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
    double wrist_integral_nm_ = 0.0;
    std::optional<TimePoint> last_wrist_integral_sample_;
    // 当前状态。启动后先等待关节反馈。
    Mode mode_ = Mode::WaitFeedback;
    // 本次进入故障状态的原因。
    std::string fault_reason_;
    // 按 Mode 的枚举值索引并持有各状态对象，Count 用来确定数组长度。
    std::array<std::unique_ptr<State>, static_cast<std::size_t>(Mode::Count)> states_;
};

const char* modeName(Mode mode);
}
