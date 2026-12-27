#include "global.h"
#include "overworld.h"
#include "berry_blender.h"
#include "task.h"
#include "sound.h"
#include "m4a.h"
#include "palette.h"
#include "decompress.h"
#include "text.h"
#include "text_window.h"
#include "event_data.h"
#include "main.h"
#include "link.h"
#include "item_menu_icons.h"
#include "berry.h"
#include "item.h"
#include "string_util.h"
#include "international_string_util.h"
#include "random.h"
#include "menu.h"
#include "menu_cursor.h"
#include "pokeblock.h"
#include "trig.h"
#include "item_menu.h"
#include "graphics.h"
#include "ewram.h"
#include "new_game.h"
#include "save.h"
#include "strings.h"
#include "constants/berry.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum {
    SCORE_BEST,
    SCORE_GOOD,
    SCORE_MISS,
    NUM_SCORE_TYPES,
};

// Redundant with the above. Reversed
enum {
    PROXIMITY_MISS,
    PROXIMITY_GOOD,
    PROXIMITY_BEST,
};

enum {
    SCOREANIM_GOOD,
    SCOREANIM_MISS,
    SCOREANIM_BEST_FLASH,
    SCOREANIM_BEST_STATIC,
};

enum {
    PLAY_AGAIN_YES,
    PLAY_AGAIN_NO,
    CANT_PLAY_NO_BERRIES,
    CANT_PLAY_NO_PKBLCK_SPACE
};

enum {
    BLENDER_MISTER,
    BLENDER_LADDIE,
    BLENDER_LASSIE,
};

#define BLENDER_MAX_PLAYERS MAX_LINK_PLAYERS

#define NO_PLAYER 0xFF

#define MAX_PROGRESS_BAR 1000

#define MAX_ARROW_POS 0x10000 // By virtue of being u16
#define MIN_ARROW_SPEED 0x80
#define ARROW_FALL_ROTATION 0x5800 // The amount the arrow spins as it falls in at the start

// Ruby rebases the outer tilemap by 0x100 tiles.
#define PROGRESS_BAR_FILLED_TOP    (0x80E9 + 0x100)
#define PROGRESS_BAR_FILLED_BOTTOM (0x80F9 + 0x100)
#define PROGRESS_BAR_EMPTY_TOP     (0x80E1 + 0x100)
#define PROGRESS_BAR_EMPTY_BOTTOM  (0x80F1 + 0x100)
#define RPM_DIGIT                  (0x8072 + 0x100)

// Tile and palette tags
#define GFXTAG_COUNTDOWN_NUMBERS 12345
#define GFXTAG_START             12346
#define GFXTAG_PARTICLES         23456
#define GFXTAG_PLAYER_ARROW      46545
#define GFXTAG_SCORE_SYMBOLS     48888

#define PALTAG_PLAYER_ARROW      12312
#define PALTAG_MISC              46546

// Last berry that an NPC can put in
#define NUM_NPC_BERRIES ITEM_TO_BERRY(ITEM_ASPEAR_BERRY)


struct BlenderBerry
{
    u16 itemId;
    u8 name[BERRY_NAME_LENGTH + 1];
    u8 flavors[FLAVOR_COUNT];
    u8 smoothness;
};

struct TimeAndRPM
{
    u32 time;
    u16 maxRPM;
};

struct BerryBlender
{
    u8 mainState;
    u8 loadGfxState;
    struct Window menuWindow;
    u8 reserved0[25];
    u16 field_4E;
    u8 scoreIconIds[NUM_SCORE_TYPES];
    u16 arrowPos;
    s16 speed;
    s16 prevArrowPos;
    u16 maxRPM;
    u8 playerArrowSpriteIds[BLENDER_MAX_PLAYERS];
    u8 playerArrowSpriteIds2[BLENDER_MAX_PLAYERS];
    u8 unused1[11];
    u8 gameEndState;
    u16 playerContinueResponses[BLENDER_MAX_PLAYERS];
    u16 canceledPlayerCmd;
    u16 canceledPlayerId;
    u16 playAgainState;
    u8 slowdownTimer;
    u8 field_7F;
    u16 chosenItemId[BLENDER_MAX_PLAYERS];
    u8 numPlayers;
    u8 reserved2[17];
    u16 arrowIdToPlayerId[BLENDER_MAX_PLAYERS];
    u16 playerIdToArrowId[BLENDER_MAX_PLAYERS];
    u8 yesNoAnswer;
    u8 stringVar[129];
    u32 gameFrameTime;
    s32 framesToWait;
    u32 field_134;
    u8 unused3[4];
    u8 playerToThrowBerry;
    u8 field_13D;
    u16 progressBarValue;
    u16 maxProgressBarValue;
    u16 centerScale;
    s16 bg_X;
    s16 bg_Y;
    u8 opponentTaskIds[BLENDER_MAX_PLAYERS - 1];
    u8 perfectOpponents;
    u16 scores[BLENDER_MAX_PLAYERS][NUM_SCORE_TYPES];
    u8 playerPlaces[BLENDER_MAX_PLAYERS];
    struct BgAffineDstData bgAffineDst;
    u16 savedMusic;
    struct BlenderBerry blendedBerries[BLENDER_MAX_PLAYERS];
    struct TimeAndRPM smallBlock;
    u32 linkPlayAgainState;
};

struct BlenderDebug
{
    s8 cursorPos;
    s8 berries[BLENDER_MAX_PLAYERS];
    struct Pokeblock pokeblock;
    u8 needsRedraw;
    u8 spicy;
    u8 dry;
    u8 sweet;
    u8 bitter;
    u8 sour;
    u8 feel;
    s8 field_17;
    s8 field_18;
    s8 field_19;
    s16 BPM;
};

// ewram
static EWRAM_DATA u8 sBlenderDebugRngTestState = 0;
static EWRAM_DATA u32 sBlenderDebugRngRunLength = 0;
static EWRAM_DATA u32 sBlenderDebugRngRunIndex = 0;
static EWRAM_DATA u8 sBlenderDebugRngBit = 0;

// iwram common
COMMON_DATA u16 gBlenderDebugRngFirstSample = 0;
COMMON_DATA u8 gInGameOpponentsNo = 0;
COMMON_DATA u16 gBlenderDebugRngClearBuffer[10] = {0};
COMMON_DATA struct BerryBlender *gBerryBlender = NULL;

// iwram bss
static s16 sPokeblockFlavors[8];
static s16 sPokeblockPresentFlavors[FLAVOR_COUNT + 1];
static s16 sDebug_MaxRPMStage;
static s16 sDebug_GameTimeStage;
static s32 sDebug_PokeblockFactorFlavors[6];
static s32 sDebug_PokeblockFactorFlavorsAfterRPM[FLAVOR_COUNT];
static u32 sDebug_PokeblockFactorRPM;
static struct BlenderDebug sBlenderDebug;

// this file's functions

static void ApplyBlenderCenterAffine(void);
static void SetBgPos(void);
static void Task_HandleOpponent1(u8 taskId);
static void Task_HandleOpponent2(u8 taskId);
static void Task_HandleOpponent3(u8 taskId);
static void Task_PlayPokeblockFanfare(u8 taskId);
static void SpriteCB_PlayerArrow(struct Sprite *sprite);
static void SpriteCB_ScoreSymbol(struct Sprite *sprite);
static void SpriteCB_CountdownNumber(struct Sprite *sprite);
static void SpriteCB_Start(struct Sprite *sprite);
static void SpriteCB_ScoreSymbolBest(struct Sprite *sprite);
static void InitLocalPlayers(u8 opponentsNum);
static void CB2_LoadBerryBlender(void);
static void UpdateBlenderCenter(void);
static void CB2_StartBlenderLink(void);
static void CB2_StartBlenderLocal(void);
static void CB2_PlayBlender(void);
static void DrawBlenderCenter(struct BgAffineDstData *dest);
static bool8 UpdateBlenderLandScreenShake(void);
static void SetPlayerIdMaps(void);
static void PrintPlayerNames(void);
static void ResetLinkCmds(void);
static void CreateParticleSprites(void);
static void ShakeBgCoordForHit(s16 *coord, u16 speed);
static void TryUpdateProgressBar(u16 current, u16 limit);
static void UpdateRPM(u16 speed);
static void RestoreBgCoords(void);
static void ProcessLinkPlayerCmds(void);
static void CB2_EndBlenderGame(void);
static bool8 PrintBlendingRanking(void);
static bool8 PrintBlendingResults(void);
static void CB2_CheckPlayAgainLocal(void);
static void CB2_CheckPlayAgainLink(void);
static void UpdateProgressBar(u16 value, u16 limit);
static void PrintMadePokeblockString(struct Pokeblock *pokeblock, u8 *dst);
static void CB2_BerryBlenderDebugMenu(void);

// const data
static const u16 sBlenderCenter_Pal[] = INCGFX_U16("graphics/berry_blender/center.png", ".gbapal");
static const u8 sBlenderCenter_Tilemap[] = INCBIN_U8("graphics/berry_blender/center_map.bin");
#if GERMAN
static const u16 sBlenderOuter_Pal[] = INCGFX_U16("graphics/berry_blender/german/outer.png", ".gbapal");
#else
static const u16 sBlenderOuter_Pal[] = INCGFX_U16("graphics/berry_blender/outer.png", ".gbapal");
#endif

// unreferenced pals?
static const u16 sUnused_Pal[] = INCGFX_U16("graphics/berry_blender/unused.pal", ".gbapal");
static const u16 sEmpty_Pal[16 * 14] = {0};

// unused text
static const u8 sUnusedText_RightArrow[] = _("▶");
static const u8 sUnusedText_Space[] = _(" ");
static const u8 sJPText_Cool[] = _("カッコイ"); // "cool" (missing an イ at the end)
static const u8 sJPText_Cute[] = _("カワイイ"); // "cute"
static const u8 sJPText_Beautiful[] = _("ウツクシ"); // "beautiful" (missing an イ at the end)
static const u8 sJPText_Smart[] = _("カシコイ"); // "smart"
static const u8 sJPText_Tough[] = _("タクマシ"); // "tough" (missing an イ at the end)

static const u8 sText_NewParagraph[] = _("\p");

// unreferenced; These appear to be the first names of four people who worked on the game.
static const u8 sJPText_Tetsuji[10] = _("てつじ"); // Tetsuji (Ohta)
static const u8 sJPText_Akito[10] = _("あきと"); // Akito (Mori)
static const u8 sJPText_Shigeru[10] = _("シゲル"); // Shigeru (Ohmori)
static const u8 sJPText_Yoshinori[10] = _("ヨシノリ"); // Yoshinori (Matsuda)

#if ITALIAN
static const u8 sText_2Pok[] = _("Pok2");
static const u8 sText_3Pok[] = _("Pok3");
static const u8 sText_4Pok[] = _("Pok4");
#elif SPANISH
static const u8 sText_2Pok[] = _("2 Pok");
static const u8 sText_3Pok[] = _("3 Pok");
static const u8 sText_4Pok[] = _("4 Pok");
#else
static const u8 sText_2Pok[] = _("2Pok");
static const u8 sText_3Pok[] = _("3Pok");
static const u8 sText_4Pok[] = _("4Pok");
#endif
static const u8 *const sBlenderLinkPlayerCountTexts[] =
{
    sText_2Pok, sText_3Pok, sText_4Pok
};

// unreferenced player strings
static const u8 sText_1P[4] = _("1P");
static const u8 sText_2P[4] = _("2P");
static const u8 sText_3P[4] = _("3P");
static const u8 sText_4P[4] = _("4P");

#if ENGLISH
static const u8 sText_Mister[] = _("MISTER");
static const u8 sText_Laddie[] = _("LADDIE");
static const u8 sText_Lassie[] = _("LASSIE");
#elif ITALIAN
static const u8 sText_Mister[] = _("MELLO");
static const u8 sText_Laddie[] = _("MILLA");
static const u8 sText_Lassie[] = _("MILLO");
#elif FRENCH
static const u8 sText_Mister[] = _("PAPY");
static const u8 sText_Laddie[] = _("GAMIN");
static const u8 sText_Lassie[] = _("GAMINE");
#elif SPANISH
static const u8 sText_Mister[] = _("SEÑOR");
static const u8 sText_Laddie[] = _("CHICO");
static const u8 sText_Lassie[] = _("CHICA");
#else // GERMAN
static const u8 sText_Mister[] = _("OPI");
static const u8 sText_Laddie[] = _("KUMPEL");
static const u8 sText_Lassie[] = _("TUSSI");
#endif // ENGLISH

static const u8 *const sBlenderOpponentsNames[] =
{
    [BLENDER_MISTER] = sText_Mister,
    [BLENDER_LADDIE] = sText_Laddie,
    [BLENDER_LASSIE] = sText_Lassie,
};

static const u8 sText_ColorRed[] = _("{COLOR RED}");
static const u8 sText_NewLine[] = _("\n");
static const u8 sText_Space3[] = _(" ");

static const s8 sPlayerArrowQuadrant[BLENDER_MAX_PLAYERS][2] =
{
    {-1, -1},
    { 1, -1},
    {-1,  1},
    { 1,  1}
};

static const u8 sPlayerNameTextCoords[][2] =
{
    {2, 6}, {23, 6}, {2, 12}, {23, 12}, {1, 6}, {22, 6}, {1, 12}, {22, 12}
};

static const u8 sPlayerArrowPos[BLENDER_MAX_PLAYERS][2] =
{
    { 72,  32},
    {168,  32},
    { 72, 128},
    {168, 128}
};

static const u8 sPlayerIdMap[BLENDER_MAX_PLAYERS - 1][BLENDER_MAX_PLAYERS] =
{
    {NO_PLAYER, 0, 1, NO_PLAYER}, // 2 Players
    {NO_PLAYER, 0, 1,         2}, // 3 Players
    {        0, 1, 2,         3}  // 4 Players
};


// Blender arrow positions:
//
//           0x0000 (limit 0x10000)
//            .  .
//         .        .
// 0x4000 .          . 0xC000
//        .          .
//         .        .
//            .  .
//           0x8000
//
static const u16 sArrowStartPos[] = {
    0,
    MAX_ARROW_POS / 4 * 3, // 0xC000
    MAX_ARROW_POS / 4,     // 0x4000
    MAX_ARROW_POS / 4 * 2  // 0x8000
};
static const u8 sArrowStartPosIds[BLENDER_MAX_PLAYERS - 1] = {1, 1, 0};
static const u8 sArrowHitRangeStart[] = {32, 224, 96, 160, 0};

static const TaskFunc sLocalOpponentTasks[] =
{
    Task_HandleOpponent1,
    Task_HandleOpponent2,
    Task_HandleOpponent3
};

static const struct OamData sOam_PlayerArrow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_PlayerArrow_TopLeft[] =
{
    ANIMCMD_FRAME(16, 5, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_TopRight[] =
{
    ANIMCMD_FRAME(16, 5, .vFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_BottomLeft[] =
{
    ANIMCMD_FRAME(16, 5, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_BottomRight[] =
{
    ANIMCMD_FRAME(16, 5, 0, 0),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_TopLeft_Flash[] =
{
    ANIMCMD_FRAME(48, 2, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(32, 5, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(48, 3, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_FRAME(16, 5, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_TopRight_Flash[] =
{
    ANIMCMD_FRAME(48, 2, .vFlip = TRUE),
    ANIMCMD_FRAME(32, 5, .vFlip = TRUE),
    ANIMCMD_FRAME(48, 3, .vFlip = TRUE),
    ANIMCMD_FRAME(16, 5, .vFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_BottomLeft_Flash[] =
{
    ANIMCMD_FRAME(48, 2, .hFlip = TRUE),
    ANIMCMD_FRAME(32, 5, .hFlip = TRUE),
    ANIMCMD_FRAME(48, 3, .hFlip = TRUE),
    ANIMCMD_FRAME(16, 5, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_BottomRight_Flash[] =
{
    ANIMCMD_FRAME(48, 2, 0, 0),
    ANIMCMD_FRAME(32, 5, 0, 0),
    ANIMCMD_FRAME(48, 3, 0, 0),
    ANIMCMD_FRAME(16, 5, 0, 0),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_TopLeft_Off[] =
{
    ANIMCMD_FRAME(0, 5, .vFlip = TRUE, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_TopRight_Off[] =
{
    ANIMCMD_FRAME(0, 5, .vFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_BottomLeft_Off[] =
{
    ANIMCMD_FRAME(0, 5, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PlayerArrow_BottomRight_Off[] =
{
    ANIMCMD_FRAME(0, 5, 0, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_PlayerArrow[] =
{
    sAnim_PlayerArrow_TopLeft,
    sAnim_PlayerArrow_TopRight,
    sAnim_PlayerArrow_BottomLeft,
    sAnim_PlayerArrow_BottomRight,
    sAnim_PlayerArrow_TopLeft_Flash,
    sAnim_PlayerArrow_TopRight_Flash,
    sAnim_PlayerArrow_BottomLeft_Flash,
    sAnim_PlayerArrow_BottomRight_Flash,
    sAnim_PlayerArrow_TopLeft_Off,
    sAnim_PlayerArrow_TopRight_Off,
    sAnim_PlayerArrow_BottomLeft_Off,
    sAnim_PlayerArrow_BottomRight_Off
};

static const struct SpriteSheet sSpriteSheet_PlayerArrow =
{
    gBerryBlenderPlayerArrow_Gfx, 0x800, GFXTAG_PLAYER_ARROW
};

static const struct SpritePalette sSpritePal_BlenderMisc =
{
    gBerryBlenderMiscPalette, PALTAG_MISC
};

static const struct SpritePalette sSpritePal_PlayerArrow =
{
    gBerryBlenderArrowPalette, PALTAG_PLAYER_ARROW
};

static const struct SpriteTemplate sSpriteTemplate_PlayerArrow =
{
    .tileTag = GFXTAG_PLAYER_ARROW,
    .paletteTag = PALTAG_PLAYER_ARROW,
    .oam = &sOam_PlayerArrow,
    .anims = sAnims_PlayerArrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_PlayerArrow
};

static const struct OamData sOam_ScoreSymbols =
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
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_ScoreSymbols_Good[] =
{
    ANIMCMD_FRAME(0, 20),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScoreSymbols_Miss[] =
{
    ANIMCMD_FRAME(4, 20, 1, 0),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScoreSymbols_BestFlash[] =
{
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_FRAME(12, 4),
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ScoreSymbols_BestStatic[] =
{
    ANIMCMD_FRAME(8, 4),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_ScoreSymbols[] =
{
    [SCOREANIM_GOOD]        = sAnim_ScoreSymbols_Good,
    [SCOREANIM_MISS]        = sAnim_ScoreSymbols_Miss,
    [SCOREANIM_BEST_FLASH]  = sAnim_ScoreSymbols_BestFlash,
    [SCOREANIM_BEST_STATIC] = sAnim_ScoreSymbols_BestStatic,
};

static const struct SpriteSheet sSpriteSheet_ScoreSymbols =
{
    gBerryBlenderScoreSymbols_Gfx, 0x200, GFXTAG_SCORE_SYMBOLS
};

static const struct SpriteTemplate sSpriteTemplate_ScoreSymbols =
{
    .tileTag = GFXTAG_SCORE_SYMBOLS,
    .paletteTag = PALTAG_MISC,
    .oam = &sOam_ScoreSymbols,
    .anims = sAnims_ScoreSymbols,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_ScoreSymbol
};

static const struct OamData sOam_Particles =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_SparkleCrossToX[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(3, 5),
    ANIMCMD_FRAME(1, 4),
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END
};

static const union AnimCmd sAnim_SparkleXToCross[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_FRAME(2, 4),
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END
};

static const union AnimCmd sAnim_SparkleFull[] =
{
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(4, 4),
    ANIMCMD_FRAME(3, 3),
    ANIMCMD_FRAME(2, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_END
};

static const union AnimCmd sAnim_GreenArrow[] =
{
    ANIMCMD_FRAME(5, 5, 1, 1),
    ANIMCMD_END
};

static const union AnimCmd sAnim_GreenDot[] =
{
    ANIMCMD_FRAME(6, 5, 1, 1),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Particles[] =
{
    sAnim_SparkleCrossToX, // Only this effect is ever used, rest go unused
    sAnim_SparkleXToCross,
    sAnim_SparkleFull,
    sAnim_GreenArrow,
    sAnim_GreenDot,
};

static const struct SpriteSheet sSpriteSheet_Particles =
{
    gBerryBlenderParticles_Gfx, 0xE0, GFXTAG_PARTICLES
};

static const struct SpriteTemplate sSpriteTemplate_Particles =
{
    .tileTag = GFXTAG_PARTICLES,
    .paletteTag = PALTAG_MISC,
    .oam = &sOam_Particles,
    .anims = sAnims_Particles,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOam_CountdownNumbers =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_CountdownNumbers_3[] =
{
    ANIMCMD_FRAME(32, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_CountdownNumbers_2[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_END
};

static const union AnimCmd sAnim_CountdownNumbers_1[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_CountdownNumbers[] =
{
    sAnim_CountdownNumbers_3,
    sAnim_CountdownNumbers_2,
    sAnim_CountdownNumbers_1,
};

static const struct SpriteSheet sSpriteSheet_CountdownNumbers =
{
    gBerryBlenderCountdownNumbers_Gfx, 0x600, GFXTAG_COUNTDOWN_NUMBERS
};

static const struct SpriteTemplate sSpriteTemplate_CountdownNumbers =
{
    .tileTag = GFXTAG_COUNTDOWN_NUMBERS,
    .paletteTag = PALTAG_MISC,
    .oam = &sOam_CountdownNumbers,
    .anims = sAnims_CountdownNumbers,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_CountdownNumber
};

static const struct OamData sOam_Start =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_Start[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Start[] =
{
    sAnim_Start,
};

static const struct SpriteSheet sSpriteSheet_Start =
{
    gBerryBlenderStart_Gfx, 0x400, GFXTAG_START
};

static const struct SpriteTemplate sSpriteTemplate_Start =
{
    .tileTag = GFXTAG_START,
    .paletteTag = PALTAG_MISC,
    .oam = &sOam_Start,
    .anims = sAnims_Start,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Start
};

// Data for throwing the berries in at the start
// x, y, bounce speed, x speed, y speed
static const s16 sBerrySpriteData[][5] =
{
    {-10,  20,  10,   2,   1},
    {250,  20,  10,  -2,   1},
    {-10, 140,  10,   2,  -1},
    {250, 140,  10,  -2,  -1},
};

// There are only 5 different berries the NPCs will ever use
// Each of these sets represents 3 berries chosen to be used by the NPCs
// If the player's berry is one of the 5 possible berries, a set is chosen that excludes it
static const u8 sOpponentBerrySets[NUM_NPC_BERRIES * 2][3] =
{
    // These sets are used if the player chose one of the 5 NPC berries
    {ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1, ITEM_TO_BERRY(ITEM_RAWST_BERRY) - 1,  ITEM_TO_BERRY(ITEM_PECHA_BERRY) - 1},   // player chose Cheri Berry
    {ITEM_TO_BERRY(ITEM_CHERI_BERRY) - 1,  ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1, ITEM_TO_BERRY(ITEM_RAWST_BERRY) - 1},   // player chose Chesto Berry
    {ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1, ITEM_TO_BERRY(ITEM_CHERI_BERRY) - 1,  ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1},  // player chose Pecha Berry
    {ITEM_TO_BERRY(ITEM_PECHA_BERRY) - 1,  ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1, ITEM_TO_BERRY(ITEM_CHERI_BERRY) - 1},   // player chose Rawst Berry
    {ITEM_TO_BERRY(ITEM_RAWST_BERRY) - 1,  ITEM_TO_BERRY(ITEM_PECHA_BERRY) - 1,  ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1},  // player chose Aspear Berry

    // Other berries use their zero-based index modulo 5. Enigma uses the first flavor with the lowest value.
    {ITEM_TO_BERRY(ITEM_CHERI_BERRY) - 1,  ITEM_TO_BERRY(ITEM_PECHA_BERRY) - 1,  ITEM_TO_BERRY(ITEM_RAWST_BERRY) - 1},   // player chose Leppa, Figy, ...
    {ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1, ITEM_TO_BERRY(ITEM_RAWST_BERRY) - 1,  ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1},  // player chose Oran, Wiki, ...
    {ITEM_TO_BERRY(ITEM_PECHA_BERRY) - 1,  ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1, ITEM_TO_BERRY(ITEM_CHERI_BERRY) - 1},   // player chose Persim, Mago, ...
    {ITEM_TO_BERRY(ITEM_RAWST_BERRY) - 1,  ITEM_TO_BERRY(ITEM_CHERI_BERRY) - 1,  ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1},  // player chose Lum, Aguav, ...
    {ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1, ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1, ITEM_TO_BERRY(ITEM_PECHA_BERRY) - 1},   // player chose Sitrus, Iapapa, ...
};

static const u8 sNumPlayersToSpeedDivisor[] = {1, 1, 2, 3, 4};

// Black pokeblocks will use one of these random combinations of flavors
static const u8 sBlackPokeblockFlavorFlags[] = {
    (1 << FLAVOR_SOUR)   | (1 << FLAVOR_BITTER) | (1 << FLAVOR_SWEET),
    (1 << FLAVOR_SOUR)   | (1 << FLAVOR_SWEET)  | (1 << FLAVOR_DRY),
    (1 << FLAVOR_SOUR)   | (1 << FLAVOR_DRY)    | (1 << FLAVOR_SPICY),
    (1 << FLAVOR_SOUR)   | (1 << FLAVOR_BITTER) | (1 << FLAVOR_DRY),
    (1 << FLAVOR_SOUR)   | (1 << FLAVOR_BITTER) | (1 << FLAVOR_SPICY),
    (1 << FLAVOR_BITTER) | (1 << FLAVOR_SWEET)  | (1 << FLAVOR_DRY),
    (1 << FLAVOR_BITTER) | (1 << FLAVOR_SWEET)  | (1 << FLAVOR_SPICY),
    (1 << FLAVOR_BITTER) | (1 << FLAVOR_DRY)    | (1 << FLAVOR_SPICY),
    (1 << FLAVOR_SWEET)  | (1 << FLAVOR_DRY)    | (1 << FLAVOR_SPICY),
    (1 << FLAVOR_SOUR)   | (1 << FLAVOR_SWEET)  | (1 << FLAVOR_SPICY),
};
static const u8 sResultsPlayerNameStartY[] = {6, 6, 6, 6, 5};
static const u8 sResultsPlayerNameSpacingY[] = {3, 3, 3, 2, 2};
static const u8 sRankingPlayerNameSpacingY[] = {3, 3, 3, 3, 2};

static const u8 sText_Space[] = _(" ");
static const u8 sText_BPM[] = _("BPM");
static const u8 sText_Dash[] = _("-");
static const u8 sText_NewLine2[] = _("\n");
static const u8 sText_NewLine3[] = _("\n");

static void UpdateHitPitch(void)
{
    m4aMPlayPitchControl(&gMPlayInfo_SE2, TRACKS_ALL, (gBerryBlender->speed - MIN_ARROW_SPEED) * 2);
}

static void VBlankCB_BerryBlender(void)
{
    ApplyBlenderCenterAffine();
    SetBgPos();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void VBlankCB_BerryBlenderDebugMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static bool8 LoadBerryBlenderGfx(void)
{
    switch (gBerryBlender->loadGfxState)
    {
    case 0:
        LZDecompressWram(gBerryBlenderCenter_Gfx, eBerryBlenderGfxBuffer);
        gBerryBlender->loadGfxState++;
        break;
    case 1:
        DmaCopy16Defvars(3, sBlenderCenter_Tilemap, (void *)BG_SCREEN_ADDR(8), 0x400);
        LoadPalette(sBlenderCenter_Pal, BG_PLTT_ID(0), 8 * PLTT_SIZE_4BPP);
        gBerryBlender->loadGfxState++;
        break;
    case 2:
        DmaCopyLarge16(3, eBerryBlenderGfxBuffer, BG_CHAR_ADDR(0), 0x2000, 0x1000);
        gBerryBlender->loadGfxState++;
        break;
    case 3:
        LZDecompressWram(gBerryBlenderOuter_Gfx, eBerryBlenderGfxBuffer);
        gBerryBlender->loadGfxState++;
        break;
    case 4:
        LZDecompressWram(gBerryBlenderOuter_Tilemap, eBerryBlenderGfxBuffer + 0x3000);
        gBerryBlender->loadGfxState++;
        break;
    case 5:
        DmaCopy16Defvars(3, eBerryBlenderGfxBuffer + 0x0000, BG_CHAR_ADDR(3) + TILE_OFFSET_4BPP(0x100), 0x1000);
        gBerryBlender->loadGfxState++;
        break;
    case 6:
        DmaCopy16Defvars(3, eBerryBlenderGfxBuffer + 0x1000, BG_CHAR_ADDR(3) + TILE_OFFSET_4BPP(0x180), 0x1000);
        gBerryBlender->loadGfxState++;
        break;
    case 7:
        {
            u16 i;
            u16* palStore = (u16*)(eBerryBlenderGfxBuffer + 0x3000);

            for (i = 0; i < 640; i++)
            {
                *(palStore + i) |= 0x100;
            }
            DmaCopy16Defvars(3, eBerryBlenderGfxBuffer + 0x3000, (void *)BG_SCREEN_ADDR(12), 0x500);
            LoadPalette(sBlenderOuter_Pal, BG_PLTT_ID(8), PLTT_SIZE_4BPP);
            gBerryBlender->loadGfxState++;
        }
        break;
    case 8:
        LoadSpriteSheet(&sSpriteSheet_PlayerArrow);
        LoadSpriteSheet(&sSpriteSheet_Particles);
        LoadSpriteSheet(&sSpriteSheet_ScoreSymbols);
        gBerryBlender->loadGfxState++;
        break;
    case 9:
        LoadSpriteSheet(&sSpriteSheet_CountdownNumbers);
        LoadSpriteSheet(&sSpriteSheet_Start);
        LoadSpritePalette(&sSpritePal_PlayerArrow);
        LoadSpritePalette(&sSpritePal_BlenderMisc);
        gBerryBlender->loadGfxState = 0;
        return TRUE;
    }

    return FALSE;
}

static void DrawBlenderBg(void)
{
    REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
    REG_BG2CNT = BGCNT_PRIORITY(0) | BGCNT_256COLOR | BGCNT_SCREENBASE(8) | BGCNT_AFF256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_SCREENBASE(12);
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
}

void DoBerryBlending(void)
{
    u8 *gameEndState; //this temp value is needed to match

    gBerryBlender = eBerryBlenderData;

    gameEndState = &gBerryBlender->gameEndState;
    gBerryBlender->mainState = 0;
    *gameEndState = 0;

    InitLocalPlayers(gSpecialVar_0x8004);
    SetMainCallback2(CB2_LoadBerryBlender);
}

static void CB2_LoadBerryBlender(void)
{
    s32 i;
    switch (gBerryBlender->mainState)
    {
    case 0:
        REG_DISPCNT = 0;
        ResetSpriteData();
        FreeAllSpritePalettes();
        SetVBlankCallback(NULL);
        Text_LoadWindowTemplate(&gBerryBlenderWindowTemplate);
        InitMenuWindow(&gBerryBlenderWindowTemplate);
        gBerryBlender->mainState++;
        gBerryBlender->maxProgressBarValue = 0;
        gBerryBlender->progressBarValue = 0;
        gBerryBlender->centerScale = 0x50;
        gBerryBlender->bg_X = 0;
        gBerryBlender->bg_Y = 0;
        gBerryBlender->loadGfxState = 0;
        UpdateBlenderCenter();
        break;
    case 1:
        if (LoadBerryBlenderGfx())
        {
            for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
            {
                gBerryBlender->playerArrowSpriteIds[i] = CreateSprite(&sSpriteTemplate_PlayerArrow, sPlayerArrowPos[i][0], sPlayerArrowPos[i][1], 1);
                StartSpriteAnim(&gSprites[gBerryBlender->playerArrowSpriteIds[i]], i + 8);
            }
            SetVBlankCallback(VBlankCB_BerryBlender);
            gBerryBlender->mainState++;
        }
        break;
    case 2:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        UpdateBlenderCenter();
        gBerryBlender->mainState++;
        break;
    case 3:
        DrawBlenderBg();
        if (!gPaletteFade.active)
        {
            gBerryBlender->mainState++;
        }
        break;
    case 4:
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        MenuPrintMessage(sText_BerryBlenderStart, 1, 15);
        gBerryBlender->mainState++;
        break;
    case 5:
        if (Menu_UpdateWindowText())
        {
            gBerryBlender->mainState++;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
        }
        break;
    case 6:
        if (!gPaletteFade.active)
        {
            ChooseBerryForMachine();
            gBerryBlender->mainState = 0;
        }
        break;
    }

    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

#define sTargetY       data[0]
#define sX             data[1]
#define sY             data[2]
#define sBounceSpeed   data[3]
#define sYUpSpeed      data[4]
#define sBounces       data[5]
#define sXSpeed        data[6]
#define sYDownSpeed    data[7]

// For throwing berries into the machine
static void SpriteCB_Berry(struct Sprite *sprite)
{
    sprite->sX += sprite->sXSpeed;
    sprite->sY -= sprite->sYUpSpeed;
    sprite->sY += sprite->sYDownSpeed;
    sprite->sTargetY += sprite->sYDownSpeed;
    sprite->sYUpSpeed--;

    if (sprite->sTargetY < sprite->sY)
    {
        sprite->sBounceSpeed = sprite->sYUpSpeed = sprite->sBounceSpeed - 1;

        if (++sprite->sBounces > 3)
            DestroySprite(sprite);
        else
            PlaySE(SE_BALL_TRAY_EXIT);
    }
    sprite->x = sprite->sX;
    sprite->y = sprite->sY;
}

static void SetBerrySpriteData(struct Sprite *sprite, s16 x, s16 y, s16 bounceSpeed, s16 xSpeed, s16 ySpeed)
{
    sprite->sTargetY = y;
    sprite->sX = x;
    sprite->sY = y;
    sprite->sBounceSpeed = bounceSpeed;
    sprite->sYUpSpeed = 10;
    sprite->sBounces = 0;
    sprite->sXSpeed = xSpeed;
    sprite->sYDownSpeed = ySpeed;
    sprite->callback = SpriteCB_Berry;
}

#undef sTargetY
#undef sX
#undef sY
#undef sBounceSpeed
#undef sYUpSpeed
#undef sBounces
#undef sXSpeed
#undef sYDownSpeed

static void CreateBerrySprite(u16 itemId, u8 playerId)
{
    u8 spriteId = CreateSpinningBerrySprite(ITEM_TO_BERRY(itemId) - 1, 0, 80, playerId & 1);
    SetBerrySpriteData(&gSprites[spriteId],
                        sBerrySpriteData[playerId][0],
                        sBerrySpriteData[playerId][1],
                        sBerrySpriteData[playerId][2],
                        sBerrySpriteData[playerId][3],
                        sBerrySpriteData[playerId][4]);
}

static void ConvertItemToBlenderBerry(struct BlenderBerry *berry, u16 itemId)
{
    const struct Berry *berryInfo = GetBerryInfo(ITEM_TO_BERRY(itemId));

    berry->itemId = itemId;
    StringCopy(berry->name, berryInfo->name);
    berry->flavors[FLAVOR_SPICY] = berryInfo->spicy;
    berry->flavors[FLAVOR_DRY] = berryInfo->dry;
    berry->flavors[FLAVOR_SWEET] = berryInfo->sweet;
    berry->flavors[FLAVOR_BITTER] = berryInfo->bitter;
    berry->flavors[FLAVOR_SOUR] = berryInfo->sour;
    berry->smoothness = berryInfo->smoothness;
}

static void InitLocalPlayers(u8 opponentsNum)
{
    int i;
    if (opponentsNum)
    {
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
            gLinkPlayers[i].language = GAME_LANGUAGE;
    }
    switch (opponentsNum)
    {
    case 0:
        gInGameOpponentsNo = 0;
        break;
    case 1:
        gInGameOpponentsNo = 1;
        gBerryBlender->numPlayers = 2;
        StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
        StringCopy(gLinkPlayers[1].name, sBlenderOpponentsNames[BLENDER_MISTER]);
        break;
    case 2:
        gInGameOpponentsNo = 2;
        gBerryBlender->numPlayers = 3;
        StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
        StringCopy(gLinkPlayers[1].name, sBlenderOpponentsNames[BLENDER_MISTER]);
        StringCopy(gLinkPlayers[2].name, sBlenderOpponentsNames[BLENDER_LADDIE]);
        break;
    case 3:
        gInGameOpponentsNo = 3;
        gBerryBlender->numPlayers = 4;
        StringCopy(gLinkPlayers[0].name, gSaveBlock2.playerName);
        StringCopy(gLinkPlayers[1].name, sBlenderOpponentsNames[BLENDER_MISTER]);
        StringCopy(gLinkPlayers[2].name, sBlenderOpponentsNames[BLENDER_LADDIE]);
        StringCopy(gLinkPlayers[3].name, sBlenderOpponentsNames[BLENDER_LASSIE]);
        break;
    }
}

void StartBlender(void)
{
    s32 i;

    REG_DISPCNT = 0;
    gBerryBlender = eBerryBlenderData;
    gBerryBlender->mainState = 0;
    gBerryBlender->field_134 = 0;
    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        gBerryBlender->chosenItemId[i] = ITEM_NONE;
    }
    InitLocalPlayers(gSpecialVar_0x8004);

    if (gSpecialVar_0x8004 == 0)
        SetMainCallback2(CB2_StartBlenderLink);
    else
        SetMainCallback2(CB2_StartBlenderLocal);
}

static void CB2_StartBlenderLink(void)
{
    s32 i, j;
    switch (gBerryBlender->mainState)
    {
    case 0:
        ResetSpriteData();
        FreeAllSpritePalettes();
        ResetTasks();
        SetVBlankCallback(VBlankCB_BerryBlender);
        Text_LoadWindowTemplate(&gBerryBlenderWindowTemplate);
        InitMenuWindow(&gBerryBlenderWindowTemplate);
        gLinkType = LINKTYPE_BERRY_BLENDER;
        gBerryBlender->mainState++;
        gBerryBlender->field_4E = 0;
        gBerryBlender->slowdownTimer = 0;
        gBerryBlender->bg_X = 0;
        gBerryBlender->bg_Y = 0;
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlender->playerContinueResponses[i] = 0;
            for (j = 0; j < NUM_SCORE_TYPES; j++)
            {
                gBerryBlender->scores[i][j] = 0;
            }
        }
        gBerryBlender->playAgainState = PLAY_AGAIN_YES;
        gBerryBlender->speed = 0;
        gBerryBlender->arrowPos = 0;
        gBerryBlender->maxRPM = 0;
        gBerryBlender->loadGfxState = 0;
        break;
    case 1:
        if (LoadBerryBlenderGfx())
        {
            gBerryBlender->mainState++;
            UpdateBlenderCenter();
        }
        break;
    case 2:
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlender->playerArrowSpriteIds2[i] = CreateSprite(&sSpriteTemplate_PlayerArrow, sPlayerArrowPos[i][0], sPlayerArrowPos[i][1], 1);
            StartSpriteAnim(&gSprites[gBerryBlender->playerArrowSpriteIds2[i]], i + 8);
        }
        gBerryBlender->mainState++;
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        gBerryBlender->mainState++;
        break;
    case 4:
        DrawBlenderBg();
        if (!gPaletteFade.active)
        {
            gBerryBlender->mainState++;
        }
        break;
    case 5:
        Menu_DrawStdWindowFrame(0, 13, 29, 19);
        Menu_PrintText(gText_BerryBlenderLinkStandby, 1, 14);
        gBerryBlender->mainState = 8;
        gBerryBlender->framesToWait = 0;
        break;
    case 8:
        gBerryBlender->mainState++;
        gBerryBlender->playerToThrowBerry = 0;
        ConvertItemToBlenderBerry(&gBerryBlender->blendedBerries[0], gSpecialVar_ItemId);
        memcpy(gBlockSendBuffer, &gBerryBlender->blendedBerries[0], sizeof(struct BlenderBerry));
        SetLinkStandbyCallback();
        gBerryBlender->framesToWait = 0;
        break;
    case 9:
        if (IsLinkTaskFinished())
        {
            ResetBlockReceivedFlags();
            if (GetMultiplayerId() == 0)
                SendBlockRequest(BLOCK_REQ_SIZE_40);
            gBerryBlender->mainState++;
        }
        break;
    case 10:
        if (++gBerryBlender->framesToWait > 20)
        {
            Menu_EraseScreen();
            if (GetBlockReceivedStatus() == GetSavedLinkPlayerCountAsBitFlags())
            {
                for (i = 0; i < GetLinkPlayerCount(); i++)
                {
                    memcpy(&gBerryBlender->blendedBerries[i], &gBlockRecvBuffer[i][0], sizeof(struct BlenderBerry));
                    gBerryBlender->chosenItemId[i] = gBerryBlender->blendedBerries[i].itemId;
                }

                ResetBlockReceivedFlags();
                gBerryBlender->mainState++;
            }
        }
        break;
    case 11:
        gBerryBlender->numPlayers = GetLinkPlayerCount();
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gBerryBlender->playerToThrowBerry == sPlayerIdMap[gBerryBlender->numPlayers - 2][i])
            {
                CreateBerrySprite(gBerryBlender->chosenItemId[gBerryBlender->playerToThrowBerry], i);
                break;
            }
        }
        gBerryBlender->framesToWait = 0;
        gBerryBlender->mainState++;
        gBerryBlender->playerToThrowBerry++;
        break;
    case 12:
        if (++gBerryBlender->framesToWait > 60)
        {
            if (gBerryBlender->playerToThrowBerry >= gBerryBlender->numPlayers)
            {
                gBerryBlender->mainState++;
                gBerryBlender->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlender->numPlayers - 2]] - ARROW_FALL_ROTATION;
            }
            else
                gBerryBlender->mainState--;
            gBerryBlender->framesToWait = 0;
        }
        break;
    case 13:
        if (IsLinkTaskFinished())
        {
            gBerryBlender->mainState++;
            DrawBlenderCenter(&gBerryBlender->bgAffineDst);
        }
        break;
    case 14:
        REG_DISPCNT |= DISPCNT_BG2_ON;
        gBerryBlender->arrowPos += 0x200;
        gBerryBlender->centerScale += 4;
        if (gBerryBlender->centerScale > 255)
        {
            gBerryBlender->mainState++;
            gBerryBlender->centerScale = 256;
            gBerryBlender->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlender->numPlayers - 2]];
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_256COLOR | BGCNT_SCREENBASE(8) | BGCNT_AFF256x256;
            gBerryBlender->framesToWait = 0;
            SetPlayerIdMaps();
            PrintPlayerNames();
        }
        DrawBlenderCenter(&gBerryBlender->bgAffineDst);
        break;
    case 15:
        if (UpdateBlenderLandScreenShake())
        {
            gBerryBlender->framesToWait = 0;
            gBerryBlender->mainState++;
        }
        DrawBlenderCenter(&gBerryBlender->bgAffineDst);
        break;
    case 16:
        CreateSprite(&sSpriteTemplate_CountdownNumbers, 120, -16, 3);
        gBerryBlender->mainState++;
        break;
    case 18:
        gBerryBlender->mainState++;
        break;
    case 19:
        SetLinkStandbyCallback();
        gBerryBlender->mainState++;
        break;
    case 20:
        if (IsLinkTaskFinished())
        {
            SetBerryBlenderLinkCallback();
            gBerryBlender->mainState++;
        }
        break;
    case 21:
        gBerryBlender->speed = MIN_ARROW_SPEED;
        gBerryBlender->gameFrameTime = 0;
        SetMainCallback2(CB2_PlayBlender);
        if (GetCurrentMapMusic() != MUS_CYCLING)
        {
            gBerryBlender->savedMusic = GetCurrentMapMusic();
        }
        PlayBGM(MUS_CYCLING);
        break;
    case 100:
        Menu_DrawStdWindowFrame(0, 13, 29, 19);
        MenuPrintMessage(gText_LinkPartnerNotFound, 1, 15);
        gBerryBlender->mainState++;
        break;
    case 101:
        if (Menu_UpdateWindowText())
            gBerryBlender->mainState++;
        break;
    case 102:
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void InitBlenderBgs(void)
{
    REG_DISPCNT = 0;

    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();

    SetVBlankCallback(VBlankCB_BerryBlender);

    Text_LoadWindowTemplate(&gBerryBlenderWindowTemplate);
    InitMenuWindow(&gBerryBlenderWindowTemplate);

    gLinkType = LINKTYPE_BERRY_BLENDER;

    gBerryBlender->field_4E = 0;
    gBerryBlender->speed = 0;
    gBerryBlender->arrowPos = 0;
    gBerryBlender->maxRPM = 0;
    gBerryBlender->bg_X = 0;
    gBerryBlender->bg_Y = 0;
    gBerryBlender->mainState++;
}

static u8 GetArrowProximity(u16 arrowPos, u8 playerId)
{
    u32 pos = (arrowPos / 256) + 24;
    u8 arrowId = gBerryBlender->playerIdToArrowId[playerId];
    u32 hitRangeStart = sArrowHitRangeStart[arrowId];

    if (pos >= hitRangeStart && pos < hitRangeStart + 48)
    {
        if (pos >= hitRangeStart + 20 && pos < hitRangeStart + 28)
            return PROXIMITY_BEST;
        else
            return PROXIMITY_GOOD;
    }

    return PROXIMITY_MISS;
}

static void SetOpponentsBerryData(u16 playerBerryItemId, u8 playersNum, struct BlenderBerry *playerBerry)
{
    u16 opponentSetId = 0;
    u16 i;

    if (playerBerryItemId == ITEM_ENIGMA_BERRY)
    {
        for (i = 0; i < FLAVOR_COUNT; i++)
        {
            if (playerBerry->flavors[opponentSetId] > playerBerry->flavors[i])
                opponentSetId = i;
        }
        opponentSetId += NUM_NPC_BERRIES;
    }
    else
    {
        opponentSetId = ITEM_TO_BERRY(playerBerryItemId) - 1;
        if (opponentSetId >= NUM_NPC_BERRIES)
            opponentSetId = (opponentSetId % NUM_NPC_BERRIES) + NUM_NPC_BERRIES;
    }
    for (i = 0; i < playersNum - 1; i++)
    {
        SetPlayerBerryData(i + 1, sOpponentBerrySets[opponentSetId][i] + FIRST_BERRY_INDEX);
    }
}

static void SetPlayerIdMaps(void)
{
    s32 i, j;

    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        gBerryBlender->playerIdToArrowId[i] = NO_PLAYER;
        gBerryBlender->arrowIdToPlayerId[i] = sPlayerIdMap[gBerryBlender->numPlayers - 2][i];
    }
    for (j = 0; j < BLENDER_MAX_PLAYERS; j++)
    {
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gBerryBlender->arrowIdToPlayerId[i] == j)
                gBerryBlender->playerIdToArrowId[j] = i;
        }
    }
}

static void PrintPlayerNames(void)
{
    s32 i;
    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        if (gBerryBlender->arrowIdToPlayerId[i] != NO_PLAYER)
        {
            u8 *stringPtr = gStringVar1;

            gBerryBlender->playerArrowSpriteIds[gBerryBlender->arrowIdToPlayerId[i]] = gBerryBlender->playerArrowSpriteIds2[i];
            StartSpriteAnim(&gSprites[gBerryBlender->playerArrowSpriteIds[gBerryBlender->arrowIdToPlayerId[i]]], i);
            if (GetMultiplayerId() == gBerryBlender->arrowIdToPlayerId[i])
                stringPtr = StringCopy(stringPtr, sText_ColorRed);
            StringCopy(stringPtr, gLinkPlayers[gBerryBlender->arrowIdToPlayerId[i]].name);
            Menu_PrintTextPixelCoords(gStringVar1, sPlayerNameTextCoords[i][0] * 8 + 1, sPlayerNameTextCoords[i][1] * 8, 1);
        }
    }
}

static void CB2_StartBlenderLocal(void)
{
    s32 i, j;
    switch (gBerryBlender->mainState)
    {
    case 0:
        InitBlenderBgs();
        SetPlayerBerryData(0, gSpecialVar_ItemId);
        ConvertItemToBlenderBerry(&gBerryBlender->blendedBerries[0], gSpecialVar_ItemId);
        SetOpponentsBerryData(gSpecialVar_ItemId, gBerryBlender->numPlayers, &gBerryBlender->blendedBerries[0]);
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlender->playerContinueResponses[i] = 0;
            for (j = 0; j < NUM_SCORE_TYPES; j++)
            {
                gBerryBlender->scores[i][j] = 0;
            }
        }
        gBerryBlender->playAgainState = PLAY_AGAIN_YES;
        gBerryBlender->loadGfxState = 0;
        break;
    case 1:
        if (LoadBerryBlenderGfx())
        {
            gBerryBlender->mainState++;
            UpdateBlenderCenter();
        }
        break;
    case 2:
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            gBerryBlender->playerArrowSpriteIds2[i] = CreateSprite(&sSpriteTemplate_PlayerArrow, sPlayerArrowPos[i][0], sPlayerArrowPos[i][1], 1);
            StartSpriteAnim(&gSprites[gBerryBlender->playerArrowSpriteIds2[i]], i + 8);
        }
        gBerryBlender->mainState++;
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        gBerryBlender->mainState++;
        gBerryBlender->framesToWait = 0;
        break;
    case 4:
        if (++gBerryBlender->framesToWait == 2)
            DrawBlenderBg();
        if (!gPaletteFade.active)
            gBerryBlender->mainState = 8;
        break;
    case 8:
        gBerryBlender->mainState = 11;
        gBerryBlender->playerToThrowBerry = 0;
        break;
    case 11:
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            u32 playerId = sPlayerIdMap[gBerryBlender->numPlayers - 2][i];
            if (gBerryBlender->playerToThrowBerry == playerId)
            {
                CreateBerrySprite(gBerryBlender->chosenItemId[gBerryBlender->playerToThrowBerry], i);
                break;
            }
        }
        gBerryBlender->framesToWait = 0;
        gBerryBlender->mainState++;
        gBerryBlender->playerToThrowBerry++;
        break;
    case 12:
        if (++gBerryBlender->framesToWait > 60)
        {
            if (gBerryBlender->playerToThrowBerry >= gBerryBlender->numPlayers)
            {
                gBerryBlender->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlender->numPlayers - 2]] - ARROW_FALL_ROTATION;
                gBerryBlender->mainState++;
            }
            else
                gBerryBlender->mainState--;
            gBerryBlender->framesToWait = 0;
        }
        break;
    case 13:
        gBerryBlender->mainState++;
        SetPlayerIdMaps();
        PlaySE(SE_FALL);
        DrawBlenderCenter(&gBerryBlender->bgAffineDst);
        break;
    case 14:
        REG_DISPCNT |= DISPCNT_BG2_ON;
        gBerryBlender->arrowPos += 0x200;
        gBerryBlender->centerScale += 4;
        if (gBerryBlender->centerScale > 255)
        {
            gBerryBlender->mainState++;
            gBerryBlender->centerScale = 256;
            gBerryBlender->arrowPos = sArrowStartPos[sArrowStartPosIds[gBerryBlender->numPlayers - 2]];
            REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_256COLOR | BGCNT_SCREENBASE(8) | BGCNT_AFF256x256;
            gBerryBlender->framesToWait = 0;
            PlaySE(SE_TRUCK_DOOR);;
            PrintPlayerNames();
        }
        DrawBlenderCenter(&gBerryBlender->bgAffineDst);
        break;
    case 15:
        if (UpdateBlenderLandScreenShake())
        {
            gBerryBlender->mainState++;
        }
        DrawBlenderCenter(&gBerryBlender->bgAffineDst);
        break;
    case 16:
        CreateSprite(&sSpriteTemplate_CountdownNumbers, 120, -16, 3);
        gBerryBlender->mainState++;
        break;
    case 18:
        gBerryBlender->mainState++;
        break;
    case 19:
        gBerryBlender->mainState++;
        break;
    case 20:
        gBerryBlender->mainState++;
        break;
    case 21:
        ResetLinkCmds();
        gBerryBlender->speed = MIN_ARROW_SPEED;
        gBerryBlender->gameFrameTime = 0;
        gBerryBlender->perfectOpponents = FALSE;
        gBerryBlender->slowdownTimer = 0;
        SetMainCallback2(CB2_PlayBlender);

        for (i = 0; i < gSpecialVar_0x8004; i++)
        {
            gBerryBlender->opponentTaskIds[i] = CreateTask(sLocalOpponentTasks[i], 10 + i);
        }

        if (GetCurrentMapMusic() != MUS_CYCLING)
        {
            gBerryBlender->savedMusic = GetCurrentMapMusic();
        }
        PlayBGM(MUS_CYCLING);
        PlaySE(SE_BERRY_BLENDER);
        UpdateHitPitch();
        break;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void ResetLinkCmds(void)
{
    s32 i;
    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        gSendCmd[BLENDER_COMM_INPUT_STATE] = 0;
        gSendCmd[BLENDER_COMM_SCORE] = 0;
        gRecvCmds[BLENDER_COMM_INPUT_STATE][i] = 0;
        gRecvCmds[BLENDER_COMM_SCORE][i] = 0;
    }
}

#define tTimer    data[0]
#define tDelay    data[1]
#define tPlayerId data[2]

static void Task_OpponentMiss(u8 taskId)
{
   if(++gTasks[taskId].tTimer > gTasks[taskId].tDelay)
   {
        gRecvCmds[BLENDER_COMM_SCORE][gTasks[taskId].tPlayerId] = LINKCMD_BLENDER_SCORE_MISS;
        DestroyTask(taskId);
   }
}

static void CreateOpponentMissTask(u8 playerId, u8 delay)
{
    u8 taskId = CreateTask(Task_OpponentMiss, 80);
    gTasks[taskId].tDelay = delay;
    gTasks[taskId].tPlayerId = playerId;
}

#undef tTimer
#undef tDelay
#undef tPlayerId

#define tDidInput data[0]

static void Task_HandleOpponent1(u8 taskId)
{
    if (GetArrowProximity(gBerryBlender->arrowPos, 1) == PROXIMITY_BEST)
    {
        if (!gTasks[taskId].tDidInput)
        {
            if (gBerryBlender->perfectOpponents == 0)
            {
                u8 rand = Random() / 655;
                if (gBerryBlender->speed < 500)
                {
                    if (rand > 75)
                        gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_BEST;
                    else
                        gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_GOOD;
                    // BUG: This overwrites BEST with GOOD for opponent 1 at low speed.
                    gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_GOOD;
                }
                else if (gBerryBlender->speed < 1500)
                {
                    if (rand > 80)
                        gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_BEST;
                    else
                    {
                        u8 value = rand - 21;
                        if (value < 60)
                            gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_GOOD;
                        else if (rand < 10)
                            CreateOpponentMissTask(1, 5);
                    }
                }
                else if (rand <= 90)
                {
                    u8 value = rand - 71;
                    if (value < 20)
                        gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_GOOD;
                    else if (rand < 30)
                        CreateOpponentMissTask(1, 5);
                }
                else
                   gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_BEST;
            }
            else
                gRecvCmds[BLENDER_COMM_SCORE][1] = LINKCMD_BLENDER_SCORE_BEST;

            gTasks[taskId].tDidInput = TRUE;
        }
    }
    else
        gTasks[taskId].tDidInput = FALSE;
}

static void Task_HandleOpponent2(u8 taskId)
{
    u32 adjustedArrowPos = (gBerryBlender->arrowPos + 0x1800) & 0xFFFF;
    u32 arrowId = gBerryBlender->playerIdToArrowId[2] & 0xFF;
    if ((adjustedArrowPos >> 8) > sArrowHitRangeStart[arrowId] + 20 && (adjustedArrowPos >> 8) < sArrowHitRangeStart[arrowId] + 40)
    {
        if (!gTasks[taskId].tDidInput)
        {
            if (gBerryBlender->perfectOpponents == 0)
            {
                u8 rand = Random() / 655;
                if (gBerryBlender->speed < 500)
                {
                    if (rand > 66)
                        gRecvCmds[BLENDER_COMM_SCORE][2] = LINKCMD_BLENDER_SCORE_BEST;
                    else
                        gRecvCmds[BLENDER_COMM_SCORE][2] = LINKCMD_BLENDER_SCORE_GOOD;
                }
                else
                {
                    if (rand > 65)
                        gRecvCmds[BLENDER_COMM_SCORE][2] = LINKCMD_BLENDER_SCORE_BEST;
                    if (rand > 40 && rand <= 65)
                        gRecvCmds[BLENDER_COMM_SCORE][2] = LINKCMD_BLENDER_SCORE_GOOD;
                    if (rand < 10)
                        CreateOpponentMissTask(2, 5);
                }

                gTasks[taskId].tDidInput = TRUE;
            }
            else
            {
                gRecvCmds[BLENDER_COMM_SCORE][2] = LINKCMD_BLENDER_SCORE_BEST;
                gTasks[taskId].tDidInput = TRUE;
            }
        }
    }
    else
        gTasks[taskId].tDidInput = FALSE;
}

static void Task_HandleOpponent3(u8 taskId)
{
    u32 adjustedArrowPos, arrowId;

    adjustedArrowPos = (gBerryBlender->arrowPos + 0x1800) & 0xFFFF;
    arrowId = gBerryBlender->playerIdToArrowId[3] & 0xFF;
    if ((adjustedArrowPos >> 8) > sArrowHitRangeStart[arrowId] + 20 && (adjustedArrowPos >> 8) < sArrowHitRangeStart[arrowId] + 40)
    {
        if (!gTasks[taskId].tDidInput)
        {
            if (gBerryBlender->perfectOpponents == 0)
            {
                u8 rand = (Random() / 655);
                if (gBerryBlender->speed < 500)
                {
                    if (rand > 88)
                        gRecvCmds[BLENDER_COMM_SCORE][3] = LINKCMD_BLENDER_SCORE_BEST;
                    else
                        gRecvCmds[BLENDER_COMM_SCORE][3] = LINKCMD_BLENDER_SCORE_GOOD;
                }
                else
                {
                    if (rand > 60)
                        gRecvCmds[BLENDER_COMM_SCORE][3] = LINKCMD_BLENDER_SCORE_BEST;
                    else
                    {
                        s8 goodRollOffset = rand - 56; // makes me wonder what the original code was
                        u8 unsignedGoodRollOffset = goodRollOffset;
                        if (unsignedGoodRollOffset < 5)
                            gRecvCmds[BLENDER_COMM_SCORE][3] = LINKCMD_BLENDER_SCORE_GOOD;
                    }
                    if (rand < 5)
                        CreateOpponentMissTask(3, 5);
                }
                gTasks[taskId].tDidInput = TRUE;
            }
            else
            {
                gRecvCmds[BLENDER_COMM_SCORE][3] = LINKCMD_BLENDER_SCORE_BEST;
                gTasks[taskId].tDidInput = TRUE;
            }
        }
    }
    else
        gTasks[taskId].tDidInput = FALSE;
}

#undef tDidInput

static void CreateScoreSymbolSprite(u16 cmd, u8 arrowId)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_ScoreSymbols,
                            sPlayerArrowPos[arrowId][0] - (10 * sPlayerArrowQuadrant[arrowId][0]),
                            sPlayerArrowPos[arrowId][1] - (10 * sPlayerArrowQuadrant[arrowId][1]),
                            1);
    if (cmd == LINKCMD_BLENDER_SCORE_BEST)
    {
        StartSpriteAnim(&gSprites[spriteId], SCOREANIM_BEST_FLASH);
        gSprites[spriteId].callback = SpriteCB_ScoreSymbolBest;
        PlaySE(SE_ICE_STAIRS);
    }
    else if (cmd == LINKCMD_BLENDER_SCORE_GOOD)
    {
        StartSpriteAnim(&gSprites[spriteId], SCOREANIM_GOOD);
        PlaySE(SE_SUCCESS);
    }
    else if (cmd == LINKCMD_BLENDER_SCORE_MISS)
    {
        StartSpriteAnim(&gSprites[spriteId], SCOREANIM_MISS);
        PlaySE(SE_FAILURE);
    }
    CreateParticleSprites();
}

static void UpdateSpeedFromHit(u16 cmd)
{
    UpdateHitPitch();
    switch (cmd)
    {
    case LINKCMD_BLENDER_SCORE_BEST:
        if (gBerryBlender->speed < 1500)
            gBerryBlender->speed += (384 / sNumPlayersToSpeedDivisor[gBerryBlender->numPlayers]);
        else
        {
            gBerryBlender->speed += (128 / sNumPlayersToSpeedDivisor[gBerryBlender->numPlayers]);
            ShakeBgCoordForHit(&gBerryBlender->bg_X, (gBerryBlender->speed / 100) - 10);
            ShakeBgCoordForHit(&gBerryBlender->bg_Y, (gBerryBlender->speed / 100) - 10);
        }
        break;
    case LINKCMD_BLENDER_SCORE_GOOD:
        if (gBerryBlender->speed < 1500)
            gBerryBlender->speed += (256 / sNumPlayersToSpeedDivisor[gBerryBlender->numPlayers]);
        break;
    case LINKCMD_BLENDER_SCORE_MISS:
        gBerryBlender->speed -= (256 / sNumPlayersToSpeedDivisor[gBerryBlender->numPlayers]);
        if (gBerryBlender->speed < MIN_ARROW_SPEED)
            gBerryBlender->speed = MIN_ARROW_SPEED;
        break;
    }
}

static void UpdateOpponentScores(void)
{
    s32 i;

    if (gSpecialVar_0x8004 != 0)
    {
        if (gSendCmd[BLENDER_COMM_SCORE] != 0)
        {
            gRecvCmds[BLENDER_COMM_SCORE][0] = gSendCmd[BLENDER_COMM_SCORE];
            gRecvCmds[BLENDER_COMM_INPUT_STATE][0] = LINKCMD_BLENDER_SEND_KEYS;
            gSendCmd[BLENDER_COMM_SCORE] = 0;
        }
        for (i = 1; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gRecvCmds[BLENDER_COMM_SCORE][i] != 0)
                gRecvCmds[BLENDER_COMM_INPUT_STATE][i] = LINKCMD_BLENDER_SEND_KEYS;
        }
    }
    for (i = 0; i < gBerryBlender->numPlayers; i++)
    {
        if (gRecvCmds[BLENDER_COMM_INPUT_STATE][i] == LINKCMD_BLENDER_SEND_KEYS)
        {
            u32 arrowId = gBerryBlender->playerIdToArrowId[i];
            if (gRecvCmds[BLENDER_COMM_SCORE][i] == LINKCMD_BLENDER_SCORE_BEST)
            {
                UpdateSpeedFromHit(LINKCMD_BLENDER_SCORE_BEST);
                gBerryBlender->progressBarValue += (gBerryBlender->speed / 55);
                if (gBerryBlender->progressBarValue >= MAX_PROGRESS_BAR)
                    gBerryBlender->progressBarValue = MAX_PROGRESS_BAR;
                CreateScoreSymbolSprite(LINKCMD_BLENDER_SCORE_BEST, arrowId);
                gBerryBlender->scores[i][SCORE_BEST]++;
            }
            else if (gRecvCmds[BLENDER_COMM_SCORE][i] == LINKCMD_BLENDER_SCORE_GOOD)
            {
                UpdateSpeedFromHit(LINKCMD_BLENDER_SCORE_GOOD);
                gBerryBlender->progressBarValue += (gBerryBlender->speed / 70);
                CreateScoreSymbolSprite(LINKCMD_BLENDER_SCORE_GOOD, arrowId);
                gBerryBlender->scores[i][SCORE_GOOD]++;
            }
            else if (gRecvCmds[BLENDER_COMM_SCORE][i] == LINKCMD_BLENDER_SCORE_MISS)
            {
                CreateScoreSymbolSprite(LINKCMD_BLENDER_SCORE_MISS, arrowId);
                UpdateSpeedFromHit(LINKCMD_BLENDER_SCORE_MISS);
                // BUG: This checks an 8-bit window field, which can never exceed MAX_PROGRESS_BAR (1000).
                if (gBerryBlender->menuWindow.clipLeftAtLineStart > MAX_PROGRESS_BAR)
                    gBerryBlender->progressBarValue = MAX_PROGRESS_BAR;
                if (gBerryBlender->scores[i][SCORE_MISS] < 999)
                    gBerryBlender->scores[i][SCORE_MISS]++;
            }
            if (gRecvCmds[BLENDER_COMM_SCORE][i] == LINKCMD_BLENDER_SCORE_MISS || gRecvCmds[BLENDER_COMM_SCORE][i] == LINKCMD_BLENDER_SCORE_BEST || gRecvCmds[BLENDER_COMM_SCORE][i] == LINKCMD_BLENDER_SCORE_GOOD)
            {
                if (gBerryBlender->speed > 1500)
                    m4aMPlayTempoControl(&gMPlayInfo_BGM, ((gBerryBlender->speed - 750) / 20) + 256);
                else
                    m4aMPlayTempoControl(&gMPlayInfo_BGM, 256);
            }
        }
    }
    if (gSpecialVar_0x8004 != 0)
    {
        for (i = 0; i < gBerryBlender->numPlayers; i++)
        {
            gRecvCmds[BLENDER_COMM_INPUT_STATE][i] = 0;
            gRecvCmds[BLENDER_COMM_SCORE][i] = 0;
        }
    }
}

static void HandlePlayerInput(void)
{
    bool8 pressedA = FALSE;
    u8 arrowId = gBerryBlender->playerIdToArrowId[GetMultiplayerId()];
    if (gBerryBlender->gameEndState == 0)
    {
        if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_L_EQUALS_A && JOY_NEW(A_BUTTON))
        {
            pressedA = ((gMain.heldKeysRaw & (A_BUTTON | L_BUTTON)) != (A_BUTTON | L_BUTTON));
        }
        else if (JOY_NEW(A_BUTTON))
        {
            pressedA = TRUE;
        }

        if (pressedA)
        {
            u8 proximity;
            StartSpriteAnim(&gSprites[gBerryBlender->playerArrowSpriteIds[gBerryBlender->arrowIdToPlayerId[arrowId]]], arrowId + 4);
            proximity = GetArrowProximity(gBerryBlender->arrowPos, GetMultiplayerId());
            if (proximity == PROXIMITY_BEST)
                gSendCmd[BLENDER_COMM_SCORE] = LINKCMD_BLENDER_SCORE_BEST;
            else if (proximity == PROXIMITY_GOOD)
                gSendCmd[BLENDER_COMM_SCORE] = LINKCMD_BLENDER_SCORE_GOOD;
            else
                gSendCmd[BLENDER_COMM_SCORE] = LINKCMD_BLENDER_SCORE_MISS;
        }
    }
    if (++gBerryBlender->slowdownTimer > 5)
    {
        if (gBerryBlender->speed > MIN_ARROW_SPEED)
            gBerryBlender->speed--;
        gBerryBlender->slowdownTimer = 0;
    }
    if (gIsDebugMode && JOY_NEW(L_BUTTON))
        gBerryBlender->perfectOpponents ^= 1;
}

static void CB2_PlayBlender(void)
{
    UpdateBlenderCenter();
    if (gBerryBlender->gameFrameTime < (99 * 60 * 60) + (59 * 60)) // game time can't be longer than 99 minutes and 59 seconds, can't print 3 digits
        gBerryBlender->gameFrameTime++;
    HandlePlayerInput();
    SetLinkDebugValues((u16)(gBerryBlender->speed), gBerryBlender->progressBarValue);
    UpdateOpponentScores();
    TryUpdateProgressBar(gBerryBlender->progressBarValue, MAX_PROGRESS_BAR);
    UpdateRPM(gBerryBlender->speed);
    RestoreBgCoords();
    ProcessLinkPlayerCmds();
    if (gBerryBlender->gameEndState == 0 && gBerryBlender->maxProgressBarValue >= MAX_PROGRESS_BAR)
    {
        gBerryBlender->progressBarValue = MAX_PROGRESS_BAR;
        gBerryBlender->gameEndState = 1;
        SetMainCallback2(CB2_EndBlenderGame);
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static bool8 AreBlenderBerriesSame(struct BlenderBerry *berries, u8 index1, u8 index2)
{
    if (berries[index1].itemId != berries[index2].itemId
     || (StringCompare(berries[index1].name, berries[index2].name) == 0
      && (berries[index1].flavors[FLAVOR_SPICY] == berries[index2].flavors[FLAVOR_SPICY]
       && berries[index1].flavors[FLAVOR_DRY] == berries[index2].flavors[FLAVOR_DRY]
       && berries[index1].flavors[FLAVOR_SWEET] == berries[index2].flavors[FLAVOR_SWEET]
       && berries[index1].flavors[FLAVOR_BITTER] == berries[index2].flavors[FLAVOR_BITTER]
       && berries[index1].flavors[FLAVOR_SOUR] == berries[index2].flavors[FLAVOR_SOUR]
       && berries[index1].smoothness == berries[index2].smoothness)))
        return TRUE;
    else
        return FALSE;
}

static u32 CalculatePokeblockColor(struct BlenderBerry *berries, s16 *_flavors, u8 numPlayers, u8 negativeFlavors)
{
    s16 flavors[FLAVOR_COUNT];
    s32 i;
    s32 j;
    u8 numFlavors;

    // bug, writing one index too far
#ifdef UBFIX
    for (i = 0; i < FLAVOR_COUNT; i++)
#else
    for (i = 0; i <= FLAVOR_COUNT; i++)
#endif //UBFIX
        flavors[i] = _flavors[i];

    j = 0;
    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        if (flavors[i] == 0)
            j++;
    }
    if (j == FLAVOR_COUNT || negativeFlavors > 3)
        return PBLOCK_CLR_BLACK;

    for (i = 0; i < numPlayers; i++)
    {
        for (j = 0; j < numPlayers; j++)
        {
            if (berries[i].itemId == berries[j].itemId && i != j
                && (berries[i].itemId != ITEM_ENIGMA_BERRY || AreBlenderBerriesSame(berries, i, j)))
                    return PBLOCK_CLR_BLACK;
        }
    }

    numFlavors = 0;
    for (numFlavors = 0, i = 0; i < FLAVOR_COUNT; i++)
    {
        if (flavors[i] > 0)
            numFlavors++;
    }
    if (numFlavors > 3)
        return PBLOCK_CLR_WHITE;

    if (numFlavors == 3)
        return PBLOCK_CLR_GRAY;

    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        if (flavors[i] > 50)
            return PBLOCK_CLR_GOLD;
    }
    if (numFlavors == 1 && flavors[FLAVOR_SPICY] > 0)
        return PBLOCK_CLR_RED;
    if (numFlavors == 1 && flavors[FLAVOR_DRY] > 0)
        return PBLOCK_CLR_BLUE;
    if (numFlavors == 1 && flavors[FLAVOR_SWEET] > 0)
        return PBLOCK_CLR_PINK;
    if (numFlavors == 1 && flavors[FLAVOR_BITTER] > 0)
        return PBLOCK_CLR_GREEN;
    if (numFlavors == 1 && flavors[FLAVOR_SOUR] > 0)
        return PBLOCK_CLR_YELLOW;

    if (numFlavors == 2)
    {
        s32 idx = 0;
        for (i = 0; i < FLAVOR_COUNT; i++)
        {
            if (flavors[i] > 0)
                sPokeblockPresentFlavors[idx++] = i;
        }
        if (flavors[sPokeblockPresentFlavors[0]] >= flavors[sPokeblockPresentFlavors[1]])
        {
            if (sPokeblockPresentFlavors[0] == FLAVOR_SPICY)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_PURPLE;
            if (sPokeblockPresentFlavors[0] == FLAVOR_DRY)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_INDIGO;
            if (sPokeblockPresentFlavors[0] == FLAVOR_SWEET)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_BROWN;
            if (sPokeblockPresentFlavors[0] == FLAVOR_BITTER)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_LITE_BLUE;
            if (sPokeblockPresentFlavors[0] == FLAVOR_SOUR)
                return (sPokeblockPresentFlavors[1] << 16) | PBLOCK_CLR_OLIVE;
        }
        else
        {
            if (sPokeblockPresentFlavors[1] == FLAVOR_SPICY)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_PURPLE;
            if (sPokeblockPresentFlavors[1] == FLAVOR_DRY)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_INDIGO;
            if (sPokeblockPresentFlavors[1] == FLAVOR_SWEET)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_BROWN;
            if (sPokeblockPresentFlavors[1] == FLAVOR_BITTER)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_LITE_BLUE;
            if (sPokeblockPresentFlavors[1] == FLAVOR_SOUR)
                return (sPokeblockPresentFlavors[0] << 16) | PBLOCK_CLR_OLIVE;
        }
    }
    return PBLOCK_CLR_NONE;
}

static void Debug_SetMaxRPMStage(s16 value)
{
    sDebug_MaxRPMStage = value;
}

static s16 UNUSED Debug_GetMaxRPMStage(void)
{
    return sDebug_MaxRPMStage;
}

static void Debug_SetGameTimeStage(s16 value)
{
    sDebug_GameTimeStage = value;
}

static s16 UNUSED Debug_GetGameTimeStage(void)
{
    return sDebug_GameTimeStage;
}

static void CalculatePokeblock(struct BlenderBerry *berries, struct Pokeblock *pokeblock, u8 numPlayers, u8 *flavors, u16 maxRPM)
{
    s32 i;
    s32 j;
    s32 flavor;
    s32 remainder;
    s32 multiuseVar;
    u8 numNegatives;

    for (i = 0; i < FLAVOR_COUNT + 1; i++)
        sPokeblockFlavors[i] = 0;
    for (i = 0; i < numPlayers; i++)
    {
        for (j = 0; j < FLAVOR_COUNT + 1; j++)
            sPokeblockFlavors[j] += berries[i].flavors[j];
    }

    multiuseVar = sPokeblockFlavors[FLAVOR_SPICY];
    sPokeblockFlavors[FLAVOR_SPICY]  -= sPokeblockFlavors[FLAVOR_DRY];
    sPokeblockFlavors[FLAVOR_DRY]    -= sPokeblockFlavors[FLAVOR_SWEET];
    sPokeblockFlavors[FLAVOR_SWEET]  -= sPokeblockFlavors[FLAVOR_BITTER];
    sPokeblockFlavors[FLAVOR_BITTER] -= sPokeblockFlavors[FLAVOR_SOUR];
    sPokeblockFlavors[FLAVOR_SOUR]   -= multiuseVar;

    multiuseVar = 0;
    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        if (sPokeblockFlavors[i] < 0)
        {
            sPokeblockFlavors[i] = 0;
            multiuseVar++;
        }
    }
    numNegatives = multiuseVar;
    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        if (sPokeblockFlavors[i] > 0)
        {
            if (sPokeblockFlavors[i] < multiuseVar)
                sPokeblockFlavors[i] = 0;
            else
                sPokeblockFlavors[i] -= multiuseVar;
        }
    }

    for (i = 0; i < FLAVOR_COUNT; i++)
        sDebug_PokeblockFactorFlavors[i] = sPokeblockFlavors[i];

    multiuseVar = maxRPM / 333 + 100;
    sDebug_PokeblockFactorRPM = multiuseVar;

    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        flavor = sPokeblockFlavors[i];
        flavor = (flavor * multiuseVar) / 10;
        remainder = flavor % 10;
        flavor /= 10;
        if (remainder > 4)
            flavor++;
        sPokeblockFlavors[i] = flavor;
    }

    for (i = 0; i < FLAVOR_COUNT; i++)
        sDebug_PokeblockFactorFlavorsAfterRPM[i] = sPokeblockFlavors[i];

    pokeblock->color = CalculatePokeblockColor(berries, &sPokeblockFlavors[FLAVOR_SPICY], numPlayers, numNegatives);
    sPokeblockFlavors[FLAVOR_COUNT] = (sPokeblockFlavors[FLAVOR_COUNT] / numPlayers) - numPlayers;

    if (sPokeblockFlavors[FLAVOR_COUNT] < 0)
        sPokeblockFlavors[FLAVOR_COUNT] = 0;

    if (pokeblock->color == PBLOCK_CLR_BLACK)
    {
        multiuseVar = Random() % (int)ARRAY_COUNT(sBlackPokeblockFlavorFlags);
        for (i = 0; i < FLAVOR_COUNT; i++)
        {
            if ((sBlackPokeblockFlavorFlags[multiuseVar] >> i) & 1)
                sPokeblockFlavors[i] = 2;
            else
                sPokeblockFlavors[i] = 0;
        }
    }

    for (i = 0; i < FLAVOR_COUNT + 1; i++)
    {
        if (sPokeblockFlavors[i] > 255)
            sPokeblockFlavors[i] = 255;
    }

    pokeblock->spicy  = sPokeblockFlavors[FLAVOR_SPICY];
    pokeblock->dry    = sPokeblockFlavors[FLAVOR_DRY];
    pokeblock->sweet  = sPokeblockFlavors[FLAVOR_SWEET];
    pokeblock->bitter = sPokeblockFlavors[FLAVOR_BITTER];
    pokeblock->sour   = sPokeblockFlavors[FLAVOR_SOUR];
    pokeblock->feel   = sPokeblockFlavors[FLAVOR_COUNT];

    for (i = 0; i < FLAVOR_COUNT + 1; i++)
    {
        flavors[i] = sPokeblockFlavors[i];
    }
}

static void Debug_CalculatePokeblock(struct BlenderBerry *berries, struct Pokeblock *pokeblock, u8 numPlayers, u8 *flavors, u16 maxRPM)
{
    CalculatePokeblock(berries, pokeblock, numPlayers, flavors, maxRPM);
}

static void Debug_SetStageVars(void)
{
    u32 frames = (u16)(gBerryBlender->gameFrameTime);
    u16 maxRPM = gBerryBlender->maxRPM;
    s16 stage = 0;

    if (frames < 900)
        stage = 5;
    else if ((u16)(frames - 900) < 600)
        stage = 4;
    else if ((u16)(frames - 1500) < 600)
        stage = 3;
    else if ((u16)(frames - 2100) < 900)
        stage = 2;
    else if ((u16)(frames - 3300) < 300)
        stage = 1;

    Debug_SetGameTimeStage(stage);

    stage = 0;
    if (maxRPM <= 64)
    {
        if (maxRPM >= 50 && maxRPM < 100)
            stage = -1;
        else if (maxRPM >= 100 && maxRPM < 150)
            stage = -2;
        else if (maxRPM >= 150 && maxRPM < 200)
            stage = -3;
        else if (maxRPM >= 200 && maxRPM < 250)
            stage = -4;
        else if (maxRPM >= 250 && maxRPM < 300)
            stage = -5;
        else if (maxRPM >= 350 && maxRPM < 400)
            stage = -6;
        else if (maxRPM >= 400 && maxRPM < 450)
            stage = -7;
        else if (maxRPM >= 500 && maxRPM < 550)
            stage = -8;
        else if (maxRPM >= 550 && maxRPM < 600)
            stage = -9;
        else if (maxRPM >= 600)
            stage = -10;
    }

    Debug_SetMaxRPMStage(stage);
}

static void SetBlenderContinueMenuCursor(u8 yesNoAnswer)
{
    gBerryBlender->yesNoAnswer = yesNoAnswer;
    SetOutlineCursorPosition(24 * TILE_WIDTH, (9 + 2 * gBerryBlender->yesNoAnswer) * TILE_HEIGHT);
}

static void ShowBlenderContinueMenu(void)
{
    gBerryBlender->yesNoAnswer = 0;
    Menu_DrawStdWindowFrame(23, 8, 28, 13);
    CreateOutlineCursor(0, TAG_NONE, 12, RGB(31, 12, 11), 32);
    Menu_PrintText(gText_BerryBlenderYesNo, 24, 9);
    SetBlenderContinueMenuCursor(gBerryBlender->yesNoAnswer);
}

static void CB2_EndBlenderGame(void)
{
    u8 i;

    UpdateBlenderCenter();
    GetMultiplayerId(); // unused return value
    switch (gBerryBlender->gameEndState)
    {
    case 1:
        ClearLinkCallback();
        m4aMPlayTempoControl(&gMPlayInfo_BGM, 256);
        for (i = 0; i < gSpecialVar_0x8004; i++)
        {
            DestroyTask(gBerryBlender->opponentTaskIds[i]);
        }
        gBerryBlender->gameEndState++;
        break;
    case 2:
        gBerryBlender->speed -= 32;
        if (gBerryBlender->speed <= 0)
        {
            gBerryBlender->speed = 0;
            if (gReceivedRemoteLinkPlayers != 0)
                gBerryBlender->gameEndState++;
            else
                gBerryBlender->gameEndState = 5;
            gBerryBlender->mainState = 0;
            m4aMPlayStop(&gMPlayInfo_SE2);
        }
        UpdateHitPitch();
        break;
    case 3:
        if (GetMultiplayerId() != 0)
            gBerryBlender->gameEndState++;
        else if (IsLinkTaskFinished())
        {
            gBerryBlender->smallBlock.time = gBerryBlender->gameFrameTime;
            gBerryBlender->smallBlock.maxRPM = gBerryBlender->maxRPM;
            SendBlock(0, &gBerryBlender->smallBlock, sizeof(gBerryBlender->smallBlock) + 32);
            gBerryBlender->gameEndState++;
        }
        break;
    case 4:
        if (GetBlockReceivedStatus())
        {
            struct TimeAndRPM *receivedBlock = (struct TimeAndRPM *)(&gBlockRecvBuffer[0][0]);
            gBerryBlender->maxRPM = receivedBlock->maxRPM;
            gBerryBlender->gameFrameTime = receivedBlock->time;
            gBerryBlender->gameEndState++;
            ResetBlockReceivedFlags();
        }
        break;
    case 5:
        if (PrintBlendingRanking())
            gBerryBlender->gameEndState++;
        break;
    case 6:
        if (PrintBlendingResults())
        {
            if (gInGameOpponentsNo == 0)
                IncrementGameStat(GAME_STAT_POKEBLOCKS_WITH_FRIENDS);
            else
                IncrementGameStat(GAME_STAT_POKEBLOCKS);
            gBerryBlender->gameEndState++;
        }
        break;
    case 7:
        gBerryBlender->gameEndState++;
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        MenuPrintMessage(sText_WouldLikeToBlendAnotherBerry, 1, 15);
        break;
    case 8:
        if (Menu_UpdateWindowText())
            gBerryBlender->gameEndState++;
        break;
    case 9:
        gBerryBlender->yesNoAnswer = 0;
        ShowBlenderContinueMenu();
        gBerryBlender->gameEndState++;
        break;
    case 10:
        if (JOY_NEW(DPAD_UP))
        {
            if (gBerryBlender->yesNoAnswer != 0)
                PlaySE(SE_SELECT);
            SetBlenderContinueMenuCursor(0);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            if (gBerryBlender->yesNoAnswer != 1)
                PlaySE(SE_SELECT);
            SetBlenderContinueMenuCursor(1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBerryBlender->gameEndState++;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBerryBlender->gameEndState++;
            SetBlenderContinueMenuCursor(1);
        }
        break;
    case 11:
        gSendCmd[BLENDER_COMM_INPUT_STATE] = LINKCMD_SEND_PACKET;
        if (gBerryBlender->yesNoAnswer == 0)
        {
            if (IsBagPocketNonEmpty(POCKET_BERRIES) == FALSE) // is empty
            {
                gBerryBlender->playAgainState = CANT_PLAY_NO_BERRIES;
                gSendCmd[BLENDER_COMM_RESP] = LINKCMD_BLENDER_NO_BERRIES;
            }
            else if (GetFirstFreePokeblockSlot() == -1)
            {
                gBerryBlender->playAgainState = CANT_PLAY_NO_PKBLCK_SPACE;
                gSendCmd[BLENDER_COMM_RESP] = LINKCMD_BLENDER_NO_PBLOCK_SPACE;
            }
            else
            {
                gBerryBlender->playAgainState = PLAY_AGAIN_YES;
                gSendCmd[BLENDER_COMM_RESP] = LINKCMD_BLENDER_PLAY_AGAIN;
            }
            gBerryBlender->gameEndState++;
        }
        else
        {
            gBerryBlender->playAgainState = PLAY_AGAIN_NO;
            gSendCmd[BLENDER_COMM_RESP] = LINKCMD_CONT_BLOCK;
            gBerryBlender->gameEndState++;
        }
        break;
    case 12:
        if (gInGameOpponentsNo)
        {
            SetMainCallback2(CB2_CheckPlayAgainLocal);
            gBerryBlender->gameEndState = 0;
            gBerryBlender->mainState = 0;
        }
        else
        {
            MenuPrintMessage(gText_BerryBlenderLinkStandby, 1, 15);
            gBerryBlender->gameEndState++;
        }
        break;
    case 13:
        if (Menu_UpdateWindowText())
        {
            SetMainCallback2(CB2_CheckPlayAgainLink);
            gBerryBlender->gameEndState = 0;
            gBerryBlender->mainState = 0;
        }
        break;
    }

    RestoreBgCoords();
    UpdateRPM(gBerryBlender->speed);
    ProcessLinkPlayerCmds();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static bool8 LinkPlayAgainHandleSaving(void)
{
    switch (gBerryBlender->linkPlayAgainState)
    {
    case 0:
        SetLinkStandbyCallback();
        gBerryBlender->linkPlayAgainState = 1;
        gBerryBlender->framesToWait = 0;
        break;
    case 1:
        if (IsLinkTaskFinished())
        {
            gBerryBlender->linkPlayAgainState++;
            gSoftResetDisabled = TRUE;
        }
        break;
    case 2:
        WriteSaveBlock2();
        gBerryBlender->linkPlayAgainState++;
        gBerryBlender->framesToWait = 0;
        break;
    case 3:
        if (++gBerryBlender->framesToWait == 10)
        {
            SetLinkStandbyCallback();
            gBerryBlender->linkPlayAgainState++;
        }
        break;
    case 4:
        if (IsLinkTaskFinished())
        {
            if (WriteSaveBlock1Sector())
                gBerryBlender->linkPlayAgainState = 5;
            else
            {
                gBerryBlender->framesToWait = 0;
                gBerryBlender->linkPlayAgainState = 3;
            }
        }
        break;
    case 5:
        gBerryBlender->linkPlayAgainState++;
        gBerryBlender->framesToWait = 0;
        break;
    case 6:
        if (++gBerryBlender->framesToWait > 5)
        {
            gSoftResetDisabled = FALSE;
            return TRUE;
        }
        break;
    }

    return FALSE;
}

static void CB2_CheckPlayAgainLink(void)
{
    switch (gBerryBlender->gameEndState)
    {
    case 0:
        if (gBerryBlender->playerContinueResponses[0] == LINKCMD_SEND_LINK_TYPE)
            gBerryBlender->gameEndState = 5;
        else if (gBerryBlender->playerContinueResponses[0] == LINKCMD_BLENDER_STOP)
        {
            if (gBerryBlender->canceledPlayerCmd == LINKCMD_BLENDER_NO_BERRIES)
                gBerryBlender->gameEndState = 2;
            else if (gBerryBlender->canceledPlayerCmd == LINKCMD_BLENDER_NO_PBLOCK_SPACE)
                gBerryBlender->gameEndState = 1;
            else
                gBerryBlender->gameEndState = 5;
        }
        break;
    case 1:
        gBerryBlender->gameEndState = 3;
        DestroyMenuCursor();
        Menu_EraseWindowRect(23, 8, 28, 13);
#if ENGLISH
        StringCopy(gStringVar4, gLinkPlayers[gBerryBlender->canceledPlayerId].name);
        StringAppend(gStringVar4, sText_ApostropheSPokeblockCaseIsFull);
#else
        StringCopy(gStringVar4, sText_ApostropheSPokeblockCaseIsFull);
        LocalizedStringReplaceNamePlaceholder(gStringVar4, gLinkPlayers[gBerryBlender->canceledPlayerId].name);
#endif
        MenuPrintMessage(gStringVar4, 1, 15);
        break;
    case 2:
        gBerryBlender->gameEndState++;
        DestroyMenuCursor();
        Menu_EraseWindowRect(23, 8, 28, 13);
#if ENGLISH
        StringCopy(gStringVar4, gLinkPlayers[gBerryBlender->canceledPlayerId].name);
        StringAppend(gStringVar4, sText_HasNoBerriesToPut);
#else
        StringCopy(gStringVar4, sText_HasNoBerriesToPut);
        LocalizedStringReplaceNamePlaceholder(gStringVar4, gLinkPlayers[gBerryBlender->canceledPlayerId].name);
#endif
        MenuPrintMessage(gStringVar4, 1, 15);
        break;
    case 3:
        if (Menu_UpdateWindowText())
        {
            gBerryBlender->framesToWait = 0;
            gBerryBlender->gameEndState++;
        }
        break;
    case 4:
        if (++gBerryBlender->framesToWait > 60)
            gBerryBlender->gameEndState = 5;
        break;
    case 5:
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        Menu_PrintText(gText_SavingDontTurnOff2, 2, 15);
        SetLinkStandbyCallback();
        gBerryBlender->gameEndState++;
        break;
    case 6:
        if (IsLinkTaskFinished())
        {
            gBerryBlender->framesToWait = 0;
            gBerryBlender->gameEndState++;
            gBerryBlender->linkPlayAgainState = 0;
        }
        break;
    case 7:
        if (LinkPlayAgainHandleSaving())
        {
            PlaySE(SE_SAVE);
            gBerryBlender->gameEndState++;
        }
        break;
    case 8:
        gBerryBlender->gameEndState++;
        SetLinkStandbyCallback();
        break;
    case 9:
        if (IsLinkTaskFinished())
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
            gBerryBlender->gameEndState++;
        }
        break;
    case 10:
        if (!gPaletteFade.active)
        {
            if (gBerryBlender->playerContinueResponses[0] == LINKCMD_SEND_LINK_TYPE)
                SetMainCallback2(DoBerryBlending);
            else
            {
                gBerryBlender->framesToWait = 0;
                gBerryBlender->gameEndState++;
            }
        }
        break;
    case 11:
        if (++gBerryBlender->framesToWait > 30)
        {
            SetCloseLinkCallback();
            gBerryBlender->gameEndState++;
        }
        break;
    case 12:
        if (gReceivedRemoteLinkPlayers == 0)
            SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        break;
    }

    ProcessLinkPlayerCmds();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_CheckPlayAgainLocal(void)
{
    switch (gBerryBlender->gameEndState)
    {
    case 0:
        if (gBerryBlender->playAgainState < CANT_PLAY_NO_BERRIES)
            gBerryBlender->gameEndState = 9;
        if (gBerryBlender->playAgainState == CANT_PLAY_NO_BERRIES)
            gBerryBlender->gameEndState = 2;
        if (gBerryBlender->playAgainState == CANT_PLAY_NO_PKBLCK_SPACE)
            gBerryBlender->gameEndState =1;
        break;
    case 1:
        gBerryBlender->gameEndState = 3;
        DestroyMenuCursor();
        Menu_EraseWindowRect(23, 8, 28, 13);
        MenuPrintMessage(sText_YourPokeblockCaseIsFull, 1, 15);
        break;
    case 2:
        gBerryBlender->gameEndState++;
        DestroyMenuCursor();
        Menu_EraseWindowRect(23, 8, 28, 13);
        MenuPrintMessage(sText_RunOutOfBerriesForBlending, 1, 15);
        break;
    case 3:
        if (Menu_UpdateWindowText())
            gBerryBlender->gameEndState = 9;
        break;
    case 9:
        BeginFastPaletteFade(3);
        gBerryBlender->gameEndState++;
        break;
    case 10:
        if (!gPaletteFade.active)
        {
            if (gBerryBlender->playAgainState == PLAY_AGAIN_YES)
                SetMainCallback2(DoBerryBlending);
            else
                SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
        }
        break;
    }

    ProcessLinkPlayerCmds();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void ProcessLinkPlayerCmds(void)
{
    if (gReceivedRemoteLinkPlayers)
    {
        if (gRecvCmds[BLENDER_COMM_INPUT_STATE][0] == LINKCMD_SEND_PACKET)
        {
            if (gRecvCmds[BLENDER_COMM_RESP][0] == LINKCMD_BLENDER_STOP)
            {
                switch (gRecvCmds[BLENDER_COMM_STOP_TYPE][0])
                {
                case LINKCMD_CONT_BLOCK:
                    gBerryBlender->canceledPlayerCmd = LINKCMD_CONT_BLOCK;
                    gBerryBlender->canceledPlayerId = gRecvCmds[BLENDER_COMM_PLAYER_ID][0];
                    break;
                case LINKCMD_BLENDER_NO_BERRIES:
                    gBerryBlender->canceledPlayerCmd = LINKCMD_BLENDER_NO_BERRIES;
                    gBerryBlender->canceledPlayerId = gRecvCmds[BLENDER_COMM_PLAYER_ID][0];
                    break;
                case LINKCMD_BLENDER_NO_PBLOCK_SPACE:
                    gBerryBlender->canceledPlayerCmd = LINKCMD_BLENDER_NO_PBLOCK_SPACE;
                    gBerryBlender->canceledPlayerId = gRecvCmds[BLENDER_COMM_PLAYER_ID][0];
                    break;
                }
                gBerryBlender->playerContinueResponses[0] = LINKCMD_BLENDER_STOP;
            }
            else if (gRecvCmds[BLENDER_COMM_RESP][0] == LINKCMD_SEND_LINK_TYPE)
                gBerryBlender->playerContinueResponses[0] = LINKCMD_SEND_LINK_TYPE;
        }
        if (GetMultiplayerId() == 0 && gBerryBlender->playerContinueResponses[0] != LINKCMD_BLENDER_STOP && gBerryBlender->playerContinueResponses[0] != LINKCMD_SEND_LINK_TYPE)
        {
            u8 i;
            for (i = 0; i < GetLinkPlayerCount(); i++)
            {
                if (gRecvCmds[BLENDER_COMM_INPUT_STATE][i] == LINKCMD_SEND_PACKET)
                {
                    switch (gRecvCmds[BLENDER_COMM_RESP][i])
                    {
                    case LINKCMD_CONT_BLOCK:
                        gBerryBlender->playerContinueResponses[i] = LINKCMD_CONT_BLOCK;
                        break;
                    case LINKCMD_BLENDER_PLAY_AGAIN:
                        gBerryBlender->playerContinueResponses[i] = LINKCMD_BLENDER_PLAY_AGAIN;
                        break;
                    case LINKCMD_BLENDER_NO_BERRIES:
                        gBerryBlender->playerContinueResponses[i] = LINKCMD_BLENDER_NO_BERRIES;
                        break;
                    case LINKCMD_BLENDER_NO_PBLOCK_SPACE:
                        gBerryBlender->playerContinueResponses[i] = LINKCMD_BLENDER_NO_PBLOCK_SPACE;
                        break;
                    }
                }
            }
            for (i = 0; i < GetLinkPlayerCount(); i++)
            {
                if (gBerryBlender->playerContinueResponses[i] == 0)
                    break;
            }
            if (i == GetLinkPlayerCount())
            {
                for (i = 0; i < GetLinkPlayerCount(); i++)
                {
                    if (gBerryBlender->playerContinueResponses[i] != LINKCMD_BLENDER_PLAY_AGAIN)
                        break;
                }
                gSendCmd[BLENDER_COMM_INPUT_STATE] = LINKCMD_SEND_PACKET;
                if (i == GetLinkPlayerCount())
                    gSendCmd[BLENDER_COMM_RESP] = LINKCMD_SEND_LINK_TYPE;
                else
                {
                    gSendCmd[BLENDER_COMM_RESP] = LINKCMD_BLENDER_STOP;
                    gSendCmd[BLENDER_COMM_STOP_TYPE] = gBerryBlender->playerContinueResponses[i];
                    gSendCmd[BLENDER_COMM_PLAYER_ID] = i;
                }
            }
        }
    }
}

static void DrawBlenderCenter(struct BgAffineDstData *dest)
{
    struct BgAffineSrcData affineSrc;

    affineSrc.texX = (DISPLAY_WIDTH / 2) << 8;
    affineSrc.texY = (DISPLAY_HEIGHT / 2) << 8;
    affineSrc.scrX = DISPLAY_WIDTH / 2 - gBerryBlender->bg_X;
    affineSrc.scrY = DISPLAY_HEIGHT / 2 - gBerryBlender->bg_Y;
    affineSrc.sx = gBerryBlender->centerScale;
    affineSrc.sy = gBerryBlender->centerScale;
    affineSrc.alpha = gBerryBlender->arrowPos;
    BgAffineSet(&affineSrc, dest, 1);
}

static void UpdateBlenderCenter(void)
{
    gBerryBlender->prevArrowPos = gBerryBlender->arrowPos;
    gBerryBlender->arrowPos += gBerryBlender->speed;
    DrawBlenderCenter(&gBerryBlender->bgAffineDst);
}

static void ApplyBlenderCenterAffine(void)
{
    REG_BG2PA = gBerryBlender->bgAffineDst.pa;
    REG_BG2PB = gBerryBlender->bgAffineDst.pb;
    REG_BG2PC = gBerryBlender->bgAffineDst.pc;
    REG_BG2PD = gBerryBlender->bgAffineDst.pd;
    REG_BG2X = gBerryBlender->bgAffineDst.dx;
    REG_BG2Y = gBerryBlender->bgAffineDst.dy;
}

static void SetBgPos(void)
{
    REG_BG1HOFS = gBerryBlender->bg_X;
    REG_BG1VOFS = gBerryBlender->bg_Y;
    REG_BG0HOFS = gBerryBlender->bg_X;
    REG_BG0VOFS = gBerryBlender->bg_Y;
}

static void SpriteCB_Particle(struct Sprite *sprite)
{
    sprite->data[2] += sprite->data[0];
    sprite->data[3] += sprite->data[1];
    sprite->x2 = sprite->data[2] / 8;
    sprite->y2 = sprite->data[3] / 8;

    if (sprite->animEnded)
        DestroySprite(sprite);
}

static void CreateParticleSprites(void)
{
    s32 limit = (Random() % 2) + 1;
    s32 i;

    for (i = 0; i < limit; i++)
    {
        u16 rand;
        s32 x, y;
        u8 spriteId;

        rand = gBerryBlender->arrowPos + (Random() % 20);

        x = gSineTable[(rand & 0xFF) + 64] / 4;
        y = gSineTable[(rand & 0xFF)] / 4;

        spriteId = CreateSprite(&sSpriteTemplate_Particles, x + 120, y + 80, 1);
        gSprites[spriteId].data[0] = 16 - (Random() % 32);
        gSprites[spriteId].data[1] = 16 - (Random() % 32);

        gSprites[spriteId].callback = SpriteCB_Particle;
    }
}

static void SpriteCB_ScoreSymbol(struct Sprite *sprite)
{
    sprite->data[0]++;
    sprite->y2 = -(sprite->data[0] / 3);

    if (sprite->animEnded)
        DestroySprite(sprite);
}

static void SpriteCB_ScoreSymbolBest(struct Sprite *sprite)
{
    sprite->data[0]++;
    sprite->y2 = -(sprite->data[0] * 2);

    if (sprite->y2 < -12)
        sprite->y2 = -12;
    if (sprite->animEnded)
        DestroySprite(sprite);
}

void SetPlayerBerryData(u8 playerId, u16 itemId)
{
    gBerryBlender->chosenItemId[playerId] = itemId;
    ConvertItemToBlenderBerry(&gBerryBlender->blendedBerries[playerId], itemId);
}

void Task_WaitForBlenderLinkPlayers(u8 taskID)
{
    struct Task* task = &gTasks[taskID];
    if (gReceivedRemoteLinkPlayers)
    {
        s32 i;
        if (GetMultiplayerId() == 0)
        {
            if (++task->data[0] > 120)
                task->data[0] = 0;
            if (task->data[0] == 100)
            {
                Text_EraseWindowRect(&gBerryBlender->menuWindow, 0, 0, 16, 20);
                Menu_DrawStdWindowFrame(4, 4, 10, 12);
                for (i = 0; i < BLENDER_MAX_PLAYERS - 1; i++)
                {
                    if (gLinkPlayers[i + 1].trainerId != 0)
                        Menu_PrintText(sBlenderLinkPlayerCountTexts[i], 5, (2 * i) + 5);
                    Menu_DrawStdWindowFrame(0, 13, 29, 19);
                    Menu_PrintText(sText_PressAToStart, 1, 15);
                }
            }
            if (JOY_NEW(A_BUTTON))
            {
                // In slot 0, this command starts sending key input instead of reporting a full Pokéblock Case.
                SendBerryBlenderNoSpaceForPokeblocks();
                DestroyTask(taskID);
            }
        }
        else
        {
            if (task->data[0] == 10)
                Menu_PrintText(sText_PleaseWaitAWhile, 3, 10);
            if (++task->data[0] > 120)
                task->data[0] = 0;
            if (gLinkDummy2 > 4 && gReceivedRemoteLinkPlayers == 1)
                DestroyTask(taskID);
        }
    }
}

#define sState  data[0]
#define sYPos   data[1]
#define sDelay  data[2]
#define sAnimId data[3]

static void SpriteCB_CountdownNumber(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
        sprite->sYPos += 8;
        if (sprite->sYPos > DISPLAY_HEIGHT / 2 + 8)
        {
            sprite->sYPos = DISPLAY_HEIGHT / 2 + 8;
            sprite->sState++;
            PlaySE(SE_BALL_BOUNCE_1);
        }
        break;
    case 1:
        sprite->sDelay += 1;
        if (sprite->sDelay > 20)
        {
            sprite->sState++;
            sprite->sDelay = 0;
        }
        break;
    case 2:
        sprite->sYPos += 4;
        if (sprite->sYPos > DISPLAY_HEIGHT + 16)
        {
            if (++sprite->sAnimId == 3)
            {
                DestroySprite(sprite);
                CreateSprite(&sSpriteTemplate_Start, 120, -20, 2);
            }
            else
            {
                sprite->sState = 0;
                sprite->sYPos = -16;
                StartSpriteAnim(sprite, sprite->sAnimId);
            }
        }
        break;
    }

    sprite->y2 = sprite->sYPos;
}

#undef sState
#undef sYPos
#undef sDelay
#undef sAnimId

static void SpriteCB_Start(struct Sprite *sprite)
{
    switch (sprite->data[0])
    {
    case 0:
        sprite->data[1] += 8;
        if (sprite->data[1] > 92)
        {
            sprite->data[1] = 92;
            sprite->data[0]++;
            PlaySE(SE_PIN);
        }
        break;
    case 1:
        sprite->data[2] += 1;
        if (sprite->data[2] > 20)
            sprite->data[0]++;
        break;
    case 2:
        sprite->data[1] += 4;
        if (sprite->data[1] > DISPLAY_HEIGHT + 16)
        {
            gBerryBlender->mainState++;
            DestroySprite(sprite);
        }
        break;
    }

    sprite->y2 = sprite->data[1];
}

static void TryUpdateProgressBar(u16 current, u16 limit)
{
    if (gBerryBlender->maxProgressBarValue < current)
    {
        gBerryBlender->maxProgressBarValue += 2;
        UpdateProgressBar(gBerryBlender->maxProgressBarValue, limit);
    }
}

static void UpdateProgressBar(u16 value, u16 limit)
{
    s32 amountFilled, maxFilledSegment, subSegmentsFilled, i;
    u16 *vram;

    vram = (u16*)BG_SCREEN_ADDR(12);
    amountFilled = (value * 64) / limit;
    maxFilledSegment = amountFilled / 8;
    for (i = 0; i < maxFilledSegment; i++)
    {
        vram[11 + i] = PROGRESS_BAR_FILLED_TOP;
        vram[43 + i] = PROGRESS_BAR_FILLED_BOTTOM;
    }
    subSegmentsFilled = amountFilled % 8;
    if (subSegmentsFilled != 0)
    {
        vram[11 + i] = subSegmentsFilled + PROGRESS_BAR_EMPTY_TOP;
        vram[43 + i] = subSegmentsFilled + PROGRESS_BAR_EMPTY_BOTTOM;
        i++;
    }
    for (; i < 8; i++)
    {
        vram[11 + i] = PROGRESS_BAR_EMPTY_TOP;
        vram[43 + i] = PROGRESS_BAR_EMPTY_BOTTOM;
    }
}

static u32 ArrowSpeedToRPM(u16 speed)
{
    return 60 * 60 * 100 * speed / MAX_ARROW_POS;
}

static void UpdateRPM(u16 speed)
{
    u8 i;
    u8 digits[5];

    u32 currentRPM = ArrowSpeedToRPM(speed);
    if (gBerryBlender->maxRPM < currentRPM)
        gBerryBlender->maxRPM = currentRPM;
    for (i = 0; i < 5; i++)
    {
        digits[i] = currentRPM % 10;
        currentRPM /= 10;
    }
    *((u16*)(BG_SCREEN_ADDR(12) + 0x458)) = digits[4] + RPM_DIGIT;
    *((u16*)(BG_SCREEN_ADDR(12) + 0x45A)) = digits[3] + RPM_DIGIT;
    *((u16*)(BG_SCREEN_ADDR(12) + 0x45C)) = digits[2] + RPM_DIGIT;
    *((u16*)(BG_SCREEN_ADDR(12) + 0x460)) = digits[1] + RPM_DIGIT;
    *((u16*)(BG_SCREEN_ADDR(12) + 0x462)) = digits[0] + RPM_DIGIT;
}

static void ShakeBgCoordForHit(s16 *coord, u16 speed)
{
    if (*coord == 0)
        *coord = (Random() % speed) - (speed / 2);
}

static void RestoreBgCoord(s16 *coord)
{
    if (*coord < 0)
        (*coord)++;
    if (*coord > 0)
        (*coord)--;
}

static void RestoreBgCoords(void)
{
    RestoreBgCoord(&gBerryBlender->bg_X);
    RestoreBgCoord(&gBerryBlender->bg_Y);
}

static void BlenderLandShakeBgCoord(s16 *coord, u16 timer)
{
    s32 strength;

    if (timer < 10)
        strength = 16;
    else
        strength = 8;

    if (*coord == 0)
    {
        *coord = (Random() % strength) - (strength / 2);
    }
    else
    {
        if (*coord < 0)
            (*coord)++;
        if (*coord > 0)
            (*coord)--;
    }
}

static bool8 UpdateBlenderLandScreenShake(void)
{
    if (gBerryBlender->framesToWait == 0)
    {
        gBerryBlender->bg_X = 0;
        gBerryBlender->bg_Y = 0;
    }
    gBerryBlender->framesToWait++;
    BlenderLandShakeBgCoord(&gBerryBlender->bg_X, gBerryBlender->framesToWait);
    BlenderLandShakeBgCoord(&gBerryBlender->bg_Y, gBerryBlender->framesToWait);
    if (gBerryBlender->framesToWait == 20)
    {
        gBerryBlender->bg_X = 0;
        gBerryBlender->bg_Y = 0;
        return TRUE;
    }
    else
        return FALSE;
}

static void SpriteCB_PlayerArrow(struct Sprite *sprite)
{
   sprite->x2 = -(gBerryBlender->bg_X);
   sprite->y2 = -(gBerryBlender->bg_Y);
}

static void TryUpdateBerryBlenderRecord(void)
{
    if (gSaveBlock1.berryBlenderRecords[gBerryBlender->numPlayers - 2] < gBerryBlender->maxRPM)
        gSaveBlock1.berryBlenderRecords[gBerryBlender->numPlayers - 2] = gBerryBlender->maxRPM;
}

static bool8 PrintBlendingResults(void)
{
    u16 i;

    struct Pokeblock pokeblock;
    u8 flavors[FLAVOR_COUNT + 1];
    u8 text[2][10];
    u16 UNUSED berryIds[BLENDER_MAX_PLAYERS];

    switch (gBerryBlender->mainState)
    {
    case 0:
        gBerryBlender->mainState++;
        gBerryBlender->framesToWait = 17;
        break;
    case 1:
        gBerryBlender->framesToWait -= 10;
        if (gBerryBlender->framesToWait < 0)
        {
            gBerryBlender->framesToWait = 0;
            gBerryBlender->mainState++;
        }
        break;
    case 2:
        if (++gBerryBlender->framesToWait > 20)
        {
            for (i = 0; i < NUM_SCORE_TYPES; i++)
                DestroySprite(&gSprites[gBerryBlender->scoreIconIds[i]]);
            gBerryBlender->framesToWait = 0;
            gBerryBlender->mainState++;
        }
        break;
    case 3:
        {
            u8 *txtPtr;
            u16 secondsPassed, minutes, seconds;

            Menu_DrawStdWindowFrame(4, 2, 25, 17);
            MenuPrint_Centered(sText_BlendingResults, 5, 3, 160);
            for (i = 0; i < gBerryBlender->numPlayers; i++)
            {
                u8 place = gBerryBlender->playerPlaces[i];
                txtPtr = text[0];

                StringCopy(txtPtr, gBerryBlender->blendedBerries[place].name);
                ConvertInternationalString(txtPtr, gLinkPlayers[place].language);
#if ENGLISH
                StringAppend(txtPtr, sText_SpaceBerry);
#else
                LocalizedStringFormatName(txtPtr, sText_SpaceBerry);
#endif
                txtPtr = gBerryBlender->stringVar;
                txtPtr = ConvertIntToDecimalStringSimple(txtPtr, i + 1);
                txtPtr[0] = CHAR_SPACE;
                txtPtr[1] = CHAR_PERIOD;
                txtPtr[2] = CHAR_SPACE;
                txtPtr += 3;
                txtPtr = AlignStringInMenuWindow(txtPtr, gLinkPlayers[place].name, 88, 0);
                AlignStringInMenuWindow(txtPtr, text[0], 157, 0);
                Menu_PrintText(gBerryBlender->stringVar, 5, sResultsPlayerNameStartY[gBerryBlender->numPlayers] + (i * sResultsPlayerNameSpacingY[gBerryBlender->numPlayers]));
            }
            ConvertIntToDecimalStringN(text[0], gBerryBlender->maxRPM % 100, STR_CONV_MODE_LEADING_ZEROS, 2);
            txtPtr = gBerryBlender->stringVar;
            txtPtr = StringCopy(txtPtr, sText_MaximumSpeed);
            txtPtr = AlignInt1InMenuWindow(txtPtr, gBerryBlender->maxRPM / 100, 121, 1);

#if ENGLISH
            txtPtr[0] = CHAR_SPACE;
            txtPtr[1] = CHAR_PERIOD;
            txtPtr[2] = CHAR_SPACE;
            txtPtr += 3;
            txtPtr = AlignStringInMenuWindow(txtPtr, text[0], 142, 1);
#else
            *txtPtr++ = CHAR_COMMA;
            txtPtr = AlignStringInMenuWindow(txtPtr, text[0], 136, 1);
#endif
            StringCopy(txtPtr, sText_RPM);
            Menu_PrintText(gBerryBlender->stringVar, 5, 13);

            secondsPassed = gBerryBlender->gameFrameTime / 60;
            seconds = secondsPassed % 60;
            minutes = secondsPassed / 60;
            ConvertIntToDecimalStringN(text[0], minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
            ConvertIntToDecimalStringN(text[1], seconds, STR_CONV_MODE_LEADING_ZEROS, 2);
            txtPtr = gBerryBlender->stringVar;
            txtPtr = StringCopy(txtPtr, sText_Time);

#if ENGLISH
            txtPtr = AlignStringInMenuWindow(txtPtr, text[0], 102, 1);
#else
            txtPtr = AlignStringInMenuWindow(txtPtr, text[0], 99, 1);
#endif
            txtPtr = StringAppend(txtPtr, sText_Min);

            txtPtr = AlignStringInMenuWindow(txtPtr, text[1], 136, 1);
            StringCopy(txtPtr, sText_Sec);

            Menu_PrintText(gBerryBlender->stringVar, 5, 15);

            gBerryBlender->framesToWait = 0;
            gBerryBlender->mainState++;
        }
        break;
    case 4:
        if (JOY_NEW(A_BUTTON))
            gBerryBlender->mainState++;
        break;
    case 5:
        Menu_EraseScreen();
        Menu_DrawStdWindowFrame(0, 14, 29, 19);
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (gBerryBlender->chosenItemId[i] != ITEM_NONE)
                berryIds[i] = gBerryBlender->chosenItemId[i] - FIRST_BERRY_INDEX;
        }

        Debug_SetStageVars();
        CalculatePokeblock(gBerryBlender->blendedBerries, &pokeblock, gBerryBlender->numPlayers, flavors, gBerryBlender->maxRPM);
        PrintMadePokeblockString(&pokeblock, gBerryBlender->stringVar);
        CreateTask(Task_PlayPokeblockFanfare, 6);
#if DEBUG
        ConvertIntToHexStringN(text[0], GetBerryBlenderKeySendAttempts(), STR_CONV_MODE_LEFT_ALIGN, 4);
        StringAppend(text[0], sText_NewParagraph);
        StringAppend(gBerryBlender->stringVar, text[0]);
#endif
        MenuPrintMessage(gBerryBlender->stringVar, 1, 15);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        AddPokeblock(&pokeblock);
        gBerryBlender->mainState++;
        break;
    case 6:
        if (Menu_UpdateWindowText())
        {
            TryUpdateBerryBlenderRecord();
            return TRUE;
        }
        break;
    }

    return FALSE;
}

static void PrintMadePokeblockString(struct Pokeblock *pokeblock, u8 *dst)
{
    u8 text[12];
    u8 flavorLvl, feel;

    dst[0] = EOS;
    StringCopy(dst, gPokeblockNames[pokeblock->color]);
#if ENGLISH
    StringAppend(dst, sText_WasMade);
#else
    LocalizedStringFormatName(dst, sText_WasMade);
#endif
    StringAppend(dst, sText_NewLine);

    flavorLvl = GetHighestPokeblocksFlavorLevel(pokeblock);
    feel = GetPokeblocksFeel(pokeblock);

    StringAppend(dst, sText_TheLevelIs);
    ConvertIntToDecimalStringN(text, flavorLvl, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(dst, text);

    StringAppend(dst, sText_TheFeelIs);
    ConvertIntToDecimalStringN(text, feel, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(dst, text);

    StringAppend(dst, sText_Dot2);
    StringAppend(dst, sText_NewParagraph);
}

static void SortBasedOnPoints(u8 *places, u8 playersNum, u32 *scores)
{
    s32 i, j;

    for (i = 0; i < playersNum; i++)
    {
        for (j = 0; j < playersNum; j++)
        {
            if (scores[places[i]] > scores[places[j]])
            {
                u8 temp;
                SWAP(places[i], places[j], temp);
            }
        }
    }
}

static void SortScores(void)
{
    u8 i;
    u8 places[BLENDER_MAX_PLAYERS];
    u32 points[BLENDER_MAX_PLAYERS];

    for (i = 0; i < gBerryBlender->numPlayers; i++)
        places[i] = i;
    for (i = 0; i < gBerryBlender->numPlayers; i++)
    {
        points[i] = 1000000 * gBerryBlender->scores[i][SCORE_BEST];
        points[i] += 1000 * gBerryBlender->scores[i][SCORE_GOOD];
        points[i] += 1000 - gBerryBlender->scores[i][SCORE_MISS];
    }
    SortBasedOnPoints(places, gBerryBlender->numPlayers, points);
    for (i = 0; i < gBerryBlender->numPlayers; i++)
        gBerryBlender->playerPlaces[i] = places[i];
}

static bool8 PrintBlendingRanking(void)
{
    u16 i;
    switch (gBerryBlender->mainState)
    {
    case 0:
        gBerryBlender->mainState++;
        gBerryBlender->framesToWait = 255;
        break;
    case 1:
        gBerryBlender->framesToWait -= 10;
        if (gBerryBlender->framesToWait < 0)
        {
            gBerryBlender->framesToWait = 0;
            gBerryBlender->mainState++;
        }
        break;
    case 2:
        if (++gBerryBlender->framesToWait > 20)
        {
            gBerryBlender->framesToWait = 0;
            gBerryBlender->mainState++;
        }
        break;
    case 3:
        Menu_DrawStdWindowFrame(4, 2, 25, 17);
        MenuPrint_Centered(sText_Ranking, 5, 3, 160);

        gBerryBlender->scoreIconIds[SCORE_BEST] = CreateSprite(&sSpriteTemplate_ScoreSymbols, 140, 52, 0);
        gSprites[gBerryBlender->scoreIconIds[SCORE_BEST]].callback = SpriteCallbackDummy;
        StartSpriteAnim(&gSprites[gBerryBlender->scoreIconIds[SCORE_BEST]], SCOREANIM_BEST_STATIC);

        gBerryBlender->scoreIconIds[SCORE_GOOD] = CreateSprite(&sSpriteTemplate_ScoreSymbols, 164, 52, 0);
        gSprites[gBerryBlender->scoreIconIds[SCORE_GOOD]].callback = SpriteCallbackDummy;

        gBerryBlender->scoreIconIds[SCORE_MISS] = CreateSprite(&sSpriteTemplate_ScoreSymbols, 188, 52, 0);
        gSprites[gBerryBlender->scoreIconIds[SCORE_MISS]].callback = SpriteCallbackDummy;
        StartSpriteAnim(&gSprites[gBerryBlender->scoreIconIds[SCORE_MISS]], SCOREANIM_MISS);

        SortScores();

        for (i = 0; i < gBerryBlender->numPlayers; i++)
        {
            u8 place = gBerryBlender->playerPlaces[i];
            u8 *txtPtr = gBerryBlender->stringVar;

            txtPtr[0] = EXT_CTRL_CODE_BEGIN;
            txtPtr[1] = EXT_CTRL_CODE_CLEAR_TO;
            txtPtr[2] = 4;
            txtPtr += 3;

            txtPtr = ConvertIntToDecimalStringSimple(txtPtr, i + 1);

            txtPtr[0] = CHAR_SPACE;
            txtPtr[1] = CHAR_PERIOD;
            txtPtr[2] = CHAR_SPACE;
            txtPtr += 3;

            txtPtr = StringCopy(txtPtr, gLinkPlayers[place].name);

            txtPtr = AlignInt1InMenuWindow(txtPtr, gBerryBlender->scores[place][SCORE_BEST], 108, 1);
            txtPtr = AlignInt1InMenuWindow(txtPtr, gBerryBlender->scores[place][SCORE_GOOD], 132, 1);
            txtPtr = AlignInt1InMenuWindow(txtPtr, gBerryBlender->scores[place][SCORE_MISS], 156, 1);

            Menu_PrintText(gBerryBlender->stringVar, 5, i * sRankingPlayerNameSpacingY[gBerryBlender->numPlayers] + 8);
        }
        gBerryBlender->framesToWait = 0;
        gBerryBlender->mainState++;
        break;
    case 4:
        if (++gBerryBlender->framesToWait > 20)
            gBerryBlender->mainState++;
        break;
    case 5:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gBerryBlender->mainState++;
        }
        break;
    case 6:
        gBerryBlender->mainState = 0;
        return TRUE;
    }

    return FALSE;
}

// debug menu goes here

void CB2_InitBerryBlenderDebugMenu(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    SetVBlankCallback(VBlankCB_BerryBlenderDebugMenu);
    Text_LoadWindowTemplate(&gMenuTextWindowTemplate);
    InitMenuWindow(&gMenuTextWindowTemplate);
    SeedRng(gMain.vblankCounter1);
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    sBlenderDebug.BPM = 8000;
    sBlenderDebug.needsRedraw++;
    SetMainCallback2(CB2_BerryBlenderDebugMenu);
}

// Partially fixes the clipping on longer names.
#if DEBUG_FIX
#  define BLENDER_DEBUG_BERRY_LEN 12
#else
#  define BLENDER_DEBUG_BERRY_LEN BERRY_NAME_LENGTH
#endif

static void BlenderDebug_PrintBerryData(void)
{
    u8 text[128];
    u8 i;

    StringCopy(text, sText_BPM);
    Menu_PrintText(text, 2, 0);

    ConvertIntToDecimalStringN(text, sBlenderDebug.BPM / 100, STR_CONV_MODE_LEADING_ZEROS, 3);
    Menu_PrintText(text, 6, 0);

    for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
    {
        u8 berryRowY;

        if (sBlenderDebug.cursorPos == i)
        {
            text[0] = 0xEF;
            CopyItemName(sBlenderDebug.berries[i] + FIRST_BERRY_INDEX, &text[1]);
        }
        else
        {
            CopyItemName(sBlenderDebug.berries[i] + FIRST_BERRY_INDEX, &text[0]);
            text[BLENDER_DEBUG_BERRY_LEN] = CHAR_SPACE;
            text[BLENDER_DEBUG_BERRY_LEN + 1] = EOS;
        }
        berryRowY = (i * 3) + 3;
        Menu_PrintText(text, 2, berryRowY);

        ConvertIntToDecimalStringN(&text[0], gBerries[sBlenderDebug.berries[i]].spicy, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToDecimalStringN(&text[3], gBerries[sBlenderDebug.berries[i]].dry, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToDecimalStringN(&text[6], gBerries[sBlenderDebug.berries[i]].sweet, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToDecimalStringN(&text[9], gBerries[sBlenderDebug.berries[i]].bitter, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToDecimalStringN(&text[12], gBerries[sBlenderDebug.berries[i]].sour, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToDecimalStringN(&text[15], gBerries[sBlenderDebug.berries[i]].smoothness, STR_CONV_MODE_LEADING_ZEROS, 2);

        text[17] = EOS;
        Menu_PrintText(text, BLENDER_DEBUG_BERRY_LEN + 1, berryRowY);
    }
    if (sBlenderDebug.pokeblock.color != PBLOCK_CLR_NONE)
    {
        StringCopy(text, gPokeblockNames[sBlenderDebug.pokeblock.color]);
        Menu_PrintText(text, 2, 15);

        ConvertIntToHexStringN(&text[0], sBlenderDebug.spicy, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToHexStringN(&text[3], sBlenderDebug.dry, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToHexStringN(&text[6], sBlenderDebug.sweet, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToHexStringN(&text[9], sBlenderDebug.bitter, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToHexStringN(&text[12], sBlenderDebug.sour, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(text, sText_Space);

        ConvertIntToHexStringN(&text[15], sBlenderDebug.feel, STR_CONV_MODE_LEADING_ZEROS, 2);

        text[17] = EOS;
        Menu_PrintText(text, BLENDER_DEBUG_BERRY_LEN + 1, 17);
    }
}

static void UpdateBerryBlenderDebugRngTest(void)
{
    u8 text[70];
    u8 buffer[10];
    u16 i;

    if (sBlenderDebugRngTestState == 1)
    {
        u16 j;
        for (j = 0; j < 10; j++)
            gBlenderDebugRngClearBuffer[j] = 0;
        gBlenderDebugRngFirstSample = Random();
        sBlenderDebugRngRunLength = 0;
        sBlenderDebugRngTestState = 2;
        for (i = 0; i < 200; i++)
            gSharedMem[i] = 0;
        sBlenderDebugRngBit = 0;
    }
    for (i = 0; i < 100; i++)
    {
        if (((Random() >> 15) & 1) == sBlenderDebugRngBit)
            sBlenderDebugRngRunLength++;
        else
        {
            u16* ewramPtr = ((u16*)(gSharedMem));
            ewramPtr[sBlenderDebugRngRunIndex] = sBlenderDebugRngRunLength;
            sBlenderDebugRngRunIndex++;
            sBlenderDebugRngRunLength = 0;
            sBlenderDebugRngBit ^= 1;
        }
    }
    text[0] = EOS;

    ConvertIntToHexStringN(buffer, gBlenderDebugRngFirstSample, STR_CONV_MODE_LEADING_ZEROS, 8);
    StringAppend(text, buffer);
    StringAppend(text, sText_Space);

    ConvertIntToHexStringN(buffer, sBlenderDebugRngRunLength, STR_CONV_MODE_LEADING_ZEROS, 8);
    StringAppend(text, buffer);
    StringAppend(text, sText_NewLine2);

    if (sBlenderDebugRngTestState == 3)
    {
        ConvertIntToHexStringN(buffer, sBlenderDebugRngRunIndex, STR_CONV_MODE_LEADING_ZEROS, 16);
        StringAppend(text, buffer);
        sBlenderDebugRngTestState = 0;
    }

    Menu_PrintText(text, 2, 15);
}

static void HandleBerryBlenderDebugMenuInput(void)
{
    if (JOY_NEW(R_BUTTON))
    {
        sBlenderDebug.BPM += 1000;
        if (sBlenderDebug.BPM > 30000)
            sBlenderDebug.BPM = 1000;
        sBlenderDebug.needsRedraw++;
    }
    if (JOY_NEW(L_BUTTON))
    {
        sBlenderDebug.BPM -= 1000;
        if (sBlenderDebug.BPM < 0)
            sBlenderDebug.BPM = 30000;
        sBlenderDebug.needsRedraw++;
    }
    if (JOY_NEW(DPAD_UP))
    {
        sBlenderDebug.cursorPos -= 1;
        if (sBlenderDebug.cursorPos < 0)
            sBlenderDebug.cursorPos = 3;
        sBlenderDebug.needsRedraw++;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        sBlenderDebug.cursorPos += 1;
        if (sBlenderDebug.cursorPos > 3)
            sBlenderDebug.cursorPos = 0;
        sBlenderDebug.needsRedraw++;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (--sBlenderDebug.berries[sBlenderDebug.cursorPos] < 0)
            sBlenderDebug.berries[sBlenderDebug.cursorPos] = (ITEM_TO_BERRY(ITEM_ENIGMA_BERRY) - 1);
        sBlenderDebug.needsRedraw++;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (++sBlenderDebug.berries[sBlenderDebug.cursorPos] > (ITEM_TO_BERRY(ITEM_ENIGMA_BERRY) - 1))
            sBlenderDebug.berries[sBlenderDebug.cursorPos] = 0;
        sBlenderDebug.needsRedraw++;
    }
    if (JOY_NEW(A_BUTTON))
    {
        u16 berryIDs[BLENDER_MAX_PLAYERS];
        struct BlenderBerry berries[BLENDER_MAX_PLAYERS];

        u16 i, numNonEnigmaBerries = 0;
        for (i = 0; i < BLENDER_MAX_PLAYERS; i++)
        {
            if (sBlenderDebug.berries[i] != (ITEM_TO_BERRY(ITEM_ENIGMA_BERRY) - 1))
            {
                numNonEnigmaBerries++;
                berryIDs[i] = sBlenderDebug.berries[i];
                ConvertItemToBlenderBerry(&berries[i], sBlenderDebug.berries[i] + FIRST_BERRY_INDEX);
            }
            else
                break;
        }
        if (numNonEnigmaBerries > 1)
        {
            Debug_CalculatePokeblock(berries, &sBlenderDebug.pokeblock, numNonEnigmaBerries, &sBlenderDebug.spicy, sBlenderDebug.BPM);
            sBlenderDebug.needsRedraw++;
        }
        else
            sBlenderDebug.pokeblock.color = 0xFF;
    }
    if (sBlenderDebug.needsRedraw)
    {
        BlenderDebug_PrintBerryData();
        sBlenderDebug.needsRedraw = 0;
    }
    if (JOY_NEW(SELECT_BUTTON) && sBlenderDebugRngTestState == 0)
    {
        sBlenderDebugRngTestState++;
        sBlenderDebugRngRunLength = 0;
        SeedRng(gMain.vblankCounter1);
    }
    if (sBlenderDebugRngTestState != 0)
        UpdateBerryBlenderDebugRngTest();
}

static void CB2_BerryBlenderDebugMenu(void)
{
    HandleBerryBlenderDebugMenuInput();
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

// debug menu ends
// blender record window begins

void ShowBerryBlenderRecordWindow(void)
{
    u8 text[30];
    s32 i;

    Menu_DrawStdWindowFrame(6, 3, 23, 16);
    Menu_PrintText(gText_BlenderMaxSpeedRecord, 8, 4);
    Menu_PrintText(gText_234Players, 8, 9);

    for (i = 0; i < BLENDER_MAX_PLAYERS - 1; i++)
    {
        u32 record = gSaveBlock1.berryBlenderRecords[i];
        u8 *txtPtr = AlignInt1InMenuWindow(text, record / 100, 18, 1);

#if ENGLISH
        txtPtr[0] = CHAR_SPACE;
        txtPtr[1] = CHAR_PERIOD;
        txtPtr[2] = CHAR_SPACE;
        txtPtr += 3;
#else
        *txtPtr++ = CHAR_COMMA;
#endif

        txtPtr = ConvertIntToDecimalStringN(txtPtr, record % 100, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringAppend(txtPtr, sText_RPM);
        Menu_PrintText(text, 15, i * 2 + 9);
    }
}

static void Task_PlayPokeblockFanfare(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0)
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskId].data[0]++;
    }
    if (IsFanfareTaskInactive())
    {
        PlayBGM(gBerryBlender->savedMusic);
        DestroyTask(taskId);
    }
}
