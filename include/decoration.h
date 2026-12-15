#ifndef GUARD_DECORATION_H
#define GUARD_DECORATION_H

#include "task.h"
#include "menu.h"
#include "menu_helpers.h"

#define DECOR_MAX_SHOWN_ITEMS 8

struct PlaceDecorationGraphicsDataBuffer;

enum DecorationPermission {
    /*
     * The nomenclature here describes collision and placement permissions, in that order.
     */
    DECORPERM_SOLID_FLOOR,
    DECORPERM_PASS_FLOOR,
    DECORPERM_BEHIND_FLOOR,
    DECORPERM_NA_WALL,
    DECORPERM_SPRITE
};

enum DecorationShape {
    /*
     * Width-x-height
     */
    DECORSHAPE_1x1,
    DECORSHAPE_2x1,
    DECORSHAPE_3x1, // unused
    DECORSHAPE_4x2,
    DECORSHAPE_2x2,
    DECORSHAPE_1x2,
    DECORSHAPE_1x3, // unused
    DECORSHAPE_2x4,
    DECORSHAPE_3x3,
    DECORSHAPE_3x2
};

enum DecorationCategory {
    /*
     * In which category you can find the decoration in the PC.
     */
    /*0*/ DECORCAT_DESK,
    /*1*/ DECORCAT_CHAIR,
    /*2*/ DECORCAT_PLANT,
    /*3*/ DECORCAT_ORNAMENT,
    /*4*/ DECORCAT_MAT,
    /*5*/ DECORCAT_POSTER,
    /*6*/ DECORCAT_DOLL,
    /*7*/ DECORCAT_CUSHION,
    DECORCAT_COUNT
};

struct Decoration
{
    /*0x00*/ u8 id;
    /*0x01*/ u8 name[16];
    /*0x11*/ u8 permission;
    /*0x12*/ u8 shape;
    /*0x13*/ u8 category;
    /*0x14*/ u16 price;
    /*0x18*/ const u8 *description;
    /*0x1c*/ const u16 *tiles;
};

extern const struct Decoration gDecorations[];
extern u8 *gCurDecorationItems;

extern u8 gDecorationItemsMaxCursorPos;
extern u8 gCurDecorationIndex;

extern const u16 gUnknown_083EC654[3];
extern u8 gDecorationInUseMarkerSpriteIds[DECOR_MAX_SHOWN_ITEMS];
extern const struct YesNoFuncTable gSecretBasePC_SelectedDecorationActions[];
extern const u8 gText_DecorationNameUnavailableInRoom[];

void DoSecretBaseDecorationMenu(u8 taskId);
void LoadDecorationMenuPalette(void);
void HandleDecorationActionsMenuInput(u8);
void PrintCurMainMenuDescription(void);
void DecorationMenuAction_Cancel(u8);
void InitDecorationCategoriesWindow(u8);
void HandleDecorationCategoriesMenuInput(u8);
void ExitDecorationCategoriesMenu(u8);
void ReturnToActionsMenuFromCategories(u8);
void ShowDecorationCategoriesWindow(u8);
void CopyDecorationCategoryName(u8 *dest, u8 category);
void SetDecoration(void);
void PutAwayDecorationIteration(void);
void GetObjectEventLocalIdByFlag(void);
void HandleDecorationItemsMenuInput(u8);
void PrintDecorationItemMenuItems(u8, u8);
void AddDecorationItemsWindow(u8);
void ShowDecorationCategorySummaryWindow(u8);
#ifdef GERMAN
int PrintDecorationItemDescription(u8);
#else
void PrintDecorationItemDescription(u8);
#endif
void IdentifyOwnedDecorationsCurrentlyInUse(u8);
bool8 IsSelectedDecorInThePC(void);
void ShowDecorationOnMap(u16 mapX, u16 mapY, u16 decIdx);
void Task_PlaceDecoration(u8);
void ConfigureCameraObjectForPlacingDecoration(struct PlaceDecorationGraphicsDataBuffer *, u8);
void SetUpPlacingDecorationPlayerAvatar(u8, struct PlaceDecorationGraphicsDataBuffer *);
void AttemptPlaceDecoration_(u8);
void PlaceDecorationPrompt(u8);
void CancelDecoratingPrompt(u8);
void c1_overworld_prev_quest(u8);
void FieldCB_InitDecorationItemsWindow(void);
void ContinueDecorating(u8);
void ClearPlaceDecorationGraphicsDataBuffer(struct PlaceDecorationGraphicsDataBuffer *);
void CopyPalette(u16 *, u16);
void SetDecorSelectionBoxOamAttributes(u8);
bool8 HasDecorationsInUse(u8);
void Task_ContinuePuttingAwayDecorations(u8);
void ContinuePuttingAwayDecorations(u8);
void AttemptPutAwayDecoration_(u8);
void ReturnDecorationPrompt(u8);
void StopPuttingAwayDecorationsPrompt(u8);
void FieldCB_StopPuttingAwayDecorations(void);
void TossDecorationPrompt(u8);

void DecorationMenuAction_Decorate(u8);
void DecorationItemsMenuAction_AttemptPlace(u8);
void DecorationItemsMenuAction_Cancel(u8);
void DecorationMenuAction_PutAway(u8);
void DecorationMenuAction_Toss(u8);
void DecorationItemsMenuAction_AttemptToss(u8);

void DontTossDecoration(u8);
void AttemptCancelPlaceDecoration(u8);
void PlaceDecoration(u8);
void CancelDecorating(u8);
void AttemptCancelPutAwayDecoration(u8);
void StopPuttingAwayDecorations(u8);
void TossDecoration(u8);
void DoPlayerRoomDecorationMenu(u8 taskId);

#endif // GUARD_DECORATION_H
