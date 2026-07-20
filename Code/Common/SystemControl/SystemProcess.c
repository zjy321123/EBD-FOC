/**
  ******************************************************************************
  * @file    systemprocess.c
  * @author  MT
  * @brief   This file provides motor state transfer.
  *
  ******************************************************************************
 **/

#include "CONFIG.H"
/*----------------------------------------------------------------------*/
/* define state-event table                                             */
static code uint8 SysStateTable[SYS_EVENT_MAX][SYS_STATE_MAX] = 
{
/*                  state																													  */
/*                0.MODE_STOP     1.MODE_CHARGE    2.MODE_BOOT,    3.MODE_OPEN_LOOP  4.MODE_CLOSE_LOOP  5.MODE_ERROR  6.MODE_TRACE, 7.MODE_1HZ */
/*   event       */
/* 0:ACT_STOP    */{ MODE_STOP,    MODE_STOP,      MODE_STOP,      MODE_STOP,        MODE_STOP,         MODE_ERROR,   MODE_STOP,    MODE_STOP  },
/* 1:ACT_RUN     */{ MODE_CHARGE,  MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_ERROR,   MODE_STOP,    MODE_1HZ   },
/* 2:ACT_RESET   */{ MODE_STOP,    MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_STOP,    MODE_ERROR,    MODE_1HZ   },
/* 3:ACT_BOOT    */{ MODE_ERROR,   MODE_BOOT,      MODE_BOOT,      MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_BOOT,   MODE_ERROR },
/* 4:ACT_OPEN    */{ MODE_ERROR,   MODE_ERROR,     MODE_OPEN_LOOP, MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_OPEN_LOOP,   MODE_ERROR },
/* 5:ACT_CLOSE   */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_CLOSE_LOOP,  MODE_ERROR,        MODE_ERROR,   MODE_CLOSE_LOOP,   MODE_ERROR },
/* 6:ACT_TRACE   */{ MODE_TRACE,   MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_ERROR,   MODE_TRACE,   MODE_1HZ   },
/* 7:ACT_NONE    */{ MODE_STOP,    MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_ERROR,   MODE_TRACE,   MODE_1HZ   },

/* 8: ACT_ERR00  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 9: ACT_ERR01  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 10:ACT_ERR02  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 11:ACT_ERR03  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 12:ACT_ERR04  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 13:ACT_ERR05  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 14:ACT_ERR06  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 15:ACT_ERR07  */{ MODE_STOP,    MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_ERROR,        MODE_ERROR,   MODE_TRACE,    MODE_ERROR },
/* 16:ACT_ERR08  */{ MODE_STOP,    MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_ERROR,        MODE_ERROR,   MODE_TRACE,    MODE_ERROR },
/* 17:ACT_ERR09  */{ MODE_STOP,    MODE_CHARGE,    MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 18:ACT_ERR10  */{ MODE_STOP,    MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_TRACE,    MODE_ERROR },
/* 19:ACT_ERR11  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 20:ACT_ERR12  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 21:ACT_ERR13  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 22:ACT_ERR14  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 23:ACT_ERR15  */{ MODE_STOP,    MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 24:ACT_ERR16  */{ MODE_STOP,    MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 25:ACT_ERR17  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 26:ACT_ERR18  */{ MODE_ERROR,   MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_ERROR,   MODE_TRACE,    MODE_1HZ   },
/* 27:ACT_ERR19  */{ MODE_ERROR,   MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_ERROR,   MODE_TRACE,    MODE_1HZ   },
/* 28:ACT_ERR20  */{ MODE_ERROR,   MODE_CHARGE,    MODE_BOOT,      MODE_OPEN_LOOP,   MODE_CLOSE_LOOP,   MODE_ERROR,   MODE_TRACE,    MODE_1HZ   },
/* 29:ACT_ERR21  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 30:ACT_ERR22  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 31:ACT_ERR23  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 32:ACT_ERR24  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 33:ACT_ERR25  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 34:ACT_ERR26  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 35:ACT_ERR27  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },

/* 36:ACT_ERR28  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
/* 37:ACT_ERR29  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
///* 36:ACT_ERR32  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
///* 37:ACT_ERR33  */{ MODE_ERROR,   MODE_ERROR,     MODE_ERROR,     MODE_ERROR,       MODE_ERROR,        MODE_ERROR,   MODE_ERROR,   MODE_ERROR },
};

/*----------------------------------------------------------------------*/
/* define state-event functions table                                   */
static code uint8  (*  SysActionTable[SYS_EVENT_MAX][SYS_STATE_MAX] ) (uint8 state) = 
{
/*                  state                                                                                                       */
/*                0:MODE_STOP,    1.MODE_CHARGE  2.MODE_BOOT   3.MODE_OPEN_LOOP  4.MODE_CLOSE_LOOP 5.MODE_ERROR   6.MODE_TRACE    7.MODE_1HZ */
/*   event      */
/* 0: ACT_STOP  */{ SYS_ActNone,   SYS_ActStop,  SYS_ActStop,   SYS_ActStop,      SYS_ActStop,      SYS_ActNone,  SYS_ActStop,    SYS_ActStop  },
/* 1: ACT_RUN   */{ SYS_ActRun,    SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActNone,  SYS_ActRun,    SYS_Act1HZ   },
/* 2: ACT_RESET */{ SYS_ActReset,  SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActReset, SYS_ActNone,    SYS_ActNone  },
/* 3: ACT_BOOT  */{ SYS_ActErr30,  SYS_ActBoot,  SYS_ActNone,   SYS_ActErr30,     SYS_ActErr30,     SYS_ActNone,  SYS_ActBoot,   SYS_ActErr30 },
/* 4: ACT_OPEN  */{ SYS_ActErr30,  SYS_ActErr30, SYS_ActOpen,   SYS_ActErr30,     SYS_ActErr30,     SYS_ActNone,  SYS_ActOpen,   SYS_ActErr30 },
/* 5: ACT_CLOSE */{ SYS_ActErr30,  SYS_ActErr30, SYS_ActErr30,  SYS_ActClose,     SYS_ActErr30,     SYS_ActNone,  SYS_ActClose,   SYS_ActErr30 },
/* 6: ACT_TRACE  */{SYS_ActTrace,   SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActNone,  SYS_ActTrace,    SYS_ActNone  },
/* 7: ACT_NONE  */{ SYS_ActNone,   SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActNone,  SYS_ActNone,    SYS_ActNone  },

/* 8: ACT_ERR00 */{ SYS_ActErr00,  SYS_ActErr00, SYS_ActErr00,  SYS_ActErr00,     SYS_ActErr00,     SYS_ActErr00, SYS_ActErr00,   SYS_ActErr00 },
/* 9: ACT_ERR01 */{ SYS_ActErr01,  SYS_ActErr01, SYS_ActErr01,  SYS_ActErr01,     SYS_ActErr01,     SYS_ActErr01, SYS_ActErr01,   SYS_ActErr01 },
/* 10:ACT_ERR02 */{ SYS_ActErr18,  SYS_ActErr02, SYS_ActErr02,  SYS_ActErr02,     SYS_ActErr02,     SYS_ActErr18, SYS_ActErr02,   SYS_ActErr02 },
/* 11:ACT_ERR03 */{ SYS_ActErr18,  SYS_ActErr03, SYS_ActErr03,  SYS_ActErr03,     SYS_ActErr03,     SYS_ActErr18, SYS_ActErr03,   SYS_ActErr03 },
/* 12:ACT_ERR04 */{ SYS_ActErr18,  SYS_ActErr04, SYS_ActErr04,  SYS_ActErr04,     SYS_ActErr04,     SYS_ActErr18, SYS_ActErr04,   SYS_ActErr04 },
/* 13:ACT_ERR05 */{ SYS_ActErr05,  SYS_ActErr05, SYS_ActErr05,  SYS_ActErr05,     SYS_ActErr05,     SYS_ActErr05, SYS_ActErr05,   SYS_ActErr05 },
/* 14:ACT_ERR06 */{ SYS_ActErr06,  SYS_ActErr06, SYS_ActErr06,  SYS_ActErr06,     SYS_ActErr06,     SYS_ActErr06, SYS_ActErr06,   SYS_ActErr06 },
/* 15:ACT_ERR07 */{ SYS_ActNone,   SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActErr07,     SYS_ActNone,  SYS_ActNone,    SYS_ActNone  },
/* 16:ACT_ERR08 */{ SYS_ActNone,   SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActErr08,     SYS_ActNone,  SYS_ActNone,    SYS_ActNone  },
/* 17:ACT_ERR09 */{ SYS_ActNone,   SYS_ActNone,  SYS_ActErr09,  SYS_ActErr09,     SYS_ActErr09,     SYS_ActNone,  SYS_ActErr09,   SYS_ActErr09 },
/* 18:ACT_ERR10 */{ SYS_ActNone,   SYS_ActErr10, SYS_ActErr10,  SYS_ActErr10,     SYS_ActErr10,     SYS_ActNone,  SYS_ActNone,    SYS_ActNone  },
/* 19:ACT_ERR11 */{ SYS_ActErr11,  SYS_ActErr11, SYS_ActErr11,  SYS_ActErr11,     SYS_ActErr11,     SYS_ActErr11, SYS_ActErr11,   SYS_ActErr11 },
/* 20:ACT_ERR12 */{ SYS_ActErr19,  SYS_ActErr12, SYS_ActErr12,  SYS_ActErr12,     SYS_ActErr12,     SYS_ActErr12, SYS_ActErr12,   SYS_ActErr12 },
/* 21:ACT_ERR13 */{ SYS_ActErr13,  SYS_ActErr13, SYS_ActErr13,  SYS_ActErr13,     SYS_ActErr13,     SYS_ActErr13, SYS_ActErr13,   SYS_ActErr13 },
/* 22:ACT_ERR14 */{ SYS_ActErr14,  SYS_ActErr14, SYS_ActErr14,  SYS_ActErr14,     SYS_ActErr14,     SYS_ActErr14, SYS_ActErr14,   SYS_ActErr14 },
/* 23:ACT_ERR15 */{ SYS_ActNone,   SYS_ActErr15, SYS_ActErr15,  SYS_ActErr15,     SYS_ActErr15,     SYS_ActNone,  SYS_ActErr15,   SYS_ActErr15 },
/* 24:ACT_ERR16 */{ SYS_ActNone,   SYS_ActErr16, SYS_ActErr16,  SYS_ActErr16,     SYS_ActErr16,     SYS_ActNone,  SYS_ActErr16,   SYS_ActErr16 },
/* 25:ACT_ERR17 */{ SYS_ActErr17,  SYS_ActErr17, SYS_ActErr17,  SYS_ActErr17,     SYS_ActErr17,     SYS_ActErr17, SYS_ActErr17,   SYS_ActErr17 },
/* 26:ACT_ERR18 */{ SYS_ActErr18,  SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActErr18, SYS_ActNone,    SYS_ActNone  },
/* 27:ACT_ERR19 */{ SYS_ActErr19,  SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActErr19, SYS_ActNone,    SYS_ActNone  },
/* 28:ACT_ERR20 */{ SYS_ActErr20,  SYS_ActNone,  SYS_ActNone,   SYS_ActNone,      SYS_ActNone,      SYS_ActErr20, SYS_ActNone,    SYS_ActNone  },
/* 29:ACT_ERR21 */{ SYS_ActErr21,  SYS_ActErr21, SYS_ActErr21,  SYS_ActErr21,     SYS_ActErr21,     SYS_ActErr21, SYS_ActErr21,   SYS_ActErr21 },
/* 30:ACT_ERR22 */{ SYS_ActErr22,  SYS_ActErr22, SYS_ActErr22,  SYS_ActErr22,     SYS_ActErr22,     SYS_ActErr22, SYS_ActErr22,   SYS_ActErr22 },
/* 31:ACT_ERR23 */{ SYS_ActErr23,  SYS_ActErr23, SYS_ActErr23,  SYS_ActErr23,     SYS_ActErr23,     SYS_ActErr23, SYS_ActErr23,   SYS_ActErr23 },
/* 32:ACT_ERR24 */{ SYS_ActErr24,  SYS_ActErr24, SYS_ActErr24,  SYS_ActErr24,     SYS_ActErr24,     SYS_ActErr24, SYS_ActErr24,   SYS_ActErr24 },
/* 33:ACT_ERR25 */{ SYS_ActErr25,  SYS_ActErr25, SYS_ActErr25,  SYS_ActErr25,     SYS_ActErr25,     SYS_ActErr25, SYS_ActErr25,   SYS_ActErr25 },
/* 34:ACT_ERR26 */{ SYS_ActErr26,  SYS_ActErr26, SYS_ActErr26,  SYS_ActErr26,     SYS_ActErr26,     SYS_ActErr26, SYS_ActErr26,   SYS_ActErr26 },
/* 35:ACT_ERR27 */{ SYS_ActErr27,  SYS_ActErr27, SYS_ActErr27,  SYS_ActErr27,     SYS_ActErr27,     SYS_ActErr27, SYS_ActErr27,   SYS_ActErr27 },

/* 36:ACT_ERR28 */{ SYS_ActErr28,  SYS_ActErr28, SYS_ActErr28,  SYS_ActErr28,     SYS_ActErr28,     SYS_ActErr28, SYS_ActErr28,   SYS_ActErr28 },
/* 37:ACT_ERR29 */{ SYS_ActErr29,  SYS_ActErr29, SYS_ActErr29,  SYS_ActErr29,     SYS_ActErr29,     SYS_ActErr29, SYS_ActErr29,   SYS_ActErr29 },
///* 38:ACT_ERR32 */{ SYS_ActErr32,  SYS_ActErr32, SYS_ActErr32,  SYS_ActErr32,     SYS_ActErr32,     SYS_ActErr32, SYS_ActErr32,   SYS_ActErr32 },
///* 39:ACT_ERR33 */{ SYS_ActErr33,  SYS_ActErr33, SYS_ActErr33,  SYS_ActErr33,     SYS_ActErr33,     SYS_ActErr33, SYS_ActErr33,   SYS_ActErr33 },

};
/*------------------------------------------------------------------------------*/
/* define varibles */
uint8 SystemMode = MODE_STOP;    /* System mode for all functions  */
//static uint8 xdata SystemEvent = 0;               /* System event for all functions */ 
uint8 xdata SystemCMD = 0;                 /* System CMD */ 


/*=============================================================================
Function Name: 	SYS_StartPWM ( in 2ms loop)   
Description:	  Start PWM output (output up/vp/wp/un/vn/wn)

Input:      
Return:	 g_MtCtrl.u8PWMOn	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void SYS_StartPWM(void)
{  
    ENABLE_PWM();
    g_MtCtrl.bPWMOn = SH_TRUE;
}	

/*=============================================================================
Function Name: 	SYS_StopPWM ( in 2ms loop)   
Description:	  Stop PWM output (stop up/vp/wp/un/vn/wn)

Input:      
Return:	 g_MtCtrl.u8PWMOn	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void SYS_StopPWM(void)
{
	  CLOSE_PWM();
    g_MtCtrl.bPWMOn = SH_FALSE;
}	
/*=============================================================================
Function Name: 	SYS_ActXXX ( in 2ms loop)   
Description:	  Active events 
                Mode change, error occure etc... 

Input:      
Return:	 state, control or error flags	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
uint8 SYS_ActNone(uint8 state)
{
    /* nothing to do */
    return(state);
}	
uint8 SYS_ActRun(uint8 state) 
{
    /* initialize control parameters */
    CST_Initialize();
    
    /* initialize charge mode */
    CST_StartCharge();
    
    return(state);
}	
uint8 SYS_ActBoot(uint8 state) 
{
    /* initialize open loop mode */
    
    CST_StartBoot();
    
    return(state);
}	

uint8 SYS_ActTrace(uint8 state)
{
    /* heat control */
		CST_StartTrace();
    	    
    return(state);
}
uint8 SYS_ActOpen(uint8 state) 
{
    /* initialize open loop mode */
    
    CST_StartOpenLp();
    
    return(state);
}	
uint8 SYS_ActClose(uint8 state) 
{
    /* initialize close loop mode */
    CST_StartCloseLp();
    
    return(state);
}	
uint8 SYS_ActReset(uint8 state)
{
    /* clear all error flags execpt fatal (event error, mode error) */
    
    g_SysError.dd = 0;
    
    return(state);
}	

uint8 SYS_ActStop(uint8 state)
{
    /* stop inverter control */
    
    SYS_StopPWM();
    
    return(state);
}

// uint8 SYS_ActHeat(uint8 state)
// {
//     /* heat control */
//     	    
//     return(state);
// }

uint8 SYS_Act1HZ(uint8 state)
{
    /* 1HZ control */
            
    return(state);
}
/*=============================================================================*/
/*         Active error events                                                  */
/*=============================================================================*/
uint8 SYS_ActErr00(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.IPMFo_edge = 1;
    
    return(state);
}	

uint8 SYS_ActErr01(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.IPMFo_level = 1;
    
    return(state);
}	
uint8 SYS_ActErr02(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.iuOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr03(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.ivOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr04(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.iwOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr05(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.VDCOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr06(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.VDCUnder = 1;
    
    return(state);
}	
uint8 SYS_ActErr07(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.StepLoss = 1;
    
    return(state);
}	
uint8 SYS_ActErr08(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.SpeedOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr09(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.PhaseLoss = 1;
    
    return(state);
}	
uint8 SYS_ActErr10(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.StartFailed = 1;
    
    return(state);
}	
uint8 SYS_ActErr11(uint8 state)
{
    /* set PFC control error flag */
    g_SysError.bits.PFCFo = 1;
    
//    /* clear PFC fault interrupt */
//    OCINT = 0;                      
    
    return(state);
}	
uint8 SYS_ActErr12(uint8 state)
{
    /* set PFC control error flag */
    
    g_SysError.bits.IACOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr13(uint8 state)
{
    /* set PFC control error flag */
    
    g_SysError.bits.VACOver = 1;
    
    return(state);
}	
uint8 SYS_ActErr14(uint8 state)
{
    /* set PFC control error flag */
    
    g_SysError.bits.VACUnder = 1;
    
    return(state);
}	
uint8 SYS_ActErr15(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.VACDrop = 1;
    
    return(state);
}	
uint8 SYS_ActErr16(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.VACJump = 1;
    
    return(state);
}	
uint8 SYS_ActErr17(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.VACStop = 1;
    
    return(state);
}	
uint8 SYS_ActErr18(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.ixADErr = 1;
    
    return(state);
}	
uint8 SYS_ActErr19(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.IACADErr = 1;
    
    return(state);
}	
uint8 SYS_ActErr20(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.IPMInit = 1;
    
    return(state);
}	
uint8 SYS_ActErr21(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.PFCInit = 1;
    
    return(state);
}	
uint8 SYS_ActErr22(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.Flash = 1;
    
    return(state);
}
uint8 SYS_ActErr23(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.Ipmot = 1;
    
    return(state);
}
uint8 SYS_ActErr24(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.Td = 1;
    
    return(state);
}
uint8 SYS_ActErr25(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.Tc = 1;
    
    return(state);
}
uint8 SYS_ActErr26(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.Ta = 1;
    
    return(state);
}
uint8 SYS_ActErr27(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.COMM = 1;
    
    return(state);
}
uint8 SYS_ActErr28(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.FanOC = 1;
    
    return(state);
}
uint8 SYS_ActErr29(uint8 state)
{
    /* set inverter control error flag */
    
    g_SysError.bits.FanError = 1;
    
    return(state);
}
uint8 SYS_ActErr30(uint8 state)
{
    /* set system event error flag */
    
    g_SysError.bits.Event = 1;
    
    return(state);
}	
//uint8 SYS_ActErr31(uint8 state)
//{
//    /* set system mode error flag */
//    
//    g_SysError.bits.Mode = 1;
//    
//    return(state);
//}

/*=============================================================================
Function Name: 	SYS_ExecEvent ( in 2ms loop)   
Description:	  Event process
                System mode change according to system state table

Input:      
Return:	 state, control or error flags	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void SYS_ExecEvent(uint16 event)
{
 //   uint16 t_SysMode;

    
  //  t_SysMode = SystemMode;

    if (event >= SYS_EVENT_MAX)					/** ? event Overflow **/
    {
		SYS_StopPWM();       
        SystemMode = MODE_ERROR;
        g_SysError.bits.Event = 1;
    }
    else if (SystemMode >= SYS_STATE_MAX )	    /** ? state Overflow **/
    {
        SYS_StopPWM();        
        SystemMode = MODE_ERROR;
        g_SysError.bits.Mode = 1;
    }
    else
    {
    	/* get next system mode */
        SystemMode = ( SysActionTable[event][SystemMode] ) ( SysStateTable[event][SystemMode] );
    }
   
}

/*=============================================================================
Function Name: 	SYS_ExecErrEvent ( in 2ms loop)   
Description:	  Error event process
								1. Stop PWM output
								2. system mode change accroding to system state table

Input:      
Return:	 state, control or error flags	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void SYS_ExecErrEvent(uint16 event)
{
 //   uint16 t_SysMode;
    
//    /* Stop PWM */   
    SYS_StopPWM();

  //  t_SysMode = SystemMode;
    if (event >= SYS_EVENT_MAX)					/** ? event Overflow **/
    {
        SystemMode = MODE_ERROR;
        g_SysError.bits.Event = 1;
    }
    else if (SystemMode >= SYS_STATE_MAX )	    /** ? state Overflow **/
    {
        SystemMode = MODE_ERROR;
        g_SysError.bits.Mode = 1;
    }
    else
    {
    	/* get next system mode */
        /* Execute active event */
        
        SystemMode = ( SysActionTable[event][SystemMode] ) ( SysStateTable[event][SystemMode] );
    }
}
///*=============================================================================
//																
//            Name:       SYS_ExecIPMEvent (in PWM interrupt)  
//            Function:   IPM fault(Error) event process
//                        1. Stop PWM output
//                        2. system mode change accroding to system state table
//                        3. ignore interrupt enable/disable										
//            Input:		Event number
//            Return:		SystemMode
//            Date:       2014/7/28								
//																
//=============================================================================*/
//void SYS_ExecIPMEvent(uint16 event)
//{
//    unsigned short t_SysMode;
//    
////    /* stop PFC control */
//		SYS_StopPWM();
//	
//    t_SysMode = SystemMode;
//    if (event >= SYS_EVENT_MAX)					/** ? event Overflow **/
//    {
//        SystemMode = MODE_ERROR;
//        g_SysError.bits.Event = 1;
//    }
//    else if (t_SysMode >= SYS_STATE_MAX )	    /** ? state Overflow **/
//    {
//        SystemMode = MODE_ERROR;
//        g_SysError.bits.Mode = 1;
//    }
//    else
//    {
//    	/* get next system mode */
//        /* Execute active event */
//        
//        SystemMode = ( SysActionTable[event][t_SysMode] ) ( SysStateTable[event][t_SysMode] );
//    }
//}

/*=============================================================================
Function Name: 	SYS_ModeCtrl ( in 2ms loop)   
Description:	  System mode process
                system mode change accroding to system state table

Input:      
Return:	 state, control or error flags	

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
void SYS_ModeCtrl(void)
{    
	
	if (SystemCMD == emCommenStop)
	{
//		g_MtSpeed.FreqTarget = 0;
		if(g_MtCtrl.bStopMode	== STOP_FREE)
		{			
			SYS_ExecEvent(ACT_STOP);
		}
		else if(g_MtCtrl.bStopMode	== STOP_DEC)	
		{
			if(g_MtSpeed.FreqRefReal < STOP_FREQ)
			{
				SYS_ExecEvent(ACT_STOP);
			}
		}
		else
		{
			if(g_MtSpeed.FreqRefReal < STOP_BREAKFREQ)
			{
				SYS_ExecEvent(ACT_STOP);
			}	
		}
	}	
	
	switch (SystemMode)
	{
		case MODE_STOP:
					if (SystemCMD == emCommenRun)
					{		
							// V1.7更新：添加MPI功能后，如果Mpi结束，不断电直接运行，需要添加强制初始化
							MT_CtrlInit();		// MPI添加
							
						
							#if TRACESTART_ENABLE	== 0
							SYS_ExecEvent(ACT_RUN); 
							#else
              SYS_ExecEvent(ACT_TRACE);
							#endif
					}
                    #if CFG_MPI_ENABLE
					else if (SystemCMD == emCommenIdent)		// MPI入口
					{
						SystemMode = MODE_MOTORIDENT;
						g_stMpiComand = MpiCommenStd;					//V1.7更新，用于指示，不做具体用途
					}	
                    #endif
                    
					break;
			case MODE_CHARGE:       
					CST_ChargeCtrl();
				 
					break;
			case MODE_BOOT:       
					CST_BootCtrl();
					
					break;
			case MODE_OPEN_LOOP:       
					CST_OpenCtrl();
					
					break; 
			case MODE_CLOSE_LOOP:
					break;
			case MODE_TRACE:
					CST_TraceCtrl();
					break; 
			case MODE_1HZ:
					break;
			case MODE_ERROR:
                    if(g_ErrCtrl.u8ErrorResetEnable == 1)
                    {
                        g_ErrCtrl.u32ErrorResetTimer++; 
                    }
                    else
                    {
                        g_ErrCtrl.u32ErrorResetTimer = 0;
                    }
					if (g_ErrCtrl.u32ErrorResetTimer >= ERR_RECOVER_TIME || SystemCMD == emCommenErrorClear) //stop 3min 
					{
							g_ErrCtrl.u32ErrorResetTimer = ERR_RECOVER_TIME;							
							g_SysError.dd = g_SysError.dd & 0x00000000;
                            g_ErrCtrl.bIPMFoError = 0;
							if(g_ErrCtrl.u8ErrorCode == emErrorNone)
							{ 
                                g_ErrCtrl.u8ErrorResetEnable = 0;
                                SYS_ExecEvent(ACT_STOP);
                                SYS_ExecEvent(ACT_RESET);
                                g_ErrCtrl.u32ErrorResetTimer = 0;
							}             
					}
					break;
#if CFG_MPI_ENABLE                    
			case MODE_MOTORIDENT:		//MPI
					CST_MotorIdent();	
					break;
#endif            
			default:
				
					break; 
	}
}
