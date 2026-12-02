/******************************************************************************
 * @file    led_port.h
 * @brief   LED硬件端口抽象层（支持多灯掩码控制）-- SH33F2811 SB0平台
 * @author  zjy
 * @version V1.1
 * @date    2026-07-20
 ******************************************************************************/

#ifndef __LED_PORT_H__
#define __LED_PORT_H__

#include "stdint.h"

/**
 * @brief  LED数量（与g_led_hw_table保持一致）
 * @note   LED_POWER(PC0) + LED_STATUS(PA11) = 2个LED
 */
#define LED_PORT_MAX 2U

/**
 * @brief  LED编号索引（用于Led_Port_Read的id参数 / 掩码位）
 */
#define LED_ID_POWER  (0U) /**< LED_POWER  -> PC0 / TP30 */
#define LED_ID_STATUS (1U) /**< LED_STATUS -> PA11 */

/******************************************************************************
 * @brief   硬件相关接口声明（用户需在此文件内实现）
 ******************************************************************************/
void Led_Port_Init(void);
void Led_Port_On(uint32_t led_mask);
void Led_Port_Off(uint32_t led_mask);
void Led_Port_Toggle(uint32_t led_mask);
uint8_t Led_Port_Read(uint8_t id);

#endif /* __LED_PORT_H__ */
