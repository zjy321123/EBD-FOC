/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : current process.c
Description :  compressor motor control function
Notice           :
                    1: 
    
Author         : shawn.wan (email: shawn.wan@sinowealth.com)
Date             : 2017/1/12
Version       : V0.0

Function List :
             1: 
             2: 
             3: 
             4: 
             5: 

RevisionHistory:
Rev#         Date              Author        Comments(Function+Date)
-----+-----------------------+----------------+-------------------------------------------------------
0.0       2017/1/12          shawn.wan       Just build the function
0.1
==============================================================================*/
/**
  ******************************************************************************
  * @file    CurrentProcess.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    10/07/20
  * @brief   dq轴电流处理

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
#ifndef __CURRENTPROCESS_H
#define __CURRENTPROCESS_H

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif
/** @defgroup IDIQ_CTRL_STRUCT Id/Iq 控制数据类型
  * @{
  */

/**
*@brief 电流采样数据类型
*/
typedef struct
{
		/*ADC analog sample ,all norminal value*/
		/*if Q32, Q = 24,if Q16,Q = 14*/ 
    _iq Iu[3];      /*!<  三相电流u,v,w 标幺值    */                     /* u phase current, -2047.0A ~ +2047A, unit: A */
//    _iq Iv;														/* v phase current */
//    _iq Iw;                           /* w phase current */   
    _iq IuOffset;		/*!<  电流零点偏置值    */									/* u phase current offset, unit: A */												    
    _iq IuScale;		/*!<  电流放大系数（含运放增益，ADC模数转换比例，电流标幺化系数）    */									/* u phase current amp and ADC const value, unit: A */		
}mtcuradc_t;

/**
*@brief id/iq参考值控制数据类型
*/
typedef struct 
{
     /* idq ref ,all norminal value , if Q32, Q = 24,if Q16,Q = 14*/  
    _iq IdSet;               /*!<  id设定值    */           /* id from user setting */
    _iq IdMax;               /*!<  id最大值    */          /* id maximum */
    _iq IdInject;            /*!<  id注入或补偿值（用户设定）    */           /* id inject by system (user) */
//     _iq IdInc;                          /* id decreament or increament */      
		_iq IqMax;               /*!<  iq最大值    */
    _iq IdqRefLPF_K;         /*!<  id/iq参考值低通滤波系数    */           /* idq(id/iq/idq) LPF ratio */    
    _iq IdRefSteady;         /*!<  id控制的稳态参考值    */           /* IdRef after low pass filter  */ 	
    _iq IqRefSteady;         /*!<  来自iq自行控制的稳态参考值    */           /* IqRef after low pass filter  */ 
		_iq IqOutSteady;         /*!<  来自外环输出的iq稳态参考值    */

}idqref_t;

/**
*@brief id/iq反馈值控制数据类型
*/
typedef struct 
{
     /* idq fed ,all norminal value, if Q32, Q = 24,if Q16,Q = 14*/
    _iq IdqFedLPF_K;       /*!<  id/iq反馈值低通滤波系数    */             /* idq(id/iq/idq) LPF ratio */  
    _iq IdFedSteady;       /*!<  id稳态反馈值    */             /* id feedback after low pass filter  */	
    _iq IqFedSteady;       /*!<  iq稳态反馈值    */             /* iq feedback after low pass filter  */	   		
}idqfed_t;

/**
*@brief id/iq 变系数控制数据类型
*/
typedef struct 
{
		_iq idqCtrlK;
		_iq idqCtrlKd;        	
		uint8 u8RatioCtrl;
		uint8 u8idStart;
#ifdef  SH_STRUCT_ALIGN_EN
        uint8 rev[2];
#endif    
}idqctrl_t;
/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif

/** @defgroup IDIQ_CTRL_DATA id/iq控制数据变量
  * @{
  */

extern mtcuradc_t    g_MtCur;					/*!<  电机电流采样数据Iu/Iv/Iw    */		
extern idqctrl_t     xdata  g_Idqctrl;		    /*!<  IdIq变系数控制数据变量    */
extern idqref_t      pdata g_MtIdqRef;          /*!<  IdIq控制数据参考值    */
extern idqfed_t      xdata g_MtIdqFed;          /*!<  IdIq控制数据反馈值    */
/**
  * @}
  */

/** @defgroup IDIQ_CTRL_FUNC id/iq控制函数
  * @{
  */
void PWM_iqCombine(void);
void PWM_CurrentPI(void);	
void TM_idqRatioCtrl(void);
void TM_idqLPF(void);
void TM_idCombine(void);
/**
  * @}
  */

#endif
