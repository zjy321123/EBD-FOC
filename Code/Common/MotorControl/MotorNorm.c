/**
  ******************************************************************************
  * @file    MotorNorm.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电机控制算法中标幺化系数设定及计算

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

#include "CONFIG.H"

//--------------------------------------
// global function definition
//--------------------------------------
motor_scale_t  xdata g_MtScale;              /* varibles for inverter control */


/**
  * @brief  设定电机电阻电感频率的标幺化系数
  * @param
  * @param

  * @retval None
  */
void Motor_DataScale(void)
{
    _iq TempReg;
    
    /* calculate the normalization ratio */
    /* real value to normalization */	
		/* Q14 or Q20*/
//    g_MtScale.I_R2N = IQdiv(1, g_MtBody.u16MotorCurrent);
    
    TempReg = IQmpy1(g_MtBody.u16MotorVoltage, IQ(1.4142));
	g_MtScale.Vdc_N2R = IQ12div1(g_Driver.u16DriverVoltage,TempReg);
	
    g_MtScale.V_R2N = IQdiv1(173, g_MtBody.u16MotorVoltage*100);
    
    TempReg = IQdiv1(g_MtBody.u16MotorCurrent, g_Driver.u16DriverVoltage);
    g_MtScale.RL_R2N = IQmpy1(TempReg, IQ(1.00));    
    
//    TempReg = IQdiv1(1, g_MtBody.u16MotorFreq);
//		g_MtScale.Freq_R2N = TempReg;
//    g_MtScale.Wr_R2N = IQmpy1(TempReg, IQ(1/6.2832));
//	TempReg = IQdiv1(g_Driver.u16DriverVoltage, g_MtBody.u16MotorVoltage);	
	g_MtScale.Vdc_R2N = IQ(1.0);//IQmpy1(TempReg, IQ(1.2247));
            
    /* normalization value to real value uint16*/
//    g_MtScale.I_N2R = g_MtBody.u16MotorCurrent;
		
    g_MtScale.Freq_N2R = g_MtBody.u16MotorFreq;
    g_MtScale.Wr_N2R = IQ10mpy1(g_MtBody.u16MotorFreq, IQ10(6.2832));
        
//    TempReg = IQmpy1(g_MtBody.u16MotorVoltage, IQ(0.81652));
//    g_MtScale.V_N2R = TempReg;
    
   TempReg = IQ7div1(g_MtBody.u16MotorVoltage, g_MtBody.u16MotorCurrent);
   g_MtScale.RL_N2R = IQmpy1(TempReg, IQ(0.81652));
     		
//		g_MtScale.Vdc_N2R = g_Driver.u16DriverVoltage;
}	

/************************ (C) COPYRIGHT 2018 SINO *****END OF FILE****/

