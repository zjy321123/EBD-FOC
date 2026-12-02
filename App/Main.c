#include "sh33f2811.h"
#include "key_port.h"
#include "led.h"
#include "Modbus.h"
#include "pwm.h"
#include "foc_control.h"

int main(void)
{
    Peripherals_InitCfg();

    Led_Init();
    Key_Init();
    RS485_Init(RS485_DEFAULT_BAUDRATE);
    Foc_SystemInit();
    PWM_Init();
    PWM_Start(); /* 启动 MCM 采样时基，六路门极保持关断。 */

    for (;;)
    {
        /* Reading CTRL clears COUNTFLAG. SysTick is configured for a 1 ms tick. */
        if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0U)
        {
            CLR_WDT();
            RS485_1msTick();
            Led_Task_1ms();
            Foc_Sys_Ctrl(&foc_motor);
        }
    }
}
