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
#include "sh33f2811.h"
#include "Modbus.h"
#include "pwm.h"
#include "hall.h"
#include "foc_control.h"
#include "SEGGER_RTT.h"
#include "foc_test.h"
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

extern void NMI_Handler(void) __attribute__((noreturn));
extern void HardFault_Handler(void) __attribute__((noreturn));
extern void MemManage_Handler(void) __attribute__((noreturn));
extern void BusFault_Handler(void) __attribute__((noreturn));
extern void UsageFault_Handler(void) __attribute__((noreturn));
extern void SVC_Handler(void) __attribute__((noreturn));
extern void DebugMon_Handler(void) __attribute__((noreturn));
extern void PendSV_Handler(void) __attribute__((noreturn));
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
    while (1)
    {
    }
}

/**
 * @brief  This function handles Hard Fault exception.
 * @param  None
 * @retval None
 */
void HardFault_Handler(void)
{
    /* Go to infinite loop when Hard Fault exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles Memory Manage exception.
 * @param  None
 * @retval None
 */
void MemManage_Handler(void)
{
    /* Go to infinite loop when Memory Manage exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles Bus Fault exception.
 * @param  None
 * @retval None
 */
void BusFault_Handler(void)
{
    /* Go to infinite loop when Bus Fault exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles Usage Fault exception.
 * @param  None
 * @retval None
 */
void UsageFault_Handler(void)
{
    /* Go to infinite loop when Usage Fault exception occurs */
    while (1)
    {
    }
}

/**
 * @brief  This function handles SVCall exception.
 * @param  None
 * @retval None
 */
void SVC_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief  This function handles Debug Monitor exception.
 * @param  None
 * @retval None
 */
void DebugMon_Handler(void)
{
    while (1)
    {
    }
}

/**
 * @brief  This function handles PendSVC exception.
 * @param  None
 * @retval None
 */
void PendSV_Handler(void)
{
    while (1)
    {
    }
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
    if ((ADC->ADINTF.V32 & ADC_ADINTF_ADIF_Msk) != 0U)
    {
        /* ADDR0/1/2 是本次 CMP1 序列的槽位，分别存 U、V 和母线 ADC 码。 */
        uint16_t u_raw = (uint16_t)(ADC->ADDR0 & ADC_ADDR0_ADDR0_Msk);
        uint16_t v_raw = (uint16_t)(ADC->ADDR1 & ADC_ADDR1_ADDR1_Msk);
        uint16_t bus_raw = (uint16_t)(ADC->ADDR2 & ADC_ADDR2_ADDR2_Msk);

        ADC->ADINTF.V32 = ADC_ADINTF_ADIFC_Msk;
        // 更新 ADC 采样
        SampleDrv_Update(&foc.Sample, u_raw, v_raw, bus_raw);
        // 更新角度
        Hall_Angle_Update(&foc.Hall);
        // adc_sample_test(&foc);//采样类
        // hall_angle_test(&foc); // 霍尔角度类
        Foc_Dete_test(&foc); // FOC 测试类
    }

    __DSB();
}

void MCM_PWM_Handler(void)
{
    PWM_ZeroMatchISR();
}

void MCM_FLT_Handler(void)
{
    MCM->PWMRLDEN = 0x55U;
    MCM->PMANUALCON2.V32 = CFG_MCM_PMANUALCON2_INIT;
    MCM->PMANUALCON1.V32 = 0x3FU;
    MCM->PWMINTEN.V32 &= ~MCM_PWMINTEN_FLTIE_Msk;
    MCM->PWMRLDEN = 0xAAU;

    /* Leave the cause latched in FLTCON for diagnostics. */
    MCM->PWMINTF.V32 = MCM_PWMINTF_FLTIFC_Msk;
    __DSB();
}

void EXTI7_4_Handler(void)
{
    EXTI->PR.V32 = 0xF0U;
    __DSB();
}

void EXTI0_Handler(void)
{
    EXTI->PR.V32 = 0x01U;
    __DSB();
}

void UART2_Handler(void)
{
    RS485_UART2_ISR();
    __DSB();
}

void CMP0_Handler(void)
{
    AMOC->CMPINTF.V32 = AMOC_CMPINTF_C0IFC_Msk;
    __DSB();
}

void CMP1_Handler(void)
{
    AMOC->CMPINTF.V32 = AMOC_CMPINTF_C1IFC_Msk;
    __DSB();
}

void TIM7_Handler(void)
{
    TIM7->TIMINTF.BIT.TFC = 1;
    __DSB();
}

/************************ (C) COPYRIGHT Sinowealth *****END OF FILE****/
