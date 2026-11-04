#include "global.h"
#include "field_message_box.h"
#include "menu.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"

static EWRAM_DATA struct Window gFieldMessageBoxWindow = {0};

static u8 sFieldMessageBoxMode;

static void Task_DrawFieldMessage(u8 taskId);
static void CreateTask_DrawFieldMessage(void);
static void DestroyTask_DrawFieldMessage(void);
static void ExpandStringAndStartDrawFieldMessage(const u8 *message);
static void PrintFieldMessageFromStringVar4(void);

void InitFieldMessageBox(void)
{
    sFieldMessageBoxMode = FIELD_MESSAGE_BOX_HIDDEN;
    TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
    Text_InitWindowWithTemplate(&gFieldMessageBoxWindow, &gMenuTextWindowTemplate);
}

#define tState data[0]

static void Task_DrawFieldMessage(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    switch (task->tState)
    {
    case 0:
        TextWindow_LoadDialogueFrameTiles(&gFieldMessageBoxWindow);
        task->tState++;
        break;
    case 1:
        TextWindow_DrawDialogueFrame(&gFieldMessageBoxWindow);
        task->tState++;
        break;
    case 2:
        switch (sFieldMessageBoxMode)
        {
        case FIELD_MESSAGE_BOX_NORMAL:
            if (!Text_UpdateWindow(&gFieldMessageBoxWindow))
                return;
            break;
        case FIELD_MESSAGE_BOX_AUTO_SCROLL:
            if (!Text_UpdateWindowAutoscroll(&gFieldMessageBoxWindow))
                return;
            break;
        }
        sFieldMessageBoxMode = FIELD_MESSAGE_BOX_HIDDEN;
        DestroyTask(taskId);
    }
}

#undef tState

static void CreateTask_DrawFieldMessage(void)
{
    CreateTask(Task_DrawFieldMessage, 80);
}

static void DestroyTask_DrawFieldMessage(void)
{
    u8 taskId = FindTaskIdByFunc(Task_DrawFieldMessage);
    if (taskId != TASK_NONE)
        DestroyTask(taskId);
}

bool8 ShowFieldMessage(const u8 *message)
{
    if (sFieldMessageBoxMode != FIELD_MESSAGE_BOX_HIDDEN)
    {
        return FALSE;
    }
    else
    {
        ExpandStringAndStartDrawFieldMessage(message);
        sFieldMessageBoxMode = FIELD_MESSAGE_BOX_NORMAL;
        return TRUE;
    }
}

bool8 ShowFieldAutoScrollMessage(const u8 *message)
{
    if (sFieldMessageBoxMode != FIELD_MESSAGE_BOX_HIDDEN)
    {
        return FALSE;
    }
    else
    {
        sFieldMessageBoxMode = FIELD_MESSAGE_BOX_AUTO_SCROLL;
        ExpandStringAndStartDrawFieldMessage(message);
        return TRUE;
    }
}

bool8 ForceShowFieldAutoScrollMessage(const u8 *message)
{
    sFieldMessageBoxMode = FIELD_MESSAGE_BOX_AUTO_SCROLL;
    ExpandStringAndStartDrawFieldMessage(message);
    return TRUE;
}

bool8 ShowFieldMessageFromBuffer(const u8 *message)
{
    if (sFieldMessageBoxMode != FIELD_MESSAGE_BOX_HIDDEN)
    {
        return FALSE;
    }
    else
    {
        sFieldMessageBoxMode = FIELD_MESSAGE_BOX_NORMAL;
        PrintFieldMessageFromStringVar4();
        return TRUE;
    }
}

static void ExpandStringAndStartDrawFieldMessage(const u8 *message)
{
    StringExpandPlaceholders(gStringVar4, message);
    Contest_StartTextPrinter(&gFieldMessageBoxWindow, gStringVar4, gMenuTextTileOffset, 2, 15);
    CreateTask_DrawFieldMessage();
}

static void PrintFieldMessageFromStringVar4(void)
{
    Contest_StartTextPrinter(&gFieldMessageBoxWindow, gStringVar4, gMenuTextTileOffset, 2, 15);
    CreateTask_DrawFieldMessage();
}

void HideFieldMessageBox(void)
{
    DestroyTask_DrawFieldMessage();
    TextWindow_EraseDialogueFrame(&gFieldMessageBoxWindow);
    sFieldMessageBoxMode = FIELD_MESSAGE_BOX_HIDDEN;
}

u8 GetFieldMessageBoxMode(void)
{
    return sFieldMessageBoxMode;
}

bool8 IsFieldMessageBoxHidden(void)
{
    if (sFieldMessageBoxMode == FIELD_MESSAGE_BOX_HIDDEN)
        return TRUE;
    else
        return FALSE;
}

void ReplaceFieldMessageWithDialogueFrame(void)
{
    DestroyTask_DrawFieldMessage();
    TextWindow_DrawDialogueFrame(&gFieldMessageBoxWindow);
    sFieldMessageBoxMode = FIELD_MESSAGE_BOX_HIDDEN;
}
