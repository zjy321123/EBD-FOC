#ifndef _InitRPE_H_
#define _InitRPE_H_

/*=============================================================================*/
/*
 * 程序模块使能
   InitRPE_Inductance 电感法定位使能
 */

/*=============================================================================*/
/*
 * 程序宏定义
 */

#define SetADC2SignleMode(temp) __NOP()

#define SetADC2OrgMode(temp) __NOP()
#define ADC3_BUSY()             MOTOR_ADC->ADCON1.BIT.ADSOC
#define SET_ADC3_START()        MOTOR_ADC->ADCON1.BIT.ADSOC = 1
#define GetCurrent(x)           SET_ADC3_START();while(ADC3_BUSY()){}x = (uint16)MOTOR_ADC->ADDR0

// 定位返回数值
// 正常数值 0-5, 异常6/7
#define INITPRE_FLT     6
#define INITPRE_FAIL    7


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
unsigned char MotorPositionInductance(void);

#endif // InitRPE_Inductance

