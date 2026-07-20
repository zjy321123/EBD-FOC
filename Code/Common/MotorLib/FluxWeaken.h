/**
  ******************************************************************************
  * @file    FluxWeaken.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    21/07/20
  * @brief   弱磁控制处理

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

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(push)
//#pragma pack(1)
//#endif
/** @defgroup FW_CTRL_STRUCTURE 弱磁控制数据结构
  * @{
  */

typedef struct
{
	_iq   Kp;           /*!<  弱磁调节比例系数    */
	_iq   Ki;           /*!<  弱磁调节积分系数    */
	_iq   PI_I;         /*!<  弱磁调节积分相    */
	_iq   idOut;        /*!<  弱磁调节输出id    */
	_iq   KmSet;        /*!<  弱磁参考母线电压系数    */
	
	_iq   Vdc;          /*!<  母线电压稳定值    */
	_iq   Vdq;          /*!<  输出电压矢量幅度    */
	_iq		Idmin;      /*!<  弱磁控制输出id最小值    */
	_iq   Idmax;        /*!<  弱磁控制输出id最大值    */
	uint8	u8Valid;    /*!<  弱磁控制使能标志    */
	uint8	u8Start;    /*!<  弱磁控制启动标志    */
#ifdef SH_STRUCT_ALIGN_EN
    uint8   rev[2];
#endif    
}fluxweak_t;
/**
  * @}
  */

//extern fluxweak_t        xdata g_MtFluxweak;
//extern idqctrl_t         xdata  g_Idqctrl;

/** @defgroup FW_CTRL_FUNC 弱磁控制函数
  * @{
  */

void TM_FluxWeaken(void);
/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif


