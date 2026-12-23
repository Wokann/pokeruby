#include "global.h"
#include "main.h"
#include "palette.h"
#include "scanline_effect.h"
#include "task.h"
#include "title_screen.h"
#include "libgcnmultiboot.h"
#include "link.h"
#include "save.h"
#include "new_game.h"
#include "gba/m4a_internal.h"
#include "m4a.h"
#include "random.h"
#include "data.h"
#include "decompress.h"
#include "constants/songs.h"
#include "hall_of_fame.h"
#include "intro_credits_graphics.h"
#include "trig.h"
#include "intro.h"
#include "graphics.h"
#include "sound.h"
#include "ewram.h"
#include "constants/species.h"
#include "constants/rgb.h"

/*
    The intro is grouped into the following scenes
    Scene 0. Copyright screen
    Scene 1. GF Logo, pan up over plants, Latias or Latios silhouette goes by
    Scene 2. Player biking on path, joined by Pokémon
    Scene 3. Mudkip and Torchic battle Sharpedo and Duskull

    After this it progresses to the title screen
*/

// Scene 1 main tasks
static void Task_Scene1_Load(u8 taskId);
static void Task_Scene1_FadeIn(u8 taskId);
static void Task_Scene1_WaterDrops(u8 taskId);
static void Task_Scene1_PanUp(u8 taskId);
static void Task_Scene1_End(u8 taskId);

// Scene 1 supplemental functions
static void IntroResetGpuRegs(void);
static u8 CreateGameFreakLogoSprites(s16 x, s16 y, u8 blendTaskId);
static void Task_AnimateGameFreakLogoBlend(u8);
static u8 CreateWaterDrop(s16 x, s16 y, u16 c, u16 d, u16 e, u8 fallImmediately);
static void SpriteCB_WaterDrop(struct Sprite *sprite);
static void SpriteCB_WaterDrop_Slide(struct Sprite *sprite);
static void SpriteCB_WaterDrop_ReachLeafEnd(struct Sprite *sprite);
static void SpriteCB_WaterDrop_DangleFromLeaf(struct Sprite *sprite);
static void SpriteCB_WaterDrop_Fall(struct Sprite *sprite);
static void SpriteCB_LogoLetter(struct Sprite *sprite);
static void SpriteCB_LatiSilhouette(struct Sprite *sprite);

// Scene 2 main tasks
static void Task_Scene2_Load(u8 taskId);
static void Task_Scene2_CreateSprites(u8 taskId);
static void Task_Scene2_BikeRide(u8 taskId);
static void Task_Scene2_End(u8 taskId);

// Scene 2 supplemental functions
static void SpriteCB_Lati(struct Sprite *);
static void SpriteCB_PlayerOnBicycle(struct Sprite *sprite);

// Scene 3 main tasks
static void Task_Scene3_Load(u8 taskId);
static void Task_Scene3_SpinPokeball(u8 taskId);
static void Task_Scene3_WaitForBattle(u8);
static void Task_Scene3_LoadBattleStreaks(u8);
static void Task_Scene3_InitBattleWindow(u8);
static void Task_Scene3_NarrowWindow(u8 taskId);
static void Task_Scene3_EndNarrowWindow(u8 taskId);
static void Task_Scene3_StartPokemonBattle(u8);
static void Task_Scene3_PokemonBattle(u8);
static void Task_EndIntroMovie(u8 taskId);

// Scene 3 supplemental functions
static void SpriteCB_IntroFlyingPokeball(struct Sprite *sprite);
static void SpriteCB_IntroBurstParticle(struct Sprite *sprite);
static void SpriteCB_IntroAttackParticle(struct Sprite *sprite);
static void SpriteCB_IntroAttackParticleSpawner(struct Sprite *sprite);
static void SpriteCB_IntroOrbitingParticle(struct Sprite *sprite);
static void SpriteCB_IntroTorchicAttackParticle(struct Sprite *sprite);
static void SpriteCB_IntroTorchicAttackSpawner(struct Sprite *sprite);
static void SpriteCB_IntroMudkipAttackParticle(struct Sprite *sprite);
static void SpriteCB_IntroMudkipAttackSpawner(struct Sprite *sprite);
static void SpriteCB_IntroBattleFlash(struct Sprite *sprite);
static void Task_Scene3_AnimateBattleBackground(u8);
static u16 CreateIntroBattleMonSprite(u16, s16, s16, u16, u8);
static u8 CreateIntroTrainerSprite(u16, u16, u16, u16);
static void SetIntroBattleBackgroundColor(u8);
static void SpriteCB_IntroOpposingPokemon(struct Sprite *);
static void SpriteCB_IntroTrainer(struct Sprite *);
static void SpriteCB_IntroOpposingPokemonBattle(struct Sprite *);
static void SpriteCB_IntroPartnerPokemonBattle(struct Sprite *);
static void CreateIntroBurstParticles(u16, u16);
static void CreateIntroOpposingAttackEffect(u8);
static void CreateIntroOrbitingParticles(u8);
static void InitIntroTorchicAttackAnim(u8);
static void InitIntroMudkipAttackAnim(u8);

static void MainCB2_EndIntro(void);

extern void *const gHallOfFameGfxBufferPtrs[];

enum {
    COPYRIGHT_INITIALIZE,
    COPYRIGHT_START_FADE = 140,
    COPYRIGHT_START_INTRO,
};

#define GFXTAG_DROPS_LOGO 2000
#define PALTAG_DROPS      2000
#define PALTAG_LOGO       2001

#define TAG_LATI_SILHOUETTE 2002

#define TAG_BATTLE_POKEBALL 2002

#define GFXTAG_BATTLE_EFFECTS 2003
#define PALTAG_BATTLE_BURST   2003
#define PALTAG_BATTLE_ATTACK  2004

// Used by various tasks and sprites
#define tState data[0]
#define sState data[0]

/*
    gIntroFrameCounter is used as a persistent timer throughout the
    intro cinematic. At various points it's used to determine when
    to trigger actions or progress through the cutscene.
    The values for these are defined contiguously below.
*/
#define TIMER_BIG_DROP_START             76
#define TIMER_BIG_DROP_FALLS            251
#define TIMER_SMALL_DROP_1              368
#define TIMER_SMALL_DROP_2              384
#define TIMER_LOGO_APPEAR               560
#define TIMER_START_PAN_UP              739
#define TIMER_LATI_SILHOUETTE_APPEAR    880
#define TIMER_END_PAN_UP                904
#define TIMER_END_SCENE_1              1007
#define TIMER_START_SCENE_2            1026
#define TIMER_PLAYER_DRIFT_BACK        1109
#define TIMER_PLAYER_MOVE_FORWARD      1214
#define TIMER_LATI_ENTER               1394
#define TIMER_PLAYER_MOVE_BACKWARD     1398
#define TIMER_PLAYER_HOLD_POSITION     1586
#define TIMER_PLAYER_EXIT              1727
#define TIMER_END_SCENE_2              1823
#define TIMER_START_SCENE_3            2068
// timer is reset for scene 3
#define TIMER_POKEBALL_FADE              44
#define TIMER_START_BATTLE_STREAKS       59
#define TIMER_SHARPEDO_ENTER             80
#define TIMER_DUSKULL_ENTER             152
#define TIMER_TRAINER_ENTER             219
#define TIMER_TRAINER_THROW             304
#define TIMER_PARTNERS_APPEAR           384
#define TIMER_PARTNERS_FADE_IN          400
#define TIMER_PARTNERS_MOVE             432
#define TIMER_CLEAR_TRAINER_GROUP       462
#define TIMER_SHARPEDO_ATTACK           463
#define TIMER_DUSKULL_ATTACK            539
#define TIMER_HIDE_OPPONENTS            623
#define TIMER_MUDKIP_ATTACK             624
#define TIMER_TORCHIC_ATTACK            700
#define TIMER_END_PARTNER_EFFECTS       776
#define TIMER_BATTLE_FLASH              781
#define TIMER_BLAST_SOUND               800
#define TIMER_FADE_OUT                  850
#define TIMER_END_MOVIE                 946

static EWRAM_DATA u16 sIntroCharacterGender = 0;
static EWRAM_DATA u16 sIntroBattleAttackEffectsFinished = 0;

COMMON_DATA u32 gIntroFrameCounter = 0;
COMMON_DATA struct GcmbStruct gMultibootProgramStruct = {0};

static const u16 sIntroDrops_Pal[]            = INCGFX_U16("graphics/intro/scene_1/drops.pal", ".gbapal");
static const u16 sIntroLogo_Pal[]             = INCGFX_U16("graphics/intro/scene_1/logo.pal", ".gbapal");
#if ENGLISH
static const u32 gIntroDropsLogo_Gfx[]        = INCGFX_U32("graphics/intro/scene_1/drops_logo.png", ".4bpp.lz");
#else
extern const u32 gIntroDropsLogo_Gfx[];
#endif
static const u16 sIntro1Bg_Pal[][16] =
{
    INCGFX_U16("graphics/intro/scene_1/bg_pal1.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal2.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal3.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal4.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal5.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal6.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal7.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal8.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal9.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal10.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal11.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal12.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal13.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal14.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal15.pal", ".gbapal"),
    INCGFX_U16("graphics/intro/scene_1/bg_pal16.pal", ".gbapal"),
};
static const u32 sIntro1Bg0_Tilemap[]         = INCGFX_U32("graphics/intro/scene_1/bg0_map.bin", ".lz");
static const u32 sIntro1Bg1_Tilemap[]         = INCGFX_U32("graphics/intro/scene_1/bg1_map.bin", ".lz");
static const u32 sIntro1Bg2_Tilemap[]         = INCGFX_U32("graphics/intro/scene_1/bg2_map.bin", ".lz");
static const u32 sIntro1Bg3_Tilemap[]         = INCGFX_U32("graphics/intro/scene_1/bg3_map.bin", ".lz");
static const u32 sIntro1Bg_Gfx[]              = INCGFX_U32("graphics/intro/scene_1/bg.png", ".4bpp.lz");
static const u16 sIntroPokeball_Pal[]         = INCGFX_U16("graphics/intro/scene_3/pokeball.png", ".gbapal");
static const u32 sIntroPokeball_Tilemap[]     = INCGFX_U32("graphics/intro/scene_3/pokeball_map.bin", ".lz");
static const u32 sIntroPokeball_Gfx[]         = INCGFX_U32("graphics/intro/scene_3/pokeball.png", ".8bpp.lz");
static const u16 sIntroStreaks_Pal[]          = INCGFX_U16("graphics/intro/scene_3/streaks.png", ".gbapal");
static const u32 sIntroStreaks_Gfx[]          = INCGFX_U32("graphics/intro/scene_3/streaks.png", ".4bpp.lz");
static const u32 sIntroStreaks_Tilemap[]      = INCGFX_U32("graphics/intro/scene_3/streaks_map.bin", ".lz");
static const u16 sIntroBattleBurst_Pal[]      = INCGFX_U16("graphics/intro/scene_3/battle_burst.pal", ".gbapal");
static const u16 sIntroBattleAttack_Pal[]     = INCGFX_U16("graphics/intro/scene_3/battle_attack.pal", ".gbapal");
static const u32 sIntroBattleEffects_Gfx[]    = INCGFX_U32("graphics/intro/scene_3/battle_effects.4bpp", ".lz");
static const u16 sIntroLatiSilhouette_Pal[]   = INCGFX_U16("graphics/intro/scene_1/lati.png", ".gbapal");
static const u32 sIntroLati_Gfx[]             = INCGFX_U32("graphics/intro/scene_1/lati.png", ".4bpp.lz");
static const struct OamData sOamData_WaterDrop =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};
enum {
    DROP_ANIM_UPPER_HALF,
    DROP_ANIM_LOWER_HALF,
    DROP_ANIM_REFLECTION,
    DROP_ANIM_RIPPLE,
};
static const union AnimCmd sAnim_WaterDrop_UpperHalf[] =
{
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_WaterDrop_LowerHalf[] =
{
    ANIMCMD_FRAME(24, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_WaterDrop_Reflection[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_WaterDrop_Ripple[] =
{
    ANIMCMD_FRAME(48, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_WaterDrop[] =
{
    [DROP_ANIM_UPPER_HALF] = sAnim_WaterDrop_UpperHalf,
    [DROP_ANIM_LOWER_HALF] = sAnim_WaterDrop_LowerHalf,
    [DROP_ANIM_REFLECTION] = sAnim_WaterDrop_Reflection,
    [DROP_ANIM_RIPPLE]     = sAnim_WaterDrop_Ripple,
};
static const struct SpriteTemplate sSpriteTemplate_WaterDrop =
{
    .tileTag = GFXTAG_DROPS_LOGO,
    .paletteTag = PALTAG_DROPS,
    .oam = &sOamData_WaterDrop,
    .anims = sAnims_WaterDrop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_WaterDrop,
};
static const union AnimCmd sAnim_PlayerBicycle_Fast[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(128, 4),
    ANIMCMD_FRAME(192, 4),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd sAnim_PlayerBicycle_Slow[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(64, 8),
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_FRAME(192, 8),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd sAnim_PlayerBicycle_LookBack[] =
{
    ANIMCMD_FRAME(256, 4),
    ANIMCMD_FRAME(320, 4),
    ANIMCMD_FRAME(384, 4),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PlayerBicycle_LookForward[] =
{
    ANIMCMD_FRAME(384, 16),
    ANIMCMD_FRAME(320, 16),
    ANIMCMD_FRAME(256, 16),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_PlayerBicycle[] =
{
    sAnim_PlayerBicycle_Fast,
    sAnim_PlayerBicycle_Slow,
    sAnim_PlayerBicycle_LookBack,
    sAnim_PlayerBicycle_LookForward,
};
static const struct OamData sOamData_GameFreakLetter =
{
    .y = DISPLAY_HEIGHT,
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
static const struct OamData sOamData_PresentsLetter =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};
static const struct OamData sOamData_GameFreakLogo =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sAnim_GameFreakLetter_G[] =
{
    ANIMCMD_FRAME(80, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLetter_A[] =
{
    ANIMCMD_FRAME(84, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLetter_M[] =
{
    ANIMCMD_FRAME(88, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLetter_E[] =
{
    ANIMCMD_FRAME(92, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLetter_F[] =
{
    ANIMCMD_FRAME(96, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLetter_R[] =
{
    ANIMCMD_FRAME(100, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLetter_K[] =
{
    ANIMCMD_FRAME(104, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PresentsLetter_P[] =
{
    ANIMCMD_FRAME(112, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PresentsLetter_R[] =
{
    ANIMCMD_FRAME(113, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PresentsLetter_E[] =
{
    ANIMCMD_FRAME(114, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PresentsLetter_S[] =
{
    ANIMCMD_FRAME(115, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PresentsLetter_N[] =
{
    ANIMCMD_FRAME(116, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_PresentsLetter_T[] =
{
    ANIMCMD_FRAME(117, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_GameFreakLogo[] =
{
    ANIMCMD_FRAME(128, 8),
    ANIMCMD_END,
};
#if !ENGLISH
static const union AnimCmd sAnim_PresentsLetter_Extra[] =
{
    ANIMCMD_FRAME(118, 8),
    ANIMCMD_END,
};
#endif
enum {
    GAMEFREAK_G,
    GAMEFREAK_A,
    GAMEFREAK_M,
    GAMEFREAK_E,
    GAMEFREAK_F,
    GAMEFREAK_R,
    GAMEFREAK_K,
};
enum {
    PRESENTS_P,
    PRESENTS_R,
    PRESENTS_E,
    PRESENTS_S,
    PRESENTS_N,
    PRESENTS_T,
    PRESENTS_A,
};
static const union AnimCmd *const sAnims_GameFreakLetter[] =
{
    [GAMEFREAK_G] = sAnim_GameFreakLetter_G,
    [GAMEFREAK_A] = sAnim_GameFreakLetter_A,
    [GAMEFREAK_M] = sAnim_GameFreakLetter_M,
    [GAMEFREAK_E] = sAnim_GameFreakLetter_E,
    [GAMEFREAK_F] = sAnim_GameFreakLetter_F,
    [GAMEFREAK_R] = sAnim_GameFreakLetter_R,
    [GAMEFREAK_K] = sAnim_GameFreakLetter_K,
};
static const union AnimCmd *const sAnims_PresentsLetter[] =
{
    [PRESENTS_P] = sAnim_PresentsLetter_P,
    [PRESENTS_R] = sAnim_PresentsLetter_R,
    [PRESENTS_E] = sAnim_PresentsLetter_E,
    [PRESENTS_S] = sAnim_PresentsLetter_S,
    [PRESENTS_N] = sAnim_PresentsLetter_N,
    [PRESENTS_T] = sAnim_PresentsLetter_T,
#if !ENGLISH
    sAnim_PresentsLetter_Extra,
#endif
};
static const union AnimCmd *const sAnims_GameFreakLogo[] =
{
    sAnim_GameFreakLogo,
};
#define NUM_GF_LETTERS 9 // Letters in "Game Freak"
static const s16 sGameFreakLetterData[NUM_GF_LETTERS][2] =
{
    // Letter,   x offset
    {GAMEFREAK_G, -72},
    {GAMEFREAK_A, -56},
    {GAMEFREAK_M, -40},
    {GAMEFREAK_E, -24},
    {GAMEFREAK_F,   8},
    {GAMEFREAK_R,  24},
    {GAMEFREAK_E,  40},
    {GAMEFREAK_A,  56},
    {GAMEFREAK_K,  72},
};
static const s16 sPresentsLetterData[][2] =
{
    // Letter,   x offset
    {PRESENTS_P, -28},
    {PRESENTS_R, -20},
    {PRESENTS_E, -12},
    {PRESENTS_S,  -4},
    {PRESENTS_E,   4},
    {PRESENTS_N,  12},
    {PRESENTS_T,  20},
#if ITALIAN || SPANISH
    {PRESENTS_A,  28},
#elif FRENCH
    {PRESENTS_E,  28},
#else
    {PRESENTS_S,  28},
#endif
};
static const struct SpriteTemplate sSpriteTemplate_GameFreakLetter =
{
    .tileTag = GFXTAG_DROPS_LOGO,
    .paletteTag = PALTAG_LOGO,
    .oam = &sOamData_GameFreakLetter,
    .anims = sAnims_GameFreakLetter,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_LogoLetter,
};
static const struct SpriteTemplate sSpriteTemplate_PresentsLetter =
{
    .tileTag = GFXTAG_DROPS_LOGO,
    .paletteTag = PALTAG_LOGO,
    .oam = &sOamData_PresentsLetter,
    .anims = sAnims_PresentsLetter,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_LogoLetter,
};
static const struct SpriteTemplate sSpriteTemplate_GameFreakLogo =
{
    .tileTag = GFXTAG_DROPS_LOGO,
    .paletteTag = PALTAG_LOGO,
    .oam = &sOamData_GameFreakLogo,
    .anims = sAnims_GameFreakLogo,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_LogoLetter,
};
static const struct OamData sOamData_LatiSilhouette =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sAnim_LatiSilhouette[] =
{
    ANIMCMD_FRAME(0, 10),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd *const sAnims_LatiSilhouette[] =
{
    sAnim_LatiSilhouette,
};
static const struct SpriteTemplate sSpriteTemplate_LatiSilhouette =
{
    .tileTag = TAG_LATI_SILHOUETTE,
    .paletteTag = TAG_LATI_SILHOUETTE,
    .oam = &sOamData_LatiSilhouette,
    .anims = sAnims_LatiSilhouette,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_LatiSilhouette,
};
static const struct CompressedSpriteSheet sSpriteSheet_WaterDropsAndLogo[] =
{
    {gIntroDropsLogo_Gfx, 0x1400, GFXTAG_DROPS_LOGO},
    {NULL},
};
const struct CompressedSpriteSheet gSpriteSheet_LatiSilhouette[] =
{
    {sIntroLati_Gfx, 0x400, TAG_LATI_SILHOUETTE},
    {NULL},
};
static const struct SpritePalette sSpritePalettes_Intro1[] =
{
    {sIntroDrops_Pal, PALTAG_DROPS},
    {sIntroLogo_Pal, PALTAG_LOGO},
    {sIntroLatiSilhouette_Pal, TAG_LATI_SILHOUETTE},
    {NULL},
};
static const union AnimCmd sAnim_IntroTrainerIdle[] =
{
    ANIMCMD_FRAME(3, 0),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_IntroTrainerReady[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_IntroTrainerThrowPokeball[] =
{
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroTrainer[] =
{
    sAnim_IntroTrainerIdle,
    sAnim_IntroTrainerReady,
    sAnim_IntroTrainerThrowPokeball,
};
static const struct OamData sOamData_IntroFlyingPokeball =
{
    .y = DISPLAY_HEIGHT,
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
static const union AnimCmd sAnim_IntroFlyingPokeball[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroFlyingPokeball[] =
{
    sAnim_IntroFlyingPokeball,
};
static const struct SpriteTemplate sSpriteTemplate_IntroFlyingPokeball =
{
    .tileTag = TAG_BATTLE_POKEBALL,
    .paletteTag = TAG_BATTLE_POKEBALL,
    .oam = &sOamData_IntroFlyingPokeball,
    .anims = sAnims_IntroFlyingPokeball,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroFlyingPokeball,
};
static const struct OamData sOamData_IntroBurstParticle =
{
    .y = DISPLAY_HEIGHT,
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
static const union AnimCmd sAnim_IntroBurstParticle[] =
{
    ANIMCMD_FRAME(1, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroBurstParticle[] =
{
    sAnim_IntroBurstParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroBurstParticle =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_BURST,
    .oam = &sOamData_IntroBurstParticle,
    .anims = sAnims_IntroBurstParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroBurstParticle,
};
static const struct OamData sOamData_IntroAttackParticle =
{
    .y = DISPLAY_HEIGHT,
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
static const union AnimCmd sAnim_IntroAttackParticle[] =
{
    ANIMCMD_FRAME(14, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroAttackParticle[] =
{
    sAnim_IntroAttackParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroAttackParticle =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroAttackParticle,
    .anims = sAnims_IntroAttackParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroAttackParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroAttackParticleSpawner =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroAttackParticle,
    .anims = sAnims_IntroAttackParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroAttackParticleSpawner,
};
static const struct OamData sOamData_IntroOrbitingParticle =
{
    .y = DISPLAY_HEIGHT,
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
static const union AnimCmd sAnim_IntroOrbitingParticle[] =
{
    ANIMCMD_FRAME(6, 8),
    ANIMCMD_FRAME(6, 8, .hFlip = TRUE),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd *const sAnims_IntroOrbitingParticle[] =
{
    sAnim_IntroOrbitingParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroOrbitingParticle =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroOrbitingParticle,
    .anims = sAnims_IntroOrbitingParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroOrbitingParticle,
};
static const struct OamData sOamData_IntroTorchicAttackParticle =
{
    .y = DISPLAY_HEIGHT,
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
static const union AnimCmd sAnim_IntroTorchicAttackParticle[] =
{
    ANIMCMD_FRAME(10, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroTorchicAttackParticle[] =
{
    sAnim_IntroTorchicAttackParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroTorchicAttackParticle =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroTorchicAttackParticle,
    .anims = sAnims_IntroTorchicAttackParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroTorchicAttackParticle,
};
static const u8 sTorchicAttackParticleAngles[] = {0xE6, 0xEB, 0xE4, 0xEA, 0xE5, 0xE9, 0xE7, 0xE8};
static const struct SpriteTemplate sSpriteTemplate_IntroTorchicAttackSpawner =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroTorchicAttackParticle,
    .anims = sAnims_IntroTorchicAttackParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroTorchicAttackSpawner,
};
static const u16 sTorchicAttackParticleScales[] = {0x200, 0x1C0, 0x180, 0x140, 0x100, 0xE0, 0xC0, 0xA0, 0x80, 0x80};
static const struct OamData sOamData_IntroMudkipAttackParticle =
{
    .y = DISPLAY_HEIGHT,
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
static const union AnimCmd sAnim_IntroMudkipAttackParticle[] =
{
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroMudkipAttackParticle[] =
{
    sAnim_IntroMudkipAttackParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroMudkipAttackParticle =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroMudkipAttackParticle,
    .anims = sAnims_IntroMudkipAttackParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroMudkipAttackParticle,
};
static const struct SpriteTemplate sSpriteTemplate_IntroMudkipAttackSpawner =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_ATTACK,
    .oam = &sOamData_IntroMudkipAttackParticle,
    .anims = sAnims_IntroMudkipAttackParticle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroMudkipAttackSpawner,
};
static const struct OamData sOamData_IntroBattleFlash =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const union AnimCmd sAnim_IntroBattleFlash[] =
{
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_IntroBattleFlash[] =
{
    sAnim_IntroBattleFlash,
};
static const struct SpriteTemplate sSpriteTemplate_IntroBattleFlash =
{
    .tileTag = GFXTAG_BATTLE_EFFECTS,
    .paletteTag = PALTAG_BATTLE_BURST,
    .oam = &sOamData_IntroBattleFlash,
    .anims = sAnims_IntroBattleFlash,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_IntroBattleFlash,
};
const struct CompressedSpriteSheet gSpriteSheet_IntroBattlePokeball[] =
{
    {gBallGfx_Poke, 0x100, TAG_BATTLE_POKEBALL},
    {NULL},
};
const struct CompressedSpriteSheet gSpriteSheet_IntroBattleEffects[] =
{
    {sIntroBattleEffects_Gfx, 0xa00, GFXTAG_BATTLE_EFFECTS},
    {NULL},
};
const struct CompressedSpritePalette gSpritePalette_IntroBattlePokeball[] =
{
    {gBallPal_Poke, TAG_BATTLE_POKEBALL},
    {NULL},
};
const struct SpritePalette gSpritePalettes_IntroBattleEffects[] =
{
    {sIntroBattleBurst_Pal, PALTAG_BATTLE_BURST},
    {sIntroBattleAttack_Pal, PALTAG_BATTLE_ATTACK},
    {NULL},
};

// Game Freak probably used the raw address here.
// Treating this like a u8 * causes the compiler
// to remove it at link time.
u8 (*const ewram0arr)[32] = (u8 (*)[32])gSharedMem;

static void VBlankCB_Intro(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MainCB2_Intro(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    if (gMain.newKeys != 0 && !gPaletteFade.active)
        SetMainCallback2(MainCB2_EndIntro);
    else if (gIntroFrameCounter != -1)
        gIntroFrameCounter++;
}

static void MainCB2_EndIntro(void)
{
    if (!UpdatePaletteFade())
        SetMainCallback2(CB2_InitTitleScreen);
}

static void LoadCopyrightGraphics(u16 tilesetAddress, u16 tilemapAddress, u16 paletteOffset)
{
    LZ77UnCompVram(gIntroCopyright_Gfx, (void *)(VRAM + tilesetAddress));
    LoadPalette(gIntroCopyright_Pal, paletteOffset, PLTT_SIZE_4BPP);
    CpuCopy16(gIntroCopyright_Tilemap, (void *)(VRAM + tilemapAddress), 0x500);
}

static void SerialCB_CopyrightScreen(void)
{
    GameCubeMultiBoot_HandleSerialInterrupt(&gMultibootProgramStruct);
}

static u8 SetUpCopyrightScreen(void)
{
    u16 ime;

    switch (gMain.state)
    {
    case COPYRIGHT_INITIALIZE:
        SetVBlankCallback(NULL);
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        REG_BLDY = 0;
        *(u16 *)PLTT = RGB_WHITE;
        REG_DISPCNT = 0;
        REG_BG0HOFS = 0;
        REG_BG0VOFS = 0;
        DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
        DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
        DmaFill16(3, 0, (void *)(PLTT + 2), PLTT_SIZE - 2);
        ResetPaletteFade();
        LoadCopyrightGraphics(0, 0x3800, BG_PLTT_ID(0));
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        FreeAllSpritePalettes();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);
        REG_BG0CNT = BGCNT_PRIORITY(0)
                   | BGCNT_CHARBASE(0)
                   | BGCNT_SCREENBASE(7)
                   | BGCNT_16COLOR
                   | BGCNT_TXT256x256;
        ime = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = ime;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        SetVBlankCallback(VBlankCB_Intro);
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON;
        SetSerialCallback(SerialCB_CopyrightScreen);
        GameCubeMultiBoot_Init(&gMultibootProgramStruct);
    default:
        UpdatePaletteFade();
        gMain.state++;
        GameCubeMultiBoot_Main(&gMultibootProgramStruct);
        break;
    case COPYRIGHT_START_FADE:
        GameCubeMultiBoot_Main(&gMultibootProgramStruct);
        if (gMultibootProgramStruct.progress != 1)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gMain.state++;
        }
        break;
    case COPYRIGHT_START_INTRO:
        if (UpdatePaletteFade())
            break;
        CreateTask(Task_Scene1_Load, 0);
        SetMainCallback2(MainCB2_Intro);
        if (gMultibootProgramStruct.progress)
        {
            GameCubeMultiBoot_ExecuteProgram(&gMultibootProgramStruct);
        }
        else
        {
            GameCubeMultiBoot_Quit();
            SetSerialCallback(SerialCB);
        }
        return 0;
    }

    return 1;
}

void CB2_InitCopyrightScreenAfterBootup(void)
{
    if (!SetUpCopyrightScreen())
    {
        ResetMenuAndMonGlobals();
        Save_ResetSaveCounters();
        LoadGameSave(SAVE_NORMAL);
        if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
            Sav2_ClearSetDefault();
        SetPokemonCryStereo(gSaveBlock2.optionsSound);
    }
}

void CB2_InitCopyrightScreenAfterTitleScreen(void)
{
    SetUpCopyrightScreen();
}

#define sBigDropSpriteId data[0]

static void Task_Scene1_Load(u8 taskId)
{
    SetVBlankCallback(NULL);
    sIntroCharacterGender = Random() & (GENDER_COUNT - 1);
    IntroResetGpuRegs();
    REG_BG3VOFS = 0;
    REG_BG2VOFS = 80;
    REG_BG1VOFS = 24;
    REG_BG0VOFS = 40;
    LZ77UnCompVram(sIntro1Bg_Gfx, (void *)VRAM);
    LZ77UnCompVram(sIntro1Bg0_Tilemap, BG_SCREEN_ADDR(16));
    DmaClear16(3, BG_SCREEN_ADDR(17), BG_SCREEN_SIZE);
    LZ77UnCompVram(sIntro1Bg1_Tilemap, BG_SCREEN_ADDR(18));
    DmaClear16(3, BG_SCREEN_ADDR(19), BG_SCREEN_SIZE);
    LZ77UnCompVram(sIntro1Bg2_Tilemap, BG_SCREEN_ADDR(20));
    DmaClear16(3, BG_SCREEN_ADDR(21), BG_SCREEN_SIZE);
    LZ77UnCompVram(sIntro1Bg3_Tilemap, BG_SCREEN_ADDR(22));
    DmaClear16(3, BG_SCREEN_ADDR(23), BG_SCREEN_SIZE);
    LoadPalette(sIntro1Bg_Pal, BG_PLTT_ID(0), sizeof(sIntro1Bg_Pal));
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(22) | BGCNT_16COLOR | BGCNT_TXT256x512;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(20) | BGCNT_16COLOR | BGCNT_TXT256x512;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(18) | BGCNT_16COLOR | BGCNT_TXT256x512;
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(16) | BGCNT_16COLOR | BGCNT_TXT256x512;
    LoadCompressedSpriteSheet(sSpriteSheet_WaterDropsAndLogo);
    LoadCompressedSpriteSheet(gSpriteSheet_LatiSilhouette);
    LoadSpritePalettes(sSpritePalettes_Intro1);
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(15) + 0], PLTT_SIZEOF(16 - 0));
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(14) + 1], PLTT_SIZEOF(16 - 1));
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(13) + 2], PLTT_SIZEOF(16 - 2));
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(12) + 3], PLTT_SIZEOF(16 - 3));
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(11) + 4], PLTT_SIZEOF(16 - 4));
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID(10) + 5], PLTT_SIZEOF(16 - 5));
    CpuCopy16(&gPlttBufferUnfaded[OBJ_PLTT_ID(0)], &gPlttBufferUnfaded[OBJ_PLTT_ID( 9) + 6], PLTT_SIZEOF(16 - 6));
    gTasks[taskId].sBigDropSpriteId = CreateWaterDrop(236, -14, 0x200, 1, 0x78, FALSE);
    gTasks[taskId].func = Task_Scene1_FadeIn;
}

static void Task_Scene1_FadeIn(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_Intro);
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
    gTasks[taskId].func = Task_Scene1_WaterDrops;
    gIntroFrameCounter = 0;
    m4aSongNumStart(MUS_INTRO);
    ResetSerial();
}

// Task data for Task_Scene1_PanUp
#define tBg2PosHi data[1]
#define tBg2PosLo data[2]
#define tBg1PosHi data[3]
#define tBg1PosLo data[4]
#define tBg0PosHi data[5]
#define tBg0PosLo data[6]

static void Task_Scene1_WaterDrops(u8 taskId)
{
    if (gIntroFrameCounter == TIMER_BIG_DROP_START)
        gSprites[gTasks[taskId].sBigDropSpriteId].sState = 1;

    if (gIntroFrameCounter == TIMER_BIG_DROP_FALLS)
        gSprites[gTasks[taskId].sBigDropSpriteId].sState = 2;

    if (gIntroFrameCounter == TIMER_SMALL_DROP_1)
        CreateWaterDrop(48, 0, 0x400, 5, 0x70, TRUE);

    if (gIntroFrameCounter == TIMER_SMALL_DROP_2)
        CreateWaterDrop(200, 60, 0x400, 9, 0x80, TRUE);

    if (gIntroFrameCounter == TIMER_LOGO_APPEAR)
        CreateGameFreakLogoSprites(DISPLAY_WIDTH / 2, DISPLAY_HEIGHT / 2, CreateTask(Task_AnimateGameFreakLogoBlend, 0));

    if (gIntroFrameCounter > TIMER_START_PAN_UP)
    {
        gTasks[taskId].tBg2PosHi = 80;
        gTasks[taskId].tBg2PosLo = 0;
        gTasks[taskId].tBg1PosHi = 24;
        gTasks[taskId].tBg1PosLo = 0;
        gTasks[taskId].tBg0PosHi = 40;
        gTasks[taskId].tBg0PosLo = 0;
        gTasks[taskId].func = Task_Scene1_PanUp;
    }
}

#undef sBigDropSpriteId

static void Task_Scene1_PanUp(u8 taskId)
{
    if (gIntroFrameCounter < TIMER_END_PAN_UP)
    {
        s32 offset;

        // Slide bg 2 downward
        offset = (gTasks[taskId].tBg2PosHi << 16) + (u16)gTasks[taskId].tBg2PosLo - 0xC000;
        gTasks[taskId].tBg2PosHi = offset >> 16;
        gTasks[taskId].tBg2PosLo = offset;
        REG_BG2VOFS = gTasks[taskId].tBg2PosHi;

        // Slide bg 1 downward
        offset = (gTasks[taskId].tBg1PosHi << 16) + (u16)gTasks[taskId].tBg1PosLo - 0x10000;
        gTasks[taskId].tBg1PosHi = offset >> 16;
        gTasks[taskId].tBg1PosLo = offset;
        REG_BG1VOFS = gTasks[taskId].tBg1PosHi;

        // Slide bg 0 downward
        offset = (gTasks[taskId].tBg0PosHi << 16) + (u16)gTasks[taskId].tBg0PosLo - 0x18000;
        gTasks[taskId].tBg0PosHi = offset >> 16;
        gTasks[taskId].tBg0PosLo = offset;
        REG_BG0VOFS = gTasks[taskId].tBg0PosHi;

        if (gIntroFrameCounter == TIMER_LATI_SILHOUETTE_APPEAR)
        {
            // Show Latias or Latios silhouette
            u8 spriteId = CreateSprite(&sSpriteTemplate_LatiSilhouette, 200, DISPLAY_HEIGHT, 10);
            gSprites[spriteId].invisible = TRUE;
        }
    }
    else
    {
        if (gIntroFrameCounter > TIMER_END_SCENE_1)
        {
            // Fade to white
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
            gTasks[taskId].func = Task_Scene1_End;
        }
    }
}

#undef tBg2PosHi
#undef tBg2PosLo
#undef tBg1PosHi
#undef tBg1PosLo
#undef tBg0PosHi
#undef tBg0PosLo

static void Task_Scene1_End(u8 taskId)
{
    if (gIntroFrameCounter > TIMER_START_SCENE_2)
        gTasks[taskId].func = Task_Scene2_Load;
}

static void Task_Scene2_Load(u8 taskId)
{
    IntroResetGpuRegs();
    SetVBlankCallback(NULL);
    ResetSpriteData();
    FreeAllSpritePalettes();
    gIntroCredits_MovingSceneryVBase = 0;
    gIntroCredits_MovingSceneryVOffset = 0;
#ifdef SAPPHIRE
    LoadIntroPart2Graphics(0);
#else
    LoadIntroPart2Graphics(1);
#endif
    gTasks[taskId].func = Task_Scene2_CreateSprites;
}

#define tBgAnimTaskId   data[0]
#define tPlayerSpriteId data[1]
#define tLatiSpriteId   data[2]
#define tLatiTimer      data[3]

static void Task_Scene2_CreateSprites(u8 taskId)
{
    u8 spriteId;

    // Load sprite sheets
    if (sIntroCharacterGender == MALE)
        LoadCompressedSpriteSheet(gSpriteSheet_CreditsBrendan);
    else
        LoadCompressedSpriteSheet(gSpriteSheet_CreditsMay);
    LoadCompressedSpriteSheet(gSpriteSheet_IntroBicycle);
#ifdef SAPPHIRE
    LoadCompressedSpriteSheet(gSpriteSheet_IntroLatias);
#else
    LoadCompressedSpriteSheet(gSpriteSheet_IntroLatios);
#endif

    // Load sprite palettes
    LoadSpritePalettes(gSpritePalettes_Credits);

    // Create Pokémon and player sprites
    if (sIntroCharacterGender == MALE)
        spriteId = CreateIntroBrendanSprite(DISPLAY_WIDTH + 32, 100);
    else
        spriteId = CreateIntroMaySprite(DISPLAY_WIDTH + 32, 100);

    gSprites[spriteId].callback = SpriteCB_PlayerOnBicycle;
    gSprites[spriteId].anims = sAnims_PlayerBicycle;
    gTasks[taskId].tPlayerSpriteId = spriteId;

#ifdef SAPPHIRE
    spriteId = CreateIntroLatiasSprite(-0x40, 0x3C);
#else
    spriteId = CreateIntroLatiosSprite(-0x40, 0x3C);
#endif
    gSprites[spriteId].callback = SpriteCB_Lati;
    gTasks[taskId].tLatiSpriteId = spriteId;

    // Fade in and start bike ride
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);
    SetVBlankCallback(VBlankCB_Intro);
#ifdef SAPPHIRE
    gTasks[taskId].tBgAnimTaskId = CreateBicycleBgAnimationTask(0, 0x4000, 0x40, 0x10);
    SetIntroPart2BgCnt(0);
#else
    gTasks[taskId].tBgAnimTaskId = CreateBicycleBgAnimationTask(1, 0x4000, 0x400, 0x10);
    SetIntroPart2BgCnt(1);
#endif
    gTasks[taskId].func = Task_Scene2_BikeRide;
}

static void Task_Scene2_BikeRide(u8 taskId)
{
    u16 offset;

    if (gIntroFrameCounter > TIMER_END_SCENE_2)
    {
        // Fade out to next scene
        BeginNormalPaletteFade(PALETTES_ALL, 16, 0, 16, RGB_WHITEALPHA);
        gTasks[taskId].func = Task_Scene2_End;
    }

    // Check for updates to player and Latias or Latios sprites
    // These states are for SpriteCB_PlayerOnBicycle and SpriteCB_Lati respectively
    if (gIntroFrameCounter == TIMER_PLAYER_DRIFT_BACK)
        gSprites[gTasks[taskId].tPlayerSpriteId].sState = 1;
    if (gIntroFrameCounter == TIMER_PLAYER_MOVE_FORWARD)
        gSprites[gTasks[taskId].tPlayerSpriteId].sState = 0;
    if (gIntroFrameCounter == TIMER_LATI_ENTER)
        gSprites[gTasks[taskId].tLatiSpriteId].sState = 1;
    if (gIntroFrameCounter == TIMER_PLAYER_MOVE_BACKWARD)
        gSprites[gTasks[taskId].tPlayerSpriteId].sState = 2;
    if (gIntroFrameCounter == TIMER_PLAYER_HOLD_POSITION)
        gSprites[gTasks[taskId].tPlayerSpriteId].sState = 3;
    if (gIntroFrameCounter == TIMER_PLAYER_EXIT)
        gSprites[gTasks[taskId].tPlayerSpriteId].sState = 4;

    offset = Sin(gTasks[taskId].tLatiTimer >> 2 & 0x7F, 48);
    gIntroCredits_MovingSceneryVOffset = offset;
    if (gTasks[taskId].tLatiTimer < 512)
        gTasks[taskId].tLatiTimer++;
#ifdef SAPPHIRE
    CycleSceneryPalette(0);
#else
    CycleSceneryPalette(1);
#endif
}

static void Task_Scene2_End(u8 taskId)
{
    if (gIntroFrameCounter > TIMER_START_SCENE_3)
    {
        DestroyTask(gTasks[taskId].tBgAnimTaskId);
        gTasks[taskId].func = Task_Scene3_Load;
    }
}

#undef tBgAnimTaskId
#undef tPlayerSpriteId
#undef tLatiSpriteId
#undef tLatiTimer

#define tAlpha        data[0]
#define tZoomDiv      data[1]
#define tZoomDivSpeed data[2]

static void Task_Scene3_Load(u8 taskId)
{
    IntroResetGpuRegs();
    LZ77UnCompVram(sIntroPokeball_Gfx, (void *)VRAM);
    LZ77UnCompVram(sIntroPokeball_Tilemap, BG_SCREEN_ADDR(8));
    LoadPalette(sIntroPokeball_Pal, BG_PLTT_ID(0), PLTT_SIZE_8BPP);
    gTasks[taskId].tAlpha = 0;
    gTasks[taskId].tZoomDiv = 0;
    gTasks[taskId].tZoomDivSpeed = 0;
    gTasks[taskId].data[3] = 0;
    PanFadeAndZoomScreen(DISPLAY_WIDTH / 2, DISPLAY_HEIGHT / 2, 0, 0);
    ResetSpriteData();
    FreeAllSpritePalettes();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);
    REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8) | BGCNT_256COLOR | BGCNT_AFF256x256;
    REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    gTasks[taskId].func = Task_Scene3_SpinPokeball;
    gIntroFrameCounter = 0;
    m4aSongNumStart(MUS_INTRO_BATTLE);
}
static void Task_Scene3_SpinPokeball(u8 taskId)
{
    gTasks[taskId].tAlpha += 0x400;

    if (gTasks[taskId].tZoomDiv <= 0x6BF)
    {
        gTasks[taskId].tZoomDiv += gTasks[taskId].tZoomDivSpeed;
        gTasks[taskId].tZoomDivSpeed++;
    }
    else
    {
        gTasks[taskId].func = Task_Scene3_WaitForBattle;
    }
    PanFadeAndZoomScreen(DISPLAY_WIDTH / 2, DISPLAY_HEIGHT / 2, 0x10000 / gTasks[taskId].tZoomDiv, gTasks[taskId].tAlpha);
    if (gIntroFrameCounter == TIMER_POKEBALL_FADE)
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
}

#undef tAlpha
#undef tZoomDiv
#undef tZoomDivSpeed

static void Task_Scene3_WaitForBattle(u8 taskId)
{
    if (gIntroFrameCounter > TIMER_START_BATTLE_STREAKS)
        gTasks[taskId].func = Task_Scene3_LoadBattleStreaks;
}

static void Task_Scene3_LoadBattleStreaks(u8 taskId)
{
    u16 i;

    IntroResetGpuRegs();
    for (i = 0; i < 32; i++)
    {
        ewram0arr[0][i] = 0;
        ewram0arr[1][i] = 17;
        ewram0arr[2][i] = 34;
    }
    DmaCopy16Defvars(3, ewram0arr, BG_CHAR_ADDR(0), 0x60);
    for (i = 0; i < 0x280; i++)
        ((u16 *)BG_SCREEN_ADDR(6))[i] = 0xF001;
    for (i = 0; i < 0x80; i++)
        ((u16 *)BG_SCREEN_ADDR(7))[i] = 0xF002;
    for (i = 0; i < 0x180; i++)
        ((u16 *)(BG_SCREEN_ADDR(7) + 0x100))[i] = 0xF000;
    for (i = 0; i < 0x80; i++)
        ((u16 *)(BG_SCREEN_ADDR(7) + 0x400))[i] = 0xF002;
    gPlttBufferUnfaded[BG_PLTT_ID(15)] = RGB_WHITE;
    gPlttBufferFaded[BG_PLTT_ID(15)] = RGB_WHITE;
    SetIntroBattleBackgroundColor(1);
    gPlttBufferUnfaded[BG_PLTT_ID(15) + 2] = RGB_BLACK;
    gPlttBufferFaded[BG_PLTT_ID(15) + 2] = RGB_BLACK;
    LZ77UnCompVram(sIntroStreaks_Gfx, BG_CHAR_ADDR(1));
    LZ77UnCompVram(sIntroStreaks_Tilemap, BG_SCREEN_ADDR(14));
    LoadPalette(sIntroStreaks_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 8;
    LoadCompressedSpriteSheet(&gSpriteSheet_IntroBattlePokeball[0]);
    LoadCompressedSpriteSheet(&gSpriteSheet_IntroBattleEffects[0]);
    LoadCompressedSpritePalette(&gSpritePalette_IntroBattlePokeball[0]);
    LoadSpritePalettes(gSpritePalettes_IntroBattleEffects);
    gTasks[taskId].func = Task_Scene3_InitBattleWindow;
}

#define tWinPos              data[0]
#define tTrainerSpriteId     data[1]
#define tSharpedoSpriteId    data[2]
#define tDuskullSpriteId     data[3]
#define tMudkipSpriteId      data[4]
#define tTorchicSpriteId     data[5]
#define tBgAnimTaskId        data[15]
#define sMatrixNum           data[1]
#define sFlipX               data[2]

static void Task_Scene3_InitBattleWindow(u8 taskId)
{
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(0, DISPLAY_HEIGHT);
    REG_WININ = WININ_WIN0_BG2 | WININ_WIN0_BG3 | WININ_WIN0_OBJ;
    REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG2 | WINOUT_WIN01_BG3 | WINOUT_WIN01_OBJ;
    REG_BG3CNT = BGCNT_PRIORITY(3)
               | BGCNT_CHARBASE(0)
               | BGCNT_SCREENBASE(6)
               | BGCNT_16COLOR
               | BGCNT_TXT256x256;
    REG_BG0CNT = BGCNT_PRIORITY(0)
               | BGCNT_CHARBASE(0)
               | BGCNT_SCREENBASE(7)
               | BGCNT_16COLOR
               | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
    gTasks[taskId].tBgAnimTaskId = CreateTask(Task_Scene3_AnimateBattleBackground, 0);
    gTasks[gTasks[taskId].tBgAnimTaskId].tState = 0;
    gTasks[taskId].tWinPos = 0;
    gTasks[taskId].func = Task_Scene3_NarrowWindow;
}

// Before the battle scene starts, the black top/bottom edges of the screen
// come inward for a more 'cinematic' look
#define NARROW_HEIGHT 32
static void Task_Scene3_NarrowWindow(u8 taskId)
{
    if (gTasks[taskId].tWinPos != NARROW_HEIGHT)
    {
        gTasks[taskId].tWinPos += 4;
        REG_WIN0V = (gTasks[taskId].tWinPos * 256) - (gTasks[taskId].tWinPos - DISPLAY_HEIGHT);
    }
    else
    {
        REG_WIN0V = WIN_RANGE(NARROW_HEIGHT, DISPLAY_HEIGHT - NARROW_HEIGHT);
        gTasks[taskId].func = Task_Scene3_EndNarrowWindow;
    }
}

static void Task_Scene3_EndNarrowWindow(u8 taskId)
{
    gTasks[taskId].func = Task_Scene3_StartPokemonBattle;
}

static void Task_Scene3_StartPokemonBattle(u8 taskId)
{
    sIntroBattleAttackEffectsFinished = 0;
    gTasks[taskId].func = Task_Scene3_PokemonBattle;
}

static void Task_Scene3_PokemonBattle(u8 taskId)
{
    u8 spriteId;

    if (gIntroFrameCounter == TIMER_SHARPEDO_ENTER)
    {
        spriteId = CreateIntroBattleMonSprite(SPECIES_SHARPEDO, 0xF0, 0xA0, 5, 1);
        gSprites[spriteId].callback = SpriteCB_IntroOpposingPokemon;
        gSprites[spriteId].sMatrixNum = 1;
        gSprites[spriteId].sFlipX = 0;
    }
    if (gIntroFrameCounter == TIMER_DUSKULL_ENTER)
    {
        spriteId = CreateIntroBattleMonSprite(SPECIES_DUSKULL, 0, 0xA0, 4, 1);
        gSprites[spriteId].callback = SpriteCB_IntroOpposingPokemon;
        gSprites[spriteId].sMatrixNum = 2;
        gSprites[spriteId].sFlipX = 1;
    }
    if (gIntroFrameCounter == TIMER_TRAINER_ENTER)
    {
        SetIntroBattleBackgroundColor(0);
        spriteId = CreateIntroTrainerSprite(sIntroCharacterGender, 0x110, 0x60, 6);
        gSprites[spriteId].callback = SpriteCB_IntroTrainer;
        gTasks[taskId].tTrainerSpriteId = spriteId;
    }
    if (gIntroFrameCounter == TIMER_TRAINER_THROW)
    {
        gTasks[gTasks[taskId].tBgAnimTaskId].tState = 4;
        gSprites[gTasks[taskId].tTrainerSpriteId].sState = 2;
    }
    if (gIntroFrameCounter == TIMER_PARTNERS_APPEAR)
    {
        gTasks[gTasks[taskId].tBgAnimTaskId].tState = 0;
        gSprites[gTasks[taskId].tTrainerSpriteId].sState = 4;
    }
    if (gIntroFrameCounter == TIMER_PARTNERS_FADE_IN)
    {
        BeginNormalPaletteFade(0xFF0000, 0, 16, 0, RGB(31, 23, 31));
    }
    if (gIntroFrameCounter == TIMER_PARTNERS_MOVE)
    {
        gSprites[gTasks[taskId].tTrainerSpriteId].sState = 5;
    }
    if (gIntroFrameCounter == TIMER_CLEAR_TRAINER_GROUP)
    {
        gSprites[gTasks[taskId].tTrainerSpriteId].sState = 6;
        gTasks[gTasks[taskId].tBgAnimTaskId].tState = 2;
    }
    if (gIntroFrameCounter == TIMER_SHARPEDO_ATTACK)
    {
        SetIntroBattleBackgroundColor(1);
        spriteId = CreateIntroBattleMonSprite(SPECIES_SHARPEDO, 0xD0, 8, 5, 1);
        gSprites[spriteId].callback = SpriteCB_IntroOpposingPokemonBattle;
        gTasks[taskId].tSharpedoSpriteId = spriteId;
        CreateIntroOpposingAttackEffect(spriteId);
    }
    if (gIntroFrameCounter == TIMER_DUSKULL_ATTACK)
    {
        spriteId = CreateIntroBattleMonSprite(SPECIES_DUSKULL, 0xF8, 0x10, 4, 1);
        gSprites[spriteId].callback = SpriteCB_IntroOpposingPokemonBattle;
        gTasks[taskId].tDuskullSpriteId = spriteId;
        CreateIntroOrbitingParticles(spriteId);
    }
    if (gIntroFrameCounter == TIMER_HIDE_OPPONENTS)
    {
        gSprites[gTasks[taskId].tSharpedoSpriteId].sState = 2;
        gSprites[gTasks[taskId].tDuskullSpriteId].sState = 2;
        gTasks[gTasks[taskId].tBgAnimTaskId].tState = 3;
    }
    if (gIntroFrameCounter == TIMER_MUDKIP_ATTACK)
    {
        SetIntroBattleBackgroundColor(0);
        spriteId = CreateIntroBattleMonSprite(SPECIES_MUDKIP, 0x20, 0x98, 0, 0);
        gSprites[spriteId].callback = SpriteCB_IntroPartnerPokemonBattle;
        gTasks[taskId].tMudkipSpriteId = spriteId;
        InitIntroMudkipAttackAnim(spriteId);
    }
    if (gIntroFrameCounter == TIMER_TORCHIC_ATTACK)
    {
        spriteId = CreateIntroBattleMonSprite(SPECIES_TORCHIC, -8, 0x90, 1, 0);
        gSprites[spriteId].callback = SpriteCB_IntroPartnerPokemonBattle;
        gTasks[taskId].tTorchicSpriteId = spriteId;
        InitIntroTorchicAttackAnim(spriteId);
    }
    if (gIntroFrameCounter == TIMER_END_PARTNER_EFFECTS)
    {
        sIntroBattleAttackEffectsFinished = 1;
        gSprites[gTasks[taskId].tMudkipSpriteId].sState = 2;
        gSprites[gTasks[taskId].tTorchicSpriteId].sState = 2;
        gTasks[gTasks[taskId].tBgAnimTaskId].tState = 0;
    }
    if (gIntroFrameCounter == TIMER_BATTLE_FLASH)
    {
        SetIntroBattleBackgroundColor(2);
        gSprites[gTasks[taskId].tSharpedoSpriteId].sState = 3;
        gSprites[gTasks[taskId].tDuskullSpriteId].sState = 3;
        gSprites[gTasks[taskId].tMudkipSpriteId].sState = 3;
        gSprites[gTasks[taskId].tTorchicSpriteId].sState = 3;
        spriteId = CreateSprite(&sSpriteTemplate_IntroBattleFlash, 0x78, 0x50, 15);
        gSprites[spriteId].invisible = TRUE;
    }
    if (gIntroFrameCounter == TIMER_BLAST_SOUND)
        PlaySE(SE_INTRO_BLAST);
    if (gIntroFrameCounter == TIMER_FADE_OUT)
        BeginNormalPaletteFade(PALETTES_ALL, 4, 0, 16, RGB_WHITEALPHA);
    if (gIntroFrameCounter == TIMER_END_MOVIE)
        gTasks[taskId].func = Task_EndIntroMovie;
}

#undef tWinPos
#undef tTrainerSpriteId
#undef tSharpedoSpriteId
#undef tDuskullSpriteId
#undef tMudkipSpriteId
#undef tTorchicSpriteId
#undef tBgAnimTaskId
#undef sMatrixNum
#undef sFlipX

static void Task_EndIntroMovie(u8 taskId)
{
    DestroyTask(taskId);
    SetMainCallback2(MainCB2_EndIntro);
}

#define tBg2Y                data[1]
#define tBg2X                data[2]
#define tScrollSpeed         data[3]
#define tTimer               data[15]

static void Task_Scene3_AnimateBattleBackground(u8 taskId)
{
#define BG2_FLAGS (BGCNT_PRIORITY(3) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(14) | BGCNT_16COLOR | BGCNT_TXT256x256)
#define DISPCNT_FLAGS (DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON)

    gTasks[taskId].tTimer++;
    switch (gTasks[taskId].tState)
    {
    case 0:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        REG_BG2CNT = 0;
        gTasks[taskId].tState = 0xFF;
        break;
    case 2:
        BeginNormalPaletteFade(0x1, 0, 16, 0, RGB_WHITEALPHA);
        REG_BG2CNT = BG2_FLAGS;
        REG_DISPCNT = DISPCNT_FLAGS;
        gTasks[taskId].tBg2Y = 0;
        gTasks[taskId].tBg2X = 0;
        gTasks[taskId].tState = 20;
        //fall through
    case 20:
        REG_BG2VOFS = gTasks[taskId].tBg2Y;
        REG_BG2HOFS = gTasks[taskId].tBg2X;
        gTasks[taskId].tBg2Y += 6;
        gTasks[taskId].tBg2X -= 8;
        break;
    case 3:
        BeginNormalPaletteFade(0x1, 0, 16, 0, RGB_WHITEALPHA);
        REG_BG2CNT = BG2_FLAGS;
        REG_DISPCNT = DISPCNT_FLAGS;
        gTasks[taskId].tBg2Y = 0;
        gTasks[taskId].tBg2X = 0;
        gTasks[taskId].tState = 0x1E;
        //fall through
    case 0x1E:
        REG_BG2VOFS = gTasks[taskId].tBg2Y;
        REG_BG2HOFS = gTasks[taskId].tBg2X;
        gTasks[taskId].tBg2Y -= 6;
        gTasks[taskId].tBg2X += 8;
        break;
    case 4:
        BeginNormalPaletteFade(0x1, 5, 0, 16, RGB(23, 31, 13));
        REG_BG2CNT = BG2_FLAGS;
        REG_DISPCNT = DISPCNT_FLAGS;
        gTasks[taskId].tBg2Y = 0;
        gTasks[taskId].tBg2X = 0;
        gTasks[taskId].tScrollSpeed = 8;
        gTasks[taskId].tState = 0x28;
        //fall through
    case 0x28:
        REG_BG2VOFS = gTasks[taskId].tBg2Y;
        REG_BG2HOFS = gTasks[taskId].tBg2X;
        gTasks[taskId].tBg2Y -= gTasks[taskId].tScrollSpeed;
        gTasks[taskId].tBg2X += gTasks[taskId].tScrollSpeed;
        if (!(gTasks[taskId].tTimer & 7) && gTasks[taskId].tScrollSpeed != 0)
            gTasks[taskId].tScrollSpeed--;
        break;
    case 0xFF:  //needed to prevent jump table optimization
        break;
    }

#undef BG2_FLAGS
#undef DISPCNT_FLAGS
}

#undef tBg2Y
#undef tBg2X
#undef tScrollSpeed
#undef tTimer

static void IntroResetGpuRegs(void)
{
    REG_DISPCNT = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
}

#define tTimer               data[1]

static void Task_AnimateGameFreakLogoBlend(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
    default:
    case 0:
        REG_BLDCNT = BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        REG_BLDALPHA = BLDALPHA_BLEND(0, 16);
        REG_BLDY = 0;
        gTasks[taskId].tTimer = 0x40;
        gTasks[taskId].tState = 1;
        break;
    case 1:
        if (gTasks[taskId].tTimer != 0)
        {
            u8 blendIndex;

            gTasks[taskId].tTimer--;
            blendIndex = gTasks[taskId].tTimer / 2;
            REG_BLDALPHA = gTitleScreenAlphaBlend[blendIndex];
        }
        else
        {
            REG_BLDALPHA = gTitleScreenAlphaBlend[0];
            gTasks[taskId].tTimer = 0x80;
            gTasks[taskId].tState++;
        }
        break;
    case 2:
        if (gTasks[taskId].tTimer != 0)
        {
            //tail merge at _0813CE0E
            gTasks[taskId].tTimer--;
        }
        else
        {
            gTasks[taskId].tTimer = 0;  //redundant?
            gTasks[taskId].tState++;
        }
        break;
    case 3:
        if (gTasks[taskId].tTimer <= 0x3D)
        {
            u8 blendIndex;

            gTasks[taskId].tTimer++;
            blendIndex = gTasks[taskId].tTimer / 2;
            REG_BLDALPHA = gTitleScreenAlphaBlend[blendIndex];
        }
        else
        {
            //_0813CDE0
            REG_BLDALPHA = gTitleScreenAlphaBlend[0x1F];
            gTasks[taskId].tTimer = 0x10;
            gTasks[taskId].tState++;
        }
        break;
    case 4:
        if (gTasks[taskId].tTimer != 0)
        {
            gTasks[taskId].tTimer--;
        }
        else
        {
            REG_BLDCNT = 0;
            REG_BLDALPHA = 0;
            REG_BLDY = 0;
            DestroyTask(taskId);
        }
        break;
    }
}

#undef tTimer

void PanFadeAndZoomScreen(u16 screenX, u16 screenY, u16 zoom, u16 alpha)
{
    struct BgAffineSrcData src;
    struct BgAffineDstData dest;

    src.texX = 0x8000;
    src.texY = 0x8000;
    src.scrX = screenX;
    src.scrY = screenY;
    src.sx = zoom;
    src.sy = zoom;
    src.alpha = alpha;
    BgAffineSet(&src, &dest, 1);
    REG_BG2PA = dest.pa;
    REG_BG2PB = dest.pb;
    REG_BG2PC = dest.pc;
    REG_BG2PD = dest.pd;
    REG_BG2X = dest.dx;
    REG_BG2Y = dest.dy;
}

static u16 CreateIntroBattleMonSprite(u16 species, s16 x, s16 y, u16 spritePicId, u8 front)
{
    const u32 *lzPaletteData;
    u8 spriteId;

    if (front)
        LoadSpecialPokePic(&gMonFrontPicTable[species], gMonFrontPicCoords[species].size, gMonFrontPicCoords[species].y_offset, (void *)EWRAM_START, gHallOfFameGfxBufferPtrs[spritePicId], species, 0, 1);
    else
        LoadSpecialPokePic(&gMonBackPicTable[species], gMonBackPicCoords[species].size, gMonBackPicCoords[species].y_offset, (void *)EWRAM_START, gHallOfFameGfxBufferPtrs[spritePicId], species, 0, 0);
    lzPaletteData = GetMonSpritePalFromSpeciesAndPersonality(species, 0, 0xFFFF);
    LoadCompressedPalette(lzPaletteData, OBJ_PLTT_ID(spritePicId), PLTT_SIZE_4BPP);
    PrepareHallOfFameMonPicSpriteTemplate(spritePicId, spritePicId);
    spriteId = CreateSprite(&gMultiuseSpriteTemplate, x, y, (spritePicId + 1) * 4);
    gSprites[spriteId].oam.paletteNum = spritePicId;
    gSprites[spriteId].oam.priority = 1;
    return spriteId;
}

static u8 CreateIntroTrainerSprite(u16 trainerPicId, u16 x, u16 y, u16 spritePicId)
{
    u8 spriteId;

    DecompressPicFromTable_2(&gTrainerBackPicTable[trainerPicId], gTrainerBackPicCoords[trainerPicId].size, gTrainerBackPicCoords[trainerPicId].y_offset, (void *)EWRAM_START, gHallOfFameGfxBufferPtrs[spritePicId], trainerPicId);
    LoadCompressedPalette(gTrainerBackPicPaletteTable[trainerPicId].data, OBJ_PLTT_ID(spritePicId), PLTT_SIZE_4BPP);
    PrepareHallOfFameTrainerPicSpriteTemplate(spritePicId, spritePicId);
    gMultiuseSpriteTemplate.anims = sAnims_IntroTrainer;
    spriteId = CreateSprite(&gMultiuseSpriteTemplate, x, y, 1);
    gSprites[spriteId].oam.paletteNum = spritePicId;
    gSprites[spriteId].oam.priority = 1;
    return spriteId;
}

static void SetIntroBattleBackgroundColor(u8 colorId)
{
    u16 color;

    switch (colorId)
    {
    default:
    case 0:
        color = RGB(22, 31, 15);
        break;
    case 1:
        color = RGB(31, 14, 12);
        break;
    case 2:
        color = RGB(12, 12, 20);
        break;
    }
    gPlttBufferUnfaded[BG_PLTT_ID(15) + 1] = color;
    gPlttBufferFaded[BG_PLTT_ID(15) + 1] = color;
}

static void SpriteCB_WaterDrop_Ripple(struct Sprite *sprite)
{
    u8 palNum;

    if (sprite->data[2] >= 192)
    {
        if (sprite->data[3] != 0)
        {
            sprite->data[3]--;
        }
        else
        {
            sprite->invisible = FALSE;
            SetOamMatrix(sprite->data[1], sprite->data[2], 0, 0, sprite->data[2]);
            sprite->data[2] = (sprite->data[2] * 95) / 100;
            palNum = (sprite->data[2] - 192) / 128 + 9;
            if (palNum > 15)
                palNum = 15;
            sprite->oam.paletteNum = palNum;
        }
    }
    else
    {
        DestroySprite(sprite);
    }
}

static void SpriteCB_WaterDropHalf(struct Sprite *sprite)
{
    if (gSprites[sprite->data[7]].data[7] != 0)
    {
        sprite->invisible = TRUE;
        sprite->x += sprite->x2;
        sprite->y += sprite->y2;
        StartSpriteAnim(sprite, DROP_ANIM_RIPPLE);
        sprite->data[2] = 1024;
        sprite->data[3] = 8 * (sprite->data[1] & 3);
        sprite->callback = SpriteCB_WaterDrop_Ripple;
        sprite->oam.shape = SPRITE_SHAPE(64x32);
        sprite->oam.size = SPRITE_SIZE(64x32);
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x32), SPRITE_SIZE(64x32), ST_OAM_AFFINE_ERASE);
    }
    else
    {
        sprite->x2 = gSprites[sprite->data[7]].x2;
        sprite->y2 = gSprites[sprite->data[7]].y2;
        sprite->x = gSprites[sprite->data[7]].x;
        sprite->y = gSprites[sprite->data[7]].y;
    }
}

static void SpriteCB_WaterDrop(struct Sprite *sprite)
{
    // Wait for sState to be modified by Task_Scene1_WaterDrops
    if (sprite->sState != 0)
        sprite->callback = SpriteCB_WaterDrop_Slide;
}

static void SpriteCB_WaterDrop_Slide(struct Sprite *sprite)
{
    if (sprite->x <= 116)
    {
        sprite->y += sprite->y2;
        sprite->y2 = 0;
        sprite->x += 4;
        sprite->x2 = -4;
        sprite->data[4] = 128;
        sprite->callback = SpriteCB_WaterDrop_ReachLeafEnd;
    }
    else
    {
        u16 scaleX;
        u16 scaleY;
        u16 slideAngle;
        s16 slideSin;
        s16 slideCos;
        s16 rotationSin;
        s16 rotationCos;
        s16 matrixA;
        s16 matrixC;
        s16 matrixB;
        s16 matrixD;
        s16 rotationOffset;

        slideAngle = sprite->data[4];
        slideSin = gSineTable[(u8)slideAngle];
        slideCos = gSineTable[(u8)(slideAngle + 64)];
        sprite->data[4] += 2;
        sprite->y2 = slideSin / 32;
        sprite->x--;
        if (sprite->x & 1)
            sprite->y++;
        rotationOffset = -slideCos / 16;
        scaleX = sprite->data[2];
        scaleY = sprite->data[3];
        rotationSin = gSineTable[(u8)(rotationOffset - 16)];
        rotationCos = gSineTable[(u8)(rotationOffset + 48)];
        matrixA = rotationCos * scaleX / 256;
        matrixC = -rotationSin * scaleY / 256;
        matrixB = rotationSin * scaleX / 256;
        matrixD = rotationCos * scaleY / 256;
        SetOamMatrix(sprite->data[1], scaleX, 0, 0, scaleY);
        SetOamMatrix(sprite->data[1] + 1, matrixA, matrixB, matrixC, matrixD);
        SetOamMatrix(sprite->data[1] + 2, matrixA, matrixB, matrixC * 2, matrixD * 2);
    }
}

static void SpriteCB_WaterDrop_ReachLeafEnd(struct Sprite *sprite)
{
    SetOamMatrix(sprite->data[1], sprite->data[6] + 64, 0, 0, sprite->data[6] + 64);
    SetOamMatrix(sprite->data[1] + 1, sprite->data[6] + 64, 0, 0, sprite->data[6] + 64);
    SetOamMatrix(sprite->data[1] + 2, sprite->data[6] + 64, 0, 0, sprite->data[6] + 64);
    if (sprite->data[4] != 64)
    {
        u16 sinIdx;
        sprite->data[4] -= 8;
        sinIdx = sprite->data[4];
        sprite->x2 = gSineTable[(u8)(sinIdx + 64)] / 64;
        sprite->y2 = gSineTable[(u8)sinIdx] / 64;
    }
    else
    {
        sprite->data[4] = 0;
        sprite->callback = SpriteCB_WaterDrop_DangleFromLeaf;
    }
}

static void SpriteCB_WaterDrop_DangleFromLeaf(struct Sprite *sprite)
{
    if (sprite->sState != 2)
    {
        s16 swingAngle;

        sprite->data[4] += 8;
        swingAngle = gSineTable[(u8)sprite->data[4]] / 16 + 64;
        sprite->x2 = gSineTable[(u8)(swingAngle + 64)] / 64;
        sprite->y2 = gSineTable[(u8)swingAngle] / 64;
    }
    else
    {
        sprite->callback = SpriteCB_WaterDrop_Fall;
    }
}

static void SpriteCB_WaterDrop_Fall(struct Sprite *sprite)
{
    if (sprite->y < sprite->data[5])
    {
        sprite->y += 4;
    }
    else
    {
        sprite->data[7] = 1;
        sprite->invisible = TRUE;
        sprite->x += sprite->x2;
        sprite->y += sprite->y2;
        StartSpriteAnim(sprite, DROP_ANIM_RIPPLE);
        sprite->data[2] = 1024;
        sprite->data[3] = 8 * (sprite->data[1] & 3);
        sprite->callback = SpriteCB_WaterDrop_Ripple;
        sprite->oam.shape = SPRITE_SHAPE(64x32);
        sprite->oam.size = SPRITE_SIZE(64x32);
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x32), SPRITE_SIZE(64x32), ST_OAM_AFFINE_ERASE);
    }
}

// Identical to SpriteCB_WaterDrop_Fall
// Used by the 2nd and 3rd water drops to skip the leaf slide
static void SpriteCB_WaterDropShort(struct Sprite *sprite)
{
    if (sprite->y < sprite->data[5])
    {
        sprite->y += 4;
    }
    else
    {
        sprite->data[7] = 1;
        sprite->invisible = TRUE;
        sprite->x += sprite->x2;
        sprite->y += sprite->y2;
        StartSpriteAnim(sprite, DROP_ANIM_RIPPLE);
        sprite->data[2] = 1024;
        sprite->data[3] = 8 * (sprite->data[1] & 3);
        sprite->callback = SpriteCB_WaterDrop_Ripple;
        sprite->oam.shape = SPRITE_SHAPE(64x32);
        sprite->oam.size = SPRITE_SIZE(64x32);
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x32), SPRITE_SIZE(64x32), ST_OAM_AFFINE_ERASE);
    }
}

static u8 CreateWaterDrop(s16 x, s16 y, u16 c, u16 d, u16 e, u8 fallImmediately)
{
    u8 spriteId;
    u8 oldSpriteId;

    // Create water drop reflection
    spriteId = CreateSprite(&sSpriteTemplate_WaterDrop, x, y, 0);
    gSprites[spriteId].sState = 0;
    gSprites[spriteId].data[7] = 0;
    gSprites[spriteId].data[1] = d;
    gSprites[spriteId].data[2] = c;
    gSprites[spriteId].data[3] = c;
    gSprites[spriteId].data[5] = e;
    gSprites[spriteId].data[6] = c;
    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    gSprites[spriteId].oam.matrixNum = d;
    CalcCenterToCornerVec(&gSprites[spriteId], SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), ST_OAM_AFFINE_ERASE);
    StartSpriteAnim(&gSprites[spriteId], DROP_ANIM_REFLECTION);
    if (!fallImmediately)
        gSprites[spriteId].callback = SpriteCB_WaterDrop; // Do full anim, for 1st drop that slides along the leaf
    else
        gSprites[spriteId].callback = SpriteCB_WaterDropShort; // Skip to drop falling into the water, for 2nd and 3rd drops
    oldSpriteId = spriteId;

    // Create water drop upper half
    // Implicitly anim number 0, DROP_ANIM_UPPER_HALF
    spriteId = CreateSprite(&sSpriteTemplate_WaterDrop, x, y, 0);
    gSprites[spriteId].data[7] = oldSpriteId;
    gSprites[spriteId].data[1] = d + 1;
    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    gSprites[spriteId].oam.matrixNum = d + 1;
    CalcCenterToCornerVec(&gSprites[spriteId], SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), ST_OAM_AFFINE_ERASE);
    gSprites[spriteId].callback = SpriteCB_WaterDropHalf;

    // Create water drop lower half
    spriteId = CreateSprite(&sSpriteTemplate_WaterDrop, x, y, 0);
    gSprites[spriteId].data[7] = oldSpriteId;
    gSprites[spriteId].data[1] = d + 2;
    StartSpriteAnim(&gSprites[spriteId], DROP_ANIM_LOWER_HALF);
    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_DOUBLE;
    gSprites[spriteId].oam.matrixNum = d + 2;
    CalcCenterToCornerVec(&gSprites[spriteId], SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), ST_OAM_AFFINE_ERASE);
    gSprites[spriteId].callback = SpriteCB_WaterDropHalf;

    SetOamMatrix(d, c + 32, 0, 0, c + 32);
    SetOamMatrix(d + 1, c + 32, 0, 0, c + 32);
    SetOamMatrix(d + 2, c + 32, 0, 0, 2 * (c + 32));

    return oldSpriteId;
}

// State is handled by Task_Scene2_BikeRide
static void SpriteCB_PlayerOnBicycle(struct Sprite *sprite)
{
    // Adjust x position
    switch (sprite->sState)
    {
    case 0:
        // Move forwards
        StartSpriteAnimIfDifferent(sprite, 0);
        sprite->x--;
        break;
    case 1:
        // Drift backwards slowly
        StartSpriteAnimIfDifferent(sprite, 0);
        if (gIntroFrameCounter & 7)
            return;
        sprite->x++;
        break;
    case 2:
        // Move backwards
        StartSpriteAnimIfDifferent(sprite, 2);
        if (sprite->x <= 120 || (gIntroFrameCounter & 7))
            sprite->x++;
        break;
    case 3:
        // Bike in place
        StartSpriteAnimIfDifferent(sprite, 3);
        break;
    case 4:
        // Exit to the left
        StartSpriteAnimIfDifferent(sprite, 0);
        if (sprite->x > -32)
            sprite->x -= 2;
        break;
    }

    if (gIntroFrameCounter & 7)
        return;

    // Adjust y position
    if (sprite->y2 != 0)
    {
        // Return to neutral after wobble
        sprite->y2 = 0;
    }
    else
    {
        // Random wobble on y axis
        switch (Random() & 3)
        {
        case 0:
            sprite->y2 = -1;
            break;
        case 1:
            sprite->y2 = 1;
            break;
        case 2:
        case 3:
            sprite->y2 = 0;
            break;
        }
    }
}

#define sSinIdx data[1]

// Movement is started by setting state to 1 in Task_Scene2_BikeRide
static void SpriteCB_Lati(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
        break;
    case 1:
        if (sprite->x2 + sprite->x < 304)
            sprite->x2 += 8;
        else
            sprite->sState = 2;
        break;
    case 2:
        if (sprite->x2 + sprite->x > 120)
            sprite->x2 -= 1;
        else
            sprite->sState = 3;
        break;
    case 3:
        if (sprite->x2 > 0)
            sprite->x2 -= 2;
        break;
    }
    sprite->y2 = Sin((u8)sprite->sSinIdx, 8) - gIntroCredits_MovingSceneryVOffset;
    sprite->sSinIdx += 4;
}

#undef sSinIdx

#define sBlendTaskId         data[0]

static void SpriteCB_LogoLetter(struct Sprite *sprite)
{
    if (gTasks[sprite->sBlendTaskId].tState == 0)
    {
        sprite->invisible = TRUE;
    }
    else if (gTasks[sprite->sBlendTaskId].tState != 4)
    {
        sprite->invisible = FALSE;
    }
    else
    {
        DestroySprite(sprite);
    }
}

static u8 CreateGameFreakLogoSprites(s16 x, s16 y, u8 blendTaskId)
{
    u8 spriteId;
    u16 i;

    // Create "Game Freak" letters
    for (i = 0; i < NUM_GF_LETTERS; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_GameFreakLetter, sGameFreakLetterData[i][1] + x, y - 4, 0);
        gSprites[spriteId].sBlendTaskId = blendTaskId;
        StartSpriteAnim(&gSprites[spriteId], sGameFreakLetterData[i][0]);
    }

    // Create "Presents" letters
    for (i = 0; i < ARRAY_COUNT(sPresentsLetterData); i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_PresentsLetter, sPresentsLetterData[i][1] + x, y + 12, 0);
        gSprites[spriteId].sBlendTaskId = blendTaskId;
        StartSpriteAnim(&gSprites[spriteId], sPresentsLetterData[i][0]);
    }

    // Create Game Freak logo
    spriteId = CreateSprite(&sSpriteTemplate_GameFreakLogo, 120, y - 4, 0);
    gSprites[spriteId].sBlendTaskId = blendTaskId;

    return spriteId;
}

#undef sBlendTaskId

#define sScale   data[1]
#define sRot     data[2]
#define sPos     data[3]
#define sTimer   data[7]

static void SpriteCB_LatiSilhouette(struct Sprite *sprite)
{
    sprite->sTimer++;

    switch (sprite->sState)
    {
    case 0:
    default:
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = 1;
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x32), SPRITE_SIZE(64x32), ST_OAM_AFFINE_DOUBLE);
        sprite->invisible = FALSE;
        sprite->sState = 1;
        sprite->sScale = 128;
        sprite->sRot = -24;
        sprite->sPos = 0;
        break;
    case 1:
    {
        s16 sin;
        s16 cos;
        s16 a;
        s16 b;
        s16 c;
        s16 d;

        if (sprite->sPos < 0x50)
        {
            sprite->y2 = -Sin((u8)sprite->sPos, 0x78);
            sprite->x2 = -Sin((u8)sprite->sPos, 0x8C);
            if (sprite->sPos > 64)
                sprite->oam.priority = 3;
        }
        sin = gSineTable[(u8)sprite->sRot];
        cos = gSineTable[(u8)(sprite->sRot + 64)];
        d =  cos * sprite->sScale / 256;
        c = -sin * sprite->sScale / 256;
        b =  sin * sprite->sScale / 256;
        a  = cos * sprite->sScale / 256;

        SetOamMatrix(1, a, b, c, d);

        if (sprite->sScale < 0x100)
            sprite->sScale += 8;
        else
            sprite->sScale += 32;
        if (sprite->sRot < 0x18)
            sprite->sRot += 1;
        if (sprite->sPos < 64)
            sprite->sPos += 2;
        else if (!(sprite->sTimer & 3))
            sprite->sPos += 1;
        break;
    }
    }
}

#undef sScale
#undef sRot
#undef sPos
#undef sTimer

#define sMatrixNum           data[1]
#define sFlipX               data[2]
#define sDelay               data[3]
#define sScale               data[3] // Re-used after the delay
#define sMoveTimer           data[4]
#define sTorchicBallId       data[6]
#define sMudkipBallId        data[7]
#define sTorchicSpriteId     data[6]
#define sMudkipSpriteId      data[7]

static void SpriteCB_IntroOpposingPokemon(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
    default:
        if (sprite->sFlipX != 0)
            sprite->hFlip = TRUE;
        else
            sprite->hFlip = FALSE;
        sprite->sState = 1;
        //fall through
    case 1:
        if (sprite->y > 96)
        {
            sprite->y -= 4;
            if (sprite->sFlipX != 0)
                sprite->x += 2;
            else
                sprite->x -= 2;
        }
        else
        {
            sprite->sState++;
            sprite->sDelay = 8;
        }
        break;
    case 2:
        if (sprite->sDelay != 0)
        {
            sprite->sDelay--;
        }
        else
        {
            sprite->sState++;
            sprite->sScale = 0;  //redundant?
        }
        break;
    case 3:
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = sprite->sMatrixNum;
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x64), SPRITE_SIZE(64x64), ST_OAM_AFFINE_DOUBLE);
        if (sprite->sFlipX != 0)
            SetOamMatrix(sprite->sMatrixNum, -256, 0, 0, 256);
        else
            SetOamMatrix(sprite->sMatrixNum, 256, 0, 0, 256);
        sprite->sState++;
        sprite->sMoveTimer = 0;
        break;
    case 4:
        sprite->sMoveTimer++;
        if (sprite->y + sprite->y2 > -32
         && sprite->x + sprite->x2 > -64)
        {
            u16 scale;

            sprite->y2 = -(sprite->sMoveTimer * sprite->sMoveTimer) / 8;
            if (sprite->sFlipX != 0)
                sprite->x2 += sprite->sMoveTimer;
            else
                sprite->x2 -= sprite->sMoveTimer;
            if (sprite->sScale < 128)
                sprite->sScale += 8;
            scale = 256 - sprite->sScale;
            if (sprite->sFlipX != 0)
                SetOamMatrix(sprite->sMatrixNum, -scale, 0, 0, scale);
            else
                SetOamMatrix(sprite->sMatrixNum, scale, 0, 0, scale);
        }
        else
        {
            DestroySprite(sprite);
        }
    }
}

static void SpriteCB_IntroPartnerPokemon(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
    default:
        sprite->invisible = FALSE;
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->oam.matrixNum = sprite->sMatrixNum;
        sprite->sScale = 2048;
        sprite->sState = 1;
        //fall through
    case 1:
        if (sprite->sScale > 256)
        {
            sprite->sScale -= 128;
            if (sprite->sFlipX != 0)
                SetOamMatrix(sprite->sMatrixNum, -sprite->sScale, 0, 0, sprite->sScale);
            else
                SetOamMatrix(sprite->sMatrixNum, sprite->sScale, 0, 0, sprite->sScale);
        }
        else
        {
            if (sprite->sFlipX != 0)
                SetOamMatrix(sprite->sMatrixNum, -256, 0, 0, 256);
            else
                SetOamMatrix(sprite->sMatrixNum, 256, 0, 0, 256);
            sprite->sState++;
        }
        break;
    case 2:
        break;
    case 3:
        sprite->sMoveTimer++;
        sprite->y2 = sprite->sMoveTimer * sprite->sMoveTimer / 32;
        if (sprite->sFlipX != 0)
            sprite->x2 = sprite->sMoveTimer / 4;
        else
            sprite->x2 = -(sprite->sMoveTimer / 4);
        break;
    }
}

static void SpriteCB_IntroTrainer(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
    default:
        if (sprite->x > 40)
        {
            sprite->x -= 4;
        }
        else
        {
            StartSpriteAnim(sprite, 1);
            sprite->sTorchicBallId = CreateSprite(&sSpriteTemplate_IntroFlyingPokeball, 16, 104, 100);
            sprite->sMudkipBallId = CreateSprite(&sSpriteTemplate_IntroFlyingPokeball, 12, 106, 101);
            sprite->sState = 1;
        }
        break;
    case 1:
        break;
    case 2:
        StartSpriteAnim(sprite, 2);
        gSprites[sprite->sTorchicBallId].sState = 1;
        gSprites[sprite->sMudkipBallId].sState = 2;
        sprite->sState++;
        break;
    case 3:
        if (sprite->y > 160)
        {
            sprite->invisible = TRUE;
            sprite->sState = 1;
        }
        else
        {
            sprite->y += 2;
            sprite->x--;
        }
        break;
    case 4:
    {
        s16 ballY, ballX;

        ballX = gSprites[sprite->sTorchicBallId].x + gSprites[sprite->sTorchicBallId].x2;
        ballY = gSprites[sprite->sTorchicBallId].y + gSprites[sprite->sTorchicBallId].y2;
        DestroySprite(&gSprites[sprite->sTorchicBallId]);
        sprite->sTorchicSpriteId = CreateIntroBattleMonSprite(SPECIES_TORCHIC, ballX, ballY, 2, 1);
        gSprites[sprite->sTorchicSpriteId].callback = SpriteCB_IntroPartnerPokemon;
        gSprites[sprite->sTorchicSpriteId].invisible = TRUE;
        gSprites[sprite->sTorchicSpriteId].sMatrixNum = 1;
        gSprites[sprite->sTorchicSpriteId].sFlipX = 1;
        CreateIntroBurstParticles(ballX, ballY);

        ballX = gSprites[sprite->sMudkipBallId].x + gSprites[sprite->sMudkipBallId].x2;
        ballY = gSprites[sprite->sMudkipBallId].y + gSprites[sprite->sMudkipBallId].y2;
        DestroySprite(&gSprites[sprite->sMudkipBallId]);
        sprite->sMudkipSpriteId = CreateIntroBattleMonSprite(SPECIES_MUDKIP, ballX, ballY, 3, 1);
        gSprites[sprite->sMudkipSpriteId].callback = SpriteCB_IntroPartnerPokemon;
        gSprites[sprite->sMudkipSpriteId].invisible = TRUE;
        gSprites[sprite->sMudkipSpriteId].sMatrixNum = 2;
        gSprites[sprite->sMudkipSpriteId].sFlipX = 0;
        CreateIntroBurstParticles(ballX, ballY);

        BeginNormalPaletteFade(0xFF0000, 0, 16, 16, RGB(31, 23, 31));
        sprite->sState = 1;
        break;
    }
    case 5:
        gSprites[sprite->sTorchicSpriteId].sState = 3;
        gSprites[sprite->sMudkipSpriteId].sState = 3;
        break;
    case 6:
        DestroySprite(&gSprites[sprite->sTorchicSpriteId]);
        DestroySprite(&gSprites[sprite->sMudkipSpriteId]);
        DestroySprite(sprite);
        break;
    }
}

#undef sMatrixNum
#undef sFlipX
#undef sDelay
#undef sScale
#undef sMoveTimer
#undef sTorchicBallId
#undef sMudkipBallId
#undef sTorchicSpriteId
#undef sMudkipSpriteId

#define sTimer               data[1]
#define sStartX              data[6]
#define sStartY              data[7]

static void SpriteCB_IntroOpposingPokemonBattle(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
    default:
        if (sprite->x2 > -56)
        {
            sprite->x2 -= 8;
            sprite->y2 += 6;
        }
        else
        {
            sprite->sStartX = sprite->x;
            sprite->sStartY = sprite->y;
            sprite->x += sprite->x2;
            sprite->y += sprite->y2;
            sprite->x2 = 0;
            sprite->y2 = 0;
            sprite->sState = 1;
            sprite->sTimer = 0;
        }
        break;
    case 1:
        if (!(sprite->sTimer & 1))
        {
            if (sprite->sTimer & 2)
            {
                sprite->x2 = -1;
                sprite->y2 = 1;
            }
            else
            {
                sprite->x2 = 0;
                sprite->y2 = 0;
            }
        }
        sprite->sTimer++;
        break;
    case 2:
        sprite->invisible = TRUE;
        sprite->x = sprite->sStartX;
        sprite->y = sprite->sStartY;
        sprite->x2 = 0;
        sprite->y2 = 0;
        break;
    case 3:
        sprite->invisible = FALSE;
        sprite->sTimer++;
        //fall through
    case 4:
        if (sprite->x2 > -56)
        {
            sprite->x2 -= 4;
            sprite->y2 += 3;
        }
        else
        {
            sprite->x += sprite->x2;
            sprite->y += sprite->y2;
            sprite->x2 = 0;
            sprite->y2 = 0;
            sprite->sState = 1;
        }
        break;
    }
}

static void SpriteCB_IntroPartnerPokemonBattle(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
    default:
        if (sprite->x2 < 56)
        {
            sprite->x2 += 8;
            sprite->y2 -= 6;
        }
        else
        {
            sprite->sStartX = sprite->x;
            sprite->sStartY = sprite->y;
            sprite->x += sprite->x2;
            sprite->y += sprite->y2;
            sprite->x2 = 0;
            sprite->y2 = 0;
            sprite->sState = 1;
            sprite->sTimer = 0;
        }
        break;
    case 1:
        if (!(sprite->sTimer & 1))
        {
            if (sprite->sTimer & 2)
            {
                sprite->x2 = 1;
                sprite->y2 = -1;
            }
            else
            {
                sprite->x2 = 0;
                sprite->y2 = 0;
            }
        }
        sprite->sTimer++;
        break;
    case 2:
        sprite->invisible = TRUE;
        sprite->x = sprite->sStartX;
        sprite->y = sprite->sStartY;
        sprite->x2 = 0;
        sprite->y2 = 0;
        break;
    case 3:
        sprite->invisible = FALSE;
        sprite->sTimer++;
        //fall through
    case 4:
        if (sprite->x2 < 56)
        {
            sprite->x2 += 4;
            sprite->y2 -= 3;
        }
        else
        {
            sprite->x += sprite->x2;
            sprite->y += sprite->y2;
            sprite->x2 = 0;
            sprite->y2 = 0;
            sprite->sState = 1;
        }
        break;
    }
}

#undef sTimer
#undef sStartX
#undef sStartY

#define sSinIdx              data[2]
#define sRot                 data[3]
#define sRotSpeed            data[4]
#define sTimer               data[7]

static void SpriteCB_IntroFlyingPokeball(struct Sprite *sprite)
{
    u16 sinVal, cosVal;

    sprite->sTimer++;
    switch (sprite->sState)
    {
    case 0:
    default:
        break;
    case 1:
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->oam.matrixNum = 1;
        sprite->sState = 10;
        sprite->sRotSpeed = 36;
        //fall through
    case 10:
        if (sprite->x <= 144)
        {
            sprite->x += 4;
            sprite->y -= 1;
            sprite->y2 = -Sin((u8)sprite->sSinIdx, 24);
            sprite->sSinIdx += 4;
        }
        sprite->sRot -= sprite->sRotSpeed;
        if ((sprite->sTimer & 1) && sprite->sRotSpeed != 0)
            sprite->sRotSpeed--;
        sinVal = gSineTable[(u8)sprite->sRot];
        cosVal = gSineTable[(u8)(sprite->sRot + 64)];
        SetOamMatrix(1, cosVal, sinVal, -sinVal, cosVal);
        break;
    case 2:
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->oam.matrixNum = 2;
        sprite->sState = 20;
        sprite->sRotSpeed = 36;
        //fall through
    case 20:
        if (sprite->x <= 96)
        {
            sprite->x += 3;
            sprite->y -= 1;
            sprite->y2 = -Sin((u8)sprite->sSinIdx, 24);
            sprite->sSinIdx += 4;
        }
        sprite->sRot -= sprite->sRotSpeed;
        if ((sprite->sTimer & 1) && sprite->sRotSpeed != 0)
            sprite->sRotSpeed--;
        sinVal = gSineTable[(u8)sprite->sRot];
        cosVal = gSineTable[(u8)(sprite->sRot + 64)];
        SetOamMatrix(2, cosVal, sinVal, -sinVal, cosVal);
        break;
    }
}

#undef sSinIdx
#undef sRot
#undef sRotSpeed
#undef sTimer

#define sParticleId          data[0]
#define sRotSpeed            data[1]
#define sRadiusAngle         data[2]
#define sRot                 data[3]
#define sTimer               data[7]

static void SpriteCB_IntroBurstParticle(struct Sprite *sprite)
{
    u16 radius;
    u16 sinVal;
    u16 cosVal;

    sprite->sTimer++;
    if (sprite->sTimer & 1)
        sprite->invisible = FALSE;
    else
        sprite->invisible = TRUE;
    if (sprite->sRadiusAngle >= 64)
    {
        DestroySprite(sprite);
        return;
    }
    sprite->sRadiusAngle += 2;
    radius = Sin((u8)sprite->sRadiusAngle, 40);
    sprite->x2 = Cos((u8)(sprite->sParticleId * 32), radius);
    sprite->y2 = Sin((u8)(sprite->sParticleId * 32), radius);
    if (sprite->sParticleId == 0)
    {
        sprite->sRot -= sprite->sRotSpeed;
        if ((sprite->sTimer & 1) && sprite->sRotSpeed != 0)
            sprite->sRotSpeed--;
        sinVal = gSineTable[(u8)sprite->sRot];
        cosVal = gSineTable[(u8)(sprite->sRot + 64)];
        SetOamMatrix(16, cosVal, sinVal, -sinVal, cosVal);
    }
}

static void CreateIntroBurstParticles(u16 x, u16 y)
{
    u8 i;
    u8 spriteId;

    for (i = 0; i < 8; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_IntroBurstParticle, x, y, 0);
        gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
        gSprites[spriteId].oam.matrixNum = 16;
        gSprites[spriteId].sParticleId = i;
        gSprites[spriteId].sRotSpeed = 32;
    }
}

#undef sParticleId
#undef sRotSpeed
#undef sRadiusAngle
#undef sRot
#undef sTimer

#define sMonSpriteId     data[0]
#define sTimer           data[7]

#define sSpawnOffsetX    data[1]
#define sSpawnOffsetY    data[2]
#define sParticleEndY    data[3]
#define sScaleAngle      data[6]

#define sWaveAngle       data[1]
#define sEndY            data[2]
#define sTravelAngle     data[3]
#define sStartX          data[4]
#define sStartY          data[5]
#define sDistance        data[6]

#define sOrbitAngle      data[1]
#define sBobAngle        data[2]
#define sOrbitRadius     data[3]

static void SpriteCB_IntroAttackParticle(struct Sprite *sprite)
{
    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        sprite->invisible = gSprites[sprite->sMonSpriteId].invisible;
        if (sprite->sTimer < 12)
            sprite->sTimer++;
        sprite->sDistance += 4;
        sprite->x = sprite->sStartX + gSineTable[(u8)(sprite->sTravelAngle + 64)] * sprite->sDistance / 256;
        //This useless '+ 0' is needed to make the asm match
        sprite->y = sprite->sStartY + gSineTable[(u8)(sprite->sTravelAngle + 0)] * sprite->sDistance / 256;
        sprite->y2 = gSineTable[(u8)(sprite->sWaveAngle + 0)] * sprite->sTimer / 256;
        sprite->sWaveAngle += 16;
        if (sprite->y > sprite->sEndY)
            DestroySprite(sprite);
    }
}

static void SpriteCB_IntroAttackParticleSpawner(struct Sprite *sprite)
{
    u8 spriteId;
    u8 i;
    s16 particleX;
    s16 particleY;

    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        sprite->sTimer++;
        sprite->invisible = TRUE;
        if (gSprites[sprite->sMonSpriteId].sState == 1 && !(sprite->sTimer & 3))
        {
            particleX = sprite->sSpawnOffsetX + gSprites[sprite->sMonSpriteId].x;
            particleY = sprite->sSpawnOffsetY + gSprites[sprite->sMonSpriteId].y;
            for (i = 0; i < 3; i++)
            {
                u8 subpriority = gSprites[sprite->sMonSpriteId].subpriority - 1;
                //Make redundant copies of these variables to get the asm to match
                s16 spriteX = particleX;
                s16 spriteY = particleY;

                spriteId = CreateSprite(&sSpriteTemplate_IntroAttackParticle, spriteX, spriteY, subpriority);
                if (spriteId != MAX_SPRITES)
                {
                    gSprites[spriteId].sMonSpriteId = sprite->sMonSpriteId;
                    gSprites[spriteId].sWaveAngle = (((sprite->sTimer >> 2) & 7) << 5) + i * 85;
                    gSprites[spriteId].sEndY = sprite->sParticleEndY;
                    gSprites[spriteId].sTravelAngle = 104;
                    gSprites[spriteId].sStartX = particleX;
                    gSprites[spriteId].sStartY = particleY;
                    gSprites[spriteId].sDistance = 0;
                }
            }
        }
    }
}

static void CreateIntroOpposingAttackEffect(u8 monSpriteId)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_IntroAttackParticleSpawner, 0, 0, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].sMonSpriteId = monSpriteId;
        gSprites[spriteId].sSpawnOffsetX = -12;
        gSprites[spriteId].sSpawnOffsetY = 0;
        gSprites[spriteId].sParticleEndY = 136;
    }
}

static void SpriteCB_IntroOrbitingParticle(struct Sprite *sprite)
{
    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        sprite->invisible = gSprites[sprite->sMonSpriteId].invisible;
        sprite->sTimer++;
        if (sprite->sOrbitRadius < 40)
            sprite->sOrbitRadius += 2;
        //This useless '+ 0' is needed to make the asm match
        sprite->x = gSprites[sprite->sMonSpriteId].x + gSprites[sprite->sMonSpriteId].x2 + gSineTable[(u8)(sprite->sOrbitAngle + 64)] * sprite->sOrbitRadius / 256;
        sprite->y = gSprites[sprite->sMonSpriteId].y + gSprites[sprite->sMonSpriteId].y2 + gSineTable[(u8)(sprite->sOrbitAngle + 0)] * sprite->sOrbitRadius / 512;
        sprite->sOrbitAngle += 2;
        sprite->y2 = gSineTable[(u8)(sprite->sBobAngle + 0)] / 32;
        sprite->sBobAngle += 8;
        if ((sprite->sOrbitAngle & 0xFF) < 128)
            sprite->subpriority = gSprites[sprite->sMonSpriteId].subpriority - 1;
        else
            sprite->subpriority = gSprites[sprite->sMonSpriteId].subpriority + 1;
    }
}

static void CreateIntroOrbitingParticles(u8 monSpriteId)
{
    u8 i;
    u8 spriteId;

    for (i = 0; i < 8; i++)
    {
        spriteId = CreateSprite(&sSpriteTemplate_IntroOrbitingParticle, gSprites[monSpriteId].x, gSprites[monSpriteId].y, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].sMonSpriteId = monSpriteId;
            gSprites[spriteId].sOrbitAngle = i * 32;
        }
    }
}

static void SpriteCB_IntroTorchicAttackParticle(struct Sprite *sprite)
{
    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        u8 scaleIndex;
        u16 matrixNum;

        sprite->invisible = gSprites[sprite->sMonSpriteId].invisible;
        sprite->sTimer++;
        sprite->sDistance += 8;
        sprite->x = sprite->sStartX + gSineTable[(u8)(sprite->sTravelAngle + 64)] * sprite->sDistance / 256;
        sprite->y = sprite->sStartY + gSineTable[(u8)(sprite->sTravelAngle + 0)] * sprite->sDistance / 256;
        scaleIndex = sprite->sDistance / 16;
        if (scaleIndex > 9)
            scaleIndex = 9;
        matrixNum = (scaleIndex + 18) & 31;
        sprite->oam.matrixNum = matrixNum;
        if (sprite->sDistance > 160)
            DestroySprite(sprite);
    }
}

static void SpriteCB_IntroTorchicAttackSpawner(struct Sprite *sprite)
{
    bool32 isOddFrame;
    s16 particleX, particleY;
    u8 spriteId;

    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        sprite->sTimer++;
        sprite->invisible = TRUE;
        if (gSprites[sprite->sMonSpriteId].sState == 1)
        {
            isOddFrame = (sprite->sTimer & 1);
            if (!isOddFrame)
            {
                particleX = sprite->sSpawnOffsetX + gSprites[sprite->sMonSpriteId].x;
                particleY = sprite->sSpawnOffsetY + gSprites[sprite->sMonSpriteId].y;
                spriteId = CreateSprite(&sSpriteTemplate_IntroTorchicAttackParticle, particleX, particleY, gSprites[sprite->sMonSpriteId].subpriority + 1);
                if (spriteId != MAX_SPRITES)
                {
                    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                    gSprites[spriteId].oam.matrixNum = 18;
                    CalcCenterToCornerVec(&gSprites[spriteId], SPRITE_SHAPE(16x16), SPRITE_SIZE(16x16), ST_OAM_AFFINE_DOUBLE);
                    gSprites[spriteId].sMonSpriteId = sprite->sMonSpriteId;
                    gSprites[spriteId].sTravelAngle = sTorchicAttackParticleAngles[(sprite->sTimer >> 1) & 7];
                    gSprites[spriteId].sStartX = particleX;
                    gSprites[spriteId].sStartY = particleY;
                    gSprites[spriteId].sDistance = isOddFrame;
                }
            }
        }
    }
}

static void InitIntroTorchicAttackAnim(u8 monSpriteId)
{
    u8 spriteId;
    u8 i;

    spriteId = CreateSprite(&sSpriteTemplate_IntroTorchicAttackSpawner, 0, 0, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].sMonSpriteId = monSpriteId;
        gSprites[spriteId].sSpawnOffsetX = 0;
        gSprites[spriteId].sSpawnOffsetY = 8;
        gSprites[spriteId].sParticleEndY = 24;
    }
    for (i = 0; i < 10; i++)
    {
        SetOamMatrix(18 + i, sTorchicAttackParticleScales[i], 0, 0, sTorchicAttackParticleScales[i]);
    }
}

static void SpriteCB_IntroMudkipAttackParticle(struct Sprite *sprite)
{
    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        sprite->invisible = gSprites[sprite->sMonSpriteId].invisible;
        sprite->sTimer += 1;
        sprite->sDistance += 8;
        sprite->x = sprite->sStartX + gSineTable[(u8)(sprite->sTravelAngle + 64)] * sprite->sDistance / 256;
        sprite->y = sprite->sStartY + gSineTable[(u8)(sprite->sTravelAngle + 0)] * sprite->sDistance / 256;
        sprite->y2 = gSineTable[(u8)(sprite->sWaveAngle + 0)] / 64;
        sprite->sWaveAngle += 16;
        if (sprite->y < sprite->sEndY)
            DestroySprite(sprite);
    }
}

static void SpriteCB_IntroMudkipAttackSpawner(struct Sprite *sprite)
{
    bool32 isOddFrame;
    s16 particleX, particleY;
    u8 spriteId;
    u16 scale;

    if (sIntroBattleAttackEffectsFinished != 0)
    {
        DestroySprite(sprite);
    }
    else
    {
        sprite->sTimer++;
        sprite->invisible = TRUE;
        if (gSprites[sprite->sMonSpriteId].sState == 1)
        {
            isOddFrame = sprite->sTimer & 1;
            if (!isOddFrame)
            {
                particleX = sprite->sSpawnOffsetX + gSprites[sprite->sMonSpriteId].x;
                particleY = sprite->sSpawnOffsetY + gSprites[sprite->sMonSpriteId].y;
                spriteId = CreateSprite(&sSpriteTemplate_IntroMudkipAttackParticle, particleX, particleY, gSprites[sprite->sMonSpriteId].subpriority + 1);
                if (spriteId != MAX_SPRITES)
                {
                    gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                    gSprites[spriteId].oam.matrixNum = 17;
                    CalcCenterToCornerVec(&gSprites[spriteId], SPRITE_SHAPE(16x16), SPRITE_SIZE(16x16), ST_OAM_AFFINE_DOUBLE);
                    gSprites[spriteId].sMonSpriteId = sprite->sMonSpriteId;
                    gSprites[spriteId].sWaveAngle = ((sprite->sTimer >> 2) & 7) << 5;
                    gSprites[spriteId].sEndY = sprite->sParticleEndY;
                    gSprites[spriteId].sTravelAngle = 232;
                    gSprites[spriteId].sStartX = particleX;
                    gSprites[spriteId].sStartY = particleY;
                    gSprites[spriteId].sDistance = isOddFrame;
                }
            }
            if (sprite->sScaleAngle < 112)
                sprite->sScaleAngle += 4;
        }
        scale = 256 - gSineTable[(u8)sprite->sScaleAngle] / 2;
        SetOamMatrix(17, scale, 0, 0, scale);
    }
}

static void InitIntroMudkipAttackAnim(u8 monSpriteId)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_IntroMudkipAttackSpawner, 0, 0, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].sMonSpriteId = monSpriteId;
        gSprites[spriteId].sSpawnOffsetX = 0;
        gSprites[spriteId].sSpawnOffsetY = 12;
        gSprites[spriteId].sParticleEndY = 24;
    }
}

#undef sMonSpriteId
#undef sTimer
#undef sDistance
#undef sStartX
#undef sTravelAngle
#undef sStartY
#undef sWaveAngle
#undef sEndY
#undef sSpawnOffsetX
#undef sSpawnOffsetY
#undef sParticleEndY
#undef sOrbitRadius
#undef sOrbitAngle
#undef sBobAngle
#undef sScaleAngle

#define sScaleAngle          data[1]
#define sTimer               data[7]

static void SpriteCB_IntroBattleFlash(struct Sprite *sprite)
{
    u16 scale;
    switch (sprite->sState)
    {
    case 0:
    default:
        sprite->invisible = FALSE;
        sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
        sprite->oam.matrixNum = 18;
        CalcCenterToCornerVec(sprite, SPRITE_SHAPE(64x64), SPRITE_SIZE(64x64), ST_OAM_AFFINE_DOUBLE);
        sprite->sScaleAngle = 0;
        sprite->sState = 1;
        //fall through
    case 1:
        sprite->sTimer++;
        if (sprite->sTimer & 1)
        {
            sprite->invisible = TRUE;
        }
        else
        {
            sprite->invisible = FALSE;
            if (sprite->sScaleAngle < 64)
                sprite->sScaleAngle++;
        }
        scale = 256 - gSineTable[(u8)sprite->sScaleAngle] / 2;
        SetOamMatrix(18, scale, 0, 0, scale);
        break;
    }
}

#undef sScaleAngle
#undef sTimer
