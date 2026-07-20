/******************************************************************************
 * @file    key_port.h
 * @brief   KEY硬件端口抽象层（支持多按键扫描）—— SH33F2811 SB0平台
 * @author  zjy
 * @version V1.1
 * @date    2026-07-20
 ******************************************************************************/

#ifndef __KEY_PORT_H__
#define __KEY_PORT_H__

#include "stdint.h"

/**
 * @brief  按键数量（与g_key_hw_table保持一致）
 * @note   KEY_ADDRESS(PA15) + KEY_ADAPTATION(PB0) = 2个独立按键
 */
#define KEY_PORT_MAX 2U

/**
 * @brief  按键编号索引（用于Key_Port_Read的id参数）
 */
#define KEY_ID_ADDRESS     (0U) /**< KEY_ADDRESS    -> PA15 */
#define KEY_ID_ADAPTATION  (1U) /**< KEY_ADAPTATION -> PB0  */

/******************************************************************************
 * @brief   硬件相关接口声明（用户需在此文件内实现）
 ******************************************************************************/
void Key_Init(void);
uint8_t Key_Port_Read(uint8_t id);

#endif /* __KEY_PORT_H__ */
