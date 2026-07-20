#ifndef _MOTORIDENT_H_
#define _MOTORIDENT_H_

extern uint8	xdata	g_stMpiComand;				// 0：none， 1：Rs、Ls，2：Ke/Fm， 3：Online， others：none
extern _iq	xdata g_stOnlineCur;

enum{
    MpiCommenNone = 0,
    MpiCommenStd,
    MpiCommenKe,
    MpiCommenOnline
};

enum
{
	STATE_MPI_STANDBY,
	STATE_MPI_CHARGE,
	STATE_MPI_ROTORALIGN,
	STATE_MPI_RS,
	STATE_MPI_LS,
	STATE_MPI_FLUX,
	STATE_MPI_ONLINE,
	STATE_MPI_QUIT,
	STATE_MPI_ERROR
};

enum
{
	STATE_MPI_RS_STANDBY,
	STATE_MPI_RS_CHARGE,
	STATE_MPI_RS_ROTORALIGN,
	STATE_MPI_RS_IDENT,
	STATE_MPI_RS_QUIT
};

enum
{
	STATE_MPI_LS_STANDBY,
	STATE_MPI_LS_DOING,
	STATE_MPI_LS_IDENT,
	STATE_MPI_LS_QUIT
};

// 暂未支持
enum
{
	MPI_ERR_NONE,
	MPI_ERR_RS_UNDERCURRATED=1,		// 额定电流设置太小
	MPI_ERR_RS_OVERCURRATED,			// 额定电流设置太高
	MPI_ERR_RS_UNDERVDCLEVEL,			// 母线电压太小(实际采样母线电压与设定额定电压之比，门限0.2)
	MPI_ERR_RS_OVERCUROFFSET,			// 电流偏置误差太大(实际采样电流偏置与设定OFFSET之差，门限0.1)
	MPI_ERR_RS_ONESTEP,						// 单台阶，也能计算得到结果，不计入MPI ERROR状态
	MPI_ERR_LS_OVERCURRATED,			//Ls辨识时额定电流设置太大，导致曲线异常
	MPI_ERR_LS_PHASELOST,					//电流采样缺相
	MPI_ERR_FM_UNDERVOLTAGE,			// 反电动势电压过低
	MPI_ERR_FM_UNDERSPEED					// 反电动势速度过低
};

//#if CFG_MPI_ENABLE 

//电阻识别时电流限定值（归一化）
#define	MPI_RS_THD1		(0.350000)
#define	MPI_RS_THD2		(0.700000)
//电感识别时电流限定值（归一化）
#define	MPI_LS_THD1		(0.700000)
#define	MPI_LS_THD2		(0.500000)
//反电动势常数识别时速度限定值（归一化）
#define	MPI_KE_FREQ		(0.250000)
//在线辨识时注入电流限定值（归一化）
#define	MPI_ONLINE_INJ_LEVEL1		(0.050000)
#define	MPI_ONLINE_INJ_LEVEL2		(0.100000)


	#define PWM_TS_DOWN_LIMIT	10	// 32位机，定时基准10us		
	#define PWM_TS_UP_LIMIT	200
#define	LSPWMTSPROTECT	(PWM_TS_UP_LIMIT+20)	
#define	LSPWMTSERROR	255										
																

extern const unsigned short MPI_RS_ENABLE_V;
extern const unsigned short MPI_LS_ENABLE_V;
extern const unsigned short MPI_KE_ENABLE_V;
extern const unsigned short MPI_ONLINE_ENABLE_V;


extern const unsigned long MPI_RS_THD1_Q24;
extern const unsigned long MPI_RS_THD2_Q24;

extern const unsigned long MPI_RS_THD1_Q23;
extern const unsigned long MPI_RS_THD2_Q23;


extern const unsigned long MPI_LS_THD1_Q24;
extern const unsigned long MPI_LS_THD2_Q24;

extern const unsigned long MPI_ONLINE_THD1_V;
extern const unsigned long MPI_ONLINE_THD2_V;

extern const unsigned long MPI_KE_FREQ_V;

extern const unsigned long MPI_RES_BUS_SHUNT_V;
extern const unsigned long MPI_RES_DW3_SHUNT_V;

//extern const unsigned long MPI_PID_ID_KP_V;
//extern const unsigned long MPI_PID_IQ_KP_V;
//extern const unsigned long MPI_PID_ID_KI_V;
//extern const unsigned long MPI_PID_IQ_KI_V;


extern const unsigned short MAINTIMER_BASE_V;
extern const unsigned short CURRENT_SAMPLE_V;
extern const unsigned short M_CURRENT_V;
extern const unsigned long SAMPLE_SEL_V;

extern const unsigned long CFG_MCM_PWMP_F_V1;
extern const unsigned short DRIVER_VOLTAGE_V;

extern const unsigned short CFG_MCM_PWMDT20_INIT_V;
extern const unsigned short CFG_MCM_PWMDT21_INIT_V;

#define		MPI_KE_SAMP_COUNT_N			11 // 2048点平均
#define		MPI_KE_SAMP_COUNT			(1<<MPI_KE_SAMP_COUNT_N)		// 2^N
#define	MPI_CLOSELOOP_STEADYTIME		(4000/MAINTIMER_BASE_V)		// 6000, 2021/5/6, 4000->2000
#define	MPI_KE_WAITSAMP_TIMEOUT			(2000/MAINTIMER_BASE_V/*3000*/)		// 2021/5/6, 2000实际只需要200ms即可， 在旧算法中是id加减时间，在新算法中是等待采样时间
#define	MPI_KE_DEBOUNCE_TIMEOUT			(2000/MAINTIMER_BASE_V/*1000*/) 		// 2021/5/6, 作为稳定时间用 



	//从284和2801相互移植时防呆。
	#define	CFG_MCM1_PWMCON1_INIT		CFG_MCM_PWMCON1_INIT
	#define	CFG_MCM1_PWMCON2_INIT		CFG_MCM_PWMCON2_INIT
	
// 2801: 4K, 1K sector, 0~3	
	#define E2_SECTOR_SIZE 					0x400
	#define E2_USER_START_SECTOR   	0x3   /* Start @ of user E2 area */
	#define E2_USER_END_SECTOR     	0x3   /* End @ of user E2 area */
	#define E2_USER_START_ADDR 			(0x0FFF0000+E2_SECTOR_SIZE*E2_USER_START_SECTOR)	//0FFF0C00
	#define	E2_USER_ELEMENT_SIZE	4			// 4 bytes
	#define E2_USER_STORE_FLAG			0x5aa53cc3
	
// 增加2条手动输出宏定义，上下桥同时设置，上桥选中相打开，下桥选中相打开
//MANUAL_PHASE(phase):把上下桥某一路设置为手动输出，并打开该路上桥或下桥， 上下桥可以任意搭配调用，上桥->下桥
//MANUAL_LON_PHASE(phase):把上下桥某一路设置为手动输出并打开下桥，关闭对应上桥（低压公板，此命令与CLPWM_PHASE相同功能，高压公板不同），需要上下桥成对调用

//低压公板默认配置：上桥高电平导通，下桥低电平导通（PWM_HI_1_LO_0）
//高压公板默认配置：上桥高电平导通，下桥高电平导通（PWM_HI_1_LO_1）
	#if (PWM_SET_HI_LO == PWM_HI_1_LO_0)		
	#define MANUAL_PHASE(phase)        MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x38);MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
	#define	MANUAL_LON_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x3F);MCM_DEV->PMANUALCON1.V32 = (phase);MCM_DEV->PWMRLDEN = 0xAA
	#endif
	#if (PWM_SET_HI_LO == PWM_HI_1_LO_1)
	#define MANUAL_PHASE(phase)        MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x00);MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
	#define	MANUAL_LON_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x07);MCM_DEV->PMANUALCON1.V32 = (phase);MCM_DEV->PWMRLDEN = 0xAA
	#endif
	#if (PWM_SET_HI_LO == PWM_HI_0_LO_0)
	#define MANUAL_PHASE(phase)        MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x3F);MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA
	#define	MANUAL_LON_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x38);MCM_DEV->PMANUALCON1.V32 = (phase);MCM_DEV->PWMRLDEN = 0xAA  	
	#endif
	#if (PWM_SET_HI_LO == PWM_HI_0_LO_1)
	#define MANUAL_PHASE(phase)        MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x07);MCM_DEV->PMANUALCON1.V32 = 0x3F;MCM_DEV->PWMRLDEN = 0xAA 
	#define	MANUAL_LON_PHASE(phase)    MCM_DEV->PWMRLDEN = 0x55;MCM_DEV->PMANUALCON2.V32 = ((phase)^0x00);MCM_DEV->PMANUALCON1.V32 = (phase);MCM_DEV->PWMRLDEN = 0xAA
	#endif	
	
extern uint8	 xdata g_stMpiStage;	
extern uint8 xdata g_stMpiState;    
extern uint8 xdata g_u8MpiSubState;  
extern uint16 	xdata g_stMpiTimerOut;

extern uint8	 xdata g_stMpiRsGetFlag;
extern uint8	 xdata g_stMpiLdGetFlag;
extern uint8	 xdata g_stMpiLqGetFlag;
extern uint8	 xdata g_stMpiKeGetFlag;
extern uint8	 xdata g_stMpiOnlineGetFlag;
extern _iq	xdata g_stMpiRsEst;	
extern _iq 	xdata g_stMpiLdEst;	
extern _iq 	xdata g_stMpiLqEst;
extern _iq 	xdata g_stMpiLsEst;	
extern _iq 	xdata g_stMpiKeEst;	
extern _iq 	xdata g_stMpiRsOnlineEst;
extern _iq 	xdata g_stMpiKeOnlineEst;

extern _iq xdata g_iqCurTHD;	
extern _iq xdata g_iqCurTHD1;
extern _iq xdata g_iqCurTHD_LS;
extern _iq	 xdata g_iqCur;
extern _iq	xdata g_iqCurFilt;
extern _iq 	xdata g_iqCurNegZero;
extern _iq 	xdata g_iqVolAvg1;



void CST_MotorIdent(void);	
void MPI_PWM_ISR(void);
void Mpi_Init(void);	
void Mpi_Rs_State(void);
void Mpi_Ls_State(void);
void Mpi_Quit(void);	


void Mpi_Rs_Init(void);
void Mpi_Rs_Charge(void);
void Mpi_Rs_RotorAlign(void);
void Mpi_Rs_Ident(void);

void Mpi_Ls_Init(void);
void Mpi_Ls_Running(void);
void Mpi_Ls_Ident(void);
void Mpi_Ls_Calc(void);
void Mpi_Ls_ISR(void);

//void Mpi_Flux_Init(void);
void Mpi_Flux_Ident(void);
void Mpi_Flux_ISR(void);

void Mpi_Online_Init(void);
void Mpi_Online_Ident(void);
void Mpi_Online_ISR(void);

void Mpi_Write_E2Block(void);
void Mpi_Read_E2Block(void);
_iq Mpi_Read_E2Addr(_iq addr);


void Ssp_WriteEEPF(unsigned int addr,unsigned char dat);
unsigned char Readat_EEPF(unsigned int addr);		
void Ssp_EraseEEPF(unsigned int addr);

void Modify_Pwm_Adc_Config(uint8	index);
#endif

//#endif
