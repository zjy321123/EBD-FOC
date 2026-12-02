/**
 * @file sample_drv.c
 * @brief EBD14C-2910 V07 母线电压与三相电流采样换算
 */

#include "sh33f2811.h"
#include "sample_drv.h"
#include "foc_hardeware.h"

void SampleDrv_Init(SAMPLE_STRUCT *sample)
{
    *sample = (SAMPLE_STRUCT){0};
    sample->BusFactor = VBUS_FACTOR;
    sample->CurrentFactor = PHASE_CURRENT_FACTOR;
    sample->CurrentDir = PHASE_CURRENT_DIRECTION;
}

/* 只在门极关断、相电流为零时累计 U/V 偏置。母线均值作为上电电压基线。 */
void Calculate_Adc_Offset(SAMPLE_STRUCT *sample)
{
    if (sample->CalibEndFlag != 0U || sample->OffsetSampleReady == 0U)
    {
        return;
    }

    /* 短暂屏蔽中断，确保 U/V/母线来自同一组 ADC 数据。 */
    uint32_t irq_state = __get_PRIMASK();
    __disable_irq();
    int32_t u_raw = sample->IuRaw;
    int32_t v_raw = sample->IvRaw;
    int32_t bus_raw = sample->BusRaw;
    sample->OffsetSampleReady = 0U;
    __set_PRIMASK(irq_state);

    sample->IuOffset += u_raw;
    sample->IvOffset += v_raw;
    sample->BusOffset += bus_raw;
    sample->OffsetCnt++;

    if (sample->OffsetCnt == SAMPLE_OFFSET_COUNT)
    {
        /* 累加值均为非负 ADC 码。加半个分母后取整，减小偏置量化误差。 */
        sample->IuOffset = (sample->IuOffset + SAMPLE_OFFSET_COUNT / 2) / SAMPLE_OFFSET_COUNT;
        sample->IvOffset = (sample->IvOffset + SAMPLE_OFFSET_COUNT / 2) / SAMPLE_OFFSET_COUNT;
        sample->BusOffset = (sample->BusOffset + SAMPLE_OFFSET_COUNT / 2) / SAMPLE_OFFSET_COUNT;
        sample->BusCalibReal = sample->BusOffset * sample->BusFactor;
        sample->CalibEndFlag = 1U;
    }
}

/* U/V 经过零点和方向补偿后换算为 A。W 由三相电流之和为零重建。 */
void Calculate_Phase_Current(SAMPLE_STRUCT *sample)
{
    int32_t u_delta = sample->IuRaw - sample->IuOffset;
    int32_t v_delta = sample->IvRaw - sample->IvOffset;
    float signed_factor = sample->CurrentFactor * sample->CurrentDir;

    sample->IuReal = u_delta * signed_factor;
    sample->IvReal = v_delta * signed_factor;
    sample->IwReal = -sample->IuReal - sample->IvReal;
    sample->IwRaw = -u_delta - v_delta;

    /* 观察用低通。电流环使用未滤波的 IuReal/IvReal/IwReal。 */
    sample->IuViewLPF += PHASE_CURRENT_VIEW_LPF_FACTOR * (sample->IuReal - sample->IuViewLPF);
    sample->IvViewLPF += PHASE_CURRENT_VIEW_LPF_FACTOR * (sample->IvReal - sample->IvViewLPF);
    sample->IwViewLPF = -sample->IuViewLPF - sample->IvViewLPF;
}

/* 母线分压输出从零伏起算，BusOffset 仅用于比较上电时的母线电压。 */
void Calculate_Bus_Voltage(SAMPLE_STRUCT *sample)
{
    sample->BusReal = sample->BusRaw * sample->BusFactor;
    sample->BusChange = (sample->CalibEndFlag != 0U) ? sample->BusReal - sample->BusCalibReal : 0.0f;
}

void SampleDrv_Update(SAMPLE_STRUCT *sample, uint16_t u_raw, uint16_t v_raw, uint16_t bus_raw)
{
    /* PWM CMP1 的同一 ADC 序列：AN12(U) -> AN13(V) -> AN4(母线)。 */
    sample->AdcBuff[0] = u_raw;
    sample->AdcBuff[1] = v_raw;
    sample->AdcBuff[2] = bus_raw;
    sample->IuRaw = u_raw;
    sample->IvRaw = v_raw;
    sample->BusRaw = bus_raw;

    if (sample->CalibEndFlag == 0U)
    {
        sample->OffsetSampleReady = 1U;
        return;
    }

    Calculate_Bus_Voltage(sample);
    Calculate_Phase_Current(sample);
}
