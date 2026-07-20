#ifndef _squartfunction_H_
#define _squartfunction_H_

/*=============================================================================*/
/*
 * 驱动极性选择选择
 */


/*=============================================================================*/
/*
 * 程序宏定义
 */
#ifndef PWM_PERIOD
#define PWM_PERIOD	PWMP_INIT
#endif


#ifndef HALL_CAP
#define HALL_CAP  ((GPIOA->IDR&0x8)>>1)|((GPIOA->IDR&0x40)>>5)|((GPIOA->IDR&0x800)>>11)		//a3,a6,a11
#endif

// captimer
#define	Cap_STOP()		{CAPCON2 &= 0xFE;}
#define	Cap_RUN()		{CAPCON2 |= 0x01;}
#define	Cap_TF()		(CAPTIF)
#define	Cap_TFCLEAR()	{CAPTIF = 0;}
// read & wirter timer
#define	readCountCap(gTimer)							\
	{													\
		do												\
		{												\
			gTimer.Str_16data.b16dataHi = CAPTH;			\
			gTimer.Str_16data.b16dataLo = CAPTL;			\
		}while(gTimer.Str_16data.b16dataLo == 0x0 );		\
	}

#define	writerCountCap(gTimer)							\
	{													\
		Cap_STOP();										\
		CAPTH = gTimer.Str_16data.b16dataHi;				\
		CAPTL = gTimer.Str_16data.b16dataLo;				\
		Cap_TFCLEAR();									\
		Cap_RUN();										\
	}
#define	Clear_Cap_count()								\
	{													\
		CAPTH = 0x0;									\
		CAPTL = 0x0;									\
	}

#define Clear_CAP_AppCode()								\
	{													\
		Cap_STOP();										\
		Clear_Cap_count();								\
		Cap_TFCLEAR();									\
		Cap_RUN();										\
	}

#define load_Cap_AppCode(gTimer)						\
	{													\
		readCountCap(gTimer);						    \
		if(Cap_TF())									\
        {   Cap_TFCLEAR();							    \
            g_BldcSquart.TimerOverflowCnt++;            \
            if( g_BldcSquart.TimerOverflowCnt >= 5) g_BldcSquart.TimerOverflowCnt = 5;  \
        }	\
	}



// Tiemr4  256 T4CON = 0x30
#define	DelTimer_STOP()       {T4CON &= ~0x02, IEN1 &= ~0x4;}
#define	DelTimer_RUN()        {T4CON |= 0x02, IEN1 |= 0x4;}
#define	DelTimer_TF()         (T4CON & 0x80)
#define	DelTimer_TFCLR()    {T4CON &= ~0x80;}

#define	writerCountDegTimer(gTimer)                 \
	{                                               \
		DelTimer_STOP();                         \
		TL4 = gTimer.Str_16data.b16dataLo;           \
		TH4 = gTimer.Str_16data.b16dataHi;           \
		DelTimer_TFCLR();                           \
		DelTimer_RUN();                          \
	}

   
/*=============================================================================*/
/*
 * 变量类型定义
 */
typedef union
{
    unsigned long b32data;
    struct
    {
        unsigned int b32dataHi;
        unsigned int b32dataLo;
    }Str_32data;
}TYP_TimerCount32;

typedef union
{
    unsigned int b16data;
    struct
    {
        unsigned char b16dataHi;
        unsigned char b16dataLo;
	}Str_16data;  
}TYP_TiemrTemp16;


struct Typ_SquartFlag
{   
	uint8 bRunDirection		:1;
	uint8 bChangePhasse		:1;
	uint8 bTraceStartup		:1;

    uint8 bTriggerChgPhase  :1;
    uint8 bHallError        :1;
    uint8 rev               :3;
};

typedef struct
{
	struct Typ_SquartFlag SquartFlags;

  uint8 BemfIOIndex;
	uint16 TriggerPhaseCnt;

	uint8 Index;
	uint8 Indextemp;

	uint16 Duty;

	uint16 PhaseCnt;
	uint16 PhaseCntbk;	
	uint16 PhaseCmpCnt;

    uint8 TimerOverflowCnt;
  
	uint16 TimerBK;
	TYP_TiemrTemp16 Tytemp16;

    uint16 UpCount;
    uint16 DownCount;
    uint16 SetpCout[8];
       
}TYP_BLDCSQUART;



    
    
    
/*=============================================================================*/
/*
 * 变量定义
 */
extern TYP_BLDCSQUART xdata g_BldcSquart;

/*=============================================================================*/
/*
 * 函数声明
 */
void	BLDCMotorRunProg(void);
void	McmIntProg(void);
void	DirMotorON(void);
//--------------------------------------------------------------------
// PWM_MCM通道宏定义
//--------------------------------------------------------------------
#define	PWMDuty_A	PWM0D_16
#define	PWMDuty_B	PWM1D_16
#define	PWMDuty_C	PWM2D_16
#define	PWMDuty_A_DW	PWM01D_16
#define	PWMDuty_B_DW	PWM11D_16
#define	PWMDuty_C_DW	PWM21D_16

#define	AH			0			// PWM0H
#define	BH			1           // PWM1H
#define	CH			2           // PWM2H

#define	AL			3           // PWM0L
#define	BL			4           // PWM1L
#define	CL			5           // PWM2L
#define	ABCH			((1<<AH) | (1<<BH) | (1<<CH))
#define	ABCL			((1<<AL) | (1<<BL) | (1<<CL))
#define	MU_CON1_C2DAT	(ABCH|ABCL)
#define	MU_CON1_PWM		(0)

//--------------------------------------------------------------------
#if (PWM_SET_HI_LO == PWM_HI_1_LO_0)
//-------------------------
// 极性  上高,下低
//-------------------------
// pwm
#define	MU_CON2_LABC	(0)
#define	MU_CON2_HABC	(ABCH|ABCL)
#define	MU_CON2_OFF		(ABCL)
// 方波三三通 PWM 上管
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_C_AB		(  (1 << CH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_CA_B		( ((1 << CH) | (1 << AH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_A_BC		(  (1 << AH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_AB_C		( ((1 << AH) | (1 << BH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_B_CA		(  (1 << BH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_BC_A		( ((1 << BH) | (1 << CH)) 	^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_C_AB		( ((1 << AL) | (1 << BL))  	^ (ABCL) )
#define	DIR_CON2_CA_B		(  (1 << BL)				^ (ABCL) )
#define	DIR_CON2_A_BC		( ((1 << BL) | (1 << CL))	^ (ABCL) )
#define	DIR_CON2_AB_C		(  (1 << CL)			  	^ (ABCL) )
#define	DIR_CON2_B_CA		( ((1 << CL) | (1 << AL))	^ (ABCL) )
#define	DIR_CON2_BC_A		(  (1 << AL)				^ (ABCL) )

// 方波三三通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_C_AB		( (1 << CH)					| (((1 << AL) | (1 << BL)) ^ABCL) )
#define	MU_CON2_CA_B		( (1 << CH) | (1 << AH)		| ( (1 << BL)			   ^ABCL) )
#define	MU_CON2_A_BC		( (1 << AH)					| (((1 << BL) | (1 << CL)) ^ABCL) )
#define	MU_CON2_AB_C		( (1 << AH) | (1 << BH)		| ( (1 << CL)			   ^ABCL) )
#define	MU_CON2_B_CA		( (1 << BH)					| (((1 << CL) | (1 << AL)) ^ABCL) )
#define	MU_CON2_BC_A		( (1 << BH) | (1 << CH)		| ( (1 << AL)			   ^ABCL) )

// 方波二二通
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_A_B		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_A_C		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_C		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_A		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_A		( (1 << CH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_B		( (1 << CH) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_A_B		( (1 << BL) ^ (ABCL) )
#define	DIR_CON2_A_C		( (1 << CL) ^ (ABCL) )
#define	DIR_CON2_B_C		( (1 << CL) ^ (ABCL) )
#define	DIR_CON2_B_A		( (1 << AL) ^ (ABCL) )
#define	DIR_CON2_C_A		( (1 << AL) ^ (ABCL) )
#define	DIR_CON2_C_B		( (1 << BL) ^ (ABCL) )


// 方波二二通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_A_B			( (1 << AH) | ((1 << BL)^(ABCL)) )
#define	MU_CON2_A_C			( (1 << AH) | ((1 << CL)^(ABCL)) )
#define	MU_CON2_B_C			( (1 << BH) | ((1 << CL)^(ABCL)) )
#define	MU_CON2_B_A			( (1 << BH) | ((1 << AL)^(ABCL)) )
#define	MU_CON2_C_A			( (1 << CH) | ((1 << AL)^(ABCL)) )
#define	MU_CON2_C_B			( (1 << CH) | ((1 << BL)^(ABCL)) )

#define	MU_CON2_AL			( ((1 << AL)^(ABCL)) )
#define	MU_CON2_BL			( ((1 << BL)^(ABCL)) )
#define	MU_CON2_CL			( ((1 << CL)^(ABCL)) )
#define	MU_CON2_AH			( (1 << AH) | ((ABCL)) )
#define	MU_CON2_BH			( (1 << BH) | ((ABCL)) )
#define	MU_CON2_CH			( (1 << CH) | ((ABCL)) )


// 方波二二通 互补输出模式
// PMANUALCON1 0-pwm, 1-c2
#define	DIRFW_CON1_A_B		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_A_C		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_C		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_A		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_A		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_B		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIRFW_CON2_A_B		( (1 << BL) ^ (ABCL) )
#define	DIRFW_CON2_A_C		( (1 << CL) ^ (ABCL) )
#define	DIRFW_CON2_B_C		( (1 << CL) ^ (ABCL) )
#define	DIRFW_CON2_B_A		( (1 << AL) ^ (ABCL) )
#define	DIRFW_CON2_C_A		( (1 << AL) ^ (ABCL) )
#define	DIRFW_CON2_C_B		( (1 << BL) ^ (ABCL) )

// 下桥三路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIEBS_CON1_ABCL		(ABCH)
// PMANUALCON2
//#define	DIEBS_CON2_ABCL		MU_CON2_OFF

// 下桥两路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIREBS_CON1_ACL		( ((1 << AL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_ABL		( ((1 << AL)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_BCL		( ((1 << BL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_CAL		DIREBS_CON1_ACL
#define	DIREBS_CON1_BAL		DIREBS_CON1_ABL
#define	DIREBS_CON1_CBL		DIREBS_CON1_BCL
// PMANUALCON2
#define	DIREBS_CON2_ACL		( (1 << BL) ^ (ABCL) )
#define	DIREBS_CON2_ABL		( (1 << CL) ^ (ABCL) )
#define	DIREBS_CON2_BCL		( (1 << AL) ^ (ABCL) )
#define	DIREBS_CON2_CAL		DIREBS_CON2_ACL
#define	DIREBS_CON2_BAL		DIREBS_CON2_ABL
#define	DIREBS_CON2_CBL		DIREBS_CON2_BCL


#elif  (PWM_SET_HI_LO == PWM_HI_1_LO_1)
//-------------------------
// 极性 上高, 下高
//-------------------------
// pwm
#define	MU_CON2_LABC	(ABCL)
#define	MU_CON2_HABC	(ABCH)
#define	MU_CON2_OFF		(0)

// 方波三三通 PWM 上管
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_C_AB		(  (1 << CH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_CA_B		( ((1 << CH) | (1 << AH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_A_BC		(  (1 << AH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_AB_C		( ((1 << AH) | (1 << BH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_B_CA		(  (1 << BH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_BC_A		( ((1 << BH) | (1 << CH)) 	^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_C_AB		( ((1 << AL) | (1 << BL)) )
#define	DIR_CON2_CA_B		(  (1 << BL)			  )
#define	DIR_CON2_A_BC		( ((1 << BL) | (1 << CL)) )
#define	DIR_CON2_AB_C		(  (1 << CL)			  )
#define	DIR_CON2_B_CA		( ((1 << CL) | (1 << AL)) )
#define	DIR_CON2_BC_A		(  (1 << AL)			  )

// 方波三三通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_C_AB		( (1 << CH)					| (((1 << AL) | (1 << BL)) ) )
#define	MU_CON2_CA_B		( (1 << CH) | (1 << AH)		| ( (1 << BL)			   ) )
#define	MU_CON2_A_BC		( (1 << AH)					| (((1 << BL) | (1 << CL)) ) )
#define	MU_CON2_AB_C		( (1 << AH) | (1 << BH)		| ( (1 << CL)			   ) )
#define	MU_CON2_B_CA		( (1 << BH)					| (((1 << CL) | (1 << AL)) ) )
#define	MU_CON2_BC_A		( (1 << BH) | (1 << CH)		| ( (1 << AL)			   ) )

// 方波二二通
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_A_B		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_A_C		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_C		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_A		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_A		( (1 << CH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_B		( (1 << CH) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_A_B		( (1 << BL) )
#define	DIR_CON2_A_C		( (1 << CL) )
#define	DIR_CON2_B_C		( (1 << CL) )
#define	DIR_CON2_B_A		( (1 << AL) )
#define	DIR_CON2_C_A		( (1 << AL) )
#define	DIR_CON2_C_B		( (1 << BL) )

// 方波二二通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_A_B			( (1 << AH) | ((1 << BL)) )
#define	MU_CON2_A_C			( (1 << AH) | ((1 << CL)) )
#define	MU_CON2_B_C			( (1 << BH) | ((1 << CL)) )
#define	MU_CON2_B_A			( (1 << BH) | ((1 << AL)) )
#define	MU_CON2_C_A			( (1 << CH) | ((1 << AL)) )
#define	MU_CON2_C_B			( (1 << CH) | ((1 << BL)) )

// 方波二二通 互补输出模式
// PMANUALCON1 0-pwm, 1-c2
#define	DIRFW_CON1_A_B		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_A_C		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_C		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_A		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_A		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_B		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIRFW_CON2_A_B		( (1 << BL) )
#define	DIRFW_CON2_A_C		( (1 << CL) )
#define	DIRFW_CON2_B_C		( (1 << CL) )
#define	DIRFW_CON2_B_A		( (1 << AL) )
#define	DIRFW_CON2_C_A		( (1 << AL) )
#define	DIRFW_CON2_C_B		( (1 << BL) )

// 下桥三路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIEBS_CON1_ABCL		(ABCH)
// PMANUALCON2
//#define	DIEBS_CON2_ABCL		MU_CON2_OFF

// 下桥两路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIREBS_CON1_ACL		( ((1 << AL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_ABL		( ((1 << AL)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_BCL		( ((1 << BL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_CAL		DIREBS_CON1_ACL
#define	DIREBS_CON1_BAL		DIREBS_CON1_ABL
#define	DIREBS_CON1_CBL		DIREBS_CON1_BCL
// PMANUALCON2
#define	DIREBS_CON2_ACL		( (1 << BL) )
#define	DIREBS_CON2_ABL		( (1 << CL) )
#define	DIREBS_CON2_BCL		( (1 << AL) )
#define	DIREBS_CON2_CAL		DIREBS_CON2_ACL
#define	DIREBS_CON2_BAL		DIREBS_CON2_ABL
#define	DIREBS_CON2_CBL		DIREBS_CON2_BCL

#elif  (PWM_SET_HI_LO == PWM_HI_0_LO_0)
//-------------------------
// 极性 上低，下低
//-------------------------
// pwm
#define	MU_CON2_LABC	(ABCH)
#define	MU_CON2_HABC	(ABCL)
#define	MU_CON2_OFF		(ABCH|ABCL)

// 方波三三通 PWM 上管
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_C_AB		(  (1 << CH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_CA_B		( ((1 << CH) | (1 << AH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_A_BC		(  (1 << AH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_AB_C		( ((1 << AH) | (1 << BH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_B_CA		(  (1 << BH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_BC_A		( ((1 << BH) | (1 << CH)) 	^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_C_AB		( ((1 << AL) | (1 << BL))  	^ (ABCH|ABCL) )
#define	DIR_CON2_CA_B		(  (1 << BL)				^ (ABCH|ABCL) )
#define	DIR_CON2_A_BC		( ((1 << BL) | (1 << CL))	^ (ABCH|ABCL) )
#define	DIR_CON2_AB_C		(  (1 << CL)			  	^ (ABCH|ABCL) )
#define	DIR_CON2_B_CA		( ((1 << CL) | (1 << AL))	^ (ABCH|ABCL) )
#define	DIR_CON2_BC_A		(  (1 << AL)				^ (ABCH|ABCL) )

// 方波三三通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_C_AB		( ((1 << CH)			 | (1 << AL) | (1 << BL) ) ^ (ABCH|ABCL) )
#define	MU_CON2_CA_B		( ((1 << CH) | (1 << AH) | (1 << BL)			 ) ^ (ABCH|ABCL) )
#define	MU_CON2_A_BC		( ((1 << AH)			 | (1 << BL) | (1 << CL) ) ^ (ABCH|ABCL) )
#define	MU_CON2_AB_C		( ((1 << AH) | (1 << BH) | (1 << CL)			 ) ^ (ABCH|ABCL) )
#define	MU_CON2_B_CA		( ((1 << BH)			 | (1 << CL) | (1 << AL) ) ^ (ABCH|ABCL) )
#define	MU_CON2_BC_A		( ((1 << BH) | (1 << CH) | (1 << AL)			 ) ^ (ABCH|ABCL) )

// 方波二二通
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_A_B		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_A_C		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_C		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_A		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_A		( (1 << CH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_B		( (1 << CH) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_A_B		( (1 << BL) ^ (ABCH|ABCL) )
#define	DIR_CON2_A_C		( (1 << CL) ^ (ABCH|ABCL) )
#define	DIR_CON2_B_C		( (1 << CL) ^ (ABCH|ABCL) )
#define	DIR_CON2_B_A		( (1 << AL) ^ (ABCH|ABCL) )
#define	DIR_CON2_C_A		( (1 << AL) ^ (ABCH|ABCL) )
#define	DIR_CON2_C_B		( (1 << BL) ^ (ABCH|ABCL) )

// 方波二二通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_A_B			( ((1 << AH) | (1 << BL)) ^ (ABCH|ABCL) )
#define	MU_CON2_A_C			( ((1 << AH) | (1 << CL)) ^ (ABCH|ABCL) )
#define	MU_CON2_B_C			( ((1 << BH) | (1 << CL)) ^ (ABCH|ABCL) )
#define	MU_CON2_B_A			( ((1 << BH) | (1 << AL)) ^ (ABCH|ABCL) )
#define	MU_CON2_C_A			( ((1 << CH) | (1 << AL)) ^ (ABCH|ABCL) )
#define	MU_CON2_C_B			( ((1 << CH) | (1 << BL)) ^ (ABCH|ABCL) )

// 方波二二通 互补输出模式
// PMANUALCON1 0-pwm, 1-c2
#define	DIRFW_CON1_A_B		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_A_C		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_C		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_A		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_A		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_B		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIRFW_CON2_A_B		( (1 << BL) ^ (ABCH|ABCL) )
#define	DIRFW_CON2_A_C		( (1 << CL) ^ (ABCH|ABCL) )
#define	DIRFW_CON2_B_C		( (1 << CL) ^ (ABCH|ABCL) )
#define	DIRFW_CON2_B_A		( (1 << AL) ^ (ABCH|ABCL) )
#define	DIRFW_CON2_C_A		( (1 << AL) ^ (ABCH|ABCL) )
#define	DIRFW_CON2_C_B		( (1 << BL) ^ (ABCH|ABCL) )

// 下桥三路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIEBS_CON1_ABCL		(ABCH)
// PMANUALCON2
//#define	DIEBS_CON2_ABCL		MU_CON2_OFF

// 下桥两路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIREBS_CON1_ACL		( ((1 << AL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_ABL		( ((1 << AL)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_BCL		( ((1 << BL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_CAL		DIREBS_CON1_ACL
#define	DIREBS_CON1_BAL		DIREBS_CON1_ABL
#define	DIREBS_CON1_CBL		DIREBS_CON1_BCL
// PMANUALCON2
#define	DIREBS_CON2_ACL		( (1 << BL) ^ (ABCH|ABCL) )
#define	DIREBS_CON2_ABL		( (1 << CL) ^ (ABCH|ABCL) )
#define	DIREBS_CON2_BCL		( (1 << AL) ^ (ABCH|ABCL) )
#define	DIREBS_CON2_CAL		DIREBS_CON2_ACL
#define	DIREBS_CON2_BAL		DIREBS_CON2_ABL
#define	DIREBS_CON2_CBL		DIREBS_CON2_BCL


#elif  (PWM_SET_HI_LO == PWM_HI_0_LO_1)
//-------------------------
// 极性 上低，下高
//-------------------------
// pwm
#define	MU_CON2_LABC	(ABCH|ABCL)
#define	MU_CON2_HABC	(ABCL)
#define	MU_CON2_OFF		(ABCH)

// 方波三三通 PWM 上管
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_C_AB		(  (1 << CH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_CA_B		( ((1 << CH) | (1 << AH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_A_BC		(  (1 << AH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_AB_C		( ((1 << AH) | (1 << BH)) 	^ (ABCH|ABCL) )
#define	DIR_CON1_B_CA		(  (1 << BH) 				^ (ABCH|ABCL) )
#define	DIR_CON1_BC_A		( ((1 << BH) | (1 << CH)) 	^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_C_AB		( ((1 << AL) | (1 << BL))  	| (ABCH) )
#define	DIR_CON2_CA_B		(  (1 << BL)				| (ABCH) )
#define	DIR_CON2_A_BC		( ((1 << BL) | (1 << CL))	| (ABCH) )
#define	DIR_CON2_AB_C		(  (1 << CL)			  	| (ABCH) )
#define	DIR_CON2_B_CA		( ((1 << CL) | (1 << AL))	| (ABCH) )
#define	DIR_CON2_BC_A		(  (1 << AL)				| (ABCH) )

// 方波三三通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_C_AB		( (((1 << CH)			 ) ^ (ABCH)) | ((1 << AL) | (1 << BL)) )
#define	MU_CON2_CA_B		( (((1 << CH) | (1 << AH)) ^ (ABCH)) | ((1 << BL)			 ) )
#define	MU_CON2_A_BC		( (((1 << AH)			 ) ^ (ABCH)) | ((1 << BL) | (1 << CL)) )
#define	MU_CON2_AB_C		( (((1 << AH) | (1 << BH)) ^ (ABCH)) | ((1 << CL)			 ) )
#define	MU_CON2_B_CA		( (((1 << BH)			 ) ^ (ABCH)) | ((1 << CL) | (1 << AL)) )
#define	MU_CON2_BC_A		( (((1 << BH) | (1 << CH)) ^ (ABCH)) | ((1 << AL)			 ) )

// 方波二二通
// PMANUALCON1 0-pwm, 1-c2
#define	DIR_CON1_A_B		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_A_C		( (1 << AH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_C		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_B_A		( (1 << BH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_A		( (1 << CH) ^ (ABCH|ABCL) )
#define	DIR_CON1_C_B		( (1 << CH) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIR_CON2_A_B		( (1 << BL) | (ABCH) )
#define	DIR_CON2_A_C		( (1 << CL) | (ABCH) )
#define	DIR_CON2_B_C		( (1 << CL) | (ABCH) )
#define	DIR_CON2_B_A		( (1 << AL) | (ABCH) )
#define	DIR_CON2_C_A		( (1 << AL) | (ABCH) )
#define	DIR_CON2_C_B		( (1 << BL) | (ABCH) )

// 方波二二通 输出固定电平
// PMANUALCON1 = MU_CON1_C2DAT
// PMANUALCON2
#define	MU_CON2_A_B			( ((1 << AH)^ (ABCH)) | (1 << BL) )
#define	MU_CON2_A_C			( ((1 << AH)^ (ABCH)) | (1 << CL) )
#define	MU_CON2_B_C			( ((1 << BH)^ (ABCH)) | (1 << CL) )
#define	MU_CON2_B_A			( ((1 << BH)^ (ABCH)) | (1 << AL) )
#define	MU_CON2_C_A			( ((1 << CH)^ (ABCH)) | (1 << AL) )
#define	MU_CON2_C_B			( ((1 << CH)^ (ABCH)) | (1 << BL) )

// 方波二二通 互补输出模式
// PMANUALCON1 0-pwm, 1-c2
#define	DIRFW_CON1_A_B		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_A_C		( ((1 << AH)|(1 << AL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_C		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_B_A		( ((1 << BH)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_A		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIRFW_CON1_C_B		( ((1 << CH)|(1 << CL)) ^ (ABCH|ABCL) )
// PMANUALCON2
#define	DIRFW_CON2_A_B		( (1 << BL) | (ABCH) )
#define	DIRFW_CON2_A_C		( (1 << CL) | (ABCH) )
#define	DIRFW_CON2_B_C		( (1 << CL) | (ABCH) )
#define	DIRFW_CON2_B_A		( (1 << AL) | (ABCH) )
#define	DIRFW_CON2_C_A		( (1 << AL) | (ABCH) )
#define	DIRFW_CON2_C_B		( (1 << BL) | (ABCH) )

// 下桥三路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIEBS_CON1_ABCL		(ABCH)
// PMANUALCON2
//#define	DIEBS_CON2_ABCL		MU_CON2_OFF

// 下桥两路PWM 调制
// PMANUALCON1 0-pwm, 1-c2
#define	DIREBS_CON1_ACL		( ((1 << AL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_ABL		( ((1 << AL)|(1 << BL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_BCL		( ((1 << BL)|(1 << CL)) ^ (ABCH|ABCL) )
#define	DIREBS_CON1_CAL		DIREBS_CON1_ACL
#define	DIREBS_CON1_BAL		DIREBS_CON1_ABL
#define	DIREBS_CON1_CBL		DIREBS_CON1_BCL
// PMANUALCON2
#define	DIREBS_CON2_ACL		( (1 << BL) | (ABCH) )
#define	DIREBS_CON2_ABL		( (1 << CL) | (ABCH) )
#define	DIREBS_CON2_BCL		( (1 << AL) | (ABCH) )
#define	DIREBS_CON2_CAL		DIREBS_CON2_ACL
#define	DIREBS_CON2_BAL		DIREBS_CON2_ABL
#define	DIREBS_CON2_CBL		DIREBS_CON2_BCL


#endif		// #if (PWM_SET_HI_LO == ... )

enum MOTOR_DIRECTION
{
    emPOSITIVE = 0,
    emNEGATIVE = 1
};

//==============================================================================================
//#define	ClrFltcon()		MCM_DEV->PWMRLDEN = 0x55;    
//							MCM_DEV->FLTCON.BIT.FLTSTAT = 0;     
//							MCM_DEV->PWMRLDEN = 0xAA

//#define	HasFltFlag()		MCM_DEV->FLTCON.BIT.FLTSTAT

#define	SwOffAll()		    MCM_DEV->PMANUALCON2.V32 = MU_CON2_OFF
#define	SwOnLomos()			MCM_DEV->PMANUALCON2.V32 = MU_CON2_LABC
#define	SwOnHimos()			MCM_DEV->PMANUALCON2.V32 = MU_CON2_HABC
#define	ManuPWMCON2(x)	    MCM_DEV-> PMANUALCON2.V32 = x

#define	ManuDirOff()		MCM_DEV->PWMRLDEN = 0x55;					\
							MCM_DEV->PMANUALCON2.V32 = MU_CON2_OFF; 		\
							MCM_DEV->PMANUALCON1.V32 = MU_CON1_C2DAT;	\
							MCM_DEV->PWMRLDEN = 0xAA

#define	ENERGIZEabsThree()		PWMRLDEN = 0x55;;					\
								PMANUALCON2 = MU_CON2_OFF;		\
								PMANUALCON1 = DIEBS_CON1_ABCL;	\
								PWMRLDEN = 0xAA

#ifdef	PMANUALCON_1and2
#define	DatToPMANUALCON(x)	 MCM_DEV->PWMRLDEN = 0x55,MCM_DEV->PMANUALCON_1and2.V32 = (x),MCM_DEV->PWMRLDEN = 0xAA
#else
#define	DatToPMANUALCON(x)	 MCM_DEV->PWMRLDEN = 0x55,MCM_DEV->PMANUALCON1.V32 = (unsigned char)(x), MCM_DEV->PMANUALCON2.V32 = (unsigned char)(x>>8),MCM_DEV->PWMRLDEN = 0xAA
#endif

//ex: DIRM(g_BldcSquart.SquartFlags.bRunDirection, uiDir22PwmtabN, uiDir22PwmtabP, g_BldcSquart.Index);
#define	DIRM(SetDir,SetTabN,SetTabP,SetIndex)	{				\
		if(emNEGATIVE == SetDir)								\
		{	DatToPMANUALCON( SetTabN[SetIndex] ) }				\
		else													\
		{	DatToPMANUALCON( SetTabP[SetIndex] ) }				\
	}

#define	WritePWMDuty(duty)				\
	MCM_DEV->PWMRLDEN = 0x55;					\
	MCM_DEV->PWM0D = duty;					\
    MCM_DEV->PWM01D = duty;                \
	MCM_DEV->PWM1D = duty;					\
    MCM_DEV->PWM11D = duty;                \
	MCM_DEV->PWM2D = duty;					\
    MCM_DEV->PWM21D = duty;                \
	MCM_DEV->PWMRLDEN = 0xAA

#endif
