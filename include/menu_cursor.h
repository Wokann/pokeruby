#ifndef GUARD_MENU_CURSOR_H
#define GUARD_MENU_CURSOR_H

#include "sprite.h"

void ResetOutlineCursorState(void);
u8 CreateOutlineCursor(u8 subpriority, u16 paletteTag, u8 colorIndex, u16 color, u8 rowWidth);
u8 CreateOutlineCursorWithPaletteNum(u8 subpriority, u8 palNum, u8 colorIndex, u8 rowWidth);
u8 CreateOutlineCursorWithPaletteColor(u8 subpriority, u16 color, u8 rowWidth);
void DestroyMenuCursor(void);
void SetOutlineCursorPosition(u8 x, u8 y);
void HideOutlineCursor(void);
void SetOutlineCursorWidth(u8 rowWidth);
void SetOutlineCursorCallback(void (*callback)(struct Sprite *));
void UpdateOutlineCursorPaletteByColor(u16 color);
void DestroyOutlineCursorWindowSprite(void);
void SetOutlineCursorWindowSubsprites(int tableIndex);
u8 CreateBlendedOutlineCursor(u8 subpriority, u16 paletteTag, u8 colorIndex, u16 color, u8 widthIndex);
void DestroyBlendedOutlineCursor(void);
void SetBlendedOutlineCursorPosition(u8 x, u8 y);
void HideBlendedOutlineCursor(void);
void SetBlendedOutlineCursorWidth(u8 widthIndex);

#endif // GUARD_MENU_CURSOR_H
