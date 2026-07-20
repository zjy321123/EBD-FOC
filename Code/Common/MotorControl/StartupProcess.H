/**
  ******************************************************************************
  * @file    StartupProcess.H
  * @author  sinowealth
  * @version V1.0.0
  * @date    16/07/20
  * @brief   电机启动控制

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

/*-----------------------------------------------------------------------------*/
/* define extern varibles */
//extern cmotor_ctrl                      g_MtCtrl;
/*-----------------------------------------------------------------------------*/

/** @defgroup STARTUP_CTRL_CONSTANT 启动控制常数
  * @{
  */
/**
*@brief 自举充电状态
*/
enum s_charge
{
    CHARGE_START = 0,                     
    CHARGE_U,                             /* 1 */
    CHARGE_V,                             /* 2 */
    CHARGE_W,                             /* 3 */
    CHARGE_OK                             /* 4 */
};	

/**
*@brief 高频注入状态
*/
#if ORITATIONMODE == HIGHFREQ
enum s_HFIBoot
{
    WAIT0 = 0,                     
    ANGLE,                             /* 1 */
    WAIT1,                             /* 2 */
    COMP,                             /* 3 */
    WAIT2                             /* 4 */
};
#endif
/**
  * @}
  */

/** @defgroup STARTUP_CTRL_STRUCTURE 启动控制数据类型
  * @{
  */

/**
*@brief 启动控制数据类型
*/
typedef struct
{
/**
*@brief 自举充电数据类型
*/
    struct 
    {
      uint16 u16PWMduty;        /*!<  自举充电时的占空比大小    */
      uint16 u16Timer1;         /*!<  自举充电初始等待时间    */
      uint16 u16Timer2;         /*!<  自举充电分相充电时间    */
      uint8  State;             /*!<  自举充电状态切换    */
      uint8  reserve;       
    }Charge;
        
/**
*@brief 启动数据类型
*/
    struct
    {
      _iq        idInc;         /*!< ID启动方式的Id增量     */
      _iq        idMax;         /*!< ID启动方式的Id最大值     */
      _iq        iqInc;         /*!< ID启动方式的Iq增量     */
      _iq        iqMax;         /*!< ID启动方式的Iq最大值     */
      uint16	 BootTime;      /*!< 强制定位启动方式的时间计数    */
      uint16 	 u16PWMduty1;   /*!< 强制定位启动方式的第一步占空比      */
      uint16	 u16PWMduty2;   /*!< 强制定位启动方式的第二步占空比      */
      uint16 	 u16Timer1;     /*!< 启动定位的第一步时间      */
      uint16 	 u16Timer2;     /*!< 启动定位的第二步时间      */
      uint8		 u8BootMode;    /*!< 启动控制模式     */
#if ORITATIONMODE == HIGHFREQ
      uint8		 u8HFIBootStep;
      _iq		 AmpVlot;
      _iq		 iDMax;
      _iq		 iDMin;
#else
#ifdef   SH_STRUCT_ALIGN_EN
        uint8    rev;
#endif        
#endif	
    }Boot;
    
/**
*@brief 开环控制数据类型
*/
    struct
    {
        _iq            idInc;   /*!<  开环运行id增量    */
        _iq            idMax;   /*!<  开环运行id最大值    */
        _iq            iqInc;   /*!<  开环运行iqd增量    */
        _iq            iqMax;   /*!<  开环运行iq最大值    */
		uint16         u16Timer;/*!<  开环运行时间    */
#ifdef   SH_STRUCT_ALIGN_EN
        uint16    rev;
#endif             
    }Openloop;
    
    _iq   id;                 /*!<  启动控制id输出值    */           /* id output of start control */
    _iq   iq;                 /*!<  启动控制iq输出值    */           /* iq output of start control */
       
    _iq   Theta;              /*!<  启动控制角度输出值    */           /* theta output of start control */
    _iq   ThetaInc;           /*!<  启动控制角度增量    */          /* theta increament */
	uint8  u8ControlMode;     /*!<  开环控制模式    */
#ifdef   SH_STRUCT_ALIGN_EN
    uint8   rev[3];
#endif 
}s_start;

/**
  * @}
  */

/** @defgroup STARTUP_CTRL_VAR 启动控制变量
  * @{
  */

extern s_start pdata g_MtStart;   /*!<  启动控制数据变量    */
/**
  * @}
  */

//#if (CHIPCLASS_M1 == CHIPCLASS_ARM)
//#pragma pack(pop)
//#endif
/** @defgroup STARTUP_CTRL_FUNC 启动控制函数
  * @{
  */

void CST_Initialize(void);
void CST_StartCharge(void);
void CST_ChargeCtrl(void);
void CST_StartBoot(void);
void CST_StartTrace(void);
void CST_TraceCtrl(void);
void CST_BootCtrl(void);
void CST_StartOpenLp(void);
void CST_OpenCtrl(void);
void CST_StartCloseLp(void);
/**
  * @}
  */
