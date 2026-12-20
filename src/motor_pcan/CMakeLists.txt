cmake_minimum_required(VERSION 3.16)
project(motor_pcan C CXX)

find_package(ament_cmake REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_srvs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/AxisFeedback.msg"
  "msg/MotorControlState.msg" "msg/MitCommand.msg" "msg/MotorState.msg" "msg/ArmCommand.msg" "msg/ArmState.msg"
  "srv/Dm4310Move.srv" "srv/DjiMove.srv"
  DEPENDENCIES builtin_interfaces)
rosidl_get_typesupport_target(cpp_typesupport ${PROJECT_NAME} rosidl_typesupport_cpp)

add_executable(motor_node src/main.cpp src/ros/motor_node.cpp src/ros/dji_auxiliary.cpp src/ros/timer.cpp src/can/pcan_transport.cpp
  src/motor/DM_Motor.c src/motor/HTDW_Motor.c src/motor/AK_Motor.c
  src/motor/PID.c src/motor/DJI_Motor.c)
target_compile_features(motor_node PRIVATE c_std_11 cxx_std_17)
target_compile_options(motor_node PRIVATE -Wall -Wextra)
target_include_directories(motor_node PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
ament_target_dependencies(motor_node rclcpp std_srvs)
target_link_libraries(motor_node "${cpp_typesupport}" m)
install(TARGETS motor_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config launch DESTINATION share/${PROJECT_NAME})
ament_export_dependencies(rosidl_default_runtime)
ament_package()
