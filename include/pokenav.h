#ifndef GUARD_POKENAV_H
#define GUARD_POKENAV_H

#include "constants/rematches.h"
#include "main.h"
#include "pokemon_storage_system.h"
#include "menu_specialized.h"
#include "region_map.h"
#include "mon_markings.h"

struct PokenavMonListItem
{
    /*0x0*/ u8 data;
    /*0x1*/ u8 boxId;
    /*0x2*/ u16 monId:5;
    /*0x2*/ u16 rank:9;
    /*0x3*/ u16 hasMon:1;
};

enum {
    POKENAV_GFX_MAIN_MENU,
    POKENAV_GFX_CONDITION_MENU,
    POKENAV_GFX_RIBBONS_MENU,
    POKENAV_GFX_TRAINER_EYES_MENU,
    POKENAV_GFX_MAP_MENU,
    POKENAV_GFX_SEARCH_MENU,
    POKENAV_GFX_PARTY_MENU,
    POKENAV_GFX_COOL_MENU,
    POKENAV_GFX_BEAUTY_MENU,
    POKENAV_GFX_CUTE_MENU,
    POKENAV_GFX_SMART_MENU,
    POKENAV_GFX_TOUGH_MENU,
    POKENAV_GFX_MENUS_END,
};

#define POKENAV_GFX_SUBMENUS_START POKENAV_GFX_SEARCH_MENU

enum {
    HELPBAR_CONDITION_MON_LIST,
    HELPBAR_CONDITION_PARTY,
    HELPBAR_CONDITION_MON_STATUS,
    HELPBAR_CONDITION_MARKINGS,
    HELPBAR_RIBBONS_MON_LIST,
    HELPBAR_RIBBONS_LIST,
    HELPBAR_MAP_ZOOMED_IN = 7,
    HELPBAR_MAP_ZOOMED_OUT,
    HELPBAR_TRAINER_EYES_LIST,
    HELPBAR_TRAINER_EYES_CHECK_PAGE,
    HELPBAR_RIBBONS_CHECK,
};

enum {
    POKENAV_MENU_TYPE_MAIN,
    POKENAV_MENU_TYPE_CONDITION,
    POKENAV_MENU_TYPE_CONDITION_SEARCH,
};

// Each menu indexes its own description table.
enum {
    POKENAV_MENUITEM_MAP,
    POKENAV_MENUITEM_CONDITION,
    POKENAV_MENUITEM_TRAINER_EYES,
    POKENAV_MENUITEM_RIBBONS,
    POKENAV_MENUITEM_SWITCH_OFF,
    POKENAV_MENUITEM_MAIN_COUNT,
    POKENAV_DESCRIPTION_NO_RIBBONS = POKENAV_MENUITEM_MAIN_COUNT,
    POKENAV_DESCRIPTION_NO_TRAINERS,
};

enum {
    POKENAV_MENUITEM_CONDITION_PARTY,
    POKENAV_MENUITEM_CONDITION_SEARCH,
    POKENAV_MENUITEM_CONDITION_CANCEL,
    POKENAV_MENUITEM_CONDITION_COUNT,
};

enum {
    POKENAV_MENUITEM_CONDITION_SEARCH_COOL,
    POKENAV_MENUITEM_CONDITION_SEARCH_BEAUTY,
    POKENAV_MENUITEM_CONDITION_SEARCH_CUTE,
    POKENAV_MENUITEM_CONDITION_SEARCH_SMART,
    POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH,
    POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL,
    POKENAV_MENUITEM_CONDITION_SEARCH_COUNT,
};

#define MAX_POKENAV_MENUITEMS POKENAV_MENUITEM_CONDITION_SEARCH_COUNT

enum {
    POKENAV_LIST_CONDITION_SEARCH,
    POKENAV_LIST_RIBBONS,
    POKENAV_LIST_TRAINER_EYES,
};

enum {
    CHECK_PAGE_STRATEGY,
    CHECK_PAGE_POKEMON,
    CHECK_PAGE_INTRO_1,
    CHECK_PAGE_INTRO_2,
    CHECK_PAGE_ENTRY_COUNT,
};

// League trainers follow the rematch entries in Trainer's Eyes.
enum {
    TRAINER_EYES_ROXANNE,
    TRAINER_EYES_BRAWLY,
    TRAINER_EYES_WATTSON,
    TRAINER_EYES_FLANNERY,
    TRAINER_EYES_NORMAN,
    TRAINER_EYES_WINONA,
    TRAINER_EYES_TATE_AND_LIZA,
    TRAINER_EYES_WALLACE,
    TRAINER_EYES_SIDNEY,
    TRAINER_EYES_PHOEBE,
    TRAINER_EYES_GLACIA,
    TRAINER_EYES_DRAKE,
    TRAINER_EYES_STEVEN,
    TRAINER_EYES_LEAGUE_COUNT,
};

#define TRAINER_EYES_COUNT (REMATCH_TABLE_ENTRIES + TRAINER_EYES_LEAGUE_COUNT)
#define POKENAV_LIST_ROWS 8

struct TrainerEyesEntry
{
    /*0x0*/ u16 opponentId;
    /*0x2*/ u16 regionMapSectionId;
    /*0x4*/ u8 rematchTableIdx;
    /*0x5*/ u8 rematchNo;
};

struct UsePokeblockSession
{
    /*0x00*/ void (*callback)(void);
    /*0x04*/ MainCallback exitCallback;
    /*0x08*/ struct Pokeblock *pokeblock;
    /*0x0C*/ struct Pokemon *mon;
    /*0x10*/ u8 stringBuffer[0x40];
    /*0x50*/ u8 mainState;
    /*0x51*/ u8 unused1;
    /*0x52*/ u8 timer;
    /*0x53*/ u8 condition;
    /*0x54*/ u8 numEnhancements;
    /*0x55*/ u8 isMenuLoaded;
    /*0x56*/ bool8 monInTopHalf;
    /*0x57*/ u8 conditionsBeforeBlock[CONDITION_COUNT];
    /*0x5c*/ u8 conditionsAfterBlock[CONDITION_COUNT];
    /*0x61*/ u8 enhancements[CONDITION_COUNT];
    /*0x66*/ s16 pokeblockStatBoosts[CONDITION_COUNT];
};

struct PokenavState
{
    /*0x0000*/ u16 portraitPaletteBuffers[6][0x40];
    /*0x0300*/ void (*currentMenuCb1)(void);
    /*0x0304*/ u16 callbackStep;
    /*0x0306*/ u16 loadState;
    /*0x0308*/ int palettes;
    /*0x030C*/ s16 menuHeaderYOffset;
    /*0x030E*/ s8 menuOptionRowCount;
    /*0x030F*/ u8 menuOptionExitStep;
    /*0x0310*/ u8 filler0310[0x1];
    /*0x0311*/ u8 menuOptionBlendMode;
    /*0x0312*/ u16 menuOptionBlendFrame;
    /*0x0314*/ u16 menuOptionWin0V[MAX_POKENAV_MENUITEMS];
    /*0x0320*/ struct Sprite *iconSprites[MAX_POKENAV_MENUITEMS][4];
    /*0x0380*/ struct SpriteSheet menuOptionSpriteSheet;
    /*0x0388*/ u8 menuOptionsGfx[0x1400];
    /*0x1788*/ u8 conditionMenuGfx[0xC00];
    /*0x2388*/ u8 conditionSearchGfx[0x1800];
    /*0x3B88*/ struct Sprite *leftHeaderSprites[2];
    /*0x3B90*/ struct Sprite *submenuLeftHeaderSprites[2];
    /*0x3B98*/ u8 mainMenuHeaderGfx[0x600];
    /*0x4198*/ u8 conditionMenuHeaderGfx[0x600];
    /*0x4798*/ u8 trainerEyesHeaderGfx[0x600];
    /*0x4D98*/ u8 ribbonsHeaderGfx[0x600];
    /*0x5398*/ u8 hoennMapHeaderGfx[0xC00];
    /*0x5F98*/ u8 searchHeaderGfx[0x200];
    /*0x6198*/ u8 partyHeaderGfx[0x200];
    /*0x6398*/ u8 beautyHeaderGfx[0x200];
    /*0x6598*/ u8 cuteHeaderGfx[0x200];
    /*0x6798*/ u8 smartHeaderGfx[0x200];
    /*0x6998*/ u8 toughHeaderGfx[0x200];
    /*0x6B98*/ u8 coolHeaderGfx[0x200];
    /*0x6D98*/ struct Sprite *spinningPokenav;
    /*0x6D9C*/ struct Sprite *blueLightSprite;
    /*0x6DA0*/ u16 bg3ScrollFrameCounter;
    /*0x6DA2*/ u16 bg3ScrollOffset;
    /*0x6DA4*/ u16 bg3ScrollTaskId;
    /*0x6DA6*/ u8 filler6DA6[0x5];
    /*0x6DAB*/ u8 isPokenavInitialized;
    /*0x6DAC*/ u8 isLinkActive;
    /*0x6DAD*/ s8 cursorPos;
    /*0x6DAE*/ s8 menuItemCount;
    /*0x6DAF*/ u8 filler6DAF[0x3];
    /*0x6DB2*/ u8 mainMenuItemIds[0x2A];
    /*0x6DDC*/ s8 mainMenuCursorPos;
    /*0x6DDD*/ u8 filler6DDD[0x13];
    /*0x6DF0*/ s8 conditionMenuCursorPos;
    /*0x6DF1*/ u8 filler6DF1[0x0B];
    /*0x6DFC*/ u8 conditionSearchCursorPos;
    /*0x6DFD*/ u8 filler6DFD[0x17];
    /*0x6E14*/ u8 transitionMenuType;
    /*0x6E15*/ u8 transitionCursorPos;
    /*0x6E16*/ u8 transitionStep;
    /*0x6E17*/ u8 transitionGfxId;
    /*0x6E18*/ struct RegionMap regionMap;
    /*0x7698*/ u16 regionMapBgY;
    /*0x769A*/ u16 cityBannerDelay;
    /*0x769C*/ u8 cityBannerTileOffset;
    /*0x769D*/ u8 cityBannerState;
    /*0x769E*/ u8 cityBannerVisible;
    /*0x769F*/ u8 filler769F[0xB];
    /*0x76AA*/ bool8 inSearchMode;
    /*0x76AC*/ struct Sprite *monMarksSprite;
    /*0x76B0*/ struct MonMarkingsMenu marksMenu;
    /*0x8764*/ u16 monInfoHeaderGfxStep;
    /*0x8766*/ s16 monTransitionX;
    /*0x8768*/ struct Sprite *portraitSprite;
    /*0x876C*/ s16 selectedIndexOffset;
    /*0x876E*/ s16 listSelectedIndex;
    /*0x8770*/ s16 windowTopIndex;
    /*0x8772*/ s16 lastVisibleListIndex;
    /*0x8774*/ s16 lastListIndex;
    /*0x8776*/ s16 listBg3YOffset;
    /*0x8778*/ u16 listTilemapRow;
    /*0x877A*/ s16 listScrollStep;
    /*0x877C*/ s16 listScrollPixelsRemaining;
    /*0x877E*/ u16 printIndex;
    /*0x8780*/ u16 listTilemapRowToDraw;
    /*0x8782*/ u16 unk8782;
    /*0x8784*/ u16 listRowsToDraw;
    /*0x8786*/ u16 unk8786;
    /*0x8788*/ u8 pokenavTextBuffer[0x40];
    /*0x87C8*/ u8 isRibbonsList;
    /*0x87C9*/ u8 hasListScrollArrows;
    /*0x87CA*/ u8 listMode;
    /*0x87CB*/ u8 canScrollConditionGraph;
    /*0x87CC*/ struct Sprite *rightArrow;
    /*0x87D0*/ struct Sprite *listUpDownArrowSprites[2];
    /*0x87D8*/ u8 conditionDataId;
    /*0x87DA*/ s16 conditionListCount;
    /*0x87DC*/ s16 currIndex;
    /*0x87DE*/ u8 helperState;
    /*0x87E0*/ bool8 (*loadNewSelection)(void);
    /*0x87E4*/ struct Sprite *partyPokeballSprites[PARTY_SIZE + 1];
    /*0x8800*/ struct Sprite *conditionSparkleSprites[MAX_CONDITION_SPARKLES];
    /*0x8828*/ u8 playerPartyCount;
    /*0x8829*/ u8 nameText[3][64];
    /*0x88E9*/ u8 locationText[3][24];
    /*0x8931*/ u8 numSparkles[3];
    /*0x8934*/ u8 monMarks[3];
    /*0x8937*/ u8 conditionMonIsValid[5];
    /*0x893C*/ struct PokenavMonListItem monData[TOTAL_BOXES_COUNT * IN_BOX_COUNT + PARTY_SIZE];
    /*0x8FE4*/ u16 listCount;
    /*0x8FE6*/ u8 boxId;
    /*0x8FE7*/ u8 monId;
    /*0x8FE8*/ s8 hasAnyRibbons;
    /*0x8fe9*/ s8 loadId;
    /*0x8fea*/ s8 nextLoadIdDown;
    /*0x8feb*/ s8 nextLoadIdUp;
    /*0x8fec*/ s8 toLoadId;
    /*0x8fee*/ u16 toLoadListIndex;

    /*0x8FF0*/ struct ConditionGraph graph;

    /*0x9348*/ struct Sprite *bigRibbonSprite;
    /*0x934C*/ u16 ribbonsSummaryTilemap[0x280];
    /*0x984C*/ u8 ribbonIconHalfGfx[0xC][0x100];
    /*0xA44C*/ u8 ribbonIconBigGfx[0xC][0x200];
    /*0xBC4C*/ u8 ribbonIds[0x42];
    /*0xBC8E*/ u8 ribbonCount;
    /*0xBC8F*/ u8 numGiftRibbons;
    /*0xBC90*/ u8 ribbonCursorCol;
    /*0xBC91*/ u8 ribbonCursorRow;
    /*0xBC92*/ u8 isBigRibbonAnimating;
    /*0xBC93*/ u8 ribbonIconLoadIndex;
    /*0xBC94*/ u8 detailSelectionDelta;
    /*0xBC95*/ u8 trainerEyesDetailDrawCount;
    /*0xBC96*/ u8 ribbonRowCounts[0x4];
    /*0xBC9A*/ u8 cityMapSectionIndex;
    /*0xBC9B*/ u8 cityMapBufferIndex;
    /*0xBC9C*/ u8 cityZoomPics[22][200];
    /*0xCDCC*/ const u8 *cityMapTilemapPtrs[16][2];
    /*0xCE4C*/ u16 paletteGradientIndex;
    /*0xCE4E*/ u16 paletteGradientTarget;
    /*0xCE50*/ u16 paletteGradientDelta;
    /*0xCE52*/ u16 palettesCE52[30];
    /*0xCE8E*/ u16 palettesCE8E[0x21];
    /*0xCED0*/ struct Sprite *trainerEyesPortraitSprite;
    /*0xCED4*/ struct Sprite *trainerEyesNameSprites[5];
    /*0xCEE8*/ struct TrainerEyesEntry trainerEyesEntries[TRAINER_EYES_COUNT];
    /*0xD110*/ const u8 *trainerEyeDescriptionLines[CHECK_PAGE_ENTRY_COUNT];
    /*0xD120*/ u8 fillerD114[0x18];
    /*0xD138*/ u8 trainerEyesLocationTextBuffer[0x20];
    /*0xD158*/ u16 numRegistered;
    /*0xD15A*/ s16 trainerEyesPortraitXOffset;
    /*0xD15C*/ u16 trainerEyesRowStep;
    /*0xD15E*/ u8 rematchIconFlashFrameCounter;
    /*0xD15F*/ u8 rematchIconFlashPhase;
    /*0xD160*/ u16 setupStep;
    /*0xD162*/ u8 unkD162;
    /*0xD164*/ struct UsePokeblockSession info;
    /*0xD1D4*/ u8 fillerD1D6[0x2];
    /*0xD1D6*/ u16 conditionMonSpecies[3];
    /*0xD1DC*/ u16 portraitPaletteOffset;
    /*0xD1DE*/ u16 portraitTileStart;
    /*0xD1E0*/ u8 *portraitVramDest;
    /*0xD1E4*/ u8 spriteGfxBuffers[3][0x2000];
    /*0x131E4*/ u8 spriteGfxScratchBuffer[0x1000];
};

enum {
    GFXTAG_OPTIONS,
    GFXTAG_LEFT_HEADER,
    GFXTAG_SUBMENU_LEFT_HEADER,
    GFXTAG_CONDITION_BALL,
    GFXTAG_CONDITION_BALL_PLACEHOLDER,
    GFXTAG_CONDITION_CANCEL,
    GFXTAG_CONDITION_MON,
    GFXTAG_RIGHT_ARROW = 9,
    GFXTAG_LIST_ARROW,
    GFXTAG_RIBBON_ICONS_BIG,
    GFXTAG_CONDITION_SPARKLE = 23,
    GFXTAG_SPINNING_POKENAV,
    GFXTAG_BLUE_LIGHT,
    GFXTAG_TRAINER_EYES_NAME,
    GFXTAG_CONDITION_MON_MARKINGS,
    GFXTAG_CONDITION_MARKINGS_MENU,
};

enum {
    PALTAG_OPTIONS_DEFAULT,
    PALTAG_OPTIONS_ALT,
    PALTAG_LEFT_HEADER,
    PALTAG_LEFT_HEADER_ALT,
    PALTAG_CONDITION_BALL,
    PALTAG_CONDITION_CANCEL,
    PALTAG_CONDITION_MON,
    PALTAG_LIST_ARROW = 9,
    PALTAG_RIBBON_ICONS_1,
    PALTAG_RIBBON_ICONS_2,
    PALTAG_RIBBON_ICONS_3,
    PALTAG_RIBBON_ICONS_4,
    PALTAG_RIBBON_ICONS_5,
    PALTAG_CONDITION_SPARKLE,
    PALTAG_SPINNING_POKENAV,
    PALTAG_BLUE_LIGHT,
    PALTAG_TRAINER_EYES_NAME,
    PALTAG_CONDITION_MARKINGS_MENU,
    PALTAG_CONDITION_MON_MARKINGS = 21,
};

enum {
    RIBBON_TILE_NUM_OFFSET,
    RIBBON_PAL_NUM_OFFSET,
};

extern struct PokenavState *const gPokenavState;
extern const u8 gTrainerEyesList_Pal[];
extern const u16 gMonRibbonListFramePal[];
extern const u8 gTrainerEyesMisc_Gfx[];
extern const u16 gConditionSearchResultFramePal[];
extern const u8 gTrainerEyesMisc_Pal[];
extern const u16 gPokenavListBackground_Pal[];
extern const u16 gConditionGraphData_Pal[];
extern const u32 *const gPokenavCityMaps[][2];
extern const u16 gPokenavBgDotsPal[];
extern const u8 *const gPokenavMainMenuDescriptions[];
extern const u8 *const gPokenavConditionMenuDescriptions[];
extern const u8 *const gPokenavConditionSearchDescriptions[];
extern u8 *const gPokenavTileBuffer;
extern const u8 gPokenavBgDotsTiles[];
extern const u8 gPokenavBgDotsTilemap[];
extern const u8 gPokenavDeviceBgTilemap[];
extern const u8 gPokenavDeviceBgTiles[];
extern const u16 gPokenavDeviceBgPal[];
extern void (*const gPokenavListRowPrinters[])(u16, u16);
extern const u8 gTrainerEyesRematchIcon_Tilemap[][4];
extern const u8 gTrainerEyesBlankRematchIcon_Tilemap[][8];
extern const u8 *const gTrainerEyeDescriptions[TRAINER_EYES_COUNT];
extern const u8 gRibbonIconsSmall_Gfx[];
extern const u16 gPokenavRibbonsSummary_Pal[];
extern const u16 gRibbonIconPalettes[][16];
extern const u16 gRibbonGfxData[][2];
extern const u8 *const gRibbonDescriptionPointers[][2];
extern const u8 *const gGiftRibbonDescriptionPointers[][2];
extern const u16 gMonFrame_Pal[];
extern const u16 gPokenavRibbonsMonFrame_Pal[];
extern const struct SpriteTemplate gMenuOptionSpriteTemplate;
extern const union AffineAnimCmd *const gAffineAnims_MenuOptionZoom[];
extern const u16 gPokenavMenuOptionBlendAlphas[];
extern const struct SpriteSheet gSpriteSheet_PokenavBlueLight;
extern const struct SpritePalette gSpritePalette_PokenavBlueLight;
extern const struct SpriteTemplate gRematchBlueLightSpriteTemplate;
extern const struct SpritePalette gLeftHeaderSpritePalettes[];
extern const struct SpriteTemplate gSubmenuLeftHeaderSpriteTemplate;
extern const struct SpriteTemplate gSubmenuLeftHeaderAltPaletteSpriteTemplate;
extern const struct SpriteTemplate gLeftHeaderSpriteTemplate;
extern const struct SpriteTemplate gTrainerEyesLeftHeaderSpriteTemplate;
extern const struct SpriteSheet gSpriteSheet_ConditionMonPic;
extern const struct SpriteTemplate gSpriteTemplate_ConditionMonPic;
extern const struct SpritePalette gSpritePalette_ConditionMonPic;
extern const struct SpriteSheet gListArrowSpriteSheets[3];
extern const struct SpritePalette gListArrowSpritePalette;
extern const struct SpriteTemplate gSpriteTemplate_RightArrow;
extern const struct SpriteTemplate gSpriteTemplate_UpDownArrow;
extern const struct SpriteSheet gSpriteSheets_ConditionSelectionIcon[4];
extern const struct SpritePalette gSpritePalettes_ConditionSelectionIcon[3];
extern const struct SpriteTemplate gSpriteTemplate_ConditionSelectionIcon;
extern const u16 gMonMarkings_Pal[];
extern const u8 gRibbonIconsBig_Gfx[];
extern const struct SpriteTemplate gSpriteTemplate_RibbonIconBig;
extern const struct SpriteSheet gSpriteSheet_ConditionSparkle;
extern const struct SpritePalette gSpritePalette_ConditionSparkle;
extern const struct SpriteTemplate gSpriteTemplate_ConditionSparkle;
extern const s16 gConditionSparkleCoords[MAX_CONDITION_SPARKLES][2];
extern const u8 gSpinningPokenav_Gfx[];
extern const struct SpritePalette gSpinningPokenavSpritePalette;
extern const struct SpriteTemplate gSpinningPokenavSpriteTemplate;
extern const struct SpritePalette gSpritePalette_TrainerEyesName;
extern const struct SpriteTemplate gSpriteTemplate_TrainerEyesName;
extern const u8 gConditionToLineLength[];

// pokenav_before.c
void CB2_InitPokeNav(void);
void CB2_ContinueInitPokeNav(void);
void InitPokenavMenuOptions(void);
void SetPokenavCallback(void (*callback)(void));
void OpenPokenavMenuInitial(void);
void OpenPokenavMenuNotInitial(void);
void HandleMainMenuInput(void);
void OpenPokenavRegionMap(void);
void OpenPokenavConditionMenu(void);
void OpenPokenavConditionSearchMenu(void);
void OpenConditionSearchResults(void);
void OpenConditionSearchListFromGraph(void);
void PokenavCallback_Init_ConditionGraph_Search(void);
void PokenavCallback_Init_ConditionGraph_Party(void);
void HandlePokenavConditionGraph(void);
void OpenRibbonsMonList(void);
void OpenRibbonsSummaryMenu(void);
void OpenRibbonsMonListFromRibbonsSummary(void);
void OpenTrainerEyesList(void);
void HandleTrainerEyesListInput(void);
void HandleTrainerEyesDetails(void);
void TrainerEyes_ReturnToMainMenu(void);
void ShutdownPokenav(void);
void StartPokenavMenuTransition(u8 menuType, u8 cursorPos, u8 menuGfxId);
bool8 UpdatePokenavMenuTransition(void);
bool8 UpdateMainMenuCursorPos(void);
void SetPokenavDisplayForTransition(void);
void SetPokenavDisplayForMenu(void);
void SetPokenavDisplayForScreen(u8 screenId);
void PausePokenavCallbackForLink(void);
void WaitForPokenavLinkQueue(void);

// pokenav.c
void ResetPokenavSetupStep(void);
void InitPokenavBackground(void);
bool8 LoadPokenavBackgroundStep(void);
bool8 SlideMenuHeaderUp(void);
bool8 SlideMenuHeaderDown(void);
void PrintHelpBarText(u8 textId);
void InitPokenavMenuGfx(u8 menuType);
bool8 LoadPokenavMenuGfxStep(u8 menuType);
void PrintCurrentOptionDescription(u8 menuType, u8 cursorPos);
void StartPokenavPaletteTransition(u8 menuType);
bool8 UpdatePokenavPaletteTransition(void);
void SetPokenavMenuPalette(u8 menuType);
void InitPokenavPaletteGradient(u8 stage);
void BuildPokenavPaletteGradient(const u16 *startColors, const u16 *endColors, u8 stepCount, u8 colorCount, u16 *gradient);
void DestroyMovingDotsBgTask(void);
void InitPokenavRegionMapGfx(void);
bool8 LoadPokenavRegionMapGfxStep(void);
void UpdateMapSecInfoWindow(void);
void UpdateRegionMapHelpBar(void);
bool8 UpdateRegionMapBgYForZoom(bool8 zoomOut);
void InitCityMapDecompression(void);
bool8 DecompressCityMapsStep(void);
void InitRegionMapCityBanner(void);
void ShowRegionMapCityBanner(void);
void HideRegionMapCityBanner(void);
void UpdateRegionMapCityBanner(void);
void InitConditionGraphScreen(void);
bool8 LoadConditionGraphScreenStep(void);
void ToggleGraphData(bool8 bg2on);
void InitPokenavListScreen(u8 listMode);
bool8 LoadPokenavListScreenStep(void);
bool8 UpdatePokenavListScroll(void);
void PrintPokenavListIndexOrRank(void);
void PrintTrainerEyesListStats(u8 drawStep);
bool8 LoadPokenavListRowsStep(void);
bool8 PrintPokenavListRowStep(void);
void PrintPokenavMonListRow(u16 listId, u16 row);
void PrintTrainerEyesListRow(u16 listIndex, u16 tilemapRow);
void InitTrainerEyesListErase(void);
bool8 EraseTrainerEyesListStep(void);
void InitTrainerEyesListRestore(void);
bool8 RestoreTrainerEyesListStep(void);
void LoadTrainerEyesDescriptionLines(void);
bool8 PrintTrainerEyesDescriptionStep(void);
void InitTrainerEyesDescriptionErase(void);
bool8 EraseTrainerEyesDescriptionStep(void);
void BeginTrainerEyesDetailEnterScroll(void);
void BeginTrainerEyesDetailExitScroll(void);
bool8 UpdateTrainerEyesDetailScroll(void);
void PrintTrainerEyesLocation(u8 listIndex);
void RedrawSelectedTrainerEyesListRow(void);
bool8 LoadRibbonsSummaryScreenStep(void);
void DrawMonRibbonIcons(void);
void CopyRibbonsSummaryTilemapToVram(void);
void PrintRibbonsSummaryMonInfo(void);
void PrintRibbonNameAndDescription(void);
void PrintCurrentMonRibbonCount(void);
void InitPokenavMonInfoHeaderGfx(void);
bool8 LoadPokenavMonInfoHeaderGfxStep(u8 forRibbons);
bool8 LoadUsePokeblockMenuGfx(void);
void PrintPokeblockMonNature(void);
void TruncateTrainerEyesLocationAtControlCode(u8 *text);
void PrintLandmarkNames(void);
void StopRegionMapLinkLandmarks(void);
void StartRegionMapLinkLandmarks(void);
void InitPokenavMenuOptionGfx(void);
bool8 LoadPokenavMenuOptionGfxStep(void);
void InitPokenavMenuOptionSprites(u8 menuType);
bool8 CreateMenuOptionSprites(u8 menuType);
void StartOptionAnimations_Enter(void);
bool8 UpdateMenuOptionEntryHighlight(void);
bool8 AreMenuOptionSpritesMoving(void);
void StartOptionAnimations_Exit(void);
bool8 UpdateMenuOptionSpritesSlideOut(void);
void UpdateMenuOptionBlendRegisters(void);
void ResetMenuOptionBlendOnPokenavExit(void);
void StopMenuOptionHighlight(void);
void StartSelectedMenuOptionFadeOut(void);
void SpriteCB_MenuOptionExit(struct Sprite *sprite);
void SpriteCB_UpdateMenuOptionSelectionOffset(struct Sprite *sprite);
bool8 AreMenuOptionSpriteOffsetsAtRest(void);
bool8 AreOtherMenuOptionSpritesGone(void);
bool8 AreSelectedMenuOptionSpritesGone(void);
void DestroyMenuOptionSprite(struct Sprite *sprite);
void LoadMenuOptionSpriteSheet(u8 menuType);
void CreateRematchBlueLightSprite(void);
void DestroyRematchBlueLightSprite(void);
void SpriteCB_BlinkingBlueLight(struct Sprite *sprite);
void InitPokenavMenuHeaderGfx(void);
bool8 LoadPokenavMenuHeaderGfxStep(void);
void LoadLeftHeaderGfxForIndex(u8 menuGfxId);
void ShowLeftHeaderGfx(u8 menuGfxId);
void SpriteCB_MoveLeftHeader(struct Sprite *sprite);
void SpriteCB_UpdateRegionMapHeaderZoom(struct Sprite *sprite);
void BeginPokenavLeftHeaderLoad(u8 menuGfxId);
bool8 LoadPokenavLeftHeaderStep(u8 menuGfxId);
void HideMainOrSubMenuLeftHeader(u8 menuGfxId);
void DestroyPokenavLeftHeaderSprites(u8 menuGfxId);
void CreatePokenavRegionMapIcons(void);
void FreePokenavRegionMapIcons(void);
void MonPicGfxSpriteCallback(struct Sprite *sprite);
void CreateOrUpdatePokenavPortraitSprite(u8 portraitSlot);
void DestroyPokenavPortraitSprite(void);
void CreateOrUpdateTrainerEyesPortrait(u8 portraitSlot);
void DestroyTrainerEyesPortrait(void);
void SpriteCB_UpdateTrainerEyesPortraitPosition(struct Sprite *sprite);
void CreateListArrowSprites(u8 paletteType);
void DestroyListArrows(void);
void SpriteCB_RightArrow(struct Sprite *sprite);
void SpriteCB_UpdatePokenavListUpDownArrow(struct Sprite *sprite);
void RefreshPokenavListArrowVisibility(void);
void ToggleListArrows(u8 invisible);
void SpriteCB_PartyPokeball(struct Sprite *sprite);
void CreateConditionPartyPokeballIndicators(void);
void DestroyConditionPartyPokeballIndicators(void);
void CreateConditionMonMarkingsSprite(void);
void DestroyConditionMonMarkingsSprite(void);
void MonMarkingsCallback(struct Sprite *sprite);
void OpenConditionMonMarkingsMenu(void);
void SaveAndCloseConditionMonMarkingsMenu(void);
void InitRibbonIconGfx(void);
bool8 LoadRibbonIconGfxStep(void);
void InitRibbonIconExpansion(void);
bool8 ExpandRibbonIconGfxStep(void);
void InitRibbonsSummarySpriteGfx(void);
bool8 LoadRibbonsSummarySpriteGfxStep(void);
void InitRibbonIconSpriteSheets(void);
bool8 LoadRibbonIconSpriteSheetStep(void);
void UpdateAndZoomInSelectedRibbon(void);
bool8 IsRibbonAnimating(void);
void ZoomOutSelectedRibbon(void);
bool8 UpdateRibbonZoomOutAndDestroySprite(void);
void FreeRibbonsSummarySprites(void);
void LoadConditionSparkles(void);
void SpriteCB_ConditionSparkle(struct Sprite *sprite);
void InitPokenavSpinningIconSprite(void);
bool8 InitPokenavMainMenuResources(void);
void SpriteCB_SpinningPokenav(struct Sprite *sprite);
void CreateTrainerEyesNameSprites(u8 *text);
void DestroyTrainerEyesNameSprites(void);
void UpdateTrainerEyesNameSprites(u8 *text);
u8 *BufferPokenavMonListRowText(u8 *str, u16 listId, u8 displayMode);
u8 *BufferConditionSearchRankText(u8 *dst, u16 num);
u8 *BufferRibbonsMonListIndexText(u8 *dst, u16 index);
void SetMonMarkings(u16 box, u16 monIndex, u8 markings);
void InitPartyConditionListParameters(void);
void InitSearchResultsConditionList(void);
void InitConditionSearchResults(void);
bool8 BuildConditionSearchResultsStep(void);
void DoConditionGraphEnterTransition(void);
void DoConditionGraphExitTransition(void);
void UpdateSelection(bool8 moveUp);
bool8 UpdateConditionGraphMonScroll(void);
void StartPokeblockConditionGraphReset(struct UCoords16 *old, struct UCoords16 *new);
bool8 UpdatePokeblockConditionGraphReset(void);
void CalcPokeblockConditionGraphPositions(u8 *conditions, struct UCoords16 *positions);
void StopConditionGraphScanlineEffect(void);
void ConditionGraph_DrawAtYOffset(u8 yOffset);
u8 HandlePokenavListDpadInput(void);
u8 PokenavList_MoveCursorUp(void);
u8 PokenavList_MoveCursorDown(void);
u8 PokenavList_PageUp(void);
u8 PokenavList_PageDown(void);
void UpdatePokenavListIndicesAfterScroll(s16 delta);
void RestorePokenavListSelection(void);
void InitAnyMonHasRibbonScan(void);
bool8 AnyMonHasRibbonScanStep(void);
void InitRibbonsMonList(void);
bool8 BuildRibbonsMonListStep(void);
void GetMonRibbons(void);
u8 HandleRibbonsSummaryCursorInput(void);
void BeginRibbonsSummaryMonSwitch(s8 direction);
bool8 UpdateRibbonsSummaryMonSwitch(void);

// trainers_eye.c
void BuildTrainerEyesList(void);
void InitTrainerEyesPortrait(void);
bool8 SlideTrainerEyesPortraitIn(void);
bool8 SlideTrainerEyesPortraitOut(void);
void InitTrainerEyesRematchIconFlash(void);
void UpdateTrainerEyesRematchIconFlash(void);
void SetTrainerEyesRematchIconWindow(bool8 singleRow);
void StopTrainerEyesRematchIconFlash(void);
void BufferTrainerEyesListRowText(u8 *str, u16 index);
void ChangeTrainerEyesDetailSelection(s8 delta);
bool8 UpdateTrainerEyesDetailSelection(void);
void CalculateNumAdditionalSparkles(u8 monIndex);

#endif // GUARD_POKENAV_H
