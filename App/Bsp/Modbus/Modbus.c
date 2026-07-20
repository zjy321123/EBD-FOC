/******************************************************************************
 * @file    Modbus.c
 * @brief   RS485 串口收发驱动实现 (UART2: PA0=RX, PA2=TX, PA5=DE/EN)
 * @author  zjy
 * @date    2026-07-20
 ******************************************************************************/

#include "CONFIG.H"
#include "Modbus.h"
#include <stdio.h>
#include <stdarg.h>

/* UART FR 标志位 (见 sh3xf2xx_sb0_uart.h):
 *   RI=bit0 收到数据, TI=bit1 发送保持寄存器空, TC=bit2 发送完成(移位寄存器空) */
#define RS485_FLAG_RI   (1U << 0)
#define RS485_FLAG_TI   (1U << 1)
#define RS485_FLAG_TC   (1U << 2)

/* 记录当前波特率,用于发送末字节后计算"安全移出"延时 */
static uint32_t s_baudrate = RS485_DEFAULT_BAUDRATE;

/*===========================================================================*/
/*                              DE 方向控制                                   */
/*===========================================================================*/
void RS485_DE_Tx(void)
{
#if (RS485_DE_TX_LEVEL == 1U)
    RS485_DE_PORT->ODR |=  (1U << RS485_DE_PIN);   /* PA5 = 高 -> 发送 */
#else
    RS485_DE_PORT->ODR &= ~(1U << RS485_DE_PIN);   /* PA5 = 低 -> 发送 */
#endif
}

void RS485_DE_Rx(void)
{
#if (RS485_DE_TX_LEVEL == 1U)
    RS485_DE_PORT->ODR &= ~(1U << RS485_DE_PIN);   /* PA5 = 低 -> 接收 */
#else
    RS485_DE_PORT->ODR |=  (1U << RS485_DE_PIN);   /* PA5 = 高 -> 接收 */
#endif
}

/*===========================================================================*/
/*                              初始化                                        */
/*===========================================================================*/
void RS485_Init(uint32_t baudrate)
{
    uint32_t module_clk;
    uint32_t sbrt;
    uint32_t fine;

    if (baudrate == 0U) {
        baudrate = RS485_DEFAULT_BAUDRATE;
    }
    s_baudrate = baudrate;             /* 供 SendData 计算末字节移出延时 */

    /* 1) 时钟: GPIO(AHB) + UART2(APB0) */
    RCC_WriteEnable();
    RCC->AHBENR.BIT.GPIOEN   = 1U;
    RCC->APB0ENR.BIT.UART2EN = 1U;
    RCC_WriteDisable();

    /* 2) PA0(RX)、PA2(TX) 复用 UART2 (AF=4),上拉 */
    GPIOA->AFRL.BIT.AFR0    = 4U;
    GPIOA->AFRL.BIT.AFR2    = 4U;
    GPIOA->PUPDR.BIT.PHDR0  = 1U;     /* 上拉 */
    GPIOA->PUPDR.BIT.PHDR2  = 1U;

    /* 3) PA5 (DE/EN) 通用推挽输出,默认接收态 */
    GPIOA->MODER.V32  |=  (1U << RS485_DE_PIN);   /* MODER5=1 输出 (该芯片 MODER 每 pin 1 bit) */
    GPIOA->OTYPER.V32 &= ~(1U << RS485_DE_PIN);   /* OT5=0 推挽 */
    RS485_DE_Rx();                                 /* 默认接收 */

    /* 4) UART2 波特率 (与 retarget 同款公式: 16x 过采样) */
    module_clk = (SYS_CLK >> CLK_APB0);
    sbrt = module_clk / 16U / baudrate - 1U;
    fine = module_clk / baudrate - (16U * (sbrt + 1U));

    RS485_UART->CR.BIT.SBRTEN = 1U;
    RS485_UART->CR.BIT.SM     = 1U;     /* 模式1: 异步 8 位 */
    RS485_UART->BRT.BIT.SBRT  = sbrt;
    RS485_UART->BRT.BIT.BFINE = fine;

    RS485_UART->FR.BIT.RIC = 1U;        /* 清接收标志 */
    RS485_UART->CR.BIT.RIE = 0U;        /* 查询方式,不开中断 */
    RS485_UART->CR.BIT.TIE = 0U;
    RS485_UART->CR.BIT.REN = 1U;        /* 使能接收 */
    RS485_UART->CR.BIT.TEN = 1U;        /* 使能发送 */
}

/*===========================================================================*/
/*                              发送                                          */
/*===========================================================================*/
void RS485_SendData(const uint8_t *pData, uint16_t len)
{
    uint16_t i;

    if ((pData == NULL) || (len == 0U)) {
        return;
    }

    RS485_DE_Tx();                      /* 切发送 */
    DelayUS(1U);                        /* 给收发器 DE 建立时间 */

    for (i = 0U; i < len; i++) {
        while ((RS485_UART->FR.V32 & RS485_FLAG_TI) == 0U) {   /* 等发送保持寄存器空 */
            CLR_WDT();
        }
        RS485_UART->TDR.BIT.TDR = pData[i];
    }

    /* 最后一字节已写入 TDR,但移位寄存器可能还在发。
     * 必须等它完全移出再拉低 DE,否则末字节被截断。
     * 该芯片 TC 标志语义不稳(可能不置位会卡死),故采用:
     *   优先等 TC(若能置位则提前退出),带循环上限防卡死;
     *   再补一个"约 1.5 字节时间"的软件延时兜底,确保移位寄存器清空。 */
    {
        uint32_t guard;
        /* TC 等待循环上限:按 ~3 字节时间计循环次数(DelayUS 内部约 1us/iter 量级) */
        guard = (3000000UL * 15U) / (s_baudrate / 100U) + 1U;
        while ((RS485_UART->FR.V32 & RS485_FLAG_TC) == 0U) {
            CLR_WDT();
            if (--guard == 0U) {
                break;                  /* TC 未置位,不卡死,靠下面延时兜底 */
            }
        }
    }
    /* 软件延时兜底:1 字节 = 10 bit,1.5 字节时间(us) = 15*1e6/baud
     * TI=1 只保证 TDR 空,移位寄存器还需约 1 字节时间发完,留 0.5 字节余量 */
    {
        uint32_t need_us = (15000000UL + s_baudrate - 1UL) / s_baudrate;
        DelayUS((uint16_t)need_us);
    }

    RS485_DE_Rx();                      /* 切回收 */
}

void RS485_SendByte(uint8_t ch)
{
    RS485_SendData(&ch, 1U);
}

/*===========================================================================*/
/*                              接收                                          */
/*===========================================================================*/
int RS485_RecvByte(uint8_t *ch)
{
    if ((RS485_UART->FR.V32 & RS485_FLAG_RI) != 0U) {
        *ch = (uint8_t)RS485_UART->RDR.BIT.RDR;
        RS485_UART->FR.BIT.RIC = 1U;    /* 清接收标志 */
        return 1;
    }
    return 0;
}

int RS485_WaitByte(uint8_t *ch, uint16_t timeout_ms)
{
    /* DelayUS 标定为粗略量级,这里按"约 1ms"计数,超时只是近似,够帧间隔判定用 */
    while (timeout_ms-- > 0U) {
        if (RS485_RecvByte(ch)) {
            return 1;
        }
        DelayUS(1000U);
    }
    return 0;
}

uint16_t RS485_RecvData(uint8_t *buf, uint16_t max, uint16_t gap_ms)
{
    uint16_t n = 0U;
    uint8_t  ch;
    uint32_t first_to;

    if ((buf == NULL) || (max == 0U)) {
        return 0U;
    }

    /* 等第一个字节:给 4 倍间隔超时,避免总线空闲时立即返回 */
    first_to = (uint32_t)gap_ms * 4U;
    if (first_to > 0xFFFFU) {
        first_to = 0xFFFFU;
    }
    if (!RS485_WaitByte(&ch, (uint16_t)first_to)) {
        return 0U;
    }
    buf[n++] = ch;

    /* 后续字节:字符间隔超过 gap_ms 视为帧结束 */
    while (n < max) {
        if (RS485_WaitByte(&ch, gap_ms)) {
            buf[n++] = ch;
        } else {
            break;
        }
    }
    return n;
}

/*===========================================================================*/
/*                        printf 风格发送                                      */
/*===========================================================================*/
void RS485_Printf(const char *fmt, ...)
{
    static char buf[RS485_PRINTF_BUF_SIZE];   /* static 避免占栈;非可重入,单线程使用 */
    va_list ap;
    int len;

    va_start(ap, fmt);
    len = vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    if (len > 0) {
        if (len > (int)sizeof(buf)) {
            len = (int)sizeof(buf);           /* 截断保护 */
        }
        RS485_SendData((const uint8_t *)buf, (uint16_t)len);
    }
}

/*===========================================================================*/
/*                        简单测试                                            */
/*===========================================================================*/
void RS485_Test(void)
{
    static uint32_t div = 0U;
    static uint32_t cnt = 0U;
    uint8_t ch;

    /* 非阻塞回环:收到什么回发什么,验证 485 收发双向链路 */
    while (RS485_RecvByte(&ch)) {
        RS485_SendByte(ch);
    }

    /* 周期性 Printf 心跳:软计数器分频,值视主循环速度而定,可调 */
    if (++div >= 2000000UL) {
        div = 0U;
        cnt++;
        RS485_Printf("RS485 test #%u\r\n", (unsigned)cnt);
    }
}
