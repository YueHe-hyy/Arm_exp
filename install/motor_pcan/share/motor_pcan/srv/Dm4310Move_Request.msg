# 底部 DM4310 的目标角度（度），相对于配置中的固定编码器零位。
float32 target_deg
# 为 true 时使用请求中的增益，否则使用 motor.yaml 中的默认增益。
bool override_gains
float32 kp
float32 kd
