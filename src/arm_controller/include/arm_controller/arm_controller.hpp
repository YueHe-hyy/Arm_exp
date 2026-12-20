#pragma once

#include "arm_controller/arm_fsm.hpp"
#include "arm_controller/msg/joint_reference.hpp"
#include "arm_controller/msg/motion_event.hpp"
#include "arm_controller/msg/wrist_torque_breakdown.hpp"

#include "motor_pcan/msg/arm_command.hpp"
#include "motor_pcan/msg/arm_state.hpp"
#include "motor_pcan/msg/axis_feedback.hpp"
#include <mutex>
#include <array>
#include <optional>
#include <thread>
#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"

#include <cstdint>

// ROS 适配层负责话题、服务、控制定时器和驱动失能请求。
class ArmController : public rclcpp::Node
{
public:
    ArmController();
    ~ArmController() override;

private:
    using Trigger = std_srvs::srv::Trigger;
    using Mode = arm_controller::Mode;
    using TimePoint = arm_controller::TimePoint;

    arm_controller::Settings readSettings();
    arm_controller::MotionTargets readMotionTargets() const;
    void onRobotState(const motor_pcan::msg::ArmState& message);
    void onAxisFeedback(const motor_pcan::msg::AxisFeedback& message);
    void onControlTick();
    void onRequest(arm_controller::Event event, Trigger::Response& response);
    void onFeedbackWatchdog();
    rcl_interfaces::msg::SetParametersResult onParameterChange(
        const std::vector<rclcpp::Parameter>& params);
    void reportTransition(Mode previous, std::optional<arm_controller::Event> accepted_request = std::nullopt);
    void publishMotionEvent(Mode mode, const char* event, const rclcpp::Time& stamp);
    void requestDisable(TimePoint now);

    arm_controller::ArmFsm fsm_;
    rclcpp::Subscription<motor_pcan::msg::AxisFeedback>::SharedPtr state_subscriber_;
    rclcpp::CallbackGroup::SharedPtr feedback_group_;
    std::unique_ptr<rclcpp::executors::SingleThreadedExecutor> feedback_executor_;
    std::thread feedback_thread_;
    rclcpp::TimerBase::SharedPtr control_timer_;
    rclcpp::Publisher<motor_pcan::msg::ArmState>::SharedPtr state_publisher_;
    std::mutex feedback_mutex_;
    std::array<std::optional<motor_pcan::msg::AxisFeedback>,3> axis_feedback_{};
    std::optional<uint64_t> cached_sequence_;
    std::optional<int64_t> feedback_epoch_ns_;
    int64_t control_period_ns_{};
    double axis_feedback_timeout_{};
    rclcpp::Publisher<motor_pcan::msg::ArmCommand>::SharedPtr command_publisher_;
    rclcpp::Publisher<arm_controller::msg::JointReference>::SharedPtr reference_publisher_;
    rclcpp::Publisher<arm_controller::msg::MotionEvent>::SharedPtr motion_event_publisher_;
    rclcpp::Publisher<arm_controller::msg::WristTorqueBreakdown>::SharedPtr wrist_breakdown_publisher_;
    rclcpp::Service<Trigger>::SharedPtr move_cartesian_service_;
    rclcpp::Service<Trigger>::SharedPtr move_joint_service_;
    rclcpp::Service<Trigger>::SharedPtr calibration_service_;
    rclcpp::Service<Trigger>::SharedPtr idle_service_;
    rclcpp::Service<Trigger>::SharedPtr reset_fault_service_;
    rclcpp::Client<Trigger>::SharedPtr disable_client_;
    rclcpp::TimerBase::SharedPtr feedback_watchdog_timer_;
    rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_callback_;
    // 记录驱动失能应答、在途请求和下一次重试时间。
    std::optional<uint64_t> enable_sequence_;
    bool disable_acknowledged_ = false;
    std::optional<std::int64_t> disable_request_id_;
    TimePoint next_disable_attempt_{};
};
