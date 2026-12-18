#include "motor_pcan/motor/AK_Motor.h"

#include <math.h>
#include <string.h>

#define AK40_10_POSITION_MIN (-12.5f)
#define AK40_10_POSITION_MAX 12.5f
#define AK40_10_VELOCITY_MIN (-45.5f)
#define AK40_10_VELOCITY_MAX 45.5f
#define AK40_10_TORQUE_MIN (-5.0f)
#define AK40_10_TORQUE_MAX 5.0f
#define AK40_10_KP_MIN 0.0f
#define AK40_10_KP_MAX 500.0f
#define AK40_10_KD_MIN 0.0f
#define AK40_10_KD_MAX 5.0f

#define AK_FEEDBACK_LOST_LIMIT 50U

/**
 * @brief 将浮点物理量编码为 CubeMars MIT 协议无符号整数。
 * @param value 待编码物理量。
 * @param min 协议最小值。
 * @param max 协议最大值。
 * @param bits 编码位数。
 *
 * @return 限幅后的协议整数。
 */
static uint16_t AKMotor_EncodeMIT(float value, float min, float max,
                                  unsigned int bits) {
  const uint32_t maximum_code = (1U << bits) - 1U;
  const float clamped = fminf(fmaxf(value, min), max);
  return (uint16_t)((clamped - min) * (float)maximum_code / (max - min));
}

/**
 * @brief 将 CubeMars MIT 协议无符号整数解码为浮点物理量。
 * @param value 待解码的协议整数。
 * @param min 协议最小值。
 * @param max 协议最大值。
 * @param bits 编码位数。
 *
 * @return 解码后的物理量。
 */
static float AKMotor_DecodeMIT(uint16_t value, float min, float max,
                               unsigned int bits) {
  const uint32_t maximum_code = (1U << bits) - 1U;
  return (float)value * (max - min) / (float)maximum_code + min;
}

/**
 * @brief 发送 CubeMars MIT 特殊命令帧。
 * @param motor AK40-10 电机对象。
 * @param command 特殊命令末字节，0xFC进入、0xFD退出、0xFE设置零点。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
static bool AKMotor_SendSpecialCommand(AKMotor *motor, uint8_t command) {
  const uint8_t data[8] = {
      0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, command};
  return motor->send(motor->send_context, motor->id, data, sizeof(data));
}

/**
 * @brief 初始化 CubeMars AK40-10 腕部电机状态和 CAN ID。
 * @param motor AK40-10 电机对象。
 * @param id 电机标准帧 CAN ID。
 */
void AKMotor_Init(AKMotor *motor, uint8_t id) {
  memset(motor, 0, sizeof(*motor));
  motor->id = id;
}

/**
 * @brief 发送进入 MIT 电机控制模式命令。
 * @param motor AK40-10 电机对象。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool AKMotor_EnterControlMode(AKMotor *motor) {
  return AKMotor_SendSpecialCommand(motor, 0xFCU);
}

/**
 * @brief 发送退出 MIT 电机控制模式命令。
 * @param motor AK40-10 电机对象。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool AKMotor_ExitControlMode(AKMotor *motor) {
  return AKMotor_SendSpecialCommand(motor, 0xFDU);
}

/**
 * @brief 将 AK40-10 电机当前位置设置为零点。
 * @param motor AK40-10 电机对象。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool AKMotor_SetCurrentPositionAsZero(AKMotor *motor) {
  return AKMotor_SendSpecialCommand(motor, 0xFEU);
}

/**
 * @brief 发送 AK40-10 纯力矩 MIT 控制帧。
 * @param motor AK40-10 电机对象。
 * @param torque_nm 目标输出力矩，单位N·m，协议范围为-5至5。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool AKMotor_TransmitTorque(AKMotor *motor, float torque_nm) {
  return AKMotor_TransmitVelocityGravity(motor, 0.0f, 0.0f, torque_nm);
}

bool AKMotor_TransmitVelocityGravity(AKMotor *motor, float velocity_rad_s, float damping, float torque_nm) {
  if (!isfinite(velocity_rad_s) || !isfinite(damping) || !isfinite(torque_nm) || damping < 0.0f || damping > 5.0f)
    return false;
  const uint16_t position = AKMotor_EncodeMIT(0.0f, AK40_10_POSITION_MIN, AK40_10_POSITION_MAX, 16U);
  const uint16_t velocity = AKMotor_EncodeMIT(velocity_rad_s, AK40_10_VELOCITY_MIN, AK40_10_VELOCITY_MAX, 12U);
  const uint16_t kp =AKMotor_EncodeMIT(0.0f, AK40_10_KP_MIN, AK40_10_KP_MAX, 12U);
  const uint16_t kd =AKMotor_EncodeMIT(damping, AK40_10_KD_MIN, AK40_10_KD_MAX, 12U);
  const uint16_t torque = AKMotor_EncodeMIT(torque_nm, AK40_10_TORQUE_MIN, AK40_10_TORQUE_MAX, 12U);
  const uint8_t data[8] = {
      (uint8_t)(position >> 8U),
      (uint8_t)position,
      (uint8_t)(velocity >> 4U),
      (uint8_t)((velocity << 4U) | (kp >> 8U)),
      (uint8_t)kp,
      (uint8_t)(kd >> 4U),
      (uint8_t)((kd << 4U) | (torque >> 8U)),
      (uint8_t)torque,
  };
  return motor->send(motor->send_context, motor->id, data, sizeof(data));
}

/**
 * @brief 解析 AK40-10 MIT 状态反馈帧。
 * @param motor AK40-10 电机对象。
 * @param can_id 接收帧CAN ID。
 * @param extended 是否为扩展帧。
 * @param data 接收帧数据。
 * @param length 数据长度。
 * @return true 已更新有效运动状态，false 未更新运动状态。
 */
bool AKMotor_ProcessFrame(AKMotor *motor, uint32_t can_id, bool extended,
                          const uint8_t *data, uint8_t length) {
  uint16_t position;
  uint16_t velocity;
  uint16_t torque;

  if (extended || can_id != motor->id || length != 8U || data[0] != motor->id)
    return false;

  position = ((uint16_t)data[1] << 8U) | data[2];
  velocity = ((uint16_t)data[3] << 4U) | (data[4] >> 4U);
  torque = ((uint16_t)(data[4] & 0x0FU) << 8U) | data[5];
  motor->state.position = AKMotor_DecodeMIT(position, AK40_10_POSITION_MIN, AK40_10_POSITION_MAX, 16U);
  motor->state.velocity = AKMotor_DecodeMIT(velocity, AK40_10_VELOCITY_MIN, AK40_10_VELOCITY_MAX, 12U);
  motor->state.torque = AKMotor_DecodeMIT(torque, AK40_10_TORQUE_MIN, AK40_10_TORQUE_MAX, 12U);
  motor->state.temperature = (int16_t)data[6] - 40;
  motor->state.fault = data[7];
  motor->state_rx_count++;
  return true;
}

/**
 * @brief 根据反馈计数更新 CubeMars 电机连接状态。
 * @param motor AK40-10 电机对象。
 *
 * 每调用一次且没有新反馈时丢失计数加一，达到阈值后标记离线。
 */
void AKMotor_UpdateConnection(AKMotor *motor) {
  if (motor == NULL)
    return;

  if (motor->state_rx_count == 0U) {
    motor->connected = false;
    return;
  }

  if (motor->state_rx_count != motor->state_rx_count_last) {
    motor->state_rx_count_last = motor->state_rx_count;
    motor->lost_count = 0U;
    motor->connected = true;
    return;
  }

  if (motor->lost_count < UINT16_MAX)
    motor->lost_count++;
  if (motor->lost_count >= AK_FEEDBACK_LOST_LIMIT)
    motor->connected = false;
}
