#include "global.h"
#include "main.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_main.h"
#include "contest.h"
#include "contest_effect.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "dma3.h"
#include "event_data.h"
#include "ewram.h"
#include "graphics.h"
#include "item.h"
#include "link.h"
#include "m4a.h"
#include "menu.h"
#include "menu_helpers.h"
#include "mon_markings.h"
#include "move_relearner.h"
#include "overworld.h"
#include "party_menu.h"
#include "palette.h"
#include "pokeball.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "region_map.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "tv.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

enum {
    PSS_PAGE_INFO,
    PSS_PAGE_SKILLS,
    PSS_PAGE_BATTLE_MOVES,
    PSS_PAGE_CONTEST_MOVES,
    PSS_PAGE_COUNT,
};

#define MOVE_SELECTOR_SPRITES_COUNT 10
#define TYPE_ICON_SPRITE_COUNT (MAX_MON_MOVES + 1)

// Indices into sSpriteIds. The Pokémon and caught ball have separate sprite IDs.
enum
{
    SPRITE_ARR_ID_TYPE, // Shared by the two Pokémon types and up to five move types.
    // Slots 5-8 are initialized to SPRITE_NONE and never assigned sprites.
    SPRITE_ARR_ID_MOVE_SELECTOR1 = 9,
    SPRITE_ARR_ID_MOVE_SELECTOR2 = SPRITE_ARR_ID_MOVE_SELECTOR1 + MOVE_SELECTOR_SPRITES_COUNT,
    SPRITE_ARR_ID_STATUS = SPRITE_ARR_ID_MOVE_SELECTOR2 + MOVE_SELECTOR_SPRITES_COUNT,
    SPRITE_ARR_ID_COUNT
};

#define TILE_EMPTY_APPEAL_HEART  0x1039
#define TILE_FILLED_APPEAL_HEART 0x103A
#define TILE_FILLED_JAM_HEART    0x103C
#define TILE_EMPTY_JAM_HEART     0x103D

COMMON_DATA TaskFunc gSavedTaskFuncForLinkRecvQueueSpace = NULL;

#define sSpriteIds (&gSharedMem[0x1A000])

EWRAM_DATA u8 gLastViewedMonIndex = 0;
static EWRAM_DATA struct Sprite *sMarkingsSprite = NULL;

// forward declarations
static bool8 LoadPokemonSummaryScreenGraphics(void);
static void CB2_InitSummaryScreen(void);
static void InitBGs(void);
static void SummaryScreen_LoadPalettes(void);
static void CopyMonToSummaryStruct(struct Pokemon *);
static void SetDefaultTilemaps(void);
static void CloseSummaryScreen(u8 taskId);
static void Task_HandleInput(u8);
static void SummaryScreenHandleLeftRightInput(u8, s8);
static void ChangeSummaryPokemon(u8, s8);
static void Task_ChangeSummaryMon(u8);
static s8 AdvanceMonIndex(s8);
static s8 AdvanceMultiBattleMonIndex(s8);
static bool8 RefreshSummaryScreen(void);
static void RefreshInfoPage(struct Pokemon *);
static void RefreshSkillsPage(struct Pokemon *);
static void RefreshMovesPage(struct Pokemon *);
static void SwitchToMoveSelection(u8);
static void Task_HandleInput_MoveSelect(u8);
static bool8 HasMoreThanOneMove(struct Pokemon *);
static void ChangeSelectedMove(u8 taskId, s8 direction, u8 *moveIndexPtr);
static void CloseMoveSelectMode(u8);
static void Task_HandleInput_MovePositionSwitch(u8);
static void ExitMovePositionSwitchMode(u8, s8);
static void Task_SetHandleReplaceMoveInput(u8);
static bool8 CanReplaceMove(u8);
static void ShowCantForgetHMsWindow(u8, u8);
static void SetSummaryTaskToWaitForLinkRecvQueueSpace(int);
static void Task_SummaryWaitForLinkRecvQueueSpace(u8);
static void PositionPowerAccSlidingWindow(s8, u8);
static void Task_SlidePowerAccWindow(u8);
static void PositionAppealJamSlidingWindow(s8, u8);
static void Task_SlideAppealJamWindow(u8);
static void PositionStatusSlidingWindow(s8);
static void TilemapFiveMovesDisplay(u8);
static void DrawPokerusCuredSymbol(struct Pokemon *);
static void DrawExperienceProgressBar(struct Pokemon *, u8, u8);
static void DrawContestMoveHearts(u16);
static void PrintSummaryWindowHeaderText(void);
void DrawSummaryScreenNavigationDots(void);
static void PrintMonInfo(struct Pokemon *);
static void PrintMonSpeciesLevelAndGender(struct Pokemon *);
static void PrintGenderSymbol(struct Pokemon *, u8, u8);
static void SummaryScreen_PrintPokemonInfoLabels(void);
static void SummaryScreen_PrintPokemonInfo(struct Pokemon *);
static void PrintInfoPageText(struct Pokemon *);
static void ClearInfoPageText(void);
static void PokemonSummaryScreen_PrintTrainerMemo(struct Pokemon *, u8, u8);
static void PokemonSummaryScreen_PrintEggTrainerMemo(struct Pokemon *, u8, u8);
static void SummaryScreen_PrintPokemonSkillsLabels(void);
static void SummaryScreen_PrintPokemonSkills(struct Pokemon *);
static void PrintHeldItemName(u16, u8, u8);
static void PrintSkillsPageText(struct Pokemon *);
static void PrintRibbonCount(struct Pokemon *);
static void ClearSkillsPageText(void);
static void PrintMoveDetailLabels(u8);
static u16 GetMonMove(struct Pokemon *, u8);
static void PrintMoveNamesAndPP(struct Pokemon *);
static void ClearMoveNamesAndPP(void);
static void PrintMovePowerAndAccuracy(u16);
static void PrintBattleMoveDescription(u16);
static void PrintContestMoveDescription(u16);
static void PrintMoveDetails(struct Pokemon *, u8 *);
static void PrintNewMoveDetailsOrCancelText(struct Pokemon *);
static void ResetSpriteIds(void);
static void SetSpriteInvisibility(u8, bool8);
static void HidePageSpecificSprites(void);
static void DestroySpriteInArray(u8);
static void CreateMoveTypeIcons(void);
static void SetTypeSpritePosAndPal(u8, u8, u8, u8);
static u8 LoadMonGfxAndSprite(struct Pokemon *, u8 *);
static u8 CreateMonSprite(struct Pokemon *);
static void SummaryScreen_SpritePlayCry(struct Sprite *);
static void CreateMonMarkingsSprite(struct Pokemon *);
static void RemoveAndCreateMonMarkingsSprite(struct Pokemon *);
static void CreateCaughtBallSprite(struct Pokemon *);
static void CreateSetStatusSprite(void);
static void CreateMoveSelectorSprites(u8);
static void SpriteCB_MoveSelector(struct Sprite *sprite);
static void DestroyMoveSelectorSprites(u8);
static void SetMainMoveSelectorColor(u8);
static void KeepMoveSelectorVisible(u8 selectorIndex);
static u8 *SummaryScreen_SetTextColor(u8 *, u8);
static u8 *SummaryScreen_CopyColoredString(u8 *, const u8 *, u8);
static void SummaryScreen_PrintColoredTextPixelCoords(const u8 *, u8, u8, u16, s32);
static void SummaryScreen_PrintColoredTextCentered(const u8 *, u8, u8, u8, u16);
static void SummaryScreen_PrintColoredIntPixelCoords(s32, u8, u8, u8, u8, u16, s32);
static void SummaryScreen_PrintColoredText(const u8 *, u8, u8, u8);

// const rom data
#include "data/text/move_descriptions.h"
#include "data/text/nature_names.h"

enum
{
    PSS_HEADER_TEXT_EMPTY = 0,
    PSS_HEADER_TEXT_POKEMON_INFO = 1,
    PSS_HEADER_TEXT_POKEMON_SKILLS = 2,
    PSS_HEADER_TEXT_BATTLE_MOVES = 3,
    PSS_HEADER_TEXT_CONTEST_MOVES = 4,
    PSS_HEADER_TEXT_SWITCH = 5,
    PSS_HEADER_TEXT_INFO = 6,
    PSS_HEADER_TEXT_CANCEL = 7,
};

static const u8 * const sPageHeaderTexts[] = {
    gText_EmptyString,
    gText_PkmnInfo,
    gText_PkmnSkills,
    gText_BattleMoves,
    gText_ContestMoves,
    gText_Switch,
    gText_Info,
    gText_Cancel2,
};

static const union AffineAnimCmd sUnusedSpriteAffineAnim[] = {
    AFFINEANIMCMD_FRAME(0xFF00, 0x100, 0, 0),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sUnusedSpriteAffineAnimTable[] = {
    sUnusedSpriteAffineAnim,
};

#define TAG_MOVE_SELECTOR 30000
#define TAG_MON_STATUS 30001
#define TAG_MOVE_TYPES 30002
#define TAG_MON_MARKINGS 30003

static const struct OamData sOamData_MoveTypes =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sSpriteAnim_TypeNormal[] = {
    ANIMCMD_FRAME(TYPE_NORMAL * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFighting[] = {
    ANIMCMD_FRAME(TYPE_FIGHTING * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFlying[] = {
    ANIMCMD_FRAME(TYPE_FLYING * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypePoison[] = {
    ANIMCMD_FRAME(TYPE_POISON * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGround[] = {
    ANIMCMD_FRAME(TYPE_GROUND * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeRock[] = {
    ANIMCMD_FRAME(TYPE_ROCK * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeBug[] = {
    ANIMCMD_FRAME(TYPE_BUG * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGhost[] = {
    ANIMCMD_FRAME(TYPE_GHOST * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeSteel[] = {
    ANIMCMD_FRAME(TYPE_STEEL * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeMystery[] = {
    ANIMCMD_FRAME(TYPE_MYSTERY * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeFire[] = {
    ANIMCMD_FRAME(TYPE_FIRE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeWater[] = {
    ANIMCMD_FRAME(TYPE_WATER * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeGrass[] = {
    ANIMCMD_FRAME(TYPE_GRASS * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeElectric[] = {
    ANIMCMD_FRAME(TYPE_ELECTRIC * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypePsychic[] = {
    ANIMCMD_FRAME(TYPE_PSYCHIC * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeIce[] = {
    ANIMCMD_FRAME(TYPE_ICE * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeDragon[] = {
    ANIMCMD_FRAME(TYPE_DRAGON * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_TypeDark[] = {
    ANIMCMD_FRAME(TYPE_DARK * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryCool[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_COOL + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryBeauty[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_BEAUTY + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryCute[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_CUTE + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategorySmart[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_SMART + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_CategoryTough[] = {
    ANIMCMD_FRAME((CONTEST_CATEGORY_TOUGH + NUMBER_OF_MON_TYPES) * 8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd *const sSpriteAnimTable_MoveTypes[NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT] = {
    sSpriteAnim_TypeNormal,
    sSpriteAnim_TypeFighting,
    sSpriteAnim_TypeFlying,
    sSpriteAnim_TypePoison,
    sSpriteAnim_TypeGround,
    sSpriteAnim_TypeRock,
    sSpriteAnim_TypeBug,
    sSpriteAnim_TypeGhost,
    sSpriteAnim_TypeSteel,
    sSpriteAnim_TypeMystery,
    sSpriteAnim_TypeFire,
    sSpriteAnim_TypeWater,
    sSpriteAnim_TypeGrass,
    sSpriteAnim_TypeElectric,
    sSpriteAnim_TypePsychic,
    sSpriteAnim_TypeIce,
    sSpriteAnim_TypeDragon,
    sSpriteAnim_TypeDark,
    sSpriteAnim_CategoryCool,
    sSpriteAnim_CategoryBeauty,
    sSpriteAnim_CategoryCute,
    sSpriteAnim_CategorySmart,
    sSpriteAnim_CategoryTough,
};

static const struct CompressedSpriteSheet sSpriteSheet_MoveTypes =
{
    .data = gMoveTypes_Gfx,
    .size = (NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT) * 0x100,
    .tag = TAG_MOVE_TYPES
};
static const struct SpriteTemplate sSpriteTemplate_MoveTypes =
{
    .tileTag = TAG_MOVE_TYPES,
    .paletteTag = TAG_MOVE_TYPES,
    .oam = &sOamData_MoveTypes,
    .anims = sSpriteAnimTable_MoveTypes,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};
static const u8 sMoveTypeToOamPaletteNum[NUMBER_OF_MON_TYPES + CONTEST_CATEGORIES_COUNT] =
{
    [TYPE_NORMAL] = 13,
    [TYPE_FIGHTING] = 13,
    [TYPE_FLYING] = 14,
    [TYPE_POISON] = 14,
    [TYPE_GROUND] = 13,
    [TYPE_ROCK] = 13,
    [TYPE_BUG] = 15,
    [TYPE_GHOST] = 14,
    [TYPE_STEEL] = 13,
    [TYPE_MYSTERY] = 15,
    [TYPE_FIRE] = 13,
    [TYPE_WATER] = 14,
    [TYPE_GRASS] = 15,
    [TYPE_ELECTRIC] = 13,
    [TYPE_PSYCHIC] = 14,
    [TYPE_ICE] = 14,
    [TYPE_DRAGON] = 15,
    [TYPE_DARK] = 13,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_COOL] = 13,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_BEAUTY] = 14,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_CUTE] = 14,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_SMART] = 15,
    [NUMBER_OF_MON_TYPES + CONTEST_CATEGORY_TOUGH] = 13,
};
static const struct OamData sOamData_MoveSelector =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sSpriteAnim_MoveSelector0[] = {
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelector1[] = {
    ANIMCMD_FRAME(4, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelector2[] = {
    ANIMCMD_FRAME(8, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelector3[] = {
    ANIMCMD_FRAME(12, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelectorLeft[] = {
    ANIMCMD_FRAME(16, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelectorRight[] = {
    ANIMCMD_FRAME(16, 0, .hFlip = TRUE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelectorMiddle[] = {
    ANIMCMD_FRAME(20, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelector7[] = {
    ANIMCMD_FRAME(24, 0),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelector8[] = {
    ANIMCMD_FRAME(24, 0, .hFlip = TRUE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_MoveSelector9[] = {
    ANIMCMD_FRAME(28, 0),
    ANIMCMD_END
};
// The selector uses animations 4-6 normally and 7-9 when switching moves.
static const union AnimCmd *const sSpriteAnimTable_MoveSelector[] = {
    sSpriteAnim_MoveSelector0,
    sSpriteAnim_MoveSelector1,
    sSpriteAnim_MoveSelector2,
    sSpriteAnim_MoveSelector3,
    sSpriteAnim_MoveSelectorLeft,
    sSpriteAnim_MoveSelectorRight,
    sSpriteAnim_MoveSelectorMiddle,
    sSpriteAnim_MoveSelector7,
    sSpriteAnim_MoveSelector8,
    sSpriteAnim_MoveSelector9,
};
static const struct CompressedSpriteSheet sMoveSelectorSpriteSheet =
{
    .data = gSummaryMoveSelect_Gfx,
    .size = 0x400,
    .tag = TAG_MOVE_SELECTOR
};
static const struct CompressedSpritePalette sMoveSelectorSpritePal =
{
    .data = gSummaryMoveSelect_Pal,
    .tag = TAG_MOVE_SELECTOR
};
static const struct SpriteTemplate sMoveSelectorSpriteTemplate =
{
    .tileTag = TAG_MOVE_SELECTOR,
    .paletteTag = TAG_MOVE_SELECTOR,
    .oam = &sOamData_MoveSelector,
    .anims = sSpriteAnimTable_MoveSelector,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};
static const struct OamData sOamData_StatusCondition =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 3,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sSpriteAnim_StatusPoison[] = {
    ANIMCMD_FRAME(0, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusParalyzed[] = {
    ANIMCMD_FRAME(4, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusSleep[] = {
    ANIMCMD_FRAME(8, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFrozen[] = {
    ANIMCMD_FRAME(12, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusBurn[] = {
    ANIMCMD_FRAME(16, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusPokerus[] = {
    ANIMCMD_FRAME(20, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd sSpriteAnim_StatusFaint[] = {
    ANIMCMD_FRAME(24, 0, FALSE, FALSE),
    ANIMCMD_END
};
static const union AnimCmd *const sSpriteAnimTable_StatusCondition[] = {
    sSpriteAnim_StatusPoison,
    sSpriteAnim_StatusParalyzed,
    sSpriteAnim_StatusSleep,
    sSpriteAnim_StatusFrozen,
    sSpriteAnim_StatusBurn,
    sSpriteAnim_StatusPokerus,
    sSpriteAnim_StatusFaint,
};
static const struct CompressedSpriteSheet sStatusIconsSpriteSheet =
{
    .data = gStatusGfx_Icons,
    .size = 0x380,
    .tag = TAG_MON_STATUS
};
static const struct CompressedSpritePalette sStatusIconsSpritePalette =
{
    .data = gStatusPal_Icons,
    .tag = TAG_MON_STATUS
};
static const struct SpriteTemplate sSpriteTemplate_StatusCondition =
{
    .tileTag = TAG_MON_STATUS,
    .paletteTag = TAG_MON_STATUS,
    .oam = &sOamData_StatusCondition,
    .anims = sSpriteAnimTable_StatusCondition,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};
static const u16 sMarkings_Pal[] = INCGFX_U16("graphics/summary_screen/markings.pal", ".gbapal");

#if ENGLISH
static const u16 gSummaryScreenTextTiles[] = INCGFX_U16("graphics/summary_screen/text.png", ".4bpp");
#endif

static const u8 sButtons_Gfx[][4 * TILE_SIZE_4BPP] = {
    INCGFX_U8("graphics/summary_screen/a_button.png", ".4bpp", "-mwidth 1 -mheight 2"),
    INCGFX_U8("graphics/summary_screen/b_button.png", ".4bpp", "-mwidth 1 -mheight 2"),
};

static const u16 sMonPicBackgroundColor_Normal[] = { RGB(26, 26, 23) };
static const u16 sMonPicBackgroundColor_Shiny[] = { RGB(30, 30, 27) };

static void (*const sPageLabelPrinters[])(void) =
{
    [PSS_PAGE_INFO] = SummaryScreen_PrintPokemonInfoLabels,
    [PSS_PAGE_SKILLS] = SummaryScreen_PrintPokemonSkillsLabels
};

static void (*const sPageRefreshFuncs[])(struct Pokemon *) =
{
    [PSS_PAGE_INFO] = RefreshInfoPage,
    [PSS_PAGE_SKILLS] = RefreshSkillsPage,
    [PSS_PAGE_BATTLE_MOVES] = RefreshMovesPage,
    [PSS_PAGE_CONTEST_MOVES] = RefreshMovesPage
};

static void (*const sTextPrinterFunctions[])(struct Pokemon *) =
{
    [PSS_PAGE_INFO] = PrintInfoPageText,
    [PSS_PAGE_SKILLS] = PrintSkillsPageText,
    [PSS_PAGE_BATTLE_MOVES] = PrintMoveNamesAndPP,
    [PSS_PAGE_CONTEST_MOVES] = PrintMoveNamesAndPP
};

static const u8 sMultiBattleOrder[] = {0, 2, 3, 1, 4, 5};

static const u8 sText_RibbonCountWithClear[] = _("{STR_VAR_1}{CLEAR_TO 64}");
static const u8 sText_HeldItemNameWithClear[] = _("{STR_VAR_1}{CLEAR_TO 72}");

struct TextColors {
    u8 id;
    u8 color;
    u8 background;
    u8 shadow;
};

enum
{
    PSS_TEXT_COLOR_YELLOW = 8,
    PSS_TEXT_COLOR_BLUE = 9,
    PSS_TEXT_COLOR_PINK = 10,
    PSS_TEXT_COLOR_MALE_SYMBOL = 11,
    PSS_TEXT_COLOR_FEMALE_SYMBOL = 12,
    PSS_TEXT_COLOR_WHITE = 13,
    PSS_TEXT_COLOR_RED = 14,
    PSS_TEXT_COLOR_KEEP_CURRENT = 0xFF,
};

// The TEXT_COLOR constants don't apply. Refer to the palette for this screen.
static const struct TextColors sSummaryScreenTextColors[] = {
    {  PSS_TEXT_COLOR_BLUE,  1, 0,  2 }, // blue
    { PSS_TEXT_COLOR_PINK,  3, 0,  4 }, // pink
    {  PSS_TEXT_COLOR_YELLOW,  5, 0,  6 }, // yellow
    { PSS_TEXT_COLOR_MALE_SYMBOL,  7, 0,  8 }, // blue2
    { PSS_TEXT_COLOR_RED,  9, 0, 10 }, // red
    { PSS_TEXT_COLOR_FEMALE_SYMBOL, 11, 0, 12 }, // pink2
    { PSS_TEXT_COLOR_WHITE, 13, 0, 14 }, // white
    { -1, 15, 0, 10 }, // black
};

// code
static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
#if DEBUG
    if (gLinkOpen == TRUE)
        PrintDebugHex(gLink.recvQueue.count, 20, 1, 2, 3);
#endif
}

static void VBlank(void)
{
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void ShowPokemonSummaryScreen(struct Pokemon *mons, u8 monIndex, u8 maxMonIndex, MainCallback callback, u8 mode)
{
    gPaletteFade.bufferTransferDisabled = TRUE;

    sMonSummaryScreen.monList.mons = mons;
    sMonSummaryScreen.mode = mode;
    sMonSummaryScreen.curMonIndex = monIndex;
    sMonSummaryScreen.maxMonIndex = maxMonIndex;
    sMonSummaryScreen.callback = callback;
    sMonSummaryScreen.loadGfxState = 0;
    sMonSummaryScreen.firstMoveIndex = MAX_MON_MOVES;
    sMonSummaryScreen.newMove = MOVE_NONE;
    sMonSummaryScreen.bgDisplayOrder = 0;
    sMonSummaryScreen.lockMovesFlag = FALSE;

    if (mode >= SUMMARY_MODE_BOX)
        sMonSummaryScreen.isBoxMon = TRUE;
    else
        sMonSummaryScreen.isBoxMon = FALSE;

    switch (mode)
    {
    case SUMMARY_MODE_NORMAL:
    case SUMMARY_MODE_BOX:
        sMonSummaryScreen.minPageIndex = PSS_PAGE_INFO;
        sMonSummaryScreen.maxPageIndex = PSS_PAGE_CONTEST_MOVES;
        sMonSummaryScreen.unk77 = 0;
        sMonSummaryScreen.unk78 = 0;
        sMonSummaryScreen.headerTextId = PSS_HEADER_TEXT_POKEMON_INFO;
        sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_CANCEL;
        break;
    case SUMMARY_MODE_LOCK_MOVES:
        sMonSummaryScreen.minPageIndex = PSS_PAGE_INFO;
        sMonSummaryScreen.maxPageIndex = PSS_PAGE_CONTEST_MOVES;
        sMonSummaryScreen.unk77 = 0;
        sMonSummaryScreen.unk78 = 0;
        sMonSummaryScreen.headerTextId = PSS_HEADER_TEXT_POKEMON_INFO;
        sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_CANCEL;
        sMonSummaryScreen.lockMovesFlag = TRUE;
        break;
    case SUMMARY_MODE_SELECT_MOVE:
        sMonSummaryScreen.minPageIndex = PSS_PAGE_BATTLE_MOVES;
        sMonSummaryScreen.maxPageIndex = PSS_PAGE_CONTEST_MOVES;
        sMonSummaryScreen.unk77 = 1;
        sMonSummaryScreen.unk78 = 1;
        sMonSummaryScreen.headerTextId = PSS_HEADER_TEXT_BATTLE_MOVES;
        sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_EMPTY;
        sMonSummaryScreen.firstMoveIndex = 0;
        break;
    case SUMMARY_MODE_MOVES_ONLY:
    case SUMMARY_MODE_BOX_MOVES_ONLY:
        sMonSummaryScreen.minPageIndex = PSS_PAGE_BATTLE_MOVES;
        sMonSummaryScreen.maxPageIndex = PSS_PAGE_CONTEST_MOVES;
        sMonSummaryScreen.unk77 = 1;
        sMonSummaryScreen.unk78 = 1;
        break;
    }

    sMonSummaryScreen.currPageIndex = sMonSummaryScreen.minPageIndex;
    SetMainCallback2(CB2_InitSummaryScreen);
}

void ShowSelectMovePokemonSummaryScreen(struct Pokemon *mons, u8 monIndex, u8 maxMonIndex, MainCallback callback, u16 newMove)
{
    ShowPokemonSummaryScreen(mons, monIndex, maxMonIndex, callback, SUMMARY_MODE_SELECT_MOVE);
    sMonSummaryScreen.newMove = newMove;
}

void CreateSummaryScreenInputTask(void)
{
    switch (sMonSummaryScreen.mode)
    {
    case SUMMARY_MODE_NORMAL:
    case SUMMARY_MODE_BOX:
        sMonSummaryScreen.inputHandlingTaskId = CreateTask(Task_HandleInput, 0);
        break;
    case SUMMARY_MODE_LOCK_MOVES:
        sMonSummaryScreen.inputHandlingTaskId = CreateTask(Task_HandleInput, 0);
        break;
    case SUMMARY_MODE_SELECT_MOVE:
    case SUMMARY_MODE_MOVE_DELETER:
        sMonSummaryScreen.inputHandlingTaskId = CreateTask(Task_SetHandleReplaceMoveInput, 0);
        break;
    case SUMMARY_MODE_MOVES_ONLY:
    case SUMMARY_MODE_BOX_MOVES_ONLY:
        sMonSummaryScreen.inputHandlingTaskId = CreateTask(Task_HandleInput_MoveSelect, 0);
        break;
    }
}

static bool8 LoadGraphics(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        ResetSpriteData();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 3:
        DmaClearLarge(3, (void *)BG_VRAM, BG_VRAM_SIZE, 0x1000, 32);
        gMain.state++;
        break;
    case 4:
        InitBGs();
        gMain.state++;
        break;
    case 5:
        Text_LoadWindowTemplate(&gSummaryScreenWindowTemplate);
        gMain.state++;
        break;
    case 6:
        MultistepInitMenuWindowBegin(&gSummaryScreenWindowTemplate);
        gMain.state++;
        break;
    case 7:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 8:
        CreateSummaryScreenInputTask();
        gMain.state++;
        break;
    case 9:
        DmaCopy16Defvars(3, gSummaryScreenTextTiles, BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP(0x280), 10 * TILE_SIZE_4BPP);
        DmaCopy16Defvars(3, sButtons_Gfx, BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP(0x28A), sizeof(sButtons_Gfx));
        sMonSummaryScreen.loadGfxState = 0;
        gMain.state++;
        break;
    case 10:
        if (LoadPokemonSummaryScreenGraphics())
        {
            sMonSummaryScreen.loadGfxState = 0;
            gMain.state++;
        }
        break;
    case 11:
        ResetSpriteIds();
        gMain.state++;
        break;
    case 12:
        CopyMonToSummaryStruct(&sMonSummaryScreen.currentMon);
        if (!GetMonAilment(&sMonSummaryScreen.currentMon))
            PositionStatusSlidingWindow(0);
        else
            PositionStatusSlidingWindow(10);
        DrawPokerusCuredSymbol(&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 13:
        CreateMoveTypeIcons();
        CreateMonMarkingsSprite(&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 14:
        CreateCaughtBallSprite(&sMonSummaryScreen.currentMon);
        sMonSummaryScreen.loadGfxState = 0;
        gMain.state++;
        break;
    case 15:
        if ((sMonSummaryScreen.monSpriteId = LoadMonGfxAndSprite(&sMonSummaryScreen.currentMon, &sMonSummaryScreen.loadGfxState)) != 0xFF)
        {
            sMonSummaryScreen.loadGfxState = 0;
            gMain.state++;
        }
        break;
    case 16:
        SummaryScreen_LoadPalettes();
        DrawSummaryScreenNavigationDots();
        gMain.state++;
        break;
    case 17:
        if (sMonSummaryScreen.currPageIndex <= PSS_PAGE_SKILLS)
            sPageLabelPrinters[sMonSummaryScreen.currPageIndex]();
        gMain.state++;
        break;
    case 18:
        PrintMonInfo(&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 19:
        sTextPrinterFunctions[sMonSummaryScreen.currPageIndex](&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 20:
        if (GetMonData(&sMonSummaryScreen.currentMon, MON_DATA_IS_EGG))
            gBattle_BG3_X = 256;
        else
            gBattle_BG3_X = 0;
        gMain.state++;
        break;
    case 21:
        SetDefaultTilemaps();
        if (sMonSummaryScreen.firstMoveIndex != 0)
        {
            PositionPowerAccSlidingWindow(0, 0);
            PositionAppealJamSlidingWindow(0, 0);
        }
        else
        {
            PositionPowerAccSlidingWindow(10, 0);
            PositionAppealJamSlidingWindow(10, 0);
        }
        PrintSummaryWindowHeaderText();
        gMain.state++;
        break;
    case 22:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
            gMain.state++;
        break;
    default:
        SetVBlankCallback(VBlank);
        BeginHardwarePaletteFade(0xFF, 0, 16, 0, 1);
        SetMainCallback2(MainCB2);
        gPaletteFade.bufferTransferDisabled = FALSE;
#if DEBUG
        if (gLinkOpen == TRUE)
            InitDebugHexPrinter(BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP(0x2EF), 2 * BG_CHAR_SIZE, BG_SCREEN_ADDR(30), 3);
#endif
        return TRUE;
    }
    return FALSE;
}

static void CB2_InitSummaryScreen(void)
{
    while (LoadGraphics() != TRUE && MenuHelpers_IsLinkActive() != TRUE)
        ;
}

static void InitBGs(void)
{
    REG_BG0CNT = (BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256);
    REG_BG1CNT = (BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8) | BGCNT_16COLOR | BGCNT_TXT512x256);
    REG_BG2CNT = (BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(10) | BGCNT_16COLOR | BGCNT_TXT512x256);
    REG_BG3CNT = (BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(28) | BGCNT_16COLOR | BGCNT_TXT512x256);

    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;

    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;

    REG_BLDCNT = 0;
    REG_DISPCNT = (DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON);
}

static bool8 LoadPokemonSummaryScreenGraphics(void)
{
    switch (sMonSummaryScreen.loadGfxState)
    {
    case 0:
        LZDecompressVram(gSummaryScreen_Gfx, BG_CHAR_ADDR(0));
        break;
    case 1:
        CpuSet(gSummaryPage_Info_Tilemap, BG_SCREEN_ADDR(28), BG_SCREEN_SIZE / sizeof(u16));
        break;
    case 2:
        LZDecompressVram(gSummaryPage_InfoEgg_Tilemap, BG_SCREEN_ADDR(29));
        break;
    case 3:
        LZDecompressVram(gSummaryPage_Skills_Tilemap, BG_SCREEN_ADDR(9));
        break;
    case 4:
        CpuSet(gSummaryPage_BattleMoves_Tilemap, BG_SCREEN_ADDR(11), BG_SCREEN_SIZE / sizeof(u16));
        break;
    case 5:
        CpuSet(gSummaryPage_ContestMoves_Tilemap, BG_SCREEN_ADDR(13), BG_SCREEN_SIZE / sizeof(u16));
        break;
    case 6:
        LoadCompressedPalette(gSummaryScreen_Pal, BG_PLTT_ID(0), 5 * PLTT_SIZE_4BPP);
        break;
    case 7:
        LoadCompressedSpriteSheet(&sSpriteSheet_MoveTypes);
        break;
    case 8:
        LoadCompressedSpriteSheet(&sMoveSelectorSpriteSheet);
        break;
    case 9:
        LoadCompressedSpriteSheet(&sStatusIconsSpriteSheet);
        break;
    case 10:
        LoadCompressedSpritePalette(&sStatusIconsSpritePalette);
        break;
    case 11:
        LoadCompressedSpritePalette(&sMoveSelectorSpritePal);
        break;
    case 12:
        LoadCompressedPalette(gMoveTypes_Pal, OBJ_PLTT_ID(13), 3 * PLTT_SIZE_4BPP);
        sMonSummaryScreen.loadGfxState = 0;
        return TRUE;
    }

    sMonSummaryScreen.loadGfxState++;
    return FALSE;
}

static void SummaryScreen_LoadPalettes(void)
{
    LoadPalette(gSharedMenuPalette + 14, BG_PLTT_ID(8) + 1, PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 15, BG_PLTT_ID(8) + 8, PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 14, BG_PLTT_ID(8) + 15, PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 15, BG_PLTT_ID(8) + 9, PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 6,  BG_PLTT_ID(13) + 1, PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 10, BG_PLTT_ID(13) + 3, PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 14, BG_PLTT_ID(13) + 5, PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 6,  BG_PLTT_ID(13) + 7, PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 4,  BG_PLTT_ID(13) + 9, PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 8,  BG_PLTT_ID(13) + 11, PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 2,  BG_PLTT_ID(13) + 13, PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 3,  BG_PLTT_ID(13) + 14, PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 1,  BG_PLTT_ID(13) + 15, PLTT_SIZEOF(1));
    LoadPalette(gFontDefaultPalette,          BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    LoadPalette(gSharedMenuPalette + 3,  BG_PLTT_ID(15) + 9, PLTT_SIZEOF(1));
}

static void BeginCloseSummaryScreen(u8 taskId)
{
    PlaySE(SE_SELECT);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = CloseSummaryScreen;
}

static void CloseSummaryScreen(u8 taskId)
{
    if (Overworld_IsRecvQueueAtMax() != TRUE && !gPaletteFade.active)
    {
        gLastViewedMonIndex = sMonSummaryScreen.curMonIndex;

        ResetSpriteData();
        FreeAllSpritePalettes();
        StopCryAndClearCrySongs();
        m4aMPlayVolumeControl(&gMPlayInfo_BGM, TRACKS_ALL, 0x100);
        SetMainCallback2(sMonSummaryScreen.callback);
        DestroyTask(taskId);
    }
}

static void Task_HandleInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP))
    {
        ChangeSummaryPokemon(taskId, -1);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        ChangeSummaryPokemon(taskId, 1);
    }
    else if (JOY_NEW(DPAD_LEFT) || GetLRKeysPressed() == MENU_L_PRESSED)
    {
        SummaryScreenHandleLeftRightInput(taskId, -1);
    }
    else if (JOY_NEW(DPAD_RIGHT) || GetLRKeysPressed() == MENU_R_PRESSED)
    {
        SummaryScreenHandleLeftRightInput(taskId, 1);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (sMonSummaryScreen.currPageIndex >= PSS_PAGE_BATTLE_MOVES)
            SwitchToMoveSelection(taskId);
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_INFO)
            BeginCloseSummaryScreen(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        BeginCloseSummaryScreen(taskId);
    }
}

#define tMaxMoveIndex data[0]

static void Task_HandleReplaceMoveInput(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].tMaxMoveIndex = MAX_MON_MOVES;
        ChangeSelectedMove(taskId, -1, &sMonSummaryScreen.firstMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].tMaxMoveIndex = MAX_MON_MOVES;
        ChangeSelectedMove(taskId, 1, &sMonSummaryScreen.firstMoveIndex);
    }
    else if (JOY_NEW(DPAD_LEFT) || GetLRKeysPressed() == MENU_L_PRESSED)
    {
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES && (sMonSummaryScreen.firstMoveIndex != MAX_MON_MOVES || sMonSummaryScreen.newMove != MOVE_NONE))
            Menu_EraseWindowRect(0, 14, 9, 18);
        SummaryScreenHandleLeftRightInput(taskId, -1);
    }
    else if (JOY_NEW(DPAD_RIGHT) || GetLRKeysPressed() == MENU_R_PRESSED)
    {
        if (sMonSummaryScreen.currPageIndex != sMonSummaryScreen.maxPageIndex)
        {
            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES && (sMonSummaryScreen.firstMoveIndex != MAX_MON_MOVES || sMonSummaryScreen.newMove != MOVE_NONE))
                Menu_EraseWindowRect(0, 14, 9, 18);
            SummaryScreenHandleLeftRightInput(taskId, 1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (CanReplaceMove(taskId) == TRUE || sMonSummaryScreen.firstMoveIndex == MAX_MON_MOVES)
        {
            sMonSummaryScreen.secondMoveIndex = sMonSummaryScreen.firstMoveIndex;
            gSpecialVar_0x8005 = sMonSummaryScreen.secondMoveIndex;
            BeginCloseSummaryScreen(taskId);
        }
        else
        {
            PlaySE(SE_FAILURE);
            ShowCantForgetHMsWindow(taskId, sMonSummaryScreen.firstMoveIndex);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        sMonSummaryScreen.secondMoveIndex = MAX_MON_MOVES;
        gSpecialVar_0x8005 = sMonSummaryScreen.secondMoveIndex;
        BeginCloseSummaryScreen(taskId);
    }
}

static void Task_HandleInput_MoveSelect(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].tMaxMoveIndex = MAX_MON_MOVES;
        ChangeSelectedMove(taskId, -1, &sMonSummaryScreen.firstMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].tMaxMoveIndex = MAX_MON_MOVES;
        ChangeSelectedMove(taskId, 1, &sMonSummaryScreen.firstMoveIndex);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        if (sMonSummaryScreen.firstMoveIndex != MAX_MON_MOVES && !sMonSummaryScreen.lockMovesFlag)
        {
            if (!HasMoreThanOneMove(&sMonSummaryScreen.currentMon))
            {
                PlaySE(SE_FAILURE);
            }
            else
            {
                PlaySE(SE_SELECT);

                sMonSummaryScreen.secondMoveIndex = sMonSummaryScreen.firstMoveIndex;
                SetMainMoveSelectorColor(1);
                CreateMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR2);

                gTasks[taskId].func = Task_HandleInput_MovePositionSwitch;
            }
        }
        else
        {
            PlaySE(SE_SELECT);
            CloseMoveSelectMode(taskId);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseMoveSelectMode(taskId);
    }

}

static bool8 HasMoreThanOneMove(struct Pokemon *mon)
{
    u8 i;
    for (i = 1; i < MAX_MON_MOVES; i++)
    {
        if (GetMonMove(mon, i))
            return TRUE;
    }
    return FALSE;
}

static void Task_HandleInput_MovePositionSwitch(u8 taskId)
{
    if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].tMaxMoveIndex = MAX_MON_MOVES - 1;
        ChangeSelectedMove(taskId, -1, &sMonSummaryScreen.secondMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].tMaxMoveIndex = MAX_MON_MOVES - 1;
        ChangeSelectedMove(taskId, 1, &sMonSummaryScreen.secondMoveIndex);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        ExitMovePositionSwitchMode(taskId, 1);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        ExitMovePositionSwitchMode(taskId, -1);
    }
}

static void SwapMonMoves(void)
{
    struct Pokemon *party = sMonSummaryScreen.monList.mons;
    struct Pokemon *mon = &party[sMonSummaryScreen.curMonIndex];
    u8 moveIndex1 = sMonSummaryScreen.firstMoveIndex;
    u8 moveIndex2 = sMonSummaryScreen.secondMoveIndex;

    u16 move1 = GetMonData(mon, MON_DATA_MOVE1 + moveIndex1);
    u16 move2 = GetMonData(mon, MON_DATA_MOVE1 + moveIndex2);
    u8 move1pp = GetMonData(mon, MON_DATA_PP1 + moveIndex1);
    u8 move2pp = GetMonData(mon, MON_DATA_PP1 + moveIndex2);
    u8 ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);

    // Calculate PP bonuses
    u8 ppUpMask1 = gPPUpGetMask[moveIndex1];
    u8 ppBonusMove1 = (ppBonuses & ppUpMask1) >> (moveIndex1 * 2);
    u8 ppUpMask2 = gPPUpGetMask[moveIndex2];
    u8 ppBonusMove2 = (ppBonuses & ppUpMask2) >> (moveIndex2 * 2);
    ppBonuses &= ~ppUpMask1;
    ppBonuses &= ~ppUpMask2;
    ppBonuses |= (ppBonusMove1 << (moveIndex2 * 2)) + (ppBonusMove2 << (moveIndex1 * 2));

    // Swap the moves
    SetMonData(mon, MON_DATA_MOVE1 + moveIndex1, &move2);
    SetMonData(mon, MON_DATA_MOVE1 + moveIndex2, &move1);
    SetMonData(mon, MON_DATA_PP1 + moveIndex1, &move2pp);
    SetMonData(mon, MON_DATA_PP1 + moveIndex2, &move1pp);
    SetMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);
}

static void SwapBoxMonMoves(void)
{
    struct BoxPokemon *boxMons = sMonSummaryScreen.monList.boxMons;
    struct BoxPokemon *mon = &boxMons[sMonSummaryScreen.curMonIndex];
    u8 moveIndex1 = sMonSummaryScreen.firstMoveIndex;
    u8 moveIndex2 = sMonSummaryScreen.secondMoveIndex;

    u16 move1 = GetBoxMonData(mon, MON_DATA_MOVE1 + moveIndex1);
    u16 move2 = GetBoxMonData(mon, MON_DATA_MOVE1 + moveIndex2);
    u8 move1pp = GetBoxMonData(mon, MON_DATA_PP1 + moveIndex1);
    u8 move2pp = GetBoxMonData(mon, MON_DATA_PP1 + moveIndex2);
    u8 ppBonuses = GetBoxMonData(mon, MON_DATA_PP_BONUSES);

    // Calculate PP bonuses
    u8 ppUpMask1 = gPPUpGetMask[moveIndex1];
    u8 ppBonusMove1 = (ppBonuses & ppUpMask1) >> (moveIndex1 * 2);
    u8 ppUpMask2 = gPPUpGetMask[moveIndex2];
    u8 ppBonusMove2 = (ppBonuses & ppUpMask2) >> (moveIndex2 * 2);
    ppBonuses &= ~ppUpMask1;
    ppBonuses &= ~ppUpMask2;
    ppBonuses |= (ppBonusMove1 << (moveIndex2 * 2)) + (ppBonusMove2 << (moveIndex1 * 2));

    // Swap the moves
    SetBoxMonData(mon, MON_DATA_MOVE1 + moveIndex1, &move2);
    SetBoxMonData(mon, MON_DATA_MOVE1 + moveIndex2, &move1);
    SetBoxMonData(mon, MON_DATA_PP1 + moveIndex1, &move2pp);
    SetBoxMonData(mon, MON_DATA_PP1 + moveIndex2, &move1pp);
    SetBoxMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);
}

void Task_WaitForMoveSwapRefresh(u8 taskId)
{
    if (RefreshSummaryScreen())
    {
        sMonSummaryScreen.loadGfxState = 0;
        PrintMoveDetails(&sMonSummaryScreen.currentMon, &sMonSummaryScreen.firstMoveIndex);
        gTasks[taskId].func = Task_HandleInput_MoveSelect;
        SetSummaryTaskToWaitForLinkRecvQueueSpace(taskId);
    }
}

static void ExitMovePositionSwitchMode(u8 taskId, s8 swapMoves)
{
    PlaySE(SE_SELECT);

    DestroyMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR2);
    SetMainMoveSelectorColor(0);

    if (swapMoves == 1)
    {
        if (sMonSummaryScreen.firstMoveIndex != sMonSummaryScreen.secondMoveIndex)
        {
            if (sMonSummaryScreen.isBoxMon == FALSE)
                SwapMonMoves();
            else
                SwapBoxMonMoves();

            sMonSummaryScreen.firstMoveIndex = sMonSummaryScreen.secondMoveIndex;
            CopyMonToSummaryStruct(&sMonSummaryScreen.currentMon);
            sMonSummaryScreen.loadGfxState = 1;

            gTasks[taskId].func = Task_WaitForMoveSwapRefresh;
            return;
        }
    }
    else
    {
        PrintMoveDetails(&sMonSummaryScreen.currentMon, &sMonSummaryScreen.firstMoveIndex);
    }

    gTasks[taskId].func = Task_HandleInput_MoveSelect;
    SetSummaryTaskToWaitForLinkRecvQueueSpace(taskId);
}

#define tShowMoveDetailsAfterHmMessage data[13]

static void ChangeSelectedMove(u8 taskId, s8 direction, u8 *moveIndexPtr)
{
    s8 i;
    s8 newMoveIndex;
    s8 maxMoveIndex;
    bool8 shouldPrintMoveDetails;

    shouldPrintMoveDetails = TRUE;
    PlaySE(SE_SELECT);
    newMoveIndex = *moveIndexPtr;
    maxMoveIndex = (s8)gTasks[taskId].tMaxMoveIndex;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        newMoveIndex += direction;
        if (newMoveIndex > maxMoveIndex)
            newMoveIndex = 0;
        else if (newMoveIndex < 0)
            newMoveIndex = maxMoveIndex;

        if (GetMonMove(&sMonSummaryScreen.currentMon, newMoveIndex) != 0 || newMoveIndex == MAX_MON_MOVES)
            break;
    }

    if ((*moveIndexPtr == MAX_MON_MOVES
         && newMoveIndex != MAX_MON_MOVES
         && sMonSummaryScreen.newMove == MOVE_NONE)
         || gTasks[taskId].tShowMoveDetailsAfterHmMessage == 1)
    {
        PositionPowerAccSlidingWindow(2, newMoveIndex);
        PositionAppealJamSlidingWindow(2, newMoveIndex);
        gTasks[taskId].tShowMoveDetailsAfterHmMessage = 0;
        shouldPrintMoveDetails = FALSE;
    }
    if (*moveIndexPtr != MAX_MON_MOVES
        && newMoveIndex == MAX_MON_MOVES
        && sMonSummaryScreen.newMove == MOVE_NONE)
    {
        PositionPowerAccSlidingWindow(-2, newMoveIndex);
        PositionAppealJamSlidingWindow(-2, newMoveIndex);
    }

    *moveIndexPtr = newMoveIndex;
    // Get rid of the 'flicker' effect(while idle) when scrolling.
    if (moveIndexPtr == &sMonSummaryScreen.firstMoveIndex)
        KeepMoveSelectorVisible(0);
    else
        KeepMoveSelectorVisible(1);

    if (shouldPrintMoveDetails)
        PrintMoveDetails(&sMonSummaryScreen.currentMon, moveIndexPtr);
    SetSummaryTaskToWaitForLinkRecvQueueSpace(taskId);
}

static void SwitchToMoveSelection(u8 taskId)
{
    PlaySE(SE_SELECT);

    sMonSummaryScreen.firstMoveIndex = 0;
    PositionPowerAccSlidingWindow(2, 0);
    PositionAppealJamSlidingWindow(2, 0);

    if (!sMonSummaryScreen.lockMovesFlag)
    {
        sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_SWITCH;
        PrintSummaryWindowHeaderText();
    }

    TilemapFiveMovesDisplay(0);
    PrintNewMoveDetailsOrCancelText(&sMonSummaryScreen.currentMon);
    CreateMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR1);
    gTasks[taskId].func = Task_HandleInput_MoveSelect;
    SetSummaryTaskToWaitForLinkRecvQueueSpace(taskId);
}

static void CloseMoveSelectMode(u8 taskId)
{
    if (sMonSummaryScreen.firstMoveIndex != MAX_MON_MOVES)
    {
        PositionPowerAccSlidingWindow(-2, 0);
        PositionAppealJamSlidingWindow(-2, 0);
    }

    DestroyMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR1);
    TilemapFiveMovesDisplay(1);

    Menu_EraseWindowRect(15, 12, 28, 13);
    Menu_EraseWindowRect(11, 15, 28, 18);

    sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_INFO;
    PrintSummaryWindowHeaderText();

    gTasks[taskId].func = Task_HandleInput;
}

#define tSetupState data[0]

static void Task_SetHandleReplaceMoveInput(u8 taskId)
{
    switch (gTasks[taskId].tSetupState)
    {
    case 5:
        CreateMoveSelectorSprites(SPRITE_ARR_ID_MOVE_SELECTOR1);
        gTasks[taskId].tSetupState = 0;
        gTasks[taskId].func = Task_HandleReplaceMoveInput;
        break;
    case 0:
        sMonSummaryScreen.firstMoveIndex = 0;
        if (sMonSummaryScreen.newMove != MOVE_NONE)
        {
            PositionPowerAccSlidingWindow(10, 0);
            PositionAppealJamSlidingWindow(10, sMonSummaryScreen.firstMoveIndex);
        }

        TilemapFiveMovesDisplay(0);
        PrintNewMoveDetailsOrCancelText(&sMonSummaryScreen.currentMon);
        // fall through
    default:
        gTasks[taskId].tSetupState++;
        break;
    }
}

#undef tSetupState

static void SetDefaultTilemaps(void)
{
    if (sMonSummaryScreen.currPageIndex != PSS_PAGE_INFO)
    {
        DrawSummaryScreenNavigationDots();
        gBattle_BG1_X = 0x100;

        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_SKILLS)
            REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + BGCNT_SCREENBASE(8);

        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
            REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + BGCNT_SCREENBASE(10);

        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES)
            REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + BGCNT_SCREENBASE(12);
    }
}

#define tScrollState data[0]

static void PssScrollLeft(u8 taskId)
{
    u8 moveSelectionModeOffset;
    s16 *data = gTasks[taskId].data;

    switch (tScrollState)
    {
    case 0:
        if (sMonSummaryScreen.bgDisplayOrder == 0)
        {
            if (sMonSummaryScreen.currPageIndex != PSS_PAGE_INFO)
                gBattle_BG2_X = 0x100;

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_SKILLS)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FF) + BGCNT_SCREENBASE(8);

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FF) + BGCNT_SCREENBASE(10);
        }
        else
        {
            if (sMonSummaryScreen.currPageIndex != PSS_PAGE_INFO)
                gBattle_BG1_X = 0x100;

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_SKILLS)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + BGCNT_SCREENBASE(8);

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FF) + BGCNT_SCREENBASE(10);
        }

        tScrollState++;
        break;
    case 1:
        if (sMonSummaryScreen.bgDisplayOrder == 0)
        {
            int bgX = gBattle_BG1_X - 0x20;
            gBattle_BG1_X = bgX;
            if (bgX << 16 == 0)
            {
                REG_BG1CNT = (REG_BG1CNT & 0xFFFC) + BGCNT_PRIORITY(2);
                REG_BG2CNT = (REG_BG2CNT & 0xFFFC) + BGCNT_PRIORITY(1);
                tScrollState++;
            }
        }
        else
        {
            int bgX = gBattle_BG2_X - 0x20;
            gBattle_BG2_X = bgX;
            if (bgX << 16 == 0)
            {
                REG_BG1CNT = (REG_BG1CNT & 0xFFFC) + BGCNT_PRIORITY(1);
                REG_BG2CNT = (REG_BG2CNT & 0xFFFC) + BGCNT_PRIORITY(2);
                tScrollState++;
            }
        }
        break;
    case 2:
        sMonSummaryScreen.headerTextId = sMonSummaryScreen.currPageIndex + PSS_HEADER_TEXT_POKEMON_INFO;
        moveSelectionModeOffset = sMonSummaryScreen.mode - SUMMARY_MODE_SELECT_MOVE;
        if (moveSelectionModeOffset < 2)
        {
            sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_EMPTY;
            PrintNewMoveDetailsOrCancelText(&sMonSummaryScreen.currentMon);
            PrintMoveDetails(&sMonSummaryScreen.currentMon, &sMonSummaryScreen.firstMoveIndex);
            PrintMoveDetailLabels(sMonSummaryScreen.firstMoveIndex);
        }
        else
        {
            if (sMonSummaryScreen.currPageIndex >= PSS_PAGE_BATTLE_MOVES && (!sMonSummaryScreen.lockMovesFlag || sMonSummaryScreen.mode == SUMMARY_MODE_LOCK_MOVES))
                sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_INFO;
            else if (sMonSummaryScreen.currPageIndex == PSS_PAGE_INFO)
                sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_CANCEL;
            else
                sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_EMPTY;
        }
        tScrollState++;
        break;
    case 3:
        DrawSummaryScreenNavigationDots();
        PrintSummaryWindowHeaderText();
        tScrollState++;
        break;
    case 4:
        sTextPrinterFunctions[sMonSummaryScreen.currPageIndex](&sMonSummaryScreen.currentMon);
        sMonSummaryScreen.bgDisplayOrder ^= 1;
        tScrollState++;
        break;
    case 5:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
            gTasks[taskId].func = gSavedTaskFuncForLinkRecvQueueSpace;
        break;
    }
}

static void PssScrollRight(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tScrollState)
    {
    case 0:
        if (sMonSummaryScreen.bgDisplayOrder == 0)
        {
            gBattle_BG2_X = 0;
            tScrollState++;
        }
        else
        {
            gBattle_BG1_X = 0;
            tScrollState++;
        }
        break;
    case 1:
        if (sMonSummaryScreen.bgDisplayOrder == 0)
        {
            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_SKILLS)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FC) + (BGCNT_SCREENBASE(8) | BGCNT_PRIORITY(1));

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FC) + (BGCNT_SCREENBASE(10) | BGCNT_PRIORITY(1));

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES)
                REG_BG2CNT = (REG_BG2CNT & 0xE0FC) + (BGCNT_SCREENBASE(12) | BGCNT_PRIORITY(1));

            REG_BG1CNT = (REG_BG1CNT & 0xFFFC) + BGCNT_PRIORITY(2);
        }
        else
        {
            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_SKILLS)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FC) + (BGCNT_SCREENBASE(8) | BGCNT_PRIORITY(1));

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FC) + (BGCNT_SCREENBASE(10) | BGCNT_PRIORITY(1));

            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES)
                REG_BG1CNT = (REG_BG1CNT & 0xE0FC) + (BGCNT_SCREENBASE(12) | BGCNT_PRIORITY(1));

            REG_BG2CNT = (REG_BG2CNT & 0xFFFC) + BGCNT_PRIORITY(2);
        }

        tScrollState++;
        break;
    case 2:
        if (sMonSummaryScreen.bgDisplayOrder == 0)
        {
            gBattle_BG2_X += 32;
            if (gBattle_BG2_X == 0x100)
                tScrollState++;
        }
        else
        {
            gBattle_BG1_X += 32;
            if (gBattle_BG1_X == 0x100)
                tScrollState++;
        }
        break;
    case 3:
        sMonSummaryScreen.headerTextId = sMonSummaryScreen.currPageIndex + PSS_HEADER_TEXT_POKEMON_INFO;
        if (sMonSummaryScreen.mode == SUMMARY_MODE_SELECT_MOVE || sMonSummaryScreen.mode == SUMMARY_MODE_MOVE_DELETER)
        {
            sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_EMPTY;
            PrintNewMoveDetailsOrCancelText(&sMonSummaryScreen.currentMon);
            PrintMoveDetails(&sMonSummaryScreen.currentMon, &sMonSummaryScreen.firstMoveIndex);
            PrintMoveDetailLabels(sMonSummaryScreen.firstMoveIndex);
        }
        else
        {
            if (sMonSummaryScreen.currPageIndex >= PSS_PAGE_BATTLE_MOVES && (!sMonSummaryScreen.lockMovesFlag || sMonSummaryScreen.mode == SUMMARY_MODE_LOCK_MOVES))
                sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_INFO;
            else if (sMonSummaryScreen.currPageIndex == PSS_PAGE_INFO)
                sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_CANCEL;
            else
                sMonSummaryScreen.headerActionTextId = PSS_HEADER_TEXT_EMPTY;
        }
        tScrollState++;
        break;
    case 4:
        DrawSummaryScreenNavigationDots();
        PrintSummaryWindowHeaderText();
        tScrollState++;
        break;
    case 5:
        sTextPrinterFunctions[sMonSummaryScreen.currPageIndex](&sMonSummaryScreen.currentMon);
        sMonSummaryScreen.bgDisplayOrder ^= 1;
        tScrollState++;
        break;
    case 6:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
            gTasks[taskId].func = gSavedTaskFuncForLinkRecvQueueSpace;
        break;
    }
}

static void ChangePage(u8 taskId, s8 direction)
{
    sMonSummaryScreen.currPageIndex += direction;
    gSavedTaskFuncForLinkRecvQueueSpace = gTasks[taskId].func;
    HidePageSpecificSprites();
    gTasks[taskId].tScrollState = 0;

    if (direction == -1)
    {
        gTasks[taskId].func = PssScrollLeft;
    }
    else
    {
        gTasks[taskId].func = PssScrollRight;
        gTasks[taskId].func(taskId);
    }
}

#undef tScrollState

static void SummaryScreenHandleLeftRightInput(u8 taskId, s8 direction)
{
    if (!GetMonData(&sMonSummaryScreen.currentMon, MON_DATA_IS_EGG))
    {
        if (direction == -1 && sMonSummaryScreen.currPageIndex == sMonSummaryScreen.minPageIndex)
            return;
        if (direction ==  1 && sMonSummaryScreen.currPageIndex == sMonSummaryScreen.maxPageIndex)
            return;
        if (FindTaskIdByFunc(Task_SlidePowerAccWindow) == TASK_NONE && FindTaskIdByFunc(Task_SlideAppealJamWindow) == TASK_NONE)
        {
            PlaySE(SE_SELECT);
            ChangePage(taskId, direction);
        }
    }
}

static void ChangeSummaryPokemon(u8 taskId, s8 delta)
{
    s8 monId;

    if (sMonSummaryScreen.isBoxMon == TRUE)
    {
        if (sMonSummaryScreen.currPageIndex != PSS_PAGE_INFO)
        {
            if (delta == 1)
                delta = 0;
            else
                delta = 1;
        }
        else
        {
            if (delta == 1)
                delta = 2;
            else
                delta = 3;
        }

        monId = AdvanceStorageMonIndex(sMonSummaryScreen.monList.boxMons, sMonSummaryScreen.curMonIndex, sMonSummaryScreen.maxMonIndex, delta);
    }
    else
    {
        if (MenuHelpers_IsLinkActive() == TRUE && IsLinkDoubleBattle() == TRUE)
        {
            monId = AdvanceMultiBattleMonIndex(delta);
        }
        else
        {
            monId = AdvanceMonIndex(delta);
        }
    }

    if (monId != -1)
    {
        PlaySE(SE_SELECT);
        if (GetMonAilment(&sMonSummaryScreen.currentMon))
        {
            PositionStatusSlidingWindow(-2);
        }

        sMonSummaryScreen.curMonIndex = monId;
        sMonSummaryScreen.savedChangeMonTaskFunc = gTasks[taskId].func;
        gTasks[taskId].func = Task_ChangeSummaryMon;
    }
}

static s8 AdvanceMonIndex(s8 delta)
{
    struct Pokemon *mons = sMonSummaryScreen.monList.mons;
    s8 indexOffset = 0;
    
    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_INFO)
    {
        if (delta == -1 && sMonSummaryScreen.curMonIndex == 0)
            return -1;
        if (delta == 1 && sMonSummaryScreen.curMonIndex >= sMonSummaryScreen.maxMonIndex)
            return -1;
        return sMonSummaryScreen.curMonIndex + delta;
    }

    // unlike Emerald, the do while needs to be inversed in order to match
    while (1)
    {
        indexOffset += delta;
        if (sMonSummaryScreen.curMonIndex + indexOffset < 0 || sMonSummaryScreen.curMonIndex + indexOffset > sMonSummaryScreen.maxMonIndex)
            return -1;
        if (GetMonData(&mons[sMonSummaryScreen.curMonIndex + indexOffset], MON_DATA_IS_EGG) == 0)
            return sMonSummaryScreen.curMonIndex + indexOffset;
    }
}

static bool8 IsValidToViewInMulti(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        if (sMonSummaryScreen.currPageIndex != PSS_PAGE_INFO || !GetMonData(mon, MON_DATA_IS_EGG))
            return TRUE;
    }
    return FALSE;
}

s8 GetNextMultiBattleMonIndex(u8 orderIndex)
{
    while (1)
    {
        orderIndex++;
        if (orderIndex == PARTY_SIZE)
            return -1;
        if (IsValidToViewInMulti(&gPlayerParty[sMultiBattleOrder[orderIndex]]) == TRUE)
            return sMultiBattleOrder[orderIndex];
    }
}

s8 GetPreviousMultiBattleMonIndex(u8 orderIndex)
{
    while (1)
    {
        if (orderIndex == 0)
            return -1;
        orderIndex--;
        if (IsValidToViewInMulti(&gPlayerParty[sMultiBattleOrder[orderIndex]]) == TRUE)
            return sMultiBattleOrder[orderIndex];
    }
}

static s8 AdvanceMultiBattleMonIndex(s8 delta)
{
    u8 i;
    u8 arrId = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (sMultiBattleOrder[i] == sMonSummaryScreen.curMonIndex)
        {
            arrId = i;
            break;
        }
    }

    if ((delta == -1 && arrId == 0) || (delta == 1 && arrId == (PARTY_SIZE - 1)))
        return -1;
    if (delta != 1)
        return GetPreviousMultiBattleMonIndex(arrId);
    else if (arrId != (PARTY_SIZE - 1))
        return GetNextMultiBattleMonIndex(arrId);

    return -1;
}

static void Task_ChangeSummaryMon(u8 taskId)
{
    switch (gMain.state)
    {
    case 0:
        StopCryAndClearCrySongs();
        gMain.state++;
        break;
    case 1:
        DestroySpriteAndFreeResources(&gSprites[sMonSummaryScreen.monSpriteId]);
        gMain.state++;
        break;
    case 2:
        DestroySpriteAndFreeResources(&gSprites[sMonSummaryScreen.ballSpriteId]);
        gMain.state++;
        break;
    case 3:
        sMonSummaryScreen.loadGfxState = 0;
        sMonSummaryScreen.firstMoveIndex = 0;
        gMain.state++;
        break;
    case 4:
        CopyMonToSummaryStruct(&sMonSummaryScreen.currentMon);
        if (GetMonAilment(&sMonSummaryScreen.currentMon))
            PositionStatusSlidingWindow(2);
        DrawPokerusCuredSymbol(&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 5:
        if ((sMonSummaryScreen.monSpriteId = LoadMonGfxAndSprite(&sMonSummaryScreen.currentMon, &sMonSummaryScreen.loadGfxState)) != 0xFF)
        {
            sMonSummaryScreen.loadGfxState = 0;
            if (GetMonData(&sMonSummaryScreen.currentMon, MON_DATA_IS_EGG))
                gBattle_BG3_X = 256;
            else
                gBattle_BG3_X = 0;
            gMain.state++;
        }
        break;
    case 6:
        RemoveAndCreateMonMarkingsSprite(&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 7:
        CreateCaughtBallSprite(&sMonSummaryScreen.currentMon);
        gMain.state++;
        break;
    case 8:
        if (RefreshSummaryScreen())
        {
            sMonSummaryScreen.loadGfxState = 0;
            gMain.state++;
        }
        break;
    default:
        if (Overworld_IsRecvQueueAtMax() != TRUE)
        {
            gMain.state = 0;
            gTasks[taskId].func = sMonSummaryScreen.savedChangeMonTaskFunc;
        }
        break;
    }
}

static bool8 RefreshSummaryScreen(void)
{
    if (sMonSummaryScreen.loadGfxState == 0)
    {
        PrintMonInfo(&sMonSummaryScreen.currentMon);
        sMonSummaryScreen.loadGfxState++;
        return FALSE;
    }
    else
    {
        sPageRefreshFuncs[sMonSummaryScreen.currPageIndex](&sMonSummaryScreen.currentMon);
        return TRUE;
    }
}

static void RefreshInfoPage(struct Pokemon *mon)
{
    ClearInfoPageText();
    SummaryScreen_PrintPokemonInfo(mon);
}

static void RefreshSkillsPage(struct Pokemon *mon)
{
    ClearSkillsPageText();
    SummaryScreen_PrintPokemonSkills(mon);
}

static void RefreshMovesPage(struct Pokemon *mon)
{
    ClearMoveNamesAndPP();
    PrintMoveNamesAndPP(mon);
}

static void CopyMonToSummaryStruct(struct Pokemon *mon)
{
    if (!sMonSummaryScreen.isBoxMon)
    {
        struct Pokemon *partyMon = sMonSummaryScreen.monList.mons;
        *mon = partyMon[sMonSummaryScreen.curMonIndex];
    }
    else
    {
        struct BoxPokemon *boxMon = sMonSummaryScreen.monList.boxMons;
        BoxMonToMon(&boxMon[sMonSummaryScreen.curMonIndex], mon);
    }
}

static u8 LoadMonGfxAndSprite(struct Pokemon *mon, u8 *state)
{
    u16 species;
    u32 personality;
    u32 otId;
    const struct CompressedSpritePalette *palette;

    switch (*state)
    {
    default:
        return CreateMonSprite(mon);
    case 0:
        species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        personality = GetMonData(mon, MON_DATA_PERSONALITY);

        HandleLoadSpecialPokePic(
            &gMonFrontPicTable[species],
            gMonFrontPicCoords[species].size,
            gMonFrontPicCoords[species].y_offset,
            (void *)EWRAM_START,
            gMonSpriteGfxPtrs[B_POSITION_OPPONENT_LEFT],
            species,
            personality);
        *state += 1;
        return 0xFF;
    case 1:
        species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        personality = GetMonData(mon, MON_DATA_PERSONALITY);
        otId = GetMonData(mon, MON_DATA_OT_ID);

        palette = GetMonSpritePalStructFromOtIdPersonality(species, otId, personality);
        LoadCompressedSpritePalette(palette);
        SetMultiuseSpriteTemplateToPokemon(palette->tag, B_POSITION_OPPONENT_LEFT);
        *state += 1;
        return 0xFF;
    }
}

static u16 GetMonMove(struct Pokemon *mon, u8 moveIndex)
{
    switch (moveIndex)
    {
    case 0:
        return GetMonData(mon, MON_DATA_MOVE1);
    case 1:
        return GetMonData(mon, MON_DATA_MOVE2);
    case 2:
        return GetMonData(mon, MON_DATA_MOVE3);
    default:
        return GetMonData(mon, MON_DATA_MOVE4);
    }
}

static u16 GetMonMovePP(struct Pokemon *mon, u8 moveIndex)
{
    switch (moveIndex)
    {
    case 0:
        return GetMonData(mon, MON_DATA_PP1);
    case 1:
        return GetMonData(mon, MON_DATA_PP2);
    case 2:
        return GetMonData(mon, MON_DATA_PP3);
    default:
        return GetMonData(mon, MON_DATA_PP4);
    }
}

static bool8 CanReplaceMove(u8 taskId)
{
    struct Pokemon mon;
    u16 move;

    CopyMonToSummaryStruct(&mon);
    move = GetMonMove(&mon, sMonSummaryScreen.firstMoveIndex);
    if (IsMoveHm(move) == TRUE && sMonSummaryScreen.mode != SUMMARY_MODE_MOVE_DELETER)
        return FALSE;
    return TRUE;
}

#define tHmMessageFrameCounter data[14]
#define tMoveIndexBeforeHmMessage data[15]

static void Task_HandleInputCantForgetHMsMoves(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tHmMessageFrameCounter < 4)
    {
        tHmMessageFrameCounter++;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        gTasks[taskId].func = Task_HandleReplaceMoveInput;
        tMaxMoveIndex = MAX_MON_MOVES;
        tShowMoveDetailsAfterHmMessage = 1;
        sMonSummaryScreen.firstMoveIndex = tMoveIndexBeforeHmMessage;
        ChangeSelectedMove(taskId, -1, &sMonSummaryScreen.firstMoveIndex);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        gTasks[taskId].func = Task_HandleReplaceMoveInput;
        tMaxMoveIndex = MAX_MON_MOVES;
        tShowMoveDetailsAfterHmMessage = 1;
        sMonSummaryScreen.firstMoveIndex = tMoveIndexBeforeHmMessage;
        ChangeSelectedMove(taskId, 1, &sMonSummaryScreen.firstMoveIndex);
    }
    else if (JOY_NEW(DPAD_LEFT) || GetLRKeysPressed() == MENU_L_PRESSED)
    {
        if (sMonSummaryScreen.currPageIndex != PSS_PAGE_BATTLE_MOVES)
        {
            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES && (sMonSummaryScreen.firstMoveIndex != MAX_MON_MOVES || sMonSummaryScreen.newMove != MOVE_NONE))
                Menu_EraseWindowRect(0, 14, 9, 18);

            gTasks[taskId].func = Task_HandleReplaceMoveInput;

            SummaryScreenHandleLeftRightInput(taskId, -1);
            PositionPowerAccSlidingWindow(1, tMoveIndexBeforeHmMessage);
            PositionAppealJamSlidingWindow(1, tMoveIndexBeforeHmMessage);
        }
    }
    else if (JOY_NEW(DPAD_RIGHT) || GetLRKeysPressed() == MENU_R_PRESSED)
    {
        if (sMonSummaryScreen.currPageIndex != sMonSummaryScreen.maxPageIndex)
        {
            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES && (sMonSummaryScreen.firstMoveIndex != MAX_MON_MOVES || sMonSummaryScreen.newMove != MOVE_NONE))
                Menu_EraseWindowRect(0, 14, 9, 18);

            gTasks[taskId].func = Task_HandleReplaceMoveInput;

            SummaryScreenHandleLeftRightInput(taskId, 1);
            PositionPowerAccSlidingWindow(1, tMoveIndexBeforeHmMessage);
            PositionAppealJamSlidingWindow(1, tMoveIndexBeforeHmMessage);
        }
    }
    else if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PositionPowerAccSlidingWindow(2, tMoveIndexBeforeHmMessage);
        PositionAppealJamSlidingWindow(2, tMoveIndexBeforeHmMessage);

        gTasks[taskId].func = Task_HandleReplaceMoveInput;
    }
}

static void ShowCantForgetHMsWindow(u8 taskId, u8 moveIndex)
{
    s16 *data = gTasks[taskId].data;
    tHmMessageFrameCounter = 0;
    tMoveIndexBeforeHmMessage = moveIndex;

    PositionPowerAccSlidingWindow(-2, MAX_MON_MOVES);
    PositionAppealJamSlidingWindow(-2, MAX_MON_MOVES);
    Menu_EraseWindowRect(11, 15, 28, 18);
    Menu_PrintText(gText_HMMovesCantBeForgotten2, 11, 15);

    gTasks[taskId].func = Task_HandleInputCantForgetHMsMoves;
}

#undef tMaxMoveIndex
#undef tShowMoveDetailsAfterHmMessage
#undef tHmMessageFrameCounter
#undef tMoveIndexBeforeHmMessage

u8 GetMoveSlotToReplace(void)
{
    return sMonSummaryScreen.secondMoveIndex;
}

static void SummaryScreen_PlaceTextTile(u8 tile, u8 palette, u8 x, u8 y)
{
    u16 *vramAddr = (u16 *)BG_SCREEN_ADDR(30) + x + y * 32;
    vramAddr[0] = (palette << 12) + 0x200 + tile * 2 + 0x80;
    vramAddr[32] = (palette << 12) + 0x200 + tile * 2 + 0x81;
}

static void SummaryScreen_PlaceTextTile_White(u8 tile, u8 x, u8 y)
{
    SummaryScreen_PlaceTextTile(tile, 15, x, y);
}

static bool8 SetMonPicBackgroundPalette(struct Pokemon *mon)
{
    if (!IsMonShiny(mon))
    {
        LoadPalette(sMonPicBackgroundColor_Normal, BG_PLTT_ID(0) + 4, PLTT_SIZEOF(1));
        return FALSE;
    }
    else
    {
        LoadPalette(sMonPicBackgroundColor_Shiny, BG_PLTT_ID(0) + 4, PLTT_SIZEOF(1));
        return TRUE;
    }
}

#if ITALIAN || SPANISH
#define MON_LEVEL_LEFT 2
#define MON_LEVEL_RIGHT 10
#else
#define MON_LEVEL_LEFT 3
#define MON_LEVEL_RIGHT 9
#endif
#if SPANISH
#define DEX_NUMBER_X 19
#else
#define DEX_NUMBER_X 17
#endif

static void PrintMonInfo(struct Pokemon *mon)
{
    bool8 shiny;
    u16 dexNum;
    u8 *buffer;

    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        Menu_EraseWindowRect(1, 2, 4, 3);
        Menu_EraseWindowRect(MON_LEVEL_LEFT, 16, MON_LEVEL_RIGHT, 17);
        Menu_EraseWindowRect(0, 12, 11, 15);
        GetMonNickname(mon, gStringVar1);
        SummaryScreen_PrintColoredText(gStringVar1, PSS_TEXT_COLOR_WHITE, MON_LEVEL_LEFT, 16);
        LoadPalette(sMonPicBackgroundColor_Normal, BG_PLTT_ID(0) + 4, PLTT_SIZEOF(1));
    }
    else
    {
        shiny = SetMonPicBackgroundPalette(mon);
        dexNum = SpeciesToPokedexNum(GetMonData(mon, MON_DATA_SPECIES));
        if (dexNum != 0xFFFF)
        {
            if (!shiny)
            {
                SummaryScreen_PlaceTextTile_White(2, 1, 2);
                SummaryScreen_PrintColoredIntPixelCoords(dexNum, PSS_TEXT_COLOR_WHITE, 3, STR_CONV_MODE_LEADING_ZEROS, DEX_NUMBER_X, 16, 1);
            }
            else
            {
                SummaryScreen_PlaceTextTile(2, 8, 1, 2);
                SummaryScreen_PrintColoredIntPixelCoords(dexNum, PSS_TEXT_COLOR_YELLOW, 3, STR_CONV_MODE_LEADING_ZEROS, DEX_NUMBER_X, 16, 1);
            }
        }
        else
        {
            Menu_EraseWindowRect(1, 2, 4, 3);
        }

        buffer = gStringVar1;
        buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_WHITE);
        buffer = GetMonNickname(mon, buffer);
        buffer[0] = EXT_CTRL_CODE_BEGIN;
        buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
        buffer[2] = 0x3C;
        buffer[3] = EOS;
        Menu_PrintText(gStringVar1, 1, 12);

        PrintMonSpeciesLevelAndGender(mon);
    }
}

static void HidePageSpecificSprites(void)
{
    u8 i;

    // BUG: Unlike Emerald, this passes empty slots through to SetSpriteInvisibility,
    // which indexes gSprites with SPRITE_NONE (0xFF).
    for (i = 0; i < 28; i++)
        SetSpriteInvisibility(i, TRUE);

    Menu_EraseWindowRect(11, 4, 29, 18);
}

static void SummaryScreen_PrintPokemonInfoLabels(void)
{
    Menu_PrintText(gText_TypeSlash, 11, 6);
    SummaryScreen_PlaceTextTile_White(LANG_VAL(0, 2, 2, 2, 0), 22, 4);
    SummaryScreen_PlaceTextTile_White(LANG_VAL(2, 0, 0, 0, 2), 23, 4);
}

static void SummaryScreen_PrintPokemonInfo(struct Pokemon *mon)
{
    u8 i;
    u8 *buffer;
    u16 friendship;
    u8 language;
    u16 species;
    u8 ability;

    for (i = SPRITE_ARR_ID_TYPE; i < SPRITE_ARR_ID_TYPE + TYPE_ICON_SPRITE_COUNT; i++)
        SetSpriteInvisibility(i, TRUE);

    Menu_EraseWindowRect(11, 9, 28, 12);
    if (GetMonData(mon, MON_DATA_IS_EGG))
    {
        buffer = gStringVar1;
        buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_WHITE);
        buffer = StringCopy(buffer, gText_OTSlash);
        buffer = StringCopy(buffer, gText_FiveMarks);
        buffer[0] = EXT_CTRL_CODE_BEGIN;
        buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
        buffer[2] = 0x4E;
        buffer[3] = EOS;
        Menu_PrintText(gStringVar1, 11, 4);

        SummaryScreen_PrintColoredTextPixelCoords(gText_FiveMarks, PSS_TEXT_COLOR_WHITE, 193, 32, 1);
        SetTypeSpritePosAndPal(TYPE_MYSTERY, 120, 48, SPRITE_ARR_ID_TYPE);

        friendship = GetMonData(mon, MON_DATA_FRIENDSHIP);
        if (friendship <= 5)
            Menu_PrintText(gText_EggAboutToHatch, 11, 9);
        else if (friendship <= 10)
            Menu_PrintText(gText_EggWillHatchSoon, 11, 9);
        else if (friendship <= 40)
            Menu_PrintText(gText_EggWillTakeSomeTime, 11, 9);
        else
            Menu_PrintText(gText_EggWillTakeALongTime, 11, 9);

        PokemonSummaryScreen_PrintEggTrainerMemo(mon, 11, 14);
    }
    else
    {
        GetMonData(mon, MON_DATA_OT_NAME, gStringVar2);
        language = GetMonData(mon, MON_DATA_LANGUAGE);
        ConvertInternationalString(gStringVar2, language);

        buffer = gStringVar1;
        buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_WHITE);
        buffer = StringCopy(buffer, gText_OTSlash);

        if (GetMonData(mon, MON_DATA_OT_GENDER) == MALE)
            buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_BLUE);
        else
            buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_PINK);

        buffer = StringCopy(buffer, gStringVar2);
        buffer[0] = EXT_CTRL_CODE_BEGIN;
        buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
        buffer[2] = 0x4E;
        buffer[3] = EOS;
        Menu_PrintText(gStringVar1, 11, 4);

        SummaryScreen_PrintColoredIntPixelCoords(GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF, PSS_TEXT_COLOR_WHITE, 5, STR_CONV_MODE_LEADING_ZEROS, 193, 32, 1);

        species = GetMonData(mon, MON_DATA_SPECIES);
        SetTypeSpritePosAndPal(gSpeciesInfo[species].types[0], 120, 48, SPRITE_ARR_ID_TYPE);
        if (gSpeciesInfo[species].types[0] != gSpeciesInfo[species].types[1])
            SetTypeSpritePosAndPal(gSpeciesInfo[species].types[1], 160, 48, SPRITE_ARR_ID_TYPE + 1);

        ability = GetAbilityBySpecies(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_ABILITY_NUM));
        SummaryScreen_PrintColoredText(gAbilityNames[ability], PSS_TEXT_COLOR_WHITE, 11, 9);
        Menu_PrintText(gAbilityDescriptionPointers[ability], 11, 11);

        PokemonSummaryScreen_PrintTrainerMemo(mon, 11, 14);
    }
}

static void PrintInfoPageText(struct Pokemon *mon)
{
    SummaryScreen_PrintPokemonInfoLabels();
    SummaryScreen_PrintPokemonInfo(mon);
}

static void ClearInfoPageText(void)
{
    Menu_EraseWindowRect(14, 4, 18, 5);
    Menu_EraseWindowRect(25, 4, 30, 5);
    Menu_EraseWindowRect(11, 9, 28, 12);
    Menu_EraseWindowRect(11, 14, 28, 17);
}

static void SummaryScreen_PrintPokemonSkillsLabels(void)
{
    SummaryScreen_PrintColoredText(gText_ExpPoints, PSS_TEXT_COLOR_WHITE, 11, 14);
    SummaryScreen_PrintColoredText(gText_NextLv, PSS_TEXT_COLOR_WHITE, 11, 16);
    Menu_PrintText(gText_NextLvEmpty, 21, 16);

    SummaryScreen_PrintColoredTextCentered(gText_HP4, PSS_TEXT_COLOR_WHITE, 11, 7, 42);
    SummaryScreen_PrintColoredTextCentered(gText_Attack3, PSS_TEXT_COLOR_WHITE, 11, 9, 42);
    SummaryScreen_PrintColoredTextCentered(gText_Defense3, PSS_TEXT_COLOR_WHITE, 11, 11, 42);
    SummaryScreen_PrintColoredTextCentered(gText_SpAtk4, PSS_TEXT_COLOR_WHITE, 22, 7, 36);
    SummaryScreen_PrintColoredTextCentered(gText_SpDef4, PSS_TEXT_COLOR_WHITE, 22, 9, 36);
    SummaryScreen_PrintColoredTextCentered(gText_Speed2, PSS_TEXT_COLOR_WHITE, 22, 11, 36);
}

static void SummaryScreen_PrintPokemonSkills(struct Pokemon *mon)
{
    u8 i;
    u16 heldItem;
    u8 *buffer;

    for (i = SPRITE_ARR_ID_TYPE; i < SPRITE_ARR_ID_TYPE + TYPE_ICON_SPRITE_COUNT; i++)
        SetSpriteInvisibility(i, TRUE);

    heldItem = GetMonData(mon, MON_DATA_HELD_ITEM);
    PrintHeldItemName(heldItem, 11, 4);
    PrintRibbonCount(mon);

    buffer = gStringVar1;

    ConvertIntToDecimalStringSimple(buffer, GetMonData(mon, MON_DATA_EXP));
    MenuPrint_RightAligned(buffer, 29, 14);
    DrawExperienceProgressBar(mon, 23, 16);

    ConvertIntToDecimalStringSimple(buffer, GetMonData(mon, MON_DATA_ATK));
    MenuPrint_Centered(buffer, 16, 9, 50);

    ConvertIntToDecimalStringSimple(buffer, GetMonData(mon, MON_DATA_DEF));
    MenuPrint_Centered(buffer, 16, 11, 50);

    ConvertIntToDecimalStringSimple(buffer, GetMonData(mon, MON_DATA_SPATK));
    MenuPrint_Centered(buffer, 27, 7, 18);

    ConvertIntToDecimalStringSimple(buffer, GetMonData(mon, MON_DATA_SPDEF));
    MenuPrint_Centered(buffer, 27, 9, 18);

    ConvertIntToDecimalStringSimple(buffer, GetMonData(mon, MON_DATA_SPEED));
    MenuPrint_Centered(buffer, 27, 11, 18);

    buffer = AlignInt1InMenuWindow(buffer, GetMonData(mon, MON_DATA_HP), 24, 1);
    *buffer++ = CHAR_SLASH;
    buffer = AlignInt1InMenuWindow(buffer, GetMonData(mon, MON_DATA_MAX_HP), 48, 1);

    Menu_PrintTextPixelCoords(gStringVar1, 126, 56, 1);
}

static void PrintSkillsPageText(struct Pokemon *mon)
{
    SummaryScreen_PrintPokemonSkillsLabels();
    SummaryScreen_PrintPokemonSkills(mon);
}

static void ClearSkillsPageText(void)
{
    Menu_EraseWindowRect(11, 4, 19, 5);
    Menu_EraseWindowRect(16, 7, 21, 8);
    Menu_EraseWindowRect(17, 9, 21, 12);
    Menu_EraseWindowRect(27, 7, 29, 12);
    Menu_EraseWindowRect(22, 14, 28, 15);
    Menu_EraseWindowRect(23, 16, 28, 17);
}

static void PrintMoveDetailLabels(u8 moveIndex)
{
    if (sMonSummaryScreen.newMove != MOVE_NONE || moveIndex != MAX_MON_MOVES)
    {
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
        {
            SummaryScreen_PrintColoredText(gText_Power, PSS_TEXT_COLOR_WHITE, 1, 15);
            SummaryScreen_PrintColoredText(gText_Accuracy2, PSS_TEXT_COLOR_WHITE, 1, 17);
        }
        else
        {
            SummaryScreen_PrintColoredText(gText_Appeal, PSS_TEXT_COLOR_WHITE, 1, 15);
            SummaryScreen_PrintColoredText(gText_Jam, PSS_TEXT_COLOR_WHITE, 1, 17);
        }
    }
}

static void PrintMoveNamesAndPP(struct Pokemon *mon)
{
    u8 i;
    u16 move;
    u16 curPP;
    u8 ppBonuses;
    u8 maxPP;
    u8 *buffer;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        move = GetMonMove(mon, i);
        curPP = GetMonMovePP(mon, i);

        if (move == MOVE_NONE)
        {
            SetSpriteInvisibility(i + SPRITE_ARR_ID_TYPE, TRUE);
            SummaryScreen_PrintColoredText(gText_OneDash, PSS_TEXT_COLOR_WHITE, 15, (2 * i) + 4);
            Menu_PrintText(gText_TwoDashes, 26, (2 * i) + 4);
        }
        else
        {
            if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
                SetTypeSpritePosAndPal(gBattleMoves[move].type, 87, ((2 * i) + 4) * 8, i + SPRITE_ARR_ID_TYPE);
            else
                SetTypeSpritePosAndPal(gContestMoves[move].contestCategory + NUMBER_OF_MON_TYPES, 87, ((2 * i) + 4) * 8, i + SPRITE_ARR_ID_TYPE);

            SummaryScreen_PrintColoredText(gMoveNames[move], PSS_TEXT_COLOR_WHITE, 15, (2 * i) + 4);
            SummaryScreen_PlaceTextTile_White(1, 24, (2 * i) + 4);

            ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
            maxPP = CalculatePPWithBonus(move, ppBonuses, i);

            buffer = gStringVar1;
            buffer = AlignInt1InMenuWindow(buffer, curPP, 14, 1);
            *buffer++ = CHAR_SLASH;
            AlignInt1InMenuWindow(buffer, maxPP, 32, 1);
            Menu_PrintText(gStringVar1, 25, (2 * i) + 4);
        }
    }
}

static void PrintNewMoveDetailsOrCancelText(struct Pokemon *mon)
{
    u8 *buffer;
    u16 move;
    u8 pp;

    if (sMonSummaryScreen.newMove == MOVE_NONE)
    {
        SummaryScreen_PrintColoredText(gText_Cancel2, PSS_TEXT_COLOR_WHITE, 15, 12);
        return;
    }

    move = sMonSummaryScreen.newMove;

    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
        SetTypeSpritePosAndPal(gBattleMoves[move].type, 87, 96, SPRITE_ARR_ID_TYPE + MAX_MON_MOVES);
    else
        SetTypeSpritePosAndPal(gContestMoves[move].contestCategory + NUMBER_OF_MON_TYPES, 87, 96, SPRITE_ARR_ID_TYPE + MAX_MON_MOVES);

    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
        SummaryScreen_PrintColoredText(gMoveNames[move], PSS_TEXT_COLOR_PINK, 15, 12);
    else
        SummaryScreen_PrintColoredText(gMoveNames[move], PSS_TEXT_COLOR_BLUE, 15, 12);

    SummaryScreen_PlaceTextTile_White(1, 24, 12);

    buffer = gStringVar1;
    pp = gBattleMoves[move].pp;
    buffer = AlignInt1InMenuWindow(buffer, pp, 14, 1);
    *buffer++ = CHAR_SLASH;
    buffer = AlignInt1InMenuWindow(buffer, pp, 32, 1);
    Menu_PrintText(gStringVar1, 25, 12);
}

static void ClearMoveNamesAndPP(void)
{
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
        Menu_EraseWindowRect(15, (i * 2) + 4, 28, (i * 2) + 5);
}

u16 GetSummarySelectedMoveId(struct Pokemon *mon, u8 selectedMoveIndex)
{
    u16 move;

    if (selectedMoveIndex != MAX_MON_MOVES)
    {
        move = GetMonMove(mon, selectedMoveIndex);
    }
    else
    {
        if (sMonSummaryScreen.newMove != MOVE_NONE)
            move = sMonSummaryScreen.newMove;
        else
            move = MOVE_UNAVAILABLE;
    }

    return move;
}

void PrintSelectedMoveStats(struct Pokemon *mon, u8 *selectedMoveIndex)
{
    u16 move = GetSummarySelectedMoveId(mon, *selectedMoveIndex);

    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
    {
        PrintMovePowerAndAccuracy(move);
        DrawContestMoveHearts(MOVE_UNAVAILABLE);
    }
    else
    {
        DrawContestMoveHearts(move);
    }
}

static void PrintMoveDetails(struct Pokemon *mon, u8 *selectedMoveIndex)
{
    u16 move = GetSummarySelectedMoveId(mon, *selectedMoveIndex);
    Menu_EraseWindowRect(11, 15, 28, 18);

    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
        PrintBattleMoveDescription(move);
    else
        PrintContestMoveDescription(move);

    PrintSelectedMoveStats(mon, selectedMoveIndex);
}

static void PrintBattleMoveDescription(u16 move)
{
    if (move != MOVE_UNAVAILABLE)
        Menu_PrintText(gMoveDescriptionPointers[move - 1], 11, 15);
}

static void PrintContestMoveDescription(u16 move)
{
    if (move != MOVE_UNAVAILABLE)
        Menu_PrintText(gContestEffectDescriptionPointers[gContestMoves[move].effect], 11, 15);
}

static void PrintMovePowerAndAccuracy(u16 move)
{
    u8 *buffer;

    if (move != MOVE_UNAVAILABLE)
    {
        if (gBattleMoves[move].power <= 1)
        {
            buffer = gStringVar1;
            buffer = AlignStringInMenuWindow(buffer, gText_ThreeDashes, 21, 1);
            Menu_PrintText(gStringVar1, 7, 15);
        }
        else
        {
            buffer = gStringVar1;
            buffer = AlignInt1InMenuWindow(buffer, gBattleMoves[move].power, 21, 1);
            Menu_PrintText(gStringVar1, 7, 15);
        }

        if (gBattleMoves[move].accuracy == 0)
        {
            buffer = gStringVar1;
            buffer = AlignStringInMenuWindow(buffer, gText_ThreeDashes, 21, 1);
            Menu_PrintText(gStringVar1, 7, 17);
        }
        else
        {
            buffer = gStringVar1;
            buffer = AlignInt1InMenuWindow(buffer, gBattleMoves[move].accuracy, 21, 1);
            Menu_PrintText(gStringVar1, 7, 17);
        }
    }
}

static void DrawContestMoveHearts(u16 move)
{
    u8 i;
    u8 effectValue;
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(13);
    u16 tile;

    // The function didn't change much between Ruby and Emerald, but unlike
    // Emerald, shifts are oddly an absolute requirement to match.
    if (move != MOVE_UNAVAILABLE)
    {
        effectValue = gContestEffects[gContestMoves[move].effect].appeal;
        if (effectValue != 0xFF)
            effectValue /= 10;

        for (i = 0; i < MAX_CONTEST_MOVE_HEARTS; i++)
        {
            if (effectValue != 0xFF && i < effectValue)
                tile = TILE_FILLED_APPEAL_HEART;
            else
                tile = TILE_EMPTY_APPEAL_HEART;

            // The offset number has to go first, or else, r1 gets swapped with r0.
            tilemap[0x1E6 + ((i >> 2) << 5) + (i & 3)] = tile;
        }
    }

    if (move != MOVE_UNAVAILABLE)
    {
        effectValue = gContestEffects[gContestMoves[move].effect].jam;
        if (effectValue != 0xFF)
            effectValue /= 10;

        for (i = 0; i < MAX_CONTEST_MOVE_HEARTS; i++)
        {
            if (effectValue != 0xFF && i < effectValue)
                tile = TILE_FILLED_JAM_HEART;
            else
                tile = TILE_EMPTY_JAM_HEART;

            // match order above
            tilemap[0x226 + ((i >> 2) << 5) + (i & 3)] = tile;
        }
    }
}

static bool8 DoesMonOTMatchOwner(struct Pokemon *mon)
{
    u32 trainerId;

    if (sMonSummaryScreen.monList.mons == gEnemyParty)
    {
        u8 multiID = GetMultiplayerId() ^ 1;
        trainerId = gLinkPlayers[multiID].trainerId & 0xFFFF;
        StringCopy(gStringVar1, gLinkPlayers[multiID].name);
        StripExtCtrlCodes(gStringVar1);
    }
    else
    {
        trainerId = GetPlayerIDAsU32() & 0xFFFF;
        StringCopy(gStringVar1, gSaveBlock2.playerName);
    }

    if (trainerId != (GetMonData(mon, MON_DATA_OT_ID) & 0xFFFF))
        return FALSE;

    GetMonData(mon, MON_DATA_OT_NAME, gStringVar2);

    if (!StringCompareWithoutExtCtrlCodes(gStringVar1, gStringVar2))
        return TRUE;

    return FALSE;
}

static void PokemonSummaryScreen_PrintEggTrainerMemo(struct Pokemon *mon, u8 left, u8 top)
{
    metloc_u8_t metLocation;
    u8 gameMet = GetMonData(mon, MON_DATA_MET_GAME);

    if (!(gameMet == VERSION_RUBY || gameMet == VERSION_SAPPHIRE || gameMet == VERSION_EMERALD))
    {
        Menu_PrintText(gText_PeculiarEggTrade, left, top);
        return;
    }

    metLocation = GetMonData(mon, MON_DATA_MET_LOCATION);

    if (metLocation == METLOC_FATEFUL_ENCOUNTER)
    {
        // Eggs received from Pokemon Box.
        Menu_PrintText(gText_PeculiarEggNicePlace, left, top);
        return;
    }

    do
    {
        if (!DoesMonOTMatchOwner(mon))
        {
            Menu_PrintText(gText_PeculiarEggTrade, left, top);
            return;
        }
    } while (0);

    if (metLocation == METLOC_SPECIAL_EGG)
    {
        Menu_PrintText(gText_EggFromHotSprings, left, top);
        return;
    }

    Menu_PrintText(gText_OddEggFoundByCouple, left, top);
}

static void PokemonSummaryScreen_PrintTrainerMemo(struct Pokemon *mon, u8 left, u8 top)
{
    metloc_u8_t metLocation;
    u8 gameMet;
    u8 *ptr = gStringVar4;
    u8 nature = GetNature(mon);

#if ENGLISH
    ptr = SummaryScreen_CopyColoredString(ptr, gNatureNamePointers[nature], PSS_TEXT_COLOR_RED);
    if (nature != NATURE_BOLD && nature != NATURE_GENTLE)
        ptr = StringCopy(ptr, gText_TrainerMemo_NatureSeparator);
    ptr = StringCopy(ptr, gText_TrainerMemo_Nature);
#else
    ptr = StringCopy(gStringVar4, gText_TrainerMemo_Nature);
    ptr = SummaryScreen_CopyColoredString(ptr, gNatureNamePointers[nature], PSS_TEXT_COLOR_RED);
    ptr = StringCopy(ptr, gText_TrainerMemo_NatureSeparator);
#endif

    if (DoesMonOTMatchOwner(mon) == TRUE)
    {
        metLocation = GetMonData(mon, MON_DATA_MET_LOCATION);

        if (GetMonData(mon, MON_DATA_MET_LEVEL) == 0)
        {
            ptr = PokemonSummaryScreen_CopyPokemonLevel(ptr, EGG_HATCH_LEVEL);
            *ptr = CHAR_NEWLINE;
            ptr++;

            GetMapNameHandleEvilTeamHideout(gStringVar1, metLocation);
            ptr = SummaryScreen_CopyColoredString(ptr, gStringVar1, PSS_TEXT_COLOR_RED);
            StringCopy(ptr, gText_TrainerMemo_Hatched);
        }
        else if (metLocation >= MAPSEC_NONE)
        {
            *ptr = CHAR_NEWLINE;
            ptr++;

            StringCopy(ptr, gText_TrainerMemo_ObtainedInTrade);
        }
        else
        {
            u8 levelMet = GetMonData(mon, MON_DATA_MET_LEVEL);

            ptr = PokemonSummaryScreen_CopyPokemonLevel(ptr, levelMet);
            *ptr = CHAR_NEWLINE;
            ptr++;

            GetMapNameHandleEvilTeamHideout(gStringVar1, metLocation);
            ptr = SummaryScreen_CopyColoredString(ptr, gStringVar1, PSS_TEXT_COLOR_RED);
            StringCopy(ptr, gText_TrainerMemo_MetMatchingOT);
        }
    }
    else
    {
        gameMet = GetMonData(mon, MON_DATA_MET_GAME);

        if (!(gameMet == VERSION_RUBY || gameMet == VERSION_SAPPHIRE || gameMet == VERSION_EMERALD))
        {
            *ptr = CHAR_NEWLINE;
            ptr++;

            StringCopy(ptr, gText_TrainerMemo_ObtainedInTrade);
        }
        else
        {
            metLocation = GetMonData(mon, MON_DATA_MET_LOCATION);
            if (metLocation == METLOC_FATEFUL_ENCOUNTER)
            {
                u8 levelMet = GetMonData(mon, MON_DATA_MET_LEVEL);

                ptr = PokemonSummaryScreen_CopyPokemonLevel(ptr, levelMet);
                *ptr = CHAR_NEWLINE;
                ptr++;

                StringCopy(ptr, gText_TrainerMemo_FatefulEncounter);
            }
            else if (metLocation >= MAPSEC_NONE)
            {
                *ptr = CHAR_NEWLINE;
                ptr++;

                StringCopy(ptr, gText_TrainerMemo_ObtainedInTrade);
            }
            else
            {
                u8 levelMet = GetMonData(mon, MON_DATA_MET_LEVEL);

                ptr = PokemonSummaryScreen_CopyPokemonLevel(ptr, levelMet);
                *ptr = CHAR_NEWLINE;
                ptr++;

                GetMapNameHandleEvilTeamHideout(gStringVar1, metLocation);
                ptr = SummaryScreen_CopyColoredString(ptr, gStringVar1, PSS_TEXT_COLOR_RED);
                StringCopy(ptr, gText_TrainerMemo_MetDifferentOT);
            }
        }
    }

    Menu_PrintText(gStringVar4, left++, top++);
}

static void PrintMonSpeciesLevelAndGender(struct Pokemon *mon)
{
    u16 species;
    u8 *buffer;
    u8 level;

    species = GetMonData(mon, MON_DATA_SPECIES);

    buffer = gStringVar1;
    buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_WHITE);
    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR;
    buffer[2] = 0x7;
    buffer[3] = CHAR_SLASH;
    buffer += 4;
    buffer = StringCopy(buffer, gSpeciesNames[species]);

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
    buffer[2] = 0x50;
    buffer[3] = EOS;

    Menu_PrintText(gStringVar1, 0, 14);
    Menu_EraseWindowRect(MON_LEVEL_LEFT, 16, MON_LEVEL_RIGHT, 17);

    level = GetMonData(mon, MON_DATA_LEVEL);

    buffer = SummaryScreen_SetTextColor(gStringVar1, PSS_TEXT_COLOR_WHITE);
    buffer[0] = CHAR_LV;
    buffer += 1;
#if SPANISH
    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR;
    buffer[2] = 1;
    buffer += 3;
#endif
    buffer = ConvertIntToDecimalStringSimple(buffer, level);

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
    buffer[2] = 0x20;
    buffer[3] = EOS;

    Menu_PrintText(gStringVar1, 3, 16);
    PrintGenderSymbol(mon, 7, 16);
}

static void PrintGenderSymbol(struct Pokemon *mon, u8 left, u8 top)
{
    const u8 *genderSymbol;
    u8 color;
    u8 bottom;
    u16 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);

    if (species != SPECIES_NIDORAN_M && species != SPECIES_NIDORAN_F)
    {
        u8 gender = GetMonGender(mon);
        switch (gender)
        {
        default:
            bottom = top + 1;
            Menu_EraseWindowRect(left, top, left, bottom);
            return;
        case MON_MALE:
            genderSymbol = gText_MaleSymbol;
            color = PSS_TEXT_COLOR_MALE_SYMBOL;
            break;
        case MON_FEMALE:
            genderSymbol = gText_FemaleSymbol;
            color = PSS_TEXT_COLOR_FEMALE_SYMBOL;
            break;
        }

        SummaryScreen_PrintColoredText(genderSymbol, color, left, top);
    }
}

u8 GetRibbonCount(struct Pokemon *mon)
{
    u8 ribbonCount = 0;
    ribbonCount += GetMonData(mon, MON_DATA_COOL_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_BEAUTY_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_CUTE_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_SMART_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_TOUGH_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_CHAMPION_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_WINNING_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_VICTORY_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_ARTIST_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_EFFORT_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_MARINE_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_LAND_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_SKY_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_COUNTRY_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_NATIONAL_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_EARTH_RIBBON);
    ribbonCount += GetMonData(mon, MON_DATA_WORLD_RIBBON);

    return ribbonCount;
}

static void PrintRibbonCount(struct Pokemon *mon)
{
    u8 ribbonCount = GetRibbonCount(mon);

    if (ribbonCount == 0)
    {
        StringCopy(gStringVar1, gText_None);
    }
    else
    {
        u8 ribbonsStringLength;
        u8 *text;

        StringCopy(gStringVar1, gText_Ribbons00);
        ribbonsStringLength = StringLength(gStringVar1);

        text = &gStringVar1[ribbonsStringLength - 2];

        text[0] = EXT_CTRL_CODE_BEGIN;
        text[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        text[2] = 6;
        ConvertIntToDecimalStringN(&text[3], ribbonCount, STR_CONV_MODE_RIGHT_ALIGN, 2);
    }

    Menu_PrintText(sText_RibbonCountWithClear, 21, 4);
}

static void PrintHeldItemName(u16 itemId, u8 left, u8 top)
{
    if (itemId == ITEM_ENIGMA_BERRY
     && MenuHelpers_IsLinkActive() == TRUE
     && IsLinkDoubleBattle() == TRUE
     && (sMonSummaryScreen.curMonIndex == 1 || sMonSummaryScreen.curMonIndex == 4 || sMonSummaryScreen.curMonIndex == 5))
        StringCopy(gStringVar1, GetItemName(itemId));
    else if (itemId == ITEM_NONE)
        StringCopy(gStringVar1, gText_None);
    else
        CopyItemName(itemId, gStringVar1);

    Menu_PrintText(sText_HeldItemNameWithClear, left, top);
}

static void DrawExperienceProgressBar(struct Pokemon *mon, u8 left, u8 top)
{
    u32 curExperience;
    u8 level;
    u16 species;
    u8 i;
    u16 *vramAddr;
    u32 expToNextLevel = 0;
    s64 numExpProgressBarTicks = 0;

    curExperience = GetMonData(mon, MON_DATA_EXP);
    level = GetMonData(mon, MON_DATA_LEVEL);
    species = GetMonData(mon, MON_DATA_SPECIES);

    // The experience progress bar is shown as empty when the Pokemon is already level 100.
    if (level < MAX_LEVEL)
    {
        u32 nextLevelExp;
        u32 expSinceLastLevel;
        u32 expBetweenLevels;
        u32 curLevelExperience;

        nextLevelExp = gExperienceTables[gSpeciesInfo[species].growthRate][level + 1];
        expToNextLevel = nextLevelExp - curExperience;
        curLevelExperience = gExperienceTables[gSpeciesInfo[species].growthRate][level];
        expBetweenLevels = (nextLevelExp - curLevelExperience);
        expSinceLastLevel = curExperience - curLevelExperience;

        // Calculate the number of 1-pixel "ticks" to illuminate in the experience progress bar.
        // There are 8 tiles that make up the bar, and each tile has 8 "ticks". Hence, the numerator
        // is multiplied by 64.
        numExpProgressBarTicks = (expSinceLastLevel * 64) / expBetweenLevels;
        if (numExpProgressBarTicks == 0 && expSinceLastLevel != 0)
        {
            // Ensure sure some exp. gain is visible in the progress bar.
            numExpProgressBarTicks = 1;
        }
    }

    ConvertIntToDecimalStringSimple(gStringVar1, expToNextLevel);
    MenuPrint_RightAligned(gStringVar1, left + 6, top);


    // Draw each of the 8 tiles that make up the experience progress bar.
    vramAddr = (u16 *)(BG_SCREEN_ADDR(9) + 0x4AA);
    for (i = 0; i < 8; i++)
    {
        u16 tile;

        if (numExpProgressBarTicks >= 8)
            tile = 0x2062 + 8; // full exp. bar block
        else
            tile = 0x2062 + (numExpProgressBarTicks % 8);

        vramAddr[i] = tile;

        numExpProgressBarTicks -= 8;
        if (numExpProgressBarTicks < 0)
            numExpProgressBarTicks = 0;
    }
}

// Prints the text displayed in the top-left or top-right of the screen.
// Each of the 4 summary screens displays different text.
static void PrintSummaryWindowHeaderText(void)
{
    u8 *buffer = gStringVar1;

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_SKIP_TO;
    buffer[2] = 0x2;

    buffer += 3;
    buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_WHITE);
    buffer = StringCopy(buffer, sPageHeaderTexts[sMonSummaryScreen.headerTextId]);

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
    buffer[2] = 0x58;
    buffer[3] = EOS;

    Menu_PrintText(gStringVar1, 0, 0);

    if (sMonSummaryScreen.headerActionTextId != PSS_HEADER_TEXT_EMPTY)
    {
        SummaryScreen_PlaceTextTile_White(5, 23, 0);
        SummaryScreen_PlaceTextTile_White(6, 24, 0);
    }
    else
    {
        Menu_EraseWindowRect(23, 0, 24, 1);
    }

    buffer = gStringVar1;
    buffer = SummaryScreen_SetTextColor(buffer, PSS_TEXT_COLOR_WHITE);
    buffer = StringCopy(buffer, sPageHeaderTexts[sMonSummaryScreen.headerActionTextId]);

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR_TO;
    buffer[2] = 0x28;
    buffer[3] = EOS;

    Menu_PrintText(gStringVar1, 25, 0);
}

// If the given pokemon previously had the pokerus virus, a small
// dot will be drawn in between the pokeball and the mon's level.
static void DrawPokerusCuredSymbol(struct Pokemon *mon)
{
    u16 *vram1 = (u16 *)(BG_SCREEN_ADDR(28) + 0x444);
    u16 *vram2 = (u16 *)(BG_SCREEN_ADDR(29) + 0x444);

    if (!CheckPartyPokerus(mon, 0) && CheckPartyHasHadPokerus(mon, 0))
    {
        *vram1 = 0x2C;
        *vram2 = 0x2C;
    }
    else
    {
        *vram1 = 0x081A;
        *vram2 = 0x081A;
    }
}

// Draws the 4 small navigation circles at the top of the pokemon summary screen.
void DrawSummaryScreenNavigationDots(void)
{
    u16 tilemap[PSS_PAGE_COUNT * 2];
    u8 i;

    // Shifting 1 bit instead of multiplying by 2 is required to match.
    for (i = 0; i < PSS_PAGE_COUNT; i++)
    {
        if (i < sMonSummaryScreen.minPageIndex)
        {
            tilemap[i << 1] = 0x4040;
            tilemap[(i << 1) + 1] = 0x4040;
        }
        else if (i > sMonSummaryScreen.maxPageIndex)
        {
            tilemap[i << 1] = 0x404A;
            tilemap[(i << 1) + 1] = 0x404A;
        }
        else
        {
            if (i < sMonSummaryScreen.currPageIndex)
            {
                tilemap[i << 1] = 0x4046;
                tilemap[(i << 1) + 1] = 0x4046 + 1;
            }

            if (i == sMonSummaryScreen.currPageIndex)
            {
                if (i != sMonSummaryScreen.maxPageIndex)
                {
                    tilemap[i << 1] = 0x4041;
                    tilemap[(i << 1) + 1] = 0x4041 + 1;
                }
                else
                {
                    tilemap[i << 1] = 0x404B;
                    tilemap[(i << 1) + 1] = 0x404B + 1;
                }
            }

            if (i > sMonSummaryScreen.currPageIndex)
            {
                if (i != sMonSummaryScreen.maxPageIndex)
                {
                    tilemap[i << 1] = 0x4043;
                    tilemap[(i << 1) + 1] = 0x4043 + 1;
                }
                else
                {
                    tilemap[i << 1] = 0x4048;
                    tilemap[(i << 1) + 1] = 0x4048 + 1;
                }
            }
        }
    }

    DmaCopy16Defvars(3, tilemap, (BG_SCREEN_ADDR(28) + 0x16), sizeof(tilemap));

    for (i = 0; i < (PSS_PAGE_COUNT * 2); i++)
    {
        tilemap[i] += 0x10;
    }

    DmaCopy16Defvars(3, tilemap, (BG_SCREEN_ADDR(28) + 0x56), sizeof(tilemap));
}

#define tScrollingSpeed data[0]
#define tVisibleColumns data[1]
#define tFillTile data[2]
#define tSelectedMoveIndex data[3]

static void Task_SlideStatusWindow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 i;

    tVisibleColumns += tScrollingSpeed;
    if (tVisibleColumns != 0)
    {
        Dma3CopyLarge16_(&gSummaryPage_Info_Tilemap[(0x24A - tVisibleColumns) * 2], (void *)(BG_SCREEN_ADDR(28) + 0x480), tVisibleColumns * 2);
        Dma3CopyLarge16_(&gSummaryPage_Info_Tilemap[(0x26A - tVisibleColumns) * 2], (void *)(BG_SCREEN_ADDR(28) + 0x4C0), tVisibleColumns * 2);
        Dma3CopyLarge16_(&gSummaryPage_Info_Tilemap[(0x24A - tVisibleColumns) * 2], (void *)(BG_SCREEN_ADDR(29) + 0x480), tVisibleColumns * 2);
        Dma3CopyLarge16_(&gSummaryPage_Info_Tilemap[(0x26A - tVisibleColumns) * 2], (void *)(BG_SCREEN_ADDR(29) + 0x4C0), tVisibleColumns * 2);
    }
    for (i = tVisibleColumns; i < 10; i++)
    {
        DmaCopy16Defvars(3, &tFillTile, (void *)(BG_SCREEN_ADDR(28) + 0x480 + 2 * i), 2);
        DmaCopy16Defvars(3, &tFillTile, (void *)(BG_SCREEN_ADDR(28) + 0x4C0 + 2 * i), 2);
        DmaCopy16Defvars(3, &tFillTile, (void *)(BG_SCREEN_ADDR(29) + 0x480 + 2 * i), 2);
        DmaCopy16Defvars(3, &tFillTile, (void *)(BG_SCREEN_ADDR(29) + 0x4C0 + 2 * i), 2);
    }
    if (tScrollingSpeed == 0 || tVisibleColumns <= 0 || tVisibleColumns >= 10)
    {
        if (tVisibleColumns >= 10)
            SummaryScreen_PrintColoredText(gText_Status, PSS_TEXT_COLOR_WHITE, 1, 18);
        CreateSetStatusSprite();
        DestroyTask(taskId);
    }
}

static void PositionStatusSlidingWindow(s8 speed)
{
    u8 newTaskId;

    Menu_EraseWindowRect(1, 18, 5, 19);
    DestroySpriteInArray(SPRITE_ARR_ID_STATUS);

    newTaskId = CreateTask(Task_SlideStatusWindow, 0);
    gTasks[newTaskId].tScrollingSpeed = speed;

    if (speed < 0)
        gTasks[newTaskId].tVisibleColumns = 10;
    else
        gTasks[newTaskId].tVisibleColumns = 0;

    gTasks[newTaskId].tFillTile = 1;
}

// void Task_SlidePowerAccWindow(u8 taskId)
// {
//     u8 i;
//     s16 var1;

//     gTasks[taskId].data[1] += gTasks[taskId].data[0];

//     var1 = 0;
//     if (gTasks[taskId].data[1] >= 0)
//     {
//         var1 = 10;
//         if (gTasks[taskId].data[1] < 10)
//         {
//             var1 = gTasks[taskId].data[1];
//         }
//     }

//     if (var1 > 0)
//     {
//         u8 *vramAddr = (u8 *)(VRAM + 0x5B40);
//         for (i = 0; i < 7; i++)
//         {
//             CpuSet(&gSummaryPage_BattleMoves_Tilemap[(i + 13) * 64], vramAddr, var1 & 0x1FFFFF);
//             vramAddr += 64;
//         }
//     }

//     if (var1 <= 9)
//     {
//         u8 *vramAddr = (u8 *)(VRAM + 0x5B40);
//         for (i = 0; i < 64; i++)
//         {
//             u16 val = gTasks[taskId].data[2];
//             CpuSet(&val, vramAddr, ((10 - var1) & 0x1FFFFF) | 0x800000);
//         }
//     }
//     else
//     {
//         Menu_EraseWindowRect(0, 19, 9, 19);
//     }

//     if (gTasks[taskId].data[0] == 0 || gTasks[taskId].data[1] < 0)
//     {
//         if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
//         {
//             Menu_EraseWindowRect(0, 14, 9, 18);
//             PrintMonSpeciesLevelAndGender(sMonSummaryScreen.currentMon);

//             if (GetMonAilment(sMonSummaryScreen.currentMon))
//             {
//                 SummaryScreen_PrintColoredText(gText_Status, 13, 1, 18);
//             }

//             DestroyTask(taskId);
//         }
//     }

//     if (gTasks[taskId].data[1] > 9)
//     {
//         if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
//         {
//             PrintMoveDetailLabels(gTasks[taskId].data[3]);
//         }

//         PrintMoveDetails(sMonSummaryScreen.currentMon, &gTasks[taskId].data[3]);
//         DestroyTask(taskId);
//     }
// }
static void Task_SlidePowerAccWindow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 *dest;
    u8 i;
    s16 visibleColumns;

    tVisibleColumns += tScrollingSpeed;
    if (tVisibleColumns < 0)
        visibleColumns = 0;
    else if (tVisibleColumns > 10)
        visibleColumns = 10;
    else
        visibleColumns = tVisibleColumns;

    if (visibleColumns > 0)
    {
        dest = (u8 *)(BG_SCREEN_ADDR(11) + 0x340) + (10 - visibleColumns) * 2;
        for (i = 0; i < 7; i++)
        {
            CpuCopy16(&gSummaryPage_BattleMoves_Tilemap[(i + 13) * 64], dest, visibleColumns * 2);
            dest += 64;
        }
    }
    if (visibleColumns < 10)
    {
        dest = (u8 *)(BG_SCREEN_ADDR(11) + 0x340);
        for (i = 0; i < 7; i++)
        {
            CpuFill16(tFillTile, dest, (10 - visibleColumns) * 2);
            dest += 64;
        }
    }
    else
    {
        Menu_EraseWindowRect(0, 19, 9, 19);
    }

    if (tScrollingSpeed == 0 || tVisibleColumns < 0)
    {
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
        {
            Menu_EraseWindowRect(0, 14, 9, 18);
            PrintMonSpeciesLevelAndGender(&sMonSummaryScreen.currentMon);
            if (GetMonAilment(&sMonSummaryScreen.currentMon))
                SummaryScreen_PrintColoredText(gText_Status, PSS_TEXT_COLOR_WHITE, 1, 18);
        }
        DestroyTask(taskId);
    }
    if (tVisibleColumns >= 10)
    {
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
            PrintMoveDetailLabels(tSelectedMoveIndex);
        PrintMoveDetails(&sMonSummaryScreen.currentMon, (u8 *)&tSelectedMoveIndex);
        DestroyTask(taskId);
    }
}

// Related to re-drawing the summary area underneath the pokemon's picture
// in all of the summary screen tabs.
static void PositionPowerAccSlidingWindow(s8 speed, u8 selectedMoveIndex)
{
    u8 taskId;

    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_BATTLE_MOVES)
        Menu_EraseWindowRect(0, 14, 9, 19);

    taskId = FindTaskIdByFunc(Task_SlidePowerAccWindow);
    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_SlidePowerAccWindow, 0);

    gTasks[taskId].tScrollingSpeed = speed;

    if (speed < 0)
        gTasks[taskId].tVisibleColumns = 10;
    else
        gTasks[taskId].tVisibleColumns = 0;

    gTasks[taskId].tFillTile = 0;
    gTasks[taskId].tSelectedMoveIndex = selectedMoveIndex;
}

static void Task_SlideAppealJamWindow(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 *dest;
    u8 i;
    s16 visibleColumns;

    tVisibleColumns += tScrollingSpeed;
    if (tVisibleColumns < 0)
        visibleColumns = 0;
    else if (tVisibleColumns > 10)
        visibleColumns = 10;
    else
        visibleColumns = tVisibleColumns;

    if (visibleColumns > 0)
    {
        dest = (u8 *)(BG_SCREEN_ADDR(13) + 0x340) + (10 - visibleColumns) * 2;
        for (i = 0; i < 7; i++)
        {
            CpuCopy16(&gSummaryPage_ContestMoves_Tilemap[(i + 13) * 64], dest, visibleColumns * 2);
            dest += 64;
        }
    }
    if (visibleColumns < 10)
    {
        dest = (u8 *)(BG_SCREEN_ADDR(13) + 0x340);
        for (i = 0; i < 7; i++)
        {
            CpuFill16(tFillTile, dest, (10 - visibleColumns) * 2);
            dest += 64;
        }
    }
    else
    {
        Menu_EraseWindowRect(0, 19, 9, 19);
    }

    if (tScrollingSpeed == 0 || tVisibleColumns < 0)
    {
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES)
        {
            Menu_EraseWindowRect(0, 14, 9, 18);
            PrintMonSpeciesLevelAndGender(&sMonSummaryScreen.currentMon);
            if (GetMonAilment(&sMonSummaryScreen.currentMon))
                SummaryScreen_PrintColoredText(gText_Status, PSS_TEXT_COLOR_WHITE, 1, 18);
        }
        DestroyTask(taskId);
    }
    if (tVisibleColumns >= 10)
    {
        if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES)
            PrintMoveDetailLabels(tSelectedMoveIndex);
        PrintMoveDetails(&sMonSummaryScreen.currentMon, (u8 *)&tSelectedMoveIndex);
        DestroyTask(taskId);
    }
}

static void PositionAppealJamSlidingWindow(s8 speed, u8 selectedMoveIndex)
{
    u8 taskId;

    if (sMonSummaryScreen.currPageIndex == PSS_PAGE_CONTEST_MOVES)
        Menu_EraseWindowRect(0, 14, 9, 19);

    taskId = FindTaskIdByFunc(Task_SlideAppealJamWindow);
    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_SlideAppealJamWindow, 0);

    gTasks[taskId].tScrollingSpeed = speed;

    if (speed < 0)
        gTasks[taskId].tVisibleColumns = 10;
    else
        gTasks[taskId].tVisibleColumns = 0;

    gTasks[taskId].tFillTile = 0;
    gTasks[taskId].tSelectedMoveIndex = selectedMoveIndex;
}

#undef tScrollingSpeed
#undef tVisibleColumns
#undef tFillTile
#undef tSelectedMoveIndex

// Toggles the "Cancel" window that appears when selecting a move
static void TilemapFiveMovesDisplay(u8 remove)
{
    u8 i;
    u16 *vramAddr = (u16 *)(BG_SCREEN_ADDR(13) + 0x2D4);

    if (remove == 0)
    {
        const u16 *src;
        const u16 *nextRow;

        i = 0;
        src = gSummaryScreen_MoveEffect_Cancel_Tilemap;
        for (; i < 20; i++)
        {
            vramAddr[i] = src[i] + 0x1000;
            vramAddr[i + 0x20] = src[i] + 0x1000;
            nextRow = &src[32];
            vramAddr[i + 0x40] = nextRow[i] + 0x1000;
        }
    }
    else
    {
        const u16 *src;
        const u16 *nextRow;

        i = 0;
        src = &gSummaryScreen_MoveEffect_Cancel_Tilemap[32];
        for (; i < 20; i++)
        {
            vramAddr[i] = src[i] + 0x1000;
            nextRow = &src[32];
            vramAddr[i + 0x20] = nextRow[i] + 0x1000;
            vramAddr[i + 0x40] = nextRow[i] + 0x1000;
        }
    }

    vramAddr = (u16 *)(BG_SCREEN_ADDR(11) + 0x2D4);

    if (remove == 0)
    {
        const u16 *src;
        const u16 *nextRow;

        i = 0;
        src = gSummaryScreen_MoveEffect_Cancel_Tilemap;
        for (; i < 20; i++)
        {
            vramAddr[i] = src[i] + 0x3000;
            vramAddr[i + 0x20] = src[i] + 0x3000;
            nextRow = &src[32];
            vramAddr[i + 0x40] = nextRow[i] + 0x3000;
        }
    }
    else
    {
        const u16 *src;
        const u16 *nextRow;

        i = 0;
        src = &gSummaryScreen_MoveEffect_Cancel_Tilemap[32];
        for (; i < 20; i++)
        {
            vramAddr[i] = src[i] + 0x3000;
            nextRow = &src[32];
            vramAddr[i + 0x20] = nextRow[i] + 0x3000;
            vramAddr[i + 0x40] = nextRow[i] + 0x3000;
        }
    }
}

static u8 CreateMonSprite(struct Pokemon *mon)
{
    u16 species;
    u8 spriteId;

    species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
    spriteId = CreateSprite(&gMultiuseSpriteTemplate, 40, 64, 5);

    FreeSpriteOamMatrix(&gSprites[spriteId]);

    gSprites[spriteId].data[0] = species;
    gSprites[spriteId].callback = SummaryScreen_SpritePlayCry;

    if (!IsMonSpriteNotFlipped(species))
        gSprites[spriteId].hFlip = TRUE;
    else
        gSprites[spriteId].hFlip = FALSE;

    return spriteId;
}

static void SummaryScreen_SpritePlayCry(struct Sprite *sprite)
{
    if (!gPaletteFade.active)
    {
        sprite->callback = SpriteCallbackDummy;

        if (!GetMonData(&sMonSummaryScreen.currentMon, MON_DATA_IS_EGG))
            PlayCry_Normal(sprite->data[0], 0);
    }
}

static void ResetSpriteIds(void)
{
    u8 i;

    for (i = 0; i < SPRITE_ARR_ID_COUNT; i++)
        sSpriteIds[i] = SPRITE_NONE;
}

static void DestroySpriteInArray(u8 spriteArrayId)
{
    if (sSpriteIds[spriteArrayId] != SPRITE_NONE)
    {
        DestroySprite(&gSprites[sSpriteIds[spriteArrayId]]);
        sSpriteIds[spriteArrayId] = SPRITE_NONE;
    }
}

static void SetSpriteInvisibility(u8 spriteArrayId, bool8 invisible)
{
    gSprites[sSpriteIds[spriteArrayId]].invisible = invisible;
}

static void CreateMoveTypeIcons(void)
{
    u8 i;

    for (i = SPRITE_ARR_ID_TYPE; i < SPRITE_ARR_ID_TYPE + TYPE_ICON_SPRITE_COUNT; i++)
    {
        if (sSpriteIds[i] == SPRITE_NONE)
            sSpriteIds[i] = CreateSprite(&sSpriteTemplate_MoveTypes, 0, 0, 2);

        SetSpriteInvisibility(i, TRUE);
    }
}

static void SetTypeSpritePosAndPal(u8 typeId, u8 x, u8 y, u8 spriteArrayId)
{
    StartSpriteAnim(&gSprites[sSpriteIds[spriteArrayId]], typeId);

    gSprites[sSpriteIds[spriteArrayId]].oam.paletteNum = sMoveTypeToOamPaletteNum[typeId];
    gSprites[sSpriteIds[spriteArrayId]].x = x + 16;
    gSprites[sSpriteIds[spriteArrayId]].y = y + 8;

    SetSpriteInvisibility(spriteArrayId, FALSE);
}

static void CreateMoveSelectorSprites(u8 idArrayStart)
{
    u8 i;
    s16 x;
    u8 subpriority = 0;

    if (sMonSummaryScreen.currPageIndex >= PSS_PAGE_BATTLE_MOVES)
    {
        if (idArrayStart == SPRITE_ARR_ID_MOVE_SELECTOR1)
            subpriority = 1;

        for (i = 0; i < MOVE_SELECTOR_SPRITES_COUNT; i++)
        {
            x = i * 16 + 88;
            sSpriteIds[idArrayStart + i] = CreateSprite(&sMoveSelectorSpriteTemplate, x, 40, subpriority);

            if (i == 0)
                StartSpriteAnim(&gSprites[sSpriteIds[idArrayStart]], 4); // left
            else if (i == MOVE_SELECTOR_SPRITES_COUNT - 1)
                StartSpriteAnim(&gSprites[sSpriteIds[idArrayStart + i]], 5); // right, actually the same as left, but flipped
            else
                StartSpriteAnim(&gSprites[sSpriteIds[idArrayStart + i]], 6); // middle

            gSprites[sSpriteIds[idArrayStart + i]].callback = SpriteCB_MoveSelector;
            gSprites[sSpriteIds[idArrayStart + i]].data[0] = idArrayStart;
            gSprites[sSpriteIds[idArrayStart + i]].data[1] = 0;
        }
    }
}

static void DestroyMoveSelectorSprites(u8 firstArrayId)
{
    u8 i;
    for (i = 0; i < MOVE_SELECTOR_SPRITES_COUNT; i++)
        DestroySpriteInArray(firstArrayId + i);
}

static void SetMainMoveSelectorColor(u8 which)
{
    u8 i;

    which *= 3;

    StartSpriteAnim(&gSprites[sSpriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1]], which + 4);

    for (i = 0; i < MOVE_SELECTOR_SPRITES_COUNT - 2; i++)
        StartSpriteAnim(&gSprites[sSpriteIds[(SPRITE_ARR_ID_MOVE_SELECTOR1 + 1) + i]], which + 6);

    StartSpriteAnim(&gSprites[sSpriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1 + MOVE_SELECTOR_SPRITES_COUNT - 1]], which + 5);
}

static void SpriteCB_MoveSelector(struct Sprite *sprite)
{
    if (sprite->animNum > 3 && sprite->animNum < 7)
    {
        sprite->data[1] = (sprite->data[1] + 1) & 0x1F;
        if (sprite->data[1] > 24)
            sprite->invisible = TRUE;
        else
            sprite->invisible = FALSE;
    }
    else
    {
        sprite->data[1] = 0;
        sprite->invisible = FALSE;
    }

    if (sprite->data[0] == SPRITE_ARR_ID_MOVE_SELECTOR1)
        sprite->y2 = sMonSummaryScreen.firstMoveIndex * 16;
    else
        sprite->y2 = sMonSummaryScreen.secondMoveIndex * 16;
}

#define sMoveSelectorSpriteIds (&sSpriteIds[SPRITE_ARR_ID_MOVE_SELECTOR1])

static void KeepMoveSelectorVisible(u8 selectorIndex)
{
    u8 i;

    selectorIndex *= MOVE_SELECTOR_SPRITES_COUNT;
    for (i = selectorIndex; i < selectorIndex + MOVE_SELECTOR_SPRITES_COUNT; i++)
    {
        gSprites[sMoveSelectorSpriteIds[i]].data[1] = 0;
        gSprites[sMoveSelectorSpriteIds[i]].invisible = FALSE;
    }
}

u8 GetAilmentFromStatus(u32 status)
{
    if (status & STATUS1_PSN_ANY)
        return AILMENT_PSN;
    if (status & STATUS1_PARALYSIS)
        return AILMENT_PRZ;
    if (status & STATUS1_SLEEP)
        return AILMENT_SLP;
    if (status & STATUS1_FREEZE)
        return AILMENT_FRZ;
    if (status & STATUS1_BURN)
        return AILMENT_BRN;
    return AILMENT_NONE;
}

u8 GetMonAilment(struct Pokemon *mon)
{
    u8 statusAilment;

    if (GetMonData(mon, MON_DATA_HP) == 0)
        return AILMENT_FNT;
    statusAilment = GetAilmentFromStatus(GetMonData(mon, MON_DATA_STATUS));
    if (statusAilment != AILMENT_NONE)
        return statusAilment;
    if (CheckPartyPokerus(mon, 0))
        return AILMENT_PKRS;
    return AILMENT_NONE;
}

static void CreateSetStatusSprite(void)
{
    struct Pokemon mon;
    u8 statusAnim;
    u8 statusAnimIndex;

    CopyMonToSummaryStruct(&mon);
    statusAnim = GetMonAilment(&mon);

    if (statusAnim != 0)
    {
        statusAnimIndex = statusAnim - 1;
    }
    else
    {
        DestroySpriteInArray(SPRITE_ARR_ID_STATUS);
        return;
    }

    if (sSpriteIds[SPRITE_ARR_ID_STATUS] == SPRITE_NONE)
        sSpriteIds[SPRITE_ARR_ID_STATUS] = CreateSprite(&sSpriteTemplate_StatusCondition, 64, 152, 0);
    StartSpriteAnim(&gSprites[sSpriteIds[SPRITE_ARR_ID_STATUS]], statusAnimIndex);
}

static void CreateMonMarkingsSprite(struct Pokemon *mon)
{
    struct Sprite *sprite = CreateMonMarkingAllCombosSprite(TAG_MON_MARKINGS, TAG_MON_MARKINGS, sMarkings_Pal);

    sMarkingsSprite = sprite;
    if (sprite != NULL)
    {
        StartSpriteAnim(sprite, GetMonData(mon, MON_DATA_MARKINGS));
        sMarkingsSprite->x = 60;
        sMarkingsSprite->y = 26;
    }
}

static void RemoveAndCreateMonMarkingsSprite(struct Pokemon *mon)
{
    DestroySprite(sMarkingsSprite);
    CreateMonMarkingsSprite(mon);
}

static void CreateCaughtBallSprite(struct Pokemon *mon)
{
    u8 ball = ItemIdToBallId(GetMonData(mon, MON_DATA_POKEBALL));

    LoadBallGfx(ball);

    sMonSummaryScreen.ballSpriteId = CreateSprite(&gBallSpriteTemplates[ball], 6, 136, 0);
    gSprites[sMonSummaryScreen.ballSpriteId].callback = SpriteCallbackDummy;
    gSprites[sMonSummaryScreen.ballSpriteId].oam.priority = 3;
}

static u8 *SummaryScreen_SetTextColor(u8 *text, u8 colorId)
{
    if (colorId != PSS_TEXT_COLOR_KEEP_CURRENT)
    {
        const struct TextColors *colors = sSummaryScreenTextColors;

        while (colors->id != 0xFF && colors->id != colorId)
            colors++;

        text[0] = EXT_CTRL_CODE_BEGIN;
        text[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
        text[2] = colors->color;
        text[3] = colors->background;
        text[4] = colors->shadow;

        text += 5;
    }

    return text;
}

static u8 *SummaryScreen_CopyColoredString(u8 *dest, const u8 *src, u8 colorId)
{
    u8 colors[3];

    Menu_GetTextColors(&colors[0], &colors[1], &colors[2]);

    dest = SummaryScreen_SetTextColor(dest, colorId);
    dest = StringCopy(dest, src);

    if (colorId != PSS_TEXT_COLOR_KEEP_CURRENT)
    {
        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
        dest[2] = colors[0];
        dest[3] = colors[1];
        dest[4] = colors[2];
        dest[5] = EOS;

        dest += 5;
    }

    return dest;
}

static void SummaryScreen_PrintColoredTextPixelCoords(const u8 *text, u8 colorId, u8 left, u16 top, s32 clipLeftAtLineStart)
{
    SummaryScreen_CopyColoredString(gStringVar4, text, colorId);
    Menu_PrintTextPixelCoords(gStringVar4, left, top, (bool8)clipLeftAtLineStart);
}

static void SummaryScreen_PrintColoredTextCentered(const u8 *text, u8 colorId, u8 left, u8 top, u16 width)
{
    SummaryScreen_CopyColoredString(gStringVar4, text, colorId);
    MenuPrint_Centered(gStringVar4, left, top, width);
}

static void SummaryScreen_PrintColoredIntPixelCoords(s32 value, u8 colorId, u8 digits, u8 mode, u8 left, u16 top, s32 clipLeftAtLineStart)
{
    ConvertIntToDecimalStringN(gStringVar1, value, mode, digits);
    SummaryScreen_PrintColoredTextPixelCoords(gStringVar1, colorId, left, top, clipLeftAtLineStart);
}

static void SummaryScreen_PrintColoredText(const u8 *text, u8 colorId, u8 left, u8 top)
{
    SummaryScreen_CopyColoredString(gStringVar4, text, colorId);
    Menu_PrintText(gStringVar4, left, top);
}

u8 *PokemonSummaryScreen_CopyPokemonLevel(u8 *dest, u8 level)
{
    u8 buffer[12];

    *dest++ = CHAR_LV;
#if SPANISH
    dest[0] = EXT_CTRL_CODE_BEGIN;
    dest[1] = EXT_CTRL_CODE_CLEAR;
    dest[2] = 1;
    dest += 3;
#endif

    if (level == 0)
        level = EGG_HATCH_LEVEL;

    ConvertIntToDecimalStringSimple(buffer, level);
    dest = SummaryScreen_CopyColoredString(dest, buffer, PSS_TEXT_COLOR_RED);
    dest = StringCopy(dest, gText_TrainerMemo_LevelComma);

    return dest;
}

static void SetSummaryTaskToWaitForLinkRecvQueueSpace(int taskId)
{
    gSavedTaskFuncForLinkRecvQueueSpace = gTasks[taskId].func;
    gTasks[taskId].func = Task_SummaryWaitForLinkRecvQueueSpace;
    gTasks[taskId].func((u8)taskId);
}

static void Task_SummaryWaitForLinkRecvQueueSpace(u8 taskId)
{
    if (Overworld_IsRecvQueueAtMax() != TRUE)
        gTasks[taskId].func = gSavedTaskFuncForLinkRecvQueueSpace;
}
