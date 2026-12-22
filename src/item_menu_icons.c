#include "global.h"
#include "battle.h"
#include "berry.h"
#include "decompress.h"
#include "graphics.h"
#include "item.h"
#include "item_menu.h"
#include "item_menu_icons.h"
#include "sprite.h"
#include "ewram.h"
#include "constants/items.h"

#define TAG_BAG_GFX 30000
#define TAG_ROTATING_BALL_GFX 8
#define TAG_BERRY_CHECK_CIRCLE_GFX 10000
#define TAG_BERRY_PIC_PAL 30020

// this file's functions
static void SpriteCB_BagVisual(struct Sprite *);
static void UpdateBagVisualPocketSwitch(struct Sprite *);
static void UpdateBagSpriteShake(struct Sprite *);
static void ResetBagSpriteShake(struct Sprite *);
static void SpriteCB_SwitchPocketRotatingBallContinue(struct Sprite *);

// The original layout leaves three bytes after sContextMenuNumItems.
// The reason for aligning this sprite ID is unknown.
EWRAM_DATA static u8 sPokeballSpriteId ALIGNED(4) = 0;

// static const rom data
static const u16 sRotatingBall_Pal[] = INCGFX_U16("graphics/bag/rotating_ball.pal", ".gbapal");
static const u8 sRotatingBall_Gfx[] = INCGFX_U8("graphics/bag/rotating_ball.png", ".4bpp");

const u8 gDebugEnigmaBerry_Gfx[] = INCGFX_U8("graphics/unused/cherry.png", ".4bpp");
const u16 gDebugEnigmaBerry_Pal[] = INCGFX_U16("graphics/unused/cherry.png", ".gbapal");

//------------------------------------------------------------------------------
// Bag Sprite
//------------------------------------------------------------------------------

static const struct OamData sBagOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 7,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_Bag_Closed[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_Items[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_KeyItems[] =
{
    ANIMCMD_FRAME(128, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_Pokeballs[] =
{
    ANIMCMD_FRAME(192, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_TMsHMs[] =
{
    ANIMCMD_FRAME(256, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_Berries[] =
{
    ANIMCMD_FRAME(320, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sBagSpriteAnimTable[] =
{
    [POCKET_NONE]       = sSpriteAnim_Bag_Closed,
    [POCKET_ITEMS]      = sSpriteAnim_Bag_Items,
    [POCKET_POKE_BALLS] = sSpriteAnim_Bag_Pokeballs,
    [POCKET_TM_HM]      = sSpriteAnim_Bag_TMsHMs,
    [POCKET_BERRIES]    = sSpriteAnim_Bag_Berries,
    [POCKET_KEY_ITEMS]  = sSpriteAnim_Bag_KeyItems,
};

static const union AffineAnimCmd sSpriteAffineAnim_BagShake[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -2, 2),
    AFFINEANIMCMD_FRAME(0, 0, 2, 4),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 2),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sBagAffineAnimCmds[] =
{
    sSpriteAffineAnim_BagShake,
};

const struct CompressedSpriteSheet gBagMaleSpriteSheet =
{
    gBagMaleTiles, (POCKETS_COUNT + 1) * 64 * TILE_SIZE_4BPP, TAG_BAG_GFX
};
const struct CompressedSpriteSheet gBagFemaleSpriteSheet =
{
    gBagFemaleTiles, (POCKETS_COUNT + 1) * 64 * TILE_SIZE_4BPP, TAG_BAG_GFX
};
const struct CompressedSpritePalette gBagPaletteTable =
{
    gBagPalette, TAG_BAG_GFX
};

#define sBagSettlePixels     data[0]
#define sBagSettleStepParity data[1]
#define sBagShakeTimer       data[2]
#define sBagSettleState      data[3]
#define sBagShakeState       data[4]

static void SpriteCB_InitBagVisual(struct Sprite *sprite)
{
    sprite->animNum = POCKET_NONE;
    sprite->sBagSettlePixels = 0;
    sprite->sBagSettleStepParity = 0;
    sprite->sBagShakeTimer = 0;
    sprite->sBagSettleState = 0;
    sprite->sBagShakeState = 0;
    sprite->callback = SpriteCB_BagVisual;
}

static void SpriteCB_BagVisual(struct Sprite *sprite)
{
    if (gBagVisualAnimRequest != -1)
        UpdateBagVisualPocketSwitch(sprite);
    if (gBagShakeRequested != 0)
        UpdateBagSpriteShake(sprite);
}

static void UpdateBagVisualPocketSwitch(struct Sprite *sprite)
{
    switch (sprite->sBagSettleState)
    {
    case 0:
        if (gBagVisualAnimRequest != 6)
        {
            sprite->animBeginning = TRUE;
            sprite->animNum = gBagVisualAnimRequest;
            gBagVisualAnimRequest = -1;
        }
        else
        {
            sprite->animBeginning = TRUE;
            sprite->animNum = POCKET_NONE;
            sprite->y -= 4;
            sprite->sBagSettlePixels = 4;
            sprite->sBagSettleState = 1;
            ResetBagSpriteShake(sprite);
        }
        break;
    case 1:
        if (sprite->sBagSettlePixels != 0)
        {
            if (sprite->sBagSettleStepParity != 0)
            {
                sprite->y++;
                sprite->sBagSettlePixels--;
            }
            sprite->sBagSettleStepParity = (sprite->sBagSettleStepParity + 1) & 1;
        }
        else
        {
            gBagVisualAnimRequest = -1;
            sprite->sBagSettleStepParity = 0;
            sprite->sBagSettleState = 0;
        }
        break;
    }
}

static void UpdateBagSpriteShake(struct Sprite *sprite)
{
    switch (sprite->sBagShakeState)
    {
    case 0:
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->affineAnims = sBagAffineAnimCmds;
        InitSpriteAffineAnim(sprite);
        sprite->sBagShakeState = 1;
        break;
    case 1:
        sprite->sBagShakeTimer++;
        if (sprite->sBagShakeTimer == 12)
            ResetBagSpriteShake(sprite);
        break;
    }
}

static void ResetBagSpriteShake(struct Sprite *sprite)
{
    gBagShakeRequested = 0;
    sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
    sprite->sBagShakeTimer = 0;
    sprite->sBagShakeState = 0;
    FreeOamMatrix(sprite->oam.matrixNum);
}

#undef sBagSettlePixels
#undef sBagSettleStepParity
#undef sBagShakeTimer
#undef sBagSettleState
#undef sBagShakeState
static const struct SpriteTemplate sBagSpriteTemplate =
{
    .tileTag = TAG_BAG_GFX,
    .paletteTag = TAG_BAG_GFX,
    .oam = &sBagOamData,
    .anims = sBagSpriteAnimTable,
    .images = NULL,
    .affineAnims = sBagAffineAnimCmds,
    .callback = SpriteCB_InitBagVisual,
};

void AddBagVisualSprite(void)
{
    CreateSprite(&sBagSpriteTemplate, 58, 40, 0);
}

//------------------------------------------------------------------------------
// Rotating Ball Sprite
//------------------------------------------------------------------------------

static const struct OamData sRotatingBallOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 4,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 8,
    .affineParam = 0,
};

static const union AffineAnimCmd sSpriteAffineAnim_RotatingBallRotation1[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 8, 32),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sSpriteAffineAnim_RotatingBallRotation2[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -8, 32),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sRotatingBallAffineAnimTable[] =
{
    sSpriteAffineAnim_RotatingBallRotation1,
    sSpriteAffineAnim_RotatingBallRotation2,
};

static const struct SpriteFrameImage sRotatingBallSpriteImageTable[] =
{
    {sRotatingBall_Gfx, sizeof(sRotatingBall_Gfx)},
};

static const struct SpritePalette sRotatingBallPaletteTable =
{
    sRotatingBall_Pal, TAG_ROTATING_BALL_GFX
};

#define sRotationTimer       data[0]
#define sRotationState       data[3]
#define sBaseCenterToCornerX data[5]
#define sBaseCenterToCornerY data[6]
#define sRotationDirection   data[7]

static void SpriteCB_SwitchPocketRotatingBallInit(struct Sprite *sprite)
{
    sprite->sRotationState = 0;
    sprite->sRotationTimer = 0;
    SpriteCB_SwitchPocketRotatingBallContinue(sprite);
    sprite->callback = SpriteCB_SwitchPocketRotatingBallContinue;
}

static void UpdateSwitchPocketRotatingBallCoords(struct Sprite *sprite)
{
    sprite->centerToCornerVecX = sprite->sBaseCenterToCornerX - ((sprite->sRotationTimer + 1) & 1);
    sprite->centerToCornerVecY = sprite->sBaseCenterToCornerY - ((sprite->sRotationTimer + 1) & 1);
}

static void SpriteCB_SwitchPocketRotatingBallContinue(struct Sprite *sprite)
{
    if (sprite->sRotationDirection != 0)
    {
        switch (sprite->sRotationState)
        {
        case 0:
            sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
            if (sprite->sRotationDirection == 1)
                sprite->affineAnims = sRotatingBallAffineAnimTable;
            else
                sprite->affineAnims = sRotatingBallAffineAnimTable + 1;
            InitSpriteAffineAnim(sprite);
            sprite->sRotationState = 1;
            sprite->sBaseCenterToCornerX = sprite->centerToCornerVecX;
            sprite->sBaseCenterToCornerY = sprite->centerToCornerVecY;
            UpdateSwitchPocketRotatingBallCoords(sprite);
            break;
        case 1:
            sprite->sRotationTimer++;
            UpdateSwitchPocketRotatingBallCoords(sprite);
            if (sprite->sRotationTimer == 32)
            {
                sprite->sRotationTimer = 0;
                sprite->sRotationState = 0;
                sprite->centerToCornerVecX = sprite->sBaseCenterToCornerX;
                sprite->centerToCornerVecY = sprite->sBaseCenterToCornerY;
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
                sprite->callback = SpriteCallbackDummy;
            }
            break;
        }
    }
}

static const struct SpriteTemplate sRotatingBallSpriteTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_ROTATING_BALL_GFX,
    .oam = &sRotatingBallOamData,
    .anims = sBagSpriteAnimTable,
    .images = sRotatingBallSpriteImageTable,
    .affineAnims = sRotatingBallAffineAnimTable,
    .callback = SpriteCB_SwitchPocketRotatingBallInit,
};

void AddSwitchPocketRotatingBallSprite(u8 rotationDirection)
{
    LoadSpritePalette(&sRotatingBallPaletteTable);
    sPokeballSpriteId = CreateSprite(&sRotatingBallSpriteTemplate, 16, 88, 0);
    gSprites[sPokeballSpriteId].sRotationDirection = rotationDirection;
}

#undef sRotationTimer
#undef sRotationState
#undef sBaseCenterToCornerX
#undef sBaseCenterToCornerY
#undef sRotationDirection

void RemoveSwitchPocketRotatingBallSprite(void)
{
    FreeSpritePaletteByTag(TAG_ROTATING_BALL_GFX);
    FreeOamMatrix(gSprites[sPokeballSpriteId].oam.matrixNum);
    DestroySprite(&gSprites[sPokeballSpriteId]);
}

static const struct OamData sBerryPicOamData =
{
    .y = 0,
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
    .paletteNum = 7,
    .affineParam = 0,
};

static const struct OamData sBerryPicRotatingOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 7,
    .affineParam = 0,
};

static const union AnimCmd sAnim_BerryPic[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sBerryPicSpriteAnimTable[] =
{
    sAnim_BerryPic,
};

static const struct SpriteFrameImage sBerryPicSpriteImageTable[] =
{
    {ewramBerryPic, 8 * 8 * TILE_SIZE_4BPP},
};

static void SpriteCB_BerrySprite(struct Sprite *);
static const struct SpriteTemplate sBerryPicSpriteTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_BERRY_PIC_PAL,
    .oam = &sBerryPicOamData,
    .anims = sBerryPicSpriteAnimTable,
    .images = sBerryPicSpriteImageTable,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_BerrySprite,
};

static const union AffineAnimCmd sSpriteAffineAnim_BerryPicRotation1[] =
{
    AFFINEANIMCMD_FRAME(-1, -1, -3, 96),
    AFFINEANIMCMD_FRAME(0, 0, 0, 16),
    AFFINEANIMCMD_FRAME(-2, -2, -1, 64),
    AFFINEANIMCMD_FRAME(-8, 0, 0, 16),
    AFFINEANIMCMD_FRAME(0, -8, 0, 16),
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_JUMP(0),
};

static const union AffineAnimCmd sSpriteAffineAnim_BerryPicRotation2[] =
{
    AFFINEANIMCMD_FRAME(-1, -1, 3, 96),
    AFFINEANIMCMD_FRAME(0, 0, 0, 16),
    AFFINEANIMCMD_FRAME(-2, -2, 1, 64),
    AFFINEANIMCMD_FRAME(-8, 0, 0, 16),
    AFFINEANIMCMD_FRAME(0, -8, 0, 16),
    AFFINEANIMCMD_FRAME(256, 256, 0, 0),
    AFFINEANIMCMD_JUMP(0),
};

static const union AffineAnimCmd *const sBerryPicRotatingAnimCmds[] =
{
    sSpriteAffineAnim_BerryPicRotation1,
    sSpriteAffineAnim_BerryPicRotation2,
};

static const struct SpriteTemplate sBerryPicRotatingSpriteTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_BERRY_PIC_PAL,
    .oam = &sBerryPicRotatingOamData,
    .anims = sBerryPicSpriteAnimTable,
    .images = sBerryPicSpriteImageTable,
    .affineAnims = sBerryPicRotatingAnimCmds,
    .callback = SpriteCallbackDummy,
};

struct CompressedTilesPal
{
    const u32 *lzPic;
    const u32 *lzPalette;
};

static const struct CompressedTilesPal sBerryPicTable[] =
{
    [ITEM_TO_BERRY(ITEM_CHERI_BERRY)  - 1] = {gBerryPic_Cheri,  gBerryPalette_Cheri},
    [ITEM_TO_BERRY(ITEM_CHESTO_BERRY) - 1] = {gBerryPic_Chesto, gBerryPalette_Chesto},
    [ITEM_TO_BERRY(ITEM_PECHA_BERRY)  - 1] = {gBerryPic_Pecha,  gBerryPalette_Pecha},
    [ITEM_TO_BERRY(ITEM_RAWST_BERRY)  - 1] = {gBerryPic_Rawst,  gBerryPalette_Rawst},
    [ITEM_TO_BERRY(ITEM_ASPEAR_BERRY) - 1] = {gBerryPic_Aspear, gBerryPalette_Aspear},
    [ITEM_TO_BERRY(ITEM_LEPPA_BERRY)  - 1] = {gBerryPic_Leppa,  gBerryPalette_Leppa},
    [ITEM_TO_BERRY(ITEM_ORAN_BERRY)   - 1] = {gBerryPic_Oran,   gBerryPalette_Oran},
    [ITEM_TO_BERRY(ITEM_PERSIM_BERRY) - 1] = {gBerryPic_Persim, gBerryPalette_Persim},
    [ITEM_TO_BERRY(ITEM_LUM_BERRY)    - 1] = {gBerryPic_Lum,    gBerryPalette_Lum},
    [ITEM_TO_BERRY(ITEM_SITRUS_BERRY) - 1] = {gBerryPic_Sitrus, gBerryPalette_Sitrus},
    [ITEM_TO_BERRY(ITEM_FIGY_BERRY)   - 1] = {gBerryPic_Figy,   gBerryPalette_Figy},
    [ITEM_TO_BERRY(ITEM_WIKI_BERRY)   - 1] = {gBerryPic_Wiki,   gBerryPalette_Wiki},
    [ITEM_TO_BERRY(ITEM_MAGO_BERRY)   - 1] = {gBerryPic_Mago,   gBerryPalette_Mago},
    [ITEM_TO_BERRY(ITEM_AGUAV_BERRY)  - 1] = {gBerryPic_Aguav,  gBerryPalette_Aguav},
    [ITEM_TO_BERRY(ITEM_IAPAPA_BERRY) - 1] = {gBerryPic_Iapapa, gBerryPalette_Iapapa},
    [ITEM_TO_BERRY(ITEM_RAZZ_BERRY)   - 1] = {gBerryPic_Razz,   gBerryPalette_Razz},
    [ITEM_TO_BERRY(ITEM_BLUK_BERRY)   - 1] = {gBerryPic_Bluk,   gBerryPalette_Bluk},
    [ITEM_TO_BERRY(ITEM_NANAB_BERRY)  - 1] = {gBerryPic_Nanab,  gBerryPalette_Nanab},
    [ITEM_TO_BERRY(ITEM_WEPEAR_BERRY) - 1] = {gBerryPic_Wepear, gBerryPalette_Wepear},
    [ITEM_TO_BERRY(ITEM_PINAP_BERRY)  - 1] = {gBerryPic_Pinap,  gBerryPalette_Pinap},
    [ITEM_TO_BERRY(ITEM_POMEG_BERRY)  - 1] = {gBerryPic_Pomeg,  gBerryPalette_Pomeg},
    [ITEM_TO_BERRY(ITEM_KELPSY_BERRY) - 1] = {gBerryPic_Kelpsy, gBerryPalette_Kelpsy},
    [ITEM_TO_BERRY(ITEM_QUALOT_BERRY) - 1] = {gBerryPic_Qualot, gBerryPalette_Qualot},
    [ITEM_TO_BERRY(ITEM_HONDEW_BERRY) - 1] = {gBerryPic_Hondew, gBerryPalette_Hondew},
    [ITEM_TO_BERRY(ITEM_GREPA_BERRY)  - 1] = {gBerryPic_Grepa,  gBerryPalette_Grepa},
    [ITEM_TO_BERRY(ITEM_TAMATO_BERRY) - 1] = {gBerryPic_Tamato, gBerryPalette_Tamato},
    [ITEM_TO_BERRY(ITEM_CORNN_BERRY)  - 1] = {gBerryPic_Cornn,  gBerryPalette_Cornn},
    [ITEM_TO_BERRY(ITEM_MAGOST_BERRY) - 1] = {gBerryPic_Magost, gBerryPalette_Magost},
    [ITEM_TO_BERRY(ITEM_RABUTA_BERRY) - 1] = {gBerryPic_Rabuta, gBerryPalette_Rabuta},
    [ITEM_TO_BERRY(ITEM_NOMEL_BERRY)  - 1] = {gBerryPic_Nomel,  gBerryPalette_Nomel},
    [ITEM_TO_BERRY(ITEM_SPELON_BERRY) - 1] = {gBerryPic_Spelon, gBerryPalette_Spelon},
    [ITEM_TO_BERRY(ITEM_PAMTRE_BERRY) - 1] = {gBerryPic_Pamtre, gBerryPalette_Pamtre},
    [ITEM_TO_BERRY(ITEM_WATMEL_BERRY) - 1] = {gBerryPic_Watmel, gBerryPalette_Watmel},
    [ITEM_TO_BERRY(ITEM_DURIN_BERRY)  - 1] = {gBerryPic_Durin,  gBerryPalette_Durin},
    [ITEM_TO_BERRY(ITEM_BELUE_BERRY)  - 1] = {gBerryPic_Belue,  gBerryPalette_Belue},
    [ITEM_TO_BERRY(ITEM_LIECHI_BERRY) - 1] = {gBerryPic_Liechi, gBerryPalette_Liechi},
    [ITEM_TO_BERRY(ITEM_GANLON_BERRY) - 1] = {gBerryPic_Ganlon, gBerryPalette_Ganlon},
    [ITEM_TO_BERRY(ITEM_SALAC_BERRY)  - 1] = {gBerryPic_Salac,  gBerryPalette_Salac},
    [ITEM_TO_BERRY(ITEM_PETAYA_BERRY) - 1] = {gBerryPic_Petaya, gBerryPalette_Petaya},
    [ITEM_TO_BERRY(ITEM_APICOT_BERRY) - 1] = {gBerryPic_Apicot, gBerryPalette_Apicot},
    [ITEM_TO_BERRY(ITEM_LANSAT_BERRY) - 1] = {gBerryPic_Lansat, gBerryPalette_Lansat},
    [ITEM_TO_BERRY(ITEM_STARF_BERRY)  - 1] = {gBerryPic_Starf,  gBerryPalette_Starf},
    [ITEM_TO_BERRY(ITEM_ENIGMA_BERRY) - 1] = {gBerryPic_Enigma, gBerryPalette_Enigma},
};

static void ArrangeBerryGfx(const u8 *src, u8 *dest)
{
    u8 i;
    u8 j;

    memset(dest, 0, 8 * 8 * TILE_SIZE_4BPP);
    dest += 8 * TILE_SIZE_4BPP;
    for (i = 0; i < 6; i++)
    {
        dest += TILE_SIZE_4BPP;
        for (j = 0; j < 6; j++)
        {
            memcpy(dest, src, TILE_SIZE_4BPP);
            dest += TILE_SIZE_4BPP;
            src += TILE_SIZE_4BPP;
        }
        if (i != 5)
            dest += TILE_SIZE_4BPP;
    }
}

static void LoadBerryGfx(u8 berryId)
{
    struct SpritePalette spritePal;

    if (berryId == (ITEM_TO_BERRY(ITEM_ENIGMA_BERRY) - 1) && IsEnigmaBerryValid() == TRUE)
    {
        ArrangeBerryGfx(gSaveBlock1.enigmaBerry.pic, ewramBerryPic);
        spritePal.data = gSaveBlock1.enigmaBerry.palette;
        spritePal.tag = TAG_BERRY_PIC_PAL;
        LoadSpritePalette(&spritePal);
    }
    else
    {
        spritePal.data = (u16 *)sBerryPicTable[berryId].lzPalette;
        spritePal.tag = TAG_BERRY_PIC_PAL;
        LoadCompressedSpritePalette((struct CompressedSpritePalette *)&spritePal);
        LZDecompressWram(sBerryPicTable[berryId].lzPic, ewramBerryPicTemp);
        ArrangeBerryGfx(ewramBerryPicTemp, ewramBerryPic);
    }
}

u8 CreateBerryTagSprite(u8 berryId, s16 x, s16 y)
{
    LoadBerryGfx(berryId);
    return CreateSprite(&sBerryPicSpriteTemplate, x, y, 0);
}

static void SpriteCB_BerrySprite(struct Sprite *sprite)
{
    sprite->y2 = -gBattle_BG1_Y;
}

void FreeBerryTagSpritePalette(void)
{
    FreeSpritePaletteByTag(TAG_BERRY_PIC_PAL);
    FreeSpritePaletteByTag(TAG_ROTATING_BALL_GFX);
}

u8 CreateSpinningBerrySprite(u8 berryId, u8 x, u8 y, bool8 startAffine)
{
    u8 spriteId;

    FreeSpritePaletteByTag(TAG_BERRY_PIC_PAL);
    LoadBerryGfx(berryId);
    spriteId = CreateSprite(&sBerryPicRotatingSpriteTemplate, x, y, 0);
    if (startAffine == TRUE)
        StartSpriteAffineAnim(&gSprites[spriteId], 1);
    return spriteId;
}

const struct CompressedSpriteSheet gBerryCheckCircleSpriteSheet = {gBerryCheckCircle_Gfx, 64 * TILE_SIZE_4BPP, TAG_BERRY_CHECK_CIRCLE_GFX};

const struct CompressedSpritePalette gBerryCheckCirclePaletteTable = {gBerryCheck_Pal, TAG_BERRY_CHECK_CIRCLE_GFX};

static const struct OamData sBerryCheckCircleOamData =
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

static const union AnimCmd sSpriteAnim_BerryCheckCircle[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sBerryCheckCircleSpriteAnimTable[] =
{
    sSpriteAnim_BerryCheckCircle,
};

static const struct SpriteTemplate sBerryCheckCircleSpriteTemplate =
{
    .tileTag = TAG_BERRY_CHECK_CIRCLE_GFX,
    .paletteTag = TAG_BERRY_CHECK_CIRCLE_GFX,
    .oam = &sBerryCheckCircleOamData,
    .anims = sBerryCheckCircleSpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_BerrySprite,
};

u8 CreateBerryFlavorCircleSprite(s16 x)
{
    return CreateSprite(&sBerryCheckCircleSpriteTemplate, x, 99, 0);
}
