#include "arm_controller/arm_controller.hpp"

#include "rclcpp/rclcpp.hpp"

int main(int argc, char *argv[])
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<ArmController>();
    // Control/FSM/services run here; feedback subscription has its own executor thread.
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}
