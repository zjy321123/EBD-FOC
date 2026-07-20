/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : error process.h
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
//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif
//--------------------------------------
// constant definition
//--------------------------------------
enum
{
    emErrorNone = 0,
    emErrorIPMEdge,
    emErrorIPMLevel,
    emErrorIuOver,
    emErrorIvOver,
    emErrorIwOver,
    emErrorVdcOver,
    emErrorVdcUnder,
    emErrorStepLoss,
    emErrorSpeedOver,
    emErrorPhaseLose,
    emErrorStartFail,
    emErrorPFCFo,
    emErrorIACOver,
    emErrorVACOver,
    emErrorVACUnder,
    emErrorVACDrop,
    emErrorVACJump,
    emErrorVACStop,
    emErrorIphaseOffset,
    emErrorIacOffset,
    emErrorIPMInit,
    emErrorPFCInit,
    emErrorFlash,
    emErrorIPMOt,
    emErrorTd,
    emErrorTc,
    emErrorTa,
    emErrorCOMM,
    emErrorFanOC,
    emErrorFan,
    emErrorEvent,
    emErrorMode,
    emErrorFANIPMOt,
    emErrorHold,

};

#define ERROR_RESETCOUNT 4

#define IPMEdge_Error_FLAG       0
#define IPMLevel_ERROR_FLAG      1
#define IuOver_ERROR_FLAG        2
#define IvOver_ERROR_FLAG        3
#define IwOver_ERROR_FLAG        4
#define VdcOver_ERROR_FLAG       5
#define VdcUnder_ERROR_FLAG      6
#define StepLoss_ERROR_FLAG      7
#define SpeedOver_ERROR_FLAG     8
#define PhaseLose_ERROR_FLAG     9
#define StartFail_ERROR_FLAG     10
#define PFCFo_ERROR_FLAG         11
#define IACOver_ERROR_FLAG       12
#define VACOver_ERROR_FLAG       13
#define VACUnder_ERROR_FLAG      14
#define VACDrop_ERROR_FLAG       15
#define VACJump_ERROR_FLAG       16
#define VACStop_ERROR_FLAG       17
#define IphaseOffset_ERROR_FLAG  18
#define IacOffset_ERROR_FLAG     19
#define IPMInit_ERROR_FLAG       20
#define PFCInit_ERROR_FLAG       21
#define Flash_ERROR_FLAG         22
#define IPMOt_ERROR_FLAG         23
#define Td_ERROR_FLAG            24
#define Tc_ERROR_FLAG            25
#define Ta_ERROR_FLAG            26
#define COMM_ERROR_FLAG          27
#define FANOC_ERROR_FLAG         28
#define FAN_ERROR_FLAG           29
#define Event_ERROR_FLAG         30
#define Mode_ERROR_FLAG          31

#define IPMEdge_Error      ((uint32)1<<IPMEdge_Error_FLAG)                                    
#define IPMLevel_ERROR     ((uint32)1<<IPMLevel_ERROR_FLAG)                                   
#define IuOver_ERROR       ((uint32)1<<IuOver_ERROR_FLAG)                                     
#define IvOver_ERROR       ((uint32)1<<IvOver_ERROR_FLAG)                                     
#define IwOver_ERROR       ((uint32)1<<IwOver_ERROR_FLAG)                                     
#define VdcOver_ERROR      ((uint32)1<<VdcOver_ERROR_FLAG)                                    
#define VdcUnder_ERROR     ((uint32)1<<VdcUnder_ERROR_FLAG)                                   
#define StepLoss_ERROR     ((uint32)1<<StepLoss_ERROR_FLAG)                                   
#define SpeedOver_ERROR    ((uint32)1<<SpeedOver_ERROR_FLAG)                                  
#define PhaseLose_ERROR    ((uint32)1<<PhaseLose_ERROR_FLAG)                                  
#define StartFail_ERROR    ((uint32)1<<StartFail_ERROR_FLAG)                                  
#define PFCFo_ERROR        ((uint32)1<<PFCFo_ERROR_FLAG)                                      
#define IACOver_ERROR      ((uint32)1<<IACOver_ERROR_FLAG)                                    
#define VACOver_ERROR      ((uint32)1<<VACOver_ERROR_FLAG)                                    
#define VACUnder_ERROR     ((uint32)1<<VACUnder_ERROR_FLAG)                                   
#define VACDrop_ERROR      ((uint32)1<<VACDrop_ERROR_FLAG)                                    
#define VACJump_ERROR      ((uint32)1<<VACJump_ERROR_FLAG)                                    
#define VACStop_ERROR      ((uint32)1<<VACStop_ERROR_FLAG)                                    
#define IphaseOffset_ERROR ((uint32)1<<IphaseOffset_ERROR_FLAG)                               
#define IacOffset_ERROR    ((uint32)1<<IacOffset_ERROR_FLAG)                                  
#define IPMInit_ERROR      ((uint32)1<<IPMInit_ERROR_FLAG)                                    
#define PFCInit_ERROR      ((uint32)1<<PFCInit_ERROR_FLAG)                                    
#define Flash_ERROR        ((uint32)1<<Flash_ERROR_FLAG)                                     
#define IPMOt_ERROR        ((uint32)1<<IPMOt_ERROR_FLAG)                                     
#define Td_ERROR           ((uint32)1<<Td_ERROR_FLAG)                                     
#define Tc_ERROR           ((uint32)1<<Tc_ERROR_FLAG)                                     
#define Ta_ERROR           ((uint32)1<<Ta_ERROR_FLAG)                                     
#define COMM_ERROR         ((uint32)1<<COMM_ERROR_FLAG)                                     
#define FANOC_ERROR        ((uint32)1<<FANOC_ERROR_FLAG)                                     
#define FAN_ERROR          ((uint32)1<<FAN_ERROR_FLAG)                                     
#define Event_ERROR        ((uint32)1<<Event_ERROR_FLAG)                                      
#define Mode_ERROR         ((uint32)1<<Mode_ERROR_FLAG) 


//#define FANIPMOt_ERROR_FLAG     0
//#define Hold_ERROR_FLAG         1

//#define FANIPMOt_ERROR          ((uint32)1<<FANIPMOt_ERROR_FLAG)                                    
//#define Hold_ERROR              ((uint32)1<<Hold_ERROR_FLAG)  

typedef union
{
    uint32 dd;                   /* error word */
    struct
    {	
        /* define error bits  */
        uint8 IPMFo_edge:   1;       /*  0: IPM fault at edge  */	
        uint8 IPMFo_level:  1;       /*  1: IPM fault at level */
        uint8 iuOver:       1;       /*  2: u phase current overflow */
        uint8 ivOver:       1;       /*  3: v phase current overflow */
        uint8 iwOver:       1;       /*  4: w phase current overflow */
        uint8 VDCOver:      1;       /*  5: DC overvoltage  */
        uint8 VDCUnder:     1;       /*  6: DC undervoltage */
        uint8 StepLoss:     1;       /*  7: Step loss */	
                
        uint8 SpeedOver:    1;       /*  8: Speed over */
        uint8 PhaseLoss:    1;       /*  9: phase loss */
        uint8 StartFailed:  1;       /* 10: failed to start */	
        uint8 PFCFo:        1;       /* 11: AC bus current fault (hardware) */
        uint8 IACOver:      1;       /* 12: AC bus current overflow (program) */
        uint8 VACOver:      1;       /* 13: AC bus overvoltage */
        uint8 VACUnder:     1;       /* 14: AC bus undervoltage */
        uint8 VACDrop:      1;       /* 15: AC bus voltage drop over limit */	

        uint8 VACJump:      1;       /* 16: AC bus voltage jump over limit */
        uint8 VACStop:      1;       /* 17: AC bus voltage stop (power off) */
        uint8 ixADErr:      1;       /* 18: iu/iv/iw AD offset error */
        uint8 IACADErr:     1;       /* 19: AC bus current AD offset error */
        uint8 IPMInit:      1;       /* 20: IPM initialization (pwm pin) error */
        uint8 PFCInit:      1;       /* 21: PFC PWM output pin error */	
        uint8 Flash:        1;				/* 22*/
        uint8 Ipmot:        1;				/* 23*/
                
        uint8 Td:           1;				/* 24*/
        uint8 Tc:           1;				/* 25*/
        uint8 Ta:           1;				/* 26*/
        uint8 COMM:         1;				/* 27*/
        uint8 FanOC:        1;				/* 28*/
        uint8 FanError:     1;	
        uint8 Event:        1;       /* 30: event number error */
        uint8 Mode:         1;       /* 31: mode error */	
   }bits;
}s_error;


typedef struct
{
	
    uint32  u32ErrorResetTimer;
//    uint16  u16LEDTimer;
//	uint16  u16FanResetCount;
    uint8   u8LEDTimer;
    uint8   u8FanResetCount; /* for code size */
#if 0    
	uint16  u16CompResetCount;
	uint16  u16IPMFoResetCount;
#endif    
	
    uint16 iuLpCnt;                 /* iw error detection counter */
    uint16 iuCnt;                 /* iu error detection counter */
    uint16 ivLpCnt;                 /* iw error detection counter */
    uint16 ivCnt;                 /* iv error detection counter */
    uint16 iwLpCnt;                 /* iw error detection counter */
    uint16 iwCnt;                 /* iw error detection counter */
#if 0    
    uint16 ixTime;                /* iu/iv/iw error detection time */
#endif    
    
    uint16 VdcOvLpCnt;            /* AC over current detection count in main loop */
    uint16 VdcOvCnt;              /* DC over voltage detection counter */
#if 0    
    uint16 VdcOvTime;             /* DC over voltage detection time */           
#endif    
    
    uint16 VdcUnLpCnt;            /* AC over current detection count in main loop */
    uint16 VdcUnCnt;              /* DC under voltage detection counter */
#if 0    
    uint16 VdcUnTime;             /* DC under voltage detection time */   
#endif    
    
    uint16 VacOvLpCnt;            /* AC over current detection count in main loop */
    uint16 VacOvCnt;              /* AC over voltage detection counter */
#if 0    
    uint16 VacOvTime;             /* AC over voltage detection time */   
#endif    
    
    uint16 VacUnLpCnt;            /* AC over current detection count in main loop */
    uint16 VacUnCnt;              /* AC under voltage detection counter */
#if 0    
    uint16 VacUnTime;             /* AC under voltage detection time */   
#endif    

    uint16 VacStopLpCnt;          /* AC over current detection count in main loop */
    uint16 VacStopCnt;            /* AC voltage 0 detection counter */
#if 0    
    uint16 VacStopTime;           /* AC voltage 0 detection time */   
#endif    
      
    uint16 IacLpCnt;              /* AC over current detection count in main loop */
    uint16 IacCnt;                /* AC over current detection counter */
#if 0    
    uint16 IacTime;               /* AC over current detection time */   
#endif    

    uint16 EstCnt;                /* Speed estimation over detection counter */
	uint16 EstCnt1;
#if 0    
    uint16 EstTime;               /* Speed estimation over detection time */   
#endif    
    uint16 wrCnt;                 /* Speed error over detection counter */
#if 0    
    uint16 wrTime;                /* Speed error over detection time */   
#endif    
    
    uint16 iqZeroCnt;             /* Speed error over detection counter */
#if 0    
    uint16 iqZeroTime;            /* Speed error over detection time */   
#endif    
		
	uint16 CloseLoopTimer;
	uint16 OneSecondTimer;
#if 0  
    _iq ixMax;                        /* iu/iv/iw maximum for overcurrent detection */
    _iq IacMax;                       /* AC bus current maximum for overcurrent detection */
    _iq VdcMax;                       /* DC bus voltage maximum for overvoltage detection */    
    _iq VdcMin;                       /* DC bus voltage minimum for underovltage detection */    
    _iq VacMax;                       /* AC bus voltage maximum for overvoltage detection */	
    _iq VacMin;                       /* AC bus voltage minimum for undervoltage detection */	
    _iq VacStop;                      /* AC bus voltage for 0 detection (input nothing ) */	
    _iq wrMax;                        /* control speed error maximum */
    _iq EstMin;                       /* estimation speedd error minimum */
#endif		
	uint8  u8ErrorControlEn; 
    uint8  u8ErrorCode;
	uint8  u8ErrorCodeIndoor;
    uint8  u8ErrorCodeIndoor_bak;
    uint8  u8ErrorResetEnable;
        
		uint8 bIPMFoError :1;
		uint8 bIPMOtError :1;
        uint8 reserve:      6;       /* for alignment warning*/
//#ifdef SH_STRUCT_ALIGN_EN
//    uint8   rev[2];
//#endif
}e_ctrl;

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif

/*-----------------------------------------------------------------------------*/
/* define extern varibles */
//extern cmotor_ad                        g_CMADC;
//extern cmotor_speed                     g_CMwr;
//extern cmotor_ctrl                      g_MtCtrl;


//--------------------------------------
// global variable definition
//--------------------------------------
extern  e_ctrl xdata g_ErrCtrl;
extern s_error xdata g_SysError;
//extern s_error1   g_SysError1;
//extern  uint8  ErrorDisplayTable[][4];

//--------------------------------------
// global function definition
//--------------------------------------
void TM_ErrorCtrl(void);
void MLP_ErrorCtrl(void);
void InitErrorProcess(void);
void TM_OutputPhaseCheck(void);

extern  void    SYS_ExecErrEvent(uint16);
//extern  void    SYS_ExecIPMEvent(uint16);
