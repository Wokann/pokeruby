#include "global.h"
#include "event_data.h"
#include "load_save.h"
#include "save_menu_util.h"
#include "menu.h"
#include "pokedex.h"
#include "region_map.h"
#include "strings.h"
#include "string_util.h"

EWRAM_DATA struct PokemonStorage gPokemonStorage = {0};

void ShowSaveInfoWindow(s16 left, s16 top)
{
    u32 width = 12;

    if (IsResizeSaveWindowEnabled())
        width = 13;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
    {
        Menu_DrawStdWindowFrame(left, top, left + width, top + 11);

        // Print region name
        PrintSaveMapName(++left, ++top);

        // Print player name
        PrintSavePlayerName(left, top + 2);

        // Print badge count
        PrintSaveBadges(left, top + 4);

        // Print Pokédex count
        PrintSavePokedexCount(left, top + 6);

        // Print play time
        PrintSavePlayTime(left, top + 8);
    }
    else
    {
        Menu_DrawStdWindowFrame(left, top, left + width, top + 9);

        // Print region name
        PrintSaveMapName(++left, ++top);

        // Print player name
        PrintSavePlayerName(left, top + 2);

        // Print badge count
        PrintSaveBadges(left, top + 4);

        // Print play time
        PrintSavePlayTime(left, top + 6);
    }
}

void RemoveSaveInfoWindow(u16 left, u16 top)
{
    u32 width = 12;

    if (IsResizeSaveWindowEnabled())
        width = 13;

    if (FlagGet(FLAG_SYS_POKEDEX_GET))
        Menu_EraseWindowRect(left, top, left + width, top + 11);
    else
        Menu_EraseWindowRect(left, top, left + width, top + 9);
}

/*
Both the draw and erase paths currently use left + 13 as the right edge.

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
    u8 playtime[16];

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

void FormatPlayTime(u8 *playtime, u16 hours, u16 minutes, s16 showColon)
{
    playtime = ConvertIntToDecimalStringSimple(playtime, hours);

    // The separator after the hours stays three characters wide while the colon blinks.
    playtime[0] = CHAR_SPACE;

    if (showColon)
        playtime[1] = CHAR_COLON; // set middle character to ":"
    else
        playtime[1] = CHAR_SPACE;

    playtime[2] = CHAR_SPACE;
    playtime += 3;

    ConvertIntToDecimalStringN(playtime, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
}
