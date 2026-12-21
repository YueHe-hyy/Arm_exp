builtin_interfaces/Time stamp
uint64 enable_sequence
# Axis order: big rad/s, small turn/s, wrist rad/s.
float64[3] velocity_command_native
float64[3] velocity_feedback_native
float64[3] motor_kd
float64[3] gravity_feedforward_nm # PD: gravity; PURE_TORQUE: full dynamics torque before friction
float64[3] modeled_total_torque_nm
float64[3] feedback_torque_nm
float64[3] feedback_age_sec
float64[3] friction_feedforward_nm
float64[3] total_feedforward_nm # transmitted torque field before protocol encoding (dynamics+friction in PURE_TORQUE)
