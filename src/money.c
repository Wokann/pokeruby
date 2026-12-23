#include "global.h"
#include "money.h"
#include "graphics.h"
#include "event_data.h"
#include "string_util.h"
#include "menu.h"
#include "sprite.h"
#include "decompress.h"
#include "constants/characters.h"

#define MAX_MONEY 999999

EWRAM_DATA static u8 sMoneyLabelSpriteId = 0;

#define MONEY_LABEL_TAG 0x2722

static const struct OamData sOamData_MoneyLabel =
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
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_MoneyLabel[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_MoneyLabel[] =
{
    sSpriteAnim_MoneyLabel,
};

static const struct SpriteTemplate sSpriteTemplate_MoneyLabel =
{
    .tileTag = MONEY_LABEL_TAG,
    .paletteTag = MONEY_LABEL_TAG,
    .oam = &sOamData_MoneyLabel,
    .anims = sSpriteAnimTable_MoneyLabel,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct CompressedSpriteSheet sSpriteSheet_MoneyLabel =
{
    .data = gShopMenuMoney_Gfx,
    .size = 8 * TILE_SIZE_4BPP,
    .tag = MONEY_LABEL_TAG,
};

static const struct CompressedSpritePalette sSpritePalette_MoneyLabel =
{
    .data = gShopMenu_Pal,
    .tag = MONEY_LABEL_TAG
};

bool8 IsEnoughMoney(u32 budget, u32 cost)
{
    if (budget >= cost)
        return TRUE;
    else
        return FALSE;
}

void AddMoney(u32 *moneyPtr, u32 toAdd)
{
    // check overflow, can't have less money after you receive more
    if (*moneyPtr > *moneyPtr + toAdd)
    {
        *moneyPtr = MAX_MONEY;
        return;
    }

    *moneyPtr += toAdd;
    // can't have more money than MAX
    if (*moneyPtr > MAX_MONEY)
        *moneyPtr = MAX_MONEY;
}

void RemoveMoney(u32 *moneyPtr, u32 toSub)
{
    // can't subtract more than you already have
    if (*moneyPtr < toSub)
        *moneyPtr = 0;
    else
        *moneyPtr -= toSub;
}

void GetMoneyAmountText(u8 *buffer, u32 amount, u8 fieldWidth)
{
    u8 amountWidth;
    u8 i;

    if (amount > 999999)
        amountWidth = 7;
    else if (amount > 99999)
        amountWidth = 6;
    // A special tile graphic is used for 10000 in the decoration
    // shop, so be sure to account for this.
    else if (amount > 10000)
        amountWidth = 5;
    else if (amount > 999)
        amountWidth = 4;
    else if (amount > 99)
        amountWidth = 3;
    else if (amount > 9)
        amountWidth = 2;
    else
        amountWidth = 1;

#if FRENCH || SPANISH
    *buffer++ = EXT_CTRL_CODE_BEGIN;
    *buffer++ = EXT_CTRL_CODE_MIN_LETTER_SPACING;
    *buffer++ = 6;
#else
    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
    buffer[2] = 0x06;
    buffer += 3;
#endif

    for (i = 0; i < fieldWidth - amountWidth; i++)
    {
        buffer[0] = CHAR_SPACE;
        buffer += 1;
    }

#if FRENCH || SPANISH
    buffer = ConvertIntToDecimalStringSimple(buffer, amount);
    buffer[0] = CHAR_CURRENCY;
    buffer[1] = EOS;
#else
    buffer[0] = CHAR_CURRENCY;
    buffer += 1;

    buffer = ConvertIntToDecimalStringSimple(buffer, amount);

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
    buffer[2] = 0x00;
    buffer[3] = EOS;
#endif
}

void PrintMoneyAmount(u32 amount, u8 fieldWidth, u8 x, u8 y)
{
    u8 buffer[16];
    u8 stringWidth;

    GetMoneyAmountText(buffer, amount, fieldWidth);
    stringWidth = GetStringWidthInMenuWindow(buffer);

    if (stringWidth >= (fieldWidth + 1) * TILE_WIDTH)
    {
        Menu_PrintText(buffer, x, y);
    }
    else
    {
        int xPlusOne = x + 1;
        Menu_PrintTextPixelCoords(buffer, (xPlusOne + fieldWidth) * TILE_WIDTH - stringWidth, y * TILE_HEIGHT, TRUE);
    }
}

void PrintMoneyAmountRightAligned(u32 amount, u8 right, u8 top)
{
    u8 buffer[32];
    u8 *ptr;

    ptr = &buffer[0];

#if FRENCH || SPANISH
    ptr = ConvertIntToDecimalStringSimple(ptr, amount);
    ptr[0] = CHAR_CURRENCY;
    ptr[1] = EOS;
#else
    ptr[0] = CHAR_CURRENCY;
    ptr++;

    ptr = ConvertIntToDecimalStringSimple(ptr, amount);
#endif

    MenuPrint_RightAligned(buffer, right, top);

#ifdef ENGLISH
    ptr[0] = EXT_CTRL_CODE_BEGIN;
    ptr[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
    ptr[2] = 0x00;
    ptr[3] = EOS;
#endif
}

void DrawDecorationPrice10000Tiles(u8 x, u8 y, s32 isHighlighted)
{
    // Copy the two four-tile rows of the decoration price label.
    u16 tileColumn;

    CpuFastSet(
        (void*)&gDecoration10000_Gfx[isHighlighted * 0x100],
        BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP(y * DISPLAY_TILE_WIDTH) + TILE_OFFSET_4BPP(x + 1),
        32);
    CpuFastSet(
        (void*)&gDecoration10000_Gfx[isHighlighted * 0x100 + 0x80],
        BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP((y + 1) * DISPLAY_TILE_WIDTH) + TILE_OFFSET_4BPP(x + 1),
        32);

    for (tileColumn = 0; tileColumn < 4; tileColumn++)
    {
        u32 tilemapIndex = y * 32 + x + tileColumn;
        ((u16 *)BG_SCREEN_ADDR(31))[tilemapIndex] = y * DISPLAY_TILE_WIDTH + 1 + x + tileColumn + (u16)-4096;
        ((u16 *)BG_SCREEN_ADDR(31))[tilemapIndex + 32] = (y + 1) * DISPLAY_TILE_WIDTH + 1 + x + tileColumn + (u16)-4096;
    }
}

void ChangeAmountInMoneyBox(u32 amount, u8 x, u8 y)
{
    PrintMoneyAmount(amount, 6, x + 6, y + 1);
}

void DrawMoneyBox(u32 amount, u8 x, u8 y)
{
    Menu_DrawStdWindowFrame(x, y, x + 13, y + 3);
    ChangeAmountInMoneyBox(amount, x, y);

    LoadCompressedSpriteSheet(&sSpriteSheet_MoneyLabel);
    LoadCompressedSpritePalette(&sSpritePalette_MoneyLabel);

    sMoneyLabelSpriteId = CreateSprite(&sSpriteTemplate_MoneyLabel, x * TILE_WIDTH + LANG_VAL(19, 20, 19, 20, 19), y * TILE_HEIGHT + 11, 0);
}

void HideMoneyBox(u8 x, u8 y)
{
    DestroySpriteAndFreeResources(&gSprites[sMoneyLabelSpriteId]);
    FreeSpritePaletteByTag(MONEY_LABEL_TAG);
    Menu_EraseWindowRect(x, y, x + 13, y + 3);
}

bool8 IsEnoughForCostInVar0x8005(void)
{
    return IsEnoughMoney(gSaveBlock1.money, gSpecialVar_0x8005);
}

void SubtractMoneyFromVar0x8005(void)
{
    RemoveMoney(&gSaveBlock1.money, gSpecialVar_0x8005);
}
