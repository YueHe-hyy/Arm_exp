#include "motor_pcan/ros/motor_node.hpp"

#include <exception>
#include <memory>

/**
 * @brief 初始化 ROS 2 并运行机械臂三关节电机节点。
 * @param argc 命令行参数数量。
 * @param argv 命令行参数数组。
 *
 * @return 程序退出码。
 *     - <em>0</em> 节点正常退出。
 *     - <em>1</em> 节点构造或运行时发生异常。
 */
int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  int result = 0;
  try {
    rclcpp::spin(std::make_shared<MotorNode>());
  } catch (const std::exception &error) {
    RCLCPP_ERROR(rclcpp::get_logger("motor_node"), "%s", error.what());
    result = 1;
  }
  rclcpp::shutdown();
  return result;
}
