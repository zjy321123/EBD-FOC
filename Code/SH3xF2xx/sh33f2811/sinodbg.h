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
#define SINODBG_UART_MODULE_CLK  42   
  
/**********************
//       <o>Uart Port Select
//             <1=>UART 0 PA[7,8]
//             <2=>UART 0 PA[11,12]
//             <3=>UART 1 PA[13,14]
//             <4=>UART 1 PC[1,0]
//             <5=>UART 2 PA[0,2]
//             <6=>UART 2 PA[6,9]
**********************/     
#define SINODBG_UART_SEL 3

/**********************
//    <o>Baudrate
//    <115200=>115200 bps
//    <256000=>256000 bps
//    <512000=>512000 bps
//    <1000000=>1000000 bps
**********************/     
#define SINODBG_BAUDRATE 115200

#if SINODBG_UART_SEL==1
#define SINODBG_UART           UART0
#define SINODBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART0EN=1;RCC->AHBENR.BIT.SYSCFGEN=1
#define SINODBG_UART_PORT     GPIOA
#define SINODBG_UART_PORTCFG  GPIOA
#define SINODBG_UART_IRQ      UART0_IRQn
#define SINODBG_UART_RX       (7)
#define SINODBG_UART_TX       (8)
#define SINODBG_UART_AF()     SYSCFG->SAFR.V32 |= ((uint32_t)0x5AA5<<16)|(1<<2); \
                              GPIOA->AFRL.BIT.AFR7 = 4; \
                              GPIOA->AFRH.BIT.AFR8 = 4; \
                              GPIOA->PUPDR.BIT.PHDR7=1; \
                              GPIOA->PUPDR.BIT.PHDR8=1
#define SINODBG_UART_ISR      UART0_Handler                   
#endif

#if SINODBG_UART_SEL==2
#define SINODBG_UART            UART0
#define SINODBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART0EN=1
#define SINODBG_UART_PORT       GPIOA
#define SINODBG_UART_PORTCFG    GPIOA
#define SINODBG_UART_IRQ         UART0_IRQn
#define SINODBG_UART_RX         (11)
#define SINODBG_UART_TX         (12)
#define SINODBG_UART_AF()     GPIOA->AFRH.BIT.AFR11 = 4; \
                              GPIOA->AFRH.BIT.AFR12 = 4; \
                              GPIOA->PUPDR.BIT.PHDR11=1; \
                              GPIOA->PUPDR.BIT.PHDR12=1
#define SINODBG_UART_ISR      UART0_Handler                   
#endif


#if SINODBG_UART_SEL==3
#define SINODBG_UART            UART1
#define SINODBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART1EN=1
#define SINODBG_UART_PORT       GPIOA
#define SINODBG_UART_PORTCFG    GPIOA
#define SINODBG_UART_IRQ        UART1_IRQn
#define SINODBG_UART_RX         (13)
#define SINODBG_UART_TX         (14)
#define SINODBG_UART_AF()     GPIOA->AFRH.BIT.AFR13 = 4; \
                              GPIOA->AFRH.BIT.AFR14 = 4; \
                              GPIOA->PUPDR.BIT.PHDR13 = 1; \
                              GPIOA->PUPDR.BIT.PHDR14 = 1 
#define SINODBG_UART_ISR      UART1_Handler                                                                                       
#endif

#if SINODBG_UART_SEL==4
#define SINODBG_UART            UART1
#define SINODBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART1EN=1
#define SINODBG_UART_PORT       GPIOC
#define SINODBG_UART_PORTCFG    GPIOC
#define SINODBG_UART_IRQ        UART1_IRQn
#define SINODBG_UART_RX         (1)
#define SINODBG_UART_TX         (0)
#define SINODBG_UART_AF()     GPIOC->AFRL.BIT.AFR1 = 4; \
                              GPIOC->AFRL.BIT.AFR0 = 4; \
                              GPIOC->PUPDR.BIT.PHDR1 = 1; \
                              GPIOC->PUPDR.BIT.PHDR0 = 1 
#define SINODBG_UART_ISR      UART1_Handler                                                                                       
#endif

#if SINODBG_UART_SEL==5
#define SINODBG_UART            UART2
#define SINODBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART2EN=1
#define SINODBG_UART_PORT       GPIOA
#define SINODBG_UART_PORTCFG    GPIOA
#define SINODBG_UART_IRQ        UART2_IRQn
#define SINODBG_UART_RX         (0)
#define SINODBG_UART_TX         (2)
#define SINODBG_UART_AF()     GPIOA->AFRL.BIT.AFR0 = 4; \
                              GPIOA->AFRL.BIT.AFR2 = 4; \
                              GPIOA->PUPDR.BIT.PHDR0 = 1; \
                              GPIOA->PUPDR.BIT.PHDR2 = 1 
#define SINODBG_UART_ISR      UART2_Handler                                                                                       
#endif

#if SINODBG_UART_SEL==6
#define SINODBG_UART            UART2
#define SINODBG_UART_CLKGATE()  RCC->APB0ENR.BIT.UART2EN=1
#define SINODBG_UART_PORT       GPIOA
#define SINODBG_UART_PORTCFG    GPIOA
#define SINODBG_UART_IRQ        UART2_IRQn
#define SINODBG_UART_RX         (6)
#define SINODBG_UART_TX         (9)
#define SINODBG_UART_AF()     GPIOA->AFRL.BIT.AFR6 = 4; \
                              GPIOA->AFRH.BIT.AFR9 = 4; \
                              GPIOA->PUPDR.BIT.PHDR6 = 1; \
                              GPIOA->PUPDR.BIT.PHDR9 = 1 
#define SINODBG_UART_ISR      UART2_Handler                                                                                       
#endif


#define SINODBG_SENDMODE_FUNCCALL  0
#define SINODBG_SENDMODE_INTERRUPT 1
#define SINODBG_SENDMODE_DMA       2
/**********************
// <o>Sendback Data Mode
//     <0=> By Function Call
//     <1=> By Interrupt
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
#define SINODBG_CFG_CORTEXM0   0x2
#define SINODBG_CFG_CORTEXM33  0x3
#define SINODBG_CFG_ARMSTAR    0x4

/**********************
//<o>IC Core
//  <0=>8051 Based 
//  <1=>Cortex-M3 Based 
//  <2=>Cortex-M0 Based 
//  <3=>Cortex-M33 Based 
//  <4=>ARM STAR Based 
**********************/  
#define SINODBG_CFG_ICCLASS    4

/**********************
// </e> Enable Motor Debug Feature
**********************/   
#endif
/**********************
// </e>Re-Coinfig UART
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
extern  void sinodbg_compiler_error(void); /* for remove compiler warning*/
#endif 

//--------- <<< end of configuration section >>>   -----------------------

#endif /*__SINODBG_H*/

