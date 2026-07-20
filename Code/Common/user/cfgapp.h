/*==============================================================================
            Copyright(C) 1997-2019.  Sinowealth Tech. Co., Ltd.
--------------------------------------------------------------------------------
Project No.    : PMSM
File Name      : cfgFan.H	
Description    : SinoInverter Parameter Definition
Notice        :
                       1:
                       2:

Author        :   yanli (email: yanli@sinowealth.com.cn)
Start Date    :   13/09/12	
Release Date  :  
Approve Date  :
Version       : V1.0
CheckSum      : XXXX
Function List :
             1:
             2:

SPEC Version  :
MCU DataSheet :
EVB Version   :

RevisionHistory:
Rev#  CheckSum   Date     Author     Comments(Function+Date)
-----+--------+----------+---------+--------------------------------------------
0.0     XXXX  13/09/12   Yanli     Just build the file
0.1
==============================================================================*/
#ifndef _CFG_H_
#define _CFG_H_

#define CODE_VERSION                     00                           //软件版本号
#define MAINTIMER_BASE                   1								            //主循环时间基准（ms） 2 == 2ms

#define SH79F1611                      0x79F16110
#define SH79F3213                      0x79F32130  
#define SH79F3215                      0x79F32150
#define SH79F2201                      0x79F22010
#define SH79F2211                      0x79F22110
#define SH79F2204                      0x79F22040
#define CHIPTYPE_SH32F205              0x32F20500
#define CHIPTYPE_SH32F284              0x32F28400
#define CHIPTYPE_SH32F2801             0x32F28010
#define CHIPTYPE_SH32F2053             0x32F20530
#define CHIPTYPE_SH32F2601             0x32F26010
#define CHIPTYPE_SH33F2801             0x33F28010
#define CHIPTYPE_SH33F2811             0x33F28110
#define CHIPTYPE                         CHIPTYPE_SH33F2811              


#define CHIPCLASS_S8051                0x08051
#define CHIPCLASS_CORTEX_M3            0x10003 
#define CHIPCLASS_CORTEX_M0            0x10000 
#define CHIPCLASS_CORTEX_M33           0x10033 
#define CHIPCLASS_ARMSTAR              0x10040 
#define CHIPCLASS_ARM                  0x10000

//#if (CHIPTYPE == SH79F2201) 
#define CHIPCLASS                        CHIPCLASS_ARMSTAR               
//#else
#define CHIPCLASS_M1                  (CHIPCLASS&0xFF0000)
//#endif

#define SINO_SQR_ALGORITHM_USED          0

//======== GROUP DEFINITIONS ==================================
//SPECIAL ID: 0X80000000 : Anyitems which no class id assigned
//            0          : hide always
////  <CFG_GROUPS>
////    <GROUP>基本参数<CLASSID>0x1</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>有感方波<CLASSID>0x2</CLASSID><FIXED>0</FIXED></GROUP>						 
////    <GROUP>有感正弦波<CLASSID>0x4</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>无感方波CMP<CLASSID>0x8</CLASSID><FIXED>0</FIXED></GROUP>						 
////    <GROUP>无感方波ADC<CLASSID>0x10</CLASSID><FIXED>0</FIXED></GROUP>						 
////    <GROUP>无感正弦波<CLASSID>0x20</CLASSID><FIXED>0</FIXED></GROUP>						 
////    <GROUP>高频注入<CLASSID>0x40</CLASSID><FIXED>0</FIXED></GROUP>
////    <GROUP>中颖方波<CLASSID>0x80</CLASSID><FIXED>0</FIXED></GROUP>
////    <GROUP>单电阻<CLASSID>0x100</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>双电阻<CLASSID>0x200</CLASSID><FIXED>0</FIXED></GROUP>						 
////    <GROUP>三电阻<CLASSID>0x400</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>自定义板<CLASSID>0x800</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>启动<CLASSID>0x1000</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>停机<CLASSID>0x2000</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>保护<CLASSID>0x4000</CLASSID><FIXED>1</FIXED></GROUP>						 
////    <GROUP>其它参数<CLASSID>0x80000000</CLASSID><FIXED>0</FIXED></GROUP>
////  </CFG_GROUPS>
//==============================================================
////  <LABEL>驱动器参数<CLASSID>0xFE</CLASSID></LABEL>
////	<DEF>DRIVER_VOLTAGE<CLASSID>0x065</CLASSID>
////		<DESP>驱动器直流电压额定值(V)</DESP> <VAL>INT:1~512</VAL>
////	</DEF>
////	<DEF>DRIVER_CURRENT<CLASSID>0x065</CLASSID>
////		<DESP>驱动器额定电流真实值(A)</DESP><VAL>FLOAT:1~20</VAL>
////  </DEF>
////	<DEF>PWM_SET_HI_LO
////		<DESP>PWM极性选择</DESP>
////   <SEL>PWM_HI_1_LO_0:上高, 下低</SEL><SEL>PWM_HI_1_LO_1:上高, 下高</SEL>
////   <SEL>PWM_HI_0_LO_0:上低, 下低</SEL><SEL>PWM_HI_0_LO_1:上低, 下高</SEL>
////  </DEF>
//driver parameter
#define DRIVER_VOLTAGE                   60                               
#define DRIVER_CURRENT                   20.000000                        

#define PWM_HI_1_LO_0		1		// 极性 上高, 下低
#define PWM_HI_1_LO_1		2		// 极性 上高, 下高
#define PWM_HI_0_LO_0		3		// 极性 上低, 下低
#define PWM_HI_0_LO_1		4		// 极性 上低, 下高
#define PWM_SET_HI_LO                    PWM_HI_1_LO_0                    

////  <LABEL>电机驱动控制<CLASSID>0xFE</CLASSID></LABEL>
////  		<DEF>MOTORRUNMODE<CLASSID>0</CLASSID>
////         <DESP>电机驱动方式</DESP>
////            <SEL>HALLSQR:有感方波</SEL>
////            <SEL>HALLFOC:有感正弦波</SEL>
////			<SEL>SENSORLESSSQR_CMP:无感方波CMP</SEL><SEL>SENSORLESSSQR_ADC:无感方波ADC</SEL>
////            <SEL>SENSORLESSFOC:无感正弦波</SEL><SEL>SENSORLESSHFI:高频注入</SEL>
////  		</DEF>
////      <DEF>CONTROL_MODE<CLASSID>0x065</CLASSID>
////  					<DESP>控制模式</DESP><SEL>OPENLOOP:开环运行</SEL><SEL>CLOSELOOP:闭环运行</SEL>
////  		</DEF>
////      <DEF>RUNDIR
////  					<DESP>运行方向</DESP><SEL>RUNFWD:正转运行</SEL><SEL>RUNREV:反转运行</SEL>
////  		</DEF>
//control mode
#define HALLSQR                          0											
#define HALLFOC                          1
#define SENSORLESSSQR_CMP                2
#define SENSORLESSSQR_ADC                3
#define SENSORLESSFOC                    4
#define SENSORLESSHFI					           5
#define SENSORLESSSQR_SINO  	           6
#define MOTORRUNMODE                     HALLFOC                         

#define OPENLOOP                         1
#define CLOSELOOP                        0
#define CONTROL_MODE                     CLOSELOOP                        

#define RUNFWD 0
#define RUNREV 1
#define RUNDIR                           RUNFWD                           

////  <LABEL>电流上限</LABEL>
////  		<DEF>ID_MAX
////  					<DESP>D轴电流最大值</DESP><INFO>归一化到电机额定</INFO><VAL>FLOAT:0.1~3</VAL>
////  		</DEF>
////  		<DEF>IQ_MAX
////  					<DESP>Q轴电流最大值</DESP><INFO>归一化到电机额定</INFO><VAL>FLOAT:0.1~3</VAL>
////  		</DEF>		
#define ID_MAX                           0.600000                         
#define IQ_MAX                           0.800000                         

////  <LABEL>自举充电</LABEL>
//// 	 <DEF>CHARGE_DUTY
//// 				<DESP>自举充电占空比值（duty）</DESP><VAL>PERCENT:0.01~1</VAL><FIXED>($*PWMP_INIT)</FIXED>
//// 	 </DEF>
//// 	 <DEF>CHARGE_WAITETIMER
//// 				<DESP>自举充电等待时间（ms）</DESP><VAL>INT:1~500</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 	 </DEF>
//// 	 <DEF>CHARGE_TIMER
////    		<DESP>自举充电时间（ms）</DESP><VAL>INT:1~100</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
////	 </DEF>
//charge
#define CHARGE_DUTY                      (0.020000*PWMP_INIT)             //2%
#define CHARGE_WAITETIMER                (5/MAINTIMER_BASE)               //wait 10ms
#define CHARGE_TIMER                     (10/MAINTIMER_BASE)              //charge 40ms every bridge


////  <LABEL>跟踪启动参数<CLASSID>0x1000</CLASSID></LABEL>
//// 	 <DEF>TRACESTART_ENABLE
//// 				<DESP>跟踪启动使能</DESP><SEL>0:禁止</SEL><SEL>1:允许</SEL>
//// 	 </DEF>
//// 	 <DEF>TRACESTART_TIMER
//// 				<DESP>跟踪启动时间</DESP><VAL>INT:1~500</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 	 </DEF>
//// 	 <DEF>TRACESTART_FREQP
////    		<DESP>跟踪启动频率P</DESP><VAL>FLOAT:-100~100</VAL><FIXED>($)</FIXED>
////	 </DEF>
//// 	 <DEF>TRACESTART_FREQN
////    		<DESP>跟踪启动频率N</DESP><VAL>FLOAT:-100~100</VAL><FIXED>($)</FIXED>
////	 </DEF>
//// 	 <DEF>TRACESTART_STOPTIMER
////    		<DESP>跟踪启动停止时间</DESP><VAL>INT:1~8000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
////	 </DEF>
#define TRACESTART_ENABLE                0                                
#define TRACESTART_TIMER                 (1200/MAINTIMER_BASE)            
#define TRACESTART_FREQP                 (0.150000)                       
#define TRACESTART_FREQN                 (-0.150000)                      
#define TRACESTART_STOPTIMER             (1000/MAINTIMER_BASE)            

//// <LABEL>启动方式<CLASSID>0xF8</CLASSID></LABEL>
////		<DEF>ORITATIONMODE
////					<DESP>启动方式</DESP><SEL>DIRECTSTART:直接启动</SEL><SEL>FORCEORITATION:强制定位再启动</SEL><SEL>BOOTID:ID方式启动</SEL>
////          <SEL>HIGHFREQ:高频注入</SEL><SEL>PULSE6:6脉冲定位</SEL>
////		</DEF>
//boot relative
#define DIRECTSTART                      0
#define FORCEORITATION 	                 1
#define BOOTID                           2
#define HIGHFREQ                         3
#define PULSE6                           4
#define ORITATIONMODE                    DIRECTSTART                      //Mode 0: direct startup,1:force startup,2:static startup

//// <LABEL>定位参数<CLASSID>0x65</CLASSID></LABEL>
////		<DEF>RpeTimerInit
////					<DESP>脉冲宽度</DESP><INFO>0~15,对应10-160us脉冲宽度</INFO><VAL>INT:0~15</VAL>
////		</DEF>
////		<DEF>RpeCurrentDelta
////					<DESP>最大最小电流差值</DESP><INFO>ADC采样值</INFO><VAL>INT:0~1000</VAL>
////		</DEF>
////		<DEF>RpeRepeatCount
////					<DESP>重复定位次数</DESP><INFO>定位脉宽自动增加</INFO><VAL>INT:0~100</VAL>
////		</DEF>
#define RpeTimerInit                     9                                
#define RpeCurrentDelta                  64                               
#define RpeRepeatCount                   20                               


//// <LABEL>无感方波参数<CLASSID>0x98</CLASSID></LABEL>
////		<DEF>ADCEMFdwOffset<CLASSID>0x18</CLASSID>
////					<DESP>ADC模式:反电动势向下过零下限</DESP><INFO>无感方波运行ADC模式，反电动势向下过零下限</INFO><VAL>FLOAT:0.0~10</VAL>
////		</DEF>
////		<DEF>ADCEMFupOffset<CLASSID>0x18</CLASSID>
////					<DESP>ADC模式:反电动势向上过零上限</DESP><INFO>无感方波运行ADC模式，反电动势向上过零上限</INFO><VAL>FLOAT:0.0~10</VAL>
////		</DEF>
////		<DEF>CMP_FIT2
////					<DESP>无感方波比较器模式，滤波时间</DESP><INFO>(0x4): 3.0uS</INFO><VAL>INT:0~100</VAL><FIXED>($)</FIXED>
////		</DEF>
#define ADCEMFdwOffset                   0.999000                         
#define ADCEMFupOffset                   1.111000                         

#define CMP_FIT2                         (0x2)                            /* (0x04) 3.0us  */

//// <LABEL>Hall采样滤波时间<CLASSID>0x6</CLASSID></LABEL>
////		<DEF>HALL_FILTER
////					<DESP>Hall采样滤波时间（us）</DESP><VAL>INT:0~20</VAL>
////		</DEF>
#define HALL_FILTER                      2                                //2us

//// <LABEL>换相参数<CLASSID>0x65</CLASSID></LABEL>
////		<DEF>PhaseChangeDelay
////					<DESP>换相延时(度)</DESP><VAL>INT:0~360</VAL>
////		</DEF>
////		<DEF>ADCSampleDelay<CLASSID>0x18</CLASSID>
////					<DESP>无感方波ADC模式,ADC延时采样(度)</DESP><VAL>INT:0~360</VAL>
////		</DEF>
////		<DEF>PhaseChangeDelayMaxCount
////					<DESP>最大换相延时时间(ms)</DESP><VAL>INT:0~300</VAL><FIXED>(uint16)(($ul*84000)/256)</FIXED>
////		</DEF>
////		<DEF>ADCSampleDelayMaxCount
////					<DESP>AD延时采样最大时间(ms)</DESP><VAL>INT:0~300</VAL><FIXED>(($ul*84000)/256)</FIXED>
////		</DEF>
#define PhaseChangeDelay                 17                               //du
#define ADCSampleDelay                   25                               //du
#define PhaseChangeDelayMaxCount         (uint16)((20ul*84000)/256)       /* 20ms yanshi */
#define ADCSampleDelayMaxCount           ((5ul*84000)/256)                /*  5ms */


//// <LABEL>电感法启动参数<CLASSID>0x65</CLASSID></LABEL>
////		<DEF>MinSpeedCount
////					<DESP>最低速度(ms)</DESP><VAL>INT:0~199</VAL><FIXED>(uint16)(($ul*84000)/256)</FIXED>
////		</DEF>
////		<DEF>StartUpSpeedCount
////					<DESP>速度初始值(ms)</DESP><VAL>INT:0~199</VAL><FIXED>(uint16)(($ul*84000)/256)</FIXED>
////		</DEF>
////		<DEF>MaxElecPeriod
////					<DESP>最大占空比时的速度值(us)</DESP><VAL>INT:0~199000</VAL><FIXED>(uint16)(($*84)/256)</FIXED>
////		</DEF>
////		<DEF>RPEMode
////					<DESP>模式选择</DESP><SEL>RPEMode_THEREE_PHASE:三三通电,找出最大电流</SEL><SEL>RPEMode_COUPLE_PHASE:二二通电,找出最大电流</SEL>
////		</DEF>

#define MinSpeedCount                    (uint16)((30ul*84000)/256)       /* 30ms max 199ms/6 =33ms min speed*/
#define StartUpSpeedCount                (uint16)((10ul*84000)/256)       /* 10ms */

#define MaxElecPeriod                    (uint16)((5689*84)/256)          //us

/*=============================================================================*/
/*
 * 电感法模式选择
  RotoDIR_THEREE_PHASE 方法1：三三通电，找出最大电流 。
  RotoDIR_COUPLE_PHASE 方法2：二二通电，找出最大电流 。

 */
#define RPEMode_THEREE_PHASE		0		// 三三通电
#define RPEMode_COUPLE_PHASE		1		// 二二通电
#define RPEMode                          RPEMode_THEREE_PHASE             


//// <LABEL>初始占空比<CLASSID>0x1E</CLASSID></LABEL>
////		<DEF>LCL_HALL_INIT_DUTY<CLASSID>0x6</CLASSID>
////					<DESP>Hall方式初始占空比</DESP><VAL>FLOAT:0~100</VAL>
////		</DEF>
////		<DEF>LCL_CMP_INIT_DUTY<CLASSID>0x8</CLASSID>
////					<DESP>比较器方式初始占空比</DESP><VAL>FLOAT:0~100</VAL>
////		</DEF>
////		<DEF>LCL_ADC_INIT_DUTY<CLASSID>0x10</CLASSID>
////					<DESP>ADC方式初始占空比</DESP><VAL>FLOAT:0~100</VAL>
////		</DEF>
#define LCL_HALL_INIT_DUTY               3.200000                         
#define LCL_CMP_INIT_DUTY                8.000000                         
#define LCL_ADC_INIT_DUTY                10.000000                        

// 2*2688/84 = 64us
#if( MOTORRUNMODE == HALLSQR )
#define PWM_INIT_Duty	(float)LCL_HALL_INIT_DUTY/64
#elif ( MOTORRUNMODE == SENSORLESSSQR_CMP )
#define	PWM_INIT_Duty	((float)LCL_CMP_INIT_DUTY)/64
#elif ( MOTORRUNMODE == SENSORLESSSQR_ADC )
#define	PWM_INIT_Duty	((float)LCL_ADC_INIT_DUTY)/64
#endif




//// <LABEL>Hall自学习模块<CLASSID>0x6</CLASSID></LABEL>
////		<DEF>SENSORHALL_AUTOSTUDY
////					<DESP>Hall自学习使能</DESP><SEL>SENSORHALL_AUTOSTUDY_DIS:禁止</SEL><SEL>SENSORHALL_AUTOSTUDY_EN:使能</SEL>
////		</DEF>
////		<DEF>SENSORHALL_AUTOSTUDY_DIR_MODE
////					<DESP>驱动方式配置</DESP>
////          <INFO>经验：霍尔安装在标准换相点附近三三通电, 霍尔安装提前30度左右采用二二通电</INFO>
////          <SEL>SENSORHALL_AUTOSTUDY_DIR_THEREE_PHASE:三三通电</SEL><SEL>SENSORHALL_AUTOSTUDY_DIR_COUPLE_PHASE:二二通电</SEL>
////		</DEF>
////		<DEF>STUDY_PWM_INIT
////					<DESP>学习脉冲占空比初值</DESP><VAL>FLOAT:0~10</VAL>
////		</DEF>
////		<DEF>STUDY_PWM_ACC
////					<DESP>学习脉冲占空比调节变化量</DESP><VAL>FLOAT:0~10</VAL>
////		</DEF>
////		<DEF>STUDY_PWM_Max
////					<DESP>学习脉冲占空比最大值</DESP><VAL>FLOAT:0~10</VAL>
////		</DEF>
////		<DEF>STUDY_PWM_RUNON_TIME
////					<DESP>学习脉冲通电时间(ms)</DESP><VAL>INT:0~3000</VAL>
////		</DEF>
////		<DEF>STUDY_PWM_RUNOFF_TIME
////					<DESP>学习脉冲关断时间(ms)</DESP><VAL>INT:0~3000</VAL>
////		</DEF>
/* ---------------------------------------------------------------------------
 * 相序学习模块使能 SENSORHALL_AUTOSTUDY
   驱动方式配置 SENSORHALL_AUTOSTUDY_DIR_MODE
   经验：霍尔安装在标准换相点附近三三通电, 霍尔安装提前30度左右采用二二通电
   SENSORHALL_AUTOSTUDY_DIR_THEREE_PHASE 三三通电
   SENSORHALL_AUTOSTUDY_DIR_COUPLE_PHASE 二二通电
 */
#define SENSORHALL_AUTOSTUDY_DIS    0
#define SENSORHALL_AUTOSTUDY_EN     1
#define SENSORHALL_AUTOSTUDY             SENSORHALL_AUTOSTUDY_DIS         

#if ( SENSORHALL_AUTOSTUDY == SENSORHALL_AUTOSTUDY_EN )
#define SENSORHALL_AUTOSTUDY_DIR_THEREE_PHASE    0
#define SENSORHALL_AUTOSTUDY_DIR_COUPLE_PHASE     1
#define SENSORHALL_AUTOSTUDY_DIR_MODE    SENSORHALL_AUTOSTUDY_DIR_THEREE_PHASE 

/*-----------------------------------------------------
 * 霍尔学习参数配置
------------------------------------------------------
	STUDY_PWM_INIT 学习脉冲占空比初值
	STUDY_PWM_ACC 学习脉冲占空比调节变化量
	STUDY_PWM_Max 学习脉冲占空比最大值
	STUDY_PWM_RUNON_TIME  学习脉冲通电时间 , 单位ms
	STUDY_PWM_RUNOFF_TIME  学习脉冲通电间隔 , 单位ms
 */
#define STUDY_PWM_INIT                   0.080000                         
#define STUDY_PWM_ACC                    0.008000                         
#define STUDY_PWM_Max                    0.200000                         

#define STUDY_PWM_RUNON_TIME             500                              
#define STUDY_PWM_RUNOFF_TIME            800                              

#endif

//// <LABEL>高频注入法参数<CLASSID>0x40</CLASSID></LABEL>
////		<DEF>VOLTAMP_HFI
////					<DESP>高频注入法运行中注入电压</DESP><VAL>INT:0~10000</VAL>
////		</DEF>
////		<DEF>VOLTAMP1_HFI
////					<DESP>高频注入法启动注入电压幅度</DESP><VAL>INT:0~10000</VAL>
////		</DEF>
////		<DEF>ANGLE_TIMER
////					<DESP>初始位置角检测时间</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
////		</DEF>
#define VOLTAMP_HFI                      10                               /*VoltAmp used in Close Loop*/
#define VOLTAMP1_HFI                     20                               /*VoltAmp1 used in Oritation detected*/
#define ANGLE_TIMER                      (500/MAINTIMER_BASE)             /*Oritation Angle detected time*/

//// <LABEL>强制定位参数<CLASSID>0xF8</CLASSID></LABEL>
////		<DEF>BOOT_TIMER1
////					<DESP>第一阶段定位时间（ms）</DESP><VAL>INT:0~1000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
////		</DEF>
////		<DEF>BOOT_TIMER2
////					<DESP>第二阶段定位时间（ms）</DESP><VAL>INT:0~3000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
////		</DEF>
////		<DEF>BOOT_DUTY1
////					<DESP>第一阶段定位占空比（duty）</DESP><VAL>FLOAT:0~10</VAL><FIXED>($*PWMP_INIT)</FIXED>
////		</DEF>
////		<DEF>BOOT_DUTY2
////					<DESP>第二阶段定位占空比（duty）</DESP><VAL>FLOAT:0~10</VAL><FIXED>($*PWMP_INIT)</FIXED>
////		 </DEF>
//// <LABEL>ID定位启动参数<CLASSID>0x65</CLASSID></LABEL>
////		<DEF>BOOT_ID_INC
////			<DESP>ID定位D轴电流增加步长</DESP><VAL>FLOAT:0~1000</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>BOOT_IQ_INC
////			<DESP>ID定位Q轴电流增加步长</DESP><VAL>FLOAT:0~3000</VAL><FIXED>($)</FIXED>
////  	</DEF>
////		<DEF>BOOT_ID_MAX
////			<DESP>ID定位D轴电流上限值（归一化）</DESP><VAL>FLOAT:0~10</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>BOOT_IQ_MAX
////			<DESP>ID定位Q轴电流上限值（归一化）</DESP><VAL>FLOAT:0~10</VAL><FIXED>($)</FIXED>
////		</DEF>		
//#if ORITATIONMODE == FORCEORITATION
#define BOOT_TIMER0                      (100/MAINTIMER_BASE)             //Rotor force orientation timer;
#define BOOT_TIMER1                      (1000/MAINTIMER_BASE)            //Rotor force orientation timer;
#define BOOT_TIMER2                      (3000/MAINTIMER_BASE)            //Rotor force orientation timer;
#define BOOT_DUTY0                       (g_Sysctrl.u16PWMP)              //Rotor force orientation duty;
#define BOOT_DUTY1                       (0.000000*PWMP_INIT)             //Rotor force orientation duty;
#define BOOT_DUTY2                       (0.000000*PWMP_INIT)             //Rotor force orientation duty;
//#elif ORITATIONMODE == BOOTID
#define BOOT_ID_INC                      (0.010000)                       
#define BOOT_IQ_INC                      (0.010000)                       
#define BOOT_ID_MAX                      (0.000000)                       
#define BOOT_IQ_MAX                      (0.600000)                       
#define BOOT_ID_MAX2                      (0.000000)                       
#define BOOT_IQ_MAX2                      (0.600000) 
//#endif

//// <LABEL>启动转矩和开环参数<CLASSID>0x65</CLASSID></LABEL>
////		<DEF>OPEN_LOOP_ID_INC
////    	 <DESP>开环运行ID增加步长</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>OPEN_LOOP_IQ_INC
////			<DESP>开环运行IQ增加步长</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>OPEN_LOOP_ID_MAX
////			<DESP>开环运行D轴电流最大值（归一化）</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>OPEN_LOOP_IQ_MAX
//// 		  <DESP>开环运行Q轴电流最大值（归一化）</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>OPEN_LOOP_SPEEDUP
//// 		  <DESP>开环运行速度增加步长（归一化）</DESP><VAL>FLOAT:0.0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>OPEN_LOOP_FREQ_MAX
//// 		  <DESP>开环运行速度最大值（归一化）</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
//;		<DEF>OPEN_LOOP_ID_DEC
//;			<DESP>开环运行ID减小步长</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
//;		</DEF>
////		<DEF>OPEN_LOOP_RUN_TIME
////			<DESP>开环运行时间(ms)</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
////		</DEF>
////		<DEF>OPEN2CLOSE_THETAERROR
////  		<DESP>切闭环角度误差（-1~1）</DESP><INFO>36度,错误为小于36/180 = 0.2</INFO><VAL>FLOAT:-1~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>OPEN2CLOSE_IQCOEF
////			<DESP>切闭环IQ积分值比例系数（%）</DESP><VAL>FLOAT:0~10</VAL><FIXED>($)</FIXED>
////		</DEF>
//openloop
#define OPEN_LOOP_ID_INC                 (0.010000)                       
#define OPEN_LOOP_IQ_INC                 (0.010000)                       
#define OPEN_LOOP_ID_MAX                 (0.000000)                       
#define OPEN_LOOP_IQ_MAX                 (0.350000)                       //kongzai  0.05		bihuan 0.22
#define OPEN_LOOP_FREQ_MAX               (0.200000)                       //kongzai  0.05		bihuan 0.22
#define OPEN_LOOP_ID_DEC                 (0.001)
#define OPEN_LOOP_SPEEDUP                (0.000500)                       /* open loop running time, unit: ms */
#define OPEN_LOOP_RUN_TIME               (10/MAINTIMER_BASE)              /* open loop running time, unit: ms */
#define OPEN2CLOSE_THETAERROR            (0.100000)                       /* 36du,error < 36/180 = 0.2*/
#define OPEN2CLOSE_IQCOEF                (0.750000)                       /* open 2 close IQ coef*/

//// <LABEL>ID,IQ,速度环<CLASSID>0x65</CLASSID></LABEL>
////		<DEF>IDPIDMODE
////					<DESP>ID环方式</DESP><SEL>NOPID:无ID环</SEL><SEL>PIDPOS:位置式PID</SEL><SEL>PIDINC:增量式PID</SEL>
////		</DEF>
////		<DEF>IQPIDMODE
////					<DESP>IQ环方式</DESP><SEL>NOPID:无IQ环</SEL><SEL>PIDPOS:位置式PID</SEL><SEL>PIDINC:增量式PID</SEL>
////		</DEF>
////		<DEF>SPEEDPIDMODE
////					<DESP>速度环方式</DESP><SEL>NOPID:无速度环</SEL><SEL>PIDPOS:位置式PID</SEL><SEL>PIDINC:增量式PID</SEL>
////		</DEF>
//PID mode
#define NOPID 		                       0
#define PIDPOS		                       1
#define PIDINC 		                       2
#define IDPIDMODE                        PIDINC                           
#define IQPIDMODE                        PIDINC                           
#define SPEEDPIDMODE                     PIDPOS                           

//// <LABEL>ID环PID<CLASSID>0x65</CLASSID></LABEL>
////     <DEF>PID_ID_KP_SRC
////          <DESP>ID环比例系数整定方式选择</DESP><SEL>0:自动整定</SEL><SEL>1:直接给定</SEL>
////     </DEF>
#define PID_ID_KP_SRC                    0                                
////     <DEF>PID_ID_KI_SRC
////          <DESP>ID环积分系数整定方式选择</DESP><SEL>0:自动整定</SEL><SEL>1:直接给定</SEL>
////     </DEF>
#define PID_ID_KI_SRC                    1                                
////		<DEF>PID_ID_KP_BW_ADJUST
////					<DESP>自动整定：比例系数带宽调节因子</DESP><VAL>FLOAT:0.1~20.0</VAL><FIXED>($)</FIXED>
////          <INFO>默认取值1.0，表示ID环带宽取载波的十分之一，通过此因子可以调节ID环带宽，如0.5表示ID环带宽取载波的二十分之一</INFO>
////		</DEF>
////		<DEF>PID_ID_KI_BW_ADJUST
////					<DESP>自动整定：积分系数带宽调节因子</DESP><VAL>FLOAT:0.1~20.0</VAL><FIXED>($)</FIXED>
////          <INFO>默认取值1.0，表示ID环带宽取载波的十分之一，通过此因子可以调节ID环带宽，如0.5表示ID环带宽取载波的二十分之一</INFO>
////		</DEF>
////		<DEF>PID_ID_KP_REAL_VALUE
////					<DESP>直接给定：直接给定KP系数，不进行整定</DESP><VAL>FLOAT:0.01~200.0</VAL><FIXED>($)</FIXED>
////          <INFO>默认取值0.2，表示ID环比例系数取值0.2</INFO>
////		</DEF>
////		<DEF>PID_ID_KI_REAL_VALUE
////					<DESP>直接给定：直接给定KI系数，不进行整定</DESP><VAL>FLOAT:0.0001~1.0</VAL><FIXED>($)</FIXED>
////          <INFO>默认取值0.002，表示ID环积分系数取值0.002</INFO>
////		</DEF>
////		<DEF>PID_ID_OUTMAX
////          <DESP>Ud输出上限（0-1）</DESP><VAL>FLOAT:0~1</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>PID_ID_OUTMIN
////					<DESP>Ud输出下限（-1-0)</DESP><VAL>FLOAT:-1~0</VAL><FIXED>($)</FIXED>
////		</DEF>
//PIDID
#define PID_ID_KP_BW_ADJUST              (1.000000)                       //100  35
#define PID_ID_KI_BW_ADJUST              (1.000000)                       //50  10
#define PID_ID_KP_REAL_VALUE             (0.200000)                       //100  35
#define PID_ID_KI_REAL_VALUE             (0.002000)                       //50  10
#define PID_ID_OUTMAX                    (0.800000)                       
#define PID_ID_OUTMIN                    (-0.800000)                      

//// <LABEL>IQ环PID<CLASSID>0x65</CLASSID></LABEL>
////     <DEF>PID_IQ_KP_SRC
////          <DESP>IQ环比例系数整定方式选择</DESP><SEL>0:自动整定</SEL><SEL>1:直接给定</SEL>
////     </DEF>
#define PID_IQ_KP_SRC                    1                                
////     <DEF>PID_IQ_KI_SRC
////          <DESP>IQ环积分系数整定方式选择</DESP><SEL>0:自动整定</SEL><SEL>1:直接给定</SEL>
////     </DEF>
#define PID_IQ_KI_SRC                    1                                
////		<DEF>PID_IQ_KP_BW_ADJUST
////					<DESP>自动整定：比例系数带宽调节因子</DESP><VAL>FLOAT:0.1~20.0</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>PID_IQ_KI_BW_ADJUST
////					<DESP>自动整定：积分系数带宽调节因子</DESP><VAL>FLOAT:0.1~20.0</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>PID_IQ_KP_REAL_VALUE
////					<DESP>直接给定：直接给定KP系数，不进行整定</DESP><VAL>FLOAT:0.01~200.0</VAL><FIXED>($)</FIXED>
////		</DEF>
////		<DEF>PID_IQ_KI_REAL_VALUE
////					<DESP>直接给定：直接给定KI系数，不进行整定</DESP><VAL>FLOAT:0.0001~1.0</VAL><FIXED>($)</FIXED>
////		</DEF>
//PIDIQ
#define PID_IQ_KP_BW_ADJUST              (1.000000)                       //100  35
#define PID_IQ_KI_BW_ADJUST              (1.000000)                       //50  10
#define PID_IQ_KP_REAL_VALUE             (0.200000)                       //100  35
#define PID_IQ_KI_REAL_VALUE             (0.002000)                       //50  10

#define PID_PI_SRC	((PID_ID_KP_SRC&&PID_ID_KI_SRC&&PID_IQ_KP_SRC&&PID_IQ_KI_SRC))

//// <LABEL>速度环PID<CLASSID>65</CLASSID></LABEL>
//; 		<DEF>FREQ_SEG_MAX
//; 					<DESP>速度环分段系数</DESP><VAL>INT:0~500</VAL>
//; 		</DEF>
//// 		<DEF>SPEED_PI_KP
//// 					<DESP>速度环比例系数</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>SPEED_PI_KI
//// 					<DESP>速度环积分系数</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//; 		<DEF>SPEED_KP_INC
//; 					<DESP>比例系数增加步长</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//; 		</DEF>
//; 		<DEF>SPEED_KI_INC
//; 					<DESP>积分系数增加步长</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//; 		</DEF>
//PIDSPEED
#define FREQ_SEG_MAX 13
#define SPEED_PI_KP                      (0.195000)                       /* the Kp of speed PI controller 0.195*/
#define SPEED_PI_KI                      (0.002000)                       /* the Ki of speed PI controller 0.002*/
#define SPEED_KP_INC                    (0.001)						/* the Kp of speed PI inc */
#define SPEED_KI_INC                    (0.001)						/* the Ki of speed PI dec */

//// <LABEL>角度补偿<CLASSID>65</CLASSID></LABEL>
//// 		<DEF>ANGLECOMP_F1
//// 					<DESP>角度补偿频率1（归一化）</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>ANGLECOMP_F2
//// 					<DESP>角度补偿频率2（归一化）</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
////    </DEF>
//// 		<DEF>ANGLECOMP_C1
//// 					<DESP>角度补偿系数1</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>ANGLECOMP_C2
//// 					<DESP>角度补偿系数2</DESP><VAL>FLOAT:0~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//angle comp
#define ANGLECOMP_F1                     (0.600000)                       /* the freq of comp low */
#define ANGLECOMP_F2                     (0.800000)                       /* the freq of comp high */
#define ANGLECOMP_C1                     (0.000000)                       /* the ratio of comp low speed -0.1*/ 
#define ANGLECOMP_C2                     (0.000000)                       /* the ratio of comp high speed -0.122*/

//// <LABEL>电压环控制方式<CLASSID>65</CLASSID></LABEL>
//// 		<DEF>VOLTAGE_MODE
//// 					<DESP>电压环控制方式</DESP><SEL>VOLTAGE_UMO:根据电机模型计算电压</SEL><SEL>VOLTAGE_PID:PID调整直接输出电压</SEL>
//// 		</DEF>
//voltage control mode 
#define VOLTAGE_UMO	                    0
#define VOLTAGE_PID	                    1
#define VOLTAGE_MODE                     VOLTAGE_PID                      

//// <LABEL>单电阻采样时间<CLASSID>0x100</CLASSID></LABEL>
//      <DEF>SYS_CLK_M1<CLASSID>0x65</CLASSID>
// 					<DESP>系统频率(MHz)</DESP><VAL>INT:24~120</VAL>
// 		  </DEF>
//; 		<DEF>SS_PWM_NS<CLASSID>0x65</CLASSID>
//; 					<DESP>MOS PWM时间(nS)</DESP><VAL>INT:0~50000</VAL><FIXED>($/(SYS_CLK_M1))</FIXED>
//; 		</DEF>
//// 		<DEF>SS_TURNONTIME<CLASSID>0x65</CLASSID>
//// 					<DESP>MOS开通时间(nS)</DESP><VAL>INT:0~50000</VAL>
//// 		</DEF>
//// 		<DEF>SS_TURNOFFTIME<CLASSID>0x65</CLASSID>
//// 					<DESP>MOS关断时间(nS)</DESP><VAL>INT:0~50000</VAL>
//// 		</DEF>
//// 		<DEF>SS_STABLETIME<CLASSID>0x65</CLASSID>
//// 					<DESP>电流稳定时间(nS)</DESP><VAL>INT:0~50000</VAL>
//// 		</DEF>
//single sensor
#define SYS_CLK_M1                      (SYS_CLK/1000000)
#define SS_PWM_NS                       (1000/(SYS_CLK_M1))		//20ns 
#define SS_TURNONTIME                    800                              //800ns HighSide TurnOn > 750ns spec
#define SS_TURNOFFTIME                   500                              //800ns LowSide TurnOff > 750ns spec
#define SS_STABLETIME                    2200                             //2.2us

#define SS_RISEPWM                      (SS_TURNONTIME/SS_PWM_NS)			            //change to PWM count
#define SS_FALLPWM                      (SS_TURNOFFTIME/SS_PWM_NS)
#define SS_STABLEPWM                    (SS_STABLETIME/SS_PWM_NS)		


//// <LABEL>ADC配置<CLASSID>65</CLASSID></LABEL>		
//// 		<DEF>SS_ADCSAMPLECLOCK
//// 					<DESP>AD采样时钟数</DESP><INFO>2 IU channel</INFO><VAL>INT:0~100</VAL>
//// 		</DEF>
//// 		<DEF>SS_ADCCLOCK
//// 					<DESP>AD时钟分频系数</DESP><VAL>INT:0~100</VAL>
//// 		</DEF>
//// 		<DEF>ADCMAX
//// 					<DESP>ADC转换最大值(12位0xFFF)</DESP><VAL>INT:0~0xFFF</VAL>
//// 		</DEF>
//// 		<DEF>ADCMIN
//// 					<DESP>ADC转换最小值</DESP><VAL>INT:0~0xFFFF</VAL>
//// 		</DEF>
//// 		<DEF>MT_MAXVOL
//// 					<DESP>AD最大采样电压（5V）</DESP><VAL>FLOAT:0~5</VAL>
//// 		</DEF>		

#define SS_ADCSAMPLECLOCK                20                               //2 IU channel
#define SS_ADCCLOCK                      21                               //12M
#define SS_SAMPLEPWM                    ((SYS_CLK_M1)*SS_ADCSAMPLECLOCK/SS_ADCCLOCK)
	
#define SS_T_MIN1                       (SS_RISEPWM+SS_STABLEPWM+SS_SAMPLEPWM)		 //without stable
#define SS_T_MIN2                       (SS_FALLPWM+SS_STABLEPWM+SS_SAMPLEPWM)		 //without stable
#define SS_T_MIN2HALF                   (SS_T_MIN2)


//adc sample
#define ADCMAX                           0xFFF                            
#define ADCMIN                           0x0                              
#define MT_MAXVOL                        5.000000                         /*5V*/

//// <LABEL>电流采样配置<CLASSID>0x65</CLASSID></LABEL>		
//// 		<DEF>CURRENT_SAMPLE<CLASSID>0x0</CLASSID>
//// 					<DESP>采样方式</DESP><SEL>SINGLE_SENSOR:单电阻</SEL><SEL>DWBRIDGE_SENSOR:双电阻</SEL><SEL>PHASE_SENSOR:三电阻</SEL>
//// 		</DEF>
//// 		<DEF>SAMPLE_U
//// 					<DESP>U相电阻</DESP><SEL>0:无</SEL><SEL>1:使用</SEL>
//// 		</DEF>
//// 		<DEF>SAMPLE_V
//// 					<DESP>V相电阻</DESP><SEL>0:无</SEL><SEL>1:使用</SEL>
//// 		</DEF>
//// 		<DEF>SAMPLE_W
//// 					<DESP>W相电阻</DESP><SEL>0:无</SEL><SEL>1:使用</SEL>
//// 		</DEF>
#define SINGLE_SENSOR   0
#define DWBRIDGE_SENSOR 1
#define PHASE_SENSOR    2

#define CURRENT_SAMPLE                   SINGLE_SENSOR                   

#if CURRENT_SAMPLE  !=  SINGLE_SENSOR
#define SAMPLE_U                         0                                
#define SAMPLE_V                         1                                
#define SAMPLE_W                         1                                
#endif


//// <LABEL>电机电流采样<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>MT_IOFFSET
//// 					<DESP>电机电流采样偏置</DESP><VAL>FLOAT:0~1</VAL><FIXED>(ADCMAX*$)</FIXED>
//// 		</DEF>
//// 		<DEF>MT_IRES
//// 					<DESP>采样电阻（毫欧）</DESP><VAL>FLOAT:0~3000</VAL>
//// 		</DEF>
//// 		<DEF>MT_IAMP
//// 					<DESP>放大倍数</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//; 		<DEF>MT_ISCALE
//; 					<DESP>电机电流缩放</DESP><VAL>INT:0~3000</VAL><FIXED>($*MT_MAXVOL/MT_IAMP/MT_IRES)</FIXED>
//; 		</DEF>
//motor current
#define MT_IOFFSET                       (ADCMAX*0.090900)                
#define MT_IRES                          5.000000                         
#define MT_IAMP                          9.090000                         /*amp 1.67 times*/
#define MT_ISCALE											  (1000*MT_MAXVOL/MT_IAMP/MT_IRES)	 /*V/amp/res*/

//// <LABEL>直流电压采样<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>MT_VDCOFFSET
//// 					<DESP>直流电压采样偏置</DESP><VAL>FLOAT:0~3000</VAL>
//// 		</DEF>
//// 		<DEF>MT_VDCAMP
//// 					<DESP>直流电压采样放大倍数</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//vdc
#define MT_VDCOFFSET                     0.000000                         
#define MT_VDCAMP                        0.062500                         /*0.01*/
#define MT_VDCSCALE											(MT_MAXVOL/MT_VDCAMP)						   /*V/amp*/

//// <LABEL>交流电压采样<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>MT_VACOFFSET
//// 					<DESP>交流电压采样偏置</DESP><VAL>FLOAT:0~1</VAL><FIXED>(ADCMAX*$)</FIXED>
//// 		</DEF>
//// 		<DEF>MT_VACAMP
//// 					<DESP>交流电压采样放大倍数</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//vac
#define MT_VACOFFSET                     (ADCMAX*0.500000)                
#define MT_VACAMP                        5.000000                         /*amp 5times*/
#define MT_VACSCALE											(MT_MAXVOL/MT_IAMP)						     /*V/amp*/

//// <LABEL>交流电流采样<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>MT_IACOFFSET
//// 					<DESP>交流电流采样偏置</DESP><VAL>FLOAT:0~1</VAL><FIXED>(ADCMAX*$)</FIXED>
//// 		</DEF>
//// 		<DEF>MT_IACRES
//// 					<DESP>交流电流采样电阻（毫欧）</DESP><VAL>FLOAT:0~100</VAL>
////  	</DEF>
//// 		<DEF>MT_IACAMP
//// 					<DESP>交流电流采样放大倍数</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//iac 
#define MT_IACOFFSET                     (ADCMAX*0.500000)                
#define MT_IACRES                        10.000000                        /*10m ou*/
#define MT_IACAMP                        5.000000                         /*amp 5times*/
#define MT_IACSCALE											(1000*MT_MAXVOL/MT_IACAMP/MT_IACRES)	/*V/amp*/

//// <LABEL>观测器参数<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>PLLKP
//// 					<DESP>PLL观测器比例系数</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//// 		<DEF>PLLKI
//// 					<DESP>PLL观测器积分系数</DESP><VAL>FLOAT:0~1</VAL>
//// 		</DEF>
//// 		<DEF>MAX_SPEED
//// 					<DESP>电频率上限（归一化到额定频率）</DESP>
//// 					<VAL>FLOAT:0~3000</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>MIN_SPEED
//// 					<DESP>电频率下限（归一化到额定频率）</DESP>
//// 					<VAL>FLOAT:0~100</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>START_FREQ
//// 					<DESP>起始运行频率（归一化到额定频率）</DESP><VAL>FLOAT:0~100</VAL><FIXED>($)</FIXED>
//// 		</DEF>
/*smo relative */
#define PLLKP                            0.200000                         
#define PLLKI                            0.002000                         

/*run relative*/
#define MAX_SPEED                        (1.990000)                       /*Max speed ,scale to motor frequence*/
#define MIN_SPEED                        (0.010000)                       /*Min speed ,scale to motor frequence*/
#define START_FREQ                       (0.150000)                       

//// <LABEL>电机参数<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>M_TYPE
//// 					<DESP>电机类型</DESP><INFO>永磁电机永磁体的固定方法</INFO><SEL>0:表贴式</SEL><SEL>1:内嵌式</SEL>
//// 		</DEF>		
//// 		<DEF>M_PF
//// 					<DESP>极对数</DESP><VAL>INT:1~20</VAL>
//// 		</DEF>
//// 		<DEF>M_RS
//// 					<DESP>相电阻（欧姆）</DESP><VAL>FLOAT:0.00001~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_KE
//// 					<DESP>反电势常数（Vp/Hz）</DESP><VAL>FLOAT:0.0001~100</VAL><FIXED>($)</FIXED>
//// 		</DEF>		
//// 		<DEF>M_LD
//// 					<DESP>D轴电感(H)</DESP><VAL>FLOAT:0.000001~5</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_LD_BH_I
//// 					<DESP>D轴电感随ID变化阈值</DESP><INFO>Ld change with current</INFO><VAL>FLOAT:0.01~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_LD_BH_KU
//// 					<DESP>D轴电感电流变化比例系数</DESP><VAL>FLOAT:0.0001~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_LD_BH_KD
//// 					<DESP>D轴电感电流变化下限</DESP><VAL>FLOAT:0.001~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>		
//// 		<DEF>M_LQ
//// 					<DESP>Q轴电感(H)</DESP><VAL>FLOAT:0.000001~5</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_LQ_BH_I
//// 					<DESP>Q轴电感随IQ变化阈值</DESP><INFO>Lq change with current</INFO><VAL>FLOAT:0.01~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_LQ_BH_KU
//// 					<DESP>Q轴电感IQ变化比例系数</DESP><VAL>FLOAT:0.0001~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_LQ_BH_KD
//// 					<DESP>Q轴电感IQ变化下限</DESP><VAL>FLOAT:0.0001~500</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//; 		<DEF>M_INERTIA
//; 					<DESP>转动惯量</DESP><VAL>FLOAT:0.1~1000</VAL><FIXED>($)</FIXED>
//; 		</DEF>
//// 		
//// 		<DEF>M_VOLTAGE
//// 					<DESP>电机额定电压（V）</DESP><VAL>INT:1~310</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>M_CURRENT
//// 					<DESP>电机额定电流（A）</DESP><VAL>INT:1~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>FAN_SPEED
//// 					<DESP>电机额定转速（RPM）</DESP><VAL>INT:1~200000</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//motor parameter
// #define M_TYPE                          1
// #define M_PF                            3
// #define M_RS		                        (55)
// #define M_KE                            (0.15)
// #define M_LD		                        (0.105)
// #define M_LD_BH_I                       (10.32)							/*Ld change with current*/		
// #define M_LD_BH_KU                      (0.0043)
// #define M_LD_BH_KD                      (0.037)
// #define M_LQ		                        (0.108)							/*Lq change with current*/
// #define M_LQ_BH_I                       (6.7)
// #define M_LQ_BH_KU                      (0.0051)
// #define M_LQ_BH_KD                      (0.0442)
// #define M_INERTIA                       (0.3)
//mdllj
#define M_TYPE                           1                                
#define M_PF                             2                                
#define M_RS                             (0.900000)                       
#define M_KE                             (0.250000)                       
#define M_LD                             (0.004600)                       
#define M_LD_BH_I                        (10.320000)                      /*Ld change with current*/		
#define M_LD_BH_KU                       (0.004300)                       
#define M_LD_BH_KD                       (0.037000)                       
#define M_LQ                             (0.006400)                       /*Lq change with current*/
#define M_LQ_BH_I                        (6.700000)                       
#define M_LQ_BH_KU                       (0.005100)                       
#define M_LQ_BH_KD                       (0.044200)                       
#define M_INERTIA                       (0.3)
//ebike
// #define M_TYPE                           1                                
// #define M_PF                             10                                
// #define M_RS                             (0.500000)                      
// #define M_KE                             (0.050000)                       
// #define M_LD                             (0.0004175000)                       
// #define M_LD_BH_I                        (100.320000)                      /*Ld change with current*/		
// #define M_LD_BH_KU                       (0.004300)                       
// #define M_LD_BH_KD                       (0.037000)                       
// #define M_LQ                             (0.0004188000)                       /*Lq change with current*/
// #define M_LQ_BH_I                        (60.700000)                       
// #define M_LQ_BH_KU                       (0.005100)                       
// #define M_LQ_BH_KD                       (0.044200)                       
// #define M_INERTIA                       (0.3)

//#define M_TYPE                          1
//#define M_PF                            3
//#define M_RS		                        (0.2)
//#define M_KE                            (0.05)
//#define M_LD		                        (0.000805)
//#define M_LD_BH_I                       (100.32)							/*Ld change with current*/		
//#define M_LD_BH_KU                      (0.0043)
//#define M_LD_BH_KD                      (0.037)
//#define M_LQ		                        (0.00108)							/*Lq change with current*/
//#define M_LQ_BH_I                       (60.7)
//#define M_LQ_BH_KU                      (0.0051)
//#define M_LQ_BH_KD                      (0.0442)
//#define M_INERTIA                       (0.3)

#define M_VOLTAGE                        (24)                             
#define M_CURRENT                        (5)                              
#define FAN_SPEED                        (3000)                           
#define M_FREQ	                        (FAN_SPEED*M_PF/60)


//// <LABEL>电机参数自动识别<CLASSID>0x1</CLASSID></LABEL>                         
////     <DEF>CFG_RS_ENABLE
////          <DESP>相电阻参数自动识别</DESP><SEL>1:允许</SEL><SEL>0:禁止</SEL>
////          <INFO>Rs，单位欧姆，静态识别，此功能支持SH79系列和32位产品</INFO>
////     </DEF>
#define CFG_RS_ENABLE                    1                                
////     <DEF>CFG_LS_ENABLE
////          <DESP>D、Q轴电感参数自动识别</DESP><SEL>1:允许</SEL><SEL>0:禁止</SEL>
////          <INFO>Ld、Lq，单位H，静态识别,此功能支持SH79系列和32位产品</INFO>
////     </DEF>
#define CFG_LS_ENABLE                    1                                
////     <DEF>CFG_KE_ENABLE
////          <DESP>反电势常数参数自动识别</DESP><SEL>1:允许</SEL><SEL>0:禁止</SEL>
////          <INFO>Ke，单位Vp/Hz。此功能仅在32位产品上实现，不支持SH79系列</INFO>
////     </DEF>
#define CFG_KE_ENABLE                    1                                
////     <DEF>CFG_ONLINE_ENABLE
////          <DESP>动态电机参数自动识别</DESP><SEL>1:允许</SEL><SEL>0:禁止</SEL>
////          <INFO>此版本仅支持相电阻Rs和反电势常数Ke的动态识别，此功能仅在32位产品上实现，不支持SH79系列</INFO>
////     </DEF>
#define CFG_ONLINE_ENABLE                1                                
////     <DEF>MPI_STORE_TO_EEPROM
////          <DESP>电机参数识别结果存储到内部EEPROM</DESP><SEL>1:存储</SEL><SEL>0:不存储</SEL>
////          <INFO> 按顺序存储识别结果标志和识别结果数据，存储地址为E2PROM区最后一个SECTOR，不同产品地址不同</INFO>
////     </DEF>
#define MPI_STORE_TO_EEPROM              1                                
//// 		<DEF>MT_IRES_DW3_SHUNT <INFO>用于Rs结果校准，不用于电流采样，需要和真实值设置一致，没有就填0</INFO>
//// 					<DESP>下桥shunt电阻（毫欧）</DESP><VAL>FLOAT:0~3000</VAL>
//// 		</DEF>
//// 		<DEF>MT_IRES_BUS_SHUNT <INFO>用于Rs结果校准，不用于电流采样，需要和真实值设置一致，没有就填0</INFO>
//// 					<DESP>母线shunt电阻（毫欧）</DESP><VAL>FLOAT:0~3000</VAL>
//// 		</DEF>
#define MT_IRES_DW3_SHUNT                100.000000                       /* m ou*/
#define MT_IRES_BUS_SHUNT                5.000000                         
////     <DEF>M_RS_SRC
////          <DESP>Rs参数来源选择</DESP><SEL>0:来自用户设定值“电机参数”</SEL><SEL>1:来自内部EEPROM存储值</SEL><SEL>2:来自前一次自动识别结果(存放RAM，不断电)</SEL>
////          <INFO> 用户设定值为CFGAPP中“电机参数”设定</INFO>
////     </DEF>
#define M_RS_SRC                         2                                
////     <DEF>M_LD_SRC
////          <DESP>Ld参数来源选择</DESP><SEL>0:来自用户设定值“电机参数”</SEL><SEL>1:来自内部EEPROM存储值</SEL><SEL>2:来自前一次自动识别结果(存放RAM，不断电)</SEL>
////          <INFO> 用户设定值为CFGAPP中“电机参数”设定</INFO>
////     </DEF>
#define M_LD_SRC                         2                                
////     <DEF>M_LQ_SRC
////          <DESP>Lq参数来源选择</DESP><SEL>0:来自用户设定值“电机参数”</SEL><SEL>1:来自内部EEPROM存储值</SEL><SEL>2:来自前一次自动识别结果(存放RAM，不断电)</SEL>
////          <INFO> 用户设定值为CFGAPP中“电机参数”设定</INFO>
////     </DEF>
#define M_LQ_SRC                         2                                
////     <DEF>M_KE_SRC
////          <DESP>Ke参数来源选择</DESP><SEL>0:来自用户设定值“电机参数”</SEL><SEL>1:来自内部EEPROM存储值</SEL><SEL>2:来自前一次自动识别结果(存放RAM，不断电)</SEL>
////          <INFO> 用户设定值为CFGAPP中“电机参数”设定</INFO>
////     </DEF>
#define M_KE_SRC                         2                                

#if CHIPCLASS == CHIPCLASS_S8051
#define MPI_RS_ENABLE		CFG_RS_ENABLE
#define MPI_LS_ENABLE		CFG_LS_ENABLE
#define MPI_KE_ENABLE				0			// SH79系列暂不支持Ke识别
#define MPI_ONLINE_ENABLE		0			// SH79系列暂不支持Online识别
#else
#define MPI_RS_ENABLE		CFG_RS_ENABLE
#define MPI_LS_ENABLE		CFG_LS_ENABLE
#define MPI_KE_ENABLE		CFG_KE_ENABLE
#define MPI_ONLINE_ENABLE		CFG_ONLINE_ENABLE
#endif

#ifndef CFG_MPI_ENABLE
#define CFG_MPI_ENABLE    ( MPI_RS_ENABLE || MPI_LS_ENABLE || MPI_KE_ENABLE || MPI_ONLINE_ENABLE)
#endif



#if CFG_MPI_ENABLE
#if (CHIPCLASS == CHIPCLASS_S8051)
void    InitSysReg(void);
#else
void 	MCM_InitCfg(void);
void ADC_InitCfg(void);	
#endif
#endif




//// <LABEL>低通滤波系数</LABEL>
//// 		<DEF>IDQ_LPF_K
//// 					<DESP>DQ电流滤波系数</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>VDQ_LPF_K
//// 					<DESP>DQ电压滤波系数</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>VDC_LPF_K
//// 					<DESP>DC电压滤波系数</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>FREQ_EST_LPF_K
//// 					<DESP>频率观测值滤波系数</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>POWER_LPF_K
//// 					<DESP>输出功率滤波系数</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>IAC_LPF_K
//// 					<DESP>输入交流电流滤波系数</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>


//filter coef
#define IDQ_LPF_K                        (0.002000)                       /* the ratio of id/iq LPF */
#define VDQ_LPF_K                        (0.020000)                       /* the ratio of vdq LPF */
#define VDC_LPF_K                        (0.050000)                       /* the ratio of vdc LPF */
#define FREQ_EST_LPF_K                   (0.125000)                       /* the ratio of speed estimation  LPF */
#define POWER_LPF_K                      (0.010000)                       /* the ratio of compressor power LPF */
#define IAC_LPF_K                        (0.010000)                       /* the ratio of compressor power LPF */         

//// <LABEL>保护点<CLASSID>0x4000</CLASSID></LABEL>
//// 		<DEF>CM_OVER_CURRENT
//// 					<DESP>相电流过流保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_BUS_OVER_VOLTAGE
//// 					<DESP>交流电压过压保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_BUS_UNDER_VOLTAGE
//// 					<DESP>交流电压欠压保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_BUS_OVER_CURRENT
//// 					<DESP>交流电流过流保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		
//// 		<DEF>AC_BUS_STOP_VOLTAGE
//// 					<DESP>交流电压断电保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		
//// 		<DEF>DC_BUS_OVER_VOLTAGE
//// 					<DESP>直流电压过压保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		
//// 		<DEF>DC_BUS_UNDER_VOLTAGE
//// 					<DESP>直流电压欠压保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>SPEED_ERR_MAX
//// 					<DESP>速度控制误差保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>
//// 		<DEF>EST_SPEED_ERR_MIN
//// 					<DESP>速度控制下限保护（归一化）</DESP><VAL>FLOAT:0~20</VAL><FIXED>($)</FIXED>
//// 		</DEF>

//error control
#define CM_OVER_CURRENT                  (1.990000)                       /* compressor motor over current : A*/
#define AC_BUS_OVER_VOLTAGE              (1.500000)                       /* AC bus overvoltage: V */
#define AC_BUS_UNDER_VOLTAGE             (0.500000)                       /* AC bus undervoltage: V */ 
#define AC_BUS_OVER_CURRENT              (1.200000)                       /* AC bus overcurrent: A */
#define AC_BUS_STOP_VOLTAGE              (0.050000)                       /* AC bus 0 voltage: V */
#define DC_BUS_OVER_VOLTAGE              (1.500000)                       /* DC bus overvoltage: V */				   
#define DC_BUS_UNDER_VOLTAGE             (0.150000)                       /* DC bus undervoltage: V */
#define SPEED_ERR_MAX                    (0.250000)                       /* control speed error  */
#define EST_SPEED_ERR_MIN                (0.030000)                       /* estimation speed error  */


//// 		<LABEL>保护时间<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>CM_OC_DETECT_TIME
//// 					<DESP>相电流过流保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_OV_DETECT_TIME
//// 					<DESP>交流过压保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_UV_DETECT_TIME
//// 					<DESP>交流欠压保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_OC_DETECT_TIME
//// 					<DESP>交流过流保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>AC_STOP_DETECT_TIME
//// 					<DESP>交流断电保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>DC_OV_DETECT_TIME
//// 					<DESP>直流过压保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>DC_UV_DETECT_TIME
//// 					<DESP>直流欠压保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>SPEED_ERR_DETECT_TIME
//// 					<DESP>速度误差保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>EST_SPEED_ERR_DETECT_TIME
//// 					<DESP>速度下限保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>IQ_0_ERR_DETECT_TIME
//// 					<DESP>IQ为0保护时间（ms）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>ERR_DETECT_MLP_TIME
//// 					<DESP>保护主程序计数（次）</DESP><VAL>INT:0~10000</VAL><FIXED>($/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
//// 		<DEF>ERR_RECOVER_TIME
//// 					<DESP>故障恢复时间（s）</DESP><VAL>INT:0~10000</VAL><FIXED>((uint32)$*60*1000/MAINTIMER_BASE)</FIXED>
//// 		</DEF>
#define CM_OC_DETECT_TIME                (10/MAINTIMER_BASE)              /* compressor overcurrent detection time: ms */
#define AC_OV_DETECT_TIME                (0/MAINTIMER_BASE)               /* AC over voltage detection time: ms */
#define AC_UV_DETECT_TIME                (0/MAINTIMER_BASE)               /* AC under voltage detection time: ms*/
#define AC_OC_DETECT_TIME                (0/MAINTIMER_BASE)               /* AC over current detection time: ms */
#define AC_STOP_DETECT_TIME              (0/MAINTIMER_BASE)               /* AC voltage input 0 detection time: ms */
#define DC_OV_DETECT_TIME                (10/MAINTIMER_BASE)              /* DC over voltage detection time: ms */
#define DC_UV_DETECT_TIME                (0/MAINTIMER_BASE)               /* DC under voltage detection time: ms */
#define SPEED_ERR_DETECT_TIME            (1000/MAINTIMER_BASE)            /* Detection time for speed error: ms */
#define EST_SPEED_ERR_DETECT_TIME        (1000/MAINTIMER_BASE)            /* detection time for estimation speed error: ms */
#define IQ_0_ERR_DETECT_TIME             (1000/MAINTIMER_BASE)            /* detection time for estimation speed error: ms */
#define ERR_DETECT_MLP_TIME              (10/MAINTIMER_BASE)              /* Error detection times in main loop */
#define ERR_RECOVER_TIME                 ((uint32)3*60*1000/MAINTIMER_BASE) /* Error recover times in main loop */

//// <LABEL>缺相保护<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>PHASELACK_COUNT_N
//// 					<DESP>缺相保护滤波</DESP><VAL>INT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>PHASELACK_TIME
//// 					<DESP>缺相保护时间（ms）</DESP><VAL>INT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>PHASELACK_DIFF
//// 					<DESP>缺相保护电流误差值</DESP><VAL>INT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>PHASELACK_ERROR_COUNT
//// 					<DESP>缺相保护计数（次）</DESP><INFO>max/min大于2</INFO><VAL>INT:0~255</VAL>
////    </DEF>
//motor phase lack protect
#define PHASELACK_COUNT_N                5                                
#define PHASELACK_TIME                   32                               //2^5
#define PHASELACK_DIFF                   2                                //max/min
#define PHASELACK_ERROR_COUNT            0                                //max/min > 2,count filter

//// <LABEL>硬件保护<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>FLT_EN
//// 					<DESP>硬件过流保护使能</DESP><SEL>0:禁止</SEL><SEL>1:允许</SEL>
//// 		</DEF>	
//// <LABEL>停机方式<CLASSID>0x2000</CLASSID></LABEL>
//// 		<DEF>STOP_MODE
//// 				<DESP>停机方式</DESP><SEL>STOP_FREE:自由停止</SEL><SEL>STOP_DEC:减速停机</SEL><SEL>STOP_BREAK:制动停机</SEL>
//// 		</DEF>
////    <LABEL>加减速时间</LABEL>
//// 		<DEF>ADD_TIMER
//// 					<DESP>加速时间（秒/额定）</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//// 		<DEF>DEC_TIMER
//// 					<DESP>减速时间（秒/额定）</DESP><VAL>FLOAT:0~100</VAL>
//// 		</DEF>
//// 		<DEF>STOP_FREQ
//// 					<DESP>停机频率（归一化）</DESP><INFO>仅适用于逐步停止模式</INFO><VAL>INT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>LOWSPEED_THRESHOLD
//// 					<DESP>过载保护升频时下限频率（归一化）</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//;     <LABEL>制动方式</LABEL>
//; 		<DEF>STOP_BREAKFREQ
//; 					<DESP>停机制动频率（归一化）</DESP><INFO>for break stop & break DC and DNPWM</INFO><VAL>INT:0~1000</VAL>
//; 		</DEF>
//; 		<DEF>STOP_BREAKMODE
//; 					<DESP>制动方式</DESP><SEL>BREAK_DNBRIDGE:三相下桥全开制动</SEL><SEL>BREAK_DC:直流电压制动</SEL><SEL>BREAK_ID:ID控制方式制动</SEL>
//; 		</DEF>
//Flt protect
#define FLT_EN                           1                                

#define STOP_FREE	                      0
#define STOP_DEC	                      1
#define STOP_BREAK	                    2
#define STOP_MODE                        STOP_FREE                        
#define ADD_TIMER                        0.500000                         /*ADD elec freq 10:  1Hz/s*/
#define DEC_TIMER                        0.500000                         /*DEC elec freq 10:  1Hz/s*/
#define STOP_FREQ                        5                                /*for dec stop*/
#define LOWSPEED_THRESHOLD               0.150000                         

#define STOP_BREAKFREQ                  10														      /*for break stop & break DC and DNPWM*/
#define BREAK_DNBRIDGE	                0														        /*breakmode dn pwm open*/
#define BREAK_DC	                      1														        /*breakmode dc voltage*/
#define BREAK_ID				                2														        /*breakmode field control DC voltage control*/
#define STOP_BREAKMODE                  BREAK_DNBRIDGE

//// <LABEL>弱磁<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>FLUXWEAKENABLE
//// 					<DESP>弱磁使能</DESP><SEL>0:禁止</SEL><SEL>1:允许</SEL>
//// 		</DEF>
//// 		<DEF>FLUXWK_MOD
//// 					<DESP>弱磁启动调节度（%）</DESP><VAL>FLOAT:0~1000</VAL><DEFAULT>0.92</DEFAULT>
//// 		</DEF>
//// 		<DEF>FW_KP
//// 					<DESP>弱磁调节比例系数</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>FW_KI
//// 					<DESP>弱磁调节积分系数</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>FW_IDMAX
//// 					<DESP>弱磁最大ID控制（归一化）</DESP><VAL>FLOAT:-1000~1000</VAL>
//// 		</DEF>
//flux weakening
#define FLUXWEAKENABLE                   0                                
#define FLUXWK_MOD                       0.920000                         
#define FW_KP                            0.005000                         
#define FW_KI                            0.000200                         
#define FW_IDMAX                         -0.200000                        

//// <LABEL>最优电流控制MTPA<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>MTPAENABLE
//// 					<DESP>MTPA使能</DESP><SEL>0:禁止</SEL><SEL>1:预设法</SEL><SEL>2:计算法</SEL>
//// 		</DEF>
//// 		<DEF>MTPA_COEF
//// 					<DESP>MTPA比例系数</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>MTPA_IDMAX
//// 					<DESP>MTPA最大ID控制（归一化）</DESP><VAL>FLOAT:-1000~1000</VAL>
//// 		</DEF>
//MTPA
#define MTPAENABLE                       0                                
#define MTPA_COEF                        0.200000                         
#define MTPA_IDMAX                       -0.200000                        

//// <LABEL>过载保护<CLASSID>0x65</CLASSID></LABEL>
//// 		<DEF>OL_VOL
//// 					<DESP>过载降频调节度（%）</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>OL_MINFREQ
//// 					<DESP>过载保护降频时最小频率（归一化）</DESP><VAL>FLOAT:0~1000</VAL>                                                                                                                                                                                     
//// 		</DEF>
//over load protect
#define OL_VOL                           0.960000                         
#define OL_MINFREQ                       0.200000                         
//// <LABEL>Id和弱磁控制启动频率<CLASSID>0x65</CLASSID></LABEL>		
//// 		<DEF>IDCTRL_FREQ
//// 					<DESP>ID最优电流控制起始频率（归一化）</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//// 		<DEF>IDQKP_FREQ
//// 					<DESP>电流比例系数调整起始频率（归一化）</DESP><VAL>FLOAT:0~1000</VAL>
//// 		</DEF>
//Id control fw control start freq
#define IDCTRL_FREQ                      0.300000                         
#define IDQKP_FREQ                       0.500000                         


//// <LABEL>ADC通道选择<CLASSID>0x9A</CLASSID></LABEL>		
//// 		<DEF>ch_ISPeakADC
//// 			<DESP>电流峰值</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_ISAvgADC
//// 			<DESP>电流平均值</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_VBATADC
//// 			<DESP>电压</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_HandleBarSPADC
//// 			<DESP>电位器</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_TemperMos
//// 			<DESP>温度</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_EMHAADC
//// 			<DESP>A相反电动势</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_EMHBADC
//// 			<DESP>B相反电动势</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_EMHCADC
//// 			<DESP>C相反电动势</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
//// 		<DEF>ch_EMHSUMADC
//// 			<DESP>反动势和</DESP>
////            <SEL>(0):AN0</SEL><SEL>(1):AN1</SEL><SEL>(2):AN2</SEL><SEL>(3):AN3</SEL>
//// 			<SEL>(4):AN4</SEL><SEL>(5):AN5</SEL><SEL>(6):AN6</SEL><SEL>(7):AN7</SEL><SEL>(8):AN8</SEL>
//// 			<SEL>(9):AN9</SEL><SEL>(10):VBG</SEL><SEL>(11):OP1</SEL><SEL>(12):OP2</SEL>
//// 		</DEF>
#define ch_ISPeakADC                     (11)                             // op1 电流 峰值
#define ch_ISAvgADC                      (6)                              // an6 电流 平均值

#define ch_VBATADC                       (5)                              // an5 电压
#define ch_HandleBarSPADC                (4)                              // an4 电位器

//#define ch_VSPSPADC		(AdcCh3)		// an3 模拟输入
#define ch_TemperMos                     (9)                              // AN9 温度 mos

#define ch_EMHAADC                       (0)                              // C2P0 an0
#define ch_EMHBADC                       (1)                              // C2P1 an1
#define ch_EMHCADC                       (2)                              // C2P2 an2
#define ch_EMHSUMADC                     (8)                              // C2N an8	


//// <LABEL>无感方波启动参数<CLASSID>0x18</CLASSID></LABEL>		
//// 		<DEF>Def_Max_StopCount
//// 			<DESP>最大停止计数值</DESP><VAL>INT:1~84</VAL><FIXED>(uint16)(($*84000ul)/256)</FIXED>
//// 		</DEF>
//@@ 		<DEF>Def_StopCount
//@@ 			<DESP>停止计数值</DESP><VAL>INT:1~84</VAL><FIXED>(uint16)(($*84000ul)/256)</FIXED>
//@@ 		</DEF>
//// 		<DEF>Def_StartCount
//// 			<DESP>启动计数值</DESP><VAL>INT:1~84</VAL><FIXED>(uint16)(($*84000ul)/256)</FIXED>
//// 		</DEF>
//@@ 		<DEF>Def_MaxCount
//@@ 			<DESP>最大计数值</DESP><VAL>INT:1~84</VAL><FIXED>(uint16)(($*84000ul)/256)</FIXED>
//@@ 		</DEF>
//@@ 		<DEF>Def_MAX_CmpCount
//@@ 			<DESP>最大比较计数值</DESP><VAL>INT:1~84</VAL><FIXED>(uint16)(($*84000ul)/256)</FIXED>
//@@ 		</DEF>

// 无感启动参数 256/84
#define Def_Max_StopCount                (uint16)((80*84000ul)/256)       /* 80ms max 199ms/6 =33ms*/
//#define Def_StopCount       (uint16)((30*84000ul)/256)          /* 30ms max 199ms/6 =33ms*/

#define Def_StartCount                   (uint16)((10*84000ul)/256)       /* 10ms */
//#define Def_MaxCount        (uint16)((20*84000ul)/256)          /* 20ms */
//#define Def_MAX_CmpCount    (uint16)((50*84000ul)/256)          /*  5ms */


#if (SINO_SQR_ALGORITHM_USED==1)

//////////////////////////////////////////////////////////////////////////
//  中颖方波配置
//////////////////////////////////////////////////////////////////////////
//// <LABEL>PWM设置<CLASSID>0x80</CLASSID></LABEL>
//// 		<DEF>MCMSCRN_SELECT
//// 			<DESP>CMP 比较模式</DESP><SEL>0:连续模式</SEL><SEL>1:PWM Duty同步模式</SEL>
//// 		</DEF>
//@ 		<DEF>PWM_1US
//@ 			<DESP>1us PWM</DESP><VAL>FLOAT:0.0~200.0</VAL>
//@ 		</DEF>
//// 		<DEF>PWMClk_Division
//// 			<DESP>PWM时钟分频</DESP><VAL>FLOAT:1.0~128.0</VAL>
////            <INFO>PWM_1US = SYS_CLK/PWMClk_Division</INFO>
//// 		</DEF>
//// 		<DEF>FPWMPeriod_Pulse
//// 			<DESP>插入检测脉冲周期</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)($*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_Pulse
//// 			<DESP>插入检测脉冲占空比</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)(($+0.0)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMPERIOD_STR_16
//// 			<DESP>驱动PWM周期</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)(($+0.0)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_DPulse
//// 			<DESP>驱动PWM占空比</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)(($+0.0)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_D_Normal_MAX
//// 			<DESP>定位PWM占空比最大值</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)((12.5+$+0.0)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_D_Normal_min
//// 			<DESP>定位PWM占空比最小值</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)((12.5+$+0.0)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_STR_Normal
//// 			<DESP>定位PWM占空比普通值</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)((12.5+$)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_CDADC
//// 			<DESP>AD最小PWM占空比</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)((15.0+$)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_CDl
//// 			<DESP>ADC切PWM占空比</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)(($)*84.0/1.0)</FIXED>
//// 		</DEF>
//// 		<DEF>FPWMDuty_CD2
//// 			<DESP>CMP切PWM占空比</DESP><VAL>FLOAT:1.0~200</VAL><FIXED>(signed int)(($)*84.0/1.0)</FIXED>
//// 		</DEF>
// 边沿对齐  84MHZ
#define MCMSCRN_SELECT                   0                                

#define PWMClk_Division                  1.000000                         
#define PWM_1US		84

// 插入检测脉冲
#define FPWMPeriod_Pulse                 (signed int)(60.000000*84.0/1.0) // 60
#define FPWMDuty_Pulse                   (signed int)((20.000000+0.0)*84.0/1.0) // 20

// 驱动PWM
#define FPWMPERIOD_STR_16                (signed int)((80.000000+0.0)*84.0/1.0) // 80
#define FPWMDuty_DPulse                  (signed int)((20.000000+0.0)*84.0/1.0) // 30
    
#define FPWMDuty_D_Normal_MAX            (signed int)((12.5+5.000000+0.0)*84.0/1.0) // 30
//#define FPWMDuty_D_Normal_MAX	(signed int)((12.5+3.0+0.0)*84.0/1.0)	// 30 //ROBIN 2021.6.9
    
#define FPWMDuty_D_Normal_min            (signed int)((12.5+0.000000+0.0)*84.0/1.0) // (12.5+5.0+0.0) 5 30 min

#define FPWMDuty_STR_Normal              (signed int)((12.5+0.000000)*84.0/1.0) // 10

// AD 最小 8~10us PWM
#define FPWMDuty_CDADC                   (signed int)((15.0+0.000000)*84.0/1.0) 

//  adc cmp 切换 pwm
#define FPWMDuty_CDl                     (signed int)((55.000000)*84.0/1.0) 
#define FPWMDuty_CD2                     (signed int)((35.000000)*84.0/1.0) 


//// <LABEL>电机控制Timer分频设置<CLASSID>0x80</CLASSID></LABEL>		
//// 		<DEF>CapTimer_Set
//// 			<DESP>Timer3分频 </DESP><SEL>CapTimer_256:高速电机</SEL><SEL>CapTimer_1024:低速电机</SEL>
//// 		</DEF>
#define CapTimer_256		0
#define CapTimer_1024		1
#define CapTimer_Set                     CapTimer_1024                    




//// <LABEL>电机电流参数<CLASSID>0x80</CLASSID></LABEL>		
//// 		<DEF>RSample
//// 			<DESP>采样电阻(欧姆)</DESP><VAL>FLOAT:0.0001~200</VAL>
//// 		</DEF>
//// 		<DEF>OP_K
//// 			<DESP>OP放大倍数</DESP><VAL>FLOAT:1.00~200</VAL>
//// 		</DEF>
//// 		<DEF>OP_Offset
//// 			<DESP>OP输入偏置</DESP><VAL>FLOAT:0.00~200</VAL>
//// 		</DEF>
//// 		<DEF>OP_OffMax
//// 			<DESP>OP最大偏置</DESP><VAL>FLOAT:0.00~200</VAL><FIXED>(s16)($*(OP_Offset*4096.0/5.0))</FIXED>
//// 		</DEF>
//// 		<DEF>OP_OffMin
//// 			<DESP>OP最小偏置</DESP><VAL>FLOAT:0.00~200</VAL><FIXED>(s16)($*(OP_Offset*4096.0/5.0))</FIXED>
//// 		</DEF>
//// 		<DEF>MAX_CURRENT
//// 			<DESP>最大电流</DESP><VAL>FLOAT:0.00~200</VAL><FIXED>(s16)($*(OP_K)*(RSample)*4095.0/5.0)</FIXED>
//// 		</DEF>
//// 		<DEF>ALARM_CUR1
//// 			<DESP>警报1电流</DESP><VAL>FLOAT:0.00~200</VAL><FIXED>(s16)($*(OP_K)*(RSample)*4095.0/5.0)</FIXED>
//// 		</DEF>
//// 		<DEF>ALARM_CUR2
//// 			<DESP>警报2电流</DESP><VAL>FLOAT:0.00~200</VAL><FIXED>(s16)($*(OP_K)*(RSample)*4095.0/5.0)</FIXED>
//// 		</DEF>
//// 		<DEF>ALARM_CUR3
//// 			<DESP>警报3电流</DESP><VAL>FLOAT:0.00~200</VAL><FIXED>(s16)($*(OP_K)*(RSample)*4095.0/5.0)</FIXED>
//// 		</DEF>
//// 		<DEF>ALARM_CUR1_T1
//// 			<DESP>警报1电流持续时间</DESP><VAL>FLOAT:0.00~5000</VAL><FIXED>(u16)($/20.0)</FIXED>
//// 		</DEF>
//// 		<DEF>ALARM_CUR1_T2
//// 			<DESP>警报2电流持续时间</DESP><VAL>FLOAT:0.00~5000</VAL><FIXED>(u16)($/20.0)</FIXED>
//// 		</DEF>
//// 		<DEF>ALARM_CUR1_T3
//// 			<DESP>警报3电流持续时间</DESP><VAL>FLOAT:0.00~5000</VAL><FIXED>(u16)($/20.0)</FIXED>
//// 		</DEF>

/*
 * 电流
	RS m ohm
	100K//10K - 1K
 */
#define RSample                          0.005000                         
#define OP_K                             9.090900                         

#define OP_Offset                        0.454500                         
#define OP_OffMax                        (s16)(1.500000*(OP_Offset*4096.0/5.0)) 
#define OP_OffMin                        (s16)(0.500000*(OP_Offset*4096.0/5.0)) 

#define MAX_CURRENT                      (s16)(40.000000*(OP_K)*(RSample)*4095.0/5.0) 
#define ALARM_CUR1                       (s16)(45.000000*(OP_K)*(RSample)*4095.0/5.0) 
#define ALARM_CUR2                       (s16)(35.000000*(OP_K)*(RSample)*4095.0/5.0) 
#define ALARM_CUR3                       (s16)(25.000000*(OP_K)*(RSample)*4095.0/5.0) 


#define ALARM_CUR1_T1                    (u16)(500.000000/20.0)           
#define ALARM_CUR1_T2                    (u16)(1000.000000/20.0)          
#define ALARM_CUR1_T3                    (u16)(1500.000000/20.0)          

//// <LABEL>电机电压参数<CLASSID>0x80</CLASSID></LABEL>		
//// 		<DEF>Rvu
//// 			<DESP>母线电源电压采样分压上拉电阻</DESP><VAL>FLOAT:18.0001~64</VAL>
//// 		</DEF>
//// 		<DEF>Rvd
//// 			<DESP>母线电源电压采样分压下拉电阻</DESP><VAL>FLOAT:0.00~64</VAL>
//// 		</DEF>
//// 		<DEF>Rwu
//// 			<DESP>相电压采样分压上拉电阻</DESP><VAL>FLOAT:18.00~64</VAL>
//// 		</DEF>
//// 		<DEF>Rwd
//// 			<DESP>相电压采样分压下拉电阻</DESP><VAL>FLOAT:0.00~64</VAL>
//// 		</DEF>
//// 		<DEF>BatDTVol
//// 			<DESP>最小侦测电压</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rvd))/(Rvu+Rvd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatLostVol
//// 			<DESP>最低维持系统的电压</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rvd))/(Rvu+Rvd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatUnderVol
//// 			<DESP>恢复/进入欠压</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rvd))/(Rvu+Rvd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatOverVol
//// 			<DESP>过电压保护电压</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rvd))/(Rvu+Rvd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatEbsVol
//// 			<DESP>制动最大电压</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rvd))/(Rvu+Rvd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatLimitPowerVol
//// 			<DESP>限功率电压</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rvd))/(Rvu+Rvd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatWLimitPowerVol
//// 			<DESP>限功率电压(相线)</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rwd))/(Rwu+Rwd))</FIXED>
//// 		</DEF>
//// 		<DEF>BatPhaseStdVol
//// 			<DESP>限功率电压(相线)</DESP><VAL>FLOAT:0.00~64</VAL><FIXED>(s16)(($*(4095.0/5.0)*(Rwd))/(Rwu+Rwd))</FIXED>
//// 		</DEF>
/*
 * 电压
 范围:   22V ~ 35V 
 */
// 18V
// 电源 24k_4.3k
#define Rvu                              30.000000                        
#define Rvd                              2.000000                         
// 相线部分
#define Rwu                              30.000000                        
#define Rwd                              2.000000                         

#define BatDTVol                         (s16)((0.250000*(4095.0/5.0)*(Rvd))/(Rvu+Rvd)) 

#define BatLostVol                       (s16)((21.000000*(4095.0/5.0)*(Rvd))/(Rvu+Rvd)) // 最低维持系统的电压
#define BatUnderVol                      (s16)((22.000000*(4095.0/5.0)*(Rvd))/(Rvu+Rvd)) // 恢复/进入 欠压
#define BatOverVol                       (s16)((40.000000*(4095.0/5.0)*(Rvd))/(Rvu+Rvd)) // 过电压保护 不启动
#define BatEbsVol                        (s16)((30.000000*(4095.0/5.0)*(Rvd))/(Rvu+Rvd)) // 制动最大电压
#define BatLimitPowerVol                 (s16)((23.000000*(4095.0/5.0)*(Rvd))/(Rvu+Rvd)) // 限功率 电压
#define BatWLimitPowerVol                (s16)((23.000000*(4095.0/5.0)*(Rwd))/(Rwu+Rwd)) // 限功率 电压(相线) 

#define BatPhaseStdVol                   (s16)((18.000000*(4095.0/5.0)*(Rwd))/(Rwu+Rwd)) // 标准电压(相线) 



//// <LABEL>跟踪启动调试<CLASSID>0x80</CLASSID></LABEL>		
//// 		<DEF>C_Start_MaxH
//// 			<DESP>跟踪启动中用来计算初始占空比的参数(高16位) </DESP><VAL>INT:0~65536</VAL>
////            <INFO>c_start_MaxH/L = 60度的时间 x 额定电压 x 满占空比</INFO>
//// 		</DEF>
//// 		<DEF>C_Start_MaxL
//// 			<DESP>跟踪启动中用来计算初始占空比的参数(低16位) </DESP><VAL>INT:0~65536</VAL>
////            <INFO>c_start_MaxH/L = 60度的时间 x 额定电压 x 满占空比</INFO>
//// 		</DEF>
// 60度
// 1.0ms * 14v * Cnt_4200 * duty_4200/2  1F6	7100
#define C_Start_MaxH                     0x7C1                            
#define C_Start_MaxL                     0x5C80                           


//// <LABEL>电位器范围调节<CLASSID>0x80</CLASSID></LABEL>		
//// 		<DEF>C_HandleBarAdcZero
//// 			<DESP>启动电位(V)</DESP><VAL>FLOAT:0~100</VAL><FIXED>(s16)($*4096.0/100.0)</FIXED>
//// 		</DEF>
//// 		<DEF>C_HandleBarAdcFull
//// 			<DESP>满幅电位(V) </DESP><VAL>FLOAT:0~100</VAL><FIXED>(s16)($*4096.0/100.0)</FIXED>
//// 		</DEF>
/*
电位器 范围
	调速范围 1V-4V
	开机检测到 1V以上 不启动
	4V以上设定为4V输出	
 */
#define C_HandleBarAdcZero               (s16)(1.000000*4096.0/100.0)     
#define C_HandleAdcError								 (s16)(0.1*4096.0/5.0)
#define C_HandleBarAdcFull               (s16)(4.000000*4096.0/100.0)     
// 16384.0 * n_12
#define C_HandleBarVspd_K_Q14	(s16)(((16384.0)*5.0)/(4.0-1.0))
#define C_HandleBar_MaxQ16		(s16)(16384.0)
#define C_HandleBar_MinQ16		(s16)(C_HandleBar_MaxQ16*0.001)

#endif


#endif 
