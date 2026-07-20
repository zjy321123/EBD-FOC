/******************************************************************************
 * @file    test.c
 * @brief   IO测试：按键按下 -> 对应LED闪烁5次（基于BSP逻辑层，非阻塞）
 * @author  zjy
 * @version V1.0
 * @date    2026-07-20
 *
 * @note   硬件映射（见 key_port / led_port）：
 *            KEY_ADDRESS(PA15)    <-> LED_POWER(PC13)
 *            KEY_ADAPTATION(PB0)  <-> LED_STATUS(PA11)
 *
 * @note   设计要点：
 *           1. 非阻塞。所有逻辑放在 1ms 周期任务 IO_Test_Task_1ms() 中，
 *              不占用CPU等待，不影响主循环其它业务。
 *           2. 按键走 scankey_run + keyboard_run 状态机，自带消抖，不直接读电平。
 *           3. LED走 Led_Blink/Led_Task_1ms 软件定时引擎，"5次"=Led_Blink(...,5,...)。
 *           4. 映射关系：按键索引 == LED端口索引（key_port/led_port表顺序一致），
 *              因此 key_mask 的位号直接复用为 LED 掩码位号。
 *
 * @note   用法：
 *           上电调用 IO_Test_Init() 一次；
 *           之后每 1ms 调用 IO_Test_Task_1ms() 一次（放进 SysTick/1ms 节拍）。
 *           若主循环节拍非精确1ms，LED闪烁周期会等比缩放，不影响功能。
 *
 * @note   函数执行时间：单次任务为若干GPIO读+状态机计算，<几十us，
 *          无任何阻塞delay，可在1ms节拍内安全运行。
 ******************************************************************************/

#include "key.h"
#include "key_port.h"
#include "led.h"
#include "test.h"

/**
 * @brief  LED闪烁参数
 */
#define IO_TEST_BLINK_TIMES   (5U)   /**< 闪烁5次 */
#define IO_TEST_BLINK_PERIOD  (200U) /**< 每次亮/灭持续200ms，5次约2s */

/**
 * @brief  按键->LED映射表
 * @note   索引即按键id(KEY_ID_x)，值为对应LED掩码。
 *         key_port 表顺序: [0]=KEY_ADDRESS(PA15), [1]=KEY_ADAPTATION(PB0)
 *         led_port 表顺序: [0]=LED_POWER(PC13),   [1]=LED_STATUS(PA11)
 *         因此按下 KEY_ADDRESS   -> LED_POWER 闪；按下 KEY_ADAPTATION -> LED_STATUS 闪。
 */
static const LED_IdType g_key_to_led_map[KEY_PORT_MAX] = {
    LED_ID_1, /* KEY_ID_ADDRESS    -> LED_POWER  */
    LED_ID_2, /* KEY_ID_ADAPTATION -> LED_STATUS */
};

/**
 * @brief  IO测试初始化
 * @note   完成LED与KEY硬件及逻辑层初始化，必须在调用任务前执行一次
 * @author zjy
 * @date   2026-07-20
 */
void IO_Test_Init(void)
{
    Led_Init(); /* 内部完成 Led_Port_Init() 及全部熄灭 */
    Key_Init(); /* KEY GPIO初始化（上拉输入） */
}

/**
 * @brief  IO测试1ms周期任务
 * @note   需每1ms调用一次。内部完成：按键扫描->事件分发->LED闪烁引擎推进。
 *         无阻塞，执行时间极短。
 * @author zjy
 * @date   2026-07-20
 */
void IO_Test_Task_1ms(void)
{
    /* 1. 推进LED软件定时引擎（闪烁翻转计数在此发生） */
    

    /* 2. 按键扫描 + 状态机（消抖/单击/长按判定） */
    scankey_run(&App_Scankey);
    keyboard_run(&App_Keyboard, App_Scankey.value.buf);

    /* 3. 事件分发：某个按键"单击"则让对应LED闪5次 */
    for (uint8_t i = 0U; i < KEY_PORT_MAX; i++)
    {
        uint32_t key_mask = (1UL << i);

        /* 检测到该按键单击事件（接口内会自动清事件） */
        if (keyboard_get_event(&App_Keyboard, key_mask, KEYBOARD_EVENT_CLICK) != 0U)
        {
            /* 若该LED已在闪则先停止，再重新启动5次，保证每次按下都完整闪5次 */
            Led_StopBlink(g_key_to_led_map[i]);
            Led_Blink(g_key_to_led_map[i], IO_TEST_BLINK_TIMES, IO_TEST_BLINK_PERIOD);
        }
    }
}
