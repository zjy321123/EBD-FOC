/**
  ******************************************************************************
  * @file    AngleProcess.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    09/07/20
  * @brief   提供转子位置角度的相关计算，包括开环及闭环状态下角度的计算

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
/**
  ******************************************************************************
  * @file    angleprocess.c
  * @author  MT
  * @brief   This file provides  rotor electric angle caculation
	*           Q data is24 when 32bits,Q data is 14 when 16 bits.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"

#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif

theta_t       g_MtAngle;

/*=============================================================================
Function Name: 	PWM_Goniometer ( in pwmint )   
Description:	caculate the motor  electric angle

Input:      g_MtSpeed.FreqRef  
						g_RpEst.TsFreq   
						g_RpEst.Theta
						g_HallRun.Theta
						g_MtAngle.ThetaComp
Return:		  g_RpEst.sinTheta
						g_RpEst.cosTheta

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/07/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  在各种模式状态下计算转子位置角度
  * @param  g_MtSpeed.FreqRef  速度环参考速度（电频率） @ref speed_t, 此处只用于开环状态下，角度按参考速度*间隔时间递增
  * @param  g_RpEst.TsFreq     PWM载波对应的计算周期 @ref estimate_t，此处只用于开环状态下，角度按参考速度*间隔时间递增
	* @param	g_RpEst.Theta      观测器输出角度 @ref estimate_t，闭环状态下观测器输出角度
	* @param	g_HallRun.Theta    霍尔反馈角度 @ref RUN_OUT，如果是有感（霍尔）控制方式，则角度以霍尔输出角度为准
	* @param	g_MtAngle.ThetaComp 角度补偿，@ref theta_t，有时在控制过程中会根据速度或者角度计算延迟加入一些角度补偿

  * @retval g_RpEst.sinTheta   输出转子角度对应的正弦值，用于PARK及IPARK变换
  * @retval g_RpEst.cosTheta   输出转子角度对应的余弦值，用于PARK及IPARK变换
  */
void PWM_Goniometer(void)
{
    _iq	TempReg; 

    switch (SystemMode)
    {
        case MODE_OPEN_LOOP:                
            /* calculate the angle (theta) increament */
            TempReg =  IQmpy(g_MtSpeed.FreqRef, g_RpEst.TsFreq);           
            /* calculate the angle (theta) */				
            g_MtAngle.ThetaRef += TempReg;
						TempReg = g_MtAngle.ThetaRef+g_MtAngle.ThetaComp;
            TM_SpeedFdbPulse();
            break;
        case MODE_CLOSE_LOOP:
        case MODE_TRACE:                                  
    	    /* angle compensation */
            
//			if (0 == HighSpeedFlag) 
//				g_MtAngle.ThetaRef = g_HallRun.Theta + g_MtAngle.ThetaComp;
//			else
                g_MtAngle.ThetaRef = g_RpEst.Theta + g_MtAngle.ThetaComp;	
            TempReg = g_MtAngle.ThetaRef;       
            TM_SpeedFdbPulse();                       
            break;	
			case MODE_BOOT:
	#if ORITATIONMODE == HIGHFREQ			
                    g_MtAngle.ThetaRef = (int16)(g_HFI.Theta>>9);
	#endif		
					TempReg = g_MtAngle.ThetaRef;

				break;
        default:
					TempReg = 0;
            /* MODE_BOOT and others.. */
            g_MtAngle.ThetaRef = 0;            	// g_MtAngle.ThetaRef是Q15格式

            break;
    }
		
		
		//
	{
		TRIG_TypeDef IQ15TtigTemp; 
		IQ15TtigTemp = IQ15sincos(TempReg);	//theta Q15
		g_RpEst.sinTheta = IQ15TtigTemp.Sin;
		g_RpEst.cosTheta = IQ15TtigTemp.Cos;
	}
}	


