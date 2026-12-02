/******************************************************************************
 * @file    led_port.c
 * @brief   LED GPIO 底层驱动实现（支持高/低电平点亮配置）-- SH33F2811 SB0平台
 * @author  ZJY
 * @version V1.2
 * @date    2026-07-20
 * @note    依赖Sinowealth SH3xF2xx SB0标准外设库：
 *            - sh3xf2xx_sb0_gpio.h（GPIO_Init/GPIO_WriteBits/GPIO_ToggleBits等）
 *            - sh3xf2xx_sb0_rcc.h （RCC_AHBPeriphClockOnOff时钟使能）
 *          工程需将 sh3xf2xx_sb0_gpio.c 加入编译。
 ******************************************************************************/

#include "led_port.h"
#include "sh3xf2xx_sb0_rcc.h"
#include "sh3xf2xx_sb0_gpio.h"

/**
 * @brief  LED硬件配置结构体定义
 */
typedef struct
{
    GPIO_TypeDef *port;   /**< GPIO端口 */
    uint16_t pin;         /**< GPIO引脚 */
    uint8_t active_level; /**< 点亮电平: 1=高电平点亮, 0=低电平点亮 */
} LedPortConfigType;

/**
 * @brief  LED硬件映射表（按硬件修改active_level）
 */
static const LedPortConfigType g_led_hw_table[LED_PORT_MAX] = {
    {GPIOC, GPIO_Pin_0, 0U}, /* [LED_ID_POWER] PC0，V07 的 LED1 / TP30，低电平点亮 */
    {GPIOA, GPIO_Pin_11, 0U}, /* [LED_ID_STATUS] PA11 低电平点亮 */
};

static BitAction Led_Port_GetActiveBitAction(uint8_t active_level)
{
    return (active_level == 1U) ? Bit_SET : Bit_RESET;
}

static BitAction Led_Port_GetInactiveBitAction(uint8_t active_level)
{
    return (active_level == 1U) ? Bit_RESET : Bit_SET;
}

/**
 * @brief  LED GPIO初始化
 * @note    配置输出模式，默认熄灭状态
 * @author  zjy
 * @date    2026-07-20
 */
void Led_Port_Init(void)
{
    GPIO_InitTypeDef gpio_init = {0};

    /* SB0平台GPIOA/B/C共用一个时钟使能位 */
    RCC_AHBPeriphClockOnOff(RCC_AHB_GPIO, SH_ON);

    gpio_init.GPIO_Mode = GPIO_Mode_OUT;
    gpio_init.GPIO_OType = GPIO_OType_PP;
    gpio_init.GPIO_IE = GPIO_IE_DIS; /* 输出模式下关闭输入缓冲 */
    gpio_init.GPIO_PuPd = GPIO_PuPd_NOPULL;

    for (uint8_t i = 0U; i < LED_PORT_MAX; i++)
    {
        gpio_init.GPIO_Pin = g_led_hw_table[i].pin;
        GPIO_Init(g_led_hw_table[i].port, &gpio_init);
        /* 初始化为熄灭状态 */
        GPIO_WriteBits(g_led_hw_table[i].port,
                       g_led_hw_table[i].pin,
                       Led_Port_GetInactiveBitAction(g_led_hw_table[i].active_level));
    }
}

/**
 * @brief  打开指定掩码对应的LED
 * @param  led_mask: 多个LED的按位掩码，可同时操作多个LED
 * @author zjy
 * @date   2026-07-20
 */
void Led_Port_On(uint32_t led_mask)
{
    for (uint32_t i = 0U; i < LED_PORT_MAX; i++)
    {
        if (led_mask & (1U << i))
        {
            const LedPortConfigType *p_led = &g_led_hw_table[i];
            GPIO_WriteBits(p_led->port, p_led->pin, Led_Port_GetActiveBitAction(p_led->active_level));
        }
    }
}

/**
 * @brief  关闭指定掩码对应的LED
 * @author zjy
 * @date   2026-07-20
 */
void Led_Port_Off(uint32_t led_mask)
{
    for (uint32_t i = 0U; i < LED_PORT_MAX; i++)
    {
        if (led_mask & (1U << i))
        {
            const LedPortConfigType *p_led = &g_led_hw_table[i];
            GPIO_WriteBits(p_led->port, p_led->pin, Led_Port_GetInactiveBitAction(p_led->active_level));
        }
    }
}

/**
 * @brief  翻转指定掩码对应的LED
 * @author zjy
 * @date   2026-07-20
 */
void Led_Port_Toggle(uint32_t led_mask)
{
    for (uint32_t i = 0U; i < LED_PORT_MAX; i++)
    {
        if (led_mask & (1U << i))
        {
            const LedPortConfigType *p_led = &g_led_hw_table[i];
            GPIO_ToggleBits(p_led->port, p_led->pin);
        }
    }
}

/**
 * @brief  读取LED当前状态
 * @retval 1 表示亮，0 表示灭
 * @author zjy
 * @date   2026-07-20
 */
uint8_t Led_Port_Read(uint8_t id)
{
    if (id >= LED_PORT_MAX)
    {
        return 0U;
    }

    const LedPortConfigType *p_led = &g_led_hw_table[id];
    /* 输出引脚读取ODR输出寄存器状态 */
    uint8_t pin_state = GPIO_ReadOutputDataBit(p_led->port, p_led->pin); /* Bit_SET / Bit_RESET */
    return (p_led->active_level == 1U)
               ? ((pin_state == Bit_SET) ? 1U : 0U)
               : ((pin_state == Bit_RESET) ? 1U : 0U);
}
