/**
  ******************************************************************************
  * @file    OverloadProtect.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电流过载及电压过调制保护控制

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
  * @file   OverloadProtect.c
  * @author  MT
  * @brief   This file provides IQOverload and voltage overload protection control .
  *
  ******************************************************************************
 **/
#include "CONFIG.H"

/*-----------------------------------------------------------------------------*/
/* define varibles */
static uint8 xdata u8Timer_VdqOvl = 0;
static uint8 xdata u8Timer_iqOvl = 0;

#define u8Timer_VdqOvlOn  (10)
#define u8Timer_VdqOvlOff (2)
#define u8Timer_iqOvlOn   (10)
#define u8Timer_iqOvlOff  (2)

overload_t        xdata g_OLCtrl;

/*=====================================================================================================
Function Name: 	TM_OverLoadCtrl ( in 2ms loop)   
Description:	  Overload (iq, vdq) protection  

Input:    g_DriverADC.VdcSteady, g_OLCtrl.VdqOvlRatio
          g_MtIdqFed.IqFedSteady,g_MtVdq.VdqSteady	
Return:	  g_OLCtrl.u8OvlState

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
/**
  * @brief  过载控制主函数，过载状态切换，主程序中定时执行
  * @param
  * @param

  * @retval None
  */
void TM_OverLoadCtrl(void)
{
    _iq TempReg1;
    _iq Vdq_OvlThresholdH;
    _iq Vdq_OvlThresholdL;

    TempReg1 = IQmpy1(g_DriverADC.VdcSteady, g_OLCtrl.VdqOvlRatio);		
    g_OLCtrl.VdqOverLoad = IQmpy1(g_MtScale.Vdc_N2R,TempReg1);		//q12
	
    if(g_OLCtrl.VdqOverLoad > IQ12(1.99))
    {
        g_OLCtrl.VdqOverLoad = IQ12(1.99);
    }

	
    /* calculate the over load enter threshold */
    Vdq_OvlThresholdH	= IQ12mpy1(g_OLCtrl.VdqOverLoad, IQ(0.98));		//q14 or q24

    /* calculate the over load exit threshold */
    Vdq_OvlThresholdL	= IQ12mpy1(g_OLCtrl.VdqOverLoad, IQ(0.90)); 	//q14 or q24
    if (SystemMode == MODE_CLOSE_LOOP)
    {
        switch (g_OLCtrl.u8OvlState)
        {
            case OVL_NOTHING:                
                /* check if torque is over load */
                TempReg1 = g_MtIdqRef.IqMax - IQ(0.1);
                if (g_MtIdqFed.IqFedSteady > TempReg1)
                {
                        u8Timer_iqOvl ++;
                        if (u8Timer_iqOvl > u8Timer_iqOvlOn)
                        {
                                u8Timer_iqOvl = 0;
                                g_OLCtrl.u8OvlState =  OVL_TORQUE;
                        }
                }
                else
                {
                        u8Timer_iqOvl = 0;
                }
                /* check if Vdq voltage is over load */
                if (g_MtVdq.VdqSteady > Vdq_OvlThresholdH)
                {
                        u8Timer_VdqOvl ++;
                        if (u8Timer_VdqOvl > u8Timer_VdqOvlOn)
                        {
                                u8Timer_VdqOvl = 0;
                                g_OLCtrl.u8OvlState = OVL_VDQ;	
                        }
                }
                else
                {
                        u8Timer_VdqOvl = 0;
                }

                break;        
            case OVL_TORQUE:
         
                /* check the torque over load is off */
                TempReg1 = g_MtIdqRef.IqMax - IQ(0.15);
                if (g_MtIdqFed.IqFedSteady < TempReg1)
                {
                        u8Timer_iqOvl ++;
                        if (u8Timer_iqOvl > u8Timer_iqOvlOff)
                        {
                                u8Timer_iqOvl = 0;
                                u8Timer_VdqOvl = 0;
                                g_OLCtrl.u8OvlState = 0;	
                        }
                }
                else
                {
                        u8Timer_iqOvl = 0;
                }

                break;
            case OVL_VDQ:
    
                /* check if the Vdq over load is off */
                if (g_MtVdq.VdqSteady < Vdq_OvlThresholdL)
                {
                        u8Timer_VdqOvl ++;
                        if (u8Timer_VdqOvl > u8Timer_VdqOvlOff)
                        {
                                u8Timer_VdqOvl = 0;
                                u8Timer_iqOvl = 0;
                                g_OLCtrl.u8OvlState = 0;	
                        }
                }
                else
                {
                     u8Timer_VdqOvl = 0;
                }
 
                break; 
            default:
                break;
        }
    }
    else
    {
        g_OLCtrl.u8OvlState = 0;
        u8Timer_VdqOvl = 0;
        u8Timer_iqOvl = 0;
    }
        		 
}	

