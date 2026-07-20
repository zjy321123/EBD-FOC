/**
  ******************************************************************************
  * @file    sh3xf2xx_sb0_twi.c
  * @author  sinowealth
  * @version V1.1.0
  * @date    07-March-2022 
  * @brief   This file provide APIs for using TWI module
  *         
  * @verbatim
  *
  *          ===================================================================
  *                                  How to use this driver
  *          ===================================================================

  *  @endverbatim
  *
  ******************************************************************************
  * @attention
  *
  * SINOWEALTH IS SUPPLYING THIS SOFTWARE FOR USE EXCLUSIVELY SH_ON SINOWEALTH'S 
  * MICROCONTROLLER PRODUCTS. IT IS PROTECTED UNDER APPLICABLE COPYRIGHT LAWS. 
  * THIS SOFTWARE IS FOR GUIDANCE IN ORDER TO SAVE TIME. AS A RESULT, SINOWEALTH 
  * SHALL NOT BE HELD LIABLE FOR ANY DIRECT, INDIRECT OR CONSEQUENTIAL DAMAGES 
  * WITH RESPECT TO ANY CLAIMS ARISING FROM THE CONTENT OF SUCH FIRMWARE AND/OR
  * THE USE MADE BY CUSTOMERS OF THE CODING INFORMATION CONTAINED HEREIN IN 
  * CONNECTION WITH THEIR PRODUCTS.
  *
  * <h2><center>&copy; COPYRIGHT 2022 Sinowealth</center></h2>
  *
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "sh3xf2xx_sb0_core.h"
     
/** @addtogroup SH3xF2xx_sb0_StdLib_Driver
  * @{
  */

/* TWI  Module----------------------------------------------------------*/
/** @defgroup CORTEX_MODULE  ARM Core
   *  TWI Calculate Mode
  * @{
  */ 
        
/** @defgroup  Core_Exported_Functions Public functions
 *  @brief   ARM Core Public Functions
 *
  * @{
  */
 
/** @brief 32 bit variable for safe read write
  * @param pVar   pointer to variable which need modify
  * @param OPType variable operation mode
  *      @arg @b SAFE_OP_ADD  *pVar += OPData
  *      @arg @b SAFE_OP_AND  *pVar &= OPData
  *      @arg @b SAFE_OP_OR   *pVar |= OPData
  *      @arg @b SAFE_OP_NOT  *pVar = ~(*pVar)
  *      @arg @b SAFE_OP_XOR  *pVar ^= OPData
  *      @arg @b SAFE_OP_SHIFT_LEFT  *pVar <<= OPData
  *      @arg @b SAFE_OP_SHIFT_RIGHT *pVar >>= OPData
  * @param OPData operation data
  * @retval None
  * @note This function used for protect read then write operation if it be interrupted
  */
#if defined(__GNUC__)
//#if defined(__clang__)
#define __LDREXW_S   __LDREXW
#define __STREXW_S   __STREXW
#define __LDREXH_S   __LDREXH
#define __STREXH_S   __STREXH
#define __LDREXB_S   __LDREXB
#define __STREXB_S   __STREXB
//#else
//#define __LDREXW_S(ptr)                                                        ((uint32_t ) __ldrex(ptr))
//#define __STREXW_S(value, ptr)                                                 __strex(value, ptr)
//#define __LDREXH_S(ptr)                                                        ((uint16_t ) __ldrex(ptr))
//#define __STREXH_S(value, ptr)                                                 __strex(value, ptr)
//#define __LDREXB_S(ptr)                                                        ((uint8_t ) __ldrex(ptr))
//#define __STREXB_S(value, ptr)                                                 __strex(value, ptr)
//#endif 
#elif defined(__ARMCC_VERSION)
#if (__ARMCC_VERSION >= 5060020)
#define __LDREXW_S(ptr)          _Pragma("push") _Pragma("diag_suppress 3731") ((uint32_t ) __ldrex(ptr))  _Pragma("pop")
#define __STREXW_S(value, ptr)   _Pragma("push") _Pragma("diag_suppress 3731") __strex(value, ptr)        _Pragma("pop")
#define __LDREXH_S(ptr)          _Pragma("push") _Pragma("diag_suppress 3731") ((uint16_t ) __ldrex(ptr))  _Pragma("pop")
#define __STREXH_S(value, ptr)   _Pragma("push") _Pragma("diag_suppress 3731") __strex(value, ptr)        _Pragma("pop")
#define __LDREXB_S(ptr)          _Pragma("push") _Pragma("diag_suppress 3731") ((uint8_t ) __ldrex(ptr))  _Pragma("pop")
#define __STREXB_S(value, ptr)   _Pragma("push") _Pragma("diag_suppress 3731") __strex(value, ptr)        _Pragma("pop")
#else
#define __LDREXW_S(ptr)                                                        ((uint32_t ) __ldrex(ptr))
#define __STREXW_S(value, ptr)                                                 __strex(value, ptr)
#define __LDREXH_S(ptr)                                                        ((uint16_t ) __ldrex(ptr))
#define __STREXH_S(value, ptr)                                                 __strex(value, ptr)
#define __LDREXB_S(ptr)                                                        ((uint8_t ) __ldrex(ptr))
#define __STREXB_S(value, ptr)                                                 __strex(value, ptr)
#endif
#else
#define __LDREXW_S   __LDREXW  /*!< Safe LDREX instruction */
#define __STREXW_S   __STREXW  /*!< Safe STREX instruction */
#define __LDREXH_S   __LDREXH  /*!< Safe LDREXH instruction */
#define __STREXH_S   __STREXH  /*!< Safe STREXH instruction */
#define __LDREXB_S   __LDREXB  /*!< Safe LDREXB instruction */
#define __STREXB_S   __STREXB  /*!< Safe STREXB instruction */
#endif

/** @brief 32 bit variable for safe read write
  * @param pVar   pointer to variable which need modify
  * @param OPType variable operation mode
  *      @arg @b SAFE_OP_ADD  *pVar += OPData
  *      @arg @b SAFE_OP_AND  *pVar &= OPData
  *      @arg @b SAFE_OP_OR   *pVar |= OPData
  *      @arg @b SAFE_OP_NOT  *pVar = ~(*pVar)
  *      @arg @b SAFE_OP_XOR  *pVar ^= OPData
  *      @arg @b SAFE_OP_SHIFT_LEFT  *pVar <<= OPData
  *      @arg @b SAFE_OP_SHIFT_RIGHT *pVar >>= OPData
  * @param OPData operation data
  * @retval None
  * @note This function used for protect read then write operation if it be interrupted
  */ 
void safe_readwrite32(uint32_t* pVar, SAFE_OPMODE_Type OPType, uint32_t OPData)
{
    volatile int32_t NewValue;    
    
    assert_param(IS_SAFE_OPMODE_Type(OPType));
    
    do{
        NewValue = (int32_t)__LDREXW_S((uint32_t volatile*)pVar);
        switch(OPType)
        {
            case SAFE_OP_ADD:
                NewValue += (int32_t)OPData;
                break;
            case SAFE_OP_AND:
                NewValue &= OPData;
                break;
            case SAFE_OP_OR:
                NewValue |= OPData;
                break;
            case SAFE_OP_NOT:
                NewValue = ~NewValue;
                break;
            case SAFE_OP_XOR:
                NewValue ^= OPData;
                break;
            case SAFE_OP_SHIFT_LEFT:
                NewValue <<= OPData;
                break;
            case SAFE_OP_SHIFT_RIGHT:
                NewValue >>= OPData;
                break;            
//            default:
//                assert_param(0);
//                break;
        }   
        
    }while(__STREXW_S(NewValue, (uint32_t volatile*)pVar) == 1);    
}

/** @brief 16 bit variable for safe read write
  * @param pVar   pointer to variable which need modify
  * @param OPType variable operation mode
  *      @arg @b SAFE_OP_ADD  *pVar += OPData
  *      @arg @b SAFE_OP_AND  *pVar &= OPData
  *      @arg @b SAFE_OP_OR   *pVar |= OPData
  *      @arg @b SAFE_OP_NOT  *pVar = ~(*pVar)
  *      @arg @b SAFE_OP_XOR  *pVar ^= OPData
  *      @arg @b SAFE_OP_SHIFT_LEFT  *pVar <<= OPData
  *      @arg @b SAFE_OP_SHIFT_RIGHT *pVar >>= OPData
  * @param OPData operation data
  * @retval None
  * @note This function used for protect read then write operation if it be interrupted
  */ 
void safe_readwrite16(uint16_t* pVar, SAFE_OPMODE_Type OPType, uint16_t OPData)
{
    volatile int16_t NewValue;    
    
    assert_param(IS_SAFE_OPMODE_Type(OPType));
    
    do{
        NewValue = (int16_t)__LDREXH_S(pVar);
        switch(OPType)
        {
            case SAFE_OP_ADD:
                NewValue += (int16_t)OPData;
                break;
            case SAFE_OP_AND:
                NewValue &= OPData;
                break;
            case SAFE_OP_OR:
                NewValue |= OPData;
                break;
            case SAFE_OP_NOT:
                NewValue = ~NewValue;
                break;
            case SAFE_OP_XOR:
                NewValue ^= OPData;
                break;
            case SAFE_OP_SHIFT_LEFT:
                NewValue <<= OPData;
                break;
            case SAFE_OP_SHIFT_RIGHT:
                NewValue >>= OPData;
                break;            
//            default:
//                assert_param(0);
//                break;
        }   
        
    }while(__STREXH_S(NewValue, pVar) == 1);    
}

/** @brief 8 bit variable for safe read write
  * @param pVar   pointer to variable which need modify
  * @param OPType variable operation mode
  *      @arg @b SAFE_OP_ADD  *pVar += OPData
  *      @arg @b SAFE_OP_AND  *pVar &= OPData
  *      @arg @b SAFE_OP_OR   *pVar |= OPData
  *      @arg @b SAFE_OP_NOT  *pVar = ~(*pVar)
  *      @arg @b SAFE_OP_XOR  *pVar ^= OPData
  *      @arg @b SAFE_OP_SHIFT_LEFT  *pVar <<= OPData
  *      @arg @b SAFE_OP_SHIFT_RIGHT *pVar >>= OPData
  * @param OPData operation data
  * @retval None
  * @note This function used for protect read then write operation if it be interrupted
  */ 
void safe_readwrite8(uint8_t* pVar, SAFE_OPMODE_Type OPType, uint8_t OPData)
{
    volatile int8_t NewValue;    
    
    assert_param(IS_SAFE_OPMODE_Type(OPType));
    
    do{
        NewValue = (int8_t)__LDREXB_S(pVar);
        switch(OPType)
        {
            case SAFE_OP_ADD:
                NewValue += (int8_t)OPData;
                break;
            case SAFE_OP_AND:
                NewValue &= OPData;
                break;
            case SAFE_OP_OR:
                NewValue |= OPData;
                break;
            case SAFE_OP_NOT:
                NewValue = ~NewValue;
                break;
            case SAFE_OP_XOR:
                NewValue ^= OPData;
                break;
            case SAFE_OP_SHIFT_LEFT:
                NewValue <<= OPData;
                break;
            case SAFE_OP_SHIFT_RIGHT:
                NewValue >>= OPData;
                break;            
//            default:
//                assert_param(0);
//                break;
        }   
        
    }while(__STREXB_S(NewValue, pVar) == 1);        
}

/** @brief Start protect the critical codes by disable interrupts
  * @retval uint32_t register PRIMASK value before disable interrupts
  *         This value needed while leave critical section
  **/
uint32_t enter_critical_section(void)
{
    uint32_t sr = __get_PRIMASK();
    
	__disable_irq();
    
    return (uint32_t)(sr);
}

/** @brief Stop protect the critical codes by enable interrupts
  * @param saveSR PRIMASK value need to recovery
  * @retval None
  **/
void leave_critical_section(uint32_t saveSR)
{
    __set_PRIMASK(saveSR);
}



/** @brief switch run rights in thread mode
  * @param modeType which mode need switch to 
  *    @arg @b THREAD_PRIVILEGED  run in Privileged Mode
  *    @arg @b THREAD_USER        run in User Mode
  * @retval None
  * @note  This function must run in Handler Mode or Privileged Mode.
  *        If run in user mode to switch to Privileged mode must switch to Handler Mode first(by interrupt)
  **/
void switch_runmode(THREAD_MODE_Type modeType)
{
    uint32_t control;
    
    assert_param(IS_THREAD_MODE_Type(modeType));
    
    control = __get_CONTROL();    
    
    if(modeType == THREAD_PRIVILEGED)
    {
        control &= ~(1U<<0);
    }
    else if(modeType == THREAD_USER)
    {
        control |= (1<<0);
    }
    __set_CONTROL(control);    
}



#if defined ( __CC_ARM )
/** @brief Get Stack Pointer 
  * @retval void* stack pointer
  */
void* INT_GetStackPtr(void) __attribute__((noinline));
__ASM void* INT_GetStackPtr()
{
    mov r0, r13;
    bx lr
}
#elif defined ( __GNUC__ )
/** @brief Get Stack Pointer 
  * @retval void* stack pointer
  */
void* INT_GetStackPtr(void)
{
    __ASM volatile ("mov r0, r13");
    __ASM volatile ("bx lr");
    return 0;
}

#elif defined ( __ICCARM__ )
/** @brief Get Stack Pointer 
  * @retval void* stack pointer
  */
void* INT_GetStackPtr(void)
{
    __ASM volatile ("mov r0, r13");
    __ASM volatile ("bx lr");
    return 0;
}
#endif


/** @brief Parse the Interrupt Stack and get the SVCall Number
  * @param pStackInfo  Interrupt Saved stack pointer
  * @retval uint8_t SVCall Number
  * @note This function must called in Interrupt ISR direct and the ISR no other variables
  */
uint8_t SVCall_GetCallNO(INTStack_Typedef* pStackInfo)
{
   return *((uint8_t*)(pStackInfo->PC - 2));
}



/** @brief Initialize the resource lock
  * @param plock Resource lock variable
  * @retval None
  **/
void resource_lock_initial(uint32_t* plock)
{
	*plock = 0;
}
 
/** @brief Set the resource lock
  * @param plock Resource lock variable
	* @retval 1:succeeded 0: failed
  **/
uint32_t resource_lock(uint32_t* plock)
{
	uint32_t ret = 0;
	if(__LDREXW_S(plock) == 0)
	{
		if(__STREXW_S(1,plock) == 0)
			ret = 1;
	}
	else
	{
		__CLREX();
	}
	return ret;	
}

/** @brief waiting for the lock then lock it
  * @param plock Resource lock variable
  * @param timeout Specifies the time-out interval. If timeout is -1, the function¡¯s time-out interval never elapses.
  * @retval 1:succeeded 0: failed
  **/
uint32_t resource_lock_wait(uint32_t* plock, int32_t timeout)
{
	uint32_t uret = 0;
	do {
        if(__LDREXW_S(plock) == 0)
        {
                if(__STREXW_S(1,plock) == 0)
                {
                    uret = 1;
                    break;
                }
        }
        else
        {
            __CLREX();
        }
        if(timeout != -1)
            timeout--;		
  }while(timeout);
	
  return uret;
}

/** @brief unlock the resource lock
  * @param plock Resource lock variable
  * @retval None
  **/
void resource_unlock(uint32_t* plock)
{
  do {__LDREXW (plock);
  } while (__STREXW (0U, plock));
}

/**
  * @}
  */

/**
  * @}
  */ 

/**
  * @}
  */ 

/************************ (C) COPYRIGHT Sinowealth *****END OF FILE****/


