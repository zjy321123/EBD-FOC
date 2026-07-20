#include "control.h"
#include "led.h"
#include "key.h"
#include "SEGGER_RTT.h"
static void App_Key_HandleByKey(scankey_value_t key_value, keyboard_event_e event)
{
    if (key_value.bit.key1)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "KEY1_BOARD_EVENT_CLICK\r\n");
            Led_Blink(LED_ID_1, 5, 200);
            break;
        default:
            break;
        }
    }
    else if (key_value.bit.key2)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "KEY2_BOARD_EVENT_CLICK\r\n");
            Led_Blink(LED_ID_2, 5, 200);
            break;
        default:
            break;
        }
    }
}
void App_Key_Deal(void)
{
    keyboard_event_e event;
    scankey_value_t key_value;

    event = App_Keyboard.event;
    if (event != KEYBOARD_EVENT_NONE)
    {
        key_value.buf = App_Keyboard.event_mask;
        App_Keyboard.event = KEYBOARD_EVENT_NONE;
        App_Keyboard.event_mask = KEY_NONE_VALUE;
        App_Key_HandleByKey(key_value, event);
    }
}
/**
 * @brief  1ms周期任务
 * @note   需每1ms调用一次。。
 * @author zjy
 * @date   2026-07-20
 */
void Control_task(void)
{
    Led_Task_1ms();
    scankey_run(&App_Scankey);
    keyboard_run(&App_Keyboard, App_Scankey.value.buf);
}