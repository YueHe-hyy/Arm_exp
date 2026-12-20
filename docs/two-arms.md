# 双机械臂接入

同一套电机/控制器代码分别运行在两个独立进程组中。默认2号臂can0、命名空间/arm2；1号臂can1、命名空间/arm1。不同总线允许沿用相同电机ID。不复制C++控制逻辑，不把两个臂放进同一个MotorNode；PID、首帧标定、使能编号、故障状态及辅助电机均独立。

## 构建与启动

```bash
source /opt/ros/humble/setup.bash
colcon build --packages-up-to arm_bringup
source install/setup.bash

./start.sh         # 默认只启动2号臂，can0
./start.sh 1       # 只启动1号臂，can1
./start.sh both    # 两臂同时启动，分别运行，不自动调用三轴使能
```

不用脚本也可以：

```bash
ros2 launch arm_bringup arms.launch.py arm_id:=both
# 可选：关闭记录、调整CAN名称或路径
ros2 launch arm_bringup arms.launch.py arm_id:=2 record:=false arm2_can:=can0
```

控制器和记录器使用相对话题名，随各自命名空间解析。数据/服务例如/arm2/motor_node/arm/axis_feedback、/arm2/motor_node/arm/state、/arm2/motor_node/arm/command、/arm2/arm_controller_node/move_joint；1号臂把arm2换成arm1。

## 显式选择使能与运动对象

```bash
./enable_and_lock_base.sh 2  # 2号臂使能并锁住底座0°；缺省也是2
./enable_and_lock_base.sh 1  # 1号臂

ros2 service call /arm2/arm_controller_node/move_joint std_srvs/srv/Trigger '{}'
ros2 service call /arm1/arm_controller_node/move_joint std_srvs/srv/Trigger '{}'
ros2 service call /arm2/motor_node/disable std_srvs/srv/Trigger '{}'
ros2 service call /arm1/motor_node/disable std_srvs/srv/Trigger '{}'
```

两个move请求可以先后发送，两臂能同时运动，但没有统一启动时间或严格同步保证。launch不自动调用三轴enable或move；原有M2006上电位置环行为保留。

## 参数分层

公共配置仍在motor_pcan/config/motor.yaml、arm_controller/config/arm_controller.yaml、arm_targets.yaml。前两者使用/**/motor_node和/**/arm_controller_node；arm_targets.yaml使用/**，兼容Humble的ros2 param load。目标文件只传给控制器，手动加载也只影响命令指定的节点，不会同时修改两臂或触发运动。

各臂覆盖文件在arm_bringup/config/arm1.yaml和arm2.yaml。分别保存标定、联动、摩擦、P/Kd和重力参数；公共文件未覆盖的Ki、限幅等也可在单臂覆盖文件中新增。控制器加载顺序为公共控制配置→公共目标→单臂覆盖，后者优先；电机配置为公共电机配置→单臂覆盖→启动CAN参数。当前2号臂有效参数与接入前相同；1号臂仅以2号臂参数作为初始值，尚未独立实机标定。

修改运行参数必须指定节点，例如：

```bash
ros2 param set /arm2/arm_controller_node joint_target.big_deg 120.0
ros2 param load /arm2/arm_controller_node src/arm_controller/config/arm_targets.yaml
```

`arm1_params`、`arm2_params`启动参数可替换覆盖文件。修改源码中的YAML后重新构建，或用--symlink-install并确认安装侧文件指向更新值；运行中的只读参数仍需重启。不要同时启动旧的无命名空间motor.launch.py来占用相同物理机械臂。

## 日志及单独启动驱动

新日志分别在telemetry_logs/arm1/<时间目录>、telemetry_logs/arm2/<时间目录>；ROS日志位于runtime_logs/arm1与arm2。每臂的200Hz记录器及低优先级绘图子进程独立运行，双臂总负载会增加，需要实机检查调度和CAN收发。

```bash
./start_motor.sh 2   # 只启动2号臂驱动；缺省2，可传1或both
./run_motor_log.sh 1 # 只启动1号臂驱动并记录终端日志
# 直接启动驱动而不启动控制/记录
ros2 launch arm_bringup arms.launch.py arm_id:=both control:=false record:=false
```

两个USB-CAN适配器的物理接线需要对应can0/can1，本次没有创建udev固定命名。若系统编号变化，先确认接线，再通过arm1_can/arm2_can或脚本环境变量ARM1_CAN/ARM2_CAN覆盖；同时启动时不允许两臂使用同一个CAN接口。

已做无ROS环境的启动计划、参数覆盖和话题隔离检查；Linux ROS构建与双臂真机并行验证仍需执行。
