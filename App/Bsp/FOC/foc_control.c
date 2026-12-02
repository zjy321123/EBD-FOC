
#include "foc_hardeware.h"
#include "foc_control.h"
#include "sample_drv.h"
#include "pwm.h"

MOTORCONTROL_STRUCT foc_motor;

static void Foc_HardwareInit(void)
{
}

static void Foc_SoftwareInit(void)
{
    foc_motor.Motor.RunState = ADC_CALIB;
    foc_motor.Motor.ErrorCode = NONE_ERR;
    foc_motor.Motor.ChargeMs = 0U;
    SampleDrv_Init(&foc_motor.Sample);
}
void Foc_SystemInit(void)
{
    Foc_SoftwareInit();
    Foc_HardwareInit();
}

void Foc_Sys_Ctrl(MOTORCONTROL_STRUCT *PMotor)
{
    switch (PMotor->Motor.RunState)
    {
    case ADC_CALIB:
        /* PWM_Init 已关断六路门极，每 1 ms 从最新一组 ADC 数据累计零点。 */
        Calculate_Adc_Offset(&PMotor->Sample);
        if (PMotor->Sample.CalibEndFlag != 0U)
        {
            if (PWM_StartBootstrapCharge())
            {
                PMotor->Motor.ChargeMs = BOOTSTRAP_CHARGE_TIME_MS;
                PMotor->Motor.RunState = POWER_CHAGE;
            }
            else
            {
                PMotor->Motor.ErrorCode = PWM_FAULT_ERR;
                PMotor->Motor.RunState = MOTOR_ERROR;
            }
        }
        break;

    case POWER_CHAGE:
        if (PWM_HasFault())
        {
            PWM_ForceOutputsOff();
            PMotor->Motor.ChargeMs = 0U;
            PMotor->Motor.ErrorCode = PWM_FAULT_ERR;
            PMotor->Motor.RunState = MOTOR_ERROR;
            break;
        }

        /* 从下桥臂导通后的下一个 1 ms 节拍开始扣减。 */
        if (--PMotor->Motor.ChargeMs == 0U)
        {
            PWM_ForceOutputsOff();
            PMotor->Motor.RunState = READY;
        }
        break;

    case READY:
        /* 六路门极保持关断，等待运行指令。 */
        break;

    case MOTOR_SENSORLESS:
    case MOTOR_ERROR:
        break;

    default:
        break;
    }
}