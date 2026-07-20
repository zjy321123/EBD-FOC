/*#include "command.h"
#include "key.h"
#include "led.h"
#include "buzzer.h"
#include "SEGGER_RTT.h"

static void App_Key_HandleByKey(scankey_value_t key_value, keyboard_event_e event)
{
    if (key_value.bit.key1 && key_value.bit.key2 && key_value.bit.key3)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1+Key2 Pop\r\n");
            break;
        default:
            break;
        }
    }
    else if (key_value.bit.key1 && key_value.bit.key2)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key1 Pop\r\n");
            break;
        default:
            break;
        }
    }
    else if (key_value.bit.key1 && key_value.bit.key3)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key0+Key2 Pop\r\n");
            break;
        default:
            break;
        }
    }
    else if (key_value.bit.key2 && key_value.bit.key3)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key1+Key2 Pop\r\n");
            break;
        default:
            break;
        }
    }
    else if (key_value.bit.key1)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key0 Pop\r\n");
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
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key1 Pop\r\n");
            break;
        default:
            break;
        }
    }
    else if (key_value.bit.key3)
    {
        switch (event)
        {
        case KEYBOARD_EVENT_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Click\r\n");
            break;
        case KEYBOARD_EVENT_DOUBLE_CLICK:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Double Click\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Hold 2s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Hold 4s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Hold 6s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Hold 8s\r\n");
            break;
        case KEYBOARD_EVENT_HOLD_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Hold 10s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_2S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Release After 2s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_4S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Release After 4s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_6S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Release After 6s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_8S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Release After 8s\r\n");
            break;
        case KEYBOARD_EVENT_RELEASE_AFTER_10S:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Release After 10s\r\n");
            break;
        case KEYBOARD_EVENT_POP:
            SEGGER_RTT_printf(0, "JLINKRTT Key2 Pop\r\n");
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

void while(1)
{
    App_Key_Deal();
}
*/