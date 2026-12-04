#ifndef __FOC_CONTROL_H
#define __FOC_CONTROL_H
#include "foc_drv.h"
#include "sample_drv.h"
#include "hall.h"
/******************错误码*********************/
typedef enum
{
    NONE_ERR = 0,     // 无错误
    ADC_CALIB_ERR,    // ADC校准错误
    ENCODER_ERR,      // 编码器错误
    POWER_VOLT_ERR,   // 欠压或过压
    OVER_CURRENT_ERR, // 过流
    TEMPERATURE_ERR,  // 温度过高
    PWM_FAULT_ERR,    // 检测到 MCM 硬件故障
    HALL_STUDY_ERR    // 霍尔自学习码序、边沿或扫角行程异常
} MOTOR_ERROR_CODE;
/******************运行状态*********************/
typedef enum
{
    ADC_CALIB = 0,             // ADC校准
    POWER_CHAGE,               // 高侧驱动自举电容预充电
    READY,                     // 准备就绪
    MOTOR_ERROR,               // 故障报错
    MOTOR_IDENTIFY,            // 参数辨识
    MOTOR_SENSORUSE,           // 有感控制
    MOTOR_SENSORLESS,          // 无感控制
    MOTOR_SOFT_ANGLE_OPEN_LOOP, // 软件电角度开环运行
    MOTOR_CURRENT_OPEN_LOOP     // 电流开环运行
} MOTOR_RUN_STATE;
/******************电机控制指令*********************/
typedef enum
{
    MOTOR_CTRL_CW = 0, // 正转
    MOTOR_CTRL_CCW     // 反转
} MOTOR_CTRL_DIR;
/****************电机内部参数辨识状态*******************/
typedef enum
{
    HALL_ROTOR_ALIGN = 0,      // HALL角度对齐
    ENCODER_ROTOR_ALIGN,       // 编码器对齐
    RESISTANCE_IDENTIFICATION, // 相电阻识别
    INDUCTANCE_IDENTIFICATION, // 相电感识别
} IDENTIFY_STATE;
/***************运行模式************** */
typedef enum
{
    SOFT_ANGLE_OPEN_LOOP = 0,     // 纯开环软件给角度
    CURRENT_OPEN_LOOP,            // 电流开环
    CURRENT_CLOSE_LOOP,           // 电流闭环
    SPEED_CURRENT_CLOSE_LOOP,     // 速度电流闭环
    POS_SPEED_CURRENT_CLOSE_LOOP, // 位置速度电流闭环
    HALL_ANGLE_STUDY               // 霍尔边界角自学习
} MOTOR_CTRL_MODE;

/****************有感运行模式*******************/
#define ENCODER_CALIB 0X00 // 编码器校准

/****************无感运行模式*******************/
#define STRONG_DRAG_CURRENT_OPEN 0X05           // 电流开环强拖
#define STRONG_DRAG_CURRENT_CLOSE 0X06          // 电流闭环强拖
#define STRONG_DRAG_SMO_SPEED_CURRENT_LOOP 0X07 // 强拖切滑膜速度电流闭环
#define HFI_CURRENT_CLOSE 0X08                  // 电流闭环高频注入（测试HFI角度收敛效果）
#define HFI_SPEED_CURRENT_CLOSE 0X09            // 高频注入速度电流闭环
#define HFI_POS_SPEED_CURRENT_CLOSE 0X0A        // 高频注入位置速度电流闭环
#define HFI_SMO_SPEED_CURRENT_CLOSE 0X0B
#define SOFT_OPEN_LOOP 0X0F // 纯软件开环，不校准转子位置，直接给定Uq电压驱动
/******************无感通用运行模式*********************/
typedef enum
{
    OPEN_LOOP = 0, // 开环
    CLOSE_LOOP     // 闭环
} GENERAL_MODE;

typedef struct
{
    MOTOR_RUN_STATE RunState; // 运行状态
    MOTOR_ERROR_CODE ErrorCode;
    uint8_t RunMode;   // 运行模式
    uint16_t ChargeMs; // 自举预充剩余时间 (ms)
} MOTOR_STRUCT;

typedef struct
{
    IDENTIFY_STATE State;
    uint8_t Flag;
    uint8_t EndFlag;     // 辨识完成标志
    uint16_t Count;      // 计数
    uint16_t WaitTim;    // 等待时间
                         // float Rs;            // 相电阻
                         // float Ls;            // 相电感
                         // float Lq;            // q轴电感
                         // float Ld;            // d轴电感
                         // float Flux;          // 磁链
                         // float LsSum;         // 电感累计值
                         // float CurMax;        // 最大识别电流
                         // float CurSum;        // 电流累计值
                         // float CurAverage[2]; // 电流平均值
    float VoltageSet[2]; // 电压给定值
} IDENTIFY_STRUCT;

typedef struct
{
    // uint8_t PWM_Refresh_Flag; // PWM刷新周期标志位
    MOTOR_STRUCT Motor;
    SAMPLE_STRUCT Sample;
    MOTOR_CTRL_MODE CtrMode; // 控制模式
    MOTOR_CTRL_DIR Dir;      // 控制方向
    E_HALL_STRUCT Hall;      // 霍尔角度参数
    IDENTIFY_STATE Identify_type; // 电机角度来源
    // E_ANGLE_STRUCT EAngle;
    // E_HALL_STRUCT HAangle;//HALL角度参数
    FOC_STRUCT FocCrtl;
    // PID_STRUCT IqPid;
    // PID_STRUCT IdPid;
    // PID_STRUCT SpdPid;
    // SPEED_STRUCT Speed;
    // TSHAPEDACCDEC_STRUCT TAccDec;
} MOTORCONTROL_STRUCT;

extern FOC_STRUCT FocCrtl;
extern MOTORCONTROL_STRUCT foc; // 采样结果统一存入 foc.Sample
void Current_Open_Loop(void);
void Foc_SystemInit(void);
void Foc_Background_Process(void);
/* 通过 foc 执行软件电角度开环，每 1 ms 调用一次。 */
void Soft_Angel_Open_Loop(MOTOR_CTRL_MODE mode);
/* 主循环每 1 ms 调用一次，推进上电校准、自举预充和运行控制。 */
void Foc_Sys_Ctrl(MOTORCONTROL_STRUCT *PMotor);
void Foc_Motor_Ctrl(MOTOR_CTRL_DIR cmd, MOTOR_RUN_STATE state, uint8_t mode);
uint16_t Encoder_Data_Get(void);
#endif
