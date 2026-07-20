
/*==============================================================================
           Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
--------------------------------------------------------------------------------
Project Name  : SH79F2204_Define.h
Description   : Header file for keil assembler
Notice        :
             1:

Author        : juginhine (email: juginhine@139.com/white.zhu@sinowealth.com.cn)
Start Date    : 2009/11/09 09:50:29
Version       : V0.0
Function List :
             1:
             2:

RevisionHistory:
Rev#  CheckSum   Date     Author     Comments(Function+Date)
------+--------+----------+---------+-------------------------------------------
0.0     XXXX   2009/11/09 juginhine Just create the file
0.1
==============================================================================*/

#ifndef  _SH79F2204_FUNCTION_H_
#define  _SH79F2204_FUNCTION_H_

#define UUP 1
#define VUP 2
#define WUP 4
#define UDW 8
#define VDW 0x10
#define WDW 0x20


/*1:3.3V 0:2.5V*/
#define VREF2_5 0
#define VREF3_3 1
#define VREFVOL VREF2_5
//0:AVDD; 1:external VREF; 2:internal VREF
#define AVDD_REF 0        //VAC, IC and IAC pull to AVDD/2
#define EXVREF_REF 1      
#define INVREF_REF 2			//VAC pull to VREF,7.5K, IC and IAC pull to VREF/2
#define ADC1_VREF AVDD_REF
#define ADC2_VREF AVDD_REF
#define ADC3_VREF AVDD_REF
/*sys clk definition*/
//#define SYS_CLK_1                 120 //(Mhz)
//#define PCLK2_M                 SYS_CLK_1/2 //(Mhz)		//APB2  
//#define PCLK2  ((uint32_t)(PCLK2_M)*1000000ul)   //(hz)
//#define PCLK1_M                 PCLK2_M/2 //(Mhz)		//APB1  
//#define PCLK1  ((uint32_t)(PCLK1_M)*1000000ul)   //(hz)

/*Motor PWMCLK*/
#define MCM_DEV   MCM
#define SAT_BIT   0x2
#define PWM_FREQ   (CFG_MCM_PWMP_F/1000)                   
#define POSTP_INIT  CFG_MCM_PWMPSQ_INIT
#define MCM_FLTCON_INIT  CFG_MCM_FLTCON_INIT
#define	ClrFltcon()		MCM_DEV->FLTWEN = 0x33CC;MCM_DEV->FLTCON.V32 |= 0x70000;MCM_DEV->FLTWEN = 0xAA
#define	HasFltFlag()		(MCM_DEV->FLTCON.BIT.FLT2STAT | MCM_DEV->FLTCON.BIT.FLT1STAT | MCM_DEV->FLTCON.BIT.FLT0STAT)
#define MOTOR_ADC  ADC
#define PDCON_SET  MCM_DEV->PWMCON1.BIT.PDCON0

#define PWM_PERIOD (MCM_DEV->PWMP)
#define PWMP_INIT   PWM_PERIOD


#define PWM0D_16     (MCM_DEV->PWM0D)
#define PWM1D_16     (MCM_DEV->PWM1D)
#define PWM2D_16     (MCM_DEV->PWM2D)
#define PWM01D_16    (MCM_DEV->PWM01D)
#define PWM11D_16    (MCM_DEV->PWM11D)
#define PWM21D_16    (MCM_DEV->PWM21D)
#define PWMCMP1_16   (MCM_DEV->PWMCMP1)
#define PWMCMP2_16   (MCM_DEV->PWMCMP2) 

#define DEAD_TIME     20		//2.0us
#define DEAD_TIMEPWM  (PCLK2_M*DEAD_TIME)/10	

//--------------------------------------
// ADC definition
//--------------------------------------

#define     ADC3_CH_COUNT             5           //定義系統有多少通道AD採集      /*must be set*/

#define     ADC3_CH1_EN               ENABLE      //AD採集通道1是否開啟           /*must be set*/
#define     ADC3_CH2_EN               ENABLE      //AD採集通道2是否開啟           /*must be set*/
#define     ADC3_CH3_EN               ENABLE      //AD採集通道3是否開啟           /*must be set*/
#define     ADC3_CH4_EN               ENABLE      //AD採集通道4是否開啟           /*must be set*/
#define     ADC3_CH5_EN               ENABLE      //AD採集通道5是否開啟           /*must be set*/

#define     AD_SAMPLE_CH_1          0   //ad實際採集第一個通道          /*must be set*/
#define     AD_SAMPLE_CH_2          1   //ad實際採集第二個通道          /*must be set*/
#define     AD_SAMPLE_CH_3          2   //ad實際採集第三個通道          /*must be set*/
#define     AD_SAMPLE_CH_4          3   //ad實際採集第四個通道          /*must be set*/
#define     AD_SAMPLE_CH_5          4   //ad實際採集第五個通道          /*must be set*/

#define     AD_INX_PIPE_RESULT      0           //PIPE ad採集值在數組中的索引   /*must be set*/
#define     AD_INX_ENV_RESULT       1           //ENV  ad採集值在數組中的索引   /*must be set*/
#define     AD_INX_EXU_RESULT       2           //EXU  ad採集值在數組中的索引   /*must be set*/
#define     AD_INX_IPMT_RESULT      3           //IPMT ad採集值在數組中的索引   /*must be set*/
#define     AD_INX_SUC_RESULT       4           //SUC  ad採集值在數組中的索引   /*must be set*/

#define     AD_INX_1         AD_INX_PIPE_RESULT  //ad採集值在數組中的索引        /*must be set*/
#define     AD_INX_2         AD_INX_ENV_RESULT  //ad採集值在數組中的索引        /*must be set*/
#define     AD_INX_3         AD_INX_EXU_RESULT //ad採集值在數組中的索引        /*must be set*/
#define     AD_INX_4         AD_INX_IPMT_RESULT //ad採集值在數組中的索引        /*must be set*/
#define     AD_INX_5         AD_INX_SUC_RESULT  //ad採集值在數組中的索引        /*must be set*/

/*EEV IO */
#define     SET_EEVD_OFF()   BITBAND((uint32_t)&(GPIOE->ODR),9) = 0
#define     SET_EEVD_ON()    BITBAND((uint32_t)&(GPIOE->ODR),9) = 1
#define     SET_EEVC_OFF()   BITBAND((uint32_t)&(GPIOA->ODR),2) = 0
#define     SET_EEVC_ON()    BITBAND((uint32_t)&(GPIOA->ODR),2) = 1
#define     SET_EEVB_OFF()   BITBAND((uint32_t)&(GPIOE->ODR),8) = 0
#define     SET_EEVB_ON()    BITBAND((uint32_t)&(GPIOE->ODR),8) = 1
#define     SET_EEVA_OFF()   BITBAND((uint32_t)&(GPIOA->ODR),0) = 0
#define     SET_EEVA_ON()    BITBAND((uint32_t)&(GPIOA->ODR),0) = 1

/*power on relay IO */
#define     SET_POR_RELAY_OFF()   BITBAND((uint32_t)&(GPIOC->ODR),5) = 0
#define     SET_POR_RELAY_ON()    BITBAND((uint32_t)&(GPIOC->ODR),5) = 1
/*4way relay IO */
#define     SET_4AWAY_VALVE_OFF()   BITBAND((uint32_t)&(GPIOB->ODR),2) = 0
#define     SET_4AWAY_VALVE_ON()    BITBAND((uint32_t)&(GPIOB->ODR),2) = 1
/*AC fan high speed relay IO */
#define     SET_FAN_LOW_OFF()   BITBAND((uint32_t)&(GPIOE->ODR),3) = 0
#define     SET_FAN_LOW_ON()    BITBAND((uint32_t)&(GPIOE->ODR),3) = 1
/*AC fan midddle speed relay IO */
#define     SET_FAN_HIGH_OFF()   BITBAND((uint32_t)&(GPIOA->ODR),12) = 0
#define     SET_FAN_HIGH_ON()    BITBAND((uint32_t)&(GPIOA->ODR),12) = 1
/*heat1 relay IO */
#define     SET_HEAT1_OFF()   BITBAND((uint32_t)&(GPIOC->ODR),11) = 0
#define     SET_HEAT1_ON()    BITBAND((uint32_t)&(GPIOC->ODR),11) = 1
/*heat2 relay IO*/
#define     SET_HEAT2_OFF()   BITBAND((uint32_t)&(GPIOC->ODR),12) = 0
#define     SET_HEAT2_ON()    BITBAND((uint32_t)&(GPIOC->ODR),12) = 1
/*test cs1 input PE1*/
#define     CS1_ENABLE()     ((GPIOE->IDR&0x2) == 0)
#define     CS1_DISABLE()    ((GPIOE->IDR&0x2) == 1)
/*test cs2 input PE2*/
#define     CS2_ENABLE()     ((GPIOE->IDR&0x4) == 0)
#define     CS2_DISABLE()    ((GPIOE->IDR&0x4) == 1)
/*test cs3 input PA4*/
#define     CS3_ENABLE()     ((GPIOA->IDR&0x10) == 0)
#define     CS3_DISABLE()    ((GPIOA->IDR&0x10) == 1)
/*test cs4 input PA5*/
#define     CS4_ENABLE()     ((GPIOA->IDR&0x20) == 0)
#define     CS4_DISABLE()    ((GPIOA->IDR&0x20) == 1)

/*debug port*/
#define SET_PB0_OFF()   GPIOB->BSRR.BIT.BR = (1<<0)
#define SET_PB0_ON()    GPIOB->BSRR.BIT.BS = (1<<0)

#define SET_ERRORLED_OFF()     GPIOA->BSRR.BIT.BR = (1<<2)
#define SET_ERRORLED_ON()      GPIOA->BSRR.BIT.BS = (1<<2)
#define TOGGLE_ERRORLED_PIN()  if(GPIOA->IDR&0x04){ SET_ERRORLED_ON();} else {SET_ERRORLED_OFF();}__NOP()
                        

#define STOP_PWM(x)			MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWMOE = 0;MCM_DEV->PWMRLDEN = 0xAA
#define RUN_PWM(x)			MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWMOE = 1;MCM_DEV->PWMRLDEN = 0xAA

#if (PWM_SET_HI_LO == PWM_HI_1_LO_0)
#define CLOSE_PWM()			MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x38;MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
#define CLPWM_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x38;MCM_DEV->PMANUALCON1.V32 |= (phase);MCM_DEV->PWMRLDEN = 0xAA
#endif
#if (PWM_SET_HI_LO == PWM_HI_1_LO_1)
#define CLOSE_PWM()			MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x0;MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
#define CLPWM_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0; MCM_DEV->PMANUALCON1.V32 |= (phase);MCM_DEV->PWMRLDEN = 0xAA
#endif
#if (PWM_SET_HI_LO == PWM_HI_0_LO_0)
#define CLOSE_PWM()			MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x3F;MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
#define CLPWM_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x3F; MCM_DEV->PMANUALCON1.V32 |= (phase);MCM_DEV->PWMRLDEN = 0xAA
#endif
#if (PWM_SET_HI_LO == PWM_HI_0_LO_1)
#define CLOSE_PWM()			MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x7;MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
#define CLPWM_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0x7; MCM_DEV->PMANUALCON1.V32 |= (phase);MCM_DEV->PWMRLDEN = 0xAA;
#endif
#define ENABLE_PWM()		MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = 0;MCM_DEV->PMANUALCON1.V32 = 0;MCM_DEV->PWMRLDEN = 0xAA
//#define CLPWM_PHASE(phase) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 &= (~(phase)); MCM_DEV->PMANUALCON1.V32 |= (phase); MCM_DEV->PWMRLDEN = 0xAA

#define STOP_GPT(x)				{GPT->GTSTR.BIT.CST##x = 0;}
#define RUN_GPT(x)				{GPT->GTSTR.BIT.CST##x = 1;}
#define CLOSE_GPT(x)			STOP_GPT(x);
#define SET_GPTA_DUTY(x,duty)				{	GPT##x->GTWP = 0x55; GPT##x->GTCCRC = duty; GPT##x->GTCCRA = duty; GPT##x->GTWP = 0xAA;}
#define SET_GPTB_DUTY(x,duty)				{	GPT##x->GTWP = 0x55;GPT##x->GTCCRD = duty;GPT##x->GTCCRB = duty;GPT##x->GTWP = 0xAA;}

/*PFC PWMCLK*/
#define PFC_FREQ  ((uint16_t)16500)   //(hz)
#define PFC_PERIOD ((uint16_t)(PCLK2*2 / (uint32_t)(PFC_FREQ)))		//not zhongxin duiqi
																			
#define PFC_GPT GPT1																			
#define SET_PFCPWM(duty)          SET_GPTA_DUTY(1,duty)
	
/*dc fan*/
/*DCFAN PWMCLK*/
#define DCFAN_FREQ  ((uint32_t)80000)   //(hz)
#define DCFAN_PERIOD ((uint16_t)(PCLK1 / (uint32_t)(DCFAN_FREQ)))	//GPT1CLK=HCLK/4=PCLK1

#define EXTI_EN_ON  (EXTI->IMR |= 0x8)
#define EXTI_EN_OFF (EXTI->IMR &= 0xFFF7) 

#define FAN_GPT GPT2																			
#define SET_DCFANPWM(duty)          SET_GPTA_DUTY(2,duty);RUN_GPT(2) 
#define PULSE_IN    ((GPIOE->IDR&0x8) == 0)																			

#define HASUART1  0
#if HASUART1 == 0
#define UART_DEBUGBOARD 0
#define UART_VIEWER     1
#define UART2_TARGET       UART_DEBUGBOARD
#else
/*fix uart2 to debugboard*/
#define UART_DEBUGBOARD 0
#define UART_VIEWER     1
#define UART2_TARGET       UART_DEBUGBOARD
#endif

#define UART_MODE1   1   //MODE1ㄩ1ㄛMODE3:3
#define UART_MODE3   3   //MODE1ㄩ1ㄛMODE3:3
#define UART1_MODE    UART_MODE1   //MODE1ㄩ1ㄛMODE3:3
#define UART2_MODE    UART_MODE3   //MODE1ㄩ1ㄛMODE3:3
#define UART3_MODE    UART_MODE1   //MODE1ㄩ1ㄛMODE3:3

#define UART_INDOOR  UART3

#define  DCFAN_FULSE_IO	0
#define  DCFAN_FULSE_TIMER	1
#define  DCFAN_PULSE_TYPE	DCFAN_FULSE_IO

//#define CLR_IWDT() IWDT->CLR = 0xAAAA

#define PWM_MODIFY_EN()   MCM_DEV->PWMRLDEN = 0x55 
#define PWM_RELOAD_EN()   MCM_DEV->PWMRLDEN = 0xAA

#define ENPWM_PHASE(phase) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON1.V32 &= (~(phase)); MCM_DEV->PWMRLDEN = 0xAA
//#define CLPWM_PHASE(phase) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 &= (~(phase)); MCM_DEV->PMANUALCON1.V32 |= (phase); MCM_DEV->PWMRLDEN = 0xAA

#define PWMDutyU1(duty) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWM0D  = duty; MCM_DEV->PWMRLDEN = 0xAA
#define PWMDutyV1(duty) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWM1D  = duty; MCM_DEV->PWMRLDEN = 0xAA	
#define PWMDutyW1(duty) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWM2D  = duty; MCM_DEV->PWMRLDEN = 0xAA	
#define PWMDutyU2(duty) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWM01D = duty; MCM_DEV->PWMRLDEN = 0xAA		
#define PWMDutyV2(duty) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWM11D = duty; MCM_DEV->PWMRLDEN = 0xAA	
#define PWMDutyW2(duty) MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PWM21D = duty; MCM_DEV->PWMRLDEN = 0xAA	

#define SET_ADC_START()    {MOTOR_ADC->ADCON1.BIT.ADSOC = 1; }
#define ADC_BUSY()         (MOTOR_ADC->ADCON1.BIT.ADSOC == 1)

#define SET_ADC2_START()    { ADC2->ADCON1.BIT.ADSOC = 1; }
#define ADC2_BUSY()         (ADC2->ADCON1.BIT.ADSOC == 1)

#define SET_ADC1_START()    { ADC1->ADCON1.BIT.ADSOC = 1; }
#define ADC1_BUSY()         (ADC1->ADCON1.BIT.ADSOC == 1)

#define ADC_ForceReset() __NOP()

typedef struct 
{
	int16 i16UiH;
	int16 i16UiL;
}ST_PID32UI;

typedef union {
	ST_PID32UI	stUi;
	int32 i32Ui;
}UN_PID32UI;

typedef struct {  
					_iq  Kp;
					_iq  Ki;
					_iq  Ref;   			// Input: Reference input 
				  _iq  Fdb;   			// Input: Feedback input 
				  _iq  Ui;			    // Parameter: Integral gain
				  UN_PID32UI  unUi;			    // Parameter: Integral gain,32bit
				  _iq  Out;   			// Output: PID output 
				 } PID32;	 
 
typedef struct
{
		/*if Q32, Q = 24,if Q16,Q = 14*/ 
    _iq cur;                         
    _iq xup;                       
    _iq xdn;                       
    										
    _iq ydn;									
    _iq yup;									
    _iq out;								

}slope_t;

typedef struct
{
		/*if Q32, Q = 24,if Q16,Q = 14*/ 
    _iq cur;                  
    _iq uplimit;                
    _iq dnlimit;                										
    _iq out;									

}sat_t;

typedef struct
{
	_iq cur;
	_iq obj;
	_iq inc;
	_iq dec;
	_iq out;
}add_t;

//typedef struct
//{
//	_iq Sector;
////	_iq Sector_pre;
////	_iq Ta;
////	_iq Tb;
////	_iq Tc;
//}svpwm_t;
/*------------------------------------------------------------------------------
Prototypes for the functions in PIDREG3.C
------------------------------------------------------------------------------*/
extern SVPWMDQ   g_Svpwm;
extern PID32     idata g_stPIDId;
extern PID32     idata g_stPIDIq;
extern PID32     xdata      g_stPIDSpeed;		
extern slope_t	 xdata      g_Slope; 
extern sat_t     xdata      g_Sat;
extern add_t     xdata      g_Add;		

void PIDId(void);
void PIDIq(void);
void PIDSpeed(void);
void InitPID(void);
void MLIB_gAdd(void);	
void MLIB_Slope(void);	
void MLIB_Sat(void);				 
void AdcSample_MtCur(void);
void AdcSample_Driver(void);
void PWM_Svpwm(void);
void Pwm_DutyUVW(void);
void PhaseChange(void);
#endif


