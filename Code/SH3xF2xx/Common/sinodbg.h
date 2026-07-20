/* =============================================================================================
 *          Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
 * =============================================================================================
 * @file        sindbg.h
 * @brief       SINOWEALTH MCU uart debug module config paramters
 *
 * @author      robin.zhang(robin.zhang@sinowealth.com)
 * @date        2018/08/23 14:54:00
 * @version     V0.0
 * @note function list:     \n
 *              1: step 1: assign UART module clock frequency                                \n
 *              2: step 2: assign UART baudrate                                              \n
 *              3: step 3: assign UART interrupt number                                      \n
 *              4: step 4: call sinodbg_init() to initialize uart device and transfer buffer \n
 *              5: step 5: call sindbg_cmdproc() to run debug command                        \n
 *              6: step 6: call sindbg_sendproc to send monitor data to PC                   \n
 * =============================================================================================
// -------------- <<< Use Configuration Wizard in Context Menu >>> --------------
 * =============================================================================================
*/

#ifndef __SINODBG_H
#define __SINODBG_H

//#ifndef _DEFINE_H_
//#ifndef sinodbg_type
//#define sinodbg_type
//typedef unsigned char uint8_t;
//typedef char int8_t;
//typedef unsigned short uint16_t;
//typedef short int16_t;
//typedef unsigned long uint32_t;
//typedef long int32_t;
//#endif
//#endif


/********************** 
// <e>Re-Config UART
// <i>If unselect this see UART config in CFG79F220x.h
**********************/   
#define SINODBG_RECONFIG_UART 0
#if SINODBG_RECONFIG_UART

#ifdef SINODBG_ENABLE
#undef SINODBG_ENABLE
#endif
#ifdef SINODBG_UART_SEL
#undef SINODBG_UART_SEL
#endif
#ifdef SINODBG_DATA_SEND_MODE
#undef SINODBG_DATA_SEND_MODE
#endif
#ifdef SINODBG_COMM_BUFFER_MAX_SIZE
#undef SINODBG_COMM_BUFFER_MAX_SIZE
#endif
#ifdef SINODBG_UART
#undef SINODBG_UART
#endif
#ifdef SINODBG_UART_ISR
#undef SINODBG_UART_ISR
#endif
#ifdef SINODBG_DMA_CH_NO
#undef SINODBG_DMA_CH_NO
#endif
#ifdef SINODBG_DMA_STRMSEL
#undef SINODBG_DMA_STRMSEL
#endif
#ifdef SINODBG_AUTOSEND_MAX_VARS
#undef SINODBG_AUTOSEND_MAX_VARS
#endif
#ifdef SINODBG_CFG_ICCLASS
#undef SINODBG_CFG_ICCLASS
#endif
/**********************
// <e>Enable Motor Debug Feature
**********************/   
#define SINODBG_ENABLE  1

/**********************
//<o>Uart Module Clock (MHz)
//  <i>Default is APB2 Clock = System Clock / 4
**********************/     
#define SINODBG_UART_MODULE_CLK  21   

/**********************
//       <o>Uart Port Select
//             <1=>UART 1 PA[11,12]
//             <2=>UART 2 PA[8,9]
//             <3=>UART 3 PA[0,1]
//             <4=>UART 2 PB[0,1]
**********************/     
#define SINODBG_UART_SEL 4

/**********************
//    <o>Baudrate
//    <115200=>115200 bps
//    <256000=>256000 bps
//    <512000=>512000 bps
//    <1000000=>1000000 bps
**********************/     
#define SINODBG_BAUDRATE 115200

#if SINODBG_UART_SEL==1
#define SINODBG_UART          UART1
#define SINODBG_UART_CLKGATE  RCC->APB1ENR.BIT.UART1EN
#define SINODBG_UART_PORT     GPIOA
#define SINODBG_UART_PORTCFG  GPIOA_CFG
#define SINODBG_UART_IRQ      UART1_IRQn
#define SINODBG_UART_RX       (11)
#define SINODBG_UART_TX       (12)
#define SINODBG_UART_AF()     GPIOA_CFG->AFRH.BIT.AFR11 = 7; \
                              GPIOA_CFG->AFRH.BIT.AFR12 = 7; \
                              GPIOA_CFG->PUPDR.BIT.PUPDR11 = 1; \
                              GPIOA_CFG->PUPDR.BIT.PUPDR12 = 1; 
#define SINODBG_UART_ISR      UART1_Handler                   
#define SINODBG_DMA_CH_NO     4
#define SINODBG_DMA_STRMSEL   0
#endif
#if SINODBG_UART_SEL==2
#define SINODBG_UART          UART2
#define SINODBG_UART_CLKGATE  RCC->APB1ENR.BIT.UART2EN
#define SINODBG_UART_PORT     GPIOA
#define SINODBG_UART_PORTCFG  GPIOA_CFG
#define SINODBG_UART_IRQ      UART2_IRQn
#define SINODBG_UART_RX       (8)
#define SINODBG_UART_TX       (9)
#define SINODBG_UART_AF()     GPIOA_CFG->AFRH.BIT.AFR8 = 7; \
                              GPIOA_CFG->AFRH.BIT.AFR9 = 7; \
                              GPIOA_CFG->PUPDR.BIT.PUPDR8 = 1; \
                              GPIOA_CFG->PUPDR.BIT.PUPDR9 = 1; 
#define SINODBG_UART_ISR      UART2_Handler                                                                                       
#define SINODBG_DMA_CH_NO     4
#define SINODBG_DMA_STRMSEL   1
#endif
#if SINODBG_UART_SEL==3
#define SINODBG_UART          UART3
#define SINODBG_UART_CLKGATE  RCC->APB1ENR.BIT.UART3EN
#define SINODBG_UART_PORT     GPIOA
#define SINODBG_UART_PORTCFG  GPIOA_CFG
#define SINODBG_UART_IRQ      UART3_IRQn
#define SINODBG_UART_RX       (0)
#define SINODBG_UART_TX       (1)
#define SINODBG_UART_AF()     GPIOA_CFG->AFRL.BIT.AFR0 = 7; \
                              GPIOA_CFG->AFRL.BIT.AFR1 = 7; \
                              GPIOA_CFG->PUPDR.BIT.PUPDR0 = 1; \
                              GPIOA_CFG->PUPDR.BIT.PUPDR1 = 1; 
#define SINODBG_UART_ISR      UART3_Handler                                                                                       
#define SINODBG_DMA_CH_NO     7
#define SINODBG_DMA_STRMSEL   0
#endif
#if SINODBG_UART_SEL==4
#define SINODBG_UART          UART2
#define SINODBG_UART_CLKGATE  RCC->APB1ENR.BIT.UART2EN
#define SINODBG_UART_PORT     GPIOB
#define SINODBG_UART_PORTCFG  GPIOB_CFG
#define SINODBG_UART_IRQ      UART2_IRQn
#define SINODBG_UART_RX       (0)
#define SINODBG_UART_TX       (1)
#define SINODBG_UART_AF()     GPIOB_CFG->AFRL.BIT.AFR0 = 7; \
                              GPIOB_CFG->AFRL.BIT.AFR1 = 7; \
                              GPIOB_CFG->PUPDR.BIT.PUPDR0 = 1; \
                              GPIOB_CFG->PUPDR.BIT.PUPDR1 = 1; 
#define SINODBG_UART_ISR      UART2_Handler                                                                                       
#define SINODBG_DMA_CH_NO     4
#define SINODBG_DMA_STRMSEL   1
#endif



#define SINODBG_SENDMODE_FUNCCALL  0
#define SINODBG_SENDMODE_INTERRUPT 1
#define SINODBG_SENDMODE_DMA       2
/**********************
// <o>Sendback Data Mode
//     <0=> By Function Call
//     <1=> By Interrupt
//     <2=> By DMA
***********************/
#define SINODBG_DATA_SEND_MODE     0

/**********************
//<o> Communication Buffer Size
//  <4=>16 Bytes
//  <5=>32 Bytes
//  <6=>64 Bytes
//  <7=>128 Bytes
//  <8=>256 Bytes
//  <9=>512 Bytes
//  <10=>1024 Bytes
**********************/    
#define SINODBG_COMM_BUFFER_MAX_SIZE   6  //4:16 5:32 6:64 7:128 8:256 9:512 10:1024
#define SINODBG_BUFFER_SIZE            (1<<SINODBG_COMM_BUFFER_MAX_SIZE)       

/**********************
//<o> Maximum Variable Count
//  <1=>1 
//  <2=>2 
//  <3=>3 
//  <4=>4 
//  <5=>5 
//  <6=>6 
//  <7=>7 
//  <8=>8 
//  <9=>9 
//  <10=>10 
//  <11=>11 
//  <12=>12 
**********************/    
#define SINODBG_AUTOSEND_MAX_VARS       8

#define SINODBG_CFG_8051       0x0
#define SINODBG_CFG_CORTEXM3   0x1

/**********************
//<o>IC Core
//  <0=>8051 Based 
//  <1=>Cortex-M3 Based 
**********************/  
#define SINODBG_CFG_ICCLASS    1

/**********************
// </e> Enable Motor Debug Feature
**********************/   
#endif
/**********************
// </e>Re-Config UART
***********************/
#ifndef SINODBG_ENABLE
#define SINODBG_ENABLE 0
#endif
#if SINODBG_ENABLE==1
void sinodbg_init(void);
void sinodbg_cmdproc(void);
void sinodbg_sendproc(void);
#else
#define sinodbg_init()
#define sinodbg_cmdproc()
#define sinodbg_sendproc()
#endif 

//--------- <<< end of configuration section >>>   -----------------------

#endif /*__SINODBG_H*/

