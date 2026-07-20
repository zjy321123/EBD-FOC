/**
  ******************************************************************************
  * @file    motornorm.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电机控制算法标幺化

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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MOTORNORM_H
#define __MOTORNORM_H

/** @defgroup MT_NORM_STRUCTURE 电机算法标幺化系数
  * @{
  */

/**
*@brief 计算法标幺化数据类型
*/

typedef struct 
{
     /* Normalization Ratio */
     /*Q32,wr:Q15,other Q20,Q16 ?*/
    _iq V_R2N;                          /* Real to Normalization: 1/Uscale   */ 	
    _iq I_R2N;                          /* Real to Normalization: 1/Iscale   */
    _iq RL_R2N;                         /* Real to Normalization: 1/RLscale  */
	  _iq Freq_R2N;                       /* Real to Normalization: 1/Freqscale */
    _iq Wr_R2N;                         /* Real to Normalization: 1/Wrscale */
    _iq Vdc_R2N;                        /* Real to Normalization: 1/UDCscale */
    
    _iq V_N2R;                          /* Normalization to Real: Uscale     */         	
    _iq I_N2R;                          /* Normalization to Real: Iscale     */
    _iq RL_N2R;                         /* Normalization to Real: RLscale    */
	  _iq Freq_N2R;                       /* Normalization to Real: Freqscale */	
    _iq Wr_N2R;                         /* Normalization to Real: Wrscale  */
    _iq Vdc_N2R;                        /* Normalization to Real: UDCscale   */
		
}motor_scale_t;
/**
  * @}
  */
  
/** @defgroup MT_NORM_VAR 电机算法标幺化数据变量
  * @{
  */

extern motor_scale_t  xdata g_MtScale;       /*!< 电机算法标幺化数据变量     */       /* varibles for inverter control */
/**
  * @}
  */

/** @defgroup MT_NORM_FUNCTIOIN 电机算法标幺化系数计算函数
  * @{
  */

void Motor_DataScale(void);
#endif

/**
  * @}
  */

/************************ (C) COPYRIGHT 2018 SINO *****END OF FILE****/
