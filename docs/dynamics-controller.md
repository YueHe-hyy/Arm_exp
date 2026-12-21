# 启动选择与控制器结构

默认传统控制器：`ARM_CONTROLLER=velocity ./start.sh 1`。
动力学纯力矩控制器：`ARM_CONTROLLER=dynamics ./start.sh 1`。
机械臂选择仍支持原来的 1、2、both。也可使用：

```bash
colcon build --packages-up-to arm_bringup
source install/setup.bash
ros2 launch arm_bringup arms.launch.py arm_id:=1 controller:=dynamics
```

首次升级请一起构建 motor_pcan、arm_controller、arm_telemetry 和新的两个控制器包；控制器和电机节点必须同时支持新增的 PURE_TORQUE 模式。消息字段布局未改变。停止旧节点后再启动。

## 两个控制器包

- `src/arm_pd_controller`：原软件位置 PID、积分分离、速度限幅及变化率限制，输出 MIT 速度阻尼和重力前馈。保留已有 Ki，不把原来的 PID 强制改成没有积分的 PD。
- `src/arm_dynamics_controller`：独立计算惯性矩阵、科氏/离心力矩、重力和加速度 PD，输出完整关节力矩。
- `arm_controller`：原规划、反馈接收、状态切换与 5 ms 控制节拍。FSM 只调用适配文件 `src/control/controller_dispatch.cpp`，没有动力学公式。

两个控制器是独立 ament C++ 库，不增加 ROS 进程或话题。动力学包复用传统包公开的三轴数据类型与重力定义。

## 动力学计算与下发

参考 GitHub 历史提交 `38286b4` 的 `computedTorque`：

```
u = qdd_ref + Kp*(q_ref-q) + Kd*(qd_ref-qd_filtered)
tau = M(q)*u + C(q,qd_filtered) + G(q)
```

M 使用质心线速度和角速度雅可比构造；C 使用 M 对关节角的中心差分和 Christoffel 公式。内部角度用 rad，输入轨迹仍为 deg、deg/s、deg/s²，输出 N·m。没有旧腕部矩阵缩放、未确认的转子惯量项和拟合常数偏置。

`PURE_TORQUE` 模式发送 `joint_torque=tau`、`joint_velocity=0`、`motor_kd=0`。电机层保留原有正负方向和传动耦合的力矩映射；三轴 MIT 的 Kp=0、Kd=0，只使用力矩字段。PD 纠偏已经包含在 tau 中。不再把力矩换算成速度偏置。

平滑接入仍由原 takeover_sec 决定，默认 0.5 s：完整计算力矩乘 0→1 的混合系数；电机层摩擦补偿也使用同一系数，只加一次。普通模式和摩擦标定均保留原来的设置，标定动作始终用传统速度控制器和原 gravity 参数。

传统速度模式保留现有速度/变化率和前馈力矩限幅。纯力矩模式不经过速度限制，也不把完整闭环动力学力矩放入原来的“仅前馈”限幅；最终仍受各电机协议编码范围和电驱内部限制。接收线程、首帧标定、使能会话与超时判断不变。

## 参数与验证

参数仍在 `src/arm_controller/config/arm_controller.yaml` 的 dynamics 下，每臂可在 arm_bringup/config/arm1.yaml 或 arm2.yaml 覆盖。下列为 Dec21 先验约束拟合候选，尚未实机确认：

| 参数 | 大臂 | 小臂 | 腕部 |
|---|---:|---:|---:|
| mass_kg | 0.246127 | 0.352242 | 0.590735 |
| com_along_m | 0.149983 | 0.240000 | 0.033667 |
| com_offset_m | 0.000420 | -0.005204 | -0.005644 |
| inertia_com_kg_m2 | 0.004571 | 0.001000 | 0.000685 |
| Kp (s^-2) | 100 | 144 | 64 |
| Kd (s^-1) | 20 | 24 | 16 |

动力学没有积分；它的 Kd 是加速度纠偏系数，与电机 MIT Kd 无关。动力学参数及 controller_type 在启动时读取，修改后重启。

日志 joint_torque 在传统模式是重力，在动力学模式是完整力矩。电机诊断中历史命名 gravity_feedforward_nm 在纯力矩模式表示映射后的动力学力矩，total_feedforward_nm 为加上摩擦后的力矩；motor_kd 和 velocity_command_native 应为零。旧绘图标题的 velocity PID 参数不代表动力学参数，应同时查看参数快照 controller_type。

本地核心测试覆盖重力一致性、惯性矩阵对称正定、能量关系、纯力矩输出及零速度/零电机增益、接管渐变、标定回退、原 PID 行为及协议零增益编码。Windows 环境没有完整 ROS2 编译或实机验证。
