/*
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
********************************************************************************
* @file    MotorIdent_Var.c 
* @author  
* @version V1.0.0
* @date    25-April-2019
* @brief   Motor Parameters Identify Variable Define.
********************************************************************************
*/
#include "CONFIG.H"

// External System Variable
uint8	xdata	g_stMpiComand;				// 0：none， 1：Rs、Ls，2：Ke/Fm， 3：Online， others：none
_iq	xdata g_stOnlineCur;


// Mpi Common Variable
uint8	xdata g_stMpiStage;		
uint8   xdata g_stMpiState;   
uint16 	xdata g_stMpiTimerOut;
uint8   xdata g_u8MpiSubState;	//仅在Rs、Ls中用到

// Mpi Customized Variable
uint8	xdata g_stMpiRsGetFlag;
_iq	xdata g_stMpiRsEst;
uint8	xdata g_stMpiLdGetFlag;
uint8	xdata g_stMpiLqGetFlag;
_iq 	xdata g_stMpiLdEst;	
_iq 	xdata g_stMpiLqEst;
_iq 	xdata g_stMpiLsEst;		// calculate from Ld&Lq
uint8	xdata g_stMpiKeGetFlag;
_iq 	xdata g_stMpiKeEst;
uint8	xdata g_stMpiOnlineGetFlag;
_iq 	xdata g_stMpiRsOnlineEst;
_iq 	xdata g_stMpiKeOnlineEst;


#if (MPI_RS_ENABLE || MPI_LS_ENABLE)
   
_iq	    xdata g_iqCur;
_iq	    xdata g_iqCurFilt;
_iq 	xdata g_iqCurNegZero;
_iq xdata g_iqCurTHD;		
_iq xdata g_iqCurTHD1;	
_iq xdata g_iqCurTHD_LS;
_iq 	xdata g_iqVolAvg1;
#endif

const unsigned short MPI_RS_ENABLE_V = MPI_RS_ENABLE;
const unsigned short MPI_LS_ENABLE_V = MPI_LS_ENABLE;
const unsigned short MPI_KE_ENABLE_V = MPI_KE_ENABLE;
const unsigned short MPI_ONLINE_ENABLE_V = MPI_ONLINE_ENABLE;

const unsigned long MPI_RS_THD1_Q24 = IQ(MPI_RS_THD1);
const unsigned long MPI_RS_THD2_Q24 = IQ(MPI_RS_THD2);

const unsigned long MPI_RS_THD1_Q23 = IQ23(MPI_RS_THD1);
const unsigned long MPI_RS_THD2_Q23 = IQ23(MPI_RS_THD2);

const unsigned long MPI_LS_THD1_Q24 = IQ(MPI_LS_THD1);
const unsigned long MPI_LS_THD2_Q24 = IQ(MPI_LS_THD2);

const unsigned long MPI_ONLINE_THD1_V = IQ(MPI_ONLINE_INJ_LEVEL1);
const unsigned long MPI_ONLINE_THD2_V = IQ(MPI_ONLINE_INJ_LEVEL2);

const unsigned long MPI_KE_FREQ_V = IQ(MPI_KE_FREQ);


//const unsigned long MPI_PID_ID_KP_V = IQ(PID_ID_KP);		//已被替换
//const unsigned long MPI_PID_IQ_KP_V = IQ(PID_IQ_KP);
//const unsigned long MPI_PID_ID_KI_V = IQ(PID_ID_KI);
//const unsigned long MPI_PID_IQ_KI_V = IQ(PID_IQ_KI);

const unsigned short MAINTIMER_BASE_V = MAINTIMER_BASE;
const unsigned short CURRENT_SAMPLE_V = CURRENT_SAMPLE;
const unsigned short M_CURRENT_V = M_CURRENT;
const unsigned short DRIVER_VOLTAGE_V = DRIVER_VOLTAGE;


const unsigned long MPI_RES_BUS_SHUNT_V = (MT_IRES_BUS_SHUNT);
const unsigned long MPI_RES_DW3_SHUNT_V = (unsigned long)(MT_IRES_DW3_SHUNT);
const unsigned short CFG_MCM_PWMDT20_INIT_V = CFG_MCM_PWMDT20_INIT;
const unsigned short CFG_MCM_PWMDT21_INIT_V = CFG_MCM_PWMDT21_INIT;
const unsigned long SAMPLE_SEL_V = 0;
//#if ((CHIPTYPE == CHIPTYPE_SH32F284) || (CHIPTYPE == CHIPTYPE_SH32F205) || (CHIPTYPE == CHIPTYPE_SH32F2801))
const unsigned long CFG_MCM_PWMP_F_V1 = (CFG_MCM_PWMP_F>>1);
