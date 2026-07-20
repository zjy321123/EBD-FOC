/**
  ******************************************************************************
  * @file    TimeProcess.c
  * @author  MT
  * @brief   This file provides 2ms 10ms timer scale.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"


//--------------------------------------
// function definition
//--------------------------------------
/*=============================================================================
Function Name: 	TimeProcess ( in main loop)   
Description:	  T3 time scale

Input:      
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/

void    TimeProcess(void)
{
static  uint8  u8Cnt10ms;
static  uint8  u8Cnt500ms;
 
		
		SYS_ModeCtrl();
		TM_ErrorCtrl();                      
		/* Vdq control for system */
		TM_VdqSysCtrl();		    
		/* speed control */
		TM_SpeedPI();												/* speed PI control */	
    #if FLUXWEAKENABLE
		TM_FluxWeaken();
    #endif
//         TM_SpeedFdbPulse();
	
	
	//V1.7更新：Ke和Online单列
		#if CFG_KE_ENABLE
		if((g_stMpiState==STATE_MPI_FLUX)&&(SystemCMD==emCommenRun))
		{
			Mpi_Flux_Ident();	
		}		
		#endif
		#if CFG_ONLINE_ENABLE
		if((g_stMpiState==STATE_MPI_ONLINE)&&(SystemCMD==emCommenRun))
		{
			Mpi_Online_Ident();	
		}		
		#endif
							
		u8Cnt10ms++;
		switch (u8Cnt10ms){										//10ms分时执行
				case 1:{
						TM_DataUpdate();
						break;
				}case 2:{
                        TM_FanDataUpdate();
// 						TM_SpeedFdbPulse();
						TM_SpeedUpdate();
						break;
				}case 3:{
						TM_idqLPF();
						TM_idCombine();	
						TM_idqRatioCtrl();
						break;
				}case 4:{		
						TM_VdcLPF();                        /* DC voltage LPF */
						break;								
				}default:{													//10ms		
						TM_OverLoadCtrl();
						u8Cnt10ms = 0;	
                        if(g_FanControl.StartUpTimer)
                        {
                            g_FanControl.StartUpTimer--;
                        }
						u8Cnt500ms++;
						if (u8Cnt500ms >= 2){
//                                 TM_SpeedFdbPulse();         //20ms
								u8Cnt500ms = 0;
						}
						break;
				}
		}

}

