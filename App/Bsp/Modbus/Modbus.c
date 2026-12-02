/******************************************************************************
 * @file    Modbus.c
 * @brief   RS485 串口收发驱动实现 (UART2: PA0=RX, PA2=TX, PA5=DE/EN)
 *          接收:RI 中断 + 环形缓冲。
 *          发送:TI 中断驱动(逐字节写 TDR,发完关 TIE)。
 *          帧边界:1ms 时基 + 字符间隔超时(SER_CHAR_TIMEOUT_MS=3ms)。
 *          收发互斥:发送期间关 RIE 防自发自收。
 * @author  zjy
 * @date    2026-07-23
 ******************************************************************************/

#include "sh33f2811.h"
#include "sh3xf2xx_sb0_rcc.h"
#include "Modbus.h"
#include "sh3xf2xx_sb0_uart.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
/* UART 标志位/中断宏使用标准库定义 (sh3xf2xx_sb0_uart.h):
 *   UART_FLAG_RI / UART_FLAG_TI / UART_FLAG_TC / UART_FLAG_RXOV / UART_FLAG_FE / UART_FLAG_PE
 *   UART_INT_RX  / UART_INT_TX  / UART_INT_TC
 * 寄存器位(CR/FR,见 sh3xf2xx_sb0.h UART_TypeDef):
 *   CR: RIE=bit3 / TIE=bit4 / TCIE=bit5  (UART_INT_RX/TX/TC 对应)
 *   FR: 状态 RI=bit0/TI=bit1/TC=bit2/RXOV=bit4/FE=bit5/PE=bit6 (只读)
 *       清除 RIC=bit16/TCC=bit18/RXOVC=bit20/FEC=bit21/PEC=bit22 (写1清)
 *   RI 可由"读 RDR"或"写 RIC"清除;TC 由"写 TDR"或"写 TCC"清除。
 *   UART_ClearFlag() 已封装为写 FR = flag<<16,直接调用即可。 */

/*===========================================================================*/
/*                     RS485 状态机 (帧边界 + 收发互斥 + 中断发送)              */
/*===========================================================================*/
typedef enum {
    SER_ST_IDLE,           /* 空闲,DE=RX,等待首字节                      */
    SER_ST_RXING,          /* 收帧中,有字节在累积,字符超时计时中         */
    SER_ST_RXDONE,         /* 帧收完(>=最小帧长),待回发                  */
    SER_ST_TXING,          /* 发送中(TI 中断逐字节搬)                    */
    SER_ST_TXDONE,         /* 发送完成,等 TC(移位寄存器清空)后切 DE=RX   */
} ser_state_t;

static ser_state_t s_ser_state = SER_ST_IDLE;

/* 帧缓冲:IDLE→RXING 期间逐字节累积;RXDONE 时拷贝到 s_txbuf 回发 */
static uint8_t  s_frame[64];
static uint16_t s_frame_len;

/* 中断发送缓冲及游标 */
static uint8_t  s_txbuf[256];
static uint16_t s_txlen;
static uint16_t s_txpos;              /* TI ISR 下一字节的下标 */
static volatile uint8_t s_tx_done;    /* 0=发送中, 1=TI 中断发送完成 */

/* 时基:RS485_1msTick() 在主循环 SysTick 块中递增 */
static volatile uint32_t s_tick_ms;
static uint32_t s_last_char_ms;       /* 最后收到字节时的 tick 时间戳 */

#define SER_MIN_FRAME_LEN   4U        /* 小于此长度的帧视为噪声丢弃 */
#define SER_CHAR_TIMEOUT_MS 3U        /* 字符间隔超时(ms):判定帧结束 */

/*===========================================================================*/
/*                              接收环形缓冲                                  */
/*===========================================================================*/
/* 保留环形缓冲作为底层字节存储:ISR 写(生产),状态机/主循环读(消费)。
 * 单生产者单消费者:Cortex-M3 上单字节能保证一致,无需关中断。         */
static struct {
    volatile uint16_t head;
    volatile uint16_t tail;
    uint8_t  buf[RS485_RXBUF_SIZE];
} s_rx;

/* 记录当前波特率,用于发送末字节后计算"安全移出"延时 */
static uint32_t s_baudrate = RS485_DEFAULT_BAUDRATE;

/*===========================================================================*/
/*                          接收缓冲内部操作                                   */
/*===========================================================================*/
/* RX 缓冲:ISR 写(生产),主循环读(消费) */
static void rx_push(uint8_t d)
{
    uint16_t next = (uint16_t)(s_rx.head + 1U) % RS485_RXBUF_SIZE;
    if (next == s_rx.tail) {
        /* 满:丢弃新字节(RXOV 由 ISR 另清),保住已有数据 */
        return;
    }
    s_rx.buf[s_rx.head] = d;
    s_rx.head = next;
}

static int rx_pop(uint8_t *d)
{
    if (s_rx.head == s_rx.tail) {
        return 0;                   /* 空 */
    }
    *d = s_rx.buf[s_rx.tail];
    s_rx.tail = (uint16_t)(s_rx.tail + 1U) % RS485_RXBUF_SIZE;
    return 1;
}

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
/*                              时基                                         */
/*===========================================================================*/
/* 由 Main.c 的 SysTick 1ms 块每毫秒调用一次,为帧超时状态机提供时间基准 */
void RS485_1msTick(void)
{
    s_tick_ms++;

}

static uint32_t ser_elapsed(uint32_t since)
{
    return s_tick_ms - since;          /* uint32 回绕安全 */
}

/*===========================================================================*/
/*                              初始化                                        */
/*===========================================================================*/
void RS485_Init(uint32_t baudrate)
{
    UART_InitTypeDef UART_InitStructure;

    if (baudrate == 0U) {
        baudrate = RS485_DEFAULT_BAUDRATE;
    }
    s_baudrate = baudrate;             /* 供 SendData 计算末字节移出延时 */

    /* 1) 时钟: GPIO(AHB) + UART2(APB0) */
    RCC_WriteEnable();
    RCC->AHBENR.BIT.GPIOEN = 1U;
    RCC_WriteDisable();
    RCC_APB0PeriphClockOnOff(RCC_APB0_UART2, SH_ON);

    /* 2) PA0(RX)、PA2(TX) 复用 UART2 (AF=4),上拉 */
    GPIOA->AFRL.BIT.AFR0    = 4U;
    GPIOA->AFRL.BIT.AFR2    = 4U;
    GPIOA->PUPDR.BIT.PHDR0  = 1U;     /* 上拉 */
    GPIOA->PUPDR.BIT.PHDR2  = 1U;

    /* 3) PA5 (DE/EN) 通用推挽输出,默认接收态 */
    GPIOA->MODER.V32  |=  (1U << RS485_DE_PIN);   /* MODER5=1 输出 (该芯片 MODER 每 pin 1 bit) */
    GPIOA->OTYPER.V32 &= ~(1U << RS485_DE_PIN);   /* OT5=0 推挽 */
    RS485_DE_Rx();                                /* 默认接收 */

    /* 4) UART2 标准模式配置(不开 FIFO) */
    UART_InitStructure.UART_Mode          = UART_Mode_1;                 /* 异步 8 位 */
    UART_InitStructure.UART_BaudRate      = baudrate;
    UART_InitStructure.UART_DataLength    = UART_DataLength_8Bit;
    UART_InitStructure.UART_StopBits      = UART_StopBits_1;
    UART_InitStructure.UART_Parity        = UART_Parity_None;
    UART_InitStructure.UART_Enable        = UART_Enable_Tx | UART_Enable_Rx;
    UART_InitStructure.UART_RX_FIFO_Func  = 0;     /* 标准模式,不开 FIFO */
    UART_InitStructure.UART_TX_FIFO_Func  = 0;
    UART_Init(RS485_UART, &UART_InitStructure);

    /* FER(帧错误接收允许位)置位 -- 与验证过的配置一致 */
    RS485_UART->CR.V32 &= ~UART_CR_FER_Msk;
    RS485_UART->CR.V32 |= ((uint32_t)SH_ENABLE << UART_CR_FER_Pos);

    /* 5) 接收缓冲复位 */
    s_rx.head = s_rx.tail = 0U;

    /* 6) 清收发标志,确保起始状态干净 */
    UART_ClearFlag(RS485_UART, UART_FLAG_RI | UART_FLAG_TI | UART_FLAG_TC
                              | UART_FLAG_RXOV | UART_FLAG_FE | UART_FLAG_PE);

    /* 7) NVIC:UART2 中断。优先级 3(中等,低于 MCM_PWM 等电机 FOC 核心中断) */
    NVIC_ClearPendingIRQ(UART2_IRQn);
    NVIC_SetPriority(UART2_IRQn, 3U);
    NVIC_EnableIRQ(UART2_IRQn);

    /* 8) 使能接收中断(RI);发送为查询方式,TIE/TCIE 不使能 */
    UART_INTConfig(RS485_UART, UART_INT_RX, SH_ENABLE);
    UART_INTConfig(RS485_UART, UART_INT_TX | UART_INT_TC, SH_DISABLE);
}

/*===========================================================================*/
/*                              发送 (查询式,已验证可靠)                      */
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
        /* 等发送保持寄存器空 (TI=1) */
        while (UART_GetFlagStatus(RS485_UART, UART_FLAG_TI) == SH_RESET) {
            CLR_WDT();
        }
        UART_SendData(RS485_UART, pData[i]);
    }

    /* 最后一字节已写入 TDR,但移位寄存器可能还在发。
     * 必须等它完全移出再拉低 DE,否则末字节被截断。
     * 优先等 TC(发送完成),带循环上限防卡死;再补一个"约 1.5 字节时间"
     * 软件延时兜底,确保移位寄存器清空。 */
    {
        uint32_t guard;
        guard = (3000000UL * 15U) / (s_baudrate / 100U) + 1U;   /* ~3 字节时间的循环上限 */
        while (UART_GetFlagStatus(RS485_UART, UART_FLAG_TC) == SH_RESET) {
            CLR_WDT();
            if (--guard == 0U) {
                break;                  /* TC 未置位不卡死,靠下面延时兜底 */
            }
        }
    }
    {
        uint32_t need_us = (15000000UL + s_baudrate - 1UL) / s_baudrate;  /* 1.5 字节时间 */
        DelayUS((uint16_t)need_us);
    }

    RS485_DE_Rx();                      /* 切回收 */
}

void RS485_SendByte(uint8_t ch)
{
    RS485_SendData(&ch, 1U);
}

/*===========================================================================*/
/*                              接收 (中断 + 环形缓冲)                         */
/*===========================================================================*/
int RS485_RecvByte(uint8_t *ch)
{
    /* 从接收环形缓冲取一字节(中断已把字节搬进来),非阻塞 */
    return rx_pop(ch);
}

int RS485_WaitByte(uint8_t *ch, uint16_t timeout_ms)
{
    /* DelayMS 标定为 ms 量级,超时用于帧间隔判定 */
    while (timeout_ms-- > 0U) {
        if (RS485_RecvByte(ch)) {
            return 1;
        }
        DelayMS(1U);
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
/*                    RS485 非阻塞帧回环 (状态机驱动)                          */
/*===========================================================================*/
/* 在主循环中调用,配合 1ms 时基实现帧边界检测。
 * 状态迁移:
 *   IDLE          收环缓→帧缓,有字节→RXING
 *   RXING         继续收;字符超时 SER_CHAR_TIMEOUT_MS 到期→判帧长
 *                  >=SER_MIN_FRAME_LEN→RXDONE, 否则丢弃回 IDLE
 *   RXDONE        关 RX 中断,拷贝到 TX 缓冲,发首字节,开 TI 中断→TXING
 *   TXING         TI ISR 逐字节发送,发完设 s_tx_done→TXDONE
 *   TXDONE        等 TC 移位寄存器空,切 DE=RX,开 RX 中断→IDLE
 */
void RS485_Test(void)
{
    static uint32_t idle_div = 0U;
    static uint32_t cnt = 0U;
    uint8_t ch;

    switch (s_ser_state) {

    /* ---- 空闲:等首字节 ---- */
    case SER_ST_IDLE:
        RS485_DE_Rx();
        while (s_frame_len < sizeof(s_frame) && rx_pop(&ch)) {
            s_frame[s_frame_len++] = ch;
        }
        if (s_frame_len > 0U) {
            s_last_char_ms = s_tick_ms;
            s_ser_state = SER_ST_RXING;
            idle_div = 0U;
        }
        break;

    /* ---- 收帧中:累积字节 + 字符超时判帧尾 ---- */
    case SER_ST_RXING:
        while (s_frame_len < sizeof(s_frame) && rx_pop(&ch)) {
            s_frame[s_frame_len++] = ch;
            s_last_char_ms = s_tick_ms;   /* 每个新字节复位超时 */
        }
        if (ser_elapsed(s_last_char_ms) >= SER_CHAR_TIMEOUT_MS) {
            if (s_frame_len >= SER_MIN_FRAME_LEN) {
                s_ser_state = SER_ST_RXDONE;  /* 有效帧 */
            } else {
                s_frame_len = 0U;              /* 噪声,丢弃 */
                s_ser_state = SER_ST_IDLE;
            }
        }
        break;

    /* ---- 帧收完:准备回发 ---- */
    case SER_ST_RXDONE:
        /* 关 RX 中断,防止收到自己发出的字节 */
        UART_INTConfig(RS485_UART, UART_INT_RX, SH_DISABLE);

        /* 复制帧到 TX 缓冲 */
        (void)memcpy(s_txbuf, s_frame, s_frame_len);
        s_txlen  = s_frame_len;
        s_txpos  = 1U;                     /* 字节 0 已在下方手动发出 */
        s_frame_len = 0U;
        s_tx_done   = 0;

        /* 切 DE 发送,手动发首字节(清 TI),再开 TI 中断即可触发后续发送 */
        RS485_DE_Tx();
        DelayUS(1U);
        UART_SendData(RS485_UART, s_txbuf[0]);
        UART_INTConfig(RS485_UART, UART_INT_TX, SH_ENABLE);
        s_ser_state = SER_ST_TXING;
        break;

    /* ---- 发送中:TI ISR 逐字节搬,发完置 s_tx_done ---- */
    case SER_ST_TXING:
        if (s_tx_done) {
            s_ser_state = SER_ST_TXDONE;
        }
        break;

    /* ---- 发送完成:等 TC(移位寄存器清空)后切回接收 ---- */
    case SER_ST_TXDONE:
        if (UART_GetFlagStatus(RS485_UART, UART_FLAG_TC) != SH_RESET) {
            DelayUS(50U);                  /* 额外安全裕量 */
            RS485_DE_Rx();
            UART_INTConfig(RS485_UART, UART_INT_RX, SH_ENABLE);
            s_ser_state = SER_ST_IDLE;
            idle_div = 0U;
        }
        break;
    }

    /* ---- 总线空闲心跳 (仅在 IDLE 且无帧数据时) ---- */
    if (s_ser_state == SER_ST_IDLE && s_frame_len == 0U) {
        if (++idle_div >= 50000UL) {
            idle_div = 0U;
            cnt++;
            RS485_Printf("RS485 test #%u\r\n", (unsigned)cnt);
        }
    }
}

/*===========================================================================*/
/*                        UART2 中断服务程序                                   */
/*===========================================================================*/
/* else-if 链,一次中断只处理一个标志,优先级:PE > FE > RXOV > RI > TI。
 * RI: 读 RDR 入环形缓冲,记录最后字节时间戳供帧超时判定。
 * TI: 中断驱动发送,逐字节写 TDR,发完关 TIE 并置完成标志。          */
void RS485_UART2_ISR(void)
{
    uint8_t d;

    if (UART_GetFlagStatus(RS485_UART, UART_FLAG_PE) != SH_RESET) {
        UART_ClearFlag(RS485_UART, UART_FLAG_PE);
    }
    else if (UART_GetFlagStatus(RS485_UART, UART_FLAG_FE) != SH_RESET) {
        UART_ClearFlag(RS485_UART, UART_FLAG_FE);
    }
    else if (UART_GetFlagStatus(RS485_UART, UART_FLAG_RXOV) != SH_RESET) {
        UART_ClearFlag(RS485_UART, UART_FLAG_RXOV);
    }
    else if (UART_GetFlagStatus(RS485_UART, UART_FLAG_RI) != SH_RESET) {
        d = UART_ReceiveData8(RS485_UART);   /* 读 RDR 自动清 RI */
        rx_push(d);
        s_last_char_ms = s_tick_ms;          /* 记录时间戳 */
    }
    else if (UART_GetFlagStatus(RS485_UART, UART_FLAG_TI) != SH_RESET) {
        if (s_txpos < s_txlen) {
            UART_SendData(RS485_UART, s_txbuf[s_txpos++]);
        } else {
            /* 全部字节已写入 TDR,关 TI 中断,等 TC 在状态机中处理 */
            UART_INTConfig(RS485_UART, UART_INT_TX, SH_DISABLE);
            s_tx_done = 1;
        }
    }
}
