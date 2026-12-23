#include "global.h"
#include "coins.h"
#include "strings.h"
#include "string_util.h"
#include "menu.h"
#include "constants/characters.h"
#include "constants/coins.h"

void UpdateCoinsWindow(s32 coins, u8 x, u8 y)
{
    PrintCoinsString(coins, MAX_COIN_DIGITS, x + 2, y + 1);
}

void ShowCoinsWindow(u32 coinAmount, u8 x, u8 y)
{
    Menu_DrawStdWindowFrame(x, y, x + 9, y + 3);
    UpdateCoinsWindow(coinAmount, x, y);
}

void HideCoinsWindow(u8 x, u8 y)
{
    Menu_EraseWindowRect(x, y, x + 9, y + 3);
}

void PrintCoinsString(s32 coinAmount, u8 digitCount, u8 x, u8 y)
{
    u8 string[16];
    u8 *ptr;
    u8 alignmentOffset;
    u8 pixelOffset;

    ConvertIntToDecimalStringSimple(string, coinAmount);
#if FRENCH || SPANISH
    alignmentOffset = (digitCount * 6 + 0x27 - 8 * (digitCount + 2));
#else
    alignmentOffset = (digitCount * 6 + 0x21 - 8 * (digitCount + 2));
#endif
    x = x - alignmentOffset / 8;
    pixelOffset = alignmentOffset % 8;
    ptr = gStringVar1;
    if (pixelOffset)
    {
        ptr[0] = EXT_CTRL_CODE_BEGIN;
        ptr[1] = EXT_CTRL_CODE_CLEAR;
        ptr[2] = 8 - (pixelOffset);
        ptr += 3;
    }
    ptr[0] = EXT_CTRL_CODE_BEGIN;
    ptr[1] = EXT_CTRL_CODE_CLEAR;
    ptr[2] = (digitCount - StringLength(string)) * 6;
    ptr += 3;
    StringCopy(ptr, string);
    Menu_PrintText(gText_Coins, x, y);
}

u16 GetCoins(void)
{
    return gSaveBlock1.coins;
}

bool8 AddCoins(u16 toAdd)
{
    u32 newCoins;

    if (GetCoins() >= MAX_COINS)
        return FALSE;
    newCoins = toAdd + gSaveBlock1.coins;
    // check overflow, can't have less coins than previously
    if (gSaveBlock1.coins > (u16)newCoins)
    {
        gSaveBlock1.coins = MAX_COINS;
    }
    else
    {
        gSaveBlock1.coins = newCoins;
        if ((u16)newCoins > MAX_COINS)
            gSaveBlock1.coins = MAX_COINS;
    }
    return TRUE;
}

bool8 RemoveCoins(u16 toSub)
{
    if (GetCoins() >= toSub)
    {
        gSaveBlock1.coins -= toSub;
        return TRUE;
    }
    return FALSE;
}
