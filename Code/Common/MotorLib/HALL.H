

typedef struct
{
    uint8 Io[8];                   //Hall角度
    uint8 BackIo[8];
    uint8 Position[8];
    uint8 BackPosition[8];
    uint8 HighLow[8];               //Hall角度
    uint8 BackHighLow[8];
    uint8 PositionTemp;             //临时位置
    uint8  HighSpeedCnt;
#ifdef SH_STRUCT_ALIGN_EN
    uint8 rev[2];
#endif    
	  uint32 PwmCnt;
    _iq Theta[8];                   //Hall角度
    _iq ThetaNext[8];         //Hall角度限制
    _iq Time[8];                //Hall时间

}IOHALL;

typedef struct
{
    _iq Theta;                   //Hall角度
    _iq ThetaNext;               //Hall角度
    _iq ThetaAcc; 
		_iq HallSpeed;
    uint8 Position;
		uint8 HallError;
    uint8_t rev[2];
    uint32 HtimeSum;
}RUN_OUT;

typedef union
{
	uint32 Hall;
}TIMER;

//extern RUN_OUT idata g_HallRun;
//extern IOHALL xdata g_IoHall; 
//extern TIMER data g_Timer;

//extern bit data ForwardFlag; 
//extern bit data BackwardFlag;
//extern bit data HighSpeedFlag;


//#define THETA_ERROR      (32767/180*5.0)           //(-0x2AAA)
#define THETA_ERROR       IQ15(0.0/180)             //(-0x2AAA)

//#define PWM_FREQ    (CFG_MCM1_PWMP_F/1000) 
//#define POSTP_INIT   CFG_MCM1_PWMPSQ_INIT
#define HALL_IO			(HALL_CAP)                  //((((P0<<2)&0x4)|((P3>>6)&0x3))^2)
#define PWM_FC           (PWM_FREQ/(POSTP_INIT+1)*1000)   //16k

#define PWM_CNT_SPEED       25
#define PWM_CNT_ENTER    (PWM_FC/6/PWM_CNT_SPEED)        //speed = 15hz, 6 hall/round
#define PWM_CNT_EXIT     (PWM_FC/6/(PWM_CNT_SPEED-5))        //speed = 10hz, 6 hall/round

#define PWM_CNT_MAX       PWM_FC*2   //2S

#define HIGH_FQ_POSITION  6
           
#define HALL_TIMER_FQ						CFG_PCA0_CLK/1000	
#define PWM_TM_ACC_DIV_360     ((uint32)(HALL_TIMER_FQ*65536/PWM_FC)*1000)
#define PWM_TM_ACC_DIV_60      PWM_TM_ACC_DIV_360/6										
void InitHall(void);
void Isr_Hall(void);
void Reset_Hall(void);
