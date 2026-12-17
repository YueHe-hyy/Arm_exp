# 控制器发布运动事件时的系统时间。
builtin_interfaces/Time stamp
string mode
string event
# 事件发布时的关节侧 PD 增益，顺序为大臂、小臂、腕部。
float64[3] kp
float64[3] kd
