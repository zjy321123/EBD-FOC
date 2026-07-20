#ifndef _CONFIG_H
#define _CONFIG_H

#include <string.h>
#include <math.h>
//#include <ABSACC.H>

#include "MotorCtrl_lib.h"
#include <stdlib.h>
#include "sinodbg.h"

#include "motornorm.h"
#include "ErrorProcess.h"
#include "SystemProcess.h"
#include "StartupProcess.H"
#include "AngleProcess.h"
#include "VoltageProcess.h"
#include "CurrentProcess.h"
#include "SpeedProcess.h"
#include "MotorControl.h"
#include "OverloadProtect.h"

#include "TimeProcess.h"
#include "SingleSensor.H"
#include "FanProcess.h"
#include "MaxEfficiency.h"
#include "MotorIdent.h"

#if CFG_MPI_ENABLE
extern void MPI_PWM_ISR(void);
#else
#endif

#endif

