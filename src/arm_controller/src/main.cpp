#include "arm_controller/arm_controller.hpp"

#include "rclcpp/rclcpp.hpp"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ArmController>();
    // 单线程执行器串行处理反馈、服务和控制定时器回调。
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
