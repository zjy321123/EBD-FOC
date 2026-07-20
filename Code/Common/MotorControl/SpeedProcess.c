/**
  ******************************************************************************
  * @file    SpeedProcess.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电机速度控制处理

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

speed_t       pdata g_MtSpeed;
	
/*-----------------------------------------------------------------------------*/
/* the gain table of speed PI */
/**
*@brief 电机速度环PI参数分段表
*/
static code uint8 SpeedKTable[FREQ_SEG_MAX][3] =
{
/* Seg    Freq   GainKp   GainKi  */
/* 0  */{   5,   40,     40 },      //30,40
/* 1  */{   7,   60,     80 },      //50,80
/* 2  */{  10,   120,    100 },       //40,60
/* 3  */{  15,   150,    150 },     //100,80
/* 4  */{  21,    200,     200 },
/* 5  */{  25,    200,     200 },
/* 6  */{  30,   200,     200 },
/* 7  */{  40,    200,     200 },
/* 8  */{  60,    200,     200 },
/* 9  */{  80,    200,     200 },
/* 10 */{ 100,    200,     200 },
/* 11 */{ 110,    150,     150 },
/* 12 */{ 115,    150,     150 },
};	 


/*=============================================================================
Function Name: 	MLP_GetSpeedGain ( in main loop )   
Description:	  Control the gains (Ki and Kp) of speed PI 

Input:      
Return:		 g_MtSpeed.KpObject,g_MtSpeed.KiObject

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  电机速度PI参数分段计算比例系数及积分系数
  * @param
  * @param

  * @retval 速度环比例系数及积分系数
  */
void MLP_GetSpeedGain(void)
{
    _iq    TempReg;    
    uint8  CurFreq;
    uint8  i;
    
    /* calculate current frequency */
    
    CurFreq = (uint8)((g_MtSpeed.FreqRefReal + 1)/ g_MtBody.u8PF);
    
    /* get the kp and ki of speed PI from speed ratio data table */
    if ( CurFreq <= SpeedKTable[0][0] )
    {
    	i = 0;
    }
    else if ( CurFreq >= SpeedKTable[FREQ_SEG_MAX-1][0] )
    {
        i = FREQ_SEG_MAX - 1;
    }
    else
    {
        for (i = 0; i < FREQ_SEG_MAX; i++)
        {
            if ( CurFreq >= SpeedKTable[i][0] && CurFreq < SpeedKTable[i+1][0] )
            {
                break;
            }
        }
    }
		
        
    /* get Kp gain */
    TempReg = SpeedKTable[i][1];
    TempReg = IQ2mpy1(TempReg, IQ(0.02));
    TempReg = IQmpy1(TempReg, g_MtSpeed.KpSet);		
    g_MtSpeed.KpObject = TempReg<<4;

    /* get Ki gain */
    TempReg = SpeedKTable[i][2];
    TempReg = IQ2mpy1(TempReg, IQ(0.02));
    TempReg = IQmpy1(TempReg, g_MtSpeed.KiSet);
    g_MtSpeed.KiObject = TempReg<<3;
    
}

/**
  * @brief  速度滤波处理
  * @param
  * @param

  * @retval None
  */
static void TM_SpeedEstLPF(void)
{
	_iq  TempReg;
	
	/* vdc to Low Pass Filter */
	TempReg = IQ15mpy1(g_HallRun.ThetaAcc,PWM_FC)>>1;	//angle -1 - 1
	TempReg = IQdiv1(TempReg,g_MtScale.Freq_N2R);		//q14 or 24
	
	if(TempReg > (g_RpEst.MaxSpd))
	{
		TempReg = (g_RpEst.MaxSpd);
	}
	else if(TempReg < (g_RpEst.MinSpd))
	{
		TempReg = (g_RpEst.MinSpd);
	}  
	g_HallRun.HallSpeed = TempReg;
	g_RpEst.Freq = (TempReg);
		TempReg = g_RpEst.Freq - g_MtSpeed.FreqEstSteady;
	TempReg = IQmpy1(TempReg, g_MtSpeed.FreqEstLPF_K);
    EA = 0;
	g_MtSpeed.FreqEstSteady += TempReg;
    EA = 1;

	
}

/**
  * @brief  速度曲线计算及角度补偿计算
            根据不同状态和目标转速计算当前转速设定值（正常加减速曲线、转速跟踪、过载降频），并根据设定值计算角度补偿值
  * @param
  * @param

  * @retval None
  */
void TM_SpeedUpdate(void)
{
    _iq TempReg;
	static pdata uint16 u16Timer_SpeedHold = 0;
    if(SystemMode == MODE_TRACE)
    {
        u16Timer_SpeedHold = 0;
    }
    if(SystemMode == MODE_OPEN_LOOP)
    {      
        
		if(g_MtSpeed.FreqTarget >= 0)
		{
		
			TempReg = g_MtSpeed.FreqRef + IQ(OPEN_LOOP_SPEEDUP);
			if(TempReg >= IQ(OPEN_LOOP_FREQ_MAX))
			{
				TempReg = IQ(OPEN_LOOP_FREQ_MAX);
			}
		}
		else
		{
			TempReg = g_MtSpeed.FreqRef - IQ(OPEN_LOOP_SPEEDUP);
			if(TempReg <= -IQ(OPEN_LOOP_FREQ_MAX))
			{
				TempReg = -IQ(OPEN_LOOP_FREQ_MAX);
			}
		}
      
        if(u16Timer_SpeedHold)      //trace
        {
            g_MtSpeed.FreqRef = 0;
            u16Timer_SpeedHold--;
            if(u16Timer_SpeedHold <= 10 && g_MtSpeed.FreqEstSteady > IQ(0.05))      //50ms
            {
                u16Timer_SpeedHold = 0;
            }
        }
        else
        {
            if(g_MtSpeed.FreqRef < 0 && TempReg >= 0)   //tracestrart up ,neg 2 pos
            {
                u16Timer_SpeedHold = TRACESTART_STOPTIMER/5;
                g_MtSpeed.FreqRef = 0;
            }
            else
            {
                g_MtSpeed.FreqRef = TempReg;
            }
        }

    }
    else if (SystemMode == MODE_CLOSE_LOOP)
    {		      
        //TempReg = g_MtSpeed.FreqTarget;        
//        g_Sat.cur = TempReg;
//        g_Sat.uplimit = g_RpEst.MaxSpd;
//        g_Sat.dnlimit = g_RpEst.MinSpd;
//        MLIB_Sat();
        //TempReg = g_Sat.out;
            
        TempReg = g_MtSpeed.FreqTarget;
        if(TempReg < g_RpEst.MinSpd)
            TempReg = g_RpEst.MinSpd;
        if(TempReg > g_RpEst.MaxSpd)
            TempReg = g_RpEst.MaxSpd;
        
        if (g_MtSpeed.FreqRef != TempReg)
        {
                /* set flag for speed update */
                g_MtSpeed.u8Update = SH_TRUE;
                /* calculate the frequency (Hz and Rad) */ 
                if (g_OLCtrl.u8OvlState == OVL_NOTHING)
                {			
                    g_Add.cur = g_MtSpeed.FreqRef;
                    g_Add.obj = TempReg;
   					if(g_MtSpeed.FreqRef < IQ(0.1))
					{
						g_Add.inc = g_MtSpeed.FreqInc*2;
						g_Add.dec = g_MtSpeed.FreqDec;
					}
					else
                    {
                        g_Add.inc = g_MtSpeed.FreqInc;
                        g_Add.dec = g_MtSpeed.FreqDec;      
                    }
                    
                    MLIB_gAdd();
                    EA = 0;
                    g_MtSpeed.FreqRef = g_Add.out;  
//						if(g_MtSpeed.FreqRef < g_MtSpeed.StartFreq)
//						{
//							g_MtSpeed.FreqRef = g_MtSpeed.StartFreq;
//							if(SystemCMD == emCommenStop)
//							{
//									SYS_ExecEvent(ACT_STOP);
//							}
//						}
                    EA = 1;					
				}
				else
				{
					if (TempReg >= g_MtSpeed.FreqRef)
					{
						if ((g_MtIdqFed.IqFedSteady < g_MtIdqRef.IqMax) && (g_MtVdq.VdqSteady < IQ12mpy(g_OLCtrl.VdqOverLoad,IQ(1))))
						{
								/* no over load */
								u16Timer_SpeedHold = 0;
						}
						else
						{
								u16Timer_SpeedHold ++;
								if (u16Timer_SpeedHold > 500)
								{
										/* interval timer  = 500ms */
										u16Timer_SpeedHold = 0;

										/* decrease the current speed */
										if (g_MtSpeed.FreqRef > g_OLCtrl.OVLRefMin)
										{
												g_MtSpeed.FreqRef -= g_MtSpeed.FreqDec;
										}
								}
						}
                    }
					/* Decrease  current speed to setting speed */
					else
					{
							if (g_MtSpeed.FreqRef < g_MtSpeed.LowThreshold-IQ(0.1))
							{
								if (u16Timer_SpeedHold == 0)
								{
										/* interval timer (20ms * 200) = 2000ms */
										u16Timer_SpeedHold = 2000;
										/* increase the current speed */
										g_MtSpeed.FreqRef += g_MtSpeed.FreqInc;
								}
								u16Timer_SpeedHold --;
							}
							/* decrease the current speed */
							else if(g_MtSpeed.FreqRef > g_MtSpeed.LowThreshold-IQ(0.08)) 
							{
								g_MtSpeed.FreqRef -= (g_MtSpeed.FreqInc>>1);
								if (g_MtSpeed.FreqRef < TempReg)
								{
										g_MtSpeed.FreqRef = TempReg;
								}                          
							}                    
					}
				}
 
        }
        else
        {
            g_MtSpeed.u8Update = SH_FALSE;
        }			
			
    }
    else if(SystemMode < MODE_OPEN_LOOP)
    {
        TempReg = 0;
        g_MtSpeed.FreqRef = 0;
        u16Timer_SpeedHold = 0;
    }	
		g_RpEst.FreqRef = g_MtSpeed.FreqRef;
		g_MtSpeed.FreqRefReal = (uint16)IQmpy1(abs(g_MtSpeed.FreqRef),g_MtScale.Freq_N2R);	
    /* calculate the compensation theta */
		g_Slope.cur = g_MtSpeed.FreqRef;
		g_Slope.xdn = g_MtSpeed.Freq1Comp;
		g_Slope.xup = g_MtSpeed.Freq2Comp;
		g_Slope.ydn = g_MtSpeed.Coef1Comp;
		g_Slope.yup = g_MtSpeed.Coef2Comp;
	
		MLIB_Slope();
        
        TempReg = IQmpy1(g_MtSpeed.FreqRef, IQ(1.273239));			/* control compensation */
        TempReg = IQmpy1(TempReg,g_Slope.out);
    

//    TempReg = IQmpy1(0x0200,0x21d);//g_RpEst.TsFreq
    
//		if(TempReg > 0x7F)
//		{
//			TempReg = 0x7F;
//		}
//		else if(TempReg < -0x7F)
//		{
//			TempReg = -0x7F;
//		}
		EA = 0;
		g_MtAngle.ThetaComp = 0;//(int16)TempReg;
        EA = 1;
   
}	

/*=============================================================================
Function Name: 	TM_SpeedPI ( in 2ms loop )   
Description:	  Speed PI procedure 

Input:     g_MtSpeed.FreqEstSteady,g_MtSpeed.FreqRef
Return:		 g_stPIDSpeed.Out

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  速度环PI调节
            闭环状态下若是速度环控制则进行速度调节输出Q轴电流，开环状态下则直接输出启动电流
  * @param
  * @param

  * @retval None
  */
void TM_SpeedPI(void)
{
    /* get kp, ki */
//		g_Add.cur = g_stPIDSpeed.Kp;
//		g_Add.obj = g_MtSpeed.KpObject;
//		g_Add.inc = g_MtSpeed.KpInc;
//		g_Add.dec = g_MtSpeed.KpInc;
//    MLIB_gAdd();
//        g_stPIDSpeed.Kp = g_Add.out;
	
//		g_Add.cur = g_stPIDSpeed.Ki;
//		g_Add.obj = g_MtSpeed.KiObject;
//		g_Add.inc = g_MtSpeed.KiInc;
//		g_Add.dec = g_MtSpeed.KiInc;
 //   MLIB_gAdd();
//	  g_stPIDSpeed.Ki = g_Add.out;	

	g_stPIDSpeed.Kp = IQ(0.2);//g_MtSpeed.KpObject;
	g_stPIDSpeed.Ki = IQ(0.002);//g_MtSpeed.KiObject;
	
	
	g_stPIDId.Kp = IQ(0.5);
	g_stPIDId.Ki = IQ(0.01);
	g_stPIDIq.Kp = IQ(0.5);
	g_stPIDIq.Ki = IQ(0.01);		

	
    TM_SpeedEstLPF();
   
    /* PI control */
    if (SystemMode == MODE_CLOSE_LOOP)
    {
        #if SPEEDPIDMODE==NOPID
            g_stPIDSpeed.Ref = g_MtSpeed.FreqTarget;//g_FanControl.Adc_FanSpeed;
        #else
			g_stPIDSpeed.Ref = g_MtSpeed.FreqRef;
			g_stPIDSpeed.Fdb = g_MtSpeed.FreqEstSteady;//	g_RpEst.Freq;//
			g_MtSpeed.EstError = g_stPIDSpeed.Ref - g_stPIDSpeed.Fdb;
        #endif
        PIDSpeed();			
    }
    else
    {
// 				g_stPIDSpeed.Ui = IQmpy1(g_MtStart.Openloop.iqMax,IQ(OPEN2CLOSE_IQCOEF));
// 				g_stPIDSpeed.unUi.stUi.i16UiH = g_stPIDSpeed.Ui; 
				EA = 0;
                if(g_MtSpeed.FreqTarget >= 0)
					g_stPIDSpeed.Out = g_MtStart.iq;
				else
					g_stPIDSpeed.Out = -g_MtStart.iq;
        
// 				if(g_stPIDSpeed.Out < g_MtStart.iq)
//                 {
//                     g_stPIDSpeed.Out += IQ(0.0005);
//                 }
				EA = 1;
    }
}	

