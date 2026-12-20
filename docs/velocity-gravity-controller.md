# 时间轨迹 + 速度阻尼 + 重力前馈控制器

双臂接入：默认2号臂can0、命名空间/arm2，1号臂can1、命名空间/arm1。一套代码分别运行，独立参数/状态/日志，入口和新服务路径见[双臂说明](two-arms.md)。

本次直接修改本工程。没有更换电机、ID、标定端点、0.8皮带关系或原规划算法。

## 控制公式与参数

主控：`qdot_cmd = qdot_ref + P + I + D`，软件位置PID参考R1-upper的Common/PID.c。
`P = position_gain * error`；`I = clamp(I + error * integral_gain * dt/0.010, ±integral_limit_deg_s)`。
微分先行：`D_raw = -(q_measured - q_previous) * derivative_gain * 0.010/dt`。
`D = alpha*D_raw + (1-alpha)*D_previous`；alpha为0时关闭滤波。
先把P+I+D+速度前馈整体限幅，再执行接管渐入和指令速度变化率限制。
新增integral_gain、derivative_gain默认都为0；integral_limit_deg_s默认5，derivative_filter_alpha默认0.2。
这些新增参数启动时读取，修改后需重启。积分在运动与保持阶段都可用；接管渐入期间不累积。
积分分离：各轴integral_separation_deg默认10°。每周期按该轴“当前轨迹参考角−实测相对关节角”的绝对值判断；小于等于10°时才累积并使用积分，超出时冻结积分记忆且不输出I项。回到范围内从保留值继续，不用最终终点误差，也不按电机侧角判断。HOLD同样适用。
分离范围为硬阈值；跨越阈值时I项可能切换，最终速度仍经过原有速度/变化率限制。Ki、积分上限、P/D、重力与摩擦参数不因本次修改而改变。
普通HOLD、关节运动、笛卡尔运动之间切换及运动中重新规划保留PID历史，包括有界积分和测量微分历史。
进入或退出摩擦标定、故障/等待反馈会话边界、时钟回拨及更改位置P/MIT阻尼时仍清除PID历史。
运动结束转HOLD不再撤掉已建立的积分补偿；这改善衔接，但不能保证消除积分限幅、静摩擦或模型误差导致的静态偏差。
积分采用R1的幅值限幅，不含下游电机力矩饱和反馈；持续限幅时仍可能积到积分上限。
本工程在关节度制中计算软件PID，R1在电机原生单位中计算，不能直接照抄R1增益。
驱动发布 /motor_node/arm/axis_feedback（AxisFeedback）：单轴编号、该轴主机接收时间、使能编号、标定后的未扣联动角度/速度、联动系数。CAN线程解析/交接缓存，独立std::thread通过条件变量唤醒并执行publish；没有待发消息时阻塞。每轴待发槽只保留最新值，避免发布阻塞后补发旧数据。诊断、底座和DJI帧不触发。首次使能标定齐全后一次性交接三轴初始缓存，之后各轴单独发送，不等待其他轴有新反馈。
控制器的接收回调只更新每轴缓存，独立callback group不自动加入主executor，单独交给专用SingleThreadedExecutor及std::thread。状态机、服务、参数与5ms控制定时器在主线程默认互斥组内串行执行；因此接收与控制发布明确分线程，不依赖线程池调度。仅初始化时要求三轴都有数据，之后每5ms直接使用最新三轴缓存，不等待、不因新消息不足5ms跳过。每轴按原始ROS接收时间检查0～feedback_timeout，过旧或未来时间不产生新控制输出，驱动原有超时保护仍有效。小臂联动在控制器使用最新大臂/小臂缓存扣除一次，发送侧速度和力矩映射不变。
四舍五入标签feedback_tick以本次使能第一条反馈时间为基准，round((接收时间-基准)/control_dt)，仅作诊断；不修改原始时间，不用标签筛选或等待。/motor_node/arm/state由控制器每拍发布，stamp为实际控制拍时间，feedback_stamp保留各轴原始接收时间，feedback_tick保留标签。原记录器继续读这个三轴合成话题；它不代表每拍每轴都收到新CAN帧。实际控制不是硬实时；反馈缓存允许稍早数据，三轴不保证同步采样。
joint_state.csv新增每轴feedback_stamp_ns、feedback_tick、feedback_age_sec，分别记录原始接收时间、最近拍标签和控制拍相对该轴接收时间的年龄；原角度/速度列及绘图输入保持兼容。
记录器仅保存CSV及每次运动图片，不再创建实时窗口或退出时生成overview.png；show_plot和window_sec启动参数已删除。每次运动仍包含起点前0.25秒、结束后1秒，使用Agg后端，不依赖桌面显示服务。既有历史日志图片保留。
记录器保留原200Hz数据流，每条实际收到的状态/参考/指令均记录，不使用100ms降采样；数据订阅depth=5、Best Effort，短缓存降低持续旧消息积压，过载时允许丢记录。运动事件保持即时处理。新日志仅保留joint_state.csv（实测角度/速度与反馈时间）、joint_reference.csv（参考角度/速度/加速度）、velocity_command.csv（下发目标角、修正速度、重力前馈、阻尼、参考速度及摩擦开关/比例）；不再订阅或生成motor_control.csv、torque_command.csv、wrist_torque_breakdown.csv。控制指令日志不代表电机实测扭矩或电机层叠加后的最终电流。
运动图片交由一个独立spawn进程生成，Linux绘图进程nice增加10降低调度优先级；采集进程不导入Matplotlib。图横坐标采用消息原始时间映射到录制时间，误差按最近原始时间匹配（最大间隔10ms）。停机时等待已提交图片完成。独立进程减少GIL竞争，但不承诺共享CPU、内存和磁盘资源下对控制完全无影响。原始时间戳保留供分析使用；历史日志文件不删除。
轨迹按控制拍时间取规划采样点，保留原规划采样间隔；PID及速度变化率使用实际回调时间差（上限2倍control_dt）。低层仍收到命令立即发送，但命令现在来自独立周期控制，不再依赖每拍都凑齐三轴新反馈。单轴短时漏帧不会切断整个命令/反馈循环，持续失联仍由超时保护处理。更改了消息接口，motor_pcan、arm_controller与arm_telemetry必须重新构建并一起重启，不能混用旧消息定义。
驱动和控制器看门狗均每100ms检查一次（10Hz），与控制/辅助电机周期独立。反馈/指令超时阈值仍为100ms，故障通常在失联约100～200ms后检出，另受系统调度延迟影响。
驱动的看门狗检查已直接合入check_can_status()，由can_check_timer_统一调度，周期使用can_check_period_ms=100。已删除独立control_watchdog函数及定时器；控制器节点的反馈看门狗仍独立运行。
位置、速度分别使用deg、deg/s，position_gain单位s^-1。速度和变化率分别限幅。
驱动将速度按标定导数换成大臂/腕部rad/s、小臂turn/s，MIT Kp=0。
MIT意图：`tau_motor = motor_kd * (velocity_cmd - velocity_feedback) + gravity_ff`。
`motor_kd`为电机协议原生单位，大臂/腕部为N*m/(rad/s)，高擎按旧H730实现使用turn/s相关增益。
这些单位不能与旧computed_torque_kd互换。

默认position_gain三轴均2.0，motor_kd为[1.0,1.0,0.2]；只是调试初值，没有实机调好。
速度上限[60,60,90]deg/s，变化率上限[120,120,180]deg/s²。
跟踪误差超限进入FAULT的判断已暂时注释；[30,30,45]deg参数保留但不触发该保护。接管0.5秒，速度和重力渐入。
使用参考加速度仅保留规划和记录，不用于控制。

重力参数以gravity.*显式配置。2026-12-19 根据正反向标定更新腕部等效质心：
com_along_m=0.055048、com_offset_m=-0.005990；质量仍为0.431kg。
拟合与验证范围见[wrist-com-fit-2026-12-19.md](wrist-com-fit-2026-12-19.md)。
接管时缺少完整重力，需可靠机械支撑。
删除了computedTorque、惯性矩阵、转子惯量缩放、科氏项、摩擦/运动前馈及原力矩积分。
当前新增的是R1风格的位置PID速度积分，与原力矩积分不同。
后续增加了小臂0.52N·m、腕部0.05N·m的电机侧摩擦前馈，普通运动开启、摩擦标定关闭；
下发公式、配置开关和新增日志见[friction-feedforward.md](friction-feedforward.md)。

## 传动与协议

大小臂速度关系继续使用标定和0.8系数。力矩转换改为同一雅可比的转置，
包括大臂/腕部的带符号标定斜率，避免旧版假定严格1:1。
HTDW扩展帧0x18000|ID、2^bits量化、大小端布局移植自本机
`D:/ROBOCAN/2027R1_upper/BSP/Motor/HTDW_Protocol.c`。
HTDW MIT位置±3.2768turn附近、速度±2turn/s、力矩±10N*m、Kp±400、Kd±100；
MIT力矩字段不套纯力矩0x05/0x13命令的0.62缩放。尚需实机确认这台电驱兼容。
AK仍按原协议±45.5rad/s、±5N*m；没有猜测修改为±18。
驱动按反馈速度和MIT阻尼估算总力矩，约束速度误差使阻尼+前馈处于原6/3/3N*m预算。
这只是软件估计，受协议量化、反馈延迟和电驱模型误差影响，不能替代硬件限流。

## 保护和重使能

逐轴用steady_clock记录有效运动反馈年龄，超过0.10秒停止整臂；不会把旧缓存冒充持续有效反馈。
指令0.10秒超时、CAN写失败、已解析电驱故障码、非有限指令均触发停止。
停止帧失败时约每秒重试，期间不接受正常控制。不会自动重新使能。
正常控制不在周期保活定时器重发旧速度，保活定时器仅用于标定零力矩。
显式使能序号加入状态和命令，重新使能捕获当前位置，避免恢复旧轨迹。
命令带ROS时间戳并拒绝过期数据；远程运行需系统时钟同步。
驱动标定、限幅等参数禁止运行时零散修改，编辑motor.yaml后重启。
标定模式不发布控制反馈，退出后需重新enable和必要的reset_fault。
DM4310独立位置接口保留；整臂失能仍停止它。

## 构建（必须在Linux ROS2 Humble环境）

ArmCommand/ArmState消息已改变，三个包和任何外部发布者必须一起重编译。
统一使用仓库根目录的 build/install/log；修改消息定义后须重新构建相关包。
在新终端中：

```bash
cd /你的路径/Arm_exp
source /opt/ros/humble/setup.bash
colcon build \
  --packages-select motor_pcan arm_controller arm_telemetry
source install/setup.bash
bash tests/run_control_checks.sh
bash start.sh --check
# 确认CAN、支撑和电驱协议后再启动；start.sh本身不调用enable
SHOW_PLOT=false bash start.sh
```

启动脚本统一加载 install；构建也统一使用默认 install 目录。
run_motor_log.sh使用launch加载源码motor.yaml，不再漏参数。
若使用原来快速、大幅目标，速度/变化率限制可能造成较大跟踪误差，目前不会因该误差进入FAULT；首次应设较长duration、
小幅目标，不要直接调用原有大幅运动。规划器本身没有改成限速重规划。
示例：按实测当前位置设置小幅目标，duration至少几秒，确认单轴正反向后再做联动。

运行时只调两类参数（其余控制配置需重启）：

```bash
ros2 param set /arm_controller_node velocity_controller.wrist.position_gain 2.0
ros2 param set /arm_controller_node velocity_controller.wrist.motor_kd 0.2
```

不要把旧80/20或其他电机Kd=5/10照搬。

## 新日志含义

- joint_reference.csv：原规划位置/速度/加速度；格式保留。
- velocity_command.csv：纠偏、限速后的关节速度、原生Kd、使能序号。
- motor_control.csv：成功提交发送后的电机原生目标/反馈速度、Kd、重力前馈、估计总力矩、
  已解码反馈力矩、各轴反馈年龄。不是精确硬件发送完成时间，也不是力矩传感器测量。
- torque_command.csv：现在仅表示关节侧重力前馈，不是总控制力矩。
- wrist_torque_breakdown.csv：兼容旧绘图，惯性/科氏字段全零，只记录重力，不可与旧控制律直接比较。
- 运动图标题Kp代表position_gain，Kd代表原生motor_kd，不再是旧计算力矩增益。

## 验证范围

Windows离线编译控制核心和AK/HTDW C驱动，执行规划/保持/保护/传动功率/协议字节测试。
不包含ROS2完整colcon构建、DDS集成或真实CAN电机测试；上述必须在Linux及实机验证。

按用户要求，工程源码已移除NaN/正负无穷的专用判断（isfinite/isinf/isnan及Eigen allFinite），包括反馈、规划、参数、协议与日志窗口检查。数值范围限幅、除数正值要求、反馈超时和电驱故障检查仍保留；非法浮点输入不再保证被拦截或安全归零。IK最优代价的infinity初值只是搜索哨兵，保留不变。
