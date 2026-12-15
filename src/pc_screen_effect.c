#include "global.h"
#include "constants/rgb.h"
#include "main.h"
#include "palette.h"
#include "sprite.h"
#include "pc_screen_effect.h"
#include "fldeff_misc.h"
static void HBlankCB_PCScreenBlend(void);
static void HBlankCB_PCScreenReveal(void);
static void SpriteCB_PCScreenMoveOutward(struct Sprite *);
static void SpriteCB_PCScreenMoveInward(struct Sprite *);
static void HBlankIntrOn(IntrFunc);
static void HBlankIntrOff(void);

struct OamData gPCScreenEffectOam = {
    .shape = SPRITE_SHAPE(32x8),
    .size = SPRITE_SIZE(32x8)
};

union AnimCmd gPCScreenEffectAnim[] = {
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

const union AnimCmd *gPCScreenEffectAnimTable[] = {
    gPCScreenEffectAnim
};

u16 gPCScreenEffectPal[] = INCGFX_U16("graphics/pc_screen_effect/palette.pal", ".gbapal");
u8 gPCScreenEffectGfx[] = INCGFX_U8("graphics/pc_screen_effect/tiles.png", ".4bpp");

EWRAM_DATA struct PCScreenEffectStruct *gPCScreenEffect = NULL;

#define PC_SCREEN_EFFECT_SPRITE_COUNT 8

#define sXDelta     data[0]
#define sDirection  data[1]
#define sTargetX    data[2]
#define sFinished   data[4]

void ComputerScreenOpenEffect(struct PCScreenEffectStruct *effect)
{
    u16 i;

    struct SpriteSheet sprSheet = { gPCScreenEffectGfx, sizeof(gPCScreenEffectGfx), 0 };
    struct SpritePalette sprPalette = { gPCScreenEffectPal, 0 };
    struct SpriteTemplate sprTemplate =
        {
            0,
            0,
            &gPCScreenEffectOam,
            gPCScreenEffectAnimTable,
            NULL,
            gDummySpriteAffineAnimTable,
            SpriteCB_PCScreenMoveOutward,
        };

    sprSheet.tag = effect->tileTag;
    sprTemplate.tileTag =  effect->tileTag;
    sprPalette.tag = effect->paletteTag;
    sprTemplate.paletteTag = effect->paletteTag;

    LoadSpriteSheet(&sprSheet);
    LoadSpritePalette(&sprPalette);

    effect->revealHalfHeight = 1;
    effect->spritesFinished = 0;
    effect->state = 0;
    effect->selectedPalettes  = ~(0x10000 << IndexOfSpritePaletteTag(effect->paletteTag)) & PALETTES_OBJECTS;

    if (effect->horzIncrement == 0)
        effect->horzIncrement = 16;

    if (effect->vertIncrement == 0)
        effect->vertIncrement = 20;

    gPCScreenEffect = effect;

    for (i = 0; i < PC_SCREEN_EFFECT_SPRITE_COUNT; i++)
    {
        u8 spriteId = CreateSprite(&sprTemplate, 32 * i + 8, DISPLAY_HEIGHT / 2, 0);
        if (spriteId == MAX_SPRITES)
            break;
        gSprites[spriteId].sXDelta = (i < 4) ? -effect->horzIncrement : effect->horzIncrement;
    }

    REG_BLDCNT = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_LIGHTEN;
    REG_BLDY = 16;
}

bool8 UpdateComputerScreenOpenEffect(void)
{
    if (gPCScreenEffect->state == 0)
    {
        BlendPalettes(gPCScreenEffect->selectedPalettes, 16, RGB_WHITEALPHA);
        HBlankIntrOn(HBlankCB_PCScreenBlend);
        gPCScreenEffect->state++;
    }

    if (gPCScreenEffect->spritesFinished < PC_SCREEN_EFFECT_SPRITE_COUNT)
        return FALSE;

    gPCScreenEffect->revealHalfHeight += gPCScreenEffect->vertIncrement;

    if (gPCScreenEffect->revealHalfHeight >= DISPLAY_HEIGHT / 2)
    {
        gPCScreenEffect->revealHalfHeight = DISPLAY_HEIGHT / 2;
        REG_BLDCNT = 0;
        REG_BLDY = 0;
        HBlankIntrOff();
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void ComputerScreenCloseEffect(struct PCScreenEffectStruct * effect)
{
    u16 i;
    u8 spriteId;

    struct SpriteSheet spriteSheet = { gPCScreenEffectGfx, sizeof(gPCScreenEffectGfx), 0 };
    struct SpritePalette spritePalette = { gPCScreenEffectPal, 0 };
    struct SpriteTemplate spriteTemplate =
        {
            0,
            0,
            &gPCScreenEffectOam,
            gPCScreenEffectAnimTable,
            NULL,
            gDummySpriteAffineAnimTable,
            SpriteCB_PCScreenMoveInward,
        };

    spriteSheet.tag = effect->tileTag;
    spriteTemplate.tileTag = effect->tileTag;
    spritePalette.tag = effect->paletteTag;
    spriteTemplate.paletteTag = effect->paletteTag;

    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&spritePalette);

    effect->revealHalfHeight = DISPLAY_HEIGHT / 2;
    effect->state = 0;
    effect->spritesFinished = 0;
    effect->selectedPalettes = PALETTES_OBJECTS & ~(0x10000 << IndexOfSpritePaletteTag(effect->paletteTag));
    if (effect->horzIncrement == 0)
        effect->horzIncrement = 16;
    if (effect->vertIncrement == 0)
        effect->vertIncrement = 20;
    gPCScreenEffect = effect;

    for (i = 0; i < PC_SCREEN_EFFECT_SPRITE_COUNT; i++)
    {
        if (i < 4)
        {
            spriteId = CreateSprite(&spriteTemplate, i * 32 - 0x70, DISPLAY_HEIGHT / 2, 0);
            if (spriteId == MAX_SPRITES)
                break;
            gSprites[spriteId].sXDelta = effect->horzIncrement;
            gSprites[spriteId].sDirection = 1;
        }
        else
        {
            // Fakematching
            spriteId = CreateSprite(&spriteTemplate, ((i << 21) + (0x80 << 16)) >> 16, DISPLAY_HEIGHT / 2, 0);
            if (spriteId == MAX_SPRITES)
                break;
            gSprites[spriteId].sXDelta = -effect->horzIncrement;
            gSprites[spriteId].sDirection = -1;
        }
        gSprites[spriteId].sTargetX = i * 32 + 8;
        gSprites[spriteId].sFinished = FALSE;
        gSprites[spriteId].invisible = TRUE;
    }
    REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
    REG_BLDY = 16;
    HBlankIntrOn(HBlankCB_PCScreenReveal);
}

bool8 UpdateComputerScreenCloseEffect(void)
{
    switch (gPCScreenEffect->state)
    {
        case 0:
            gPCScreenEffect->revealHalfHeight -= gPCScreenEffect->vertIncrement;
            if (gPCScreenEffect->revealHalfHeight < 2)
            {
                BlendPalettes(gPCScreenEffect->selectedPalettes, 16, RGB_WHITEALPHA);
                SetHBlankCallback(HBlankCB_PCScreenBlend);
                gPCScreenEffect->revealHalfHeight = 1;
                gPCScreenEffect->state++;
            }
            break;
        case 1:
            if (gPCScreenEffect->spritesFinished == PC_SCREEN_EFFECT_SPRITE_COUNT)
            {
                BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
                gPCScreenEffect->state++;
            }
            break;
        case 2:
            REG_BLDCNT = 0;
            REG_BLDY = 0;
            FreeSpriteTilesByTag(gPCScreenEffect->tileTag);
            FreeSpritePaletteByTag(gPCScreenEffect->paletteTag);
            HBlankIntrOff();
            gPCScreenEffect->state++;
            return TRUE;
        default:
            return TRUE;
    }
    return FALSE;
}

static void HBlankCB_PCScreenBlend(void)
{
    vu16 vcount = REG_VCOUNT & 0xFF;
    if (vcount == DISPLAY_HEIGHT / 2)
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_EFFECT_LIGHTEN;
    else
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
}

static void HBlankCB_PCScreenReveal(void)
{
    vu16 vcount = REG_VCOUNT & 0xFF;
    if (vcount > DISPLAY_HEIGHT / 2 - gPCScreenEffect->revealHalfHeight && vcount < DISPLAY_HEIGHT / 2 + gPCScreenEffect->revealHalfHeight)
        REG_BLDY = 0;
    else
        REG_BLDY = 16;
}

static void SpriteCB_PCScreenMoveOutward(struct Sprite *sprite)
{
    sprite->x += sprite->sXDelta;
    if (sprite->x < -0x08 || sprite->x > DISPLAY_WIDTH + 8)
    {
        DestroySprite(sprite);
        gPCScreenEffect->spritesFinished++;
        if (gPCScreenEffect->spritesFinished == PC_SCREEN_EFFECT_SPRITE_COUNT)
        {
            FreeSpriteTilesByTag(gPCScreenEffect->tileTag);
            FreeSpritePaletteByTag(gPCScreenEffect->paletteTag);
            BlendPalettes(gPCScreenEffect->selectedPalettes, 0, RGB_WHITEALPHA);
            SetHBlankCallback(HBlankCB_PCScreenReveal);
        }
    }
}

static void SpriteCB_PCScreenMoveInward(struct Sprite *sprite)
{
    if (sprite->sFinished == FALSE && gPCScreenEffect->revealHalfHeight == 1)
    {
        sprite->x += sprite->sXDelta;
        if (sprite->x > -0x10 && sprite->x < DISPLAY_WIDTH + 16)
            sprite->invisible = FALSE;
        if (sprite->sDirection > 0)
        {
            if (sprite->x >= sprite->sTargetX)
                sprite->sFinished = TRUE;
        }
        else
        {
            if (sprite->x <= sprite->sTargetX)
                sprite->sFinished = TRUE;
        }
        if (sprite->sFinished)
        {
            gPCScreenEffect->spritesFinished++;
            sprite->x = sprite->sTargetX;
        }
    }
}

#undef sXDelta
#undef sDirection
#undef sTargetX
#undef sFinished

#undef PC_SCREEN_EFFECT_SPRITE_COUNT

static void HBlankIntrOn(IntrFunc cb)
{
    u16 imeBak;
    INTR_CHECK |= INTR_FLAG_HBLANK;
    REG_DISPSTAT |= DISPSTAT_HBLANK_INTR;
    imeBak = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_HBLANK;
    REG_IME = imeBak;
    gMain.intrCheck |= INTR_FLAG_HBLANK;
    SetHBlankCallback(cb);
}

static void HBlankIntrOff(void)
{
    u16 imeBak;
    INTR_CHECK &= ~INTR_FLAG_HBLANK;
    REG_DISPSTAT &= ~DISPSTAT_HBLANK_INTR;
    imeBak = REG_IME;
    REG_IME = 0;
    REG_IE &= ~INTR_FLAG_HBLANK;
    REG_IME = imeBak;
    gMain.intrCheck &= ~INTR_FLAG_HBLANK;
    SetHBlankCallback(NULL);
}
