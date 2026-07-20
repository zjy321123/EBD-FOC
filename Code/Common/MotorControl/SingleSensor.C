/**
  ******************************************************************************
  * @file    SingleSensor.C
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   单电阻采样处理

  ******************************************************************************
  * @attention
  *
  * SINOWEALTH IS SUPPLYING THIS SOFTWARE FOR USE EXCLUSIVELY ON SINOWEALTH'S 
  * MICROCONTROLLER PRODUCTS. IT IS PROTECTED UNDER APPLICABLE COPYRIGHT LAWS. 
  * THIS SOFTWARE IS FOR GUIDANCE IN ORDER TO SAVE TIME. AS A RESULT, SINOWEALTH 
  * SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES 
  * WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT OF SUCH FIRMWARE AND/OR
  * THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION CONTAINED HEREIN IN 
  * CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2020 Sinowealth</center></h2>
  ******************************************************************************
  */
 
#include "CONFIG.H"

#if   defined ( __CC_ARM )
#pragma arm section code = ".motor_lib"
#endif
#if defined(__clang__)
#pragma clang section text=".motor_lib"      //代码段
#endif

#define IA 0
#define IB 1
#define IC 2

#define SECTOR_NUM 6
/**
*@brief 单电阻电流解耦映射表
*/
static uint8 idata sector,sector_pre;
static code int8  currrent_map[SECTOR_NUM][3] = 
{
	{ IA,-IC,IB},
	{ IB,-IC,IA},
	{ IB,-IA,IC},
	{ IC,-IA,IB},
	{ IC,-IB,IA},
	{ IA,-IB,IC},
};

static code uint8 duty_map[SECTOR_NUM][3] = 
{
	{ 0,1,2},
	{ 1,0,2},
	{ 1,2,0},
	{ 2,1,0},
	{ 2,0,1},
	{ 0,2,1},
};
//code uint8 duty_map[SECTOR_NUM][3] = 
//{
//	{ 2,1,0},
//	{ 1,2,0},
//	{ 1,0,2},
//	{ 0,1,2},
//	{ 0,2,1},
//	{ 2,0,1},
//};

/*=============================================================================
Function Name: 	ADsampleSet ( in PWM interrupt)   
Description:	  Calculate pwm trigger ADC duty

Input:  PWM0D_16,PWM1D_16,PWM2D_16  
Return:	PWMCMP1_16,PWMCMP2_16

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  单电阻电流移相后电流触发点计算
  * @param  PWM0D_16、PWM1D_16、PWM2D_16三相占空比
  * @param

  * @retval PWMCMP1、PWMCMP2电流硬件触发比较点
  */void ADsampleSet()
{
	uint16 mid,max;
	uint16 Duty0,Duty1,Duty2;
	
//	sector = (PSSEL>>1)&0x7;
	Duty0 = (uint16)PWM0D_16;
	Duty1 = (uint16)PWM1D_16;
	Duty2 = (uint16)PWM2D_16;
	sector_pre = sector;
	if(Duty0 >=  Duty1)
	{
		if(Duty1 >= Duty2)
		{
//			max = Duty0;
//			mid = Duty1;
//			min = Duty2;
			sector = 3;
		}
		else if(Duty0 >= Duty2)
		{
//			max = Duty0;
//			mid = Duty2;
//			min = Duty1;
			sector = 2;
		}
		else
		{
//			max = Duty2;
//			mid = Duty0;
//			min = Duty1;
			sector = 1;
		}			
	}
	else
	{
		if(Duty0 >= Duty2)
		{
//			max = Duty1;
//			mid = Duty0;
//			min = Duty2;
			sector = 4;
		}
		else if(Duty1 >= Duty2)
		{
//			max = Duty1;
//			mid = Duty2;
//			min = Duty0;
			sector = 5;
		}
		else
		{
//			max = Duty2;
//			mid = Duty1;
//			min = Duty0;
			sector = 0;
		}		
	}
	sector = MCM_DEV->PSCON.BIT.SECTOR;
	sector_pre = sector;	
	mid = duty_map[sector][1];
	max = duty_map[sector][2];	
	if(mid == 0)
	{
		mid = Duty0;
	}
	else if(mid == 1)
	{
		mid = Duty1;
	}
	else
	{
		mid = Duty2;
	}

	if(max == 0)
	{
		max = Duty0;
	}
	else if(max == 1)
	{
		max = Duty1;
	}
	else
	{
		max = Duty2;
	}	
	

	
	PWMCMP1_16 = mid + SS_FALLPWM  - SS_SAMPLEPWM; 
	PWMCMP2_16 = max + SS_FALLPWM  - SS_SAMPLEPWM;
}

/*=============================================================================
Function Name: 	current_resturct ( in PWM interrupt)   
Description:	  restruct u.v.w current from DC current sample

Input:  sector_pre ,Isample0 ,Isample1
Return:	g_MtCur.Iu[]

Rev#     Date     Author     Comments(Function+Date)
-----+----------+---------+-----------------------------------------------
1.0   2018/12/20 shawn    Just build the function					
=============================================================================*/
/**
  * @brief  单电阻电流根据扇区解耦I1、I2对应Ia、Ib、Ic
  * @param  sector_pre 当前扇区值
  * @param

  * @retval g_MtCur.Iu 解耦后三相电流
  */
static uint8 xdata SECTOR_TAB[] = {0,1,5,0,3,2,4,0};
void current_resturct(_iq Isample0,_iq Isample1)//g16flag.sector, 0- 5
{	
//	sector = (PSSEL>>1)&0x3;
	int8 cur1_index,cur2_index,cur3_index;	
	cur1_index = currrent_map[sector_pre][0];
	cur2_index = -currrent_map[sector_pre][1];	
    cur3_index = currrent_map[sector_pre][2];

    g_MtCur.Iu[cur1_index] = Isample0;			    
	g_MtCur.Iu[cur2_index] = -Isample1;
	g_MtCur.Iu[cur3_index] = 0 - (Isample0 - Isample1);	

    sector_pre = SECTOR_TAB[g_Svpwm.Sector];
    
}
