/**
  ******************************************************************************
  * @file    VoltageProcess.c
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

#include "CONFIG.H"

#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif

vdqref_t      g_Vdqref; 
#if VOLTAGE_MODE == VOLTAGE_UMO
mbumo_t				g_MtParaUmo;
#else
mbumo_t				xdata g_MtParaUmo;
#endif
vdq_t         xdata g_MtVdq;

/*-----------------------------------------------------------------------------*/
/* define varibles */
static uint8 xdata u8Flag_VdqPkUpdate = 0;       /* flag for vdq peak update */
static uint8 xdata u8Flag_SpeedPkUpdate = 0;     /* flag for speed peak update */

static int16 xdata u16Cnt_PeakCheck = 0;      	/* counter for check dq-axis voltage */

/*=============================================================================
Function Name: 	PWM_VdqParasCalc ( in PWM interrupt)   
Description:	  Calculate dq-axis voltage references 
                EMF, vd, vq, vdq          
                Calculate vd/vq output (command references)	

Input:  g_MtSpeed.FreqRef ,g_stPIDId.Out,g_stPIDIq.Out   
Return:	g_Vdqref.VdRef,g_Vdqref.VqRef

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  计算UdUq的输出电压
            @arg 方式1：UMO方式输出电压（电压方程前馈）
            @arg 方式2：电流环PID调节直接输出电压
            @arg 方式3：外环(速度环)输入或外部（标幺化量）输入直接为输出电压(Uq)
  * @param
  * @param

  * @retval None
  */
void PWM_CalcVdqParas(void)
{
#if VOLTAGE_MODE == VOLTAGE_UMO
  	_iq TempReg1, TempReg2;
	  _iq vEMF,vRs;

		/* calculate d-axis voltage command (reference) */
		TempReg2 = IQmpy(g_MtSpeed.FreqRef,IQ(2*PI));
		TempReg1 = IQmpy(g_MtParaUmo.LqDynamic, TempReg2);
		vEMF =  IQmpy(g_stPIDIq.Ref, TempReg1);         /* calculate d-axis EMF */
		vRs = IQmpy(g_stPIDId.Ref, g_MtBody.Rscale);       /* calculate d-axis stator resistance voltage */
		g_Vdqref.VdRef = g_stPIDId.Out + vRs - vEMF;    /* calculate d-axis voltage command (reference) */
		
		/* calculate q-axis voltage command (reference) */

		TempReg1 = IQmpy(g_MtParaUmo.LdDynamic, TempReg2);
		TempReg1 = IQmpy(g_stPIDId.Ref, TempReg1);
		//TempReg2 = IQmpy(TempReg2, g_MtParaUmo.FM);
	TempReg2 = IQmpy(TempReg2, g_MtParaUmo.KE);		// V1.7更新：更新前命名为Fm，实际按照Ke在使用。更新后Ke和Fm分别定义，按需使用
		vEMF = TempReg1 + TempReg2;                               /* calculate q-axis EMF */
		vRs = IQmpy(g_stPIDIq.Ref, g_MtBody.Rscale);               /* calculate q-axis stator resistance voltage */

		g_Vdqref.VqRef = g_stPIDIq.Out + vRs + vEMF;    /* calculate q-axis voltage command (reference) */
#else
			g_Vdqref.VdRef = g_stPIDId.Out;
		g_Vdqref.VqRef = g_stPIDIq.Out;
#endif
		#if ORITATIONMODE == HIGHFREQ
			if(SystemMode == MODE_BOOT)
			{	
				if(g_MtStart.Boot.u8HFIBootStep == COMP)
				{
					if( g_HFI.cosThetaHi >= 0)
						g_HFI.HFvolt = g_HFI.AmpHi;
					else
						g_HFI.HFvolt = -g_HFI.AmpHi;
				}
				g_Vdqref.VdRef = g_HFI.HFvolt;
				g_Vdqref.VqRef = 0;
			}
		#endif
//// #if DEBUG
//    g_Vdqref.VdRef = IQ(0.20);
//    g_Vdqref.VqRef = IQ(0);
//// #endif
        /* calculate vdq = (vd^2 + vq^2)^(1/2) */
//        TempReg2 = IQmode(g_MtVdq.VdRef ,g_MtVdq.VqRef);
        
//        g_MtCtrl.VdqRef = TempReg2;
 
}

/*=============================================================================
Function Name: 	VSPeakMonitor ( in PWM interrupt)   
Description:	  Check dq-axis Voltage and Speed peak value 

Input:  g_Vdqref.VdRef ,g_Vdqref.VqRef ,g_MtSpeed.FreqRef 
Return:	g_MtSpeed.RefPeak,g_MtVdq.VdqPeak

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  输出电压峰值检测，用于弱磁或电压过调制判断
  * @param
  * @param

  * @retval None
  */
void PWM_VSPeakMonitor(void)
{			
    /* check the large value of dq-axis voltage and speed */
	_iq TempReg2;
		/* calculate vdq = (vd^2 + vq^2)^(1/2) */
    TempReg2 = IQmode(g_Vdqref.VdRef,g_Vdqref.VqRef);	//q14
    g_MtVdq.VdqRef = TempReg2;//IQ15mpy(TempReg2,IQ15_1_K);		//q15	
	
    if (g_MtVdq.VdqRef > g_MtVdq.VdqHigher)
    {
        g_MtVdq.VdqHigher = g_MtVdq.VdqRef;
    }
    
    if (g_MtSpeed.FreqRef > g_MtSpeed.RefHigher)
    {
        g_MtSpeed.RefHigher = g_MtSpeed.FreqRef;
    }

    /* get the peak value of dq-axis voltage and speed */

    u16Cnt_PeakCheck ++;                                     /* delay for a cycle */
    if (u16Cnt_PeakCheck > g_Sysctrl.LapTime)
    {
        u16Cnt_PeakCheck = 0;
        
        if (u8Flag_VdqPkUpdate == SH_FALSE)
        {
            /* enable update pead voltage */
            u8Flag_VdqPkUpdate = SH_TRUE;

            /* get the peak value of dq-axis voltage */
            g_MtVdq.VdqPeak = g_MtVdq.VdqHigher;
        }


        if (u8Flag_SpeedPkUpdate == SH_FALSE)
        {
            /* enable update the peak speed */
            u8Flag_SpeedPkUpdate = SH_TRUE;
			
            /* get the peak speed */
            g_MtSpeed.RefPeak = g_MtSpeed.RefHigher;
        }

        g_MtVdq.VdqHigher = 0;
        g_MtSpeed.RefHigher = 0;
    }
}	

/*=============================================================================
Function Name: 	TM_VdqSysCtrl ( in 2ms loop)   
Description:	  Get dq-axis Voltage value(instant/steady)
                        LPF, control flags	

Input:  g_MtVdq.VdqPeak
Return:	g_MtVdq.VdqSteady,g_MtFluxweak.u8Start

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  输出电压峰值滤波后作为弱磁或过调制参考基准
  * @param
  * @param

  * @retval None
  */
void TM_VdqSysCtrl(void)
{
    _iq VdqDiff;

    if (g_MtCtrl.bPWMOn == SH_TRUE)
    {
        if (u8Flag_VdqPkUpdate == SH_TRUE)
        {
            /* get the value of dq-axis instant voltage */

            g_MtVdq.VdqInstant = g_MtVdq.VdqPeak;
			
            /* set flags */
#if FLUXWEAKENABLE
            g_MtFluxweak.u8Start = SH_TRUE;
            g_MtFluxweak.Vdq = g_MtVdq.VdqSteady;
            g_MtFluxweak.Vdc = IQmpy1(g_DriverADC.VdcSteady,g_MtScale.Vdc_N2R);	//q12            
#endif            
            u8Flag_VdqPkUpdate = SH_FALSE;
        }

        /* calculate the steady value for dq-axis voltage */
        /* vdq LPF operation */
        
        VdqDiff = g_MtVdq.VdqInstant - g_MtVdq.VdqSteady;

        g_MtVdq.VdqSteady +=  IQmpy1(VdqDiff, g_MtVdq.VdqLPF_K);                /* process by Low pass filter */ 	
    }
    else
    {
        /* initialize the voltage value */

        g_MtVdq.VdqSteady = 0;
        g_MtVdq.VdqInstant = 0;

        /* clear flags */
#if FLUXWEAKENABLE
		g_MtFluxweak.u8Start = SH_FALSE;
#endif        
        u8Flag_VdqPkUpdate = SH_FALSE;
    }
}	

/*=============================================================================
Function Name: 	TM_VdcLPF ( in 2ms loop)   
Description:	  DC voltage through Low pass filter	

Input:  g_MtVdq.VdqPeak
Return:	g_MtVdq.VdqSteady,g_MtFluxweak.u8Start

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  母线电压滤波
  * @param
  * @param

  * @retval None
  */
void TM_VdcLPF(void)
{
    _iq TempReg;
	
    /* vdc to Low Pass Filter */
    TempReg = g_DriverADC.Vdc - g_DriverADC.VdcSteady;
    TempReg = IQmpy1(TempReg, g_DriverADC.VdcLPF_K);
    g_DriverADC.VdcSteady += TempReg;
	
//		g_DriverADC.V_S2R = IQdiv(g_DriverADC.VdcSteady,g_Driver.u16DriverVoltage);
//		g_DriverADC.V_R2S = IQdiv(IQ(1),g_DriverADC.V_S2R);
	
}	
