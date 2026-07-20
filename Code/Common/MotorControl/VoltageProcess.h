/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : Voltage Process.c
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
  * @file    VoltageProcess.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    17/07/20
  * @brief   输出电压UdUq控制处理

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

#ifndef __VOLTAGEPROCESS_H
#define __VOLTAGEPROCESS_H

/** @defgroup VOL_CTRL_STRUCTURE 输出电压控制数据类型
  * @{
  */

/**
*@brief UdUq输出电压数据
*/

typedef struct
{
    _iq VdRef;               /*!<  Ud输出值    */           /* vd ref form voltage function or pid */ 	
    _iq VqRef;               /*!<  Uq输出值    */           /* vq ref form voltage function or pid */   
}vdqref_t;

/**
*@brief 电压方程UMO数据
*/

typedef struct 
{
		/*all norminal value,if Q32, Q = 24,if Q16,Q = 14	*/
    _iq Rs;               /*!<  转子电阻    */              /* the stator DC resistance */
    _iq FM;               /*!<  转子磁链    */              /* magnatic flux */
		_iq KE;               /*!<  反电动势常数    */              /* back emf constant */
    _iq LdDynamic;        /*!<  D轴电感    */              /* d-axis inductance to current */
    _iq LqDynamic;        /*!<  Q轴电感    */              /* q-axis inductance to current */	
}mbumo_t;


/**
*@brief UdUq输出电压数据
*/

typedef struct 
{
		/* Vdq fed ,all norminal value, if Q32, Q = 24,if Q16,Q = 14*/
	_iq VdqRef;           /*!<  电压矢量模值    */
    _iq VdqLPF_K;         /*!<  电压矢量模值滤波系数    */              /* vdq LPF ratio */    
    _iq VdqHigher;        /*!<  电压矢量暂存高值    */              /* Higher vdq than befor */
    _iq VdqPeak;          /*!<  电压矢量峰值    */              /* vdq peak value */	
	_iq VdqInstant;       /*!<  电压矢量当前值    */
	_iq VdqSteady;        /*!<  电压矢量当前值滤波后稳定值，用于后续计算    */
    _iq InvMRatio;        /*!<  调制度，保留    */              /* the inverter modulation ratio */
    _iq InvMRatioMax;     /*!<  最大调制度，保留    */              /* the inverter modulation ratio maximum */ 	
}vdq_t;

/**
  * @}
  */

/** @defgroup VOL_CTRL_VAR 输出电压控制数据变量
  * @{
  */

extern vdqref_t       g_Vdqref;                 /*!< D轴Q轴电压输出数据     */
extern vdq_t          xdata g_MtVdq;            /*!< 输出电压模值数据    */
#if VOLTAGE_MODE == VOLTAGE_UMO
extern mbumo_t				g_MtParaUmo;        /*!<  电压方程UMO数据    */
#else
extern mbumo_t				xdata g_MtParaUmo;  /*!<  电压方程UMO数据    */
#endif
/**
  * @}
  */

/** @defgroup VOL_CTRL_FUNC 输出电压控制函数
  * @{
  */

void PWM_CalcVdqParas(void);
void PWM_VSPeakMonitor(void);
void TM_VdcLPF(void);
void TM_VdqSysCtrl(void);
/**
  * @}
  */

/*-----------------------------------------------------------------------------*/
/* define extern varibles */

#endif
