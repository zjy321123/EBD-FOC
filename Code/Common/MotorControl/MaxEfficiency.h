/**
  ******************************************************************************
  * @file    MaxEfficiency.h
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


/*-----------------------------------------------------------------------------*/
/* define extern varibles */
/** @defgroup MAXEFF_CTRL_CONSTANT 最大效率控制常数
  * @{
  */

/* define constant */
#define ID_MEMORY_SIZE                   32
#define MAX_EFF_CTRL_SPEED_THRESHOLD    30                 /* speed threshold for torque compensation on/off */
#define MAX_EFF_RADIO_STEP              (0.001)
/**
  * @}
  */

//#define WR_THRESHOLD_MAX_EFF_RADS       450                 /* Rads: speed threshold for maximum efficience control */
//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif

/** @defgroup MAXEFF_CTRL_STRUCTURE 最大效率控制数据类型
  * @{
  */
  
/**
*@brief 最大效率控制
*/
typedef struct
{
	uint8	u8Valid;			/* flag for Max efficiency control: 1 - valid; 0 - invalid */
	uint8	u8Start;
#ifdef  SH_STRUCT_ALIGN_EN    
    uint8   rev[2];
#endif    
	_iq             idRatio;			/*!<  最大效率控制id与iq的最终比例因子    */
	_iq             RStep;				/*!<  最大效率控制比例因子的线性化步进量    */
	_iq             RStepSet;			/*!<  最大效率控制比例因子的步进量设定值，暂未使用，保留    */
	_iq             idOut;   	    /*!<  最大效率控制的id输出值，与弱磁控制@ref fluxweak_t共同确定最终id的参考值    */
	_iq             wrThreshold;  /*!<  启动最大效率控制的频率阈值    */
}cmotor_Meff;

/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif

/** @defgroup MAXEFF_CTRL_VAR 最大效率控制数据变量
  * @{
  */
extern cmotor_Meff xdata g_CMEff;  /*!< 最大效率控制数据变量     */
/**
  * @}
  */
  
/** @defgroup MAXEFF_CTRL_FUNC 最大效率控制函数
  * @{
  */
void MLP_GetBestId(void);
/**
  * @}
  */
