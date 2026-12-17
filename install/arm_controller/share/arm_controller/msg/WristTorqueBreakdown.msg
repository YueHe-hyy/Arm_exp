# 与同一控制拍的 JointReference 使用相同的反馈时间戳。
builtin_interfaces/Time stamp
# 单位均为关节侧 N·m；u = 规划加速度 + 三轴 PD 纠偏加速度。
float64 m31_u1
float64 m32_u2
float64 m33_u3
float64 coriolis
float64 gravity
# 控制器内部其他项：阻尼、运动前馈、摩擦补偿。
float64 other_compensation
float64 before_controller_limit
float64 after_controller_limit
# 状态机附加补偿（含腕部积分）；最终控制器命令，驱动层可能再次限幅。
float64 fsm_compensation
float64 controller_command
