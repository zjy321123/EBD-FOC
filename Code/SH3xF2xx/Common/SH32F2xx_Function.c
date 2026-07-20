/**
  ******************************************************************************
  * @file   Sh79F2201.c
  * @author  MT
  * @brief   This file provides function relation with chip type.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"

#define DEBUG 0

extern _iq Adctemp[3];
_iq Adctemp[3];
//svpwm_t   g_Svpwm;
PID32     idata g_stPIDId;
PID32     idata g_stPIDIq;
PID32     xdata      g_stPIDSpeed;
slope_t		xdata      g_Slope;
sat_t     xdata      g_Sat;
add_t     xdata      g_Add;

SVPWMDQ  g_Svpwm;

uint16 AdcNSampleFilter(uint16* pSrc);


/*=====================================================================================================																
Function Name: 	initsmo ( in initial.c )   
Description:	initializa smo const value 

Input:      type smo_estimate          
Return:		  no								

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/07/20 shawn    Just build the function																	
=====================================================================================================*/

void InitSMO(void)
{  	
//     g_RpEst.MaxSpd = IQ(MAX_SPEED);
//     g_RpEst.MinSpd = IQ(MIN_SPEED);	
    g_RpEst.Theta = 0;	
    g_RpEst.Freq = 0;	
		
		g_RpEst.TsFreq = IQmpy1(IQ15div1(g_MtBody.u16MotorFreq,500),g_Sysctrl.PWMCycle); //Q15

}

/*=============================================================================
Function Name: 	InitPID( in run loop)   
Description:	  PID data initial 

Input:   g_stPIDIq,g_stPIDIq,g_stPIDSpeed
Return:  

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
1.6   2023/01/30 joseph   Modify PI parameter setting scheme
=============================================================================*/
void InitPID()    
{
	_iq	TempReg;
	TempReg = 0;
//Initialize the PID module for Id 
//	g_stPIDId.Kp = IQ(0.2);
//	g_stPIDId.Ki = IQ(0.02);
	g_stPIDId.Ref = 0;
	g_stPIDId.Fdb = 0;
	g_stPIDId.Ui = 0;
  g_stPIDId.unUi.i32Ui = 0;
	g_stPIDId.Out = 0;
	 
// Initialize the PID module for Iq 
//	g_stPIDIq.Kp = IQ(0.2);
//	g_stPIDIq.Ki = IQ(0.02);	
	g_stPIDIq.Ref = 0;
	g_stPIDIq.Fdb = 0;
	g_stPIDIq.Ui = 0;
  g_stPIDIq.unUi.i32Ui = 0;
	g_stPIDIq.Out = 0;
	
// Initialize the PID module for speed
//	g_stPIDSpeed.Kp = IQ(0.2);
//	g_stPIDSpeed.Ki = IQ(0.02);	
	g_stPIDSpeed.Ref = 0;
	g_stPIDSpeed.Fdb = 0;
	g_stPIDSpeed.Ui = 0;
  g_stPIDSpeed.unUi.i32Ui = 0;    
	g_stPIDSpeed.Out = 0;

// V1.7更新：算法修正，定义修改，具体参考使用说明

/*@Original PI parameter setting scheme, only by motor inductor argument@*/
	/*
	TempReg = IQmpy1(IQ10(g_Sysctrl.u16PWMFreq*10),g_MtScale.V_R2N); 		//	Q10
	TempReg = IQ14mpy1(g_MtBody.Ld, TempReg);       //q20    	
	if(TempReg < IQ20(0.01))
	{
		TempReg = IQ20(0.01);
	}
	
	g_stPIDId.Kp = IQ20mpy1(TempReg,IQ(PID_ID_KP)); //q24
	g_stPIDId.Ki = IQ20mpy1(TempReg, IQ(PID_ID_KI));   //q24          

	TempReg = IQmpy1(IQ10(g_Sysctrl.u16PWMFreq*10),g_MtScale.V_R2N);  		
	TempReg = IQ14mpy1(g_MtBody.Lq, TempReg);  
	
	if(TempReg < IQ20(0.01))
	{
		TempReg = IQ20(0.01);
	}
	
	g_stPIDIq.Kp = IQ20mpy1(TempReg,IQ(PID_IQ_KP)); 
	g_stPIDIq.Ki = IQ20mpy1(TempReg, IQ(PID_IQ_KI));	
	*/
	
/*@New PI parameter setting scheme,  by motor inductor and resistor arguments@*/
	//
	#if PID_ID_KP_SRC == 0
			TempReg = IQmpy1(IQ10(g_Sysctrl.u16PWMFreq*10),g_MtScale.RL_R2N); 		//	Q10??g_Sysctrl.u16PWMFreq*10?????¨?????¨??Hz??????????1/10
			TempReg = IQ4mpy1(IQ4(2.5),TempReg); 		//	Q10?? ????Kp?ò×?°???1/4???í?è??
			TempReg = IQ14mpy1(g_MtBody.Ld, TempReg);       //q20    	, g_MtBody.Ld:Q24
			if(TempReg < IQ20(0.01))
			{
				TempReg = IQ20(0.01);
			}				
			g_stPIDId.Kp = IQ20mpy1(TempReg,IQ(PID_ID_KP_BW_ADJUST)); //q24
			
	#else
			g_stPIDId.Kp = IQ(PID_ID_KP_REAL_VALUE);
	#endif

	#if PID_ID_KI_SRC == 0			
			TempReg = IQ14mpy1(IQ10(0.1),g_MtScale.RL_R2N); 		//	Q20?? ????Ki?ò×?°???1/10???í?è??
			TempReg = IQ7mpy1(g_MtParaUmo.Rs, TempReg);       //q20  , g_MtParaUmo.Rs:Q7			
			if(TempReg < IQ20(0.01))
			{
				TempReg = IQ20(0.01);
			}		
			g_stPIDId.Ki = IQ20mpy1(TempReg, IQ(PID_ID_KI_BW_ADJUST));   //q24          
	#else
			g_stPIDId.Ki = IQ(PID_ID_KI_REAL_VALUE);		
	#endif
				
#if PID_IQ_KP_SRC == 0					
			TempReg = IQmpy1(IQ10(g_Sysctrl.u16PWMFreq*10),g_MtScale.RL_R2N); 		//	Q10
			TempReg = IQ4mpy1(IQ4(2.5),TempReg); 		//	Q10		
			TempReg = IQ14mpy1(g_MtBody.Lq, TempReg);       //q20    	, g_MtBody.Lq:Q24
			if(TempReg < IQ20(0.01))
			{
				TempReg = IQ20(0.01);
			}	
			g_stPIDIq.Kp = IQ20mpy1(TempReg,IQ(PID_IQ_KP_BW_ADJUST)); //q24
	#else
			g_stPIDIq.Kp = IQ(PID_IQ_KP_REAL_VALUE);	
	#endif			

	#if PID_IQ_KI_SRC == 0			
			TempReg = IQ14mpy1(IQ10(0.1),g_MtScale.RL_R2N); 		//	Q20
			TempReg = IQ7mpy1(g_MtParaUmo.Rs, TempReg);       //q20  , g_MtParaUmo.Rs:Q7
			if(TempReg < IQ20(0.01))
			{
				TempReg = IQ20(0.01);
			}		
			g_stPIDIq.Ki = IQ20mpy1(TempReg, IQ(PID_IQ_KI_BW_ADJUST));   //q24  
	#else
			g_stPIDIq.Ki = IQ(PID_IQ_KI_REAL_VALUE);			
	#endif				
		//
		
}
/*=============================================================================
Function Name: 	PIDId( in pwm interrupt)   
Description:	  id control PID

Input:   g_stPIDId.Ref,g_stPIDId.Fdb
Return:  g_stPIDId.Out

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //?ú????
#endif

void PIDId()
{
#if IDPIDMODE == PIDPOS	
	_iq i16Error;
	
    if(g_DriverADC.VdcRev < IQ(1.2))
        i16Error = IQmpy((g_stPIDId.Ref - g_stPIDId.Fdb),g_DriverADC.VdcRev);
    else
        i16Error = IQmpy((g_stPIDId.Ref - g_stPIDId.Fdb),IQ(1.2));
//	if(i16Error < IQ(0.2) && i16Error > IQ(-0.2)) 
	{
//		g_stPIDId.unUi.i32Ui += IQmpy(g_stPIDId.Ki,i16Error);
//		if(g_stPIDId.unUi.i32Ui > IQ(PID_ID_OUTMAX))
//		{
//			g_stPIDId.unUi.i32Ui = IQ(PID_ID_OUTMAX);
//		}
//		else if(g_stPIDId.unUi.i32Ui < IQ(PID_ID_OUTMIN))
//		{
//			g_stPIDId.unUi.i32Ui = IQ(PID_ID_OUTMIN);
//		}		
//		g_stPIDId.Ui = g_stPIDId.unUi.i32Ui;
		g_stPIDId.Ui += IQmpy(g_stPIDId.Ki,i16Error);
		if(g_stPIDId.Ui > IQ(PID_ID_OUTMAX))
		{
			g_stPIDId.Ui = IQ(PID_ID_OUTMAX);
		}
		else if(g_stPIDId.Ui < IQ(PID_ID_OUTMIN))
		{
			g_stPIDId.Ui = IQ(PID_ID_OUTMIN);
		}
	}
//		g_stPIDId.Out = IQmpy(g_stPIDId.Kp,i16Error);
		g_stPIDId.Out = IQmpy(g_stPIDId.Kp,i16Error) + g_stPIDId.Ui;
//		g_stPIDId.Out += g_stPIDId.Ui;
		if(g_stPIDId.Out > IQ(PID_ID_OUTMAX))
		{
			g_stPIDId.Out = IQ(PID_ID_OUTMAX);
		}
		else if(g_stPIDId.Out < IQ(PID_ID_OUTMIN))
		{
			g_stPIDId.Out = IQ(PID_ID_OUTMIN);
		}
#elif IDPIDMODE == PIDINC
	_iq i16Error,i16ErrorTemp;

    if(g_DriverADC.VdcRev < IQ(1.2))
        i16ErrorTemp = IQmpy((g_stPIDId.Ref - g_stPIDId.Fdb),g_DriverADC.VdcRev);
    else
        i16ErrorTemp = IQmpy((g_stPIDId.Ref - g_stPIDId.Fdb),IQ(1.2));
  i16Error = i16ErrorTemp - g_stPIDId.Ui;
	g_stPIDId.Ui = i16ErrorTemp;
	
	g_stPIDId.unUi.i32Ui += IQmpy(g_stPIDId.Kp,i16Error);
  g_stPIDId.unUi.i32Ui += IQmpy(g_stPIDId.Ki,i16ErrorTemp);
	if(g_stPIDId.unUi.i32Ui > IQ(PID_ID_OUTMAX))
	{
		g_stPIDId.unUi.i32Ui = IQ(PID_ID_OUTMAX);
	}
	else if(g_stPIDId.unUi.i32Ui < IQ(PID_ID_OUTMIN))
	{
		g_stPIDId.unUi.i32Ui = IQ(PID_ID_OUTMIN);
	}	
	g_stPIDId.Out = g_stPIDId.unUi.i32Ui;

#else
	g_stPIDId.Out = 0;
#endif 
}
/*=============================================================================
Function Name: 	PIDIq( in pwm interrupt)   
Description:	  iq control PID

Input:   g_stPIDIq.Ref,g_stPIDIq.Fdb
Return:  g_stPIDIq.Out

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //?ú????
#endif

void PIDIq()
{
#if IQPIDMODE == PIDPOS	
	_iq i16Error;

    if(g_DriverADC.VdcRev < IQ(1.2))
        i16Error = IQmpy((g_stPIDIq.Ref - g_stPIDIq.Fdb),g_DriverADC.VdcRev);
    else
        i16Error = IQmpy((g_stPIDIq.Ref - g_stPIDIq.Fdb),IQ(1.2));
//	if(i16Error < IQ(0.2) && i16Error > IQ(-0.2)) 
//	{	
//		g_stPIDIq.unUi.i32Ui += IQmpy(g_stPIDIq.Ki,i16Error);
//		if(g_stPIDIq.unUi.i32Ui > IQ(1))
//		{
//			g_stPIDIq.unUi.i32Ui = IQ(1);
//		}
//		else if(g_stPIDIq.unUi.i32Ui < IQ(-1))
//		{
//			g_stPIDIq.unUi.i32Ui = IQ(-1);
//		}
//		g_stPIDIq.Ui = g_stPIDIq.unUi.i32Ui;

//	}
		g_stPIDIq.Ui += IQmpy(g_stPIDIq.Ki,i16Error);
		if(g_stPIDIq.Ui > IQ(1))
		{
			g_stPIDIq.Ui = IQ(1);
		}
		else if(g_stPIDIq.Ui < IQ(-1))
		{
			g_stPIDIq.Ui = IQ(-1);
		}
//		g_stPIDIq.Out = IQmpy(g_stPIDIq.Kp,i16Error);
//		g_stPIDIq.Out += g_stPIDIq.Ui;
		g_stPIDIq.Out = IQmpy(g_stPIDIq.Kp,i16Error) + g_stPIDIq.Ui;
		if(g_stPIDIq.Out > IQ(1))
		{
			g_stPIDIq.Out = IQ(1);
		}
		else if(g_stPIDIq.Out < IQ(-1))
		{
			g_stPIDIq.Out = IQ(-1);
		}

#elif IQPIDMODE == PIDINC
	_iq i16Error,i16ErrorTemp;

    if(g_DriverADC.VdcRev < IQ(1.2))
        i16ErrorTemp = IQmpy((g_stPIDIq.Ref - g_stPIDIq.Fdb),g_DriverADC.VdcRev);
    else
        i16ErrorTemp = IQmpy((g_stPIDIq.Ref - g_stPIDIq.Fdb),IQ(1.2));
  i16Error = i16ErrorTemp - g_stPIDIq.Ui;
	g_stPIDIq.Ui = i16ErrorTemp;

	g_stPIDIq.unUi.i32Ui += IQmpy(g_stPIDIq.Kp,i16Error);
  g_stPIDIq.unUi.i32Ui += IQmpy(g_stPIDIq.Ki,i16ErrorTemp);
	if(g_stPIDIq.unUi.i32Ui > IQ(1)) //robin testing
	{
		g_stPIDIq.unUi.i32Ui = IQ(1);
	}
	else if(g_stPIDIq.unUi.i32Ui < IQ(-1))
	{
		g_stPIDIq.unUi.i32Ui = IQ(-1);
	}		
//	if(g_stPIDIq.unUi.i32Ui > IQ(0.3)) //robin testing
//	{
//		g_stPIDIq.unUi.i32Ui = IQ(0.3);
//	}
//	else if(g_stPIDIq.unUi.i32Ui < IQ(-0.3))
//	{
//		g_stPIDIq.unUi.i32Ui = IQ(-0.3);
//	}		
	g_stPIDIq.Out = g_stPIDIq.unUi.i32Ui;
#else 
	g_stPIDIq.Out = g_stPIDSpeed.Out;
#endif  
}

/*=============================================================================
Function Name: 	PIDSpeed ( in 2ms loop)  
Description:	  speed control PID

Input:   g_stPIDSpeed.Ref,g_stPIDSpeed.Fdb
Return:  g_stPIDSpeed.Out

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void PIDSpeed()
{	
	_iq xdata i16Error;
#if SPEEDPIDMODE != NOPID	
 
    i16Error = g_stPIDSpeed.Ref - g_stPIDSpeed.Fdb;	

		g_stPIDSpeed.unUi.i32Ui += IQmpy(g_stPIDSpeed.Ki,i16Error);
		if(g_stPIDSpeed.unUi.i32Ui > IQ(1))
		{
			g_stPIDSpeed.unUi.i32Ui = IQ(1);
		}
		else if(g_stPIDSpeed.unUi.i32Ui < IQ(-1))
		{
			g_stPIDSpeed.unUi.i32Ui = IQ(-1);
		}	
		g_stPIDSpeed.Ui = g_stPIDSpeed.unUi.i32Ui;
		g_stPIDSpeed.Out = IQmpy(g_stPIDSpeed.Kp,i16Error);
		g_stPIDSpeed.Out += g_stPIDSpeed.Ui;
		if(g_stPIDSpeed.Out > IQ(1))
		{
			g_stPIDSpeed.Out = IQ(1);
		}
		else if(g_stPIDSpeed.Out < IQ(-1))
		{
			g_stPIDSpeed.Out = IQ(-1);
		}		
#else
    
    i16Error = g_stPIDSpeed.Ref - g_stPIDSpeed.Out;

    if(g_FanControl.StartUpTimer < 2000)
    {
        g_FanControl.StartUpTimer++;
    }
    
    if(i16Error > 0)
    {
        if(g_MtSpeed.FreqEstSteady < IQ(1.0) || g_FanControl.StartUpTimer >= 2000)
            g_stPIDSpeed.Out += IQ(0.001);
        else
            g_stPIDSpeed.Out += IQ(0.00001);
    }
    else if(i16Error < 0)
    {
        g_stPIDSpeed.Out -= IQ(0.001);
    }

#endif  
}
/*=============================================================================
Function Name: 	MLIB_gAdd  
Description:	  Gradual addition

Input:   current value, object
         step for increament and decreament 
Return:     next value

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void MLIB_gAdd()
{
    _iq TempReg;
    TempReg = g_Add.cur;
    if (g_Add.cur < g_Add.obj)
    {
        TempReg += g_Add.inc; 
        if (TempReg > g_Add.obj)
        {
            TempReg = g_Add.obj;	
        }
    }
    else if (g_Add.cur > g_Add.obj)
    {
        TempReg -= g_Add.dec;
        if (TempReg < g_Add.obj)
        {
            TempReg = g_Add.obj;	
        }
    }
    
    g_Add.out = TempReg;
}

/*=============================================================================
Function Name: 	MLIB_Slope  
Description:	  slope function

Input:   
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void MLIB_Slope()
{	
	if(g_Slope.cur <= g_Slope.xdn)
	{
		g_Slope.out = g_Slope.ydn;
	}
	else if(g_Slope.cur >= g_Slope.xup)
	{
		g_Slope.out = g_Slope.yup;		
	}
	else
	{
		g_Slope.out = g_Slope.ydn + IQmpy1(IQdiv1(g_Slope.yup - g_Slope.ydn,g_Slope.xup - g_Slope.xdn),g_Slope.cur - g_Slope.xdn);
	}		
}

/*=============================================================================
Function Name: 	MLIB_Sat  
Description:	  saturation caculation

Input:   
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void MLIB_Sat()
{	
	if(g_Sat.cur < g_Sat.dnlimit)
	{
		g_Sat.out = g_Sat.dnlimit;
	}
	else if(g_Sat.cur > g_Sat.uplimit)
	{
		g_Sat.out = g_Sat.uplimit;		
	}	
	else
	{
		g_Sat.out = g_Sat.cur;
	}
	
}
/*=============================================================================
Function Name: 	AdcSample_MtCur( in PWM interrupt)   
Description:	  motor current sample and caculation

Input:   
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if  defined (__CC_ARM)
#pragma arm section code = ".smo_est"
#endif
#if defined(__clang__)
#pragma clang section text=".smo_est"      //?ú????
#endif

void AdcSample_MtCur()
{
		uint16 u16IuReg,u16IwReg;
    _iq Isample0,Isample1; 
	
	while(ADC_BUSY()){}
    u16IuReg = (uint16)(MOTOR_ADC->ADDR0);
    u16IwReg = (uint16)(MOTOR_ADC->ADDR1);	
	
//		MOTOR_ADC->ADPCH = 0;
//		ADC3->SEQCHSEL.BIT.SEQCH0 = 0;  //V_dc  
//    ADC3->SEQCHSEL.BIT.SEQCH1 = 0;  //V_dc 	
//		ADC3->SEQCHSEL.BIT.SEQCH2 = 0xB;  //I_ac  B  3
//		ADC3->SEQCHSEL.BIT.SEQCH3 = 0xB;  //I_ac     3
//    ADC3->SEQCHSEL.BIT.SEQCH4 = 0xB;  //I_ac  B  3
//		ADC3->SEQCHSEL.BIT.SEQCH5 = 0xD;  //V_ac  D  2
//		ADC3->SEQCHSEL.BIT.SEQCH6 = 0xD;  //V_ac  
//    ADC3->SEQCHSEL.BIT.SEQCH7 = 0xD;  //V_ac  D		2
//	  ADC3->ADCON2.BIT.ADMAXCH = 7;
//		SET_ADC3_START();

		Isample0 = IQ12mpy(g_MtCur.IuOffset - u16IuReg, (g_MtCur.IuScale<<14));     
		Isample1 = IQ12mpy(g_MtCur.IuOffset - u16IwReg, (g_MtCur.IuScale<<14));                 
	current_resturct(Isample0,Isample1);
	
//AdcSample_Driver();
}
/*=============================================================================
Function Name: 	AdcSample_Driver( in PWM interrupt)   
Description:	  driver ADC sample 

Input:   
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if  defined (__CC_ARM)
#pragma arm section code = ".smo_est"
#endif
#if defined(__clang__)
#pragma clang section text=".smo_est"      //?ú????
#endif

void AdcSample_Driver()
{
//	  uint16 u16VdcReg;//u16VacADC[3],u16IacADC[3],u16IacReg,u16VacReg,u16VdcReg; 
//		_iq Temp_reg;
				
		//adc3 has finished

//		while(ADC2_BUSY());
//	
//		u16VdcReg = (ADC2->ADDR0 + ADC2->ADDR1)>>1;	
//		/* Get Iac (ADC) */ 		
//		u16IacADC[0] = ADC3->ADDR2;
//		u16IacADC[1] = ADC3->ADDR3;
//		u16IacADC[2] = ADC3->ADDR4; 
//    /* Get Vac (ADC)  */   
//		u16VacADC[0] = ADC3->ADDR5;
//		u16VacADC[1] = ADC3->ADDR6;
//		u16VacADC[2] = ADC3->ADDR7; 
	
//		ADC3->ADPCH = 0;
//		ADC3->SEQCHSEL.BIT.SEQCH0 = 5;
//    ADC3->SEQCHSEL.BIT.SEQCH1 = 7;
//		ADC3->SEQCHSEL.BIT.SEQCH2 = 6; 		
//    ADC3->SEQCHSEL.BIT.SEQCH3 = 8; 
//    ADC3->SEQCHSEL.BIT.SEQCH4 = 8;
//		ADC3->ADCON2.BIT.ADMAXCH = 4;	
//		SET_ADC3_START();	
	g_DriverADC.Vdc = IQ12mpy(MOTOR_ADC->ADDR2 - (uint32)g_DriverADC.VdcOffset, g_DriverADC.VdcScale); 
	Adctemp[2] = (_iq)MOTOR_ADC->ADDR3;
    g_DriverADC.VdcFilter += (g_DriverADC.Vdc - g_DriverADC.VdcFilter)>>2;
    g_DriverADC.VdcRev = IQdiv(IQ(1),g_DriverADC.VdcFilter);		
//    u16IacReg  = AdcNSampleFilter(u16IacADC); 
//		Temp_reg =  IQ12mpy(u16IacReg - g_DriverADC.IacOffset, g_DriverADC.IacScale);
//		g_DriverADC.Iac = Temp_reg;// += ((Temp_reg - g_stAdSample.st_dAd.Iac) >> 1);
//		u16VacReg  = AdcNSampleFilter(u16VacADC);
//		Temp_reg = IQ12mpy(u16VacReg - g_DriverADC.VacOffset, g_DriverADC.VacScale);	
////		g_stAdSample.st_dAd.Vac += ((Temp_reg - g_stAdSample.st_dAd.Vac) >> 1);
//		g_DriverADC.Vac = Temp_reg;
		
//		while(ADC3_BUSY());
//		g_stAdSample.st_dAd.u16AdValue_bak[AD_INX_1] = ADC3->ADDR0;		
//		g_stAdSample.st_dAd.u16AdValue_bak[AD_INX_2] = ADC3->ADDR1;
//		g_stAdSample.st_dAd.u16AdValue_bak[AD_INX_3] = ADC3->ADDR2;
//		g_stAdSample.st_dAd.u16AdValue_bak[AD_INX_4] = ADC3->ADDR4;
//		g_stAdSample.st_dAd.u16AdValue_bak[AD_INX_5] = ADC3->ADDR3;
				
//		ADC3->ADPCH = 0;
//		ADC3->SEQCHSEL.BIT.SEQCH0 = 1;  //I_motor  
//    ADC3->SEQCHSEL.BIT.SEQCH1 = 1;  //I_motor 	
//		ADC3->ADCON2.BIT.ADMAXCH = 0;	
		
#if DEBUG
    g_DriverADC.Vdc = IQ20(310);
    g_DriverADC.Vac = IQ20(220);
    g_DriverADC.Iac = 0;

#endif	
}

#if  defined (__CC_ARM)
#pragma arm section code = ".smo_est"
#endif
#if defined(__clang__)
#pragma clang section text=".smo_est"      //?ú????
#endif
//discard max,min,others sum
uint16 AdcNSampleFilter(uint16* pSrc)
{
    uint16 midindex = 0;

    if(*(pSrc+1) > *(pSrc))
    {
        if(*(pSrc+2) > *(pSrc))
        {
            if(*(pSrc+2) > *(pSrc+1))
            {
                midindex = 1;
            }
            else
            {
                midindex = 2;
            }
        }
    }
    else
    {
        if(*(pSrc+2) > *(pSrc+1))
        {
            if(*(pSrc+2) < *(pSrc))
            {
                midindex = 2;
            }
        }
        else
        {
            midindex = 1;
        }
    }
    return *(pSrc+midindex);   
}

/*=============================================================================
Function Name: 	PWM_Svpwm ( in PWM interrupt)   
Description:	  SVPWM

Input:  
Return:	Ta,Tb,Tc g_Svpwm.Sector 

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //?ú????
#endif

void     PWM_Svpwm(void)
{
	g_Svpwm.Ualpa = g_RpEst.Ualpa;
	g_Svpwm.Ubeta = g_RpEst.Ubeta;
	Iq24Svpwm(&g_Svpwm); 
}
/*=============================================================================
Function Name: 	Pwm_DutyUVW( in PWM interrupt)   
Description:	  SVPWM duty

Input:  Ta,Tb,Tc 
Return:	duty reg

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //?ú????
#endif

void Pwm_DutyUVW()
{
	_iq TempReg1,TempReg2, TempReg3;
		TempReg1 = g_Svpwm.Ta;		//IQ(1) - 
		TempReg2 = g_Svpwm.Tb;		//IQ(1) - 
		TempReg3 = g_Svpwm.Tc;		//IQ(1) - 

//#if ((CHIPTYPE == CHIPTYPE_SH32F284) || (CHIPTYPE == CHIPTYPE_SH32F205) || (CHIPTYPE == CHIPTYPE_SH32F2801)) && (CURRENT_SAMPLE  ==  SINGLE_SENSOR)	
	if(PDCON_SET)
	{
		TempReg1 = IQ(1) - TempReg1;
		TempReg2 = IQ(1) - TempReg2;
		TempReg3 = IQ(1) - TempReg3;
	}
//#endif
	
		TempReg1 = IQmpy(TempReg1,PWM_PERIOD);
		TempReg2 = IQmpy(TempReg2,PWM_PERIOD);
		TempReg3 = IQmpy(TempReg3,PWM_PERIOD);
		
		MCM_DEV->PWM0D = MCM_DEV->PWM01D = (uint16)TempReg1;
		MCM_DEV->PWM1D = MCM_DEV->PWM11D = (uint16)TempReg2;
		MCM_DEV->PWM2D = MCM_DEV->PWM21D = (uint16)TempReg3;
}
/*=============================================================================
Function Name: 	PhaseChange( in PWM interrupt)   
Description:	  phase shift

Input:   
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //?ú????
#endif
void PhaseChange()
{
    /* run saturation and phase-shift */
    MCM_DEV->PSCON.V32 |= 0x001;
    /* wait until the end */
    while(MCM_DEV->PSCON.V32 & 0x001);  
}


void DelayUS(uint16 Dtimer)
{
	uint32 Delay_us;
	Delay_us = Dtimer*25;	
	while(Delay_us--)
	{
		__NOP();
	}
}

void DelayMS(uint16 Dtimer)
{
	uint32 Delay_ms;
	Delay_ms = Dtimer*25000;
	while(Delay_ms--)
	{
		__NOP();
	}
}
