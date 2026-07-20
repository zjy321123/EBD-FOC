#include "MotorCtrl_lib.h"

IOHALL  xdata g_IoHall;
IOHALL xdata g_IoHallBkPo;		// 备份正霍尔码
IOHALL xdata g_IoHallBkNe;		// 备份反霍尔码
RUN_OUT idata g_HallRun;
TIMER   data  g_Timer;

bit data ForwardFlag; 
bit data BackwardFlag;
bit data HighSpeedFlag;

estimate_t    g_RpEst;

#if FLUXWEAKENABLE
fluxweak_t    xdata g_MtFluxweak;
#endif
