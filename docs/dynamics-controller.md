# 启动选择控制器

默认保持原速度PID控制器：

```bash
source /opt/ros/humble/setup.bash
colcon build --packages-up-to arm_bringup
source install/setup.bash
ARM_CONTROLLER=velocity ./start.sh 1
```

选择动力学控制器：

```bash
ARM_CONTROLLER=dynamics ./start.sh 1
# 2号或双臂：将1改为2或both。停止后重启才能切换。
# 等价启动参数：
ros2 launch arm_bringup arms.launch.py arm_id:=1 controller:=dynamics
```

仍按原流程手动使能。未增加自动使能或自动运动。

## 下发逻辑

电机节点、CAN协议、反馈接收线程、时间戳处理、三轴反馈映射均未修改。
规划器和状态机流程保持原样。控制器新增完整平面三连杆Newton–Euler逆动力学：

`tau = M(q) * [qdd_ref + Kp*(q_ref-q) + Kd*(qd_ref-qd_filtered)] + C(q,qd_filtered)*qd_filtered + g(q)`。

质心惯量只按各连杆COM计入，模型自然包含平行轴贡献；没有旧版腕部缩放，没有额外转子惯量或恒定力矩偏置。
动力学PD的单位分别为s^-2、s^-1，与原速度控制器的位置P/native MIT Kd不同。动力学模式没有积分；原速度PID的Ki及其行为未改。

重力仍通过原joint_torque字段发送。其余动力学力矩通过现有MIT速度阻尼实现：

- 原电机映射记为 `v_motor=A*qd_joint`、`tau_motor=B*tau_joint`。
- 计算 `extra=tau-g`。
- 控制器生成 `qd_cmd=qd_measured + inverse(A)*inverse(D_motor)*B*extra`。
- 电机仍按原逻辑执行 `D_motor*(v_cmd-v_measured)+gravity+friction`。

该等效关系在控制器和驱动使用一致反馈、未触及速度/变化率限制时成立；反馈时间差、协议量化和限幅会造成差别。不是新增加一个纯力矩协议模式。

保留原0.5秒接管混合、速度限幅和变化率限制；动力学PD纠偏加速度使用已有max_acceleration_deg_s2限幅。规划没有自动变慢，电驱内部限制也没有改变。
现有重力前馈限幅与摩擦限幅继续由电机节点执行；惯性/PD项通过速度阻尼产生，受现有速度、变化率以及电驱物理能力限制。

摩擦补偿仍由驱动按现有配置和参考电机速度生成。动力学控制器不再计算或叠加摩擦。
进入摩擦标定时自动走原速度控制器、原gravity参数与原标定流程；离开标定后恢复所选控制器。因此同一日志中标定动作与普通动力学动作使用的模型路径不同。

## 参数

模型与动力学PD在 `src/arm_controller/config/arm_controller.yaml` 的 `dynamics` 下，可在每臂控制器覆盖配置中分别覆盖。
当前为Dec21先验约束拟合候选，尚未通过真机闭环验证：

| 参数 | 大臂 | 小臂 | 腕部 |
|---|---:|---:|---:|
| mass_kg | 0.246127 | 0.352242 | 0.590735 |
| com_along_m | 0.149983 | 0.240000 | 0.033667 |
| com_offset_m | 0.000420 | -0.005204 | -0.005644 |
| inertia_com_kg_m2 | 0.004571 | 0.001000 | 0.000685 |
| kp | 100 | 144 | 64 |
| kd | 20 | 24 | 16 |

上述候选含先验依赖，拟合时还存在未解释的常量残差；这些残差未作为额外偏置写入控制器。arm1拟合结果用于arm2属于未验证迁移，默认velocity模式不使用这些参数。

启动器读取motor.yaml与每臂覆盖文件的实际斜率、联动系数，自动传入动力学速度换算，避免方向或单位不一致。单独使用arm_controller.launch.py时默认读取公共motor.yaml，若电机使用自定义映射，应通过控制器参数覆盖dynamics.mapping对应值。

原速度PID及摩擦配置不变。运行时不可切换controller_type或修改动力学模型；修改后重启。
日志中原关节力矩字段仍为重力，完整动力学修正体现在下发速度中；原运动图标题的velocity PID参数不是动力学PD参数。记录参数快照和启动日志中的Controller模式。

## 验证

已运行不依赖ROS的控制核心检查：重力一致性、惯量矩阵对称正定、加速度线性、科里奥利能量关系、正反向传动MIT力矩换算、接管混合、标定与原控制器一致性。
Windows环境无法完成ROS2完整构建或真机验证。首次按较慢的关节轨迹验证，不使用此前0.6+0.4秒且超过小臂加速度能力的笛卡尔返回轨迹。
