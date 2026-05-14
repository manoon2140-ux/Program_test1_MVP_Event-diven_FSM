#include "main.h"
#include "Cluster.h"
#include "cmsis_os2.h"
#include "GUI_Event.h"

#define SWITCH_POLL_MS        10U
#define SWITCH_DEBOUNCE_TICKS 3U
#define SWITCH_PRESSED_LEVEL  GPIO_PIN_SET

osMessageQueueId_t myQueue01Handle;
osMessageQueueAttr_t GUI_Event_Attr_1 =
{
    .name = "GUI_Event1"
};

osMessageQueueId_t myQueue02Handle;
osMessageQueueAttr_t GUI_Event_Attr_2 =
{
    .name = "GUI_Event2"
};

typedef enum
{
    SWITCH_STATE_RELEASED = 0,    //ปุ่มยังไม่ถูกกด หรือ ปล่อยปุ่มอยู่
    SWITCH_STATE_PRESS_DEBOUNCE,  //เริ่มกด แต่ยังไม่แน่ใจว่ากดจริงหรือเด้ง
    SWITCH_STATE_PRESSED,		  //กดจริงแล้ว และกดค้างอยู่
    SWITCH_STATE_RELEASE_DEBOUNCE //เริ่มปล่อยปุ่มแล้ว แต่ยังไม่แน่ใจว่าปล่อยจริง
} SwitchState_t;

static uint16_t count = 0U;
static SwitchState_t switchState = SWITCH_STATE_RELEASED;
static uint8_t debounceTicks = 0U;

static bool Switch_IsPressed(void)
{
    return HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_13) == SWITCH_PRESSED_LEVEL;
}

static void SendCountEvent(GUI_EVENT_ID_t id)
{
    GUI_EVENT_t gui_event;

    gui_event.ID = id;
    gui_event.Data.Count_tigger.Count_data = count;

    if (myQueue01Handle != NULL)
    {
        if (osMessageQueuePut(myQueue01Handle, &gui_event, 0U, 0U) != osOK)
        {
            GUI_EVENT_t dropped_event;

            (void)osMessageQueueGet(myQueue01Handle, &dropped_event, 0U, 0U);
            (void)osMessageQueuePut(myQueue01Handle, &gui_event, 0U, 0U);
        }
    }
}

static void ProcessSwitchFsm(void)
{
    const bool isPressed = Switch_IsPressed();

    switch (switchState)
    {
    case SWITCH_STATE_RELEASED:
        if (isPressed)
        {
            debounceTicks = 0U;
            switchState = SWITCH_STATE_PRESS_DEBOUNCE;
        }
        break;

    case SWITCH_STATE_PRESS_DEBOUNCE:
        if (isPressed)
        {
            debounceTicks++;
            if (debounceTicks >= SWITCH_DEBOUNCE_TICKS)
            {
                count++;
                SendCountEvent(UPDATE_COUNT);
                switchState = SWITCH_STATE_PRESSED;
            }
        }
        else
        {
            switchState = SWITCH_STATE_RELEASED;
        }
        break;

    case SWITCH_STATE_PRESSED:
        if (!isPressed)
        {
            debounceTicks = 0U;
            switchState = SWITCH_STATE_RELEASE_DEBOUNCE;
        }
        break;

    case SWITCH_STATE_RELEASE_DEBOUNCE:
        if (!isPressed)
        {
            debounceTicks++;
            if (debounceTicks >= SWITCH_DEBOUNCE_TICKS)
            {
                switchState = SWITCH_STATE_RELEASED;
            }
        }
        else
        {
            switchState = SWITCH_STATE_PRESSED;
        }
        break;

    default:
        switchState = SWITCH_STATE_RELEASED;
        debounceTicks = 0U;
        break;
    }
}

static void ProcessUiEvents(void)
{
    GUI_EVENT_RESET_t event_ui_reset;

    if (myQueue02Handle == NULL)
    {
        return;
    }

    while (osMessageQueueGet(myQueue02Handle, &event_ui_reset, 0U, 0U) == osOK)
    {
        if (event_ui_reset == READ_STATE_RESET_UI)
        {
            count = 0U;
            SendCountEvent(RESET_COUNT);
        }
    }
}

void Cluster_Init(void)
{
    if (myQueue01Handle == NULL)
    {
        myQueue01Handle = osMessageQueueNew(8U, sizeof(GUI_EVENT_t), &GUI_Event_Attr_1);
    }

    if (myQueue02Handle == NULL)
    {
        myQueue02Handle = osMessageQueueNew(8U, sizeof(GUI_EVENT_RESET_t), &GUI_Event_Attr_2);
    }
}

void StartDefaultTask(void *argument)
{
    (void)argument;

    Cluster_Init();

    for (;;)
    {
        ProcessSwitchFsm();
        ProcessUiEvents();
        osDelay(SWITCH_POLL_MS);
    }
}
