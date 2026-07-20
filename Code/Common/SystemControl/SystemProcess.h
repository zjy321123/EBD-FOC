/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : system process.h
Description :  compressor motor control function
Notice           :
                    1: 
    
Author         : shawn.wan (email: shawn.wan@sinowealth.com)
Date             : 2017/1/9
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
0.0       2016/12/8          shawn.wan       Just build the function
0.1
==============================================================================*/
void SYS_StartPWM(void);
void SYS_StopPWM(void);
void SYS_ExecEvent(uint16 event);
void SYS_ExecErrEvent(uint16 event);
//void SYS_ExecIPMEvent(uint16 event);
void SYS_ModeCtrl(void);
uint8 SYS_ActNone(uint8 state);
uint8 SYS_ActRun(uint8 state); 
uint8 SYS_ActBoot(uint8 state); 
uint8 SYS_ActOpen(uint8 state); 
uint8 SYS_ActClose(uint8 state); 
uint8 SYS_ActReset(uint8 state);
uint8 SYS_ActStop(uint8 state);
uint8 SYS_ActTrace(uint8 state);
uint8 SYS_Act1HZ(uint8 state);


uint8 SYS_ActErr00(uint8 state);
uint8 SYS_ActErr01(uint8 state);
uint8 SYS_ActErr02(uint8 state);
uint8 SYS_ActErr03(uint8 state);
uint8 SYS_ActErr04(uint8 state);
uint8 SYS_ActErr05(uint8 state);
uint8 SYS_ActErr06(uint8 state);
uint8 SYS_ActErr07(uint8 state);
uint8 SYS_ActErr08(uint8 state);
uint8 SYS_ActErr09(uint8 state);
uint8 SYS_ActErr10(uint8 state);
uint8 SYS_ActErr11(uint8 state);
uint8 SYS_ActErr12(uint8 state);
uint8 SYS_ActErr13(uint8 state);
uint8 SYS_ActErr14(uint8 state);
uint8 SYS_ActErr15(uint8 state);
uint8 SYS_ActErr16(uint8 state);
uint8 SYS_ActErr17(uint8 state);
uint8 SYS_ActErr18(uint8 state);
uint8 SYS_ActErr19(uint8 state);
uint8 SYS_ActErr20(uint8 state);
uint8 SYS_ActErr21(uint8 state);
uint8 SYS_ActErr22(uint8 state);
uint8 SYS_ActErr23(uint8 state);
uint8 SYS_ActErr24(uint8 state);
uint8 SYS_ActErr25(uint8 state);
uint8 SYS_ActErr26(uint8 state);
uint8 SYS_ActErr27(uint8 state);
uint8 SYS_ActErr28(uint8 state);
uint8 SYS_ActErr29(uint8 state);
uint8 SYS_ActErr30(uint8 state);
//uint8 SYS_ActErr31(uint8 state);
//uint8 SYS_ActErr32(uint8 state);
//uint8 SYS_ActErr33(uint8 state);


/* define constants */
#define SYS_EVENT_MAX                   38
#define SYS_STATE_MAX                   8

enum s_event
{
    ACT_STOP = 0,                       /* 0 */
    ACT_RUN,                            /* 1 */
    ACT_RESET,                          /* 2 */ 
    ACT_BOOT,                           /* 3 */  
    ACT_OPEN,                           /* 4 */  
    ACT_CLOSE,                          /* 5 */ 
    ACT_TRACE,                           /* 6 */  
    ACT_NONE,                           /* 7 */
      
    ACT_ERR00,                          /* 8 */
    ACT_ERR01,                          /* 9 */ 
    ACT_ERR02,                          /* 10 */ 
    ACT_ERR03,                          /* 11 */ 
    ACT_ERR04,                          /* 12 */ 
    ACT_ERR05,                          /* 13 */ 
    ACT_ERR06,                          /* 14 */ 
    ACT_ERR07,                          /* 15 */ 
    ACT_ERR08,                          /* 16 */ 
    ACT_ERR09,                          /* 17 */ 
    ACT_ERR10,                          /* 18 */ 
    ACT_ERR11,                          /* 19 */ 
    ACT_ERR12,                          /* 20 */ 
    ACT_ERR13,                          /* 21 */ 
    ACT_ERR14,                          /* 22 */ 
    ACT_ERR15,                          /* 23 */ 
    ACT_ERR16,                          /* 24 */ 
    ACT_ERR17,                          /* 25 */ 
    ACT_ERR18,                          /* 26 */ 
    ACT_ERR19,                          /* 27 */ 
    ACT_ERR20,                          /* 28 */ 
    ACT_ERR21,                          /* 29 */
    ACT_ERR22,                          /* 30 */ 
    ACT_ERR23,                          /* 31 */ 
    ACT_ERR24,                          /* 32 */
    ACT_ERR25,                          /* 33 */ 
    ACT_ERR26,                          /* 34 */ 
    ACT_ERR27,                          /* 35 */

    ACT_ERR28,                          /* 36 */
    ACT_ERR29,                          /* 37 */

    ACT_ERR32,                          /* 38 */
    ACT_ERR33,                          /* 39 */ 
		
};

enum s_sysmode
{
    MODE_STOP = 0,                      /* 0 */
    MODE_CHARGE,                        /* 1 */
    MODE_BOOT,                          /* 2 */ 
    MODE_OPEN_LOOP,                     /* 3 */  
    MODE_CLOSE_LOOP,                    /* 4 */  
    MODE_ERROR,                         /* 5 */ 
    MODE_TRACE,                         /* 6 */  
    MODE_1HZ,                           /* 7 */  
    MODE_SQUARTFUNCTION,								/* 8 */	
		MODE_MOTORIDENT										/* 9 */	
};



//--------------------------------------
// constant definition
//--------------------------------------
#define COMMEN_NONE()       {SystemCMD = emCommenNone;}
#define COMMEN_RUN()        {SystemCMD = emCommenRun;}
#define COMMEN_STOP()       {SystemCMD = emCommenStop;}
#define COMMEN_ERROR()      {SystemCMD = emCommenError;}
#define COMMEN_ERRORCLEAR() {SystemCMD = emCommenErrorClear;}

//±±¨î«ü¥O
enum{
    emCommenNone = 0,
    emCommenRun,
    emCommenStop,
    emCommenError,
    emCommenErrorClear,
    emCommenIdent				// Rs¡¢Ls
};


/*-----------------------------------------------------------------------------*/
/* define extern varibles */
extern  uint8 SystemMode;
extern  uint8 xdata SystemCMD;                 /* System CMD */ 

/*-----------------------------------------------------------------------------*/
uint8 TimeOut(uint16* timer, uint16 limit);
uint8 TimeOut1(uint16* timer, uint16 limit);		//lkx debug
uint8 TimeOut1Ms(uint16* timer, uint16 limit);
void DelayUS(uint16 Dtimer);
void DelayMS(uint16 Dtimer);
