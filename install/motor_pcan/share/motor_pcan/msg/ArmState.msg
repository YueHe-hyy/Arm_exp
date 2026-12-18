# 关节顺序：达妙大臂、高擎小臂、AK40-10 腕部。位置为度，速度为度/秒。
builtin_interfaces/Time stamp
float32[3] joint_angle
float32[3] joint_velocity

# Increments on every explicit enable; controller must recapture HOLD.
uint64 enable_sequence
