# 独立摩擦标定模式

新增 `/arm_controller_node/calibrate_friction`（std_srvs/srv/Trigger）。
只允许从 HOLD 启动，一次执行一个关节的单向扫描；不自动往返、不自动拟合或写入摩擦参数。
普通 move_joint 和 move_cartesian 规划不变。

参数 `friction_calibration.axis`：0大臂、1小臂、2腕部。
`end_deg` 为相对关节目标角度，其他两轴捕获本次启动时的实测位置并保持。
`speed_deg_s` 为正数速度大小，方向由目标与起点决定；`ramp_sec` 为每侧加减速时长。
默认 axis=2、end_deg=30、speed_deg_s=3、ramp_sec=1。

速度使用三次 smoothstep 渐入渐出，加速度在连接处连续；中间严格匀速。
行程 D、速度 V、渐变时长 R 满足：匀速时长 `D/V-R >= 1秒`；总时长 `D/V+R`。
峰值参考加速度为 `1.5*V/R`。参数无效、行程太短、轨迹越界或超过控制器速度/变化率上限时拒绝启动。
启动需新鲜反馈，三轴测量速度均不超过10deg/s。它不是到位判据。
标定期间三轴软件积分暂时关闭；其他位置/微分纠偏、MIT阻尼和重力补偿继续运行。
摩擦前馈在标定期间由控制命令强制关闭，驱动立即清除其历史值；结束后普通运动恢复配置的补偿。
结束转入终点保持并恢复配置的Ki；`completed`仍表示参考轨迹结束，不保证实物已经到位。
运行中再次调用标定服务会拒绝。可用idle中断，也可用普通运动服务切换。

## Linux构建

```bash
source /opt/ros/humble/setup.bash
colcon --log-base log_velocity build --build-base build_velocity --install-base install_velocity --packages-select motor_pcan arm_controller arm_telemetry
source install_velocity/setup.bash
bash tests/run_control_checks.sh
```

## 使用

正常启动工程、使能并进入HOLD后，先确认实物起点和目标行程。参数可运行时设置，仅在下一次标定调用时读取。
以下在当前实测位置基础上扫到腕部30度，不会自动先去0度：

```bash
ros2 param set /arm_controller_node friction_calibration.axis 2
ros2 param set /arm_controller_node friction_calibration.end_deg 30.0
ros2 param set /arm_controller_node friction_calibration.speed_deg_s 3.0
ros2 param set /arm_controller_node friction_calibration.ramp_sec 1.0
ros2 service call /arm_controller_node/calibrate_friction std_srvs/srv/Trigger '{}'
```

该次结束且实物稳定后，反向扫到0度：

```bash
ros2 param set /arm_controller_node friction_calibration.end_deg 0.0
ros2 service call /arm_controller_node/calibrate_friction std_srvs/srv/Trigger '{}'
```

重复以上往返并分别设置6.0、10.0deg/s。不手推；若发生人工干预，排除该段数据。
中断：

```bash
ros2 service call /arm_controller_node/idle std_srvs/srv/Trigger '{}'
```

idle捕获当前反馈位置，速度指令仍经过变化率限制，不是驱动紧急停机。
记录沿用正常遥测服务；事件模式为 `FRICTION_CALIBRATION`，图名包含 `friction_calibration`。
以joint_reference.csv中非零参考速度且参考加速度为零筛选规划匀速段；
拟合还需筛选实际速度稳定、实际加速度低、未饱和的样本，使用motor_control.csv的实际反馈力矩。
参考匀速不保证实际匀速，最终电机速度还包含大小臂联动和驱动力矩限制。

本地核心测试覆盖双向3/6/10deg/s、匀速段、导数一致性、过短行程、限位、状态切换和中断。
Windows未进行完整ROS2构建及真机验证。
