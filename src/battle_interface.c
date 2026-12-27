#include "global.h"
#include "battle.h"
#include "pokemon.h"
#include "battle_interface.h"
#include "graphics.h"
#include "sprite.h"
#include "string_util.h"
#include "text.h"
#include "sound.h"
#include "decompress.h"
#include "task.h"
#include "battle_message.h"
#include "pokedex.h"
#include "palette.h"
#include "safari_zone.h"
#include "battle_anim.h"
#include "pokemon_summary_screen.h"
#include "battle_gfx_sfx_util.h"
#include "new_game.h"
#include "ewram.h"
#include "constants/battle_anim.h"
#include "constants/songs.h"

enum
{   // Corresponds to gHealthboxElementsGfxTable in graphics.c
    // These are indexes into the tables, which are filled with 8x8 square pixel data.
    HEALTHBOX_GFX_0, //hp bar [black section]
    HEALTHBOX_GFX_1, //hp bar "H"
    HEALTHBOX_GFX_2, //hp bar "P"
    HEALTHBOX_GFX_HP_BAR_GREEN, //hp bar [0 pixels]
    HEALTHBOX_GFX_4,  //hp bar [1 pixels]
    HEALTHBOX_GFX_5,  //hp bar [2 pixels]
    HEALTHBOX_GFX_6,  //hp bar [3 pixels]
    HEALTHBOX_GFX_7,  //hp bar [4 pixels]
    HEALTHBOX_GFX_8,  //hp bar [5 pixels]
    HEALTHBOX_GFX_9,  //hp bar [6 pixels]
    HEALTHBOX_GFX_10, //hp bar [7 pixels]
    HEALTHBOX_GFX_11, //hp bar [8 pixels]
    HEALTHBOX_GFX_12, //exp bar [0 pixels]
    HEALTHBOX_GFX_13, //exp bar [1 pixels]
    HEALTHBOX_GFX_14, //exp bar [2 pixels]
    HEALTHBOX_GFX_15, //exp bar [3 pixels]
    HEALTHBOX_GFX_16, //exp bar [4 pixels]
    HEALTHBOX_GFX_17, //exp bar [5 pixels]
    HEALTHBOX_GFX_18, //exp bar [6 pixels]
    HEALTHBOX_GFX_19, //exp bar [7 pixels]
    HEALTHBOX_GFX_20, //exp bar [8 pixels]
    HEALTHBOX_GFX_STATUS_PSN_BATTLER0,  //status psn "(P"
    HEALTHBOX_GFX_22,                   //status psn "SN"
    HEALTHBOX_GFX_23,                   //status psn "|)"
    HEALTHBOX_GFX_STATUS_PRZ_BATTLER0,  //status prz
    HEALTHBOX_GFX_25,
    HEALTHBOX_GFX_26,
    HEALTHBOX_GFX_STATUS_SLP_BATTLER0,  //status slp
    HEALTHBOX_GFX_28,
    HEALTHBOX_GFX_29,
    HEALTHBOX_GFX_STATUS_FRZ_BATTLER0,  //status frz
    HEALTHBOX_GFX_31,
    HEALTHBOX_GFX_32,
    HEALTHBOX_GFX_STATUS_BRN_BATTLER0,  //status brn
    HEALTHBOX_GFX_34,
    HEALTHBOX_GFX_35,
    HEALTHBOX_GFX_36, //misc [Black section]
    HEALTHBOX_GFX_37, //misc [Black section]
    HEALTHBOX_GFX_38, //misc [Black section]
    HEALTHBOX_GFX_39, //misc [Blank Health Window?]
    HEALTHBOX_GFX_40, //misc [Blank Health Window?]
    HEALTHBOX_GFX_41, //misc [Blank Health Window?]
    HEALTHBOX_GFX_42, //misc [Blank Health Window?]
    HEALTHBOX_GFX_43, //misc [Top of Health Window?]
    HEALTHBOX_GFX_44, //misc [Top of Health Window?]
    HEALTHBOX_GFX_45, //misc [Top of Health Window?]
    HEALTHBOX_GFX_46, //misc [Blank Health Window?]
    HEALTHBOX_GFX_HP_BAR_YELLOW, //hp bar yellow [0 pixels]
    HEALTHBOX_GFX_48, //hp bar yellow [1 pixels]
    HEALTHBOX_GFX_49, //hp bar yellow [2 pixels]
    HEALTHBOX_GFX_50, //hp bar yellow [3 pixels]
    HEALTHBOX_GFX_51, //hp bar yellow [4 pixels]
    HEALTHBOX_GFX_52, //hp bar yellow [5 pixels]
    HEALTHBOX_GFX_53, //hp bar yellow [6 pixels]
    HEALTHBOX_GFX_54, //hp bar yellow [7 pixels]
    HEALTHBOX_GFX_55, //hp bar yellow [8 pixels]
    HEALTHBOX_GFX_HP_BAR_RED,  //hp bar red [0 pixels]
    HEALTHBOX_GFX_57, //hp bar red [1 pixels]
    HEALTHBOX_GFX_58, //hp bar red [2 pixels]
    HEALTHBOX_GFX_59, //hp bar red [3 pixels]
    HEALTHBOX_GFX_60, //hp bar red [4 pixels]
    HEALTHBOX_GFX_61, //hp bar red [5 pixels]
    HEALTHBOX_GFX_62, //hp bar red [6 pixels]
    HEALTHBOX_GFX_63, //hp bar red [7 pixels]
    HEALTHBOX_GFX_64, //hp bar red [8 pixels]
    HEALTHBOX_GFX_65, //hp bar frame end
    HEALTHBOX_GFX_STATUS_BALL, // Full
    HEALTHBOX_GFX_STATUS_BALL_EMPTY,
    HEALTHBOX_GFX_STATUS_BALL_FAINTED,
    HEALTHBOX_GFX_STATUS_BALL_STATUSED,
    HEALTHBOX_GFX_STATUS_BALL_CAUGHT,
    HEALTHBOX_GFX_STATUS_PSN_BATTLER1, //status2 "PSN"
    HEALTHBOX_GFX_72,
    HEALTHBOX_GFX_73,
    HEALTHBOX_GFX_STATUS_PRZ_BATTLER1, //status2 "PRZ"
    HEALTHBOX_GFX_75,
    HEALTHBOX_GFX_76,
    HEALTHBOX_GFX_STATUS_SLP_BATTLER1, //status2 "SLP"
    HEALTHBOX_GFX_78,
    HEALTHBOX_GFX_79,
    HEALTHBOX_GFX_STATUS_FRZ_BATTLER1, //status2 "FRZ"
    HEALTHBOX_GFX_81,
    HEALTHBOX_GFX_82,
    HEALTHBOX_GFX_STATUS_BRN_BATTLER1, //status2 "BRN"
    HEALTHBOX_GFX_84,
    HEALTHBOX_GFX_85,
    HEALTHBOX_GFX_STATUS_PSN_BATTLER2, //status3 "PSN"
    HEALTHBOX_GFX_87,
    HEALTHBOX_GFX_88,
    HEALTHBOX_GFX_STATUS_PRZ_BATTLER2, //status3 "PRZ"
    HEALTHBOX_GFX_90,
    HEALTHBOX_GFX_91,
    HEALTHBOX_GFX_STATUS_SLP_BATTLER2, //status3 "SLP"
    HEALTHBOX_GFX_93,
    HEALTHBOX_GFX_94,
    HEALTHBOX_GFX_STATUS_FRZ_BATTLER2, //status3 "FRZ"
    HEALTHBOX_GFX_96,
    HEALTHBOX_GFX_97,
    HEALTHBOX_GFX_STATUS_BRN_BATTLER2, //status3 "BRN"
    HEALTHBOX_GFX_99,
    HEALTHBOX_GFX_100,
    HEALTHBOX_GFX_STATUS_PSN_BATTLER3, //status4 "PSN"
    HEALTHBOX_GFX_102,
    HEALTHBOX_GFX_103,
    HEALTHBOX_GFX_STATUS_PRZ_BATTLER3, //status4 "PRZ"
    HEALTHBOX_GFX_105,
    HEALTHBOX_GFX_106,
    HEALTHBOX_GFX_STATUS_SLP_BATTLER3, //status4 "SLP"
    HEALTHBOX_GFX_108,
    HEALTHBOX_GFX_109,
    HEALTHBOX_GFX_STATUS_FRZ_BATTLER3, //status4 "FRZ"
    HEALTHBOX_GFX_111,
    HEALTHBOX_GFX_112,
    HEALTHBOX_GFX_STATUS_BRN_BATTLER3, //status4 "BRN"
    HEALTHBOX_GFX_114,
    HEALTHBOX_GFX_115,
    HEALTHBOX_GFX_FRAME_END,
    HEALTHBOX_GFX_FRAME_END_BAR,
};

enum
{
    PAL_STATUS_PSN,
    PAL_STATUS_PAR,
    PAL_STATUS_SLP,
    PAL_STATUS_FRZ,
    PAL_STATUS_BRN
};

extern const u8 BattleText_HighlightRed[];

static const u8 *GetHealthboxElementGfxPtr(u8 elementId);

static void UpdateHpTextInHealthboxInDoubles(u8 healthboxSpriteId, s16 value, u8 maxOrCurrent);
static void UpdateStatusIconInHealthbox(u8);

static void Task_HidePartyStatusSummary_BattleStart_1(u8 taskId);
static void Task_HidePartyStatusSummary_BattleStart_2(u8 taskId);
static void Task_HidePartyStatusSummary_DuringBattle(u8 taskId);

static void SpriteCB_HealthBoxOther(struct Sprite *sprite);
static void SpriteCB_HealthBar(struct Sprite *sprite);
static void SpriteCB_StatusSummaryBar_Enter(struct Sprite *sprite);
static void SpriteCB_StatusSummaryBar_Exit(struct Sprite *sprite);
static void SpriteCB_StatusSummaryBalls_Enter(struct Sprite *sprite);
static void SpriteCB_StatusSummaryBalls_Exit(struct Sprite *sprite);
static void SpriteCB_StatusSummaryBalls_OnSwitchout(struct Sprite *sprite);

static u8 GetStatusIconForBattlerId(u8 statusElementId, u8 battler);
static s32 CalcNewBarValue(s32 maxValue, s32 oldValue, s32 receivedValue, s32 *currValue, u8 scale, u16 toAdd);
static u8 GetScaledExpFraction(s32 oldValue, s32 receivedValue, s32 maxValue, u8 scale);
static void MoveBattleBarGraphically(u8 battler, u8 whichBar);
static u8 CalcBarFilledPixels(s32 maxValue, s32 oldValue, s32 receivedValue, s32 *currValue, u8 *pixelsArray, u8 scale);
static void WritePartyMenuHpBarTiles(struct PartyMenuHpBarInfo *barInfo, int *currValue, u16 *dest);

static const struct OamData sOamData_64x32 =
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

static const struct SpriteTemplate sHealthboxPlayerSpriteTemplates[2] =
{
    {
        .tileTag = TAG_HEALTHBOX_PLAYER1_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy
    },
    {
        .tileTag = TAG_HEALTHBOX_PLAYER2_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy
    }
};

static const struct SpriteTemplate sHealthboxOpponentSpriteTemplates[2] =
{
    {
        .tileTag = TAG_HEALTHBOX_OPPONENT1_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy
    },
    {
        .tileTag = TAG_HEALTHBOX_OPPONENT2_TILE,
        .paletteTag = TAG_HEALTHBOX_PAL,
        .oam = &sOamData_64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy
    }
};

static const struct SpriteTemplate sHealthboxSafariSpriteTemplate =
{
    .tileTag = TAG_HEALTHBOX_SAFARI_TILE,
    .paletteTag = TAG_HEALTHBOX_PAL,
    .oam = &sOamData_64x32,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_Healthbar =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sHealthbarSpriteTemplates[MAX_BATTLERS_COUNT] =
{
    {
        .tileTag = TAG_HEALTHBAR_PLAYER1_TILE,
        .paletteTag = TAG_HEALTHBAR_PAL,
        .oam = &sOamData_Healthbar,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar
    },
    {
        .tileTag = TAG_HEALTHBAR_OPPONENT1_TILE,
        .paletteTag = TAG_HEALTHBAR_PAL,
        .oam = &sOamData_Healthbar,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar
    },
    {
        .tileTag = TAG_HEALTHBAR_PLAYER2_TILE,
        .paletteTag = TAG_HEALTHBAR_PAL,
        .oam = &sOamData_Healthbar,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar
    },
    {
        .tileTag = TAG_HEALTHBAR_OPPONENT2_TILE,
        .paletteTag = TAG_HEALTHBAR_PAL,
        .oam = &sOamData_Healthbar,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_HealthBar
    }
};

/*   v-- Origin
[0   +         ][1     ]
[              ][      ]
[              ][      ]
[______________][______]   96x40
[2     ][3     ][4     ]
*/
static const struct Subsprite sUnused_Subsprites_0[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(64x32),
        .size = SPRITE_SIZE(64x32),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 48,
        .y = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .tileOffset = 32,
        .priority = 1
    },
    {
        .x = -16,
        .y = 32,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 48,
        .priority = 1
    },
    {
        .x = 16,
        .y = 32,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 52,
        .priority = 1
    },
    {
        .x = 48,
        .y = 32,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 56,
        .priority = 1
    }
};

// This subsprite table has the same layout as above, but offset by 64 base tiles.
static const struct Subsprite sUnused_Subsprites_2[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(64x32),
        .size = SPRITE_SIZE(64x32),
        .tileOffset = 64,
        .priority = 1
    },
    {
        .x = 48,
        .y = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .tileOffset = 96,
        .priority = 1
    },
    {
        .x = -16,
        .y = 32,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 112,
        .priority = 1
    },
    {
        .x = 16,
        .y = 32,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 116,
        .priority = 1
    },
    {
        .x = 48,
        .y = 32,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 120,
        .priority = 1
    }
};

/*   v-- Origin
[0   +         ][1     ]
[              ][      ]
[              ][      ]
[              ][      ]   96x32
*/
static const struct Subsprite sUnused_Subsprites_1[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(64x32),
        .size = SPRITE_SIZE(64x32),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 48,
        .y = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .tileOffset = 32,
        .priority = 1
    }
};

// Same as above
static const struct Subsprite sUnused_Subsprites_3[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(64x32),
        .size = SPRITE_SIZE(64x32),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 48,
        .y = 0,
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .tileOffset = 32,
        .priority = 1
    }
};

/*  v-- Origin
[0  +  ][1     ]   64x8
*/
static const struct Subsprite sHealthBar_Subsprites_Player[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    }
};

/*       v-- Origin
[]  [0  +  ][1     ]   8x8 + 64x8
2^ ^--- Note 8px space
*/
static const struct Subsprite sHealthBar_Subsprites_Opponent[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = -32,
        .y = 0,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 8,
        .priority = 1
    }
};

static const struct SubspriteTable UNUSED sUnused_SubspriteTable[] =
{
    {ARRAY_COUNT(sUnused_Subsprites_0), sUnused_Subsprites_0},
    {ARRAY_COUNT(sUnused_Subsprites_1), sUnused_Subsprites_1},
    {ARRAY_COUNT(sUnused_Subsprites_2), sUnused_Subsprites_2},
    {ARRAY_COUNT(sUnused_Subsprites_3), sUnused_Subsprites_3}
};

static const struct SubspriteTable sHealthBar_SubspriteTables[] =
{
    [B_SIDE_PLAYER]   = {ARRAY_COUNT(sHealthBar_Subsprites_Player), sHealthBar_Subsprites_Player},
    [B_SIDE_OPPONENT] = {ARRAY_COUNT(sHealthBar_Subsprites_Opponent), sHealthBar_Subsprites_Opponent}
};
/*                      v-- Origin
[0     ][1     ][2     ][3     ]   128x8
*/
static const struct Subsprite sStatusSummaryBar_Subsprites_Enter[] =
{
    {
        .x = 32 * -3,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 32 * -2,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = 32 * -1,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 0,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 12,
        .priority = 1
    }
};

/*                      v-- Origin
[0     ][1     ][2     ][3     ][4     ][5     ]   192x8
                 ^-- uses same tiles --^
*/
static const struct Subsprite sStatusSummaryBar_Subsprites_Exit[] =
{
    {
        .x = 32 * -3,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 32 * -2,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = 32 * -1,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 32 * 0,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 32 * 1,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 8,
        .priority = 1
    },
    {
        .x = 32 * 2,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 12,
        .priority = 1
    }
};

static const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Enter[] =
{
    {ARRAY_COUNT(sStatusSummaryBar_Subsprites_Enter), sStatusSummaryBar_Subsprites_Enter}
};

static const struct SubspriteTable sStatusSummaryBar_SubspriteTable_Exit[] =
{
    {ARRAY_COUNT(sStatusSummaryBar_Subsprites_Exit), sStatusSummaryBar_Subsprites_Exit}
};

// unused dakuten/handakuten tiles
static const u8 UNUSED sUnusedStatusSummary[] = INCGFX_U8("graphics/battle_interface/unused_status_summary.png", ".4bpp");

static const struct CompressedSpriteSheet sStatusSummaryBarSpriteSheets[2] =
{
    { gBattleInterface_BallStatusBarGfx, 0x200, TAG_STATUS_SUMMARY_BAR_TILE },
    { gBattleInterface_BallStatusBarGfx, 0x200, TAG_STATUS_SUMMARY_BAR_TILE + 1 },
};

static const struct SpritePalette sStatusSummaryBarSpritePals[2] =
{
    { gBattleInterface_BallStatusBarPal, TAG_STATUS_SUMMARY_BAR_PAL },
    { gBattleInterface_BallStatusBarPal, TAG_STATUS_SUMMARY_BAR_PAL + 1 },
};

static const struct SpritePalette sStatusSummaryBallsSpritePals[2] =
{
    { gBattleInterface_BallDisplayPal, TAG_STATUS_SUMMARY_BALLS_PAL },
    { gBattleInterface_BallDisplayPal, TAG_STATUS_SUMMARY_BALLS_PAL + 1 },
};

static const struct SpriteSheet sStatusSummaryBallsSpriteSheets[2] =
{
    { gHealthboxElementsGfxTable[HEALTHBOX_GFX_STATUS_BALL], 0x80, TAG_STATUS_SUMMARY_BALLS_TILE },
    { gHealthboxElementsGfxTable[HEALTHBOX_GFX_STATUS_BALL], 0x80, TAG_STATUS_SUMMARY_BALLS_TILE + 1 },
};

// unused oam data
static const struct OamData UNUSED sOamData_Unused64x32 =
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

static const struct OamData sOamData_StatusSummaryBalls =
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

static const struct SpriteTemplate sStatusSummaryBarSpriteTemplates[2] =
{
    { // Player
        .tileTag = TAG_STATUS_SUMMARY_BAR_TILE,
        .paletteTag = TAG_STATUS_SUMMARY_BAR_PAL,
        .oam = &sOamData_64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBar_Enter
    },
    { // Opponent
        .tileTag = TAG_STATUS_SUMMARY_BAR_TILE + 1,
        .paletteTag = TAG_STATUS_SUMMARY_BAR_PAL + 1,
        .oam = &sOamData_64x32,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBar_Enter
    }
};

static const struct SpriteTemplate sStatusSummaryBallsSpriteTemplates[2] =
{
    {
        .tileTag = TAG_STATUS_SUMMARY_BALLS_TILE,
        .paletteTag = TAG_STATUS_SUMMARY_BALLS_PAL,
        .oam = &sOamData_StatusSummaryBalls,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBalls_Enter
    },
    {
        .tileTag = TAG_STATUS_SUMMARY_BALLS_TILE + 1,
        .paletteTag = TAG_STATUS_SUMMARY_BALLS_PAL + 1,
        .oam = &sOamData_StatusSummaryBalls,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_StatusSummaryBalls_Enter
    }
};

static u8 *const sPlayerSingleHealthboxLevelTextVram[2] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 74,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 75,
};

static u8 *const sOpponentHealthboxLevelTextVram[2] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 41,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 42,
};

static u8 *const sPlayerDoubleHealthboxLevelTextVram[2] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 42,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 43,
};

static const u8 sText_HealthboxLevelFill[] = __("{COLOR DARK_GRAY}{HIGHLIGHT RED}                        ");

static u8 *const sPlayerSingleHealthboxCurrentHpTextVram[3] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 31,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 88,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 89,
};

static u8 *const sOpponentSingleHealthboxCurrentHpTextVram[3] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 22,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 23,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 48,
};

static u8 *const sPlayerSingleHealthboxMaxHpTextVram[2] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 90,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 91,
};

static u8 *const sOpponentSingleHealthboxMaxHpTextVram[2] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 49,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 50,
};

// The HP and Safari nature displays both copy the first 20 bytes.
static const u8 sDarkGrayText_RedHighlight[] = _("{COLOR DARK_GRAY}{HIGHLIGHT RED}              /");

static u8 *const sHealthboxCurrentHpTextVram[6] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 0,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 1,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 2,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 3,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 4,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 5,
};

static u8 *const sHealthboxMaxHpTextVram[2] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP * 6,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 7,
};

static const u8 sEmptyDarkGrayText_TransparentHighlight[] = __("{COLOR DARK_GRAY}{HIGHLIGHT TRANSPARENT}              ");
static const u8 sText_HealthboxNickname[] = _("{HIGHLIGHT RED}");

static u8 *const sPlayerSingleHealthboxNicknameTextVram[10] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP *  2,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  3,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  4,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  5,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  6,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  7,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 64,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 65,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 66,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 67,
};

static u8 *const sOpponentHealthboxNicknameTextVram[10] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP *  1,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  2,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  3,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  4,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  5,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  6,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  7,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 32,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 33,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 34,
};

static u8 *const sPlayerDoubleHealthboxNicknameTextVram[10] =
{
    OBJ_VRAM0 + TILE_SIZE_4BPP *  2,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  3,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  4,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  5,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  6,
    OBJ_VRAM0 + TILE_SIZE_4BPP *  7,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 32,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 33,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 34,
    OBJ_VRAM0 + TILE_SIZE_4BPP * 35,
};

static s32 DummiedOutFunction(s16 unused1, s16 unused2, s32 unused3)
{
    return 9;
}

static void Debug_DrawNumber(s16 number, u16 *dest, bool8 isRightNumber)
{
    s8 i, j;
    u8 buff[4];

    for (i = 0; i < 4; i++)
        buff[i] = 0;

    for (i = 3; ; i--)
    {
        if (number > 0)
        {
            buff[i] = number % 10;
            number /= 10;
        }
        else
        {
            for (; i > -1; i--)
                buff[i] = 0xFF;

            if (buff[3] == 0xFF)
                buff[3] = 0;
            break;
        }
    }

    if (!isRightNumber)
    {
        for (i = 0, j = 0; i < 4; i++)
        {
            if (buff[j] == 0xFF)
            {
                dest[j + 0x00] &= 0xFC00;
                dest[j + 0x00] |= 0x1E;
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x1E;
            }
            else
            {
                dest[j + 0x00] &= 0xFC00;
                dest[j + 0x00] |= 0x14 + buff[j];
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x34 + buff[i];
            }
            j++;
        }
    }
    else
    {
        for (i = 0; i < 4; i++)
        {
            if (buff[i] == 0xFF)
            {
                dest[i + 0x00] &= 0xFC00;
                dest[i + 0x00] |= 0x1E;
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x1E;
            }
            else
            {
                dest[i + 0x00] &= 0xFC00;
                dest[i + 0x00] |= 0x14 + buff[i];
                dest[i + 0x20] &= 0xFC00;
                dest[i + 0x20] |= 0x34 + buff[i];
            }
        }
    }
}

static void UNUSED Debug_DrawNumberPair(s16 number1, s16 number2, u16 *dest)
{
    dest[4] = 0x1E;
    Debug_DrawNumber(number2, dest, FALSE);
    Debug_DrawNumber(number1, dest + 5, TRUE);
}

// Because the healthbox is too large to fit into one sprite, it is divided into two sprites.
// healthboxLeft  or healthboxMain  is the left part that is used as the 'main' sprite.
// healthboxRight or healthboxOther is the right part of the healthbox.
// Regular battler healthboxes use a third sprite for the health bar.

// data fields for healthboxMain
// oam.affineParam holds healthboxRight spriteId
#define hMain_HealthBarSpriteId     data[5]
#define hMain_Battler               data[6]
#define hMain_Data7                 data[7]

// data fields for healthboxRight
#define hOther_HealthBoxSpriteId    data[5]

// data fields for healthbar
#define hBar_HealthBoxSpriteId      data[5]
#define hBar_Layout                 data[6]

u8 CreateBattlerHealthboxSprites(u8 battler)
{
    int healthBarLayout = 0;
    u8 healthboxLeftSpriteId;
    u8 healthboxRightSpriteId;
    u8 healthbarSpriteId;
    struct Sprite *healthBarSpritePtr;

    if (!IsDoubleBattle())
    {
        if (GetBattlerSide(battler) == B_SIDE_PLAYER)
        {
            healthboxLeftSpriteId = CreateSprite(&sHealthboxPlayerSpriteTemplates[0], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
            healthboxRightSpriteId = CreateSpriteAtEnd(&sHealthboxPlayerSpriteTemplates[0], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);

            gSprites[healthboxLeftSpriteId].oam.shape = ST_OAM_SQUARE;

            gSprites[healthboxRightSpriteId].oam.shape = ST_OAM_SQUARE;
            gSprites[healthboxRightSpriteId].oam.tileNum += 64;
        }
        else
        {
            healthboxLeftSpriteId = CreateSprite(&sHealthboxOpponentSpriteTemplates[0], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
            healthboxRightSpriteId = CreateSpriteAtEnd(&sHealthboxOpponentSpriteTemplates[0], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);

            gSprites[healthboxRightSpriteId].oam.tileNum += 32;
            healthBarLayout = 2;
        }
        //_080439F2

        gSprites[healthboxLeftSpriteId].oam.affineParam = healthboxRightSpriteId;

        gSprites[healthboxRightSpriteId].hOther_HealthBoxSpriteId = healthboxLeftSpriteId;
        gSprites[healthboxRightSpriteId].callback = SpriteCB_HealthBoxOther;
    }
    //_08043A28
    else
    {
        if (GetBattlerSide(battler) == B_SIDE_PLAYER)
        {
            healthboxLeftSpriteId = CreateSprite(&sHealthboxPlayerSpriteTemplates[GetBattlerPosition(battler) / 2], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
            healthboxRightSpriteId = CreateSpriteAtEnd(&sHealthboxPlayerSpriteTemplates[GetBattlerPosition(battler) / 2], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);

            gSprites[healthboxLeftSpriteId].oam.affineParam = healthboxRightSpriteId;

            gSprites[healthboxRightSpriteId].hOther_HealthBoxSpriteId = healthboxLeftSpriteId;
            gSprites[healthboxRightSpriteId].oam.tileNum += 32;
            gSprites[healthboxRightSpriteId].callback = SpriteCB_HealthBoxOther;
            healthBarLayout = 1;
        }
        //_08043ACC
        else
        {
            healthboxLeftSpriteId = CreateSprite(&sHealthboxOpponentSpriteTemplates[GetBattlerPosition(battler) / 2], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
            healthboxRightSpriteId = CreateSpriteAtEnd(&sHealthboxOpponentSpriteTemplates[GetBattlerPosition(battler) / 2], DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);

            gSprites[healthboxLeftSpriteId].oam.affineParam = healthboxRightSpriteId;

            gSprites[healthboxRightSpriteId].hOther_HealthBoxSpriteId = healthboxLeftSpriteId;
            gSprites[healthboxRightSpriteId].oam.tileNum += 32;
            gSprites[healthboxRightSpriteId].callback = SpriteCB_HealthBoxOther;
            healthBarLayout = 2;
        }
        //_08043B4E
    }
    //_08043B50

    healthbarSpriteId = CreateSpriteAtEnd(&sHealthbarSpriteTemplates[gBattlerPositions[battler]], 140, 60, 0);
    healthBarSpritePtr = &gSprites[healthbarSpriteId];
    SetSubspriteTables(healthBarSpritePtr, &sHealthBar_SubspriteTables[GetBattlerSide(battler)]);
    healthBarSpritePtr->subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
    healthBarSpritePtr->oam.priority = 1;
    CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_1), OBJ_VRAM0 + healthBarSpritePtr->oam.tileNum * TILE_SIZE_4BPP, 2 * TILE_SIZE_4BPP);

    gSprites[healthboxLeftSpriteId].hMain_HealthBarSpriteId = healthbarSpriteId;
    gSprites[healthboxLeftSpriteId].hMain_Battler = battler;
    gSprites[healthboxLeftSpriteId].invisible = TRUE;

    gSprites[healthboxRightSpriteId].invisible = TRUE;

    healthBarSpritePtr->hBar_HealthBoxSpriteId = healthboxLeftSpriteId;
    healthBarSpritePtr->hBar_Layout = healthBarLayout;
    healthBarSpritePtr->invisible = TRUE;

    return healthboxLeftSpriteId;
}

u8 CreateSafariPlayerHealthboxSprites(void)
{
    u8 healthboxLeftSpriteId = CreateSprite(&sHealthboxSafariSpriteTemplate, DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);
    u8 healthboxRightSpriteId = CreateSpriteAtEnd(&sHealthboxSafariSpriteTemplate, DISPLAY_WIDTH, DISPLAY_HEIGHT, 1);

    gSprites[healthboxLeftSpriteId].oam.shape = ST_OAM_SQUARE;
    gSprites[healthboxRightSpriteId].oam.shape = ST_OAM_SQUARE;

    gSprites[healthboxRightSpriteId].oam.tileNum += 64;

    gSprites[healthboxLeftSpriteId].oam.affineParam = healthboxRightSpriteId;
    gSprites[healthboxRightSpriteId].hOther_HealthBoxSpriteId = healthboxLeftSpriteId;

    gSprites[healthboxRightSpriteId].callback = SpriteCB_HealthBoxOther;

    return healthboxLeftSpriteId;
}

static const u8 *GetHealthboxElementGfxPtr(u8 elementId)
{
    return gHealthboxElementsGfxTable[elementId];
}

// Syncs the position of healthbar accordingly with the healthbox.
static void SpriteCB_HealthBar(struct Sprite *sprite)
{
    u8 healthboxSpriteId = sprite->hBar_HealthBoxSpriteId;

    switch (sprite->hBar_Layout)
    {
    case 0:
        sprite->x = gSprites[healthboxSpriteId].x + 16;
        sprite->y = gSprites[healthboxSpriteId].y;
        break;
    case 1:
        sprite->x = gSprites[healthboxSpriteId].x + 16;
        sprite->y = gSprites[healthboxSpriteId].y;
        break;
    default:
    case 2:
        sprite->x = gSprites[healthboxSpriteId].x + 8;
        sprite->y = gSprites[healthboxSpriteId].y;
        break;
    }

    sprite->x2 = gSprites[healthboxSpriteId].x2;
    sprite->y2 = gSprites[healthboxSpriteId].y2;
}

static void SpriteCB_HealthBoxOther(struct Sprite *sprite)
{
    u8 healthboxMainSpriteId = sprite->hOther_HealthBoxSpriteId;

    sprite->x = gSprites[healthboxMainSpriteId].x + 64;
    sprite->y = gSprites[healthboxMainSpriteId].y;

    sprite->x2 = gSprites[healthboxMainSpriteId].x2;
    sprite->y2 = gSprites[healthboxMainSpriteId].y2;
}

void SetBattleBarStruct(u8 battler, u8 healthboxSpriteId, s32 maxVal, s32 oldVal, s32 receivedValue)
{
    eBattleBars[battler].healthboxSpriteId = healthboxSpriteId;
    eBattleBars[battler].maxValue = maxVal;
    eBattleBars[battler].oldValue = oldVal;
    eBattleBars[battler].receivedValue = receivedValue;
    eBattleBars[battler].currValue = -0x8000;
}

void SetHealthboxSpriteInvisible(u8 healthboxSpriteId)
{
    gSprites[healthboxSpriteId].invisible = TRUE;
    gSprites[gSprites[healthboxSpriteId].hMain_HealthBarSpriteId].invisible = TRUE;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].invisible = TRUE;
}

void SetHealthboxSpriteVisible(u8 healthboxSpriteId)
{
    gSprites[healthboxSpriteId].invisible = FALSE;
    gSprites[gSprites[healthboxSpriteId].hMain_HealthBarSpriteId].invisible = FALSE;
    gSprites[gSprites[healthboxSpriteId].oam.affineParam].invisible = FALSE;
}

static void UpdateSpritePos(u8 spriteId, s16 x, s16 y)
{
    gSprites[spriteId].x = x;
    gSprites[spriteId].y = y;
}

void DestoryHealthboxSprite(u8 healthboxSpriteId)
{
    DestroySprite(&gSprites[gSprites[healthboxSpriteId].oam.affineParam]);
    DestroySprite(&gSprites[gSprites[healthboxSpriteId].hMain_HealthBarSpriteId]);
    DestroySprite(&gSprites[healthboxSpriteId]);
}

void DummyBattleInterfaceFunc(u8 healthboxSpriteId, bool8 isDoubleBattleBattlerOnly)
{

}

void UpdateOamPriorityInAllHealthboxes(u8 priority)
{
    s32 i;

    for (i = 0; i < gBattlersCount; i++)
    {
        u8 healthboxLeftSpriteId;
        u8 healthboxRightSpriteId;
        u8 healthbarSpriteId;

        healthboxLeftSpriteId = gHealthboxSpriteIds[i];
        healthboxRightSpriteId = gSprites[healthboxLeftSpriteId].oam.affineParam;
        healthbarSpriteId = gSprites[healthboxLeftSpriteId].hMain_HealthBarSpriteId;
        gSprites[healthboxLeftSpriteId].oam.priority = priority;
        gSprites[healthboxRightSpriteId].oam.priority = priority;
        gSprites[healthbarSpriteId].oam.priority = priority;
    }
}

void InitBattlerHealthboxCoords(u8 battler)
{
    s16 x = 0;
    s16 y = 0;

    if (!IsDoubleBattle())
    {
        if (GetBattlerSide(battler) != B_SIDE_PLAYER)
        {
            x = 44;
            y = 30;
        }
        else
        {
            x = 158;
            y = 88;
        }
    }
    else
    {
        switch (GetBattlerPosition(battler))
        {
        case B_POSITION_PLAYER_LEFT:
            x = 159;
            y = 77;
            break;
        case B_POSITION_PLAYER_RIGHT:
            x = 171;
            y = 102;
            break;
        case B_POSITION_OPPONENT_LEFT:
            x = 44;
            y = 19;
            break;
        case B_POSITION_OPPONENT_RIGHT:
            x = 32;
            y = 44;
            break;
        }
    }

    UpdateSpritePos(gHealthboxSpriteIds[battler], x, y);
}

#if !GERMAN
#define CHAR_LV_SEPARATOR CHAR_COLON
#else
#define CHAR_LV_SEPARATOR CHAR_PERIOD
#endif

static void UpdateLvlInHealthbox(u8 healthboxSpriteId, u8 lvl)
{
    u8 text[30];
    u8 *const *levelTextVram;
    u8 *txtPtr;
    s32 i;
    s32 numTiles;

    // TODO: Make this a local variable
    memcpy(text, sText_HealthboxLevelFill, sizeof(text));
    if (!IsDoubleBattle())
    {
        if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_PLAYER)
            levelTextVram = sPlayerSingleHealthboxLevelTextVram;
        else
            levelTextVram = sOpponentHealthboxLevelTextVram;
    }
    else
    {
        if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_PLAYER)
            levelTextVram = sPlayerDoubleHealthboxLevelTextVram;
        else
            levelTextVram = sOpponentHealthboxLevelTextVram;
    }

    txtPtr = text + 6;
    if (lvl == MAX_LEVEL)
    {
        txtPtr = ConvertIntToDecimalStringN(txtPtr, MAX_LEVEL, STR_CONV_MODE_LEFT_ALIGN, 3);
    }
    else
    {
        *(txtPtr++) = EXT_CTRL_CODE_BEGIN;
        *(txtPtr++) = EXT_CTRL_CODE_CLEAR;
        *(txtPtr++) = 1;
        *(txtPtr++) = EXT_CTRL_CODE_BEGIN;
        *(txtPtr++) = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        *(txtPtr++) = 4;
        *(txtPtr++) = CHAR_LV_SEPARATOR;
        *(txtPtr++) = EXT_CTRL_CODE_BEGIN;
        *(txtPtr++) = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        *(txtPtr++) = 0;
        txtPtr = ConvertIntToDecimalStringN(txtPtr, lvl, STR_CONV_MODE_LEFT_ALIGN, 2);
    }

    *(txtPtr++) = EXT_CTRL_CODE_BEGIN;
    *(txtPtr++) = EXT_CTRL_CODE_CLEAR_TO;
    *(txtPtr++) = 15;
    *(txtPtr++) = EOS;
    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);

    numTiles = 2;
    for (i = 0; i < numTiles; i++)
        CpuCopy32(&eBattleInterfaceGfxBuffer[i * 2 * TILE_SIZE_4BPP + TILE_SIZE_4BPP], levelTextVram[i] + gSprites[healthboxSpriteId].oam.tileNum * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
}

void UpdateHpTextInHealthbox(u8 healthboxSpriteId, s16 value, u8 maxOrCurrent)
{
    u8 text[0x14];
    u8 *txtPtr;
    s32 battler;
    u8 *const *hpTextVram;
    s32 i;
    u8 numTiles;

    // TODO: make this a local variable
    memcpy(text, sDarkGrayText_RedHighlight, sizeof(text));
    battler = gSprites[healthboxSpriteId].hMain_Battler;

    if (IsDoubleBattle() == TRUE || GetBattlerSide(battler) == B_SIDE_OPPONENT)
    {
        //_08044136
        UpdateHpTextInHealthboxInDoubles(healthboxSpriteId, value, maxOrCurrent);
    }
    else
    {
        //
        txtPtr = text + 6;
        if (maxOrCurrent == HP_CURRENT)
        {
            if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_PLAYER)
                hpTextVram = sPlayerSingleHealthboxCurrentHpTextVram;
            else
                hpTextVram = sOpponentSingleHealthboxCurrentHpTextVram;
            numTiles = 3;
            txtPtr = AlignBoldTextInteger(txtPtr, value, 19, 1);
            *(txtPtr++) = CHAR_SLASH;
            *(txtPtr++) = EOS;
        }
        else
        {
            if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_PLAYER)
                hpTextVram = sPlayerSingleHealthboxMaxHpTextVram;
            else
                hpTextVram = sOpponentSingleHealthboxMaxHpTextVram;
            numTiles = 2;
            txtPtr = AlignBoldTextInteger(txtPtr, value, 15, 1);
        }
        RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);
        //asm(""::"r"(a));
        //_080441B6
        for (i = 0; i < numTiles; i++)  // _080440BC
        {
            CpuCopy32(
                &eBattleInterfaceGfxBuffer[i * 2 * TILE_SIZE_4BPP + TILE_SIZE_4BPP],
                hpTextVram[i] + gSprites[healthboxSpriteId].oam.tileNum * TILE_SIZE_4BPP,
                0x20
            );
        }
    }
}

static void UpdateHpTextInHealthboxInDoubles(u8 healthboxSpriteId, s16 value, u8 maxOrCurrent)
{
    u8 text[0x14];
    u8 *txtPtr;
    u8 *const *hpTextVram;
    int numTiles;
    int battler, healthBarSpriteId;
    int i;

    // TODO: make this a local variable
    memcpy(text, sEmptyDarkGrayText_TransparentHighlight, sizeof(text));
    battler = gSprites[healthboxSpriteId].hMain_Battler;
    if ((gBattleSpriteInfo[battler].hpNumbersNoBars) == FALSE)
        return;
    txtPtr = text + 6;
    if (maxOrCurrent == HP_CURRENT)
    {
        hpTextVram = sHealthboxCurrentHpTextVram;
        numTiles = 6;
        txtPtr = AlignBoldTextInteger(txtPtr, value, 0x2B, 1);
        *(txtPtr++) = CHAR_SLASH;
        *(txtPtr++) = EOS;
    }
    else
    {
        hpTextVram = sHealthboxMaxHpTextVram;
        numTiles = 2;
        AlignBoldTextInteger(txtPtr, value, 0xF, 1);
        if (GetBattlerSide(battler) == B_SIDE_PLAYER)
        {
            CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_FRAME_END), OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + 0x34) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        }
    }
    healthBarSpriteId = gSprites[healthboxSpriteId].hMain_HealthBarSpriteId;
    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);
    for (i = 0; i < numTiles; i++)
    {
        CpuCopy32((void *)(&eBattleInterfaceGfxBuffer[i * 2 * TILE_SIZE_4BPP + TILE_SIZE_4BPP]), hpTextVram[i] + gSprites[healthBarSpriteId].oam.tileNum * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
    }
}

static void PrintSafariMonInfo(u8 healthboxSpriteId, struct Pokemon *mon)
{
    u8 text[20];
    s32 j;
    u8* spriteTileNum;
    u8 *barFontGfx;
    u8 i, numTiles, nature, healthBarSpriteId;

    // TODO: make this a local variable
    memcpy(text, sDarkGrayText_RedHighlight, sizeof(text));
    barFontGfx = &eBattleInterfaceGfxBuffer[0x520 + GetBattlerPosition(gSprites[healthboxSpriteId].hMain_Battler) * 0x180];
    numTiles = 5;
    nature = GetNature(mon);
    StringCopy(text + 6, gNatureNamePointers[nature]);
    RenderTextHandleBold(barFontGfx, text);

    for (j = 6, i = 0; i < numTiles; i++, j++)
    {
        u8 elementId;

        if ((text[j] >= 55 && text[j] <= 74) || (text[j] >= 135 && text[j] <= 154))
            elementId = HEALTHBOX_GFX_44;
        else if ((text[j] >= 75 && text[j] <= 79) || (text[j] >= 155 && text[j] <= 159))
            elementId = HEALTHBOX_GFX_45;
        else
            elementId = HEALTHBOX_GFX_43;

        CpuCopy32(GetHealthboxElementGfxPtr(elementId), &barFontGfx[i * 64], TILE_SIZE_4BPP);
    }

    for (j = 1; j < numTiles + 1; j++)
    {
        spriteTileNum = (gSprites[healthboxSpriteId].oam.tileNum + (j % 8) + (j / 8 * 64)) * TILE_SIZE_4BPP + (void *)OBJ_VRAM0;
        CpuCopy32(barFontGfx, spriteTileNum, TILE_SIZE_4BPP);
        barFontGfx += TILE_SIZE_4BPP;

        spriteTileNum = (8 + gSprites[healthboxSpriteId].oam.tileNum + (j % 8) + (j / 8 * 64)) * TILE_SIZE_4BPP + (void *)OBJ_VRAM0;
        CpuCopy32(barFontGfx, spriteTileNum, TILE_SIZE_4BPP);
        barFontGfx += TILE_SIZE_4BPP;
    }

    healthBarSpriteId = gSprites[healthboxSpriteId].hMain_HealthBarSpriteId;
    ConvertIntToDecimalStringN(text + 6, gBattleStruct->safariCatchFactor, STR_CONV_MODE_RIGHT_ALIGN, 2);
    ConvertIntToDecimalStringN(text + 9, gBattleStruct->safariEscapeFactor, STR_CONV_MODE_RIGHT_ALIGN, 2);
    text[5] = CHAR_SPACE;
    text[8] = CHAR_SLASH;
    RenderTextHandleBold(eBattleInterfaceGfxBuffer, text);

    for (j = 0; j < 5; j++)
    {
        if (j < 2)
        {
            CpuCopy32(
                &eBattleInterfaceGfxBuffer[j * 2 * TILE_SIZE_4BPP + TILE_SIZE_4BPP],
                 ((gSprites[healthBarSpriteId].oam.tileNum + 2 + j) * TILE_SIZE_4BPP) + (void*)(OBJ_VRAM0),
                32
            );
        }
        else
        {
            CpuCopy32(
                &eBattleInterfaceGfxBuffer[j * 2 * TILE_SIZE_4BPP + TILE_SIZE_4BPP],
                (void*)(OBJ_VRAM0) + (gSprites[healthBarSpriteId].oam.tileNum + 8 + j - 2) * TILE_SIZE_4BPP, // Must be written as "8 + j - 2" to match
                32
            );
        }
    }
}

void SwapHpBarsWithHpText(void)
{
    s32 i;
    u8 healthBarSpriteId;

    for (i = 0; i < gBattlersCount; i++)
    {
        if (gSprites[gHealthboxSpriteIds[i]].callback == SpriteCallbackDummy
#if DEBUG
         && (gIsDebugMode != 0 || GetBattlerSide(i) != B_SIDE_OPPONENT)
#else
         && GetBattlerSide(i) != B_SIDE_OPPONENT
#endif
         && (IsDoubleBattle() || GetBattlerSide(i) != B_SIDE_PLAYER))
        {
            bool8 noBars;

            gBattleSpriteInfo[i].hpNumbersNoBars ^= 1;
            noBars = gBattleSpriteInfo[i].hpNumbersNoBars;
            if (GetBattlerSide(i) == B_SIDE_PLAYER)
            {
                if (!IsDoubleBattle())
                    continue;
                if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                    continue;

                if (noBars == TRUE)
                {
                    healthBarSpriteId = gSprites[gHealthboxSpriteIds[i]].hMain_HealthBarSpriteId;

                    CpuFill32(0, OBJ_VRAM0 + gSprites[healthBarSpriteId].oam.tileNum * TILE_SIZE_4BPP, 8 * TILE_SIZE_4BPP);
                    UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gPlayerParty[gBattlerPartyIndexes[i]], MON_DATA_HP), HP_CURRENT);
                    UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gPlayerParty[gBattlerPartyIndexes[i]], MON_DATA_MAX_HP), HP_MAX);
                }
                else
                {
                    UpdateStatusIconInHealthbox(gHealthboxSpriteIds[i]);
                    UpdateHealthboxAttribute(gHealthboxSpriteIds[i], &gPlayerParty[gBattlerPartyIndexes[i]], HEALTHBOX_HEALTH_BAR);
                    CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_FRAME_END_BAR), OBJ_VRAM0 + 0x680 + gSprites[gHealthboxSpriteIds[i]].oam.tileNum * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
                }
            }
            else
            {
                if (noBars == TRUE)
                {
                    if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                    {
                        PrintSafariMonInfo(gHealthboxSpriteIds[i], &gEnemyParty[gBattlerPartyIndexes[i]]);
                    }
                    else
                    {
                        healthBarSpriteId = gSprites[gHealthboxSpriteIds[i]].hMain_HealthBarSpriteId;

                        CpuFill32(0, OBJ_VRAM0 + gSprites[healthBarSpriteId].oam.tileNum * TILE_SIZE_4BPP, 8 * TILE_SIZE_4BPP);
                        UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gEnemyParty[gBattlerPartyIndexes[i]], MON_DATA_HP), HP_CURRENT);
                        UpdateHpTextInHealthboxInDoubles(gHealthboxSpriteIds[i], GetMonData(&gEnemyParty[gBattlerPartyIndexes[i]], MON_DATA_MAX_HP), HP_MAX);
                    }
                }
                else
                {
                    UpdateStatusIconInHealthbox(gHealthboxSpriteIds[i]);
                    UpdateHealthboxAttribute(gHealthboxSpriteIds[i], &gEnemyParty[gBattlerPartyIndexes[i]], HEALTHBOX_HEALTH_BAR);
                    if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
                        UpdateHealthboxAttribute(gHealthboxSpriteIds[i], &gEnemyParty[gBattlerPartyIndexes[i]], HEALTHBOX_NICK);
                }
            }
            gSprites[gHealthboxSpriteIds[i]].hMain_Data7 ^= 1;
        }
    }
}

#define tBattler                data[0]
#define tSummaryBarSpriteId     data[1]
#define tBallIconSpriteId(n)    data[3 + n]
#define tIsBattleStart          data[10]
#define tBlend                  data[15]

u8 CreatePartyStatusSummarySprites(u8 battler, const struct HpAndStatus *partyInfo, bool8 skipPlayer, bool8 isBattleStart)
{
    bool8 isOpponent;
    s16 bar_X;
    s16 bar_Y;
    s16 bar_pos2_X;
    s16 bar_data0;

    s32 i, j;
    s8 partyCount;
    u8 summaryBarSpriteId;
    u8 ballIconSpritesIds[PARTY_SIZE];
    u8 taskId;

    if (skipPlayer == FALSE || GetBattlerPosition(battler) != B_POSITION_OPPONENT_RIGHT)
    {
        if (GetBattlerSide(battler) == B_SIDE_PLAYER)
        {
            isOpponent = FALSE;
            bar_X = 136;
            bar_Y = 96;
            bar_pos2_X = 100;
            bar_data0 = -5;
        }
        else
        {
            isOpponent = TRUE;
            if (skipPlayer == FALSE || !IsDoubleBattle())
            {
                bar_X = 104;
                bar_Y = 40;
            }
            else
            {
                bar_X = 104;
                bar_Y = 16;
            }
            bar_pos2_X = -100;
            bar_data0 = 5;
        }
    }
    else
    {
        isOpponent = TRUE;
        bar_X = 104;
        bar_Y = 40;
        bar_pos2_X = -100;
        bar_data0 = 5;
    }
    //_08044884

    for (i = 0, partyCount = 0; i < PARTY_SIZE; i++)  //_080448A0
    {
        if (partyInfo[i].hp != HP_EMPTY_SLOT)
            partyCount++;
    }

    LoadCompressedSpriteSheet(&sStatusSummaryBarSpriteSheets[isOpponent]);
    LoadSpriteSheet(&sStatusSummaryBallsSpriteSheets[isOpponent]);
    LoadSpritePalette(&sStatusSummaryBarSpritePals[isOpponent]);
    LoadSpritePalette(&sStatusSummaryBallsSpritePals[isOpponent]);

    summaryBarSpriteId = CreateSprite(&sStatusSummaryBarSpriteTemplates[isOpponent], bar_X, bar_Y, 10);
    SetSubspriteTables(&gSprites[summaryBarSpriteId], sStatusSummaryBar_SubspriteTable_Enter);
    gSprites[summaryBarSpriteId].x2 = bar_pos2_X;
    gSprites[summaryBarSpriteId].data[0] = bar_data0;
    if (isOpponent != FALSE)
    {
        gSprites[summaryBarSpriteId].x -= 96;
        gSprites[summaryBarSpriteId].oam.matrixNum = ST_OAM_HFLIP;
    }
    else
    {
        gSprites[summaryBarSpriteId].x += 96;
    }
    //_0804495A
    for (i = 0; i < PARTY_SIZE; i++)  //_08044970
    {
        ballIconSpritesIds[i] = CreateSpriteAtEnd(&sStatusSummaryBallsSpriteTemplates[isOpponent], bar_X, bar_Y - 4, 9);
        if (isBattleStart == FALSE)
        {
            gSprites[ballIconSpritesIds[i]].callback = SpriteCB_StatusSummaryBalls_OnSwitchout;
        }
        //_080449A0
        if (isOpponent == FALSE)
        {
            gSprites[ballIconSpritesIds[i]].x2 = 0;
            gSprites[ballIconSpritesIds[i]].y2 = 0;
        }
        //_080449BE
        gSprites[ballIconSpritesIds[i]].data[0] = summaryBarSpriteId;
        if (isOpponent == FALSE)
        {
            gSprites[ballIconSpritesIds[i]].x += 10 * i + 24;
            gSprites[ballIconSpritesIds[i]].data[1] = 7 * i + 10;
            gSprites[ballIconSpritesIds[i]].x2 = 120;
        }
        //_08044A18
        else
        {
            gSprites[ballIconSpritesIds[i]].x -= 10 * (PARTY_SIZE - 1 - i) + 24;
            gSprites[ballIconSpritesIds[i]].data[1] = 7 * (PARTY_SIZE - i) + 10;
            gSprites[ballIconSpritesIds[i]].x2 = -120;
        }
        //_08044A56
        gSprites[ballIconSpritesIds[i]].data[2] = isOpponent;
    }
    //_08044A76
    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
    {
        for (i = 0; i < PARTY_SIZE; i++)  //_08044A9A
        {
            if (gBattleTypeFlags & BATTLE_TYPE_MULTI) // && b[i] != HP_EMPTY_SLOT && b[i]
            {
                if (partyInfo[i].hp == HP_EMPTY_SLOT)
                {
                    //_08044AE6
                    gSprites[ballIconSpritesIds[i]].oam.tileNum++;
                    gSprites[ballIconSpritesIds[i]].data[7] = 1;
                    // to _08044B52
                }
                else if (partyInfo[i].hp == 0)
                {
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 3;
                    // to _08044B46
                }
                else if (partyInfo[i].status != 0)
                {
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 2;
                }
            }
            //_08044ADC
            else
            {
                if (i >= partyCount)
                {
                    //_08044AE6
                    gSprites[ballIconSpritesIds[i]].oam.tileNum++;
                    gSprites[ballIconSpritesIds[i]].data[7] = 1;
                    // to _08044B52
                }
                else if (partyInfo[i].hp == 0)
                {
                    //_08044B14
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 3;
                    // to _08044B46
                }
                else if (partyInfo[i].status != 0)
                {
                    gSprites[ballIconSpritesIds[i]].oam.tileNum += 2;
                }
            }
        }
    }
    //_08044B5E
    else
    {
        // Mismatch occurrs in this loop initialization
        j = PARTY_SIZE - 1;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
            {
                if (partyInfo[i].hp == HP_EMPTY_SLOT)
                {
                    gSprites[ballIconSpritesIds[j]].oam.tileNum++;
                    gSprites[ballIconSpritesIds[j]].data[7] = 1;
                }
                else if (partyInfo[i].hp == 0)
                {
                    gSprites[ballIconSpritesIds[j]].oam.tileNum += 3;
                }
                else if (partyInfo[i].status != 0)
                {
                    gSprites[ballIconSpritesIds[j]].oam.tileNum += 2;
                }
                j--;
            }
            else
            {
                if (i >= partyCount)
                {
                    gSprites[ballIconSpritesIds[j]].oam.tileNum++;
                    gSprites[ballIconSpritesIds[j]].data[7] = 1;
                }
                else if (partyInfo[i].hp == 0)
                {
                    gSprites[ballIconSpritesIds[j]].oam.tileNum += 3;
                }
                else if (partyInfo[i].status != 0)
                {
                    gSprites[ballIconSpritesIds[j]].oam.tileNum += 2;
                }
                j--;
            }
        }
    }
    //_08044C38
    taskId = CreateTask(TaskDummy, 5);
    gTasks[taskId].tBattler = battler;
    gTasks[taskId].tSummaryBarSpriteId = summaryBarSpriteId;

    for (i = 0; i < PARTY_SIZE; i++)
        gTasks[taskId].tBallIconSpriteId(i) = ballIconSpritesIds[i];

    gTasks[taskId].tIsBattleStart = isBattleStart;
    PlaySE12WithPanning(SE_BALL_TRAY_ENTER, 0);
    return taskId;
}

// Slide the party summary tray back offscreen
void Task_HidePartyStatusSummary(u8 taskId)
{
    u8 ballIconSpriteIds[PARTY_SIZE];
    bool8 isBattleStart;
    u8 summaryBarSpriteId;
    u8 battler;
    s32 i;

    isBattleStart = gTasks[taskId].tIsBattleStart;
    summaryBarSpriteId = gTasks[taskId].tSummaryBarSpriteId;
    battler = gTasks[taskId].tBattler;

    for (i = 0; i < PARTY_SIZE; i++)
        ballIconSpriteIds[i] = gTasks[taskId].tBallIconSpriteId(i);

    REG_BLDCNT = BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND;
    REG_BLDALPHA = BLDALPHA_BLEND(16, 0);
    gTasks[taskId].tBlend = 16;

    for (i = 0; i < PARTY_SIZE; i++)
        gSprites[ballIconSpriteIds[i]].oam.objMode = ST_OAM_OBJ_BLEND;

    gSprites[summaryBarSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    if (isBattleStart != FALSE)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetBattlerSide(battler) != B_SIDE_PLAYER)
            {
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].data[1] = 7 * i;
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].data[3] = 0;
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].data[4] = 0;
                gSprites[ballIconSpriteIds[PARTY_SIZE - 1 - i]].callback = SpriteCB_StatusSummaryBalls_Exit;
            }
            else
            {
                gSprites[ballIconSpriteIds[i]].data[1] = 7 * i;
                gSprites[ballIconSpriteIds[i]].data[3] = 0;
                gSprites[ballIconSpriteIds[i]].data[4] = 0;
                gSprites[ballIconSpriteIds[i]].callback = SpriteCB_StatusSummaryBalls_Exit;
            }
        }
        gSprites[summaryBarSpriteId].data[0] /= 2;
        gSprites[summaryBarSpriteId].data[1] = 0;
        gSprites[summaryBarSpriteId].callback = SpriteCB_StatusSummaryBar_Exit;
        SetSubspriteTables(&gSprites[summaryBarSpriteId], sStatusSummaryBar_SubspriteTable_Exit);
        gTasks[taskId].func = Task_HidePartyStatusSummary_BattleStart_1;
    }
    else
    {
        gTasks[taskId].func = Task_HidePartyStatusSummary_DuringBattle;
    }
}

static void Task_HidePartyStatusSummary_BattleStart_1(u8 taskId)
{
    u16 frameCounter = gTasks[taskId].data[11]++;

    if ((frameCounter & 1) == 0)
    {
        gTasks[taskId].tBlend--;
        if (gTasks[taskId].tBlend < 0)
            return;
        REG_BLDALPHA = BLDALPHA_BLEND(gTasks[taskId].tBlend, 16 - gTasks[taskId].tBlend);
    }
    if (gTasks[taskId].tBlend == 0)
        gTasks[taskId].func = Task_HidePartyStatusSummary_BattleStart_2;
}

static void Task_HidePartyStatusSummary_BattleStart_2(u8 taskId)
{
    u8 ballIconSpriteIds[PARTY_SIZE];
    s32 i;

    gTasks[taskId].tBlend--;
    if (gTasks[taskId].tBlend == -1)
    {
        u8 summaryBarSpriteId = gTasks[taskId].tSummaryBarSpriteId;

        for (i = 0; i < PARTY_SIZE; i++)
            ballIconSpriteIds[i] = gTasks[taskId].tBallIconSpriteId(i);
        DestroySpriteAndFreeResources(&gSprites[summaryBarSpriteId]);
        DestroySpriteAndFreeResources(&gSprites[ballIconSpriteIds[0]]);
        for (i = 1; i < PARTY_SIZE; i++)
            DestroySprite(&gSprites[ballIconSpriteIds[i]]);
    }
    else if (gTasks[taskId].tBlend == -3)
    {
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        DestroyTask(taskId);
    }
}

static void Task_HidePartyStatusSummary_DuringBattle(u8 taskId)
{
    u8 ballIconSpriteIds[PARTY_SIZE];
    s32 i;

    gTasks[taskId].tBlend--;
    // Same as above function except with this check.
    if (gTasks[taskId].tBlend >= 0)
    {
        REG_BLDALPHA = BLDALPHA_BLEND(gTasks[taskId].tBlend, 16 - gTasks[taskId].tBlend);
    }
    else if (gTasks[taskId].tBlend == -1)
    {
        u8 summaryBarSpriteId = gTasks[taskId].tSummaryBarSpriteId;

        for (i = 0; i < PARTY_SIZE; i++)
            ballIconSpriteIds[i] = gTasks[taskId].tBallIconSpriteId(i);

        DestroySpriteAndFreeResources(&gSprites[summaryBarSpriteId]);
        DestroySpriteAndFreeResources(&gSprites[ballIconSpriteIds[0]]);

        for (i = 1; i < PARTY_SIZE; i++)
            DestroySprite(&gSprites[ballIconSpriteIds[i]]);
    }
    else if (gTasks[taskId].tBlend == -3)
    {
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        DestroyTask(taskId);
    }
}

#undef tBattler
#undef tSummaryBarSpriteId
#undef tBallIconSpriteId
#undef tIsBattleStart
#undef tBlend

static void SpriteCB_StatusSummaryBar_Enter(struct Sprite *sprite)
{
    if (sprite->x2 != 0)
        sprite->x2 += sprite->data[0];
}

static void SpriteCB_StatusSummaryBar_Exit(struct Sprite *sprite)
{
    sprite->data[1] += 32;
    if (sprite->data[0] > 0)
        sprite->x2 += sprite->data[1] >> 4;
    else
        sprite->x2 -= sprite->data[1] >> 4;
    sprite->data[1] &= 0xF;
}

static void SpriteCB_StatusSummaryBalls_Enter(struct Sprite *sprite)
{
    u8 isOpponent;
    u16 xSpeed;
    s8 pan;

    if (sprite->data[1] > 0)
    {
        sprite->data[1]--;
        return;
    }
    isOpponent = sprite->data[2];
    xSpeed = sprite->data[3];
    xSpeed += 56;
    sprite->data[3] = xSpeed & 0xFFF0;
    if (isOpponent != 0)
    {
        sprite->x2 += xSpeed >> 4;
        if (sprite->x2 > 0)
            sprite->x2 = 0;
    }
    else
    {
        sprite->x2 -= xSpeed >> 4;
        if (sprite->x2 < 0)
            sprite->x2 = 0;
    }

    if (sprite->x2 == 0)
    {
        pan = SOUND_PAN_TARGET;
        if (isOpponent != 0)
            pan = SOUND_PAN_ATTACKER;

        if (sprite->data[7] != 0)
            PlaySE2WithPanning(SE_BALL_TRAY_EXIT, pan);
        else
            PlaySE1WithPanning(SE_BALL_TRAY_BALL, pan);

        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_StatusSummaryBalls_Exit(struct Sprite *sprite)
{
    u8 isOpponent;
    u16 xSpeed;

    if (sprite->data[1] > 0)
    {
        sprite->data[1]--;
        return;
    }
    isOpponent = sprite->data[2];
    xSpeed = sprite->data[3];
    xSpeed += 56;
    sprite->data[3] = xSpeed & 0xFFF0;
    if (isOpponent != 0)
        sprite->x2 += xSpeed >> 4;
    else
        sprite->x2 -= xSpeed >> 4;
    if (sprite->x2 + sprite->x > DISPLAY_WIDTH + 8
     || sprite->x2 + sprite->x < -8)
    {
        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_StatusSummaryBalls_OnSwitchout(struct Sprite *sprite)
{
    u8 barSpriteId = sprite->data[0];

    sprite->x2 = gSprites[barSpriteId].x2;
    sprite->y2 = gSprites[barSpriteId].y2;
}

static void UpdateNickInHealthbox(u8 healthboxSpriteId, struct Pokemon *mon)
{
    u8 nickname[POKEMON_NAME_LENGTH];
    u8 *ptr;
    u16 species;
    u8 gender;
    u8 language;
    s32 i;
    s32 numTiles;
    u8 *const *nicknameTextVram;

    StringCopy(gDisplayedStringBattle, sText_HealthboxNickname);
    GetMonData(mon, MON_DATA_NICKNAME, nickname);
    StringGet_Nickname(nickname);
    ptr = StringCopy(gDisplayedStringBattle + 3, nickname);
    ptr[0] = EXT_CTRL_CODE_BEGIN;
    ptr[1] = EXT_CTRL_CODE_SHADOW;
    ptr[2] = 2;
    ptr[3] = EXT_CTRL_CODE_BEGIN;
    ptr[4] = EXT_CTRL_CODE_COLOR;
    ptr += 5;
    gender = GetMonGender(mon);
    species = GetMonData(mon, MON_DATA_SPECIES);
    language = GetMonData(mon, MON_DATA_LANGUAGE);
    if (ShouldHideGenderIconForLanguage(species, nickname, language))
        gender = 100;
    switch (gender)
    {
    default:
        ptr[0] = TEXT_DYNAMIC_COLOR_2;
        ptr[1] = EOS;
        ptr += 1;
        break;
    case MON_MALE:
        ptr[0] = TEXT_DYNAMIC_COLOR_2;
        ptr[1] = CHAR_MALE;
        ptr[2] = EOS;
        ptr += 2;
        break;
    case MON_FEMALE:
        ptr[0] = TEXT_DYNAMIC_COLOR_1;
        ptr[1] = CHAR_FEMALE;
        ptr[2] = EOS;
        ptr += 2;
        break;
    }
    ptr[0] = EXT_CTRL_CODE_BEGIN;
    ptr[1] = EXT_CTRL_CODE_CLEAR_TO;
    ptr[2] = 0x37;
    ptr[3] = EOS;
    ptr = &eBattleInterfaceGfxBuffer[0x520 + GetBattlerPosition(gSprites[healthboxSpriteId].hMain_Battler) * 0x180];
    RenderTextHandleBold(ptr, gDisplayedStringBattle);

    i = 0;
    numTiles = 7;
    if (GetMonData(mon, MON_DATA_LANGUAGE) == LANGUAGE_JAPANESE
     && GetMonData(mon, MON_DATA_IS_EGG) == 0)
    {
        u8 *p = gDisplayedStringBattle;

        while (*p != EOS)
        {
            if (*p == EXT_CTRL_CODE_BEGIN)
            {
                p += GetExtCtrlCodeLength(p[1]) + 1;
            }
            else
            {
                u8 elementId;

                if ((*p >= 0x37 && *p <= 0x4A) || (*p >= 0x87 && *p <= 0x9A))
                    elementId = 0x2C;
                else if ((*p >= 0x4B && *p <= 0x4F) || (*p >= 0x9B && *p <= 0x9F))
                    elementId = 0x2D;
                else
                    elementId = 0x2B;

                CpuCopy32(GetHealthboxElementGfxPtr(elementId), ptr + 0x40 * i, TILE_SIZE_4BPP);
                i++;
                p++;
            }
        }
    }

    for (; i < numTiles; i++)
        CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_43), ptr + 64 * i, TILE_SIZE_4BPP);

    if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_PLAYER && !IsDoubleBattle())
    {
        nicknameTextVram = (u8 *const *)sPlayerSingleHealthboxNicknameTextVram;
        for (i = 0; i < numTiles; i++)
        {
            u8 *objVram = nicknameTextVram[i];

            objVram += gSprites[healthboxSpriteId].oam.tileNum * TILE_SIZE_4BPP;
            CpuCopy32(ptr, objVram, TILE_SIZE_4BPP);
            ptr += TILE_SIZE_4BPP;

            objVram += 0x100;
            CpuCopy32(ptr, objVram, TILE_SIZE_4BPP);
            ptr += TILE_SIZE_4BPP;
        }
    }
    else
    {
        if (GetBattlerSide(gSprites[healthboxSpriteId].hMain_Battler) == B_SIDE_PLAYER)
            nicknameTextVram = (u8 *const *)sPlayerDoubleHealthboxNicknameTextVram;
        else
            nicknameTextVram = (u8 *const *)sOpponentHealthboxNicknameTextVram;
        for (i = 0; i < numTiles; i++)
        {
            u8 *objVram = nicknameTextVram[i];

            objVram += gSprites[healthboxSpriteId].oam.tileNum * TILE_SIZE_4BPP;
            CpuCopy32(ptr, objVram, TILE_SIZE_4BPP);
            ptr += TILE_SIZE_4BPP;

            objVram += 0x100;
            CpuCopy32(ptr, objVram, TILE_SIZE_4BPP);
            ptr += TILE_SIZE_4BPP;
        }
    }
}

static void TryAddPokeballIconToHealthbox(u8 healthboxSpriteId, bool8 noStatus)
{
    u8 battler, healthBarSpriteId;

    if (gBattleTypeFlags & BATTLE_TYPE_WALLY_TUTORIAL)
        return;
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        return;

    battler = gSprites[healthboxSpriteId].hMain_Battler;
    if (GetBattlerSide(battler) != B_SIDE_PLAYER)
    {
        u16 species = GetMonData(&gEnemyParty[gBattlerPartyIndexes[battler]], MON_DATA_SPECIES);
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT) != 0)
        {
            healthBarSpriteId = gSprites[healthboxSpriteId].hMain_HealthBarSpriteId;
            if (noStatus != FALSE)
                CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_STATUS_BALL_CAUGHT), OBJ_VRAM0 + (gSprites[healthBarSpriteId].oam.tileNum + 8) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
            else
                CpuFill32(0, OBJ_VRAM0 + (gSprites[healthBarSpriteId].oam.tileNum + 8) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        }
    }
}

static void UpdateStatusIconInHealthbox(u8 healthboxSpriteId)
{
    s32 i;
    u8 battler, healthBarSpriteId;
    s32 status, pltAdder;
    const u8 *statusGfxPtr;
    s16 tileNumAdder;
    u8 statusPalId;

    battler = gSprites[healthboxSpriteId].hMain_Battler;
    healthBarSpriteId = gSprites[healthboxSpriteId].hMain_HealthBarSpriteId;
    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
    {
        status = GetMonData(&gPlayerParty[gBattlerPartyIndexes[battler]], MON_DATA_STATUS);
        if (!IsDoubleBattle())
            tileNumAdder = 0x1A;
        else
            tileNumAdder = 0x12;
    }
    else
    {
        status = GetMonData(&gEnemyParty[gBattlerPartyIndexes[battler]], MON_DATA_STATUS);
        tileNumAdder = 0x11;
    }

    if (status & STATUS1_SLEEP)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_SLP_BATTLER0, battler));
        statusPalId = PAL_STATUS_SLP;
    }
    else if (status & STATUS1_PSN_ANY)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_PSN_BATTLER0, battler));
        statusPalId = PAL_STATUS_PSN;
    }
    else if (status & STATUS1_BURN)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_BRN_BATTLER0, battler));
        statusPalId = PAL_STATUS_BRN;
    }
    else if (status & STATUS1_FREEZE)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_FRZ_BATTLER0, battler));
        statusPalId = PAL_STATUS_FRZ;
    }
    else if (status & STATUS1_PARALYSIS)
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(GetStatusIconForBattlerId(HEALTHBOX_GFX_STATUS_PRZ_BATTLER0, battler));
        statusPalId = PAL_STATUS_PAR;
    }
    else
    {
        statusGfxPtr = GetHealthboxElementGfxPtr(HEALTHBOX_GFX_39);

        for (i = 0; i < 3; i++)
            CpuCopy32(statusGfxPtr, OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + tileNumAdder + i) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);

        if (!gBattleSpriteInfo[battler].hpNumbersNoBars)
            CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_1), OBJ_VRAM0 + gSprites[healthBarSpriteId].oam.tileNum * TILE_SIZE_4BPP, 2 * TILE_SIZE_4BPP);

        TryAddPokeballIconToHealthbox(healthboxSpriteId, TRUE);
        return;
    }

    pltAdder = PLTT_ID(gSprites[healthboxSpriteId].oam.paletteNum);
    pltAdder += battler + 12;
    // I don't like writing the array index like this, but I can't get it to match otherwise.
    FillPalette(statusPalId[gStatusIconColors], pltAdder + OBJ_PLTT_OFFSET, PLTT_SIZEOF(1));
    CpuCopy16(gPlttBufferUnfaded + OBJ_PLTT_OFFSET + pltAdder, (void *)(OBJ_PLTT + pltAdder * sizeof(u16)), PLTT_SIZEOF(1));
    CpuCopy32(statusGfxPtr, OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + tileNumAdder) * TILE_SIZE_4BPP, 3 * TILE_SIZE_4BPP);
    if (IsDoubleBattle() == TRUE || GetBattlerSide(battler) == B_SIDE_OPPONENT)
    {
        if (!gBattleSpriteInfo[battler].hpNumbersNoBars)
        {
            CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_0), OBJ_VRAM0 + gSprites[healthBarSpriteId].oam.tileNum * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
            CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_65), OBJ_VRAM0 + (gSprites[healthBarSpriteId].oam.tileNum + 1) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        }
    }
    TryAddPokeballIconToHealthbox(healthboxSpriteId, FALSE);
}

static u8 GetStatusIconForBattlerId(u8 statusElementId, u8 battler)
{
    u8 ret = statusElementId;

    switch (statusElementId)
    {
    case HEALTHBOX_GFX_STATUS_PSN_BATTLER0:
        if (battler == 0)
            ret = HEALTHBOX_GFX_STATUS_PSN_BATTLER0;
        else if (battler == 1)
            ret = HEALTHBOX_GFX_STATUS_PSN_BATTLER1;
        else if (battler == 2)
            ret = HEALTHBOX_GFX_STATUS_PSN_BATTLER2;
        else
            ret = HEALTHBOX_GFX_STATUS_PSN_BATTLER3;
        break;
    case HEALTHBOX_GFX_STATUS_PRZ_BATTLER0:
        if (battler == 0)
            ret = HEALTHBOX_GFX_STATUS_PRZ_BATTLER0;
        else if (battler == 1)
            ret = HEALTHBOX_GFX_STATUS_PRZ_BATTLER1;
        else if (battler == 2)
            ret = HEALTHBOX_GFX_STATUS_PRZ_BATTLER2;
        else
            ret = HEALTHBOX_GFX_STATUS_PRZ_BATTLER3;
        break;
    case HEALTHBOX_GFX_STATUS_SLP_BATTLER0:
        if (battler == 0)
            ret = HEALTHBOX_GFX_STATUS_SLP_BATTLER0;
        else if (battler == 1)
            ret = HEALTHBOX_GFX_STATUS_SLP_BATTLER1;
        else if (battler == 2)
            ret = HEALTHBOX_GFX_STATUS_SLP_BATTLER2;
        else
            ret = HEALTHBOX_GFX_STATUS_SLP_BATTLER3;
        break;
    case HEALTHBOX_GFX_STATUS_FRZ_BATTLER0:
        if (battler == 0)
            ret = HEALTHBOX_GFX_STATUS_FRZ_BATTLER0;
        else if (battler == 1)
            ret = HEALTHBOX_GFX_STATUS_FRZ_BATTLER1;
        else if (battler == 2)
            ret = HEALTHBOX_GFX_STATUS_FRZ_BATTLER2;
        else
            ret = HEALTHBOX_GFX_STATUS_FRZ_BATTLER3;
        break;
    case HEALTHBOX_GFX_STATUS_BRN_BATTLER0:
        if (battler == 0)
            ret = HEALTHBOX_GFX_STATUS_BRN_BATTLER0;
        else if (battler == 1)
            ret = HEALTHBOX_GFX_STATUS_BRN_BATTLER1;
        else if (battler == 2)
            ret = HEALTHBOX_GFX_STATUS_BRN_BATTLER2;
        else
            ret = HEALTHBOX_GFX_STATUS_BRN_BATTLER3;
        break;
    }
    return ret;
}

static void UpdateSafariBallsTextOnHealthbox(u8 healthboxSpriteId)
{
    u8 *barFontGfx;
    u8 numTiles;
    u8 i;
    s32 tileIndex;
    u8 *addr;

    barFontGfx = &eBattleInterfaceGfxBuffer[0x520 + GetBattlerPosition(gSprites[healthboxSpriteId].hMain_Battler) * 0x180];
    numTiles = LANG_VAL(7, 7, 7, 8, 7);
    RenderTextHandleBold(barFontGfx, gText_SafariBalls);
    for (i = 0; i < numTiles; i++)
        CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_43), barFontGfx + i * 64, TILE_SIZE_4BPP);
    for (tileIndex = 3; tileIndex < 3 + numTiles; tileIndex++)
    {
        addr = OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + (tileIndex % 8) + (tileIndex / 8 * 64)) * TILE_SIZE_4BPP;
        CpuCopy32(barFontGfx, addr, TILE_SIZE_4BPP);
        barFontGfx += TILE_SIZE_4BPP;

        addr = OBJ_VRAM0 + (8 + gSprites[healthboxSpriteId].oam.tileNum + (tileIndex % 8) + (tileIndex / 8 * 64)) * TILE_SIZE_4BPP;
        CpuCopy32(barFontGfx, addr, TILE_SIZE_4BPP);
        barFontGfx += TILE_SIZE_4BPP;
    }

}

static void UpdateLeftNoOfBallsTextOnHealthbox(u8 healthboxSpriteId)
{
    u8 *textOrGfxPtr;
    u8 status;
    s32 numTiles;
    s32 i;

    textOrGfxPtr = StringCopy(gDisplayedStringBattle, gText_SafariBallLeft);
    textOrGfxPtr = AlignBoldTextInteger(textOrGfxPtr, gNumSafariBalls, 10, 1);
    StringAppend(textOrGfxPtr, BattleText_HighlightRed);
    status = GetBattlerPosition(gSprites[healthboxSpriteId].hMain_Battler);
    textOrGfxPtr = &eBattleInterfaceGfxBuffer[0x520 + status * 0x180];
    numTiles = LANG_VAL(5, 4, 6, 6, 5);
    RenderTextHandleBold(textOrGfxPtr, gDisplayedStringBattle);
    textOrGfxPtr = &eBattleInterfaceGfxBuffer[0x520 + status * 0x180 + 32];
    for (i = LANG_VAL(6, 3, 5, 6, 6); i < LANG_VAL(6, 3, 5, 6, 6) + numTiles; i++)
    {
        CpuCopy32(textOrGfxPtr, OBJ_VRAM0 + (gSprites[healthboxSpriteId].oam.tileNum + 0x18 + (i % 8) + (i / 8 * 64)) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        textOrGfxPtr += 64;
    }
}

void UpdateHealthboxAttribute(u8 healthboxSpriteId, struct Pokemon *mon, u8 elementId)
{
    u8 battler;
    u32 maxHp;
    u32 currHp;

    battler = gSprites[healthboxSpriteId].hMain_Battler;
    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
    {
        if (elementId == HEALTHBOX_LEVEL || elementId == HEALTHBOX_ALL)
            UpdateLvlInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_LEVEL));
        if (elementId == HEALTHBOX_CURRENT_HP || elementId == HEALTHBOX_ALL)
            UpdateHpTextInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_HP), HP_CURRENT);
        if (elementId == HEALTHBOX_MAX_HP || elementId == HEALTHBOX_ALL)
            UpdateHpTextInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_MAX_HP), HP_MAX);
        if (elementId == HEALTHBOX_HEALTH_BAR || elementId == HEALTHBOX_ALL)
        {
            LoadBattleBarGfx(0);
            maxHp = GetMonData(mon, MON_DATA_MAX_HP);
            currHp = GetMonData(mon, MON_DATA_HP);
            SetBattleBarStruct(battler, healthboxSpriteId, maxHp, currHp, 0);
            MoveBattleBar(battler, healthboxSpriteId, HEALTH_BAR, 0);
        }
        if (!IsDoubleBattle() && (elementId == HEALTHBOX_EXP_BAR || elementId == HEALTHBOX_ALL))
        {
            u16 species;
            u8 level;
            u32 exp;
            u32 currExpBarValue;
            u32 maxExpBarValue;
            u32 currLevelExp;

            LoadBattleBarGfx(3);
            species = GetMonData(mon, MON_DATA_SPECIES);
            level = GetMonData(mon, MON_DATA_LEVEL);
            exp = GetMonData(mon, MON_DATA_EXP);
            currLevelExp = gExperienceTables[gSpeciesInfo[species].growthRate][level];
            currExpBarValue = exp - currLevelExp;
            // BUG: At MAX_LEVEL, this reads past the growth rate row before the bar is cleared.
            maxExpBarValue = gExperienceTables[gSpeciesInfo[species].growthRate][level + 1] - currLevelExp;
            SetBattleBarStruct(battler, healthboxSpriteId, maxExpBarValue, currExpBarValue, 0);
            MoveBattleBar(battler, healthboxSpriteId, EXP_BAR, 0);
        }
        if (elementId == HEALTHBOX_NICK || elementId == HEALTHBOX_ALL)
            UpdateNickInHealthbox(healthboxSpriteId, mon);
        if (elementId == HEALTHBOX_STATUS_ICON || elementId == HEALTHBOX_ALL)
            UpdateStatusIconInHealthbox(healthboxSpriteId);
        if (elementId == HEALTHBOX_SAFARI_ALL_TEXT)
            UpdateSafariBallsTextOnHealthbox(healthboxSpriteId);
        if (elementId == HEALTHBOX_SAFARI_ALL_TEXT || elementId == HEALTHBOX_SAFARI_BALLS_TEXT)
            UpdateLeftNoOfBallsTextOnHealthbox(healthboxSpriteId);
    }
    else
    {
        if (elementId == HEALTHBOX_LEVEL || elementId == HEALTHBOX_ALL)
            UpdateLvlInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_LEVEL));
#if DEBUG
        if (gIsDebugMode == 1)
        {
            if (elementId == HEALTHBOX_CURRENT_HP || elementId == HEALTHBOX_ALL)
                UpdateHpTextInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_HP), HP_CURRENT);
            if (elementId == HEALTHBOX_MAX_HP || elementId == HEALTHBOX_ALL)
                UpdateHpTextInHealthbox(healthboxSpriteId, GetMonData(mon, MON_DATA_MAX_HP), HP_MAX);
        }
#endif
        if (elementId == HEALTHBOX_HEALTH_BAR || elementId == HEALTHBOX_ALL)
        {
            LoadBattleBarGfx(0);
            maxHp = GetMonData(mon, MON_DATA_MAX_HP);
            currHp = GetMonData(mon, MON_DATA_HP);
            SetBattleBarStruct(battler, healthboxSpriteId, maxHp, currHp, 0);
            MoveBattleBar(battler, healthboxSpriteId, HEALTH_BAR, 0);
        }
        if (elementId == HEALTHBOX_NICK || elementId == HEALTHBOX_ALL)
            UpdateNickInHealthbox(healthboxSpriteId, mon);
        if (elementId == HEALTHBOX_STATUS_ICON || elementId == HEALTHBOX_ALL)
            UpdateStatusIconInHealthbox(healthboxSpriteId);
    }
}

#define B_EXPBAR_PIXELS 64
#define B_HEALTHBAR_PIXELS 48

s32 MoveBattleBar(u8 battler, u8 healthboxSpriteId, u8 whichBar, u8 unused)
{
    s32 currentBarValue;

    if (whichBar == HEALTH_BAR)
    {
        currentBarValue = CalcNewBarValue(eBattleBars[battler].maxValue, eBattleBars[battler].oldValue, eBattleBars[battler].receivedValue, &eBattleBars[battler].currValue, B_HEALTHBAR_PIXELS / TILE_WIDTH, 1);
    }
    else
    {
        u16 expFraction;
        s32 receivedValue;

        expFraction = GetScaledExpFraction(eBattleBars[battler].oldValue, eBattleBars[battler].receivedValue, eBattleBars[battler].maxValue, B_EXPBAR_PIXELS / TILE_WIDTH);
        if (expFraction == 0)
            expFraction = 1;
        receivedValue = eBattleBars[battler].receivedValue;
        expFraction = abs(receivedValue / expFraction);
        currentBarValue = CalcNewBarValue(eBattleBars[battler].maxValue, eBattleBars[battler].oldValue, receivedValue, &eBattleBars[battler].currValue, B_EXPBAR_PIXELS / TILE_WIDTH, expFraction);
    }
    if (whichBar == EXP_BAR || (whichBar == HEALTH_BAR && (!gBattleSpriteInfo[battler].hpNumbersNoBars)))
        MoveBattleBarGraphically(battler, whichBar);

    if (currentBarValue == -1)
        eBattleBars[battler].currValue = 0;
    return currentBarValue;
}

static void MoveBattleBarGraphically(u8 battler, u8 whichBar)
{
    u8 array[B_EXPBAR_PIXELS / TILE_WIDTH];
    u8 filledPixelsCount, level;
    u8 barElementId;
    u8 i;

    switch (whichBar)
    {
    case HEALTH_BAR:
        filledPixelsCount = CalcBarFilledPixels(eBattleBars[battler].maxValue,
            eBattleBars[battler].oldValue,
            eBattleBars[battler].receivedValue,
            &eBattleBars[battler].currValue,
            array,
            B_HEALTHBAR_PIXELS / TILE_WIDTH);
        if (filledPixelsCount > (B_HEALTHBAR_PIXELS * 50 / 100))
            barElementId = HEALTHBOX_GFX_HP_BAR_GREEN;
        else if (filledPixelsCount > (B_HEALTHBAR_PIXELS * 20 / 100))
            barElementId = HEALTHBOX_GFX_HP_BAR_YELLOW;
        else
            barElementId = HEALTHBOX_GFX_HP_BAR_RED;
        for (i = 0; i < B_HEALTHBAR_PIXELS / TILE_WIDTH; i++)
        {
            u8 healthbarSpriteId = gSprites[eBattleBars[battler].healthboxSpriteId].hMain_HealthBarSpriteId;
            if (i < 2)
                CpuCopy32(GetHealthboxElementGfxPtr(barElementId) + array[i] * TILE_SIZE_4BPP, OBJ_VRAM0 + (gSprites[healthbarSpriteId].oam.tileNum + 2 + i) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
            else
                CpuCopy32(GetHealthboxElementGfxPtr(barElementId) + array[i] * TILE_SIZE_4BPP, OBJ_VRAM0 + 64 + (i + gSprites[healthbarSpriteId].oam.tileNum) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        }
        break;
    case EXP_BAR:
        CalcBarFilledPixels(eBattleBars[battler].maxValue,
            eBattleBars[battler].oldValue,
            eBattleBars[battler].receivedValue,
            &eBattleBars[battler].currValue,
            array,
            B_EXPBAR_PIXELS / TILE_WIDTH);
        level = GetMonData(&gPlayerParty[gBattlerPartyIndexes[battler]], MON_DATA_LEVEL);
        if (level == MAX_LEVEL)
        {
            for (i = 0; i < B_EXPBAR_PIXELS / TILE_WIDTH; i++)
                array[i] = 0;
        }
        for (i = 0; i < B_EXPBAR_PIXELS / TILE_WIDTH; i++)
        {
            if (i < 4)
                CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_12) + array[i] * TILE_SIZE_4BPP, OBJ_VRAM0 + (gSprites[eBattleBars[battler].healthboxSpriteId].oam.tileNum + 0x24 + i) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
            else
                CpuCopy32(GetHealthboxElementGfxPtr(HEALTHBOX_GFX_12) + array[i] * TILE_SIZE_4BPP, OBJ_VRAM0 + 0xB80 + (i + gSprites[eBattleBars[battler].healthboxSpriteId].oam.tileNum) * TILE_SIZE_4BPP, TILE_SIZE_4BPP);
        }
        break;
    }
}

static s32 CalcNewBarValue(s32 maxValue, s32 oldValue, s32 receivedValue, s32 *currValue, u8 scale, u16 toAdd)
{
    u8 totalPixels = scale * TILE_WIDTH;
    s32 currentValue;
    s32 ret;

    if (*currValue == -32768)
    {
        if (maxValue < totalPixels)
            *currValue = Q_24_8(oldValue);
        else
            *currValue = oldValue;
    }
    //_08045F8A
    oldValue -= receivedValue;
    if (oldValue < 0)
        oldValue = 0;
    else if (oldValue > maxValue)
        oldValue = maxValue;
    if (maxValue < totalPixels)
    {
        s32 currentInt = Q_24_8_TO_INT(*currValue);

        currentValue = *currValue;
        if (oldValue == currentInt && (currentValue & 0xFF) == 0)
            return -1;
    }
    else
    {
        currentValue = *currValue;
        if (oldValue == currentValue)
            return -1;
    }
    //_08045FC4
    if (maxValue < totalPixels)
    {
        s32 toAdd = (Q_24_8(maxValue)) / totalPixels;

        if (receivedValue < 0)
        {
            *currValue = currentValue + toAdd;
            ret = Q_24_8_TO_INT(*currValue);
            if (ret >= oldValue)
            {
                *currValue = Q_24_8(oldValue);
                ret = oldValue;
            }
        }
        //_08045FE2
        else
        {
            *currValue = currentValue - toAdd;
            ret = Q_24_8_TO_INT(*currValue);
            if ((*currValue & 0xFF) > 0)
                ret++;
            if (ret <= oldValue)
            {
                *currValue = Q_24_8(oldValue);
                ret = oldValue;
            }
        }
    }
    else
    {
        //_08045FFE
        if (receivedValue < 0)
        {
            *currValue += toAdd;
            if (*currValue > oldValue)
                *currValue = oldValue;
            ret = *currValue;
        }
        //_08046010
        else
        {
            *currValue -= toAdd;
            if (*currValue < oldValue)
                *currValue = oldValue;
            ret = *currValue;
        }
    }

    return ret;
}

static u8 CalcBarFilledPixels(s32 maxValue, s32 oldValue, s32 receivedValue, s32 *currValue, u8 *pixelsArray, u8 scale)
{
    s32 newValue = oldValue - receivedValue;
    u8 totalPixels, filledPixels;
    u8 i;
    u8 pixels;

    if (newValue < 0)
        newValue = 0;
    else if (newValue > maxValue)
        newValue = maxValue;
    totalPixels = scale * TILE_WIDTH;
    for (i = 0; i < scale; i++)
        pixelsArray[i] = 0;

    if (maxValue < totalPixels)
        pixels = Q_24_8_TO_INT(*currValue * totalPixels / maxValue);
    else
        pixels = *currValue * totalPixels / maxValue;

    filledPixels = pixels;

    if (filledPixels == 0 && newValue > 0)
    {
        pixelsArray[0] = 1;
        filledPixels = 1;
    }
    else
    {
        for (i = 0; i < scale; i++)
        {
            if (pixels >= TILE_WIDTH)
            {
                pixelsArray[i] = TILE_WIDTH;
            }
            else
            {
                pixelsArray[i] = pixels;
                break;
            }
            pixels -= TILE_WIDTH;
        }
    }

    return filledPixels;
}

// The party menu draws HP bars into its background tilemap.
s16 UpdatePartyMenuHpBar(struct PartyMenuHpBarInfo *barInfo, int *currValue, u16 *dest, int unused)
{
    u16 ret;
    s16 currentHp;

    ret = CalcNewBarValue(barInfo->maxValue, barInfo->oldValue, barInfo->receivedValue, currValue, B_HEALTHBAR_PIXELS / TILE_WIDTH, 1);
    WritePartyMenuHpBarTiles(barInfo, currValue, dest);
    if (barInfo->maxValue < B_HEALTHBAR_PIXELS)
        currentHp = Q_24_8_TO_INT(*currValue);
    else
        currentHp = *currValue;
    DummiedOutFunction(barInfo->maxValue, currentHp, unused);
    return ret;
}

static void WritePartyMenuHpBarTiles(struct PartyMenuHpBarInfo *barInfo, int *currValue, u16 *dest)
{
    u8 pixels[B_HEALTHBAR_PIXELS / TILE_WIDTH];
    u16 src[B_HEALTHBAR_PIXELS / TILE_WIDTH];
    u8 i;

    CalcBarFilledPixels(barInfo->maxValue, barInfo->oldValue, barInfo->receivedValue, currValue, (u8 *)pixels, B_HEALTHBAR_PIXELS / TILE_WIDTH);
    for (i = 0; i < B_HEALTHBAR_PIXELS / TILE_WIDTH; i++)
        src[i] = (barInfo->paletteNum << 12) | (barInfo->baseTileNum + pixels[i]);
    CpuCopy16(src, dest, sizeof(src));
}

static u8 GetScaledExpFraction(s32 oldValue, s32 receivedValue, s32 maxValue, u8 scale)
{
    u8 totalPixels = scale * TILE_WIDTH;
    s32 newVal = oldValue - receivedValue;
    s8 oldToMax;
    s8 newToMax;
    s32 result;

    if (newVal < 0)
        newVal = 0;
    else if (newVal > maxValue)
        newVal = maxValue;

    oldToMax = oldValue * totalPixels / maxValue;
    newToMax = newVal * totalPixels / maxValue;
    result = oldToMax - newToMax;

    return abs(result);
}

u8 GetScaledHPFraction(s16 hp, s16 maxhp, u8 scale)
{
    u8 result = hp * scale / maxhp;

    if (result == 0 && hp > 0)
        return 1;

    return result;
}

u8 GetHPBarLevel(s16 hp, s16 maxhp)
{
    int result;

    if (hp == maxhp)
    {
        result = HP_BAR_FULL;
    }
    else
    {
        u8 fraction = GetScaledHPFraction(hp, maxhp, B_HEALTHBAR_PIXELS);
        if (fraction > (B_HEALTHBAR_PIXELS * 50 / 100)) // More than half the bar is filled.
            result = HP_BAR_GREEN;
        else if (fraction > (B_HEALTHBAR_PIXELS * 20 / 100)) // More than a fifth of the bar is filled.
            result = HP_BAR_YELLOW;
        else if (fraction > 0)
            result = HP_BAR_RED;
        else
            result = HP_BAR_EMPTY;
    }

    return result;
}
