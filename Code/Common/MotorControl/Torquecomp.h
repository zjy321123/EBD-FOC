/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : standard arithmetic
FileName      : torque compensation.H
Description :  load change in mechinical cycle
Notice           :
                    1: 
    
Author         : shawn.wan (email: shawn.wan@sinowealth.com)
Date             : 2018/7/24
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
0.0       2018/7/20          shawn.wan       Just build the function
0.1
==============================================================================*/
#ifndef _TORQUECOMP_H_
#define _TORQUECOMP_H_
/*-----------------------------------------------------------------------------*/
/* define constant */
#define TQ_SEG_MAX                      46                  /* the number of frequency segments in torque table */
#define TQ_VOL_MAX                      200                 /* maximum volume: 200 % */
#define TQ_ANGLE_MAX                    3600                /* maximum angle: 3600 (x10), Degree  */
#define IQ_CURRENT_PEAK_MATCH           30                  /* iq peak match times */
#define VR_ENTER_ANGLE_ERROR            2                   /* angle error for vibration confrim */
#define ANGLE_CHECK_TIMES               30                  /* angle check counter maximum */

#define TQ_COMP_ANGLE_INC               (1)                 /* the angle increament */
#define TQ_COMP_ANGLE_DEC               (2)                 /* the angle decreament */
#define TQ_COMP_THETA_INC               (0.002778)          /* theta increament: 1degree, unit (1degree) */
#define TQ_COMP_IQ_INC                  (0.0005)            /* iq increament: 0.0005A, unit(A)*/
#define TQ_COMP_IQ_DEC                  (0.001)             /* iq increament: 0.001A, unit(A)*/

#define TQ_COMP_VOLUME                  30
#define FREQ_THRESHOLD_TQ_COMP_HZ       60                  /* HZ: frequency threshold for torque compensation */
#define TQ_COMP_ANGLE                   900                /* Torque compensation angle: 0~3600; unit: 0.1degree */

enum mac_st
{
    S_0_0 = 0,
    S_I1_2,
    S_I2_2,
    S_D1_2,
    S_D2_2
};

enum
{
    TQ_COMP_READY = 0,                  /* 0 */
    TQ_COMP_GET_IQ,                     /* 1 */
    TQ_COMP_GET_THETA,                  /* 2 */
    TQ_COMP_GET_EXACT_ANGLE,            /* 3 */
    TQ_COMP_END                         /* 4 */
};
	
enum tq_st
{
    TQ_CTRL_INIT = 0,                   /* 0 */
    TQ_CTRL_IDLE,                       /* 1 */
    TQ_CTRL_OUTPUT,                     /* 2 */
    TQ_CTRL_QUIT                        /* 3 */
};

typedef struct
{
    uint16    u8Valid;           /* Flag: true -- the function is valid in initialization setting */
    uint16    u8State;           /* torque compensation procedure state */
    uint16    u8MecT1;           /* the mechanical angle position for torque compensation */
    uint16    VolumeSet;         /* torque volume by user setting */    
	
		_iq       ThetaMec;
	  _iq       MTInc;
	  _iq       ThetaMecInc;
	  _iq       ThetaMecTemp;

    _iq       iq;                /* current verctor */
    _iq       iqOut;             /* iq output for the torque compensator */
    _iq       iqInc;             /* Increament for iq rising */
    _iq       iqDec;             /* Decreament for iq rising */
    _iq       iqMax;             /* iq maxium setting for the torque compensator  */
    _iq       iqMin;		/* iq min setting for the torque compensator  */       	
   
    uint16    tCount;            /* counter for semicycle time */
    int16     CycleT[4];           /* current semicycle time */
    uint16    AngleSet;          /* compensation angle, degree: 0 ~ 3600, unit: 0.1 */
   
    _iq       ThetaSet;          /* compensation angle, degree: -1.0 ~ +1.0, unit: IQ24 */     
    _iq       ThetaRef;     
    _iq       ThetaOut;

    _iq       WrCurrent;          /* speed in current mechanical cycle */
    _iq       WrThreshold;        /* speed threshold for the compensator start/stop */
    uint16    FreqThdUpdate;      /* flag for frequency threshold update */
    
}torque_comp_t;

extern torque_comp_t g_MtTq;

void TM_TorqueCompensate(void);
void PWM_TorqueCompensate(void);
void MLP_TorqueDataUpdate(void);
void CalcMecAngle(_iq Theta);
#endif
