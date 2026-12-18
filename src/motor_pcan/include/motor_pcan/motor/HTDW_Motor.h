#ifndef HTDW_MOTOR_H
#define HTDW_MOTOR_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  HTDW_MOTOR_M4438_30 = 0,
  HTDW_MOTOR_M4530_02,
} HTDWMotorModel;

typedef struct {
  float position;
  float velocity;
  float torque;
  uint8_t mode;
  int8_t temperature;
  uint8_t fault;
} HTDWMotorState;

typedef bool (*HTDWSendFunction)(void *context, uint32_t can_id,
                                 const uint8_t *data, uint8_t length);

typedef struct {
  uint8_t id;
  HTDWMotorModel model;
  HTDWMotorState state;
  uint32_t rx_count;
  uint32_t state_rx_count;
  uint32_t rx_count_last;
  uint16_t lost_count;
  bool connected;
  bool feedback_config_sent;
  void *send_context;
  HTDWSendFunction send;
} HTDWMotor;

void HTDWMotor_Init(HTDWMotor *motor, uint8_t id, HTDWMotorModel model);
bool HTDWMotor_SetFeedbackPeriod(HTDWMotor *motor, uint16_t period_ms);
bool HTDWMotor_Stop(HTDWMotor *motor);
bool HTDWMotor_TransmitVelocityGravity(HTDWMotor *motor, float position_turn, float velocity_turn_s, float damping, float torque_nm);
bool HTDWMotor_TransmitTorque(HTDWMotor *motor, float torque_nm);
bool HTDWMotor_ProcessFrame(HTDWMotor *motor, uint32_t can_id,
                            bool extended, const uint8_t *data,
                            uint8_t length);
void HTDWMotor_UpdateConnection(HTDWMotor *motor);

#ifdef __cplusplus
}
#endif

#endif
