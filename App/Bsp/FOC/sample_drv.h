#ifndef __SAMPLE_DRV_H
#define __SAMPLE_DRV_H

#include <stdint.h>

/* 每 1 ms 取一组新样本，50 组完成零点校准。 */
#define SAMPLE_OFFSET_COUNT 50U

/* 仅用于波形观察：20 kHz 更新时截止频率约 163 Hz。 */
#define PHASE_CURRENT_VIEW_LPF_FACTOR 0.05f

typedef struct
{
    int8_t CurrentDir;    // 采样极性，+1 或 -1
    volatile uint8_t CalibEndFlag; // 主循环置位，ADC 中断读取
    volatile uint8_t OffsetSampleReady; // ADC 中断置位，主循环取样时清零
    uint16_t OffsetCnt;   // 累计的校准样本数
    int32_t BusOffset;    // 上电母线平均 ADC 码，校准期间为累加值
    int32_t IuOffset;     // U 相零电流 ADC 码，校准期间为累加值
    int32_t IvOffset;     // V 相零电流 ADC 码，校准期间为累加值
    int32_t IwOffset;     // W 相由重建得出，偏置为零
    int32_t BusRaw;       // 母线 ADC 原始码
    int32_t IuRaw;        // U 相 ADC 原始码
    int32_t IvRaw;        // V 相 ADC 原始码
    int32_t IwRaw;        // W 相重建的有符号 ADC 码差，极性换算前
    float IuReal;         // U 相电流 (A)，从逆变器流向电机为正
    float IvReal;         // V 相电流 (A)
    float IwReal;         // W 相重建电流 (A)
    float IuViewLPF;      // U 相观察滤波值 (A)
    float IvViewLPF;      // V 相观察滤波值 (A)
    float IwViewLPF;      // W 相观察滤波值 (A)
    float BusReal;        // 实时母线电压 (V)
    float BusCalibReal;   // 上电母线电压基线 (V)
    float BusChange;      // 实时母线电压相对上电基线的变化 (V)
    float BusFactor;      // 每个 ADC 码对应的母线电压 (V/count)
    float CurrentFactor;  // 每个 ADC 码对应的相电流 (A/count)
    uint16_t AdcBuff[6];  // 前三项依次为 U、V、母线的原始码
} SAMPLE_STRUCT;

/* 在启用 PWM 时基前调用，重置零点累计和换算系数。 */
void SampleDrv_Init(SAMPLE_STRUCT *sample);

/* 每次 ADC 序列完成后保存原始码，完成零点校准后更新物理量。 */
void SampleDrv_Update(SAMPLE_STRUCT *sample, uint16_t u_raw, uint16_t v_raw, uint16_t bus_raw);

/* 六路门极关断时，每 1 ms 调用一次，只累计新样本。 */
void Calculate_Adc_Offset(SAMPLE_STRUCT *sample);
/* 用本次 U/V 原始码和已校准偏置换算三相电流。 */
void Calculate_Phase_Current(SAMPLE_STRUCT *sample);
void Calculate_Bus_Voltage(SAMPLE_STRUCT *sample);

#endif
