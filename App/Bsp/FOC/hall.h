#ifndef __HALL_H
#define __HALL_H

#include <stdint.h>

typedef enum
{
    HALL_STUDY_IDLE = 0,
    HALL_STUDY_ALIGN,
    HALL_STUDY_CW,
    HALL_STUDY_REVERSE_WAIT,
    HALL_STUDY_CCW,
    HALL_STUDY_DONE,
    HALL_STUDY_FAILED
} HALL_STUDY_STATE;

typedef struct
{
    HALL_STUDY_STATE State;
    uint32_t ElapsedMs;
    uint32_t AngleCdeg;         // 给定电角度，单位 0.01°
    uint32_t TravelCdeg;        // 本次扫角的累计行程，单位 0.01°
    float Ud;
    float CwEdgeDeg[8];          // 两方向均以正转进入该边界后的霍尔码为下标
    float CcwEdgeDeg[8];
    uint8_t PreviousCode;
    uint8_t CapturedMask;       // 本次扫角已记录的边界
} HALL_STUDY_STRUCT;

typedef struct
{
    uint8_t CWhallcodes[8];      // 正转霍尔码表，bit2~bit0 对应 HU、HV、HW
    uint8_t CCWhallcodes[8];     // 反转霍尔码表，bit2~bit0 对应 HU、HV、HW
    uint8_t NextCWhallcodes[8];  // 下一个正转霍尔码表，bit2~bit0 对应 HU、HV、HW
    uint8_t NextCCWhallcodes[8]; // 下一个反转霍尔码表，bit2~bit0 对应 HU、HV、HW
    uint8_t PreCWhallcodes[8];   // 上一个正转霍尔码表，bit2~bit0 对应 HU、HV、HW
    uint8_t PreCCWhallcodes[8];  // 上一个反转霍尔码表，bit2~bit0 对应 HU、HV、HW

    
    uint32_t EdgeTick;           // 最近有效边沿的 PCA1 时间戳，单位 us
    uint32_t EdgeInterval;       // 相邻有效边沿间隔，单位 us
    float ElecAngleDeg;          // 估算电角度，范围 [0, 360)
    volatile uint8_t Code;       // ADC 中断更新，bit2~bit0 对应 HU、HV、HW
    int8_t Direction;            // +1 正转，-1 反转，0 未判定
    float BoundaryDeg[8];       // 已校准的正转进入边界角，以霍尔码为下标
    HALL_STUDY_STRUCT Study;
} E_HALL_STRUCT;

void Hall_Port_Init(void);
void Hall_Init(E_HALL_STRUCT *Hall);
void Hall_Angle_Study(E_HALL_STRUCT *Hall);
void Hall_Angle_Update(E_HALL_STRUCT *Hall);
#endif
