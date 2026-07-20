/**
  ******************************************************************************
  * @file    torquecompensation.c
  * @author  MT
  * @brief   This file provides  torque compensation and auto search
	*           Q data is24 when 32bits,Q data is 14 when 16 bits.
  *
  ******************************************************************************
 **/
 /**
  ******************************************************************************
  * @file    Torquecomp.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    17/07/20
  * @brief   转矩补偿处理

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


torque_comp_t g_MtTq;

uint8_t MAC_State;

uint16_t u8Cnt_T1Check;
uint16_t u8Cnt_T2Check;
uint16_t u8Cnt_T3Check;
uint16_t TQ_SeqCtrl = 0;

/*====================================================================================================*/
static uint16_t TQ_GetThreshold(void);
static uint16_t TQ_GetVolume(_iq );
static void TQ_init(void);
static uint8_t AngleErrorCalc(void);
static void TorqueOutput(void);
/**
*@brief 转矩补偿表：根据机械频率补偿转矩电流百分比
*/

uint8_t const  TqCompTable[TQ_SEG_MAX][2] =
{
/* Seg    MecFreq   Volume % */
/* 0  */{   3,  109  },
/* 1  */{   4,  109  },
/* 2  */{   5,  109  },
/* 3  */{   6,  109  },
/* 4  */{   7,  109  },
/* 5  */{   8,  109  },
/* 6  */{   9,  109  },
/* 7  */{  10,  109  },
/* 8  */{  11,  107  },
/* 9  */{  12,  107  },
/* 10 */{  13,  107  },
/* 11 */{  14,  107  },
/* 12 */{  15,  107  },
/* 13 */{  16,   95  },
/* 14 */{  17,   85  },
/* 15 */{  18,   75  },
/* 16 */{  19,   68  },
/* 17 */{  20,   65  },
/* 18 */{  21,   65  },
/* 19 */{  22,   60  },
/* 20 */{  23,   59  },
/* 21 */{  24,   58  },
/* 22 */{  25,   56  },
/* 23 */{  26,   55  },
/* 24 */{  27,   55  },
/* 25 */{  28,   50  },
/* 26 */{  29,   50  },
/* 27 */{  30,   50  },
/* 28 */{  31,   50  },
/* 29 */{  32,   50  },
/* 30 */{  33,   50  },
/* 31 */{  34,   45  },
/* 32 */{  35,   45  },
/* 33 */{  36,   40  },
/* 34 */{  37,   35  },
/* 35 */{  38,   30  },
/* 36 */{  39,   25  },
/* 37 */{  40,   20  },
/* 38 */{  41,   15  },
/* 39 */{  42,   10  },
/* 40 */{  43,    0  },
/* 41 */{  44,    0  },
/* 42 */{  45,    0  },
/* 43 */{  46,    0  },
/* 44 */{  47,    0  },
/* 45 */{  48,    0  }
};

/**
  * @brief  转矩补偿初始化
  * @param
  * @param

  * @retval None
  */
static void TQ_init()
{
    /* torque compensation */    
    g_MtTq.FreqThdUpdate = FALSE;
	
    g_MtTq.VolumeSet = TQ_COMP_VOLUME;
    g_MtTq.AngleSet = TQ_COMP_ANGLE;
    g_MtTq.iqInc = IQ(TQ_COMP_IQ_INC);
    g_MtTq.iqDec = IQ(TQ_COMP_IQ_DEC);
    g_MtTq.tCount = 0;
    g_MtTq.CycleT[0] = 0;
    g_MtTq.CycleT[1] = 0;
    g_MtTq.CycleT[2] = 0;
    
    u8Cnt_T1Check = 0;
    u8Cnt_T2Check = 0;
    u8Cnt_T3Check = 0;
    
    g_MtTq.u8MecT1 = 0;
    g_MtTq.WrCurrent = 0; 	
}	

/*=====================================================================================================
Function Name: 		TM_TorqueCompensate ( in 1ms interrupt) 
Description:	Torque compensation control 

Input:          
Return:	g_MtTq.iq(Q24 or Q14 final IQ comp value norminal value)	 g_MtTq.ThetaOut(angle set Q24 or Q14 -1 --- 1) 							

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function																						
=====================================================================================================*/
/**
  * @brief  转矩补偿控制主函数
  * @param
  * @param

  * @retval None
  */
void TM_TorqueCompensate(void)
{
    _iq TempReg;
    
    switch (g_MtTq.u8State)
    {
    	case TQ_CTRL_OUTPUT:
        
    	    /* modify iq for the iq compensator */
    	
    	    TempReg = MLIB_gAdd(g_MtTq.iq, g_MtTq.iqMax, g_MtTq.iqInc, g_MtTq.iqDec);
    	
    	    g_MtTq.iq =	TempReg;
    	
    	    /* set  theta for the theta compensator start */
    	    g_MtTq.ThetaOut = g_MtTq.ThetaSet;           
   		
          break;
        case TQ_CTRL_QUIT:
        
            /* decrease iq for the iq compensator stop */
            TempReg = g_MtTq.iq;
       
            if (TempReg > 0)
            {
                TempReg -= g_MtTq.iqDec;
            }
        	
            if (TempReg < 0)
            {
                /* torque control turn off */
                TempReg = 0;
            }
               
            g_MtTq.iq = TempReg;
            
            break;
        default:
   
            g_MtTq.iq = 0;
            g_MtTq.iqOut = 0;
            g_MtTq.ThetaOut = 0;         
            break;
    }
}	

/*=====================================================================================================
Function Name: 		MLP_TorqueDataUpdate ( in main routine)  
Description:	Torque compensation control 

Input:  g_Speed.WrRef(norminal value Q24 or Q14,rad)       
Return:	g_MtTq.iqMax(Q24 or Q14 norminal value)	 	g_MtTq.ThetaSet(Q24 or Q14 -1  -- 1)   						

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function																						
=====================================================================================================*/
/**
  * @brief  
  * @param
  * @param

  * @retval None
  */
void MLP_TorqueDataUpdate(void)
{
    _iq TempReg;
    
    switch (TQ_SeqCtrl)
    {
    	case 0:
        
			/* get speed threshold for torque compensation entry/exit */
			if (g_MtTq.FreqThdUpdate == FALSE)
			{
					/* get speed threshold for torque compensation entry/exit */
					TempReg =  TQ_GetThreshold();
				 
					/* real mec hz to nor rad, Q24 or Q14*/
					g_MtTq.WrThreshold = IQmpy(IQ(TempReg),g_MotorScale.Wr_R2N);			
					
					g_MtTq.FreqThdUpdate = TRUE;
			}
            
            /* get the torque compensation volume from torque table */
			TempReg = IQmpy(g_Speed.WrRef,IQ(1/6.2832));
            g_MtTq.VolumeSet = TQ_GetVolume(TempReg);            
            TempReg = IQ(g_MtTq.VolumeSet);
				
            TempReg = IQmpy(TempReg, IQ(0.01));
            
						/*scale value IqFedSteady*/
            TempReg = IQmpy(TempReg, g_CurFed.IqFedSteady);
            if (TempReg > g_CurRef.IqMax)
            {
               TempReg = g_CurRef.IqMax;
            }
            g_MtTq.iqMax = TempReg;
            
            TQ_SeqCtrl ++;
            
            break;
        default:
        
        	/* get the compensation angle */
        	/* Angle (degree) convert to normalization angle: (0 ~ 3600) --> (-1.000 ~ +1.000) */
        	if (g_MtTq.AngleSet > TQ_ANGLE_MAX)
        	{
        		g_MtTq.AngleSet -= TQ_ANGLE_MAX;
        	}
        	
        	if (g_MtTq.AngleSet <= TQ_ANGLE_MAX)
        	{
        	    TempReg = g_MtTq.AngleSet << 2;       	    
        	    
        	    TempReg = IQ2mpy(TempReg, IQ(0.0005555));
        	    if (TempReg > IQ(1.0))
        	    {
        	        TempReg -= IQ(2.0);	
        	    }
        	    g_MtTq.ThetaSet = TempReg;
        	}
            
        	TQ_SeqCtrl = 0;
            
        	break;
    }    
   
}

/**
  * @brief  角度误差计算
  * @param
  * @param

  * @retval None
  */
static uint8_t AngleErrorCalc(void)
{
    unsigned char MecTn = 0;
    static uint16_t TcycleCnt = 0;
    signed int tDelta[3];
    
    g_MtTq.tCount ++;
    
    if (g_Theta.ThetaRef < 0 && g_Theta.ThetaLast >= 0)
    {
        /* get the counter  for semicylce time */   
				g_MtTq.CycleT[TcycleCnt] = g_MtTq.tCount; 
				TcycleCnt++;
				g_MtTq.tCount = 1;
				if(TcycleCnt >= g_MotorBody.u8PF)
				{
						TcycleCnt = 0;
						/* check angle error in a mechanical cycle */
						if (g_Speed.WrRef == g_MtTq.WrCurrent)
						{
								if(g_MtTq.CycleT[0] > 10 && g_MtTq.CycleT[1] > 10 && (g_MotorBody.u8PF == 2 || (g_MotorBody.u8PF ==3 && g_MtTq.CycleT[2] > 10)))
								{
										tDelta[0] = g_MtTq.CycleT[0] - g_MtTq.CycleT[1];
										tDelta[1] = g_MtTq.CycleT[1] - g_MtTq.CycleT[2];
										tDelta[2] = g_MtTq.CycleT[0] - g_MtTq.CycleT[2];
										if (tDelta[0] > VR_ENTER_ANGLE_ERROR && tDelta[2] > VR_ENTER_ANGLE_ERROR) 
										{   
												u8Cnt_T2Check = 0;
												u8Cnt_T3Check = 0;
												u8Cnt_T1Check ++;
												if (u8Cnt_T1Check > ANGLE_CHECK_TIMES)
												{
														u8Cnt_T1Check = 0;
														MecTn = 1;
												}
										}
										else if(tDelta[1] > VR_ENTER_ANGLE_ERROR && tDelta[0] < -VR_ENTER_ANGLE_ERROR)
										{   
												u8Cnt_T1Check = 0;
												u8Cnt_T3Check = 0;
												u8Cnt_T2Check ++;
												if (u8Cnt_T2Check > ANGLE_CHECK_TIMES)
												{
														u8Cnt_T2Check = 0;
														MecTn = 2;
												}
										}
										else if(tDelta[1] < -VR_ENTER_ANGLE_ERROR && tDelta[2] < -VR_ENTER_ANGLE_ERROR)
										{   
												u8Cnt_T1Check = 0;
												u8Cnt_T2Check = 0;
												u8Cnt_T3Check ++;
												if (u8Cnt_T3Check > ANGLE_CHECK_TIMES)
												{
														u8Cnt_T3Check = 0;
														MecTn = 3;
												}
										}	            
								}		
						}		
					/* save current speed */
						g_MtTq.WrCurrent = g_Speed.WrRef;
				}  	                    

    }
    
    return(MecTn);
}

/*=============================================================================
Function Name: 	TorqueOutput ( in PWM interrupt )   
Description:	Calculate the iq output of torque compensation  

Input:     g_MtTq.ThetaOut(Q24 or Q14 -1---1), g_MtTq.ThetaMec(Q24 or Q14 -1---1), g_MtTq.iq(Q24 or Q14 norminal value)       
Return:		 g_MtTq.iqOut(Q24 or Q14 norminal value) 										

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function																																		
=============================================================================*/
/**
  * @brief  转矩补偿输出转矩计算
  * @param
  * @param

  * @retval None
  */
static void TorqueOutput(void)
{
    _iq TempReg;
	  TRIG_TypeDef IQTtigTemp;

    /* compensation torque (iq) output */ 
    
    /* get the compensation theta */  

    /* mec angel start from negtive torque */ 
    TempReg = g_MtTq.ThetaMec + IQ(1);
	
    /* angel compenstion from vibration sensor data*/ 
    g_MtTq.ThetaRef = TempReg + g_MtTq.ThetaOut;
    
    if (g_MtTq.u8Valid == TRUE)
    {
        /* calculate iq output */ 
				IQTtigTemp = IQsincos(g_MtTq.ThetaRef);	//theta Q24
        /* calculate iq output */ 
        g_MtTq.iqOut =  IQmpy(g_MtTq.iq, IQTtigTemp.Sin);
//        g_MtTq.iqOut =  IQmpy(g_MtTq.iq, IQsin(g_MtTq.ThetaRef));
    }
    else
    {
        g_MtTq.iqOut = 0;
    }

}    
 /*=============================================================================
Function Name: 	PWM_TorqueCompensate ( in PWM interrupt)   
Description:	Calculate the vq output of torque compensation   

Input:     g_Speed.WrRef(norminal value Q24 or Q14,rad),g_MotorBody.u8PF(uint8_t) ,g_MtTq.WrThreshold(norminal value Q24 or Q14,rad)
Return:		 g_MtTq.iqOut(Q24 or Q14,nominal value)									

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function																			
=============================================================================*/
void PWM_TorqueCompensate(void)
{
    unsigned char TempReg1;
	
    switch (g_MtTq.u8State)
    {
        case TQ_CTRL_INIT:
        	
            /* torque control initialization */
         
            TQ_init();
						
						/*get start angle when close loop*/
            if (g_MotorControl.u8SystemMode == MODE_CLOSE_LOOP)
            {
                g_MtTq.u8State = TQ_CTRL_IDLE;
            }
            break;
        case TQ_CTRL_IDLE:
        
            /* get vibration information */                       
            TempReg1 = AngleErrorCalc();
            
						/* start angel got when stable */    
            if (TempReg1 != 0)
						{
									g_MtTq.u8MecT1 = TempReg1;
									g_MtTq.u8State = TQ_CTRL_OUTPUT;
																
									MAC_State = S_I1_2;
									
									/* start angle relative to PF & time diff*/    
									if(g_MotorBody.u8PF == 2)
									{
											if(g_MtTq.u8MecT1 == 1)
											{
												g_MtTq.ThetaMecInc = g_MtTq.MTInc;
											}
											else
											{
												g_MtTq.ThetaMecInc = 0;
											}
									}
									else if(g_MotorBody.u8PF == 3)
									{
											if(g_MtTq.u8MecT1 == 1)
											{
													g_MtTq.ThetaMecInc = g_MtTq.MTInc<<1;
											}
											else if(g_MtTq.u8MecT1 == 2)
											{
													g_MtTq.ThetaMecInc = g_MtTq.MTInc;
											}
											else if(g_MtTq.u8MecT1 == 3)
											{
													g_MtTq.ThetaMecInc = 0;
											}                
									}
									
									/* initital mec angle*/ 					
									g_MtTq.ThetaMec = MLIB_ThetaLimit(g_MtTq.ThetaMecInc+g_MtTq.ThetaMecTemp);
						}                   
            break;
        case TQ_CTRL_OUTPUT:           
						/* torque compensation start*/ 
            TorqueOutput();
           
						/* torque compensation finish when speed upto threshold*/
            if (g_Speed.WrRef >= g_MtTq.WrThreshold + IQ(1))
            {
                g_MtTq.u8State = TQ_CTRL_QUIT;
            }         
                       
            break;
        case TQ_CTRL_QUIT:

            TorqueOutput();
            
						/*back to torque compensation when speed down to threshold*/ 
            if (g_Speed.WrRef <= g_MtTq.WrThreshold)
            {
                g_MtTq.u8State = TQ_CTRL_OUTPUT;
            }
            
            break;
        default:
        
            break;             
    }
}	
	
 /*=============================================================================
Function Name: 	CalcMecAngle ( in PWM interrupt)   
Description:	Calculate mecnical angle  

Input:     Theta (electric angle Q24 or Q14 -1 --- 1) 
Return:		 ThetaMec	(Q24 or Q14 -1 --- 1)						

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function																			
=============================================================================*/
/**
  * @brief  机械角度计算，不同极对数略有不同
  * @param
  * @param

  * @retval None
  */
void CalcMecAngle(_iq Theta)
{
    _iq TempReg;
	
    /* -1~+1 to 0~2 */
    TempReg = Theta;
    if (TempReg < 0)
    {
        TempReg += IQ(2);
    }
    TempReg = IQmpy(TempReg, g_MotorBody.dPF);
    g_MtTq.ThetaMecTemp = TempReg;
    
    switch (MAC_State)
    {
        case S_0_0:
        
            if (Theta >= 0)
            {
                g_MtTq.ThetaMecInc = 0;
                MAC_State = S_I1_2;
            }
            else
            {
                g_MtTq.ThetaMecInc = IQ(2) - g_MtTq.MTInc;
                MAC_State = S_I2_2;					
            }
            
            break;
        case S_I1_2:
        
        	if (Theta < 0)
        	{
        	    MAC_State = S_I2_2;	
        	}
            break;    
        case S_I2_2:
        
            if (Theta > 0)
            {
                g_MtTq.ThetaMecInc += g_MtTq.MTInc;
                if (g_MtTq.ThetaMecInc >= IQ(1.98))
                {
                    g_MtTq.ThetaMecInc = 0;
                }
                MAC_State = S_I1_2;
            }
            
            break;
        default :
            break;
    }
    
    /* compensate the mechnical angle */
    g_MtTq.ThetaMec = MLIB_ThetaLimit(g_MtTq.ThetaMecInc+TempReg);
    
}
/*=====================================================================================================
Function Name: 		TQ_GetThreshold()
Description:	Search the threshold frequency for torque control entry	in torque table

Input:      Torque data table      
Return:		 	threshold frequency(int16 MEC HZ)  					

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function	
=====================================================================================================*/
/**
  * @brief  根据频率补偿表查表得到开始转矩补偿的机械频率阈值
  * @param
  * @param

  * @retval None
  */
static uint16_t TQ_GetThreshold(void)
{
    uint16_t Volume,i;
    uint16_t TempReg;
    
    TempReg = FREQ_THRESHOLD_TQ_COMP_HZ;
    for (i = TQ_SEG_MAX-1; i > 0; i--)
    {
        Volume = TqCompTable[i][1];
        if (Volume > 0)
        {
            TempReg = TqCompTable[i][0];
            break;
        }
    }
    
		if(TempReg > FREQ_THRESHOLD_TQ_COMP_HZ)
		{
			TempReg = FREQ_THRESHOLD_TQ_COMP_HZ;
		}
		
    return (TempReg);
}	
/*=====================================================================================================
Function Name: 		TQ_GetVolume()
Description:	Get the compensation volume from torque data table

Input:       Torque data table,g_CMwr.RefFreq    
Return:		 		torque compensation volume 					

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+------------------------------------------------
1.0   2018/07/25 shawn    Just build the function	
=====================================================================================================*/
/**
  * @brief  根据频率补偿表查表得到当前机械频率的补偿值
  * @param
  * @param

  * @retval None
  */
static uint16_t TQ_GetVolume(_iq MecSpeed)
{
    uint16_t CurFreq,Volume;
    uint16_t i;
	
    /* get the torque compensation volume from torque table */
    CurFreq = MecSpeed>>QN;

    Volume = 0;
    if (CurFreq >= TqCompTable[0][0] && CurFreq <= TqCompTable[TQ_SEG_MAX-1][0])
    {
        i = CurFreq - TqCompTable[0][0];
        Volume = TqCompTable[i][1];
        if (Volume > TQ_VOL_MAX)
        {	 
            Volume = TQ_VOL_MAX;
        }
    }
    
    return(Volume);
}	
