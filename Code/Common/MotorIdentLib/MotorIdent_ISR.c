/*
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
********************************************************************************
* @file    MotorIdent_ISR.c 
* @author  
* @version V1.0.0
* @date    25-April-2019
* @brief   Motor Parameters Identify Interrupt Service Routine.
********************************************************************************
*/

#include "CONFIG.H"

extern _iq Adctemp[5];

#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif


void MPI_PWM_ISR()
{
#if (MPI_RS_ENABLE || MPI_LS_ENABLE)
	idata uint16 u16I0Reg,u16I1Reg;    
	idata _iq Isamp0,Isamp1; 

    
	if(g_MtCtrl.bPWMOn == SH_TRUE)		
	{		

#if MPI_RS_ENABLE	
			if ((g_stMpiState==STATE_MPI_RS)&&(g_u8MpiSubState == STATE_MPI_RS_IDENT))
			{	
						while(ADC_BUSY()){}			
						MOTOR_ADC->ADPCH = 0;		// 自动reset
							
						u16I0Reg = (uint16)(MOTOR_ADC->ADDR0);	
						u16I1Reg = (uint16)(MOTOR_ADC->ADDR1);			
						//Adctemp[1] = (uint16)(MOTOR_ADC->ADDR2);	 // 32位机：无需预存，统一在AdcSample_Driver()中处理								
						Isamp0 = IQ12mpy(g_MtCur.IuOffset - u16I0Reg, (g_MtCur.IuScale<<14));  
						Isamp1 = IQ12mpy(g_MtCur.IuOffset - u16I1Reg, (g_MtCur.IuScale<<14));                 													
						Isamp0 = -Isamp0;
						Isamp1 = -Isamp1;
					g_iqCur = Isamp0;									
				#if 0		// 电流采样滤波，如果带宽过小，对瞬时电流上升有抑制，会导致数值偏低
				Isamp0 = IQmpy1((g_iqCur - g_iqCurFilt), IQ(0.3));   	
				g_iqCurFilt = g_iqCurFilt + Isamp0;			
				#else
				g_iqCurFilt = g_iqCur;		
				#endif
				
				// 8位机为了时序优化，把Vdc采样从AdcSample_Driver()中移出来
				//205/284系列有多个ADC，Vdc采样需特殊处理（使用两个ADC，VDC在ADC3->ADDR0）
				g_DriverADC.Vdc = IQ12mpy(MOTOR_ADC->ADDR2 - (uint32)g_DriverADC.VdcOffset, g_DriverADC.VdcScale); 
				g_DriverADC.VdcFilter += (g_DriverADC.Vdc - g_DriverADC.VdcFilter)>>2;
				g_DriverADC.VdcRev = IQdiv(IQ(1),g_DriverADC.VdcFilter);					
			}			
#endif			
			
#if MPI_LS_ENABLE	
			#if MPI_RS_ENABLE
			else if ((g_stMpiState==STATE_MPI_LS)&&(g_u8MpiSubState==STATE_MPI_LS_DOING))
			#else
			if ((g_stMpiState==STATE_MPI_LS)&&(g_u8MpiSubState==STATE_MPI_LS_DOING))
			#endif			
			{	   
					while(ADC_BUSY()){}			
					MOTOR_ADC->ADPCH = 0;		// 自动reset
						
					u16I0Reg = (uint16)(MOTOR_ADC->ADDR0);	
					u16I1Reg = (uint16)(MOTOR_ADC->ADDR1);		
					//Adctemp[1] = (uint16)(MOTOR_ADC->ADDR2);		// 统一在AdcSample_Driver()中处理														
					Isamp0 = IQ12mpy(u16I0Reg - g_MtCur.IuOffset, (g_MtCur.IuScale<<14));   
					Isamp1 = IQ12mpy(u16I1Reg - g_MtCur.IuOffset, (g_MtCur.IuScale<<14));    												
					g_iqCur = (Isamp0+Isamp1)/2;			
				#if (0)		// 电流采样滤波，如果带宽过小，对瞬时电流上升有抑制，会导致数值偏低			
				Isamp0 = IQmpy1((g_iqCur - g_iqCurFilt), IQ(0.3)); 
				g_iqCurFilt = g_iqCurFilt + Isamp0;							
				#else
				g_iqCurFilt = g_iqCur;	
				#endif
						
				Mpi_Ls_ISR();	
		
			}
#endif				
		
	}
	else
	{
		ADC_ForceReset();		
	}

//	AdcSample_Driver();			// 时序优化，Vdc采样已经放到前面去了
#endif /* CFG_MPI_ENABLE  */
}


