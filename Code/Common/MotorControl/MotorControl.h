/**
  ******************************************************************************
  * @file    MotorControl.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    14/07/20
  * @brief   电机控制数据定义

  ******************************************************************************
  * @attention
  *
  * SINOWEALTH IS SUPPLYING THIS SOFTWARE FOR USE EXCLUSIVELY ON SINOWEALTH'S 
  * MICROCONTROLLER PRODUCTS. IT IS PROTECTED UNDER APPLICABLE COPYRIGHT LAWS. 
  * THIS SOFTWARE IS FOR GUIDANCE IN ORDER TO SAVE TIME. AS A RESULT, SINOWEALTH 
  * SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES 
  * WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT OF SUCH FIRMWARE AND/OR
  * THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION CONTAINED HEREIN IN 
  * CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2020 Sinowealth</center></h2>
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MOTORCONTROL_H
#define __MOTORCONTROL_H

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif
/** @defgroup MT_CTRL_STRUCT 电机控制数据类型
  * @{
  */
/**
*@brief 电机驱动板硬件数据类型
*/
typedef struct
{
		/* driver parameter*/
		uint16 u16DriverVoltage;				/*!<  驱动器额定电压    */				/*motor rated voltage    V*/
		uint16 u16DriverCurrent;				/*!<  驱动器额定电流    */				/*motor rated current    A*/
    	
}driverpara_t;

/**
*@brief 电机参数数据类型
*/
typedef struct
{
		/* motor parameter*/
    uint8 u8Type;                       /*!<  电机类型 0 - 单电机 1 - 双电机   *//* compressor type (1-single rotor, 2-double rotor) */
    uint8 u8PF;                         /*!<  电机极对数    *//* pole pairs number */
#ifdef  SH_STRUCT_ALIGN_EN    
    uint8 rev[2];
#endif    
		uint16 u16MotorVoltage;							/*!<  电机额定电压    *//*motor rated voltage    V*/
		uint16 u16MotorCurrent;							/*!<  电机额定电流    *//*motor rated current    A*/
		uint16 u16MotorPower;								/*!<  电机额定功率    *//*motor rated power      W*/
		uint16 u16MotorFreq;								/*!<  电机额定频率    *//*motor rated ele freq  HZ*/
		
		/*all norminal value,if Q32, Q = 24,if Q16,Q = 14	*/
    _iq Ld;                             /*!<  D轴电感    */
    _iq LdBHi;													/*!<  D轴电感电流阈值    */
    _iq LdBHKu;													/*!<  D轴电感变化增量    */
    _iq LdBHKd;  												/*!<  D轴电感变化系数    */
    _iq Lq;                             /*!<  Q轴电感电流阈值    */
    _iq LqBHi;													/*!<  Q轴电感变化增量    */
    _iq LqBHKu;													/*!<  Q轴电感变化系数    */
    _iq LqBHKd; 												/*!<  Q轴电感电流阈值    */
    _iq MOI;                            /*!<  转动惯量（未使用，保留）    */
    _iq dPF;														/*!<  极对数的倒数，用于机械频率计算    */

		_iq Rscale;				                  /*!<  转子电阻标幺值    */									
		_iq Ldscale;                        /*!<  D轴电感标幺值    */									
		_iq Lqscale;                        /*!<  Q轴电感标幺值    */									
		_iq Lscale;                         /*!<  电感模值标幺值    */									
}motorbody_t;                           									

/**
*@brief 电机控制数据类型
*/
typedef struct 
{
		/*Ts  if Q32, Q = 24,if Q16,Q = 14*/    
	uint8 bPWMOn  :1;    /*!<  电机运行标志    */
	uint8 bDir    :1;    /*!<  电机运行方向    */
	uint8 bStopMode:2;	/*!<  电机停机方式    */	
    uint8 reserve:4; /*for pack alignment*/
}motorctrl_t;

/**
*@brief 系统控制数据类型
*/
typedef struct 
{
	   _iq PWMCycle;           /*!<  电机控制计算时间间隔    */                   /* Ts, PWM cycle time (seconds) */
		_iq Irms;               /*!<  电机电流有效值    */
		_iq Power;              /*!<  电机功率（有效电功率）    */
 		uint16 LapTime;         /*!<  一个机械周期内电机控制PWM计算次数    */
		uint16 u16PWMFreq;			/*!<  电机控制计算频率（单位100Hz）    */
        uint16 u16PWMP;     /*!<  PWM周期寄存器设定的数值    */
#ifdef SH_STRUCT_ALIGN_EN    
        uint8 rev[2];
#endif    
}sysctrl_t;

/**
*@brief 控制板ADC采样数据类型
*/
typedef struct
{
		/*ADC analog sample ,all norminal value*/
		/*if Q32, Q = 24,if Q16,Q = 14*/ 
    _iq Vdc;                          /*!<  直流母线电压    *//* DC bus voltage, 0.0 ~ 2047.0V, unit: V */
    _iq Iac;                          /*!<  交流输入侧电流    *//* AC bus current, unit: A */
    _iq Vac;                          /*!<  交流输入电压    *//* AC bus voltage, unit: V */
    										
    _iq VdcOffset;										/*!<  直流电压偏置值    *//* DC bus voltage offset, unit: V */	
    _iq IacOffset;										/*!<  交流输入电流偏置值    *//* AC bus current offset, unit: A */
    _iq VacOffset;										/*!<  交流输入电压偏置值    *//* AC bus voltage, unit: V */
    
    _iq VdcScale;											/*!<  直流电压转化系数（含分压系数，ADC系数，标幺化系数）    *//* DC bus voltage amp and ADC const value, unit: V */	
    _iq VdcRev;												/*!<  直流电压倒数，用于除法转为乘法的快速计算    */
    _iq VacScale;											/*!<  交流电压转化系数（含分压系数，ADC系数，标幺化系数）    *//* AC bus voltage amp and ADC const value, unit: V */
    
    _iq VdcFilter;                    /*!<  直流电压初次滤波值，用于输出电压反标幺计算    */   /* vdc LPF ratio */
		_iq PowerLPF_K;                   /*!<  功率计算的滤波系数    */    /* vdc LPF ratio */
		_iq VdcLPF_K;                     /*!<  直流电压深度滤波系数    */  /* vdc LPF ratio */
    _iq VdcSteady;                    /*!<  直流电压深度滤波值，用于弱磁计算过调制等    */  /* vdc of LPF output */
}driveradc_t;

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif
/**
  * @}
  */
  
/** @defgroup MT_CTRL_VAR 电机控制数据变量
  * @{
  */

extern motorctrl_t      xdata g_MtCtrl;	        /*!<  电机控制数据变量    */
extern motorbody_t      xdata g_MtBody;         /*!<  电机参数数据变量    */
extern driverpara_t	    xdata g_Driver;         /*!<  电机控制板数据变量    */
extern driveradc_t      pdata g_DriverADC;      /*!<  电机控制板ADC数据变量    */
extern sysctrl_t        pdata g_Sysctrl;        /*!<  系统控制数据变量    */
/**
  * @}
  */

/** @defgroup MT_CTRL_FUNC 电机控制函数
  * @{
  */

void MT_CtrlInit(void);
void MT_DataInit(void);
void MT_DataReset(void);			
void PWM_ISR(void);
void MLP_SysCtrl(void);
void TM_DataUpdate(void);
#endif

/************************ (C) COPYRIGHT 2018 SINO *****END OF FILE****/
