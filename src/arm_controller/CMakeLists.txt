cmake_minimum_required(VERSION 3.8)
project(arm_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra)
endif()

find_package(ament_cmake REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(arm_pd_controller REQUIRED)
find_package(arm_dynamics_controller REQUIRED)
find_package(motor_pcan REQUIRED)
find_package(std_srvs REQUIRED)

set(dependencies
  rclcpp
  rcl_interfaces
  motor_pcan
  std_srvs
)

rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/JointReference.msg"
  "msg/WristTorqueBreakdown.msg"
  "msg/MotionEvent.msg"
  DEPENDENCIES builtin_interfaces)
rosidl_get_typesupport_target(cpp_typesupport ${PROJECT_NAME} rosidl_typesupport_cpp)

# 控制核心只依赖 Eigen，由 ROS 节点链接。
add_library(arm_control_core STATIC
  src/fsm/arm_fsm.cpp
  src/control/control_math.cpp
  src/control/controller_dispatch.cpp
  src/fsm/states/moving_state.cpp
  src/fsm/states/wait_feedback/state.cpp
  src/fsm/states/hold/state.cpp
  src/fsm/states/moving_joint/state.cpp
  src/fsm/states/moving_cartesian/state.cpp
  src/fsm/states/fault/state.cpp
  src/fsm/states/friction_calibration/state.cpp
)
target_compile_features(arm_control_core PUBLIC cxx_std_17)
target_include_directories(arm_control_core PUBLIC include)
target_link_libraries(arm_control_core PUBLIC Eigen3::Eigen arm_pd_controller::arm_pd_controller arm_dynamics_controller::arm_dynamics_controller)

add_executable(arm_controller_node src/main.cpp src/ros/controller_node.cpp)
ament_target_dependencies(arm_controller_node ${dependencies})
target_link_libraries(arm_controller_node arm_control_core "${cpp_typesupport}")

install(TARGETS arm_controller_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY config launch DESTINATION share/${PROJECT_NAME})

ament_export_dependencies(rosidl_default_runtime)
ament_package()
