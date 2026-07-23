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
#define     USE_MODULE_DBG_PRINTF 0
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
#define     SINODBG_ENABLE      0
#if SINODBG_ENABLE

/**********************
//       <o>Uart Port Select
//             <1=>UART 0
//             <2=>UART 1
//             <3=>UART 2
**********************/     
#define     SINODBG_UART_SEL    2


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
#define     SINODBG_DATA_SEND_MODE 0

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
#define     SINODBG_COMM_BUFFER_MAX_SIZE 6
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
#define     SINODBG_AUTOSEND_MAX_VARS 8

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
// <o1>SysTick��ʼ����ֵ <0-0xFFFFFF>
//<i>Systick counter is a 24 bit counter, and the cycle value shall be reasonably set according to the clock selection
// <o2>SysTick��������ֵ(us) <0-100000000>
//<i>Systick counter is a 24 bit counter, and the cycle value shall be reasonably set according to the clock selection
// <o3>SysTickʱ��ѡ��
//    <0=>�ⲿ�ο�ʱ��HCLK/8
//    <1=>�ں�ʱ��HCLK
// <q0>SysTick�ж�ʹ��λ
// <q4>SysTick�ϵ��ʼ����������ʱ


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


//<o0.8..10>�ж����ȼ��������λ
//<i>PRIGROUP �������ȼ��в����ռʽ���ȼ�
//<0=>3λ��ռʽ���ȼ�, 0λ�����ȼ�
//<5=>2λ��ռʽ���ȼ�, 1λ�����ȼ�
//<6=>1λ��ռʽ���ȼ�, 2λ�����ȼ�
//<7=>0λ��ռʽ���ȼ�, 3λ�����ȼ�
#define     CFG_SCB_PRIGROUP_INIT 0


//<e>�ж����ȼ�����
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_PRI_EN          0


//<o0.5..7>PRI_4 �洢������ fault �����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_SCB_SHP4_INIT   0


//<o0.5..7>PRI_5 ���� fault �����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_SCB_SHP5_INIT   0


//<o0.5..7>PRI_6 �÷� fault �����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_SCB_SHP6_INIT   0


//<o0.5..7>PRI_11 SVC ���ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�


#define     CFG_SCB_SHP11_INIT  0


//<o0.5..7>PRI_12 ���Լ����������ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_SCB_SHP12_INIT  0


//<o0.5..7>PRI_14 PendSV �����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_SCB_SHP14_INIT  0


//<o0.5..7>PRI_15 SysTick �����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_SCB_SHP15_INIT  0
                                           

//<o0.5..7>HWINT_0 WWDT�жϵ����ȼ� <0-7>  
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP0_INIT   0


//<o0.5..7>HWINT_1 BOD�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP1_INIT   0


//<o0.5..7>HWINT_2 RCC�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP2_INIT   0


//<o0.5..7>HWINT_3 EXTI0�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP3_INIT   0


//<o0.5..7>HWINT_4 EXTI1�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP4_INIT   0


//<o0.5..7>HWINT_5 EXTI2�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP5_INIT   0


//<o0.5..7>HWINT_6 EXTI3�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP6_INIT   0


//<o0.5..7>HWINT_7 MCM_FLT�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP7_INIT   0


//<o0.5..7>HWINT_8 MCM_PWM�жϵ����ȼ� <0-7>
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP8_INIT   0


//<o0.5..7>HWINT_9 ADC�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP9_INIT   0


//<o0.5..7>HWINT_10 PCA0�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP10_INIT  0


//<o0.5..7>HWINT_11 PCA1�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP11_INIT  0


//<o0.5..7>HWINT_12 PCA0_FLT�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP12_INIT  0


//<o0.5..7>HWINT_13 PCA1_FLT�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP13_INIT  0


//<o0.5..7>HWINT_14 CMP0�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP14_INIT  0


//<o0.5..7>HWINT_15 CMP1�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP15_INIT  0
//<o0.5..7>HWINT_16 QEI�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP16_INIT  0


//<o0.5..7>HWINT_17 CAN�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP17_INIT  0


//<o0.5..7>HWINT_18 TWI�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP18_INIT  0


//<o0.5..7>HWINT_19 SPI�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP19_INIT  0


//<o0.5..7>HWINT_20 UART0�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP20_INIT  0


//<o0.5..7>HWINT_21 UART1�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP21_INIT  0


//<o0.5..7>HWINT_22 UART2�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP22_INIT  0


//<o0.5..7>HWINT_23 TIM7�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP23_INIT  0


//<o0.5..7>HWINT_24 TIM8�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP24_INIT  0


//<o0.5..7>HWINT_25 EXIT4_7�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP25_INIT  0


//<o0.5..7>HWINT_26 FIFO0�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP26_INIT  0


//<o0.5..7>HWINT_27 FIFO1�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP27_INIT  0


//<o0.5..7>HWINT_28 FIFO2�жϵ����ȼ� <0-7> 
//<i>3Bit�������ȼ�����Χ0-7
//<i>��ѡ��3λ��ռʽ���ȼ�, 0λ�����ȼ���3Bit���ݱ�ʾ8����ռ���ȼ�
//<i>��2λ��ռʽ���ȼ�, 1λ�����ȼ�����2Bit���ݱ�ʾ4����ռ���ȼ�����1bit��ʾ2�������ȼ�
//<i>��1λ��ռʽ���ȼ�, 2λ�����ȼ�����1Bit���ݱ�ʾ2����ռ���ȼ�����2bit��ʾ4�������ȼ�
//<i>��0λ��ռʽ���ȼ�, 3λ�����ȼ�����3bit��ʾ8�������ȼ�
#define     CFG_NVIC_IP28_INIT  0
//</e>
//</h>

//<e>SYS_CFG
#define     CFG_SYSCFG_EN       0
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
// <q0.15> IWDTON_�������Ź�ʹ��
//    <i>0:������
//    <i>1:����IWDT
//<i>CR_�������Ź����ƼĴ���
//<i>0x000 b31~16 b15    b14~12 b11~0   
//<i>CR    LOCK   IWDTON IWDTPR IWDTRLR 
//<i>�˿���λֻ��OP_IWDT=0101bʱ��Ч��
//<i>�˿���λ��Ŀ������ͨ��Option�رտ��Ź�����ͨ��������ʽ�򿪡�
//<i>��λ�������á�1������������Ӳ���ڸ�λ���塯0����
// <o0.0..11> IWDTRLR_�������Ź����ؼĴ���<0-4096>
//    ���ڶ��忴�Ź�����������װ��ֵ�� 
#define     CFG_IWDTRLR_INIT    4095
// <o0.12..14> IWDTPR_�������Ź����ʱ��
//<0=>����ֵ128ms
//<1=>����ֵ256ms
//<2=>����ֵ512ms
//<3=>����ֵ1.024s (Ĭ��)
//<4=>����ֵ2.048s
//<5=>����ֵ4.096s 
//<6=>����ֵ8.192s
//<7=>����ֵ16.384s
//<i>IWDTPR[2:0]�ϵ�Ĭ��ֵ��011b��
#define     CFG_IWDTPR_INIT     12288


//***********************************************************/
//</e>


//<e>WWDT
#define     CFG_WWDT_EN         0
//<i>CR_���ڿ��Ź����ƼĴ���
//<i>0x000 b31~16 b15    b14    b13~11 b10~8  b7~0    
//<i>CR    LOCK   WWDTON WWDTIE -      WWDTPR WWDTRLR 
      

//<i>WTR_���ڿ��Ź����ڼĴ���
//<i>0x00C b31~16 b15~8 b7~0    
//<i>WTR   LOCK   -     WWDTWTR 
// <q0.15> WWDTON_���ڿ��Ź�ʹ��
//    <i>0: ��ֹWWDT
//    <i>1: ����WWDT
//<i>��λ�������á�1������������Ӳ���ڸ�λ���塯0����
// <o0.0..7> WWDTRLR_���ڿ��Ź����ؼĴ���<0-255>
//    ���ڶ��忴�Ź�����������װ��ֵ��
// <o0.8..10> WWDTPR_���ڿ��Ź�ʱ��Ԥ��Ƶ����
//    <0=>Ԥ��Ƶ����=1x256
//    <1=>Ԥ��Ƶ����=2x256
//    <2=>Ԥ��Ƶ����=4x256
//    <3=>Ԥ��Ƶ����=8x256
//    <4=>Ԥ��Ƶ����=16x256
//    <5=>Ԥ��Ƶ����=32x256
//    <6=>Ԥ��Ƶ����=64x256
//    <7=>Ԥ��Ƶ����=128x256
// <q0.14> WWDTIE_���ڿ��Ź����ι���ж�ʹ��
//    <i>0: ��ֹWWDT�ж�
//    <i>1: ����WWDT�ж�


#define     CFG_WWDT_CR_INIT    16639


#if ((CFG_WWDT_CR_INIT & (1<<14)) != 0)
	#define CFG_WWDT_INT_EN 1
#else
	#define CFG_WWDT_INT_EN 0
#endif


// <o0.0..7> WWDTWTR_���ڿ��Ź�����ֵ�Ĵ���<0-255>
//    ���ڶ��忴�Ź��Ĵ���ֵ��
//    �üĴ�������д������ֻ��LOCKλΪ0x5AA5ʱ����д�룬�����������ơ�
#define     CFG_WWDT_WTR_INIT   255
//***********************************************************/
//</e>
//<e>GPIO
#define     CFG_GPIO_EN         1


//<e>GPIOA  
#define     CFG_GPIOA_EN        1


// <h> Pin0  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA0_AFR         4


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA0_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA0_ODR         0


// <o> OT_�˿������ʽ����
//    <0=>�����������λ״̬��
//    <1=>��©���
#define     CFG_PA0_OT          0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA0_IE          1


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA0_TTLEN       0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA0_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA0_LOCK        0
// </h>


// <h> Pin1  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA1_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA1_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA1_ODR         0
// <q> IE_�˿�����ʹ��λ
#define     CFG_PA1_IE          1
// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA1_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA1_LOCK        0
// </h>


// <h> Pin2  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA2_AFR         4


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA2_MODER       1


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA2_ODR         0


// <o> OT_�˿������ʽ����
//    <0=>�����������λ״̬��
//    <1=>��©���
#define     CFG_PA2_OT          0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA2_IE          0


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA2_TTLEN       0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA2_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA2_LOCK        0
// </h>


// <h> Pin3  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA3_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA3_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA3_ODR         0
// <q> IE_�˿�����ʹ��λ
#define     CFG_PA3_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA3_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA3_LOCK        0
// </h>


// <h> Pin4  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA4_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA4_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA4_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA4_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA4_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA4_LOCK        0
// </h>


// <h> Pin5  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA5_AFR         1


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA5_MODER       1


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA5_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA5_IE          0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA5_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA5_LOCK        0
// </h>


// <h> Pin6  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA6_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA6_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA6_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA6_IE          1


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA6_TTLEN       0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA6_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA6_LOCK        0
// </h>


// <h> Pin7 
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA7_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA7_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA7_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA7_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA7_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA7_LOCK        0
// </h>


// <h> Pin8  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA8_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA8_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA8_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA8_IE          1
// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA8_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA8_LOCK        0
// </h>


// <h> Pin9  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA9_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA9_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA9_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA9_IE          1
// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA9_TTLEN       0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA9_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA9_LOCK        0
// </h>


// <h> Pin10  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA10_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA10_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA10_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA10_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA10_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA10_LOCK       0
// </h>


// <h> Pin11  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA11_AFR        1


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA11_MODER      1


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA11_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA11_IE         0


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA11_TTLEN      0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA11_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA11_LOCK       0
// </h>


// <h> Pin12  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA12_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA12_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA12_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA12_IE         1


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA12_TTLEN      0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA12_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA12_LOCK       0
// </h>


// <h> Pin13  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA13_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA13_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA13_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA13_IE         1
// <o> OT_�˿������ʽ����
//    <0=>�����������λ״̬��
//    <1=>��©���
#define     CFG_PA13_OT         0


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA13_TTLEN      0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA13_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA13_LOCK       0
// </h>


// <h> Pin14  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA14_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA14_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA14_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA14_IE         1


// <o> OT_�˿������ʽ����
//    <0=>�����������λ״̬��
//    <1=>��©���
#define     CFG_PA14_OT         0
// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PA14_TTLEN      0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA14_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PA14_LOCK       0
// </h>


// <h> Pin15  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PA15_AFR        1


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PA15_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PA15_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PA15_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PA15_PUPDR      1


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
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
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB0_AFR         1


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB0_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB0_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB0_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB0_PUPDR       1


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB0_LOCK        0
// </h>


// <h> Pin1  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB1_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB1_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB1_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB1_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB1_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB1_LOCK        0
// </h>


// <h> Pin2  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB2_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB2_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB2_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB2_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB2_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB2_LOCK        0
// </h>


// <h> Pin3  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB3_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB3_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB3_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB3_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB3_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB3_LOCK        0
// </h>


// <h> Pin4  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB4_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB4_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB4_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB4_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB4_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB4_LOCK        0
// </h>


// <h> Pin5  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB5_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB5_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB5_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB5_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB5_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB5_LOCK        0
// </h>


// <h> Pin6  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB6_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB6_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB6_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB6_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB6_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB6_LOCK        0
// </h>


// <h> Pin7 
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB7_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB7_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB7_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB7_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB7_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB7_LOCK        0
// </h>


// <h> Pin8  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB8_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB8_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB8_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB8_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB8_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB8_LOCK        0
// </h>


// <h> Pin9  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB9_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB9_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB9_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB9_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB9_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB9_LOCK        0
// </h>


// <h> Pin10  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB10_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB10_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB10_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB10_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB10_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB10_LOCK       0
// </h>


// <h> Pin11  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB11_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB11_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB11_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB11_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB11_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB11_LOCK       0
// </h>


// <h> Pin12  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB12_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB12_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB12_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB12_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB12_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB12_LOCK       0
// </h>


// <h> Pin13  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB13_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB13_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB13_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB13_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB13_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB13_LOCK       0
// </h>


// <h> Pin14  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB14_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB14_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB14_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB14_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB14_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PB14_LOCK       0
// </h>


// <h> Pin15  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PB15_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PB15_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PB15_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PB15_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PB15_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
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
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC0_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC0_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC0_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC0_IE          1


// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PC0_TTLEN       0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC0_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC0_LOCK        0
// </h>


// <h> Pin1  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC1_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC1_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC1_ODR         0


// <o> OT_�˿������ʽ����
//    <0=>�����������λ״̬��
//    <1=>��©���
#define     CFG_PC1_OT          0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC1_IE          1
// <o> TTLEN_�˿�TTL��ƽѡ��Ĵ���
//    <0=>ѡ��CMOS���루��λ״̬��
//    <1=>ѡ��TTL����
#define     CFG_PC1_TTLEN       0


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC1_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC1_LOCK        0
// </h>


// <h> Pin2  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC2_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC2_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC2_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC2_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC2_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC2_LOCK        0
// </h>


// <h> Pin3  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC3_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC3_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC3_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC3_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC3_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC3_LOCK        0
// </h>


// <h> Pin4  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC4_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC4_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC4_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC4_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC4_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC4_LOCK        0
// </h>


// <h> Pin5  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC5_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC5_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC5_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC5_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC5_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC5_LOCK        0
// </h>


// <h> Pin6  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC6_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC6_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC6_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC6_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC6_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC6_LOCK        0
// </h>


// <h> Pin7 
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC7_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC7_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC7_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC7_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC7_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC7_LOCK        0
// </h>


// <h> Pin8  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC8_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC8_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC8_ODR         0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC8_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC8_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC8_LOCK        0
// </h>


// <h> Pin9  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC9_AFR         0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC9_MODER       0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC9_ODR         0


// <o> OT_�˿������ʽ����
//    <0=>�����������λ״̬��
//    <1=>��©���
#define     CFG_PC9_OT          0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC9_IE          1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC9_PUPDR       0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC9_LOCK        0
// </h>


// <h> Pin10  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC10_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC10_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC10_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC10_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC10_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC10_LOCK       0
// </h>


// <h> Pin11  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC11_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC11_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC11_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC11_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC11_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC11_LOCK       0
// </h>


// <h> Pin12  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
//    <2=>AF2_MCM
//    <3=>AF3_PCA_TIM7_TIM8
//    <4=>AF4_UART
//    <5=>AF5_SPI_TWI
//    <6=>AF6_CAN_CMP_QEI
//    <7=>AF7_Analog
#define     CFG_PC12_AFR        0


// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC12_MODER      0


// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC12_ODR        0


// <q> IE_�˿�����ʹ��λ
#define     CFG_PC12_IE         1


// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC12_PUPDR      0


// <q> LCKy_�˿�����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC12_LOCK       0
// </h>

// <h> Pin13  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO
#define     CFG_PC13_AFR        1

// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC13_MODER      1

// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC13_ODR        0

// <q> IE_�˿�����ʹ��λ
#define     CFG_PC13_IE         0

// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC13_PUPDR      0

// <q> LCKy_�˿�C����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
#define     CFG_PC13_LOCK       0
// </h>

// <h> Pin14  
// <o> AFR_�˿ڸ��ù���ѡ��λ
//    AFR����ѡ��:
//    <0=>AF0_Closed
//    <1=>AF1_GPIO

#define     CFG_PC14_AFR        0

// <o> MODER_�˿�ģʽ����
//    <0=>����
//    <1=>��� 
#define     CFG_PC14_MODER      0

// <o> ODR_�˿������ƽ
//    <0=>�͵�ƽ
//    <1=>�ߵ�ƽ
#define     CFG_PC14_ODR        0

// <q> IE_�˿�����ʹ��λ
#define     CFG_PC14_IE         1

// <o> PUPDR_�˿�����������
//    <0=>����������λ״̬��
//    <1=>����
#define     CFG_PC14_PUPDR      0

// <q> LCKy_�˿�C����λ
//    <0=>�˿�λ����δ����
//    <1=>�˿�λ��������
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
// <q0> IMR0_����EXTI0�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR0_����EXTI0�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR0_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//    <i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ����ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR0_����EXTI0�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR0_����EXTI0�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS0_EXTI0����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN0_EXTI0������������ѡ��λ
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
#define     CFG_EXTI0_SN_BIT    0
#define     CFG_EXTI0_EN        0


//<e7>EXTI1
// <q0> IMR1_����EXTI1�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR1_����EXTI1�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR1_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//    <i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ����ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR1_����EXTI1�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR1_����EXTI1�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS1_EXTI1����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN1_EXTI1������������ѡ��λ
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
// <q0> IMR2_����EXTI2�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR2_����EXTI2�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR2_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//<i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ��
//<i>��ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR2_����EXTI2�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR2_����EXTI2�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS2_EXTI2����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN2_EXTI2������������ѡ��λ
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
// <q0> IMR3_����EXTI3�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR3_����EXTI3�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR3_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//<i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ��
//<i>��ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR3_����EXTI3�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR3_����EXTI3�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS3_EXTI3����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN3_EXTI3������������ѡ��λ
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
// <q0> IMR4_����EXTI4�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR4_����EXTI4�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR4_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//    <i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ��
//<i>��ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR4_����EXTI4�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR4_����EXTI4�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS4_EXTI4����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN4_EXTI4������������ѡ��λ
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
// <q0> IMR5_����EXTI5�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR5_����EXTI5�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR5_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//    <i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ��
//<i>��ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR5_����EXTI5�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR5_����EXTI5�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS5_EXTI5����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN5_EXTI5������������ѡ��λ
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
// <q0> IMR6_����EXTI6�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR6_����EXTI6�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR6_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//    <i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ����ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR6_����EXTI6�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR6_����EXTI6�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS6_EXTI6����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN6_EXTI6������������ѡ��λ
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
// <q0> IMR7_����EXTI7�ϵ��ж�����
//     <i>0: ����������y�ϵ��ж�����
//     <i>1: ����������y�ϵ��ж�����
// <q1> EMR7_����EXTI7�ϵ��¼�����
//     <i>0: ����������y�ϵ��¼�����
//     <i>1: ����������y�ϵ��¼�����
// <o2> TMR7_EXTI�ϵĴ���ģʽѡ��λ
//     <0=>���ش���
//     <1=>��ƽ����
//    <i>���ش���Ϊone-shot��ʽ��������ͨ������clear pending flag�������־λ����ƽ����Ϊlevel��ʽ��������ֻ��ͨ���ⲿ��ƽ�仯�������־λ���޷�ͨ�����������
// <q3> RTR7_����EXTI7�ϵ�������/�ߵ�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ�������/�ߵ�ƽ����(�жϺ��¼�)
// <q4> FTR7_����EXTI7�ϵ��½���/�͵�ƽ�����жϺ��¼�
//     <i>0: ��ֹ������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
//     <i>1: ����������y�ϵ��½���/�͵�ƽ����(�жϺ��¼�)
// <o5> PS7_EXTI7����ʱ��Ԥ��Ƶ��ѡ��λ
//    <0=>1/1
//    <1=>1/4
//    <2=>1/16
//    <3=>1/128
// <o6> SN7_EXTI7������������ѡ��λ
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
#define     CFG_MCM_PWMOE       0
#define  CFG_MCM_EN CFG_MCM_PWMOE
// <o> PWMPSQ_PWM��Ƶϵ��<0-65535>
//<i>PWMʱ��Ϊ(HCLK/(PSQ[15:0]+1)) 
#define     CFG_MCM_PWMPSQ_INIT 0


// <o> PWMP_PWMƵ�� (0-100000Hz) <0-100000> 
#define     CFG_MCM_PWMP_F      12000
//<o0>PWMD0:  PWM0ռ�ձ� (0.1%) <0-1000>
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����
//<o1>PWMD1:  PWM1ռ�ձ� (0.1%) <0-1000>
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����
//<o2>PWMD2:  PWM2ռ�ձ� (0.1%) <0-1000>
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����
//<o3>PWMD01: PWM01ռ�ձ� (0.1%) <0-1000>
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����
//<o4>PWMD11: PWM11ռ�ձ� (0.1%) <0-1000>
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����
//<o5>PWMD21: PWM21ռ�ձ� (0.1%) <0-1000>
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����
#define     CFG_MCM_PWM0_DUTY   500
#define     CFG_MCM_PWM1_DUTY   500
#define     CFG_MCM_PWM2_DUTY   500
#define     CFG_MCM_PWM01_DUTY  500
#define     CFG_MCM_PWM11_DUTY  500
#define     CFG_MCM_PWM21_DUTY  500
// <o0.1..3> SECTOR_SVPWM�����趨λ
//<i>������MAX��MUM��MIN
//    <0=>PWM2D > PWM1D > PWM0D
//    <1=>PWM2D > PWM0D > PWM1D
//    <2=>PWM0D > PWM2D > PWM1D
//    <3=>PWM0D > PWM1D > PWM2D
//    <4=>PWM1D > PWM0D > PWM2D
//    <5=>PWM1D > PWM2D > PWM0D
//    <i>�趨110��111ʱ��Ч
//    <i>SVPWM�����趨λ��ͨ����λ����ȷ��PWM0D��PWM1D��PWM2D�Ĵ�С˳��������������ֵ���ʱ�Ĵ�С˳��
#define     CFG_MCM_PSCON_L_INIT 0
// <q0.7> ʹ������ֹͣPWM�������
//    <i>0: ��ֹ
//    <i>1: ʹ��
#define     CFG_MCM_POSTDCR_INIT 0


//<h>PWM�������
// <o0.15> POUTMOD_PWM0/1/2���ģʽ������/����������λ
//    <0=>3ͨ���������
//    <1=>6·�������
//<i>16λռ�ձȼĴ���
//<i>�������ģʽ��
//<i>PWMxD (x = 0-2)����PWMx(x = 0-2)ԭʼ����
//<i>PWMx1D (x = 0-2)����PWMx1(x = 0-2)ԭʼ����
//<i>�������ģʽ���ԳƲ���
//<i>PWM0Dͬʱ����PWM0/01ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21ԭʼ����
//<i>�������ģʽ:�ǶԳƲ��Σ�(�������Ķ������ģʽ�´���)��
//<i>PWM0Dͬʱ����PWM0/01������
//<i>PWM01Dͬʱ����PWM0/01���������̵�ԭʼ����
//<i>PWM1Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM11Dͬʱ����PWM1/11���������̵�ԭʼ����
//<i>PWM2Dͬʱ����PWM2/21���������̵�ԭʼ����
//<i>PWM21Dͬʱ����PWM2/21���������̵�ԭʼ����


// <o0.12..14> POSTPS_���Ƶϵ��
//    <0=>�޺��Ƶ����
//    <1=>�жϡ������ź����¼������źŽ�2��Ƶ
//    <2=>�жϡ������ź����¼������źŽ�3��Ƶ
//    <3=>�жϡ������ź����¼������źŽ�4��Ƶ
//    <4=>�жϡ������ź����¼������źŽ�5��Ƶ
//    <5=>�жϡ������ź����¼������źŽ�6��Ƶ
//    <6=>�жϡ������ź����¼������źŽ�7��Ƶ
//    <7=>�жϡ������ź����¼������źŽ�8��Ƶ
// <o0.10..11> PTMOD_PWM0/1/2����ģʽ
//    <0=>���ض������ģʽ   
//    <1=>���Ķ������ģʽ
//    <2=>���μ���ģʽ
//<i>���ض������ģʽģʽ�£�ʱ��������ֻ�ᷢ������ƥ��
//<i>���Ķ������ģʽģʽ�£�ʱ���������ᷢ������ƥ�������ƥ��
//<i>���μ���ģʽģʽ�£�ʱ��������ֻ�ᷢ������ƥ��
// <o0.9> PWMSYM_PWM���ζԳ��Կ���
//    <0=>��������Գ�PWM����
//    <1=>��������ǶԳ�PWM����
//<i>�������Ķ������ģʽ�Ļ������ʱ��Ч
// <o0.6> PDCON0_PWM0/PWM01ԭʼ����DUTY������λ
//    <0=>������ֵС��ռ�ձȼĴ���ʱ����ΪDUTY��
//    <1=>������ֵ���ڵ���ռ�ձȼĴ���ʱ����ΪDUTY��
// <o0.7> PDCON1_PWM1/PWM11ԭʼ����DUTY������λ
//    <0=>������ֵС��ռ�ձȼĴ���ʱ����ΪDUTY��
//    <1=>������ֵ���ڵ���ռ�ձȼĴ���ʱ����ΪDUTY��
// <o0.8> PDCON2_PWM2/PWM21ԭʼ����DUTY������λ
//    <0=>������ֵС��ռ�ձȼĴ���ʱ����ΪDUTY��
//    <1=>������ֵ���ڵ���ռ�ձȼĴ���ʱ����ΪDUTY��
// <o0.0> PWM0S_PWM0�����Ч��ƽѡ��λ
//    <0=>PWM0��Duty������ߵ�ƽ������ʱ������͵�ƽ
//    <1=>PWM0��Duty������͵�ƽ������ʱ������ߵ�ƽ
// <o0.1> PWM1S_PWM1�����Ч��ƽѡ��λ
//    <0=>PWM1��Duty������ߵ�ƽ������ʱ������͵�ƽ
//    <1=>PWM1��Duty������͵�ƽ������ʱ������ߵ�ƽ
// <o0.2> PWM2S_PWM2�����Ч��ƽѡ��λ
//    <0=>PWM2��Duty������ߵ�ƽ������ʱ������͵�ƽ
//    <1=>PWM2��Duty������͵�ƽ������ʱ������ߵ�ƽ
// <o0.3> PWM01S_PWM01�����Ч��ƽѡ��λ
//    <0=>PWM01��Duty������͵�ƽ������ʱ������ߵ�ƽ
//    <1=>PWM01��Duty������ߵ�ƽ������ʱ������͵�ƽ
// <o0.4> PWM11S_PWM11�����Ч��ƽѡ��λ
//    <0=>PWM11��Duty������͵�ƽ������ʱ������ߵ�ƽ
//    <1=>PWM11��Duty������ߵ�ƽ������ʱ������͵�ƽ
// <o0.5> PWM21S_PWM21�����Ч��ƽѡ��λ
//    <0=>PWM21��Duty������͵�ƽ������ʱ������ߵ�ƽ
//    <1=>PWM21��Duty������ߵ�ƽ������ʱ������͵�ƽ


#define     CFG_MCM_PWMCON1_INIT 1592
//</h>


//<h>PWM��������
// <o> PWMDT00_PWMͨ��0��������������(0.1us) <0-100>
#define     CFG_MCM_PWMDT00_DT  10


// <o> PWMDT01_PWMͨ��0�½�����������(0.1us) <0-100>
#define     CFG_MCM_PWMDT01_DT  10


// <o> PWMDT10_PWMͨ��1��������������(0.1us) <0-100>
#define     CFG_MCM_PWMDT10_DT  10
// <o> PWMDT11_PWMͨ��1�½�����������(0.1us) <0-100>
#define     CFG_MCM_PWMDT11_DT  10
// <o> PWMDT20_PWMͨ��2��������������(0.1us) <0-100>
#define     CFG_MCM_PWMDT20_DT  10
// <o> PWMDT21_PWMͨ��2�½�����������(0.1us) <0-100>
#define     CFG_MCM_PWMDT21_DT  10
//</h>
//<h>�ȽϼĴ�������AD����
// <o0.0..1> CMP1_�ȽϼĴ���1����AD����λ
//    <0=>����������AD
//    <1=>ֻҪPWM��������ȽϼĴ���1���ʱ�ᴥ������AD
//    <2=>ֻ��PWM����������������������ȽϼĴ���1���ʱ�ᴥ������AD
//������PTMOD = 01���Ķ���ģʽ����Ч��
//    <3=>ֻҪPWM�������ڼ�������������ȽϼĴ���1���ʱ�ᴥ������AD
//������PTMOD = 01���Ķ���ģʽ����Ч��    
//<i>ADC��ADON��PWMTRGENλ��1�������
// <o1> PWMCMP1_�¼������Ƚ�ֵ1�ٷֱ�(0.1%) <0-1000>
// <o0.2..3> CMP2_�ȽϼĴ���2����AD����λ
//    <0=>����������AD
//    <1=>ֻҪPWM��������ȽϼĴ���2���ʱ�ᴥ������AD
//    <2=>ֻ��PWM����������������������ȽϼĴ���2���ʱ�ᴥ������AD
// ������PTMOD = 01���Ķ���ģʽ����Ч��
//    <3=>ֻҪPWM�������ڼ�������������ȽϼĴ���2���ʱ�ᴥ������AD
//������PTMOD = 01    ��ADC��ADON��PWMTRGENλ��1������£�
//<i>ADC��ADON��PWMTRGENλ��1�������
// <o2> PWMCMP2_�¼������Ƚ�ֵ2�ٷֱ�(0.1%) <0-1000>
// <o0.4..5> CMP3_�ȽϼĴ���3����AD����λ
//    <0=>����������AD
//    <1=>ֻҪPWM��������ȽϼĴ���3���ʱ�ᴥ������AD
//    <2=>ֻ��PWM����������������������ȽϼĴ���3���ʱ�ᴥ������AD
//������PTMOD = 01���Ķ���ģʽ����Ч��
//    <3=>ֻҪPWM�������ڼ�������������ȽϼĴ���3���ʱ�ᴥ������AD
//������PTMOD = 01���Ķ���ģʽ����Ч��    ��ADC��ADON��PWMTRGENλ��1������£�
//<i>ADC��ADON��PWMTRGENλ��1�������
// <o3> PWMCMP3_�¼������Ƚ�ֵ3�ٷֱ�(0.1%) <0-1000>
// <o0.6..7> CMP4_�ȽϼĴ���4����AD����λ
//    <0=>����������AD
//    <1=>ֻҪPWM��������ȽϼĴ���4���ʱ�ᴥ������AD
//    <2=>ֻ��PWM����������������������ȽϼĴ���4���ʱ�ᴥ������AD
// ������PTMOD = 01���Ķ���ģʽ����Ч��
//    <3=>ֻҪPWM�������ڼ�������������ȽϼĴ���4���ʱ�ᴥ������AD
//������PTMOD = 01    ��ADC��ADON��PWMTRGENλ��1������£�
//<i>ADC��ADON��PWMTRGENλ��1�������
// <o4> PWMCMP4_�¼������Ƚ�ֵ4�ٷֱ�(0.1%) <0-1000>
//</h>
//<h>������ͬ��
// <o0.8> OSYNC_�ֶ��޸�PWMx/PWMx1���ͬ��λ
//    <0=>�ֶ��޸ĺ�������Ч
//    <1=>�ֶ��޸���PWM����ͬ������Ч
//<i>�ֶ��޸�ͨ������PMANUALCON1/2�Ĵ���ʵ��,��һ�Ĵ������޸�,��ʱ��Ч���ɴ˼Ĵ�������
// <o0.9> DILDEN_PWMռ�ձȼĴ���������Чʹ��λ
//    <0=>��PWM����ͬ������Ч
//    <1=>������Ч
// <o0.10> CILDEN_PWM�¼������ȽϼĴ���������Чʹ��λ
//    <0=>��PWM����ͬ������Ч
//    <1=>������Ч
// <q0.11> ZDLDEN_PWM����������ƥ��ʱ����������ռ�ձȼĴ����������Ĵ���
//    <i> ���ܴ�ֵ�Ƿ��趨����0ƥ��ʱ�����Զ��������ڼĴ��������Ƶ��Ԥ��Ƶ�Ĵ����������κμĴ�������
// <q0.12> PDLDEN_PWM����������ƥ��ʱ����������ռ�ձȼĴ����������Ĵ���
//    <i>���ۼĴ���������ã�����ƥ��ʱ��������PWM���ڼĴ��������Ƶ��Ԥ��Ƶ�Ĵ���,ֻ�����Ķ���ģʽ����Ч
// <q0.13> ZCMLDEN_PWM����������ƥ��ʱ�����������¼������Ĵ���
//<i>PWMCMPx��x=1,2,3,4,����ƥ��ʱ�����¼������ȽϼĴ���������AD��ʽ�Ĵ���(CMP1~4[1-0])ʹ��λ      
// <q0.14> PCMLDEN_PWM����������ƥ��ʱ�����������¼������Ĵ���
//<i>����ƥ��ʱ�����¼������ȽϼĴ���������AD��ʽ�Ĵ���(CMP1~4[1-0])ʹ��λ��ֻ�����Ķ���ģʽ����Ч��
// <q0.15> MCMSYNEN_MCM1��MCM2ͬ��ʹ��λ
//    <i>0: �ر�MCM1��MCM2ͬ������
//    <i>1: ��MCM1��MCM2ͬ������
//    <i>Ϊ�˷�ֹ�������ֻ��MCM1.PWMOE[MCMSYNEN]��MCM2.PWMOE[MCMSYNEN]ͬʱ��1���ܿ���ͬ������,ֻ�����Ķ���ģʽ����Ч��
//</h>


#define     CFG_MCM_PWMCON2_INIT 42
#define     CFG_MCM_PWMCMP1_VALUE 100
#define     CFG_MCM_PWMCMP2_VALUE 200
#define     CFG_MCM_PWMCMP3_VALUE 999
#define     CFG_MCM_PWMCMP4_VALUE 0
	

//<h>PWM0/1/2�ֶ��������
//<i>PMANUALCON1_PWM0/1/2�ֶ�������üĴ���1
//<i>0x058       b31~6 b5        b4        b3        b2       b1       b0       
//<i>PMANUALCON1 -     PMANUAL21 PMANUAL11 PMANUAL01 PMANUAL2 PMANUAL1 PMANUAL0 
//<i>PMANUALCON2_PWM0/1/2�ֶ�������üĴ���2
//<i>0x05C       b31~6 b5     b4     b3     b2    b1    b0    
//<i>PMANUALCON2 -     POUT21 POUT11 POUT01 POUT2 POUT1 POUT0 
// <o0.0> PMANUAL0_PWM0���������λ
//    <0=>PWM0�����PWM����
//    <1=>PWM0�������PMANUALCON2�Ĵ����е�POUT0λ����
// <o0.1> PMANUAL1_PWM1���������λ
//    <0=>PWM1�����PWM����
//    <1=>PWM1�������PMANUALCON2�Ĵ����е�POUT1λ����
// <o0.2> PMANUAL2_PWM2���������λ
//    <0=>PWM2�����PWM����
//    <1=>PWM2�������PMANUALCON2�Ĵ����е�POUT2λ����
// <o0.3> PMANUAL01_PWM01���������λ
//    <0=>PWM01�����PWM����
//    <1=>PWM01�������PMANUALCON2�Ĵ����е�POUT01λ����
// <o0.4> PMANUAL11_PWM11���������λ
//    <0=>PWM11�����PWM����
//    <1=>PWM11�������PMANUALCON2�Ĵ����е�POUT11λ����
// <o0.5> PMANUAL21_PWM21���������λ
//    <0=>PWM21�����PWM����
//    <1=>PWM21�������PMANUALCON2�Ĵ����е�POUT21λ����
#define     CFG_MCM_PMANUALCON1_INIT 0


//<h>PMANUALCON2_PWM0/1/2�ֶ�������üĴ���2
//<i>0x05C       b31~6 b5     b4     b3     b2    b1    b0    
//<i>PMANUALCON2 -     POUT21 POUT11 POUT01 POUT2 POUT1 POUT0 
// <o0.0> POUT0_PMANUAL0 = 1ʱ��PWM0�ڵ������ƽ
//    <0=>���0
//    <1=>���1
// <o0.1> POUT1_PMANUAL1 = 1ʱ��PWM1�ڵ������ƽ
//    <0=>���0
//    <1=>���1
// <o0.2> POUT2_PMANUAL2 = 1ʱ��PWM2�ڵ������ƽ
//    <0=>���0
//    <1=>���1
// <o0.3> POUT01_PMANUAL01 = 1ʱ��PWM01�ڵ������ƽ
//    <0=>���0
//    <1=>���1
// <o0.4> POUT11_PMANUAL11 = 1ʱ��PWM11�ڵ������ƽ
//    <0=>���0
//    <1=>���1
// <o0.5> POUT21_PMANUAL21 = 1ʱ��PWM21�ڵ������ƽ
//    <0=>���0
//    <1=>���1
#define     CFG_MCM_PMANUALCON2_INIT 0
//</h>
//</h>


//<h>���ϼ������
//<h>FLTCON_FLT���Ź��ϼ�Ᵽ��PWM0/1/2�Ĵ���
//<i>0x060  b31~24 b23~22 b21~20 b19 b18       b17       b16       b15    b14   b13   b12      b11    b10   b9    b8       b7~4    b3     b2    b1    b0       
//<i>FLTCON -      FOUT1  FOUT0  -   FLT0STATC FLT1STATC FLT2STATC FLT0EN FLT0S FLT0M FLT0STAT FLT1EN FLT1S FLT1M FLT1STAT FLT2DEB FLT2EN FLT2S FLT2M FLT2STAT 
// <o0.1> FLT2M_��⹦��ģʽѡ��
//<i>����ģʽ������⵽����������Ч��FLTSTAT ��Ӳ����1��PWM������ֹͣ����������������Ϊ��Чʱ״̬���ֲ��䣬ֻ�е�FLTSTAT�����������PWM���βŻ���PWMʱ����������0ʱ�̻������ڼĴ���PWMP��ֵƥ��ʱ�ָ������������������һֱ��ЧʱFLTSTAT�޷������������
//<i>���ģʽ��PWM���ֱ���ɹ��ϼ������������ƣ��������������Ч��FLTSTAT��Ӳ����1�������ر�PWM�����������������Ϊ��Ч��FLTSTAT�Զ���0��PWM0/1/2���ν���PWMʱ����������0ʱ���Զ��ָ����
//    <0=>����ģʽ
//    <1=>���ģʽ
// <o0.2> FLT2S_���ϼ��2��Ч��ƽѡ��λ
//    <0=>���ϼ��2 FLT����ߵ�ƽ��Ч
//    <1=>���ϼ��2 FLT����͵�ƽ��Ч
// <o0.3> FLT2EN_���ϼ��2���ܿ���λ
//    <0=>���ϼ��2���ܽ�ֹ
//    <1=>���ϼ��2���ܴ򿪣�����ԴΪFLT����
// <o0.4..7> FLT2DEB_���ϼ��2�����˲�����ѡ��
//  <0=>���˲�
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
//  <i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//  <i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�����������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��
// <o0.9> FLT1M_��⹦��ģʽѡ��
//<i>����ģʽ������⵽����������Ч��FLTSTAT ��Ӳ����1��PWM������ֹͣ����������������Ϊ��Чʱ״̬���ֲ��䣬ֻ�е�FLTSTAT�����������PWM���βŻ���PWMʱ����������0ʱ�̻������ڼĴ���PWMP��ֵƥ��ʱ�ָ������������������һֱ��ЧʱFLTSTAT�޷������������
//<i>���ģʽ��PWM���ֱ���ɹ��ϼ������������ƣ��������������Ч��FLTSTAT��Ӳ����1�������ر�PWM�����������������Ϊ��Ч��FLTSTAT�Զ���0��PWM0/1/2���ν���PWMʱ����������0ʱ���Զ��ָ����
//    <0=>����ģʽ
//    <1=>���ģʽ
// <o0.10> FLT1S_���ϼ��1��Ч��ƽѡ��λ
//  <0=>���ϼ��1 CMP1����ߵ�ƽ��Ч
//  <1=>���ϼ��1 CMP1����͵�ƽ��Ч
// <o0.11> FLT1EN_�Ƚ���1����MCM����λ
//    <0=>���ϼ��1���ܽ�ֹ
//    <1=>���ϼ��1���ܴ�
// <o0.13> FLT0M_��⹦��ģʽѡ��
//<i>����ģʽ������⵽����������Ч��FLTSTAT ��Ӳ����1��PWM������ֹͣ����������������Ϊ��Чʱ״̬���ֲ��䣬ֻ�е�FLTSTAT�����������PWM���βŻ���PWMʱ����������0ʱ�̻������ڼĴ���PWMP��ֵƥ��ʱ�ָ������������������һֱ��ЧʱFLTSTAT�޷������������
//<i>���ģʽ��PWM���ֱ���ɹ��ϼ������������ƣ��������������Ч��FLTSTAT��Ӳ����1�������ر�PWM�����������������Ϊ��Ч��FLTSTAT�Զ���0��PWM0/1/2���ν���PWMʱ����������0ʱ���Զ��ָ����
//    <0=>����ģʽ
//    <1=>���ģʽ
// <o0.14> FLT0S_���ϼ��0��Ч��ƽѡ��λ
//    <0=>���ϼ��0 CMP0����ߵ�ƽ��Ч
//    <1=>���ϼ��0 CMP0����͵�ƽ��Ч
// <o0.15> FLT0EN_�Ƚ���0����MCM����λ
//    <0=>���ϼ��0���ܽ�ֹ
//    <1=>���ϼ��0���ܴ�
// <o0.20..21> FOUT0_���Ϸ�����PWMx�������״̬ѡ��λ
//    <0=>�������̬
//    <2=>����͵�ƽ
//    <3=>����ߵ�ƽ
// <o0.22..23> FOUT1_���Ϸ�����PWMx1�������״̬ѡ��λ
//    <0=>�������̬
//    <2=>����͵�ƽ
//    <3=>����ߵ�ƽ
//</h>

#define     CFG_MCM_FLTCON_INIT 44
//</h>


//<e0.7>PWM��������ʹ��
//<i>0x064 b31~8 b7    b6 b5     b4     b3     b2    b1    b0    
//<i>POSCR -     OLSEN -  OLSG21 OLSG11 OLSG01 OLSG2 OLSG1 OLSG0 
// <o0.0> OLSG0_�����·������PWM0����Ч��ƽ�趨λ
//    <0=>�͵�ƽ��Ч
//    <1=>�ߵ�ƽ��Ч
// <o0.1> OLSG1_�����·������PWM1����Ч��ƽ�趨λ
//    <0=>�͵�ƽ��Ч
//    <1=>�ߵ�ƽ��Ч
// <o0.2> OLSG2_�����·������PWM2����Ч��ƽ�趨λ
//    <0=>�͵�ƽ��Ч
//    <1=>�ߵ�ƽ��Ч
// <o0.3> OLSG01_�����·������PWM01����Ч��ƽ�趨λ
//    <0=>�͵�ƽ��Ч
//    <1=>�ߵ�ƽ��Ч
// <o0.4> OLSG11_�����·������PWM11����Ч��ƽ�趨λ
//    <0=>�͵�ƽ��Ч
//    <1=>�ߵ�ƽ��Ч
// <o0.5> OLSG21_�����·������PWM21����Ч��ƽ�趨λ
//    <0=>�͵�ƽ��Ч
//    <1=>�ߵ�ƽ��Ч
//</e>
#define     CFG_MCM_POSCR_INIT  63


//<h>PWM�ж�����
//<i>0x074    b31~13 b12    b11 b10       b9        b8    b7     b6     b5      b4      b3      b2      b1      b0      
//<i>PWMINTEN -      OSTDIE OIE FLTCMP1IE FLTCMP0IE FLTIE PWMPIE PWMZIE PTDD2IE PTUD2IE PTDD1IE PTUD1IE PTDD0IE PTUD0IE
// <q0.0> PTUD0IE_����PWM������������ʱ��PWM0Dƥ��ʱ�����ж�
//    <i>0: ��ֹPWM������������ʱ��PWM0Dƥ��ʱ�����ж�
//    <i>1: ����PWM������������ʱ��PWM0Dƥ��ʱ�����ж�
// <q0.1> PTDD0IE_����PWM������������ʱ��PWM0Dƥ��ʱ�����ж�
//<i>ֻ�����Ķ���ģʽ����Ч


// <q0.2> PTUD1IE_����PWM������������ʱ��PWM1Dƥ��ʱ�����ж�


// <q0.3> PTDD1IE_����PWM������������ʱ��PWM1Dƥ��ʱ�����ж�
//<i>ֻ�����Ķ���ģʽ����Ч


// <q0.4> PTUD2IE_����PWM������������ʱ��PWM2Dƥ��ʱ�����ж�


// <q0.5> PTDD2IE_����PWM������������ʱ��PWM2Dƥ��ʱ�����ж�
//<i>ֻ�����Ķ���ģʽ����Ч


// <q0.6> PWMZIE_����PWMʱ�����㴥���ж�


// <q0.7> PWMPIE_����PWMʱ������ƥ�䴥���ж�
//<i>ֻ�����Ķ���ģʽ����Ч


// <q0.8> FLTIE_�����ж�����λ
//    <i>0: ��ֹ���ϼ���ж�
//    <i>1: �������ϼ���ж�
// <q0.9> FLTCMP0IE_CMP0�����ж�����λ
//    <i>0: ��ֹ���ϼ���ж�
//    <i>1: �������ϼ���ж�
// <q0.10> FLTCMP1IE_CMP1�����ж�����λ
//    <i>0: ��ֹ���ϼ���ж�
//    <i>1: �������ϼ���ж�
// <q0.11> OIE_�����·���ж�����λ
//    <i>0: ��ֹ�ж�����
//    <i>1: �����ж�����
// <q0.12> OSTDIE_����ֹͣ����PWM����ж�ʹ��λ
//    <i>0: ��ֹ�ж�����
//    <i>1: �����ж�����
//</h>

#define     CFG_MCM_PWMINTEN_INIT 0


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
//PWMRLDEN_�Ĵ����޸ĺ����ؿ��ƼĴ���
//    0x55:����������ģ��Ĵ������޸�
//    0xAA:����ģ�������ļĴ���������
//    PWMģ��ļĴ����������жϱ�־�Ĵ���PWMINTF���ֶ����ƼĴ���PMANUALCON2��FLTCON��POSCR��POSTDCR�⣬�����Ĵ������޸�������������ֻ�е�PWMRLDEN = 0x55ʱ�����������޸ģ������޸���Ч
//    PWMģ������һЩ�Ĵ������л���Ĵ���������ռ�ձȼĴ���PWMxD&PWMx1D�����ڼĴ���PWMP��PWMʱ��Ԥ��Ƶ�Ĵ���PWMPSQ�����Ƶ�Ĵ���POSTPS[2:0]@ PWMCON1��Dutyѡ��Ĵ���PDCONx@PWMCON1���Գ��Կ��ƼĴ���PWMSYM@PWMCON1�������Ĵ���PWMDTxx���ȽϼĴ�������AD����λCMPx@PWMCON2��PWM�¼������Ĵ���PWMCMPx��


#define CFG_MCM_PWMRLDEN_INIT	0x0


//<h>PWM������������
//<i>PSCON
//<i>0x080 b31~12 b11~10    b9~8      b7 b6~4   b3 b2   b1      b0       
//<i>PSCON -      MINSELECT MAXSELECT -  SECTOR -  OVER STATRUN SHIFTRUN 


// <o0.8..9> MAXSELECT_����ʱ�������ޱȽ�ֵ�ȽϺ�PWMռ�ձ�ֵѡ��λ
//    <0=>�κ�ʱ��PWMxռ�ձȣ�PWMxD����ֵ������
//    <1=>��PWMxD���ڵ���PWMDMAXʱ��PWMxD���޸�ΪPWMDMAX�����򲻱�
//    <2=>��PWMxD���ڵ���PWMDMAXʱ��PWMxD���޸�Ϊ����ֵPWMP�����򲻱�
// <o0.10..11> MINSELECT_����ʱ�������ޱȽ�ֵ�ȽϺ�PWMռ�ձ�ֵѡ��λ
//    <0=>�κ�ʱ��PWMxռ�ձȣ�PWMxD����ֵ������
//    <1=>��PWMxDС�ڵ���PWMDMINʱ��PWMxD���޸�ΪPWMDMIN�����򲻱�
//    <2=>��PWMxDС�ڵ���PWMDMINʱ��PWMxD���޸�Ϊ0�����򲻱�
#define     CFG_MCM_PSCON_H_INIT 2560
#define CFG_MCM_PSCON_INIT	(CFG_MCM_PSCON_L_INIT|CFG_MCM_PSCON_H_INIT)
// PWMDMAX_PWMռ�ձ����ޱȽϼĴ���
// <o> PWMDMAX_PWMռ�ձ����ޱȽ�ֵ(0.1%) <0-1000> 
//PWMDMAX
//0x080   b31~16 b15~0   
//PWMDMAX -      PWMDMAX 
#define     CFG_MCM_PWMDMAX_VALUE 980
// PWMDMIN_PWMռ�ձ����ޱȽϼĴ���
// <o> PWMDMIN_PWMռ�ձ����ޱȽ�ֵ(0.1%) <0-1000> 
//PWMDMIN
//0x084   b31~16 b15~0   
//PWMDMIN -      PWMDMIN 
#define     CFG_MCM_PWMDMIN_VALUE 20


// <o> PWMDCMP1_PWMռ�ձ�������С��������Ĵ���1 <0-65535>
//<i>PWMDCMP1
//<i>0x088    b31~16 b15~0    
//<i>PWMDCMP1 -      PWMDCMP1 
#define     CFG_MCM_PWMDCMP1_INIT 330


// <o0> PWMDCMP2_PWMռ�ձ�������С��������Ĵ���2 <0-65535>
//<i>PWMDCMP2
//<i>0x08C    b31~16 b15~0    
//<i>PWMDCMP2 -      PWMDCMP2 
#define     CFG_MCM_PWMDCMP2_INIT 330
//</h>


//<h>����������
//<e0.12>����������Ƚ������ź�0ʹ��
//<i>0x094  b31~14 b13~12 b11 b10      b9       b8       b7~4  b3~0   
//<i>SC0CON -      SCEN   SCS SCPWM2EN SCPWM1EN SCPWM0EN SCDEB SCTIME  
//SCEN_SC0��������������ʹ��
// <o0.12..13> SCEN_������0���ܿ���λ
//    <0=>������0���ܽ�ֹ
//    <1=>SC0����������Ϊ������0����
//    <2=>CMP0�����Ϊ������0���룬�ߵ�ƽ��Ч
//    <3=>CMP1�����Ϊ������0���룬�ߵ�ƽ��Ч
// <o0.11> SCS_������SC0��Ч��ƽѡ��λ
//    <0=>SC0����ߵ�ƽ��Ч
//    <1=>SC0����͵�ƽ��Ч
// <q0.8> SCPWM0EN_SC0����PWM0ʹ��
// <q0.9> SCPWM1EN_SC0����PWM1ʹ��
// <q0.10> SCPWM2EN_SC0����PWM2ʹ��
// <o0.0..3> SCTIME_����ʱ��ѡ��λ
//    <0=>��һ������ƥ��ʱ�ָ�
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
//    <15=>�ֶ��ָ�MCM�����ͨ�����SC0STATC@PWMINTF
// <o0.4..7> SCDEB_������SC0�����˲�����ѡ��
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
//   <i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//   <i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�������2������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��


//</e>
#define     CFG_MCM_SC0CON_INIT 0
//<e0.12>����������Ƚ������ź�1ʹ��
//<i>0x098  b31~14 b13~12 b11 b10      b9       b8       b7~4  b3~0   
//<i>SC1CON -      SCEN   SCS SCPWM2EN SCPWM1EN SCPWM0EN SCDEB SCTIME 
// <o0.12..13> SCEN_������1���ܿ���λ
//    <0=>������1���ܽ�ֹ
//    <1=>SC1����������Ϊ������1����
//    <2=>CMP0�����Ϊ������1���룬�ߵ�ƽ��Ч
//    <3=>CMP1�����Ϊ������1���룬�ߵ�ƽ��Ч
// <o0.11> SCS_������SC1��Ч��ƽѡ��λ
//    <0=>SC1����ߵ�ƽ��Ч
//    <1=>SC1����͵�ƽ��Ч
// <q0.8> SCPWM0EN_SC1����PWM0ʹ��
// <q0.9> SCPWM1EN_SC1����PWM1ʹ��
// <q0.10> SCPWM2EN_SC1����PWM2ʹ��
// <o0.0..3> SCTIME_����ʱ��ѡ��λ
//    <0=>��һ������ƥ��ʱ�ָ�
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
//    <15=>�ֶ��ָ�MCM�����ͨ�����SC0STATC@PWMINTF
// <o0.4..7> SCDEB_������SC1�����˲�����ѡ��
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
//   <i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//   <i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�������2������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��


//</e>
#define     CFG_MCM_SC1CON_INIT 0


//<e0.12>����������Ƚ������ź�2ʹ��
//<i>0x09C  b31~14 b13~12 b11 b10      b9       b8       b7~4  b3~0   
//<i>SC2CON -      SCEN   SCS SCPWM2EN SCPWM1EN SCPWM0EN SCDEB SCTIME 
// <o0.12..13> SCEN_������2���ܿ���λ
//    <0=>������2���ܽ�ֹ
//    <1=>SC2����������Ϊ������2����
//    <2=>CMP0�����Ϊ������2���룬�ߵ�ƽ��Ч
//    <3=>CMP1�����Ϊ������2���룬�ߵ�ƽ��Ч
// <o0.11> SCS_������SC2��Ч��ƽѡ��λ
//    <0=>SC2����ߵ�ƽ��Ч
//    <1=>SC2����͵�ƽ��Ч
// <q0.8> SCPWM0EN_SC2����PWM0ʹ��
// <q0.9> SCPWM1EN_SC2����PWM1ʹ��
// <q0.10> SCPWM2EN_SC2����PWM2ʹ��
// <o0.0..3> SCTIME_����ʱ��ѡ��λ
//    <0=>��һ������ƥ��ʱ�ָ�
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
//    <15=>�ֶ��ָ�MCM�����ͨ�����SC0STATC@PWMINTF
// <o0.4..7> SCDEB_������SC2�����˲�����ѡ��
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
//    <i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//    <i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�������2������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��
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
#define     CFG_PCA_EN          0
//***********************************************************/
//<e>PCA0
#define     CFG_PCA0_EN         0
//<i>CR_PCAx ʹ�ܼĴ���
//<i>0x000 b31~1 b0  
//<i>CR    -     PEN 
// <q0.0> PEN_PCAx ������/��ʱ�����п���λ
//  <i>0: ��ֹPCAx������/��ʱ��
//  <i>1: ����PCAx������/��ʱ��
#define     CFG_PCA0_CR_INIT    0


//<e>����Ƶ��ռ�ձ��Զ�����PR��CCRx
//<i>�÷�ʽ������PCAx����ģʽ����
#define     CFG_PCA_C0_EN       0


// <o> PCA0Ƶ�� (0-100000Hz) <0-100000> 
#define     CFG_PCA_PCA0_PR_F   1000
//<o0>PCA0A:  PCA0A���/�Ƚ�/����ռ�ձ� (0.1%) <0-1000>
#define     CFG_PCA_PCA0A_DUTY  400
//<o0>PCA0B:  PCA0B���/�Ƚ�/����ռ�ձ� (0.1%) <0-1000>
#define     CFG_PCA_PCA0B_DUTY  200
//<o0>PCA0C:  PCA0C���/�Ƚ�/����ռ�ձ� (0.1%) <0-1000>
#define     CFG_PCA_PCA0C_DUTY  300
//</e>


//<e>���ü�������PR��CCRx
//<i>�÷�ʽ������PCAx����ģʽ����
#define     CFG_PCA0_E0_EN      1


//<h>PR_PCAx ��������ֵ
//<i>0x018 b31~16 b15~0 
//<i>PR    PRH    PRL   
// <o0.0..15> PRL_PCAx �������ֵ���ֽڣ�LSB��<0-0xFFFF> 
// <o0.16..31> PRH_PCAx �������ֵ���ֽڣ�MSB��<0-0xFFFF> 
#define     CFG_PCA0_PR         0
//</h>


//<h>CCR0_PCAx �Ƚ�/��׽ģ��0��׽ֵ
//<i>0x028 b31~16 b15~0 
//<i>CCR0  CCR0H  CCR0L 
// <o0.0..15> CCR0L_PCAx �Ƚ�/��׽ģ��0�Ĵ������ֽ� <0-0xFFFF>
// <o0.16..31> CCR0H_PCAx �Ƚ�/��׽ģ��0�Ĵ������ֽ�<0-0xFFFF>
//</h>
#define     CFG_PCA0_CCR0       0


//<h>CCR1_PCAx �Ƚ�/��׽ģ��1��׽ֵ
//<i>0x02C b31~16 b15~0 
//<i>CCR1  CCR1H  CCR1L 
// <o0.0..15> CCR1L_PCAx �Ƚ�/��׽ģ��1�Ĵ������ֽڣ�LSB��<0-0xFFFF>
// <o0.16..31> CCR1H_PCAx �Ƚ�/��׽ģ��1�Ĵ������ֽڣ�MSB��<0-0xFFFF>
//</h>
#define     CFG_PCA0_CCR1       0


//<h>CCR2_PCAx �Ƚ�/��׽ģ��2��׽ֵ
//<i>0x030 b31~16 b15~0 
//<i>CCR2  CCR2H  CCR2L 
// <o0.0..15> CCR2L_PCAx �Ƚ�/��׽ģ��2�Ĵ������ֽڣ�LSB��<0-0xFFFF> 
// <o0.16..31> CCR2H_PCAx �Ƚ�/��׽ģ��2�Ĵ������ֽڣ�MSB��<0-0xFFFF>
//</h>
#define     CFG_PCA0_CCR2       0
//</e>


//<i>PSC_Ԥ��Ƶ��
//<i>0x014 b31~16 b15~0 
//<i>PSC   -      PSC   
// <o0.0..15> PSC_Ԥ��Ƶ�� <0-0xFFFF>
#define     CFG_PCA0_PSC_INIT   0
// <o0.0..2> CPS_PCAx������/��ʱ��ʱ��ѡ�� 
//    <0=>PCLKʱ��
//    <1=>PCAxECI�½���
//    <2=>RC128K
// <o0.6> SDEN_PCAx ����ģʽѡ��λ
//    <0=>PCAx���ϼ�������ݲ���ģʽ
//    <1=>PCAx���������������ǲ���ģʽ
//    <i>PCAx���������ϼ�������ݲ���ģʽ, ��ʱ��PCAx�����Ƚϲ�׽ģ�������ģʽ������ֹ
//    <i>PCAx���������������������ǲ���ģʽ����ʱ��PCAx�����Ƚϲ�׽ģ��ľ�ݲ�ģʽ������ֹ


//<h>CNT_PCAx�������Ĵ���
//<i>0x010 b31~16 b15~0 
//<i>CNT   CNTH   CNTL  
// <o1.0..15> CNTL_PCAx������ֵ��16λ <0-0xFFFF>
// <o1.16..31> CNTH_PCAx������ֵ��16λ <0-0xFFFF>
//</h>


//<h>PCAx ��ʽ����
//<i>0x004 b31~20 b19~18 b17~16 b15 b14   b13   b12   b11 b10~9  b8  b7  b6   b5~3 b2~0 
//<i>CFGR  -      SYN    ECF    PUE CC2UE CC1UE CC0UE -   ADTSEL PIE CIE SDEN -    CPS  


//<i>��PCAx�趨Ϊ����ģʽ�е�һ��ʱ���Ƚϲ�׽ģ�����һ��б��ģʽ��ʹ������Ҳ����Ч�ġ�
// <q0.7> CIE_PCAx������/��ʱ������ж�����λ
//    <i>0: ��ֹ����������ж�
//    <i>1: ��CIF����λʱ������ PCAx������/��ʱ��������ж�����
//��λ��PCAx������/��ʱ�������CIF���жϵ�����λ
// <q0.8> PIE_PCAx������/��ʱ�������ж�����λ
//    <i>0: ��ֹ�����������ж�
//    <i>1: ��PIF����λʱ������ PCAx������/��ʱ�����ڵ��ж�����
//��λ��PCAx������/��ʱ�����ڣ�PIF���жϵ�����λ
// <o0.12> CC0UE_PCAx�Ƚ�ģ��0��������ʹ��λ
//    <0=>д�뵽CCR0��ֵ����һ��������Ч
//    <1=>д�뵽CCR0��ֵ������Ч
// <o0.13> CC1UE_PCAx�Ƚ�ģ��1��������ʹ��λ
//    <0=>д�뵽CCR1��ֵ����һ��������Ч
//    <1=>д�뵽CCR1��ֵ������Ч
// <o0.14> CC2UE_PCAx�Ƚ�ģ��2��������ʹ��λ
//    <0=>д�뵽CCR2��ֵ����һ��������Ч
//    <1=>д�뵽CCR2��ֵ������Ч
// <o0.15> PUE_PCAx����ֵ��������ʹ��λ
//    <0=>д�뵽PR�Ĵ�����ֵ����һ��������Ч
//    <1=>д�뵽PR�Ĵ�����ֵ������Ч
// <o0.16..17> ECF_PCAx_ECI�����ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ8*PCLK
//    <2=>�˲�ʱ��Ϊ16*PCLK
//    <3=>�˲�ʱ��Ϊ32*PCLK
// <o0.18..19> SYN_PCAx_ͬ��ʹ��λ
//    <0=>��ͬ������
//    <1=>PENλ����1����0����һPCAģ��ͬ������
//    <2=>PENλ����1����0��MCM��ʹ��λͬ������
// <o0.9..10> ADTSEL_PCAx����ADCѡ��λ
//    <0=>������ADC
//    <1=>���������ϼ������Դ���ADC
//    <2=>���������¼�������ADC
//    <3=>����������/���¼��������Դ���ADC
//<i>ADTSELΪ10b��11bֻ����SDEN=1ʱ����Ч��SDENΪ0ʱ����ADTSELΪ1xb�൱��00b
//<i>ADTR_�Ƚϴ����Ĵ���
//<i>0x038 b31~0 
//<i>ADTR  DATA  
// <o2.0..31> DATA_����ADC�ȽϼĴ���
//<i>�˼Ĵ�������ֵ�������ƥ��ʱ���ᴥ��ADCת���� <0-0xFFFFFFFF>
//</h>


#define     CFG_PCA0_CFGR_INIT  61447
#define     CFG_PCA0_CNT_INIT   0
#define     CFG_PCA0_ADTR_INIT  0


//<h>CCMR0_PCAxA ��׽/�Ƚ�ģ��0���ƼĴ���
//<i>0x01C b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR0 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_�Ƚ�/��׽ģ�鹦��ʹ��λ
//    <i>0: ��ֹ�Ƚ�/��׽ģ��0
//    <i>1: ʹ�ܱȽ�/��׽ģ��0
// <o0.4..7>  PCAxģʽѡ��λ
//    <0=>��׽��ʽ�������ش���
//		<2=>��׽��ʽ���ڸ��ش���
//  	<3=>��׽��ʽ���������ش���
//    <4=>�Ƚ�ƥ��,����ƥ��
//    <6=>�Ƚ�ƥ��,����ƥ��
//    <8=>Ƶ�����ģʽ
//  	<12=>PWM���ģʽ��16λPWM1ģʽ
//  	<13=>PWM���ģʽ��32λPWM2ģʽ
//  	<14=>PWM���ģʽ��32λPWM3ģʽ
//  	<15=>PWM���ģʽ��32λPWM4ģʽ
// <o0.2> TCP_�����������λ
//    <0=>��ʼ��ƽΪ�ߵ�ƽ
//    <1=>��ʼ��ƽΪ�͵�ƽ
// <q0.0> CCIE_��׽/�Ƚϱ�־�ж�����λ
//    <i>0: ��ֹ�Ƚϲ�׽/����Ƚ��ж�
//    <i>1: ��ֹ�Ƚϲ�׽/����Ƚ��жϣ��� CCIFλ����1ʱ��������׽/�Ƚϱ�־���ж�����
// <o0.8> CC_������ʱ���������ʹ��λ
//    <0=>���������¼�ʱ�����������ֵ
//    <1=>���������¼�ʱ���������ֵ
// <o0.9..11> ICF_PCAxA���벶׽�ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ40*PCLK
//    <2=>�˲�ʱ��Ϊ80*PCLK
//    <3=>�˲�ʱ��Ϊ160*PCLK
//    <4=>�˲�ʱ��Ϊ320*PCLK
//    <5=>�˲�ʱ��Ϊ640*PCLK
//    <6=>�˲�ʱ��Ϊ1280*PCLK
//    <7=>�˲�ʱ��Ϊ2560*PCLK
//<i>����Mode0ģʽ����Ч
// <o0.12> CSSEL_����Դѡ��λ
//    <0=>ѡ��PCAxA��Ϊ��������Դ
//    <1=>ѡ��Ƚ���0��C0OUT0��Ϊ��������Դ
//<i>��λֻ�ڲ���ģʽ����Ч��SM=00��������ģʽ�²�������Ϊ1
//</h>

#define     CFG_PCA0_CCMR0_INIT 572


//<h>CCMR1_PCAxB ��׽/�Ƚ�ģ��1���ƼĴ���
//<i>0x020 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR1 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_�Ƚ�/��׽ģ�鹦��ʹ��λ
//    <i>0: ��ֹ�Ƚ�/��׽ģ��0
//    <i>1: ʹ�ܱȽ�/��׽ģ��0
// <o0.4..7> PCAxģʽѡ��λ
//    <0=>��׽��ʽ�������ش���
//		<2=>��׽��ʽ���ڸ��ش���
//  	<3=>��׽��ʽ���������ش���
//    <4=>�Ƚ�ƥ��,����ƥ��
//    <6=>�Ƚ�ƥ��,����ƥ��
//    <8=>Ƶ�����ģʽ
//  	<12=>PWM���ģʽ��16λPWM1ģʽ
//  	<13=>PWM���ģʽ��32λPWM2ģʽ
//  	<14=>PWM���ģʽ��32λPWM3ģʽ
//  	<15=>PWM���ģʽ��32λPWM4ģʽ
// <o0.2> TCP_�����������λ
//    <0=>��ʼ��ƽΪ�ߵ�ƽ
//    <1=>��ʼ��ƽΪ�͵�ƽ
// <q0.0> CCIE_��׽/�Ƚϱ�־�ж�����λ
//    <i>0: ��ֹ�Ƚϲ�׽/����Ƚ��ж�
//    <i>1: ��ֹ�Ƚϲ�׽/����Ƚ��жϣ��� CCIFλ����1ʱ��������׽/�Ƚϱ�־���ж�����
// <o0.8> CC_������ʱ���������ʹ��λ
//    <0=>���������¼�ʱ�����������ֵ
//    <1=>���������¼�ʱ���������ֵ
// <o0.9..11> ICF_PCAxB���벶׽�ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ40*PCLK
//    <2=>�˲�ʱ��Ϊ80*PCLK
//    <3=>�˲�ʱ��Ϊ160*PCLK
//    <4=>�˲�ʱ��Ϊ320*PCLK
//    <5=>�˲�ʱ��Ϊ640*PCLK
//    <6=>�˲�ʱ��Ϊ1280*PCLK
//    <7=>�˲�ʱ��Ϊ2560*PCLK
//<i>����Mode0ģʽ����Ч
// <o0.12> CSSEL_����Դѡ��λ
//    <0=>ѡ��PCAxB��Ϊ��������Դ
//    <1=>ѡ��Ƚ���0��C0OUT0��Ϊ��������Դ
//<i>��λֻ�ڲ���ģʽ����Ч��SM=00��������ģʽ�²�������Ϊ1
//</h>
#define     CFG_PCA0_CCMR1_INIT 572


//<h>CCMR2_PCAxC ��׽/�Ƚ�ģ��2���ƼĴ���
//<i>0x024 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR2 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_�Ƚ�/��׽ģ�鹦��ʹ��λ
//    <i>0: ��ֹ�Ƚ�/��׽ģ��0
//    <i>1: ʹ�ܱȽ�/��׽ģ��0
// <o0.4..7> PCAxģʽѡ��λ
//    <0=>��׽��ʽ�������ش���
//		<2=>��׽��ʽ���ڸ��ش���
//  	<3=>��׽��ʽ���������ش���
//    <4=>�Ƚ�ƥ��,����ƥ��
//    <6=>�Ƚ�ƥ��,����ƥ��
//    <8=>Ƶ�����ģʽ
//  	<12=>PWM���ģʽ��16λPWM1ģʽ
//  	<13=>PWM���ģʽ��32λPWM2ģʽ
//  	<14=>PWM���ģʽ��32λPWM3ģʽ
//  	<15=>PWM���ģʽ��32λPWM4ģʽ
// <o0.2> TCP_�����������λ
//    <0=>��ʼ��ƽΪ�ߵ�ƽ
//    <1=>��ʼ��ƽΪ�͵�ƽ
// <q0.0> CCIE_��׽/�Ƚϱ�־�ж�����λ
//    <i>0: ��ֹ�Ƚϲ�׽/����Ƚ��ж�
//    <i>1: ��ֹ�Ƚϲ�׽/����Ƚ��жϣ��� CCIFλ����1ʱ��������׽/�Ƚϱ�־���ж�����
// <o0.8> CC_������ʱ���������ʹ��λ
//    <0=>���������¼�ʱ�����������ֵ
//    <1=>���������¼�ʱ���������ֵ
// <o0.9..11> ICF_PCAxC���벶׽�ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ40*PCLK
//    <2=>�˲�ʱ��Ϊ80*PCLK
//    <3=>�˲�ʱ��Ϊ160*PCLK
//    <4=>�˲�ʱ��Ϊ320*PCLK
//    <5=>�˲�ʱ��Ϊ640*PCLK
//    <6=>�˲�ʱ��Ϊ1280*PCLK
//    <7=>�˲�ʱ��Ϊ2560*PCLK
//<i>����Mode0ģʽ����Ч
// <o0.12> CSSEL_����Դѡ��λ
//    <0=>ѡ��PCAxC��Ϊ��������Դ
//    <1=>ѡ��Ƚ���0��C0OUT0��Ϊ��������Դ
//<i>��λֻ�ڲ���ģʽ����Ч��SM=00��������ģʽ�²�������Ϊ1
//</h>
#define     CFG_PCA0_CCMR2_INIT 572


#define CFG_PCA0_FLTWPR_INIT	0x0
//<h>FLTCR_PWM0/1/2���ϼ�Ᵽ���Ĵ���
//<i>0x040 b31~15 b14   b13~12 b11    b10    b9~8    b7~4    b3     b2    b1   b0      
//<i>FLTCR -      FLTIE FOUT   FLTSYN FLT1EN FLT1SEL FLT2DEB FLT2EN FLT2S FLTM FLTSTAT 
// <o0.10> FLT1EN_���ϼ��1���ܿ���λ
//    <0=>���ϼ��1���ܽ�ֹ
//    <1=>���ϼ��1���ܴ򿪣�����Դ����ѡ��Ƚ���0��Ƚ���1
// <o0.8..9> FLT1SEL_���ϼ��1����Դѡ�����λ
//    <0=>�Ƚ���0�˲���������ΪPCA���ϼ��1����Դ���ߵ�ƽ��Ч
//    <1=>�Ƚ���1�˲���������ΪPCA���ϼ��1����Դ���ߵ�ƽ��Ч
// <o0.3> FLT2EN_���ϼ��2���ܿ���λ
//    <0=>���ϼ��2���ܽ�ֹ
//    <1=>���ϼ��2���ܴ򿪣�����ԴΪFLT����
// <o0.2> FLT2S_���ϼ��2��Ч��ƽѡ��λ
//    <0=>FLT����ߵ�ƽ��Ч
//    <1=>FLT����͵�ƽ��Ч
// <o0.4..7> FLT2DEB_���ϼ��2�����˲�����ѡ��
//    <0=>���˲�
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
//<i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//<i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�����������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��
// <o0.1> FLTM_��⹦��ģʽѡ��
//    <0=>����ģʽ
//    <1=>���ģʽ
// <q0.11> FLTSYN_���ϼ��ͬ������λ
//  <i>0: ���ϼ��ͬ�����ƽ�ֹ
//  <i>1: ���ϼ��ͬ������ʹ��
//<i>��PCAx�Ĵ�λΪ1ʱ����һ��PCA�Ĺ��ϼ�⣨�������ϼ��1�͹��ϼ��2��������ͬʱ����PCA�������ΪԤ�����õ�״̬
// <o0.12..13> FOUT_���Ϸ��������״̬ѡ��λ
//    <0=>�������̬
//    <2=>����͵�ƽ
//    <3=>����ߵ�ƽ
// <q0.14> FLTIE_�����ж�����λ
//    <i>0: ��ֹ���ϼ���ж�
//    <i>1: �������ϼ���ж�


//<i>����ģʽ������⵽����������Ч��FLTSTAT ��Ӳ����1��PCA�Ĳ��ν�����ֹͣ����������������Ϊ��Чʱ״̬���ֲ��䣬ֻ�е�FLTSTAT����������󣬲��βŻ��ڷ�������¼�ʱ�ָ������������������һֱ��ЧʱFLTSTAT�޷������������
//<i>���ģʽ��PCA�Ĳ������ֱ���ɹ��ϼ������������ƣ��������������Ч��FLTSTAT��Ӳ����1�������ر�PCA�Ĳ��������������������Ϊ��Ч��FLTSTAT�Զ���0��PCAxA/B/C���ν��ڷ�������¼�ʱ�Զ��ָ����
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
//<i>CR_PCAx ʹ�ܼĴ���
//<i>0x000 b31~1 b0  
//<i>CR    -     PEN 
// <q0.0> PEN_PCAx ������/��ʱ�����п���λ
//  <i>0: ��ֹPCAx������/��ʱ��
//  <i>1: ����PCAx������/��ʱ��
#define     CFG_PCA1_CR_INIT    0
//<e>����Ƶ��ռ�ձ��Զ�����PR��CCRx
//<i>�÷�ʽ������PCAx����ģʽ����
#define     CFG_PCA_C1_EN       1


// <o> PCA1Ƶ�� (0-100000Hz) <0-100000> 
#define     CFG_PCA_PCA1_PR_F   1000
//<o0>PCA1A:  PCA1A���/�Ƚ�/����ռ�ձ� (0.1%) <0-1000>
#define     CFG_PCA_PCA1A_DUTY  400
//<o0>PCA1B:  PCA1B���/�Ƚ�/����ռ�ձ� (0.1%) <0-1000>
#define     CFG_PCA_PCA1B_DUTY  200
//<o0>PCA1C:  PCA1C���/�Ƚ�/����ռ�ձ� (0.1%) <0-1000>
#define     CFG_PCA_PCA1C_DUTY  300
//</e>


//<e>���ü�������PR��CCRx
//<i>�÷�ʽ������PCAx����ģʽ����
#define     CFG_PCA1_E0_EN      0


//<h>PR_PCAx ��������ֵ
//<i>0x018 b31~16 b15~0 
//<i>PR    PRH    PRL   
// <o0.0..15> PRL_PCAx �������ֵ���ֽڣ�LSB��<0-0xFFFF> 
// <o0.16..31> PRH_PCAx �������ֵ���ֽڣ�MSB��<0-0xFFFF> 
#define     CFG_PCA1_PR         0
//</h>


//<h>CCR0_PCAx �Ƚ�/��׽ģ��0��׽ֵ
//<i>0x028 b31~16 b15~0 
//<i>CCR0  CCR0H  CCR0L 
// <o0.0..15> CCR0L_PCAx �Ƚ�/��׽ģ��0�Ĵ������ֽ�<0-0xFFFF> 
// <o0.16..31> CCR0H_PCAx �Ƚ�/��׽ģ��0�Ĵ������ֽ�<0-0xFFFF> 
//</h>
#define     CFG_PCA1_CCR0       0


//<h>CCR1_PCAx �Ƚ�/��׽ģ��1��׽ֵ
//<i>0x02C b31~16 b15~0 
//<i>CCR1  CCR1H  CCR1L 
// <o0.0..15> CCR1L_PCAx �Ƚ�/��׽ģ��1�Ĵ������ֽڣ�LSB��<0-0xFFFF> 
// <o0.16..31> CCR1H_PCAx �Ƚ�/��׽ģ��1�Ĵ������ֽڣ�MSB��<0-0xFFFF> 
//</h>
#define     CFG_PCA1_CCR1       0


//<h>CCR2_PCAx �Ƚ�/��׽ģ��2��׽ֵ
//<i>0x030 b31~16 b15~0 
//<i>CCR2  CCR2H  CCR2L 
// <o0.0..15> CCR2L_PCAx �Ƚ�/��׽ģ��2�Ĵ������ֽڣ�LSB��<0-0xFFFF> 
// <o0.16..31> CCR2H_PCAx �Ƚ�/��׽ģ��2�Ĵ������ֽڣ�MSB��<0-0xFFFF> 
//</h>
#define     CFG_PCA1_CCR2       0
//</e>


//<i>PSC_Ԥ��Ƶ��
//<i>0x014 b31~16 b15~0 
//<i>PSC   -      PSC   
// <o0.0..15> PSC_Ԥ��Ƶ�� <0-0xFFFF>
#define     CFG_PCA1_PSC_INIT   0
// <o0.0..2> CPS_PCAx������/��ʱ��ʱ��ѡ�� 
//    <0=>PCLKʱ��
//    <1=>PCAxECI�½���
//    <2=>RC128K
// <o0.6> SDEN_PCAx ����ģʽѡ��λ
//    <0=>PCAx���ϼ�������ݲ���ģʽ
//    <1=>PCAx���������������ǲ���ģʽ
//    <i>PCAx���������ϼ�������ݲ���ģʽ, ��ʱ��PCAx�����Ƚϲ�׽ģ�������ģʽ������ֹ
//    <i>PCAx���������������������ǲ���ģʽ����ʱ��PCAx�����Ƚϲ�׽ģ��ľ�ݲ�ģʽ������ֹ


//<h>CNT_PCAx�������Ĵ���
//<i>0x010 b31~16 b15~0 
//<i>CNT   CNTH   CNTL  
// <o1.0..15> CNTL_PCAx������ֵ��16λ <0-0xFFFF>
// <o1.16..31> CNTH_PCAx������ֵ��16λ <0-0xFFFF>
//</h>


//<h>PCAx ��ʽ����
//<i>0x004 b31~20 b19~18 b17~16 b15 b14   b13   b12   b11 b10~9  b8  b7  b6   b5~3 b2~0 
//<i>CFGR  -      SYN    ECF    PUE CC2UE CC1UE CC0UE -   ADTSEL PIE CIE SDEN -    CPS  


//<i>��PCAx�趨Ϊ����ģʽ�е�һ��ʱ���Ƚϲ�׽ģ�����һ��б��ģʽ��ʹ������Ҳ����Ч�ġ�
// <q0.7> CIE_PCAx������/��ʱ������ж�����λ
//    <i>0: ��ֹ����������ж�
//    <i>1: ��CIF����λʱ������ PCAx������/��ʱ��������ж�����
//��λ��PCAx������/��ʱ�������CIF���жϵ�����λ
// <q0.8> PIE_PCAx������/��ʱ�������ж�����λ
//    <i>0: ��ֹ�����������ж�
//    <i>1: ��PIF����λʱ������ PCAx������/��ʱ�����ڵ��ж�����
//��λ��PCAx������/��ʱ�����ڣ�PIF���жϵ�����λ
// <o0.12> CC0UE_PCAx�Ƚ�ģ��0��������ʹ��λ
//    <0=>д�뵽CCR0��ֵ����һ��������Ч
//    <1=>д�뵽CCR0��ֵ������Ч
// <o0.13> CC1UE_PCAx�Ƚ�ģ��1��������ʹ��λ
//    <0=>д�뵽CCR1��ֵ����һ��������Ч
//    <1=>д�뵽CCR1��ֵ������Ч
// <o0.14> CC2UE_PCAx�Ƚ�ģ��2��������ʹ��λ
//    <0=>д�뵽CCR2��ֵ����һ��������Ч
//    <1=>д�뵽CCR2��ֵ������Ч
// <o0.15> PUE_PCAx����ֵ��������ʹ��λ
//    <0=>д�뵽PR�Ĵ�����ֵ����һ��������Ч
//    <1=>д�뵽PR�Ĵ�����ֵ������Ч
// <o0.16..17> ECF_PCAx_ECI�����ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ8*PCLK
//    <2=>�˲�ʱ��Ϊ16*PCLK
//    <3=>�˲�ʱ��Ϊ32*PCLK
// <o0.18..19> SYN_PCAx_ͬ��ʹ��λ
//    <0=>��ͬ������
//    <1=>PENλ����1����0����һPCAģ��ͬ������
//    <2=>PENλ����1����0��MCM��ʹ��λͬ������
// <o0.9..10> ADTSEL_PCAx����ADCѡ��λ
//    <0=>������ADC
//    <1=>���������ϼ������Դ���ADC
//    <2=>���������¼�������ADC
//    <3=>����������/���¼��������Դ���ADC
//<i>ADTSELΪ10b��11bֻ����SDEN=1ʱ����Ч��SDENΪ0ʱ����ADTSELΪ1xb�൱��00b
//<i>ADTR_�Ƚϴ����Ĵ���
//<i>0x038 b31~0 
//<i>ADTR  DATA  
// <o2.0..31> DATA_����ADC�ȽϼĴ���
//<i>�˼Ĵ�������ֵ�������ƥ��ʱ���ᴥ��ADCת���� <0-0xFFFFFFFF>
//</h>


#define     CFG_PCA1_CFGR_INIT  0
#define     CFG_PCA1_CNT_INIT   0
#define     CFG_PCA1_ADTR_INIT  0


//<h>CCMR0_PCAxA ��׽/�Ƚ�ģ��0���ƼĴ���
//<i>0x01C b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR0 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_�Ƚ�/��׽ģ�鹦��ʹ��λ
//    <i>0: ��ֹ�Ƚ�/��׽ģ��0
//    <i>1: ʹ�ܱȽ�/��׽ģ��0
// <o0.4..7> PCAxģʽѡ��λ
//    <0=>��׽��ʽ�������ش���
//		<2=>��׽��ʽ���ڸ��ش���
//  	<3=>��׽��ʽ���������ش���
//    <4=>�Ƚ�ƥ��,����ƥ��
//    <6=>�Ƚ�ƥ��,����ƥ��
//    <8=>Ƶ�����ģʽ
//  	<12=>PWM���ģʽ��16λPWM1ģʽ
//  	<13=>PWM���ģʽ��32λPWM2ģʽ
//  	<14=>PWM���ģʽ��32λPWM3ģʽ
//  	<15=>PWM���ģʽ��32λPWM4ģʽ
// <o0.2> TCP_�����������λ
//    <0=>��ʼ��ƽΪ�ߵ�ƽ
//    <1=>��ʼ��ƽΪ�͵�ƽ
// <q0.0> CCIE_��׽/�Ƚϱ�־�ж�����λ
//    <i>0: ��ֹ�Ƚϲ�׽/����Ƚ��ж�
//    <i>1: ��ֹ�Ƚϲ�׽/����Ƚ��жϣ��� CCIFλ����1ʱ��������׽/�Ƚϱ�־���ж�����
// <o0.8> CC_������ʱ���������ʹ��λ
//    <0=>���������¼�ʱ�����������ֵ
//    <1=>���������¼�ʱ���������ֵ
// <o0.9..11> ICF_PCAxA���벶׽�ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ40*PCLK
//    <2=>�˲�ʱ��Ϊ80*PCLK
//    <3=>�˲�ʱ��Ϊ160*PCLK
//    <4=>�˲�ʱ��Ϊ320*PCLK
//    <5=>�˲�ʱ��Ϊ640*PCLK
//    <6=>�˲�ʱ��Ϊ1280*PCLK
//    <7=>�˲�ʱ��Ϊ2560*PCLK
//<i>����Mode0ģʽ����Ч
// <o0.12> CSSEL_����Դѡ��λ
//    <0=>ѡ��PCAxA��Ϊ��������Դ
//    <1=>ѡ��Ƚ���0��C0OUT0��Ϊ��������Դ
//<i>��λֻ�ڲ���ģʽ����Ч��SM=00��������ģʽ�²�������Ϊ1
//</h>

#define     CFG_PCA1_CCMR0_INIT 128


//<h>CCMR1_PCAxB ��׽/�Ƚ�ģ��1���ƼĴ���
//<i>0x020 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR1 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_�Ƚ�/��׽ģ�鹦��ʹ��λ
//    <i>0: ��ֹ�Ƚ�/��׽ģ��0
//    <i>1: ʹ�ܱȽ�/��׽ģ��0
// <o0.4..7> PCAxģʽѡ��λ
//    <0=>��׽��ʽ�������ش���
//		<2=>��׽��ʽ���ڸ��ش���
//  	<3=>��׽��ʽ���������ش���
//    <4=>�Ƚ�ƥ��,����ƥ��
//    <6=>�Ƚ�ƥ��,����ƥ��
//    <8=>Ƶ�����ģʽ
//  	<12=>PWM���ģʽ��16λPWM1ģʽ
//  	<13=>PWM���ģʽ��32λPWM2ģʽ
//  	<14=>PWM���ģʽ��32λPWM3ģʽ
//  	<15=>PWM���ģʽ��32λPWM4ģʽ
// <o0.2> TCP_�����������λ
//    <0=>��ʼ��ƽΪ�ߵ�ƽ
//    <1=>��ʼ��ƽΪ�͵�ƽ
// <q0.0> CCIE_��׽/�Ƚϱ�־�ж�����λ
//    <i>0: ��ֹ�Ƚϲ�׽/����Ƚ��ж�
//    <i>1: ��ֹ�Ƚϲ�׽/����Ƚ��жϣ��� CCIFλ����1ʱ��������׽/�Ƚϱ�־���ж�����
// <o0.8> CC_������ʱ���������ʹ��λ
//    <0=>���������¼�ʱ�����������ֵ
//    <1=>���������¼�ʱ���������ֵ
// <o0.9..11> ICF_PCAxB���벶׽�ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ40*PCLK
//    <2=>�˲�ʱ��Ϊ80*PCLK
//    <3=>�˲�ʱ��Ϊ160*PCLK
//    <4=>�˲�ʱ��Ϊ320*PCLK
//    <5=>�˲�ʱ��Ϊ640*PCLK
//    <6=>�˲�ʱ��Ϊ1280*PCLK
//    <7=>�˲�ʱ��Ϊ2560*PCLK
//<i>����Mode0ģʽ����Ч
// <o0.12> CSSEL_����Դѡ��λ
//    <0=>ѡ��PCAxB��Ϊ��������Դ
//    <1=>ѡ��Ƚ���0��C0OUT0��Ϊ��������Դ
//<i>��λֻ�ڲ���ģʽ����Ч��SM=00��������ģʽ�²�������Ϊ1
//</h>
#define     CFG_PCA1_CCMR1_INIT 128


//<h>CCMR2_PCAxC ��׽/�Ƚ�ģ��2���ƼĴ���
//<i>0x024 b31~13 b12   b11~9 b8 b7~6 b5~4 b3  b2  b1 b0   
//<i>CCMR2 -      CSSEL ICF   CC SM   FS   CEN TCP -  CCIE 
// <q0.3> CEN_�Ƚ�/��׽ģ�鹦��ʹ��λ
//    <i>0: ��ֹ�Ƚ�/��׽ģ��0
//    <i>1: ʹ�ܱȽ�/��׽ģ��0
// <o0.4..7> PCAxģʽѡ��λ
//    <0=>��׽��ʽ�������ش���
//		<2=>��׽��ʽ���ڸ��ش���
//  	<3=>��׽��ʽ���������ش���
//    <4=>�Ƚ�ƥ��,����ƥ��
//    <6=>�Ƚ�ƥ��,����ƥ��
//    <8=>Ƶ�����ģʽ
//  	<12=>PWM���ģʽ��16λPWM1ģʽ
//  	<13=>PWM���ģʽ��32λPWM2ģʽ
//  	<14=>PWM���ģʽ��32λPWM3ģʽ
//  	<15=>PWM���ģʽ��32λPWM4ģʽ
// <o0.2> TCP_�����������λ
//    <0=>��ʼ��ƽΪ�ߵ�ƽ
//    <1=>��ʼ��ƽΪ�͵�ƽ
// <q0.0> CCIE_��׽/�Ƚϱ�־�ж�����λ
//    <i>0: ��ֹ�Ƚϲ�׽/����Ƚ��ж�
//    <i>1: ��ֹ�Ƚϲ�׽/����Ƚ��жϣ��� CCIFλ����1ʱ��������׽/�Ƚϱ�־���ж�����
// <o0.8> CC_������ʱ���������ʹ��λ
//    <0=>���������¼�ʱ�����������ֵ
//    <1=>���������¼�ʱ���������ֵ
// <o0.9..11> ICF_PCAxC���벶׽�ź��˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ40*PCLK
//    <2=>�˲�ʱ��Ϊ80*PCLK
//    <3=>�˲�ʱ��Ϊ160*PCLK
//    <4=>�˲�ʱ��Ϊ320*PCLK
//    <5=>�˲�ʱ��Ϊ640*PCLK
//    <6=>�˲�ʱ��Ϊ1280*PCLK
//    <7=>�˲�ʱ��Ϊ2560*PCLK
//<i>����Mode0ģʽ����Ч
// <o0.12> CSSEL_����Դѡ��λ
//    <0=>ѡ��PCAxC��Ϊ��������Դ
//    <1=>ѡ��Ƚ���0��C0OUT0��Ϊ��������Դ
//<i>��λֻ�ڲ���ģʽ����Ч��SM=00��������ģʽ�²�������Ϊ1
//</h>
#define     CFG_PCA1_CCMR2_INIT 128


#define CFG_PCA1_FLTWPR_INIT	0x0
//<h>FLTCR_PWM0/1/2���ϼ�Ᵽ���Ĵ���
//<i>0x040 b31~15 b14   b13~12 b11    b10    b9~8    b7~4    b3     b2    b1   b0      
//<i>FLTCR -      FLTIE FOUT   FLTSYN FLT1EN FLT1SEL FLT2DEB FLT2EN FLT2S FLTM FLTSTAT 
// <o0.10> FLT1EN_���ϼ��1���ܿ���λ
//    <0=>���ϼ��1���ܽ�ֹ
//    <1=>���ϼ��1���ܴ򿪣�����Դ����ѡ��Ƚ���0��Ƚ���1
// <o0.8..9> FLT1SEL_���ϼ��1����Դѡ�����λ
//    <0=>�Ƚ���0�˲���������ΪPCA���ϼ��1����Դ���ߵ�ƽ��Ч
//    <1=>�Ƚ���1�˲���������ΪPCA���ϼ��1����Դ���ߵ�ƽ��Ч
// <o0.3> FLT2EN_���ϼ��2���ܿ���λ
//    <0=>���ϼ��2���ܽ�ֹ
//    <1=>���ϼ��2���ܴ򿪣�����ԴΪFLT����
// <o0.2> FLT2S_���ϼ��2��Ч��ƽѡ��λ
//    <0=>FLT����ߵ�ƽ��Ч
//    <1=>FLT����͵�ƽ��Ч
// <o0.4..7> FLT2DEB_���ϼ��2�����˲�����ѡ��
//    <0=>���˲�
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
//<i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//<i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�����������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��
// <o0.1> FLTM_��⹦��ģʽѡ��
//    <0=>����ģʽ
//    <1=>���ģʽ
// <q0.11> FLTSYN_���ϼ��ͬ������λ
//  <i>0: ���ϼ��ͬ�����ƽ�ֹ
//  <i>1: ���ϼ��ͬ������ʹ��
//<i>��PCAx�Ĵ�λΪ1ʱ����һ��PCA�Ĺ��ϼ�⣨�������ϼ��1�͹��ϼ��2��������ͬʱ����PCA�������ΪԤ�����õ�״̬
// <o0.12..13> FOUT_���Ϸ��������״̬ѡ��λ
//    <0=>�������̬
//    <2=>����͵�ƽ
//    <3=>����ߵ�ƽ
// <q0.14> FLTIE_�����ж�����λ
//    <i>0: ��ֹ���ϼ���ж�
//    <i>1: �������ϼ���ж�


//<i>����ģʽ������⵽����������Ч��FLTSTAT ��Ӳ����1��PCA�Ĳ��ν�����ֹͣ����������������Ϊ��Чʱ״̬���ֲ��䣬ֻ�е�FLTSTAT����������󣬲��βŻ��ڷ�������¼�ʱ�ָ������������������һֱ��ЧʱFLTSTAT�޷������������
//<i>���ģʽ��PCA�Ĳ������ֱ���ɹ��ϼ������������ƣ��������������Ч��FLTSTAT��Ӳ����1�������ر�PCA�Ĳ��������������������Ϊ��Ч��FLTSTAT�Զ���0��PCAxA/B/C���ν��ڷ�������¼�ʱ�Զ��ָ����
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
//<i>CR_TIM���ƼĴ���
//<i>0x000 b31~16 b15    b14 b13~12 b11 b10 b9   b8     b7 b6 b5~4 b3  b2~1 b0  
//<i>CR    -      CASCEN -   ECF    -   TC  ETEN TRIGEN IE -  CLKS OPM -    STR 
// <o0.4..5> CLKS_TIMxʱ��Դ��ICLK��ѡ��λ
//    <0=>�ڲ�APBʱ�ӣ�PCLK��
//    <1=>Tn(n=7,8)�����룬�Զ�����
//    <2=>�ڲ�LSI 128KHz RC
//<i>����ʱ��16λTIM�Ĵ�λ��Ч��ֻ�����ԣ����λTIM�Ĵ�λһ��
// <o1>TIM7��ʼ����ֵ <0-0xFFFF>


// <o2>TIM7��������ֵ(us) <0-100000000>


//<i>PSQ_TIMԤ��Ƶ�Ĵ���
//<i>0x00C b31~16 b15~0 
//<i>PSQ   PSQH   PSQL  
// <o3> ��ʱ����Ƶֵ<0-65535>
//<i>ȫ��TIM��Ч
//<i>��ʱ��ʱ��Ϊ(ICLK/(PSQ[15:0]+1))  


// <o0.3> ������ģʽ
//    <0=>��ʱ��x���ʱ����ʱ����ֹͣ
//    <1=>��ʱ��x���ʱ����ʱ��ֹͣ
//<i>����ʱ��16λTIM�Ĵ�λ��Ч��ֻ�����ԣ����λTIM�Ĵ�λһ��
// <q0.7> TIMx����ж�ʹ��λ
//    <i>0: ��ֹ��ʱ��TIMx����ж�
//    <i>1: ������ʱ��TIMx����ж�
// <q0.8> TIMx��������ⲿģ��ʹ��λ
//    <i>0: ��ʱ��x�����ֹ��������ģ��
//    <i>1: ��ʱ��x���������������ģ��
// <q0.9> TIMx����¼�ʹ��λ
//    <i>0: ��ֹ��ʱ����������ں�
//    <i>1: ������ʱ����������ں�
//   <i>����֮��Ϊ32λ���ʱ����������
// <q0.10> �Ƚ������������λ
//    <i>0: ��ֹ��ʱ��x�Ƚ��������
//    <i>1: ������ʱ��x�Ƚ��������
//<i>����ʱ�������Ƚ����ʱ(TC=1)��ʱ��Դ����ѡ��Tn(n=7,8)�ڡ�
// <o0.12..13> Tx��Ϊʱ��Դ������˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ8*PCLK
//    <2=>�˲�ʱ��Ϊ16*PCLK
//    <3=>�˲�ʱ��Ϊ32*PCLK
//<q4>��ʱ��7�ϵ��ʼ����������ʱ


#define     CFG_TIM7_CR_INIT    0
#define     CFG_TIM7_TCNT_INIT  0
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
//<i>CR_TIM���ƼĴ���
//<i>0x000 b31~16 b15    b14 b13~12 b11 b10 b9   b8     b7 b6 b5~4 b3  b2~1 b0  
//<i>CR    -      CASCEN -   ECF    -   TC  ETEN TRIGEN IE -  CLKS OPM -    STR 
// <o0.4..5> TIMxʱ��Դ��ICLK��ѡ��λ
//    <0=>�ڲ�APBʱ�ӣ�PCLK��
//    <1=>Tn(n=7,8)�����룬�Զ�����
//    <2=>�ڲ�LSI 128KHz RC
//<i>����ʱ��16λTIM�Ĵ�λ��Ч��ֻ�����ԣ����λTIM�Ĵ�λһ��
// <o1>TIM8��ʼ����ֵ <0-0xFFFF>


// <o2>TIM8��������ֵ(us) <0-100000000>


//<i>TIMԤ��Ƶ�Ĵ���
//<i>0x00C b31~16 b15~0 
//<i>PSQ   PSQH   PSQL  
// <o3> ��ʱ����Ƶֵ<0-65535>
//<i>ȫ��TIM��Ч
//<i>��ʱ��ʱ��Ϊ(ICLK/(PSQ[15:0]+1))  


// <o0.3> OPM_������ģʽ
//    <0=>��ʱ��x���ʱ����ʱ����ֹͣ
//    <1=>��ʱ��x���ʱ����ʱ��ֹͣ
//<i>����ʱ��16λTIM�Ĵ�λ��Ч��ֻ�����ԣ����λTIM�Ĵ�λһ��
// <q0.7> TIMx����ж�ʹ��λ
//    <i>0: ��ֹ��ʱ��TIMx����ж�
//    <i>1: ������ʱ��TIMx����ж�
// <q0.8> TIMx��������ⲿģ��ʹ��λ
//    <i>0: ��ʱ��x�����ֹ��������ģ��
//    <i>1: ��ʱ��x���������������ģ��
// <q0.9> TIMx����¼�ʹ��λ
//    <i>0: ��ֹ��ʱ����������ں�
//    <i>1: ������ʱ����������ں�
//   <i>����֮��Ϊ32λ���ʱ����������
// <q0.10> �Ƚ������������λ
//    <i>0: ��ֹ��ʱ��x�Ƚ��������
//    <i>1: ������ʱ��x�Ƚ��������
//<i>����ʱ�������Ƚ����ʱ(TC=1)��ʱ��Դ����ѡ��Tn(n=7,8)�ڡ�
// <o0.12..13> Tx��Ϊʱ��Դ������˲�ʱ��
//    <0=>���˲�����
//    <1=>�˲�ʱ��Ϊ8*PCLK
//    <2=>�˲�ʱ��Ϊ16*PCLK
//    <3=>�˲�ʱ��Ϊ32*PCLK
//<q4>TIM8�ϵ��ʼ����������ʱ


#define     CFG_TIM8_CR_INIT    0
#define     CFG_TIM8_TCNT_INIT  0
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
//<e>TIM7&TIM8����
#define     CFG_TIM78_EN        0
//<i>����ʱT7�൱��32λTimer��T8������Ч
//<i>CR_TIM���ƼĴ���
//<i>0x000 b31~16 b15    b14~11 b10 b9   b8     b7 b6 b5~4 b3  b2~1 b0  
//<i>CR    -      CASCEN -      TC  ETEN TRIGEN -  IE CLKS OPM -    STR 
// <o0.4..5> CLKS_TIMxʱ��Դ��ICLK��ѡ��λ
//    <0=>�ڲ�APBʱ�ӣ�PCLK��
//    <1=>Tx�����룬�Զ�����
//<i>����ʱ��16λTIM�Ĵ�λ��Ч��ֻ�����ԣ����λTIM�Ĵ�λһ��
// <o1>��ʼ����ֵ <0-0xFFFFFFFF>


// <o2>��������ֵ(us) <0-100000000>


//<i>PSQ_TIMԤ��Ƶ�Ĵ���
//<i>0x00C b31~16 b15~0 
//<i>PSQ   PSQH   PSQL  
// <o3> PSQL_��ʱ����Ƶֵ<0-65535>
//<i>ȫ��TIM��Ч
//<i>��ʱ��ʱ��Ϊ(ICLK/(PSQ[15:0]+1))  


// <o0.3> OPM_������ģʽ
//    <0=>��ʱ��x���ʱ����ʱ����ֹͣ
//    <1=>��ʱ��x���ʱ����ʱ��ֹͣ
//<i>����ʱ��16λTIM�Ĵ�λ��Ч��ֻ�����ԣ����λTIM�Ĵ�λһ��
// <q0.7> IE_TIMx����ж�ʹ��λ
//    <i>0: ��ֹ��ʱ��TIMx����ж�
//    <i>1: ������ʱ��TIMx����ж�
// <q0.8> TRIGEN_TIMx��������ⲿģ��ʹ��λ
//    <i>0: ��ʱ��x�����ֹ��������ģ��
//    <i>1: ��ʱ��x���������������ģ��
// <q0.9> ETEN_TIMx����¼�ʹ��λ
//    <i>0: ��ֹ��ʱ����������ں�
//    <i>1: ������ʱ����������ں�
//   <i>����֮��Ϊ32λ���ʱ����������
// <q0.10> TC_�Ƚ������������λ
//    <i>0: ��ֹ��ʱ��x�Ƚ��������
//    <i>1: ������ʱ��x�Ƚ��������
//<i>����ʱ�������Ƚ����ʱ(TC=1)��ʱ��Դ����ѡ��Tn(n=7,8)�ڡ�


//<q4>�ϵ��ʼ����������ʱ


#define     CFG_TIM78_CR_VALUE  0
#define     CFG_TIM78_TCNT_INIT 0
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
#define     CFG_MACP_EN         0
//<h>CORDCSR0_CORDIC����״̬�Ĵ�����0
//<i>0x000    b31~15 b14~13 b12~8 b7   b6~5   b4 b3    b2   b1  b0  
//<i>CORDCSR0 -      ARITH  ITERA MODE FORMAT -  XYMRS KADJ OVF RUN 


// <o0.13..14> ARITH_CORDIC�����㷨ѡ��
//   <0=>Բ��������
//   <1=>���Ժ�������
//   <2=>˫����������
// <o0.8..12> ITERA_��������ѡ��<0-31>
//<i>���Ϊ31��Ĭ�ϰ���FORMAT����
//    <i>IQ24/IQ26��ʽ�£�Ĭ��27�ε���
//    <i>IQ15��ʽ�£���������16�Σ���Ҫ�û��ֶ��޸�
//<i>һ���������Ҫ�����ݸ�ʽƥ�䣬���û�Ҳ����Ϊ�������������ھ������ٶ�֮�����Ȩ�⣬��ϸ�ľ������Ҫ�ο����۷��������û�����ȷ�ϣ��˴�ֻ���������������жϡ�
// <o0.7> MODE_CORDICģʽѡ��λ
//    <0=>��תģʽ
//    <1=>����ģʽ
// <o0.5..6> FORMAT_CORDIC�������ݸ�ʽ
//   <0=>IQ26��ʽ
//   <1=>IQ24��ʽ
//   <2=>IQ15��ʽ
//<i>IQ26/IQ24��ʹ��27λCORDIC�������㣬IQ15ʹ��16λCORDIC�������㡣
//<i>�������ݸ�ʽ�����������������֣��û�����ʹ��������ʽ���룬����Ҫ�������������е�����
// <o0.3> XYMRS_CORDIC����XY���ȵ���ѡ��λ
//    <0=>���һ�ε�����X��Y������Ϊ���ս��
//    <1=>���һ�ε�����X��Y����2��Ϊ���ս��
//    <i>��ȷ����XYMRSλ���ɱ��������������
// <o0.2> KADJ_CORDIC����K���ӵ���ѡ��λ
//    <0=>������������1/K����
//    <1=>����������1/K������K����
//    <i>K=1.64676
//</h>
#define     CFG_MACP_CORDCSR0_INIT 6912


//<h>CORDCSR1_CORDIC����״̬�Ĵ�����1
//<i>0x010    b31~15 b14~13 b12~8 b7   b6~5   b4 b3    b2   b1  b0  
//<i>CORDCSR1 -      ARITH  ITERA MODE FORMAT -  XYMRS KADJ OVF RUN 
// <o0.13..14> ARITH_CORDIC�����㷨ѡ��
//   <0=>Բ��������
//   <1=>���Ժ�������
//   <2=>˫����������
// <o0.8..12> ITERA_��������ѡ��<0-31>
//<i>���Ϊ31��Ĭ�ϰ���FORMAT����
//    <i>IQ24/IQ26��ʽ�£�Ĭ��27�ε���
//    <i>IQ15��ʽ�£���������16�Σ���Ҫ�û��ֶ��޸�
//<i>һ���������Ҫ�����ݸ�ʽƥ�䣬���û�Ҳ����Ϊ�������������ھ������ٶ�֮�����Ȩ�⣬��ϸ�ľ������Ҫ�ο����۷��������û�����ȷ�ϣ��˴�ֻ���������������жϡ�
// <o0.7> MODE_CORDICģʽѡ��λ
//    <0=>��תģʽ
//    <1=>����ģʽ
// <o0.5..6> FORMAT_CORDIC�������ݸ�ʽ
//   <0=>IQ26��ʽ
//   <1=>IQ24��ʽ
//   <2=>IQ15��ʽ
//<i>IQ26/IQ24��ʹ��27λCORDIC�������㣬IQ15ʹ��16λCORDIC�������㡣
//<i>�������ݸ�ʽ�����������������֣��û�����ʹ��������ʽ���룬����Ҫ�������������е�����
// <o0.3> XYMRS_CORDIC����XY���ȵ���ѡ��λ
//    <0=>���һ�ε�����X��Y������Ϊ���ս��
//    <1=>���һ�ε�����X��Y����2��Ϊ���ս��
//    <i>��ȷ����XYMRSλ���ɱ��������������
// <o0.2> KADJ_CORDIC����K���ӵ���ѡ��λ
//    <0=>������������1/K����
//    <1=>����������1/K������K����
//    <i>K=1.64676
//</h>

#define     CFG_MACP_CORDCSR1_INIT 6912
//<h>SVUALPHA_SVPWM����Ualphaֵ�Ĵ���
//<i>0x204    b31~0    
//<i>SVUALPHA SVUALPHA 
// <o0.0..31> SVUALPHA_SVPWM����Ualphaֵ <0-2147483648>
//</h>

#define     CFG_MACP_SVUALPHA_INIT 0
//<h>SVUBETA_SVPWM����Ubetaֵ�Ĵ���
//<i>0x208   b31~0   
//<i>SVUBETA SVUBETA 
// <o0.0..31> SVUBETA_SVPWM����Ubetaֵ <0-2147483648>
//</h>

#define     CFG_MACP_SVUBETA_INIT 0
//<h>SVIQN_SVPWM���ݸ�ʽ���üĴ���
//<i>0x20C b31~16 b15    b14    b13    b12    b11    b10    b9    b8    b7~0  
//<i>SVIQN -      OVERCH OVERBH OVERAH OVERCL OVERBL OVERAL SATEN SVTYP SVIQN 
// <o0.0..7> SVIQN_SVPWM���ݸ�ʽ
// <o0.8> SVTYP_���ʽ�߶�ʽѡ��λ
//  <0=>�߶�ʽ
//  <1=>���ʽ
// <q0.9> SATEN_�������ʹ��λ
//  <i>0: ��ֹ
//  <i>1: ʹ��
//</h>

#define     CFG_MACP_SVIQN_INIT 0
//***********************************************************/
//</e>
//<e>ADC
#define     CFG_ADC_EN          0
//***********************************************************/
//<h>ADCON1_ADC���ƼĴ���1
//<i>0x000  b31~9 b8    b7   b6   b5      b4   b3 b2~1  b0    
//<i>ADCON1 -     ADOUT ADON ADIE ADTGREN REFC -  ADCTU ADSOC 
// <q0.7> ADON_ADC����λ
//    <i>0: ��ֹADCxģ��
//    <i>1: ����ADCxģ��
// <q0.0> ADSOC_ADCͨ����������ADת������λ
// <o0.1..2> ADCTU_ADCͨ�����е�ת����ʽ����λ
//    <0=>��������ת����ʽ
//    <1=>�������ת����ʽ
//    <2=>����ת����ʽ
//    <3=>���������ģʽ
//    <i>�޸ĸÿ���λ��������һ������ADת������ʱ�Ų���Ч��
// <o0.4> REFC_��׼��ѹѡλ
//    <0=>ѡ��VDDΪ��׼��ѹ
//    <1=>ѡ���ⲿVREF�˿�����Ϊ��׼��ѹ
// <q0.5> ADTGREN_�ⲿADTRG���Ŵ���ADCʹ��λ
// <q0.6> ADIE_ͨ������ת�������ж�ʹ��λ
//    <i>0: ��ֹADCת�������ж�
//    <i>1: ʹ��ADCת�������ж�
// <q0.8> ADOUT_ͨ��ADTRG�������ADSOC״̬����λ
#define     CFG_ADC_ADCON1_INIT 128
//</h>
#if ((CFG_ADC_ADCON1_INIT & (1<<6)) != 0)
	#define CFG_ADC_INT_EN 1
#else
	#define CFG_ADC_INT_EN 0
#endif


//<h>ADCON2_ADC���ƼĴ���2
//<i>0x004  b31~15 b14~12 b11~8 b7~4    b3~0 
//<i>ADCON2 -      TGAP    TS  ADMAXCH TADC 
// <o0.0..3> TADC_ADCʱ������ѡ��
//    <0=>ADCʱ������tAD = 1 tPCLK
//    <1=>ADCʱ������tAD = 2 tPCLK
//    <2=>ADCʱ������tAD = 3 tPCLK
//    <3=>ADCʱ������tAD = 4 tPCLK
//    <4=>ADCʱ������tAD = 5 tPCLK
//    <5=>ADCʱ������tAD = 6 tPCLK
//    <6=>ADCʱ������tAD = 8 tPCLK
//    <7=>ADCʱ������tAD = 12 tPCLK
//    <8=>ADCʱ������tAD = 16 tPCLK
//    <9=>ADCʱ������tAD = 24 tPCLK
//    <10=>ADCʱ������tAD = 32 tPCLK
//    <11=>ADCʱ������tAD = 48 tPCLK
//    <12=>ADCʱ������tAD = 64 tPCLK
//    <13=>ADCʱ������tAD = 128 tPCLK
//    <14=>ADCʱ������tAD = 256 tPCLK
//    <15=>ADCʱ������tAD = 320 tPCLK
//    <i>tHCLKΪHCLK��ʱ������
// <o0.4..7> ADMAXCH_һ��ADת�����̵�ģ��ͨ������:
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
//    <i>һ��ADת�����̵�ģ��ͨ������ΪADMAXCH+1
// <o0.8..11> TS_����ʱ������:
//<0=>1��ADCʱ������
//<1=>2��ADCʱ������
//<2=>3��ADCʱ������
//<3=>4��ADCʱ������
//<4=>5��ADCʱ������
//<5=>6��ADCʱ������
//<6=>7��ADCʱ������
//<7=>8��ADCʱ������
//<8=>9��ADCʱ������
//<9=>10��ADCʱ������
//<10=>11��ADCʱ������
//<11=>12��ADCʱ������
//<12=>13��ADCʱ������
//<13=>14��ADCʱ������
//<14=>15��ADCʱ������
//<15=>16��ADCʱ������
//<i>1 tAD ��  (TS [3-0]+1) * tAD �� 16 tAD
//<i>һ��ͨ�����ܲ���ʱ�������������:TS + TGAP�� �˴�����TS���֣�
//<i>�ܲ���ʱ�䷶Χ:1 tAD �� ((TS[3~0])+1+TGAP[2~0]*GAPEN)* tAD �� 144 tAD�� ����TGAP��GAPEN�����Ƿ�ʹ�ܣ�
//<i>������TS[3:0]ǰ����������ӵ�ADC�������ŵĴ������裬�Ի����Ѳ������ȣ���ѡ��1 * tADΪ����ʱ��ʱ����ȷ�����ӵ�ADC�������ŵĴ����������������迹�������21.3.10��
//<i>TADC�����豣֤ADCʱ������ Tadc �� 25ns
//<i>12bitģʽһ��ͨ�����ܹ�����ת��ʱ�� = 15tAD + ����ʱ�䣻10bitģʽһ��ͨ�����ܹ�����ת��ʱ�� = 13tAD + ����ʱ��
// <o0.12..14> TGAP_ת��������ͨ��֮��ʱ��������λ��
//<i>��һ������ת���У�һ��ͨ��ת����ϵ���һ��ͨ����ʼ����֮���ʱ����
//<0=>�޵ȴ�ʱ��
//<1=>2ADCʱ������
//<2=>4ADCʱ������
//<3=>8ADCʱ������
//<4=>16ADCʱ������
//<5=>32ADCʱ������
//<6=>64ADCʱ������
//<7=>128ADCʱ������
//</h>
#define     CFG_ADC_ADCON2_INIT 1025


//<h>ADCMPCON_ADC�ȽϿ��ƼĴ���
//<i>0x04C    b31~8 b7    b6 b5    b4 b3~0 
//<i>ADCMPCON -     ADGIE -  ADLIE -  CSEL 
// <o0.0..3> CSEL_���ڱȽϵĽ���Ĵ���ѡ��λ��
//    <0=>ѡ��ADDR0�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <1=>ѡ��ADDR1�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <2=>ѡ��ADDR2�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <3=>ѡ��ADDR3�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <4=>ѡ��ADDR4�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <5=>ѡ��ADDR5�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <6=>ѡ��ADDR6�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <7=>ѡ��ADDR7�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <8=>ѡ��ADDR8�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <9=>ѡ��ADDR8�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <10=>ѡ��ADDR10�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <11=>ѡ��ADDR11�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <12=>ѡ��ADDR12�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <13=>ѡ��ADDR13�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <14=>ѡ��ADDR14�е�ֵ��ADDGT��ADDLT�Ƚ�
//    <15=>ѡ��ADDR15�е�ֵ��ADDGT��ADDLT�Ƚ�
// <q0.5> ADLIE_���ޱȽ��ж�ʹ��λ
//    <i>0: ��ֹ���ޱȽ��ж�
//    <i>1: ʹ�����ޱȽ��ж�
// <q0.7> ADGIE_���ޱȽ��ж�ʹ��λ
//    <i>0: ��ֹ���ޱȽ��ж�
//    <i>1: ʹ�����ޱȽ��ж�
//</h>

#define     CFG_ADC_ADCMPCON_INIT 0


//<h>ADDGT_ADC���ޱȽϼĴ���
//<i>0x050 b31~16 b15~0 
//<i>ADDGT -      GT    
// <o0.0..15> GT_ADC���ޱȽϼĴ���<0-65535>
//��һ������ת�����ʱ��ADCMPCON�Ĵ�����CSELλ��ָ������Ĵ�����ֵ������ADDGT�е�ֵ�Ƚϣ������ڵ���ADDGT�е�ֵ����ADCMPCON�е�ADGIFλ��1��ADGIFλ������Ϊ1ֱ������������� 
//</h>
#define     CFG_ADC_ADDGT_INIT  0


//<h>ADDLT_ADC���ޱȽϼĴ���
//<i>0x054 b31~16 b15~0 
//<i>ADDLT -      LT    
// <o0.0..15> LT_ADC���ޱȽϼĴ���<0-65535>
//��һ������ת�����ʱ��ADCMPCON�Ĵ�����CSELλ��ָ������Ĵ�����ֵ������ADDLT�е�ֵ�Ƚϣ���С�ڵ���ADDLT�е�ֵ����ADCMPCON�е�ADLIFλ��1��ADLIFλ������Ϊ1ֱ������������� 
//</h>
#define     CFG_ADC_ADDLT_INIT  0


//<h>SEQCHSEL0_ADCͨ��ѡ��Ĵ���0
//<i>0x058     b31~28 b27~24 b23~20 b19~16 b15~12 b11~8  b7~4   b3~0   
//<i>SEQCHSEL0 SEQCH7 SEQCH6 SEQCH5 SEQCH4 SEQCH3 SEQCH2 SEQCH1 SEQCH0 
// <o> SEQCH0_ģ��ͨ��0ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH0      0


// <o> SEQCH1_ģ��ͨ��1ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH1      0
// <o> SEQCH2_ģ��ͨ��2ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH2      0
// <o0> SEQCH3_ģ��ͨ��3ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH3      0
// <o> SEQCH4_ģ��ͨ��4ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH4      0
// <o> SEQCH5_ģ��ͨ��5ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH5      0
// <o> SEQCH6_ģ��ͨ��6ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH6      0
// <o> SEQCH7_ģ��ͨ��7ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH7      0
//</h>


#define CFG_ADC_SEQCHSEL0_INIT	(((uint32_t)CFG_ADC_SEQCH7<<28)\
																|(CFG_ADC_SEQCH6<<24)\
																|(CFG_ADC_SEQCH5<<20)\
																|(CFG_ADC_SEQCH4<<16)\
																|(CFG_ADC_SEQCH3<<12)\
																|(CFG_ADC_SEQCH2<<8)\
																|(CFG_ADC_SEQCH1<<4)\
																|CFG_ADC_SEQCH0)


//<h>SEQCHSEL1_ADCͨ��ѡ��Ĵ���1
//<i>0x05C     b31~28  b27~24  b23~20  b19~16  b15~12  b11~8   b7~4   b3~0   
//<i>SEQCHSEL1 SEQCH15 SEQCH14 SEQCH13 SEQCH12 SEQCH11 SEQCH10 SEQCH9 SEQCH8 
// <o> SEQCH8_ģ��ͨ��8ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH8      0


// <o> SEQCH9_ģ��ͨ��9ѡ���Ӧ��ģ������ͨ��:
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
#define     CFG_ADC_SEQCH9      0
// <o> SEQCH10_ģ��ͨ��10ѡ���Ӧ��ģ������ͨ��:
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
// <o0> SEQCH11_ģ��ͨ��11ѡ���Ӧ��ģ������ͨ��:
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
// <o> SEQCH12_ģ��ͨ��12ѡ���Ӧ��ģ������ͨ��:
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
// <o> SEQCH13_ģ��ͨ��13ѡ���Ӧ��ģ������ͨ��:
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
// <o> SEQCH14_ģ��ͨ��14ѡ���Ӧ��ģ������ͨ��:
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
// <o> SEQCH15_ģ��ͨ��15ѡ���Ӧ��ģ������ͨ��:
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
																

//<h>HARDCHSEL_������ģʽӲ������ADC����ʼͨ��ѡ��λ
// <o> ADTRG_�ⲿ����ADTRG����ADC��ʼͨ��ѡ��λ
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


// <o> TIM8SEL_TIM8����ADC��ʼͨ��ѡ��λ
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


// <o> PCA1SEL_PCA1����ADC��ʼͨ��ѡ��λ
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


// <o> PCA0SEL_PCA0����ADC��ʼͨ��ѡ��λ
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


// <o> PWMCMP4_MCM��PWMCMP4����ADC��ʼͨ��ѡ��λ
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


// <o> PWMCMP3_MCM��PWMCMP3����ADC��ʼͨ��ѡ��λ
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
#define     CFG_HARDCHSEL_PWMCMP3 0


// <o> PWMCMP2_MCM��PWMCMP2����ADC��ʼͨ��ѡ��λ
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
#define     CFG_HARDCHSEL_PWMCMP2 0


// <o> PWMCMP1_MCM��PWMCMP1����ADC��ʼͨ��ѡ��λ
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
//<h>HARDCHLH_������ģʽӲ������ADC��ͨ����������λ
// <o> ADTRG_�ⲿ����ADTRG����ADC��ͨ����������λ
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


// <o> TIM8SEL_TIM8����ADC��ͨ����������λ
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


// <o> PCA1SEL_PCA1����ADC��ͨ����������λ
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


// <o> PCA0SEL_PCA0����ADC��ͨ����������λ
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


// <o> PWMCMP4_MCM��PWMCMP4����ADC��ͨ����������λ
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


// <o> PWMCMP3_MCM��PWMCMP3����ADC��ͨ����������λ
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
#define     CFG_HARDCHLH_PWMCMP3 0


// <o> PWMCMP2_MCM��PWMCMP2����ADC��ͨ����������λ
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


// <o> PWMCMP1_MCM��PWMCMP1����ADC��ͨ����������λ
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


																

//<h>ADGAPON_ADCͨ��GAP����λ
//<i>0x068   b31~16  b15     b14     b13     b12     b11     b10     b9     b8    b7     b6     b5     b4     b3     b2     b1     b0     
//<i>ADGAPON -     GAPEN15 GAPEN14 GAPEN13 GAPEN12 GAPEN11 GAPEN10 GAPEN9 GAPEN8 GAPEN7 GAPEN6 GAPEN5 GAPEN4 GAPEN3 GAPEN2 GAPEN1 GAPEN0 
// <q0.0> GAPEN0_ADCͨ��0��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.1> GAPEN1_ADCͨ��1��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.2> GAPEN2_ADCͨ��2��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.3> GAPEN3_ADCͨ��3��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.4> GAPEN4_ADCͨ��4��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.5> GAPEN5_ADCͨ��5��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.6> GAPEN6_ADCͨ��6��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.7> GAPEN7_ADCͨ��7��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.8> GAPEN8_ADCͨ��8��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.9> GAPEN9_ADCͨ��9��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.10> GAPEN10_ADCͨ��10��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.11> GAPEN11_ADCͨ��11��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.12> GAPEN12_ADCͨ��12��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.13> GAPEN13_ADCͨ��13��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.14> GAPEN14_ADCͨ��14��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
// <q0.15> GAPEN15_ADCͨ��15��GAPʱ��ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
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
//<h>QEICON_QEI���ƼĴ���
//<i>0x000  b31~12 b11~8 b7    b6    b5    b4     b3    b2   b1~0  
//<i>QEICON -      QTEPS QPDIR QIDXS QSWAP QIDXEN QEIEN QTSR QPMOD 
// <o0.3> QEIEN_QEI����ʹ�ܿ���λ
//    <0=>QEI���ܹر�
//    <1=>QEI���ܴ򿪣����幤��ģʽ��QPMOD����
// <o0.0..1> QPMOD_QEIλ�ü���������ѡ��λ
//    <0=>x2����ģʽ��ʹ����������INDEx��λλ�ü�����
//    <1=>x2����ģʽ��λ�ü�������0~QPOSMAx���Զ�ѭ������
//    <2=>x4����ģʽ��ʹ����������INDEx��λλ�ü�����
//    <3=>x4����ģʽ��λ�ü�������0~QPOSMAx���Զ�ѭ������
// <q0.2> QTSR_QEI��ʱ��������λ
//    <i>0: ������Qtimer
//    <i>1: ����Qtimer
//<i>��λΪ��QEIENΪ0ʱ��Qtimer�Ƿ����Ŀ���λ����QEIENΪ1ʱ����λ������Ч��
// <o0.4> QIDXEN_λ�ü�������λʹ��λ
//    <0=>��������INDEx���ܸ�λλ�ü�����
//    <1=>��������INDEx���Ը�λλ�ü�����
//<i>����QPMOD=00/10ʱ��Ч
// <o0.5> QSWAP_QEA��QEB���뽻��ѡ��λ
//    <0=>QEA����QEB������δ������ֱ���ṩ������������
//    <1=>QEA����QEB�����������������ṩ������������
// <o0.8..11> QTEPS_QEI(QTimer)��׽�¼���Ƶ����λ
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
//<i>����QEI���ܴ�ʱ��Ч
//</h>
#define     CFG_QEI_QEICON_INIT 0


//<h>QFLTCON_QEI���������˲����ƼĴ���
//<i>0x004   b31~8 b7      b6~4    b3     b2~0   
//<i>QFLTCON -     QIDXFEN QIDXCPS QABFEN QABCPS 
// <o0.0..2> QABCPS_QEA��QEB�����˲�ʱ�ӷ�Ƶϵ��
//    <0=>1/1 PCLK
//    <1=>1/2 PCLK
//    <2=>1/4 PCLK
//    <3=>1/16 PCLK
//    <4=>1/32 PCLK
//    <5=>1/64 PCLK
//    <6=>1/128 PCLK
//    <7=>1/256 PCLK
// <q0.3> QABFEN_QEA��QEB���������˲�ʹ��λ
//    <i>0: ��ֹQEA��QEB�������ŵ��˲�����
//    <i>1: ʹ��QEA��QEB�������ŵ��˲�����
// <o0.4..6> QIDXCPS_INDEx�����˲�ʱ�ӷ�Ƶϵ��
//    <0=>1/1 PCLK
//    <1=>1/2 PCLK
//    <2=>1/4 PCLK
//    <3=>1/16 PCLK
//    <4=>1/32 PCLK
//    <5=>1/64 PCLK
//    <6=>1/128 PCLK
//    <7=>1/256 PCLK
// <q0.7> QIDXFEN_INDEx���������˲�ʹ��λ
//    <i>0: ��ֹINDEx�������ŵ��˲�����
//    <i>1: ʹ��INDEx�������ŵ��˲�����
//</h>
#define     CFG_QEI_QFLTCON_INIT 0
//<h>QPOSMAX_QEI������ֵ�Ĵ���
//<i>0x00C   b31~16 b15~0   
//<i>QPOSMAX -      QPOSMAX 
// <o0.0..15> QPOSMAX_λ�ü�������������ֵ�Ĵ��� <0-65535>
//</h>
#define     CFG_QEI_QPOSMAX_INIT 0


//<h>QCNTMIN_QEI�������ڲ�׽ʱ��С����ֵ
//<i>0x018   b31~16 b15~0   
//<i>QCNTMIN -      QCNTMIN 
// <o0.0..15> QCNTMIN_��׽�¼���������СQCNTֵ<0-65535>
//<i>����׽�¼�����ʱ��QCNTֵС��QCNTMIN�Ĵ�����ֵ����˴β�׽�¼�������
//<i>ͬʱ�ڲ��Ĳ�׽��Ƶ��1��ֱ����׽������QCNT��ֵ����QCNTMIN����ѷ�Ƶ�ʹ�ʱQCNT�Զ����浽QTMLAT�С� 
//</h>
#define     CFG_QEI_QCNTMIN_INIT 0


//<h>QTPR_QEI���������ڼĴ���
//<i>0x01C b31~0 
//<i>QTPR  QTPR  
// <o0.0..31> QTPR_32bit���ڼĴ���
//</h>
#define     CFG_QEI_QTPR_INIT   0


//<h>QTPSQ_QEI������Ԥ��Ƶֵ
//<i>0x020 b31~16 b15~0 
//<i>QTPSQ -      QTPSQ 
// <o0.0..15> QTPSQ_��������Ԥ��Ƶֵ <0-65535>
//</h>
#define     CFG_QEI_QTPSQ_INIT  0


//<h>QEIINT_QEI�жϺ�״̬�Ĵ���
//<i>0x024  b31~5 b4   b3      b2    b1    b0    
//<i>QEIINT -     QTIE QTCAPIE QEIIE QCEIE QPEIE 
// <q0.0> QPEIE_������������λ�����ж�ʹ��λ
//    <i>0: ��ֹ��λ�����ж�
//    <i>1: ʹ����λ�����ж�
//<i>QEA/QEB�ź�ͬ�����ʱ��Ϊ��λ����
// <q0.1> QCEIE_�������ж�ʹ��λ,INDEx�źŸ�λλ�ü�����ģʽ��
//    <i>0: ��ֹ�������ж�
//    <i>1: ʹ�ܴ������ж�
//<i>INDEx�źŸ�λλ�ü�����ģʽ�£��������ж�ʹ��λ
// <q0.2> QEIIE_QEI�����ж�ʹ��λ
//    <i>0: ��ֹQEI�ж�
//    <i>1: ʹ��QEI�ж�
// <q0.3> QTCAPIE_QTimer��׽�¼��ж�ʹ��λ
//    <i>0: ��ֹ��׽�¼�����ʱ�����ж�
//    <i>1: ������׽�¼�����ʱ�����ж�
//<i>����QEI���ܴ�ʱ��Ч
// <q0.4> QTIE_Qtimer����ж�ʹ��λ
//    <i>0: ��ֹQtimer����¼�����ʱ�����ж�
//    <i>1: ����Qtimer����¼�����ʱ�����ж�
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
#define     CFG_AMOC_EN         0
//<h>CMP0CON_�Ƚ���0���ƼĴ���
//<i>0x000   b31 b30    b29    b28    b27     b26    b25~24  b23~22 b21~16  b15    b14      b13       b12     b11~10 b9~8 b7     b6~4   b3    b2~0  
//<i>CMP0CON -   C0OUT2 C0OUT1 C0OUT0 CMPAUTO TRGPOL PWMTRGS CMPGAP CMP0VRS CMP0EN CMP0VCMP CP0NOUTEN C0OUTEN C0IES  -    C0NCHS C0PCHS C0OUT C0DEB 
// <q0.15> CMP0EN_�Ƚ���0ʹ�ܿ���λ
//    <i>0: �Ƚ���0�ر�
//    <i>1: �Ƚ���0����
// <o0.0..2> C0DEB_�Ƚ���0����ź��˲�ʱ��
//    <0=>���˲�
//    <1=>�˲�ʱ�䳣��Ϊ0.5us
//    <2=>�˲�ʱ�䳣��Ϊ1us
//    <3=>�˲�ʱ�䳣��Ϊ2us
//    <4=>�˲�ʱ�䳣��Ϊ4us
//    <5=>�˲�ʱ�䳣��Ϊ8us
//    <6=>�˲�ʱ�䳣��Ϊ12us
//    <7=>�˲�ʱ�䳣��Ϊ16us
//    <i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//    <i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�����������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��
// <o0.4..6> C0PCHS_�Ƚ���0ͬ�������ѡ��λ
//    <0=>ѡ��OP0P0��Ϊ�Ƚ���0ͬ�������
//    <1=>ѡ��OP0P1��Ϊ�Ƚ���0��ͬ�������
//    <2=>ѡ��OP0P2��Ϊ�Ƚ���0��ͬ�������
//    <4=>ѡ��OP1OUT��Ϊ�Ƚ���0ͬ�������
//    <5=>ѡ��OP2OUT��Ϊ�Ƚ���0ͬ�������
//    <6=>ѡ��OP3OUT��Ϊ�Ƚ���0��ͬ�������
// <o0.7> C0NCHS_�Ƚ���0���������ѡ��λ
//    <0=>ѡ��C0N��Ϊ�Ƚ���0���������
//    <1=>ѡ���ڲ��ο�CMP0VRS��Ϊ�Ƚ���0���������
// <o0.10..11> C0IES_�Ƚ���0�ж�ģʽѡ��λ
//    <0=>�������жϱ�־
//    <1=>�½��ش������Ƚ���0����ɸ߱��ʱ�����жϱ�־
//    <2=>�����ش������Ƚ���0����ɵͱ��ʱ�����жϱ�־
//    <3=>˫�ش������Ƚ���0����ɸ߱��ʱ���ɵͱ��ʱ�������жϱ�־
// <o0.12> C0OUTEN_�Ƚ���0 I/O�����ʹ��
//    <0=>��ͨ���Ƚ���0��CP0OUT���������CP0OUTΪ��ͨIO
//    <1=>ͨ���Ƚ���0��CP0OUT�������
//    <i>I/O����Ǵ��˲����ܵģ��˲�����ΪC0DEB[2:0]���趨ֵ
// <q0.13> CP0NOUTEN_���Ƚ���N��Ϊ�ڲ���׼Դʱ,�Ƚ���N���Ƿ������CP0N
//    <i>0:�����
//    <i>1:���
//    <i>ֻ����C0NCHSΪ1ʱ��OP0ENΪ0ʱ����λ����Ч
// <o0.14> CMP0VCMP_�Ƚ���0����˲ο���ѹԴVcmpѡ��λ
//    <0=>VDD
//    <1=>���Vref


// <o0.16..21> CMP0VRS_�Ƚ���0����˲ο���ѹѡ��<0-63>
//    <i>(1+CMP0VRS)/ 64 *Vcmp
//    <i>���˵�ѹ��ΧΪ1/64~64/64
// <o0.22..23> CMPGAP_�Զ������Ƚϼ��
// <0=>�Ƚϼ��Ϊ32��APBʱ��
// <1=>�Ƚϼ��Ϊ48��APBʱ��
// <2=>�Ƚϼ��Ϊ64��APBʱ��
// <3=>�Ƚϼ��Ϊ80��APBʱ��
// <o0.24..25> PWMTRGS_�Ƚ���0ͬ���ȽϿ���λ
//<0=>�����Ƚ�ģʽ����ͬ���ȽϹ���
//<1=>��PWM0���ͬ��
//<2=>��PWM1���ͬ��
//<3=>��PWM2���ͬ��
// <o0.26> TRGPOL_�Ƚ���0ͬ���ȽϹ��ܿ���λ
//<0=>����PWM�����Ч�ڼ�Ƚ�
//<1=>����PWM�����Ч�ڼ�Ƚ�
// <o0.27> CMPAUTO_�Ƚ���0�Զ������ȽϹ���ʹ��λ
//<0=>�ر��Զ������Ƚ�
//<1=>���Զ������Ƚ�
//<i>��λΪ0ʱ���Ƚ���2��������C0PCHSλ�ξ�������λΪ1ʱ��OP0P0~OP0P2��Ϊ�Ƚ���2������
//</h>

#define     CFG_AMOC_CMP0CON_INIT 0


#if ((CFG_AMOC_CMP0CON_INIT & (3<<10)) != 0)
	#define CFG_CMP0_INT_EN 1
#else
	#define CFG_CMP0_INT_EN 0
#endif
//<h>CMP1CON_�Ƚ���1���ƼĴ���
//<i>0x004   b31~27 b26    b25~24  b23~22 b21~16  b15    b14      b13       b12     b11~10 b9~8  b7     b6~4   b3    b2~0  
//<i>CMP1CON -      TRGPOL PWMTRGS -      CMP1VRS CMP1EN CMP1VCMP CP1NOUTEN C1OUTEN C1IES  C1SMT C1NCHS C1PCHS C1OUT C1DEB 
// <q0.15> CMP1EN_�Ƚ���1ʹ�ܿ���λ
//    <i>0: �Ƚ���1�ر�
//    <i>1: �Ƚ���1����
// <o0.0..2> C1DEB_�Ƚ���1����ź��˲�ʱ��
//    <0=>���˲�
//    <1=>�˲�ʱ�䳣��Ϊ0.5us
//    <2=>�˲�ʱ�䳣��Ϊ1us
//    <3=>�˲�ʱ�䳣��Ϊ2us
//    <4=>�˲�ʱ�䳣��Ϊ4us
//    <5=>�˲�ʱ�䳣��Ϊ8us
//    <6=>�˲�ʱ�䳣��Ϊ12us
//    <7=>�˲�ʱ�䳣��Ϊ16us
//    <i>�����˲�����ʱ�䲻�Ǿ�ȷֵ������������
//    <i>�˲����㷨˵��:��HSIʱ�Ӳ����˲������롣�������ֻ��֣�����������Ϊ�ߵ�ƽ����������1����������������趨�ĳ��������˲������1ͬʱ��������Ϊ�˲�����������������Ϊ�͵�ƽ����������1�����������С���˲�������,���˲������0ͬʱ��������Ϊ0��
// <o0.4..6> C1PCHS_�Ƚ���1ͬ�������ѡ��λ
//    <0=>ѡ��C1P0��Ϊ�Ƚ���1ͬ�������
//    <1=>ѡ��C1P1��Ϊ�Ƚ���1ͬ�������
//    <2=>ѡ��C1P2��Ϊ�Ƚ���1ͬ�������
//    <3=>ѡ��OP0OUT��Ϊ�Ƚ���1ͬ�������
//    <4=>ѡ��OP1OUT��Ϊ�Ƚ���1ͬ�������
//    <5=>ѡ��OP2OUT��Ϊ�Ƚ���1ͬ�������
//    <6=>ѡ��OP3OUT��Ϊ�Ƚ���1ͬ�������
// <o0.7> C1NCHS_�Ƚ���1���������ѡ��λ
//    <0=>ѡ��C1N��Ϊ�Ƚ���1���������
//    <1=>ѡ���ڲ��ο�CM1VRS��Ϊ�Ƚ���1��������ˣ�CP1NΪ��ͨIO
//    <i>����õ��ڲ�VREF����ǰ100us����׼Դ�򿪣������Ĵ���[AGCON:VREFEN]λ��1
// <o0.8..9> C1SMT_�Ƚ���1ʩ���ص�ѹѡ��λ
//    <0=>û��ʩ���ش�������
//    <1=>ʩ���ش���Ϊ10mv
//    <2=>ʩ���ش���Ϊ20mv
//    <3=>ʩ���ش���Ϊ50mv
// <o0.10..11> C1IES_�Ƚ���1�ж�ģʽѡ��λ
//    <0=>�������жϱ�־
//    <1=>�½��ش������Ƚ���1����ɸ߱��ʱ�����жϱ�־
//    <2=>�����ش������Ƚ���1����ɵͱ��ʱ�����жϱ�־
//    <3=>˫�ش������Ƚ���1����ɸ߱��ʱ���ɵͱ��ʱ�������жϱ�־
// <o0.12> C1OUTEN_�Ƚ���1I/O�����ʹ��
//    <0=>��ͨ���Ƚ���1��CP1OUT���������CP1OUTΪ��ͨIO
//    <1=>ͨ���Ƚ���1��CP1OUT�������
//    <i>I/O����Ǵ��˲����ܵģ��˲�����ΪC1DEB[2:0]���趨ֵ
// <o0.13> CP1NOUTEN_���Ƚ���N��Ϊ�ڲ���׼Դʱ,�Ƚ���N���Ƿ������CP1N
//    <0=>�����
//    <1=>���
//    <i>ֻ����C1NCHSΪ1ʱ����λ����Ч
// <o0.14> CMP1VCMP_�Ƚ���1����˲ο���ѹԴVcmpѡ��λ
//    <0=>VDD
//    <1=>���Vref
// <o0.16..21> CMP1VRS_�Ƚ���1����˲ο���ѹѡ��λ<0-63>
//    <i>(1+CMP1VRS)/ 64 *Vcmp
//    <i>���˵�ѹ��ΧΪ1/64~64/64
//</h>

#define     CFG_AMOC_CMP1CON_INIT 0


#if ((CFG_AMOC_CMP1CON_INIT & (3<<10)) != 0)
	#define CFG_CMP1_INT_EN 1
#else
	#define CFG_CMP1_INT_EN 0
#endif
//<h>OPCON_�Ŵ������ƼĴ���1
//<i>0x00C b31~8 b7     b6~4    b3    b2    b1    b0    
//<i>OPCON -     OP0GEN OP0GSEL OP3EN OP2EN OP1EN OP0EN 
// <q0.0> OP0EN_����Ŵ���0ʹ�ܿ���λ
//    <i>0: ����Ŵ���0�ر�
//    <i>1: ����Ŵ���0����
//  <i>IO�������ó�ģ�����룬��ӦI/O AF�Ĵ���������Ϊģ��AF��
//  <i>���OP0EN������OP0���뵱��OP�ã�ֻ�е�OP0ENΪ0ʱ��OP0���ܵ����Ƚ����á�
// <q0.1> OP1EN_����Ŵ���1ʹ�ܿ���λ
//    <i>0: ����Ŵ���1�ر�
//    <i>1: ����Ŵ���1����
//<i>IO�������ó�ģ�����룬��ӦI/O AF�Ĵ���������Ϊģ��AF��
// <q0.2> OP2EN_����Ŵ���2ʹ�ܿ���λ
//    <i>0: ����Ŵ���2�ر�
//    <i>1: ����Ŵ���2����
//<i>IO�������ó�ģ�����룬��ӦI/O AF�Ĵ���������Ϊģ��AF��
// <q0.3> OP3EN_����Ŵ���3ʹ�ܿ���λ
//    <i>0: ����Ŵ���3�ر�
//    <i>1: ����Ŵ���3����
//<i>IO�������ó�ģ�����룬��ӦI/O AF�Ĵ���������Ϊģ��AF��
// <o0.4..6> OP0GSEL_����Ŵ���0����ϵ��ѡ��
//<0=>���ڲ�����ϵ��ȷ��x1 
//<1=>���ڲ�����ϵ��ȷ��x4
//<2=>���ڲ�����ϵ��ȷ��x6
//<3=>���ڲ�����ϵ��ȷ��x8
//<4=>���ڲ�����ϵ��ȷ��x12
//<5=>���ڲ�����ϵ��ȷ��x16
//<6=>���ڲ�����ϵ��ȷ��x24
//<7=>���ڲ�����ϵ��ȷ��x32
// <q0.7> OP0GEN_����Ŵ���0��OP0P0���ŵ��ڲ�����ʹ��λ
//<i>0: ��ֹ
//<i>1: ʹ��
//</h>
#define     CFG_AMOC_OPCON_INIT 0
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
//<h>ADDR_UART��ַ���üĴ���
//<i>0x10 b31~16 b15~8 b7~0  
//<i>ADDR -      SMAR  SADDR 
// <o0.0..7> SADDR_UART��Ӳ����ַ<0-0xFF>
// <o0.8..15> SMAR_λ���μĴ���<0-0xFF>
//<i>����SADDR����Щλ�ᱻ���
//</h>
#define     CFG_UART0_ADDR_INIT 0
//<h>CR_UART���ƼĴ���
//<i>0x18 b31~27 b26      b25      b24 b23 b22  b21  b20 b19 b18 b17 b16   b15 b14~13 b12~11 b10 b9 b8    b7   b6    b5   b4  b3  b2    b1     b0   
//<i>CR   -      UATXFIFO UARXFIFO -   FER TNEG RNEG -   -   TEN REN LINEN SBK SM     MULTIE PS  -  SMOD0 LBDL LBDIE TCIE TIE RIE SMOD2 SBRTEN STOP 
// <o0.13..14> SM_UART���з�ʽ����λ
//    <0=>��ʽ0��ͬ����ʽ���̶�������
//    <1=>��ʽ1��8λ�첽��ʽ���ɱ䲨����
//    <2=>��ʽ2��9λ�첽��ʽ���̶�������
//    <3=>��ʽ3��9λ�첽��ʽ���ɱ䲨����
// <o0.0> STOP_ֹͣλλ��ѡ��λ
//     <0=>ѡ��ʹ��1λֹͣλ
//     <1=>ѡ��ʹ��2λֹͣλ
// <o0.1> SBRTEN_UART�����ʷ�����ʹ�ܿ���λ
//    <0=>���ò����ʷ�����
//    <1=>ʹ�ܲ����ʷ�����
// <o0.2> SMOD2_UART��ʽ2�����ʿ���λ
//    <0=>�ڷ�ʽ2�У�������ΪPCLK1ʱ�ӵ�1/256
//    <1=>�ڷ�ʽ2�У�������ΪPCLK1ʱ�ӵ�1/128
// <q0.3> RIE_���ֽڽ����ж�ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λRI�����ж�
//    <i>1: ���������жϱ�־λRI�����ж�
// <q0.4> TIE_���ֽڴ����ж�ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λTI�����ж�
//    <i>1: ���������жϱ�־λTI�����ж� 
// <q0.5> TCIE_ȫ�����ݷ�������ж�ʹ��λ
//    <i>0: ��ֹ���ݷ�����ɱ�־λTC�����жϹ���
//    <i>1: �������ݷ�����ɱ�־λTC�����жϹ���
// <o0.8> SMOD0_UART��ʽ0�����ʿ���λ
//    <0=>�ڷ�ʽ0�У�������ΪPCLK1ʱ�ӵ�1/48
//    <1=>�ڷ�ʽ0�У�������ΪPCLK1ʱ�ӵ�1/12
// <o0.10> PS_��żУ��ѡ��λ
//  <0=>��У��
//  <1=>żУ��
// <o0.11..12> MULTIE_�ھ�λ����ѡ��λ
//  <0=>�����Զ���
//  <1=>���ͨѶ��־λ
//  <2=>��żУ��λ
// <q0.17> REN_UART���չ���ʹ��λ
//    <i>0:���ý��չ���
//    <i>1:ʹ�ܽ��չ���
// <q0.18> TEN_UART���͹���ʹ��λ
//    <i>0:���÷��͹���
//    <i>1:ʹ�ܷ��͹���
// <o0.21> RNEG_UART���ռ��Կ���λ
//    <0=>�������ݲ�ȡ��
//    <1=>��������ȡ��
// <o0.22> TNEG_UART���ͼ��Կ���λ
//    <0=>�������ݲ�ȡ��
//    <1=>��������ȡ��
// <q0.23> FER_֡�����������λ
//    <i>0: ��ֹֹͣλȷ�ϼ��飬�κ�ֹͣλ������λRI
//    <i>1: ����ֹͣλȷ�ϼ��飬ֻ����Ч��ֹͣλ(1)������λRI
// <e0.16> LINģʽ
//    <i>0: ��ֹLINģʽ
//    <i>1: ʹ��LINģʽ
// <o0.15> SBK_LINͬ�����ʹ��λ
//    <0=>������ͬ�����
//    <1=>����ͬ�������������ɺ��Զ�����
// <q0.6> LBDIE_LIN��Ϸָ����ж�ʹ��λ
//    <i>0: ��ֹLIN��Ϸָ����жϹ���
//    <i>1: ����LIN��Ϸָ����жϹ���
// <o0.7> LBDL_ͬ����������ֵ����
//  <0=>�͵�ƽ���ȴ���10BIT�͵�ƽ
//  <1=>�͵�ƽ���ȴ���11BIT�͵�ƽ
//</e>
//<h>FIFO
// <o0.24> UARXMODE_UART Rx FIFO MODEѡ��λ
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
// <o0.25> UARXFIFO_UART Rx FIFO���ܿ���
//    <0=>��׼UART 
//    <1=>��Rx FIFO��UART
// <o0.26> UATXFIFO_UART Tx FIFO���ܿ���
//    <0=>��׼UART 
//    <1=>��Tx FIFO��UART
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


//<h>ADDR_UART��ַ���üĴ���
//<i>0x10 b31~16 b15~8 b7~0  
//<i>ADDR -      SMAR  SADDR 
// <o0.0..7> SADDR_UART��Ӳ����ַ<0-0xFF>
// <o0.8..15> SMAR_λ���μĴ���<0-0xFF>
//<i>����SADDR����Щλ�ᱻ���
//</h>
#define     CFG_UART1_ADDR_INIT 0
//<h>CR_UART���ƼĴ���
//<i>0x18 b31~27 b26      b25      b24 b23 b22  b21  b20 b19 b18 b17 b16   b15 b14~13 b12~11 b10 b9 b8    b7   b6    b5   b4  b3  b2    b1     b0   
//<i>CR   -      UATXFIFO UARXFIFO -   FER TNEG RNEG -   -   TEN REN LINEN SBK SM     MULTIE PS  -  SMOD0 LBDL LBDIE TCIE TIE RIE SMOD2 SBRTEN STOP 
// <o0.13..14> SM_UART���з�ʽ����λ
//    <0=>��ʽ0��ͬ����ʽ���̶�������
//    <1=>��ʽ1��8λ�첽��ʽ���ɱ䲨����
//    <2=>��ʽ2��9λ�첽��ʽ���̶�������
//    <3=>��ʽ3��9λ�첽��ʽ���ɱ䲨����
// <o0.0> STOP_ֹͣλλ��ѡ��λ
//     <0=>ѡ��ʹ��1λֹͣλ
//     <1=>ѡ��ʹ��2λֹͣλ
// <o0.1> SBRTEN_UART�����ʷ�����ʹ�ܿ���λ
//    <0=>���ò����ʷ�����
//    <1=>ʹ�ܲ����ʷ�����
// <o0.2> SMOD2_UART��ʽ2�����ʿ���λ
//    <0=>�ڷ�ʽ2�У�������ΪPCLK1ʱ�ӵ�1/256
//    <1=>�ڷ�ʽ2�У�������ΪPCLK1ʱ�ӵ�1/128
// <q0.3> RIE_���ֽڽ����ж�ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λRI�����ж�
//    <i>1: ���������жϱ�־λRI�����ж�
// <q0.4> TIE_���ֽڴ����ж�ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λTI�����ж�
//    <i>1: ���������жϱ�־λTI�����ж� 
// <q0.5> TCIE_ȫ�����ݷ�������ж�ʹ��λ
//    <i>0: ��ֹ���ݷ�����ɱ�־λTC�����жϹ���
//    <i>1: �������ݷ�����ɱ�־λTC�����жϹ���
// <o0.8> SMOD0_UART��ʽ0�����ʿ���λ
//    <0=>�ڷ�ʽ0�У�������ΪPCLK1ʱ�ӵ�1/48
//    <1=>�ڷ�ʽ0�У�������ΪPCLK1ʱ�ӵ�1/12
// <o0.10> PS_��żУ��ѡ��λ
//  <0=>��У��
//  <1=>żУ��
// <o0.11..12> MULTIE_�ھ�λ����ѡ��λ
//  <0=>�����Զ���
//  <1=>���ͨѶ��־λ
//  <2=>��żУ��λ
// <q0.17> REN_UART���չ���ʹ��λ
//    <i>0:���ý��չ���
//    <i>1:ʹ�ܽ��չ���
// <q0.18> TEN_UART���͹���ʹ��λ
//    <i>0:���÷��͹���
//    <i>1:ʹ�ܷ��͹���
// <o0.21> RNEG_UART���ռ��Կ���λ
//    <0=>�������ݲ�ȡ��
//    <1=>��������ȡ��
// <o0.22> TNEG_UART���ͼ��Կ���λ
//    <0=>�������ݲ�ȡ��
//    <1=>��������ȡ��
// <q0.23> FER_֡�����������λ
//    <i>0: ��ֹֹͣλȷ�ϼ��飬�κ�ֹͣλ������λRI
//    <i>1: ����ֹͣλȷ�ϼ��飬ֻ����Ч��ֹͣλ(1)������λRI
// <e0.16> LINģʽ
//    <i>0: ��ֹLINģʽ
//    <i>1: ʹ��LINģʽ
// <o0.15> SBK_LINͬ�����ʹ��λ
//    <0=>������ͬ�����
//    <1=>����ͬ�������������ɺ��Զ�����
// <q0.6> LBDIE_LIN��Ϸָ����ж�ʹ��λ
//    <i>0: ��ֹLIN��Ϸָ����жϹ���
//    <i>1: ����LIN��Ϸָ����жϹ���
// <o0.7> LBDL_ͬ����������ֵ����
//  <0=>�͵�ƽ���ȴ���10BIT�͵�ƽ
//  <1=>�͵�ƽ���ȴ���11BIT�͵�ƽ
//</e>
//<h>FIFO
// <o0.24> UARXMODE_UART Rx FIFO MODEѡ��λ
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
// <o0.25> UARXFIFO_UART Rx FIFO���ܿ���
//    <0=>��׼UART 
//    <1=>��Rx FIFO��UART
// <o0.26> UATXFIFO_UART Tx FIFO���ܿ���
//    <0=>��׼UART 
//    <1=>��Tx FIFO��UART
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


//<h>ADDR_UART��ַ���üĴ���
//<i>0x10 b31~16 b15~8 b7~0  
//<i>ADDR -      SMAR  SADDR 
// <o0.0..7> SADDR_UART��Ӳ����ַ<0-0xFF>
// <o0.8..15> SMAR_λ���μĴ���<0-0xFF>
//<i>����SADDR����Щλ�ᱻ���
//</h>
#define     CFG_UART2_ADDR_INIT 0
//<h>CR_UART���ƼĴ���
//<i>0x18 b31~27 b26      b25      b24 b23 b22  b21  b20 b19 b18 b17 b16   b15 b14~13 b12~11 b10 b9 b8    b7   b6    b5   b4  b3  b2    b1     b0   
//<i>CR   -      UATXFIFO UARXFIFO -   FER TNEG RNEG -   -   TEN REN LINEN SBK SM     MULTIE PS  -  SMOD0 LBDL LBDIE TCIE TIE RIE SMOD2 SBRTEN STOP 
// <o0.13..14> SM_UART���з�ʽ����λ
//    <0=>��ʽ0��ͬ����ʽ���̶�������
//    <1=>��ʽ1��8λ�첽��ʽ���ɱ䲨����
//    <2=>��ʽ2��9λ�첽��ʽ���̶�������
//    <3=>��ʽ3��9λ�첽��ʽ���ɱ䲨����
// <o0.0> STOP_ֹͣλλ��ѡ��λ
//     <0=>ѡ��ʹ��1λֹͣλ
//     <1=>ѡ��ʹ��2λֹͣλ
// <o0.1> SBRTEN_UART�����ʷ�����ʹ�ܿ���λ
//    <0=>���ò����ʷ�����
//    <1=>ʹ�ܲ����ʷ�����
// <o0.2> SMOD2_UART��ʽ2�����ʿ���λ
//    <0=>�ڷ�ʽ2�У�������ΪPCLK1ʱ�ӵ�1/256
//    <1=>�ڷ�ʽ2�У�������ΪPCLK1ʱ�ӵ�1/128
// <q0.3> RIE_���ֽڽ����ж�ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λRI�����ж�
//    <i>1: ���������жϱ�־λRI�����ж�
// <q0.4> TIE_���ֽڴ����ж�ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λTI�����ж�
//    <i>1: ���������жϱ�־λTI�����ж� 
// <q0.5> TCIE_ȫ�����ݷ�������ж�ʹ��λ
//    <i>0: ��ֹ���ݷ�����ɱ�־λTC�����жϹ���
//    <i>1: �������ݷ�����ɱ�־λTC�����жϹ���
// <o0.8> SMOD0_UART��ʽ0�����ʿ���λ
//    <0=>�ڷ�ʽ0�У�������ΪPCLK1ʱ�ӵ�1/48
//    <1=>�ڷ�ʽ0�У�������ΪPCLK1ʱ�ӵ�1/12
// <o0.10> PS_��żУ��ѡ��λ
//  <0=>��У��
//  <1=>żУ��
// <o0.11..12> MULTIE_�ھ�λ����ѡ��λ
//  <0=>�����Զ���
//  <1=>���ͨѶ��־λ
//  <2=>��żУ��λ
// <q0.17> REN_UART���չ���ʹ��λ
//    <i>0:���ý��չ���
//    <i>1:ʹ�ܽ��չ���
// <q0.18> TEN_UART���͹���ʹ��λ
//    <i>0:���÷��͹���
//    <i>1:ʹ�ܷ��͹���
// <o0.21> RNEG_UART���ռ��Կ���λ
//    <0=>�������ݲ�ȡ��
//    <1=>��������ȡ��
// <o0.22> TNEG_UART���ͼ��Կ���λ
//    <0=>�������ݲ�ȡ��
//    <1=>��������ȡ��
// <q0.23> FER_֡�����������λ
//    <i>0: ��ֹֹͣλȷ�ϼ��飬�κ�ֹͣλ������λRI
//    <i>1: ����ֹͣλȷ�ϼ��飬ֻ����Ч��ֹͣλ(1)������λRI
// <e0.16> LINģʽ
//    <i>0: ��ֹLINģʽ
//    <i>1: ʹ��LINģʽ
// <o0.15> SBK_LINͬ�����ʹ��λ
//    <0=>������ͬ�����
//    <1=>����ͬ�������������ɺ��Զ�����
// <q0.6> LBDIE_LIN��Ϸָ����ж�ʹ��λ
//    <i>0: ��ֹLIN��Ϸָ����жϹ���
//    <i>1: ����LIN��Ϸָ����жϹ���
// <o0.7> LBDL_ͬ����������ֵ����
//  <0=>�͵�ƽ���ȴ���10BIT�͵�ƽ
//  <1=>�͵�ƽ���ȴ���11BIT�͵�ƽ
//</e>
//<h>FIFO
// <o0.24> UARXMODE_UART Rx FIFO MODEѡ��λ
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
// <o0.25> UARXFIFO_UART Rx FIFO���ܿ���
//    <0=>��׼UART 
//    <1=>��Rx FIFO��UART
// <o0.26> UATXFIFO_UART Tx FIFO���ܿ���
//    <0=>��׼UART 
//    <1=>��Tx FIFO��UART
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
//<i>CR_SPI���ƼĴ���
//<i>0x00C b31~19 b18    b17~16 b15   b14   b13 b12 b11   b10   b9 b8  b7   b6   b5   b4    b3~0 
//<i>CR    -      FIFOEN SPDATL SPSFF SPIEN -   -   SPTIE SPRIE -  DIR MSTR CPHA CPOL SSDIS SPR 
// <q0.14> SPIEN_SPIʹ��λ
// <o0.7> MSTR_SPI�����豸����λ
//     <0=>����SPIΪ���豸
//     <1=>����SPIΪ���豸
// <o0.0..3> SPR_ʱ�ӷ�Ƶ����λ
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
//    ����:����
// <o0.4> SSDIS_NSS���ſ���λ
//    <0=>����/��ģʽ�£���NSS����
//    <1=>����/��ģʽ�£��ر�NSS���ţ����������MODF�ж�����
//    <i>�ڴ�ģʽ�£����CPHA=0����λ��������
// <o0.5> CPOL_ʱ�Ӽ��Կ���λ
//    <0=>��IDLE״̬��CK���ڵ͵�ƽ
//    <1=>��IDLE״̬��CK���ڸߵ�ƽ
// <o0.6> CPHA_ʱ����λ����λ
//     <0=>CK���ڵĵ�һ�زɼ�����
//     <1=>CK���ڵĵڶ��زɼ�����
// <o0.8> DIR_���ݴ��ͷ���ѡ��λ
//     <0=>MSB���ȷ���
//     <1=>LSB���ȷ���
// <q0.10> SPRIE_SPI�Ľ����жϱ�־ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λSPRI�����ж�
//    <i>1: ���������жϱ�־λSPRI�����ж�
// <q0.11> SPTIE_SPI�Ĵ����жϱ�־ʹ��λ
//    <i>0: ��ֹ�����жϱ�־λSPTI�����ж�
//    <i>1: ���������жϱ�־λSPTI�����ж�
// <o0.15> SPSFF_�ӻ����ٷ���ģʽ����λ
//  <0=>��ͨģʽ
//  <1=>����ģʽ
//<i>CPHA=0ʱ��Ч
//<i>��ͨģʽ�£��ӻ���SS������ÿ�δ�����һ�����ݣ�8λ��16λ������뱻���ߣ�������һ������ǰ�����������SS���������ݵ���λ�Ĵ���
//<i>����ģʽ�£��ӻ����͵ĵ�һ��������Ҫ��SS���½������������ڶ��������������ϸ��������һ��CLK�����ص���λ�Ĵ�����ע�������ͻ�����û�������򲻻���أ�
// <o0.16..17> SPDATL_�����ֳ���ѡ��λ
//     <0=>ÿ�η���8bit����
//     <1=>ÿ�η���16bit���� 
//     <2=>ÿ�η���32bit����
// <o0.18> FIFOEN_SPI Rx FIFO���ܿ���
//    <0=>��׼SPI
//    <1=>��FIFO��SPI
//    <i>SPI FIFO����Tx/Rx�ɶԳ��֣�ֻ��һ��ʹ�ܿ���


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


//<h>CR_TWI���ƼĴ���
//<i>0x018 b31~16 b15   b14~11 b10    b9   b8    b7~6 b5~4 b3 b2  b1  b0 
//<i>CR    -      TWIEN -      TWINTE ETOT EFREE CNT  CR   -  STA STO AA 
// <o0.15> TWIEN_TWIʹ��λ
//    <0=>�ر�TWI
//    <1=>ʹ��TWI
// <q0.10> TWINTE_TWI�ķ��ͽ����жϱ�־ʹ��λ
//    <i>0: ��ֹTWI�жϱ�־λTWINT�����ж�
//    <i>1: ����TWI�жϱ�־λTWINT�����ж�
// <q0.9> ETOT_���߳�ʱ��־ʹ��λ
//    <i>0: ��ֹTWI���߳�ʱ����TOUT��־
//    <i>1: ����TWI���߳�ʱ����TOUT��־
// <q0.8> EFREE_SCL�ߵ�ƽ��ʱ��־ʹ��λ
//    <i>0: ��ֹSCL�ߵ�ƽ��ʱ����TFREE��־
//    <i>1: ����SCL�ߵ�ƽ��ʱ����TFREE��־
// <o0.6..7> CNT_���߳�ʱ��������λ
//    <0=>N=25000
//    <1=>N=50000
//    <2=>N=100000
//    <3=>N=200000
//    <i>Nֵ�����߳�ʱ������ʹ��
// <o0.4..5> CR_TWI��Ƶϵ��
//    <0=>64
//    <1=>16
//    <2=>4
//    <3=>1
// <o0.2> STA_��ʼλ
//    <0=>��������ʼ����
//    <1=>�����߿���ʱ������ʼ����
//<i>��STA=1ʱ������ʼ������������ģʽ������Ѿ�����ģʽ�������ظ���ʼ����
//<i>��STA��STO����λʱ�����������ģʽ���������߷���һ��ֹͣ������Ȼ����һ����ʼ����������ӿڴ��ڴ�ģʽ�������һ���ڲ�ֹͣ�������������͵�������
// <o0.0> AA_����Ӧ���־λ
//    <0=>�ظ�����Ӧ���źţ�SDA�ߵ�ƽ��
//    <1=>�ظ���Ӧ���źţ�SDA�͵�ƽ�� 
//</h>
#define     CFG_TWI_CR_INIT     4


//<h>ADDR_TWI��ַ���üĴ���
//<i>0x014 b31~24 b23~17 b16~8 b7~1 b0 
//<i>ADDR  -      TWIAMR -     ADDR GC 
// <q0.0> GC_ͨ�õ�ַʹ��λ
//    <i>0: ��ֹ��Ӧͨ�õ�ַ
//    <i>1: ������Ӧͨ�õ�ַ
// <o0.1..7> ADDR_TWI��ַ����λ<0-0x7F>
// <o0.17..23> TWIAMR_TWI��ַ����λ<0-0x7F>
//<i>TWIAMR��ÿһλ������TWIADR��ַ�Ĵ�������Ӧ�ĵ�ַλ���������λ��1����ַƥ���߼���������ĵ�ַλ��TWIADR�е���Ӧ��ַλ�ıȽϽ�����������λ��0����������Ӧλ�ıȽϽ��
//</h>
#define     CFG_TWI_ADDR_INIT   0


//<h>BRT_TWI���������üĴ���
//<i>0x00C b31~8 b7~0 
//<i>BRT   -     BRT  
// <o0.0..7> BRT_TWI�ı���������λ<0-255>
//</h>
#define     CFG_TWI_BRT_INIT    0


//<h>HOC_TWI�ߵ�ƽ��ʱ������üĴ���
//<i>0x008 b31~8 b7~0 
//<i>HOC   -     HOC  
// <o0.0..7> HOC_TWI��SCL���߸ߵ�ƽ��ʱ�������λ<0-255>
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


//<h>CGCR_CANȫ�����üĴ���
//<i>0x200 b31~12 b11 b10    b9       b8        b7     b6 b5   b4     b3       b2  b1  b0    
//<i>CGCR  -      EIT DIAGEN INTERNAL LOOP-BACK IGNACK LO DDIR TSTPEN BUFFLOCK CTX CRX CANEN 
// <o0.0> CANEN_CANģ��ʹ������λ
//    <0=>CANģ��ʧ��
//    <1=>CANģ��ʹ��
// <o0.1> CRX_���յ�ƽ����
//    <0=>���Ե�ƽΪ0�����Ե�ƽΪ1
//    <1=>���Ե�ƽΪ1�����Ե�ƽΪ0
// <o0.2> CTX_���͵�ƽ����
//    <0=>���Ե�ƽΪ0�����Ե�ƽΪ1
//    <1=>���Ե�ƽΪ1�����Ե�ƽΪ0
// <o0.3> BUFFLOCK_��������λ
//    <0=>��ֹ��������������
//    <1=>������������������
// <o0.4> TSTPEN_ʱ��ͬ��ʹ��
//    <0=>ʱ��ͬ��ʧ��
//    <1=>ʱ��ͬ��ʹ��
// <o0.5> DDIR_���ݴ洢λ��
//    <0=>�Ƚ��յ��Ĵ洢�ڸ�λ��ַ������յ��Ĵ洢�ڵ�λ��ַ
//    <1=>�Ƚ��յ��Ĵ洢�ڵ�λ��ַ������յ��Ĵ洢�ڸ�λ��ַ
// <o0.6> LO_����ģʽ����
//    <0=>��������/��������
//    <1=>ֻ�����������ݣ���������Ϣ��Ӧ��
// <q0.7> IGNACK_����ACKλ
//    <i>0:����ģʽ
//    <i>1:�������ݺ����ACKλ
// <q0.8> LOOPBACK_�ػ�ģʽ
//    <i>0:����ģʽ
//    <i>1:�ػ�ģʽʹ��
// <q0.9> INTERNAL_�ڲ�ģʽ
//    <i>0:����ģʽ
//    <i>1:�ڲ�ģʽʹ��
// <q0.10> DIAGEN_��Ϲ���ʹ��λ
//    <i>0:����ģʽ
//    <i>1:��Ϲ���ʹ��
// <o0.11> EIT_�����ж�����
//    <0=>ÿ�����ߴ���EIPNDλ������
//    <1=>ֻ�е�����״̬�ı�ʱEIPND������
//</h>

#define     CFG_CAN0_CGCR_INIT  1
//<h>CTIM_CANʱ��Ĵ���
//<i>0x204 b31~16 b15~9 b8~7 b6~3  b2~0  
//<i>CTIM  -      PSC   SJW  TSEG1 TSEG2 
// <o0.0..2> TSEG2_��λ2
//    <0=>1tq
//    <1=>2tq
//    <2=>3tq
//    <3=>4tq
//    <4=>5tq
//    <5=>6tq
//    <6=>7tq
//    <7=>8tq
// <o0.3..6> TSEG1_��λ1
//    <0=>���Ƽ�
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
// <o0.7..8> SJW_ͬ����ת����
//    <0=>1tq
//    <1=>2tq
//    <2=>3tq
//    <3=>4tq
// <o0.9..15> PSC_Ԥ��Ƶ����<0-127>
//<i>ʵ��Ԥ��Ƶֵ = ����ֵ + 2����СԤ��ƵΪ2��Ƶ�����Ԥ��ƵΪ128��Ƶ
//</h>
#define     CFG_CAN0_CTIM_INIT  17408
//<h>GMSKX_CANȫ�����μĴ���
//<i>0x208 b31~16 b15~1 b0   
//<i>GMSKX -      GM    XRTR 
// <q0.0> XRTR_��չ֡Զ������λ
//  <i>0: ��ֹ
//  <i>1: ʹ��
// <o0.1..15> XGM_IDȫ������λXGM bit14~0 <0-0x7FFF>
//</h>

#define     CFG_CAN0_GMSKX_INIT 32766
//<h>GMSKB_CANȫ�����μĴ���
//<i>0x20C b31~16 b15~5 b4  b3  b2~0 
//<i>GMSKB -      GME   RTR IDE GM   
// <o0.0..2> XGM_��չ֡IDȫ������λXGM bit17~15<0-0x7>
// <o0.3> IDE_��չָ֡ʾλ
// <o0.4> RTRSRR_Զ��ָ֡ʾλ
// <o0.5..15> GMXGM_��չ֡IDλ bit28-18 <0-0x7FF>
//</h>

#define     CFG_CAN0_GMSKB_INIT 65031
//<h>BMSKX_CAN�������μĴ���
//<i>0x210 b31~16 b15~1 b0   
//<i>BMSKX -      BM    XRTR 
// <q0.0> XRTR_��չ֡Զ������λ
//  <i>0: ��ֹ
//  <i>1: ʹ��
// <o0.1..15> XBM_��չ֡ID����λ bit14~0 <0-0x7FFF>
//</h>

#define     CFG_CAN0_BMSKX_INIT 32767
//<h>BMSKB_CAN�������μĴ���
//<i>0x214 b31~16 b15~5 b4  b3  b2~0 
//<i>BMSKB -      BME   RTR IDE BM   
// <o0.0..2> XBM_����IDȫ������λBM bit17~15<0-0x7>
// <o0.3> IDE_��չָ֡ʾλ
// <o0.4> RTRSRR_Զ��ָ֡ʾλ
// <o0.5..15> BMXBM_��չ֡IDλbit28-18 <0-0x7FF>
//</h>

#define     CFG_CAN0_BMSKB_INIT 65031
//<h>CIEN_CAN�ж�ʹ�ܼĴ���
//<i>0x218 b31~16 b15  b14   b13   b12   b11   b10   b9   b8   b7   b6   b5   b4   b3   b2   b1   b0   
//<i>CIEN  -      EIEN IEN14 IEN13 IEN12 IEN11 IEN10 IEN9 IEN8 IEN7 IEN6 IEN5 IEN4 IEN3 IEN2 IEN1 IEN0 
// <o0.15> EIEN_�����ж�ʹ��λ
//    <0=>��ֹ�����ж�
//    <1=>���������жϣ��ҵ�TEC��REC�б仯ʱ�����һ�������ж�
// <q0.0> IEN0_����0�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.1> IEN1_����1�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.2> IEN2_����2�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.3> IEN3_����3�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.4> IEN4_����4�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.5> IEN5_����5�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.6> IEN6_����6�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.7> IEN7_����7�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.8> IEN8_����8�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.9> IEN9_����9�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.10> IEN10_����10�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.11> IEN11_����11�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.12> IEN12_����12�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.13> IEN13_����13�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
// <q0.14> IEN14_����14�ж�ʹ��λ
//    <i>0:����x�ж�ʧ��
//    <i>1:����x�ж�ʹ��
//</h>

#define     CFG_CAN0_CIEN_INIT  0


#if (CFG_CAN0_CIEN_INIT != 0)
	#define CFG_CAN_INT_EN 1
#else
	#define CFG_CAN_INT_EN 0
#endif
//<h>CICEN_CAN�ж���ʹ�ܼĴ���
//<i>0x224 b31~16 b15   b14    b13    b12    b11    b10    b9    b8    b7    b6    b5    b4    b3    b2    b1    b0    
//<i>CICEN -      EICEN ICEN14 ICEN13 ICEN12 ICEN11 ICEN10 ICEN9 ICEN8 ICEN7 ICEN6 ICEN5 ICEN4 ICEN3 ICEN2 ICEN1 ICEN0 
// <q0.15> EICEN_�����ж���ʹ��λ
//    <i>0=�����жϹ�����ʾ���ж���Ĵ�����CSTPND����
//    <i>1=�����жϹ�����ʾ���ж���Ĵ�����CSTPND����
// <q0.0> ICEN0_������0�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.1> ICEN1_������1�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.2> ICEN2_������2�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.3> ICEN3_������3�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.4> ICEN4_������4�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.5> ICEN5_������5�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.6> ICEN6_������6�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.7> ICEN7_������7�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.8> ICEN8_������8�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.9> ICEN9_������9�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.10> ICEN10_������10�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.11> ICEN11_������11�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.12> ICEN12_������12�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.13> ICEN13_������13�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
// <q0.14> ICEN14_������14�ж���ʹ��λ
//    <0=>����x�жϹ���λû�иı�
//    <1=>��λ�����x����λIPND
//</h>
#define     CFG_CAN0_CICEN_INIT 0
//<h>CTMR_CAN��ʱ���Ĵ���
//<i>0x234 b31~16 b15~0 
//<i>CTMR  -      CTMR  
// <o0.0..15> CTMR_���涨ʱ����ֵ <0-65535>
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
//<i>CR_FIFO���ƼĴ���
//<i>0x04 b31~20 b19   b18   b17    b16    b15~14 b13~12 b11~10   b9~8     b7~6  b5~4  b3     b2      b1       b0       
//<i>CR   -      TXFEN RXFEN TXFRST RXFRST TXTRIG RXTRIG TXWRBITW RXRDBITW TXMAP RXMAP RXMODE RXOVFIE TXTRIGIE RXTRIGIE 
// <q0.18> RXFEN_Rx FIFOʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.19> TXFEN_Tx FIFOʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <o0.3> RXMODE_Rx FIFO MODEѡ��λ
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
//<i>��λֻ��UART�����������壬��SPI������������
// <o0.4..5> RXMAP_Rx FIFO������ӳ��ѡ��
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4��FIFO��֧��SPI��8��FIFO֧��SPI
// <o0.6..7> TXMAP_Tx FIFO������ӳ��ѡ��
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4��FIFO��֧��SPI��8��FIFO֧��SPI
// <o0.8..9> RXRDBITW_Rx FIFO�������ݵ�λ��
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.10..11> TXWRBITW_Tx FIFOд�����ݵ�λ��
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.12..13> RXTRIG_Rx FIFO����������
//<0=>Rx FIFO more than 1/4 full
//<1=>Rx FIFO more than 1/2 full
//<2=>Rx FIFO more than 3/4 full
//<3=>Rx FIFO ��һ������
// <o0.14..15> TXTRIG_Tx FIFO����������
//<i>The trigger points for Tx FIFO 
//<0=>Tx FIFO less than 1/4 full
//<1=>Tx FIFO less than 1/2 full
//<2=>Tx FIFO less than 3/4 full
//<3=>Tx FIFO empty
// <q0.0> RXTRIGIE_Rx FIFO�������������ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.1> TXTRIGIE_Tx FIFO�������������ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.2> RXOVFIE_Rx FIFO����������ͻ�ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��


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
//<i>CR_FIFO���ƼĴ���
//<i>0x04 b31~20 b19   b18   b17    b16    b15~14 b13~12 b11~10   b9~8     b7~6  b5~4  b3     b2      b1       b0       
//<i>CR   -      TXFEN RXFEN TXFRST RXFRST TXTRIG RXTRIG TXWRBITW RXRDBITW TXMAP RXMAP RXMODE RXOVFIE TXTRIGIE RXTRIGIE 
// <q0.18> RXFEN_Rx FIFOʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.19> TXFEN_Tx FIFOʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��


// <o0.3> RXMODE_Rx FIFO MODEѡ��λ
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
//<i>��λֻ��UART�����������壬��SPI������������
// <o0.4..5> RXMAP_Rx FIFO������ӳ��ѡ��
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4��FIFO��֧��SPI��8��FIFO֧��SPI
// <o0.6..7> TXMAP_Tx FIFO������ӳ��ѡ��
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>Reserved
//    <i>4��FIFO��֧��SPI��8��FIFO֧��SPI
// <o0.8..9> RXRDBITW_Rx FIFO�������ݵ�λ��
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.10..11> TXWRBITW_Tx FIFOд�����ݵ�λ��
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32bits 
//    <3=>Reserved
// <o0.12..13> RXTRIG_Rx FIFO����������
//<0=>Rx FIFO more than 1/4 full
//<1=>Rx FIFO more than 1/2 full
//<2=>Rx FIFO more than 3/4 full
//<3=>Rx FIFO ��һ������
// <o0.14..15> TXTRIG_Tx FIFO����������
//<i>The trigger points for Tx FIFO 
//<0=>Tx FIFO less than 1/4 full
//<1=>Tx FIFO less than 1/2 full
//<2=>Tx FIFO less than 3/4 full
//<3=>Tx FIFO empty
// <q0.0> RXTRIGIE_Rx FIFO�������������ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.1> TXTRIGIE_Tx FIFO�������������ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.2> RXOVFIE_Rx FIFO����������ͻ�ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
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
//<i>CR_FIFO���ƼĴ���
//<i>0x04 b31~20 b19   b18   b17    b16    b15~14 b13~12 b11~10   b9~8     b7~6  b5~4  b3     b2      b1       b0       
//<i>CR   -      TXFEN RXFEN TXFRST RXFRST TXTRIG RXTRIG TXWRBITW RXRDBITW TXMAP RXMAP RXMODE RXOVFIE TXTRIGIE RXTRIGIE 
// <q0.18> RXFEN_Rx FIFOʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.19> TXFEN_Tx FIFOʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <o0.3> RXMODE_Rx FIFO MODEѡ��λ
//    <0=>8bits Mode
//    <1=>(8+N)bits Mode
//<i>��λֻ��UART�����������壬��SPI������������
// <o0.4..5> RXMAP_Rx FIFO������ӳ��ѡ��
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>SPI
// <o0.6..7> TXMAP_Tx FIFO������ӳ��ѡ��
//    <0=>UART0
//    <1=>UART1
//    <2=>UART2
//    <3=>SPI  
//    <i>8��FIFO֧��SPI
// <o0.8..9> RXRDBITW_Rx FIFO�������ݵ�λ��
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32 bits 
//    <3=>Reserved
// <o0.10..11> TXWRBITW_Tx FIFOд�����ݵ�λ��
//    <0=>8 bits  
//    <1=>16 bits
//    <2=>32bits 
//    <3=>Reserved
// <o0.12..13> RXTRIG_Rx FIFO����������
//<0=>Rx FIFO more than 1/4 full
//<1=>Rx FIFO more than 1/2 full
//<2=>Rx FIFO more than 3/4 full
//<3=>Rx FIFO ��һ������
// <o0.14..15> TXTRIG_Tx FIFO����������
//<i>The trigger points for Tx FIFO 
//<0=>Tx FIFO less than 1/4 full
//<1=>Tx FIFO less than 1/2 full
//<2=>Tx FIFO less than 3/4 full
//<3=>Tx FIFO empty


// <q0.0> RXTRIGIE_Rx FIFO�������������ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.1> TXTRIGIE_Tx FIFO�������������ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
// <q0.2> RXOVFIE_Rx FIFO����������ͻ�ж�ʹ��λ
//    <i>0: ��ֹ
//    <i>1: ʹ��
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
