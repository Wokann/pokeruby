#include "global.h"
#include "menu.h"
#include "international_string_util.h"
#include "start_menu.h"
#include "main.h"
#include "event_object_lock.h"
#include "menu_cursor.h"
#include "script.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "sound.h"
#include "strings.h"
#include "text.h"
#include "text_window.h"
#include "string_util.h"

struct Menu
{
    u8 left;
    u8 top;
    s8 cursorPos;
    s8 minCursorPos;
    s8 maxCursorPos;
    u8 columns;
    u8 rows;
    u8 destroyCursorOnExit;
    u8 columnXCoords[8];
};

static void MultistepInitMenuWindowInternal(const struct WindowTemplate *, u16);
static void InitMenuWindowInternal(const struct WindowTemplate *, u16);
static bool8 IsGridCursorMovementClamped(void);
static u8 InitMenuGrid(u8 left, u8 top, u8 numChoices, u8 initialCursorPos, u8 columns, u8 cursorWidth, u32 destroyCursorOnExit);
static u8 DrawMenuActionGridWindow(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns);
static void PrintMenuActionGridText(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns);
static void CreateMenuOutlineCursor(u8, u8);
static void RedrawMenuCursor(u8, u8);

static struct Menu sMenu;

EWRAM_DATA struct Window gMenuWindow = {0};
EWRAM_DATA u8 gFiller_202E908[0x90] = {0};
EWRAM_DATA struct Window *gMenuWindowPtr = NULL;
EWRAM_DATA u8 gMenuMultistepInitState = 0;
EWRAM_DATA u16 gMenuTextTileOffset = 0;
EWRAM_DATA u16 gMenuTextWindowTileOffset = 0;
EWRAM_DATA u16 gMenuTextWindowContentTileOffset = 0;
EWRAM_DATA u16 gMenuMessageBoxContentTileOffset = 0;

const struct MenuAction gMenuYesNoItems[] =
{
    { gText_Yes, NULL },
    { gText_No, NULL },
};

void CloseMenu(void)
{
    PlaySE(SE_SELECT);
    Menu_EraseScreen();
    ScriptUnfreezeObjectEvents();
    UnlockPlayerFieldControls();
    Menu_DestroyCursor();
}

void AppendToList(u8 *list, u8 *pos, u32 newEntry)
{
    list[*pos] = newEntry;
    (*pos)++;
}

void InitMenuWindow(const struct WindowTemplate *winTemplate)
{
    InitMenuWindowInternal(winTemplate, 1);
}

void MultistepInitMenuWindowBegin(const struct WindowTemplate *winTemplate)
{
    MultistepInitMenuWindowInternal(winTemplate, 1);
}

static void MultistepInitMenuWindowInternal(const struct WindowTemplate *winTemplate, u16 tileOffset)
{
    gMenuMultistepInitState = 0;
    gMenuTextTileOffset = tileOffset;
    gMenuWindowPtr = &gMenuWindow;
    Text_InitWindowWithTemplate(&gMenuWindow, winTemplate);
}

bool32 MultistepInitMenuWindowContinue(void)
{
    switch (gMenuMultistepInitState)
    {
    case 0:
        gMenuMultistepInitState++;
        return FALSE;
    case 1:
        gMenuTextWindowTileOffset = MultistepInitWindowTileData(gMenuWindowPtr, gMenuTextTileOffset);
        goto next;
    case 2:
        if (!MultistepLoadFont())
            goto fail;
        goto next;
    case 3:
        gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    next:
        gMenuMultistepInitState++;
        return FALSE;
    case 4:
        TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
        gMenuMessageBoxContentTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
        return TRUE;
    default:
    fail:
        return FALSE;
    }
}

static void InitMenuWindowInternal(const struct WindowTemplate *winTemplate, u16 tileOffset)
{
    gMenuWindowPtr = &gMenuWindow;
    Text_InitWindowWithTemplate(&gMenuWindow, winTemplate);
    gMenuTextTileOffset = tileOffset;
    gMenuTextWindowTileOffset = InitWindowTileData(gMenuWindowPtr, gMenuTextTileOffset);
    gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
    gMenuMessageBoxContentTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
}

void InitMenuWindowWithCustomTileOffsets(struct WindowTemplate *winTemplate, u16 tileOffset)
{
    gMenuWindowPtr = &gMenuWindow;
    Text_InitWindowWithTemplate(&gMenuWindow, winTemplate);
    gMenuTextWindowTileOffset = tileOffset;
    gMenuTextWindowContentTileOffset = TextWindow_SetBaseTileNum(gMenuTextWindowTileOffset);
    TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
    gMenuTextTileOffset = TextWindow_SetDlgFrameBaseTileNum(gMenuTextWindowContentTileOffset);
    gMenuMessageBoxContentTileOffset = InitWindowTileData(gMenuWindowPtr, gMenuTextTileOffset);
}

void Menu_LoadStdFrameGraphicsOverrideStyle(u8 frameType)
{
    TextWindow_LoadStdFrameGraphicsOverrideStyle(gMenuWindowPtr, frameType);
}

void Menu_LoadStdFrameGraphics(void)
{
    TextWindow_LoadStdFrameGraphics(gMenuWindowPtr);
}

void BasicInitMenuWindow(const struct WindowTemplate *winTemplate)
{
    Text_InitWindowWithTemplate(gMenuWindowPtr, winTemplate);
    gMenuWindowPtr->tileDataStartOffset = gMenuTextTileOffset;
}

// Prints 
void Menu_PrintText(const u8 *str, u8 left, u8 top)
{
    Text_InitWindowAndPrintText(gMenuWindowPtr, str, gMenuTextTileOffset, left, top);
}

void Menu_EraseWindowRect(u8 left, u8 top, u8 right, u8 bottom)
{
    Text_EraseWindowRect(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_BlankWindowRect(u8 left, u8 top, u8 right, u8 bottom)
{
    Text_BlankWindowRect(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_EraseScreen(void)
{
    Menu_EraseWindowRect(0, 0, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
}

void Menu_DrawStdWindowFrame(u8 left, u8 top, u8 right, u8 bottom)
{
    TextWindow_DrawStdFrame(gMenuWindowPtr, left, top, right, bottom);
}

void Menu_PrintTextWithStdFrame(const u8 *str)
{
    Menu_DrawStdWindowFrame(2, 14, 28, DISPLAY_TILE_HEIGHT - 1);
    Menu_PrintText(str, 3, 15);
}

void Menu_PrintChar(u8 c, u8 left, u8 top)
{
    Text_InitWindowAndPrintChar(gMenuWindowPtr, c, gMenuTextTileOffset, left, top);
}

u16 Menu_GetWindowTilemapEntry(u8 x, u8 y)
{
    return Text_GetWindowTilemapEntry(gMenuWindowPtr, x, y);
}

void Menu_FillWindowBorder(u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom)
{
    Text_FillWindowBorder(gMenuWindowPtr, tilemapEntry, left, top, right, bottom);
}

void Menu_DisplayDialogueFrame(void)
{
    TextWindow_DisplayDialogueFrame(gMenuWindowPtr);
}

void MenuPrintMessage(const u8 *str, u8 left, u8 top)
{
    Text_StartPrinter(gMenuWindowPtr, str, gMenuTextTileOffset, left, top);
}

void MenuPrintMessageDefaultCoords(const u8 *str)
{
    Text_StartPrinter(gMenuWindowPtr, str, gMenuTextTileOffset, 2, 15);
}

void Menu_SetText(const u8 *str)
{
    Text_SetWindowText(gMenuWindowPtr, str);
}

u8 Menu_UpdateWindowText(void)
{
    return Text_UpdateWindow(gMenuWindowPtr);
}

u8 Menu_PrintWindowSimple(void)
{
    return Text_PrintWindowSimple(gMenuWindowPtr);
}

void Menu_ClearWindowText(void)
{
    Text_ClearWindow(gMenuWindowPtr);
}

u8 Menu_MoveCursor(s8 cursorDelta)
{
    s32 newPos = sMenu.cursorPos + cursorDelta;

    if (newPos < sMenu.minCursorPos)
        sMenu.cursorPos = sMenu.maxCursorPos;
    else if (newPos > sMenu.maxCursorPos)
        sMenu.cursorPos = sMenu.minCursorPos;
    else
        sMenu.cursorPos += cursorDelta;

    RedrawMenuCursor(sMenu.left, 2 * sMenu.cursorPos + sMenu.top);
    return sMenu.cursorPos;
}

u8 Menu_MoveCursorNoWrapAround(s8 cursorDelta)
{
    s32 newPos = sMenu.cursorPos + cursorDelta;

    if (newPos < sMenu.minCursorPos)
        sMenu.cursorPos = sMenu.minCursorPos;
    else if (newPos > sMenu.maxCursorPos)
        sMenu.cursorPos = sMenu.maxCursorPos;
    else
        sMenu.cursorPos += cursorDelta;

    RedrawMenuCursor(sMenu.left, 2 * sMenu.cursorPos + sMenu.top);
    return sMenu.cursorPos;
}

u8 Menu_GetCursorPos(void)
{
    return sMenu.cursorPos;
}

s8 Menu_ProcessInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sMenu.destroyCursorOnExit)
            Menu_DestroyCursor();
        return sMenu.cursorPos;
    }

    if (JOY_NEW(B_BUTTON))
    {
        if (sMenu.destroyCursorOnExit)
            Menu_DestroyCursor();
        return MENU_B_PRESSED;
    }

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        return MENU_NOTHING_CHOSEN;
    }

    return MENU_NOTHING_CHOSEN;
}

s8 Menu_ProcessInputNoWrap(void)
{
    u8 oldPos = sMenu.cursorPos;

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sMenu.destroyCursorOnExit)
            Menu_DestroyCursor();
        return sMenu.cursorPos;
    }

    if (JOY_NEW(B_BUTTON))
    {
        if (sMenu.destroyCursorOnExit)
            Menu_DestroyCursor();
        return MENU_B_PRESSED;
    }

    if (JOY_NEW(DPAD_UP))
    {
        if (oldPos != Menu_MoveCursorNoWrapAround(MENU_CURSOR_DELTA_UP))
            PlaySE(SE_SELECT);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (oldPos != Menu_MoveCursorNoWrapAround(MENU_CURSOR_DELTA_DOWN))
            PlaySE(SE_SELECT);
        return MENU_NOTHING_CHOSEN;
    }

    Menu_MoveCursorNoWrapAround(MENU_CURSOR_DELTA_NONE);
    return MENU_NOTHING_CHOSEN;
}

u8 MoveMenuCursorInTwoColumns(s8 delta)
{
    u8 menuHeight = (sMenu.maxCursorPos + 1) >> 1;
    s32 newPos = sMenu.cursorPos + delta;

    if (newPos < sMenu.minCursorPos)
        sMenu.cursorPos = sMenu.maxCursorPos;
    else if (newPos > sMenu.maxCursorPos)
        sMenu.cursorPos = sMenu.minCursorPos;
    else
        sMenu.cursorPos += delta;

    RedrawMenuCursor(
        6 * (sMenu.cursorPos / menuHeight) + sMenu.left,
        2 * (sMenu.cursorPos % menuHeight) + sMenu.top);

    return sMenu.cursorPos;
}

static u8 MoveMenuCursorGridLayout(s8 delta)
{
    // Don't move cursor if it is clamped
    if (sMenu.cursorPos + delta <= sMenu.maxCursorPos)
    {
        if (IsGridCursorMovementClamped() == TRUE)
            return sMenu.cursorPos;
    }
    else
    {
        return sMenu.cursorPos;
    }

    sMenu.cursorPos += delta;

    if ((sMenu.maxCursorPos + 1) / sMenu.columns == 0)
        RedrawMenuCursor(
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            2 * ((sMenu.cursorPos / sMenu.columns) % sMenu.rows) + sMenu.top);
    else
        RedrawMenuCursor(
            sMenu.left + sMenu.columnXCoords[sMenu.cursorPos % sMenu.columns],
            2 * (sMenu.cursorPos / sMenu.columns) + sMenu.top);

    return sMenu.cursorPos;
}

// Returns TRUE if the cursor is on an edge and cannot move in the pressed direction
static bool8 IsGridCursorMovementClamped(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        // is cursor on first row?
        if (sMenu.cursorPos < sMenu.columns)
            return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        // is cursor on last row?
        if (sMenu.cursorPos >= sMenu.maxCursorPos + 1 - sMenu.columns)
            return TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        // is cursor on first column?
        if ((sMenu.cursorPos - sMenu.cursorPos % sMenu.columns) % sMenu.columns == 1 // always false
         || sMenu.cursorPos == 0  // redundant
         || sMenu.cursorPos % sMenu.columns == 0)
            return TRUE;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        // is cursor on last column?
        if (sMenu.cursorPos % sMenu.columns == sMenu.columns - 1)
            return TRUE;
    }

    return FALSE;
}

static u8 InitMenuGrid(u8 left, u8 top, u8 numChoices, u8 initialCursorPos, u8 columns, u8 cursorWidth, u32 destroyCursorOnExit)
{
    u8 destroyCursorFlag;

    sMenu.columns = columns;
    sMenu.rows = numChoices / columns;
    InitMenu(0, left, top, numChoices, initialCursorPos, cursorWidth);
    destroyCursorFlag = 0;
    if (destroyCursorOnExit)
        destroyCursorFlag = -1;
    sMenu.destroyCursorOnExit = destroyCursorFlag;
    return initialCursorPos;
}

static u8 DrawMenuActionGridWindow(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns)
{
    u8 i;
    u8 maxWidth;
    s32 height;

    for (i = 0; i < 7; i++)
        sMenu.columnXCoords[i] = 0;

    maxWidth = 0;
    for (i = 0; i < itemCount; i++)
    {
        u8 width = (GetStringWidthInMenuWindow(menuActions[i].text) + (TILE_WIDTH - 1)) / TILE_WIDTH;

        if (width > maxWidth)
            maxWidth = width;
    }

    for (i = 1; i <= columns; i++)
        sMenu.columnXCoords[i] = maxWidth;

    for (i = 1; i <= columns; i++)
        sMenu.columnXCoords[i] += 1 + sMenu.columnXCoords[i - 1];

    sMenu.columnXCoords[columns]--;

    if (!((itemCount / 2) < columns || (itemCount % 2 != 0))
     || columns == 1
     || columns == itemCount)
    {
        height = 2 * (itemCount / columns) + 1;
    }
    else
    {
        height = 2 * ((itemCount / columns) + 1) + 1;
    }

    {
        // TODO: Make this code less hideous but still match the original asm.
        u8 right;
        u8 bottom;
        u32 totalWidth;
        register s32 bottomCoord asm("r1");

        bottomCoord = (s8)top + height;
        bottomCoord = bottomCoord << 24;
        asm("" ::: "r3");
        bottom = bottomCoord >> 24;

        totalWidth = (sMenu.columnXCoords[columns] + 1);
        right = left + totalWidth;

        Menu_DrawStdWindowFrame(left, top, right, bottom);
    }

    return maxWidth;
}

static void PrintMenuActionGridText(u8 left, u8 top, u8 itemCount, const struct MenuAction menuActions[], u8 columns)
{
    u8 i;
    u8 maxWidth;

    for (i = 0; i < 7; i++)
        sMenu.columnXCoords[i] = 0;

    maxWidth = 0;
    for (i = 0; i < itemCount; i++)
    {
        u8 width = (GetStringWidthInMenuWindow(menuActions[i].text) + (TILE_WIDTH - 1)) / TILE_WIDTH;

        if (width > maxWidth)
            maxWidth = width;
    }

    for (i = 1; i <= columns; i++)
        sMenu.columnXCoords[i] = maxWidth;

    for (i = 1; i <= columns; i++)
        sMenu.columnXCoords[i] += 1 + sMenu.columnXCoords[i - 1];

    sMenu.columnXCoords[columns]--;

    for (i = 0; i < columns; i++)
    {
        u8 row = 0;
        u8 j;
        for (j = 0; i + j < itemCount; j += columns, row++)
            Menu_PrintText(menuActions[i + j].text, left + sMenu.columnXCoords[i % columns], top + 2 * row);
    }
}

void DrawMenuActionGrid(u8 left, u8 top, u8 itemCount, u8 initialCursorPos, const struct MenuAction menuActions[], u8 columns, u32 destroyCursorOnExit)
{
    u8 maxWidth = DrawMenuActionGridWindow(left, top, itemCount, menuActions, columns);

    InitMenuGrid(left + 1, top + 1, itemCount, initialCursorPos, columns, maxWidth, destroyCursorOnExit);
    PrintMenuActionGridText(left + 1, top + 1, itemCount, menuActions, columns);
}

s8 Menu_ProcessGridInput(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (sMenu.destroyCursorOnExit)
            Menu_DestroyCursor();
        PlaySE(SE_SELECT);
        return Menu_GetCursorPos();
    }

    if (JOY_NEW(B_BUTTON))
    {
        if (sMenu.destroyCursorOnExit)
            Menu_DestroyCursor();
        return MENU_B_PRESSED;
    }

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        // Move up one whole row
        MoveMenuCursorGridLayout(-sMenu.columns);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        // Move down one whole column
        MoveMenuCursorGridLayout(sMenu.columns);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        MoveMenuCursorGridLayout(MENU_CURSOR_DELTA_LEFT);
        return MENU_NOTHING_CHOSEN;
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        MoveMenuCursorGridLayout(MENU_CURSOR_DELTA_RIGHT);
        return MENU_NOTHING_CHOSEN;
    }

    return MENU_NOTHING_CHOSEN;
}

u8 Menu_GetColumnXCoord(u8 column)
{
    return sMenu.columnXCoords[column];
}

void PrintMenuActionTextsAtPos(u8 left, u8 top, u8 itemCount, const void * menuActions)
{
    u8 i;

    for (i = 0; i < itemCount; i++)
        Menu_PrintText(((const struct MenuAction *)menuActions)[i].text, left, top + 2 * i);
}

void PrintMenuActionTexts(u8 left, u8 top, u8 itemCount, const void * menuActions, const u8 *actionIds)
{
    u8 i;

    for (i = 0; i < itemCount; i++)
        Menu_PrintText(((const struct MenuAction *)menuActions)[actionIds[i]].text, left, top + 2 * i);
}

void InitYesNoMenu(u8 left, u8 top, u8 cursorWidth)
{
    PrintMenuActionTextsAtPos(left + 1, top + 1, ARRAY_COUNT(gMenuYesNoItems), gMenuYesNoItems);
    InitMenu(0, left + 1, top + 1, ARRAY_COUNT(gMenuYesNoItems), 0, cursorWidth);
}

void DisplayYesNoMenu(u8 left, u8 top, u32 destroyCursorOnExit)
{
    Menu_DrawStdWindowFrame(left, top, left + 6, top + 5);
    InitYesNoMenu(left, top, 5);
    sMenu.destroyCursorOnExit = destroyCursorOnExit ? -1 : 0;
}

s8 Menu_ProcessInputNoWrap_(void)
{
    return Menu_ProcessInputNoWrap();
}

u8 Menu_PrintTextPixelCoords(const u8 *text, u8 left, u16 top, u8 clipLeftAtLineStart)
{
    return Text_InitWindowAtPixelPositionAndPrint(gMenuWindowPtr, text, gMenuTextTileOffset, left, top, clipLeftAtLineStart);
}

u8 Menu_PrintTextWithLineClearing(const u8 *text, u8 left, u16 top, u8 width, u32 clipLeftAtLineStart)
{
    return Text_PrintWithLineClearing(gMenuWindowPtr, NULL, text, gMenuTextTileOffset, left, top, width, clipLeftAtLineStart);
}

u8 Menu_PrintTextWithLineClearingToBuffer(u8 *dest, u8 *src, u8 left, u16 top, u8 width, u32 clipLeftAtLineStart)
{
    return Text_PrintWithLineClearing(gMenuWindowPtr, dest, src, gMenuTextTileOffset, left, top, width, clipLeftAtLineStart);
}

int Menu_PrintTextAndClearRemainingRows(const u8 *str, u8 left, u16 top, u8 width, u8 height, u32 clipLeftAtLineStart)
{
    u8 newlineCount = Text_PrintWithLineClearing(gMenuWindowPtr, NULL, str, gMenuTextTileOffset, left, top, width, clipLeftAtLineStart);

#if ENGLISH
    left /= TILE_WIDTH;
    top /= TILE_HEIGHT;
    width = (width + (TILE_WIDTH - 1)) / TILE_WIDTH;
    height = (height + (TILE_HEIGHT - 1)) / TILE_HEIGHT;

    if (newlineCount < height)
        Menu_BlankWindowRect(left, top + 2 * newlineCount, left + width - 1, height + top - 1);
#elif GERMAN
    u8 lastTileOffset;
    if ((left & (TILE_WIDTH - 1)) == 0)
        lastTileOffset = (width + (TILE_WIDTH - 1)) / TILE_WIDTH - 1;
    else
        lastTileOffset = (width + (left & (TILE_WIDTH - 1)) - 1) / TILE_WIDTH;
    width = lastTileOffset;
    left /= TILE_WIDTH;
    height = (height + (TILE_HEIGHT - 1)) / TILE_HEIGHT;
    top /= TILE_HEIGHT;
    if (newlineCount < height)
        Menu_BlankWindowRect(left, top + 2 * newlineCount, left + width, height + top - 1);
#endif
}

void MenuPrint_RightAligned(const u8 *str, u8 right, u8 top)
{
    Text_InitWindow_RightAligned(gMenuWindowPtr, str, gMenuTextTileOffset, right, top);
}

void MenuPrint_AlignedToRightOfReferenceString(const u8 *src, u8 left, u8 top, const u8 *widthRefStr)
{
    u8 buffer[64];
    u8 width = GetStringWidth(gMenuWindowPtr, widthRefStr);
    AlignString(gMenuWindowPtr, buffer, src, width, 1);
    Text_InitWindowAndPrintText(gMenuWindowPtr, buffer, gMenuTextTileOffset, left, top);
}

void MenuPrint_Centered(const u8 *text, u8 left, u8 top, u16 width)
{
    Text_InitWindow_Centered(gMenuWindowPtr, text, gMenuTextTileOffset, left, top, width);
}

u8 *AlignInt1InMenuWindow(u8 *dest, s32 value, u8 alignAmount, u8 alignType)
{
    return AlignIntWithClearTo(gMenuWindowPtr, dest, value, alignAmount, alignType);
}

u8 *AlignInt2InMenuWindow(u8 *dest, s32 value, u8 alignAmount, u8 alignType)
{
    return AlignIntWithClear(gMenuWindowPtr, dest, value, alignAmount, alignType);
}

u8 *AlignStringInMenuWindow(u8 *dest, const u8 *src, u8 alignAmount, u8 alignType)
{
    return AlignString(gMenuWindowPtr, dest, src, alignAmount, alignType);
}

u8 GetStringWidthInMenuWindow(const u8 *str)
{
    return GetStringWidth(gMenuWindowPtr, str);
}

u8 Menu_GetTextWindowPaletteNum(void)
{
    return Text_GetWindowPaletteNum(gMenuWindowPtr);
}

void Menu_GetTextColors(u8 *foreground, u8 *background, u8 *shadow)
{
    Text_GetTextColors(gMenuWindowPtr, foreground, background, shadow);
}

u32 Menu_UpdateWindowTextOverrideLineLength(u8 lineLength)
{
    return Text_UpdateWindowOverrideLineLength(gMenuWindowPtr, lineLength);
}

struct Window *Menu_GetWindow(void)
{
    return gMenuWindowPtr;
}

static void CreateMenuOutlineCursor(u8 subpriority, u8 widthInTiles)
{
    CreateOutlineCursor(subpriority, TAG_NONE, 12, RGB(31, 12, 11), TILE_WIDTH * widthInTiles);
}

u8 InitMenu(u8 cursorSubpriority, u8 left, u8 top, u8 numChoices, u8 initialCursorPos, u8 cursorWidth)
{
    s32 pos;

    if (cursorWidth)
        CreateMenuOutlineCursor(cursorSubpriority, cursorWidth);

    sMenu.left = left - 1;
    sMenu.top = top;
    sMenu.minCursorPos = 0;
    sMenu.maxCursorPos = numChoices - 1;
    sMenu.destroyCursorOnExit = 0;

    pos = initialCursorPos;

    if (pos < 0 || pos > sMenu.maxCursorPos)
        pos = 0;

    sMenu.cursorPos = pos;
    Menu_MoveCursor(MENU_CURSOR_DELTA_NONE);

    return pos;
}

static void RedrawMenuCursor(u8 x, u8 y)
{
    SetOutlineCursorPosition((x + 1) * TILE_WIDTH, TILE_HEIGHT * y);
}

void Menu_HideCursor()
{
    HideOutlineCursor();
}

void Menu_SetCursorWidthInPixels(u8 widthInPixels)
{
    SetOutlineCursorWidth(widthInPixels);
}

void Menu_SetCursorWidthInTiles(u8 widthInTiles)
{
    Menu_SetCursorWidthInPixels(TILE_WIDTH * widthInTiles);
}

void Menu_DestroyCursor(void)
{
    DestroyMenuCursor();
}

#if GERMAN
void GermanStringReplaceNamePlaceholder(u8 *buffer, u8 *name)
{
    u8 *expanded, *src, *dest;

    src = buffer;
    expanded = &gStringVar1[1 + StringLengthN(gStringVar1, ARRAY_COUNT(gStringVar1))];
    dest = expanded;

    for (;;)
    {
        if (*src == EOS)
            break;

        if (*src == PLACEHOLDER_BEGIN)
        {
            *dest = EOS;
            src += 2;

            StringAppend(expanded, name);
            StringAppend(expanded, src);

            buffer[0] = EOS;
            StringAppend(buffer, expanded);
            break;
        }

        *dest = *src;
        src += 1;
        dest += 1;
    }
}

u8 *GermanStringFormatName(u8 *name, const u8 *format)
{
    u32 length;
    u8 *formatBuffer;

    length = StringLengthN(gStringVar2, ARRAY_COUNT(gStringVar2));
    formatBuffer = &gStringVar2[1 + length];

    StringCopy(formatBuffer, format);

    GermanStringReplaceNamePlaceholder(formatBuffer, name);

    return StringCopy(name, formatBuffer);
}
#endif
