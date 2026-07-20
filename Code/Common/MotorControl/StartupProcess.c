/**
  ******************************************************************************
  * @file    StartupProcess.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电机启动控制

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


/*=============================================================================*/
/* define varibles */
s_start pdata g_MtStart;	
static uint16 pdata u16Timer_Start = 0;
/**
  * @brief  电机启动时，数据初始化
  * @param
  * @param

  * @retval None
  */
void CST_Initialize(void)
{   
    MT_DataReset();               /* control data reset */ 
}


/**
  * @brief  电机启动时，自举充电初始处理
  * @param
  * @param

  * @retval None
  */
void CST_StartCharge(void)
{
    g_MtStart.Charge.State = CHARGE_START;
    {
        u16Timer_Start = 0;
				CLOSE_PWM();
			
			if(PDCON_SET)
			{
				PWMDutyU1(g_MtStart.Charge.u16PWMduty);
				PWMDutyU2(g_MtStart.Charge.u16PWMduty);
				PWMDutyV1(g_MtStart.Charge.u16PWMduty);
				PWMDutyV2(g_MtStart.Charge.u16PWMduty);	
				PWMDutyW1(g_MtStart.Charge.u16PWMduty);
				PWMDutyW2(g_MtStart.Charge.u16PWMduty);				
			}
			else
			{
				PWMDutyU1(g_Sysctrl.u16PWMP - g_MtStart.Charge.u16PWMduty);
				PWMDutyU2(g_Sysctrl.u16PWMP - g_MtStart.Charge.u16PWMduty);
				PWMDutyV1(g_Sysctrl.u16PWMP - g_MtStart.Charge.u16PWMduty);
				PWMDutyV2(g_Sysctrl.u16PWMP - g_MtStart.Charge.u16PWMduty);
				PWMDutyW1(g_Sysctrl.u16PWMP - g_MtStart.Charge.u16PWMduty);
				PWMDutyW2(g_Sysctrl.u16PWMP - g_MtStart.Charge.u16PWMduty);
			}			

			g_MtStart.Charge.State = CHARGE_START;
    }        
}

/*=============================================================================
Function Name: 	ChargeCtrl ( in run loop)   
Description:	  Charge for u/v/w phase bootstrap circuit

Input:      
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  电机启动，自举充电过程分相控制
  * @param
  * @param

  * @retval None
  */
void CST_ChargeCtrl(void)
{
    {
				if(g_HallRun.HallSpeed > IQ(0.05))
				{
					SYS_ExecEvent(ACT_BOOT);
				}
				else
        switch (g_MtStart.Charge.State)
        {
            case CHARGE_START:
            
                u16Timer_Start ++;
                if (u16Timer_Start > g_MtStart.Charge.u16Timer1)                          /* interval time is 10ms */
                {
                    u16Timer_Start = 0;
                    g_MtStart.Charge.State = CHARGE_U;
                    
                    /* Charge for u phase */
                    ENPWM_PHASE((unsigned int)UDW);
                    
                }
                 
                break;
            case CHARGE_U:
            
                u16Timer_Start ++;
                if (u16Timer_Start > g_MtStart.Charge.u16Timer2)                          /* interval time is 40ms */
                {
                    /* Charge for v phase */
                    ENPWM_PHASE((unsigned int)(UDW|VDW));
                                
                    u16Timer_Start = 0;
                    g_MtStart.Charge.State = CHARGE_V;
                    
                }
                break;
            case CHARGE_V:
            
                u16Timer_Start ++;
                if (u16Timer_Start > g_MtStart.Charge.u16Timer2)                          /* interval time is 40ms */
                {
                    /* Charge for w phase */
                     ENPWM_PHASE((unsigned int)(UDW|VDW|WDW));
                    
                    u16Timer_Start = 0;
                    g_MtStart.Charge.State = CHARGE_W;
                }
                
                break;
            case CHARGE_W:
            
                u16Timer_Start ++;
                if (u16Timer_Start > CHARGE_TIMER)                          /* interval time is 40ms */
                {
                    /* charge finished */
                    CLOSE_PWM();  
                                
                    u16Timer_Start = 0;
                    g_MtStart.Charge.State = CHARGE_OK;           /* set flag for charged  */
                    
                    /* go to boot mode */
										if (SystemMode != MODE_MOTORIDENT)		// MPI，屏蔽BOOT
										{
											SYS_ExecEvent(ACT_BOOT);
										}
                }
                
                break;
            default:
								if (SystemMode != MODE_MOTORIDENT)		// MPI，屏蔽BOOT
								{
									SYS_ExecEvent(ACT_BOOT);
								}
                 break;            
        }
    }
}	

/**
  * @brief  启动控制初始化
  * @param
  * @param

  * @retval None
  */
void CST_StartBoot(void)
{
	g_MtStart.id = 0;
	g_MtStart.iq = 0;
	g_MtStart.Theta = 0;
    g_MtAngle.ThetaRef = 0;
	g_MtStart.Boot.BootTime = 0;
#if (ORITATIONMODE != BOOTID)    
//    if(g_MtStart.Boot.u8BootMode != BOOTID)
    {
        SYS_StopPWM();
    }
#endif    
}
/**
  * @brief  启动控制过程处理
  * @param
  * @param

  * @retval None
  */
void CST_BootCtrl(void)
{
    {
//	if(g_MtStart.Boot.u8BootMode == FORCEORITATION)
#if (ORITATIONMODE == FORCEORITATION)        
	{
		g_MtStart.Boot.BootTime++;
		//AB-C
		if (g_MtStart.Boot.BootTime < BOOT_TIMER0)                        /* 2s */
		{
			if(PDCON_SET)
			{
				PWMDutyU1(BOOT_DUTY0);
				PWMDutyU2(BOOT_DUTY0);
				PWMDutyV1(BOOT_DUTY0);
				PWMDutyV2(BOOT_DUTY0);	
				PWMDutyW1(BOOT_DUTY0);
				PWMDutyW2(BOOT_DUTY0);						
			}
			else
			{
				PWMDutyU1(g_Sysctrl.u16PWMP - BOOT_DUTY0);
				PWMDutyU2(g_Sysctrl.u16PWMP - BOOT_DUTY0);
				PWMDutyV1(g_Sysctrl.u16PWMP - BOOT_DUTY0);
				PWMDutyV2(g_Sysctrl.u16PWMP - BOOT_DUTY0);
				PWMDutyW1(g_Sysctrl.u16PWMP - BOOT_DUTY0);
				PWMDutyW2(g_Sysctrl.u16PWMP - BOOT_DUTY0);
			}            
			ENPWM_PHASE((unsigned int)(UDW|VDW|WDW));
		}         
		else if(g_MtStart.Boot.BootTime < BOOT_TIMER0+g_MtStart.Boot.u16Timer1)
		{
			ENABLE_PWM();
			CLPWM_PHASE(WUP);		
			if(PDCON_SET)
			{
				PWMDutyU1(84);
				PWMDutyU2(84);
				PWMDutyV1(84);
				PWMDutyV2(84);	
				PWMDutyW1(g_MtStart.Boot.u16PWMduty1);
				PWMDutyW2(g_MtStart.Boot.u16PWMduty1);				
			}
			else			
			{
				PWMDutyU1(g_Sysctrl.u16PWMP - 84);
				PWMDutyU2(g_Sysctrl.u16PWMP - 84);
				PWMDutyV1(g_Sysctrl.u16PWMP - 84);
				PWMDutyV2(g_Sysctrl.u16PWMP - 84);
				PWMDutyW1(g_Sysctrl.u16PWMP - g_MtStart.Boot.u16PWMduty1);
				PWMDutyW2(g_Sysctrl.u16PWMP - g_MtStart.Boot.u16PWMduty1);	
			}		
		}	
		//B-C
		else if(g_MtStart.Boot.BootTime < BOOT_TIMER0+g_MtStart.Boot.u16Timer1 + g_MtStart.Boot.u16Timer2)
		{
			if(PDCON_SET)
			{
				PWMDutyW1(g_MtStart.Boot.u16PWMduty2);
				PWMDutyW2(g_MtStart.Boot.u16PWMduty2);
			}
			else
			{
				PWMDutyW1(g_Sysctrl.u16PWMP - g_MtStart.Boot.u16PWMduty2);
				PWMDutyW2(g_Sysctrl.u16PWMP - g_MtStart.Boot.u16PWMduty2);			
			}
			CLPWM_PHASE((unsigned int)(UUP));
		}
		else if(g_MtStart.Boot.BootTime < (BOOT_TIMER0 + g_MtStart.Boot.u16Timer1 + g_MtStart.Boot.u16Timer2 + 2))
		{
			PWMDutyU1(PWM_DUTYHALF);
			PWMDutyU2(PWM_DUTYHALF);
			PWMDutyV1(PWM_DUTYHALF);
			PWMDutyV2(PWM_DUTYHALF);			
			PWMDutyW1(PWM_DUTYHALF);
			PWMDutyW2(PWM_DUTYHALF);					
			CLOSE_PWM();
		}
		else
    {
				g_MtStart.Boot.BootTime = 0;
				SYS_ExecEvent(ACT_OPEN);
                g_MtAngle.ThetaRef = IQ15(0.2); 
                g_RpEst.Theta = g_MtAngle.ThetaRef;            
		}  	
	}  
#elif (ORITATIONMODE == BOOTID)    
//    else if(g_MtStart.Boot.u8BootMode == BOOTID)
    {
        g_MtStart.Boot.BootTime++;
        if (g_MtStart.Boot.BootTime < BOOT_TIMER0)                        /* 2s */
        {
						if(PDCON_SET)
						{
							PWMDutyU1(BOOT_DUTY0);
							PWMDutyU2(BOOT_DUTY0);
							PWMDutyV1(BOOT_DUTY0);
							PWMDutyV2(BOOT_DUTY0);	
							PWMDutyW1(BOOT_DUTY0);
							PWMDutyW2(BOOT_DUTY0);						
						}
						else
						{
							PWMDutyU1(g_Sysctrl.u16PWMP - BOOT_DUTY0);
							PWMDutyU2(g_Sysctrl.u16PWMP - BOOT_DUTY0);
							PWMDutyV1(g_Sysctrl.u16PWMP - BOOT_DUTY0);
							PWMDutyV2(g_Sysctrl.u16PWMP - BOOT_DUTY0);
							PWMDutyW1(g_Sysctrl.u16PWMP - BOOT_DUTY0);
							PWMDutyW2(g_Sysctrl.u16PWMP - BOOT_DUTY0);
						}
            /* Charge for u,v,w down phase */
            ENPWM_PHASE((unsigned int)(UDW|VDW|WDW));
        }
        else if(g_MtStart.Boot.BootTime < BOOT_TIMER0 + g_MtStart.Boot.u16Timer1)
        {
            g_MtAngle.ThetaRef = 0;
            g_MtSpeed.FreqRef = 0;
            SYS_StartPWM();
            if (g_MtStart.id < g_MtStart.Boot.idMax)
            {
                 g_MtStart.id += g_MtStart.Boot.idInc;
            }
            else
            {
                g_MtStart.id = g_MtStart.Boot.idMax;
            }
            if (g_MtStart.iq < g_MtStart.Boot.iqMax)
            {
                 g_MtStart.iq += g_MtStart.Boot.iqInc;
            }
            else
            {
                g_MtStart.iq = g_MtStart.Boot.iqMax;
            }
        }	
        else if(g_MtStart.Boot.BootTime < BOOT_TIMER0 + g_MtStart.Boot.u16Timer1 + g_MtStart.Boot.u16Timer2)
        {
            SYS_StartPWM();
            if (g_MtStart.id < IQ(BOOT_ID_MAX2))
            {
                 g_MtStart.id += g_MtStart.Boot.idInc;
            }
            else if(g_MtStart.id > IQ(BOOT_ID_MAX2))
            {
                 g_MtStart.id -= g_MtStart.Boot.idInc;
            }      
            
            if (g_MtStart.iq < IQ(BOOT_IQ_MAX2))
            {
                 g_MtStart.iq += g_MtStart.Boot.iqInc;
            }
            else if(g_MtStart.iq > IQ(BOOT_IQ_MAX2))
            {
                 g_MtStart.iq -= g_MtStart.Boot.iqInc;
            }
        }
        else 
        {
            if(g_MtSpeed.FreqEstSteady > IQ(0.05) || g_MtStart.Boot.BootTime > (500 + BOOT_TIMER0 + g_MtStart.Boot.u16Timer1 + g_MtStart.Boot.u16Timer2))
            {
                g_MtStart.Boot.BootTime = 0;
    //             g_MtAngle.ThetaRef = IQ15(-30.0/180);
                g_RpEst.Theta = g_MtAngle.ThetaRef;
//                 g_RpEst.MinSpd = IQ(MIN_SPEED);
//                 g_RpEst.PLLWrint = IQ(MIN_SPEED);
//                 g_RpEst.Freq = g_RpEst.PLLWrint;
                SYS_ExecEvent(ACT_OPEN);
            }
        }  
    }
#elif (ORITATIONMODE == HIGHFREQ)
//				else if(g_MtStart.Boot.u8BootMode == HIGHFREQ)
 				{
					switch (g_MtStart.Boot.u8HFIBootStep)
					{
						case WAIT0:
							g_MtStart.Boot.BootTime++;
							if (g_MtStart.Boot.BootTime > 5)                         
							{
								g_MtStart.Boot.BootTime = 0;
								SYS_StartPWM();
								g_MtStart.Boot.u8HFIBootStep = ANGLE;
							}
							break;
						case ANGLE:
							g_MtStart.Boot.BootTime ++;
							if(g_MtStart.Boot.BootTime > g_MtStart.Boot.u16Timer1)
							{
								g_MtStart.Boot.BootTime = g_MtStart.Boot.u16Timer1;
								if((g_HFI.iqTheta < IQ(0.01)) && (g_HFI.iqTheta > IQ(-0.01)))
								{
									g_MtStart.Boot.BootTime = 0;
									g_MtStart.Boot.u8HFIBootStep = WAIT1;
									SYS_StopPWM();
								}
							}
							break;
						case WAIT1:
							g_MtStart.Boot.BootTime ++;
							if (g_MtStart.Boot.BootTime > 10)                         
							{
								g_MtStart.Boot.BootTime = 0;
                                g_MtStart.Boot.u8HFIBootStep = COMP;
								SYS_StartPWM();

							}
							break;
						case COMP:

							if(g_HFI.AmpHi < g_MtStart.Boot.AmpVlot)
								g_HFI.AmpHi += IQ(0.01);
							else
							{
								g_MtStart.Boot.BootTime ++;
								if (g_MtStart.Boot.BootTime > g_MtStart.Boot.u16Timer2)                         
								{
									g_MtStart.Boot.BootTime = 0;
									SYS_StopPWM();
									if(abs(g_MtStart.Boot.iDMax) < abs(g_MtStart.Boot.iDMin))
									{
										g_HFI.Theta +=IQ(1);
										if (g_HFI.Theta > IQ(1))
										{
											g_HFI.Theta -= IQ(2); 
										}
										else if (g_HFI.Theta < IQ(-1))
										{
											g_HFI.Theta += IQ(2); 
										}
									}
                                        g_MtAngle.ThetaRef = (int16)(g_HFI.Theta>>9);
                                    g_RpEst.Theta = g_MtAngle.ThetaRef;
									g_MtStart.Boot.u8HFIBootStep = WAIT2;
										
								}
							}
							break;
						case WAIT2:
							g_MtStart.Boot.BootTime ++;
							if (g_MtStart.Boot.BootTime > 10)  
							{
								g_MtStart.Boot.BootTime = 0;
								InitHFI();
                                InitPID();
                                    g_HFI.Theta = (((int32)g_MtAngle.ThetaRef)<<9);
								SYS_ExecEvent(ACT_OPEN);
							}
							break;
						default:
							break; 
											 
					}
				}
#elif (ORITATIONMODE == PULSE6)
      //  else if(g_MtStart.Boot.u8BootMode == PULSE6)
        {   
            uint8 u8Temp;
            EA = 0;
            u8Temp = 0;
            do
            {
                    u8Temp = MotorPositionInductance();      // 读静态脉冲位置
            }while( INITPRE_FAIL == u8Temp);
            EA = 1;
            
            if( u8Temp >= 6)
            {
                SystemMode = MODE_ERROR;
            } 
            else
            {
                g_MtStart.Theta = IQdiv1(u8Temp,5);         //0-1,180
                g_MtStart.Theta = g_MtStart.Theta - IQ(0.15);
                g_MtStart.Theta = g_MtStart.Theta*2;        //0-360du
                if(g_MtStart.Theta > IQ(1))
                {
                    g_MtStart.Theta -= IQ(2);
                }
                else if(g_MtStart.Theta < IQ(-1))
                {
                    g_MtStart.Theta += IQ(2);
                }
                g_MtAngle.ThetaRef = (int16)g_MtStart.Theta;        //q14 to q15
                g_RpEst.Theta = (int16)g_MtStart.Theta;
                SYS_ExecEvent(ACT_OPEN);
            }
        }
#else    //else    
		{
			SYS_ExecEvent(ACT_OPEN);
		}  
#endif        
	}
}

/*=============================================================================
Function Name: 	CST_StartOpenLp ( in run loop)   
Description:	  Start open loop control 	

Input:      
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  开环控制初始化
  * @param
  * @param

  * @retval None
  */
void CST_StartOpenLp(void)
{
    g_MtStart.Theta = 0;
    u16Timer_Start = 0;
    g_MtStart.id = 0;    
    SYS_StartPWM();
}

/**
  * @brief  开环控制过程处理
  * @param
  * @param

  * @retval None
  */
void CST_OpenCtrl(void)
{
    if (g_MtCtrl.bPWMOn == SH_TRUE)
    {        
        /* calculate the id, iq */ 

        if (g_MtStart.iq < g_MtStart.Openloop.iqMax)
        {
             g_MtStart.iq += g_MtStart.Openloop.iqInc;
        }
        else
        {
            g_MtStart.iq = g_MtStart.Openloop.iqMax;
        }
        
        if(abs(g_MtSpeed.FreqRef) > 0)
        {
            u16Timer_Start ++;
        }
        if ((u16Timer_Start > g_MtStart.Openloop.u16Timer)) 
        {	
#if CONTROL_MODE == CLOSELOOP            
            if(g_MtStart.u8ControlMode == CLOSELOOP)
            {
                if(u16Timer_Start > (g_MtStart.Openloop.u16Timer*3/2) || Qabs(g_MtAngle.ThetaRef - g_RpEst.Theta) < IQ15(OPEN2CLOSE_THETAERROR))
                {
                    u16Timer_Start = 0;
                    //                 g_RpEst.Theta = g_MtAngle.ThetaRef;
                    SYS_ExecEvent(ACT_CLOSE);
                }
            }
#endif            
        } 
//          if(g_MtStart.Openloop.u16Timer <= 10) 
//          {
//              SYS_ExecEvent(ACT_CLOSE);
//          }            
    }
    else
    {
        g_MtStart.id = 0;
        g_MtStart.iq = 0;
    }
}

/**
  * @brief  开环切换到闭环的初值设定
  * @param
  * @param

  * @retval None
  */
void CST_StartCloseLp(void)
{
    /* set parameters of speed PI for start procedure */
//	 _iq xdata TempReg;
	
//    TempReg = g_DriverADC.VdcRev;//IQdiv1(IQ(1),g_DriverADC.VdcSteady);
//    if(TempReg > IQ(1.5))
//    {
//        TempReg = IQ(1.5);
//    }
//    else if(TempReg < IQ(0.5))
//    {
//        TempReg = IQ(0.5);
//    } 
	if(g_MtSpeed.FreqTarget >= 0)	
		g_stPIDSpeed.Ui = IQmpy1(g_MtStart.Openloop.iqMax,IQ(OPEN2CLOSE_IQCOEF));
	else
		g_stPIDSpeed.Ui = -IQmpy1(g_MtStart.Openloop.iqMax,IQ(OPEN2CLOSE_IQCOEF));
    #if IQPIDMODE == NOPID	
    g_stPIDSpeed.Ui = IQmpy1(g_stPIDSpeed.Ui,g_DriverADC.VdcRev);
    #endif
		g_stPIDSpeed.unUi.i32Ui  =  g_stPIDSpeed.Ui; 
		EA = 0;
    g_stPIDSpeed.Out = g_stPIDSpeed.Ui;
    /* clear parameters of start procedure */    
    g_MtStart.iq = 0;
    g_MtStart.Theta = 0;
    
    g_RpEst.MinSpd = IQ(MIN_SPEED);
    if(g_RpEst.PLLWrint < g_RpEst.MinSpd)
        g_RpEst.PLLWrint = g_RpEst.MinSpd;
    if(g_RpEst.Freq < g_RpEst.MinSpd)
        g_RpEst.Freq = g_RpEst.MinSpd;
		
		EA = 1;
    
}
/*=============================================================================
Function Name: 	CST_StartTrace ( in run loop)   
Description:	  Start open loop control 	

Input:      
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  跟踪启动初始化处理
  * @param
  * @param

  * @retval None
  */
void CST_StartTrace(void)
{ 
	MT_DataReset();
  SYS_StartPWM();
	g_RpEst.MinSpd = IQ(-0.8);	
	u16Timer_Start = 0;
    g_MtStart.Boot.BootTime = 0;
    g_MtSpeed.FreqRef = 0;
}
/*=============================================================================
Function Name: 	CST_TraceCtrl ( in 2ms loop)   
Description:	  Compressor motor open loop process

Input:      
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  跟踪启动过程处理
  * @param
  * @param

  * @retval None
  */
void CST_TraceCtrl(void)
{
    u16Timer_Start++;

		if(u16Timer_Start < TRACESTART_TIMER && g_MtStart.Boot.BootTime < (TRACESTART_TIMER/2))   //500ms speed ok
		{
            g_MtAngle.ThetaRef = g_RpEst.Theta;
            g_MtSpeed.FreqRef += (g_MtSpeed.FreqEstSteady - g_MtSpeed.FreqRef)>>5;
            if(g_MtSpeed.FreqRef > IQ(TRACESTART_FREQP) || g_MtSpeed.FreqRef < IQ(TRACESTART_FREQN))
            {
                g_MtStart.Boot.BootTime ++;
            }
            else if(g_MtStart.Boot.BootTime > 0)
            {
                g_MtStart.Boot.BootTime --;
            }
		}       
		else 	
		{
				u16Timer_Start = 0;
				if(g_MtSpeed.FreqRef > IQ(TRACESTART_FREQP))
				{
						SYS_ExecEvent(ACT_CLOSE);   
						InitPID();                       
				}
				else  if(g_MtSpeed.FreqRef < IQ(TRACESTART_FREQN))
				{   
                    if(g_MtSpeed.FreqRef > IQ(-0.05))
                        g_MtSpeed.FreqRef = IQ(-0.05);
					SYS_ExecEvent(ACT_OPEN); 
				}
				else
				{
					SYS_ExecEvent(ACT_BOOT);   
					InitPID();                     
				}
					
				
		}					
}

