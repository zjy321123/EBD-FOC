/**
  ******************************************************************************
  * @file    OverloadProtect.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   过载控制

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
/** @defgroup OVL_CTRL_CONSTANT 过载控制状态常数
  * @{
  */

/* define for g_CMCtrl.u8OvlState   */
#define OVL_NOTHING					0
#define OVL_TORQUE					1
#define OVL_VDQ						2
/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif
/** @defgroup OVL_CTRL_STRUCTURE 过载控制数据类型
  * @{
  */

typedef struct
{
	_iq   VdqOverLoad;      /*!<  电压过载阈值    */
	_iq   VdqOvlRatio;      /*!<  电压过载相对直流输入电压的系数    */
	_iq   OVLRefMin;				/*!<  过载限频最小值    */
	uint8	u8OvlState;       /*!<  过载控制状态    */
#ifdef  SH_STRUCT_ALIGN_EN    
    uint8  rev[3];
#endif    
}overload_t;

/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif
/** @defgroup OVL_CTRL_VAR 过载控制数据变量
  * @{
  */

extern overload_t        xdata g_OLCtrl;  /*!<  过载控制数据变量    */
/**
  * @}
  */

/** @defgroup OVL_CTRL_FUNC 过载控制函数
  * @{
  */

void TM_OverLoadCtrl(void);
/**
  * @}
  */


/*-----------------------------------------------------------------------------*/
