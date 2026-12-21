#ifndef GUARD_POKEMON_STORAGE_SYSTEM_INTERNAL_H
#define GUARD_POKEMON_STORAGE_SYSTEM_INTERNAL_H

#include "pokemon_storage_system.h"
#include "pc_screen_effect.h"
#include "mon_markings.h"
#include "constants/pokemon_icon.h"

// PC main menu options
enum {
    OPTION_WITHDRAW,
    OPTION_DEPOSIT,
    OPTION_MOVE_MONS,
    OPTION_EXIT,
    OPTIONS_COUNT
};

// IDs for menu selection items. See SetMenuText, HandleMenuInput, etc
enum {
    MENU_CANCEL,
    MENU_STORE,
    MENU_WITHDRAW,
    MENU_MOVE,
    MENU_SHIFT,
    MENU_PLACE,
    MENU_SUMMARY,
    MENU_RELEASE,
    MENU_MARK,
    MENU_JUMP,
    MENU_WALLPAPER,
    MENU_NAME,
    MENU_SCENERY_1,
    MENU_SCENERY_2,
    MENU_SCENERY_3,
    MENU_ETCETERA,
    MENU_FOREST,
    MENU_CITY,
    MENU_DESERT,
    MENU_SAVANNA,
    MENU_CRAG,
    MENU_VOLCANO,
    MENU_SNOW,
    MENU_CAVE,
    MENU_BEACH,
    MENU_SEAFLOOR,
    MENU_RIVER,
    MENU_SKY,
    MENU_POLKADOT,
    MENU_POKECENTER,
    MENU_MACHINE,
    MENU_SIMPLE,
#if DEBUG
    MENU_DEBUG_SET,
#endif
};
#define MENU_WALLPAPER_SETS_START MENU_SCENERY_1
#define MENU_WALLPAPERS_START MENU_FOREST

// Return IDs for input handlers
enum {
    INPUT_NONE = 0,
    INPUT_MOVE_CURSOR = 1,
    INPUT_CLOSE_BOX = 4,
    INPUT_SHOW_PARTY = 5,
    INPUT_HIDE_PARTY = 6,
    INPUT_BOX_OPTIONS = 7,
    INPUT_IN_MENU = 8,
    INPUT_SCROLL_RIGHT = 9,
    INPUT_SCROLL_LEFT = 10,
    INPUT_DEPOSIT = 11,
    INPUT_WITHDRAW = 12,
    INPUT_MOVE_MON = 13,
    INPUT_SHIFT_MON = 14,
    INPUT_PLACE_MON = 15,
    INPUT_PRESSED_B = 16,
};

enum {
    PALTAG_MON_ICON_0 = POKE_ICON_BASE_PAL_TAG,
    PALTAG_MON_ICON_1, // Used implicitly in CreateMonIconSprite
    PALTAG_MON_ICON_2, // Used implicitly in CreateMonIconSprite
    PALTAG_STORAGE_CURSOR_NORMAL = 0xDAC6,
    PALTAG_DISPLAY_MON = 0xDAC7,
    PALTAG_BOX_TITLE = 0xDAC8,
    PALTAG_MISC_1 = 0xDACA,
    PALTAG_MARKING_MENU = 0xDACB,
    PALTAG_MISC_2 = 0xDACD,
    PALTAG_MARKING_COMBO = 0xDACE,
    PALTAG_STORAGE_ARROW = 0xDACF,
    PALTAG_STORAGE_CURSOR_AUTO_ACTION = 0xDAD1,
};

enum {
    GFXTAG_CURSOR,
    GFXTAG_CURSOR_SHADOW,
    GFXTAG_DISPLAY_MON,
    GFXTAG_BOX_TITLE,
    GFXTAG_BOX_TITLE_ALT,
    GFXTAG_WAVEFORM,
    GFXTAG_ARROW,
    GFXTAG_CHOOSE_BOX_MENU,
    GFXTAG_CHOOSE_BOX_MENU_SIDES, // Used implicitly in LoadChooseBoxMenuGfx
    GFXTAG_MARKING_MENU = 10,
    GFXTAG_MARKING_COMBO = 13,
    GFXTAG_MON_ICON = 15,
};

// The maximum number of Pokémon icons that can appear on-screen.
// By default the limit is 40 (though in practice only 37 can be).
#define MAX_MON_ICONS max(IN_BOX_COUNT + PARTY_SIZE + 1, 40)

// IDs for InitMonPlaceChange
enum {
    CHANGE_GRAB,
    CHANGE_PLACE,
    CHANGE_SHIFT,
};

struct PokemonStorageSystemFunc
{
    u8 (*func)(void);
    s8 area;
};

struct StorageMenu
{
    const u8 *text;
    int textId;
};

struct TilemapRectOp
{
    const u8 *src;
    u8 *dest;
    u16 size;
    u16 height;
    void (*func)(struct TilemapRectOp *data);
};

struct TilemapRectQueue
{
    struct TilemapRectOp *data;
    u8 numActive;
    u8 max;
};

struct ChooseBoxMenu
{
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

struct PokemonStorageSystemData
{
    void (*callback)(void);
    u8 state;
    u8 boxOption;
    u8 screenChangeType;
    u8 scrollBackgroundTimer;
    u16 bg3_Y;
    u16 bg3_X;
    struct PCScreenEffectStruct pcScreenEffect;
    struct TilemapRectQueue tilemapRectQueue;
    struct TilemapRectOp tilemapRectOps[8];
    u8 partyMenuTilemapBuffer[0x800];
    u16 partyMenuTilemapSourceY;
    u16 partyMenuY;
    u8 partyMenuUnused2;
    u8 partyMenuMoveTimer;
    u8 showPartyMenuState;
    bool8 closeBoxFlashing;
    u8 closeBoxFlashTimer;
    bool8 closeBoxFlashState;
    s16 newCurrBoxId;
    u16 bg2_X;
    u16 scrollSpeed;
    u16 scrollTimer;
    bool8 wallpaperOffset;
    u8 scrollToBoxIdUnused;
    u16 scrollUnused2;
    u16 scrollDirectionUnused;
    u16 scrollUnused3;
    u16 scrollUnused4;
    u16 scrollDirectionUnused2;
    u16 scrollUnused5;
    u16 scrollUnused6;
    u8 boxTitleTiles[0x400];
    u8 boxTitleCycleId;
    u16 boxTitlePal[PLTT_SIZE_4BPP / sizeof(u16)];
    u16 boxTitlePalOffset;
    u16 boxTitleAltPalOffset;
    struct Sprite *curBoxTitleSprites[2];
    struct Sprite *nextBoxTitleSprites[2];
    struct Sprite *arrowSprites[2];
    u32 wallpaperPalBits;
    u8 filler_0d0c[0x50];
    u16 unkUnused1;
    s16 wallpaperSetId;
    s16 wallpaperId;
    u16 wallpaperTilemap[20 * 18];
    u8 wallpaperChangeState;
    struct Sprite *movingMonSprite;
    struct Sprite *partySprites[PARTY_SIZE]; // party
    struct Sprite *boxMonsSprites[IN_BOX_COUNT]; // box
    struct Sprite **shiftMonSpritePtr;
    struct Sprite **releaseMonSpritePtr;
    u16 numIconsPerSpecies[MAX_MON_ICONS];
    u16 iconSpeciesList[MAX_MON_ICONS];
    u8 shiftTimer;
    u8 numPartyToCompact;
    u16 iconScrollDistance;
    s16 iconScrollPos;
    s16 iconScrollSpeed;
    u16 iconScrollNumIncoming;
    u8 iconScrollCurColumn;
    s8 iconScrollDirection;
    u8 iconScrollState;
    u8 iconScrollToBoxId;
    u8 filler_117e[2];
    struct StorageMenu menuItems[6];
    u8 filler_11b0[8];
    u8 menuItemsCount;
    u8 menuWidth;
    u16 menuLeft;
    u16 menuTop;
    u8 filler_11be;
    struct Sprite *cursorSprite;
    struct Sprite *cursorShadowSprite;
    s32 cursorNewX;
    s32 cursorNewY;
    s32 cursorSpeedX;
    s32 cursorSpeedY;
    s16 cursorTargetX;
    s16 cursorTargetY;
    u16 cursorMoveSteps;
    s8 cursorVerticalWrap;
    s8 cursorHorizontalWrap;
    u8 newCursorArea;
    u8 newCursorPosition;
    s8 cursorPrevHorizPos;
    u8 cursorFlipTimer;
    u8 cursorPalNums[4];
    const u32 *displayMonPalette;
    u32 displayMonPersonality;
    u16 displayMonSpecies;
    u16 displayMonItemId;
    u8 filler_11f4[2];
    bool8 setMosaic;
    u8 displayMonMarkings;
    u8 displayMonLevel;
    bool8 displayMonIsEgg;
    u8 displayMonName[0x15];
    u8 displayMonNameText[0x25];
    u8 displayMonSpeciesName[0x25];
    u8 displayMonGenderLvlText[0x21];
    u8 displayMonItemName[0x2a];
    bool8 (*monPlaceChangeFunc)(void);
    u8 monPlaceChangeState;
    u8 shiftBoxId;
    struct Sprite *markingComboSprite;
    struct Sprite *waveformSprites[2];
    u16 *markingComboTilesPtr;
    struct MonMarkingsMenu markMenu;
    struct ChooseBoxMenu chooseBoxMenu;
    struct Pokemon movingMon;
    struct Pokemon tempMon;
    u8 canReleaseMon;
    bool8 releaseStatusResolved;
    u8 restrictedReleaseSurf;
    u8 restrictedReleaseDive;
    s8 releaseCheckBoxId;
    s8 releaseCheckBoxPos;
    s8 releaseBoxId;
    s8 releaseBoxPos;
    u16 releaseCheckState;
    u16 restrictedMoveList[3];
    u8 summaryMaxPos;
    u8 summaryStartPos;
    u8 summaryScreenMode;
    union {
        struct Pokemon *mon;
        struct BoxPokemon *box;
    } summaryMon;
    u8 messageText[18];
    u8 messageTextBoundary[62];
    u8 releaseMonName[0x16];
    u16 displayMonPalOffset;
    u16 *displayMonTilePtr;
    struct Sprite *displayMonSprite;
    u16 displayMonPalBuffer[PLTT_SIZE_4BPP / sizeof(u16)];
    u8 filler_2724[0x60];
    u8 tileBuffer[MON_PIC_SIZE];
    u8 filler_2f84[0x1800];
    u8 unusedBuffer[MON_PIC_SIZE];
};

extern u8 gPSSMenuHeaderTilemapBuffer[0xC00];
extern u8 *const gPokeStorageTextTileBuffer;
extern struct PokemonStorageSystemData *const gPokemonStorageSystemPtr;

void TilemapRectQueue_Init(struct TilemapRectQueue *queue, struct TilemapRectOp *data, u8 max);

void LoadChooseBoxMenuGfx(struct ChooseBoxMenu *menu, u16 tileTag, u16 palTag, u8 subpriority);
void CreateChooseBoxMenuSprites(u8 curBox);
u8 HandleChooseBoxMenuInput(void);
void DestroyChooseBoxMenuSprites(void);
void FreeChooseBoxMenu(void);
void CB2_ExitPokeStorage(void);
void EnterPokeStorage(u8 boxOption);
void InitMonIconFields(void);
void InitBoxMonSprites(u8 boxId);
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
bool8 TilemapRectQueue_AddClear(void *dest, u16 dLeft, u16 dTop, u16 width, u16 height);

void CopyStorageMonBoxDataAtCursor(struct Pokemon *mon);

#if DEBUG
extern bool8 gDebugStorageMonSelectionActive;
extern void (*gDebugStorageMonSelectionCallback)(void);
extern struct Pokemon *gDebugStorageMonSelectionDest;
#endif

#endif // GUARD_POKEMON_STORAGE_SYSTEM_INTERNAL_H
