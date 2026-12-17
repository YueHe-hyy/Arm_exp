# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target arm_controller::arm_controller
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${arm_controller_TARGETS}.
if(arm_controller_TARGETS AND NOT TARGET arm_controller::arm_controller)
  add_library(arm_controller::arm_controller INTERFACE IMPORTED)
  set_target_properties(arm_controller::arm_controller PROPERTIES
    INTERFACE_LINK_LIBRARIES "${arm_controller_TARGETS}")
endif()
