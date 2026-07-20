 /**
  ******************************************************************************
  * @file    MotorControl.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    14/07/20
  * @brief   电机控制算法主体，包括电机控制数据初始化，中断计算（FOC），辅助数据计算等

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

void CalcLapTime(void);
void CalcDynamicLdq(void);
/*=============================================================================*/
/* define varibles */

static uint8 xdata u8SysPrcState = 0;

motorctrl_t xdata g_MtCtrl;	
sysctrl_t   pdata g_Sysctrl;
motorbody_t xdata g_MtBody;
driverpara_t    xdata g_Driver;
driveradc_t     pdata g_DriverADC;

/**
  * @brief  电机控制数据初始化
  * @param  启动控制g_MtStart (@ref s_start)
  * @param  电机参数g_MtBody  (@ref motorbody_t)
  * @param  速度控制g_MtSpeed (@ref speed_t)
  * @param  驱动板数据g_Driver (@ref driverpara_t)
  * @param  Id/Iq控制g_MtIdqRef (@ref idqref_t)
  * @param  故障控制g_ErrCtrl (@ref e_ctrl)
  * @param  PID控制g_stPIDId、g_stPIDIq、g_stPIDSpeed (@ref PID32)
  * @param  弱磁控制g_MtFluxweak (@ref fluxweak_t)
  * @param  观测器控制g_RpEst (@ref estimate_t)

  * @retval None
  */
void MT_DataInit(void)
{
	g_MtStart.Boot.u8BootMode = ORITATIONMODE;
    g_MtStart.u8ControlMode = CONTROL_MODE;
    
#if ORITATIONMODE == BOOTID	
	g_MtStart.Boot.idInc = IQ(BOOT_ID_INC);
	g_MtStart.Boot.iqInc = IQ(BOOT_IQ_INC);
	g_MtStart.Boot.idMax = IQ(BOOT_ID_MAX);
	g_MtStart.Boot.iqMax = IQ(BOOT_IQ_MAX);
#endif	


#if ORITATIONMODE == HIGHFREQ
	g_MtStart.Boot.u8HFIBootStep = WAIT0;
//	g_MtStart.Boot.AmpVlot = IQdiv1(IQmpy1(VOLTAMP1_HFI,IQ(1.732)),DRIVER_VOLTAGE);
	g_MtStart.Boot.AmpVlot = IQ((VOLTAMP1_HFI*1.732)/DRIVER_VOLTAGE);
	g_MtStart.Boot.iDMax = 0;
	g_MtStart.Boot.iDMin = 0;
	g_MtStart.Boot.u16Timer1 = ANGLE_TIMER;
	g_MtStart.Boot.u16Timer2 = COMP_TIMER2;
#else
	g_MtStart.Boot.u16Timer1 = BOOT_TIMER1;
	g_MtStart.Boot.u16Timer2 = BOOT_TIMER2;	    
#endif
	g_MtStart.Boot.u16PWMduty1 = (uint16)BOOT_DUTY1;
	g_MtStart.Boot.u16PWMduty2 = (uint16)BOOT_DUTY2;
    

	g_MtStart.Openloop.idInc = IQ(OPEN_LOOP_ID_INC);
	g_MtStart.Openloop.iqInc = IQ(OPEN_LOOP_IQ_INC);
	g_MtStart.Openloop.idMax = IQ(OPEN_LOOP_ID_MAX);
	g_MtStart.Openloop.iqMax = IQ(OPEN_LOOP_IQ_MAX);
	g_MtStart.Openloop.u16Timer = OPEN_LOOP_RUN_TIME;
    
	g_MtStart.Charge.u16PWMduty = (uint16)CHARGE_DUTY;
	g_MtStart.Charge.u16Timer1 = CHARGE_WAITETIMER;
	g_MtStart.Charge.u16Timer2 = CHARGE_TIMER;	    


	
    g_MtBody.u8Type = M_TYPE;
    g_MtBody.u8PF =  M_PF;
    g_MtBody.Ld	= IQ(M_LD);
    g_MtBody.LdBHi = IQ(M_LD_BH_I);
    g_MtBody.LdBHKu	= IQ(M_LD_BH_KU);
    g_MtBody.LdBHKd	= IQ(M_LD_BH_KD);
    g_MtBody.Lq	=  IQ(M_LQ);
    g_MtBody.LqBHi = IQ(M_LQ_BH_I);
    g_MtBody.LqBHKu = IQ(M_LQ_BH_KU);
    g_MtBody.LqBHKd = IQ(M_LQ_BH_KD);
    g_MtBody.MOI = IQ(M_INERTIA);	
    g_MtBody.dPF = IQ(1.0/M_PF);
    g_MtBody.u16MotorCurrent = M_CURRENT;	
    g_MtBody.u16MotorVoltage = M_VOLTAGE;	
    g_MtBody.u16MotorFreq = M_FREQ;	
        
    g_Sysctrl.u16PWMP = (uint16)PWMP_INIT;
    g_Sysctrl.u16PWMFreq = PWM_FREQ*10/(POSTP_INIT+1);
// 	g_Sysctrl.u16PWMFreq = PWM_FREQ/(POSTP_INIT+1);
				
        
#if VOLTAGE_MODE == VOLTAGE_UMO
    g_MtParaUmo.Rs = IQ7(M_RS);	
    g_MtParaUmo.KE	= IQ(M_KE);		// V1.7更新
	g_MtParaUmo.FM = IQ(M_KE*1000.0/6283);	
#endif    

	g_MtIdqRef.IdMax = IQ(ID_MAX);
	g_MtIdqRef.IqMax = IQ(IQ_MAX);    
	g_MtIdqRef.IdqRefLPF_K = IQ(IDQ_LPF_K);
	g_MtIdqFed.IdqFedLPF_K = IQ(IDQ_LPF_K);

	g_MtVdq.VdqLPF_K = IQ(VDQ_LPF_K);
    
    g_RpEst.MaxSpd = IQ(MAX_SPEED);
    g_RpEst.MinSpd = IQ(MIN_SPEED);	
    
    
   	g_MtSpeed.KpInc = IQ(SPEED_KP_INC); 
	g_MtSpeed.KiInc = IQ(SPEED_KI_INC); 
	g_MtSpeed.KpSet = IQ(SPEED_PI_KP);
	g_MtSpeed.KiSet = IQ(SPEED_PI_KI);
	
	g_MtSpeed.FreqEstLPF_K = IQ(FREQ_EST_LPF_K);
                
    g_MtSpeed.FreqInc = IQ(10.0/(1000*ADD_TIMER));			//10ms update, so 10/ADD_TIMER
    g_MtSpeed.FreqDec = IQ(10.0/(1000*DEC_TIMER));			//10ms update  
   
    
  	g_MtSpeed.Freq1Comp = IQ(ANGLECOMP_F1);
	g_MtSpeed.Freq2Comp = IQ(ANGLECOMP_F2);
	g_MtSpeed.Coef1Comp = IQ(ANGLECOMP_C1);
	g_MtSpeed.Coef2Comp = IQ(ANGLECOMP_C2);

    g_MtSpeed.StartFreq = IQ(START_FREQ);	
	g_MtSpeed.FreqTarget = 0;
	g_MtSpeed.LowThreshold = IQ(LOWSPEED_THRESHOLD);
 
 	g_MtSpeed.IdStartThreshold = IQ(IDCTRL_FREQ);
	g_MtSpeed.idqFreqThreshold = IQ(IDQKP_FREQ);

#if FLUXWEAKENABLE
	g_MtFluxweak.u8Valid = FLUXWEAKENABLE;
	g_MtFluxweak.KmSet = IQ(FLUXWK_MOD);
	g_MtFluxweak.Kp = IQ(FW_KP);
	g_MtFluxweak.Ki = IQ(FW_KI);
	g_MtFluxweak.Idmax = IQ(FW_IDMAX * ID_MAX);
#endif    
    
#if MTPAENABLE
	g_CMEff.u8Valid = MTPAENABLE;
#endif
	
	g_OLCtrl.VdqOvlRatio = IQ(OL_VOL);
	g_OLCtrl.OVLRefMin = IQ(OL_MINFREQ);
    
	// V1.7更新，需要更新哪些参数，可由用户添加判断代码，模板中只是把数据读出，是否需要更新由用户确定
    #if CFG_MPI_ENABLE
	#if (M_RS_SRC==1)||(M_LD_SRC==1)||(M_LQ_SRC==1)||(M_KE_SRC==1)
				Mpi_Read_E2Block();					
	#endif	
	////用户增加是否更新参数的判断代码////
	
	//////////////////////////////////////
	
	#if (M_RS_SRC==2)||(M_LD_SRC==2)||(M_LQ_SRC==2)||(M_KE_SRC==2)		
			if (g_stMpiRsGetFlag)
					g_MtParaUmo.Rs =g_stMpiRsEst>>7;		// Q14->Q7, R			
			if (g_stMpiLdGetFlag)
					g_MtBody.Ld = g_stMpiLdEst; //IQ14mpy1(g_stMpiLdEst,IQ(0.001));		// Q14*Q24>>14=Q24, mH->H																					
			if (g_stMpiLqGetFlag)
					g_MtBody.Lq = g_stMpiLqEst; //IQ14mpy1(g_stMpiLqEst,IQ(0.001));		// Q24, H																			
			if (g_stMpiKeGetFlag)
					g_MtParaUmo.KE = g_stMpiKeEst;		// Q24->Q24, Vp/Hz			
	#endif
	
    #endif
		
#if VOLTAGE_MODE == VOLTAGE_UMO
        // V1.7更新，区分了Ke和Fm，其中设定是Ke，Fm需要计算
		g_MtParaUmo.FM = (_iq)(g_MtParaUmo.KE*1000.0/6283);
#endif            


#if 0	
	g_ErrCtrl.IacMax = IQ(AC_BUS_OVER_CURRENT);
	g_ErrCtrl.VacMax = IQ(AC_BUS_OVER_VOLTAGE);
	g_ErrCtrl.VacMin = IQ(AC_BUS_UNDER_VOLTAGE);
	g_ErrCtrl.VacStop = IQ(AC_BUS_STOP_VOLTAGE);
	g_ErrCtrl.wrMax =  IQ(SPEED_ERR_MAX);
	g_ErrCtrl.EstMin = IQ(EST_SPEED_ERR_MIN);
    	
	g_ErrCtrl.ixTime    = CM_OC_DETECT_TIME; 
	g_ErrCtrl.IacTime   = AC_OC_DETECT_TIME; 
	g_ErrCtrl.VacOvTime	= AC_OV_DETECT_TIME;
	g_ErrCtrl.VacUnTime = AC_UV_DETECT_TIME;
	g_ErrCtrl.VacStopTime	= AC_STOP_DETECT_TIME;
	g_ErrCtrl.VdcOvTime = DC_OV_DETECT_TIME;
	g_ErrCtrl.VdcUnTime = DC_UV_DETECT_TIME;
	g_ErrCtrl.wrTime = SPEED_ERR_DETECT_TIME;
	g_ErrCtrl.EstTime = EST_SPEED_ERR_DETECT_TIME;
	g_ErrCtrl.iqZeroTime = IQ_0_ERR_DETECT_TIME;	
    
    g_ErrCtrl.VdcMax = IQ(DC_BUS_OVER_VOLTAGE);
    g_ErrCtrl.VdcMin = IQ(DC_BUS_UNDER_VOLTAGE);
    g_ErrCtrl.ixMax  = IQ(CM_OVER_CURRENT);    
#endif	

	g_Driver.u16DriverVoltage = DRIVER_VOLTAGE;
	g_Driver.u16DriverCurrent = DRIVER_CURRENT;
	g_DriverADC.VdcLPF_K = IQ(VDC_LPF_K);


	g_DriverADC.PowerLPF_K = IQ(POWER_LPF_K);
//	g_DriverADC.IacLPF_K = IQ(IAC_LPF_K);	

	g_DriverADC.VdcOffset = MT_VDCOFFSET;
	g_DriverADC.VdcScale = IQ(MT_VDCSCALE/DRIVER_VOLTAGE);	
	
	g_DriverADC.VacOffset = (_iq)MT_VACOFFSET;
	g_DriverADC.VacScale = IQ(MT_VACSCALE/DRIVER_VOLTAGE/1.414);	
	
	g_DriverADC.IacOffset = (_iq)MT_IACOFFSET;
//	g_DriverADC.IacScale = IQ(MT_VACSCALE/DRIVER_CURRENT);	
	
		
	
    g_MtCur.IuScale = IQ10((MT_ISCALE)/(M_CURRENT));
	g_MtCur.IuOffset = (_iq)MT_IOFFSET;
	g_MtCtrl.bDir = RUNDIR;
	g_MtCtrl.bStopMode = STOP_MODE;
	
}

/*=============================================================================
Function Name: 	MT_CtrlInit ( in power on initial )   
Description:	all data initial

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  控制数据初始化包括数据初始化@ref MT_DataInit以及数据归一化计算, 上电运行一次
  * @param
  * @param

  * @retval None
  */
void MT_CtrlInit()
{
	MT_DataInit();
	Motor_DataScale();	
	InitErrorProcess();
	InitHall();
	FanControlInit();        
}

/*=============================================================================
Function Name: 	MT_CtrlInit ( in run initial )   
Description:	motor data initial when start up

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  控制数据初始化,类似@ref MT_DataInit，每次运行前都初始化数据
  * @param
  * @param

  * @retval None
  */
void MT_DataReset()
{
	 _iq TempReg;
    TempReg = g_DriverADC.VdcRev;//IQdiv1(IQ(1),g_DriverADC.VdcSteady);
//    if(TempReg > IQ(1.5))
//    {
//        TempReg = IQ(1.5);
//    }
//    else if(TempReg < IQ(0.5))
//    {
//        TempReg = IQ(0.5);
//    }
	g_MtStart.Boot.u16PWMduty1 = (uint16)IQmpy1((_iq)BOOT_DUTY1,TempReg);
    if(g_MtStart.Boot.u16PWMduty1 > g_Sysctrl.u16PWMP)
    {
        g_MtStart.Boot.u16PWMduty1 = g_Sysctrl.u16PWMP;
    }
	g_MtStart.Boot.u16PWMduty2 = (uint16)IQmpy1((_iq)BOOT_DUTY2,TempReg);
    if(g_MtStart.Boot.u16PWMduty2 > g_Sysctrl.u16PWMP)
    {
        g_MtStart.Boot.u16PWMduty2 = g_Sysctrl.u16PWMP;
    }	
// #endif  
//     g_MtStart.Openloop.iqMax = g_MtStart.Openloop.iqMaxInit;
#if VOLTAGE_MODE == VOLTAGE_UMO    
    g_MtBody.Rscale = IQ7mpy1(g_MtParaUmo.Rs,g_MtScale.RL_R2N);    //q24
#endif    
    g_MtBody.Ldscale = IQmpy1(g_MtBody.Ld,g_MtScale.RL_R2N);   //q24
    g_MtBody.Lqscale = IQmpy1(g_MtBody.Lq,g_MtScale.RL_R2N);   //q24
	
    /* calculate PWM cycle (seconds) */
    /* 1 / PWM Frequency        */
   TempReg = IQdiv1(10,g_Sysctrl.u16PWMFreq);			//100times 2 real
   g_Sysctrl.PWMCycle = TempReg;  

//	#if MOTORRUNMODE == SENSORLESSFOC
		InitSMO();
//	#endif
	#if MOTORRUNMODE == SENSORLESSHFI || ORITATIONMODE == HIGHFREQ
		InitHFI();
	#endif
#if ORITATIONMODE == HIGHFREQ
	g_MtStart.Boot.u8HFIBootStep = WAIT0;
//	g_MtStart.Boot.AmpVlot = IQdiv1(IQmpy1(VOLTAMP1_HFI,IQ(1.732)),DRIVER_VOLTAGE);
	g_MtStart.Boot.AmpVlot = IQ((VOLTAMP1_HFI*1.732)/DRIVER_VOLTAGE);
	g_MtStart.Boot.u16Timer1 = ANGLE_TIMER;
	g_MtStart.Boot.u16Timer2 = COMP_TIMER2;
	g_MtStart.Boot.iDMax = 0;
	g_MtStart.Boot.iDMin = 0;
#endif
    InitPID();	
    g_MtSpeed.FreqRef = 0;		
    HallreDefine();
    Reset_Hall();
    g_RpEst.PLLKp = IQ(PLLKP);
    g_RpEst.PLLKi = IQ(PLLKI);
    g_RpEst.Theta = (int16)g_HallRun.Theta;
    g_RpEst.PLLWrint = g_HallRun.HallSpeed;
    g_RpEst.SmoH = IQ(1.0);	
    g_MtSpeed.FreqRef = g_HallRun.HallSpeed+IQ(0.01);
    /* Kp,Ki for PI control */
    g_Idqctrl.idqCtrlKd = IQ(0.5); 
	g_MtSpeed.FreqEstSteady = 0;
//   
   
}

/*=============================================================================
Function Name: 	PWM_ISR ( in pwm init )   
Description:	PWM interrupt 
							current sample and FOC caculation

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  电机控制中断程序（PWM中断），进行FOC计算
            FOC计算包括：ADC采样、电流滤波（解耦）、CLARK变换、PARK变换、Id/Iq环调节、Ud/Uq电压计算，观测器、IPARK变换、SVPWM生成、移相(仅单电阻)、电流采样触发点计算(仅单电阻）
  * @param
  * @param

  * @retval None
  */
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif

void PWM_ISR()
{  
	uint16 u16Temp;
	AdcSample_MtCur();	
				g_RpEst.Freq = ((g_HallRun.Theta<<16) - (((int32)g_RpEst.Theta)<<16))>>7;
				PWM_SMOEstimate();
	if(g_MtCtrl.bPWMOn == SH_TRUE)
	{
		//clark, 3->2   
		if(g_MtCtrl.bDir == RUNREV)
		{
//			g_RpEst.Ialpa = IQmpy(g_MtCur.Iu[1],IQ_SQRT_3_2);    
//			g_RpEst.Ibeta = IQmpy(g_MtCur.Iu[0] - g_MtCur.Iu[2],IQ_SQRT_0_5);
			g_RpEst.Ialpa = g_MtCur.Iu[1];   
			g_RpEst.Ibeta = IQmpy(g_MtCur.Iu[0] - g_MtCur.Iu[2],IQ(0.57735));				
		}
		else
		{
//			g_RpEst.Ialpa = IQmpy(g_MtCur.Iu[0],IQ_SQRT_3_2);   
//			g_RpEst.Ibeta = IQmpy(g_MtCur.Iu[1] - g_MtCur.Iu[2],IQ_SQRT_0_5);
			g_RpEst.Ialpa = g_MtCur.Iu[0];   
			g_RpEst.Ibeta = IQmpy(g_MtCur.Iu[1] - g_MtCur.Iu[2],IQ(0.57735));			
		}
	
		//park
		g_stPIDId.Fdb = IQ15mpy(g_RpEst.Ialpa,g_RpEst.cosTheta) + IQ15mpy(g_RpEst.Ibeta,g_RpEst.sinTheta);
		g_stPIDIq.Fdb = IQ15mpy(g_RpEst.Ibeta,g_RpEst.cosTheta) - IQ15mpy(g_RpEst.Ialpa,g_RpEst.sinTheta); 

		#if ORITATIONMODE == HIGHFREQ
		if(g_MtStart.Boot.u8HFIBootStep == COMP)
		{
			if(g_stPIDId.Fdb > g_MtStart.Boot.iDMax)
				g_MtStart.Boot.iDMax = g_stPIDId.Fdb;
			else if(g_stPIDId.Fdb < g_MtStart.Boot.iDMin)
				g_MtStart.Boot.iDMin = g_stPIDId.Fdb;
		}
		#endif
		
		
			#if ORITATIONMODE == HIGHFREQ
            if(SystemMode == MODE_BOOT)
            {
                if(g_MtStart.Boot.u8HFIBootStep != COMP)
                {	
                    g_HFI.iqIn = g_stPIDIq.Fdb << (BPFQ-14);
                    PWM_HFIEstimate();                   
                }
                PWM_HFInject();
            }
            #endif
		PWM_iqCombine();
		
		PWM_CurrentPI();
		
		PWM_CalcVdqParas();	
			// V1.7更新，Ke和Online在ISR中单独处理，但两者不能同时处理
			#if (CFG_KE_ENABLE || CFG_ONLINE_ENABLE)
			if((g_stMpiState==STATE_MPI_FLUX)&&(SystemCMD==emCommenRun))
			{
				Mpi_Flux_ISR();			
			}
			else if((g_stMpiState==STATE_MPI_ONLINE)&&(SystemCMD==emCommenRun))	
			{
				Mpi_Online_ISR();
			}
			#endif
			/////////////////////////
				
				
		ADC_ForceReset();	
        
		PWM_Goniometer();   
    /* Ipark calculation */ 
		g_RpEst.Ualpa = IQ15mpy(g_Vdqref.VdRef,g_RpEst.cosTheta) - IQ15mpy(g_Vdqref.VqRef,g_RpEst.sinTheta);
        g_RpEst.Ubeta = IQ15mpy(g_Vdqref.VqRef,g_RpEst.cosTheta) + IQ15mpy(g_Vdqref.VdRef,g_RpEst.sinTheta); 

		PWM_MODIFY_EN();
    PWM_Svpwm(); 
    Pwm_DutyUVW();
	if(g_MtCtrl.bDir == RUNREV)
	{
		u16Temp = (uint16)PWM0D_16;  
		PWM0D_16 = PWM1D_16;
		PWM1D_16 = u16Temp;
		u16Temp = (uint16)PWM01D_16;  
		PWM01D_16 = PWM11D_16;
		PWM11D_16 = u16Temp;		 
	}
		/*single sensor sample*/
    PhaseChange();  		
		ADsampleSet();
		PWM_RELOAD_EN();
		PWM_VSPeakMonitor();
	}	
	else
	{
		ADC_ForceReset();
	}
	AdcSample_Driver();
	
}

/*=============================================================================
Function Name: 	MLP_DataUpdate ( in 2ms loop )   
Description:	MCU interface data update (parameter update) 

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  辅助数据计算及滤波
  * @param
  * @param

  * @retval None
  */
void TM_DataUpdate(void)
{
    _iq  TempReg1, TempReg2;           
			/* calculate the compressor current (IRMS) */
			TempReg1 = IQmode1(g_MtIdqFed.IdFedSteady , g_MtIdqFed.IqFedSteady);
//			TempReg1 = IQmpy1(TempReg1,IQ(1/CORDIC_K));
			g_Sysctrl.Irms = IQmpy1(TempReg1, IQ(0.57735));			
			 
			 /* calculate the compressor power */
			TempReg1 = IQmpy1(g_MtIdqRef.IdRefSteady, g_Vdqref.VdRef);
			TempReg2 = IQmpy1(g_MtIdqRef.IqRefSteady, g_Vdqref.VqRef);
			TempReg1 = TempReg1 + TempReg2;

			/* motor power LPF */
			TempReg2 = TempReg1 - g_Sysctrl.Power;
			g_Sysctrl.Power += IQmpy1(TempReg2, g_DriverADC.PowerLPF_K);

      /* calculate running speed (unit: 0.1Hz) for system control	    */

			g_MtSpeed.FreqEstReal = (uint16)IQmpy1(g_MtSpeed.FreqEstSteady,g_MtScale.Freq_N2R); 
            TempReg1 = IQmpy1(g_MtScale.Freq_N2R*60,g_MtBody.dPF); 
            g_MtSpeed.SpeedEstReal = (uint16)IQmpy1(TempReg1,g_MtSpeed.FreqEstSteady);  
// 			g_MtSpeed.SpeedEstReal = IQmpy1(IQ8mpy1(g_MtSpeed.FreqEstReal,IQ8(60)),g_MtBody.dPF);  

}	

/*=============================================================================
Function Name: 	MLP_DataUpdate ( in main loop )   
Description:	Function Control, control data update

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/


/**
  * @brief  辅助计算：速度环KpKi系数的分段计算、LdLq电感在线修正、机械频率计算、电机转速给定计算
  * @param
  * @param

  * @retval None
  */
void MLP_SysCtrl(void)
{
    
    switch (u8SysPrcState)
    {
    	case 0:

            /* get the gain of Ki and Kp (speed PI) */ 
            MLP_GetSpeedGain();

            /* calculate best id-id from id-iq data table	*/
#if MTPAENABLE    		
            MLP_GetBestId();
#endif        
            
    	    u8SysPrcState ++;

    	    break;

    	case 1:         
			
            /* calculate lap time every turn */
            CalcLapTime();
            
            u8SysPrcState ++;

    	    break;

    	case 2:
    	    
            /* calculate dynamic inductance (Ld, Lq)	*/
            CalcDynamicLdq();
    		
    	    u8SysPrcState++;

    	    break;
    
    	default:
				
					// V1.7更新，Rs、Ls、Ke时需要屏蔽此功能，Online不需要屏蔽此功能
					if (SystemCMD != emCommenIdent)		
					{
#if CFG_MPI_ENABLE                        
                        if(g_stMpiComand!=MpiCommenKe)
                            MLP_GetFanSpeed();
#else                        
                            MLP_GetFanSpeed();
#endif                        
					}
			
    	    u8SysPrcState = 0;
            
    	    break;
    }
}	


/*=============================================================================
Function Name: 	CalcLapTime ( in main loop )   
Description:	Calculate PWM times per turn  

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  电机机械频率计算
  * @param
  * @param

  * @retval None
  */
void CalcLapTime(void)
{
    uint16 u16Temp;   
   
    if (g_MtSpeed.FreqRefReal > 0)
    {
        u16Temp = (uint16)IQ0div1(g_Sysctrl.u16PWMFreq*100, g_MtSpeed.FreqRefReal);
        if (u16Temp > 62800)
        {
            u16Temp = 62800;
        }
        else if (u16Temp < 5)
        {
            u16Temp = 5;
        }         
     }
     else
     {
        u16Temp = 62800;
     }
     g_Sysctrl.LapTime = u16Temp;

}	

/*=============================================================================
Function Name: 	CalcDynamicLdq ( in main loop )   
Description:	Calculate dynamic Ld,Lq accroding to id/iq	

Input:      
Return:		 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  D轴Q轴电感根据电流做在线修正
  * @param
  * @param

  * @retval None
  */
void CalcDynamicLdq(void)
{
    _iq TempReg;
    
    /* calculate dynamic Ld */
    TempReg = g_MtIdqRef.IdRefSteady;
    if (TempReg < g_MtBody.LdBHi)
    {
#if VOLTAGE_MODE == VOLTAGE_UMO        
    	g_MtParaUmo.LdDynamic = g_MtBody.Ld;
#endif        
    }
    else
    {
    	TempReg = IQdiv1(g_MtBody.LdBHKd, TempReg);
#if VOLTAGE_MODE == VOLTAGE_UMO
        g_MtParaUmo.LdDynamic = g_MtBody.LdBHKu + TempReg;
#endif        
    }
    
    /* calculate dynamic Lq */
    TempReg = g_MtIdqRef.IqRefSteady;
    if (TempReg < 0)
    {
        TempReg = -TempReg;
    }
    
    if (TempReg < g_MtBody.LqBHi)		//LqBHi q20
    {
#if VOLTAGE_MODE == VOLTAGE_UMO
    	g_MtParaUmo.LqDynamic = g_MtBody.Lq;	//Lq q24,LqDynamic q24
#endif        
    }
    else
    {
    	TempReg = IQdiv1(g_MtBody.LqBHKd, TempReg);   //LqBHKd Q24,TempReg Q20
#if VOLTAGE_MODE == VOLTAGE_UMO
        g_MtParaUmo.LqDynamic = g_MtBody.LqBHKu + TempReg;
#endif        
    }
    
}
