# 新版控制器说明

双臂入口：默认2号臂`can0`，`./start.sh 1`启动1号臂`can1`，`./start.sh both`同时启动两臂；服务分别位于`/arm1/...`、`/arm2/...`。构建及使用见[双臂接入说明](docs/two-arms.md)。

本工程已改为**时间轨迹 + 位置纠偏生成速度 + MIT速度阻尼 + 重力前馈**。
规划算法保留；当前输出不使用惯性/科氏前馈，小臂与腕部有独立摩擦前馈。
构建和调参请先阅读 [迁移说明](docs/velocity-gravity-controller.md)，使用`install`，
启动前重新构建，确保`install`中的程序与源码一致。
下面为历史README，涉及旧控制律、参数和启动目录的内容以迁移说明为准。

---

# 三关节机械臂 ROS 2 PCAN 驱动

`motor_pcan`通过三个独立PCAN通道控制三台关节电机：

```text
joint_torque[0] -> 达妙大臂
joint_torque[1] -> 高擎小臂
joint_torque[2] -> CubeMars AK40-10腕部
```

节点通过Cyclone DDS与远程主程序通信。三个CAN接收线程分别更新最新电机状态，ROS定时器按固定周期发布三个关节的角度和角速度。

## 安装依赖

```bash
sudo apt update
sudo apt install ros-humble-rmw-cyclonedds-cpp ros-humble-cyclonedds
```

还需要安装PEAK Linux驱动。工程默认从本机
`~/下载/PCAN-Basic_Linux-5.0.0.1116/libpcanbasic/pcanbasic`查找SDK头文件和库。
如果尚未生成`libpcanbasic.so`，先执行：

```bash
make -C "$HOME/下载/PCAN-Basic_Linux-5.0.0.1116/libpcanbasic/pcanbasic" -f Makefile_latest.mk
```

## 构建

```bash
cd ~/RC/arm_main
source /opt/ros/humble/setup.bash
colcon build --packages-select motor_pcan
source install/setup.bash
```

如果SDK位置不同，构建时指定其目录：

```bash
colcon build --packages-select motor_pcan \
  --cmake-args -DPCAN_BASIC_SDK_ROOT=/绝对路径/libpcanbasic/pcanbasic
```

## 使用Cyclone DDS启动

启动文件会为电机节点设置：

```text
RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
ROS_DOMAIN_ID=0
```

启动节点：

```bash
source /opt/ros/humble/setup.bash
source ~/RC/arm_main/install/setup.bash
ros2 launch motor_pcan motor.launch.py
```

修改DDS域：

```bash
ros2 launch motor_pcan motor.launch.py ros_domain_id:=10
```

## 远程主程序

远程PC必须安装Cyclone DDS，并使用相同的DDS域：

```bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
export ROS_DOMAIN_ID=0
source /opt/ros/humble/setup.bash
source /远程工作空间/install/setup.bash
```

两台PC需要位于允许UDP多播的同一网络中。检查配置：

```bash
echo $RMW_IMPLEMENTATION
echo $ROS_DOMAIN_ID
ros2 doctor --report | grep -i middleware
```

## ROS接口

| 接口 | 消息类型 | 用途 |
| --- | --- | --- |
| `/motor_node/arm/command` | `motor_pcan/msg/ArmCommand` | 三个关节的控制命令，当前使用`joint_torque` |
| `/motor_node/arm/state` | `motor_pcan/msg/ArmState` | 三个关节的角度和角速度 |

## CAN和状态发布配置

配置文件为`src/motor_pcan/config/motor.yaml`，默认值：

```yaml
motor_node:
  ros__parameters:
    state_publish_period_ms: 10
    damiao_big_joint:
      pcan_channel: 81
    htdw_small_joint:
      pcan_channel: 82
    cubemars_wrist_joint:
      pcan_channel: 83
```

`81/82/83`分别对应`PCAN_USBBUS1/2/3`。实际通道与三只PCAN设备的对应关系需要在实机上确认。

Cyclone DDS只负责ROS 2节点之间的网络通信，不改变PCAN收发、电机协议或CAN线程。

## 机械臂控制状态机

构建控制器及其依赖后，用 `ros2 launch arm_controller arm_controller.launch.py` 启动控制节点。控制节点与驱动节点使用同一 DDS 域。启动时读取 `src/arm_controller/config/arm_controller.yaml` 和 `src/arm_controller/config/arm_targets.yaml`。

| 状态 | 行为 |
| --- | --- |
| `WAIT_FEEDBACK` | 等待第一条有效状态消息 |
| `HOLD` | 执行位置保持，可接受 `move_joint` 或 `move_cartesian` |
| `MOVING_JOINT` | 跟踪关节角目标轨迹 |
| `MOVING_CARTESIAN` | 跟踪经过接近点的平面末端轨迹 |
| `FAULT` | 反馈超时或位置越过任一关节限位后进入，停止发布力矩并请求驱动失能 |

服务位于 `/arm_controller_node/` 下，类型为 `std_srvs/srv/Trigger`。`move_joint` 和 `move_cartesian` 在规划成功后进入运动状态，轨迹结束后保持终点。`idle` 中途取消运动并保持当前反馈位置，在保持状态也可重新捕获当前位置。`reset_fault` 需要驱动失能服务返回成功且最近一帧反馈未超时、三轴位置均在限位内，然后进入保持状态。调用 `/motor_node/enable` 后，驱动发送零力矩启动帧，收到三轴各自的运动状态回包后才发布状态和接收上层力矩命令。失能后需要先重新使能并恢复反馈，才能调用 `reset_fault`。

运行中编辑目标文件后，先将可写的目标参数载入节点，再调用对应服务。命令从工作空间根目录执行。

```bash
ros2 param load /arm_controller_node src/arm_controller/config/arm_targets.yaml
ros2 service call /arm_controller_node/move_joint std_srvs/srv/Trigger "{}"
# 或发送平面末端目标
ros2 service call /arm_controller_node/move_cartesian std_srvs/srv/Trigger "{}"
```

每次运动请求读取最新目标参数。运动中也可提交新目标，新轨迹承接当前参考位置、速度和加速度。新规划通过限位检查后才替换正在执行的轨迹。

控制节点在收到 `ArmState` 时将消息时间戳向下对齐到 `control_dt` 节拍。同一节拍只计算并发布一次力矩。轨迹按对齐后的时间采样，以进入运动后参与计算的第一条反馈为时间零点。控制器在每帧反馈上检查关节角并记录接收时间。只有独立的看门狗定时器判断反馈接收是否超时，默认阈值为 100 ms。规划成功提交前也会逐点检查关节角，越界则拒绝该运动请求。角度限位通过控制器 YAML 的 `joint_limits` 配置，范围包含端点。默认大臂 −15° 到 148°，小臂 −155° 到 155°，腕部 −100° 到 100°。

控制器缓存和轨迹中的关节位置、速度和加速度分别使用度、度/秒和度/秒²。逆运动学和逆动力学在解算函数内部转换为弧度制，力矩输出使用 N·m。


## 运行日志

用 launch 启动时，`motor_node` 和 `arm_controller_node` 的 ROS 运行日志统一写入工程下的 `runtime_logs/`，终端也会显示。可通过任一启动文件的 `log_dir:=/绝对路径` 覆盖日志目录。编译日志仍使用 colcon 的 `log/`。

控制器记录 FSM 切换、故障和失能请求。驱动记录 CAN 通道、电机上线与掉线、使能与失能。

## 实时绘图和数据记录

安装系统绘图依赖后构建 `arm_telemetry`，再加载工作空间环境。采集节点和被观察节点需使用相同的 ROS 域与中间件配置。

```bash
sudo apt install python3-matplotlib python3-tk
colcon build --packages-select arm_telemetry
source install/setup.bash
ros2 launch arm_telemetry arm_telemetry.launch.py
```

实时窗口对比三轴实测和规划角度、角速度，并显示规划加速度和控制器下发的目标力矩，默认滚动显示最近 15 秒。每次启动时，会在工程的 `telemetry_logs/` 下创建带程序启动日期和时间的独立目录。关闭窗口或按 Ctrl+C 结束录制后，目录包含：

- `joint_state.csv` 保存位置、速度、消息原始时间戳与本机接收时间。
- `torque_command.csv` 保存控制器下发的目标力矩与本机接收时间。
- `joint_reference.csv` 保存控制器在每个有效节拍实际使用的规划位置、速度和加速度。其原始时间戳与用于计算该拍力矩的关节反馈一致。
- `overview.png` 保存整次采集的总览图。长记录的图会抽点，CSV 保存节点收到的全部采样。

各份 CSV 的每行都记录同一个程序启动时间 `recording_started_at_iso8601`，另外保存各帧的本机接收时间及启动后的相对秒数 `elapsed_sec`。总览图标题也显示程序启动时间。绘图使用各路共用的本机接收时间轴。无桌面时可加 `show_plot:=false` 无窗口采集，退出后仍保存 PNG。可用 `output_dir:=/绝对路径`、`window_sec:=30.0`、`state_topic:=...`、`command_topic:=...` 和 `reference_topic:=...` 调整采集配置。
# Arm_exp

控制器启动选择：见 [动力学控制器](docs/dynamics-controller.md)。默认 `velocity` 使用独立 `arm_pd_controller` 包；`ARM_CONTROLLER=dynamics ./start.sh 1` 使用独立 `arm_dynamics_controller` 包，输出纯力矩（电机 MIT Kp/Kd 均为 0）。FSM 只负责规划状态和调用。
