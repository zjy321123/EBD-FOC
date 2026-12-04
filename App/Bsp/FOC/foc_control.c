#include <math.h>

#include "foc_hardeware.h"
#include "foc_control.h"
#include "hall.h"
#include "sample_drv.h"
#include "pwm.h"
#include "hall.h"
MOTORCONTROL_STRUCT foc;

static void Foc_HardwareInit(void)
{
    Hall_Port_Init();
}

static void Foc_SoftwareInit(void)
{
    foc.Motor.RunState = ADC_CALIB;
    foc.Motor.ErrorCode = NONE_ERR;
    foc.Motor.ChargeMs = 0U;
    foc.CtrMode = SOFT_ANGLE_OPEN_LOOP; // 纯软件开环角度测试
    foc.Dir = MOTOR_CTRL_CCW;           // 正转
    foc.Identify_type = HALL_ROTOR_ALIGN;
    /*hall参数初始化*/
    Hall_Init(&foc.Hall);
    SampleDrv_Init(&foc.Sample);
}
void Foc_SystemInit(void)
{
    Foc_SoftwareInit();
    Foc_HardwareInit();
}

static void Foc_OutputVoltageVector(FOC_STRUCT *control, float angle_rad)
{
    control->PwmCycle = 2U * PWM_GetPeriod(); // 中心对齐的完整载波周期
    control->PwmLimit = (uint16_t)((uint32_t)control->PwmCycle * PWM_LIMLT / PWM_CYCLE);
    control->SinVal = sinf(angle_rad);
    control->CosVal = cosf(angle_rad);
    IPark_Transform(control);
    Calculate_SVPWM(control);
    PWM_SetCompare(control->DutyCycleA, control->DutyCycleB, control->DutyCycleC);
}

static void Foc_RunSoftAngleOpenLoop(MOTOR_CTRL_MODE mode)
{
    static uint32_t angle_cdeg;
    MOTOR_CTRL_DIR Dir = foc.Dir;
    if (mode != SOFT_ANGLE_OPEN_LOOP)
    {
        return;
    }

    float angle_rad;
    const uint32_t step_cdeg = (uint32_t)(OPEN_LOOP_ANGLE_STEP_DEG * 100.0f + 0.5f) % OPEN_LOOP_FULL_TURN_CDEG;

    /* 每 1 ms 按方向推进电角度，两种方向使用相同的 Uq。 */
    foc.FocCrtl.Uq = OPEN_LOOP_UQ;
    if (Dir == MOTOR_CTRL_CW)
    {
        angle_cdeg += step_cdeg;
    }
    else if (Dir == MOTOR_CTRL_CCW)
    {
        /* 补一圈后减步长，跨 0° 时避免无符号下溢。 */
        angle_cdeg += OPEN_LOOP_FULL_TURN_CDEG - step_cdeg;
    }
    else
    {
        foc.FocCrtl.Uq = 0.0f;
    }

    foc.FocCrtl.Ud = 0.0f;
    foc.FocCrtl.Ubus = FIXED_BUS_VOLTAGE;

    angle_cdeg %= OPEN_LOOP_FULL_TURN_CDEG;
    angle_rad = angle_cdeg * (TWO_PI_RAD / OPEN_LOOP_FULL_TURN_CDEG);
    Foc_OutputVoltageVector(&foc.FocCrtl, angle_rad);
    PWM_EnableOutputs();
}

static void Foc_RunHallStudy(MOTORCONTROL_STRUCT *motor)
{
    HALL_STUDY_STRUCT *study = &motor->Hall.Study;
    const volatile SAMPLE_STRUCT *sample = &motor->Sample;
    const float bus_voltage = sample->BusReal;
    MOTOR_ERROR_CODE error = NONE_ERR;

    if (motor->CtrMode != HALL_ANGLE_STUDY)
    {
        PWM_ForceOutputsOff();
        study->Ud = 0.0f;
        study->State = HALL_STUDY_IDLE;
        motor->FocCrtl.Ud = 0.0f;
        motor->Motor.RunState = READY;
        return;
    }
    if (study->State == HALL_STUDY_DONE)
    {
        return;
    }

    if (PWM_HasFault())
    {
        error = PWM_FAULT_ERR;
    }
    else if ((bus_voltage < BUS_VOLTAGE_MIN) || (bus_voltage > BUS_VOLTAGE_MAX))
    {
        error = POWER_VOLT_ERR;
    }
    else if ((fabsf(sample->IuReal) > HALL_STUDY_MAX_CURRENT_A) ||
             (fabsf(sample->IvReal) > HALL_STUDY_MAX_CURRENT_A) ||
             (fabsf(sample->IwReal) > HALL_STUDY_MAX_CURRENT_A))
    {
        error = OVER_CURRENT_ERR;
    }

    const bool starting = (study->State == HALL_STUDY_ALIGN) && (study->ElapsedMs == 0U);
    if (error == NONE_ERR)
    {
        Hall_Angle_Study(&motor->Hall);
        if (study->State == HALL_STUDY_FAILED)
        {
            error = HALL_STUDY_ERR;
        }
    }

    if ((error != NONE_ERR) || (study->State == HALL_STUDY_DONE))
    {
        PWM_ForceOutputsOff();
        study->Ud = 0.0f;
        motor->FocCrtl.Ud = 0.0f;
        if (error != NONE_ERR)
        {
            study->State = HALL_STUDY_FAILED;
            motor->Motor.ErrorCode = error;
            motor->Motor.RunState = MOTOR_ERROR;
        }
        return;
    }

    motor->FocCrtl.Ud = study->Ud;
    motor->FocCrtl.Uq = 0.0f;
    motor->FocCrtl.Ubus = bus_voltage;
    Foc_OutputVoltageVector(&motor->FocCrtl, study->AngleCdeg * (TWO_PI_RAD / OPEN_LOOP_FULL_TURN_CDEG));
    if (starting)
    {
        PWM_EnableOutputs();
    }
}

static void Foc_RunCurrent_OpenLoop(MOTOR_CTRL_MODE mode)
{
    (void)mode;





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
        switch (PMotor->CtrMode)
        {
        case SOFT_ANGLE_OPEN_LOOP:
            PMotor->Motor.RunState = MOTOR_SOFT_ANGLE_OPEN_LOOP;
            break;
        case CURRENT_OPEN_LOOP:
            PMotor->Motor.RunState = MOTOR_CURRENT_OPEN_LOOP;
            break;
        case HALL_ANGLE_STUDY:
            PMotor->Hall.Study = (HALL_STUDY_STRUCT){ .State = HALL_STUDY_ALIGN };
            PMotor->Motor.RunState = MOTOR_IDENTIFY;
            break;
        default:
            break;
        }
        break;

    case MOTOR_SOFT_ANGLE_OPEN_LOOP:
        Foc_RunSoftAngleOpenLoop(PMotor->CtrMode);
        break;
    case MOTOR_CURRENT_OPEN_LOOP:
        Foc_RunCurrent_OpenLoop(PMotor->CtrMode);
        break;
    case MOTOR_IDENTIFY:
        Foc_RunHallStudy(PMotor);
        break;
    case MOTOR_SENSORLESS:
    case MOTOR_ERROR:
        break;

    default:
        break;
    }
}
