#ifndef GUARD_MENU_H
#define GUARD_MENU_H

#include "task.h"
#include "text.h"
#include "window.h"

#define MENU_NOTHING_CHOSEN -2
#define MENU_B_PRESSED -1

#define MENU_CURSOR_DELTA_NONE   0
#define MENU_CURSOR_DELTA_UP    -1
#define MENU_CURSOR_DELTA_DOWN   1
#define MENU_CURSOR_DELTA_LEFT  -1
#define MENU_CURSOR_DELTA_RIGHT  1

typedef bool8 (*MenuFunc)();

struct MenuAction
{
    const u8 *text;
    union {
        void (*void_u8)(u8);
        u8 (*u8_void)(void);
    } func;
};

extern const struct MenuAction gMenuYesNoItems[];

extern struct Window gMenuWindow;
extern struct Window *gMenuWindowPtr;
extern u16 gMenuTextTileOffset;
extern u16 gMenuTextWindowContentTileOffset;
extern u16 gMenuMessageBoxContentTileOffset;

void CloseMenu(void);
void InitMenuWindow(const struct WindowTemplate *winTemplate);
void MultistepInitMenuWindowBegin(const struct WindowTemplate *winTemplate);
bool32 MultistepInitMenuWindowContinue(void);
void InitMenuWindowWithCustomTileOffsets(struct WindowTemplate *winTemplate, u16 tileOffset);
void Menu_LoadStdFrameGraphicsOverrideStyle(u8 frameType);
void Menu_LoadStdFrameGraphics(void);
void BasicInitMenuWindow(const struct WindowTemplate *winTemplate);
void Menu_PrintText(const u8 *str, u8 left, u8 top);
void Menu_EraseWindowRect(u8 left, u8 top, u8 right, u8 bottom);
void Menu_BlankWindowRect(u8 left, u8 top, u8 right, u8 bottom);
void Menu_EraseScreen(void);
void Menu_DrawStdWindowFrame(u8 left, u8 top, u8 right, u8 bottom);
void Menu_PrintTextWithStdFrame(const u8 *str);
void Menu_PrintChar(u8 c, u8 left, u8 top);
u16 Menu_GetWindowTilemapEntry(u8 x, u8 y);
void Menu_FillWindowBorder(u16 tilemapEntry, u8 left, u8 top, u8 right, u8 bottom);
void Menu_DisplayDialogueFrame(void);
void MenuPrintMessage(const u8 *str, u8 left, u8 top);
void MenuPrintMessageDefaultCoords(const u8 *str);
void Menu_SetText(const u8 *str);
u8 Menu_UpdateWindowText(void);
u8 Menu_PrintWindowSimple(void);
void Menu_ClearWindowText(void);
u8 Menu_GetCursorPos(void);
s8 Menu_ProcessInput(void);
s8 Menu_ProcessInputNoWrap(void);
void InitYesNoMenu(u8 left, u8 top, u8 cursorWidth);
s8 Menu_ProcessYesNoInputNoWrap(void);
void PrintMenuActionTexts(u8 left, u8 top, u8 itemCount, const struct MenuAction *menuActions, const u8 *actionIds);
void DrawMenuActionGrid(u8 left, u8 top, u8 itemCount, u8 initialCursorPos, const struct MenuAction menuActions[], u8 columns, u32 destroyCursorOnExit);
u8 Menu_GetColumnXCoord(u8 column);
u8 Menu_MoveCursor(s8 cursorDelta);
u8 Menu_MoveCursorNoWrapAround(s8 cursorDelta);
void DisplayYesNoMenu(u8 left, u8 top, u32 destroyCursorOnExit);
s8 Menu_ProcessGridInput(void);
void PrintMenuActionTextsAtPos(u8 left, u8 top, u8 itemCount, const void *menuActions);
u8 Menu_PrintTextPixelCoords(const u8 *text, u8 left, u16 top, u8 clipLeftAtLineStart);
u8 Menu_PrintTextWithLineClearing(const u8 *text, u8 left, u16 top, u8 width, u32 clipLeftAtLineStart);
u8 Menu_PrintTextWithLineClearingToBuffer(u8 *dest, u8 *src, u8 left, u16 top, u8 width, u32 clipLeftAtLineStart);
int Menu_PrintTextAndClearRemainingRows(const u8 *str, u8 left, u16 top, u8 width, u8 height, u32 clipLeftAtLineStart);
void MenuPrint_RightAligned(const u8 *str, u8 right, u8 top);

// Prints src aligned to right edge of widthRefStr in window defined by left and top
void MenuPrint_AlignedToRightOfReferenceString(const u8 *src, u8 left, u8 top, const u8 *widthRefStr);
void MenuPrint_Centered(const u8 *text, u8 left, u8 top, u16 width);
u8 *AlignInt1InMenuWindow(u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignInt2InMenuWindow(u8 *dest, s32 value, u8 alignAmount, u8 alignType);
u8 *AlignStringInMenuWindow(u8 *dest, const u8 *src, u8 alignAmount, u8 alignType);
u8 GetStringWidthInMenuWindow(const u8 *str);
u8 Menu_GetTextWindowPaletteNum(void);
void Menu_GetTextColors(u8 *foreground, u8 *background, u8 *shadow);
u32 Menu_UpdateWindowTextOverrideLineLength(u8 lineLength);
struct Window *Menu_GetWindow(void);
u8 InitMenu(u8 cursorSubpriority, u8 left, u8 top, u8 numChoices, u8 initialCursorPos, u8 cursorWidth);
void Menu_HideCursor(void);
void Menu_SetCursorWidthInPixels(u8 widthInPixels);
void Menu_SetCursorWidthInTiles(u8 widthInTiles);
void Menu_DestroyCursor(void);
u8 MoveMenuCursorInTwoColumns(s8 delta);

#endif // GUARD_MENU_H
