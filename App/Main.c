#include "sh33f2811.h"
#include "key_port.h"
#include "led.h"
#include "Modbus.h"
#include "pwm.h"

int main(void)
{
    Peripherals_InitCfg();

    Led_Init();
    Key_Init();
    RS485_Init(RS485_DEFAULT_BAUDRATE);
    PWM_Init();
    PWM_Start();

    for (;;)
    {
        /* Reading CTRL clears COUNTFLAG. SysTick is configured for a 1 ms tick. */
        if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0U)
        {
            CLR_WDT();
            RS485_1msTick();
            Led_Task_1ms();
        }
    }
}
