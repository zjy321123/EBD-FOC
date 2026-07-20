/* =============================================================================================
 *          Copyright(C) 1997-2022.  Sinowealth Tech. Co., Ltd.
 * =============================================================================================
 * @file        sinowealth_sdc.h
 * @brief       Sinowealth Synchronous Data Collection (SDC) function head file
 *
 * @author      robin.zhang(robin.zhang@sinowealth.com)
 * @date        2022/07/04
 * @version     V1.0
 * @note function list:                                                                      
 *              1: step 1: Assign max variable count support.(default is 8)
 *              2: step 2: Assign data buffer size 
 *              4: step 3: Assign sampling rate. According to sinowealth_sdc_updatedata call frequency 
 *              5: step 5: call function "sinowealth_sdc_init" first to initialize SCB structure
 *              6: step 6: call "sinowealth_sdc_updatedata" at PWM ISR function or other functions need sampling
 * =============================================================================================
// -------------- <<< Use Configuration Wizard in Context Menu >>> --------------
 * =============================================================================================
*/



#ifndef __SINOWEALTH_SDC_H__
#define __SINOWEALTH_SDC_H__

/* =================================
 *       CONFIGURATION             *
 * =================================
 */

/**********************
//       <e>SinoWealth SDC Support
**********************/     
#define SINOWEALTH_SDC_ENABLE 1 /* Must be a multiple of 4*/


/**********************
//       <o>Max variable count support
//             <4=> 4
//             <8=> 8
//             <12=> 12
//             <16=> 16
**********************/     
#define SINOWEALTH_SDC_CFG_CNT_MAX  8 /* Must be a multiple of 4*/

/**********************
//       <o>Max buffer size support
//             <1024=> 1K Bytes
//             <2048=> 2K Bytes
**********************/     
#define SINOWEALTH_SDC_BUFFER_SIZE  1024

/**********************
//       <o>Sampling Rate (Hz)
**********************/     
#define SINOWEALTH_SDC_SAMPLING_RATE 10000

/**********************
//       </e>
**********************/     

 /*=============================================================================================
 //--------- <<< end of configuration section >>>   -----------------------
 * =============================================================================================
 */
 
#if SINOWEALTH_SDC_ENABLE

/* =================================
 *       DEFINITIONS               *
 * =================================
 */

#define SINOWEALTH_SDC_SIG "SinoWealthSDC-0"


/* =================================
 *       STRUCTURES                *
 * =================================
 */
#pragma pack(push)
#pragma pack(4)

typedef struct{
    char           szSig[16];
    unsigned long  smp_rate;                          /*sampling rate:  Hz*/
    unsigned short buffer_max;                        /*max data buffer size: Bytes*/
    unsigned short cfg_cnt_max;                       /*max variable count*/
    unsigned long  cfg_addr[SINOWEALTH_SDC_CFG_CNT_MAX];  /*variable address list*/
    unsigned char  cfg_size[SINOWEALTH_SDC_CFG_CNT_MAX];  /*variable size list*/
    unsigned char  cfg_cnt;                           /*current variable count*/
    unsigned char  cfg_delay;                         /*sampling delay count*/
    unsigned short write_end_pos;                     /*last postion of aligned buffer: offset of buffer*/
    unsigned short write_size;                        /*size of one sampling datas: Bytes*/
    unsigned short write_pos;                         /*position of last updated data: offset of buffer*/
    unsigned char  buffer[SINOWEALTH_SDC_BUFFER_SIZE];    /* data buffer */   
}S_Sinowealth_SDC_SCB;

#pragma pack(pop)

/* =================================
 *       GLOBAL VARIABLES          *
 * =================================
 */

extern S_Sinowealth_SDC_SCB _SINOWEALTH_SDC_SCB;

/* =================================
 *       FUNCTIONS                 *
 * =================================
 */
extern void sinowealth_sdc_init(void);

extern void sinowealth_sdc_updatedata(void);
#else

#define sinowealth_sdc_init() 
#define sinowealth_sdc_updatedata()

#endif

#endif /*__SINOWEALTH_SDC_H__*/

