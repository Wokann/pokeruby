#ifndef GUARD_MENU_HELPERS_H
#define GUARD_MENU_HELPERS_H

#include "task.h"

#define MENU_L_PRESSED 1
#define MENU_R_PRESSED 2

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
void sub_80F914C(u8, const struct YesNoFuncTable *);
bool8 AdjustQuantityAccordingToDPadInput(u8 taskId, u16 max);
u8 GetLRKeysPressed(void);
u8 GetLRKeysPressedAndHeld(void);
bool8 IsHoldingItemAllowed(u16 itemId);
bool8 IsWritingMailAllowed(u16 itemId);
bool8 MenuHelpers_IsLinkActive(void);
void ResetVramOamAndBgCntRegs(void);
void SetVBlankHBlankCallbacksToNull(void);
void ResetScrollIndicatorState(void);
void InitDecorationMarkerSpriteIds(u8 *, u8);
void CreateDecorationMarkerSprite(u8 marker, u8 *spriteId, s16 x, s16 y);
void DestroyDecorationMarkerSprite(u8 *);
void DestroyDecorationMarkerSprites(u8 *, u8);
void CreateScrollIndicatorArrow(u8, u16, u16);
void SetScrollIndicatorArrowInvisibility(u8, bool8);
void DestroyScrollIndicatorArrow(u8);
void LoadScrollIndicatorPalette(void);
void FreeScrollIndicatorPalette(void);
void StopScrollIndicatorArrow(u8);
void StartScrollIndicatorArrow(u8);
void sub_80F98DC(u8);
void PauseScrollIndicatorArrow(u8);
void SetScrollIndicatorArrowPriority(u8, u8);
#if DEBUG
void PrintTriangleCursorWithPalette(u8, u8, u8);
#endif // DEBUG

#endif // GUARD_MENU_HELPERS_H
