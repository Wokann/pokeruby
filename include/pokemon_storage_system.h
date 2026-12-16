#ifndef GUARD_POKEMON_STORAGE_SYSTEM_H
#define GUARD_POKEMON_STORAGE_SYSTEM_H

#ifndef __ASSEMBLER__
#include "pc_screen_effect.h"
#include "mon_markings.h"

#define TOTAL_BOXES_COUNT       14
#define IN_BOX_ROWS             5 // Number of rows, 6 Pokémon per row
#define IN_BOX_COLUMNS          6 // Number of columns, 5 Pokémon per column
#define IN_BOX_COUNT            (IN_BOX_ROWS * IN_BOX_COLUMNS)
#define BOX_NAME_LENGTH         8

enum {
    OPTION_WITHDRAW,
    OPTION_DEPOSIT,
    OPTION_MOVE_MONS,
    OPTION_EXIT,
    OPTIONS_COUNT
};

#define MAX_MON_ICONS max(IN_BOX_COUNT + PARTY_SIZE + 1, 40)

struct PokemonStorage
{
    /*0x0000*/ u8 currentBox;
    /*0x0004*/ struct BoxPokemon boxes[TOTAL_BOXES_COUNT][IN_BOX_COUNT];
    /*0x8344*/ u8 boxNames[TOTAL_BOXES_COUNT][BOX_NAME_LENGTH + 1];
    /*0x83c2*/ u8 boxWallpapers[TOTAL_BOXES_COUNT];
};

struct ChooseBoxMenu {
    struct Sprite *menuSprite;
    struct Sprite *menuSideSprites[4];
    u32 unused1[3];
    struct Sprite *arrowSprites[2];
    u8 filler_0028[0x214];
    u8 curBox;
    u8 unused3;
    u8 subpriority;
    u16 tileTag;
    u16 paletteTag;
}; // 0244

extern u8 gPSSMenuHeaderTilemapBuffer[0xC00];
extern u8 *const gPokeStorageTextTileBuffer;

u8 CountPartyMons(void);
s16 GetFirstFreeBoxSpot(u8 boxId);
u8 CountPartyAliveNonEggMonsExcept(u8 slotToIgnore);
u8 CountPartyAliveNonEggMons_IgnoreVar0x8004Slot(void);
u8 CountMonsInBox(u8 boxId);
s16 AdvanceStorageMonIndex(struct BoxPokemon *boxMons, u8 currIndex, u8 maxIndex, u8 mode);
bool8 CheckFreePokemonStorageSpace(void);
u8 *StringCopyAndFillWithSpaces(u8 *dst, const u8 *src, u16 n);
void LoadChooseBoxMenuGfx(struct ChooseBoxMenu *menu, u16 tileTag, u16 palTag, u8 subpriority);
void CreateChooseBoxMenuSprites(u8 curBox);
u8 HandleChooseBoxMenuInput(void);
void DestroyChooseBoxMenuSprites(void);
void FreeChooseBoxMenu(void);
void CB2_ExitPokeStorage(void);
void EnterPokeStorage(u8 boxOption);
void ResetPokemonStorageSystem(void);
void InitMonIconFields(void);
void InitBoxMonSprites(u8 boxId);
u8 StorageGetCurrentBox(void);
void CreateMovingMonIcon(void);
void CreateBoxMonIconAtPos(u8 boxPosition);
void InitBoxMonIconScroll(u8 boxId, s8 direction);
bool8 UpdateBoxMonIconScroll(void);
void CreatePartyMonsSprites(bool8 visible);
void CompactPartySprites(void);
u8 GetNumPartySpritesCompacting(void);
void DestroyMovingMonIcon(void);
void MovePartySprites(s16 yDelta);
void DestroyPartyMonIcon(u8 partyId);
void DestroyAllPartyMonIcons(void);
void SetMovingMonSprite(u8 mode, u8 id);
void SetPlacedMonSprite(u8 boxId, u8 position);
void SaveMonSpriteAtPos(u8 boxId, u8 position);
bool8 MoveShiftingMons(void);
void SetReleaseMon(u8 mode, u8 position);
bool8 TryHideReleaseMonSprite(void);
void DestroyReleaseMonIcon(void);
void ReshowReleaseMon(void);
bool8 ResetReleaseMonSpritePtr(void);
struct Sprite *CreateChooseBoxArrows(u16 x, u16 y, u8 animId, u8 priority, u8 subpriority);
void InitBox(u8 boxId);
void SetUpScrollToBox(u8 boxId);
bool8 ScrollToBox(void);
void SetWallpaperForCurrentBox(u8 wallpaperId);
bool8 DoWallpaperGfxChange(void);
void AnimateBoxScrollArrows(bool8 animate);
void InitCursor(void);
void InitCursorOnReopen(void);
bool8 UpdateCursorPos(void);
void SetCursorBoxPosition(u8 cursorBoxPosition);
void ClearSavedCursorPos(void);
void SaveCursorPos(void);
u8 GetSavedCursorPos(void);
void SetCursorInParty(void);
void InitMonPlaceChange(u8 type);
bool8 DoMonPlaceChange(void);
void RefreshDisplayMon(void);
bool8 TryStorePartyMonInBox(u8 boxId);
void ResetSelectionAfterDeposit(void);
void InitReleaseMon(void);
bool8 TryHideReleaseMon(void);
void ReleaseMon(void);
void TrySetCursorFistAnim(void);
void InitCanReleaseMonVars(void);
s8 RunCanReleaseMon(void);
void SaveMovingMon(void);
void LoadSavedMovingMon(void);
void InitSummaryScreenData(void);
void SetSelectionAfterSummaryScreen(void);
s16 CompactPartySlots(void);
void SetPokeStorageMonMarkings(u8 markings);
bool8 IsRemovingLastPartyMon(void);
bool8 CanShiftMon(void);
bool8 IsMonBeingMoved(void);
bool8 IsCursorOnCloseBox(void);
u8 HandleInput(void);
void InitPokeStorageMenu(void);
void SetMenuText(u8 textId);
void AddMenu(void);
s16 HandleMenuInput(void);
void TilemapRectQueue_Run(void);
bool8 TilemapRectQueue_AddCopy(u8 *dest, u16 dLeft, u16 dTop, const u8 *src, u16 sLeft, u16 sTop, u16 width, u16 height);
void WriteRectCpu(u16 *dest, u16 dest_left, u16 dest_top, const u16 *src, u16 src_left, u16 src_top, u16 dest_width, u16 dest_height, u16 src_width);
void CopyTilemapRectFixedWidth(u8 *dest, u16 dLeft, u16 dTop, const u8 *src, u16 sLeft, u16 sTop, u16 width, u16 height);
bool8 TilemapRectQueue_AddClear(void *dest, u16 dLeft, u16 dTop, u16 width, u16 height);
void ShowPokemonStorageSystemPC(void);

void CopyStorageMonBoxDataAtCursor(struct Pokemon *mon);

#if DEBUG
extern bool8 gDebugStorageMonSelectionActive;
extern void (*gDebugStorageMonSelectionCallback)(void);
extern struct Pokemon *gDebugStorageMonSelectionDest;

void Debug_OpenPokeStorageForMon(struct Pokemon *mon, void (*returnCallback)(void));
#endif

#endif // !__ASSEMBLER__

#if DEBUG
void Debug_InitFirstStorageBoxMon(void);
#endif

#endif // GUARD_POKEMON_STORAGE_SYSTEM_H
