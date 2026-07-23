/**
  ******************************************************************************
  * @file    main.c
  * @author  MT
  * @brief   This file provides  main loop
	*           Q data is24 when 32bits,Q data is 14 when 16 bits.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"
#include "led.h"
#include "key_port.h"
#include "control.h"
#include "test.h"
#include "SEGGER_RTT.h"
#include "Modbus.h"
int main(void)
{
    Peripherals_InitCfg();

    Led_Init();
    Key_Init();
    SEGGER_RTT_Init();
    sinodbg_init();

    RS485_Init(115200);   /* 485: UART2 PA0(RX)/PA2(TX), DE=PA5; 必须在 Peripherals_InitCfg() 之后 */
    RS485_Printf("RS485 Ready, 115200bps\r\n");   /* 上电发一次,验证发送链路 */

    MT_CtrlInit();

    RUN_PWM(1);

    CLOSE_PWM();

    DelayUS(100);
    MCM_DEV->FLTWEN = 0x33CC;
    MCM_DEV->FLTCON.V32 = 0;
#if (FLT_EN)
    MCM_DEV->FLTCON.V32 = MCM_FLTCON_INIT;
#endif
		MCM_DEV->FLTWEN = 0x0000;
		
		
    /* Infinite loop */
    while(1)
		{
//			if(TIM7->TIMINTF.BIT.TF == 1)
			if(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk)
			{
//				TIM7->TIMINTF.BIT.TFC = 1;
								CLR_WDT();
//				TOGGLE_ERRORLED_PIN();				
				SysTick->CTRL &= (~SysTick_CTRL_COUNTFLAG_Msk);
					RS485_1msTick();            /* 485 时基,供帧超时状态机使用 */
                TimeProcess();
                Control_task(); 
            }
                App_Key_Deal();
				MLP_ErrorCtrl();
				MLP_SysCtrl();   

	//V1.7���£�Ke��ʶ���Ӿ�ֹ��ʼ�����������������н���Ke��ʶ�����޸�ʹ������
	#if (CFG_KE_ENABLE || CFG_ONLINE_ENABLE)
	if ((g_stMpiComand==MpiCommenKe)&&/*(SystemCMD==emCommenStop)&&*/(g_stMpiState!=STATE_MPI_FLUX))		
	{
			g_stMpiState=STATE_MPI_FLUX;
			SystemCMD = emCommenRun;	// �Ӿ�ֹ���˶�	
			g_stMpiTimerOut = 0;					
			g_stMpiStage = 0;		
	}
	// V1.7���£�ONLINE��ʶ���������н���
	else if ((g_stMpiComand==MpiCommenOnline)&&(g_stMpiState!=STATE_MPI_ONLINE))
	{					
			g_stMpiState=STATE_MPI_ONLINE;
			g_stMpiTimerOut = 0;					
			g_stMpiStage = 0;		
	}		
	#endif


			sinodbg_cmdproc();

			RS485_Test();        /* 485 收发测试:非阻塞回环 + 周期 Printf 心跳 */

    }
}

