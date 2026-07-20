/**
  ******************************************************************************
  * @file       hall.c 
  * @MCU        SH79F3213
  * @author     Sinouser
  * @version    V1.0
  * @date       2018.12.17
  * @compiler   Keil c51 9.00
  ------------------------------------------------------------------------------
  * @function
  ******************************************************************************
*/

#include "MotorCtrl_lib.h"

//#if CHIPTYPE != SH32F205
void JudgeSpeed(void);
void OutThetaAcc(void);

//初始化Hall变量
void InitHall()
{
// 	uint8 xdata TempCount;
//    //正转的下一个位置
// 	if(u8Dir == RUNFWD)
// 	{
// 	    g_IoHall.Position[0] = 0;
// 	    g_IoHall.Position[1] = 3;
// 	    g_IoHall.Position[2] = 6;
// 	    g_IoHall.Position[3] = 2;
// 	    g_IoHall.Position[4] = 5;
// 	    g_IoHall.Position[5] = 1;
// 	    g_IoHall.Position[6] = 4;
// 	    g_IoHall.Position[7] = 0;
// 	
// 	    //倒转的下一个位置
// 	    g_IoHall.BackPosition[0] = 0;
// 	    g_IoHall.BackPosition[1] = 5;
// 	    g_IoHall.BackPosition[2] = 3;
// 	    g_IoHall.BackPosition[3] = 1;
// 	    g_IoHall.BackPosition[4] = 6;
// 	    g_IoHall.BackPosition[5] = 4;
// 	    g_IoHall.BackPosition[6] = 2;
// 	    g_IoHall.BackPosition[7] = 0;
// 	
// 	    //下一个要发生变化的I/O口
// 	    g_IoHall.Io[0] = (   0>>3);
// 	    g_IoHall.Io[1] = (0x10>>3);
// 	    g_IoHall.Io[2] = (0x20>>3);
// 	    g_IoHall.Io[3] = (0x08>>3);
// 	    g_IoHall.Io[4] = (0x08>>3);
// 	    g_IoHall.Io[5] = (0x20>>3);
// 	    g_IoHall.Io[6] = (0x10>>3);
// 	    g_IoHall.Io[7] = (   0>>3); 
// 	    
// 	    //倒转要发生变化的I/O口
// 	    g_IoHall.BackIo[0] = (   0>>3);
// 	    g_IoHall.BackIo[1] = (0x20>>3);
// 	    g_IoHall.BackIo[2] = (0x08>>3);
// 	    g_IoHall.BackIo[3] = (0x10>>3);
// 	    g_IoHall.BackIo[4] = (0x10>>3);
// 	    g_IoHall.BackIo[5] = (0x08>>3);
// 	    g_IoHall.BackIo[6] = (0x20>>3);
// 	    g_IoHall.BackIo[7] = (   0>>3);     
// 	
// 	    //下一个电平的异或值
// 	    g_IoHall.HighLow[0] = (   0>>3);
// 	    g_IoHall.HighLow[1] = (0x00>>3);
// 	    g_IoHall.HighLow[2] = (0x00>>3);
// 	    g_IoHall.HighLow[3] = (0x08>>3);
// 	    g_IoHall.HighLow[4] = (0x00>>3);
// 	    g_IoHall.HighLow[5] = (0x20>>3);
// 	    g_IoHall.HighLow[6] = (0x10>>3);
// 	    g_IoHall.HighLow[7] = (   0>>3);
// 	
// 	    //下一个倒转电平的异或值
// 	    g_IoHall.BackHighLow[0] = (   0>>3);
// 	    g_IoHall.BackHighLow[1] = (0x00>>3);
// 	    g_IoHall.BackHighLow[2] = (0x00>>3);
// 	    g_IoHall.BackHighLow[3] = (0x10>>3);
// 	    g_IoHall.BackHighLow[4] = (0x00>>3);
// 	    g_IoHall.BackHighLow[5] = (0x08>>3);
// 	    g_IoHall.BackHighLow[6] = (0x20>>3);
// 	    g_IoHall.BackHighLow[7] = (   0>>3);

// 	    /* Hall theta default data */
// 	    g_IoHall.Theta[0] = 0x0;
// 	    g_IoHall.Theta[1] = IQ15(-30.0/180);// + THETA_ERROR;  EAAA
// 	    g_IoHall.Theta[2] = IQ15(90.0/180);// + THETA_ERROR;3FFF
// 	    g_IoHall.Theta[3] = IQ15(30.0/180);// + THETA_ERROR; 1553
// 	    g_IoHall.Theta[4] = IQ15(-150.0/180);// + THETA_ERROR; 9555
// 	    g_IoHall.Theta[5] = IQ15(-90.0/180);// + THETA_ERROR; bFFF
// 	    g_IoHall.Theta[6] = IQ15(150.0/180);// + THETA_ERROR; 6AAA
// 	    g_IoHall.Theta[7] = 0x0;
// 	}
// 	else
// 	{
// 	    g_IoHall.BackPosition[0] = 0;
// 	    g_IoHall.BackPosition[1] = 3;
// 	    g_IoHall.BackPosition[2] = 6;
// 	    g_IoHall.BackPosition[3] = 2;
// 	    g_IoHall.BackPosition[4] = 5;
// 	    g_IoHall.BackPosition[5] = 1;
// 	    g_IoHall.BackPosition[6] = 4;
// 	    g_IoHall.BackPosition[7] = 0;
// 	
// 	    //倒转的下一个位置
// 	    g_IoHall.Position[0] = 0;
// 	    g_IoHall.Position[1] = 5;
// 	    g_IoHall.Position[2] = 3;
// 	    g_IoHall.Position[3] = 1;
// 	    g_IoHall.Position[4] = 6;
// 	    g_IoHall.Position[5] = 4;
// 	    g_IoHall.Position[6] = 2;
// 	    g_IoHall.Position[7] = 0;
// 	
// 	    //下一个要发生变化的I/O口
// 	    g_IoHall.BackIo[0] = (   0>>3);
// 	    g_IoHall.BackIo[1] = (0x10>>3);
// 	    g_IoHall.BackIo[2] = (0x20>>3);
// 	    g_IoHall.BackIo[3] = (0x08>>3);
// 	    g_IoHall.BackIo[4] = (0x08>>3);
// 	    g_IoHall.BackIo[5] = (0x20>>3);
// 	    g_IoHall.BackIo[6] = (0x10>>3);
// 	    g_IoHall.BackIo[7] = (   0>>3); 
// 	    
// 	    //倒转要发生变化的I/O口
// 	    g_IoHall.Io[0] = (   0>>3);
// 	    g_IoHall.Io[1] = (0x20>>3);
// 	    g_IoHall.Io[2] = (0x08>>3);
// 	    g_IoHall.Io[3] = (0x10>>3);
// 	    g_IoHall.Io[4] = (0x10>>3);
// 	    g_IoHall.Io[5] = (0x08>>3);
// 	    g_IoHall.Io[6] = (0x20>>3);
// 	    g_IoHall.Io[7] = (   0>>3);     
// 	
// 	    //下一个电平的异或值
// 	    g_IoHall.BackHighLow[0] = (   0>>3);
// 	    g_IoHall.BackHighLow[1] = (0x00>>3);
// 	    g_IoHall.BackHighLow[2] = (0x00>>3);
// 	    g_IoHall.BackHighLow[3] = (0x08>>3);
// 	    g_IoHall.BackHighLow[4] = (0x00>>3);
// 	    g_IoHall.BackHighLow[5] = (0x20>>3);
// 	    g_IoHall.BackHighLow[6] = (0x10>>3);
// 	    g_IoHall.BackHighLow[7] = (   0>>3);
// 	
// 	    //下一个倒转电平的异或值
// 	    g_IoHall.HighLow[0] = (   0>>3);
// 	    g_IoHall.HighLow[1] = (0x00>>3);
// 	    g_IoHall.HighLow[2] = (0x00>>3);
// 	    g_IoHall.HighLow[3] = (0x10>>3);
// 	    g_IoHall.HighLow[4] = (0x00>>3);
// 	    g_IoHall.HighLow[5] = (0x08>>3);
// 	    g_IoHall.HighLow[6] = (0x20>>3);
// 	    g_IoHall.HighLow[7] = (   0>>3);
// 	    /* Hall theta default data */
// 	    g_IoHall.Theta[0] = 0x0;
// 	    g_IoHall.Theta[1] = IQ15(90.0/180);//  + THETA_ERROR;
// 	    g_IoHall.Theta[2] = IQ15(-30.0/180);//  + THETA_ERROR;
// 	    g_IoHall.Theta[3] = IQ15(30.0/180);//  + THETA_ERROR;
// 	    g_IoHall.Theta[4] = IQ15(-150.0/180);//  + THETA_ERROR;
// 	    g_IoHall.Theta[5] = IQ15(150.0/180);// + THETA_ERROR;
// 	    g_IoHall.Theta[6] = IQ15(-90.0/180);//  + THETA_ERROR;
// 	    g_IoHall.Theta[7] = 0x0;
// 	}

     //正转的下一个位置
    g_IoHallBkNe.Position[0] = 0;
    g_IoHallBkNe.Position[1] = 3;
    g_IoHallBkNe.Position[2] = 6;
    g_IoHallBkNe.Position[3] = 2;
    g_IoHallBkNe.Position[4] = 5;
    g_IoHallBkNe.Position[5] = 1;
    g_IoHallBkNe.Position[6] = 4;
    g_IoHallBkNe.Position[7] = 0;

    //倒转的下一个位置
    g_IoHallBkNe.BackPosition[0] = 0;
    g_IoHallBkNe.BackPosition[1] = 5;
    g_IoHallBkNe.BackPosition[2] = 3;
    g_IoHallBkNe.BackPosition[3] = 1;
    g_IoHallBkNe.BackPosition[4] = 6;
    g_IoHallBkNe.BackPosition[5] = 4;
    g_IoHallBkNe.BackPosition[6] = 2;
    g_IoHallBkNe.BackPosition[7] = 0;

    //下一个要发生变化的I/O口
    g_IoHallBkNe.Io[0] = (   0>>3);
    g_IoHallBkNe.Io[1] = (0x10>>3);
    g_IoHallBkNe.Io[2] = (0x20>>3);
    g_IoHallBkNe.Io[3] = (0x08>>3);
    g_IoHallBkNe.Io[4] = (0x08>>3);
    g_IoHallBkNe.Io[5] = (0x20>>3);
    g_IoHallBkNe.Io[6] = (0x10>>3);
    g_IoHallBkNe.Io[7] = (   0>>3); 
    
    //倒转要发生变化的I/O口
    g_IoHallBkNe.BackIo[0] = (   0>>3);
    g_IoHallBkNe.BackIo[1] = (0x20>>3);
    g_IoHallBkNe.BackIo[2] = (0x08>>3);
    g_IoHallBkNe.BackIo[3] = (0x10>>3);
    g_IoHallBkNe.BackIo[4] = (0x10>>3);
    g_IoHallBkNe.BackIo[5] = (0x08>>3);
    g_IoHallBkNe.BackIo[6] = (0x20>>3);
    g_IoHallBkNe.BackIo[7] = (   0>>3);     

    //下一个电平的异或值
    g_IoHallBkNe.HighLow[0] = (   0>>3);
    g_IoHallBkNe.HighLow[1] = (0x00>>3);
    g_IoHallBkNe.HighLow[2] = (0x00>>3);
    g_IoHallBkNe.HighLow[3] = (0x08>>3);
    g_IoHallBkNe.HighLow[4] = (0x00>>3);
    g_IoHallBkNe.HighLow[5] = (0x20>>3);
    g_IoHallBkNe.HighLow[6] = (0x10>>3);
    g_IoHallBkNe.HighLow[7] = (   0>>3);

    //下一个倒转电平的异或值
    g_IoHallBkNe.BackHighLow[0] = (   0>>3);
    g_IoHallBkNe.BackHighLow[1] = (0x00>>3);
    g_IoHallBkNe.BackHighLow[2] = (0x00>>3);
    g_IoHallBkNe.BackHighLow[3] = (0x10>>3);
    g_IoHallBkNe.BackHighLow[4] = (0x00>>3);
    g_IoHallBkNe.BackHighLow[5] = (0x08>>3);
    g_IoHallBkNe.BackHighLow[6] = (0x20>>3);
    g_IoHallBkNe.BackHighLow[7] = (   0>>3);

    g_IoHallBkPo.Theta[0] = 0x0;
//    g_IoHallBkPo.Theta[1] = IQ15(-30.0/180);// + THETA_ERROR;  EAAA
//    g_IoHallBkPo.Theta[2] = IQ15(90.0/180);// + THETA_ERROR;3FFF
//    g_IoHallBkPo.Theta[3] = IQ15(30.0/180);// + THETA_ERROR; 1553
//    g_IoHallBkPo.Theta[4] = IQ15(-150.0/180);// + THETA_ERROR; 9555
//    g_IoHallBkPo.Theta[5] = IQ15(-90.0/180);// + THETA_ERROR; bFFF
//    g_IoHallBkPo.Theta[6] = IQ15(150.0/180);// + THETA_ERROR; 6AAA
    g_IoHallBkPo.Theta[1] = IQ15(-30.0/180);//  + THETA_ERROR;
    g_IoHallBkPo.Theta[2] = IQ15(-150.0/180);//  + THETA_ERROR;
    g_IoHallBkPo.Theta[3] = IQ15(-90.0/180);//  + THETA_ERROR;
    g_IoHallBkPo.Theta[4] = IQ15(90.0/180);//  + THETA_ERROR;
    g_IoHallBkPo.Theta[5] = IQ15(30.0/180);// + THETA_ERROR;
    g_IoHallBkPo.Theta[6] = IQ15(150.0/180);//  + THETA_ERROR;
    g_IoHallBkPo.Theta[7] = 0x0;

    g_IoHallBkPo.BackPosition[0] = 0;
    g_IoHallBkPo.BackPosition[1] = 3;
    g_IoHallBkPo.BackPosition[2] = 6;
    g_IoHallBkPo.BackPosition[3] = 2;
    g_IoHallBkPo.BackPosition[4] = 5;
    g_IoHallBkPo.BackPosition[5] = 1;
    g_IoHallBkPo.BackPosition[6] = 4;
    g_IoHallBkPo.BackPosition[7] = 0;

    //倒转的下一个位置
    g_IoHallBkPo.Position[0] = 0;
    g_IoHallBkPo.Position[1] = 5;
    g_IoHallBkPo.Position[2] = 3;
    g_IoHallBkPo.Position[3] = 1;
    g_IoHallBkPo.Position[4] = 6;
    g_IoHallBkPo.Position[5] = 4;
    g_IoHallBkPo.Position[6] = 2;
    g_IoHallBkPo.Position[7] = 0;

    //下一个要发生变化的I/O口
    g_IoHallBkPo.BackIo[0] = (   0>>3);
    g_IoHallBkPo.BackIo[1] = (0x10>>3);
    g_IoHallBkPo.BackIo[2] = (0x20>>3);
    g_IoHallBkPo.BackIo[3] = (0x08>>3);
    g_IoHallBkPo.BackIo[4] = (0x08>>3);
    g_IoHallBkPo.BackIo[5] = (0x20>>3);
    g_IoHallBkPo.BackIo[6] = (0x10>>3);
    g_IoHallBkPo.BackIo[7] = (   0>>3); 
    
    //倒转要发生变化的I/O口
    g_IoHallBkPo.Io[0] = (   0>>3);
    g_IoHallBkPo.Io[1] = (0x20>>3);
    g_IoHallBkPo.Io[2] = (0x08>>3);
    g_IoHallBkPo.Io[3] = (0x10>>3);
    g_IoHallBkPo.Io[4] = (0x10>>3);
    g_IoHallBkPo.Io[5] = (0x08>>3);
    g_IoHallBkPo.Io[6] = (0x20>>3);
    g_IoHallBkPo.Io[7] = (   0>>3);     

    //下一个电平的异或值
    g_IoHallBkPo.BackHighLow[0] = (   0>>3);
    g_IoHallBkPo.BackHighLow[1] = (0x00>>3);
    g_IoHallBkPo.BackHighLow[2] = (0x00>>3);
    g_IoHallBkPo.BackHighLow[3] = (0x08>>3);
    g_IoHallBkPo.BackHighLow[4] = (0x00>>3);
    g_IoHallBkPo.BackHighLow[5] = (0x20>>3);
    g_IoHallBkPo.BackHighLow[6] = (0x10>>3);
    g_IoHallBkPo.BackHighLow[7] = (   0>>3);

    //下一个倒转电平的异或值
    g_IoHallBkPo.HighLow[0] = (   0>>3);
    g_IoHallBkPo.HighLow[1] = (0x00>>3);
    g_IoHallBkPo.HighLow[2] = (0x00>>3);
    g_IoHallBkPo.HighLow[3] = (0x10>>3);
    g_IoHallBkPo.HighLow[4] = (0x00>>3);
    g_IoHallBkPo.HighLow[5] = (0x08>>3);
    g_IoHallBkPo.HighLow[6] = (0x20>>3);
    g_IoHallBkPo.HighLow[7] = (   0>>3);
    HallreDefine();
//     for (TempCount=0;TempCount<8;TempCount++)
//     {    
//         // next theta 
//         g_IoHall.ThetaNext[TempCount] = g_IoHall.Theta[TempCount] + IQ15(60.0/180); 			 
//     }
    /* read hall & updata theta */
    g_HallRun.Position = (uint8)HALL_IO;
		g_IoHall.PositionTemp = (uint8)HALL_IO;
    g_HallRun.Theta = g_IoHall.Theta[g_HallRun.Position];
    /* default speed=0 */
    g_HallRun.ThetaAcc = 0;
    g_IoHall.PwmCnt = PWM_CNT_MAX;
    /* default run forward */
    ForwardFlag = 1;
    BackwardFlag = 0;
}



/*运行时处理*/
void Reset_Hall()
{
    g_HallRun.Position = (uint8)HALL_IO;
		g_IoHall.PositionTemp = (uint8)HALL_IO;
    g_HallRun.Theta = g_IoHall.Theta[g_HallRun.Position];//  IQ15(30.0/180);
}

/* 放到PWM中断里 */
void Isr_Hall(void)
{ 
	static pdata uint32 Block_count;
    // 只判断下一个hall的单沿，抗干扰效果好
    // 正转    
    if ((g_IoHall.PositionTemp & g_IoHall.Io[g_HallRun.Position])
      ^ (g_IoHall.HighLow[g_HallRun.Position]))
    {
        ForwardFlag = 1;
        //更新下一个位置的hall
        g_HallRun.Position = g_IoHall.Position[g_HallRun.Position];                    
        /* 判断高低速 */
        JudgeSpeed();
        /* 输出角度累加量 */
        OutThetaAcc();        
        BackwardFlag = 0;           
    }    
    else if ((g_IoHall.PositionTemp & g_IoHall.BackIo[g_HallRun.Position])
           ^ (g_IoHall.BackHighLow[g_HallRun.Position]))
    {
        BackwardFlag = 1;        
        //更新下一个位置的hall
        g_HallRun.Position = g_IoHall.BackPosition[g_HallRun.Position];                    
        /* 判断高低速 */
        JudgeSpeed();
        /* 输出角度累加量 */
       OutThetaAcc();    
        ForwardFlag = 0;        
    }
    /* updata theta */
    g_HallRun.Theta += g_HallRun.ThetaAcc;
		if( g_HallRun.Theta > IQ15(1))
		{
			 g_HallRun.Theta -= IQ15(2);
		}
		else if( g_HallRun.Theta < IQ15(-1))
		{
			 g_HallRun.Theta += IQ15(2);
		}	
    /* limit low speed theta */
    if (0 == HighSpeedFlag)          
    {
        if (1 == ForwardFlag)
        {
            if ((g_HallRun.Theta - g_HallRun.ThetaNext) > 0 && (g_HallRun.Theta - g_HallRun.ThetaNext) < IQ15(1))
            {
                g_HallRun.Theta = g_HallRun.ThetaNext;
            }
        }
        else if (1 == BackwardFlag)
        {
            if ((g_HallRun.Theta - g_HallRun.ThetaNext) < 0 && (g_HallRun.Theta - g_HallRun.ThetaNext) > IQ15(-1))
            {
                g_HallRun.Theta = g_HallRun.ThetaNext;
            }
        }
    }
    else
    {
        /* theta error max 60 degree */
        if ((g_HallRun.Theta - g_HallRun.ThetaNext) >  IQ15(120.0/180)  && (g_HallRun.Theta - g_HallRun.ThetaNext) < IQ15(1))
        {
            g_HallRun.Theta = g_HallRun.ThetaNext;
            HighSpeedFlag = 0;
            g_IoHall.HighSpeedCnt = 0;
        }
    }		
    /* limit counter max */
    g_IoHall.PwmCnt++;  
    if (g_IoHall.PwmCnt > PWM_CNT_MAX) 
    {
        g_IoHall.PwmCnt = PWM_CNT_MAX;
				HighSpeedFlag = 0;
        g_IoHall.HighSpeedCnt = 0;
				g_HallRun.ThetaAcc = 0;
				g_HallRun.Position = (uint8)HALL_IO;
//				g_HallRun.Theta = g_IoHall.Theta[g_HallRun.Position];
				Block_count ++;
				if(Block_count > PWM_CNT_MAX)
				{
//					Block_count = 0;
					g_HallRun.Theta = g_IoHall.ThetaNext[g_HallRun.Position];
				}
				else
				{
					g_HallRun.Theta = g_IoHall.Theta[g_HallRun.Position];// + IQ15(30.0/180);
				}
    }  
    /* for test */ 
//    TI = 0;
//    SBUF = g_HallRun.Theta >> 8;   
}
void JudgeSpeed(void)
{
    /* 倒转固定用低速 */
    if (1 == BackwardFlag)
    {
        HighSpeedFlag = 0;
        g_IoHall.HighSpeedCnt = 0;
    }
    /* 大于15Hz，用capture timer */
    else if (g_IoHall.PwmCnt < PWM_CNT_ENTER)
    {
        /* 6 times high speed */        
        g_IoHall.HighSpeedCnt++;
        if (g_IoHall.HighSpeedCnt > 6)
        {
            HighSpeedFlag = 1;
        }
    }
    /* 小于10Hz，用PWM计数 */
    else if (g_IoHall.PwmCnt > PWM_CNT_EXIT)
    {
        HighSpeedFlag = 0;
        g_IoHall.HighSpeedCnt = 0;
    }
}

void OutThetaAcc(void)
{
    uint32 TimeTemp;
//	static uint32 xdata CaptureTemp;
    /* 高速单hall */
//    if (HighSpeedFlag)
    {
        // 指定单一hall
//        if (HIGH_FQ_POSITION == g_HallRun.Position)            
        {   
            // 角度同步
            g_HallRun.Theta = g_IoHall.Theta[g_HallRun.Position];                                            
        } 
        /* updata next theta */
        g_HallRun.ThetaNext = g_IoHall.ThetaNext[g_HallRun.Position];    
        // 360 度时间滤波                                                       
        TimeTemp = g_Timer.Hall-(uint32)g_IoHall.Time[g_HallRun.Position];                                                
        g_HallRun.HtimeSum = TimeTemp;//(g_HallRun.HtimeSum >> 1) + (TimeTemp >> 1);    
        // 角度细分
				g_HallRun.ThetaAcc = PWM_TM_ACC_DIV_360/g_HallRun.HtimeSum;
    }
    /* 低速正反转 */
//    else 
//    {
//        // 角度细分
//				#if  CHIPCLASS == CHIPCLASS_S8051
//        LowSpeedAcc(g_IoHall.PwmCnt);
//        g_HallRun.ThetaAcc = OPRDZ_16; 
//        /* initial 360degree time */
//        g_HallRun.HtimeSum = 8000; 
//				#else
//				TimeTemp = g_Timer.Hall - CaptureTemp;
//				if(TimeTemp)
//				{
//					g_HallRun.ThetaAcc = PWM_TM_ACC_DIV_60/TimeTemp;
//				}
//				if(g_HallRun.ThetaAcc == 0)
//				{
//					g_HallRun.ThetaAcc = 1;
//				}
//				CaptureTemp = g_Timer.Hall;
//        /* initial 360degree time */
//        g_HallRun.HtimeSum = 50000; 
//				#endif

////        //更新角度
//        g_HallRun.Theta = g_IoHall.Theta[g_HallRun.Position];
			 if (HighSpeedFlag==0)
			 {
        /* 正反转切换 */
        if ((1 == ForwardFlag) && (1 == BackwardFlag))
        {
            g_HallRun.ThetaAcc = 0;   
            g_HallRun.ThetaNext = g_HallRun.Theta;             
        }
        /* 倒转 */    
        else if (1 == BackwardFlag) 
        {
            g_HallRun.ThetaAcc = -g_HallRun.ThetaAcc;
            g_HallRun.ThetaNext = g_HallRun.Theta - IQ15(60.0/180);   
        }
        else
        {
            g_HallRun.ThetaNext = g_HallRun.Theta + IQ15(60.0/180);  
        } 		
    }
		if( g_HallRun.ThetaNext > IQ15(1))
		{
			 g_HallRun.ThetaNext -= IQ15(2);
		}
		else if( g_HallRun.ThetaNext < IQ15(-1))
		{
			 g_HallRun.ThetaNext += IQ15(2);
		}		
		if( g_HallRun.ThetaAcc > IQ15(1))
		{
			 g_HallRun.ThetaAcc -= IQ15(2);
		}
		else if( g_HallRun.ThetaAcc < IQ15(-1))
		{
			 g_HallRun.ThetaAcc += IQ15(2);
		}		
    /* save every hall time by capture timer */
    g_IoHall.Time[g_HallRun.Position] = (_iq)g_Timer.Hall; 
    /* clear pwm counter */    
    g_IoHall.PwmCnt = 0;    
}

//#endif
