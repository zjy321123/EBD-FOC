/******************************************************************************
 * @file    SEGGER_port.c
 * @brief   SEGGER_PORT模块逻辑层实现（支持多通道掩码控制）
 * @author  zjy
 * @version V1.3  增加RTT浮点数打印功能
 * @date    2026-06-17
 ******************************************************************************/
#include "SEGGER_port.h"
#include "SEGGER_RTT.h"

void RTT_Init(void)
{
    // 初始化RTT
    SEGGER_RTT_Init();
    // 可选：设置缓冲区大小1024,参数0表示使用RTT通道0
    // SEGGER_RTT_SetBuffer(0, NULL, NULL, 1024);ch:12.5,18,30\n
    // SEGGER_RTT_SetBuffer(0, "ch:0,\n", 5);
}

// 基础打印（类似printf）
// SEGGER_RTT_printf(0, "RTT Debug: System initialized at %d ms\r\n", SystemCoreClock / 1000);
// 通道0,通道1打印波形
// SEGGER_RTT_printf(0, "ch:%d,%d\n", (int)motor->speed_rpm, (int)motor->speed_target_rpm);
// 浮点型通道0,1,2打印波形
// SEGGER_RTT_printf(0, "ch:%f,%f,%f\n",
//                   rtU.Iq_ref,
//                   rtY.Iq,
//                   rtU.theta);
