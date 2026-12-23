#ifndef GUARD_ITEM_MENU_H
#define GUARD_ITEM_MENU_H

#include "item.h"
#include "menu_helpers.h"
#include "string_util.h"

enum {
    ITEMMENULOCATION_FIELD,
    ITEMMENULOCATION_BATTLE,
    ITEMMENULOCATION_PARTY,
    ITEMMENULOCATION_SHOP,
    ITEMMENULOCATION_BERRY_TREE,
    ITEMMENULOCATION_BERRY_BLENDER,
    ITEMMENULOCATION_ITEMPC,
    ITEMMENULOCATION_WALLY,
};

enum {
    ITEM_USE_SINGLE_MON,
    ITEM_USE_GIVE_ITEM,
    ITEM_USE_UNUSED,
    ITEM_USE_GIVE_MAIL,
    ITEM_USE_ALL_MONS,
};

struct PocketScrollState
{
    u8 cursorPosition;
    u8 scrollPosition;
    u8 numSlots;
    u8 cursorMax;
};

extern struct PocketScrollState gBagPocketScrollStates[];
extern struct ItemSlot *gCurrentBagPocketItemSlots;
extern u8 gCurSelectedItemSlotIndex;
extern u8 gPokemonItemUseType;
extern TaskFunc gItemUseOnFieldCB;
extern s8 gBagVisualAnimRequest;
extern s8 gBagShakeRequested;
extern u16 gSpecialVar_ItemId;

void RefreshCurrentBagItemSlot(void);
void FillTilemapRectFixedWidth(u16 *tilemap, u8 left, u8 top, u8 width, u8 height, u16 tile);
void ConvertIntToItemQuantityString(u8 *dest, u16 quantity, enum StringConvertMode mode, u8 digits);
void PrintItemQuantityAt(u16 quantity, enum StringConvertMode mode, u8 left, u8 top, u8 digits);
void CleanUpOverworldMessage(u8 taskId);
void FieldCB_UseItemOnField(void);
void CB2_ReturnToBagMenuAfterMail(void);
void CloseBagMenuForBattle(u8 taskId);
void Task_CloseBagMenu(u8 taskId);
void CB2_GoToItemDepositMenu(void);
void CB2_BagMenuFromBattle(void);
void CB2_ReturnToBagMenuPocket(void);
void CB2_BagMenuFromStartMenu(void);
void CB2_BagMenuFromParty(void);
bool32 UseRegisteredKeyItemOnField(void);
void CB2_GoToSellMenu(void);
void DoWallyTutorialBagMenu(void);
void ResetBagScrollPositions(void);
void ChooseBerryForMachine(void);
void CB2_ChooseBerry(void);
void Task_FadeAndCloseBagMenu(u8 taskId);
void UpdatePocketItemList(u8 pocketId);
void DisplayItemMessageOnField(u8 taskId, const u8 *string, TaskFunc taskFunc, u16 tile);
void CloseItemMessage(u8 taskId);

#if DEBUG
void Debug_InitBagItems(void);
#endif

#endif //GUARD_ITEM_MENU_H
