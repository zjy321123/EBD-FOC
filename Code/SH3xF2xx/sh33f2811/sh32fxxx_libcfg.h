/*
********************************************************************************
* @file    sh32fxxx_libcfg.h  
* @author  
* @version V1.0.0
* @date    15-April-2016
* @brief   Library configuration file.
********************************************************************************
*/
#ifndef __SH32FXXX_CONFIG_H__
#define __SH32FXXX_CONFIG_H__

/*****************************************************************************
//--------- <<< Use Configuration Wizard in Context Menu >>> -----------------
*****************************************************************************/

/**********************
//<o> Default Assert Function
//  <0=>DISABLE    
//  <1=>ENABLE
**********************/     
#define ASSERT_ENABLE 0

#if ASSERT_ENABLE==1
#define DEFAULT_ASSERT_ENABLE
#endif    

#ifdef __cplusplus
extern "C" {
extern void RetargetInit(void);
}
#else
extern void RetargetInit(void);
#endif

/**********************
//Debug Printf Options
//====== Debug Printf ========    
//<o>Debug Printf Device
//   <0=>No Printf support
//   <1=>UART

**********************/     
#define USE_MODULE_DBG_PRINTF 1
#if USE_MODULE_DBG_PRINTF
#define _MODULE_DBG_PRINTF
#endif

/**********************
// <h> UART Options
**********************/     
#if USE_MODULE_DBG_PRINTF == 1
#define _DBG_DEVICE_UART
/**********************
//       <o>UART SELECT
//             <1=>UART 0 PA[7,8]
//             <2=>UART 0 PA[11,12]
//             <3=>UART 1 PA[13,14]
//             <4=>UART 1 PC[1,0]
//             <5=>UART 2 PA[0,2]
//             <6=>UART 2 PA[6,9]
**********************/     
#define PTN_DBG_UART_NO 4
/**********************
//       <o>Baudrate
//             <115200=> 115200
//             <57600=>  57600
//             <38400=>  38400
//             <19200=>  19200
//             <9600=>   9600
**********************/     
#define PTN_DBG_UART_BAUDRATE 115200
#if PTN_DBG_UART_NO==1
#define PTN_DBG_UART            UART0
#define PTN_DBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART0EN=1;RCC->AHBENR.BIT.SYSCFGEN=1
#define PTN_DBG_UART_PORT       GPIOA
#define PTN_DBG_UART_RX         GPIO_Pin_7
#define PTN_DBG_UART_TX         GPIO_Pin_8
#define PTN_DBG_UART_IOAF()     SYSCFG->SAFR.V32 |= ((uint32_t)0x5AA5<<16)|(1<<2); GPIOA->AFRL.BIT.AFR7 = 4; GPIOA->AFRH.BIT.AFR8 = 4; GPIOA->PUPDR.BIT.PHDR7=1;GPIOA->PUPDR.BIT.PHDR8=1
#endif
#if PTN_DBG_UART_NO==2
#define PTN_DBG_UART            UART0
#define PTN_DBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART0EN=1
#define PTN_DBG_UART_PORT       GPIOA
#define PTN_DBG_UART_RX         GPIO_Pin_11
#define PTN_DBG_UART_TX         GPIO_Pin_12
#define PTN_DBG_UART_IOAF()     GPIOA->AFRH.BIT.AFR11 = 4; GPIOA->AFRH.BIT.AFR12 = 4; GPIOA->PUPDR.BIT.PHDR11=1;GPIOA->PUPDR.BIT.PHDR12=1
#endif
#if PTN_DBG_UART_NO==3
#define PTN_DBG_UART            UART1
#define PTN_DBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART1EN=1
#define PTN_DBG_UART_PORT       GPIOA
#define PTN_DBG_UART_RX         GPIO_Pin_13
#define PTN_DBG_UART_TX         GPIO_Pin_14
#define PTN_DBG_UART_IOAF()     GPIOA->AFRH.BIT.AFR13 = 4; GPIOA->AFRH.BIT.AFR14 = 4; GPIOA->PUPDR.BIT.PHDR13=1;GPIOA->PUPDR.BIT.PHDR14=1
#endif
#if PTN_DBG_UART_NO==4
#define PTN_DBG_UART            UART1
#define PTN_DBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART1EN=1
#define PTN_DBG_UART_PORT       GPIOC
#define PTN_DBG_UART_RX         GPIO_Pin_1
#define PTN_DBG_UART_TX         GPIO_Pin_0
#define PTN_DBG_UART_IOAF()     GPIOC->AFRL.BIT.AFR0 = 4; GPIOC->AFRL.BIT.AFR1 = 4; GPIOC->PUPDR.BIT.PHDR0=1;GPIOC->PUPDR.BIT.PHDR1=1
#endif
#if PTN_DBG_UART_NO==5
#define PTN_DBG_UART            UART2
#define PTN_DBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART2EN=1
#define PTN_DBG_UART_PORT       GPIOA
#define PTN_DBG_UART_RX         GPIO_Pin_0
#define PTN_DBG_UART_TX         GPIO_Pin_2
#define PTN_DBG_UART_IOAF()     GPIOA->AFRL.BIT.AFR0 = 4; GPIOA->AFRL.BIT.AFR2 = 4; GPIOA->PUPDR.BIT.PHDR0=1;GPIOA->PUPDR.BIT.PHDR2=1
#endif
#if PTN_DBG_UART_NO==6
#define PTN_DBG_UART            UART2
#define PTN_DBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART2EN=1
#define PTN_DBG_UART_PORT       GPIOA
#define PTN_DBG_UART_RX         GPIO_Pin_6
#define PTN_DBG_UART_TX         GPIO_Pin_9
#define PTN_DBG_UART_IOAF()     GPIOA->AFRL.BIT.AFR6 = 4; GPIOA->AFRH.BIT.AFR9 = 4; GPIOA->PUPDR.BIT.PHDR6=1;GPIOA->PUPDR.BIT.PHDR9=1
#endif

#endif

/**********************
//   </h>     
**********************/     

#if USE_MODULE_DBG_PRINTF > 2
#error "Only one DBG printf device can selected!"
#endif
/**********************
// debug printf
**********************/     
#ifdef    _RTE_
#include "RTE_Components.h"
#endif


#ifdef _SH32F2601
#include "sh32f2601.h"
#include "CFG32F2601.h"
#if SYS_CLK > 84000000
#error ("MAX System Clock is 84MHz")
#endif
#endif

#ifdef _SH33f2811
#include "sh33f2811.h"
#include "CFG33f2811.h"
#if SYS_CLK > 84000000
#error ("MAX System Clock is 84MHz")
#endif
#endif
#ifdef _SH33F2811
#include "sh33f2811.h"
#include "CFG33F2811.h"
#if SYS_CLK > 84000000
#error ("MAX System Clock is 84MHz")
#endif
#endif

#ifdef USE_STD_LIBRARY
#include "sh32f2xx_sb0_lib.h"
#endif

#endif //__SH32FXXX_CONFIG_H__
