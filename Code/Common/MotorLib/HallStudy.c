/* *****************************************************************************
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
--------------------------------------------------------------------------------
Project No.     : BLDC
File Name       : Squartfunction.C	
Description     : 
Author          : St.xia (email: steven.xia@sinowealth.com)
Start Date      :   10/09/12	
Release Date    :  
Approve Date    :
Version         : V1.0
CheckSum        : XXXX
Function List   :
SPEC Version    :
MCU DataSheet   :
EVB Version     :
RevisionHistory :
Rev#  CheckSum   Date     Author     Comments(Function+Date)
-----+--------+----------+---------+--------------------------------------------
1.0     XXXX  2019/6/6   St.xia     Just build the file
***************************************************************************** */

#include "CONFIG.H"

TYP_HallStudy xdata g_HallStudy;
/* =============================================================================
 有感驱动相序学习 部分
============================================================================= */
#if (( SENSORHALL_AUTOSTUDY == SENSORHALL_AUTOSTUDY_EN )&&( MOTORRUNMODE == HALLSQR || MOTORRUNMODE == HALLFOC  ))

#if ( SENSORHALL_AUTOSTUDY_DIR_MODE == SENSORHALL_AUTOSTUDY_DIR_THEREE_PHASE )
#define	HallStudySteps_0	( (((unsigned int)DIR_CON2_B_CA)<<8)|(DIR_CON1_B_CA) )	// 0 DRIVE_B_CA,
#define	HallStudySteps_1	( (((unsigned int)DIR_CON2_BC_A)<<8)|(DIR_CON1_BC_A) )	// 1 DRIVE_BC_A
#define	HallStudySteps_2	( (((unsigned int)DIR_CON2_C_AB)<<8)|(DIR_CON1_C_AB) )	// 2 DRIVE_C_AB,
#define	HallStudySteps_3	( (((unsigned int)DIR_CON2_CA_B)<<8)|(DIR_CON1_CA_B) )	// 3 DRIVE_CA_B,
#define	HallStudySteps_4	( (((unsigned int)DIR_CON2_A_BC)<<8)|(DIR_CON1_A_BC) )	// 4 DRIVE_A_BC,
#define	HallStudySteps_5	( (((unsigned int)DIR_CON2_AB_C)<<8)|(DIR_CON1_AB_C) )	// 5 DRIVE_AB_C,
#endif

#if ( SENSORHALL_AUTOSTUDY_DIR_MODE == SENSORHALL_AUTOSTUDY_DIR_COUPLE_PHASE )
#define	HallStudySteps_0	( (((unsigned int)DIR_CON2_C_B)<<8) | (DIR_CON1_C_B)  )
#define	HallStudySteps_1	( (((unsigned int)DIR_CON2_A_B)<<8) | (DIR_CON1_A_B)  )
#define	HallStudySteps_2	( (((unsigned int)DIR_CON2_A_C)<<8) | (DIR_CON1_A_C)  )
#define	HallStudySteps_3	( (((unsigned int)DIR_CON2_B_C)<<8) | (DIR_CON1_B_C)  )
#define	HallStudySteps_4	( (((unsigned int)DIR_CON2_B_A)<<8) | (DIR_CON1_B_A)  )
#define	HallStudySteps_5	( (((unsigned int)DIR_CON2_C_A)<<8) | (DIR_CON1_C_A)  )
#endif

unsigned int code HallStudySteps[6] =
{		                                                    // 
	HallStudySteps_0,	// 0 
	HallStudySteps_1,	// 1 
	HallStudySteps_2,	// 2 
	HallStudySteps_3,	// 3 
	HallStudySteps_4,	// 4 
	HallStudySteps_5,	// 5                                                                 
};
#define Delay2Prog() DelayUS(1000)
void Delay3Prog(unsigned int temp)
{
	for( ;temp;temp--)
	{
		Delay2Prog();
		CLR_WDT();	
	}
}

void SSTDReadHallDelayProg(void)
{
	unsigned char temp;
	for( temp = 30;temp;temp--);
}

void SquartStudy_HALL_Reg_Filter(void)
{
	unsigned char j;
	unsigned char temp1;
	unsigned char temp2;
	unsigned char tempbk;	

	j = 0;
	do
	{
		do{
			temp1 = HALL_CAP;
			SSTDReadHallDelayProg();	// DelayProg();  DelayUS(DEL_2US);
			temp2 = HALL_CAP;
		}while( temp1 != temp2);
		
		if( tempbk != temp1)
		{
			j = 0;
			tempbk = temp1;
		}		
	}while( j >= 4 );
	g_HallStudy.HallIO = tempbk;		
}
void ChkHallData(void)
{
	unsigned char i,j,ucHallSum;

	g_HallStudy.bHallError = 0;
	ucHallSum = 0x0;
	for (i=0; i<6; ++i)
	{
		for (j=i+1; j<6; ++j)
		{
			if(	g_HallStudy.ucHallTable[i] == g_HallStudy.ucHallTable[j])
			{
				g_HallStudy.bHallError = 1;
			}
		}
		ucHallSum += g_HallStudy.ucHallTable[i];
	}
	if (0x15 != ucHallSum)
	{
		g_HallStudy.bHallError = 1;
	}
}
void FillHallData(void)
{
	unsigned char i,j;
	unsigned char ucIndextemp;

	ucIndextemp = 6;
	for(j=0; j<8; j++)
	{
		for(i=0; i<6; i++)
		{
			if(j == g_HallStudy.ucHallTable[i]) break;
		}

		if(i > 5 )
		{
			g_HallStudy.ucHallTable[ucIndextemp] = j;
			g_HallStudy.ucPhaseSequence[j] = ucIndextemp;

			ucIndextemp++;
			if(ucIndextemp > 7 ) break;
		}
	}
}
void CheckMotorTpye(void)
{
#define	INDEXSTART		6
#define	INDEXEND		7

	unsigned char ucTempCnt;
	unsigned char ucTempIndex;

	ucTempCnt=0;
	for (ucTempIndex=INDEXSTART; ucTempIndex<(INDEXEND+1); ++ucTempIndex)
	{
		if((0x00 == g_HallStudy.ucHallTable[ucTempIndex]) || (0x07 == g_HallStudy.ucHallTable[ucTempIndex]))
		{
			ucTempCnt++;
		}
	}
	if(0x00 == ucTempCnt)
	{
		g_HallStudy.bHallType = 1;	// 1:60
	}
	else if(0x02 == ucTempCnt)
	{
		g_HallStudy.bHallType = 0;	//0:120
	}
	else if( (0x00 != ucTempCnt)|| (0x02 != ucTempCnt))
	{
		g_HallStudy.bHallError = 1;
	}
}
/*------------------------------------------------------
 * 变量定义
 */
 	/*----------------------------------------------------------------------------
 * 霍尔学习
 */
void StudyHallByDirMotorProg(void)
{
    _iq xdata Theta[6];
	g_HallStudy.bHallStudy = 1;
	g_HallStudy.bHallStudyFail = 0;
    PWMRLDEN = 0x55;
	PWMP_16	= PWM_PERIOD;	
	PWMRLDEN = 0xAA; 
    
	g_HallStudy.StudyDuty = PWM_PERIOD*STUDY_PWM_INIT;
	
	while(g_HallStudy.bHallStudy)	
	{
// 自举

        ManuDirOff();
		Delay2Prog();
		MCM_DEV->PMANUALCON2.V32 = MU_CON2_LABC;
		Delay3Prog(STUDY_PWM_RUNON_TIME);
		
		ManuDirOff();
		Delay2Prog();
		ClrFltcon();
	
// duty 配置
		g_HallStudy.StudyDuty += (PWM_PERIOD*STUDY_PWM_ACC);
		if( g_HallStudy.StudyDuty >= (PWM_PERIOD*STUDY_PWM_Max))
		{
			g_HallStudy.StudyDuty = (PWM_PERIOD*STUDY_PWM_Max);
			// 学习失败
			g_HallStudy.bHallStudyFail = 1;
			g_HallStudy.bHallStudy = 0;
			break;
		}
		else
		{
            WritePWMDuty(g_HallStudy.StudyDuty);
		}
// 预拉1步   写驱动, 时间
		DatToPMANUALCON(HallStudySteps[0]);
		Delay3Prog(STUDY_PWM_RUNON_TIME);

		ManuDirOff();
		Delay3Prog(STUDY_PWM_RUNOFF_TIME);	
		ClrFltcon();
        			
// 预拉2步   写驱动, 时间		
		DatToPMANUALCON(HallStudySteps[5]);	
		Delay3Prog(STUDY_PWM_RUNON_TIME);
		
		ManuDirOff();
		Delay3Prog(STUDY_PWM_RUNOFF_TIME);	
		ClrFltcon();
        		
		for(g_HallStudy.StudyHallStats = 0;g_HallStudy.StudyHallStats<6; g_HallStudy.StudyHallStats++)
		{
			DatToPMANUALCON(HallStudySteps[g_HallStudy.StudyHallStats]);
			Delay3Prog(STUDY_PWM_RUNON_TIME);

			// read Hall			
			SquartStudy_HALL_Reg_Filter();		// g_BldcSquart.HallIO
			g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats] = g_HallStudy.HallIO;	
			g_HallStudy.ucPhaseSequence[g_HallStudy.HallIO] = g_HallStudy.StudyHallStats;		

			ManuDirOff();
			Delay3Prog(STUDY_PWM_RUNOFF_TIME);	
			ClrFltcon();
		}
		ChkHallData();
		if(0 == g_HallStudy.bHallError)
		{						// 无故障，填充数据，识别电机霍尔类型
			FillHallData();
			CheckMotorTpye();
		}
		if(0 == g_HallStudy.bHallError)	
		{
			g_HallStudy.bHallStudyFail = 0;
			g_HallStudy.bHallStudy = 0;
			break;	
			
		}	
	}

	g_HallStudy.StudyDuty = 0;
    WritePWMDuty(g_HallStudy.StudyDuty);
        if ((g_IoHall.Position[g_HallStudy.ucHallTable[0]] == g_HallStudy.ucHallTable[1]) \
       && (g_IoHall.Position[g_HallStudy.ucHallTable[1]] == g_HallStudy.ucHallTable[2])) 
    { 	// 查正转表格确认序列
        g_HallStudy.BackFlag = 0; 
    }
    else if ((g_IoHall.BackPosition[g_HallStudy.ucHallTable[0]] == g_HallStudy.ucHallTable[1]) \
            && (g_IoHall.BackPosition[g_HallStudy.ucHallTable[1]] == g_HallStudy.ucHallTable[2])) 
    {	// 查倒转表格确认序列
        g_HallStudy.BackFlag = 1;
    }


    Theta[0] = IQ15(30.0/180);
    for (g_HallStudy.StudyHallStats = 1;g_HallStudy.StudyHallStats<6;g_HallStudy.StudyHallStats++)
    {
        Theta[g_HallStudy.StudyHallStats] = Theta[g_HallStudy.StudyHallStats - 1] + IQ15(60.0/180);
				if(Theta[g_HallStudy.StudyHallStats] > IQ15(1))
				{
					Theta[g_HallStudy.StudyHallStats] -= IQ15(2);
				}
				else if(Theta[g_HallStudy.StudyHallStats] < IQ15(-1))
				{
					Theta[g_HallStudy.StudyHallStats] += IQ15(2);
				}	
    }
    // 处理角度(角度与驱动是固定)与hall
	g_HallStudy.StudyHallStats = 0;
	while (g_HallStudy.StudyHallStats < 3)
	{	// 角度与hall对应起来
        g_IoHall.Theta[g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats]] = Theta[g_HallStudy.StudyHallStats];
        g_IoHall.Theta[7 - g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats]] = Theta[g_HallStudy.StudyHallStats] - IQ15(180.0/180);
		if(g_IoHall.Theta[7 - g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats]] > IQ15(1))
		{
			g_IoHall.Theta[7 - g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats]] -= IQ15(2);
		}
		else if(g_IoHall.Theta[7 - g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats]] < IQ15(-1))
		{
			g_IoHall.Theta[7 - g_HallStudy.ucHallTable[g_HallStudy.StudyHallStats]] += IQ15(2);
		}	
        g_HallStudy.StudyHallStats++;
    }

//     PWMRLDEN = 0x55;
//     PWMCON0 |= 0x10;
//     PWMRLDEN = 0xAA;
    
    ReadIoHall();
}

#endif      // SENSORHALL_AUTOSTUDY

#if (( SENSORHALL_AUTOSTUDY == SENSORHALL_AUTOSTUDY_EN )&&( MOTORRUNMODE == HALLSQR || MOTORRUNMODE == HALLFOC  ))
void ReadIoHall(void)
{
    uint8 xdata HallCount,Temp;
//    InitHallData();
//----------------------------------------------------------
// 数据处理
//----------------------------------------------------------
//	60度电机, 处理霍尔电平变化端口
    if (g_HallStudy.bHallType)
    {
        HallCount = 0;
        while (HallCount < 8)
        {
            if ((0x10>>3) == g_IoHall.HighLow[HallCount])
            {      
                g_IoHall.HighLow[HallCount] = 0x00;
                g_IoHall.HighLow[7-HallCount] = (0x10>>3);
                HallCount = 8;
            } 
            HallCount++;           
        }
        HallCount = 0;
        while (HallCount < 8)
        {
            if ((0x10>>3) == g_IoHall.BackHighLow[HallCount])
            {      
                g_IoHall.BackHighLow[HallCount] = 0x00;
                g_IoHall.BackHighLow[7-HallCount] = (0x10>>3);
                HallCount = 8;
            } 
            HallCount++;           
        }
    }

//	g_HallStudy.BackFlag = 0;		// 默认方向一致
    HallCount = 0;
    while (HallCount < 8)
    {
        // 转动顺序与设置顺序相反 
        if (g_HallStudy.BackFlag)
        {	// 预估霍尔修改
            Temp = g_IoHall.Position[HallCount];
            g_IoHall.Position[HallCount] = g_IoHall.BackPosition[HallCount];
            g_IoHall.BackPosition[HallCount] = Temp;
			// 霍尔变化端口
            Temp = g_IoHall.Io[HallCount];
            g_IoHall.Io[HallCount] = g_IoHall.BackIo[HallCount];
            g_IoHall.BackIo[HallCount] = Temp;
			// 电平异或
            Temp = g_IoHall.HighLow[HallCount];
            g_IoHall.HighLow[HallCount] = g_IoHall.BackHighLow[HallCount];
            g_IoHall.BackHighLow[HallCount] = Temp;
        }
        g_IoHall.ThetaNext[HallCount] = g_IoHall.Theta[g_IoHall.Position[HallCount]];
        HallCount++;           
    }

// g_IoHallBkPo <- g_IoHall
	HallCount = 0;
	while (HallCount < 8)
	{	
		// io,backio
		g_IoHallBkPo.Io[HallCount] = g_IoHall.Io[HallCount];
		g_IoHallBkPo.BackIo[HallCount] = g_IoHall.BackIo[HallCount];
		// hl,backhl		
		g_IoHallBkPo.HighLow[HallCount] = g_IoHall.HighLow[HallCount];
		g_IoHallBkPo.BackHighLow[HallCount] = g_IoHall.BackHighLow[HallCount];		
		// Position	
		g_IoHallBkPo.Position[HallCount] = g_IoHall.Position[HallCount];
		g_IoHallBkPo.BackPosition[HallCount] = g_IoHall.BackPosition[HallCount];		
		// theta 		
		g_IoHallBkPo.Theta[HallCount] = g_IoHall.Theta[HallCount];
		g_IoHallBkPo.ThetaNext[HallCount] = (g_IoHall.ThetaNext[HallCount]); // + HIGH_SPEED_THETA);	
		HallCount++;	
	}
// g_IoHallBkNe <- g_IoHall
	HallCount = 0;
	while (HallCount < 8)
	{	
		// io,backio
		g_IoHallBkNe.Io[HallCount] = g_IoHall.BackIo[HallCount];
		g_IoHallBkNe.BackIo[HallCount] = g_IoHall.Io[HallCount];
		// hl,backhl		
		g_IoHallBkNe.HighLow[HallCount] = g_IoHall.BackHighLow[HallCount];	
		g_IoHallBkNe.BackHighLow[HallCount] = g_IoHall.HighLow[HallCount];	
		// Position	
		g_IoHallBkNe.Position[HallCount] = g_IoHall.BackPosition[HallCount];	
		g_IoHallBkNe.BackPosition[HallCount] = g_IoHall.Position[HallCount];			
		// theta
		g_IoHallBkNe.Theta[HallCount] = (g_IoHall.Theta[g_IoHall.Position[(HallCount)]]);
		g_IoHallBkNe.ThetaNext[HallCount] =  (g_IoHall.Theta[(HallCount)]);// - HIGH_SPEED_THETA);	
		HallCount++;
	}
	  
	HallreDefine();
}
#endif

//-------------------------------------


// 霍尔编码处理
void HallreDefine(void)  
{
	uint8  HallCount;

	if((g_MtCtrl.bDir == RUNREV))
	{
		HallCount = 0;
		while (HallCount < 8)
		{	
			// io,backio
			g_IoHall.Io[HallCount] = g_IoHallBkNe.Io[HallCount];
			g_IoHall.BackIo[HallCount] = g_IoHallBkNe.BackIo[HallCount];
			// hl,backhl		
			g_IoHall.HighLow[HallCount] = g_IoHallBkNe.HighLow[HallCount];
			g_IoHall.BackHighLow[HallCount] = g_IoHallBkNe.BackHighLow[HallCount];		
			// Position	
			g_IoHall.Position[HallCount] = g_IoHallBkNe.Position[HallCount];
			g_IoHall.BackPosition[HallCount] = g_IoHallBkNe.BackPosition[HallCount];
			// theta 
// 			g_IoHall.Theta[HallCount] = ((0x8000+THETA_N_DEG1) + (g_IoHallBkNe.Theta[HallCount]));	  		// 反转角度修正 +Dt 提前一些
// 			g_IoHall.ThetaNext[HallCount] = ((0x8000+THETA_N_DEG1) + (g_IoHallBkNe.ThetaNext[HallCount]));								
			HallCount++;	
		}
        
        g_IoHall.Theta[0] = 0;				
        g_IoHall.Theta[1] = IQ15(60.0/180) - (g_IoHallBkPo.Theta[1] -THETA_P_DEG1);
        g_IoHall.Theta[2] = IQ15(60.0/180) - (g_IoHallBkPo.Theta[2] -THETA_P_DEG1);
        g_IoHall.Theta[3] = IQ15(60.0/180) - (g_IoHallBkPo.Theta[3] -THETA_P_DEG1);
        g_IoHall.Theta[4] = IQ15(60.0/180) - (g_IoHallBkPo.Theta[4] -THETA_P_DEG1); 
        g_IoHall.Theta[5] = IQ15(60.0/180) - (g_IoHallBkPo.Theta[5] -THETA_P_DEG1);
        g_IoHall.Theta[6] = IQ15(60.0/180) - (g_IoHallBkPo.Theta[6] -THETA_P_DEG1);
        g_IoHall.Theta[7] = 0;          
		
	}
	else 		//if(BackHallFlag == 0)
	{
		HallCount = 0;
		while (HallCount < 8)
		{	
			// io,backio
			g_IoHall.Io[HallCount] = g_IoHallBkPo.Io[HallCount];
			g_IoHall.BackIo[HallCount] = g_IoHallBkPo.BackIo[HallCount];
			// hl,backhl		
			g_IoHall.HighLow[HallCount] = g_IoHallBkPo.HighLow[HallCount];
			g_IoHall.BackHighLow[HallCount] = g_IoHallBkPo.BackHighLow[HallCount];		
			// Position	
			g_IoHall.Position[HallCount] = g_IoHallBkPo.Position[HallCount];
			g_IoHall.BackPosition[HallCount] = g_IoHallBkPo.BackPosition[HallCount];
			// theta 
			g_IoHall.Theta[HallCount] = (g_IoHallBkPo.Theta[HallCount]-THETA_P_DEG1);				// 正传角度修正	- Dt 提前一些
//			g_IoHall.ThetaNext[HallCount] = (g_IoHallBkPo.ThetaNext[HallCount]-THETA_P_DEG1);	
			HallCount++;	
		}		
	}
	for (HallCount=0;HallCount<8;HallCount++)
	{    
			// next theta 
			g_IoHall.ThetaNext[HallCount] = g_IoHall.Theta[HallCount] + IQ15(60.0/180); 
			if( g_IoHall.ThetaNext[HallCount] > IQ15(1))
			{
				 g_IoHall.ThetaNext[HallCount] -= IQ15(2);
			}
			else if( g_IoHall.ThetaNext[HallCount] < IQ15(-1))
			{
				 g_IoHall.ThetaNext[HallCount] += IQ15(2);
			}	
	}
}	

