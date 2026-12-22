#include "global.h"
#include "event_data.h"
#include "menu.h"
#include "map_name_popup.h"
#include "region_map.h"
#include "task.h"

// static functions
static void Task_MapNamePopUpWindow(u8 taskId);
static void ShowMapNamePopUpWindow(void);

// EWRAM
static EWRAM_DATA u8 sPopupTaskId = 0;

static bool8 UNUSED StartMenu_ShowMapNamePopup(void)
{
    CloseMenu();
    ShowMapNamePopup();
    return TRUE;
}

// States and data defines for Task_MapNamePopUpWindow
enum {
    STATE_SLIDE_IN,
    STATE_WAIT,
    STATE_SLIDE_OUT,
    STATE_ERASE = 4,
};

#define POPUP_OFFSCREEN_Y  32
#define POPUP_SLIDE_SPEED  2

#define tState         data[0]
#define tOnscreenTimer data[1]
#define tYOffset       data[2]
#define tIncomingPopUp data[3]

void ShowMapNamePopup(void)
{
    if (FlagGet(FLAG_HIDE_MAP_NAME_POPUP) != TRUE)
    {
        if (!FuncIsActiveTask(Task_MapNamePopUpWindow))
        {
            // New pop up window
            sPopupTaskId = CreateTask(Task_MapNamePopUpWindow, 90);
            REG_BG0VOFS = POPUP_OFFSCREEN_Y;
            ShowMapNamePopUpWindow();
            gTasks[sPopupTaskId].tState = STATE_SLIDE_IN;
            gTasks[sPopupTaskId].tYOffset = POPUP_OFFSCREEN_Y;
        }
        else
        {
            // There's already a pop up window running.
            // Hurry the old pop up offscreen so the new one can appear.
            if (gTasks[sPopupTaskId].tState != STATE_SLIDE_OUT)
                gTasks[sPopupTaskId].tState = STATE_SLIDE_OUT;
            gTasks[sPopupTaskId].tIncomingPopUp = TRUE;
        }
    }
}

static void Task_MapNamePopUpWindow(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case STATE_SLIDE_IN:
        // Slide the window onscreen.
        task->tYOffset -= POPUP_SLIDE_SPEED;
        if (task->tYOffset <= 0 )
        {
            task->tState = STATE_WAIT;
            gTasks[sPopupTaskId].tOnscreenTimer = 0;
        }
        break;
    case STATE_WAIT:
        // Wait while the window is fully onscreen.
        if (++task->tOnscreenTimer > 120)
        {
            task->tOnscreenTimer = 0;
            task->tState = STATE_SLIDE_OUT;
        }
        break;
    case STATE_SLIDE_OUT:
        // Slide the window offscreen.
        task->tYOffset += POPUP_SLIDE_SPEED;
        if (task->tYOffset >= POPUP_OFFSCREEN_Y)
        {
            if (task->tIncomingPopUp)
            {
                // Draw the incoming pop up before sliding it onscreen.
                ShowMapNamePopUpWindow();
                task->tState = STATE_SLIDE_IN;
                task->tIncomingPopUp = FALSE;
            }
            else
            {
                task->tState = STATE_ERASE;
                return;
            }
        }
        break;
    case STATE_ERASE:
        HideMapNamePopUpWindow();
        return;
    }

    REG_BG0VOFS = task->tYOffset;
}

void HideMapNamePopUpWindow(void)
{
    if (FuncIsActiveTask(Task_MapNamePopUpWindow))
    {
        Menu_LoadStdFrameGraphics();
        Menu_EraseWindowRect(0, 0, 13, 3);
        REG_BG0VOFS = 0;
        DestroyTask(sPopupTaskId);
    }
}

static void ShowMapNamePopUpWindow(void)
{
    u8 mapDisplayHeader[20];

    Menu_LoadStdFrameGraphicsOverrideStyle(0);
    GetMapName(mapDisplayHeader, gMapHeader.regionMapSectionId, 0);
    Menu_DrawStdWindowFrame(0, 0, 13, 3);
    MenuPrint_Centered(mapDisplayHeader, 1, 1, 0x60);
}
