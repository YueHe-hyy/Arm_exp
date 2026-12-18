# ABI changed: rebuild motor_pcan, arm_controller and arm_telemetry together.
uint8 VELOCITY_GRAVITY=1
uint64 enable_sequence
uint8 control_mode
builtin_interfaces/Time stamp
string[3] motor_name
float32[3] joint_angle    # reference position, deg (telemetry; motor Kp is zero)
float32[3] joint_velocity # corrected joint velocity command, deg/s
float32[3] joint_torque  # joint-side gravity feedforward only, N*m
float32[3] motor_kd      # native motor MIT damping units
