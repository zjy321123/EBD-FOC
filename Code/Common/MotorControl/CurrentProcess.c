/**
  ******************************************************************************
  * @file    CurrentProcess.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    09/07/20
  * @brief   电机电流处理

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


/*-----------------------------------------------------------------------------*/
/* define varibles */
mtcuradc_t    g_MtCur;

idqctrl_t     xdata  g_Idqctrl;
idqref_t      pdata g_MtIdqRef;
idqfed_t      xdata g_MtIdqFed;

static uint8 xdata u8Cnt_iCmb = 0;           /* counter for id setting by user) */

/*=============================================================================
Function Name: 	PWM_CurrentPI ( in PWM interrupt)   
Description:	dq-axis Current PI procedure

Input:      
Return:		  g_stPIDId.Out, g_stPIDIq.Out

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  电流Id环及Iq环的PI调节
  * @retval 电流环输出
  */
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif
void PWM_CurrentPI(void)
{
		/* calculate the difference of id/iq */		
		PIDId();	
		PIDIq();
}	

/*=============================================================================
Function Name: 	TM_idqRatioCtrl ( in 1ms loop)   
Description:	calculate the ratio of idq control, 

Input:      g_MtSpeed.FreqRef
Return:		  g_Idqctrl.idqCtrlK fix to IQ(0.5)	now

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  计算IdIq控制的变系数
  * @param  g_MtSpeed.FreqRef @ref speed_t, 当电机频率超过设定阈值时，启动变系数IdIq控制
  * @param  g_Idqctrl.idqCtrlK @ref idqctrl_t, idiq控制的变系数值

  * @retval None
  */
void TM_idqRatioCtrl(void)
{
    if (g_Idqctrl.u8RatioCtrl == SH_TRUE)
    {
        g_Idqctrl.idqCtrlK = IQ(0.5);
    }
    else if (g_Idqctrl.u8idStart == SH_TRUE)
    {
        if (g_MtSpeed.FreqRef > g_MtSpeed.idqFreqThreshold)
        {
            /* Increase the K ratio for control on */
            g_Idqctrl.idqCtrlK += g_Idqctrl.idqCtrlKd;
            if (g_Idqctrl.idqCtrlK > IQ(0.5))
            {
                g_Idqctrl.idqCtrlK = IQ(0.5);
            }
        }
        else  if (g_MtSpeed.FreqRef < (g_MtSpeed.idqFreqThreshold - IQ(0.01)) )
        {
		
            /* decrease the k ratio for control off */
            g_Idqctrl.idqCtrlK -= g_Idqctrl.idqCtrlKd;
            if (g_Idqctrl.idqCtrlK < 0)
            {
                g_Idqctrl.idqCtrlK = 0;
            }
        }
    }
    else
    {
        g_Idqctrl.idqCtrlK = IQ(0.5);
    }

}	

/*=============================================================================
Function Name: 	TM_idqLPF ( in 1ms loop)   
Description:	id/iq current through Low pass filter 

Input:      g_stPIDId.Ref,g_stPIDIq.Ref
Return:		  g_MtIdqRef.IdRefSteady,g_MtIdqRef.IqRefSteady

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  Id、Iq电流控制的低通滤波计算，Id/Iq参考值及反馈值经过低通滤波作为Id/Iq相对稳定的设定值
  * @param  
  * @param

  * @retval None
  */
void TM_idqLPF(void)
{
    _iq TempReg;
    if (g_MtCtrl.bPWMOn == SH_TRUE)
    {	
        /* id to Low Pass Filter */
        TempReg = g_stPIDId.Ref - g_MtIdqRef.IdRefSteady;
        TempReg = IQmpy1(TempReg, g_MtIdqRef.IdqRefLPF_K);
        g_MtIdqRef.IdRefSteady += TempReg;

        /* iq_ref to Low Pass Filter */
        TempReg = g_stPIDIq.Ref - g_MtIdqRef.IqRefSteady;
        TempReg = IQmpy1(TempReg, g_MtIdqRef.IdqRefLPF_K);
        g_MtIdqRef.IqRefSteady += TempReg;
        /* id_fed to Low Pass Filter */
        TempReg = g_stPIDId.Fdb - g_MtIdqFed.IdFedSteady;
        TempReg = IQmpy1(TempReg, g_MtIdqFed.IdqFedLPF_K);
        g_MtIdqFed.IdFedSteady += TempReg;

        /* iq_fed to Low Pass Filter */
        TempReg = g_stPIDIq.Fdb - g_MtIdqFed.IqFedSteady;
        TempReg = IQmpy1(TempReg, g_MtIdqFed.IdqFedLPF_K);
        g_MtIdqFed.IqFedSteady += TempReg;
        /* iq_out (speed PI) to Low Pass Filter */
        TempReg = g_stPIDSpeed.Out - g_MtIdqRef.IqOutSteady;
        TempReg = IQmpy1(TempReg, g_MtIdqRef.IdqRefLPF_K);
        g_MtIdqRef.IqOutSteady += TempReg;
				   
    }
    else
    {
        g_MtIdqRef.IdRefSteady = 0;
        g_MtIdqRef.IqRefSteady = 0;
        g_MtIdqFed.IdFedSteady = 0;
        g_MtIdqFed.IqFedSteady = 0;        
        g_MtIdqRef.IqOutSteady = 0;
    }
}

/*=============================================================================
Function Name: 	TM_idCombine ( in 1ms loop)   
Description:	Compbine all dq-axis current components
							1. Flux-weakening, system control, start, heating current
              2. id set by user control	
Input:      
Return:		  g_stPIDId.Ref	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  Id参考值的融合计算，id由弱磁id，启动id，系统控制id等几部分合成计算而得
  * @param
  * @param

  * @retval Id环参考值g_stPIDId.Ref @ref PID32
  */
void TM_idCombine(void)
{
    _iq TempReg;
                   	
    /* User system  control(inject) the current into id-axis */
    u8Cnt_iCmb ++;                                     
    if (u8Cnt_iCmb > 10)
    {
            /* calculate the compensation theta */      
			g_Slope.cur = g_MtSpeed.FreqRef;
			g_Slope.xdn = IQ(0.3);
			g_Slope.xup = IQ(0.5);
			g_Slope.ydn = g_MtStart.Openloop.idMax;
			g_Slope.yup = 0;
		
			MLIB_Slope();     
        			
			g_MtIdqRef.IdSet = g_Slope.out;        

        
        u8Cnt_iCmb = 10;
        if (g_MtIdqRef.IdSet > g_MtIdqRef.IdInject)
        {
             g_MtIdqRef.IdInject += g_MtStart.Openloop.idInc;
        }
        else if (g_MtIdqRef.IdSet < g_MtIdqRef.IdInject)
        {
             g_MtIdqRef.IdInject -= (g_MtStart.Openloop.idInc>>1);
        }
    }

    if(SystemMode < MODE_OPEN_LOOP || SystemMode > MODE_CLOSE_LOOP)
    {
        g_MtIdqRef.IdInject = 0;
    }
    /* get id Reference and iq Reference */
    
    if (g_MtCtrl.bPWMOn == SH_TRUE)
    {
        
        /* combine all id components */
#if FLUXWEAKENABLE              	
				// V1.7更新：Online识别时注入
			#if CFG_ONLINE_ENABLE
			TempReg = g_MtStart.id + g_MtFluxweak.idOut + g_MtIdqRef.IdInject + g_stOnlineCur;	
			#else
			TempReg = g_MtStart.id + g_MtFluxweak.idOut + g_MtIdqRef.IdInject;	
			#endif
			
#else
				// V1.7更新：Online识别时注入
			#if CFG_ONLINE_ENABLE
			TempReg = g_MtStart.id + g_MtIdqRef.IdInject + g_stOnlineCur;	
			#else
			TempReg = g_MtStart.id + g_MtIdqRef.IdInject;
			#endif
      
			
#endif        
			
			
			
			
			if(TempReg > g_MtIdqRef.IdMax)	
			{
				g_stPIDId.Ref = g_MtIdqRef.IdMax;
			}
			else if(TempReg < -g_MtIdqRef.IdMax)	
			{
				g_stPIDId.Ref = -g_MtIdqRef.IdMax;
			}	
			else
			{
				g_stPIDId.Ref = TempReg;
			}
	
       
        if (g_Idqctrl.u8idStart == SH_FALSE)
        {
            if ((SystemMode == MODE_CLOSE_LOOP) && (g_MtSpeed.FreqRef > g_MtSpeed.IdStartThreshold))
            {
                g_Idqctrl.u8idStart = SH_TRUE;
            }
        }
        else
        {
            if (g_MtSpeed.FreqRef < (g_MtSpeed.IdStartThreshold - IQ(0.1) ) )
            {
                g_Idqctrl.u8idStart = SH_FALSE;
            }
        }
        
    }
    else
    {
        g_stPIDId.Ref = 0;   
        g_MtIdqRef.IdSet = g_MtStart.Openloop.idMax;
        g_MtIdqRef.IdInject = 0;
        g_Idqctrl.u8idStart = SH_FALSE;
   
    }
}

/*=============================================================================
Function Name: 	PWM_iqCombine ( in PWM interrupt)   
Description:	Compbine all dq-axis current components
							Start, heating, torque control current
Input:      
Return:		  g_stPIDIq.Ref	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  Iq参考值的融合计算，
  * @param
  * @param

  * @retval Iq环参考值g_stPIDIq.Ref @ref PID32
  */
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif

void PWM_iqCombine(void)
{
    _iq TempReg;
    
		TempReg = g_stPIDSpeed.Out;// + g_CMTq.iqOut; 
	
//		if(TempReg > g_MtIdqRef.IqMax)
//		{
//			TempReg = g_MtIdqRef.IqMax;
//		}
//		else if(TempReg < -g_MtIdqRef.IqMax)
//		{
//			TempReg = g_MtIdqRef.IqMax;
//		}
		g_stPIDIq.Ref = TempReg;
}
