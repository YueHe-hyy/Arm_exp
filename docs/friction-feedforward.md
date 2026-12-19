# 小臂与腕部摩擦前馈

普通关节和笛卡尔运动使用电机输出轴侧库仑补偿，小臂 0.52 N·m、腕部 0.05 N·m；大臂默认关闭。
补偿量级来源于 2026-12-19 正反向扫描，未增加粘性项或零速静摩擦项。

## 实际下发

```
v_ref_motor = Mapping.velocity(trajectory_reference_joint_velocity)
tau_f_target = takeover_blend * Tc * tanh(v_ref_motor / velocity_smoothing_native)
tau_f = rate_limit(tau_f_target)
tau_ff = clamp(tau_gravity_motor + tau_f, -motor_limit, motor_limit)
tau_motor = Kd * (v_cmd_motor - v_feedback_motor) + tau_ff
```

驱动仅限制重力与摩擦前馈之和；速度指令只受电机速度上限约束，不再为了限制估算总力矩而压低速度。
配置 torque_limit 表示前馈限幅：大臂±6、小臂±3、腕部±3 N·m。叠加电机内部速度阻尼后，总力矩可以超过这些值，仍受电机自身限制。
摩擦方向来自未加 PID 纠偏的轨迹参考速度，避免静止时编码器噪声或位置误差使方向反复切换。
小臂参考电机速度为 (qd2 + 0.7948*qd1) / small_deg_per_turn；腕部为 qd3 / wrist_deg_per_rad。
因此只动大臂时，小臂电机如需联动也有对应摩擦补偿。保持状态参考速度为零时，补偿按变化率退出，稳态为零。
该版本主要改善运动中的摩擦负担，不保证消除最后一段静止到位误差。

## 配置与开关

src/motor_pcan/config/motor.yaml（motor_node.ros__parameters）：

```yaml
friction_compensation:
  small: {enabled: true, coulomb_nm: 0.52, velocity_smoothing_native: 0.002, max_torque_nm: 0.52, slew_rate_nm_s: 5.2}
  wrist: {enabled: true, coulomb_nm: 0.05, velocity_smoothing_native: 0.01, max_torque_nm: 0.05, slew_rate_nm_s: 0.5}
```

- coulomb_nm、max_torque_nm：电机输出轴 N·m；前者是补偿平台幅值，后者是独立限幅。
- velocity_smoothing_native：小臂 turn/s，腕部 rad/s。速度为该值时，目标补偿为平台的约 76%。
- slew_rate_nm_s：N·m/s，从零到平台约 0.1 秒，换向约 0.2 秒；dt 最大按 20ms 积分，避免通信间隔后跳变。
- 重力、速度和摩擦共用控制器接管比例；首次命令 dt=0，不会直接施加整个平台补偿。
- max_torque_nm 不得超过该轴 motor torque_limit，coulomb_nm 不得超过 max_torque_nm。
- 改为 enabled: false 可关闭对应轴；驱动参数启动时读取，修改 YAML 后重启 motor_node，在线修改会被现有参数保护拒绝。
- FRICTION_CALIBRATION 模式通过 command.friction_allowed=false 立即清零并旁路三轴摩擦前馈，避免影响再辨识。
- 失能、新的使能会话、底层手动零力矩标定会清除补偿历史。

## 日志

MotorControlState 和 motor_control.csv 新增：

- *_friction_feedforward_nm：总前馈限幅后实际保留的摩擦贡献。
- *_total_feedforward_nm：实际写入力矩前馈字段的重力与摩擦之和。

*_gravity_feedforward_nm 继续只记录重力；*_modeled_total_torque_nm 包含阻尼、重力和摩擦。
接近前馈力矩限制时，实际摩擦贡献可能小于配置值。

## 构建与验证

ArmCommand 和 MotorControlState 消息已增加字段，必须一起重新构建 motor_pcan、arm_controller、arm_telemetry，并重启三个节点。旧 install 目录和运行进程不会自动更新。

```bash
source /opt/ros/humble/setup.bash
colcon --log-base log_velocity build --build-base build_velocity --install-base install_velocity --packages-select motor_pcan arm_controller arm_telemetry
source install_velocity/setup.bash
bash tests/run_control_checks.sh
```

在新的质心配置基础上比较普通运动正反向 3、6、10°/s 的跟踪误差、换向、到位误差和新增力矩字段。独立 calibrate_friction 模式用于无摩擦前馈的再辨识，不用于评价开启补偿后的效果。

本次已在 Windows 运行控制核心及传动检查，覆盖联动方向、补偿幅值、接管、换向变化率、静止退出、标定旁路及配置校验；CSV 记录检查通过。完整 ROS2 构建与真机验证仍需在 Linux 上执行。
