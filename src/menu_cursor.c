#include "global.h"
#include "menu_cursor.h"
#include "palette.h"
#include "sprite.h"

#define GFXTAG_OUTLINE_CURSOR           0xFFF0
#define GFXTAG_BLENDED_OUTLINE_CURSOR   0xFFF1
#define PALTAG_OUTLINE_CURSOR           0xFFF0
#define PALTAG_BLENDED_OUTLINE_CURSOR   0xFFF1

EWRAM_DATA static u16 sMenuCursorPalette[PLTT_SIZE_4BPP / sizeof(u16)] = {};
EWRAM_DATA static struct Subsprite sMenuCursorSubsprites[10] = {0};
EWRAM_DATA static u8 sOutlineCursorSpriteId = 0;
EWRAM_DATA static u8 sOutlineCursorWindowSpriteId = 0;
EWRAM_DATA static u8 sBlendedOutlineCursorSpriteId = 0;
EWRAM_DATA static u8 sWasObjWindowEnabled = 0;
EWRAM_DATA static u8 sSavedWinOutHigh = 0;

#if ENGLISH
#include "data/menu_cursor_en.h"
#elif GERMAN
#include "data/menu_cursor_de.h"
#endif // ENGLISH/GERMAN

void ResetOutlineCursorState(void)
{
    sOutlineCursorSpriteId = MAX_SPRITES;
    sOutlineCursorWindowSpriteId = MAX_SPRITES;
    sBlendedOutlineCursorSpriteId = MAX_SPRITES;
    sWasObjWindowEnabled = 0;
    sSavedWinOutHigh = 0;
}

u8 CreateOutlineCursor(u8 subpriority, u16 paletteTag, u8 colorIndex, u16 color, u8 rowWidth)
{
    int templateIndex;
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES || sOutlineCursorWindowSpriteId != MAX_SPRITES)
        DestroyMenuCursor();

    templateIndex = 1;
    if (paletteTag == TAG_NONE)
    {
        sMenuCursorPalette[colorIndex & 0xF] = color;
        if (LoadSpritePalette(&gOutlineCursorSpritePalette) != 0xFF)
        {
            paletteTag = PALTAG_OUTLINE_CURSOR;
            templateIndex = 0;
        }
    }

    LoadSpriteSheetDeferred(&gOutlineCursorSpriteSheets[colorIndex & 0xF]);
    sOutlineCursorSpriteId = CreateSprite(&gOutlineCursorSpriteTemplates[templateIndex], 0, DISPLAY_HEIGHT, subpriority);
    sOutlineCursorWindowSpriteId = CreateSprite(&gOutlineCursorSpriteTemplates[2], 0, DISPLAY_HEIGHT, subpriority);
    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        if (paletteTag == TAG_NONE)
            sprite->oam.paletteNum = 0;
        else
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(paletteTag);
    }
    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        if (paletteTag == TAG_NONE)
            sprite->oam.paletteNum = 0;
        else
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(paletteTag);

        if (!(REG_DISPCNT & (DISPCNT_WIN0_ON | DISPCNT_WIN1_ON)))
            *(u8 *)(REG_ADDR_WINOUT) |= WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
        sWasObjWindowEnabled = REG_DISPCNT >> 0xF;
        sSavedWinOutHigh = *(u8 *)(REG_BASE + REG_OFFSET_WINOUT + 1);
        REG_DISPCNT |= DISPCNT_OBJWIN_ON;
        *(u8 *)(REG_ADDR_WINOUT + 1) = WINOUT_WINOBJ_OBJ >> 8;
    }
    SetOutlineCursorWidth(rowWidth);
    return sOutlineCursorSpriteId;
}

// unused
u8 CreateOutlineCursorWithPaletteNum(u8 subpriority, u8 palNum, u8 colorIndex, u8 rowWidth)
{
    u8 result;
    struct Sprite *sprite;

    result = CreateOutlineCursor(subpriority, 0, colorIndex, 0, rowWidth);
    if (result != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->oam.paletteNum = palNum;
    }
    return result;
}

u8 CreateOutlineCursorWithPaletteColor(u8 subpriority, u16 color, u8 rowWidth)
{
    u16 i;
    u8 palNum = 0;
    u16 colorIndex = 0xF;

    for (i = 0; i < BG_PLTT_SIZE / sizeof(u16); i++)
    {
        if (gPlttBufferUnfaded[i] == color)
        {
            palNum = (u8)(i >> 4);
            colorIndex = i & 0xF;
        }
    }

    return CreateOutlineCursorWithPaletteNum(subpriority, palNum, colorIndex, rowWidth);
}

void DestroyMenuCursor(void)
{
    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        LoadTilesForSpriteSheet(&gOutlineCursorSpriteSheets[0]);
        DestroySpriteAndFreeResources(&gSprites[sOutlineCursorSpriteId]);
        sOutlineCursorSpriteId = MAX_SPRITES;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        DestroySpriteAndFreeResources(&gSprites[sOutlineCursorWindowSpriteId]);
        sOutlineCursorWindowSpriteId = MAX_SPRITES;
        if (!sWasObjWindowEnabled)
            REG_DISPCNT &= ~DISPCNT_OBJWIN_ON;
        *(u8 *)(REG_BASE + REG_OFFSET_WINOUT + 1) = sSavedWinOutHigh;
    }

    return;
}

void SetOutlineCursorPosition(u8 x, u8 y)
{
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->invisible = FALSE;
        sprite->centerToCornerVecX = 0;
        sprite->centerToCornerVecY = 0;
        sprite->x = x;
        sprite->y = y;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        sprite->invisible = FALSE;
        sprite->centerToCornerVecX = 0;
        sprite->centerToCornerVecY = 0;
        sprite->x = x;
        sprite->y = y;
    }

    return;
}

void HideOutlineCursor(void)
{
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->invisible = TRUE;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        sprite->invisible = TRUE;
    }

    return;
}

void SetOutlineCursorWidth(u8 rowWidth)
{
    u8 count;
    struct Subsprite *subsprites = &sMenuCursorSubsprites[0];
    s16 x = -1;
    s16 width = rowWidth;
    s16 remainingWidth;
    struct Sprite *sprite;

#if ENGLISH
    *subsprites = (struct Subsprite){.x = 0, .y = 0, .shape = SPRITE_SHAPE(8x16), .size = SPRITE_SIZE(8x16), .tileOffset = 0, .priority = 0};
#elif GERMAN
    *subsprites = gOutlineCursorSubsprite_Left;
#endif
    subsprites->x = x;
    subsprites++;
    count = 1;
    x = 1;
    while ((remainingWidth = width - x) >= 8)
    {
        if (remainingWidth > 0x1F)
        {
            *subsprites = gOutlineCursorSubsprite_BodyLarge;
            subsprites->x = x;
            x += 32;
        }
        else
        {
            if (width > 0x27 && remainingWidth > 8)
            {
                *subsprites = gOutlineCursorSubsprite_BodyLarge;
                subsprites->x = (x - 32) + (remainingWidth & ~7);
                x += remainingWidth & 0x18;
            }
            else
            {
                *subsprites = gOutlineCursorSubsprite_BodySmall;
                subsprites->x = x;
                x += 8;
            }
        }
        subsprites++;
        count++;
    }
    *subsprites = gOutlineCursorSubsprite_Right;
    subsprites->x = x - 7 + remainingWidth;
    count++;
    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        SetSubspriteTables(sprite, gDynamicOutlineCursorSubspriteTables + count);
    }
    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        SetSubspriteTables(sprite, gDynamicOutlineCursorSubspriteTables + count);
    }
}

void SetOutlineCursorCallback(void (*callback)(struct Sprite *))
{
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->callback = callback;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        sprite->callback = callback;
    }

    return;
}

void UpdateOutlineCursorPaletteByColor(u16 color)
{
    struct Sprite *sprite;
    u8 palNum;
    u8 colorIndex;
    u16 paletteEntryIndex;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        if (sprite->template->paletteTag == TAG_NONE)
        {
            for (palNum = 0, colorIndex = 0xF, paletteEntryIndex = 0; paletteEntryIndex < BG_PLTT_SIZE / sizeof(u16); paletteEntryIndex++)
            {
                if (gPlttBufferUnfaded[paletteEntryIndex] == color)
                {
                    palNum = paletteEntryIndex >> 4;
                    colorIndex = paletteEntryIndex & 0xF;
                }
            }
            sprite->oam.paletteNum = palNum;
            RequestSpriteSheetCopy(&gOutlineCursorSpriteSheets[colorIndex & 0xF]);
        }
    }
    return;
}

void DestroyOutlineCursorWindowSprite(void)
{
    struct Sprite *sprite;

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
        sOutlineCursorWindowSpriteId = MAX_SPRITES;

        if (!sWasObjWindowEnabled)
            REG_DISPCNT &= ~DISPCNT_OBJWIN_ON;
        *(u8 *)(REG_ADDR_WINOUT + 1) = sSavedWinOutHigh;
    }
    return;
}

void SetOutlineCursorWindowSubsprites(int tableIndex)
{
    struct Sprite *sprite;

    CpuCopy16(gOutlineCursorWindowSubspritePointers[tableIndex], &sMenuCursorSubsprites, sizeof(sMenuCursorSubsprites));

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        SetSubspriteTables(sprite, &gOutlineCursorWindowSubspriteTable[tableIndex]);
    }
    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        SetSubspriteTables(sprite, &gOutlineCursorWindowSubspriteTable[tableIndex]);
    }
    return;
}

u8 CreateBlendedOutlineCursor(u8 subpriority, u16 paletteTag, u8 colorIndex, u16 color, u8 widthIndex)
{
    int templateIndex;
    struct Sprite *sprite;

    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
        DestroyBlendedOutlineCursor();

    templateIndex = 1;

    if (paletteTag == TAG_NONE)
    {
        sMenuCursorPalette[colorIndex & 0xF] = color;
        if (LoadSpritePalette(&gBlendedOutlineCursorSpritePalette) != 0xFF )
        {
            paletteTag = PALTAG_BLENDED_OUTLINE_CURSOR;
            templateIndex = 0;
        }
    }

    LoadSpriteSheetDeferred(&gBlendedOutlineCursorSpriteSheets[colorIndex & 0xF]);
#if ENGLISH
    sBlendedOutlineCursorSpriteId = CreateSprite(&gBlendedOutlineCursorSpriteTemplates[templateIndex], 0, DISPLAY_HEIGHT, subpriority);
#elif GERMAN
    sBlendedOutlineCursorSpriteId = CreateSprite(&gBlendedOutlineCursorSpriteTemplates[templateIndex], 0, DISPLAY_HEIGHT + 1, subpriority);
#endif

    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sBlendedOutlineCursorSpriteId];

        if (paletteTag == TAG_NONE)
            sprite->oam.paletteNum = 0;
        else
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(paletteTag);
    }
    SetBlendedOutlineCursorWidth(widthIndex);

    return sBlendedOutlineCursorSpriteId;
}

void DestroyBlendedOutlineCursor(void)
{
    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        LoadTilesForSpriteSheet(&gBlendedOutlineCursorSpriteSheets[0]);
        DestroySpriteAndFreeResources(&gSprites[sBlendedOutlineCursorSpriteId]);
        sBlendedOutlineCursorSpriteId = MAX_SPRITES;
    }
    return;
}

void SetBlendedOutlineCursorPosition(u8 x, u8 y)
{
    struct Sprite *sprite;
    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sBlendedOutlineCursorSpriteId];
        sprite->invisible = FALSE;
        sprite->centerToCornerVecX = 0;
        sprite->centerToCornerVecY = 0;
        sprite->x = x;
        sprite->y = y;
    }
    return;
}

void HideBlendedOutlineCursor()
{
    struct Sprite *sprite;
    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sBlendedOutlineCursorSpriteId];
        sprite->invisible = TRUE;
    }
    return;
}

void SetBlendedOutlineCursorWidth(u8 widthIndex)
{
    if (widthIndex > ARRAY_COUNT(gBlendedOutlineCursorSubspriteTables) - 1)
        widthIndex = 0;

    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
        SetSubspriteTables(&gSprites[sBlendedOutlineCursorSpriteId], &gBlendedOutlineCursorSubspriteTables[widthIndex]);
    return;
}

#if GERMAN
void Special_GermanNoOp(void)
{
}
#endif
