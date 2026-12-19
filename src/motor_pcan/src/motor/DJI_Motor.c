/**
 * @file    DJI_Motor.c
 * @brief   DJI CAN motor driver source file.
 * @author  Zhexuan Xu 15779212418@qq.com
 * @date    2026-04-05
 */

#include "motor_pcan/motor/DJI_Motor.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"

static void DJIMotor_ConfigType(DJIMotor* dji_motor);
static bool DJIMotor_FeedbackCheck(DJIMotor* motor);
static float DJIMotor_GetCurrentLimit(const DJIMotor* motor);


/* ========================== Common motor logic ========================== */

/**
 * @brief  初始化 DJI 电机对象和默认 PID 参数
 * @param  dji_motor: DJI 电机对象指针
 * @param  type:      电机型号
 * @param  can_id:    DJI 电机反馈 ID (1 ~ 8)
 * @retval 无
 */
void DJI_Motor_Init(DJIMotor* dji_motor, DJIMotorType type, uint8_t can_id) {
    if (dji_motor == NULL)
        return;

    memset(dji_motor, 0, sizeof(DJIMotor));

    /* 型号取值范围由 System/Config.c 的绑定表在启动时校验。 */
    if (can_id<1U || can_id>8U || (type != DJI_MOTOR_TYPE_2006 && type != DJI_MOTOR_TYPE_3508)) {
        return;
    }

    dji_motor->Motor.ID = can_id;
    dji_motor->Type = type;

    DJIMotor_ConfigType(dji_motor);
}

/**
 * @brief  更新一次控制计算并刷新电流期望
 * @param  DJIMotor: DJI 电机对象指针
 * @retval 无
 */
void DJIMotor_Control_Update(DJIMotor* DJIMotor) {
    float current_limit;

    if (DJIMotor == NULL)
        return;

    if (!DJIMotor_FeedbackCheck(DJIMotor)) {
        DJIMotor->Motor.CurTar = 0.0f;
        return;
    }

    switch (DJIMotor->Motor.mode) {
        case MOTOR_POSITION:
            DJIMotor->Motor.SpeedTar =
                Pid_Regulate_Auto(DJIMotor->Motor.PosTar, DJIMotor->Motor.PosMea, &DJIMotor->PID.PosPID);

            /* fall through */
        case MOTOR_SPEED:
            DJIMotor->Motor.CurTar =
                Pid_Regulate_Auto(DJIMotor->Motor.SpeedTar, DJIMotor->Motor.SpeedMea, &DJIMotor->PID.SpeedPID);
            break;

        case MOTOR_CURRENT:
            break;

        default:
            /* MOTOR_IDLE / MOTOR_ERROR：无输出。 */
            DJIMotor->Motor.CurTar = 0.0f;
            break;
    }

    current_limit = DJIMotor_GetCurrentLimit(DJIMotor);
    if (!isfinite(DJIMotor->Motor.CurTar)) {
        DJIMotor->Motor.CurTar = 0.0f;
    } else if (DJIMotor->Motor.CurTar > current_limit) {
        DJIMotor->Motor.CurTar = current_limit;
    } else if (DJIMotor->Motor.CurTar < -current_limit) {
        DJIMotor->Motor.CurTar = -current_limit;
    }
}

/**
 * @brief  通过一帧 CAN 报文发送 4 路 DJI 电机电流命令
 * @param  motor_group: 电机控制分组 (1 ~ 4 或 5 ~ 8)
 * @param  bus_id:      CAN 总线编号
 * @param  current1:    分组内第 1 路电机电流命令 (-16384 ~ 16384)
 * @param  current2:    分组内第 2 路电机电流命令 (-16384 ~ 16384)
 * @param  current3:    分组内第 3 路电机电流命令 (-16384 ~ 16384)
 * @param  current4:    分组内第 4 路电机电流命令 (-16384 ~ 16384)
 * @retval 无
 */
void DJI_PackCurrents(uint8_t buffer[8], int16_t current1, int16_t current2, int16_t current3, int16_t current4) {
    if (buffer == NULL) return;
    buffer[0] = (uint8_t)((current1 >> 8) & 0xFF);
    buffer[1] = (uint8_t)(current1 & 0xFF);
    buffer[2] = (uint8_t)((current2 >> 8) & 0xFF);
    buffer[3] = (uint8_t)(current2 & 0xFF);
    buffer[4] = (uint8_t)((current3 >> 8) & 0xFF);
    buffer[5] = (uint8_t)(current3 & 0xFF);
    buffer[6] = (uint8_t)((current4 >> 8) & 0xFF);
    buffer[7] = (uint8_t)(current4 & 0xFF);

}

bool DJI_Can_Set(DJICanMotorGroup motor_group, DJISendFunction send, void* context,
                 int16_t current1, int16_t current2, int16_t current3, int16_t current4) {
    uint8_t buffer[8];
    if (send == NULL || (motor_group != DJI_CAN_MOTOR_GROUP_1_4 && motor_group != DJI_CAN_MOTOR_GROUP_5_8)) return false;
    DJI_PackCurrents(buffer,current1,current2,current3,current4);
    return send(context,(uint16_t)motor_group,buffer,8);
}

/**
 * @brief  解析一帧 DJI 电机反馈报文
 * @param  Frame_Process: 接收到的 FDCAN 帧指针
 * @param  DJIMotor:      DJI 电机对象指针
 * @retval 无
 */
void Process_DJI_Frame(uint32_t id, bool extended, const uint8_t* data, uint8_t length, DJIMotor* DJIMotor) {
    int distance;
    uint16_t expected_id;
    uint16_t temp_angle;
    int16_t temp_speed;
    int16_t temp_current;

    if (data == NULL || DJIMotor == NULL ||
        extended ||
        length != 8U || DJIMotor->Motor.ID < 1U ||
        DJIMotor->Motor.ID > 8U)
        return;

    expected_id = DJI_CAN_STDID_FEEDBACK_BASE + DJIMotor->Motor.ID;
    if (id != expected_id)
        return;

    distance = 0;
    temp_angle = (uint16_t)(data[0] << 8 | data[1]);
    temp_speed = (int16_t)(data[2] << 8 | data[3]);
    temp_current = (int16_t)(data[4] << 8 | data[5]);

    if (temp_angle >= DJI_MOTOR_ENCODER_RESOLUTION)
        return;

    DJIMotor->Motor.connected = DJI_MOTOR_RX_ONLINE;
    DJIMotor->Motor.data.rx_count++;
    DJIMotor->Motor.data.lost_count = 0U;

    if (!DJIMotor->Motor.data.feedback_initialized) {
        DJIMotor->Motor.PreEncoder = temp_angle;
        DJIMotor->Motor.Encoder = temp_angle;
        DJIMotor->Motor.data.feedback_initialized = true;
    } else {
        DJIMotor->Motor.PreEncoder = DJIMotor->Motor.Encoder;
        DJIMotor->Motor.Encoder = temp_angle;
    }

    DJIMotor->Motor.PrePos = DJIMotor->Motor.PosMea;

    distance = (int)DJIMotor->Motor.Encoder - (int)DJIMotor->Motor.PreEncoder;
    if (abs(distance) > DJI_MOTOR_ENCODER_HALF_RANGE) {
        distance = distance - distance / abs(distance) * DJI_MOTOR_ENCODER_RESOLUTION;
    }

    DJIMotor->Motor.PosMea += (float)distance * DJIMotor->Motor.data.PosScale;
    DJIMotor->Motor.SpeedMea = (float)temp_speed * DJIMotor->Motor.data.SpeedScale;
    DJIMotor->Motor.CurMea = (float)temp_current;
    DJIMotor->Motor.Temperature = data[6];
}

/* ========================== Common helper functions ========================== */

/**
 * @brief  配置电机型号相关换算系数和默认 PID 参数
 * @param  dji_motor: DJI 电机对象指针
 * @retval 无
 */
static void DJIMotor_ConfigType(DJIMotor* dji_motor) {
    DJIMotor_PID* pid = &dji_motor->PID;

    pid->PosPID.Kp = 5.0f;
    pid->PosPID.Ki = 0.005f;
    pid->PosPID.Kd = 0.10f;
    pid->PosPID.Integral = 0;
    pid->PosPID.LimitIntegral = 0.0f;
    pid->PosPID.LimitOutput = 0.0f;
    pid->PosPID.PreError = 0;

    pid->SpeedPID.Kp = 50.0f;
    pid->SpeedPID.Ki = 0.1f;
    pid->SpeedPID.Kd = 0.0f;
    pid->SpeedPID.Integral = 0;
    pid->SpeedPID.LimitIntegral = 500.0f;
    pid->SpeedPID.PreError = 0;

    switch (dji_motor->Type) {
        case DJI_MOTOR_TYPE_3508:
            dji_motor->Motor.data.PosScale = DJI_MOTOR_3508_POSITION_SCALE;
            dji_motor->Motor.data.SpeedScale = DJI_MOTOR_3508_SPEED_SCALE;
            pid->SpeedPID.LimitOutput = DJI_MOTOR_3508_SPEED_PID_LIMIT;
            break;

        case DJI_MOTOR_TYPE_2006:
            dji_motor->Motor.data.PosScale = DJI_MOTOR_2006_POSITION_SCALE;
            dji_motor->Motor.data.SpeedScale = DJI_MOTOR_2006_SPEED_SCALE;
            pid->SpeedPID.LimitOutput = DJI_MOTOR_2006_SPEED_PID_LIMIT;
            break;
    }

    memset(&pid->ReservePID, 0, sizeof(PIDStructTypedef));
}

/**
 * @brief  检查 DJI 电机反馈是否在线
 * @param  motor: DJI 电机对象指针
 * @retval true 反馈在线或短暂丢帧仍在容忍范围内
 * @retval false 从未收到反馈或连续丢帧超限
 */
static bool DJIMotor_FeedbackCheck(DJIMotor* motor) {
    if (motor == NULL)
        return false;

    if (motor->Motor.data.rx_count == 0U) {
        motor->Motor.connected = DJI_MOTOR_RX_OFFLINE;
        return false;
    }

    if (motor->Motor.data.rx_count != motor->Motor.data.rx_last) {
        motor->Motor.data.rx_last = motor->Motor.data.rx_count;
        motor->Motor.data.lost_count = 0U;
        motor->Motor.connected = DJI_MOTOR_RX_ONLINE;
        return true;
    }

    if (motor->Motor.data.lost_count < UINT16_MAX)
        motor->Motor.data.lost_count++;

    if (motor->Motor.data.lost_count >= DJI_MOTOR_FEEDBACK_LOST_LIMIT) {
        motor->Motor.connected = DJI_MOTOR_RX_OFFLINE;
        return false;
    }

    return true;
}

static float DJIMotor_GetCurrentLimit(const DJIMotor* motor) {
    if (motor != NULL && motor->Type == DJI_MOTOR_TYPE_3508)
        return DJI_MOTOR_3508_SPEED_PID_LIMIT;
    return DJI_MOTOR_2006_SPEED_PID_LIMIT;
}
