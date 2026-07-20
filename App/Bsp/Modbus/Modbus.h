/******************************************************************************
 * @file    Modbus.h
 * @brief   RS485 串口收发驱动 (UART2: PA0=RX, PA2=TX, PA5=DE/EN)
 * @note    查询方式收发,带 485 方向(DE)自动控制,支持 printf 风格发送。
 *          RS485_Init() 必须在 Peripherals_InitCfg() 之后调用。
 * @author  zjy
 * @date    2026-07-20
 ******************************************************************************/
#ifndef __MODBUS_H
#define __MODBUS_H

#include <stdint.h>

/* ===================== RS485 硬件配置 (按需修改) ===================== */
/* UART2: PA0=RX, PA2=TX (AF=4) ;  PA5=DE/EN 方向控制脚 */
#define RS485_UART              UART2
#define RS485_DE_PORT           GPIOA
#define RS485_DE_PIN            5U          /* PA5 */

/* EN 有效电平:
 *   1 = 高电平发送 / 低电平接收  (常见收发器,如 MAX485 的 DE 高有效)
 *   0 = 低电平发送 / 高电平接收  (若你的 EN 脚低有效则改为 0) */
#define RS485_DE_TX_LEVEL       1U

/* RS485_Init(0) 时使用的默认波特率 */
#define RS485_DEFAULT_BAUDRATE  115200U
/* RS485_Printf 内部格式化缓冲区大小 */
#define RS485_PRINTF_BUF_SIZE   128U
/* ========================================================================== */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  初始化 RS485 (UART2 + PA5_DE 方向脚)
 * @param  baudrate: 波特率,传 0 使用 RS485_DEFAULT_BAUDRATE
 * @note   必须在 Peripherals_InitCfg() 之后调用
 */
void     RS485_Init(uint32_t baudrate);

/** @brief 切发送态 (DE=发送有效) */
void     RS485_DE_Tx(void);
/** @brief 切接收态 (DE=接收有效) */
void     RS485_DE_Rx(void);

/** @brief 发送一串数据 (自动控制 DE,发完自动切回收态) */
void     RS485_SendData(const uint8_t *pData, uint16_t len);
/** @brief 发送单字节 (等价 RS485_SendData(&ch,1),连续发请用 RS485_SendData) */
void     RS485_SendByte(uint8_t ch);

/** @brief 非阻塞读一字节,返回 1=收到,0=无数据 */
int      RS485_RecvByte(uint8_t *ch);
/** @brief 阻塞读一字节带超时,返回 1=收到,0=超时 */
int      RS485_WaitByte(uint8_t *ch, uint16_t timeout_ms);
/** @brief 收一帧:字符间隔超过 gap_ms 视为帧结束,返回收到的字节数 */
uint16_t RS485_RecvData(uint8_t *buf, uint16_t max, uint16_t gap_ms);

/** @brief printf 风格发送 (整包一次发出,只切一次 DE) */
void     RS485_Printf(const char *fmt, ...);

/** @brief 简单测试:非阻塞回环 + 周期性 Printf 心跳,放主循环里调用 */
void     RS485_Test(void);

#ifdef __cplusplus
}
#endif

#endif /* __MODBUS_H */
