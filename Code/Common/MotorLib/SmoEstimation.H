/**
  ******************************************************************************
  * @file    SmoEstimation.H
  * @author  sinowealth
  * @version V1.0.0
  * @date    21/07/20
  * @brief   滑膜观测器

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

#ifndef _SMO_ESTIMATION_H_
#define _SMO_ESTIMATION_H_

/** @defgroup SMO_EST_CONSTANT 观测器常数
  * @{
  */

#define E0                              0.03			                            /*Liner coefficient*/
#define KZ			                        0.2								                    /*SMO gain kz*/
#define G1			                        2.5								/*SMO gain 1*/
#define G2			                        1.0							/*SMO gain 2*/
/**
  * @}
  */

#pragma pack(push)
#pragma pack(1)
/** @defgroup SMO_EST_STRUCTURE 观测器数据结构
  * @{
  */

typedef struct _SMO_ESTIMATE
{
//#if MOTORRUNMODE == SENSORLESSFOC
    _iq    Ia;	        /*!<  alpha轴估计电流    *//*Ialpha estimated*/
    _iq    Ib;	        /*!<  beta轴估计电流    *//*Ibeta estimated*/
    _iq    Ea;	        /*!<  alpha轴估计反电势    *//*EMF alpha estimated*/
    _iq    Eb;	        /*!<  betaa轴估计反电势    *//*EMF beta estimated*/
//#endif
    int16  Theta;	    /*!<  转子角度估计值    */  /*theta estimated , -1 --------- 1 */
    _iq    Freq;		/*!<  电机频率估计值    */		/*speed estimated  scale to rated freq*/	
    
    _iq    TsFreq;	    /*!<  滑膜计算周期    */  /*Ts*2*pi*scale_freq(rated_freq) */


    
    _iq    MaxSpd;		/*!<  电机最大频率    */	/*max observer freq*/
    _iq    MinSpd;		/*!<  电机最小频率    */	/*min observer freq*/
        
    _iq    Ualpa;		/*!<  alpha轴电压    */		/*wanted voltage alpha*/
    _iq    Ubeta;		/*!<  beta轴电压    */		/*wanted voltage beta*/
    _iq    Ialpa;		/*!<  alpha电流实测值    */		/*real current alpha*/
    _iq    Ibeta;		/*!<  beta电流实测值    */		/*real current beta*/
//#if MOTORRUNMODE == SENSORLESSFOC		
		_iq    PLLWrint; 	/*!<  锁相环积分项    */	/*Pll integrate*/
		_iq    PLLKp;		/*!<  锁相环比例系数    */		/*Pll kp*/
		_iq		 PLLKi;		/*!<  锁相环积分系数    */		/*Pll ki*/
//		_iq    Error_Kp;
    _iq    SmoF;			/*!<  滑膜参数F    */	/*observer coef F, relative to motor parameter*/
    _iq    SmoG;			/*!<  滑膜参数G    */	/*observer coef G, relative to motor parameter*/		
		_iq    SmoH;		/*!<  滑膜参数H    */		/*observer coef H*/
//#endif
		_iq		 sinTheta;	/*!<  转子估计角度正弦值    */	/*sin theta*/
		_iq    cosTheta;	/*!<  转子估计角度余弦值    */	/*cos theta*/
		_iq    modeef;
        _iq   FreqSteady;
		_iq   FreqRef;
}estimate_t;

/**
  * @}
  */


#pragma pack(pop)
/** @defgroup SMO_EST_VAR 观测器数据变量
  * @{
  */

extern estimate_t     g_RpEst;
/**
  * @}
  */

/** @defgroup SMO_EST_FUNC 观测器函数
  * @{
  */

void PWM_SMOEstimate(void);
void InitSMO(void);
/**
  * @}
  */

#endif
