/**
  ******************************************************************************
  * @file    sh33f2811_int.c 
  * @author  
  * @version V1.1.0
  * @date    15-April-2016
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  */ 


/* Includes ------------------------------------------------------------------*/
#include "CONFIG.H"

/** @addtogroup Template_Project
  * @{
  */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            ARM STAR Processor Exceptions Handlers                         */
/******************************************************************************/
/**
  ******************************************************************************
  * @file    sh33f2811_int.c 
  * @author  
  * @version V1.1.0
  * @date    15-June-2020
  * @brief   Main Interrupt Service Routines.
  *          This file provides template for all exceptions handler and 
  *          peripherals interrupt service routine.
  ******************************************************************************
  */ 


extern void NMI_Handler(void)__attribute__((noreturn));
extern void HardFault_Handler(void)__attribute__((noreturn));
extern void MemManage_Handler(void)__attribute__((noreturn));
extern void BusFault_Handler(void)__attribute__((noreturn));
extern void UsageFault_Handler(void)__attribute__((noreturn));
extern void SVC_Handler(void)__attribute__((noreturn));
extern void DebugMon_Handler(void)__attribute__((noreturn));
extern void PendSV_Handler(void)__attribute__((noreturn));
extern void SysTick_Handler(void);
extern void ADC_Handler(void);
extern void MCM_PWM_Handler(void);
extern void MCM_FLT_Handler(void);
extern void GPT_POE_Handler(void);
extern void EXTI7_4_Handler(void);
extern void EXTI0_Handler(void);
extern void UART0_Handler(void);
extern void UART1_Handler(void);
extern void UART2_Handler(void);
extern void CMP0_Handler(void);
extern void CMP1_Handler(void);
extern void TIM7_Handler(void);


/************************ (C) COPYRIGHT Sinowealth *****END OF FILE****/

/**
  * @brief   This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
  while(1){}
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while(1){}
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while(1){}
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler (void) 
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while(1){}
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while(1){}
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
  while(1){}
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
  while(1){}
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
  while(1){}
}

/**
  * @brief  This function handles SysTick exception.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
    
}

/******************************************************************************/
/*                 SH33F2xx Peripherals Interrupt Handlers                   */
/*  Add here the Interrupt Handler for the used peripheral(s) (PPP), for the  */
/*  available peripheral interrupt handler's name please refer to the startup */
/*  file (startup_sh33fxxx.s).                                               */
/******************************************************************************/

/**
  * @}
  */ 

/**
  * @brief  This function handles ADC exception.
  * @param  None
  * @retval None
  */
void ADC_Handler(void)
{
	ADC->ADINTF.BIT.ADIFC = 1;
//	GPIOB_IOD->ODR ^= 0x80;			//CPL PB7
}

/**
  * @brief  This function handles MCM exception.
  * @param  None
  * @retval None
  */
void MCM_PWM_Handler(void)
{
    //Mcm1Isr();
//	  GPIOD_IOD->ODR ^= 0x8;			//CPL PD3
	if (SystemMode == MODE_MOTORIDENT)		// MPI�������жϴ���
	{
#if CFG_MPI_ENABLE  	
		MPI_PWM_ISR();
 		if (g_stMpiState!=STATE_MPI_LS)		// Lsʶ��ʱ�޷����ͼ������
		{
			sinodbg_sendproc();
		}
#endif		
	}
    else
    {      
        PWM_ISR();
        sinodbg_sendproc();
    }

	Isr_Hall();
	TOGGLE_ERRORLED_PIN();
	MCM->PWMINTF.BIT.PWMPIFC = 1;
	MCM->PWMINTF.BIT.PWMZIFC = 1;
    __DSB();

}

/**
  * @brief  This function handles MCM FLT exception.
  * @param  None
  * @retval None
  */
void MCM_FLT_Handler(void)
{
//	  PFC_StopPWM();                              /* stop PFC pwm output */    
    //CLOSE_PWM;
    SYS_StopPWM();
	MCM->PWMRLDEN = 0x55;
//	  while(MCM1->PWMINTF.BIT.FLTIF)
    MCM->PWMINTF.BIT.FLTIFC = 1;
	MCM->PWMINTEN.BIT.FLTIE  = SH_DISABLE;
	MCM->PWMRLDEN = 0xAA;
	
//		GPIOD_IOD->ODR ^= 0x8;			//CPL PD3
//		if(SystemMode != MODE_ERROR)
//		{
//			if(g_ErrCtrl.u16IPMFoResetCount < ERROR_RESETCOUNT)
//			{
//				g_ErrCtrl.u16IPMFoResetCount++;
//			}	
//		}
	SYS_ExecErrEvent(ACT_ERR00);
	MCM->FLTWEN = 0x33CC;
	MCM->FLTCON.BIT.FLT0STATC = 1;
	MCM->FLTCON.BIT.FLT1STATC = 1;
	MCM->FLTCON.BIT.FLT2STATC = 1;
	MCM->FLTWEN = 0;	
		
	__DSB();
}


/**
  * @brief  This function handles EXTI7_4_Handler  exception.
  * @param  None
  * @retval None
  */
void EXTI7_4_Handler(void)      //lkx debug
{
    EXTI->PR.BIT.PRC |= 0xF0;        //CLEAR EXTI flag
}

void EXTI0_Handler(void)      //lkx debug
{
    EXTI->PR.BIT.PRC |= 0x1;        //CLEAR EXTI flag
}

void UART0_Handler(void)
{

}

void UART1_Handler(void)
{  
    
}

void UART2_Handler(void)
{
    extern void RS485_UART2_ISR(void);   /* Modbus.c:UART2 收发中断处理 */
    RS485_UART2_ISR();
    __DSB();
}


void CMP0_Handler(void)
{
	AMOC->CMPINTF.BIT.C0IFC = 1;
}

//extern uint32 GPTOE_TEMP;
void CMP1_Handler(void)
{
	AMOC->CMPINTF.BIT.C1IFC = 1;
	SYS_ExecErrEvent(ACT_ERR11);
//			GPTOE_TEMP = GPTOE_TEMP+1;
	__DSB();
}

void TIM7_Handler(void)     //lkx debug
{
//static  uint8 ubit,ucnt;
    /* clear TIM interrupt flag */  
    TIM7->TIMINTF.BIT.TFC = 1;        //CLEAR TIM flag
    
}


/************************ (C) COPYRIGHT Sinowealth *****END OF FILE****/
