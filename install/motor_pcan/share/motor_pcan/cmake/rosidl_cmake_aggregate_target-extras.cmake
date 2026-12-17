# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target motor_pcan::motor_pcan
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${motor_pcan_TARGETS}.
if(motor_pcan_TARGETS AND NOT TARGET motor_pcan::motor_pcan)
  add_library(motor_pcan::motor_pcan INTERFACE IMPORTED)
  set_target_properties(motor_pcan::motor_pcan PROPERTIES
    INTERFACE_LINK_LIBRARIES "${motor_pcan_TARGETS}")
endif()
