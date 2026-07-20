/**
  ******************************************************************************
  * @file    FluxWeaken.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    21/07/20
  * @brief   弱磁控制处理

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

#include "MotorCtrl_lib.h"
#include "CurrentProcess.h"

#if FLUXWEAKENABLE

/*-----------------------------------------------------------------------------*/
/* define varibles */
/*=====================================================================================================
Function Name: 	FluxWeakeningCtrl ( in 2ms loop)   
Description:	  Flux-Weakening Control Function  

Input:    g_MtFluxweak.u8Start, g_Idqctrl.u8idStart
          g_DriverADC.VdcSteady,g_MtVdq.VdqSteady	
Return:	  g_MtFluxweak.idOut, g_MtFluxweak.u8Start

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
/**
  * @brief  弱磁控制主函数，定时执行，根据输出矢量幅度与母线电压的误差进行弱磁调节
  * @param
  * @param

  * @retval None
  */
void TM_FluxWeaken()
{
    _iq	FWCtrlVdq, FWCtrlPI_P;
        
    if ( g_MtFluxweak.u8Valid == SH_ENABLE && g_Idqctrl.u8idStart == SH_TRUE)
    {
        if (g_MtFluxweak.u8Start == SH_TRUE)
		{
			/* compute the different of ig_CMCtrl.u8idStartnput voltage */
//			FWCtrlVdq = IQmpy1(g_MtFluxweak.Vdc,g_MtScale.Vdc_N2R);		//q12		
			if(g_MtFluxweak.Vdc > IQ12(1.99))
			{
				g_MtFluxweak.Vdc = IQ12(1.99);
			}
			
			FWCtrlVdq = IQ12mpy1(g_MtFluxweak.Vdc,g_MtFluxweak.KmSet);		//q14 or q24
			
			FWCtrlVdq -=  g_MtFluxweak.Vdq;

			/* compute the P term of PI */
			FWCtrlPI_P = IQmpy1(FWCtrlVdq, g_MtFluxweak.Kp);

			/* compute the I term of PI */
			g_MtFluxweak.PI_I += IQmpy1(FWCtrlVdq, g_MtFluxweak.Ki);

			/* comptute the boundary of the I */

			if(g_MtFluxweak.PI_I > g_MtFluxweak.Idmin)
                g_MtFluxweak.PI_I = g_MtFluxweak.Idmin;
			else if(g_MtFluxweak.PI_I <  g_MtFluxweak.Idmax)
                g_MtFluxweak.PI_I =  g_MtFluxweak.Idmax;
			/* compute the output of flux-weakening controller */
			g_MtFluxweak.idOut = g_MtFluxweak.PI_I + FWCtrlPI_P;

			if(g_MtFluxweak.idOut > g_MtFluxweak.Idmin)
                g_MtFluxweak.idOut = g_MtFluxweak.Idmin;
			else if(g_MtFluxweak.idOut <  g_MtFluxweak.Idmax)
                g_MtFluxweak.idOut =  g_MtFluxweak.Idmax;

			/* clear operation flag */
			g_MtFluxweak.u8Start = SH_FALSE;
		}
    }
    else
    {
	/* initialize the PI of flux-weakening controller */
			g_MtFluxweak.idOut = 0;
			g_MtFluxweak.PI_I = 0;
    }
}	
#endif /*FLUXWEAKENABLE*/
