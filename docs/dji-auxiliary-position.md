# M2006 辅助位置轴（预接入，不初始化）

本次接入同一 can0 上的 M2006、ID5。对外仅一个服务 `/motor_node/dji/move`，逻辑参考底座 DM4310：服务更新位置目标，后续周期执行位置保持；不加入三轴规划与重力/摩擦补偿。

按用户要求，当前没有创建大疆电机对象，也没有启动初始化或寻零过程。`dji_axis_` 是空指针，没有工厂调用、初始化服务或启用参数。节点启动、整臂enable/disable、反馈到达和调用move，都不会创建对象；未创建时不发送0x1FF，连零电流帧也不发。

## 代码格式与来源

底层 `DJI_Motor.h/.c` 从本地参考工程 `2027R1_upper/BSP/Motor/DJI_Motor.h/.c` 移植，保留 DJIMotor、Motor、PID、Type 的组织及以下接口：

- `DJI_Motor_Init()`：初始化数据与PID；本次运行节点不会调用。
- `Process_DJI_Frame()`：解析标准CAN反馈、8192计数过零累计、转子rpm转输出轴rpm。
- `DJIMotor_Control_Update()`：位置环输出转速，速度环输出电流指令。
- `DJI_Can_Set()`：四路电流打包，使用注入的SocketCAN发送回调。

去掉STM32 FDCAN/HAL依赖，帧解析改为id/extended/data/length输入。保留参考工程M2006减速比36和原始电流上限8000；电流数值不是A。保留参考驱动的默认PID结构，但这些默认参数不是本机验证后的参数。

`dji_position.hpp` 是ROS适配层使用的薄封装，调用上述C驱动，增加输入校验、反馈超时和首帧相对零点管理；位置、速度、当前指令算法使用参考驱动。

## move 接口

```bash
ros2 service call /motor_node/dji/move motor_pcan/srv/DjiMove '{target_deg: 30.0}'
```

当前预期返回 `success: false`，提示未初始化，不发控制帧。这是用户要求的未启用状态。以后明确接入初始化时，再显式创建对象并提供调试好的位置/速度增益、行程和限流；本次没有提供自动激活路径。

目标单位是M2006减速箱输出轴deg。原点是首个有效编码器样本，不是掉电保持的机械绝对零点；不会为了建立零点而驱动电机。未来启用后，首次有效反馈前拒绝运动，move成功后持续保持目标，整臂disable内部清零。反馈中断超过100ms或控制拍间隔超过20ms会退出位置控制；丢失反馈的累计多圈基准不可靠时锁定拒绝新目标，需要人工核对位置再重新建立对象。

输出帧标准ID为0x1FF，ID5电流在第1个16位槽；反馈ID为0x205。其余ID6～8槽填零。未来启用前须确保这一分组没有其他发送者；否则必须统一打包，不能两处独立发送同组帧。

仅预留2ms的DJI控制回调，电机对象为空时立即返回，不发送任何帧。它不同于DM4310内部MIT位置控制，软件串级环需要周期计算。

## 底座DM4310频率

`motor.yaml` 的 `dm4310_joint.transmit_period_ms` 已由5改为10，构造器默认值也为10。周期发送因此为100Hz。使能/失能命令仍即时发送，不受普通周期延迟。

## 构建与检查

```bash
source /opt/ros/humble/setup.bash
colcon --log-base log_velocity build --build-base build_velocity --install-base install_velocity --packages-select motor_pcan arm_controller arm_telemetry
source install_velocity/setup.bash
bash tests/run_control_checks.sh
```

已加入原生检查：反馈ID与长度、正反过零、输出轴单位、位置速度串级、速度/电流限制、目标范围、空闲/超时和发送槽位。尚未在此Windows环境执行完整ROS2构建或实机测试。
