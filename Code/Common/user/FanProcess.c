/**
  ******************************************************************************
  * @file   fanprocess.c
  * @author  MT
  * @brief   This file provides fan control function.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"

extern _iq Adctemp[5];

//static uint16 code g_NTCRes_XNIPM[TEMPTOTAL] = {60000, 60000, 60000, 49000, 25500, 18000,10000,7000, 5000, 3000, 2052, 1432, 1017,  735,   539,   401,  302};
//static int16  code g_NTCTemp[TEMPTOTAL] = {-400, -300, -200, -100, 0,    100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 1100, 1200};
	
/*-----------------------------------------------------------------------------*/
/* define varibles */

fancontrol_t       xdata g_FanControl;
	
		
/*=====================================================================================================
Function Name: 	MLP_GetFanSpeed ( in main loop)   
Description:	  get fan speedref and ipm temperature

Input:  adc sample  
Return:	g_FanControl.Adc_FanSpeed,g_FanControl.Adc_FanIpmTemp

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
void MLP_GetFanSpeed(void)
{
//    _iq FanSpeedTemp;
//     static uint16 u16RestartTimer = 0;
	g_FanControl.Adc_FanIpmTemp = IQ12mpy1(Adctemp[1], IQ8(MT_FANTEMPSCALE));		  //q8
	
//		FanSpeedTemp =   IQdiv1(IQ12mpy1(Adctemp[2], IQ8(MT_FANSPEEDSCALE)),IQ8(5));		//q14  
//    g_FanControl.Adc_FanSpeed += ((FanSpeedTemp - g_FanControl.Adc_FanSpeed)>>2);
//	if(g_FanControl.Adc_FanSpeed > IQ(0.99))
//	{
//		g_FanControl.Adc_FanSpeed = IQ(1);
//	}
//	else if(g_FanControl.Adc_FanSpeed < IQ(0.05))
//	{
//		g_FanControl.Adc_FanSpeed = 0;
//	}	
//	if(g_FanControl.u8SpeedChannel==0)
//	{	
//    g_MtSpeed.FreqTarget = g_FanControl.Adc_FanSpeed;
//	}

//    if(g_FanControl.Adc_FanSpeed > IQ(2.1/5))    //0 - 5V sacle to 0-1.0
//    {
//// 		g_Slope.cur = g_FanControl.Adc_FanSpeed;
//// 		g_Slope.xdn = IQ(2.0/5);
//// 		g_Slope.xup = IQ(5.0/5);
//// // 		g_Slope.ydn = IQ(400.0/FAN_SPEED);                     //400rpm
//// // 		g_Slope.yup = IQ(1400.0/FAN_SPEED);                     //2000rpm
//        
//		g_Slope.cur = g_FanControl.Adc_FanSpeed;
// 		g_Slope.xdn = IQ(2.1/5);
// 		g_Slope.xup = IQ(5.0/5);
//		g_Slope.ydn = IQ(0.05);                     //400rpm
//// 		g_Slope.yup = IQ(0.9539);                     //2000rpm	
//        g_Slope.yup = IQ(0.4);                     //2000rpm	
//		MLIB_Slope();
//		
//		g_MtSpeed.FreqTarget = g_Slope.out;  
////         g_MtSpeed.FreqTargetReal = IQmpy1(g_Slope.out,g_MtScale.Freq_N2R); 

//    }
//    else if( g_FanControl.Adc_FanSpeed < IQ(1.9/5))
//    {
//        g_MtSpeed.FreqTarget = 0;
////         g_FanControl.StartUpTimer = 0;
//    }
//    g_MtSpeed.FreqTarget = IQ(0.2);
//    if(g_MtSpeed.FreqTarget)
//    {
//        if(g_FanControl.StartUpTimer == 0)
//            SystemCMD = emCommenRun; 
//    }
//    else
//    {
//        if(SystemCMD != emCommenStop)
//        {
//            SystemCMD = emCommenStop;
//            g_FanControl.StartUpTimer = 100;        //1s
////             u16RestartTimer = 100;
//        }
//    }
    
//     if(u16RestartTimer)
//         u16RestartTimer--;

//     g_MtSpeed.FreqTargetReal = IQ8mpy1(g_FanControl.Adc_FanSpeed,g_MtBody.u16MotorFreq);
}

/*=====================================================================================================
Function Name: 	FanControlInit ( in run loop)   
Description:	  fan data initial

Input:    
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
void FanControlInit(void)
{
	g_FanControl.IpmTemp = 0;
    g_FanControl.u8Sector_bak = 0;    
}

/*=====================================================================================================
Function Name: 	TM_FanDataUpdate ( in run loop)   
Description:	  fan data update ,temperature caculation

Input:    
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
void TM_FanDataUpdate(void)
{
//	uint16  u16Res;
	int16   i16Temp;
	static uint16 xdata errorcount = 0;
//  u16Res = (uint16)IQ8mpy1(IQ8div1(g_FanControl.Adc_FanIpmTemp ,IQ8(MT_MAXVOL) - g_FanControl.Adc_FanIpmTemp),RES_PULLUPIPM);		//uint16

//	i16Temp = CalcTemper(u16Res,g_NTCRes_XNIPM);
//4.25V,25du,3.1V,100du
	i16Temp = 3022 - (int16)IQ8mpy(g_FanControl.Adc_FanIpmTemp ,652);	//

	i16Temp = (int16)(i16Temp - g_FanControl.IpmTemp);
	i16Temp = (int16)IQmpy1(i16Temp, IQ(0.02));
	g_FanControl.IpmTemp += i16Temp;	
	
	if (g_FanControl.IpmTemp > 1050)
	{
		errorcount++;	
		if(errorcount > 1000)
		{
 			SYS_ExecErrEvent(ACT_ERR11);
		}
	}
	else
	{
		errorcount = 0;
	}
}

/*=====================================================================================================
Function Name: 	CalcTemper ( in run loop)   
Description:	  NTC temperature caculation

Input:    
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
//int16     CalcTemper(uint16 u16Res,uint16* u16PResArr)
//{
//uint8   u8Index;
//int16   i16Temp;

//    for (u8Index=0; u8Index<TEMPTOTAL-1; u8Index++){
//        if (u16Res >= u16PResArr[u8Index]){
//           break;
//        } 
//    }

//    if (u8Index == 0){
//        i16Temp = g_NTCTemp[0];
//    }else if((u8Index > 0)&&(u8Index < TEMPTOTAL)){
//        /*
//           (Rx-Rn)/(Rn_1-Rn) = (Tx-Tn)/(Tn_1-Tn)
//        */
//	    i16Temp = (int16)(g_NTCTemp[u8Index] - (int64)(g_NTCTemp[u8Index] - g_NTCTemp[u8Index-1])*(u16Res - u16PResArr[u8Index])/(u16PResArr[u8Index-1] - u16PResArr[u8Index]));
//    }else{
//        i16Temp = g_NTCTemp[TEMPTOTAL-1];
//    }

//    return i16Temp;
//}

/*=====================================================================================================
Function Name: 	TM_SpeedFdbPulse ( in 2ms loop)   
Description:	  pulse output

Input:    g_MtSpeed.SpeedEstReal
Return:	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function																																				
																
=====================================================================================================*/
void TM_SpeedFdbPulse(void)
{
// 	#define PULSE_CYCLE 12
// uint16 xdata u16Speed2Pulse=0;
// uint16 xdata u16RCAP2Temp;
//     static uint16 xdata u16PulseRunDelay=0;

//         if(((SystemMode > MODE_CHARGE) && (SystemMode <= MODE_CLOSE_LOOP)))  
//         {
// //             if(u16PulseRunDelay < 2)     //20ms cycle
// //             {
// //                 u16PulseRunDelay++; 
// //                 u16Speed2Pulse = 0;
// //             }
// //             else
//             {
//                 if(g_MtSpeed.SpeedEstReal < 50)
//                 {
//                     u16Speed2Pulse = 0;//60*PULSE_CYCLE/60;		//pulse/second  = (cycle/minute) (pulse/cycle)/60}
//                 }
//                 else
//                 {
//                     u16Speed2Pulse = g_MtSpeed.SpeedEstReal*PULSE_CYCLE/60;		//pulse/second  = (cycle/minute) (pulse/cycle)/60
//                 }
//             }
//         }
//         else  
//         {
//             u16Speed2Pulse = 0; 
//             u16PulseRunDelay = 0;
//         }
//     
// // 		u16Speed2Pulse = 900*PULSE_CYCLE/60;		
//         if(u16Speed2Pulse)
// 				{
// 					if(TR2 == 0)
//                     {                        
//                         TR2 = 1;
//                     }
// //                             T2MOD = T2MOD_INIT;
// 							u16RCAP2Temp = ((uint32)SYS_CLK*1000000/64/4)*60 / g_MtSpeed.SpeedEstReal/PULSE_CYCLE;
// 							RCAP2_16 = 0xFFFF - u16RCAP2Temp;
// //                             g_MtSpeed.u16Test1 = RCAP2_16;
// //                             g_MtSpeed.u16Test2 = T2_16;
// // 							RCAP2L = LoByte(u16RCAP2Temp);
// // 							RCAP2H = HiByte(u16RCAP2Temp);						 					
// 				}
//         else
// 				{
// 						TR2 = 0;
// //                         P2_7 = 0;
// //                         T2MOD = 0;//T2MOD_INIT;
// 				}

                uint8 u8Sector;
//				TR2 = 0;
//                T2MOD = 0;
                
				u8Sector = (uint8)IQ15mpy(g_MtAngle.ThetaRef + IQ15(1), 3); //0 - 6 Q8
				if(g_FanControl.u8Sector_bak != u8Sector)
				{
					TOGGLE_ERRORLED_PIN();
					g_FanControl.u8Sector_bak = u8Sector;
				}
}

