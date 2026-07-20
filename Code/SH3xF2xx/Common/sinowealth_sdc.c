/* =============================================================================================
 *          Copyright(C) 1997-2022.  Sinowealth Tech. Co., Ltd.
 * =============================================================================================
 * @file        sinowealth_sdc.c
 * @brief       Sinowealth Synchronous Data Collection (SDC) function source file
 *
 * @author      robin.zhang(robin.zhang@sinowealth.com)
 * @date        2022/07/04 
 * @version     V1.0
 * @note function list:                                                                      
 *              1: sinowealth_sdc_init: Initial SCB structure.
 *              2: sinowealth_sdc_updatedata: Sampling data.
 * =============================================================================================
*/

#include "sinowealth_sdc.h"
#include <string.h>

#if SINOWEALTH_SDC_ENABLE
S_Sinowealth_SDC_SCB _SINOWEALTH_SDC_SCB;
static unsigned  _sinowealth_sdc_delay;

//------------------------------------------------------------------------------
/**
 * @fn          sinowealth_sdc_init
 * @brief       initialize SDC SCB structure
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void sinowealth_sdc_init(void)
{
    memcpy(_SINOWEALTH_SDC_SCB.szSig,SINOWEALTH_SDC_SIG,16);
    _SINOWEALTH_SDC_SCB.smp_rate      = SINOWEALTH_SDC_SAMPLING_RATE;
    _SINOWEALTH_SDC_SCB.buffer_max    = SINOWEALTH_SDC_BUFFER_SIZE;
    _SINOWEALTH_SDC_SCB.cfg_cnt_max   = SINOWEALTH_SDC_CFG_CNT_MAX;
    _SINOWEALTH_SDC_SCB.cfg_cnt       = 0;
    _SINOWEALTH_SDC_SCB.cfg_delay     = 0;
    _SINOWEALTH_SDC_SCB.write_end_pos = 0;
    _SINOWEALTH_SDC_SCB.write_size    = 0;
    _SINOWEALTH_SDC_SCB.write_pos     = 0;
    _sinowealth_sdc_delay = 0;
    
}

//------------------------------------------------------------------------------
/**
 * @fn          sinowealth_sdc_updatedata
 * @brief       update datas to buffer, call this function at PWM ISR or other sampling functions
 *
 * @author      robin.zhang (robin.zhang@sinowealth.com.cn)
 * @param[in]   none
 * @param[out]  none
 * @return      none
 * @note
 */
//------------------------------------------------------------------------------
void sinowealth_sdc_updatedata(void)
{
    if(_sinowealth_sdc_delay >= _SINOWEALTH_SDC_SCB.cfg_delay)   
    {        
        _sinowealth_sdc_delay = 0;
        if(_SINOWEALTH_SDC_SCB.cfg_cnt > 0)
        {
            int npos = _SINOWEALTH_SDC_SCB.write_pos;
            int i;
            unsigned char* pwrite;
            if(npos >= _SINOWEALTH_SDC_SCB.write_end_pos)
                npos = 0;
            pwrite = &(_SINOWEALTH_SDC_SCB.buffer[npos]);
            for(i = 0; i < _SINOWEALTH_SDC_SCB.cfg_cnt; i++)
            {
                unsigned long rdata = *((volatile unsigned long*)_SINOWEALTH_SDC_SCB.cfg_addr[i]);
                memcpy(pwrite,&rdata,_SINOWEALTH_SDC_SCB.cfg_size[i]);
                pwrite += _SINOWEALTH_SDC_SCB.cfg_size[i];
            }
            _SINOWEALTH_SDC_SCB.write_pos = (unsigned short)npos + _SINOWEALTH_SDC_SCB.write_size;
        }
    }
    else
    {
        _sinowealth_sdc_delay ++;
    }
}

#endif

