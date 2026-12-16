#ifndef GUARD_TEXT_WINDOW_H
#define GUARD_TEXT_WINDOW_H

#define WINDOW_FRAMES_COUNT 20

#include "window.h"

struct TilesPal
{
    const u8 *tiles;
    const u16 *pal;
};

extern const u8 gTextWindowFrame1_Gfx[];
extern const u16 gTextWindowFrame1_Pal[];

u16 TextWindow_SetBaseTileNum(u16 baseTileNum);
void TextWindow_LoadStdFrameGraphics(struct Window *win);
void TextWindow_LoadStdFrameGraphicsOverridePal(struct Window *win, u8 palSlot);
void TextWindow_LoadStdFrameGraphicsOverrideStyle(struct Window *win, u8 frameType);
void TextWindow_DrawStdFrame(struct Window *win, u8 left, u8 top, u8 right, u8 bottom);
const struct TilesPal *GetWindowFrameTilesPal(u8 frameType);
u16 TextWindow_SetDlgFrameBaseTileNum(u16 baseTileNum);
void TextWindow_PrintDialogueText(struct Window *win, u8 *text);
void TextWindow_DisplayDialogueFrame(struct Window *win);
void TextWindow_DrawDialogueFrame(struct Window *win);
void TextWindow_LoadDialogueFrameTiles(struct Window *win);
void TextWindow_EraseDialogueFrame(struct Window *win);

#endif // GUARD_TEXT_WINDOW_H
