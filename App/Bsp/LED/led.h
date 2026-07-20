/******************************************************************************
 * @file    led.h
 * @brief   LED模块逻辑控制接口层（与硬件无关，支持掩码控制）
 * @author  zjy
 * @version V1.2
 * @date    2026-04-25
 ******************************************************************************/

#ifndef __LED_H__
#define __LED_H__

#include "stdint.h"
#include "led_port.h"
#define LED_MAX_NUMS LED_PORT_MAX
/**
 * @brief  LED ID定义（按位掩码方式）
 */
typedef enum
{
    LED_ID_1 = (1U << 0), /**< LED1 掩码 */
    LED_ID_2 = (1U << 1), /**< LED2 掩码 */
    LED_ID_ALL = (LED_ID_1 | LED_ID_2),
} LED_IdType;

#define LED_ID_MAX LED_MAX_NUMS /**< LED 最大数量 */

#define LED_ALL_MASK ((uint32_t)LED_ID_ALL)

/**
 * @brief  LED控制信息结构体
 */
typedef struct
{
    uint16_t blink_count;     /**< 剩余闪烁翻转次数（亮灭算两次） */
    uint16_t blink_period_ms; /**< 每个亮或灭的时间（ms） */
    uint16_t timer_ms;        /**< 当前倒计时（ms） */
    uint8_t state;            /**< 当前状态: 1亮 / 0灭 */
    uint8_t blink_forever;    /**< 无限闪烁标志：1=无限模式 */
} LedCtrlType;

/**
 * @brief  接口函数声明（所有id参数均支持掩码组合）
 */
void Led_Init(void);
void Led_On(LED_IdType id_mask);
void Led_Off(LED_IdType id_mask);
void Led_Toggle(LED_IdType id_mask);
void Led_Blink(LED_IdType id_mask, uint16_t times, uint16_t period_ms);
void Led_BlinkForever(LED_IdType id_mask, uint16_t period_ms);
void Led_StopBlink(LED_IdType id_mask);
void Led_AddBlinkTimes(LED_IdType id_mask, uint16_t add_times);
void Led_ClearState(LED_IdType id_mask);
void Led_Task_1ms(void);
uint8_t Led_IsOn(LED_IdType id_mask);
uint8_t Led_IsBlinking(LED_IdType id_mask);

#endif /* __LED_H__ */
