/******************************************************************************
 * @file    led.c
 * @brief   LED模块逻辑层实现（支持多灯掩码控制）
 * @author  zjy
 * @version V1.2
 * @date    2026-04-25
 ******************************************************************************/

#include "led.h"

/**
 * @brief  LED控制状态数组
 * @note   保存每个LED的闪烁、定时和状态信息
 */
static LedCtrlType g_led_ctrl[LED_ID_MAX];

/**
 * @brief  检查LED掩码是否合法
 * @param  id_mask: 待检查的LED掩码
 * @retval 1：合法；0：非法
 */
static uint8_t Led_IsValidMask(LED_IdType id_mask)
{
    return ((uint32_t)id_mask != 0U) && (((uint32_t)id_mask & ~LED_ALL_MASK) == 0U);
}

/**
 * @brief  初始化LED模块
 * @note   完成硬件端口初始化，并清空软件控制状态，默认熄灭所有LED
 * @author  zjy
 * @date    2025-10-07
 */
void Led_Init(void)
{
    uint8_t i;

    Led_Port_Init();
    for (i = 0U; i < LED_ID_MAX; i++)
    {
        g_led_ctrl[i].blink_count = 0U;
        g_led_ctrl[i].blink_period_ms = 0U;
        g_led_ctrl[i].timer_ms = 0U;
        g_led_ctrl[i].state = 0U;
        g_led_ctrl[i].blink_forever = 0U;
    }

    /* 硬件初始化：全部熄灭 */
    Led_Port_Off(LED_ID_ALL);
}

/**
 * @brief  打开LED（支持掩码）
 * @param  id_mask: LED掩码，可多灯组合
 * @note   将指定掩码对应的LED点亮，并同步更新软件状态
 * @author  zjy
 * @date    2025-10-07
 */
void Led_On(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return;
    }

    Led_Port_On((uint32_t)id_mask);

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            g_led_ctrl[i].state = 1U;
        }
    }
}

/**
 * @brief  关闭LED（支持掩码）
 * @param  id_mask: LED掩码，可多灯组合
 * @note   将指定掩码对应的LED熄灭，并同步更新软件状态
 * @author  zjy
 * @date    2025-10-07
 */
void Led_Off(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return;
    }

    Led_Port_Off((uint32_t)id_mask);

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            g_led_ctrl[i].state = 0U;
        }
    }
}

/**
 * @brief  翻转LED状态（支持掩码）
 * @param  id_mask: LED掩码，可多灯组合
 * @note   根据当前状态对指定掩码对应的LED执行开/关切换
 * @author  zjy
 * @date    2025-10-07
 */
void Led_Toggle(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return;
    }

    uint32_t write_on_mask = 0U;
    uint32_t write_off_mask = 0U;

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            if (g_led_ctrl[i].state == 1U)
            {
                g_led_ctrl[i].state = 0U;
                write_off_mask |= (1U << i);
            }
            else
            {
                g_led_ctrl[i].state = 1U;
                write_on_mask |= (1U << i);
            }
        }
    }

    if (write_on_mask != 0U)
    {
        Led_Port_On(write_on_mask);
    }
    if (write_off_mask != 0U)
    {
        Led_Port_Off(write_off_mask);
    }
}

/**
 * @brief  启动LED闪烁（支持掩码，指定次数）
 * @param  id_mask: LED掩码，可多灯组合
 * @param  times: 闪烁次数
 * @param  period_ms: 闪烁周期（亮或灭持续时间）
 * @note   每次闪烁包含一次亮和一次灭，内部按两次翻转计数
 * @author  zjy
 * @date    2025-10-07
 */
void Led_Blink(LED_IdType id_mask, uint16_t times, uint16_t period_ms)
{
    if ((!Led_IsValidMask(id_mask)) || (times == 0U) || (period_ms == 0U))
    {
        return;
    }

    Led_StopBlink(id_mask);
    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            g_led_ctrl[i].blink_forever = 0U;
            g_led_ctrl[i].blink_count = times * 2U;
            g_led_ctrl[i].blink_period_ms = period_ms;
            g_led_ctrl[i].timer_ms = g_led_ctrl[i].blink_period_ms;
        }
    }
}

/**
 * @brief  启动LED无限闪烁（支持掩码）
 * @param  id_mask: LED掩码，可多灯组合
 * @param  period_ms: 闪烁周期（亮或灭持续时间）
 * @note   进入无限闪烁模式后，直到调用停止接口才会退出
 * @author  zjy
 * @date    2025-10-07
 */
void Led_BlinkForever(LED_IdType id_mask, uint16_t period_ms)
{
    if ((!Led_IsValidMask(id_mask)) || (period_ms == 0U))
    {
        return;
    }

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            g_led_ctrl[i].blink_forever = 1U;
            g_led_ctrl[i].blink_count = 0U;
            g_led_ctrl[i].blink_period_ms = period_ms;
            g_led_ctrl[i].timer_ms = g_led_ctrl[i].blink_period_ms;
        }
    }
}

/**
 * @brief  增加LED闪烁次数（支持多个LED掩码）
 * @param  id_mask: 目标LED掩码，可一次指定多个LED
 * @param  add_times: 需要增加的闪烁次数（亮灭为一次完整闪烁）
 * @note   若LED当前正在闪烁，则在原有次数上增加；
 *         若LED当前未在闪烁，则跳过（不重新启动闪烁）。
 * @author  zjy
 * @date    2025-10-07
 */
void Led_AddBlinkTimes(LED_IdType id_mask, uint16_t add_times)
{
    if ((!Led_IsValidMask(id_mask)) || (add_times == 0U))
    {
        return;
    }

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            LedCtrlType *p_led = &g_led_ctrl[i];

            if ((p_led->blink_forever == 1U) || (p_led->blink_count == 0U))
            {
                continue;
            }

            p_led->blink_count += (add_times * 2U);
        }
    }
}

/**
 * @brief  停止LED闪烁（支持掩码）
 * @param  id_mask: LED掩码，可多灯组合
 * @note   清除闪烁状态并将对应LED熄灭
 * @author  zjy
 * @date    2025-10-07
 */
void Led_StopBlink(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return;
    }

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            g_led_ctrl[i].blink_forever = 0U;
            g_led_ctrl[i].blink_count = 0U;
        }
    }

    Led_Off(id_mask);
}

/**
 * @brief  清除指定LED的所有状态与控制数据（支持掩码）
 * @param  id_mask: 要清除的LED掩码，可多灯组合
 * @note   包括闪烁计数、周期、定时器、状态与模式标志，且会熄灭对应灯
 * @author  zjy
 * @date    2025-10-07
 */
void Led_ClearState(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return;
    }

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if ((uint32_t)id_mask & (1U << i))
        {
            g_led_ctrl[i].blink_count = 0U;
            g_led_ctrl[i].blink_period_ms = 0U;
            g_led_ctrl[i].timer_ms = 0U;
            g_led_ctrl[i].state = 0U;
            g_led_ctrl[i].blink_forever = 0U;
        }
    }

    Led_Port_Off((uint32_t)id_mask);
}

/**
 * @brief  周期性任务，每1ms调用一次
 * @note   闪烁完成后自动熄灭（非永久模式）
 * @author  zjy
 * @date    2025-10-07
 */
void Led_Task_1ms(void)
{
    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        LedCtrlType *p_led = &g_led_ctrl[i];

        if ((p_led->blink_forever == 1U) || (p_led->blink_count > 0U))
        {
            if (p_led->timer_ms == 0U)
            {
                Led_Toggle((LED_IdType)(1U << i));

                if (p_led->blink_forever == 0U)
                {
                    p_led->blink_count--;
                }

                p_led->timer_ms = p_led->blink_period_ms;
            }
            else
            {
                p_led->timer_ms--;
            }

            if ((p_led->blink_forever == 0U) &&
                (p_led->blink_count == 0U) &&
                (p_led->state == 1U))
            {
                Led_Off((LED_IdType)(1U << i));
            }
        }
    }
}

uint8_t Led_IsOn(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return 0U;
    }

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if (((uint32_t)id_mask & (1U << i)) && (g_led_ctrl[i].state == 0U))
        {
            return 0U;
        }
    }

    return 1U;
}

uint8_t Led_IsBlinking(LED_IdType id_mask)
{
    if (!Led_IsValidMask(id_mask))
    {
        return 0U;
    }

    for (uint8_t i = 0U; i < LED_ID_MAX; i++)
    {
        if (((uint32_t)id_mask & (1U << i)) &&
            ((g_led_ctrl[i].blink_forever == 1U) || (g_led_ctrl[i].blink_count > 0U)))
        {
            return 1U;
        }
    }

    return 0U;
}
