#include "motor_pcan/motor/HTDW_Motor.h"

#include <math.h>
#include <string.h>

// 高擎 can_h730 SDK 的 motor_tqe_adj，各型号的力矩偏置均为零。
static const float htdw_torque_scale[] = {
  [HTDW_MOTOR_M4438_30] = 0.64f,
  [HTDW_MOTOR_M4530_02] = 0.62f,
};
#define HTDW_FEEDBACK_LOST_LIMIT 50U

/**
 * @brief 从小端序字节数组读取有符号16位整数。
 * @param data 指向两个数据字节。
 *
 * @return 解码后的有符号整数。
 */
static int16_t HTDW_ReadInt16LE(const uint8_t *data) {
  return (int16_t)((uint16_t)data[0] | ((uint16_t)data[1] << 8U));
}

/**
 * @brief 初始化高擎小臂电机状态和协议参数。
 * @param motor 高擎电机对象。
 * @param id 电机CAN ID。
 * @param model 电机型号。
 */
void HTDWMotor_Init(HTDWMotor *motor, uint8_t id, HTDWMotorModel model) {
  memset(motor, 0, sizeof(*motor));
  motor->id = id;
  motor->model = model;
}

/**
 * @brief 设置高擎电机周期反馈间隔。
 * @param motor 高擎电机对象。
 * @param period_ms 反馈周期，单位毫秒。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool HTDWMotor_SetFeedbackPeriod(HTDWMotor *motor, uint16_t period_ms) {
  const uint8_t data[] = {
      0x05U, 0xB4U, 0x02U, (uint8_t)period_ms, (uint8_t)(period_ms >> 8U)};
  motor->feedback_config_sent = motor->send(
      motor->send_context, 0x8000U | motor->id, data, sizeof(data));
  return motor->feedback_config_sent;
}

/**
 * @brief 发送高擎停止模式指令，使电机三相悬空并可自由转动。
 * @param motor 高擎电机对象。
 *
 * @return CAN帧提交结果，不代表电机已确认进入停止模式。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 停止指令成功提交。
 */
bool HTDWMotor_Stop(HTDWMotor *motor) {
  const uint8_t data[] = {0x01U, 0x00U, 0x00U};
  return motor->send(motor->send_context, motor->id, data, sizeof(data));
}

/**
 * @brief 按 can_h730 SDK 的 motor_control_tqe 发送纯力矩指令。
 * @param motor 高擎电机对象。
 * @param torque_nm 电机输出轴目标力矩，单位 N·m。
 *
 * @return CAN帧提交结果。
 *     - <em>false</em> 发送失败。
 *     - <em>true</em> 发送成功。
 */
bool HTDWMotor_TransmitTorque(HTDWMotor *motor, float torque_nm) {
  if (!isfinite(torque_nm))
    return false;

  // SDK 先按型号修正，再以 0.01 N·m 为单位编码成小端有符号整数。
  const float raw_torque = torque_nm / htdw_torque_scale[motor->model] * 100.0f;
  const int16_t torque = (int16_t)fminf(fmaxf(raw_torque, -32760.0f), 32760.0f);
  const uint16_t bits = (uint16_t)torque;
  const uint8_t data[] = {0x05U, 0x13U, (uint8_t)bits, (uint8_t)(bits >> 8U)};
  return motor->send(motor->send_context, motor->id, data, sizeof(data));
}

/**
 * @brief 解析高擎电机状态、温度和故障反馈。
 * @param motor 高擎电机对象。
 * @param can_id 接收帧CAN ID。
 * @param extended 是否为扩展帧。
 * @param data 接收帧数据。
 * @param length 数据长度。
 * @return true 已更新有效运动状态，false 未更新运动状态。
 */
bool HTDWMotor_ProcessFrame(HTDWMotor *motor, uint32_t can_id,
                            bool extended, const uint8_t *data,
                            uint8_t length) {
  if (extended || can_id != ((uint32_t)motor->id << 8U))
    return false;

  motor->rx_count++;
  if (length == 4U && data[0] == 0x22U && data[1] == 0x0EU) {
    motor->state.temperature = (int8_t)data[2];
    motor->state.fault = data[3];
    return false;
  }
  if (length != 8U)
    return false;
  if (data[0] == 0x27U) {
    if (data[1] != 0x01U || !motor->feedback_config_sent)
      return false;
  } else {
    // 力矩指令的状态应答前两个字节是模式和故障码，运动字段的位置与周期反馈一致。
    motor->state.mode = data[0];
    motor->state.fault = data[1];
  }

  motor->state.position = (float)HTDW_ReadInt16LE(&data[2]) / 10000.0f;
  motor->state.velocity = (float)HTDW_ReadInt16LE(&data[4]) / 4000.0f;
  motor->state.torque = (float)HTDW_ReadInt16LE(&data[6]) / 100.0f * htdw_torque_scale[motor->model];
  motor->state_rx_count++;
  return true;
}

/**
 * @brief 根据反馈计数更新高擎电机连接状态。
 * @param motor 高擎电机对象。
 *
 * 每调用一次且没有新反馈时丢失计数加一，达到阈值后标记离线。
 * 调用周期决定了判离线的时间，例如 100ms 调用、阈值 50 表示约 5 秒无反馈判离线。
 */
void HTDWMotor_UpdateConnection(HTDWMotor *motor) {
  if (motor == NULL)
    return;

  if (motor->rx_count == 0U) {
    motor->connected = false;
    return;
  }

  if (motor->rx_count != motor->rx_count_last) {
    motor->rx_count_last = motor->rx_count;
    motor->lost_count = 0U;
    motor->connected = true;
    return;
  }

  if (motor->lost_count < UINT16_MAX)
    motor->lost_count++;
  if (motor->lost_count >= HTDW_FEEDBACK_LOST_LIMIT)
    motor->connected = false;
}

// Ported from D:/ROBOCAN/2027R1_upper/BSP/Motor/HTDW_Protocol.c.
// H730 MIT uses little-endian packed fields and 2^bits bins, unlike AK/DM.
static uint16_t HTDW_EncodeMIT(float value, float min, float max, unsigned int bits) {
  const uint32_t levels = 1U << bits;
  return (uint16_t)fminf(fmaxf((value-min)*(float)levels/(max-min), 0.0f), (float)(levels-1U));
}
bool HTDWMotor_TransmitVelocityGravity(HTDWMotor *motor, float position_turn,
    float velocity_turn_s, float damping, float torque_nm) {
  const float torque_scale = htdw_torque_scale[motor->model];
  if (!isfinite(position_turn) || !isfinite(velocity_turn_s) || !isfinite(damping) ||
      !isfinite(torque_nm) || torque_scale<=0.0f || damping<0.0f || damping>100.0f) return false;
  const uint16_t p=HTDW_EncodeMIT(position_turn,-3.2768f,3.2767f,16U);
  const uint16_t v=HTDW_EncodeMIT(velocity_turn_s,-2.0f,2.0f,12U);
  // can_h730: MIT torque and PID gains are adjusted by the configured motor model.
  const uint16_t t=HTDW_EncodeMIT(torque_nm/torque_scale,-10.0f,10.0f,12U);
  const uint16_t kp=HTDW_EncodeMIT(0.0f/torque_scale,-400.0f,400.0f,12U);
  const uint16_t kd=HTDW_EncodeMIT(damping/torque_scale,-100.0f,100.0f,12U);
  const uint8_t data[8]={(uint8_t)p,(uint8_t)(p>>8U),(uint8_t)v,
    (uint8_t)((v>>8U)|((t&0xFU)<<4U)),(uint8_t)(t>>4U),(uint8_t)kp,
    (uint8_t)((kp>>8U)|((kd&0xFU)<<4U)),(uint8_t)(kd>>4U)};
  return motor->send(motor->send_context,0x10000U|motor->id,data,sizeof(data));
}
