/*
            Copyright(C) 1997-2021.  Sinowealth Tech. Co., Ltd.
********************************************************************************
* @file    CFG33F2811.h  
* @author  
* @version V1.1.0
* @date    6-May-2022
* @brief   Keil configuration Wizard file.
********************************************************************************
*/
#ifndef __CFG33F2811_H__
#define __CFG33F2811_H__

#if defined(__clang__)
#if (__ARMCC_VERSION >= 6200001)
#pragma clang diagnostic ignored "-Winvalid-utf8"
#pragma clang diagnostic ignored "-Wunsafe-buffer-usage"
#pragma clang diagnostic ignored "-Wstrict-prototypes"
#endif
#endif

/*****************************************************************************
//--------- <<< Use Configuration Wizard in Context Menu >>> -----------------
*****************************************************************************/
//<h>Debug Options
/**********************
//<q> Default Assert Function
**********************/     
#define     ASSERT_ENABLE       0
#if ASSERT_ENABLE==1
#define DEFAULT_ASSERT_ENABLE
#endif    

/**********************
// debug printf
**********************/    
/**********************
//<o>Debug Printf Select
//   <0=>No Printf support
//   <1=>UART0
//   <2=>UART1
//   <3=>UART2
**********************/     
#define  USE_MODULE_DBG_PRINTF   0
#if USE_MODULE_DBG_PRINTF
#define _MODULE_DBG_PRINTF
#endif
    

#if USE_MODULE_DBG_PRINTF==1
#define _DBG_DEVICE_UART
#define PTN_DBG_UART            UART0
#endif
#if USE_MODULE_DBG_PRINTF==2
#define _DBG_DEVICE_UART
#define PTN_DBG_UART            UART1
#endif
#if USE_MODULE_DBG_PRINTF==3
#define _DBG_DEVICE_UART
#define PTN_DBG_UART            UART2
#endif

//<e>Workbench Debug Options
//<i>1. See uart options in uart module configuration
//<i>2. Use this feature need including sinodbg_xxx.c and sinodbg_xxx.lib
#define SINODBG_ENABLE 0
#if SINODBG_ENABLE

/**********************
//       <o>Uart Port Select
//             <1=>UART 0
//             <2=>UART 1
//             <3=>UART 2
**********************/     
#define SINODBG_UART_SEL 2


#if SINODBG_UART_SEL==1
#define SINODBG_UART           UART0
#define SINODBG_UART_ISR      UART0_Handler                   
#endif

#if SINODBG_UART_SEL==2
#define SINODBG_UART          UART1
#define SINODBG_UART_ISR      UART1_Handler                   
#endif


#if SINODBG_UART_SEL==3
#define SINODBG_UART          UART2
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
#define SINODBG_CFG_ICCLASS    4


#endif
/**********************
// </e> Enable Motor Debug Feature
**********************/   
//  </h> debug options

#ifdef __cplusplus
extern "C" {
extern void RetargetInit(void);
}
#else
extern void RetargetInit(void);
#endif

/***********************
//<e>Use Default SystemInit
************************/
#define     USE_DEFAULT_SYSTEMINIT 1
#if USE_DEFAULT_SYSTEMINIT
#define DEFAULT_SYSTEMINIT
#endif


/***********************
//<o> Clock Source  
//    <0=>HSI (8MHz)
//    <1=>HSE       
//    <2=>PLL       
**********************/     
#define     CLK_SRC             2
/*********************
//<o> HSI CLK 
**********************/
#define     HSI_CLK             8000000
/*********************
//<o> HSE CLK 
**********************/
#define     HSE_CLK             8000000
/*********************
//<e> Use PLL
**********************/


#define     PLL_EN              1
/***********************
//<o> PLL Clock Source  
//    <0=>HSI (8MHz)
//    <1=>HSE       
**********************/
#define     PLL_CLK_SRC         0


/*********************
//<q> CLK/2 TO PLL
**********************/
#define     PLL_XTPRE           1
#define PLL_IN PLL_CLK_SRC
/*********************
//<o> PLL MUL
**********************/
#define     PLL_MUL             42
/*********************
//<o> PLL DIV
**********************/
#define     PLL_DIV             1
/*********************
//</e>
**********************/
#if PLL_MUL < 15
#error "PLL MUL Need 15~78"
#endif
#ifdef _SH32F284
#if PLL_MUL > 46
#error "PLL MUL Need 15~46"
#endif
#else
#if PLL_MUL > 78
#error "PLL MUL Need 15~78"
#endif
#endif


#if PLL_DIV < 1
#error "PLL DIV Need 1~8"
#endif


/*********************
//<o>AHB CLOCK (HCLK)
//    <0=>FCLK/1
//    <1=>FCLK/2
//    <2=>FCLK/4
//    <3=>FCLK/8
//    <4=>FCLK/16
//    <5=>FCLK/32
**********************/
#define     CLK_AHB             0


/*********************
//<o>APB0 CLOCK
//    <0=>HCLK/1
//    <1=>HCLK/2
//    <2=>HCLK/4
//    <3=>HCLK/8
//    <4=>HCLK/16
**********************/
#define     CLK_APB0            0


/*********************
//<o>FLASH Latency
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
**********************/
#define     FLASH_LATENCY       2
/*********************
//<q> FLASH Prefetch
**********************/
#define     PREFETCH_EN         1
/*********************
//<q> FLASH Data Cache
**********************/
#define     DCACHE_EN           1


/***********************
//</e>
************************/
#if  (CLK_SRC == 0)
#define CLK_HZ   HSI_CLK
#elif (CLK_SRC == 1)
#define CLK_HZ   HSE_CLK
#else
#if (PLL_EN == 0)
#error ("System Clock Source is PLL, so PLL must enable")
#endif
#if (PLL_CLK_SRC == 0)
#define CLK_HZ   HSI_CLK
#else
#define CLK_HZ   HSE_CLK
#endif
#endif
#if (CLK_SRC == 2)
#define SYS_CLK  (CLK_HZ/(PLL_XTPRE+1) * PLL_MUL / PLL_DIV / 2)/(1<<CLK_AHB)
#else
#define SYS_CLK  CLK_HZ/(1<<CLK_AHB)
#endif
#if SYS_CLK > 35000000  && FLASH_LATENCY < 1
#error ("Flash Latency need >= 1")
#endif
#if SYS_CLK > 70000000  && FLASH_LATENCY < 2
#error ("Flash Latency need >= 2")
#endif
#if SYS_CLK > 110000000  && FLASH_LATENCY < 3
#error ("Flash Latency need >= 3")
#endif
#if SYS_CLK > 150000000  && FLASH_LATENCY < 4
#error ("Flash Latency need >= 4")
#endif
#if SYS_CLK > 180000000  && FLASH_LATENCY < 5
#error ("Flash Latency need >= 5")
#endif


#if (CLK_AHB == 0)
#define AHB_F 1
#elif (CLK_AHB == 1)
#define AHB_F 2
#elif (CLK_AHB == 2)
#define AHB_F 4
#elif (CLK_AHB == 3)
#define AHB_F 8
#elif (CLK_AHB == 4)
#define AHB_F 16
#elif (CLK_AHB == 5)
#define AHB_F 32
#endif
#if (CLK_APB0 == 1)
#define APB_F 2
#elif (CLK_APB0 == 0)
#define APB_F 1
#elif (CLK_APB0 == 2)
#define APB_F 4
#elif (CLK_APB0 == 3)
#define APB_F 8
#elif (CLK_APB0 == 4)
#define APB_F 16
#endif


//<h>NVIC&SysTick
//<e>SysTick
#define     CFG_SYSTICK_EN      1
// <o1>SysTick初始计数值 <0-0xFFFFFF>
//<i>Systick counter is a 24 bit counter, and the cycle value shall be reasonably set according to the clock selection
// <o2>SysTick重载周期值(us) <0-100000000>
//<i>Systick counter is a 24 bit counter, and the cycle value shall be reasonably set according to the clock selection
// <o3>SysTick时钟选择
//    <0=>外部参考时钟HCLK/8
//    <1=>内核时钟HCLK
// <q0>SysTick中断使能位
// <q4>SysTick上电初始化就启动计时


#define     CFG_SYSTICK_INT_EN  0
#define     CFG_SYSTICK_VAL_INIT 0
#define     CFG_SYSTICK_RL_VALUE 1000
#define     CFG_SYSTICK_CR_CLK  0
#define     CFG_SYSTICK_START_EN 1
#if CFG_SYSTICK_CR_CLK
#define CFG_SYSTICK_CLK SYS_CLK
#else
#define CFG_SYSTICK_CLK SYS_CLK/8
#endif
#define CFG_SYSTICK_LOAD_INIT (unsigned long)(CFG_SYSTICK_RL_VALUE*(CFG_SYSTICK_CLK/1000000.0))
//</e>


//<o0.8..10>中断优先级分组控制位
//<i>PRIGROUP 从子优先级中拆分抢占式优先级
//<0=>3位抢占式优先级, 0位子优先级
//<5=>2位抢占式优先级, 1位子优先级
//<6=>1位抢占式优先级, 2位子优先级
//<7=>0位抢占式优先级, 3位子优先级
#define     CFG_SCB_PRIGROUP_INIT 0


//<e>中断优先级设置
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_PRI_EN          0


//<o0.5..7>PRI_4 存储器管理 fault 的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_SCB_SHP4_INIT   0


//<o0.5..7>PRI_5 总线 fault 的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_SCB_SHP5_INIT   0


//<o0.5..7>PRI_6 用法 fault 的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_SCB_SHP6_INIT   0


//<o0.5..7>PRI_11 SVC 优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级


#define     CFG_SCB_SHP11_INIT  0


//<o0.5..7>PRI_12 调试监视器的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_SCB_SHP12_INIT  0


//<o0.5..7>PRI_14 PendSV 的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_SCB_SHP14_INIT  0


//<o0.5..7>PRI_15 SysTick 的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_SCB_SHP15_INIT  0
                                           

//<o0.5..7>HWINT_0 WWDT中断的优先级 <0-7>  
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP0_INIT   0


//<o0.5..7>HWINT_1 BOD中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP1_INIT   0


//<o0.5..7>HWINT_2 RCC中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP2_INIT   0


//<o0.5..7>HWINT_3 EXTI0中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP3_INIT   0


//<o0.5..7>HWINT_4 EXTI1中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP4_INIT   0


//<o0.5..7>HWINT_5 EXTI2中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP5_INIT   0


//<o0.5..7>HWINT_6 EXTI3中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP6_INIT   0


//<o0.5..7>HWINT_7 MCM_FLT中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP7_INIT   0


//<o0.5..7>HWINT_8 MCM_PWM中断的优先级 <0-7>
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP8_INIT   0


//<o0.5..7>HWINT_9 ADC中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP9_INIT   0


//<o0.5..7>HWINT_10 PCA0中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP10_INIT  0


//<o0.5..7>HWINT_11 PCA1中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP11_INIT  0


//<o0.5..7>HWINT_12 PCA0_FLT中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP12_INIT  0


//<o0.5..7>HWINT_13 PCA1_FLT中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP13_INIT  0


//<o0.5..7>HWINT_14 CMP0中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP14_INIT  0


//<o0.5..7>HWINT_15 CMP1中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP15_INIT  0
//<o0.5..7>HWINT_16 QEI中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP16_INIT  0


//<o0.5..7>HWINT_17 CAN中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP17_INIT  0


//<o0.5..7>HWINT_18 TWI中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP18_INIT  0


//<o0.5..7>HWINT_19 SPI中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP19_INIT  0


//<o0.5..7>HWINT_20 UART0中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP20_INIT  0


//<o0.5..7>HWINT_21 UART1中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP21_INIT  0


//<o0.5..7>HWINT_22 UART2中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP22_INIT  0


//<o0.5..7>HWINT_23 TIM7中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP23_INIT  0


//<o0.5..7>HWINT_24 TIM8中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP24_INIT  0


//<o0.5..7>HWINT_25 EXIT4_7中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP25_INIT  0


//<o0.5..7>HWINT_26 FIFO0中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP26_INIT  0


//<o0.5..7>HWINT_27 FIFO1中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP27_INIT  0


//<o0.5..7>HWINT_28 FIFO2中断的优先级 <0-7> 
//<i>3Bit控制优先级，范围0-7
//<i>若选择3位抢占式优先级, 0位子优先级，3Bit数据表示8级抢占优先级
//<i>若2位抢占式优先级, 1位子优先级，高2Bit数据表示4级抢占优先级，低1bit表示2级子优先级
//<i>若1位抢占式优先级, 2位子优先级，高1Bit数据表示2级抢占优先级，低2bit表示4级子优先级
//<i>若0位抢占式优先级, 3位子优先级，低3bit表示8级子优先级
#define     CFG_NVIC_IP28_INIT  0
//</e>
//</h>

//<e>SYS_CFG
#define     CFG_SYSCFG_EN       1
//<h>PWRCR
//<q0.9>LVREN: Low Voltage Reset Enable
//<O0.8>LVR Level
//   <0=>4.1V
//   <1=>2.8V
//<q0.7>BODEN: Brownout Detection Enable
//<q0.6>BODIE: BOD Interrupt Enable
//<o0.4..5>BOD mode selection
//    <0=>Rising exceeds threshold
//    <1=>Falling exceeds threshold
//    <2=>Both
//<o0.0..3>BOD Voltage Selection
//    <0=>2.8V
//    <1=>2.9V
//    <2=>3.0V
//    <3=>3.1V
//    <4=>3.2V
//    <5=>3.3V
//    <6=>3.4V
//    <7=>3.5V
//    <8=>3.6V
//    <9=>3.7V
//    <10=>3.8V
//    <11=>3.9V
//    <12=>4.0V
//    <13=>4.1V
//    <14=>4.2V
//    <15=>4.3V
//</h>
#define     CFG_SYSCFG_PWRCR_INIT 0
//<h>SAFR
//<o0.0..1>OSCCFG:XTAL1/XTAL2 Port Function
//   <0=>XTAL1/XTAL2 use as GPIO
//   <1=>XTAL1/XTAL2 use as crystal input
//   <2=>XTAL1 use as clock input, XTAL2 use as GPIO  
//<o0.2>Emulation Port Fuction
//     <0=>SW support
//     <1=>SWIO/SWCLK use as GPIO
//<q0.5>EXTI0 Trigger NMI Enable
//<q0.6>BOD Trigger NMI Enable
//<q0.7>CSM Trigger NMI Enable
//</h>
#define     CFG_SYSCFG_SAFR_INIT 0
//<h>DBGCR
//<q0.15>TWI running even if the core is halted
//<q0.14>SPI running even if the core is halted
//<q0.13>UART running even if the core is halted
//<q0.12>MCM running even if the core is halted
//<q0.11>TIM running even if the core is halted
//<q0.10>PCA running even if the core is halted
//<q0.9>WWDT running even if the core is halted
//<q0.8>IWDT running even if the core is halted
//<q0.7>QEI running even if the core is halted
//<q0.6>CAN running even if the core is halted
//</h>
#define     CFG_SYSCFG_DBGCR_INIT 0
//***********************************************************/
//</e>

//<e>IWDT
#define     CFG_IWDT_EN         0
// <q0.15> IWDTON_独立看门狗使能
//    <i>0:无意义
//    <i>1:启用IWDT
//<i>CR_独立看门狗控制寄存器
//<i>0x000 b31~16 b15    b14~12 b11~0   
//<i>CR    LOCK   IWDTON IWDTPR IWDTRLR 
//<i>此控制位只在OP_IWDT=0101b时有效。
//<i>此控制位的目的是在通过Option关闭看门狗后再通过软件方式打开。
//<i>此位由软件置’1’，但仅能由硬件在复位后清’0’。
// <o0.0..11> IWDTRLR_独立看门狗重载寄存器<0-4096>
//    用于定义看门狗计数器的重装载值。 
#define     CFG_IWDTRLR_INIT    4095
// <o0.12..14> IWDTPR_独立看门狗溢出时间
//<0=>理论值128ms
//<1=>理论值256ms
//<2=>理论值512ms
//<3=>理论值1.024s (默认)
//<4=>理论值2.048s
//<5=>理论值4.096s 
//<6=>理论值8.192s
//<7=>理论值16.384s
//<i>IWDTPR[2:0]上电默认值是011b。
#define     CFG_IWDTPR_INIT     12288


//***********************************************************/
//</e>


//<e>WWDT
#define     CFG_WWDT_EN         0
//<i>CR_窗口看门狗控制寄存器
//<i>0x000 b31~16 b15    b14    b13~11 b10~8  b7~0    
//<i>CR    LOCK   WWDTON WWDTIE -      WWDTPR WWDTRLR 
      

//<i>WTR_窗口看门狗窗口寄存器
//<i>0x00C b31~16 b15~8 b7~0    
//<i>WTR   LOCK   -     WWDTWTR 
// <q0.15> WWDTON_窗口看门狗使能
//    <i>0: 禁止WWDT
//    <i>1: 启用WWDT
//<i>此位由软件置’1’，但仅能由硬件在复位后清’0’。
// <o0.0..7> WWDTRLR_窗口看门狗重载寄存器<0-255>
//    用于定义看门狗计数器的重装载值。
// <o0.8..10> WWDTPR_窗口看门狗时钟预分频设置
//    <0=>预分频因子=1x256
//    <1=>预分频因子=2x256
//    <2=>预分频因子=4x256
//    <3=>预分频因子=8x256
//    <4=>预分频因子=16x256
//    <5=>预分频因子=32x256
//    <6=>预分频因子=64x256
//    <7=>预分频因子=128x256
// <q0.14> WWDTIE_窗口看门狗最迟喂狗中断使能
//    <i>0: 禁止WWDT中断
//    <i>1: 启用WWDT中断


#define     CFG_WWDT_CR_INIT    16639


#if ((CFG_WWDT_CR_INIT & (1<<14)) != 0)
	#define CFG_WWDT_INT_EN 1
#else
	#define CFG_WWDT_INT_EN 0
#endif


// <o0.0..7> WWDTWTR_窗口看门狗窗口值寄存器<0-255>
//    用于定义看门狗的窗口值。
//    该寄存器具有写保护，只有LOCK位为0x5AA5时才能写入，读出不受限制。
#define     CFG_WWDT_WTR_INIT   255
//***********************************************************/
//</e>
//<e>GPIO
#define     CFG_GPIO_EN         1


//<e>GPIOA  
#define     CFG_GPIOA_EN        1


// <h> Pin0  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA0_AFR         1


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA0_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA0_ODR         0


// <o> OT_端口输出方式配置
//    <0=>推挽输出（复位状态）
//    <1=>开漏输出
#define     CFG_PA0_OT          0


// <q> IE_端口输入使能位
#define     CFG_PA0_IE          1


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA0_TTLEN       0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA0_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA0_LOCK        0
// </h>


// <h> Pin1  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA1_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA1_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA1_ODR         0
// <q> IE_端口输入使能位
#define     CFG_PA1_IE          1
// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA1_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA1_LOCK        0
// </h>


// <h> Pin2  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA2_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA2_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA2_ODR         0


// <o> OT_端口输出方式配置
//    <0=>推挽输出（复位状态）
//    <1=>开漏输出
#define     CFG_PA2_OT          0


// <q> IE_端口输入使能位
#define     CFG_PA2_IE          1


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA2_TTLEN       0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA2_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA2_LOCK        0
// </h>


// <h> Pin3  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA3_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA3_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA3_ODR         0
// <q> IE_端口输入使能位
#define     CFG_PA3_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA3_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA3_LOCK        0
// </h>


// <h> Pin4  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA4_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA4_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA4_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PA4_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA4_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA4_LOCK        0
// </h>


// <h> Pin5  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA5_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA5_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA5_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PA5_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA5_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA5_LOCK        0
// </h>


// <h> Pin6  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA6_AFR         3


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA6_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA6_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PA6_IE          1


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA6_TTLEN       0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA6_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA6_LOCK        0
// </h>


// <h> Pin7 
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA7_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA7_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA7_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PA7_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA7_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA7_LOCK        0
// </h>


// <h> Pin8  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA8_AFR         0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA8_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA8_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PA8_IE          1
// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA8_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA8_LOCK        0
// </h>


// <h> Pin9  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA9_AFR         3


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA9_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA9_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PA9_IE          1
// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA9_TTLEN       0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA9_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA9_LOCK        0
// </h>


// <h> Pin10  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA10_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA10_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA10_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PA10_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA10_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA10_LOCK       0
// </h>


// <h> Pin11  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA11_AFR        3


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA11_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA11_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PA11_IE         1


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA11_TTLEN      0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA11_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA11_LOCK       0
// </h>


// <h> Pin12  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA12_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA12_MODER      1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA12_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PA12_IE         1


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA12_TTLEN      0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA12_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA12_LOCK       0
// </h>


// <h> Pin13  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA13_AFR        4


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA13_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA13_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PA13_IE         1
// <o> OT_端口输出方式配置
//    <0=>推挽输出（复位状态）
//    <1=>开漏输出
#define     CFG_PA13_OT         0


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA13_TTLEN      0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA13_PUPDR      1


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA13_LOCK       0
// </h>


// <h> Pin14  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA14_AFR        4


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA14_MODER      1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA14_ODR        1


// <q> IE_端口输入使能位
#define     CFG_PA14_IE         1


// <o> OT_端口输出方式配置
//    <0=>推挽输出（复位状态）
//    <1=>开漏输出
#define     CFG_PA14_OT         0
// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PA14_TTLEN      0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA14_PUPDR      1


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA14_LOCK       0
// </h>


// <h> Pin15  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA15_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PA15_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PA15_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PA15_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PA15_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PA15_LOCK       0
// </h>
//</e>


#define CFG_GPIO_OTYPER_A_INIT     (((uint32_t)CFG_PA14_OT<<14)\
                                      |(CFG_PA13_OT<<13)\
																		  |(CFG_PA2_OT<<2)\
																		  | CFG_PA0_OT)

#define CFG_GPIO_TTLEN_A_INIT     	(((uint32_t)CFG_PA14_TTLEN<<14)\
																		|(CFG_PA13_TTLEN<<13)\
																		|(CFG_PA12_TTLEN<<12)\
																		|(CFG_PA11_TTLEN<<11)\
																		|(CFG_PA9_TTLEN<<9)\
																		|(CFG_PA6_TTLEN<<6)\
																		|(CFG_PA2_TTLEN<<2)\
																		|(CFG_PA0_TTLEN<<0))

#define CFG_GPIO_IE_A_INIT     	(((uint32_t)CFG_PA15_IE<<15)\
																		|(CFG_PA14_IE<<14)\
																		|(CFG_PA13_IE<<13)\
																		|(CFG_PA12_IE<<12)\
																		|(CFG_PA11_IE<<11)\
																		|(CFG_PA10_IE<<10)\
																		|(CFG_PA9_IE<<9)\
																		|(CFG_PA8_IE<<8)\
																		|(CFG_PA7_IE<<7)\
																		|(CFG_PA6_IE<<6)\
																		|(CFG_PA5_IE<<5)\
																		|(CFG_PA4_IE<<4)\
																		|(CFG_PA3_IE<<3)\
																		|(CFG_PA2_IE<<2)\
																		|(CFG_PA1_IE<<1)\
																		|CFG_PA0_IE)
																		

#define CFG_GPIO_PUPDR_A_INIT     	(((uint32_t)CFG_PA15_PUPDR<<30)\
																		|(CFG_PA14_PUPDR<<28)\
																		|(CFG_PA13_PUPDR<<26)\
																		|(CFG_PA12_PUPDR<<24)\
																		|(CFG_PA11_PUPDR<<22)\
																		|(CFG_PA10_PUPDR<<20)\
																		|(CFG_PA9_PUPDR<<18)\
																		|(CFG_PA8_PUPDR<<16)\
																		|(CFG_PA7_PUPDR<<14)\
																		|(CFG_PA6_PUPDR<<12)\
																		|(CFG_PA5_PUPDR<<10)\
																		|(CFG_PA4_PUPDR<<8)\
																		|(CFG_PA3_PUPDR<<6)\
																		|(CFG_PA2_PUPDR<<4)\
																		|(CFG_PA1_PUPDR<<2)\
																		|CFG_PA0_PUPDR)
																		

#define CFG_GPIO_AFRH_A_INIT     		(((uint32_t)CFG_PA15_AFR<<28)\
																		|(CFG_PA14_AFR<<24)\
																		|(CFG_PA13_AFR<<20)\
																		|(CFG_PA12_AFR<<16)\
																		|(CFG_PA11_AFR<<12)\
																		|(CFG_PA10_AFR<<8)\
																		|(CFG_PA9_AFR<<4)\
																		|CFG_PA8_AFR)
															

#define CFG_GPIO_AFRL_A_INIT				(((uint32_t)CFG_PA7_AFR<<28)\
																		|(CFG_PA6_AFR<<24)\
																		|(CFG_PA5_AFR<<20)\
																		|(CFG_PA4_AFR<<16)\
																		|(CFG_PA3_AFR<<12)\
																		|(CFG_PA2_AFR<<8)\
																		|(CFG_PA1_AFR<<4)\
																		|CFG_PA0_AFR)																		
																		

#define CFG_GPIO_ODR_A_INIT         (((uint32_t)CFG_PA15_ODR<<15)\
																		|(CFG_PA14_ODR<<14)\
																		|(CFG_PA13_ODR<<13)\
																		|(CFG_PA12_ODR<<12)\
																		|(CFG_PA11_ODR<<11)\
																		|(CFG_PA10_ODR<<10)\
																		|(CFG_PA9_ODR<<9)\
																		|(CFG_PA8_ODR<<8)\
																		|(CFG_PA7_ODR<<7)\
																		|(CFG_PA6_ODR<<6)\
																		|(CFG_PA5_ODR<<5)\
																		|(CFG_PA4_ODR<<4)\
																		|(CFG_PA3_ODR<<3)\
																		|(CFG_PA2_ODR<<2)\
																		|(CFG_PA1_ODR<<1)\
																		|CFG_PA0_ODR)																		
																		

#define CFG_GPIO_MODER_A_INIT     	(((uint32_t)CFG_PA15_MODER<<15)\
																		|(CFG_PA14_MODER<<14)\
																		|(CFG_PA13_MODER<<13)\
																		|(CFG_PA12_MODER<<12)\
																		|(CFG_PA11_MODER<<11)\
																		|(CFG_PA10_MODER<<10)\
																		|(CFG_PA9_MODER<<9)\
																		|(CFG_PA8_MODER<<8)\
																		|(CFG_PA7_MODER<<7)\
																		|(CFG_PA6_MODER<<6)\
																		|(CFG_PA5_MODER<<5)\
																		|(CFG_PA4_MODER<<4)\
																		|(CFG_PA3_MODER<<3)\
																		|(CFG_PA2_MODER<<2)\
																		|(CFG_PA1_MODER<<1)\
																		|CFG_PA0_MODER)	
																		


#define CFG_GPIO_LCKR_A_INIT     	  (((uint32_t)CFG_PA15_LOCK<<15)\
																		|(CFG_PA14_LOCK<<14)\
																		|(CFG_PA13_LOCK<<13)\
																		|(CFG_PA12_LOCK<<12)\
																		|(CFG_PA11_LOCK<<11)\
																		|(CFG_PA10_LOCK<<10)\
																		|(CFG_PA9_LOCK<<9)\
																		|(CFG_PA8_LOCK<<8)\
																		|(CFG_PA7_LOCK<<7)\
																		|(CFG_PA6_LOCK<<6)\
																		|(CFG_PA5_LOCK<<5)\
																		|(CFG_PA4_LOCK<<4)\
																		|(CFG_PA3_LOCK<<3)\
																		|(CFG_PA2_LOCK<<2)\
																		|(CFG_PA1_LOCK<<1)\
																		|CFG_PA0_LOCK)	
																		

//<e>GPIOB  
#define     CFG_GPIOB_EN        1


// <h> Pin0  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB0_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB0_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB0_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB0_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB0_PUPDR       1


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB0_LOCK        0
// </h>


// <h> Pin1  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB1_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB1_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB1_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB1_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB1_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB1_LOCK        0
// </h>


// <h> Pin2  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB2_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB2_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB2_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB2_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB2_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB2_LOCK        0
// </h>


// <h> Pin3  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB3_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB3_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB3_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB3_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB3_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB3_LOCK        0
// </h>


// <h> Pin4  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB4_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB4_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB4_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB4_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB4_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB4_LOCK        0
// </h>


// <h> Pin5  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB5_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB5_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB5_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB5_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB5_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB5_LOCK        0
// </h>


// <h> Pin6  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB6_AFR         2


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB6_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB6_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB6_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB6_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB6_LOCK        0
// </h>


// <h> Pin7 
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB7_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB7_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB7_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB7_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB7_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB7_LOCK        0
// </h>


// <h> Pin8  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB8_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB8_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB8_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB8_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB8_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB8_LOCK        0
// </h>


// <h> Pin9  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB9_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB9_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB9_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PB9_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB9_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB9_LOCK        0
// </h>


// <h> Pin10  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB10_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB10_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB10_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PB10_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB10_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB10_LOCK       0
// </h>


// <h> Pin11  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB11_AFR        7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB11_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB11_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PB11_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB11_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB11_LOCK       0
// </h>


// <h> Pin12  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB12_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB12_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB12_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PB12_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB12_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB12_LOCK       0
// </h>


// <h> Pin13  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB13_AFR        7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB13_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB13_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PB13_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB13_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB13_LOCK       0
// </h>


// <h> Pin14  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB14_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB14_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB14_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PB14_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB14_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB14_LOCK       0
// </h>


// <h> Pin15  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB15_AFR        7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PB15_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PB15_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PB15_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PB15_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PB15_LOCK       0
// </h>
//</e>


																	

#define CFG_GPIO_IE_B_INIT     	(((uint32_t)CFG_PB15_IE<<15)\
																		|(CFG_PB14_IE<<14)\
																		|(CFG_PB13_IE<<13)\
																		|(CFG_PB12_IE<<12)\
																		|(CFG_PB11_IE<<11)\
																		|(CFG_PB10_IE<<10)\
																		|(CFG_PB9_IE<<9)\
																		|(CFG_PB8_IE<<8)\
																		|(CFG_PB7_IE<<7)\
																		|(CFG_PB6_IE<<6)\
																		|(CFG_PB5_IE<<5)\
																		|(CFG_PB4_IE<<4)\
																		|(CFG_PB3_IE<<3)\
																		|(CFG_PB2_IE<<2)\
																		|(CFG_PB1_IE<<1)\
																		|CFG_PB0_IE)
																		

#define CFG_GPIO_PUPDR_B_INIT     	(((uint32_t)CFG_PB15_PUPDR<<30)\
																		|(CFG_PB14_PUPDR<<28)\
																		|(CFG_PB13_PUPDR<<26)\
																		|(CFG_PB12_PUPDR<<24)\
																		|(CFG_PB11_PUPDR<<22)\
																		|(CFG_PB10_PUPDR<<20)\
																		|(CFG_PB9_PUPDR<<18)\
																		|(CFG_PB8_PUPDR<<16)\
																		|(CFG_PB7_PUPDR<<14)\
																		|(CFG_PB6_PUPDR<<12)\
																		|(CFG_PB5_PUPDR<<10)\
																		|(CFG_PB4_PUPDR<<8)\
																		|(CFG_PB3_PUPDR<<6)\
																		|(CFG_PB2_PUPDR<<4)\
																		|(CFG_PB1_PUPDR<<2)\
																		|CFG_PB0_PUPDR)
																		

#define CFG_GPIO_AFRH_B_INIT     		(((uint32_t)CFG_PB15_AFR<<28)\
																		|(CFG_PB14_AFR<<24)\
																		|(CFG_PB13_AFR<<20)\
																		|(CFG_PB12_AFR<<16)\
																		|(CFG_PB11_AFR<<12)\
																		|(CFG_PB10_AFR<<8)\
																		|(CFG_PB9_AFR<<4)\
																		|CFG_PB8_AFR)
															

#define CFG_GPIO_AFRL_B_INIT				(((uint32_t)CFG_PB7_AFR<<28)\
																		|(CFG_PB6_AFR<<24)\
																		|(CFG_PB5_AFR<<20)\
																		|(CFG_PB4_AFR<<16)\
																		|(CFG_PB3_AFR<<12)\
																		|(CFG_PB2_AFR<<8)\
																		|(CFG_PB1_AFR<<4)\
																		|CFG_PB0_AFR)																		
																		

#define CFG_GPIO_ODR_B_INIT         (((uint32_t)CFG_PB15_ODR<<15)\
																		|(CFG_PB14_ODR<<14)\
																		|(CFG_PB13_ODR<<13)\
																		|(CFG_PB12_ODR<<12)\
																		|(CFG_PB11_ODR<<11)\
																		|(CFG_PB10_ODR<<10)\
																		|(CFG_PB9_ODR<<9)\
																		|(CFG_PB8_ODR<<8)\
																		|(CFG_PB7_ODR<<7)\
																		|(CFG_PB6_ODR<<6)\
																		|(CFG_PB5_ODR<<5)\
																		|(CFG_PB4_ODR<<4)\
																		|(CFG_PB3_ODR<<3)\
																		|(CFG_PB2_ODR<<2)\
																		|(CFG_PB1_ODR<<1)\
																		|CFG_PB0_ODR)																		
																		

#define CFG_GPIO_MODER_B_INIT     	(((uint32_t)CFG_PB15_MODER<<15)\
																		|(CFG_PB14_MODER<<14)\
																		|(CFG_PB13_MODER<<13)\
																		|(CFG_PB12_MODER<<12)\
																		|(CFG_PB11_MODER<<11)\
																		|(CFG_PB10_MODER<<10)\
																		|(CFG_PB9_MODER<<9)\
																		|(CFG_PB8_MODER<<8)\
																		|(CFG_PB7_MODER<<7)\
																		|(CFG_PB6_MODER<<6)\
																		|(CFG_PB5_MODER<<5)\
																		|(CFG_PB4_MODER<<4)\
																		|(CFG_PB3_MODER<<3)\
																		|(CFG_PB2_MODER<<2)\
																		|(CFG_PB1_MODER<<1)\
																		|CFG_PB0_MODER)	


#define CFG_GPIO_LCKR_B_INIT     	  (((uint32_t)CFG_PB15_LOCK<<15)\
																		|(CFG_PB14_LOCK<<14)\
																		|(CFG_PB13_LOCK<<13)\
																		|(CFG_PB12_LOCK<<12)\
																		|(CFG_PB11_LOCK<<11)\
																		|(CFG_PB10_LOCK<<10)\
																		|(CFG_PB9_LOCK<<9)\
																		|(CFG_PB8_LOCK<<8)\
																		|(CFG_PB7_LOCK<<7)\
																		|(CFG_PB6_LOCK<<6)\
																		|(CFG_PB5_LOCK<<5)\
																		|(CFG_PB4_LOCK<<4)\
																		|(CFG_PB3_LOCK<<3)\
																		|(CFG_PB2_LOCK<<2)\
																		|(CFG_PB1_LOCK<<1)\
																		|CFG_PB0_LOCK)	
																		

//<e>GPIOC  
#define     CFG_GPIOC_EN        1


// <h> Pin0  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC0_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC0_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC0_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC0_IE          1


// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PC0_TTLEN       0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC0_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC0_LOCK        0
// </h>


// <h> Pin1  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC1_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC1_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC1_ODR         0


// <o> OT_端口输出方式配置
//    <0=>推挽输出（复位状态）
//    <1=>开漏输出
#define     CFG_PC1_OT          0


// <q> IE_端口输入使能位
#define     CFG_PC1_IE          1
// <o> TTLEN_端口TTL电平选择寄存器
//    <0=>选择CMOS输入（复位状态）
//    <1=>选择TTL输入
#define     CFG_PC1_TTLEN       0


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC1_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC1_LOCK        0
// </h>


// <h> Pin2  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC2_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC2_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC2_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC2_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC2_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC2_LOCK        0
// </h>


// <h> Pin3  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC3_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC3_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC3_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC3_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC3_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC3_LOCK        0
// </h>


// <h> Pin4  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC4_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC4_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC4_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC4_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC4_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC4_LOCK        0
// </h>


// <h> Pin5  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC5_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC5_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC5_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC5_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC5_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC5_LOCK        0
// </h>


// <h> Pin6  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC6_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC6_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC6_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC6_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC6_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC6_LOCK        0
// </h>


// <h> Pin7 
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC7_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC7_MODER       1


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC7_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC7_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC7_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC7_LOCK        0
// </h>


// <h> Pin8  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC8_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC8_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC8_ODR         0


// <q> IE_端口输入使能位
#define     CFG_PC8_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC8_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC8_LOCK        0
// </h>


// <h> Pin9  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC9_AFR         7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC9_MODER       0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC9_ODR         0


// <o> OT_端口输出方式配置
//    <0=>推挽输出（复位状态）
//    <1=>开漏输出
#define     CFG_PC9_OT          0


// <q> IE_端口输入使能位
#define     CFG_PC9_IE          1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC9_PUPDR       0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC9_LOCK        0
// </h>


// <h> Pin10  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC10_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC10_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC10_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PC10_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC10_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC10_LOCK       0
// </h>


// <h> Pin11  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC11_AFR        7


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC11_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC11_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PC11_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC11_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC11_LOCK       0
// </h>


// <h> Pin12  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC12_AFR        0


// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC12_MODER      0


// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC12_ODR        0


// <q> IE_端口输入使能位
#define     CFG_PC12_IE         1


// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC12_PUPDR      0


// <q> LCKy_端口锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC12_LOCK       0
// </h>

// <h> Pin13  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
#define     CFG_PC13_AFR        0

// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC13_MODER      0

// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC13_ODR        0

// <q> IE_端口输入使能位
#define     CFG_PC13_IE         1

// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC13_PUPDR      0

// <q> LCKy_端口C锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC13_LOCK       0
// </h>

// <h> Pin14  
// <o> AFR_端口复用功能选择位
//    AFR功能选择:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO

#define     CFG_PC14_AFR        0

// <o> MODER_端口模式配置
//    <0=>输入
//    <1=>输出 
#define     CFG_PC14_MODER      0

// <o> ODR_端口输出电平
//    <0=>低电平
//    <1=>高电平
#define     CFG_PC14_ODR        0

// <q> IE_端口输入使能位
#define     CFG_PC14_IE         1

// <o> PUPDR_端口上下拉配置
//    <0=>无上拉（复位状态）
//    <1=>上拉
#define     CFG_PC14_PUPDR      0

// <q> LCKy_端口C锁定位
//    <0=>端口位配置未锁定
//    <1=>端口位配置锁定
#define     CFG_PC14_LOCK       0
// </h>

//</e>


#define CFG_GPIO_OTYPER_C_INIT     (((uint32_t)CFG_PC1_OT<<1)\
																		|CFG_PC0_OT)
																	

#define CFG_GPIO_IE_C_INIT     	(((uint32_t)CFG_PC14_IE<<14)\
																		|(CFG_PC13_IE<<13)\
																		|(CFG_PC12_IE<<12)\
																		|(CFG_PC11_IE<<11)\
																		|(CFG_PC10_IE<<10)\
																		|(CFG_PC9_IE<<9)\
																		|(CFG_PC8_IE<<8)\
																		|(CFG_PC7_IE<<7)\
																		|(CFG_PC6_IE<<6)\
																		|(CFG_PC5_IE<<5)\
																		|(CFG_PC4_IE<<4)\
																		|(CFG_PC3_IE<<3)\
																		|(CFG_PC2_IE<<2)\
																		|(CFG_PC1_IE<<1)\
																		|CFG_PC0_IE) 
																		

#define CFG_GPIO_PUPDR_C_INIT     	(((uint32_t)CFG_PC14_PUPDR<<28)\
																		|(CFG_PC13_PUPDR<<26)\
																		|(CFG_PC12_PUPDR<<24)\
																		|(CFG_PC11_PUPDR<<22)\
																		|(CFG_PC10_PUPDR<<20)\
																		|(CFG_PC9_PUPDR<<18)\
																		|(CFG_PC8_PUPDR<<16)\
																		|(CFG_PC7_PUPDR<<14)\
																		|(CFG_PC6_PUPDR<<12)\
																		|(CFG_PC5_PUPDR<<10)\
																		|(CFG_PC4_PUPDR<<8)\
																		|(CFG_PC3_PUPDR<<6)\
																		|(CFG_PC2_PUPDR<<4)\
																		|(CFG_PC1_PUPDR<<2)\
																		|CFG_PC0_PUPDR)
																		

#define CFG_GPIO_AFRH_C_INIT     		(((uint32_t)CFG_PC14_AFR<<24)\
																		|(CFG_PC13_AFR<<20)\
																		|(CFG_PC12_AFR<<16)\
																		|(CFG_PC11_AFR<<12)\
																		|(CFG_PC10_AFR<<8)\
																		|(CFG_PC9_AFR<<4)\
																		|CFG_PC8_AFR)
															

#define CFG_GPIO_AFRL_C_INIT				(((uint32_t)CFG_PC7_AFR<<28)\
																		|(CFG_PC6_AFR<<24)\
																		|(CFG_PC5_AFR<<20)\
																		|(CFG_PC4_AFR<<16)\
																		|(CFG_PC3_AFR<<12)\
																		|(CFG_PC2_AFR<<8)\
																		|(CFG_PC1_AFR<<4)\
																		|CFG_PC0_AFR)																		
																		

#define CFG_GPIO_ODR_C_INIT         (((uint32_t)CFG_PC14_ODR<<14)\
																		|(CFG_PC13_ODR<<13)\
																		|(CFG_PC12_ODR<<12)\
																		|(CFG_PC11_ODR<<11)\
																		|(CFG_PC10_ODR<<10)\
																		|(CFG_PC9_ODR<<9)\
																		|(CFG_PC8_ODR<<8)\
																		|(CFG_PC7_ODR<<7)\
																		|(CFG_PC6_ODR<<6)\
																		|(CFG_PC5_ODR<<5)\
																		|(CFG_PC4_ODR<<4)\
																		|(CFG_PC3_ODR<<3)\
																		|(CFG_PC2_ODR<<2)\
																		|(CFG_PC1_ODR<<1)\
																		|CFG_PC0_ODR)																		
																		

#define CFG_GPIO_MODER_C_INIT     	(((uint32_t)CFG_PC14_MODER<<14)\
																		|(CFG_PC13_MODER<<13)\
																		|(CFG_PC12_MODER<<12)\
																		|(CFG_PC11_MODER<<11)\
																		|(CFG_PC10_MODER<<10)\
																		|(CFG_PC9_MODER<<9)\
																		|(CFG_PC8_MODER<<8)\
																		|(CFG_PC7_MODER<<7)\
																		|(CFG_PC6_MODER<<6)\
																		|(CFG_PC5_MODER<<5)\
																		|(CFG_PC4_MODER<<4)\
																		|(CFG_PC3_MODER<<3)\
																		|(CFG_PC2_MODER<<2)\
																		|(CFG_PC1_MODER<<1)\
																		|CFG_PC0_MODER)	


#define CFG_GPIO_LCKR_C_INIT     	  (((uint32_t)CFG_PC14_LOCK<<14)\
																		|(CFG_PC13_LOCK<<13)\
																		|(CFG_PC12_LOCK<<12)\
																		|(CFG_PC11_LOCK<<11)\
																		|(CFG_PC10_LOCK<<10)\
																		|(CFG_PC9_LOCK<<9)\
																		|(CFG_PC8_LOCK<<8)\
																		|(CFG_PC7_LOCK<<7)\
																		|(CFG_PC6_LOCK<<6)\
																		|(CFG_PC5_LOCK<<5)\
																		|(CFG_PC4_LOCK<<4)\
																		|(CFG_PC3_LOCK<<3)\
																		|(CFG_PC2_LOCK<<2)\
																		|(CFG_PC1_LOCK<<1)\
																		|CFG_PC0_LOCK)


#define CFG_GPIO_TTLEN_C_INIT     	(((uint32_t)CFG_PC1_TTLEN<<1)\
																		|(CFG_PC0_TTLEN<<0))	

//</e>	


																	

//<e>EXTI
#define     CFG_EXTI_EN         0
//<e7>EXTI0
// <q0> IMR0_开放EXTI0上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR0_开放EXTI0上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR0_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//    <i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR0_允许EXTI0上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR0_允许EXTI0上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS0_EXTI0采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN0_EXTI0连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI0_IMR_BIT   0
#define     CFG_EXTI0_EMR_BIT   0
#define     CFG_EXTI0_TMR_BIT   0
#define     CFG_EXTI0_RTR_BIT   0
#define     CFG_EXTI0_FTR_BIT   0
#define     CFG_EXTI0_PS_BIT    0
#define     CFG_EXTI0_SN_BIT    3
#define     CFG_EXTI0_EN        0


//<e7>EXTI1
// <q0> IMR1_开放EXTI1上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR1_开放EXTI1上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR1_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//    <i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR1_允许EXTI1上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR1_允许EXTI1上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS1_EXTI1采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN1_EXTI1连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI1_IMR_BIT   0
#define     CFG_EXTI1_EMR_BIT   0
#define     CFG_EXTI1_TMR_BIT   0
#define     CFG_EXTI1_RTR_BIT   0
#define     CFG_EXTI1_FTR_BIT   0
#define     CFG_EXTI1_PS_BIT    0
#define     CFG_EXTI1_SN_BIT    0
#define     CFG_EXTI1_EN        0
//<e7>EXTI2
// <q0> IMR2_开放EXTI2上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR2_开放EXTI2上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR2_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//<i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。
//<i>电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR2_允许EXTI2上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR2_允许EXTI2上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS2_EXTI2采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN2_EXTI2连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI2_IMR_BIT   0
#define     CFG_EXTI2_EMR_BIT   0
#define     CFG_EXTI2_TMR_BIT   0
#define     CFG_EXTI2_RTR_BIT   0
#define     CFG_EXTI2_FTR_BIT   0
#define     CFG_EXTI2_PS_BIT    0
#define     CFG_EXTI2_SN_BIT    0
#define     CFG_EXTI2_EN        0
//<e7>EXTI3
// <q0> IMR3_开放EXTI3上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR3_开放EXTI3上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR3_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//<i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。
//<i>电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR3_允许EXTI3上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR3_允许EXTI3上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS3_EXTI3采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN3_EXTI3连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI3_IMR_BIT   0
#define     CFG_EXTI3_EMR_BIT   0
#define     CFG_EXTI3_TMR_BIT   0
#define     CFG_EXTI3_RTR_BIT   0
#define     CFG_EXTI3_FTR_BIT   0
#define     CFG_EXTI3_PS_BIT    0
#define     CFG_EXTI3_SN_BIT    0
#define     CFG_EXTI3_EN        0


//<e7>EXTI4
// <q0> IMR4_开放EXTI4上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR4_开放EXTI4上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR4_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//    <i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。
//<i>电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR4_允许EXTI4上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR4_允许EXTI4上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS4_EXTI4采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN4_EXTI4连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI4_IMR_BIT   0
#define     CFG_EXTI4_EMR_BIT   0
#define     CFG_EXTI4_TMR_BIT   0
#define     CFG_EXTI4_RTR_BIT   0
#define     CFG_EXTI4_FTR_BIT   0
#define     CFG_EXTI4_PS_BIT    0
#define     CFG_EXTI4_SN_BIT    0
#define     CFG_EXTI4_EN        0


//<e7>EXTI5
// <q0> IMR5_开放EXTI5上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR5_开放EXTI5上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR5_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//    <i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。
//<i>电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR5_允许EXTI5上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR5_允许EXTI5上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS5_EXTI5采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN5_EXTI5连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI5_IMR_BIT   0
#define     CFG_EXTI5_EMR_BIT   0
#define     CFG_EXTI5_TMR_BIT   0
#define     CFG_EXTI5_RTR_BIT   0
#define     CFG_EXTI5_FTR_BIT   0
#define     CFG_EXTI5_PS_BIT    0
#define     CFG_EXTI5_SN_BIT    0
#define     CFG_EXTI5_EN        0


//<e7>EXTI6
// <q0> IMR6_开放EXTI6上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR6_开放EXTI6上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR6_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//    <i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR6_允许EXTI6上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR6_允许EXTI6上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS6_EXTI6采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN6_EXTI6连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI6_IMR_BIT   0
#define     CFG_EXTI6_EMR_BIT   0
#define     CFG_EXTI6_TMR_BIT   0
#define     CFG_EXTI6_RTR_BIT   0
#define     CFG_EXTI6_FTR_BIT   0
#define     CFG_EXTI6_PS_BIT    0
#define     CFG_EXTI6_SN_BIT    0
#define     CFG_EXTI6_EN        0


//<e7>EXTI7
// <q0> IMR7_开放EXTI7上的中断请求
//     <i>0: 屏蔽来自线y上的中断请求
//     <i>1: 开放来自线y上的中断请求
// <q1> EMR7_开放EXTI7上的事件请求
//     <i>0: 屏蔽来自线y上的事件请求
//     <i>1: 开放来自线y上的事件请求
// <o2> TMR7_EXTI上的触发模式选择位
//     <0=>边沿触发
//     <1=>电平触发
//    <i>边沿触发为one-shot方式，触发后通过软件clear pending flag来清除标志位。电平触发为level方式，触发后只能通过外部电平变化来清除标志位，无法通过软件清除。
// <q3> RTR7_允许EXTI7上的上升沿/高电平触发中断和事件
//     <i>0: 禁止输入线y上的上升沿/高电平触发(中断和事件)
//     <i>1: 允许输入线y上的上升沿/高电平触发(中断和事件)
// <q4> FTR7_允许EXTI7上的下降沿/低电平触发中断和事件
//     <i>0: 禁止输入线y上的下降沿/低电平触发(中断和事件)
//     <i>1: 允许输入线y上的下降沿/低电平触发(中断和事件)
// <o5> PS7_EXTI7采样时钟预分频比选择位
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN7_EXTI7连续采样次数选择位
//    <0=>1
//    <1=>2
//    <2=>3
//    <3=>4 
//</e>
#define     CFG_EXTI7_IMR_BIT   0
#define     CFG_EXTI7_EMR_BIT   0
#define     CFG_EXTI7_TMR_BIT   0
#define     CFG_EXTI7_RTR_BIT   0
#define     CFG_EXTI7_FTR_BIT   0
#define     CFG_EXTI7_PS_BIT    0
#define     CFG_EXTI7_SN_BIT    0
#define     CFG_EXTI7_EN        0


#define CFG_EXTI_CFG_INIT     (((uint32_t)CFG_EXTI7_EN<<7)\
															|(CFG_EXTI6_EN<<6)\
															|(CFG_EXTI5_EN<<5)\
															|(CFG_EXTI4_EN<<4)\
															|(CFG_EXTI3_EN<<3)\
															|(CFG_EXTI2_EN<<2)\
															|(CFG_EXTI1_EN<<1)\
															|CFG_EXTI0_EN)
#define CFG_EXTI_IMR_INIT     (((uint32_t)CFG_EXTI7_IMR_BIT<<7)\
															|(CFG_EXTI6_IMR_BIT<<6)\
															|(CFG_EXTI5_IMR_BIT<<5)\
															|(CFG_EXTI4_IMR_BIT<<4)\
															|(CFG_EXTI3_IMR_BIT<<3)\
															|(CFG_EXTI2_IMR_BIT<<2)\
															|(CFG_EXTI1_IMR_BIT<<1)\
															|CFG_EXTI0_IMR_BIT)


#define CFG_EXTI_EMR_INIT     (((uint32_t)CFG_EXTI7_EMR_BIT<<7)\
															|(CFG_EXTI6_EMR_BIT<<6)\
															|(CFG_EXTI5_EMR_BIT<<5)\
															|(CFG_EXTI4_EMR_BIT<<4)\
															|(CFG_EXTI3_EMR_BIT<<3)\
															|(CFG_EXTI2_EMR_BIT<<2)\
															|(CFG_EXTI1_EMR_BIT<<1)\
															|CFG_EXTI0_EMR_BIT)
															

#define CFG_EXTI_TMSR_INIT     (((uint32_t)CFG_EXTI7_TMR_BIT<<7)\
															|(CFG_EXTI6_TMR_BIT<<6)\
															|(CFG_EXTI5_TMR_BIT<<5)\
															|(CFG_EXTI4_TMR_BIT<<4)\
															|(CFG_EXTI3_TMR_BIT<<3)\
															|(CFG_EXTI2_TMR_BIT<<2)\
															|(CFG_EXTI1_TMR_BIT<<1)\
															|CFG_EXTI0_TMR_BIT)
															

#define CFG_EXTI_RTSR_INIT    (((uint32_t)CFG_EXTI7_RTR_BIT<<7)\
															|(CFG_EXTI6_RTR_BIT<<6)\
															|(CFG_EXTI5_RTR_BIT<<5)\
															|(CFG_EXTI4_RTR_BIT<<4)\
															|(CFG_EXTI3_RTR_BIT<<3)\
															|(CFG_EXTI2_RTR_BIT<<2)\
															|(CFG_EXTI1_RTR_BIT<<1)\
															|CFG_EXTI0_RTR_BIT)															


#define CFG_EXTI_FTSR_INIT    (((uint32_t)CFG_EXTI7_FTR_BIT<<7)\
															|(CFG_EXTI6_FTR_BIT<<6)\
															|(CFG_EXTI5_FTR_BIT<<5)\
															|(CFG_EXTI4_FTR_BIT<<4)\
															|(CFG_EXTI3_FTR_BIT<<3)\
															|(CFG_EXTI2_FTR_BIT<<2)\
															|(CFG_EXTI1_FTR_BIT<<1)\
															|CFG_EXTI0_FTR_BIT)		
															

#define CFG_EXTI_SAMP_INIT   (((uint32_t)CFG_EXTI7_PS_BIT<<30)\
															|(CFG_EXTI7_SN_BIT<<28)\
															|(CFG_EXTI6_PS_BIT<<26)\
															|(CFG_EXTI6_SN_BIT<<24)\
															|(CFG_EXTI5_PS_BIT<<22)\
															|(CFG_EXTI5_SN_BIT<<20)\
															|(CFG_EXTI4_PS_BIT<<18)\
															|(CFG_EXTI4_SN_BIT<<16)\
															|(CFG_EXTI3_PS_BIT<<14)\
															|(CFG_EXTI3_SN_BIT<<12)\
															|(CFG_EXTI2_PS_BIT<<10)\
															|(CFG_EXTI2_SN_BIT<<8)\
															|(CFG_EXTI1_PS_BIT<<6)\
															|(CFG_EXTI1_SN_BIT<<4)\
															|(CFG_EXTI0_PS_BIT<<2)\
															|CFG_EXTI0_SN_BIT)	
														

#define CFG_EXTI0_INT_EN CFG_EXTI0_EN
#define CFG_EXTI1_INT_EN CFG_EXTI1_EN
#define CFG_EXTI2_INT_EN CFG_EXTI2_EN
#define CFG_EXTI3_INT_EN CFG_EXTI3_EN
#define CFG_EXTI4_7_INT_EN (CFG_EXTI4_EN | CFG_EXTI5_EN | CFG_EXTI6_EN | CFG_EXTI7_EN )
//</e>


//<e>MCM
#define     CFG_MCM_PWMOE       1
#define  CFG_MCM_EN CFG_MCM_PWMOE
// <o> PWMPSQ_PWM分频系数<0-65535>
//<i>PWM时钟为(HCLK/(PSQ[15:0]+1)) 
#define     CFG_MCM_PWMPSQ_INIT 0


// <o> PWMP_PWM频率 (0-100000Hz) <0-100000> 
#define     CFG_MCM_PWMP_F      12000
//<o0>PWMD0:  PWM0占空比 (0.1%) <0-1000>
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形
//<o1>PWMD1:  PWM1占空比 (0.1%) <0-1000>
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形
//<o2>PWMD2:  PWM2占空比 (0.1%) <0-1000>
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形
//<o3>PWMD01: PWM01占空比 (0.1%) <0-1000>
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形
//<o4>PWMD11: PWM11占空比 (0.1%) <0-1000>
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形
//<o5>PWMD21: PWM21占空比 (0.1%) <0-1000>
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形
#define     CFG_MCM_PWM0_DUTY   500
#define     CFG_MCM_PWM1_DUTY   500
#define     CFG_MCM_PWM2_DUTY   500
#define     CFG_MCM_PWM01_DUTY  500
#define     CFG_MCM_PWM11_DUTY  500
#define     CFG_MCM_PWM21_DUTY  500
// <o0.1..3> SECTOR_SVPWM象限设定位
//<i>依次是MAX、MUM、MIN
//    <0=>PWM2D > PWM1D > PWM0D
//    <1=>PWM2D > PWM0D > PWM1D
//    <2=>PWM0D > PWM2D > PWM1D
//    <3=>PWM0D > PWM1D > PWM2D
//    <4=>PWM1D > PWM0D > PWM2D
//    <5=>PWM1D > PWM2D > PWM0D
//    <i>设定110和111时无效
//    <i>SVPWM象限设定位，通过此位可以确定PWM0D，PWM1D和PWM2D的大小顺序，尤其是有两个值相等时的大小顺序
#define     CFG_MCM_PSCON_L_INIT 0
// <q0.7> 使能振荡器停止PWM输出保护
//    <i>0: 禁止
//    <i>1: 使能
#define     CFG_MCM_POSTDCR_INIT 0


//<h>PWM输出控制
// <o0.15> POUTMOD_PWM0/1/2输出模式（独立/互补）控制位
//    <0=>3通道互补输出
//    <1=>6路独立输出
//<i>16位占空比寄存器
//<i>独立输出模式：
//<i>PWMxD (x = 0-2)控制PWMx(x = 0-2)原始波形
//<i>PWMx1D (x = 0-2)控制PWMx1(x = 0-2)原始波形
//<i>互补输出模式：对称波形
//<i>PWM0D同时控制PWM0/01原始波形
//<i>PWM1D同时控制PWM1/11原始波形
//<i>PWM2D同时控制PWM2/21原始波形
//<i>互补输出模式:非对称波形，(仅在中心对齐计数模式下存在)：
//<i>PWM0D同时控制PWM0/01增计数
//<i>PWM01D同时控制PWM0/01减计数过程的原始波形
//<i>PWM1D同时控制PWM1/11增计数过程的原始波形
//<i>PWM11D同时控制PWM1/11减计数过程的原始波形
//<i>PWM2D同时控制PWM2/21增计数过程的原始波形
//<i>PWM21D同时控制PWM2/21减计数过程的原始波形


// <o0.12..14> POSTPS_后分频系数
//    <0=>无后分频功能
//    <1=>中断、重载信号与事件触发信号将2分频
//    <2=>中断、重载信号与事件触发信号将3分频
//    <3=>中断、重载信号与事件触发信号将4分频
//    <4=>中断、重载信号与事件触发信号将5分频
//    <5=>中断、重载信号与事件触发信号将6分频
//    <6=>中断、重载信号与事件触发信号将7分频
//    <7=>中断、重载信号与事件触发信号将8分频
// <o0.10..11> PTMOD_PWM0/1/2计数模式
//    <0=>边沿对齐计数模式   
//    <1=>中心对齐计数模式
//    <2=>单次计数模式
//<i>边沿对齐计数模式模式下，时基计数器只会发生归零匹配
//<i>中心对齐计数模式模式下，时基计数器会发生归零匹配和周期匹配
//<i>单次计数模式模式下，时基计数器只会发生归零匹配
// <o0.9> PWMSYM_PWM波形对称性控制
//    <0=>互补输出对称PWM波形
//    <1=>互补输出非对称PWM波形
//<i>仅在中心对齐计数模式的互补输出时有效
// <o0.6> PDCON0_PWM0/PWM01原始波形DUTY区控制位
//    <0=>计数器值小于占空比寄存器时定义为DUTY区
//    <1=>计数器值大于等于占空比寄存器时定义为DUTY区
// <o0.7> PDCON1_PWM1/PWM11原始波形DUTY区控制位
//    <0=>计数器值小于占空比寄存器时定义为DUTY区
//    <1=>计数器值大于等于占空比寄存器时定义为DUTY区
// <o0.8> PDCON2_PWM2/PWM21原始波形DUTY区控制位
//    <0=>计数器值小于占空比寄存器时定义为DUTY区
//    <1=>计数器值大于等于占空比寄存器时定义为DUTY区
// <o0.0> PWM0S_PWM0输出有效电平选择位
//    <0=>PWM0在Duty区输出高电平，其余时间输出低电平
//    <1=>PWM0在Duty区输出低电平，其余时间输出高电平
// <o0.1> PWM1S_PWM1输出有效电平选择位
//    <0=>PWM1在Duty区输出高电平，其余时间输出低电平
//    <1=>PWM1在Duty区输出低电平，其余时间输出高电平
// <o0.2> PWM2S_PWM2输出有效电平选择位
//    <0=>PWM2在Duty区输出高电平，其余时间输出低电平
//    <1=>PWM2在Duty区输出低电平，其余时间输出高电平
// <o0.3> PWM01S_PWM01输出有效电平选择位
//    <0=>PWM01在Duty区输出低电平，其余时间输出高电平
//    <1=>PWM01在Duty区输出高电平，其余时间输出低电平
// <o0.4> PWM11S_PWM11输出有效电平选择位
//    <0=>PWM11在Duty区输出低电平，其余时间输出高电平
//    <1=>PWM11在Duty区输出高电平，其余时间输出低电平
// <o0.5> PWM21S_PWM21输出有效电平选择位
//    <0=>PWM21在Duty区输出低电平，其余时间输出高电平
//    <1=>PWM21在Duty区输出高电平，其余时间输出低电平


#define     CFG_MCM_PWMCON1_INIT 1080
//</h>


//<h>PWM死区控制
// <o> PWMDT00_PWM通道0上升沿死区控制(0.1us) <0-100>
#define     CFG_MCM_PWMDT00_DT  10


// <o> PWMDT01_PWM通道0下降沿死区控制(0.1us) <0-100>
#define     CFG_MCM_PWMDT01_DT  10


// <o> PWMDT10_PWM通道1上升沿死区控制(0.1us) <0-100>
#define     CFG_MCM_PWMDT10_DT  10
// <o> PWMDT11_PWM通道1下降沿死区控制(0.1us) <0-100>
#define     CFG_MCM_PWMDT11_DT  10
// <o> PWMDT20_PWM通道2上升沿死区控制(0.1us) <0-100>
#define     CFG_MCM_PWMDT20_DT  10
// <o> PWMDT21_PWM通道2下降沿死区控制(0.1us) <0-100>
#define     CFG_MCM_PWMDT21_DT  10
//</h>
//<h>比较寄存器启动AD控制
// <o0.0..1> CMP1_比较寄存器1启动AD控制位
//    <0=>不触发启动AD
//    <1=>只要PWM计数器与比较寄存器1相等时会触发启动AD
//    <2=>只有PWM计数器在增计数过程中与比较寄存器1相等时会触发启动AD
//（仅在PTMOD = 01中心对齐模式下有效）
//    <3=>只要PWM计数器在减计数过程中与比较寄存器1相等时会触发启动AD
//（仅在PTMOD = 01中心对齐模式下有效）    
//<i>ADC的ADON和PWMTRGEN位置1的情况下
// <o1> PWMCMP1_事件触发比较值1百分比(0.1%) <0-1000>
// <o0.2..3> CMP2_比较寄存器2启动AD控制位
//    <0=>不触发启动AD
//    <1=>只要PWM计数器与比较寄存器2相等时会触发启动AD
//    <2=>只有PWM计数器在增计数过程中与比较寄存器2相等时会触发启动AD
// （仅在PTMOD = 01中心对齐模式下有效）
//    <3=>只要PWM计数器在减计数过程中与比较寄存器2相等时会触发启动AD
//（仅在PTMOD = 01    （ADC的ADON和PWMTRGEN位置1的情况下）
//<i>ADC的ADON和PWMTRGEN位置1的情况下
// <o2> PWMCMP2_事件触发比较值2百分比(0.1%) <0-1000>
// <o0.4..5> CMP3_比较寄存器3启动AD控制位
//    <0=>不触发启动AD
//    <1=>只要PWM计数器与比较寄存器3相等时会触发启动AD
//    <2=>只有PWM计数器在增计数过程中与比较寄存器3相等时会触发启动AD
//（仅在PTMOD = 01中心对齐模式下有效）
//    <3=>只要PWM计数器在减计数过程中与比较寄存器3相等时会触发启动AD
//（仅在PTMOD = 01中心对齐模式下有效）    （ADC的ADON和PWMTRGEN位置1的情况下）
//<i>ADC的ADON和PWMTRGEN位置1的情况下
// <o3> PWMCMP3_事件触发比较值3百分比(0.1%) <0-1000>
// <o0.6..7> CMP4_比较寄存器4启动AD控制位
//    <0=>不触发启动AD
//    <1=>只要PWM计数器与比较寄存器4相等时会触发启动AD
//    <2=>只有PWM计数器在增计数过程中与比较寄存器4相等时会触发启动AD
// （仅在PTMOD = 01中心对齐模式下有效）
//    <3=>只要PWM计数器在减计数过程中与比较寄存器4相等时会触发启动AD
//（仅在PTMOD = 01    （ADC的ADON和PWMTRGEN位置1的情况下）
//<i>ADC的ADON和PWMTRGEN位置1的情况下
// <o4> PWMCMP4_事件触发比较值4百分比(0.1%) <0-1000>
//</h>
//<h>重载与同步
// <o0.8> OSYNC_手动修改PWMx/PWMx1输出同步位
//    <0=>手动修改后立即生效
//    <1=>手动修改与PWM周期同步后生效
//<i>手动修改通过设置PMANUALCON1/2寄存器实现,任一寄存器的修改,何时生效都由此寄存器控制
// <o0.9> DILDEN_PWM占空比寄存器立即生效使能位
//    <0=>与PWM周期同步后生效
//    <1=>立即生效
// <o0.10> CILDEN_PWM事件触发比较寄存器立即生效使能位
//    <0=>与PWM周期同步后生效
//    <1=>立即生效
// <q0.11> ZDLDEN_PWM计数器归零匹配时刻允许重载占空比寄存器和死区寄存器
//    <i> 不管此值是否设定，归0匹配时都会自动重载周期寄存器、后分频、预分频寄存器，不受任何寄存器控制
// <q0.12> PDLDEN_PWM计数器周期匹配时刻允许重载占空比寄存器和死区寄存器
//    <i>无论寄存器如何设置，周期匹配时不会重载PWM周期寄存器、后分频、预分频寄存器,只在中心对齐模式下有效
// <q0.13> ZCMLDEN_PWM计数器归零匹配时刻允许重载事件触发寄存器
//<i>PWMCMPx，x=1,2,3,4,归零匹配时重载事件触发比较寄存器、启动AD方式寄存器(CMP1~4[1-0])使能位      
// <q0.14> PCMLDEN_PWM计数器周期匹配时刻允许重载事件触发寄存器
//<i>周期匹配时重载事件触发比较寄存器、启动AD方式寄存器(CMP1~4[1-0])使能位（只在中心对齐模式下有效）
// <q0.15> MCMSYNEN_MCM1和MCM2同步使能位
//    <i>0: 关闭MCM1和MCM2同步功能
//    <i>1: 打开MCM1和MCM2同步功能
//    <i>为了防止误操作，只有MCM1.PWMOE[MCMSYNEN]和MCM2.PWMOE[MCMSYNEN]同时置1才能开启同步功能,只在中心对齐模式下有效。
//</h>


#define     CFG_MCM_PWMCON2_INIT 10272
#define     CFG_MCM_PWMCMP1_VALUE 100
#define     CFG_MCM_PWMCMP2_VALUE 200
#define     CFG_MCM_PWMCMP3_VALUE 999
#define     CFG_MCM_PWMCMP4_VALUE 0
	

//<h>PWM0/1/2手动输出设置
//<i>PMANUALCON1_PWM0/1/2手动输出设置寄存器1
//<i>0x058       b31~6 b5        b4        b3        b2       b1       b0       
//<i>PMANUALCON1 -     PMANUAL21 PMANUAL11 PMANUAL01 PMANUAL2 PMANUAL1 PMANUAL0 
//<i>PMANUALCON2_PWM0/1/2手动输出设置寄存器2
//<i>0x05C       b31~6 b5     b4     b3     b2    b1    b0    
//<i>PMANUALCON2 -     POUT21 POUT11 POUT01 POUT2 POUT1 POUT0 
// <o0.0> PMANUAL0_PWM0口输出控制位
//    <0=>PWM0口输出PWM波形
//    <1=>PWM0口输出由PMANUALCON2寄存器中的POUT0位控制
// <o0.1> PMANUAL1_PWM1口输出控制位
//    <0=>PWM1口输出PWM波形
//    <1=>PWM1口输出由PMANUALCON2寄存器中的POUT1位控制
// <o0.2> PMANUAL2_PWM2口输出控制位
//    <0=>PWM2口输出PWM波形
//    <1=>PWM2口输出由PMANUALCON2寄存器中的POUT2位控制
// <o0.3> PMANUAL01_PWM01口输出控制位
//    <0=>PWM01口输出PWM波形
//    <1=>PWM01口输出由PMANUALCON2寄存器中的POUT01位控制
// <o0.4> PMANUAL11_PWM11口输出控制位
//    <0=>PWM11口输出PWM波形
//    <1=>PWM11口输出由PMANUALCON2寄存器中的POUT11位控制
// <o0.5> PMANUAL21_PWM21口输出控制位
//    <0=>PWM21口输出PWM波形
//    <1=>PWM21口输出由PMANUALCON2寄存器中的POUT21位控制
#define     CFG_MCM_PMANUALCON1_INIT 0


//<h>PMANUALCON2_PWM0/1/2手动输出设置寄存器2
//<i>0x05C       b31~6 b5     b4     b3     b2    b1    b0    
//<i>PMANUALCON2 -     POUT21 POUT11 POUT01 POUT2 POUT1 POUT0 
// <o0.0> POUT0_PMANUAL0 = 1时，PWM0口的输出电平
//    <0=>输出0
//    <1=>输出1
// <o0.1> POUT1_PMANUAL1 = 1时，PWM1口的输出电平
//    <0=>输出0
//    <1=>输出1
// <o0.2> POUT2_PMANUAL2 = 1时，PWM2口的输出电平
//    <0=>输出0
//    <1=>输出1
// <o0.3> POUT01_PMANUAL01 = 1时，PWM01口的输出电平
//    <0=>输出0
//    <1=>输出1
// <o0.4> POUT11_PMANUAL11 = 1时，PWM11口的输出电平
//    <0=>输出0
//    <1=>输出1
// <o0.5> POUT21_PMANUAL21 = 1时，PWM21口的输出电平
//    <0=>输出0
//    <1=>输出1
#define     CFG_MCM_PMANUALCON2_INIT 0
//</h>
//</h>


//<h>故障检测配置
//<h>FLTCON_FLT引脚故障检测保护PWM0/1/2寄存器
//<i>0x060  b31~24 b23~22 b21~20 b19 b18       b17       b16       b15    b14   b13   b12      b11    b10   b9    b8       b7~4    b3     b2    b1    b0       
//<i>FLTCON -      FOUT1  FOUT0  -   FLT0STATC FLT1STATC FLT2STATC FLT0EN FLT0S FLT0M FLT0STAT FLT1EN FLT1S FLT1M FLT1STAT FLT2DEB FLT2EN FLT2S FLT2M FLT2STAT 
// <o0.1> FLT2M_检测功能模式选择
//<i>锁存模式，当检测到故障输入有效，FLTSTAT 被硬件置1，PWM将立即停止输出，当故障输入变为无效时状态保持不变，只有当FLTSTAT被软件清零后，PWM波形才会在PWM时基计数器归0时刻或与周期寄存器PWMP的值匹配时恢复输出。（当故障输入一直有效时FLTSTAT无法被软件清除）
//<i>逐次模式，PWM输出直接由故障检测输入端来控制，如果故障输入有效，FLTSTAT被硬件置1，立即关闭PWM输出。如果故障输入变为无效，FLTSTAT自动清0，PWM0/1/2波形将在PWM时基计数器归0时刻自动恢复输出
//    <0=>锁存模式
//    <1=>逐次模式
// <o0.2> FLT2S_故障检测2有效电平选择位
//    <0=>故障检测2 FLT输入高电平有效
//    <1=>故障检测2 FLT输入低电平有效
// <o0.3> FLT2EN_故障检测2功能控制位
//    <0=>故障检测2功能禁止
//    <1=>故障检测2功能打开，输入源为FLT引脚
// <o0.4..7> FLT2DEB_故障检测2输入滤波参数选择
//  <0=>无滤波
//  <1=>0.5us
//  <2=>1us
//  <3=>1.5us
//  <4=>2us
//  <5=>3us
//  <6=>4us
//  <7=>6us
//  <8=>8us
//  <9=>10us
//  <10=>12us
//  <11=>14us
//  <12=>16us
//  <13=>20us
//  <14=>24us
//  <15=>32us
//  <i>上述滤波常数时间不是精确值，仅供參考。
//  <i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。
// <o0.9> FLT1M_检测功能模式选择
//<i>锁存模式，当检测到故障输入有效，FLTSTAT 被硬件置1，PWM将立即停止输出，当故障输入变为无效时状态保持不变，只有当FLTSTAT被软件清零后，PWM波形才会在PWM时基计数器归0时刻或与周期寄存器PWMP的值匹配时恢复输出。（当故障输入一直有效时FLTSTAT无法被软件清除）
//<i>逐次模式，PWM输出直接由故障检测输入端来控制，如果故障输入有效，FLTSTAT被硬件置1，立即关闭PWM输出。如果故障输入变为无效，FLTSTAT自动清0，PWM0/1/2波形将在PWM时基计数器归0时刻自动恢复输出
//    <0=>锁存模式
//    <1=>逐次模式
// <o0.10> FLT1S_故障检测1有效电平选择位
//  <0=>故障检测1 CMP1输出高电平有效
//  <1=>故障检测1 CMP1输出低电平有效
// <o0.11> FLT1EN_比较器1保护MCM控制位
//    <0=>故障检测1功能禁止
//    <1=>故障检测1功能打开
// <o0.13> FLT0M_检测功能模式选择
//<i>锁存模式，当检测到故障输入有效，FLTSTAT 被硬件置1，PWM将立即停止输出，当故障输入变为无效时状态保持不变，只有当FLTSTAT被软件清零后，PWM波形才会在PWM时基计数器归0时刻或与周期寄存器PWMP的值匹配时恢复输出。（当故障输入一直有效时FLTSTAT无法被软件清除）
//<i>逐次模式，PWM输出直接由故障检测输入端来控制，如果故障输入有效，FLTSTAT被硬件置1，立即关闭PWM输出。如果故障输入变为无效，FLTSTAT自动清0，PWM0/1/2波形将在PWM时基计数器归0时刻自动恢复输出
//    <0=>锁存模式
//    <1=>逐次模式
// <o0.14> FLT0S_故障检测0有效电平选择位
//    <0=>故障检测0 CMP0输出高电平有效
//    <1=>故障检测0 CMP0输出低电平有效
// <o0.15> FLT0EN_比较器0保护MCM控制位
//    <0=>故障检测0功能禁止
//    <1=>故障检测0功能打开
// <o0.20..21> FOUT0_故障发生后，PWMx引脚输出状态选择位
//    <0=>输出高阻态
//    <2=>输出低电平
//    <3=>输出高电平
// <o0.22..23> FOUT1_故障发生后，PWMx1引脚输出状态选择位
//    <0=>输出高阻态
//    <2=>输出低电平
//    <3=>输出高电平
//</h>

#define     CFG_MCM_FLTCON_INIT 2084
//</h>


//<e0.7>PWM保护设置使能
//<i>0x064 b31~8 b7    b6 b5     b4     b3     b2    b1    b0    
//<i>POSCR -     OLSEN -  OLSG21 OLSG11 OLSG01 OLSG2 OLSG1 OLSG0 
// <o0.0> OLSG0_输出短路保护中PWM0的有效电平设定位
//    <0=>低电平有效
//    <1=>高电平有效
// <o0.1> OLSG1_输出短路保护中PWM1的有效电平设定位
//    <0=>低电平有效
//    <1=>高电平有效
// <o0.2> OLSG2_输出短路保护中PWM2的有效电平设定位
//    <0=>低电平有效
//    <1=>高电平有效
// <o0.3> OLSG01_输出短路保护中PWM01的有效电平设定位
//    <0=>低电平有效
//    <1=>高电平有效
// <o0.4> OLSG11_输出短路保护中PWM11的有效电平设定位
//    <0=>低电平有效
//    <1=>高电平有效
// <o0.5> OLSG21_输出短路保护中PWM21的有效电平设定位
//    <0=>低电平有效
//    <1=>高电平有效
//</e>
#define     CFG_MCM_POSCR_INIT  63


//<h>PWM中断配置
//<i>0x074    b31~13 b12    b11 b10       b9        b8    b7     b6     b5      b4      b3      b2      b1      b0      
//<i>PWMINTEN -      OSTDIE OIE FLTCMP1IE FLTCMP0IE FLTIE PWMPIE PWMZIE PTDD2IE PTUD2IE PTDD1IE PTUD1IE PTDD0IE PTUD0IE
// <q0.0> PTUD0IE_允许PWM计数器增计数时与PWM0D匹配时触发中断
//    <i>0: 禁止PWM计数器增计数时与PWM0D匹配时触发中断
//    <i>1: 允许PWM计数器增计数时与PWM0D匹配时触发中断
// <q0.1> PTDD0IE_允许PWM计数器减计数时与PWM0D匹配时触发中断
//<i>只在中心对齐模式下有效


// <q0.2> PTUD1IE_允许PWM计数器增计数时与PWM1D匹配时触发中断


// <q0.3> PTDD1IE_允许PWM计数器减计数时与PWM1D匹配时触发中断
//<i>只在中心对齐模式下有效


// <q0.4> PTUD2IE_允许PWM计数器增计数时与PWM2D匹配时触发中断


// <q0.5> PTDD2IE_允许PWM计数器减计数时与PWM2D匹配时触发中断
//<i>只在中心对齐模式下有效


// <q0.6> PWMZIE_允许PWM时基归零触发中断


// <q0.7> PWMPIE_允许PWM时基周期匹配触发中断
//<i>只在中心对齐模式下有效


// <q0.8> FLTIE_故障中断允许位
//    <i>0: 禁止故障检测中断
//    <i>1: 允许故障检测中断
// <q0.9> FLTCMP0IE_CMP0故障中断允许位
//    <i>0: 禁止故障检测中断
//    <i>1: 允许故障检测中断
// <q0.10> FLTCMP1IE_CMP1故障中断允许位
//    <i>0: 禁止故障检测中断
//    <i>1: 允许故障检测中断
// <q0.11> OIE_输出短路的中断允许位
//    <i>0: 禁止中断请求
//    <i>1: 允许中断请求
// <q0.12> OSTDIE_振荡器停止保护PWM输出中断使能位
//    <i>0: 禁止中断请求
//    <i>1: 允许中断请求
//</h>

#define     CFG_MCM_PWMINTEN_INIT 128


#if ((CFG_MCM_PWMINTEN_INIT & 0xFF) != 0)
	#define CFG_MCM_PWM_INT_EN 1
#else
	#define CFG_MCM_PWM_INT_EN 0
#endif


#if ((CFG_MCM_PWMINTEN_INIT & 0x700) != 0)
	#define CFG_MCM_FLT_INT_EN 1
#else
	#define CFG_MCM_FLT_INT_EN 0
#endif


//PWMRLDEN
//0x078    b31~8 b7~0     
//PWMRLDEN -     PWMRLDEN 
//PWMRLDEN_寄存器修改和重载控制寄存器
//    0x55:允许软件对模块寄存器的修改
//    0xAA:允许模块带缓冲的寄存器的重载
//    PWM模块的寄存器，除了中断标志寄存器PWMINTF、手动控制寄存器PMANUALCON2、FLTCON、POSCR和POSTDCR外，其它寄存器的修改有限制条件，只有当PWMRLDEN = 0x55时才允许软件修改，否则修改无效
//    PWM模块中有一些寄存器带有缓冲寄存器，包括占空比寄存器PWMxD&PWMx1D、周期寄存器PWMP和PWM时钟预分频寄存器PWMPSQ、后分频寄存器POSTPS[2:0]@ PWMCON1、Duty选择寄存器PDCONx@PWMCON1、对称性控制寄存器PWMSYM@PWMCON1、死区寄存器PWMDTxx、比较寄存器启动AD控制位CMPx@PWMCON2和PWM事件触发寄存器PWMCMPx。


#define CFG_MCM_PWMRLDEN_INIT	0x0


//<h>PWM饱和相移配置
//<i>PSCON
//<i>0x080 b31~12 b11~10    b9~8      b7 b6~4   b3 b2   b1      b0       
//<i>PSCON -      MINSELECT MAXSELECT -  SECTOR -  OVER STATRUN SHIFTRUN 


// <o0.8..9> MAXSELECT_饱和时，与上限比较值比较后PWM占空比值选择位
//    <0=>任何时候PWMx占空比（PWMxD）的值都不变
//    <1=>当PWMxD大于等于PWMDMAX时，PWMxD被修改为PWMDMAX；否则不变
//    <2=>当PWMxD大于等于PWMDMAX时，PWMxD被修改为周期值PWMP；否则不变
// <o0.10..11> MINSELECT_饱和时，与下限比较值比较后PWM占空比值选择位
//    <0=>任何时候PWMx占空比（PWMxD）的值都不变
//    <1=>当PWMxD小于等于PWMDMIN时，PWMxD被修改为PWMDMIN；否则不变
//    <2=>当PWMxD小于等于PWMDMIN时，PWMxD被修改为0；否则不变
#define     CFG_MCM_PSCON_H_INIT 1280
#define CFG_MCM_PSCON_INIT	(CFG_MCM_PSCON_L_INIT|CFG_MCM_PSCON_H_INIT)
// PWMDMAX_PWM占空比上限比较寄存器
// <o> PWMDMAX_PWM占空比上限比较值(0.1%) <0-1000> 
//PWMDMAX
//0x080   b31~16 b15~0   
//PWMDMAX -      PWMDMAX 
#define     CFG_MCM_PWMDMAX_VALUE 980
// PWMDMIN_PWM占空比下限比较寄存器
// <o> PWMDMIN_PWM占空比下限比较值(0.1%) <0-1000> 
//PWMDMIN
//0x084   b31~16 b15~0   
//PWMDMIN -      PWMDMIN 
#define     CFG_MCM_PWMDMIN_VALUE 20


// <o> PWMDCMP1_PWM占空比移相最小采样间隔寄存器1 <0-65535>
//<i>PWMDCMP1
//<i>0x088    b31~16 b15~0    
//<i>PWMDCMP1 -      PWMDCMP1 
#define     CFG_MCM_PWMDCMP1_INIT 330


// <o0> PWMDCMP2_PWM占空比移相最小采样间隔寄存器2 <0-65535>
//<i>PWMDCMP2
//<i>0x08C    b31~16 b15~0    
//<i>PWMDCMP2 -      PWMDCMP2 
#define     CFG_MCM_PWMDCMP2_INIT 330
//</h>


//<h>逐波限流控制
//<e0.12>逐波限流输入比较数字信号0使能
//<i>0x094  b31~14 b13~12 b11 b10      b9       b8       b7~4  b3~0   
//<i>SC0CON -      SCEN   SCS SCPWM2EN SCPWM1EN SCPWM0EN SCDEB SCTIME  
//SCEN_SC0引脚逐波限流功能使能
// <o0.12..13> SCEN_逐波限流0功能控制位
//    <0=>逐波限流0功能禁止
//    <1=>SC0引脚引脚做为逐波限流0输入
//    <2=>CMP0输出做为逐波限流0输入，高电平有效
//    <3=>CMP1输出做为逐波限流0输入，高电平有效
// <o0.11> SCS_逐波限流SC0有效电平选择位
//    <0=>SC0输入高电平有效
//    <1=>SC0输入低电平有效
// <q0.8> SCPWM0EN_SC0保护PWM0使能
// <q0.9> SCPWM1EN_SC0保护PWM1使能
// <q0.10> SCPWM2EN_SC0保护PWM2使能
// <o0.0..3> SCTIME_保护时间选择位
//    <0=>下一个归零匹配时恢复
//    <1=>1200*HCLK
//    <2=>1600*HCLK
//    <3=>2000*HCLK
//    <4=>2400*HCLK
//    <5=>2800*HCLK
//    <6=>3200*HCLK
//    <7=>4000*HCLK
//    <8=>4800*HCLK
//    <9=>6400*HCLK
//    <10=>8000*HCLK
//    <11=>16000*HCLK
//    <12=>32000*HCLK
//    <13=>48000*HCLK
//    <14=>64000*HCLK
//    <15=>手动恢复MCM输出，通过清除SC0STATC@PWMINTF
// <o0.4..7> SCDEB_逐波限流SC0输入滤波参数选择
//    <0=>0
//    <1=>40*HCLK
//    <2=>80*HCLK
//    <3=>120*HCLK
//    <4=>160*HCLK
//    <5=>240*HCLK
//    <6=>320*HCLK
//    <7=>480*HCLK
//    <8=>640*HCLK
//    <9=>800*HCLK
//    <10=>960*HCLK
//    <11=>1120*HCLK
//    <12=>1280*HCLK
//    <13=>1600*HCLK
//    <14=>1920*HCLK
//    <15=>2560*HCLK
//   <i>上述滤波常数时间不是精确值，仅供參考。
//   <i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数×2；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。


//</e>
#define     CFG_MCM_SC0CON_INIT 0
//<e0.12>逐波限流输入比较数字信号1使能
//<i>0x098  b31~14 b13~12 b11 b10      b9       b8       b7~4  b3~0   
//<i>SC1CON -      SCEN   SCS SCPWM2EN SCPWM1EN SCPWM0EN SCDEB SCTIME 
// <o0.12..13> SCEN_逐波限流1功能控制位
//    <0=>逐波限流1功能禁止
//    <1=>SC1引脚引脚做为逐波限流1输入
//    <2=>CMP0输出做为逐波限流1输入，高电平有效
//    <3=>CMP1输出做为逐波限流1输入，高电平有效
// <o0.11> SCS_逐波限流SC1有效电平选择位
//    <0=>SC1输入高电平有效
//    <1=>SC1输入低电平有效
// <q0.8> SCPWM0EN_SC1保护PWM0使能
// <q0.9> SCPWM1EN_SC1保护PWM1使能
// <q0.10> SCPWM2EN_SC1保护PWM2使能
// <o0.0..3> SCTIME_保护时间选择位
//    <0=>下一个归零匹配时恢复
//    <1=>1200*HCLK
//    <2=>1600*HCLK
//    <3=>2000*HCLK
//    <4=>2400*HCLK
//    <5=>2800*HCLK
//    <6=>3200*HCLK
//    <7=>4000*HCLK
//    <8=>4800*HCLK
//    <9=>6400*HCLK
//    <10=>8000*HCLK
//    <11=>16000*HCLK
//    <12=>32000*HCLK
//    <13=>48000*HCLK
//    <14=>64000*HCLK
//    <15=>手动恢复MCM输出，通过清除SC0STATC@PWMINTF
// <o0.4..7> SCDEB_逐波限流SC1输入滤波参数选择
//    <0=>0
//    <1=>40*HCLK
//    <2=>80*HCLK
//    <3=>120*HCLK
//    <4=>160*HCLK
//    <5=>240*HCLK
//    <6=>320*HCLK
//    <7=>480*HCLK
//    <8=>640*HCLK
//    <9=>800*HCLK
//    <10=>960*HCLK
//    <11=>1120*HCLK
//    <12=>1280*HCLK
//    <13=>1600*HCLK
//    <14=>1920*HCLK
//    <15=>2560*HCLK
//   <i>上述滤波常数时间不是精确值，仅供參考。
//   <i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数×2；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。


//</e>
#define     CFG_MCM_SC1CON_INIT 0


//<e0.12>逐波限流输入比较数字信号2使能
//<i>0x09C  b31~14 b13~12 b11 b10      b9       b8       b7~4  b3~0   
//<i>SC2CON -      SCEN   SCS SCPWM2EN SCPWM1EN SCPWM0EN SCDEB SCTIME 
// <o0.12..13> SCEN_逐波限流2功能控制位
//    <0=>逐波限流2功能禁止
//    <1=>SC2引脚引脚做为逐波限流2输入
//    <2=>CMP0输出做为逐波限流2输入，高电平有效
//    <3=>CMP1输出做为逐波限流2输入，高电平有效
// <o0.11> SCS_逐波限流SC2有效电平选择位
//    <0=>SC2输入高电平有效
//    <1=>SC2输入低电平有效
// <q0.8> SCPWM0EN_SC2保护PWM0使能
// <q0.9> SCPWM1EN_SC2保护PWM1使能
// <q0.10> SCPWM2EN_SC2保护PWM2使能
// <o0.0..3> SCTIME_保护时间选择位
//    <0=>下一个归零匹配时恢复
//    <1=>1200*HCLK
//    <2=>1600*HCLK
//    <3=>2000*HCLK
//    <4=>2400*HCLK
//    <5=>2800*HCLK
//    <6=>3200*HCLK
//    <7=>4000*HCLK
//    <8=>4800*HCLK
//    <9=>6400*HCLK
//    <10=>8000*HCLK
//    <11=>16000*HCLK
//    <12=>32000*HCLK
//    <13=>48000*HCLK
//    <14=>64000*HCLK
//    <15=>手动恢复MCM输出，通过清除SC0STATC@PWMINTF
// <o0.4..7> SCDEB_逐波限流SC2输入滤波参数选择
//    <0=>0
//    <1=>40*HCLK
//    <2=>80*HCLK
//    <3=>120*HCLK
//    <4=>160*HCLK
//    <5=>240*HCLK
//    <6=>320*HCLK
//    <7=>480*HCLK
//    <8=>640*HCLK
//    <9=>800*HCLK
//    <10=>960*HCLK
//    <11=>1120*HCLK
//    <12=>1280*HCLK
//    <13=>1600*HCLK
//    <14=>1920*HCLK
//    <15=>2560*HCLK
//    <i>上述滤波常数时间不是精确值，仅供參考。
//    <i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数×2；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。
//</e>
#define     CFG_MCM_SC2CON_INIT 0
//</h>


//</e>


#define CFG_MCM_CLK		(unsigned long)(SYS_CLK/(CFG_MCM_PWMPSQ_INIT + 1))
#if (CFG_MCM_PWMCON1_INIT & (1<<10)) 
	#define CFG_MCM_PWMP_MODE 2
#else
	#define CFG_MCM_PWMP_MODE 1
#endif


#define CFG_MCM_PWMP_INIT (uint16_t)(CFG_MCM_CLK/CFG_MCM_PWMP_F/CFG_MCM_PWMP_MODE)
#define CFG_MCM_PWM0D_INIT (uint16_t)(CFG_MCM_PWMP_INIT*CFG_MCM_PWM0_DUTY/1000)
#define CFG_MCM_PWM1D_INIT (uint16_t)(CFG_MCM_PWMP_INIT*CFG_MCM_PWM1_DUTY/1000)
#define CFG_MCM_PWM2D_INIT (uint16_t)(CFG_MCM_PWMP_INIT*CFG_MCM_PWM2_DUTY/1000)
#define CFG_MCM_PWM01D_INIT (uint16_t)(CFG_MCM_PWMP_INIT*CFG_MCM_PWM01_DUTY/1000)
#define CFG_MCM_PWM11D_INIT (uint16_t)(CFG_MCM_PWMP_INIT*CFG_MCM_PWM11_DUTY/1000)
#define CFG_MCM_PWM21D_INIT (uint16_t)(CFG_MCM_PWMP_INIT*CFG_MCM_PWM21_DUTY/1000)


#define CFG_MCM_PWMDT21_INIT ((uint16_t)(CFG_MCM_PWMDT21_DT*CFG_MCM_CLK/10000000))
#define CFG_MCM_PWMDT20_INIT ((uint16_t)(CFG_MCM_PWMDT20_DT*CFG_MCM_CLK/10000000))
#define CFG_MCM_PWMDT11_INIT ((uint16_t)(CFG_MCM_PWMDT11_DT*CFG_MCM_CLK/10000000))
#define CFG_MCM_PWMDT10_INIT ((uint16_t)(CFG_MCM_PWMDT10_DT*CFG_MCM_CLK/10000000))
#define CFG_MCM_PWMDT01_INIT ((uint16_t)(CFG_MCM_PWMDT01_DT*CFG_MCM_CLK/10000000))
#define CFG_MCM_PWMDT00_INIT ((uint16_t)(CFG_MCM_PWMDT00_DT*CFG_MCM_CLK/10000000))


#define CFG_MCM_PWMDMIN_INIT	(uint16_t)(CFG_MCM_PWMDMIN_VALUE*CFG_MCM_PWMP_INIT/1000)
#define CFG_MCM_PWMDMAX_INIT	(uint16_t)(CFG_MCM_PWMDMAX_VALUE*CFG_MCM_PWMP_INIT/1000)


#define CFG_MCM_PWMCMP1_INIT	(uint16_t)(CFG_MCM_PWMCMP1_VALUE*CFG_MCM_PWMP_INIT/1000)
#define CFG_MCM_PWMCMP2_INIT	(uint16_t)(CFG_MCM_PWMCMP2_VALUE*CFG_MCM_PWMP_INIT/1000)
#define CFG_MCM_PWMCMP3_INIT	(uint16_t)(CFG_MCM_PWMCMP3_VALUE*CFG_MCM_PWMP_INIT/1000)
#define CFG_MCM_PWMCMP4_INIT	(uint16_t)(CFG_MCM_PWMCMP4_VALUE*CFG_MCM_PWMP_INIT/1000)
#if ((CFG_MCM_PWMOE) && ((CFG_PB3_AFR != 2)&&(CFG_PB2_AFR != 2)&&(CFG_PB1_AFR != 2)&&(CFG_PB4_AFR != 2)&&(CFG_PB5_AFR != 2)&&(CFG_PB6_AFR != 2)))
#warning "MCM PWM PIN(PB3/PB2/PB1/PB6/PB5/PB4) AF2 function mapping is not enable."
#endif


#if ((CFG_MCM_PWMOE) && (CFG_MCM_SC0CON_INIT &(1<<12)) && ((CFG_PB7_AFR != 2)&&(CFG_PA1_AFR != 2)))
#error "MCM_SC0 PIN(PB7) AF2 function mapping is not enable."
#endif


#if ((CFG_MCM_PWMOE) && (CFG_MCM_SC1CON_INIT &(1<<12)) && ((CFG_PB8_AFR != 2)&&(CFG_PA10_AFR != 2)))
#error "MCM_SC1 PIN(PB8) AF2 function mapping is not enable."
#endif


#if ((CFG_MCM_PWMOE) && (CFG_MCM_SC2CON_INIT &(1<<12)) && ((CFG_PB9_AFR != 2)&&(CFG_PA15_AFR != 2)))
#error "MCM_SC2 PIN(PB9) AF2 function mapping is not enable."
#endif


#if ((CFG_MCM_PWMOE) && (CFG_MCM_FLTCON_INIT &(1<<3)) && (CFG_PB0_AFR != 2))
#error "MCM_FLT PIN(PB0) AF2 function mapping is not enable."
#endif


//<e>PCA
#define     CFG_PCA_EN          1
//***********************************************************/
//<e>PCA0
#define     CFG_PCA0_EN         1
//<i>CR_PCAx 使能寄存器
//<i>0x000 b31~1 b0  
//<i>CR    -     PEN 
// <q0.0> PEN_PCAx 计数器/定时器运行控制位
//  <i>0: 禁止PCAx计数器/定时器
//  <i>1: 允许PCAx计数器/定时器
#define     CFG_PCA0_CR_INIT    1


//<e>根据频率占空比自动计算PR和CCRx
//<i>该方式适用于PCAx所有模式设置
#define     CFG_PCA_C0_EN       0


// <o> PCA0频率 (0-100000Hz) <0-100000> 
#define     CFG_PCA_PCA0_PR_F   1000
//<o0>PCA0A:  PCA0A输出/比较/捕获占空比 (0.1%) <0-1000>
#define     CFG_PCA_PCA0A_DUTY  40
//<o0>PCA0B:  PCA0B输出/比较/捕获占空比 (0.1%) <0-1000>
#define     CFG_PCA_PCA0B_DUTY  20
//<o0>PCA0C:  PCA0C输出/比较/捕获占空比 (0.1%) <0-1000>
#define     CFG_PCA_PCA0C_DUTY  30
//</e>


//<e>设置计数周期PR和CCRx
//<i>该方式适用于PCAx所有模式设置
#define     CFG_PCA0_E0_EN      1


//<h>PR_PCAx 计数周期值
//<i>0x018 b31~16 b15~0 
//<i>PR    PRH    PRL   
// <o0.0..15> PRL_PCAx 计数最大值低字节（LSB）<0-0xFFFF> 
// <o0.16..31> PRH_PCAx 计数最大值高字节（MSB）<0-0xFFFF> 
#define     CFG_PCA0_PR         0x0
//</h>


//<h>CCR0_PCAx 比较/捕捉模块0捕捉值
//<i>0x028 b31~16 b15~0 
//<i>CCR0  CCR0H  CCR0L 
// <o0.0..15> CCR0L_PCAx 比较/捕捉模块0寄存器低字节 <0-0xFFFF>
// <o0.16..31> CCR0H_PCAx 比较/捕捉模块0寄存器高字节<0-0xFFFF>
//</h>
#define     CFG_PCA0_CCR0       0x0


//<h>CCR1_PCAx 比较/捕捉模块1捕捉值
//<i>0x02C b31~16 b15~0 
//<i>CCR1  CCR1H  CCR1L 
// <o0.0..15> CCR1L_PCAx 比较/捕捉模块1寄存器低字节（LSB）<0-0xFFFF>
// <o0.16..31> CCR1H_PCAx 比较/捕捉模块1寄存器高字节（MSB）<0-0xFFFF>
//</h>
#define     CFG_PCA0_CCR1       0x0


//<h>CCR2_PCAx 比较/捕捉模块2捕捉值
//<i>0x030 b31~16 b15~0 
//<i>CCR2  CCR2H  CCR2L 
// <o0.0..15> CCR2L_PCAx 比较/捕捉模块2寄存器低字节（LSB）<0-0xFFFF> 
// <o0.16..31> CCR2H_PCAx 比较/捕捉模块2寄存器高字节（MSB）<0-0xFFFF>
//</h>
#define     CFG_PCA0_CCR2       0x0
//</e>


//<i>PSC_预分频器
//<i>0x014 b31~16 b15~0 
//<i>PSC   -      PSC   
// <o0.0..15> PSC_预分频器 <0-0xFFFF>
#define     CFG_PCA0_PSC_INIT   0
// <o0.0..2> CPS_PCAx计数器/定时器时钟选择 
//    <0=>PCLK时钟
//    <1=>PCAxECI下降沿
//    <2=>RC128K
// <o0.6> SDEN_PCAx 计数模式选择位
//    <0=>PCAx向上计数（锯齿波）模式
//    <1=>PCAx中央对齐计数（三角波）模式
//    <i>PCAx工作在向上计数（锯齿波）模式, 此时该PCAx其它比较捕捉模块的三角模式均被禁止
//    <i>PCAx工作在中央对齐计数（三角波）模式，此时该PCAx其它比较捕捉模块的锯齿波模式均被禁止


//<h>CNT_PCAx计数器寄存器
//<i>0x010 b31~16 b15~0 
//<i>CNT   CNTH   CNTL  
// <o1.0..15> CNTL_PCAx计数器值低16位 <0-0xFFFF>
// <o1.16..31> CNTH_PCAx计数器值高16位 <0-0xFFFF>
//</h>


//<h>PCAx 方式配置
//<i>0x004 b31~20 b19~18 b17~16 b15 b14   b13   b12   b11 b10~9  b8  b7  b6   b5~3 b2~0 
//<i>CFGR  -      SYN    ECF    PUE CC2UE CC1UE CC0UE -   ADTSEL PIE CIE SDEN -    CPS  


//<i>当PCAx设定为两种模式中的一种时，比较捕捉模块的另一种斜坡模式即使被配置也是无效的。
// <q0.7> CIE_PCAx计数器/定时器溢出中断允许位
//    <i>0: 禁止计数器溢出中断
//    <i>1: 当CIF被置位时，允许 PCAx计数器/定时器溢出的中断请求
//该位是PCAx计数器/定时器溢出（CIF）中断的屏蔽位
// <q0.8> PIE_PCAx计数器/定时器周期中断允许位
//    <i>0: 禁止计数器周期中断
//    <i>1: 当PIF被置位时，允许 PCAx计数器/定时器周期的中断请求
//该位是PCAx计数器/定时器周期（PIF）中断的屏蔽位
// <o0.12> CC0UE_PCAx比较模块0立即更新使能位
//    <0=>写入到CCR0的值在下一个周期生效
//    <1=>写入到CCR0的值立即生效
// <o0.13> CC1UE_PCAx比较模块1立即更新使能位
//    <0=>写入到CCR1的值在下一个周期生效
//    <1=>写入到CCR1的值立即生效
// <o0.14> CC2UE_PCAx比较模块2立即更新使能位
//    <0=>写入到CCR2的值在下一个周期生效
//    <1=>写入到CCR2的值立即生效
// <o0.15> PUE_PCAx周期值立即更新使能位
//    <0=>写入到PR寄存器的值在下一个周期生效
//    <1=>写入到PR寄存器的值立即生效
// <o0.16..17> ECF_PCAx_ECI输入信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为8*PCLK
//    <2=>滤波时间为16*PCLK
//    <3=>滤波时间为32*PCLK
// <o0.18..19> SYN_PCAx_同步使能位
//    <0=>无同步功能
//    <1=>PEN位的置1与清0由另一PCA模块同步控制
//    <2=>PEN位的置1与清0由MCM的使能位同步控制
// <o0.9..10> ADTSEL_PCAx触发ADC选择位
//    <0=>不触发ADC
//    <1=>计数器向上计数可以触发ADC
//    <2=>计数器向下计数触发ADC
//    <3=>计数器向上/向下计数均可以触发ADC
//<i>ADTSEL为10b和11b只有在SDEN=1时才有效，SDEN为0时设置ADTSEL为1xb相当于00b
//<i>ADTR_比较触发寄存器
//<i>0x038 b31~0 
//<i>ADTR  DATA  
// <o2.0..31> DATA_触发ADC比较寄存器
//<i>此寄存器的数值与计数器匹配时，会触发ADC转换。 <0-0xFFFFFFFF>
//</h>


#define     CFG_PCA0_CFGR_INIT  61447
#define     CFG_PCA0_CNT_INIT   0x0
#define     CFG_PCA0_ADTR_INIT  0x0


//<h>CCMR0_PCAxA 捕捉/比较模块0控制寄存器
//<i>0x01C b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR0 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_比较/捕捉模块功能使能位
//    <i>0: 禁止比较/捕捉模块0
//    <i>1: 使能比较/捕捉模块0
// <o0.4..7>  PCAx模式选择位
//    <0=>捕捉方式，在正沿触发
//		<2=>捕捉方式，在负沿触发
//  	<3=>捕捉方式，在任意沿触发
//    <4=>比较匹配,连续匹配
//    <6=>比较匹配,单次匹配
//    <8=>频率输出模式
//  	<12=>PWM输出模式，16位PWM1模式
//  	<13=>PWM输出模式，32位PWM2模式
//  	<14=>PWM输出模式，32位PWM3模式
//  	<15=>PWM输出模式，32位PWM4模式
// <o0.2> TCP_波形输出控制位
//    <0=>初始电平为高电平
//    <1=>初始电平为低电平
// <q0.0> CCIE_捕捉/比较标志中断允许位
//    <i>0: 禁止比较捕捉/输出比较中断
//    <i>1: 禁止比较捕捉/输出比较中断，当 CCIF位被置1时，允许捕捉/比较标志的中断请求
// <o0.8> CC_捕获发生时清除计数器使能位
//    <0=>发生捕获事件时不清除计数器值
//    <1=>发生捕获事件时清除计数器值
// <o0.9..11> ICF_PCAxA输入捕捉信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为40*PCLK
//    <2=>滤波时间为80*PCLK
//    <3=>滤波时间为160*PCLK
//    <4=>滤波时间为320*PCLK
//    <5=>滤波时间为640*PCLK
//    <6=>滤波时间为1280*PCLK
//    <7=>滤波时间为2560*PCLK
//<i>仅在Mode0模式下有效
// <o0.12> CSSEL_捕获源选择位
//    <0=>选择PCAxA作为捕获输入源
//    <1=>选择比较器0的C0OUT0作为捕获输入源
//<i>此位只在捕获模式下有效（SM=00），其他模式下不能设置为1
//</h>

#define     CFG_PCA0_CCMR0_INIT 572


//<h>CCMR1_PCAxB 捕捉/比较模块1控制寄存器
//<i>0x020 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR1 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_比较/捕捉模块功能使能位
//    <i>0: 禁止比较/捕捉模块0
//    <i>1: 使能比较/捕捉模块0
// <o0.4..7> PCAx模式选择位
//    <0=>捕捉方式，在正沿触发
//		<2=>捕捉方式，在负沿触发
//  	<3=>捕捉方式，在任意沿触发
//    <4=>比较匹配,连续匹配
//    <6=>比较匹配,单次匹配
//    <8=>频率输出模式
//  	<12=>PWM输出模式，16位PWM1模式
//  	<13=>PWM输出模式，32位PWM2模式
//  	<14=>PWM输出模式，32位PWM3模式
//  	<15=>PWM输出模式，32位PWM4模式
// <o0.2> TCP_波形输出控制位
//    <0=>初始电平为高电平
//    <1=>初始电平为低电平
// <q0.0> CCIE_捕捉/比较标志中断允许位
//    <i>0: 禁止比较捕捉/输出比较中断
//    <i>1: 禁止比较捕捉/输出比较中断，当 CCIF位被置1时，允许捕捉/比较标志的中断请求
// <o0.8> CC_捕获发生时清除计数器使能位
//    <0=>发生捕获事件时不清除计数器值
//    <1=>发生捕获事件时清除计数器值
// <o0.9..11> ICF_PCAxB输入捕捉信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为40*PCLK
//    <2=>滤波时间为80*PCLK
//    <3=>滤波时间为160*PCLK
//    <4=>滤波时间为320*PCLK
//    <5=>滤波时间为640*PCLK
//    <6=>滤波时间为1280*PCLK
//    <7=>滤波时间为2560*PCLK
//<i>仅在Mode0模式下有效
// <o0.12> CSSEL_捕获源选择位
//    <0=>选择PCAxB作为捕获输入源
//    <1=>选择比较器0的C0OUT0作为捕获输入源
//<i>此位只在捕获模式下有效（SM=00），其他模式下不能设置为1
//</h>
#define     CFG_PCA0_CCMR1_INIT 572


//<h>CCMR2_PCAxC 捕捉/比较模块2控制寄存器
//<i>0x024 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR2 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_比较/捕捉模块功能使能位
//    <i>0: 禁止比较/捕捉模块0
//    <i>1: 使能比较/捕捉模块0
// <o0.4..7> PCAx模式选择位
//    <0=>捕捉方式，在正沿触发
//		<2=>捕捉方式，在负沿触发
//  	<3=>捕捉方式，在任意沿触发
//    <4=>比较匹配,连续匹配
//    <6=>比较匹配,单次匹配
//    <8=>频率输出模式
//  	<12=>PWM输出模式，16位PWM1模式
//  	<13=>PWM输出模式，32位PWM2模式
//  	<14=>PWM输出模式，32位PWM3模式
//  	<15=>PWM输出模式，32位PWM4模式
// <o0.2> TCP_波形输出控制位
//    <0=>初始电平为高电平
//    <1=>初始电平为低电平
// <q0.0> CCIE_捕捉/比较标志中断允许位
//    <i>0: 禁止比较捕捉/输出比较中断
//    <i>1: 禁止比较捕捉/输出比较中断，当 CCIF位被置1时，允许捕捉/比较标志的中断请求
// <o0.8> CC_捕获发生时清除计数器使能位
//    <0=>发生捕获事件时不清除计数器值
//    <1=>发生捕获事件时清除计数器值
// <o0.9..11> ICF_PCAxC输入捕捉信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为40*PCLK
//    <2=>滤波时间为80*PCLK
//    <3=>滤波时间为160*PCLK
//    <4=>滤波时间为320*PCLK
//    <5=>滤波时间为640*PCLK
//    <6=>滤波时间为1280*PCLK
//    <7=>滤波时间为2560*PCLK
//<i>仅在Mode0模式下有效
// <o0.12> CSSEL_捕获源选择位
//    <0=>选择PCAxC作为捕获输入源
//    <1=>选择比较器0的C0OUT0作为捕获输入源
//<i>此位只在捕获模式下有效（SM=00），其他模式下不能设置为1
//</h>
#define     CFG_PCA0_CCMR2_INIT 572


#define CFG_PCA0_FLTWPR_INIT	0x0
//<h>FLTCR_PWM0/1/2故障检测保护寄存器
//<i>0x040 b31~15 b14   b13~12 b11    b10    b9~8    b7~4    b3     b2    b1   b0      
//<i>FLTCR -      FLTIE FOUT   FLTSYN FLT1EN FLT1SEL FLT2DEB FLT2EN FLT2S FLTM FLTSTAT 
// <o0.10> FLT1EN_故障检测1功能控制位
//    <0=>故障检测1功能禁止
//    <1=>故障检测1功能打开，输入源可以选择比较器0或比较器1
// <o0.8..9> FLT1SEL_故障检测1输入源选择控制位
//    <0=>比较器0滤波后的输出作为PCA故障检测1输入源，高电平有效
//    <1=>比较器1滤波后的输出作为PCA故障检测1输入源，高电平有效
// <o0.3> FLT2EN_故障检测2功能控制位
//    <0=>故障检测2功能禁止
//    <1=>故障检测2功能打开，输入源为FLT引脚
// <o0.2> FLT2S_故障检测2有效电平选择位
//    <0=>FLT输入高电平有效
//    <1=>FLT输入低电平有效
// <o0.4..7> FLT2DEB_故障检测2输入滤波参数选择
//    <0=>无滤波
//    <1=>0.5us
//    <2=>1us
//    <3=>1.5us
//    <4=>2us
//    <5=>3us
//    <6=>4us
//    <7=>6us
//    <8=>8us
//    <9=>10us
//    <10=>12us
//    <11=>14us
//    <12=>16us
//    <13=>20us
//    <14=>24us
//    <15=>32us
//<i>上述滤波常数时间不是精确值，仅供參考。
//<i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。
// <o0.1> FLTM_检测功能模式选择
//    <0=>锁存模式
//    <1=>逐次模式
// <q0.11> FLTSYN_故障检测同步控制位
//  <i>0: 故障检测同步控制禁止
//  <i>1: 故障检测同步控制使能
//<i>当PCAx的此位为1时，另一个PCA的故障检测（包括故障检测1和故障检测2）发生会同时将此PCA的输出变为预先设置的状态
// <o0.12..13> FOUT_故障发生后，输出状态选择位
//    <0=>输出高阻态
//    <2=>输出低电平
//    <3=>输出高电平
// <q0.14> FLTIE_故障中断允许位
//    <i>0: 禁止故障检测中断
//    <i>1: 允许故障检测中断


//<i>锁存模式，当检测到故障输入有效，FLTSTAT 被硬件置1，PCA的波形将立即停止输出，当故障输入变为无效时状态保持不变，只有当FLTSTAT被软件清零后，波形才会在发生溢出事件时恢复输出。（当故障输入一直有效时FLTSTAT无法被软件清除）
//<i>逐次模式，PCA的波形输出直接由故障检测输入端来控制，如果故障输入有效，FLTSTAT被硬件置1，立即关闭PCA的波形输出。如果故障输入变为无效，FLTSTAT自动清0，PCAxA/B/C波形将在发生溢出事件时自动恢复输出
//</h>
#define     CFG_PCA0_FLTCR_INIT 0


#if (CFG_PCA0_CFGR_INIT & 1) 
	#define CFG_PCA0_CLK		(unsigned long)(SYS_CLK/APB_F/(CFG_PCA0_PSC_INIT + 1))
#elif (CFG_PCA0_CFGR_INIT & (1<<1)) 
	#define CFG_PCA0_CLK		(unsigned long)(128000/(CFG_PCA0_PSC_INIT + 1))		
#else
	#define CFG_PCA0_CLK		(unsigned long)(SYS_CLK/APB_F/(CFG_PCA0_PSC_INIT + 1))
#endif
#if (CFG_PCA0_CFGR_INIT & (1<<6)) 
	#define CFG_PCA0_SDEN_MODE 2
#else
	#define CFG_PCA0_SDEN_MODE 1
#endif


#if (CFG_PCA_C0_EN == 1)	
	#define CFG_PCA0_PR_INIT (uint32_t)(CFG_PCA0_CLK/CFG_PCA_PCA0_PR_F/CFG_PCA0_SDEN_MODE)
#else
	#define CFG_PCA0_PR_INIT			CFG_PCA0_PR
#endif


#if (CFG_PCA_C0_EN == 1)	
	#define CFG_PCA0_CCR0_INIT (uint32_t)(CFG_PCA0_PR_INIT*CFG_PCA_PCA0A_DUTY/1000)
	#define CFG_PCA0_CCR1_INIT (uint32_t)(CFG_PCA0_PR_INIT*CFG_PCA_PCA0B_DUTY/1000)
	#define CFG_PCA0_CCR2_INIT (uint32_t)(CFG_PCA0_PR_INIT*CFG_PCA_PCA0C_DUTY/1000)
#else
	#define CFG_PCA0_CCR0_INIT 		CFG_PCA0_CCR0
	#define CFG_PCA0_CCR1_INIT 		CFG_PCA0_CCR1
	#define CFG_PCA0_CCR2_INIT 		CFG_PCA0_CCR2
#endif
#define CFG_PCA0_INT_EN (((CFG_PCA0_CFGR_INIT & 0x80)>>7) | ((CFG_PCA0_CFGR_INIT & 0x100)>>8)| (CFG_PCA0_CCMR0_INIT & 0x01) |(CFG_PCA0_CCMR1_INIT & 0x01)|(CFG_PCA0_CCMR2_INIT & 0x01))
#define CFG_PCA0_FLT_INT_EN ((CFG_PCA0_FLTCR_INIT>>14)&0x01)
//</e>


//***********************************************************/
//<e>PCA1
#define     CFG_PCA1_EN         0
//<i>CR_PCAx 使能寄存器
//<i>0x000 b31~1 b0  
//<i>CR    -     PEN 
// <q0.0> PEN_PCAx 计数器/定时器运行控制位
//  <i>0: 禁止PCAx计数器/定时器
//  <i>1: 允许PCAx计数器/定时器
#define     CFG_PCA1_CR_INIT    0
//<e>根据频率占空比自动计算PR和CCRx
//<i>该方式适用于PCAx所有模式设置
#define     CFG_PCA_C1_EN       0


// <o> PCA1频率 (0-100000Hz) <0-100000> 
#define     CFG_PCA_PCA1_PR_F   1000
//<o0>PCA1A:  PCA1A输出/比较/捕获占空比 (0.1%) <0-1000>
#define     CFG_PCA_PCA1A_DUTY  40
//<o0>PCA1B:  PCA1B输出/比较/捕获占空比 (0.1%) <0-1000>
#define     CFG_PCA_PCA1B_DUTY  20
//<o0>PCA1C:  PCA1C输出/比较/捕获占空比 (0.1%) <0-1000>
#define     CFG_PCA_PCA1C_DUTY  30
//</e>


//<e>设置计数周期PR和CCRx
//<i>该方式适用于PCAx所有模式设置
#define     CFG_PCA1_E0_EN      0


//<h>PR_PCAx 计数周期值
//<i>0x018 b31~16 b15~0 
//<i>PR    PRH    PRL   
// <o0.0..15> PRL_PCAx 计数最大值低字节（LSB）<0-0xFFFF> 
// <o0.16..31> PRH_PCAx 计数最大值高字节（MSB）<0-0xFFFF> 
#define     CFG_PCA1_PR         0x0
//</h>


//<h>CCR0_PCAx 比较/捕捉模块0捕捉值
//<i>0x028 b31~16 b15~0 
//<i>CCR0  CCR0H  CCR0L 
// <o0.0..15> CCR0L_PCAx 比较/捕捉模块0寄存器低字节<0-0xFFFF> 
// <o0.16..31> CCR0H_PCAx 比较/捕捉模块0寄存器高字节<0-0xFFFF> 
//</h>
#define     CFG_PCA1_CCR0       0x0


//<h>CCR1_PCAx 比较/捕捉模块1捕捉值
//<i>0x02C b31~16 b15~0 
//<i>CCR1  CCR1H  CCR1L 
// <o0.0..15> CCR1L_PCAx 比较/捕捉模块1寄存器低字节（LSB）<0-0xFFFF> 
// <o0.16..31> CCR1H_PCAx 比较/捕捉模块1寄存器高字节（MSB）<0-0xFFFF> 
//</h>
#define     CFG_PCA1_CCR1       0x0


//<h>CCR2_PCAx 比较/捕捉模块2捕捉值
//<i>0x030 b31~16 b15~0 
//<i>CCR2  CCR2H  CCR2L 
// <o0.0..15> CCR2L_PCAx 比较/捕捉模块2寄存器低字节（LSB）<0-0xFFFF> 
// <o0.16..31> CCR2H_PCAx 比较/捕捉模块2寄存器高字节（MSB）<0-0xFFFF> 
//</h>
#define     CFG_PCA1_CCR2       0x0
//</e>


//<i>PSC_预分频器
//<i>0x014 b31~16 b15~0 
//<i>PSC   -      PSC   
// <o0.0..15> PSC_预分频器 <0-0xFFFF>
#define     CFG_PCA1_PSC_INIT   0
// <o0.0..2> CPS_PCAx计数器/定时器时钟选择 
//    <0=>PCLK时钟
//    <1=>PCAxECI下降沿
//    <2=>RC128K
// <o0.6> SDEN_PCAx 计数模式选择位
//    <0=>PCAx向上计数（锯齿波）模式
//    <1=>PCAx中央对齐计数（三角波）模式
//    <i>PCAx工作在向上计数（锯齿波）模式, 此时该PCAx其它比较捕捉模块的三角模式均被禁止
//    <i>PCAx工作在中央对齐计数（三角波）模式，此时该PCAx其它比较捕捉模块的锯齿波模式均被禁止


//<h>CNT_PCAx计数器寄存器
//<i>0x010 b31~16 b15~0 
//<i>CNT   CNTH   CNTL  
// <o1.0..15> CNTL_PCAx计数器值低16位 <0-0xFFFF>
// <o1.16..31> CNTH_PCAx计数器值高16位 <0-0xFFFF>
//</h>


//<h>PCAx 方式配置
//<i>0x004 b31~20 b19~18 b17~16 b15 b14   b13   b12   b11 b10~9  b8  b7  b6   b5~3 b2~0 
//<i>CFGR  -      SYN    ECF    PUE CC2UE CC1UE CC0UE -   ADTSEL PIE CIE SDEN -    CPS  


//<i>当PCAx设定为两种模式中的一种时，比较捕捉模块的另一种斜坡模式即使被配置也是无效的。
// <q0.7> CIE_PCAx计数器/定时器溢出中断允许位
//    <i>0: 禁止计数器溢出中断
//    <i>1: 当CIF被置位时，允许 PCAx计数器/定时器溢出的中断请求
//该位是PCAx计数器/定时器溢出（CIF）中断的屏蔽位
// <q0.8> PIE_PCAx计数器/定时器周期中断允许位
//    <i>0: 禁止计数器周期中断
//    <i>1: 当PIF被置位时，允许 PCAx计数器/定时器周期的中断请求
//该位是PCAx计数器/定时器周期（PIF）中断的屏蔽位
// <o0.12> CC0UE_PCAx比较模块0立即更新使能位
//    <0=>写入到CCR0的值在下一个周期生效
//    <1=>写入到CCR0的值立即生效
// <o0.13> CC1UE_PCAx比较模块1立即更新使能位
//    <0=>写入到CCR1的值在下一个周期生效
//    <1=>写入到CCR1的值立即生效
// <o0.14> CC2UE_PCAx比较模块2立即更新使能位
//    <0=>写入到CCR2的值在下一个周期生效
//    <1=>写入到CCR2的值立即生效
// <o0.15> PUE_PCAx周期值立即更新使能位
//    <0=>写入到PR寄存器的值在下一个周期生效
//    <1=>写入到PR寄存器的值立即生效
// <o0.16..17> ECF_PCAx_ECI输入信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为8*PCLK
//    <2=>滤波时间为16*PCLK
//    <3=>滤波时间为32*PCLK
// <o0.18..19> SYN_PCAx_同步使能位
//    <0=>无同步功能
//    <1=>PEN位的置1与清0由另一PCA模块同步控制
//    <2=>PEN位的置1与清0由MCM的使能位同步控制
// <o0.9..10> ADTSEL_PCAx触发ADC选择位
//    <0=>不触发ADC
//    <1=>计数器向上计数可以触发ADC
//    <2=>计数器向下计数触发ADC
//    <3=>计数器向上/向下计数均可以触发ADC
//<i>ADTSEL为10b和11b只有在SDEN=1时才有效，SDEN为0时设置ADTSEL为1xb相当于00b
//<i>ADTR_比较触发寄存器
//<i>0x038 b31~0 
//<i>ADTR  DATA  
// <o2.0..31> DATA_触发ADC比较寄存器
//<i>此寄存器的数值与计数器匹配时，会触发ADC转换。 <0-0xFFFFFFFF>
//</h>


#define     CFG_PCA1_CFGR_INIT  0x0
#define     CFG_PCA1_CNT_INIT   0x0
#define     CFG_PCA1_ADTR_INIT  0x0


//<h>CCMR0_PCAxA 捕捉/比较模块0控制寄存器
//<i>0x01C b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR0 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_比较/捕捉模块功能使能位
//    <i>0: 禁止比较/捕捉模块0
//    <i>1: 使能比较/捕捉模块0
// <o0.4..7> PCAx模式选择位
//    <0=>捕捉方式，在正沿触发
//		<2=>捕捉方式，在负沿触发
//  	<3=>捕捉方式，在任意沿触发
//    <4=>比较匹配,连续匹配
//    <6=>比较匹配,单次匹配
//    <8=>频率输出模式
//  	<12=>PWM输出模式，16位PWM1模式
//  	<13=>PWM输出模式，32位PWM2模式
//  	<14=>PWM输出模式，32位PWM3模式
//  	<15=>PWM输出模式，32位PWM4模式
// <o0.2> TCP_波形输出控制位
//    <0=>初始电平为高电平
//    <1=>初始电平为低电平
// <q0.0> CCIE_捕捉/比较标志中断允许位
//    <i>0: 禁止比较捕捉/输出比较中断
//    <i>1: 禁止比较捕捉/输出比较中断，当 CCIF位被置1时，允许捕捉/比较标志的中断请求
// <o0.8> CC_捕获发生时清除计数器使能位
//    <0=>发生捕获事件时不清除计数器值
//    <1=>发生捕获事件时清除计数器值
// <o0.9..11> ICF_PCAxA输入捕捉信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为40*PCLK
//    <2=>滤波时间为80*PCLK
//    <3=>滤波时间为160*PCLK
//    <4=>滤波时间为320*PCLK
//    <5=>滤波时间为640*PCLK
//    <6=>滤波时间为1280*PCLK
//    <7=>滤波时间为2560*PCLK
//<i>仅在Mode0模式下有效
// <o0.12> CSSEL_捕获源选择位
//    <0=>选择PCAxA作为捕获输入源
//    <1=>选择比较器0的C0OUT0作为捕获输入源
//<i>此位只在捕获模式下有效（SM=00），其他模式下不能设置为1
//</h>

#define     CFG_PCA1_CCMR0_INIT 132


//<h>CCMR1_PCAxB 捕捉/比较模块1控制寄存器
//<i>0x020 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR1 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_比较/捕捉模块功能使能位
//    <i>0: 禁止比较/捕捉模块0
//    <i>1: 使能比较/捕捉模块0
// <o0.4..7> PCAx模式选择位
//    <0=>捕捉方式，在正沿触发
//		<2=>捕捉方式，在负沿触发
//  	<3=>捕捉方式，在任意沿触发
//    <4=>比较匹配,连续匹配
//    <6=>比较匹配,单次匹配
//    <8=>频率输出模式
//  	<12=>PWM输出模式，16位PWM1模式
//  	<13=>PWM输出模式，32位PWM2模式
//  	<14=>PWM输出模式，32位PWM3模式
//  	<15=>PWM输出模式，32位PWM4模式
// <o0.2> TCP_波形输出控制位
//    <0=>初始电平为高电平
//    <1=>初始电平为低电平
// <q0.0> CCIE_捕捉/比较标志中断允许位
//    <i>0: 禁止比较捕捉/输出比较中断
//    <i>1: 禁止比较捕捉/输出比较中断，当 CCIF位被置1时，允许捕捉/比较标志的中断请求
// <o0.8> CC_捕获发生时清除计数器使能位
//    <0=>发生捕获事件时不清除计数器值
//    <1=>发生捕获事件时清除计数器值
// <o0.9..11> ICF_PCAxB输入捕捉信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为40*PCLK
//    <2=>滤波时间为80*PCLK
//    <3=>滤波时间为160*PCLK
//    <4=>滤波时间为320*PCLK
//    <5=>滤波时间为640*PCLK
//    <6=>滤波时间为1280*PCLK
//    <7=>滤波时间为2560*PCLK
//<i>仅在Mode0模式下有效
// <o0.12> CSSEL_捕获源选择位
//    <0=>选择PCAxB作为捕获输入源
//    <1=>选择比较器0的C0OUT0作为捕获输入源
//<i>此位只在捕获模式下有效（SM=00），其他模式下不能设置为1
//</h>
#define     CFG_PCA1_CCMR1_INIT 128


//<h>CCMR2_PCAxC 捕捉/比较模块2控制寄存器
//<i>0x024 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR2 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_比较/捕捉模块功能使能位
//    <i>0: 禁止比较/捕捉模块0
//    <i>1: 使能比较/捕捉模块0
// <o0.4..7> PCAx模式选择位
//    <0=>捕捉方式，在正沿触发
//		<2=>捕捉方式，在负沿触发
//  	<3=>捕捉方式，在任意沿触发
//    <4=>比较匹配,连续匹配
//    <6=>比较匹配,单次匹配
//    <8=>频率输出模式
//  	<12=>PWM输出模式，16位PWM1模式
//  	<13=>PWM输出模式，32位PWM2模式
//  	<14=>PWM输出模式，32位PWM3模式
//  	<15=>PWM输出模式，32位PWM4模式
// <o0.2> TCP_波形输出控制位
//    <0=>初始电平为高电平
//    <1=>初始电平为低电平
// <q0.0> CCIE_捕捉/比较标志中断允许位
//    <i>0: 禁止比较捕捉/输出比较中断
//    <i>1: 禁止比较捕捉/输出比较中断，当 CCIF位被置1时，允许捕捉/比较标志的中断请求
// <o0.8> CC_捕获发生时清除计数器使能位
//    <0=>发生捕获事件时不清除计数器值
//    <1=>发生捕获事件时清除计数器值
// <o0.9..11> ICF_PCAxC输入捕捉信号滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为40*PCLK
//    <2=>滤波时间为80*PCLK
//    <3=>滤波时间为160*PCLK
//    <4=>滤波时间为320*PCLK
//    <5=>滤波时间为640*PCLK
//    <6=>滤波时间为1280*PCLK
//    <7=>滤波时间为2560*PCLK
//<i>仅在Mode0模式下有效
// <o0.12> CSSEL_捕获源选择位
//    <0=>选择PCAxC作为捕获输入源
//    <1=>选择比较器0的C0OUT0作为捕获输入源
//<i>此位只在捕获模式下有效（SM=00），其他模式下不能设置为1
//</h>
#define     CFG_PCA1_CCMR2_INIT 132


#define CFG_PCA1_FLTWPR_INIT	0x0
//<h>FLTCR_PWM0/1/2故障检测保护寄存器
//<i>0x040 b31~15 b14   b13~12 b11    b10    b9~8    b7~4    b3     b2    b1   b0      
//<i>FLTCR -      FLTIE FOUT   FLTSYN FLT1EN FLT1SEL FLT2DEB FLT2EN FLT2S FLTM FLTSTAT 
// <o0.10> FLT1EN_故障检测1功能控制位
//    <0=>故障检测1功能禁止
//    <1=>故障检测1功能打开，输入源可以选择比较器0或比较器1
// <o0.8..9> FLT1SEL_故障检测1输入源选择控制位
//    <0=>比较器0滤波后的输出作为PCA故障检测1输入源，高电平有效
//    <1=>比较器1滤波后的输出作为PCA故障检测1输入源，高电平有效
// <o0.3> FLT2EN_故障检测2功能控制位
//    <0=>故障检测2功能禁止
//    <1=>故障检测2功能打开，输入源为FLT引脚
// <o0.2> FLT2S_故障检测2有效电平选择位
//    <0=>FLT输入高电平有效
//    <1=>FLT输入低电平有效
// <o0.4..7> FLT2DEB_故障检测2输入滤波参数选择
//    <0=>无滤波
//    <1=>0.5us
//    <2=>1us
//    <3=>1.5us
//    <4=>2us
//    <5=>3us
//    <6=>4us
//    <7=>6us
//    <8=>8us
//    <9=>10us
//    <10=>12us
//    <11=>14us
//    <12=>16us
//    <13=>20us
//    <14=>24us
//    <15=>32us
//<i>上述滤波常数时间不是精确值，仅供參考。
//<i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。
// <o0.1> FLTM_检测功能模式选择
//    <0=>锁存模式
//    <1=>逐次模式
// <q0.11> FLTSYN_故障检测同步控制位
//  <i>0: 故障检测同步控制禁止
//  <i>1: 故障检测同步控制使能
//<i>当PCAx的此位为1时，另一个PCA的故障检测（包括故障检测1和故障检测2）发生会同时将此PCA的输出变为预先设置的状态
// <o0.12..13> FOUT_故障发生后，输出状态选择位
//    <0=>输出高阻态
//    <2=>输出低电平
//    <3=>输出高电平
// <q0.14> FLTIE_故障中断允许位
//    <i>0: 禁止故障检测中断
//    <i>1: 允许故障检测中断


//<i>锁存模式，当检测到故障输入有效，FLTSTAT 被硬件置1，PCA的波形将立即停止输出，当故障输入变为无效时状态保持不变，只有当FLTSTAT被软件清零后，波形才会在发生溢出事件时恢复输出。（当故障输入一直有效时FLTSTAT无法被软件清除）
//<i>逐次模式，PCA的波形输出直接由故障检测输入端来控制，如果故障输入有效，FLTSTAT被硬件置1，立即关闭PCA的波形输出。如果故障输入变为无效，FLTSTAT自动清0，PCAxA/B/C波形将在发生溢出事件时自动恢复输出
//</h>
#define     CFG_PCA1_FLTCR_INIT 0


#if (CFG_PCA1_CFGR_INIT & 1) 
	#define CFG_PCA1_CLK		(unsigned long)(SYS_CLK/APB_F/(CFG_PCA1_PSC_INIT + 1))
#elif (CFG_PCA1_CFGR_INIT & (1<<1)) 
	#define CFG_PCA1_CLK		(unsigned long)(128000/(CFG_PCA1_PSC_INIT + 1))		
#else
	#define CFG_PCA1_CLK		(unsigned long)(SYS_CLK/APB_F/(CFG_PCA1_PSC_INIT + 1))
#endif
#if (CFG_PCA1_CFGR_INIT & (1<<6)) 
	#define CFG_PCA1_SDEN_MODE 2
#else
	#define CFG_PCA1_SDEN_MODE 1
#endif


#if (CFG_PCA_C1_EN == 1)	
	#define CFG_PCA1_PR_INIT (uint32_t)(CFG_PCA1_CLK/CFG_PCA_PCA1_PR_F/CFG_PCA1_SDEN_MODE)
	#define CFG_PCA1_CCR0_INIT (uint32_t)(CFG_PCA1_PR_INIT*CFG_PCA_PCA1A_DUTY/1000)
	#define CFG_PCA1_CCR1_INIT (uint32_t)(CFG_PCA1_PR_INIT*CFG_PCA_PCA1B_DUTY/1000)
	#define CFG_PCA1_CCR2_INIT (uint32_t)(CFG_PCA1_PR_INIT*CFG_PCA_PCA1C_DUTY/1000)
#else
	#define CFG_PCA1_PR_INIT			CFG_PCA1_PR
	#define CFG_PCA1_CCR0_INIT 		CFG_PCA1_CCR0
	#define CFG_PCA1_CCR1_INIT 		CFG_PCA1_CCR1
	#define CFG_PCA1_CCR2_INIT 		CFG_PCA1_CCR2
#endif


#define CFG_PCA1_INT_EN (((CFG_PCA1_CFGR_INIT & 0x80)>>7) | ((CFG_PCA1_CFGR_INIT & 0x100)>>8)| (CFG_PCA1_CCMR0_INIT & 0x01) |(CFG_PCA1_CCMR1_INIT & 0x01)|(CFG_PCA1_CCMR2_INIT & 0x01))
#define CFG_PCA1_FLT_INT_EN ((CFG_PCA1_FLTCR_INIT>>14)&0x01)
//</e>


//***********************************************************/
//</e>


//<e>TIMER
#define     CFG_TIM_EN          0
//***********************************************************/
//<e>TIM7
#define     CFG_TIM7_EN         0
//<i>CR_TIM控制寄存器
//<i>0x000 b31~16 b15    b14 b13~12 b11 b10 b9   b8     b7 b6 b5~4 b3  b2~1 b0  
//<i>CR    -      CASCEN -   ECF    -   TC  ETEN TRIGEN IE -  CLKS OPM -    STR 
// <o0.4..5> CLKS_TIMx时钟源（ICLK）选择位
//    <0=>内部APB时钟（PCLK）
//    <1=>Tn(n=7,8)口输入，自动上拉
//    <2=>内部LSI 128KHz RC
//<i>级联时高16位TIM的此位无效，只读属性，与低位TIM的此位一样
// <o1>TIM7初始计数值 <0-0xFFFF>


// <o2>TIM7重载周期值(us) <0-100000000>


//<i>PSQ_TIM预分频寄存器
//<i>0x00C b31~16 b15~0 
//<i>PSQ   PSQH   PSQL  
// <o3> 定时器分频值<0-65535>
//<i>全部TIM有效
//<i>定时器时钟为(ICLK/(PSQ[15:0]+1))  


// <o0.3> 单脉冲模式
//    <0=>定时器x溢出时，定时器不停止
//    <1=>定时器x溢出时，定时器停止
//<i>级联时高16位TIM的此位无效，只读属性，与低位TIM的此位一样
// <q0.7> TIMx溢出中断使能位
//    <i>0: 禁止定时器TIMx溢出中断
//    <i>1: 允许定时器TIMx溢出中断
// <q0.8> TIMx溢出触发外部模块使能位
//    <i>0: 定时器x溢出禁止触发其他模块
//    <i>1: 定时器x溢出允许触发其他模块
// <q0.9> TIMx溢出事件使能位
//    <i>0: 禁止定时器溢出唤醒内核
//    <i>1: 允许定时器溢出唤醒内核
//   <i>级联之后为32位溢出时才允许唤醒
// <q0.10> 比较输出功能允许位
//    <i>0: 禁止定时器x比较输出功能
//    <i>1: 允许定时器x比较输出功能
//<i>当定时器允许比较输出时(TC=1)，时钟源不能选择Tn(n=7,8)口。
// <o0.12..13> Tx作为时钟源输入的滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为8*PCLK
//    <2=>滤波时间为16*PCLK
//    <3=>滤波时间为32*PCLK
//<q4>定时器7上电初始化就启动计时


#define     CFG_TIM7_CR_INIT    0
#define     CFG_TIM7_TCNT_INIT 0
#define     CFG_TIM7_RL_VALUE   0
#define     CFG_TIM7_PSQ_INIT   0
#define     CFG_TIM7_CR_START   0


#if ((CFG_TIM7_CR_INIT & (1<<7)) != 0)
	#define CFG_TIM7_INT_EN 1
#else
	#define CFG_TIM7_INT_EN 0
#endif


#if (CFG_TIM7_CR_INIT & 0x30) == 0x0
#define CFG_TIM7_CLK		(unsigned long)(SYS_CLK/APB_F/(CFG_TIM7_PSQ_INIT + 1)) 
#elif (CFG_TIM7_CR_INIT & 0x30) == 0x10
#define CFG_TIM7_CLK		100000 	
#elif (CFG_TIM7_CR_INIT & 0x30) == 0x20
#define CFG_TIM7_CLK		128000 	
#endif

#define CFG_TIM7_TPR_INIT (unsigned long)(CFG_TIM7_RL_VALUE*(CFG_TIM7_CLK/1000000.0))
//</e>
#if ((CFG_TIM_EN) && (CFG_TIM7_EN) && ((CFG_TIM7_CR_INIT & (1<<10)) || (CFG_TIM7_CR_INIT & (1<<4))) && ((CFG_PA0_AFR != 3)&&(CFG_PA3_AFR != 3)))
#error "TIM7 T7(PA0/PA3) AF3 function mapping is not enable."
#endif
//***********************************************************/
//<e>TIM8
#define     CFG_TIM8_EN         0
//<i>CR_TIM控制寄存器
//<i>0x000 b31~16 b15    b14 b13~12 b11 b10 b9   b8     b7 b6 b5~4 b3  b2~1 b0  
//<i>CR    -      CASCEN -   ECF    -   TC  ETEN TRIGEN IE -  CLKS OPM -    STR 
// <o0.4..5> TIMx时钟源（ICLK）选择位
//    <0=>内部APB时钟（PCLK）
//    <1=>Tn(n=7,8)口输入，自动上拉
//    <2=>内部LSI 128KHz RC
//<i>级联时高16位TIM的此位无效，只读属性，与低位TIM的此位一样
// <o1>TIM8初始计数值 <0-0xFFFF>


// <o2>TIM8重载周期值(us) <0-100000000>


//<i>TIM预分频寄存器
//<i>0x00C b31~16 b15~0 
//<i>PSQ   PSQH   PSQL  
// <o3> 定时器分频值<0-65535>
//<i>全部TIM有效
//<i>定时器时钟为(ICLK/(PSQ[15:0]+1))  


// <o0.3> OPM_单脉冲模式
//    <0=>定时器x溢出时，定时器不停止
//    <1=>定时器x溢出时，定时器停止
//<i>级联时高16位TIM的此位无效，只读属性，与低位TIM的此位一样
// <q0.7> TIMx溢出中断使能位
//    <i>0: 禁止定时器TIMx溢出中断
//    <i>1: 允许定时器TIMx溢出中断
// <q0.8> TIMx溢出触发外部模块使能位
//    <i>0: 定时器x溢出禁止触发其他模块
//    <i>1: 定时器x溢出允许触发其他模块
// <q0.9> TIMx溢出事件使能位
//    <i>0: 禁止定时器溢出唤醒内核
//    <i>1: 允许定时器溢出唤醒内核
//   <i>级联之后为32位溢出时才允许唤醒
// <q0.10> 比较输出功能允许位
//    <i>0: 禁止定时器x比较输出功能
//    <i>1: 允许定时器x比较输出功能
//<i>当定时器允许比较输出时(TC=1)，时钟源不能选择Tn(n=7,8)口。
// <o0.12..13> Tx作为时钟源输入的滤波时间
//    <0=>无滤波功能
//    <1=>滤波时间为8*PCLK
//    <2=>滤波时间为16*PCLK
//    <3=>滤波时间为32*PCLK
//<q4>TIM8上电初始化就启动计时


#define     CFG_TIM8_CR_INIT    0
#define     CFG_TIM8_TCNT_INIT 0
#define     CFG_TIM8_RL_VALUE   0
#define     CFG_TIM8_PSQ_INIT   0
#define     CFG_TIM8_CR_START   0


#if ((CFG_TIM8_CR_INIT & (1<<7)) != 0)
	#define CFG_TIM8_INT_EN 1
#else
	#define CFG_TIM8_INT_EN 0
#endif


#if (CFG_TIM8_CR_INIT & 0x30) == 0x0
#define CFG_TIM8_CLK		(unsigned long)(SYS_CLK/APB_F/(CFG_TIM8_PSQ_INIT + 1)) 
#elif (CFG_TIM8_CR_INIT & 0x30) == 0x10
#define CFG_TIM8_CLK		100000 	
#elif (CFG_TIM8_CR_INIT & 0x30) == 0x20
#define CFG_TIM8_CLK		128000 	
#endif


#define CFG_TIM8_TPR_INIT (unsigned long)(CFG_TIM8_RL_VALUE*(CFG_TIM8_CLK/1000000.0))//</e>
#if ((CFG_TIM_EN) && (CFG_TIM8_EN) && ((CFG_TIM8_CR_INIT & (1<<10)) || (CFG_TIM8_CR_INIT & (1<<4))) && ((CFG_PA2_AFR != 3)&&(CFG_PB14_AFR != 3)))
#error "TIM8 T8(PA2/PB14) AF3 function mapping is not enable."
#endif
//***********************************************************/
//<e>TIM7&TIM8级联
#define     CFG_TIM78_EN        0
//<i>级联时T7相当于32位Timer，T8功能无效
//<i>CR_TIM控制寄存器
//<i>0x000 b31~16 b15    b14~11 b10 b9   b8     b7 b6 b5~4 b3  b2~1 b0  
//<i>CR    -      CASCEN -      TC  ETEN TRIGEN -  IE CLKS OPM -    STR 
// <o0.4..5> CLKS_TIMx时钟源（ICLK）选择位
//    <0=>内部APB时钟（PCLK）
//    <1=>Tx口输入，自动上拉
//<i>级联时高16位TIM的此位无效，只读属性，与低位TIM的此位一样
// <o1>初始计数值 <0-0xFFFFFFFF>


// <o2>重载周期值(us) <0-100000000>


//<i>PSQ_TIM预分频寄存器
//<i>0x00C b31~16 b15~0 
//<i>PSQ   PSQH   PSQL  
// <o3> PSQL_定时器分频值<0-65535>
//<i>全部TIM有效
//<i>定时器时钟为(ICLK/(PSQ[15:0]+1))  


// <o0.3> OPM_单脉冲模式
//    <0=>定时器x溢出时，定时器不停止
//    <1=>定时器x溢出时，定时器停止
//<i>级联时高16位TIM的此位无效，只读属性，与低位TIM的此位一样
// <q0.7> IE_TIMx溢出中断使能位
//    <i>0: 禁止定时器TIMx溢出中断
//    <i>1: 允许定时器TIMx溢出中断
// <q0.8> TRIGEN_TIMx溢出触发外部模块使能位
//    <i>0: 定时器x溢出禁止触发其他模块
//    <i>1: 定时器x溢出允许触发其他模块
// <q0.9> ETEN_TIMx溢出事件使能位
//    <i>0: 禁止定时器溢出唤醒内核
//    <i>1: 允许定时器溢出唤醒内核
//   <i>级联之后为32位溢出时才允许唤醒
// <q0.10> TC_比较输出功能允许位
//    <i>0: 禁止定时器x比较输出功能
//    <i>1: 允许定时器x比较输出功能
//<i>当定时器允许比较输出时(TC=1)，时钟源不能选择Tn(n=7,8)口。


//<q4>上电初始化就启动计时


#define     CFG_TIM78_CR_VALUE  0
#define     CFG_TIM78_TCNT_INIT   0
#define     CFG_TIM78_RL_VALUE  10000
#define     CFG_TIM78_PSQ_INIT  0
#define     CFG_TIM78_CR_START  0


#define CFG_TIM78_CR_INIT (CFG_TIM78_CR_VALUE|(CFG_TIM78_EN<<15))


#if ((CFG_TIM78_CR_INIT & (1<<7)) != 0)
	#define CFG_TIM78_INT_EN 1
#else
	#define CFG_TIM78_INT_EN 0
#endif


#if (CFG_TIM78_CR_INIT & 0x30) == 0x0
#define CFG_TIM78_CLK		(SYS_CLK/APB_F/(CFG_TIM78_PSQ_INIT + 1)) 
#elif (CFG_TIM78_CR_INIT & 0x30) == 0x10
#define CFG_TIM78_CLK		128000 	
#elif (CFG_TIM78_CR_INIT & 0x30) == 0x20
#define CFG_TIM78_CLK		128000 	
#endif

#define CFG_TIM78_TPR_INIT ((unsigned long)(CFG_TIM78_RL_VALUE*(CFG_TIM78_CLK/1000000.0)))


//</e>
#if ((CFG_TIM_EN) && (CFG_TIM78_EN) && ((CFG_TIM78_CR_INIT & (1<<10)) || (CFG_TIM78_CR_INIT & (1<<4))) && ((CFG_PA0_AFR != 3)&&(CFG_PA2_AFR != 3)&&(CFG_PA3_AFR != 3)&&(CFG_PB14_AFR != 3)))
#error "TIM7/8 T7/8(PA0/PA2/PA3/PB14) AF3 function mapping is not enable."
#endif


//</e>
//<e>MACP
#define     CFG_MACP_EN         1
//<h>CORDCSR0_CORDIC控制状态寄存器组0
//<i>0x000    b31~15 b14~13 b12~8 b7   b6~5   b4 b3    b2   b1  b0  
//<i>CORDCSR0 -      ARITH  ITERA MODE FORMAT -  XYMRS KADJ OVF RUN 


// <o0.13..14> ARITH_CORDIC迭代算法选择
//   <0=>圆函数迭代
//   <1=>线性函数迭代
//   <2=>双曲函数迭代
// <o0.8..12> ITERA_迭代次数选择<0-31>
//<i>最大为31，默认按照FORMAT设置
//    <i>IQ24/IQ26格式下，默认27次迭代
//    <i>IQ15格式下，建议设置16次，需要用户手动修改
//<i>一般迭代次数要和数据格式匹配，但用户也可人为调整迭代次数在精度与速度之间进行权衡，详细的精度情况要参考理论分析，由用户自行确认，此处只给出运算结果不做判断。
// <o0.7> MODE_CORDIC模式选择位
//    <0=>旋转模式
//    <1=>向量模式
// <o0.5..6> FORMAT_CORDIC运算数据格式
//   <0=>IQ26格式
//   <1=>IQ24格式
//   <2=>IQ15格式
//<i>IQ26/IQ24都使用27位CORDIC进行运算，IQ15使用16位CORDIC进行运算。
//<i>运算数据格式并不局限于上述三种，用户可以使用其他格式输入，但需要对输入和输出进行调整。
// <o0.3> XYMRS_CORDIC运算XY幅度调节选择位
//    <0=>最后一次迭代后，X和Y不变作为最终结果
//    <1=>最后一次迭代后，X和Y除以2作为最终结果
//    <i>正确设置XYMRS位，可避免结果数据溢出。
// <o0.2> KADJ_CORDIC运算K因子调节选择位
//    <0=>运算结果不进行1/K调整
//    <1=>运算结果乘以1/K，消除K因子
//    <i>K=1.64676
//</h>
#define     CFG_MACP_CORDCSR0_INIT 6912


//<h>CORDCSR1_CORDIC控制状态寄存器组1
//<i>0x010    b31~15 b14~13 b12~8 b7   b6~5   b4 b3    b2   b1  b0  
//<i>CORDCSR1 -      ARITH  ITERA MODE FORMAT -  XYMRS KADJ OVF RUN 
// <o0.13..14> ARITH_CORDIC迭代算法选择
//   <0=>圆函数迭代
//   <1=>线性函数迭代
//   <2=>双曲函数迭代
// <o0.8..12> ITERA_迭代次数选择<0-31>
//<i>最大为31，默认按照FORMAT设置
//    <i>IQ24/IQ26格式下，默认27次迭代
//    <i>IQ15格式下，建议设置16次，需要用户手动修改
//<i>一般迭代次数要和数据格式匹配，但用户也可人为调整迭代次数在精度与速度之间进行权衡，详细的精度情况要参考理论分析，由用户自行确认，此处只给出运算结果不做判断。
// <o0.7> MODE_CORDIC模式选择位
//    <0=>旋转模式
//    <1=>向量模式
// <o0.5..6> FORMAT_CORDIC运算数据格式
//   <0=>IQ26格式
//   <1=>IQ24格式
//   <2=>IQ15格式
//<i>IQ26/IQ24都使用27位CORDIC进行运算，IQ15使用16位CORDIC进行运算。
//<i>运算数据格式并不局限于上述三种，用户可以使用其他格式输入，但需要对输入和输出进行调整。
// <o0.3> XYMRS_CORDIC运算XY幅度调节选择位
//    <0=>最后一次迭代后，X和Y不变作为最终结果
//    <1=>最后一次迭代后，X和Y除以2作为最终结果
//    <i>正确设置XYMRS位，可避免结果数据溢出。
// <o0.2> KADJ_CORDIC运算K因子调节选择位
//    <0=>运算结果不进行1/K调整
//    <1=>运算结果乘以1/K，消除K因子
//    <i>K=1.64676
//</h>

#define     CFG_MACP_CORDCSR1_INIT 6912
//<h>SVUALPHA_SVPWM输入Ualpha值寄存器
//<i>0x204    b31~0    
//<i>SVUALPHA SVUALPHA 
// <o0.0..31> SVUALPHA_SVPWM输入Ualpha值 <0-2147483648>
//</h>

#define     CFG_MACP_SVUALPHA_INIT 0
//<h>SVUBETA_SVPWM输入Ubeta值寄存器
//<i>0x208   b31~0   
//<i>SVUBETA SVUBETA 
// <o0.0..31> SVUBETA_SVPWM输入Ubeta值 <0-2147483648>
//</h>

#define     CFG_MACP_SVUBETA_INIT 0
//<h>SVIQN_SVPWM数据格式配置寄存器
//<i>0x20C b31~16 b15    b14    b13    b12    b11    b10    b9    b8    b7~0  
//<i>SVIQN -      OVERCH OVERBH OVERAH OVERCL OVERBL OVERAL SATEN SVTYP SVIQN 
// <o0.0..7> SVIQN_SVPWM数据格式
// <o0.8> SVTYP_五段式七段式选择位
//  <0=>七段式
//  <1=>五段式
// <q0.9> SATEN_输出饱和使能位
//  <i>0: 禁止
//  <i>1: 使能
//</h>

#define     CFG_MACP_SVIQN_INIT 0
//***********************************************************/
//</e>
//<e>ADC
#define     CFG_ADC_EN          1
//***********************************************************/
//<h>ADCON1_ADC控制寄存器1
//<i>0x000  b31~9 b8    b7   b6   b5      b4   b3 b2~1  b0    
//<i>ADCON1 -     ADOUT ADON ADIE ADTGREN REFC -  ADCTU ADSOC 
// <q0.7> ADON_ADC允许位
//    <i>0: 禁止ADCx模块
//    <i>1: 允许ADCx模块
// <q0.0> ADSOC_ADC通道序列启动AD转换请求位
// <o0.1..2> ADCTU_ADC通道序列的转换方式控制位
//    <0=>单次序列转换方式
//    <1=>间断序列转换方式
//    <2=>连续转换方式
//    <3=>单电阻采样模式
//    <i>修改该控制位，会在下一次启动AD转换过程时才产生效果
// <o0.4> REFC_基准电压选位
//    <0=>选择VDD为基准电压
//    <1=>选择外部VREF端口输入为基准电压
// <q0.5> ADTGREN_外部ADTRG引脚触发ADC使能位
// <q0.6> ADIE_通道序列转换结束中断使能位
//    <i>0: 禁止ADC转换结束中断
//    <i>1: 使能ADC转换结束中断
// <q0.8> ADOUT_通过ADTRG引脚输出ADSOC状态允许位
#define     CFG_ADC_ADCON1_INIT 128
//</h>
#if ((CFG_ADC_ADCON1_INIT & (1<<6)) != 0)
	#define CFG_ADC_INT_EN 1
#else
	#define CFG_ADC_INT_EN 0
#endif


//<h>ADCON2_ADC控制寄存器2
//<i>0x004  b31~15 b14~12 b11~8 b7~4    b3~0 
//<i>ADCON2 -      TGAP    TS  ADMAXCH TADC 
// <o0.0..3> TADC_ADC时钟周期选择
//    <0=>ADC时钟周期tAD = 1 tPCLK
//    <1=>ADC时钟周期tAD = 2 tPCLK
//    <2=>ADC时钟周期tAD = 3 tPCLK
//    <3=>ADC时钟周期tAD = 4 tPCLK
//    <4=>ADC时钟周期tAD = 5 tPCLK
//    <5=>ADC时钟周期tAD = 6 tPCLK
//    <6=>ADC时钟周期tAD = 8 tPCLK
//    <7=>ADC时钟周期tAD = 12 tPCLK
//    <8=>ADC时钟周期tAD = 16 tPCLK
//    <9=>ADC时钟周期tAD = 24 tPCLK
//    <10=>ADC时钟周期tAD = 32 tPCLK
//    <11=>ADC时钟周期tAD = 48 tPCLK
//    <12=>ADC时钟周期tAD = 64 tPCLK
//    <13=>ADC时钟周期tAD = 128 tPCLK
//    <14=>ADC时钟周期tAD = 256 tPCLK
//    <15=>ADC时钟周期tAD = 320 tPCLK
//    <i>tHCLK为HCLK的时钟周期
// <o0.4..7> ADMAXCH_一次AD转换过程的模拟通道总数:
//<0=>1
//<1=>2
//<2=>3
//<3=>4
//<4=>5
//<5=>6
//<6=>7
//<7=>8
//<8=>9
//<9=>10
//<10=>11
//<11=>12
//<12=>13
//<13=>14
//<14=>15
//<15=>16
//    <i>一次AD转换过程的模拟通道总数为ADMAXCH+1
// <o0.8..11> TS_采样时间设置:
//<0=>1个ADC时钟周期
//<1=>2个ADC时钟周期
//<2=>3个ADC时钟周期
//<3=>4个ADC时钟周期
//<4=>5个ADC时钟周期
//<5=>6个ADC时钟周期
//<6=>7个ADC时钟周期
//<7=>8个ADC时钟周期
//<8=>9个ADC时钟周期
//<9=>10个ADC时钟周期
//<10=>11个ADC时钟周期
//<11=>12个ADC时钟周期
//<12=>13个ADC时钟周期
//<13=>14个ADC时钟周期
//<14=>15个ADC时钟周期
//<15=>16个ADC时钟周期
//<i>1 tAD ≤  (TS [3-0]+1) * tAD ≤ 16 tAD
//<i>一个通道的总采样时间由两部分组成:TS + TGAP， 此处设置TS部分；
//<i>总采样时间范围:1 tAD ≤ ((TS[3~0])+1+TGAP[2~0]*GAPEN)* tAD ≤ 144 tAD， 其中TGAP由GAPEN控制是否使能；
//<i>在设置TS[3:0]前，需估算连接到ADC输入引脚的串联电阻，以获得最佳采样精度，当选择1 * tAD为采样时间时，请确保连接到ADC输入引脚的串联电阻满足输入阻抗需求，详见21.3.10；
//<i>TADC设置需保证ADC时钟周期 Tadc ≥ 25ns
//<i>12bit模式一个通道的总共采样转换时间 = 15tAD + 采样时间；10bit模式一个通道的总共采样转换时间 = 13tAD + 采样时间
// <o0.12..14> TGAP_转换中相邻通道之间时间间隔设置位段
//<i>在一次序列转换中，一个通道转换完毕到下一个通道开始采样之间的时间间隔
//<0=>无等待时间
//<1=>2ADC时钟周期
//<2=>4ADC时钟周期
//<3=>8ADC时钟周期
//<4=>16ADC时钟周期
//<5=>32ADC时钟周期
//<6=>64ADC时钟周期
//<7=>128ADC时钟周期
//</h>
#define     CFG_ADC_ADCON2_INIT 4929


//<h>ADCMPCON_ADC比较控制寄存器
//<i>0x04C    b31~8 b7    b6 b5    b4 b3~0 
//<i>ADCMPCON -     ADGIE -  ADLIE -  CSEL 
// <o0.0..3> CSEL_用于比较的结果寄存器选择位段
//    <0=>选择ADDR0中的值与ADDGT、ADDLT比较
//    <1=>选择ADDR1中的值与ADDGT、ADDLT比较
//    <2=>选择ADDR2中的值与ADDGT、ADDLT比较
//    <3=>选择ADDR3中的值与ADDGT、ADDLT比较
//    <4=>选择ADDR4中的值与ADDGT、ADDLT比较
//    <5=>选择ADDR5中的值与ADDGT、ADDLT比较
//    <6=>选择ADDR6中的值与ADDGT、ADDLT比较
//    <7=>选择ADDR7中的值与ADDGT、ADDLT比较
//    <8=>选择ADDR8中的值与ADDGT、ADDLT比较
//    <9=>选择ADDR8中的值与ADDGT、ADDLT比较
//    <10=>选择ADDR10中的值与ADDGT、ADDLT比较
//    <11=>选择ADDR11中的值与ADDGT、ADDLT比较
//    <12=>选择ADDR12中的值与ADDGT、ADDLT比较
//    <13=>选择ADDR13中的值与ADDGT、ADDLT比较
//    <14=>选择ADDR14中的值与ADDGT、ADDLT比较
//    <15=>选择ADDR15中的值与ADDGT、ADDLT比较
// <q0.5> ADLIE_下限比较中断使能位
//    <i>0: 禁止下限比较中断
//    <i>1: 使能下限比较中断
// <q0.7> ADGIE_上限比较中断使能位
//    <i>0: 禁止上限比较中断
//    <i>1: 使能上限比较中断
//</h>

#define     CFG_ADC_ADCMPCON_INIT 0


//<h>ADDGT_ADC上限比较寄存器
//<i>0x050 b31~16 b15~0 
//<i>ADDGT -      GT    
// <o0.0..15> GT_ADC上限比较寄存器<0-65535>
//当一次序列转换完成时，ADCMPCON寄存器中CSEL位段指定结果寄存器的值立刻与ADDGT中的值比较，若大于等于ADDGT中的值则令ADCMPCON中的ADGIF位置1，ADGIF位将保持为1直到软件将其清除 
//</h>
#define     CFG_ADC_ADDGT_INIT  0


//<h>ADDLT_ADC下限比较寄存器
//<i>0x054 b31~16 b15~0 
//<i>ADDLT -      LT    
// <o0.0..15> LT_ADC下限比较寄存器<0-65535>
//当一次序列转换完成时，ADCMPCON寄存器中CSEL位段指定结果寄存器的值立刻与ADDLT中的值比较，若小于等于ADDLT中的值则令ADCMPCON中的ADLIF位置1，ADLIF位将保持为1直到软件将其清除 
//</h>
#define     CFG_ADC_ADDLT_INIT  0


//<h>SEQCHSEL0_ADC通道选择寄存器0
//<i>0x058     b31~28 b27~24 b23~20 b19~16 b15~12 b11~8  b7~4   b3~0   
//<i>SEQCHSEL0 SEQCH7 SEQCH6 SEQCH5 SEQCH4 SEQCH3 SEQCH2 SEQCH1 SEQCH0 
// <o> SEQCH0_模拟通道0选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH0      12


// <o> SEQCH1_模拟通道1选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH1      14
// <o> SEQCH2_模拟通道2选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH2      0x0
// <o0> SEQCH3_模拟通道3选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH3      1
// <o> SEQCH4_模拟通道4选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH4      2
// <o> SEQCH5_模拟通道5选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH5      0x0
// <o> SEQCH6_模拟通道6选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH6      0x0
// <o> SEQCH7_模拟通道7选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH7      0x0
//</h>


#define CFG_ADC_SEQCHSEL0_INIT	(((uint32_t)CFG_ADC_SEQCH7<<28)\
																|(CFG_ADC_SEQCH6<<24)\
																|(CFG_ADC_SEQCH5<<20)\
																|(CFG_ADC_SEQCH4<<16)\
																|(CFG_ADC_SEQCH3<<12)\
																|(CFG_ADC_SEQCH2<<8)\
																|(CFG_ADC_SEQCH1<<4)\
																|CFG_ADC_SEQCH0)


//<h>SEQCHSEL1_ADC通道选择寄存器1
//<i>0x05C     b31~28  b27~24  b23~20  b19~16  b15~12  b11~8   b7~4   b3~0   
//<i>SEQCHSEL1 SEQCH15 SEQCH14 SEQCH13 SEQCH12 SEQCH11 SEQCH10 SEQCH9 SEQCH8 
// <o> SEQCH8_模拟通道8选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH8      0x0


// <o> SEQCH9_模拟通道9选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH9      0x0
// <o> SEQCH10_模拟通道10选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH10     0
// <o0> SEQCH11_模拟通道11选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH11     0
// <o> SEQCH12_模拟通道12选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH12     0
// <o> SEQCH13_模拟通道13选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH13     0
// <o> SEQCH14_模拟通道14选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH14     0
// <o> SEQCH15_模拟通道15选择对应的模拟输入通道:
//    <0=>AN0
//    <1=>AN1
//    <2=>AN2
//    <3=>AN3
//    <4=>AN4
//    <5=>AN5
//    <6=>AN6
//    <7=>AN7
//    <8=>AN8
//    <9=>AN9
//    <10=>AN10
//    <11=>OP0OUT/AN11
//    <12=>OP1OUT/AN12
//    <13=>OP2OUT/AN13
//    <14=>OP3OUT/AN14
//    <15=>Vbg
#define     CFG_ADC_SEQCH15     0
//</h>


#define CFG_ADC_SEQCHSEL1_INIT	(((uint32_t)CFG_ADC_SEQCH15<<28)\
																|(CFG_ADC_SEQCH14<<24)\
																|(CFG_ADC_SEQCH13<<20)\
																|(CFG_ADC_SEQCH12<<16)\
																|(CFG_ADC_SEQCH11<<12)\
																|(CFG_ADC_SEQCH10<<8)\
																|(CFG_ADC_SEQCH9<<4)\
																|CFG_ADC_SEQCH8)
																

//<h>HARDCHSEL_单电阻模式硬件触发ADC的起始通道选择位
// <o> ADTRG_外部引脚ADTRG触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_ADTRG 0


// <o> TIM8SEL_TIM8触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_TIM8SEL 0


// <o> PCA1SEL_PCA1触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_PCA1SEL 0


// <o> PCA0SEL_PCA0触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_PCA0SEL 0


// <o> PWMCMP4_MCM的PWMCMP4触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_PWMCMP4 0


// <o> PWMCMP3_MCM的PWMCMP3触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_PWMCMP3 2


// <o> PWMCMP2_MCM的PWMCMP2触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_PWMCMP2 1


// <o> PWMCMP1_MCM的PWMCMP1触发ADC起始通道选择位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHSEL_PWMCMP1 0
#define CFG_ADC_HARDCHSEL_INIT 	(((uint32_t)CFG_HARDCHSEL_ADTRG<<28)\
																|(CFG_HARDCHSEL_TIM8SEL<<24)\
																|(CFG_HARDCHSEL_PCA1SEL<<20)\
																|(CFG_HARDCHSEL_PCA0SEL<<16)\
																|(CFG_HARDCHSEL_PWMCMP4<<12)\
																|(CFG_HARDCHSEL_PWMCMP3<<8)\
																|(CFG_HARDCHSEL_PWMCMP2<<4)\
																|CFG_HARDCHSEL_PWMCMP1)
//</h>
//<h>HARDCHLH_单电阻模式硬件触发ADC的通道个数设置位
// <o> ADTRG_外部引脚ADTRG触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_ADTRG  0


// <o> TIM8SEL_TIM8触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_TIM8SEL 0


// <o> PCA1SEL_PCA1触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_PCA1SEL 0


// <o> PCA0SEL_PCA0触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_PCA0SEL 0


// <o> PWMCMP4_MCM的PWMCMP4触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_PWMCMP4 0


// <o> PWMCMP3_MCM的PWMCMP3触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_PWMCMP3 2


// <o> PWMCMP2_MCM的PWMCMP2触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_PWMCMP2 0


// <o> PWMCMP1_MCM的PWMCMP1触发ADC的通道个数设置位
//    <0=>0
//    <1=>1
//    <2=>2
//    <3=>3
//    <4=>4
//    <5=>5
//    <6=>6
//    <7=>7
//    <8=>8
//    <9=>9
//    <10=>10
//    <11=>11
//    <12=>12
//    <13=>13
//    <14=>14
//    <15=>15
#define     CFG_HARDCHLH_PWMCMP1 0
//</h>
#define CFG_ADC_HARDCHLH_INIT 	(((uint32_t)CFG_HARDCHLH_ADTRG<<28)\
																|(CFG_HARDCHLH_TIM8SEL<<24)\
																|(CFG_HARDCHLH_PCA1SEL<<20)\
																|(CFG_HARDCHLH_PCA0SEL<<16)\
																|(CFG_HARDCHLH_PWMCMP4<<12)\
																|(CFG_HARDCHLH_PWMCMP3<<8)\
																|(CFG_HARDCHLH_PWMCMP2<<4)\
																|CFG_HARDCHLH_PWMCMP1)


																

//<h>ADGAPON_ADC通道GAP控制位
//<i>0x068   b31~16  b15     b14     b13     b12     b11     b10     b9     b8    b7     b6     b5     b4     b3     b2     b1     b0     
//<i>ADGAPON -     GAPEN15 GAPEN14 GAPEN13 GAPEN12 GAPEN11 GAPEN10 GAPEN9 GAPEN8 GAPEN7 GAPEN6 GAPEN5 GAPEN4 GAPEN3 GAPEN2 GAPEN1 GAPEN0 
// <q0.0> GAPEN0_ADC通道0的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.1> GAPEN1_ADC通道1的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.2> GAPEN2_ADC通道2的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.3> GAPEN3_ADC通道3的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.4> GAPEN4_ADC通道4的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.5> GAPEN5_ADC通道5的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.6> GAPEN6_ADC通道6的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.7> GAPEN7_ADC通道7的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.8> GAPEN8_ADC通道8的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.9> GAPEN9_ADC通道9的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.10> GAPEN10_ADC通道10的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.11> GAPEN11_ADC通道11的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.12> GAPEN12_ADC通道12的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.13> GAPEN13_ADC通道13的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.14> GAPEN14_ADC通道14的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
// <q0.15> GAPEN15_ADC通道15的GAP时间使能位
//<i>0: 禁止
//<i>1: 使能
//</h>
#define     CFG_ADC_ADGAPON_INIT 0


#if 0
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x1)||(CFG_ADC_SEQCH2 == 0x1)||(CFG_ADC_SEQCH3 == 0x1)||(CFG_ADC_SEQCH4 == 0x1)\
											||(CFG_ADC_SEQCH5 == 0x1)||(CFG_ADC_SEQCH6 == 0x1)||(CFG_ADC_SEQCH7 == 0x1))\
									&& (CFG_PD8_AFR != 7))
#error "ADC1 AN1(PB8) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x2)||(CFG_ADC_SEQCH2 == 0x2)||(CFG_ADC_SEQCH3 == 0x2)||(CFG_ADC_SEQCH4 == 0x2)\
											||(CFG_ADC_SEQCH5 == 0x2)||(CFG_ADC_SEQCH6 == 0x2)||(CFG_ADC_SEQCH7 == 0x2))\
									&& (CFG_PD9_AFR != 7))
#error "ADC1 AN2(PB9) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x3)||(CFG_ADC_SEQCH2 == 0x3)||(CFG_ADC_SEQCH3 == 0x3)||(CFG_ADC_SEQCH4 == 0x3)\
											||(CFG_ADC_SEQCH5 == 0x3)||(CFG_ADC_SEQCH6 == 0x3)||(CFG_ADC_SEQCH7 == 0x3))\
									&& (CFG_PD10_AFR != 7))
#error "ADC1 AN3(PD10) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x4)||(CFG_ADC_SEQCH2 == 0x4)||(CFG_ADC_SEQCH3 == 0x4)||(CFG_ADC_SEQCH4 == 0x4)\
											||(CFG_ADC_SEQCH5 == 0x4)||(CFG_ADC_SEQCH6 == 0x4)||(CFG_ADC_SEQCH7 == 0x4))\
									&& (CFG_PD11_AFR != 7))
#error "ADC1 AN4(PD11) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x5)||(CFG_ADC_SEQCH2 == 0x5)||(CFG_ADC_SEQCH3 == 0x5)||(CFG_ADC_SEQCH4 == 0x5)\
											||(CFG_ADC_SEQCH5 == 0x5)||(CFG_ADC_SEQCH6 == 0x5)||(CFG_ADC_SEQCH7 == 0x5))\
									&& (CFG_PD12_AFR != 7))
#error "ADC1 AN5(PD12) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x6)||(CFG_ADC_SEQCH2 == 0x6)||(CFG_ADC_SEQCH3 == 0x6)||(CFG_ADC_SEQCH4 == 0x6)\
											||(CFG_ADC_SEQCH5 == 0x6)||(CFG_ADC_SEQCH6 == 0x6)||(CFG_ADC_SEQCH7 == 0x6))\
									&& (CFG_PD13_AFR != 7))
#error "ADC1 AN6(PD13) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0x7)||(CFG_ADC_SEQCH2 == 0x7)||(CFG_ADC_SEQCH3 == 0x7)||(CFG_ADC_SEQCH4 == 0x7)\
											||(CFG_ADC_SEQCH5 == 0x7)||(CFG_ADC_SEQCH6 == 0x7)||(CFG_ADC_SEQCH7 == 0x7))\
									&& (CFG_PD14_AFR != 7))
#error "ADC1 AN7(PD14) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0xB )||(CFG_ADC_SEQCH2 == 0xB)||(CFG_ADC_SEQCH3 == 0xB)||(CFG_ADC_SEQCH4 == 0xB)\
											||(CFG_ADC_SEQCH5 == 0xB)||(CFG_ADC_SEQCH6 == 0xB)||(CFG_ADC_SEQCH7 == 0xB))\
									&& (CFG_PD4_AFR != 7))
#error "ADC1 OP1OUT(PD4) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0xC)||(CFG_ADC_SEQCH2 == 0xC)||(CFG_ADC_SEQCH3 == 0xC)||(CFG_ADC_SEQCH4 == 0xC)\
											||(CFG_ADC_SEQCH5 == 0xC)||(CFG_ADC_SEQCH6 == 0xC)||(CFG_ADC_SEQCH7 == 0xC))\
									&& (CFG_PD1_AFR != 7))
#error "ADC1 OP2OUT(PD1) AF7 function mapping is not enable."
#endif
#if ((CFG_ADC_EN) && (CFG_ADC_EN) \
									&& ((CFG_ADC_SEQCH1 == 0xD)||(CFG_ADC_SEQCH2 == 0xD)||(CFG_ADC_SEQCH3 == 0xD)||(CFG_ADC_SEQCH4 == 0xD)\
											||(CFG_ADC_SEQCH5 == 0xD)||(CFG_ADC_SEQCH6 == 0xD)||(CFG_ADC_SEQCH7 == 0xD))\
									&& (CFG_PC15_AFR != 7))
#error "ADC1 OP3OUT(PC15) AF7 function mapping is not enable."
#endif


#if ((CFG_ADC_EN) && (CFG_ADC_EN) && (CFG_ADC_ADCON1_INIT & (1<<8) == (1<<8)) && ((CFG_PB3_AFR != 7)&&(CFG_PC5_AFR != 7)&&(CFG_PD7_AFR != 7)))
#error "ADTRG1(PB3/PC5/PD7) AF10 function mapping is not enable."
#endif


#if ((CFG_ADC_EN) && (CFG_ADC_EN) && (CFG_ADC_ADCON1_INIT & (2<<8) == (1<<8)) && ((CFG_PB4_AFR != 7)&&(CFG_PC6_AFR != 7)&&(CFG_PD6_AFR != 7)))
#error "ADTRG2(PB4/PC6/PD6) AF10 function mapping is not enable."
#endif


#if ((CFG_ADC_EN) && (CFG_ADC_EN) && (CFG_ADC_ADCON1_INIT & (4<<8) == (1<<8)) && ((CFG_PB5_AFR != 7)&&(CFG_PC7_AFR != 7)&&(CFG_PD5_AFR != 7)))
#error "ADTRG3(PB5/PC7/PD5) AF10 function mapping is not enable."
#endif
#endif


//***********************************************************/
//</e>


//<e>QEI
#define     CFG_QEI_EN          0
//<h>QEICON_QEI控制寄存器
//<i>0x000  b31~12 b11~8 b7    b6    b5    b4     b3    b2   b1~0  
//<i>QEICON -      QTEPS QPDIR QIDXS QSWAP QIDXEN QEIEN QTSR QPMOD 
// <o0.3> QEIEN_QEI功能使能控制位
//    <0=>QEI功能关闭
//    <1=>QEI功能打开，具体工作模式受QPMOD控制
// <o0.0..1> QPMOD_QEI位置计数器计数选择位
//    <0=>x2计数模式，使用索引脉冲INDEx复位位置计数器
//    <1=>x2计数模式，位置计数器在0~QPOSMAx间自动循环计数
//    <2=>x4计数模式，使用索引脉冲INDEx复位位置计数器
//    <3=>x4计数模式，位置计数器在0~QPOSMAx间自动循环计数
// <q0.2> QTSR_QEI定时器的启动位
//    <i>0: 不启动Qtimer
//    <i>1: 启动Qtimer
//<i>此位为当QEIEN为0时，Qtimer是否工作的开启位，当QEIEN为1时，此位控制无效。
// <o0.4> QIDXEN_位置计数器复位使能位
//    <0=>索引脉冲INDEx不能复位位置计数器
//    <1=>索引脉冲INDEx可以复位位置计数器
//<i>仅在QPMOD=00/10时有效
// <o0.5> QSWAP_QEA和QEB输入交换选择位
//    <0=>QEA相与QEB相输入未交换，直接提供给正交解码器
//    <1=>QEA相与QEB相输入作交换后再提供给正交解码器
// <o0.8..11> QTEPS_QEI(QTimer)捕捉事件分频设置位
//    <0=>QCLK/1
//    <1=>QCLK/2
//    <2=>QCLK/4
//    <3=>QCLK/8
//    <4=>QCLK/16
//    <5=>QCLK/32
//    <6=>QCLK/64
//    <7=>QCLK/128
//    <8=>QCLK/256
//    <9=>QCLK/512
//    <10=>QCLK/1024
//    <11=>QCLK/2048
//<i>仅在QEI功能打开时有效
//</h>
#define     CFG_QEI_QEICON_INIT 0


//<h>QFLTCON_QEI输入引脚滤波控制寄存器
//<i>0x004   b31~8 b7      b6~4    b3     b2~0   
//<i>QFLTCON -     QIDXFEN QIDXCPS QABFEN QABCPS 
// <o0.0..2> QABCPS_QEA和QEB引脚滤波时钟分频系数
//    <0=>1/1 PCLK
//    <1=>1/2 PCLK
//    <2=>1/4 PCLK
//    <3=>1/16 PCLK
//    <4=>1/32 PCLK
//    <5=>1/64 PCLK
//    <6=>1/128 PCLK
//    <7=>1/256 PCLK
// <q0.3> QABFEN_QEA和QEB输入引脚滤波使能位
//    <i>0: 禁止QEA和QEB输入引脚的滤波功能
//    <i>1: 使能QEA和QEB输入引脚的滤波功能
// <o0.4..6> QIDXCPS_INDEx引脚滤波时钟分频系数
//    <0=>1/1 PCLK
//    <1=>1/2 PCLK
//    <2=>1/4 PCLK
//    <3=>1/16 PCLK
//    <4=>1/32 PCLK
//    <5=>1/64 PCLK
//    <6=>1/128 PCLK
//    <7=>1/256 PCLK
// <q0.7> QIDXFEN_INDEx输入引脚滤波使能位
//    <i>0: 禁止INDEx输入引脚的滤波功能
//    <i>1: 使能INDEx输入引脚的滤波功能
//</h>
#define     CFG_QEI_QFLTCON_INIT 0
//<h>QPOSMAX_QEI最大计数值寄存器
//<i>0x00C   b31~16 b15~0   
//<i>QPOSMAX -      QPOSMAX 
// <o0.0..15> QPOSMAX_位置计数器的最大计数值寄存器 <0-65535>
//</h>
#define     CFG_QEI_QPOSMAX_INIT 0


//<h>QCNTMIN_QEI计数器在捕捉时最小计数值
//<i>0x018   b31~16 b15~0   
//<i>QCNTMIN -      QCNTMIN 
// <o0.0..15> QCNTMIN_捕捉事件发生的最小QCNT值<0-65535>
//<i>当捕捉事件发生时，QCNT值小于QCNTMIN寄存器的值，则此次捕捉事件不发生
//<i>同时内部的捕捉分频加1，直到捕捉发生到QCNT的值大于QCNTMIN，则把分频和此时QCNT自动锁存到QTMLAT中。 
//</h>
#define     CFG_QEI_QCNTMIN_INIT 0


//<h>QTPR_QEI计数器周期寄存器
//<i>0x01C b31~0 
//<i>QTPR  QTPR  
// <o0.0..31> QTPR_32bit周期寄存器
//</h>
#define     CFG_QEI_QTPR_INIT   0


//<h>QTPSQ_QEI计数器预分频值
//<i>0x020 b31~16 b15~0 
//<i>QTPSQ -      QTPSQ 
// <o0.0..15> QTPSQ_计数器的预分频值 <0-65535>
//</h>
#define     CFG_QEI_QTPSQ_INIT  0


//<h>QEIINT_QEI中断和状态寄存器
//<i>0x024  b31~5 b4   b3      b2    b1    b0    
//<i>QEIINT -     QTIE QTCAPIE QEIIE QCEIE QPEIE 
// <q0.0> QPEIE_编码器输入相位错误中断使能位
//    <i>0: 禁止相位错误中断
//    <i>1: 使能相位错误中断
//<i>QEA/QEB信号同相或反相时视为相位错误
// <q0.1> QCEIE_错误检测中断使能位,INDEx信号复位位置计数器模式下
//    <i>0: 禁止错误检测中断
//    <i>1: 使能错误检测中断
//<i>INDEx信号复位位置计数器模式下，错误检测中断使能位
// <q0.2> QEIIE_QEI功能中断使能位
//    <i>0: 禁止QEI中断
//    <i>1: 使能QEI中断
// <q0.3> QTCAPIE_QTimer捕捉事件中断使能位
//    <i>0: 禁止捕捉事件发生时触发中断
//    <i>1: 允许捕捉事件发生时触发中断
//<i>仅在QEI功能打开时有效
// <q0.4> QTIE_Qtimer溢出中断使能位
//    <i>0: 禁止Qtimer溢出事件发生时触发中断
//    <i>1: 允许Qtimer溢出事件发生时触发中断
//</h>


#define     CFG_QEI_QEIINT_INIT 0


#if ((CFG_QEI_QEIINT_INIT & 0x1F) != 0)
	#define CFG_QEI_INT_EN 1
#else
	#define CFG_QEI_INT_EN 0
#endif
//***********************************************************/
//</e>
#if ((CFG_QEI_EN) && (CFG_QEI_QEICON_INIT & (1<<3)) && ((CFG_PB7_AFR != 6)&&(CFG_PC9_AFR != 6)))
#error "QEI QEA(PB7/PC9) AF6 function mapping is not enable."
#endif


#if ((CFG_QEI_EN) && (CFG_QEI_QEICON_INIT & (1<<3)) && ((CFG_PB8_AFR != 6)&&(CFG_PC10_AFR != 6)))
#error "QEI QEB(PB8/PC10) AF6 function mapping is not enable."
#endif


#if ((CFG_QEI_EN) && (CFG_QEI_QEICON_INIT & (1<<3)) && ((CFG_PB9_AFR != 6)&&(CFG_PC11_AFR != 6)))
#error "QEI INDEX(PB9/PC11) AF6 function mapping is not enable."
#endif


//<e>AMOC
#define     CFG_AMOC_EN         1
//<h>CMP0CON_比较器0控制寄存器
//<i>0x000   b31 b30    b29    b28    b27     b26    b25~24  b23~22 b21~16  b15    b14      b13       b12     b11~10 b9~8 b7     b6~4   b3    b2~0  
//<i>CMP0CON -   C0OUT2 C0OUT1 C0OUT0 CMPAUTO TRGPOL PWMTRGS CMPGAP CMP0VRS CMP0EN CMP0VCMP CP0NOUTEN C0OUTEN C0IES  -    C0NCHS C0PCHS C0OUT C0DEB 
// <q0.15> CMP0EN_比较器0使能控制位
//    <i>0: 比较器0关闭
//    <i>1: 比较器0开启
// <o0.0..2> C0DEB_比较器0输出信号滤波时间
//    <0=>无滤波
//    <1=>滤波时间常数为0.5us
//    <2=>滤波时间常数为1us
//    <3=>滤波时间常数为2us
//    <4=>滤波时间常数为4us
//    <5=>滤波时间常数为8us
//    <6=>滤波时间常数为12us
//    <7=>滤波时间常数为16us
//    <i>上述滤波常数时间不是精确值，仅供參考。
//    <i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。
// <o0.4..6> C0PCHS_比较器0同相输入端选择位
//    <0=>选择OP0P0作为比较器0同相输入端
//    <1=>选择OP0P1作为比较器0的同相输入端
//    <2=>选择OP0P2作为比较器0的同相输入端
//    <4=>选择OP1OUT作为比较器0同相输入端
//    <5=>选择OP2OUT作为比较器0同相输入端
//    <6=>选择OP3OUT作为比较器0的同相输入端
// <o0.7> C0NCHS_比较器0反相输入端选择位
//    <0=>选择C0N作为比较器0反相输入端
//    <1=>选择内部参考CMP0VRS作为比较器0反相输入端
// <o0.10..11> C0IES_比较器0中断模式选择位
//    <0=>不触发中断标志
//    <1=>下降沿触发，比较器0输出由高变低时触发中断标志
//    <2=>上升沿触发，比较器0输出由低变高时触发中断标志
//    <3=>双沿触发，比较器0输出由高变低时和由低变高时都触发中断标志
// <o0.12> C0OUTEN_比较器0 I/O输出口使能
//    <0=>不通过比较器0的CP0OUT引脚输出，CP0OUT为普通IO
//    <1=>通过比较器0的CP0OUT引脚输出
//    <i>I/O输出是带滤波功能的，滤波参数为C0DEB[2:0]的设定值
// <q0.13> CP0NOUTEN_当比较器N端为内部基准源时,比较器N端是否输出到CP0N
//    <i>0:不输出
//    <i>1:输出
//    <i>只有在C0NCHS为1时和OP0EN为0时，此位才有效
// <o0.14> CMP0VCMP_比较器0反相端参考电压源Vcmp选择位
//    <0=>VDD
//    <1=>外接Vref


// <o0.16..21> CMP0VRS_比较器0反相端参考电压选择<0-63>
//    <i>(1+CMP0VRS)/ 64 *Vcmp
//    <i>负端电压范围为1/64~64/64
// <o0.22..23> CMPGAP_自动轮流比较间隔
// <0=>比较间隔为32个APB时钟
// <1=>比较间隔为48个APB时钟
// <2=>比较间隔为64个APB时钟
// <3=>比较间隔为80个APB时钟
// <o0.24..25> PWMTRGS_比较器0同步比较控制位
//<0=>连续比较模式，无同步比较功能
//<1=>和PWM0输出同步
//<2=>和PWM1输出同步
//<3=>和PWM2输出同步
// <o0.26> TRGPOL_比较器0同步比较功能控制位
//<0=>仅在PWM输出有效期间比较
//<1=>仅在PWM输出无效期间比较
// <o0.27> CMPAUTO_比较器0自动轮流比较功能使能位
//<0=>关闭自动轮流比较
//<1=>打开自动轮流比较
//<i>该位为0时，比较器2的输入由C0PCHS位段决定；该位为1时，OP0P0~OP0P2均为比较器2的输入
//</h>

#define     CFG_AMOC_CMP0CON_INIT 0


#if ((CFG_AMOC_CMP0CON_INIT & (3<<10)) != 0)
	#define CFG_CMP0_INT_EN 1
#else
	#define CFG_CMP0_INT_EN 0
#endif
//<h>CMP1CON_比较器1控制寄存器
//<i>0x004   b31~27 b26    b25~24  b23~22 b21~16  b15    b14      b13       b12     b11~10 b9~8  b7     b6~4   b3    b2~0  
//<i>CMP1CON -      TRGPOL PWMTRGS -      CMP1VRS CMP1EN CMP1VCMP CP1NOUTEN C1OUTEN C1IES  C1SMT C1NCHS C1PCHS C1OUT C1DEB 
// <q0.15> CMP1EN_比较器1使能控制位
//    <i>0: 比较器1关闭
//    <i>1: 比较器1开启
// <o0.0..2> C1DEB_比较器1输出信号滤波时间
//    <0=>无滤波
//    <1=>滤波时间常数为0.5us
//    <2=>滤波时间常数为1us
//    <3=>滤波时间常数为2us
//    <4=>滤波时间常数为4us
//    <5=>滤波时间常数为8us
//    <6=>滤波时间常数为12us
//    <7=>滤波时间常数为16us
//    <i>上述滤波常数时间不是精确值，仅供參考。
//    <i>滤波器算法说明:用HSI时钟采样滤波器输入。采用数字积分，如果采样结果为高电平，计数器加1，计数器结果超出设定的常数，则滤波器输出1同时计数器置为滤波常数；如果采样结果为低电平，计数器减1，计数器结果小于滤波器常数,则滤波器输出0同时计数器置为0。
// <o0.4..6> C1PCHS_比较器1同相输入端选择位
//    <0=>选择C1P0作为比较器1同相输入端
//    <1=>选择C1P1作为比较器1同相输入端
//    <2=>选择C1P2作为比较器1同相输入端
//    <3=>选择OP0OUT作为比较器1同相输入端
//    <4=>选择OP1OUT作为比较器1同相输入端
//    <5=>选择OP2OUT作为比较器1同相输入端
//    <6=>选择OP3OUT作为比较器1同相输入端
// <o0.7> C1NCHS_比较器1反相输入端选择位
//    <0=>选择C1N作为比较器1反相输入端
//    <1=>选择内部参考CM1VRS作为比较器1反相输入端，CP1N为普通IO
//    <i>如果用到内部VREF需提前100us将基准源打开，即将寄存器[AGCON:VREFEN]位置1
// <o0.8..9> C1SMT_比较器1施密特电压选择位
//    <0=>没有施密特窗口特性
//    <1=>施密特窗口为10mv
//    <2=>施密特窗口为20mv
//    <3=>施密特窗口为50mv
// <o0.10..11> C1IES_比较器1中断模式选择位
//    <0=>不触发中断标志
//    <1=>下降沿触发，比较器1输出由高变低时触发中断标志
//    <2=>上升沿触发，比较器1输出由低变高时触发中断标志
//    <3=>双沿触发，比较器1输出由高变低时和由低变高时都触发中断标志
// <o0.12> C1OUTEN_比较器1I/O输出口使能
//    <0=>不通过比较器1的CP1OUT引脚输出，CP1OUT为普通IO
//    <1=>通过比较器1的CP1OUT引脚输出
//    <i>I/O输出是带滤波功能的，滤波参数为C1DEB[2:0]的设定值
// <o0.13> CP1NOUTEN_当比较器N端为内部基准源时,比较器N端是否输出到CP1N
//    <0=>不输出
//    <1=>输出
//    <i>只有在C1NCHS为1时，此位才有效
// <o0.14> CMP1VCMP_比较器1反相端参考电压源Vcmp选择位
//    <0=>VDD
//    <1=>外接Vref
// <o0.16..21> CMP1VRS_比较器1反相端参考电压选择位<0-63>
//    <i>(1+CMP1VRS)/ 64 *Vcmp
//    <i>负端电压范围为1/64~64/64
//</h>

#define     CFG_AMOC_CMP1CON_INIT 3965650


#if ((CFG_AMOC_CMP1CON_INIT & (3<<10)) != 0)
	#define CFG_CMP1_INT_EN 1
#else
	#define CFG_CMP1_INT_EN 0
#endif
//<h>OPCON_放大器控制寄存器1
//<i>0x00C b31~8 b7     b6~4    b3    b2    b1    b0    
//<i>OPCON -     OP0GEN OP0GSEL OP3EN OP2EN OP1EN OP0EN 
// <q0.0> OP0EN_运算放大器0使能控制位
//    <i>0: 运算放大器0关闭
//    <i>1: 运算放大器0开启
//  <i>IO引脚设置成模拟输入，对应I/O AF寄存器需配置为模拟AF。
//  <i>如果OP0EN开启则OP0必须当做OP用，只有当OP0EN为0时，OP0才能当做比较器用。
// <q0.1> OP1EN_运算放大器1使能控制位
//    <i>0: 运算放大器1关闭
//    <i>1: 运算放大器1开启
//<i>IO引脚设置成模拟输入，对应I/O AF寄存器需配置为模拟AF。
// <q0.2> OP2EN_运算放大器2使能控制位
//    <i>0: 运算放大器2关闭
//    <i>1: 运算放大器2开启
//<i>IO引脚设置成模拟输入，对应I/O AF寄存器需配置为模拟AF。
// <q0.3> OP3EN_运算放大器3使能控制位
//    <i>0: 运算放大器3关闭
//    <i>1: 运算放大器3开启
//<i>IO引脚设置成模拟输入，对应I/O AF寄存器需配置为模拟AF。
// <o0.4..6> OP0GSEL_运算放大器0增益系数选择
//<0=>由内部增益系数确定x1 
//<1=>由内部增益系数确定x4
//<2=>由内部增益系数确定x6
//<3=>由内部增益系数确定x8
//<4=>由内部增益系数确定x12
//<5=>由内部增益系数确定x16
//<6=>由内部增益系数确定x24
//<7=>由内部增益系数确定x32
// <q0.7> OP0GEN_运算放大器0的OP0P0引脚的内部增益使能位
//<i>0: 禁止
//<i>1: 使能
//</h>
#define     CFG_AMOC_OPCON_INIT 14
//</e>


//<e>UART
#define     CFG_UART_EN         0
//***********************************************************/
//<e>UART0
#define     CFG_UART0_EN        0
//       <o>Baudrate
//             <256000=> 256000
//             <115200=> 115200
//             <57600=>  57600
//             <38400=>  38400
//             <19200=>  19200
//             <9600=>   9600
//             <4800=>   4800
//             <2400=>   2400
//             <1200=>   1200
//             <600=>     600
#define     CFG_UART0_BAUDRATE  115200
//<h>ADDR_UART地址配置寄存器
//<i>0x10 b31~16 b15~8 b7~0  
//<i>ADDR -      SMAR  SADDR 
// <o0.0..7> SADDR_UART的硬件地址<0-0xFF>
// <o0.8..15> SMAR_位屏蔽寄存器<0-0xFF>
//<i>决定SADDR的哪些位会被检测
//</h>
#define     CFG_UART0_ADDR_INIT 0
//<h>CR_UART控制寄存器
//<i>0x18 b31~27 b26      b25      b24 b23 b22  b21  b20 b19 b18 b17 b16   b15 b14~13 b12~11 b10 b9 b8    b7   b6    b5   b4  b3  b2    b1     b0   
//<i>CR   -      UATXFIFO UARXFIFO -   FER TNEG RNEG -   -   TEN REN LINEN SBK SM     MULTIE PS  -  SMOD0 LBDL LBDIE TCIE TIE RIE SMOD2 SBRTEN STOP 
// <o0.13..14> SM_UART串行方式控制位
//    <0=>方式0，同步方式，固定波特率
//    <1=>方式1，8位异步方式，可变波特率
//    <2=>方式2，9位异步方式，固定波特率
//    <3=>方式3，9位异步方式，可变波特率
// <o0.0> STOP_停止位位数选择位
//     <0=>选择使用1位停止位
//     <1=>选择使用2位停止位
// <o0.1> SBRTEN_UART波特率发生器使能控制位
//    <0=>禁用波特率发生器
//    <1=>使能波特率发生器
// <o0.2> SMOD2_UART方式2波特率控制位
//    <0=>在方式2中，波特率为PCLK1时钟的1/256
//    <1=>在方式2中，波特率为PCLK1时钟的1/128
// <q0.3> RIE_单字节接收中断使能位
//    <i>0: 禁止接收中断标志位RI触发中断
//    <i>1: 允许接收中断标志位RI触发中断
// <q0.4> TIE_单字节传送中断使能位
//    <i>0: 禁止传输中断标志位TI触发中断
//    <i>1: 允许传输中断标志位TI触发中断 
// <q0.5> TCIE_全部数据发送完成中断使能位
//    <i>0: 禁止数据发送完成标志位TC触发中断功能
//    <i>1: 允许数据发送完成标志位TC触发中断功能
// <o0.8> SMOD0_UART方式0波特率控制位
//    <0=>在方式0中，波特率为PCLK1时钟的1/48
//    <1=>在方式0中，波特率为PCLK1时钟的1/12
// <o0.10> PS_奇偶校验选择位
//  <0=>奇校验
//  <1=>偶校验
// <o0.11..12> MULTIE_第九位功能选择位
//  <0=>软件自定义
//  <1=>多机通讯标志位
//  <2=>奇偶校验位
// <q0.17> REN_UART接收功能使能位
//    <i>0:禁用接收功能
//    <i>1:使能接收功能
// <q0.18> TEN_UART发送功能使能位
//    <i>0:禁用发送功能
//    <i>1:使能发送功能
// <o0.21> RNEG_UART接收极性控制位
//    <0=>接收数据不取反
//    <1=>接收数据取反
// <o0.22> TNEG_UART发送极性控制位
//    <0=>发送数据不取反
//    <1=>发送数据取反
// <q0.23> FER_帧错误接收允许位
//    <i>0: 禁止停止位确认检验，任何停止位都会置位RI
//    <i>1: 允许停止位确认检验，只有有效的停止位(1)才能置位RI
// <e0.16> LIN模式
//    <i>0: 禁止LIN模式
//    <i>1: 使能LIN模式
// <o0.15> SBK_LIN同步间隔使能位
//    <0=>不发送同步间隔
//    <1=>发送同步间隔，发送完成后自动清零
// <q0.6> LBDIE_LIN打断分隔符中断使能位
//    <i>0: 禁止LIN打断分隔符中断功能
//    <i>1: 允许LIN打断分隔符中断功能
// <o0.7> LBDL_同步间隔检测阈值长度
//  <0=>低电平长度大于10BIT低电平
//  <1=>低电平长度大于11BIT低电平
//</e>
//<h>FIFO
// <o0.24> UARXMODE_UART Rx FIFO MODE选择位
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
// <o0.25> UARXFIFO_UART Rx FIFO功能开关
//    <0=>标准UART 
//    <1=>带Rx FIFO的UART
// <o0.26> UATXFIFO_UART Tx FIFO功能开关
//    <0=>标准UART 
//    <1=>带Tx FIFO的UART
//</h>
//</h>
#define     CFG_UART0_CR_INIT   401410


#if ((CFG_UART0_CR_INIT & (0xF<<3)) != 0)
	#define CFG_UART0_INT_EN 1
#else
	#define CFG_UART0_INT_EN 0
#endif


#define CFG_UART0_CLK		(SYS_CLK/APB_F)
#if ((CFG_UART0_CR_INIT & 0x2000) == 0x2000)
#define CFG_UART0_SBRT_VALUE 	(CFG_UART0_CLK/16/CFG_UART0_BAUDRATE-1)
#define CFG_UART0_BFINE_VALUE 	(CFG_UART0_CLK/CFG_UART0_BAUDRATE - 16*CFG_UART0_SBRT_VALUE)
#define CFG_UART0_BRT_INIT	(CFG_UART0_SBRT_VALUE | (CFG_UART0_BFINE_VALUE<<16))
#else
#define CFG_UART0_BRT_INIT	0
#endif


//</e>


#if ((CFG_UART_EN) && (CFG_UART0_EN) && (CFG_UART0_CR_INIT & (1<<17)) && ((CFG_PA11_AFR != 4)&&(CFG_PA7_AFR != 4)))
#warning "UART0 RXD0(PA11/PA7) AF4 function mapping is not enable."
#endif


#if ((CFG_UART_EN) && (CFG_UART0_EN) && (CFG_UART0_CR_INIT & (1<<18)) && ((CFG_PA12_AFR != 4)&&(CFG_PA8_AFR != 4)))
#warning "UART0 TXD0(PA12/PA8) AF4 function mapping is not enable."
#endif


//***********************************************************/
//<e>UART1
#define     CFG_UART1_EN        1
//       <o>Baudrate
//             <256000=> 256000
//             <115200=> 115200
//             <57600=>  57600
//             <38400=>  38400
//             <19200=>  19200
//             <9600=>   9600
//             <4800=>   4800
//             <2400=>   2400
//             <1200=>   1200
//             <600=>     600     
#define     CFG_UART1_BAUDRATE  115200


//<h>ADDR_UART地址配置寄存器
//<i>0x10 b31~16 b15~8 b7~0  
//<i>ADDR -      SMAR  SADDR 
// <o0.0..7> SADDR_UART的硬件地址<0-0xFF>
// <o0.8..15> SMAR_位屏蔽寄存器<0-0xFF>
//<i>决定SADDR的哪些位会被检测
//</h>
#define     CFG_UART1_ADDR_INIT 0
//<h>CR_UART控制寄存器
//<i>0x18 b31~27 b26      b25      b24 b23 b22  b21  b20 b19 b18 b17 b16   b15 b14~13 b12~11 b10 b9 b8    b7   b6    b5   b4  b3  b2    b1     b0   
//<i>CR   -      UATXFIFO UARXFIFO -   FER TNEG RNEG -   -   TEN REN LINEN SBK SM     MULTIE PS  -  SMOD0 LBDL LBDIE TCIE TIE RIE SMOD2 SBRTEN STOP 
// <o0.13..14> SM_UART串行方式控制位
//    <0=>方式0，同步方式，固定波特率
//    <1=>方式1，8位异步方式，可变波特率
//    <2=>方式2，9位异步方式，固定波特率
//    <3=>方式3，9位异步方式，可变波特率
// <o0.0> STOP_停止位位数选择位
//     <0=>选择使用1位停止位
//     <1=>选择使用2位停止位
// <o0.1> SBRTEN_UART波特率发生器使能控制位
//    <0=>禁用波特率发生器
//    <1=>使能波特率发生器
// <o0.2> SMOD2_UART方式2波特率控制位
//    <0=>在方式2中，波特率为PCLK1时钟的1/256
//    <1=>在方式2中，波特率为PCLK1时钟的1/128
// <q0.3> RIE_单字节接收中断使能位
//    <i>0: 禁止接收中断标志位RI触发中断
//    <i>1: 允许接收中断标志位RI触发中断
// <q0.4> TIE_单字节传送中断使能位
//    <i>0: 禁止传输中断标志位TI触发中断
//    <i>1: 允许传输中断标志位TI触发中断 
// <q0.5> TCIE_全部数据发送完成中断使能位
//    <i>0: 禁止数据发送完成标志位TC触发中断功能
//    <i>1: 允许数据发送完成标志位TC触发中断功能
// <o0.8> SMOD0_UART方式0波特率控制位
//    <0=>在方式0中，波特率为PCLK1时钟的1/48
//    <1=>在方式0中，波特率为PCLK1时钟的1/12
// <o0.10> PS_奇偶校验选择位
//  <0=>奇校验
//  <1=>偶校验
// <o0.11..12> MULTIE_第九位功能选择位
//  <0=>软件自定义
//  <1=>多机通讯标志位
//  <2=>奇偶校验位
// <q0.17> REN_UART接收功能使能位
//    <i>0:禁用接收功能
//    <i>1:使能接收功能
// <q0.18> TEN_UART发送功能使能位
//    <i>0:禁用发送功能
//    <i>1:使能发送功能
// <o0.21> RNEG_UART接收极性控制位
//    <0=>接收数据不取反
//    <1=>接收数据取反
// <o0.22> TNEG_UART发送极性控制位
//    <0=>发送数据不取反
//    <1=>发送数据取反
// <q0.23> FER_帧错误接收允许位
//    <i>0: 禁止停止位确认检验，任何停止位都会置位RI
//    <i>1: 允许停止位确认检验，只有有效的停止位(1)才能置位RI
// <e0.16> LIN模式
//    <i>0: 禁止LIN模式
//    <i>1: 使能LIN模式
// <o0.15> SBK_LIN同步间隔使能位
//    <0=>不发送同步间隔
//    <1=>发送同步间隔，发送完成后自动清零
// <q0.6> LBDIE_LIN打断分隔符中断使能位
//    <i>0: 禁止LIN打断分隔符中断功能
//    <i>1: 允许LIN打断分隔符中断功能
// <o0.7> LBDL_同步间隔检测阈值长度
//  <0=>低电平长度大于10BIT低电平
//  <1=>低电平长度大于11BIT低电平
//</e>
//<h>FIFO
// <o0.24> UARXMODE_UART Rx FIFO MODE选择位
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
// <o0.25> UARXFIFO_UART Rx FIFO功能开关
//    <0=>标准UART 
//    <1=>带Rx FIFO的UART
// <o0.26> UATXFIFO_UART Tx FIFO功能开关
//    <0=>标准UART 
//    <1=>带Tx FIFO的UART
//</h>
//</h>
#define     CFG_UART1_CR_INIT   101064706


#if ((CFG_UART1_CR_INIT & (0xF<<3)) != 0)
	#define CFG_UART1_INT_EN 1
#else
	#define CFG_UART1_INT_EN 0
#endif


#define CFG_UART1_CLK		(SYS_CLK/APB_F)
#if ((CFG_UART1_CR_INIT & 0x2000) == 0x2000)
#define CFG_UART1_SBRT_VALUE 	(CFG_UART1_CLK/16/CFG_UART1_BAUDRATE-1)
#define CFG_UART1_BFINE_VALUE 	(CFG_UART1_CLK/CFG_UART1_BAUDRATE - 16*CFG_UART1_SBRT_VALUE)
#define CFG_UART1_BRT_INIT	(CFG_UART1_SBRT_VALUE | (CFG_UART1_BFINE_VALUE<<16))
#else
#define CFG_UART1_BRT_INIT	0
#endif
//</e>


#if ((CFG_UART_EN) && (CFG_UART1_EN)&& (CFG_UART1_CR_INIT & (1<<17)) && ((CFG_PA13_AFR != 4)&&(CFG_PC1_AFR != 4)))
#warning "UART1 RXD1(PA13/PC1) AF4 function mapping is not enable."
#endif


#if ((CFG_UART_EN) && (CFG_UART1_EN)&& (CFG_UART1_CR_INIT & (1<<18)) && ((CFG_PA14_AFR != 4)&&(CFG_PC0_AFR != 4)))
#warning "UART1 TXD1(PA14/PC0) AF4 function mapping is not enable."
#endif


//***********************************************************/
//<e>UART2
#define     CFG_UART2_EN        0
//       <o>Baudrate
//             <256000=> 256000
//             <115200=> 115200
//             <57600=>  57600
//             <38400=>  38400
//             <19200=>  19200
//             <9600=>   9600
//             <4800=>   4800
//             <2400=>   2400
//             <1200=>   1200
//             <600=>     600     
#define     CFG_UART2_BAUDRATE  115200


//<h>ADDR_UART地址配置寄存器
//<i>0x10 b31~16 b15~8 b7~0  
//<i>ADDR -      SMAR  SADDR 
// <o0.0..7> SADDR_UART的硬件地址<0-0xFF>
// <o0.8..15> SMAR_位屏蔽寄存器<0-0xFF>
//<i>决定SADDR的哪些位会被检测
//</h>
#define     CFG_UART2_ADDR_INIT 0
//<h>CR_UART控制寄存器
//<i>0x18 b31~27 b26      b25      b24 b23 b22  b21  b20 b19 b18 b17 b16   b15 b14~13 b12~11 b10 b9 b8    b7   b6    b5   b4  b3  b2    b1     b0   
//<i>CR   -      UATXFIFO UARXFIFO -   FER TNEG RNEG -   -   TEN REN LINEN SBK SM     MULTIE PS  -  SMOD0 LBDL LBDIE TCIE TIE RIE SMOD2 SBRTEN STOP 
// <o0.13..14> SM_UART串行方式控制位
//    <0=>方式0，同步方式，固定波特率
//    <1=>方式1，8位异步方式，可变波特率
//    <2=>方式2，9位异步方式，固定波特率
//    <3=>方式3，9位异步方式，可变波特率
// <o0.0> STOP_停止位位数选择位
//     <0=>选择使用1位停止位
//     <1=>选择使用2位停止位
// <o0.1> SBRTEN_UART波特率发生器使能控制位
//    <0=>禁用波特率发生器
//    <1=>使能波特率发生器
// <o0.2> SMOD2_UART方式2波特率控制位
//    <0=>在方式2中，波特率为PCLK1时钟的1/256
//    <1=>在方式2中，波特率为PCLK1时钟的1/128
// <q0.3> RIE_单字节接收中断使能位
//    <i>0: 禁止接收中断标志位RI触发中断
//    <i>1: 允许接收中断标志位RI触发中断
// <q0.4> TIE_单字节传送中断使能位
//    <i>0: 禁止传输中断标志位TI触发中断
//    <i>1: 允许传输中断标志位TI触发中断 
// <q0.5> TCIE_全部数据发送完成中断使能位
//    <i>0: 禁止数据发送完成标志位TC触发中断功能
//    <i>1: 允许数据发送完成标志位TC触发中断功能
// <o0.8> SMOD0_UART方式0波特率控制位
//    <0=>在方式0中，波特率为PCLK1时钟的1/48
//    <1=>在方式0中，波特率为PCLK1时钟的1/12
// <o0.10> PS_奇偶校验选择位
//  <0=>奇校验
//  <1=>偶校验
// <o0.11..12> MULTIE_第九位功能选择位
//  <0=>软件自定义
//  <1=>多机通讯标志位
//  <2=>奇偶校验位
// <q0.17> REN_UART接收功能使能位
//    <i>0:禁用接收功能
//    <i>1:使能接收功能
// <q0.18> TEN_UART发送功能使能位
//    <i>0:禁用发送功能
//    <i>1:使能发送功能
// <o0.21> RNEG_UART接收极性控制位
//    <0=>接收数据不取反
//    <1=>接收数据取反
// <o0.22> TNEG_UART发送极性控制位
//    <0=>发送数据不取反
//    <1=>发送数据取反
// <q0.23> FER_帧错误接收允许位
//    <i>0: 禁止停止位确认检验，任何停止位都会置位RI
//    <i>1: 允许停止位确认检验，只有有效的停止位(1)才能置位RI
// <e0.16> LIN模式
//    <i>0: 禁止LIN模式
//    <i>1: 使能LIN模式
// <o0.15> SBK_LIN同步间隔使能位
//    <0=>不发送同步间隔
//    <1=>发送同步间隔，发送完成后自动清零
// <q0.6> LBDIE_LIN打断分隔符中断使能位
//    <i>0: 禁止LIN打断分隔符中断功能
//    <i>1: 允许LIN打断分隔符中断功能
// <o0.7> LBDL_同步间隔检测阈值长度
//  <0=>低电平长度大于10BIT低电平
//  <1=>低电平长度大于11BIT低电平
//</e>
//<h>FIFO
// <o0.24> UARXMODE_UART Rx FIFO MODE选择位
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
// <o0.25> UARXFIFO_UART Rx FIFO功能开关
//    <0=>标准UART 
//    <1=>带Rx FIFO的UART
// <o0.26> UATXFIFO_UART Tx FIFO功能开关
//    <0=>标准UART 
//    <1=>带Tx FIFO的UART
//</h>
//</h>
#define     CFG_UART2_CR_INIT   0
#if ((CFG_UART2_CR_INIT & (0xF<<3)) != 0)
	#define CFG_UART2_INT_EN 1
#else
	#define CFG_UART2_INT_EN 0
#endif


#define CFG_UART2_CLK		(SYS_CLK/APB_F)
#if ((CFG_UART2_CR_INIT & 0x2000) == 0x2000)
#define CFG_UART2_SBRT_VALUE 	(CFG_UART2_CLK/16/CFG_UART2_BAUDRATE-1)
#define CFG_UART2_BFINE_VALUE 	(CFG_UART2_CLK/CFG_UART2_BAUDRATE - 16*CFG_UART2_SBRT_VALUE)
#define CFG_UART2_BRT_INIT	(CFG_UART2_SBRT_VALUE | (CFG_UART2_BFINE_VALUE<<16))
#else
#define CFG_UART2_BRT_INIT	0
#endif
//</e>
#if ((CFG_UART_EN) && (CFG_UART2_EN)&& (CFG_UART2_CR_INIT & (1<<17)) && ((CFG_PA0_AFR != 4)&&(CFG_PA6_AFR != 4)))
#warning "UART2 RXD2(PA0/PA6) AF4 function mapping is not enable."
#endif


#if ((CFG_UART_EN) && (CFG_UART2_EN)&& (CFG_UART2_CR_INIT & (1<<18)) && ((CFG_PA2_AFR != 4)&&(CFG_PA9_AFR != 4)))
#warning "UART2 TXD2(PA2/PA9) AF4 function mapping is not enable."
#endif
//***********************************************************/
//</e>


//<e>SPI
#define     CFG_SPI_EN          0
//<i>CR_SPI控制寄存器
//<i>0x00C b31~19 b18    b17~16 b15   b14   b13 b12 b11   b10   b9 b8  b7   b6   b5   b4    b3~0 
//<i>CR    -      FIFOEN SPDATL SPSFF SPIEN -   -   SPTIE SPRIE -  DIR MSTR CPHA CPOL SSDIS SPR 
// <q0.14> SPIEN_SPI使能位
// <o0.7> MSTR_SPI主从设备配置位
//     <0=>配置SPI为从设备
//     <1=>配置SPI为主设备
// <o0.0..3> SPR_时钟分频控制位
//    <0=>PCLK1 /2
//    <1=>PCLK1 /4
//    <2=>PCLK1 /8
//    <3=>PCLK1 /16
//    <4=>PCLK1 /32
//    <5=>PCLK1 /64
//    <6=>PCLK1 /128
//    <7=>PCLK1 /256
//    <8=>PCLK1 /512
//    <9=>PCLK1 /1024
//    其他:保留
// <o0.4> SSDIS_NSS引脚控制位
//    <0=>在主/从模式下，打开NSS引脚
//    <1=>在主/从模式下，关闭NSS引脚，将不会产生MODF中断请求
//    <i>在从模式下，如果CPHA=0，该位不起作用
// <o0.5> CPOL_时钟极性控制位
//    <0=>在IDLE状态下CK处于低电平
//    <1=>在IDLE状态下CK处于高电平
// <o0.6> CPHA_时钟相位控制位
//     <0=>CK周期的第一沿采集数据
//     <1=>CK周期的第二沿采集数据
// <o0.8> DIR_数据传送方向选择位
//     <0=>MSB优先发送
//     <1=>LSB优先发送
// <q0.10> SPRIE_SPI的接收中断标志使能位
//    <i>0: 禁止接收中断标志位SPRI触发中断
//    <i>1: 允许接收中断标志位SPRI触发中断
// <q0.11> SPTIE_SPI的传送中断标志使能位
//    <i>0: 禁止传送中断标志位SPTI触发中断
//    <i>1: 允许传送中断标志位SPTI触发中断
// <o0.15> SPSFF_从机快速发送模式控制位
//  <0=>普通模式
//  <1=>快速模式
//<i>CPHA=0时有效
//<i>普通模式下，从机的SS引脚在每次传送完一个数据（8位或16位）后必须被拉高，发送下一个数据前必须从新拉低SS以载入数据到移位寄存器
//<i>快速模式下，从机发送的第一个数据需要用SS的下降沿来触发，第二个数据则利用上个数据最后一个CLK来加载到移位寄存器（注，若发送缓存内没有数据则不会加载）
// <o0.16..17> SPDATL_数据字长度选择位
//     <0=>每次发送8bit数据
//     <1=>每次发送16bit数据 
//     <2=>每次发送32bit数据
// <o0.18> FIFOEN_SPI Rx FIFO功能开关
//    <0=>标准SPI
//    <1=>带FIFO的SPI
//    <i>SPI FIFO总是Tx/Rx成对出现，只需一个使能开关


#define     CFG_SPI_CR_INIT     0


#if ((CFG_SPI_CR_INIT & (3<<10)) != 0)
	#define CFG_SPI_INT_EN 1
#else
	#define CFG_SPI_INT_EN 0
#endif


 
#if ((CFG_SPI_EN) && (CFG_SPI_EN) && ((CFG_PA6_AFR != 5)&&(CFG_PA10_AFR != 5)&&(CFG_PB13_AFR != 5)))
#warning "SPI SCK(PA6/PA10/PB13) AF5 function mapping is not enable."
#endif
#if ((CFG_SPI_EN) && (CFG_SPI_EN) && ((CFG_PA5_AFR != 5)&&(CFG_PB12_AFR != 5)))
#warning "SPI MOSI(PA5/PB12) AF5 function mapping is not enable."
#endif
#if ((CFG_SPI_EN) && (CFG_SPI_EN) && ((CFG_PA4_AFR != 5)&&(CFG_PB11_AFR != 5)))
#warning "SPI MISO(PA4/PB11) AF5 function mapping is not enable."
#endif
//***********************************************************/
//</e>


//<e>TWI
#define     CFG_TWI_EN          0


//<h>CR_TWI控制寄存器
//<i>0x018 b31~16 b15   b14~11 b10    b9   b8    b7~6 b5~4 b3 b2  b1  b0 
//<i>CR    -      TWIEN -      TWINTE ETOT EFREE CNT  CR   -  STA STO AA 
// <o0.15> TWIEN_TWI使能位
//    <0=>关闭TWI
//    <1=>使能TWI
// <q0.10> TWINTE_TWI的发送接收中断标志使能位
//    <i>0: 禁止TWI中断标志位TWINT触发中断
//    <i>1: 允许TWI中断标志位TWINT触发中断
// <q0.9> ETOT_总线超时标志使能位
//    <i>0: 禁止TWI总线超时产生TOUT标志
//    <i>1: 允许TWI总线超时产生TOUT标志
// <q0.8> EFREE_SCL高电平超时标志使能位
//    <i>0: 禁止SCL高电平超时产生TFREE标志
//    <i>1: 允许SCL高电平超时产生TFREE标志
// <o0.6..7> CNT_总线超时计数控制位
//    <0=>N=25000
//    <1=>N=50000
//    <2=>N=100000
//    <3=>N=200000
//    <i>N值在总线超时功能中使用
// <o0.4..5> CR_TWI分频系数
//    <0=>64
//    <1=>16
//    <2=>4
//    <3=>1
// <o0.2> STA_起始位
//    <0=>不发送起始条件
//    <1=>当总线空闲时发送起始条件
//<i>当STA=1时发送起始条件并进入主模式，如果已经在主模式，则发送重复起始条件
//<i>当STA和STO都置位时，如果处于主模式，将向总线发送一个停止条件，然后发送一个起始条件。如果接口处于从模式，则产生一个内部停止条件，但不发送到总线上
// <o0.0> AA_声明应答标志位
//    <0=>回复“不应答”信号（SDA高电平）
//    <1=>回复“应答”信号（SDA低电平） 
//</h>
#define     CFG_TWI_CR_INIT     4


//<h>ADDR_TWI地址配置寄存器
//<i>0x014 b31~24 b23~17 b16~8 b7~1 b0 
//<i>ADDR  -      TWIAMR -     ADDR GC 
// <q0.0> GC_通用地址使能位
//    <i>0: 禁止响应通用地址
//    <i>1: 允许响应通用地址
// <o0.1..7> ADDR_TWI地址配置位<0-0x7F>
// <o0.17..23> TWIAMR_TWI地址屏蔽位<0-0x7F>
//<i>TWIAMR的每一位可屏蔽TWIADR地址寄存器中相应的地址位。如果屏蔽位置1，地址匹配逻辑忽略输入的地址位与TWIADR中的相应地址位的比较结果；如果屏蔽位置0，不忽略相应位的比较结果
//</h>
#define     CFG_TWI_ADDR_INIT   0


//<h>BRT_TWI比特率配置寄存器
//<i>0x00C b31~8 b7~0 
//<i>BRT   -     BRT  
// <o0.0..7> BRT_TWI的比特率配置位<0-255>
//</h>
#define     CFG_TWI_BRT_INIT    0


//<h>HOC_TWI高电平超时检测配置寄存器
//<i>0x008 b31~8 b7~0 
//<i>HOC   -     HOC  
// <o0.0..7> HOC_TWI的SCL总线高电平超时检测配置位<0-255>
//</h>
#define     CFG_TWI_HOC_INIT    255
#if ((CFG_TWI_CR_INIT & (1<<10)) != 0)
	#define CFG_TWI_INT_EN 1
#else
	#define CFG_TWI_INT_EN 0
#endif
//</e>
#if ((CFG_TWI_EN) && ((CFG_PA0_AFR != 5)&&(CFG_PA14_AFR != 5)))
#warning "TWI SCL(PA0/PA14) AF5 function mapping is not enable."
#endif


#if ((CFG_TWI_EN) && ((CFG_PA2_AFR != 5)&&(CFG_PA13_AFR != 5)))
#warning "TWI SDA(PA2/PA13) AF5 function mapping is not enable."
#endif


//<e>CAN
#define     CFG_CAN_EN          0


//<h>CGCR_CAN全局配置寄存器
//<i>0x200 b31~12 b11 b10    b9       b8        b7     b6 b5   b4     b3       b2  b1  b0    
//<i>CGCR  -      EIT DIAGEN INTERNAL LOOP-BACK IGNACK LO DDIR TSTPEN BUFFLOCK CTX CRX CANEN 
// <o0.0> CANEN_CAN模块使能允许位
//    <0=>CAN模块失能
//    <1=>CAN模块使能
// <o0.1> CRX_接收电平配置
//    <0=>显性电平为0，隐性电平为1
//    <1=>显性电平为1，隐性电平为0
// <o0.2> CTX_发送电平配置
//    <0=>显性电平为0，隐性电平为1
//    <1=>显性电平为1，隐性电平为0
// <o0.3> BUFFLOCK_缓存锁定位
//    <0=>禁止缓冲区锁定功能
//    <1=>允许缓冲区锁定功能
// <o0.4> TSTPEN_时间同步使能
//    <0=>时间同步失能
//    <1=>时间同步使能
// <o0.5> DDIR_数据存储位置
//    <0=>先接收到的存储在高位地址，后接收到的存储在低位地址
//    <1=>先接收到的存储在低位地址，后接收到的存储在高位地址
// <o0.6> LO_监听模式控制
//    <0=>允许接收/发送数据
//    <1=>只允许接收数据，不发送消息或应答
// <q0.7> IGNACK_忽略ACK位
//    <i>0:正常模式
//    <i>1:发送数据后忽略ACK位
// <q0.8> LOOPBACK_回环模式
//    <i>0:正常模式
//    <i>1:回环模式使能
// <q0.9> INTERNAL_内部模式
//    <i>0:正常模式
//    <i>1:内部模式使能
// <q0.10> DIAGEN_诊断功能使能位
//    <i>0:正常模式
//    <i>1:诊断功能使能
// <o0.11> EIT_错误中断类型
//    <0=>每个总线错误EIPND位都置起
//    <1=>只有当错误状态改变时EIPND才置起
//</h>

#define     CFG_CAN0_CGCR_INIT  1
//<h>CTIM_CAN时序寄存器
//<i>0x204 b31~16 b15~9 b8~7 b6~3  b2~0  
//<i>CTIM  -      PSC   SJW  TSEG1 TSEG2 
// <o0.0..2> TSEG2_相位2
//    <0=>1tq
//    <1=>2tq
//    <2=>3tq
//    <3=>4tq
//    <4=>5tq
//    <5=>6tq
//    <6=>7tq
//    <7=>8tq
// <o0.3..6> TSEG1_相位1
//    <0=>不推荐
//    <1=>2tq
//    <2=>3tq
//    <3=>4tq
//    <4=>5tq
//    <5=>6tq
//    <6=>7tq
//    <7=>8tq
//    <8=>9tq
//    <9=>10tq
//    <10=>11tq
//    <11=>12tq
//    <12=>13tq
//    <13=>14tq
//    <14=>15tq
//    <15=>16tq
// <o0.7..8> SJW_同步跳转宽度
//    <0=>1tq
//    <1=>2tq
//    <2=>3tq
//    <3=>4tq
// <o0.9..15> PSC_预分频设置<0-127>
//<i>实际预分频值 = 设置值 + 2，最小预分频为2分频，最大预分频为128分频
//</h>
#define     CFG_CAN0_CTIM_INIT  17408
//<h>GMSKX_CAN全局屏蔽寄存器
//<i>0x208 b31~16 b15~1 b0   
//<i>GMSKX -      GM    XRTR 
// <q0.0> XRTR_扩展帧远程请求位
//  <i>0: 禁止
//  <i>1: 使能
// <o0.1..15> XGM_ID全局屏蔽位XGM bit14~0 <0-0x7FFF>
//</h>

#define     CFG_CAN0_GMSKX_INIT 32766
//<h>GMSKB_CAN全局屏蔽寄存器
//<i>0x20C b31~16 b15~5 b4  b3  b2~0 
//<i>GMSKB -      GME   RTR IDE GM   
// <o0.0..2> XGM_扩展帧ID全局屏蔽位XGM bit17~15<0-0x7>
// <o0.3> IDE_扩展帧指示位
// <o0.4> RTRSRR_远程帧指示位
// <o0.5..15> GMXGM_扩展帧ID位 bit28-18 <0-0x7FF>
//</h>

#define     CFG_CAN0_GMSKB_INIT 65031
//<h>BMSKX_CAN基本屏蔽寄存器
//<i>0x210 b31~16 b15~1 b0   
//<i>BMSKX -      BM    XRTR 
// <q0.0> XRTR_扩展帧远程请求位
//  <i>0: 禁止
//  <i>1: 使能
// <o0.1..15> XBM_扩展帧ID屏蔽位 bit14~0 <0-0x7FFF>
//</h>

#define     CFG_CAN0_BMSKX_INIT 32767
//<h>BMSKB_CAN基本屏蔽寄存器
//<i>0x214 b31~16 b15~5 b4  b3  b2~0 
//<i>BMSKB -      BME   RTR IDE BM   
// <o0.0..2> XBM_基本ID全局屏蔽位BM bit17~15<0-0x7>
// <o0.3> IDE_扩展帧指示位
// <o0.4> RTRSRR_远程帧指示位
// <o0.5..15> BMXBM_扩展帧ID位bit28-18 <0-0x7FF>
//</h>

#define     CFG_CAN0_BMSKB_INIT 65031
//<h>CIEN_CAN中断使能寄存器
//<i>0x218 b31~16 b15  b14   b13   b12   b11   b10   b9   b8   b7   b6   b5   b4   b3   b2   b1   b0   
//<i>CIEN  -      EIEN IEN14 IEN13 IEN12 IEN11 IEN10 IEN9 IEN8 IEN7 IEN6 IEN5 IEN4 IEN3 IEN2 IEN1 IEN0 
// <o0.15> EIEN_错误中断使能位
//    <0=>禁止错误中断
//    <1=>允许错误中断，且当TEC或REC有变化时会产生一个错误中断
// <q0.0> IEN0_缓存0中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.1> IEN1_缓存1中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.2> IEN2_缓存2中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.3> IEN3_缓存3中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.4> IEN4_缓存4中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.5> IEN5_缓存5中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.6> IEN6_缓存6中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.7> IEN7_缓存7中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.8> IEN8_缓存8中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.9> IEN9_缓存9中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.10> IEN10_缓存10中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.11> IEN11_缓存11中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.12> IEN12_缓存12中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.13> IEN13_缓存13中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
// <q0.14> IEN14_缓存14中断使能位
//    <i>0:缓存x中断失能
//    <i>1:缓存x中断使能
//</h>

#define     CFG_CAN0_CIEN_INIT  0


#if (CFG_CAN0_CIEN_INIT != 0)
	#define CFG_CAN_INT_EN 1
#else
	#define CFG_CAN_INT_EN 0
#endif
//<h>CICEN_CAN中断码使能寄存器
//<i>0x224 b31~16 b15   b14    b13    b12    b11    b10    b9    b8    b7    b6    b5    b4    b3    b2    b1    b0    
//<i>CICEN -      EICEN ICEN14 ICEN13 ICEN12 ICEN11 ICEN10 ICEN9 ICEN8 ICEN7 ICEN6 ICEN5 ICEN4 ICEN3 ICEN2 ICEN1 ICEN0 
// <q0.15> EICEN_错误中断码使能位
//    <i>0=错误中断挂起不显示在中断码寄存器（CSTPND）中
//    <i>1=错误中断挂起显示在中断码寄存器（CSTPND）中
// <q0.0> ICEN0_缓冲区0中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.1> ICEN1_缓冲区1中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.2> ICEN2_缓冲区2中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.3> ICEN3_缓冲区3中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.4> ICEN4_缓冲区4中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.5> ICEN5_缓冲区5中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.6> ICEN6_缓冲区6中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.7> ICEN7_缓冲区7中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.8> ICEN8_缓冲区8中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.9> ICEN9_缓冲区9中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.10> ICEN10_缓冲区10中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.11> ICEN11_缓冲区11中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.12> ICEN12_缓冲区12中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.13> ICEN13_缓冲区13中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
// <q0.14> ICEN14_缓冲区14中断码使能位
//    <0=>缓存x中断挂起位没有改变
//    <1=>复位缓存空x挂起位IPND
//</h>
#define     CFG_CAN0_CICEN_INIT 0
//<h>CTMR_CAN定时器寄存器
//<i>0x234 b31~16 b15~0 
//<i>CTMR  -      CTMR  
// <o0.0..15> CTMR_保存定时器的值 <0-65535>
//</h>
#define     CFG_CAN0_CTMR_INIT  0
#if ((CFG_CAN_EN) && ((CFG_PA1_AFR != 6)&&(CFG_PA10_AFR != 6)&&(CFG_PA14_AFR != 6)))
#warning "CAN CAN_TX(PA1/PA10/PA14) AF6 function mapping is not enable."
#endif


#if ((CFG_CAN_EN) && ((CFG_PA3_AFR != 6)&&(CFG_PA13_AFR != 6)&&(CFG_PB14_AFR != 6)))
#warning "CAN CAN_RX(PA3/PA13/PB14) AF6 function mapping is not enable."
#endif
//***********************************************************/
//</e>


//<e>FIFO4L
#define     CFG_FIFO4L_EN       0
//***********************************************************/
//<e>FIFO0
#define     CFG_FIFO0_EN        0
//<i>CR_FIFO控制寄存器
//<i>0x04 b31~20 b19   b18   b17    b16    b15~14 b13~12 b11~10   b9~8     b7~6  b5~4  b3     b2      b1       b0       
//<i>CR   -      TXFEN RXFEN TXFRST RXFRST TXTRIG RXTRIG TXWRBITW RXRDBITW TXMAP RXMAP RXMODE RXOVFIE TXTRIGIE RXTRIGIE 
// <q0.18> RXFEN_Rx FIFO使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.19> TXFEN_Tx FIFO使能位
//    <i>0: 禁止
//    <i>1: 使能
// <o0.3> RXMODE_Rx FIFO MODE选择位
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
//<i>此位只在UART外设下有意义，在SPI外设下无意义
// <o0.4..5> RXMAP_Rx FIFO与外设映射选择
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4级FIFO不支持SPI，8级FIFO支持SPI
// <o0.6..7> TXMAP_Tx FIFO与外设映射选择
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4级FIFO不支持SPI，8级FIFO支持SPI
// <o0.8..9> RXRDBITW_Rx FIFO读出数据的位宽
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.10..11> TXWRBITW_Tx FIFO写入数据的位宽
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.12..13> RXTRIG_Rx FIFO触发点配置
//<0=>Rx FIFO more than 1/4 full
//<1=>Rx FIFO more than 1/2 full
//<2=>Rx FIFO more than 3/4 full
//<3=>Rx FIFO 有一笔数据
// <o0.14..15> TXTRIG_Tx FIFO触发点配置
//<i>The trigger points for Tx FIFO 
//<0=>Tx FIFO less than 1/4 full
//<1=>Tx FIFO less than 1/2 full
//<2=>Tx FIFO less than 3/4 full
//<3=>Tx FIFO empty
// <q0.0> RXTRIGIE_Rx FIFO产生计数触发中断使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.1> TXTRIGIE_Tx FIFO产生计数触发中断使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.2> RXOVFIE_Rx FIFO内数据满冲突中断使能位
//    <i>0: 禁止
//    <i>1: 使能


#define     CFG_FIFO0_CR_INIT   80
#if ((CFG_FIFO0_CR_INIT & 7) != 0)
	#define CFG_FIFO0_INT_EN 1
#else
	#define CFG_FIFO0_INT_EN 0
#endif
//</e>


//***********************************************************/
//<e>FIFO1
#define     CFG_FIFO1_EN        0
//<i>CR_FIFO控制寄存器
//<i>0x04 b31~20 b19   b18   b17    b16    b15~14 b13~12 b11~10   b9~8     b7~6  b5~4  b3     b2      b1       b0       
//<i>CR   -      TXFEN RXFEN TXFRST RXFRST TXTRIG RXTRIG TXWRBITW RXRDBITW TXMAP RXMAP RXMODE RXOVFIE TXTRIGIE RXTRIGIE 
// <q0.18> RXFEN_Rx FIFO使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.19> TXFEN_Tx FIFO使能位
//    <i>0: 禁止
//    <i>1: 使能


// <o0.3> RXMODE_Rx FIFO MODE选择位
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
//<i>此位只在UART外设下有意义，在SPI外设下无意义
// <o0.4..5> RXMAP_Rx FIFO与外设映射选择
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4级FIFO不支持SPI，8级FIFO支持SPI
// <o0.6..7> TXMAP_Tx FIFO与外设映射选择
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4级FIFO不支持SPI，8级FIFO支持SPI
// <o0.8..9> RXRDBITW_Rx FIFO读出数据的位宽
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.10..11> TXWRBITW_Tx FIFO写入数据的位宽
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32bits 
//    <3=>Reserved
// <o0.12..13> RXTRIG_Rx FIFO触发点配置
//<0=>Rx FIFO more than 1/4 full
//<1=>Rx FIFO more than 1/2 full
//<2=>Rx FIFO more than 3/4 full
//<3=>Rx FIFO 有一笔数据
// <o0.14..15> TXTRIG_Tx FIFO触发点配置
//<i>The trigger points for Tx FIFO 
//<0=>Tx FIFO less than 1/4 full
//<1=>Tx FIFO less than 1/2 full
//<2=>Tx FIFO less than 3/4 full
//<3=>Tx FIFO empty
// <q0.0> RXTRIGIE_Rx FIFO产生计数触发中断使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.1> TXTRIGIE_Tx FIFO产生计数触发中断使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.2> RXOVFIE_Rx FIFO内数据满冲突中断使能位
//    <i>0: 禁止
//    <i>1: 使能
#define     CFG_FIFO1_CR_INIT   0
#if ((CFG_FIFO1_CR_INIT & 7) != 0)
	#define CFG_FIFO1_INT_EN 1
#else
	#define CFG_FIFO1_INT_EN 0
#endif
//</e>


//***********************************************************/
//</e>


//<e>FIFO8L
//<e>FIFO2
#define     CFG_FIFO2_EN        0
//<i>CR_FIFO控制寄存器
//<i>0x04 b31~20 b19   b18   b17    b16    b15~14 b13~12 b11~10   b9~8     b7~6  b5~4  b3     b2      b1       b0       
//<i>CR   -      TXFEN RXFEN TXFRST RXFRST TXTRIG RXTRIG TXWRBITW RXRDBITW TXMAP RXMAP RXMODE RXOVFIE TXTRIGIE RXTRIGIE 
// <q0.18> RXFEN_Rx FIFO使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.19> TXFEN_Tx FIFO使能位
//    <i>0: 禁止
//    <i>1: 使能
// <o0.3> RXMODE_Rx FIFO MODE选择位
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
//<i>此位只在UART外设下有意义，在SPI外设下无意义
// <o0.4..5> RXMAP_Rx FIFO与外设映射选择
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>SPI
// <o0.6..7> TXMAP_Tx FIFO与外设映射选择
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>SPI  
//    <i>8级FIFO支持SPI
// <o0.8..9> RXRDBITW_Rx FIFO读出数据的位宽
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.10..11> TXWRBITW_Tx FIFO写入数据的位宽
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32bits 
//    <3=>Reserved
// <o0.12..13> RXTRIG_Rx FIFO触发点配置
//<0=>Rx FIFO more than 1/4 full
//<1=>Rx FIFO more than 1/2 full
//<2=>Rx FIFO more than 3/4 full
//<3=>Rx FIFO 有一笔数据
// <o0.14..15> TXTRIG_Tx FIFO触发点配置
//<i>The trigger points for Tx FIFO 
//<0=>Tx FIFO less than 1/4 full
//<1=>Tx FIFO less than 1/2 full
//<2=>Tx FIFO less than 3/4 full
//<3=>Tx FIFO empty


// <q0.0> RXTRIGIE_Rx FIFO产生计数触发中断使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.1> TXTRIGIE_Tx FIFO产生计数触发中断使能位
//    <i>0: 禁止
//    <i>1: 使能
// <q0.2> RXOVFIE_Rx FIFO内数据满冲突中断使能位
//    <i>0: 禁止
//    <i>1: 使能
//</e>
#define     CFG_FIFO2_CR_INIT   80
#if ((CFG_FIFO2_CR_INIT & 7) != 0)
	#define CFG_FIFO2_INT_EN 1
#else
	#define CFG_FIFO2_INT_EN 0
#endif
//***********************************************************/
//</e>


#define CFG_BOD_INT_EN 0
#define CFG_RCC_INT_EN 0
#define CFG_NVIC_ISER0_INIT ((uint32_t)CFG_WWDT_INT_EN\
													|(CFG_BOD_INT_EN << 1)\
													|(CFG_RCC_INT_EN << 2)\
													|(CFG_EXTI0_INT_EN << 3)\
													|(CFG_EXTI1_INT_EN << 4)\
													|(CFG_EXTI2_INT_EN << 5)\
													|(CFG_EXTI3_INT_EN << 6)\
													|(CFG_MCM_FLT_INT_EN << 7)\
													|(CFG_MCM_PWM_INT_EN << 8)\
													|(CFG_ADC_INT_EN << 9)\
													|(CFG_PCA0_INT_EN << 10)\
													|(CFG_PCA1_INT_EN << 11)\
													|(CFG_PCA0_FLT_INT_EN << 12)\
													|(CFG_PCA1_FLT_INT_EN << 13)\
													|(CFG_CMP0_INT_EN << 14)\
													|(CFG_CMP1_INT_EN << 15)\
													|(CFG_QEI_INT_EN << 16)\
													|(CFG_CAN_INT_EN << 17)\
													|(CFG_TWI_INT_EN << 18)\
													|(CFG_SPI_INT_EN << 19)\
													|(CFG_UART0_INT_EN << 20)\
													|(CFG_UART1_INT_EN << 21)\
													|(CFG_UART2_INT_EN << 22)\
													|(CFG_TIM7_INT_EN << 23)\
													|(CFG_TIM8_INT_EN << 24)\
													|(CFG_EXTI4_7_INT_EN << 25)\
													|(CFG_FIFO0_INT_EN << 26)\
													|(CFG_FIFO1_INT_EN << 27)\
													|(CFG_FIFO2_INT_EN << 28))
													

#define CFG_NVIC_ISER1_INIT 0
													

													

void IPCA_InitCfg(void);        
void WWDT_InitCfg(void);        
void GPIO_InitCfg(void);        
void EXTI_InitCfg(void);        
void MCM_InitCfg(void);        
void PCA_InitCfg(void);        
void MACP_InitCfg(void);           
void TIM_InitCfg(void);        
void ADC_InitCfg(void);        
void QEI_InitCfg(void);        
void AMOC_InitCfg(void);       
void UART_InitCfg(void);       
void SPI_InitCfg(void);        
void TWI_InitCfg(void);   
void CAN_InitCfg(void); 
void FIFO0_InitCfg(void); 
void FIFO1_InitCfg(void); 
void FIFO2_InitCfg(void); 
void SysTick_InitCfg(void);    
void NVIC_InitCfg(void);       
void Peripherals_InitCfg(void);
void IWDT_InitCfg(void);
void SYSCFG_InitCfg(void);


#endif //__CFG33F2811_H__
