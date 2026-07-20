#ifndef __MOTOR_CTRL_LIB_H
#define __MOTOR_CTRL_LIB_H


extern void          _nop_     (void);
#include "cfgapp.h"
#include "standdefine.h"
#include "DEFINE.H"
#include "qmath.h"

#define  SH_STRUCT_ALIGN_EN
#include "sh33f2811.h"
#include "CFG33F2811.h"
#include "sh3xf2xx_sb0_IQmath.h"
//#if CHIPCLASS_M1 == CHIPCLASS_ARM
//#include "sh32f2xx_IQmath.h"
//#include "sh32f2xx_motor_control.h"
//#endif

#include "SH32F2xx_Function.H"
//#if MOTORRUNMODE == SENSORLESSHFI
#include "HFIEstimation.h"
//#endif

#include "SmoEstimation.H"
#include "FluxWeaken.h"

#include "HALL.H"
extern RUN_OUT idata g_HallRun;
extern IOHALL xdata g_IoHall; 
extern IOHALL xdata g_IoHallBkPo;		// 备份正霍尔码
extern IOHALL xdata g_IoHallBkNe;		// 备份反霍尔码
extern TIMER data g_Timer;
extern bit data ForwardFlag; 
extern bit data BackwardFlag;
extern bit data HighSpeedFlag;
//#endif

extern estimate_t    g_RpEst;

#if FLUXWEAKENABLE
extern fluxweak_t    xdata g_MtFluxweak;
#endif

#include "Squartfunction.H"

#include "InitRPE.H"

#include "HallStudy.h"
#endif /*__MOTOR_CTRL_LIB_H*/

