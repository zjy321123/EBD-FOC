#ifndef _SquartCrossZeroDir_H_
#define _SquartCrossZeroDir_H_

/*=============================================================================*/
/*
 * 程序模块使能
 */

/*=============================================================================*/
/*
 */

/*=============================================================================*/
/*
 * 程序宏定义
 */
// [CMP2CON] 控制寄存器
// CMP 中断模式 3us
#define CMP_WA           (0x80) /* cmp2p0 */
#define CMP_WB           (0xA0) /* cmp2p1 */
#define CMP_WC           (0xC0) /* cmp2p2 */


// [MCMSCRN] 控制寄存器 连续与同步
#define CMP_SCAN		0x00
#define CMP_PWMTRGS_P	0x02
#define CMP_PWMTRGS_N	0x03

// [CMPINT] 状态寄存器
#define CmpzeroOut()			(AUTOUT0)       /* CMP2COUT */
#define CmpzeroFlag()			(C2IF)          /* CMP2CIF */
#define CmpzeroClearFlag()		{ C2IF=0; }     /* CMP2CIF_clr */
// [IEN1] 中断寄存器
#define CMPzeroIntDis()       {IEN1 &= ~0x08;}        /* IEN_CMP2_DIS()   */
#define CMPzeroIntEn()        {IEN1 |= 0x08;}         /* IEN_CMP2_EN()    */

// ex2  : SetCMPchannel(CMP_PWMTRGS_P,g_BldcSquart.Index,CMP_FIT2)
#define SetCMPchannel(mode,index,Filter)    {       \
    MCMSCRN = mode;                                 \
    CMP2CON = (Filter | SetCMPphaseTab[index%6]);   \
    CmpzeroClearFlag();     }
typedef struct
{
	int16 BEMF_F;
	int16 BEMF_SUM;

	int16 BEMF_A;
	int16 BEMF_B;
	int16 BEMF_C;

}TYP_BEMF;

extern TYP_BEMF xdata g_Bemf;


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
void SETADCSEQInitial(void);
 
#endif
