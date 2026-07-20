/*===========================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
--------------------------------------------------------------------------------
Project No.    : PMSM
File Name      : HFIESTIMATION.C	
Description    : 
Notice        :
                       1:
                       2:

Author        :   likexi (email: kexi.li@sinowealth.com)
Start Date    :   2018-10-12	
Release Date  :  
Approve Date  :
Version       : V0.0
CheckSum      : XXXX
Function List :
             1:
             2:

SPEC Version  :
MCU DataSheet :
EVB Version   :

RevisionHistory:
Rev#  CheckSum   Date     Author     Comments(Function+Date)
-----+--------+----------+---------+--------------------------------------------
0.0     XXXX    18/10/12   likexi     Just build the file
0.1
==============================================================================*/
#ifndef __HFIESTIMATION_H__
#define __HFIESTIMATION_H__


#define BPFQ			15				/*PLL Kp parameter*/
#define LPFQ			18				/*PLL Ki parameter*/

/*filter order define*/ 
#define BPF_N  4			/*4-order ellip BPF*/
#define LPF_N  2			/*2-order butter LPF*/

#define K				10				/*Coef K, relative to motor parameter*/
#define PWMFREQ_HFI		(PWM_FREQ*1000)				/*carrier freq*/
#define HIFRQ			(PWMFREQ_HFI/20)					/*high freq*/
#define MAXSPEED_HFI	1.5					/*Max HFI observer freq*/
#define MINSPEED_HFI	-0.04				/*Min HFI observer freq*/
#define RATEDFREQ_HFI	50					/*HFI rated freq*/
//#define VOLTAMP_HFI		10					/*VoltAmp used in Close Loop*/
//#define VOLTAMP1_HFI	20					/*VoltAmp1 used in Oritation detected*/
//#define ANGLE_TIMER                      (500/MAINTIMER_BASE)		/*Oritation Angle detected time*/
#define COMP_TIMER2                      (6/MAINTIMER_BASE)			/*Oritation Angle copmesion time*/

typedef struct
{
	_iq		XBufferBPF[BPF_N+1];	        /*BPF XBuffer*/
    _iq		YBufferBPF[BPF_N+1];	        /*BPF YBuffer*/
    _iq		XBufferLPF[LPF_N+1];	        /*LPF XBuffer*/
    _iq		YBufferLPF[LPF_N+1];	        /*LPF YBuffer*/

  	_iq		iqIn;			/*Q-axis current of BPF input*/	
    _iq		iqBPF;			/*Q-axis current of BPF output */
    _iq		iqH;			/*Q-axis current of LPF input*/
    _iq		iqTheta;		/*Q-axis current of LPF output */
    _iq		Kcoeff;
    _iq		MaxSpd;			/*max observer freq*/
    _iq		MinSpd;			/*min observer freq*/
        
	_iq		Freq;			/*speed estimated  scale to rated freq*/
    _iq		Theta;			/*theta estimated , -1 --------- 1*/
	_iq		TsFreq;			/*Ts*2*pi*ratedFreq */
	_iq		PLLUi;			/*Pll integrate*/
	_iq		PLLKp;			/*Pll kp*/
	_iq		PLLKi;			/*Pll ki*/

		
	_iq		AmpHi;			/*highfreq inject Amp*/
	_iq		ThetaHi;		/*highfreq inject theta*/
	_iq		HFvolt;			/*highfreq inject Volt*/
	_iq		sinThetaHi;		/*sin thetaHi*/
	_iq		cosThetaHi;		/*cos thetaHi*/
}Hfiestimate_t;

extern Hfiestimate_t xdata g_HFI;

void InitHFI(void);
void PWM_HFIEstimate(void);
void PWM_HFInject(void);

#endif
//#endif
