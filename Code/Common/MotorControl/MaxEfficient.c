/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : MaxEfficient.c
Description :  compressor motor control function
Notice           :
                    1: 
    
Author         : shawn.wan (email: shawn.wan@sinowealth.com)
Date             : 2016/12/8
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
/**
  ******************************************************************************
  * @file    MaxEfficient.c
  * @author  sinowealth
  * @version V1.0.0
  * @date    10/07/20
  * @brief   最大效率控制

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

#if MTPAENABLE
/*-----------------------------------------------------------------------------*/
/* define varibles */
cmotor_Meff xdata g_CMEff;

void MTPA_CALC(void);

static code int16 MEff_idTable[ID_MEMORY_SIZE] = 
{
/* Seg    id  */
/* 0  */ 0,
/* 1  */ -53,
/* 2  */ -78,
/* 3  */ -111,
/* 4  */ -119,
/* 5  */ -128,
/* 6  */ -132,
/* 7  */ -145,
/* 8  */ -163,
/* 9  */ -177,
/* 10  */ -199,
/* 11  */ -212,
/* 12  */ -244,
/* 13 */ -268,
/* 14 */ -270,
/* 15 */ -302,
/* 16 */ -324,
/* 17 */ -326,
/* 18 */ -328,
/* 19 */ -330,
/* 20 */ -340,
/* 21 */ -352,
/* 22 */ -365,
/* 23 */ -379,
/* 24 */ -404,
/* 25 */ -430,
/* 26 */ -457,
/* 27 */ -505,
/* 28 */ -633,
/* 29 */ -742,
/* 30 */ -832,
/* 31 */ -922
};	


/*=====================================================================================================
																
            Name:       MLP_GetBestId ( in main loop)   
            Function:   Maximum efficiency control 
                        Get the optimum id from id-iq data table
			
            Input:                
            Return:     No										
            date:       2014/6/6								
																
=====================================================================================================*/
/**
  * @brief  最大效率控制，根据id/iq映射表得到最佳的id设定值
  * @param
  * @param

  * @retval g_MtFluxweak.Idmin 返回弱磁数据结构@ref fluxweak_t 中的Id控制的上限
  */
void MLP_GetBestId(void)
{
    _iq TempReg;
    uint16 iqDigVal, iqIntVal;
    uint16 iqLast;
    int16  idValCur, idValLast;
    int16  idValOffset;

	
    if (g_CMEff.u8Valid != SH_FALSE && g_Idqctrl.u8idStart == SH_TRUE)
    {
				if(g_CMEff.u8Valid == 1)
				{
					/* calculate the inc/dec step for id ratio */
					if (g_MtSpeed.FreqRefReal < MAX_EFF_CTRL_SPEED_THRESHOLD-2)		//mec Hz
					{
							g_CMEff.RStep = -IQ(MAX_EFF_RADIO_STEP);
					}
					else if (g_MtSpeed.FreqRefReal > MAX_EFF_CTRL_SPEED_THRESHOLD)
					{
										g_CMEff.RStep = IQ(MAX_EFF_RADIO_STEP);
					}
					else
					{
							g_CMEff.RStep = 0;									/* freeze the ratio change */
					}

					/* calculate the id ratio */
					g_CMEff.idRatio = g_CMEff.idRatio + g_CMEff.RStep;
					if (g_CMEff.idRatio > IQ(1))
					{
							g_CMEff.idRatio = IQ(1); 
					}
					else if (g_CMEff.idRatio < 0)
					{
							g_CMEff.idRatio = 0;								/* stop id table option */ 
					}

					/* get the iq value,Q20 */
					TempReg = IQmpy1(g_MtIdqFed.IqFedSteady,IQ15(M_CURRENT));       //iq15
					if (TempReg < 0)
					{
							TempReg = 0;
					}

					/* get the best id from the id-iq data table */

					iqDigVal = (uint16) (TempReg >> 10) & 0x01F;   //Q5
					iqIntVal = (uint16) (TempReg >> 15) & 0x01F;   //uint (iqSteady)
					idValCur = (int16) (MEff_idTable[iqIntVal] << 5); //Q5
					iqLast = iqIntVal + 1;				     //uint

					idValOffset = 0;
					if (iqLast < 31)
					{
							idValLast = (int16) (MEff_idTable[iqLast] << 5);    //Q5
							idValOffset = ((idValCur - idValLast) * iqDigVal) >> 5; //Q5
					}

					TempReg = (_iq) (idValCur - idValOffset) << 10;				/* convert IQ5 to IQ15 format */

					TempReg = IQmpy(IQ15mpy(TempReg,IQ(0.01)),IQ(1.0/M_CURRENT));		//iq24
					
					g_CMEff.idOut = IQmpy(TempReg, g_CMEff.idRatio);		/* output = (id * ratio) */
				}
				else if(g_CMEff.u8Valid == 2)
				{
					MTPA_CALC();
				}
                
    }
    else
    {
        g_CMEff.idRatio	= 0;
        g_CMEff.idOut = 0;    
    }
#if FLUXWEAKENABLE		
	g_MtFluxweak.Idmin = g_CMEff.idOut;
#endif    
}	

void MTPA_CALC(void)
{
	_iq	g_MtBody_Fm, g_MtBody_Current, g_MtBody_CurrentScale, g_MtBody_Ld, g_MtBody_Lq, g_MtBody_Salient;
    g_MtBody_Ld	= IQ(M_LD);
    g_MtBody_Lq = IQ(M_LQ);
    g_MtBody_Fm = IQ(M_FM);
    g_MtBody_Salient = IQ(M_LD)- IQ(M_LQ);
    if(abs(g_MtBody_Salient) < IQ(0.0005))
    {
        g_MtBody_Salient = 0;
    }
	else
		g_MtBody_Salient = IQ5div1(IQ(0.5),g_MtBody_Salient);
    g_MtBody_Current = IQ(M_CURRENT);
    g_MtBody_CurrentScale = IQ(1/M_CURRENT);	
    g_CMEff.idOut = IQ5mpy1(-g_MtBody_Fm+IQmode1(g_MtBody_Fm,IQmpy1(g_MtBody_Current,2*IQmpy1(g_MtBody_Ld-g_MtBody_Lq,g_stPIDIq.Ref))),g_MtBody_Salient);//d轴电流计算
    g_CMEff.idOut = IQmpy1(g_CMEff.idOut,g_MtBody_CurrentScale);//换算为d轴电流标幺值
     
    if(g_CMEff.idOut > 0)
        g_CMEff.idOut = 0;
    else if(g_CMEff.idOut <  IQ(MTPA_IDMAX))
        g_CMEff.idOut =  IQ(MTPA_IDMAX);

}
#endif
