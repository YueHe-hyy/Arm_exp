#ifndef AK_MOTOR_H
#define AK_MOTOR_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  float position;
  float velocity;
  float torque;
  int16_t temperature;
  uint8_t fault;
} AKMotorState;

typedef bool (*AKSendFunction)(void *context, uint32_t can_id,
                               const uint8_t *data, uint8_t length);

typedef struct {
  uint8_t id;
  AKMotorState state;
  uint32_t state_rx_count;
  uint32_t state_rx_count_last;
  uint16_t lost_count;
  bool connected;
  void *send_context;
  AKSendFunction send;
} AKMotor;

void AKMotor_Init(AKMotor *motor, uint8_t id);
bool AKMotor_EnterControlMode(AKMotor *motor);
bool AKMotor_ExitControlMode(AKMotor *motor);
bool AKMotor_SetCurrentPositionAsZero(AKMotor *motor);
bool AKMotor_TransmitVelocityGravity(AKMotor *motor, float velocity_rad_s, float damping, float torque_nm);
bool AKMotor_TransmitTorque(AKMotor *motor, float torque_nm);
bool AKMotor_ProcessFrame(AKMotor *motor, uint32_t can_id, bool extended,
                          const uint8_t *data, uint8_t length);
void AKMotor_UpdateConnection(AKMotor *motor);

#ifdef __cplusplus
}
#endif

#endif
