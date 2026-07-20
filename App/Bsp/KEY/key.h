/******************************************************************************
 * @file    key.h
 * @brief   按键扫描与键盘事件处理模块头文件
 * @author  zjy
 * @version V1.0
 * @date    2026-04-25
 ******************************************************************************/

#ifndef __KEY_H__
#define __KEY_H__
#include <stdint.h>
#include <stddef.h> /* 提供 NULL（原 stm32f4xx_hal.h 已移除） */

#define KEY_NONE_VALUE (0x00000000u)
#define KEY_ROW_NUM (0U) /**< 当前工程未启用矩阵扫描：行数占位 */
#define KEY_COL_NUM (0U) /**< 当前工程未启用矩阵扫描：列数占位 */

/**
 * @brief  键盘状态枚举
 */
typedef enum
{
    KEYBOARD_STATUS_NONE = 0x00,  /**< 无按键 */
    KEYBOARD_STATUS_CLICK = 0x01, /**< 按下瞬间 */
    KEYBOARD_STATUS_HOLD = 0x02,  /**< 长按保持 */
    KEYBOARD_STATUS_POP = 0x03,   /**< 松开瞬间 */
} keyboard_status_e;

/**
 * @brief  键盘事件枚举
 */
typedef enum
{
    KEYBOARD_EVENT_NONE = 0x00,       /**< 无事件 */
    KEYBOARD_EVENT_CLICK,             /**< 单击事件 */
    KEYBOARD_EVENT_DOUBLE_CLICK,      /**< 双击事件 */
    KEYBOARD_EVENT_HOLD_2S,           /**< 长按2秒事件 */
    KEYBOARD_EVENT_HOLD_4S,           /**< 长按4秒事件 */
    KEYBOARD_EVENT_HOLD_6S,           /**< 长按6秒事件 */
    KEYBOARD_EVENT_HOLD_8S,           /**< 长按8秒事件 */
    KEYBOARD_EVENT_HOLD_10S,          /**< 长按10秒事件 */
    KEYBOARD_EVENT_RELEASE_AFTER_2S,  /**< 长按2秒后松开事件 */
    KEYBOARD_EVENT_RELEASE_AFTER_4S,  /**< 长按4秒后松开事件 */
    KEYBOARD_EVENT_RELEASE_AFTER_6S,  /**< 长按6秒后松开事件 */
    KEYBOARD_EVENT_RELEASE_AFTER_8S,  /**< 长按8秒后松开事件 */
    KEYBOARD_EVENT_RELEASE_AFTER_10S, /**< 长按10秒后松开事件 */
    KEYBOARD_EVENT_POP,               /**< 松开事件 */
} keyboard_event_e;

/**
 * @brief  按键扫描值联合体（支持位域访问单个按键状态）
 */
typedef union
{
    uint32_t buf;
    struct
    {
        uint32_t key1 : 1;  /**< 按键1状态 */
        uint32_t key2 : 1;  /**< 按键2状态 */
        uint32_t key3 : 1;  /**< 按键3状态 */
        uint32_t key4 : 1;  /**< 按键4状态 */
        uint32_t key5 : 1;  /**< 按键5状态 */
        uint32_t key6 : 1;  /**< 按键6状态 */
        uint32_t key7 : 1;  /**< 按键7状态 */
        uint32_t key8 : 1;  /**< 按键8状态 */
        uint32_t key9 : 1;  /**< 按键9状态 */
        uint32_t key10 : 1; /**< 按键10状态 */
        uint32_t key11 : 1; /**< 按键11状态 */
        uint32_t key12 : 1; /**< 按键12状态 */
        uint32_t key13 : 1; /**< 按键13状态 */
        uint32_t key14 : 1; /**< 按键14状态 */
        uint32_t key15 : 1; /**< 按键15状态 */
        uint32_t key16 : 1; /**< 按键16状态 */
        uint32_t key17 : 1; /**< 按键17状态 */
        uint32_t key18 : 1; /**< 按键18状态 */
        uint32_t key19 : 1; /**< 按键19状态 */
        uint32_t key20 : 1; /**< 按键20状态 */
        uint32_t key21 : 1; /**< 按键21状态 */
        uint32_t key22 : 1; /**< 按键22状态 */
        uint32_t key23 : 1; /**< 按键23状态 */
        uint32_t key24 : 1; /**< 按键24状态 */
        uint32_t key25 : 1; /**< 按键25状态 */
        uint32_t key26 : 1; /**< 按键26状态 */
        uint32_t key27 : 1; /**< 按键27状态 */
        uint32_t key28 : 1; /**< 按键28状态 */
        uint32_t key29 : 1; /**< 按键29状态 */
        uint32_t key30 : 1; /**< 按键30状态 */
        uint32_t key31 : 1; /**< 按键31状态 */
        uint32_t key32 : 1; /**< 按键32状态 */
    } bit;
} scankey_value_t;

/**
 * @brief  键盘状态结构体
 */
typedef struct __keyboard
{
    uint32_t key_last;       /**< 上一拍按键值 */
    uint32_t value_last;     /**< 上一拍按下的键值 */
    uint8_t status;          /**< 当前键盘状态 */
    uint32_t time;           /**< 长按计时（10ms为单位） */
    uint8_t click;           /**< 按下标志 */
    uint8_t combo_enable;    /**< 连击使能 */
    uint8_t click_count;     /**< 连击计数 */
    uint32_t click_timeout;  /**< 双击超时计数 */
    uint8_t hold2_fired;     /**< 长按2秒已触发标志 */
    uint8_t hold4_fired;     /**< 长按4秒已触发标志 */
    uint8_t hold6_fired;     /**< 长按6秒已触发标志 */
    uint8_t hold8_fired;     /**< 长按8秒已触发标志 */
    uint8_t hold10_fired;    /**< 长按10秒已触发标志 */
    uint32_t last_click_key; /**< 上一次点击的按键值 */
    keyboard_event_e event;  /**< 当前事件 */
    uint32_t event_mask;     /**< 事件对应的按键掩码 */
} keyboard_t;

/**
 * @brief  按键扫描结构体（支持矩阵扫描与独立按键两种模式）
 */
typedef struct
{
    uint8_t (*read_col)(uint8_t col_index);            /**< 矩阵扫描：读取列输入 */
    void (*set_row)(uint8_t row_index, uint8_t value); /**< 矩阵扫描：设置行输出 */

    uint8_t (*read_key)(uint8_t key_index); /**< 独立按键：读取单个按键，返回0表示按下 */

    void (*scan_delay)(void); /**< 扫描延时函数 */

    scankey_value_t value; /**< 扫描结果值 */
    uint8_t row_num;       /**< 矩阵行数 */
    uint8_t col_num;       /**< 矩阵列数 */
    uint8_t key_num;       /**< 独立按键数量 */
} scankey_t;
extern scankey_t App_Scankey;
extern keyboard_t App_Keyboard;
void scankey_run(scankey_t *ptr);
void keyboard_run(keyboard_t *keyboard_ptr, uint32_t key);
uint8_t keyboard_get_event(keyboard_t *keyboard_ptr, uint32_t key_mask, keyboard_event_e event);
uint8_t keyboard_get_click(keyboard_t *keyboard_ptr, uint8_t num);
uint8_t keyboard_get_holdtime(keyboard_t *keyboard_ptr, uint32_t time);
uint8_t keyboard_get_key_click(keyboard_t *keyboard_ptr, uint32_t key_mask);
uint8_t keyboard_get_key_pop(keyboard_t *keyboard_ptr, uint32_t key_mask);
void App_Key_Deal(void);

#endif
