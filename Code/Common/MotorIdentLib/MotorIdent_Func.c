/*
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
********************************************************************************
* @file    MotorIdent_Func.c 
* @author  
* @version V1.0.0
* @date    25-April-2019
* @brief   Motor Parameters Identify Core Functions.
********************************************************************************
*/


#include "CONFIG.H"

#if CFG_MPI_ENABLE  

void 	MCM_InitCfg(void);
void ADC_InitCfg(void);		
void Mpi_Init(void)
{
#if (MPI_RS_ENABLE || MPI_LS_ENABLE)
	CST_Initialize();				

	g_stPIDId.Kp = IQ(0.2);
	g_stPIDId.Ki = IQ(0.002);
	g_stPIDIq.Kp = IQ(0.2);
	g_stPIDIq.Ki = IQ(0.002);	

	g_stMpiComand = MpiCommenStd;					//在Rs/Ls中，Command仅用于指示，不做具体用途
	g_stMpiTimerOut = 0;
	g_stMpiState = STATE_MPI_RS;		
	g_u8MpiSubState = STATE_MPI_RS_STANDBY;
	g_stMpiStage = 0;
	SYS_StartPWM();	

//        g_stMpi.u8MpiErrFlag = MPI_ERR_NONE;

        #if (M_CURRENT<=10)			// 10A
        {
            g_iqCurTHD = IQ(MPI_RS_THD1);//(_iq)MPI_RS_THD1_Q24;
            g_iqCurTHD1 = IQ(MPI_RS_THD2);//(_iq)MPI_RS_THD2_Q24;
        }		
        #else
        {
            g_iqCurTHD = IQ23(MPI_RS_THD1);		
            g_iqCurTHD1 = IQ23(MPI_RS_THD2);
        }
        #endif
        
        #if (M_CURRENT<10)			// 10A
        {
            g_iqCurTHD_LS = IQ(MPI_LS_THD1);
        }		
        #else
        {
            g_iqCurTHD_LS = IQ(MPI_LS_THD2);
        }
        #endif
				
				
				g_iqCur = 0;
				g_iqCurFilt = 0;
				g_iqCurNegZero = 0;
////				g_iqCurTHD = 0;		
////				g_iqCurTHD1 = 0;	
////				g_iqCurTHD_LS = 0;
				g_iqVolAvg1 = 0;												
				g_stMpiRsGetFlag = 0;	
				g_stMpiRsEst = 0;		
				g_stMpiLdGetFlag = 0;
				g_stMpiLqGetFlag = 0;
				g_stMpiLdEst = 0;
				g_stMpiLqEst = 0;
				g_stMpiLsEst = 0;
				
				#if MPI_KE_ENABLE
				g_stMpiKeGetFlag = 0;	
				g_stMpiKeEst = 0;
				#endif	
				#if MPI_ONLINE_ENABLE				
				g_stMpiOnlineGetFlag = 0;	
				g_stMpiRsOnlineEst = 0;
				g_stMpiKeOnlineEst = 0;
				#endif
#endif				
}

void Mpi_Quit(void)
{	

	SYS_StopPWM();
	
	// 退出到standby状态
	SystemCMD = emCommenStop;
	SystemMode = MODE_STOP;
	g_stMpiState = 0;
	g_stMpiStage = 0;
	g_stMpiComand = MpiCommenNone;	
	
	
			if (g_stMpiRsGetFlag)
					g_MtParaUmo.Rs =g_stMpiRsEst>>7;		// Q14->Q7, R			
			if (g_stMpiLdGetFlag)
					g_MtBody.Ld = g_stMpiLdEst; //Q24,H																					
			if (g_stMpiLqGetFlag)
					g_MtBody.Lq = g_stMpiLqEst; // Q24, H																			
			if (g_stMpiKeGetFlag)
			{
					g_MtParaUmo.KE = g_stMpiKeEst;		// Q24， Vp/Hz		
						// 区分了Ke和Fm，设定是Ke，Fm由Ke计算得到
					g_MtParaUmo.FM = (_iq)(g_MtParaUmo.KE*1000.0/6283);
			}
			#if (MPI_STORE_TO_EEPROM==1)
			{		
				Mpi_Write_E2Block();		// 每一个项目，先存flag，再存识别结果。 应用时可按照flag判断识别结果是否有效
			}	
			#endif	
			
	// 恢复配置
		MCM_InitCfg();
		ADC_InitCfg();			
		g_Sysctrl.u16PWMP = (uint16)MCM_DEV->PWMP;	
		ENABLE_PWM();	
	MT_DataReset();			//重复调用，启动时也会调用
}

void Mpi_Rs_State(void)
{
	#if MPI_RS_ENABLE	
		switch(g_u8MpiSubState)
		{
			case STATE_MPI_RS_STANDBY:				
				Mpi_Rs_Init();
				break;			
			case STATE_MPI_RS_CHARGE:
				Mpi_Rs_Charge();
				break;
			case STATE_MPI_RS_ROTORALIGN:
				Mpi_Rs_RotorAlign();
				break;	

			case STATE_MPI_RS_IDENT:
				Mpi_Rs_Ident();
				break;

			case STATE_MPI_RS_QUIT:				
			default:
				CLOSE_PWM();
				break;
		}
	#else
	  g_stMpiState = STATE_MPI_LS;	
		g_u8MpiSubState = STATE_MPI_LS_STANDBY;
	  CLOSE_PWM();	
	#endif		
}


void Mpi_Ls_State(void)
{
	#if MPI_LS_ENABLE
		switch(g_u8MpiSubState)
		{
			case STATE_MPI_LS_STANDBY:				
				Mpi_Ls_Init();
				break;
			case STATE_MPI_LS_DOING:
				Mpi_Ls_Running();
				break;
			case STATE_MPI_LS_IDENT:
				Mpi_Ls_Ident();
				break;				
			case STATE_MPI_LS_QUIT:			
			default:
				CLOSE_PWM();
				break;
		}	
	#else
	  g_stMpiState = STATE_MPI_FLUX;	
		g_u8MpiSubState = STATE_MPI_LS_QUIT;
	  CLOSE_PWM();
	#endif
}


void Mpi_Rs_Init(void)
{
	#if MPI_RS_ENABLE	
	CST_StartCharge();		
	g_u8MpiSubState = STATE_MPI_RS_CHARGE;
	#endif
}

void Mpi_Rs_Charge(void)
{
	#if MPI_RS_ENABLE	
		CST_ChargeCtrl();				
		if (g_MtStart.Charge.State == CHARGE_OK)
		{
			g_u8MpiSubState = STATE_MPI_RS_ROTORALIGN;
		}		
	#endif
}


extern const unsigned long PWMP_F1_INIT;
extern const unsigned long PWMP_F2_INIT;

#define CFG_MCM_PWMP_F1     5000  //32位机， 
#define	PWMP_F1_INIT_DEF	(CFG_MCM_CLK/CFG_MCM_PWMP_F1/2)
const unsigned long PWMP_F1_INIT	=	PWMP_F1_INIT_DEF;

#define CFG_MCM_PWMP_F2    	100000
#define PWMP_F2_INIT_DEF   (CFG_MCM_CLK/CFG_MCM_PWMP_F2/2)
const unsigned long PWMP_F2_INIT = PWMP_F2_INIT_DEF;
#if (MPI_STORE_TO_EEPROM==1)
#define PACKET 52	//24		//0x400
void Mpi_Write_E2Block()
{
	uint32_t	temp;
	uint32_t chksum;
  /* Get the length of the start and end address */
//	uint32_t length = (E2_USER_END_SECTOR - E2_USER_START_SECTOR + 1) * E2_SECTOR_SIZE;
//	int32_t start_addr = E2_USER_START_ADDR;
//	uint32_t index = 0;
//  int32_t StartSector = 0, EndSector = 0,SectorCounter = 0;
  int8_t g_Buffer[PACKET] = {0};

  /* Clear pending flags (if any) */  
//	FLASH_ClearFlag(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR | 
//	FLASH_FLAG_STAERR | FLASH_FLAG_PGPERR |FLASH_FLAG_PGWERR | FLASH_FLAG_FLSERR); 

//  /* Get the number of the start and end sectors */
//  StartSector = E2_USER_START_SECTOR;
//  EndSector = E2_USER_END_SECTOR;

//  for (SectorCounter = StartSector; SectorCounter <= EndSector; SectorCounter++)
//  {
//    if (FLASH_E2_EraseSector(SectorCounter) != FLASH_COMPLETE)
//    { 
//      /* Error occurred while sector erase. 
//         User can add here some code to deal with this error  */
//			while (1)
//      {
//      }
//    }
//  }

	temp = E2_USER_STORE_FLAG;				// flag,表示经过了MPI处理
	memcpy(&g_Buffer[0],&temp,4);			// 高位存低地址		
	chksum = temp;
	
	temp = (uint32)g_stMpiRsGetFlag;
	memcpy(&g_Buffer[4],&temp,4);			// 增加flag的存储，把flag扩展为4bytes
	chksum <<= 1;
	chksum += temp;	
	
	temp = (uint32)g_MtParaUmo.Rs;
	memcpy(&g_Buffer[8],&temp,4);		
	chksum <<= 1;
	chksum += temp;
	
	temp = (uint32)g_stMpiLdGetFlag;
	memcpy(&g_Buffer[12],&temp,4);			
	chksum <<= 1;
	chksum += temp;	
	
	temp = (uint32)g_MtBody.Ld;
	memcpy(&g_Buffer[16],&temp,4);		
	chksum <<= 1;
	chksum += temp;
	
	temp = (uint32)g_stMpiLqGetFlag;
	memcpy(&g_Buffer[20],&temp,4);			
	chksum <<= 1;
	chksum += temp;	
	
	temp = (uint32)g_MtBody.Lq;
	memcpy(&g_Buffer[24],&temp,4);			
	chksum <<= 1;
	chksum += temp;
	
	temp = (uint32)g_stMpiKeGetFlag;
	memcpy(&g_Buffer[28],&temp,4);		
	chksum <<= 1;
	chksum += temp;		
	
	temp = (uint32)g_MtParaUmo.KE;
	memcpy(&g_Buffer[32],&temp,4);
	chksum <<= 1;
	chksum += temp;
	
	temp = (uint32)g_stMpiOnlineGetFlag;	////online结果固定存放末尾
	memcpy(&g_Buffer[36],&temp,4);			
	chksum <<= 1;
	chksum += temp;		
	
	temp = (uint32)g_stMpiRsOnlineEst;
	memcpy(&g_Buffer[40],&temp,4);
	chksum <<= 1;
	chksum += temp;	
	
	temp = (uint32)g_stMpiKeOnlineEst;
	memcpy(&g_Buffer[44],&temp,4);
	chksum <<= 1;
	chksum += temp;		

	memcpy(&g_Buffer[48],&chksum,4);
  	
	if (FLASH_E2_EraseSector(E2_USER_START_SECTOR) == FLASH_COMPLETE)
	{
			FLASH_E2_ProgramPage(E2_USER_START_ADDR, PACKET, (uint8_t*)g_Buffer);
	}
	
	
  /* Program the user Flash area word by word */
//	index = 0;
//	for( i = 0; i < length/packet; i++)
//	{
//		if(FLASH_E2_ProgramPage(start_addr + i * packet, packet, g_Buffer) != FLASH_COMPLETE)
//		{
//      /* Error occurred while sector erase. 
//         User can add here some code to deal with this error  */
//			while (1)
//      {
//      }			
//		}
//		index += packet;
//	}
	
//	if(index < length)
//	{
//		if(FLASH_E2_ProgramPage(start_addr + index, length - index, (uint8_t*)g_Buffer) != FLASH_COMPLETE)
//		{
//      /* Error occurred while sector erase. 
//         User can add here some code to deal with this error  */
//			while (1)
//      {
//      }			
//		}	
//	}	
	return;
}
#endif	// store_to_eeprom

#if ((M_RS_SRC==1)||(M_LD_SRC==1)||(M_LQ_SRC==1)||(M_KE_SRC==1))
void Mpi_Read_E2Block()
{
	uint32_t chksum;
	uint32_t* p = (uint32_t*)E2_USER_START_ADDR;
	chksum = *p;
	#if M_RS_SRC==1
	uint32_t rs;
	uint8_t	rs_flag;	// 新增flag
	#endif
	#if M_LD_SRC==1
	uint32_t ld;
	uint8_t	ld_flag;
	#endif
	#if M_LQ_SRC==1
	uint32_t lq;
	uint8_t	lq_flag;
	#endif
	#if M_KE_SRC==1
	uint32_t ke;
	uint8_t	ke_flag;
	#endif	
	
	
	if(chksum == E2_USER_STORE_FLAG)
	{

		
	#if M_RS_SRC==1
			p++;
			chksum <<=1;
		  chksum += *p;				
		
			//增加这部分flag存储//
			rs_flag = *p;
			p++;
			chksum <<=1;
		  chksum += *p;				
		////////////////
		
			rs = *p;
	#else
		p++;
		chksum <<=1;
		chksum += *p;			
		p++;
		chksum <<=1;
		chksum += *p;	
	#endif

	#if M_LD_SRC==1
		  p++;
			chksum <<=1;
		  chksum += *p;
		
			////
			ld_flag = *p;
			p++;
			chksum <<=1;
		  chksum += *p;				
		////	
			ld = *p;			
	#else
		p++;
		chksum <<=1;
		chksum += *p;			
		p++;
		chksum <<=1;
		chksum += *p;	
	
	#endif
		
	#if M_LQ_SRC==1
			p++;
			chksum <<=1;
		  chksum += *p;
			
			////
			lq_flag = *p;
			p++;
			chksum <<=1;
		  chksum += *p;				
		////		
			lq = *p;
	#else
		p++;
		chksum <<=1;
		chksum += *p;			
		p++;
		chksum <<=1;
		chksum += *p;				
	#endif
		
	#if M_KE_SRC==1
			p++;
			chksum <<=1;
		  chksum += *p;
			
			////
			ke_flag = *p;
			p++;
			chksum <<=1;
		  chksum += *p;				
		////		
			ke = *p;
	#else
		p++;
		chksum <<=1;
		chksum += *p;			
		p++;
		chksum <<=1;
		chksum += *p;				
	#endif
	
			////online结果固定存放末尾
			p++;
				chksum <<=1;
		  chksum += *p;	
			g_stMpiOnlineGetFlag = *p;			
			p++;
			chksum <<=1;
		  chksum += *p;				
			g_stMpiRsOnlineEst = *p;			
			p++;						
			chksum <<=1;
		  chksum += *p;				
			g_stMpiKeOnlineEst = *p;
		////				
	
			p++;
			if(chksum == *p)
			{
				#if M_RS_SRC==1
					g_MtParaUmo.Rs = rs;
				g_stMpiRsGetFlag = rs_flag;
				#endif	
				#if M_LD_SRC==1
					g_MtBody.Ld = ld;
					g_stMpiLdGetFlag = ld_flag;
				#endif
				#if M_LQ_SRC==1
					g_MtBody.Lq = lq;
				g_stMpiLqGetFlag = lq_flag;
				#endif
				#if M_KE_SRC==1
					g_MtParaUmo.KE = ke;
				g_stMpiKeGetFlag = ke_flag;
				#endif			
			}
	}
}
#endif

/* ------------------------------------------------
  * eeprom (flash) 8 x 256 byte
  * 0x00 - 0x0ff
  * 0x00 - 0x1ff
  * 0x00 - 0x2ff
  * 0x00 - 0x3ff
  * 0x00 - 0x4ff
  * 0x00 - 0x5ff
  * 0x00 - 0x6ff
  * 0x00 - 0x7ff
  */
/**
  * @brief  Ssp_Write EEPROM OF FLASH
  * @param
  * @retval
  */
/*=============================================================================
Function Name: 	Modify_Pwm_Adc_Config ( MotorIdent_Func )   
Description:	Modify Pwm and Adc config in Rs, Ls Identification (Improving efficiency)

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2021/10 		joseph    Just build the function					
=============================================================================*/
void Modify_Pwm_Adc_Config(uint8	index)
{
	// 由于不同产品在电机公板上ADC配置不同，基本原则是在Rs自动识别时尽量保持原配置，但在Ls自动识别时由于时序要求，需要优化采样配置，减少采样通道	
	// 默认采样3个通道： 2路电流，1路母线电压。优化采样配置后只采样2路电流，母线电压不采。
	// 自动识别完成后恢复公板ADC和PWM配置
	// 包含两种基本电流采样方式：单电阻母线采样（BUS）、下桥双电阻续流采样（DW3）
	
	// 2201系列：公板仅提供单电阻采样，PWM配置为duty后段有效，周期中断
	// 单电阻采样
		// 注意，2601/2801的ADSTRS已经取消，即触发源设置只需要在PWM中设定，在ADC中不需要。
				
		
			MOTOR_ADC->ADCON1.BIT.ADCTU = 0;			// 统一改成单次触发方式（此前为序列触发）			

			// 调整模板的ADC采样配置(与原始配置改动较大)		
			MOTOR_ADC->ADCON2.BIT.TADC = 1; 				//tAD = 2HCLK
			MOTOR_ADC->ADCON2.BIT.TS = 14; 				//Ts = 15tAD
			MOTOR_ADC->ADCON2.BIT.TGAP = 1;				//gap = 2 tAD	
	
			// 单电阻采样
					if (!index)		// Rs识别
					{
						PWM_MODIFY_EN();	
						MCM_DEV->PWMP = PWMP_F1_INIT_DEF; //(CFG_MCM_CLK/CFG_MCM_PWMP_F1/2);		// 切换载波频率	
						PWM_RELOAD_EN();							// 后面会引用，所以需要提前upload		
						MOTOR_ADC->ADCON2.BIT.ADMAXCH = 2;	// 3通道
								
						PWM_MODIFY_EN();										
						MCM_DEV->PWMCON2.BIT.CMP2 = 0;		// 仅CMP1触发，关闭CMP2					
						MCM_DEV->PWMCON2.BIT.CMP3 = 0;		// 仅CMP1触发，关闭CMP3														
						MCM_DEV->PWMCON1.BIT.PWMSYM = 0;			// 输出互补对称波形
						#if (((CFG_MCM_PWMCON1_INIT&(7<<6))==(7<<6))&&((CFG_MCM_PWMINTEN_INIT&(1<<7))==(1<<7)))	// duty后段有效,PWM周期中断
							// 下降起始段触发					
						MCM_DEV->PWMCON2.BIT.CMP1 = 3; 	// CMP1在下降沿触发（比上升沿要好）
						MCM_DEV->PWMCMP1 = MCM_DEV->PWMP - 5;	
						#elif (((CFG_MCM_PWMCON1_INIT&(7<<6))==(7<<6))&&((CFG_MCM_PWMINTEN_INIT&(1<<6))==(1<<6)))		// duty后段有效,PWM归零中断
							// 上升结束段触发					
						MCM_DEV->PWMCON2.BIT.CMP1 = 2; 
						MCM_DEV->PWMCMP1 = MCM_DEV->PWMP - 5;	
						#elif (((CFG_MCM_PWMCON1_INIT&(7<<6))==(0))&&((CFG_MCM_PWMINTEN_INIT&(1<<7))==(1<<7)))		// duty前段有效,PWM周期中断（公板默认配置）
							// 上升起始段触发					
						MCM_DEV->PWMCON2.BIT.CMP1 = 2; 
						MCM_DEV->PWMCMP1 = 5;		
						#elif (((CFG_MCM_PWMCON1_INIT&(7<<6))==(0))&&((CFG_MCM_PWMINTEN_INIT&(1<<6))==(1<<6)))	// duty前段有效,PWM归零中断
							// 下降结束段触发（或上升起始段）					
						MCM_DEV->PWMCON2.BIT.CMP1 = 3; 
						MCM_DEV->PWMCMP1 = PWMP_F1_INIT_DEF*0.025 - 5;								
						#else	//其他备用																	
						#endif			
						PWM_RELOAD_EN();	
																										
					}
					else		//Ls识别
					{														
							PWM_MODIFY_EN();	
							MCM_DEV->PWMP = PWMP_F2_INIT_DEF; 
							MCM_DEV->PWMCON2.BIT.CMP1 = 2; 
							MCM_DEV->PWMCMP1 = 5;	
							PWM_RELOAD_EN();						
					}					
									

			//下桥双电阻采样		
			MOTOR_ADC->ADINTF.V32 = 0x000F0000;			// clear flag
			MOTOR_ADC->ADPCH = 0;				// 指针清零		
		

}
#endif /* CFG_MPI_ENABLE  */

