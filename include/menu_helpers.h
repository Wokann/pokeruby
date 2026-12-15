#ifndef GUARD_MENU_HELPERS_H
#define GUARD_MENU_HELPERS_H

#include "task.h"

#define MENU_L_PRESSED 1
#define MENU_R_PRESSED 2

#define MENU_PAL_NO_CHANGE 0xFF

#define SCROLL_INDICATOR_PAL_TAG 6

struct YesNoFuncTable
{
    TaskFunc yesFunc;
    TaskFunc noFunc;
};

enum
{
    VISIBLE,
    INVISIBLE
};

enum
{
    DECOR_MARKER_SECRET_BASE = 4,
    DECOR_MARKER_PLAYER_ROOM
};

void ClearBGTilemapBuffers(void);
void DoYesNoFuncWithChoice(u8 taskId, const struct YesNoFuncTable *funcTable);
bool8 AdjustQuantityAccordingToDPadInput(u8 taskId, u16 max);
u8 GetLRKeysPressed(void);
u8 GetLRKeysPressedAndHeld(void);
bool8 IsHoldingItemAllowed(u16 itemId);
bool8 IsWritingMailAllowed(u16 itemId);
bool8 MenuHelpers_IsLinkActive(void);
void ResetVramOamAndBgCntRegs(void);
void SetVBlankHBlankCallbacksToNull(void);
void ResetScrollIndicatorState(void);
void InitDecorationMarkerSpriteIds(u8 *spriteIds, u8 count);
void CreateDecorationMarkerSprite(u8 marker, u8 *spriteId, s16 x, s16 y);
void DestroyDecorationMarkerSprite(u8 *spriteId);
void DestroyDecorationMarkerSprites(u8 *spriteIds, u8 count);
void CreateScrollIndicatorArrow(u8 id, u16 x, u16 y);
void SetScrollIndicatorArrowInvisibility(u8 id, bool8 invisible);
void DestroyScrollIndicatorArrow(u8 id);
void LoadScrollIndicatorPalette(void);
void FreeScrollIndicatorPalette(void);
void StopScrollIndicatorArrow(u8 id);
void StartScrollIndicatorArrow(u8 id);
void PauseScrollIndicatorArrow(u8 id);
void SetScrollIndicatorArrowPriority(u8 id, u8 priority);
#if DEBUG
void PrintTriangleCursorWithPalette(u8 left, u8 top, u8 paletteNum);
#endif // DEBUG

#endif // GUARD_MENU_HELPERS_H
