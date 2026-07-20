/* *****************************************************************************
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
--------------------------------------------------------------------------------
Project No.     : BLDC
File Name       : Squartfunction.C	
Description     : 
Author          : St.xia (email: steven.xia@sinowealth.com)
Start Date      :   10/09/12	
Release Date    :  
Approve Date    :
Version         : V1.0
CheckSum        : XXXX
Function List   :
SPEC Version    :
MCU DataSheet   :
EVB Version     :
RevisionHistory :
Rev#  CheckSum   Date     Author     Comments(Function+Date)
-----+--------+----------+---------+--------------------------------------------
1.0     XXXX  2019/6/6   St.xia     Just build the file
***************************************************************************** */

#include "CONFIG.H"

#if ORITATIONMODE == PULSE6
/*------------------------------------------------------
 * 变量定义
 */
 	
#if ( RPEMode == RPEMode_THEREE_PHASE )
static unsigned char code DriChgTaB[6] = {
	0 ,
	3 ,
	1 ,
	4 ,
	2 ,
	5  
};
// 定位驱动表格
static unsigned char code InitPREDirPWMTab[6] = 
{	
	MU_CON2_C_AB,  // 0
	MU_CON2_CA_B,  // 1
	MU_CON2_A_BC,  // 2	
    MU_CON2_AB_C,  // 3
	MU_CON2_B_CA,  // 4		
	MU_CON2_BC_A   // 5
};
#endif

#if ( RPEMode == RPEMode_COUPLE_PHASE )
unsigned char code DriChgTaB[6] = {
	0 ,
	1 ,
	2 ,
	3 ,
	4 ,
	5  
};
unsigned char code InitPREDirPWMTab[6] = 
{	
	MU_CON2_A_B,    // 0
	MU_CON2_A_C,    // 1
	MU_CON2_B_C,    // 2
	MU_CON2_B_A,	// 3
	MU_CON2_C_A,    // 4
	MU_CON2_C_B     // 5
};
#endif

typedef struct
{

	uint8 AdcRegBuf[5];
	
	uint8 Indextemp;
	uint8 Index;
	uint8 ucStepBkHall1;
	uint8 ucStepBkHall2;

	uint8 PosScalePoint;        // 驱动时间指针
	uint8 ReTestRPE;            // ucReTestEm 最多测量次数
	uint8 TestRPEValidCnt;      // ucCallEmCnt 连续测量3次相等退出计数

    uint16 StepCurtab[6]; 
    uint16 StepCurMin;
    uint16 StepCurMax;
    
    uint8 FLTcnt;
    uint8 FLAG;

}TYP_INITPRESQUART;


static TYP_INITPRESQUART xdata g_InitPRESquart;


//#define debugCode_dis   0
//#define debugCode_en    1
//#define debugCode   debugCode_dis

/*	Delus
	公式:
	输入 count =  65535 - 目标us * 84 / 256
	2us      65535
	20us     65529
	1000us   65206

*/ 


#define DEL_10US        10
#define DEL_20US        20
#define DEL_30US        30
#define DEL_40US        40
#define DEL_50US        50
#define DEL_60US        60
#define DEL_70US        70
#define DEL_80US        80
#define DEL_90US        90  

#define DEL_100US       100
#define DEL_110US		110
#define DEL_120US		120
#define DEL_130US		130
#define DEL_140US		140
#define DEL_150US		150
#define DEL_160US		160
#define DEL_170US		170
#define DEL_180US		180
#define DEL_190US		190

// #define DEL_1000US      1000
#define Delus(x)  DelayUS(x)
// 自举时间 							
#define	DEL_Charge      DEL_20US
// 自举续流时间
#define	DEL_Wait        DEL_100US
// // 检测间隔时间
// #define	DEL_Rest		DEL_1000US



static unsigned int code InitPREDirTimerTab[16] = {	
    DEL_10US,	
    DEL_20US,
    DEL_30US,
	DEL_40US,          // 0 
	DEL_50US,          // 1
	DEL_60US,          // 2
	DEL_70US,          // 3
	DEL_80US,          // 4
	DEL_90US,          // 5
	DEL_100US,         // 6
    DEL_110US,         // 7
    DEL_120US,         // 8
    DEL_130US,         // 9
    DEL_140US,         // 10
    DEL_150US,         // 11
    DEL_160US,         // 12
//     DEL_170US,         // 13
//     DEL_180US,         // 14
//     DEL_190US,         // 15
};


/*=============================================================================*/
/*
 * 静止脉冲定位 MotorPositionInductance
 * 输出脉定位结果
 *  定位返回数值
    正常数值 0-5, 异常 6/7
    异常码 INITPRE_FLT     6
    异常码 INITPRE_FAIL    7
 */
unsigned char MotorPositionInductance(void)
{
    unsigned char i;
    unsigned char * data DirPiont;

	unsigned char pdata halldata[RpeRepeatCount];
	unsigned char pdata hallcnt[7] = {0,0,0, 0,0,0, 0};

    for(i=0;i<RpeRepeatCount;i++)
    {
        halldata[i] = 6;
    }
    
    ManuDirOff();    
    Delus(DEL_Charge);
    ClrFltcon();
    
    SetADC2SignleMode(g_InitPRESquart.AdcRegBuf);    

    g_InitPRESquart.PosScalePoint = RpeTimerInit;   // 初始设置时间
 
    g_InitPRESquart.FLAG = 0x0;
    g_InitPRESquart.TestRPEValidCnt = 0x0;
    g_InitPRESquart.Index = 6;      // 初值给一个不存在 [0, 5]
                   
    g_InitPRESquart.FLTcnt = 0x0;
    g_InitPRESquart.ReTestRPE = RpeRepeatCount;
    while(--g_InitPRESquart.ReTestRPE)
    {
        // 通电测量
        DirPiont = DriChgTaB;
        for(i=0; i<6; i++,DirPiont++)
        {
            
#if ( RPEMode == RPEMode_THEREE_PHASE )            
            SwOnLomos();
            Delus(DEL_Charge);
            SwOffAll();
            Delus(DEL_Wait);			
#endif 
						           
            ManuPWMCON2(InitPREDirPWMTab[*DirPiont]);
            Delus((uint16)InitPREDirTimerTab[g_InitPRESquart.PosScalePoint]);
            GetCurrent( g_InitPRESquart.StepCurtab[*DirPiont] );

            SwOffAll();

            Delus((uint16)InitPREDirTimerTab[g_InitPRESquart.PosScalePoint]);
            Delus((uint16)InitPREDirTimerTab[g_InitPRESquart.PosScalePoint]);	  
        } 
        
        // 找出位置
        for(i=0,g_InitPRESquart.StepCurMax=0x0000,g_InitPRESquart.StepCurMin=0xffff; i<6; i++)
        {
            if( g_InitPRESquart.StepCurMax < g_InitPRESquart.StepCurtab[i])
            {
                g_InitPRESquart.StepCurMax = g_InitPRESquart.StepCurtab[i];
                g_InitPRESquart.Indextemp = i;
            }
            if( g_InitPRESquart.StepCurMin > g_InitPRESquart.StepCurtab[i])
            {
                g_InitPRESquart.StepCurMin = g_InitPRESquart.StepCurtab[i];
            }    
        }
        
        if( HasFltFlag())
        {
            // 硬件故障处理
            ClrFltcon();
            
            if( g_InitPRESquart.PosScalePoint )
            {
                g_InitPRESquart.PosScalePoint--;
            }
            else
            {
                g_InitPRESquart.FLTcnt++; 
                if( g_InitPRESquart.FLTcnt >= 3)
                {
                    g_InitPRESquart.FLAG = 0x1;     //  硬件故障 
					break;       
                }
            } 
            
            g_InitPRESquart.TestRPEValidCnt = 0x0;
            g_InitPRESquart.Index = 6;      // 初值给一个不存在 [0, 5]                     
        }
        else 
        {
            g_InitPRESquart.FLTcnt = 0x0;
            // 自动调节分辨率
            if( (g_InitPRESquart.StepCurMax - g_InitPRESquart.StepCurMin) < RpeCurrentDelta)
            {
                g_InitPRESquart.PosScalePoint++;  
                if(  g_InitPRESquart.PosScalePoint > 15)
                    g_InitPRESquart.PosScalePoint = 15;   
            }
            halldata[g_InitPRESquart.ReTestRPE] = g_InitPRESquart.Indextemp;
          
            if(  g_InitPRESquart.Index == g_InitPRESquart.Indextemp )  
            {
                g_InitPRESquart.TestRPEValidCnt++;  
                if( g_InitPRESquart.TestRPEValidCnt >= 1)
                {           // 连续2次
                    g_InitPRESquart.FLAG = 0x2;     //  找到 
                    break;   
                }                
            }
            else
            {
                g_InitPRESquart.TestRPEValidCnt = 0x0;
                g_InitPRESquart.Index = g_InitPRESquart.Indextemp;      // 初值给一个不存在 [0, 5]
            }   
        }    
    }

    SetADC2OrgMode(g_InitPRESquart.AdcRegBuf);
       
    if(0x01 == g_InitPRESquart.FLAG)
    {   
       return( INITPRE_FLT );  // 6
        
    } 
    else if(0x02 == g_InitPRESquart.FLAG)         
    {   // find out PRE [0, 5]
       return( g_InitPRESquart.Index );       
    }
    else
    {   // calc max
	    for(i=0; i<RpeRepeatCount; i++)
	    {
	    	if(halldata[i] == 0x0)
	    	{
	    		hallcnt[0]++;
	    	}
	    	else if(halldata[i] == 0x1)
	    	{
	    		hallcnt[1]++;
	    	} 
	    	else if(halldata[i] == 0x2)
	    	{
	    		hallcnt[2]++;
	    	} 
	    	else if(halldata[i] == 0x3)
	    	{
	    		hallcnt[3]++;
	    	} 
	    	else if(halldata[i] == 0x4)
	    	{
	    		hallcnt[4]++;
	    	} 
	    	else if(halldata[i] == 0x5)
	    	{
	    		hallcnt[5]++;
	    	} 
	    	else		// 6
	    	{
	    		hallcnt[6]++;
	    	}
	    }
        for( i=0, g_InitPRESquart.Indextemp=0; i<6; i++)
        {
            if( (g_InitPRESquart.Indextemp < hallcnt[i])&&(hallcnt[i] < 6) )  // 0-5
            {
                g_InitPRESquart.Indextemp = hallcnt[i];
                g_InitPRESquart.Index = i;
            }
        }
        if( g_InitPRESquart.Indextemp >= 3 )
        {   //  至少3次以上
            return( g_InitPRESquart.Index );  
        }
        else
        {   // 定位未找
            return( INITPRE_FAIL );   // 7
        }  
    }
}

#endif

