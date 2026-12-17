/**
 * @file    DM_Motor.h
 * @brief   达妙电机FDCAN驱动头文件
 * @author  Zhexuan Xu 15779212418@qq.com
 * @date    2026-04-06
 */
#ifndef _DM_MOTOR_H_
#define _DM_MOTOR_H_

/* 达妙电机控制通讯时的主设备ID (Master ID) */
#define DAMIAO_MASTER_ID 0x11U
#define DAMIAO_CAN_BITRATE_BPS 1000000UL

/* Motor parameter protocol (standard CAN data frame). */
#define DAMIAO_PARAMETER_CAN_ID 0x7FFU
#define DAMIAO_PARAMETER_CMD_READ 0x33U
#define DAMIAO_PARAMETER_CMD_WRITE 0x55U
#define DAMIAO_PARAMETER_CMD_SAVE 0xAAU
#define DAMIAO_PARAMETER_RID_CTRL_MODE 10U

#include "PID.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* 达妙 DM4310 默认配置参数阈值 (依据达妙串口助手中实际配置为准，通常默认值如下) */
#define DM4310_P_MIN (-12.5f)
#define DM4310_P_MAX (12.5f)
#define DM4310_V_MIN (-45.0f)
#define DM4310_V_MAX (45.0f)
#define DM4310_T_MIN (-18.0f)
#define DM4310_T_MAX (18.0f)
#define DM4310_KP_MIN (0.0f)
#define DM4310_KP_MAX (500.0f)
#define DM4310_KD_MIN (0.0f)
#define DM4310_KD_MAX (5.0f)

/* DM-J4340-2EC factory-default MIT mapping ranges. */
#define DM_J4340_2EC_P_MIN (-12.5f)
#define DM_J4340_2EC_P_MAX (12.5f)
#define DM_J4340_2EC_V_MIN (-10.0f)
#define DM_J4340_2EC_V_MAX (10.0f)
#define DM_J4340_2EC_T_MIN (-28.0f)
#define DM_J4340_2EC_T_MAX (28.0f)
#define DM_J4340_2EC_KP_MIN (0.0f)
#define DM_J4340_2EC_KP_MAX (500.0f)
#define DM_J4340_2EC_KD_MIN (0.0f)
#define DM_J4340_2EC_KD_MAX (5.0f)

#define DAMIAO_FEEDBACK_LOST_LIMIT 50U

typedef enum {
    DAMIAO_MOTOR_TYPE_UNKNOWN = 0,
    DAMIAO_MOTOR_TYPE_DM4310,
    DAMIAO_MOTOR_TYPE_DM_J4340_2EC,
    DAMIAO_MOTOR_TYPE_COUNT,
} DamiaoMotorType;

typedef enum {
    DAMIAO_CTRL_STOP = 0,
    DAMIAO_CTRL_MIT,
    DAMIAO_CTRL_MIT_POS,
    DAMIAO_CTRL_MIT_POS_SPD,
} DamiaoMotorControlMode;

/* Values stored in the motor's CTRL_MODE parameter (RID 10).  These values
 * are defined by the motor firmware and must not be confused with the
 * DamiaoMotorControlMode values above. */
typedef enum {
    DAMIAO_HW_CTRL_UNKNOWN = 0,
    DAMIAO_HW_CTRL_MIT = 1,
    DAMIAO_HW_CTRL_POS_VEL = 2,
    DAMIAO_HW_CTRL_VEL = 3,
    DAMIAO_HW_CTRL_PSI = 4,
} DamiaoHardwareControlMode;

typedef enum {
    DAMIAO_MODE_CONFIG_IDLE = 0,
    DAMIAO_MODE_CONFIG_PENDING,
    DAMIAO_MODE_CONFIG_CONFIRMED,
    DAMIAO_MODE_CONFIG_SEND_FAILED,
    DAMIAO_MODE_CONFIG_RESPONSE_MISMATCH,
    DAMIAO_MODE_CONFIG_TIMEOUT,
} DamiaoModeConfigState;

typedef enum {
    DAMIAO_STATE_DISABLED = 0x0U,        // 未使能
    DAMIAO_STATE_ENABLED = 0x1U,         // 使能成功
    DAMIAO_STATE_OVERVOLTAGE = 0x8U,     // 过压
    DAMIAO_STATE_UNDERVOLTAGE = 0x9U,    // 欠压
    DAMIAO_STATE_OVERCURRENT = 0xAU,     // 过流
    DAMIAO_STATE_MOS_OVER_TEMP = 0xBU,   // MOS 过温
    DAMIAO_STATE_COIL_OVER_TEMP = 0xCU,  // 线圈过温
    DAMIAO_STATE_COMM_LOSS = 0xDU,       // 通信丢失
    DAMIAO_STATE_OVERLOAD = 0xEU,        // 过载
} DamiaoMotorState;

typedef struct
{
    float p_min;
    float p_max;
    float v_min;
    float v_max;
    float t_min;
    float t_max;
    float kp_min;
    float kp_max;
    float kd_min;
    float kd_max;
} DamiaoMotorLimit;

typedef struct
{
    uint8_t connected : 1;
    uint8_t feedback_ready : 1;
    uint8_t safe_switch : 1;
    uint16_t lost_count;
    uint32_t rx_count_last;
} DamiaoMotorFlag;

typedef struct
{
    PIDStructTypedef SpeedPID;
    PIDStructTypedef PosPID;
} DamiaoMotor_PID;

typedef struct
{
    float PosRaw;
} DamiaoMotorData;

typedef struct
{
    volatile DamiaoHardwareControlMode requested_mode;
    volatile DamiaoHardwareControlMode confirmed_mode;
    volatile DamiaoModeConfigState state;
    volatile uint8_t pending_command;
    volatile uint8_t pending_rid;
    volatile uint8_t last_command;
    volatile uint8_t last_rid;
    volatile uint32_t last_value;
    volatile uint32_t tx_count;
    volatile uint32_t rx_count;
} DamiaoMotorConfig;

typedef struct
{
    uint16_t id;
    uint16_t mst_id;
    uint8_t can_bus;
    DamiaoMotorType type;
    DamiaoMotorControlMode ctrl_mode;

    float Pos;
    float W;
    float T;
    float K_P;
    float K_W;
    float Current;

    float rx_Pos;
    float rx_W;
    float rx_T;
    float rx_Tmos;
    float rx_Tcoil;
    DamiaoMotorState connected;
    DamiaoMotorData Data;

    DamiaoMotorFlag flag;
    DamiaoMotorConfig config;
    DamiaoMotorLimit limit;
    DamiaoMotor_PID PID;
    bool (*send)(void *context, uint16_t id, const uint8_t *data, uint8_t len);
    void *send_context;

    uint32_t tx_count;
    uint32_t rx_count;
} DamiaoMotor;

void DamiaoMotor_Init(DamiaoMotor* motor, DamiaoMotorType type, uint8_t can_bus, uint16_t id);
uint8_t DamiaoMotor_IsTypeSupported(DamiaoMotorType type);
uint8_t DamiaoMotor_IsControlModeSupported(const DamiaoMotor* motor,
                                           DamiaoMotorControlMode mode);
bool DamiaoMotor_GetHardwareControlMode(DamiaoMotorControlMode command_mode,
                                        DamiaoHardwareControlMode* hardware_mode);

void DamiaoMotor_Control_Update(DamiaoMotor* motor);
void DamiaoMotor_UpdateConnection(DamiaoMotor* motor);
bool DamiaoMotor_Enable(DamiaoMotor* motor);
bool DamiaoMotor_Disable(DamiaoMotor* motor);
void DamiaoMotor_ClearError(DamiaoMotor* motor);
void DamiaoMotor_SaveZeroPosition(DamiaoMotor* motor);
void DamiaoMotor_ClearCommand(DamiaoMotor* motor);
bool DamiaoMotor_Transmit(DamiaoMotor* motor);

/* Parameter access is asynchronous.  A matching response updates
 * motor->config from Process_Damiao_Motor_Frame(). */
bool DamiaoMotor_ReadUInt32Parameter(DamiaoMotor* motor, uint8_t rid);
bool DamiaoMotor_WriteUInt32Parameter(DamiaoMotor* motor, uint8_t rid, uint32_t value);
bool DamiaoMotor_SaveParameters(DamiaoMotor* motor);
bool DamiaoMotor_RequestHardwareControlMode(DamiaoMotor* motor,
                                            DamiaoHardwareControlMode mode);
bool DamiaoMotor_IsHardwareControlModeReady(const DamiaoMotor* motor,
                                            DamiaoHardwareControlMode mode);
void DamiaoMotor_MarkHardwareControlModeTimeout(DamiaoMotor* motor);

void DamiaoMotor_UnpackFeedback(DamiaoMotor* motor, const uint8_t* data, uint8_t len);
bool Process_Damiao_Motor_Frame(uint16_t id, const uint8_t *data, uint8_t len, DamiaoMotor *motor);

#endif
