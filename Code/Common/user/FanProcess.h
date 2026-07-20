/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh79f2204_Motor_Model
FileName      : Fan process.h
Description :  compressor motor control function
Notice           :
                    1: 
    
Author         : shawn.wan (email: shawn.wan@sinowealth.com)
Date             : 2019/1/10
Version       : V0.0

Function List :
             1: 
             2: 
             3: 
             4: 
             5: 

RevisionHistory:
Rev#         Date              Author        Comments(Function+Date)
-----+-----------------------+----------------+-------------------------------------------------------
0.0       2019/1/10          shawn.wan       Just build the function
0.1
==============================================================================*/

#define MT_FANSPEEDAMP												  1					/*amp 5times*/
#define MT_FANSPEEDSCALE											 (MT_MAXVOL/MT_FANSPEEDAMP)						/*V/amp*/

#define MT_FANTEMPAMP												  1					/*amp 5times*/
#define MT_FANTEMPSCALE											 (MT_MAXVOL/MT_FANTEMPAMP)						/*V/amp*/

#define RES_PULLUPIPM    680                                // (6.8K)
#define TEMPTOTAL        17

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif
typedef struct
{
	/* Frequency  varibles for user interface*/ 
	/*if Q32, Q = 24,if Q16,Q = 14*/ 	
	_iq Adc_FanSpeed;
	_iq Adc_FanIpmTemp;	
	_iq IpmTemp;
    uint16 StartUpTimer;
    uint8 u8Sector_bak;
	uint8 u8SpeedChannel;

}fancontrol_t;

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif

extern fancontrol_t       xdata g_FanControl;

void MLP_GetFanSpeed(void);
void TM_FanDataUpdate(void);
void FanControlInit(void);
void TM_SpeedFdbPulse(void);

int16     CalcTemper(uint16 u16Res,uint16* u16PResArr);

