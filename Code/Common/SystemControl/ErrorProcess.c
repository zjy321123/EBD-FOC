/**
  ******************************************************************************
  * @file    errorprocess.c
  * @author  MT
  * @brief   This file provides  error code and protect
	*           Q data is24 when 32bits,Q data is 14 when 16 bits.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"

/*-----------------------------------------------------------------------------*/
/* define varibles */
e_ctrl xdata g_ErrCtrl;
s_error xdata g_SysError;                     /* define system error varibles */

static void Error2Indoor(void);
//--------------------------------------
// modul function definition
//--------------------------------------

/*=============================================================================
Function Name: 	InitErrorProcess ( in initial )   
Description:	error data initial

Input:      
Return:		  

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/09/20 shawn    Just build the function					
=============================================================================*/

void    InitErrorProcess(void)
{
    g_ErrCtrl.u8ErrorControlEn = SH_DISABLE;
    g_ErrCtrl.u8ErrorCode = emErrorNone;
	g_SysError.dd = g_SysError.dd & 0x00000000;
    CLR_WDT();
}

/*=============================================================================
Function Name: 	TM_ErrorCtrl ( in 1ms )   
Description:	Error timers counting

Input:      
Return:		  

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/09/20 shawn    Just build the function					
=============================================================================*/
void TM_ErrorCtrl(void)
{
    g_ErrCtrl.iuCnt ++;
    g_ErrCtrl.ivCnt ++;
    g_ErrCtrl.iwCnt ++;
    g_ErrCtrl.VdcOvCnt ++;
    g_ErrCtrl.VdcUnCnt ++;
    g_ErrCtrl.VacOvCnt ++;
    g_ErrCtrl.VacUnCnt ++;
    g_ErrCtrl.IacCnt ++;
    g_ErrCtrl.VacStopCnt ++;
    g_ErrCtrl.EstCnt ++;
    g_ErrCtrl.wrCnt ++;
    g_ErrCtrl.iqZeroCnt ++;
    g_ErrCtrl.CloseLoopTimer ++;
    g_ErrCtrl.OneSecondTimer ++;
	
    TM_OutputPhaseCheck();
}

/*=============================================================================
Function Name: 	MLP_ErrorCtrl ( in main loop )   
Description:	Error detection
							Detect current/voltage/speed/control etc...
Input:      
Return:		  

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/09/20 shawn    Just build the function					
=============================================================================*/
#define ErrCtrl_ixMax_VAL  IQ(CM_OVER_CURRENT) //robin: codesize
#define ErrCtrl_ixTime_VAL CM_OC_DETECT_TIME
//#define ErrCtrl_ixMax_VAL  g_ErrCtrl.ixMax
//#define ErrCtrl_ixTime_VAL g_ErrCtrl.ixTime

void MLP_ErrorCtrl(void)
{
    _iq TempReg;
    char iTmp;

            /* iu over detection  */		
			TempReg = g_MtCur.Iu[0];
			if ((TempReg > ErrCtrl_ixMax_VAL) || (TempReg < (- ErrCtrl_ixMax_VAL)))
			{
					g_ErrCtrl.iuLpCnt ++;
#if ErrCtrl_ixTime_VAL                
					if (ErrCtrl_ixTime_VAL && g_ErrCtrl.iuCnt >= ErrCtrl_ixTime_VAL && g_ErrCtrl.iuLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR02);
							
							g_ErrCtrl.iuCnt = 0;
							g_ErrCtrl.iuLpCnt = 0;
					}
					else 
#endif                
                   if (g_ErrCtrl.iuLpCnt > 65500)
					{
							g_ErrCtrl.iuLpCnt = 65500;	
					}
  					
			}
			else
			{
					g_ErrCtrl.iuCnt = 0;
					g_ErrCtrl.iuLpCnt = 0;
			}
			
			/* iv over detection  */			
			TempReg = g_MtCur.Iu[1];
			if ((TempReg > ErrCtrl_ixMax_VAL) || (TempReg < (- ErrCtrl_ixMax_VAL)))
			{
					g_ErrCtrl.ivLpCnt ++;
                
#if ErrCtrl_ixTime_VAL                
					if (ErrCtrl_ixTime_VAL && g_ErrCtrl.ivCnt >= ErrCtrl_ixTime_VAL && g_ErrCtrl.ivLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR03);
							
							g_ErrCtrl.ivCnt = 0;
							g_ErrCtrl.ivLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.ivLpCnt > 65500)
					{
							g_ErrCtrl.ivLpCnt = 65500;	
					}
			}
			else
			{
					g_ErrCtrl.ivCnt = 0;
					g_ErrCtrl.ivLpCnt = 0;
			}
			
			/* iw over detection  */
			
			TempReg = g_MtCur.Iu[2];
			if ((TempReg > ErrCtrl_ixMax_VAL) || (TempReg < (- ErrCtrl_ixMax_VAL)))
			{
					g_ErrCtrl.iwLpCnt ++;
#if  ErrCtrl_ixTime_VAL               
					if (ErrCtrl_ixTime_VAL && g_ErrCtrl.iwCnt >= ErrCtrl_ixTime_VAL && g_ErrCtrl.iwLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR04);
							
							g_ErrCtrl.iwCnt = 0;
							g_ErrCtrl.iwLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.iwLpCnt > 65500)
					{
							g_ErrCtrl.iwLpCnt = 65500;	
					}
			}
			else
			{
					g_ErrCtrl.iwCnt = 0;
					g_ErrCtrl.iwLpCnt = 0;
			}         
			
			/* DC bus overvoltage detection  */
			
			if (g_DriverADC.Vdc > IQ(DC_BUS_OVER_VOLTAGE)) //robin:codesiz
			{
					g_ErrCtrl.VdcOvLpCnt ++;
#if DC_OV_DETECT_TIME                
					if (DC_OV_DETECT_TIME && g_ErrCtrl.VdcOvCnt >= DC_OV_DETECT_TIME && g_ErrCtrl.VdcOvLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR05);
							
							g_ErrCtrl.VdcOvCnt = 0;
							g_ErrCtrl.VdcOvLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.VdcOvLpCnt > 65500)
					{
							g_ErrCtrl.VdcOvLpCnt = 65500;
					}
			}
			else
			{
					g_ErrCtrl.VdcOvCnt = 0;
					g_ErrCtrl.VdcOvLpCnt = 0;
			}
			
			/* DC bus undervoltage detection  */			
			if (g_DriverADC.Vdc < IQ(DC_BUS_UNDER_VOLTAGE))
			{
					g_ErrCtrl.VdcUnLpCnt ++;
#if DC_UV_DETECT_TIME                
//					if (DC_UV_DETECT_TIME && g_ErrCtrl.VdcUnCnt >= DC_UV_DETECT_TIME && g_ErrCtrl.VdcUnLpCnt > ERR_DETECT_MLP_TIME)
					if ( g_ErrCtrl.VdcUnCnt >= DC_UV_DETECT_TIME && g_ErrCtrl.VdcUnLpCnt > ERR_DETECT_MLP_TIME)
					{
 							SYS_ExecErrEvent(ACT_ERR06);
							
							g_ErrCtrl.VdcUnCnt = 0;
							g_ErrCtrl.VdcUnLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.VdcUnLpCnt > 65500)
					{
							g_ErrCtrl.VdcUnLpCnt = 65500;
					}
			}
			else
			{
					g_ErrCtrl.VdcUnCnt = 0;
					g_ErrCtrl.VdcUnLpCnt = 0;
			}
			
	   	    /* AC bus overvoltage detection  */
			TempReg = g_DriverADC.Vac;
			if ((TempReg > IQ(AC_BUS_OVER_VOLTAGE) || (TempReg < (- IQ(AC_BUS_OVER_VOLTAGE)))))
			{
					g_ErrCtrl.VacOvLpCnt ++;
#if AC_OV_DETECT_TIME                
//					if (AC_OV_DETECT_TIME && g_ErrCtrl.VacOvCnt >= AC_OV_DETECT_TIME && g_ErrCtrl.VacOvLpCnt > ERR_DETECT_MLP_TIME)
					if ( g_ErrCtrl.VacOvCnt >= AC_OV_DETECT_TIME && g_ErrCtrl.VacOvLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR13);
							
							g_ErrCtrl.VacOvCnt = 0;
							g_ErrCtrl.VacOvLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.VacOvLpCnt > 65500)
					{
							g_ErrCtrl.VacOvLpCnt = 65500;
					}
			}
			else
			{
					g_ErrCtrl.VacOvCnt = 0;
					g_ErrCtrl.VacOvLpCnt = 0;
			}
	 
            /* AC bus undervoltage detection  */
			if (TempReg < IQ(AC_BUS_UNDER_VOLTAGE))
			{
					g_ErrCtrl.VacUnLpCnt ++;
#if  AC_UV_DETECT_TIME               
//					if (AC_UV_DETECT_TIME && g_ErrCtrl.VacUnCnt >= AC_UV_DETECT_TIME && g_ErrCtrl.VacUnLpCnt > ERR_DETECT_MLP_TIME)                
					if (g_ErrCtrl.VacUnCnt >= AC_UV_DETECT_TIME && g_ErrCtrl.VacUnLpCnt > ERR_DETECT_MLP_TIME)                
					{
//							SYS_ExecErrEvent(ACT_ERR14);
							
							g_ErrCtrl.VacUnCnt = 0;
							g_ErrCtrl.VacUnLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.VacUnLpCnt > 65500)
					{
						g_ErrCtrl.VacUnLpCnt = 65500;
					}
			}
			else
			{
					g_ErrCtrl.VacUnCnt = 0;
					g_ErrCtrl.VacUnLpCnt = 0;
			}
	    

			/* AC bus over current detection  */
			TempReg = g_DriverADC.Iac;
			if (TempReg >IQ(AC_BUS_OVER_CURRENT))
			{
					g_ErrCtrl.IacLpCnt ++;
#if AC_OC_DETECT_TIME                     
//					if (AC_OC_DETECT_TIME && g_ErrCtrl.IacCnt >= AC_OC_DETECT_TIME && g_ErrCtrl.IacLpCnt > ERR_DETECT_MLP_TIME)
					if ( g_ErrCtrl.IacCnt >= AC_OC_DETECT_TIME && g_ErrCtrl.IacLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR12);
							
							g_ErrCtrl.IacCnt = 0;
							g_ErrCtrl.IacLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.IacLpCnt > 65500)
					{
							g_ErrCtrl.IacLpCnt = 65500;
					}
			}
			else
			{
					g_ErrCtrl.IacCnt = 0;
					g_ErrCtrl.IacLpCnt = 0;
			}
			
			/* AC bus stop voltage (AC power off) detection  */
			TempReg = g_DriverADC.Vac;
			if (TempReg > (-IQ(AC_BUS_STOP_VOLTAGE)) && (TempReg < IQ(AC_BUS_STOP_VOLTAGE)))
			{
					g_ErrCtrl.VacStopLpCnt ++;
#if AC_STOP_DETECT_TIME                
//					if (AC_STOP_DETECT_TIME && g_ErrCtrl.VacStopCnt >= AC_STOP_DETECT_TIME && g_ErrCtrl.VacStopLpCnt > ERR_DETECT_MLP_TIME)
					if (g_ErrCtrl.VacStopCnt >= AC_STOP_DETECT_TIME && g_ErrCtrl.VacStopLpCnt > ERR_DETECT_MLP_TIME)
					{
							SYS_ExecErrEvent(ACT_ERR17);
							
							g_ErrCtrl.VacStopCnt = 0;
							g_ErrCtrl.VacStopLpCnt = 0;
					}
					else 
#endif                
                    if (g_ErrCtrl.VacStopLpCnt > 65500)
					{
							g_ErrCtrl.VacStopLpCnt = 65500;         	
					}
			}
			else
			{
					g_ErrCtrl.VacStopCnt = 0;
					g_ErrCtrl.VacStopLpCnt = 0;
			}
			
			/* extimation speed error  detection  */	 
			if (SystemMode == MODE_CLOSE_LOOP)
			{
					if(g_ErrCtrl.CloseLoopTimer > 65500)		//1000 1s
					{
						g_ErrCtrl.CloseLoopTimer = 65500;
					}
					if (g_MtSpeed.FreqEstSteady <= IQ(EST_SPEED_ERR_MIN))
					{
                        #if EST_SPEED_ERR_DETECT_TIME
							if (EST_SPEED_ERR_DETECT_TIME && g_ErrCtrl.EstCnt >= EST_SPEED_ERR_DETECT_TIME)
							{
									SYS_ExecErrEvent(ACT_ERR08);									
									g_ErrCtrl.EstCnt = 0;
							}
                        #endif
					}
					else
					{
							g_ErrCtrl.EstCnt = 0;
					}
					
					/* control speed error detection  */
					
					TempReg = g_MtSpeed.EstError;
					if (TempReg < 0)
					{
						TempReg = -TempReg;
					}
					
					if (TempReg >= IQmpy1(IQ(SPEED_ERR_MAX),g_stPIDSpeed.Ref) && TempReg >= IQ(0.02) && g_ErrCtrl.CloseLoopTimer > 2000)
					{
                        #if SPEED_ERR_DETECT_TIME
							if (SPEED_ERR_DETECT_TIME && g_ErrCtrl.wrCnt >= SPEED_ERR_DETECT_TIME)
							{
									SYS_ExecErrEvent(ACT_ERR07);					
									g_ErrCtrl.wrCnt = 0;
							}
                        #endif
					}
					else
					{
							g_ErrCtrl.wrCnt = 0;
					}
						 

					/* start up failed or iq control error detection  */
					TempReg = g_stPIDIq.Ref;
					if (TempReg == 0)
					{
                        #if IQ_0_ERR_DETECT_TIME
							if (IQ_0_ERR_DETECT_TIME && g_ErrCtrl.iqZeroCnt >= IQ_0_ERR_DETECT_TIME)
							{
									SYS_ExecErrEvent(ACT_ERR10);								
									g_ErrCtrl.iqZeroCnt = 0;
							}
                        #endif
					}
					else
					{
							g_ErrCtrl.iqZeroCnt = 0;
					}
			}
			else
			{
					g_ErrCtrl.EstCnt = 0;
					g_ErrCtrl.wrCnt = 0;
					g_ErrCtrl.iqZeroCnt = 0;
				  g_ErrCtrl.CloseLoopTimer = 0;
			}
			
			if(HasFltFlag())  //FLT flag
			{
				g_ErrCtrl.bIPMFoError = 1;
				ClrFltcon();				
			}
			
			if (g_ErrCtrl.bIPMFoError){
				SYS_ExecErrEvent(ACT_ERR00);
			}
		
		if(g_HallRun.HallError == 1 || g_HallStudy.bHallError == 1 || g_HallStudy.bHallStudyFail == 1)
		{
			SYS_ExecErrEvent(ACT_ERR07);
		}
		if (g_SysError.dd)
		{
                if((g_ErrCtrl.u8FanResetCount <= ERROR_RESETCOUNT) /*&& (g_ErrCtrl.bIPMFoError==0)*/ && (g_DriverADC.Vdc > IQ(DC_BUS_UNDER_VOLTAGE)+IQ(0.2)))
                {
                    if(g_ErrCtrl.u8ErrorResetEnable == 0)
                    {
                        if(g_ErrCtrl.bIPMFoError==1)
                        {
                            g_ErrCtrl.u8FanResetCount+=2;
                        }
                        else
                        {
                            g_ErrCtrl.u8FanResetCount++;
                        }
                        g_ErrCtrl.u8ErrorResetEnable = 1;
                    }
                }
            for(iTmp = 0; iTmp < 32; iTmp++)
			{
				if((g_SysError.dd >> iTmp) & 1)
				{
					break;
				}
			}
            g_ErrCtrl.u8ErrorCode = (uint8)iTmp + 1;
    }
    else      					
	//if (g_SysError.dd == 0x0)
	{
			g_ErrCtrl.u8ErrorCode = emErrorNone;
	}
	
	Error2Indoor();
}

static void Error2Indoor()
{
	g_ErrCtrl.u8ErrorCodeIndoor = 1;

	if(g_ErrCtrl.u8ErrorCode == emErrorIPMEdge || g_ErrCtrl.u8ErrorCode == emErrorIPMLevel)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 2;
	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorIuOver || g_ErrCtrl.u8ErrorCode == emErrorIvOver || g_ErrCtrl.u8ErrorCode == emErrorIwOver)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 3;
	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorIPMOt)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 4;
	}
//	else if(g_ErrCtrl.u8ErrorCode == emErrorMotorIRms)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 5;
//	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorVdcUnder)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 6;
	} 
	else if(g_ErrCtrl.u8ErrorCode == emErrorVdcOver)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 7;
	} 
	else if(g_ErrCtrl.u8ErrorCode == emErrorCOMM)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 8;
	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorIphaseOffset)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 9;
	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorVdcUnder)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 10;
	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorFan)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 11;
	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorFlash)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 12;
	}		
	else if(g_ErrCtrl.u8ErrorCode == emErrorStepLoss || g_ErrCtrl.u8ErrorCode == emErrorSpeedOver)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 13;
	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorFanOC)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 14;
	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorIACOver)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 15;
	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorIacOffset)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 16;
	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorPFCFo)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 17;
	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorStartFail)  	
	{
		if(g_ErrCtrl.CloseLoopTimer > 5000)
		{
		 g_ErrCtrl.u8ErrorCodeIndoor = 13;
		}
		else
		{
		 g_ErrCtrl.u8ErrorCodeIndoor = 18;
		}
	}	
//	else if(g_ErrCtrl.u8ErrorCode == emErrorIacRms)  	
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 19;
//	}	
	else if(g_ErrCtrl.u8ErrorCode == emErrorVACOver || g_ErrCtrl.u8ErrorCode == emErrorVACUnder|| g_ErrCtrl.u8ErrorCode == emErrorVACStop)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 20;
	}
	else if(g_ErrCtrl.u8ErrorCode == emErrorPhaseLose)
	{
		 g_ErrCtrl.u8ErrorCodeIndoor = 21;
	}	
	
//	if((g_SysError.dd& 0x3) ||g_ErrCtrl.u16IPMFoResetCount >= ERROR_RESETCOUNT)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 2;
//	}
//	else if(g_SysError.dd & (IuOver_ERROR|IvOver_ERROR|IwOver_ERROR))
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 3;
//	}	
//	else if(g_ErrCtrl.u8ErrorCode == emErrorIPMOt)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 4;
//	}
//	else if(g_stProtect.u8OverMotorCurFlag)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 5;
//	}
//	else if(g_SysError.dd & VdcUnder_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 6;
//	} 
//	else if(g_SysError.dd & VdcOver_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 7;
//	} 
//	else if(g_ErrCtrl.u8ErrorCode == emErrorCOMM)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 8;
//	}	
//	else if(g_SysError.dd & IphaseOffset_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 9;
//	}
//	else if(g_SysError.dd & VdcUnder_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 10;
//	}	
//	else if(g_SysError.dd & FANOC_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 11;
//	}	
//	else if(g_stProtect.u8E2Error)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 12;
//	}		
//	else if(g_SysError.dd & (StepLoss_ERROR|SpeedOver_ERROR))
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 13;
//	}
//	else if(g_SysError.dd & FAN_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 14;
//	}	
//	else if(g_SysError.dd & IACOver_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 15;
//	}	
//	else if(g_SysError.dd & IacOffset_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 16;
//	}
//	else if(g_SysError.dd & PFCFo_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 17;
//	}
//	else if(g_SysError.dd & StartFail_ERROR)  	
//	{
//		if(g_ErrCtrl.CloseLoopTimer > 5000)
//		{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 13;
//		}
//		else
//		{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 18;
//		}
//	}	
//	else if(g_stProtect.u8OverCurFlag)  	
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 19;
//	}	
//	else if(g_SysError.dd & (VACOver_ERROR|VACUnder_ERROR|VACStop_ERROR|VACJump_ERROR))
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 20;
//	}
//	else if(g_SysError.dd & PhaseLose_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 21;
//	}	
//	else if(g_SysError.dd & FANOC_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 23;
//	}	
//	else if(g_SysError.dd & FAN_ERROR)
//	{
//		 g_ErrCtrl.u8ErrorCodeIndoor = 24;
//	}
	g_ErrCtrl.u8ErrorCodeIndoor = g_ErrCtrl.u8ErrorCodeIndoor-1;
//	if((g_ErrCtrl.u8ErrorCodeIndoor != g_ErrCtrl.u8ErrorCodeIndoor_bak) && g_ErrCtrl.u8ErrorCodeIndoor_bak == 0)
	{
		g_ErrCtrl.u8ErrorCodeIndoor_bak = g_ErrCtrl.u8ErrorCodeIndoor;
	}

}

/*=============================================================================
Function Name: 	TM_OutputPhaseCheck ( in 2ms loop )   
Description:	output phase lack detection

Input:      
Return:		  

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void TM_OutputPhaseCheck(void)
{
    uint16  u16IuAvg, u16IvAvg, u16IwAvg, u16Imax, u16Imin;
    static uint8 xdata u8ITotalCnt = 0;
    static uint8  xdata u8OutputPhaseCnt = 0;
    static uint32 xdata g_u32IuTotal = 0,g_u32IvTotal = 0,g_u32IwTotal = 0;

    if(((SystemMode > MODE_CHARGE) && (SystemMode <= MODE_CLOSE_LOOP))) 
    {
        u16IuAvg = (uint16)Qabs(g_MtCur.Iu[0]);
        u16IvAvg = (uint16)Qabs(g_MtCur.Iu[1]);
        u16IwAvg = (uint16)Qabs(g_MtCur.Iu[2]);
        u8ITotalCnt++;
        if(u8ITotalCnt < PHASELACK_TIME)         //32ms per period
        {
            g_u32IuTotal += u16IuAvg;  
            g_u32IvTotal += u16IvAvg;
            g_u32IwTotal += u16IwAvg; 
        }
        else
        {
            u8ITotalCnt = 0;
            u16IuAvg = (uint16)(g_u32IuTotal >> PHASELACK_COUNT_N); 
            u16IvAvg = (uint16)(g_u32IvTotal >> PHASELACK_COUNT_N);
            u16IwAvg = (uint16)(g_u32IwTotal >> PHASELACK_COUNT_N);  
            
            if(u16IuAvg > u16IvAvg)
            {
                u16Imax = u16IuAvg;
                u16Imin = u16IvAvg; 
                if(u16IvAvg > u16IwAvg)  
                {
                    u16Imin = u16IwAvg;                     
                }
                else if(u16IwAvg > u16IuAvg)  
                {
                    u16Imax = u16IwAvg;                  
                }
            }
            else
            {
                 u16Imax = u16IvAvg;
                 u16Imin = u16IuAvg; 
                 if(u16IuAvg > u16IwAvg)  
                 {
                     u16Imin = u16IwAvg;                     
                 }
                 else if(u16IwAvg > u16IvAvg)  
                 {
                     u16Imax = u16IwAvg;                  
                 }
            } 
            
//             if(u16Imin != 0 && u16Imax > 10)
//                 g_u32IuTotal = u16Imax / u16Imin;
//             else 
//                 g_u32IuTotal = 100;
             
             if(u16Imin != 0 && u16Imax > 10)
                 u16IuAvg = u16Imax / u16Imin;
             else 
                 u16IuAvg = 100;
        

//            if(g_u32IuTotal > PHASELACK_DIFF)
            if(u16IuAvg > PHASELACK_DIFF)
            {
                u8OutputPhaseCnt++;
                if(PHASELACK_ERROR_COUNT && u8OutputPhaseCnt > PHASELACK_ERROR_COUNT) 
                {
                    SYS_ExecErrEvent(ACT_ERR10);		
                    u8OutputPhaseCnt = 0; 
                }  
            }
            else
            {
                u8OutputPhaseCnt = 0;
            } 
            
            g_u32IuTotal = 0;
            g_u32IvTotal = 0;
            g_u32IwTotal = 0;            
                  
        }
    } 
    else
    {
        g_u32IuTotal = 0;
        g_u32IvTotal = 0;
        g_u32IwTotal = 0;

        u8ITotalCnt = 0;
        u8OutputPhaseCnt = 0;
    }
} 
