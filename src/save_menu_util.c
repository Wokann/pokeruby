#include "global.h"
#include "load_save.h"
#include "save_menu_util.h"
#include "event_data.h"
#include "menu.h"
#include "pokedex.h"
#include "region_map.h"
#include "string_util.h"
#include "strings.h"

EWRAM_DATA struct PokemonStorage gPokemonStorage = {0};

void ShowSaveInfoWindow(s16 left, s16 top)
{
    u32 width = 12;

    // old handle for setting window width?
    if (IsResizeSaveWindowEnabled())
        width = 13;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
    {
        // print info + dex information.
        Menu_DrawStdWindowFrame(left, top, left + width, top + 11);
        PrintSaveMapName(++left, ++top); // MAP NAME
        PrintSavePlayerName(left, top + 2); // PLAYER
        PrintSaveBadges(left, top + 4); // BADGES
        PrintSavePokedexCount(left, top + 6); // POKEDEX
        PrintSavePlayTime(left, top + 8); // PLAY TIME
    }
    else
    {
        // print everything besides dex.
        Menu_DrawStdWindowFrame(left, top, left + width, top + 9);
        PrintSaveMapName(++left, ++top); // MAP NAME
        PrintSavePlayerName(left, top + 2); // PLAYER
        PrintSaveBadges(left, top + 4); // BADGES
        PrintSavePlayTime(left, top + 6); // PLAY TIME
    }
}

void RemoveSaveInfoWindow(u16 left, u16 top)
{
    u32 width = 12;

    // old handle for setting window width?
    if (IsResizeSaveWindowEnabled())
        width = 13;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
        Menu_EraseWindowRect(left, top, left + width, top + 11);
    else
        Menu_EraseWindowRect(left, top, left + width, top + 9);
}

/*
theory: This function was used to handle the save menu window's width being auto sized from
either 12 or 13 in an older source. Whatever was here might have either been optimized out by
GF's compiler or was dummied out to always return a TRUE at some point.
*/
u8 IsResizeSaveWindowEnabled(void) // i don't know what else to name it..
{
    return TRUE;
}

void PrintSavePlayerName(s16 x, s16 y)
{
    Menu_PrintText(gText_SavingPlayer, x, y);
    MenuPrint_RightAligned(gSaveBlock2.playerName, x + 12, y);
}

void PrintSaveMapName(s16 x, s16 y)
{
    char name[32];

    GetMapNameGeneric(name, gMapHeader.regionMapSectionId);
    Menu_PrintText(name, x, y);
}

void PrintSaveBadges(s16 x, s16 y)
{
    char badges[16];

    Menu_PrintText(gText_SavingBadges, x, y);
    ConvertIntToDecimalStringSimple(badges, GetBadgeCount());
    MenuPrint_RightAligned(badges, x + 12, y);
}

void PrintSavePokedexCount(s16 x, s16 y)
{
    char pokedex[16];

    Menu_PrintText(gText_SavingPokedex, x, y);
    ConvertIntToDecimalStringN(pokedex, GetCaughtMonsCount(), STR_CONV_MODE_RIGHT_ALIGN, 3);
    MenuPrint_RightAligned(pokedex, x + 12, y);
}

void PrintSavePlayTime(s16 x, s16 y)
{
    char playtime[16];

    Menu_PrintText(gText_SavingTime, x, y);
    FormatPlayTime(playtime, gSaveBlock2.playTimeHours, gSaveBlock2.playTimeMinutes, TRUE);
    MenuPrint_RightAligned(playtime, x + 12, y);
}

u8 GetBadgeCount(void)
{
    u8 badgeCount = 0;
    int badgeFlag;

    for (badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++)
    {
        if (FlagGet(badgeFlag))
            badgeCount++;
    }

    return badgeCount;
}

u16 GetCaughtMonsCount(void)
{
    u16 caughtMonsCount;

    if (IsNationalPokedexEnabled())
        caughtMonsCount = GetNationalPokedexCount(FLAG_GET_CAUGHT);
    else
        caughtMonsCount = GetHoennPokedexCount(FLAG_GET_CAUGHT);

    return caughtMonsCount;
}

void FormatPlayTime(char *playtime, u16 hours, u16 minutes, u16 colon)
{
    s16 showColon = colon;
    playtime = ConvertIntToDecimalStringSimple(playtime, hours);

    // playtime[0] is hours.
    // playtime[1] is the character to render between hours and minutes.
    // playtime[2] is minutes.

    playtime[0] = CHAR_SPACE;

    if (showColon)
        playtime[1] = CHAR_COLON; // set middle character to ":"
    else
        playtime[1] = CHAR_SPACE;

    playtime[2] = CHAR_SPACE;
    playtime += 3;

    ConvertIntToDecimalStringN(playtime, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
}
