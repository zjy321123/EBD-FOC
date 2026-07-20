/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
-------------------------------------------------------------------------------------------------------------------------------------------------
Project No.   : sh32f284_Motor_Model
FileName      : angle process.c
Description :  compressor motor control function
Notice           :
                    1: 
    
Author         : shawn.wan (email: shawn.wan@sinowealth.com)
Date             : 2017/1/12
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
0.0       2017/1/12          shawn.wan       Just build the function
0.1
==============================================================================*/
/**
  ******************************************************************************
  * @file    AngleProcess.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    09/07/20
  * @brief   转子位置定义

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

/*-----------------------------------------------------------------------------*/
/** @defgroup THETA_STRUCTURE 转子角度数据类型
  * @{
  */

typedef struct 
{
     /* theta def, if Q32, Q = 24,if Q16,Q = 14 */
    int16 ThetaRef;     /*!<  转子角度    */                  /* angel ref -1 ----- 1            */ 	
    int16 ThetaComp;    /*!<  转子角度的补偿值    */                /* angle compensation (in a PWM cycle)*/ 

}theta_t;
/**
  * @}
  */
/** @defgroup THETA_VAR 转子角度数据变量
  * @{
  */

extern theta_t       g_MtAngle;
/**
  * @}
  */
/** @defgroup THETA_FUNC 转子角度函数
  * @{
  */

void PWM_Goniometer(void);
/**
  * @}
  */
