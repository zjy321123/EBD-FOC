#include "foc_test.h"
#include "foc_control.h"
#include "SEGGER_RTT.h"
#include "hall.h"
static void adc_sample_test(MOTORCONTROL_STRUCT *pMotor)
{
    // UVW三相电流原始ADC码
    //  SEGGER_RTT_printf(0, "ch:%d,%d,%d,%d\n", pMotor->Sample.IuRaw, pMotor->Sample.IvRaw, pMotor->Sample.IwRaw, pMotor->Sample.BusRaw);
    // UVW三相电流实际值，单位A，母线电压实际值，单位V
    //  SEGGER_RTT_printf(0, "ch:%.3f,%.3f,%.3f,%.2f\n", pMotor->Sample.IuReal, pMotor->Sample.IvReal, pMotor->Sample.IwReal, pMotor->Sample.BusReal);
}

static void hall_angle_test(MOTORCONTROL_STRUCT *pMotor)
{
    static uint8_t hall_code;
    // HALL值
    if (hall_code != pMotor->Hall.Code)
        SEGGER_RTT_printf(0, "hallcode:%d\n", pMotor->Hall.Code);
    hall_code = pMotor->Hall.Code;
}

void Foc_Dete_test(MOTORCONTROL_STRUCT *pMotor)
{
    // adc_sample_test(pMotor);
    hall_angle_test(pMotor);
}
