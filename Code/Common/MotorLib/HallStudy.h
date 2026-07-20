#ifndef _HALLSTUDY_H_
#define _HALLSTUDY_H_

/*=============================================================================*/
/*
 * 程序模块使能
   Hall study
 */

/*=============================================================================*/
/*
 * 程序宏定义 
 */
 // 整体提前角度
#define THETA_P_DEG1 			(IQ15(-60.0/180))		// (3.5*65536/360)			
// #define THETA_N_DEG1 			(IQ15(-60.0/180))		// (7.0*65536/360)	

 
 typedef struct
 {
    uint8 bHallStudy		    :1;
    uint8 bHallStudyFail	  :1;
    uint8 bHallError        :1;
    uint8 bHallType         :1;
    uint8 BackFlag          :1;
    uint8 rev_bits          :3;
    uint8 HallIO;
    uint8 ucHallTable[8];
    uint8 ucPhaseSequence[8];
    uint16 StudyDuty;
    uint8 StudyHallStats;
#ifdef  SH_STRUCT_ALIGN_EN
    uint8 rev;
#endif     
 }TYP_HallStudy;


/*=============================================================================*/
/*
 * 变量类型定义
 */

/*=============================================================================*/
/*
 * 变量定义
 */

/*=============================================================================*/
/*
 * 函数声明
 */
void StudyHallByDirMotorProg(void);
 void ReadIoHall(void);
void HallreDefine(void);
 
 extern TYP_HallStudy xdata g_HallStudy;
#endif // InitRPE_Inductance

