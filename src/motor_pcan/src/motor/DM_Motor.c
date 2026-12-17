/**
 * @file    DM_Motor.c
 * @brief   达妙伺服电机驱动库实现
 * @author  Zhexuan Xu 15779212418@qq.com
 * @date    2026-04-06
 */
#include "motor_pcan/motor/DM_Motor.h"
#include <math.h>
#include <string.h>

#define DAMIAO_CMD_MOTOR_ENABLE 0xFCU
#define DAMIAO_CMD_MOTOR_DISABLE 0xFDU
#define DAMIAO_CMD_SAVE_ZERO 0xFEU
#define DAMIAO_CMD_CLEAR_ERROR 0xFBU

// 定义内部使用的宏函数
#define LIMIT_MIN_MAX(x, min, max) (((x) <= (min)) ? (min) : (((x) >= (max)) ? (max) : (x)))
#define FLOAT_TO_UINT(x, x_min, x_max, bits) \
    ((int)(((x) - (x_min)) * ((float)((1 << (bits)) - 1)) / ((x_max) - (x_min))))
#define UINT_TO_FLOAT(x_int, x_min, x_max, bits) \
    (((float)(x_int)) * ((x_max) - (x_min)) / ((float)((1 << (bits)) - 1)) + (x_min))
static bool DamiaoMotor_SendFrame(DamiaoMotor* motor, uint32_t id, const uint8_t* data, uint8_t len, bool stop);
static bool DamiaoMotor_SendCommand(DamiaoMotor* motor, uint8_t command);
static bool DamiaoMotor_ProcessParameterResponse(DamiaoMotor* motor,
                                                 const uint8_t* data,
                                                 uint8_t len);
static uint8_t DamiaoMotor_PackMITCommand(const DamiaoMotor* motor, float pos, float vel, float tor,
                                          float kp, float kd, uint8_t* buffer);
static uint8_t DamiaoMotor_PackMIT(DamiaoMotor* motor, uint8_t* buffer);
static uint8_t DamiaoMotor_PackZeroMIT(DamiaoMotor* motor, uint8_t* buffer);

/**
 * @brief 判断驱动是否支持指定的达妙电机型号。
 * @param type 电机型号。
 *
 * @return 支持状态。
 *     - <em>0</em> 不支持。
 *     - <em>1</em> 支持。
 */
uint8_t DamiaoMotor_IsTypeSupported(DamiaoMotorType type) {
    return (type == DAMIAO_MOTOR_TYPE_DM4310 ||
            type == DAMIAO_MOTOR_TYPE_DM_J4340_2EC) ? 1U : 0U;
}

/**
 * @brief 判断电机是否支持指定的软件控制模式。
 * @param motor 电机对象。
 * @param mode 待检查的控制模式。
 *
 * @return 支持状态。
 *     - <em>0</em> 参数无效或模式不受支持。
 *     - <em>1</em> 模式受支持。
 */
uint8_t DamiaoMotor_IsControlModeSupported(const DamiaoMotor* motor,
                                           DamiaoMotorControlMode mode) {
    if (motor == NULL || DamiaoMotor_IsTypeSupported(motor->type) == 0U)
        return 0U;

    /* Only MIT wire protocol modes are enabled in this project. */
    return (mode == DAMIAO_CTRL_STOP || mode == DAMIAO_CTRL_MIT ||
            mode == DAMIAO_CTRL_MIT_POS || mode == DAMIAO_CTRL_MIT_POS_SPD) ? 1U : 0U;
}

/**
 * @brief 将软件控制模式转换为电机固件使用的硬件控制模式。
 * @param command_mode 软件控制模式。
 * @param[out] hardware_mode 转换后的硬件控制模式。
 *
 * @return 转换结果。
 *     - <em>false</em> 参数无效或模式不能转换。
 *     - <em>true</em> 转换成功。
 */
bool DamiaoMotor_GetHardwareControlMode(DamiaoMotorControlMode command_mode,
                                        DamiaoHardwareControlMode* hardware_mode) {
    if (hardware_mode == NULL)
        return false;

    switch (command_mode) {
        case DAMIAO_CTRL_MIT:
        case DAMIAO_CTRL_MIT_POS:
        case DAMIAO_CTRL_MIT_POS_SPD:
            *hardware_mode = DAMIAO_HW_CTRL_MIT;
            return true;

        case DAMIAO_CTRL_STOP:
        default:
            *hardware_mode = DAMIAO_HW_CTRL_UNKNOWN;
            return false;
    }
}

/**
 * @brief 初始化电机对象并装载对应型号的 MIT 映射范围。
 * @param motor 电机对象。
 * @param type 电机型号。
 * @param can_bus CAN 总线编号，保留用于标识电机所属总线。
 * @param id 电机 CAN ID。
 */
void DamiaoMotor_Init(DamiaoMotor* motor, DamiaoMotorType type, uint8_t can_bus, uint16_t id) {
    if (motor == NULL)
        return;

    memset(motor, 0, sizeof(DamiaoMotor));
    motor->can_bus = can_bus;
    motor->id = id;
    motor->mst_id = DAMIAO_MASTER_ID;
    motor->type = type;
    motor->ctrl_mode = DAMIAO_CTRL_STOP;  // 默认停止；使能和发送策略由上层任务负责。

    switch (type) {
        case DAMIAO_MOTOR_TYPE_DM4310:
            motor->limit = (DamiaoMotorLimit){
                DM4310_P_MIN, DM4310_P_MAX,
                DM4310_V_MIN, DM4310_V_MAX,
                DM4310_T_MIN, DM4310_T_MAX,
                DM4310_KP_MIN, DM4310_KP_MAX,
                DM4310_KD_MIN, DM4310_KD_MAX,
            };
            break;

        case DAMIAO_MOTOR_TYPE_DM_J4340_2EC:
            motor->limit = (DamiaoMotorLimit){
                DM_J4340_2EC_P_MIN, DM_J4340_2EC_P_MAX,
                DM_J4340_2EC_V_MIN, DM_J4340_2EC_V_MAX,
                DM_J4340_2EC_T_MIN, DM_J4340_2EC_T_MAX,
                DM_J4340_2EC_KP_MIN, DM_J4340_2EC_KP_MAX,
                DM_J4340_2EC_KD_MIN, DM_J4340_2EC_KD_MAX,
            };
            break;

        default:
            break;
    }
}

/**
 * @brief 根据当前控制模式更新速度或扭矩控制量。
 * @param motor 电机对象。
 */
void DamiaoMotor_Control_Update(DamiaoMotor* motor) {
    if (motor == NULL)
        return;

    if (DamiaoMotor_IsControlModeSupported(motor, motor->ctrl_mode) == 0U)
        return;

    switch (motor->ctrl_mode) {
        case DAMIAO_CTRL_MIT_POS:
            motor->W = Pid_Regulate_Auto(motor->Pos, motor->rx_Pos, &motor->PID.PosPID);

            motor->W = LIMIT_MIN_MAX(motor->W, motor->limit.v_min, motor->limit.v_max);
            /* Keep the project-configured MIT feedforward torque in T. */
            motor->flag.safe_switch = 1;
            break;

        case DAMIAO_CTRL_MIT_POS_SPD:
            motor->W = Pid_Regulate_Auto(motor->Pos, motor->rx_Pos, &motor->PID.PosPID);

            motor->T = Pid_Regulate_Auto(motor->W, motor->rx_W, &motor->PID.SpeedPID);

            motor->T = LIMIT_MIN_MAX(motor->T, motor->limit.t_min, motor->limit.t_max);
            motor->flag.safe_switch = 1;
            break;

        case DAMIAO_CTRL_MIT:
            if (motor->flag.safe_switch) {
                motor->Pos = motor->rx_Pos;  // 切回MIT模式时，默认以当前位置为目标位置
                motor->W = 0.0f;
                motor->T = 0.0f;
                motor->flag.safe_switch = 0;
            }
            break;

        case DAMIAO_CTRL_STOP:
            motor->W = 0.0f;
            motor->T = 0.0f;
            motor->Pos = motor->rx_Pos;
            break;

        default:
            break;
    }
}

/**
 * @brief 向电机发送使能命令。
 * @param motor 电机对象。
 *
 * @return 发送结果。
 *     - <em>false</em> 参数无效或发送失败。
 *     - <em>true</em> 使能命令成功提交。
 */
bool DamiaoMotor_Enable(DamiaoMotor* motor) {
    return motor != NULL && DamiaoMotor_SendCommand(motor, DAMIAO_CMD_MOTOR_ENABLE);
}

/**
 * @brief 向电机发送失能命令，并清除当前运动指令。
 * @param motor 电机对象。
 *
 * @return 发送结果。
 *     - <em>false</em> 参数无效或发送失败。
 *     - <em>true</em> 失能命令成功提交。
 */
bool DamiaoMotor_Disable(DamiaoMotor* motor) {
    if (motor == NULL)
        return false;

    /* 失能只清除运动指令；ClearCommand 不触碰 K_P/K_W，配置增益因此保留。 */
    const bool sent = DamiaoMotor_SendCommand(motor, DAMIAO_CMD_MOTOR_DISABLE);
    DamiaoMotor_ClearCommand(motor);
    motor->ctrl_mode = DAMIAO_CTRL_STOP;
    return sent;
}

/**
 * @brief 向电机发送清除故障命令。
 * @param motor 电机对象。
 */
void DamiaoMotor_ClearError(DamiaoMotor* motor) {
    if (motor == NULL)
        return;

    DamiaoMotor_SendCommand(motor, DAMIAO_CMD_CLEAR_ERROR);
}

/**
 * @brief 请求电机将当前位置保存为机械零点。
 * @param motor 电机对象。
 */
void DamiaoMotor_SaveZeroPosition(DamiaoMotor* motor) {
    if (motor == NULL)
        return;

    DamiaoMotor_SendCommand(motor, DAMIAO_CMD_SAVE_ZERO);
}

/**
 * @brief 清除位置、速度、扭矩和电流指令。
 * @param motor 电机对象。
 *
 * @note MIT 增益 K_P 和 K_W 属于配置参数，本函数不会清除它们。
 */
void DamiaoMotor_ClearCommand(DamiaoMotor* motor) {
    if (motor == NULL)
        return;

    motor->T = 0.0f;
    motor->W = 0.0f;
    motor->Pos = 0.0f;
    motor->Current = 0.0f;
}

/**
 * @brief 异步请求读取一个 32 位电机参数。
 * @param motor 电机对象。
 * @param rid 参数寄存器 ID。
 *
 * @return 请求发送结果。
 *     - <em>false</em> 参数无效或发送失败。
 *     - <em>true</em> 读取请求成功提交。
 */
bool DamiaoMotor_ReadUInt32Parameter(DamiaoMotor* motor, uint8_t rid) {
    uint8_t data[8] = {0};

    if (motor == NULL)
        return false;

    data[0] = (uint8_t)(motor->id & 0xFFU);
    data[1] = (uint8_t)(motor->id >> 8U);
    data[2] = DAMIAO_PARAMETER_CMD_READ;
    data[3] = rid;

    motor->config.pending_command = DAMIAO_PARAMETER_CMD_READ;
    motor->config.pending_rid = rid;

    if (!DamiaoMotor_SendFrame(motor, DAMIAO_PARAMETER_CAN_ID, data, sizeof(data), false)) {
        motor->config.pending_command = 0U;
        motor->config.pending_rid = 0U;
        return false;
    }

    motor->config.tx_count++;
    return true;
}

/**
 * @brief 异步请求写入一个 32 位电机参数。
 * @param motor 电机对象。
 * @param rid 参数寄存器 ID。
 * @param value 待写入的参数值。
 *
 * @return 请求发送结果。
 *     - <em>false</em> 参数无效、控制模式不允许或发送失败。
 *     - <em>true</em> 写入请求成功提交。
 */
bool DamiaoMotor_WriteUInt32Parameter(DamiaoMotor* motor, uint8_t rid, uint32_t value) {
    uint8_t data[8] = {0};

    /* Do not let raw parameter writes switch the drive away from MIT. */
    if (motor == NULL || (rid == DAMIAO_PARAMETER_RID_CTRL_MODE &&
                          value != (uint32_t)DAMIAO_HW_CTRL_MIT))
        return false;

    data[0] = (uint8_t)(motor->id & 0xFFU);
    data[1] = (uint8_t)(motor->id >> 8U);
    data[2] = DAMIAO_PARAMETER_CMD_WRITE;
    data[3] = rid;
    data[4] = (uint8_t)(value & 0xFFU);
    data[5] = (uint8_t)((value >> 8U) & 0xFFU);
    data[6] = (uint8_t)((value >> 16U) & 0xFFU);
    data[7] = (uint8_t)((value >> 24U) & 0xFFU);

    motor->config.pending_command = DAMIAO_PARAMETER_CMD_WRITE;
    motor->config.pending_rid = rid;

    if (!DamiaoMotor_SendFrame(motor, DAMIAO_PARAMETER_CAN_ID, data, sizeof(data), false)) {
        motor->config.pending_command = 0U;
        motor->config.pending_rid = 0U;
        return false;
    }

    motor->config.tx_count++;
    return true;
}

/**
 * @brief 请求电机将当前参数保存到非易失存储器。
 * @param motor 电机对象。
 *
 * @return 请求发送结果。
 *     - <em>false</em> 参数无效或发送失败。
 *     - <em>true</em> 保存请求成功提交。
 */
bool DamiaoMotor_SaveParameters(DamiaoMotor* motor) {
    uint8_t data[8] = {0};

    if (motor == NULL)
        return false;

    data[0] = (uint8_t)(motor->id & 0xFFU);
    data[1] = (uint8_t)(motor->id >> 8U);
    data[2] = DAMIAO_PARAMETER_CMD_SAVE;

    if (!DamiaoMotor_SendFrame(motor, DAMIAO_PARAMETER_CAN_ID, data, sizeof(data), false))
        return false;

    motor->config.tx_count++;
    return true;
}

/**
 * @brief 请求电机切换到指定的硬件控制模式。
 * @param motor 电机对象。
 * @param mode 目标硬件控制模式，当前仅允许 MIT 模式。
 *
 * @return 请求发送结果。
 *     - <em>false</em> 参数或模式无效，或者发送失败。
 *     - <em>true</em> 模式配置请求成功提交。
 */
bool DamiaoMotor_RequestHardwareControlMode(DamiaoMotor* motor,
                                            DamiaoHardwareControlMode mode) {
    if (motor == NULL || mode != DAMIAO_HW_CTRL_MIT)
        return false;

    motor->config.requested_mode = mode;
    motor->config.state = DAMIAO_MODE_CONFIG_PENDING;

    if (!DamiaoMotor_WriteUInt32Parameter(motor,
                                          DAMIAO_PARAMETER_RID_CTRL_MODE,
                                          (uint32_t)mode)) {
        motor->config.state = DAMIAO_MODE_CONFIG_SEND_FAILED;
        return false;
    }

    return true;
}

/**
 * @brief 检查电机是否已经确认指定的硬件控制模式。
 * @param motor 电机对象。
 * @param mode 期望的硬件控制模式。
 *
 * @return 模式确认状态。
 *     - <em>false</em> 尚未确认或参数无效。
 *     - <em>true</em> 请求模式和确认模式一致。
 */
bool DamiaoMotor_IsHardwareControlModeReady(const DamiaoMotor* motor,
                                            DamiaoHardwareControlMode mode) {
    return motor != NULL && motor->config.state == DAMIAO_MODE_CONFIG_CONFIRMED &&
           motor->config.requested_mode == mode && motor->config.confirmed_mode == mode;
}

/**
 * @brief 将未完成的硬件模式配置标记为超时。
 * @param motor 电机对象。
 */
void DamiaoMotor_MarkHardwareControlModeTimeout(DamiaoMotor* motor) {
    if (motor != NULL && motor->config.state != DAMIAO_MODE_CONFIG_CONFIRMED) {
        motor->config.state = DAMIAO_MODE_CONFIG_TIMEOUT;
        motor->config.pending_command = 0U;
        motor->config.pending_rid = 0U;
    }
}

/**
 * @brief 根据当前控制模式打包并发送 MIT 控制帧。
 * @param motor 电机对象。
 *
 * @return 发送结果。
 *     - <em>false</em> 参数、控制模式或控制量无效，或者发送失败。
 *     - <em>true</em> 控制帧成功提交。
 */
bool DamiaoMotor_Transmit(DamiaoMotor* motor) {
    uint16_t can_id;
    uint8_t data[8] = {0};
    uint8_t len;

    if (motor == NULL)
        return false;

    if (DamiaoMotor_IsControlModeSupported(motor, motor->ctrl_mode) == 0U)
        return false;

    /*
     * The task owns enable/retry policy. Do not gate the first control frame
     * on feedback: some Damiao configurations answer only after that frame.
     */

    /* 本项目只启用 MIT 协议，所有模式共用基础 ID。 */
    switch (motor->ctrl_mode) {
        case DAMIAO_CTRL_STOP:
            len = DamiaoMotor_PackZeroMIT(motor, data);
            break;
        default: /* DAMIAO_CTRL_MIT / MIT_POS / MIT_POS_SPD */
            len = DamiaoMotor_PackMIT(motor, data);
            break;
    }

    if (len == 0)
        return false;

    can_id = motor->id;
    return DamiaoMotor_SendFrame(motor, can_id, data, len, false);
}

/**
 * @brief 解码电机反馈中的状态、位置、速度、扭矩和温度。
 * @param motor 电机对象。
 * @param data 指向反馈帧 8 字节有效载荷的指针。
 * @param len 有效载荷长度，至少为 8 字节。
 */







void DamiaoMotor_UnpackFeedback(DamiaoMotor* motor, const uint8_t* data, uint8_t len) {
    int p_int, v_int, t_int;

    if (motor == NULL || data == NULL || len < 8)
        return;

    motor->connected = (DamiaoMotorState)((data[0] >> 4) & 0x0F);
    p_int = ((int)data[1] << 8) | data[2];
    v_int = ((int)data[3] << 4) | (data[4] >> 4);
    t_int = (((int)data[4] & 0x0F) << 8) | data[5];
    {
        float pos_cycle = motor->limit.p_max - motor->limit.p_min;
        float pos_half_cycle = pos_cycle * 0.5f;
        float pos_raw = UINT_TO_FLOAT(p_int, motor->limit.p_min, motor->limit.p_max, 16);
        if (motor->rx_count == 0U) {
            motor->rx_Pos = pos_raw;
        } else {
            float delta = pos_raw - motor->Data.PosRaw;
            if (delta > pos_half_cycle) {
                delta -= pos_cycle;
            } else if (delta < -pos_half_cycle) {
                delta += pos_cycle;
            }

            motor->rx_Pos += delta;
        }
        motor->Data.PosRaw = pos_raw;
    }
    motor->rx_W = UINT_TO_FLOAT(v_int, motor->limit.v_min, motor->limit.v_max, 12);
    motor->rx_T = UINT_TO_FLOAT(t_int, motor->limit.t_min, motor->limit.t_max, 12);
    motor->rx_Tmos = (float)data[6];
    motor->rx_Tcoil = (float)data[7];
    motor->flag.feedback_ready = 1;
    motor->rx_count++;
    motor->flag.lost_count = 0U;
    motor->flag.connected = 1U;
}

/**
 * @brief 过滤并处理发往本电机对象的 CAN 反馈帧。
 * @param id 接收到的 11 位 CAN ID。
 * @param data 指向 CAN 帧有效载荷的指针。
 * @param len 有效载荷长度，达妙反馈要求为 8 字节。
 * @param motor 电机对象。
 * @return true 已更新有效运动状态，false 未更新运动状态。
 */
bool Process_Damiao_Motor_Frame(uint16_t id, const uint8_t *data, uint8_t len, DamiaoMotor *motor) {
    if (motor == NULL || data == NULL || id != motor->mst_id || len != 8)
        return false;
    if (DamiaoMotor_ProcessParameterResponse(motor, data, len))
        return false;
    if ((data[0] & 0x0F) != motor->id)
        return false;
    DamiaoMotor_UnpackFeedback(motor, data, len);
    return true;
}

/* ================== 内部函数实现 ================== */

/**
 * @brief 解析与当前挂起请求相匹配的参数响应。
 * @param motor 电机对象。
 * @param data 指向参数响应有效载荷的指针。
 * @param len 有效载荷长度，至少为 8 字节。
 *
 * @return 处理结果。
 *     - <em>false</em> 帧不是当前请求对应的参数响应。
 *     - <em>true</em> 参数响应已处理。
 */
static bool DamiaoMotor_ProcessParameterResponse(DamiaoMotor* motor,
                                                 const uint8_t* data,
                                                 uint8_t len) {
    uint16_t slave_id;
    uint32_t value;

    if (motor == NULL || data == NULL || len < 8U)
        return false;
    if ((data[2] != DAMIAO_PARAMETER_CMD_READ &&
         data[2] != DAMIAO_PARAMETER_CMD_WRITE) ||
        data[2] != motor->config.pending_command ||
        data[3] != motor->config.pending_rid) {
        return false;
    }

    slave_id = (uint16_t)data[0] | ((uint16_t)data[1] << 8U);
    if (slave_id != motor->id)
        return false;

    value = (uint32_t)data[4] |
            ((uint32_t)data[5] << 8U) |
            ((uint32_t)data[6] << 16U) |
            ((uint32_t)data[7] << 24U);

    motor->config.last_command = data[2];
    motor->config.last_rid = data[3];
    motor->config.last_value = value;
    motor->config.rx_count++;
    motor->config.pending_command = 0U;
    motor->config.pending_rid = 0U;

    if (data[3] == DAMIAO_PARAMETER_RID_CTRL_MODE &&
        motor->config.requested_mode == DAMIAO_HW_CTRL_MIT) {
        motor->config.confirmed_mode = value == DAMIAO_HW_CTRL_MIT ?
            DAMIAO_HW_CTRL_MIT : DAMIAO_HW_CTRL_UNKNOWN;
        if (motor->config.state == DAMIAO_MODE_CONFIG_PENDING) {
            motor->config.state =
                (motor->config.requested_mode == (DamiaoHardwareControlMode)value)
                    ? DAMIAO_MODE_CONFIG_CONFIRMED
                    : DAMIAO_MODE_CONFIG_RESPONSE_MISMATCH;
        }
    }

    return true;
}

/**
 * @brief 根据反馈计数更新电机连接状态。
 * @param motor 电机对象。
 *
 * @note 每调用一次且没有新反馈时丢失计数加一，达到阈值后标记离线。
 */
void DamiaoMotor_UpdateConnection(DamiaoMotor* motor) {
    if (motor == NULL)
        return;

    if (motor->rx_count == 0U) {
        motor->flag.connected = 0U;
        return;
    }

    if (motor->rx_count != motor->flag.rx_count_last) {
        motor->flag.rx_count_last = motor->rx_count;
        motor->flag.lost_count = 0U;
        motor->flag.connected = 1U;
        return;
    }

    if (motor->flag.lost_count < UINT16_MAX)
        motor->flag.lost_count++;

    if (motor->flag.lost_count >= DAMIAO_FEEDBACK_LOST_LIMIT)
        motor->flag.connected = 0U;
}

/**
 * @brief 通过上层注册的发送回调提交一帧经典 CAN 标准数据帧。
 * @param motor 电机对象。
 * @param id 11 位 CAN ID。
 * @param data 指向待发送有效载荷的指针。
 * @param len 有效载荷长度，最大为 8 字节。
 * @param stop 保留参数，当前 ROS 2 实现不使用。
 *
 * @return 发送结果。
 *     - <em>false</em> 参数无效、回调未注册或回调发送失败。
 *     - <em>true</em> CAN 帧成功提交。
 */
static bool DamiaoMotor_SendFrame(DamiaoMotor* motor, uint32_t id, const uint8_t* data, uint8_t len, bool stop) {
    (void)stop;
    if (motor == NULL || motor->send == NULL || id > 0x7FFU || len > 8 ||
        !motor->send(motor->send_context, (uint16_t)id, data, len))
        return false;
    ++motor->tx_count;
    return true;
}

/**
 * @brief 发送使能、失能、清错或设置零点等特殊命令。
 * @param motor 电机对象。
 * @param command 特殊命令码。
 *
 * @return 发送结果。
 *     - <em>false</em> 参数无效或发送失败。
 *     - <em>true</em> 特殊命令成功提交。
 */
static bool DamiaoMotor_SendCommand(DamiaoMotor* motor, uint8_t command) {
    uint8_t data[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, command};

    /* Current firmware receives enable/disable/error commands on the base
     * motor ID, independently of the selected motion-control frame ID. */
    return DamiaoMotor_SendFrame(motor, motor->id, data, 8, command == DAMIAO_CMD_MOTOR_DISABLE);
}

/**
 * @brief 将位置、速度、扭矩、Kp 和 Kd 编码为 MIT 控制帧。
 * @param motor 电机对象，用于取得量程和当前控制模式。
 * @param pos 目标位置，单位为 rad。
 * @param vel 目标速度，单位为 rad/s。
 * @param tor 目标扭矩，单位为 N·m。
 * @param kp MIT 位置增益。
 * @param kd MIT 速度增益。
 * @param[out] buffer 保存编码后的 8 字节有效载荷。
 *
 * @return 编码后的有效载荷长度。
 *     - <em>0</em> 存在非有限控制量，编码失败。
 *     - <em>8</em> 编码成功。
 */
static uint8_t DamiaoMotor_PackMITCommand(const DamiaoMotor* motor, float pos, float vel, float tor,
                                          float kp, float kd, uint8_t* buffer) {
    uint16_t pos_tmp;
    uint16_t vel_tmp;
    uint16_t kp_tmp;
    uint16_t kd_tmp;
    uint16_t tor_tmp;

    if (!isfinite(pos) || !isfinite(vel) || !isfinite(tor) || !isfinite(kp) || !isfinite(kd))
        return 0;

    pos = LIMIT_MIN_MAX(pos, motor->limit.p_min, motor->limit.p_max);
    vel = LIMIT_MIN_MAX(vel, motor->limit.v_min, motor->limit.v_max);
    tor = LIMIT_MIN_MAX(tor, motor->limit.t_min, motor->limit.t_max);
    kp = LIMIT_MIN_MAX(kp, motor->limit.kp_min, motor->limit.kp_max);
    kd = LIMIT_MIN_MAX(kd, motor->limit.kd_min, motor->limit.kd_max);

    switch (motor->ctrl_mode) {
        case DAMIAO_CTRL_MIT_POS:
            kp = 0.0f;
            break;

        case DAMIAO_CTRL_MIT_POS_SPD:
            kp = 0.0f;
            kd = 0.0f;
            break;

        default:
            break;
    }

    pos_tmp = (uint16_t)FLOAT_TO_UINT(pos, motor->limit.p_min, motor->limit.p_max, 16);
    vel_tmp = (uint16_t)FLOAT_TO_UINT(vel, motor->limit.v_min, motor->limit.v_max, 12);
    kp_tmp = (uint16_t)FLOAT_TO_UINT(kp, motor->limit.kp_min, motor->limit.kp_max, 12);
    kd_tmp = (uint16_t)FLOAT_TO_UINT(kd, motor->limit.kd_min, motor->limit.kd_max, 12);
    tor_tmp = (uint16_t)FLOAT_TO_UINT(tor, motor->limit.t_min, motor->limit.t_max, 12);

    buffer[0] = (uint8_t)(pos_tmp >> 8);
    buffer[1] = (uint8_t)(pos_tmp);
    buffer[2] = (uint8_t)(vel_tmp >> 4);
    buffer[3] = (uint8_t)(((vel_tmp & 0x0F) << 4) | (kp_tmp >> 8));
    buffer[4] = (uint8_t)(kp_tmp);
    buffer[5] = (uint8_t)(kd_tmp >> 4);
    buffer[6] = (uint8_t)(((kd_tmp & 0x0F) << 4) | (tor_tmp >> 8));
    buffer[7] = (uint8_t)(tor_tmp);
    return 8;
}

/**
 * @brief 使用电机对象中的当前控制量打包 MIT 控制帧。
 * @param motor 电机对象。
 * @param[out] buffer 保存编码后的 8 字节有效载荷。
 *
 * @return 编码后的有效载荷长度，0 表示编码失败，8 表示成功。
 */
static uint8_t DamiaoMotor_PackMIT(DamiaoMotor* motor, uint8_t* buffer) {
    return DamiaoMotor_PackMITCommand(motor, motor->Pos, motor->W, motor->T,
                                      motor->K_P, motor->K_W, buffer);
}

/**
 * @brief 打包零位置、零速度、零扭矩和零增益的 MIT 停止帧。
 * @param motor 电机对象。
 * @param[out] buffer 保存编码后的 8 字节有效载荷。
 *
 * @return 编码后的有效载荷长度，0 表示编码失败，8 表示成功。
 */
static uint8_t DamiaoMotor_PackZeroMIT(DamiaoMotor* motor, uint8_t* buffer) {
    return DamiaoMotor_PackMITCommand(motor, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, buffer);
}

