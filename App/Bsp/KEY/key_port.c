/******************************************************************************
 * @file    key_port.c
 * @brief   KEY GPIO 底层驱动实现（支持高/低电平按下配置）-- SH33F2811 SB0平台
 * @author  zjy
 * @version V1.1
 * @date    2026-07-20
 * @note    依赖Sinowealth SH3xF2xx SB0标准外设库：
 *            - sh3xf2xx_sb0_gpio.h（GPIO_Init/GPIO_ReadInputDataBit等）
 *            - sh3xf2xx_sb0_rcc.h （RCC_AHBPeriphClockOnOff时钟使能）
 *          工程需将 sh3xf2xx_sb0_gpio.c 加入编译。
 ******************************************************************************/

#include "key_port.h"
#include "sh3xf2xx_sb0_rcc.h"
#include "sh3xf2xx_sb0_gpio.h"

/**
 * @brief  按键硬件配置结构体定义
 */
typedef struct
{
    GPIO_TypeDef *port;   /**< GPIO端口 */
    uint16_t pin;         /**< GPIO引脚 */
    uint8_t active_level; /**< 按下电平: 1=高电平按下, 0=低电平按下 */
} KeyPortConfigType;

/**
 * @brief  按键硬件映射表（按硬件修改active_level）
 * @note   SB0芯片内部仅有上拉(GPIO_PuPd_UP)，无下拉；
 *         高电平按下时需外部下拉电阻，此处配置为NOPULL。
 */
static const KeyPortConfigType g_key_hw_table[KEY_PORT_MAX] = {
    {GPIOA, GPIO_Pin_15, 0U}, /* [KEY_ID_ADDRESS]    PA15 低电平按下 */
    {GPIOB, GPIO_Pin_0,  0U}, /* [KEY_ID_ADAPTATION] PB0  低电平按下 */
};

/**
 * @brief  KEY GPIO初始化
 * @note   按下为低电平时配置上拉，按下为高电平时配置无拉（需外部下拉）
 * @author zjy
 * @date   2026-07-20
 */
void Key_Init(void)
{
    GPIO_InitTypeDef gpio_init = {0};

    /* SB0平台GPIOA/B/C共用一个时钟使能位 */
    RCC_AHBPeriphClockOnOff(RCC_AHB_GPIO, SH_ENABLE);

    gpio_init.GPIO_Mode = GPIO_Mode_IN;
    gpio_init.GPIO_OType = GPIO_OType_PP; /* 输入模式下不使用，保持有效值 */
    gpio_init.GPIO_IE = GPIO_IE_EN;       /* 使能输入缓冲，否则读取不到引脚电平 */

    for (uint8_t i = 0U; i < KEY_PORT_MAX; i++)
    {
        gpio_init.GPIO_Pin = g_key_hw_table[i].pin;
        gpio_init.GPIO_PuPd = (g_key_hw_table[i].active_level == 1U)
                                  ? GPIO_PuPd_NOPULL
                                  : GPIO_PuPd_UP;
        GPIO_Init(g_key_hw_table[i].port, &gpio_init);
    }
}

/**
 * @brief  读取指定按键当前状态
 * @param  id: 按键编号（从0开始）
 * @retval 1 表示按下，0 表示未按下
 * @author zjy
 * @date   2026-07-20
 */
uint8_t Key_Port_Read(uint8_t id)
{
    if (id >= KEY_PORT_MAX)
    {
        return 0U;
    }

    const KeyPortConfigType *p_key = &g_key_hw_table[id];
    uint8_t pin_state = GPIO_ReadInputDataBit(p_key->port, p_key->pin); /* Bit_SET / Bit_RESET */
    return (p_key->active_level == 1U)
               ? ((pin_state == Bit_SET) ? 1U : 0U)
               : ((pin_state == Bit_RESET) ? 1U : 0U);
}
