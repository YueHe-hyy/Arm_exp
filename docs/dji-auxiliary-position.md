# M2006辅助位置轴与底座共用5ms定时器

最新要求：M2006、ID5、can0，启动目标固定0°，上电就处于位置模式；move才更改位置目标，到达后继续保持。底座DM4310与大疆都使用5ms（200Hz）周期。该行为替代以前“不创建、不发送”的预接入版本。

## 启动与move

motor_node启动时按配置初始化M2006对象，设置MOTOR_POSITION、PosTar=0。没有寻零运动，也不读取当前位置来设置目标。M2006累计位置仍按参考驱动从第一帧编码器建立软件0；正常位置、速度反馈持续参与PID，不等于绝对式机械零位。

第一帧有效反馈前仅发送零电流，不用无效反馈计算PID；收到反馈后持续保持目标0。move更新目标，单位为M2006减速箱输出轴deg：

```bash
ros2 service call /motor_node/dji/move motor_pcan/srv/DjiMove '{target_deg: 30.0}'
ros2 service call /motor_node/dji/move motor_pcan/srv/DjiMove '{target_deg: 0.0}'
```

仅暴露move服务，没有额外的初始化、使能、回零或stop服务。整臂disable会清零并退出大疆位置控制；正常反馈不会悄悄重新启动已失能的电机。可用配置dji_auxiliary.enabled=false禁用该电机。按用户要求，大疆不再使用额外的接收时间或多圈位置失效锁存；反馈丢失按参考C驱动的反馈计数逻辑处理。

## timer.cpp直接发送

src/motor_pcan/src/ros/timer.cpp建立一个create_wall_timer回调，直接执行：

1. 底座DM4310处于MIT模式时，发送其当前位置目标与增益。
2. M2006调用参考C驱动的软件位置、速度串级计算，再发送0x1FF电流帧。

已移除auxiliary_timer_tick、dm4310_transmit、dji_transmit的中间转调。两个辅助轴同处一个回调，以互斥锁防止重叠控制。主控不再为底座和大疆分别建立10ms、2ms定时器。

公共周期配置：motor.yaml中的auxiliary_control_period_ms=5。旧dm4310_joint.transmit_period_ms配置已移除，避免出现两个周期入口。使能/失能即时命令仍不受普通周期延迟。

## PID来源及单位

底层DJI_Motor.h/.c从本地参考2027R1_upper/BSP/Motor移植；PID数值使用System/Config.c中M2006腕部/吸盘位置轴：

| 环 | Kp | Ki | Kd | 输出限制 | 积分限制 |
|---|---:|---:|---:|---:|---:|
| 位置 | 90 | 0 | 100 | ±100输出轴rpm | 0 |
| 速度 | 90 | 0.5 | 0.002 | ±8000原始电流单位 | ±2000原始电流单位 |

PID基准周期10ms，按实际5ms周期通过Pid_Regulate_Auto换算I/D。这里是大疆电机专用串级PID，不使用三轴arm_controller的PID参数或10°积分分离。参数来自参考工程，尚未在当前机械负载上验证。

motor.yaml的dji_auxiliary.*可分别配置位置/速度Kp、Ki、Kd及积分、速度、电流限制；启动时读取，修改后需重启。move接口不再检查目标角度行程，目标仍为相对启动0位的角度，M2006减速比36。

控制帧0x1FF，第一个16位槽为ID5，其他ID6～8槽填0；反馈0x205。若以后同组还有其他大疆电机，必须统一收集后打包，不能两个发送者分别清零其他槽。

## 构建与验证

```bash
source /opt/ros/humble/setup.bash
colcon --log-base log_velocity build --build-base build_velocity --install-base install_velocity --packages-select motor_pcan arm_controller arm_telemetry
source install_velocity/setup.bash
bash tests/run_control_checks.sh
```

原生检查覆盖：启动零目标、等待反馈时零电流、未调用move时扰动回位、move改变目标、反馈过零、限幅、5ms周期积分换算、失能后不因反馈自动恢复。完整ROS2构建及真机验证仍需在Linux执行。

实现简化：节点直接持有参考C驱动的DJIMotor结构体。接收处直接调用Process_DJI_Frame，不再经DjiPositionAxis::receive，也不转换time_since_epoch秒数。timer.cpp直接初始化DJIMotor/PID字段并调用DJIMotor_Control_Update、DJI_Can_Set，dji_position.hpp及其配置类已删除。大疆接收分支只解析帧，不记录时间、不额外比较计数。PID按定时器配置周期计算；原参考驱动在连续1000次控制计算无新反馈后将电流置零（5ms周期下约5秒），反馈恢复后可继续原模式/目标。其他三轴的100ms运动反馈看门狗不变。

大疆发送按参考方式持续周期运行：MOTOR_IDLE由原驱动计算为零电流，并继续周期打包发送。已删除dji_sending_、dji_stop_locked、单次零电流后停发、发送失败时额外切换模式、move/失能时额外重置PID历史，以及节点层的PID参数合法性检查。move仅写目标和MOTOR_POSITION；整体失能仅将大疆置为MOTOR_IDLE，下一辅助周期发送零电流。原驱动的PID限幅、反馈计数检查、协议打包仍保留；通用CAN写失败上报和整机保护仍由公共代码负责。
