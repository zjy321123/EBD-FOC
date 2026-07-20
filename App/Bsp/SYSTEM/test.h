/******************************************************************************
 * @file    test.h
 * @brief   IO测试接口声明（按键->对应LED闪烁5次）
 * @author  zjy
 * @version V1.0
 * @date    2026-07-20
 *
 * @note   硬件映射：
 *            KEY_ADDRESS(PA15)    <-> LED_POWER(PC13)
 *            KEY_ADAPTATION(PB0)  <-> LED_STATUS(PA11)
 *          上电调用 IO_Test_Init() 一次；之后每 1ms 调用 IO_Test_Task_1ms() 一次。
 ******************************************************************************/

#ifndef __TEST_H__
#define __TEST_H__

#include "stdint.h"

/**
 * @brief  IO测试初始化（LED + KEY硬件及逻辑层）
 * @note   必须在调用周期任务前执行一次
 */
void IO_Test_Init(void);

/**
 * @brief  IO测试1ms周期任务
 * @note   需每1ms调用一次，内部非阻塞
 *         - 按键扫描+状态机消抖，检测"单击"事件
 *         - 检测到某按键单击 -> 对应LED闪烁5次（200ms亮/灭）
 */
void IO_Test_Task_1ms(void);

#endif /* __TEST_H__ */
