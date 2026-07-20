/******************************************************************************
 * @file    key.c
 * @brief   按键扫描与键盘事件处理模块实现
 * @author  zjy
 * @version V1.0
 * @date    2026-04-25
 ******************************************************************************/
#include "key.h"
#include "key_port.h"
#include "sh33f2811.h" /* 器件头：先定义 __FPU_PRESENT/__DSP_PRESENT，再引入 CMSIS 核心（提供 __NOP()） */

#define KEY_HOLD_2S_TICKS (200u)      /**< 长按2秒对应tick数（10ms/tick） */
#define KEY_HOLD_4S_TICKS (400u)      /**< 长按4秒对应tick数 */
#define KEY_HOLD_6S_TICKS (600u)      /**< 长按6秒对应tick数 */
#define KEY_HOLD_8S_TICKS (800u)      /**< 长按8秒对应tick数 */
#define KEY_HOLD_10S_TICKS (1000u)    /**< 长按10秒对应tick数 */
#define KEY_DOUBLE_CLICK_TIMEOUT (30u) /**< 双击超时tick数 */

/**
 * @brief  读取按键状态（电平语义转换）
 * @note   Key_Port_Read()返回1表示按下，scankey_run()约定返回0表示按下
 * @param  key_index: 按键编号
 * @retval 0 表示按下，1 表示未按下
 * @author  zjy
 * @date    2026-04-25
 */
static uint8_t App_Key_ReadKey(uint8_t key_index)
{
    /* 统一电平语义：端口层返回1表示按下，这里转换为0表示按下 */
    return (Key_Port_Read(key_index) != 0u) ? 0u : 1u;
}

/**
 * @brief  扫描延时（空操作）
 * @author  zjy
 * @date    2026-04-25
 */
static void App_Key_ScanDelay(void)
{
    __NOP();
    __NOP();
}

scankey_t App_Scankey =
    {
        .read_col = KEY_COL_NUM, // 目前为独立按键,屏蔽矩阵按键
        .set_row = KEY_ROW_NUM,  // 目前为独立按键,屏蔽矩阵按键
        .value = {0},
        .row_num = 0, // 目前为独立按键,屏蔽矩阵按键
        .col_num = 0, // 目前为独立按键,屏蔽矩阵按键
        .read_key = App_Key_ReadKey,
        .scan_delay = App_Key_ScanDelay,
        .key_num = KEY_PORT_MAX,
};

keyboard_t App_Keyboard =
    {
        .key_last = 0x00000000u,
        .value_last = 0x00000000u,
        .status = KEYBOARD_STATUS_NONE,
        .time = 0,
        .click = 0,
        .combo_enable = 0u, // 是否支持连击
        .click_count = 0u,
        .click_timeout = 0u,
        .hold2_fired = 0u,
        .hold4_fired = 0u,
        .hold6_fired = 0u,
        .hold8_fired = 0u,
        .hold10_fired = 0u,
        .last_click_key = KEY_NONE_VALUE,
        .event = KEYBOARD_EVENT_NONE,
        .event_mask = KEY_NONE_VALUE,
};

static void Key_ClearHoldFlags(keyboard_t *keyboard_ptr)
{
    keyboard_ptr->hold2_fired = 0u;
    keyboard_ptr->hold4_fired = 0u;
    keyboard_ptr->hold6_fired = 0u;
    keyboard_ptr->hold8_fired = 0u;
    keyboard_ptr->hold10_fired = 0u;
}

static void Key_AdvanceClickTimeout(keyboard_t *keyboard_ptr)
{
    if (keyboard_ptr->click_timeout < KEY_DOUBLE_CLICK_TIMEOUT)
    {
        keyboard_ptr->click_timeout++;
    }
    else
    {
        keyboard_ptr->click_count = 0u;
    }
}

static uint8_t Key_GetHoldStage(uint32_t time)
{
    if (time >= KEY_HOLD_10S_TICKS)
    {
        return 4u;
    }
    if (time >= KEY_HOLD_8S_TICKS)
    {
        return 3u;
    }
    if (time >= KEY_HOLD_6S_TICKS)
    {
        return 2u;
    }
    if (time >= KEY_HOLD_4S_TICKS)
    {
        return 1u;
    }
    if (time >= KEY_HOLD_2S_TICKS)
    {
        return 0u;
    }

    return 255u;
}

static uint8_t Key_IsHoldStageFired(const keyboard_t *keyboard_ptr, uint8_t hold_index)
{
    switch (hold_index)
    {
        case 0:
            return keyboard_ptr->hold2_fired;
        case 1:
            return keyboard_ptr->hold4_fired;
        case 2:
            return keyboard_ptr->hold6_fired;
        case 3:
            return keyboard_ptr->hold8_fired;
        default:
            return keyboard_ptr->hold10_fired;
    }
}

static void Key_SetHoldStageFired(keyboard_t *keyboard_ptr, uint8_t hold_index)
{
    switch (hold_index)
    {
        case 0:
            keyboard_ptr->hold2_fired = 1u;
            break;
        case 1:
            keyboard_ptr->hold4_fired = 1u;
            break;
        case 2:
            keyboard_ptr->hold6_fired = 1u;
            break;
        case 3:
            keyboard_ptr->hold8_fired = 1u;
            break;
        default:
            keyboard_ptr->hold10_fired = 1u;
            break;
    }
}

static void Key_SetHoldEvent(keyboard_t *keyboard_ptr, uint32_t key, uint8_t hold_index)
{
    Key_ClearHoldFlags(keyboard_ptr);
    Key_SetHoldStageFired(keyboard_ptr, hold_index);

    switch (hold_index)
    {
        case 0:
            keyboard_ptr->event = KEYBOARD_EVENT_HOLD_2S;
            break;
        case 1:
            keyboard_ptr->event = KEYBOARD_EVENT_HOLD_4S;
            break;
        case 2:
            keyboard_ptr->event = KEYBOARD_EVENT_HOLD_6S;
            break;
        case 3:
            keyboard_ptr->event = KEYBOARD_EVENT_HOLD_8S;
            break;
        default:
            keyboard_ptr->event = KEYBOARD_EVENT_HOLD_10S;
            break;
    }

    keyboard_ptr->event_mask = key;
}

static keyboard_event_e Key_GetReleaseEvent(const keyboard_t *keyboard_ptr)
{
    if (keyboard_ptr->hold10_fired != 0u)
    {
        return KEYBOARD_EVENT_RELEASE_AFTER_10S;
    }
    if (keyboard_ptr->hold8_fired != 0u)
    {
        return KEYBOARD_EVENT_RELEASE_AFTER_8S;
    }
    if (keyboard_ptr->hold6_fired != 0u)
    {
        return KEYBOARD_EVENT_RELEASE_AFTER_6S;
    }
    if (keyboard_ptr->hold4_fired != 0u)
    {
        return KEYBOARD_EVENT_RELEASE_AFTER_4S;
    }
    if (keyboard_ptr->hold2_fired != 0u)
    {
        return KEYBOARD_EVENT_RELEASE_AFTER_2S;
    }

    return KEYBOARD_EVENT_POP;
}

/**
 * @brief  执行按键扫描（支持矩阵与独立按键两种模式）
 * @note   若配置了read_key则走独立按键模式，否则走矩阵扫描模式
 * @param  ptr: 按键扫描结构体指针
 * @author  zjy
 * @date    2026-04-25
 */
void scankey_run(scankey_t *ptr)
{
    uint8_t row = 0;
    uint8_t col = 0;
    uint8_t key = 0;

    if (ptr == NULL)
    {
        return;
    }

    ptr->value.buf = 0x00000000u;

    if (ptr->read_key != NULL)
    {
        for (key = 0; key < ptr->key_num; key++)
        {
            if (ptr->read_key(key) == 0u)
            {
                ptr->value.buf |= (1u << key);
            }
        }
        return;
    }

    for (row = 0; row < ptr->row_num; row++)
    {
        for (uint8_t i = 0; i < ptr->row_num; i++)
        {
            if (ptr->set_row != NULL)
            {
                ptr->set_row(i, (i == row) ? 0u : 1u);
            }
        }

        if (ptr->scan_delay != NULL)
        {
            ptr->scan_delay();
        }

        for (col = 0; col < ptr->col_num; col++)
        {
            if ((ptr->read_col != NULL) && (ptr->read_col(col) == 0u))
            {
                ptr->value.buf |= (1u << (row * ptr->col_num + col));
            }
        }
    }

    for (row = 0; row < ptr->row_num; row++)
    {
        if (ptr->set_row != NULL)
        {
            ptr->set_row(row, 1u);
        }
    }
}

/**
 * @brief  键盘状态机运行（处理按下/长按/松开/双击等事件）
 * @param  keyboard_ptr: 键盘结构体指针
 * @param  key: 当前扫描到的按键值
 * @author  zjy
 * @date    2026-04-25
 */
void keyboard_run(keyboard_t *keyboard_ptr, uint32_t key)
{
    uint32_t last_key;
    uint8_t hold_index = 0u;

    if (keyboard_ptr == NULL)
    {
        return;
    }

    last_key = keyboard_ptr->key_last;
    keyboard_ptr->key_last = key;
    keyboard_ptr->event = KEYBOARD_EVENT_NONE;
    keyboard_ptr->event_mask = KEY_NONE_VALUE;

    if (key != KEY_NONE_VALUE)
    {
        keyboard_ptr->click_timeout = 0u;

        if (last_key == KEY_NONE_VALUE)
        {
            keyboard_ptr->time = 0u;
            keyboard_ptr->status = KEYBOARD_STATUS_CLICK;
            keyboard_ptr->click = 1u;

            if (keyboard_ptr->combo_enable != 0u)
            {
                if (keyboard_ptr->click_count < 0XFF)
                {
                    keyboard_ptr->click_count++;
                }
            }
            else
            {
                keyboard_ptr->click_count = 1u;
            }

            if ((keyboard_ptr->combo_enable != 0u) && (keyboard_ptr->click_count >= 2u) && (keyboard_ptr->last_click_key == key))
            {
                keyboard_ptr->event = KEYBOARD_EVENT_DOUBLE_CLICK;
                keyboard_ptr->click_count = 0u;
            }
            else
            {
                keyboard_ptr->event = KEYBOARD_EVENT_CLICK;
            }

            keyboard_ptr->event_mask = key;
            keyboard_ptr->last_click_key = key;
        }
        else if (last_key == key)
        {
            keyboard_ptr->status = KEYBOARD_STATUS_HOLD;
            keyboard_ptr->click = 0u;
        }
        else
        {
            keyboard_ptr->time = 0u;
            keyboard_ptr->status = KEYBOARD_STATUS_CLICK;
            keyboard_ptr->click = 1u;
            keyboard_ptr->click_count = 1u;
            keyboard_ptr->event = KEYBOARD_EVENT_CLICK;
            keyboard_ptr->event_mask = key;
            keyboard_ptr->last_click_key = key;
        }

        keyboard_ptr->value_last = key;
        keyboard_ptr->time++;

        hold_index = Key_GetHoldStage(keyboard_ptr->time);
        if ((hold_index != 255u) && (Key_IsHoldStageFired(keyboard_ptr, hold_index) == 0u))
        {
            Key_SetHoldEvent(keyboard_ptr, key, hold_index);
        }
    }
    else
    {
        if (last_key != KEY_NONE_VALUE)
        {
            keyboard_ptr->status = KEYBOARD_STATUS_POP;
            keyboard_ptr->click = 0u;
            keyboard_ptr->time = 0u;
            keyboard_ptr->event_mask = last_key;
            keyboard_ptr->event = Key_GetReleaseEvent(keyboard_ptr);
            Key_ClearHoldFlags(keyboard_ptr);
            Key_AdvanceClickTimeout(keyboard_ptr);
        }
        else
        {
            keyboard_ptr->status = KEYBOARD_STATUS_NONE;
            keyboard_ptr->click = 0u;
            keyboard_ptr->time = 0u;
            Key_AdvanceClickTimeout(keyboard_ptr);
        }
    }
}

/**
 * @brief  获取指定按键的指定事件是否发生
 * @param  keyboard_ptr: 键盘结构体指针
 * @param  key_mask: 按键掩码
 * @param  event: 待查询的事件类型
 * @retval 1 表示事件发生，0 表示未发生
 * @author  zjy
 * @date    2026-04-25
 */
uint8_t keyboard_get_event(keyboard_t *keyboard_ptr, uint32_t key_mask, keyboard_event_e event)
{
    if (keyboard_ptr == NULL)
    {
        return 0u;
    }

    if ((keyboard_ptr->event_mask == key_mask) && (keyboard_ptr->event == event))
    {
        keyboard_ptr->event = KEYBOARD_EVENT_NONE;
        keyboard_ptr->event_mask = KEY_NONE_VALUE;
        return 1u;
    }

    return 0u;
}

/**
 * @brief  获取连击次数是否等于指定值
 * @param  keyboard_ptr: 键盘结构体指针
 * @param  num: 目标连击次数
 * @retval 1 表示连击次数匹配，0 表示不匹配
 * @author  zjy
 * @date    2026-04-25
 */
uint8_t keyboard_get_click(keyboard_t *keyboard_ptr, uint8_t num)
{
    if (keyboard_ptr == NULL)
    {
        return 0u;
    }

    return (keyboard_ptr->click_count == num) ? 1u : 0u;
}

/**
 * @brief  获取长按时间是否等于指定值
 * @param  keyboard_ptr: 键盘结构体指针
 * @param  time: 目标长按时间（10ms为单位）
 * @retval 1 表示长按时间匹配，0 表示不匹配
 * @author  zjy
 * @date    2026-04-25
 */
uint8_t keyboard_get_holdtime(keyboard_t *keyboard_ptr, uint32_t time)
{
    if (keyboard_ptr == NULL)
    {
        return 0u;
    }

    return ((keyboard_ptr->time == time) && (keyboard_ptr->status == KEYBOARD_STATUS_HOLD)) ? 1u : 0u;
}

/**
 * @brief  获取指定按键是否处于按下瞬间状态
 * @param  keyboard_ptr: 键盘结构体指针
 * @param  key_mask: 按键掩码
 * @retval 1 表示按下，0 表示未按下
 * @author  zjy
 * @date    2026-04-25
 */
uint8_t keyboard_get_key_click(keyboard_t *keyboard_ptr, uint32_t key_mask)
{
    if (keyboard_ptr == NULL)
    {
        return 0u;
    }

    return ((keyboard_ptr->status == KEYBOARD_STATUS_CLICK) && ((keyboard_ptr->value_last & key_mask) != 0u)) ? 1u : 0u;
}

/**
 * @brief  获取指定按键是否处于松开瞬间状态
 * @param  keyboard_ptr: 键盘结构体指针
 * @param  key_mask: 按键掩码
 * @retval 1 表示松开，0 表示未松开
 * @author  zjy
 * @date    2026-04-25
 */
uint8_t keyboard_get_key_pop(keyboard_t *keyboard_ptr, uint32_t key_mask)
{
    if (keyboard_ptr == NULL)
    {
        return 0u;
    }

    /* 松开沿：当前状态为 POP，且上一拍按下值包含该按键 */
    return ((keyboard_ptr->status == KEYBOARD_STATUS_POP) && ((keyboard_ptr->value_last & key_mask) != 0u)) ? 1u : 0u;
}
