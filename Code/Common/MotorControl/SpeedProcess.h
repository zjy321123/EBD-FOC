/**
  ******************************************************************************
  * @file    SpeedProcess.h
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电机速度控制处理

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

/** @defgroup SPD_CTRL_STRUCTURE 电机速度处理数据类型
  * @{
  */

/**
*@brief 速度控制数据类型
*/
typedef struct
{
	/* Frequency  varibles for user interface*/ 
	/*if Q32, Q = 24,if Q16,Q = 14*/ 
	
      _iq    FreqTarget;		/*!<  目标速度    */
      uint16 FreqRefReal;		/*!<  参考机械频率    */
      
      uint16 FreqEstReal;		/*!<  估算机械频率(Hz)    */
      uint16 SpeedEstReal;		/*!<  估算机械转速(RPM)    */

      uint8  u8Update;	        /*!<  速度控制计算更新标志    */
#ifdef SH_STRUCT_ALIGN_EN
      uint8  rev;
#endif    
    
      _iq FreqEstSteady;        /*!<  估算电频率稳定值    */      /* estimation speed (steady) */
      _iq FreqEstLPF_K;			/*!<  估算频率滤波系数    */
      _iq FreqRef;              /*!<  参考频率（设定频率）    */      /* frequency instruction (Hz) */ 
      _iq StartFreq;			/*!<  启动频率    */	
      
      _iq FreqInc;              /*!<  速度曲线递增值    */
      _iq FreqDec;              /*!<  速度曲线递减值    */
      _iq LowThreshold;         /*!<  频率下限    */ 
         
      /* speed PI varibles */   
      /*if Q32, Q = 24,if Q16,Q = 14?*/  
      _iq EstError;            /*!< 估计频率误差值     */
	  _iq KpSet;						/*!< 速度环比例系数设定值    */
	  _iq KiSet;						/*!< 速度环积分系数设定值    */
      _iq KpObject;			   /*!< 速度环比例系数    */									/* speed PI kp target */ 
      _iq KiObject;			   /*!< 速度环积分系数     */									/* speed PI ki target */ 
      _iq KpInc;			   /*!< 速度环比例系数递增量    */									/* speed PI kp inc to target */ 
      _iq KiInc;			   /*!< 速度环积分系数递增量    */									/* speed PI ki inc to target */ 
      
      _iq Freq1Comp;          /*!<  角度补偿下限频率    */
      _iq Freq2Comp;          /*!<  角度补偿上限频率    */
      _iq Coef1Comp;          /*!<  角度补偿下限系数    */
      _iq Coef2Comp;          /*!<  角度补偿上限系数    */
      
      _iq idqFreqThreshold;   /*!<  IdIq控制频率阈值   */
      _iq IdStartThreshold;   /*!<  Id参考值控制频率阈值   */
      
      _iq RefHigher;          /*!<  参考频率的高值    */
      _iq RefPeak;            /*!<  参考频率的峰值    */

}speed_t;
/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif

/** @defgroup SPD_CTRL_VAR  电机速度处理数据变量
  * @{
  */

extern speed_t        pdata g_MtSpeed;  /*!<  电机速度控制数据变量    */
/**
  * @}
  */

/** @defgroup SPD_CTRL_FUNC  电机速度处理函数
  * @{
  */

void MLP_GetSpeedGain(void);
void TM_SpeedPI(void);
void TM_SpeedUpdate(void);
/**
  * @}
  */

