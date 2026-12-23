#if DEBUG
#include "global.h"
#include <stddef.h>
#include "constants/flags.h"
#include "constants/field_specials.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"
#include "main.h"
#include "menu.h"
#include "start_menu.h"
#include "tv.h"
#include "event_data.h"
#include "string_util.h"
#include "field_specials.h"
#include "sound.h"

#define FANCLUB_COUNTER    0x007F

static u8 sTVDataTypeIndex;
static u8 sTVDataSlotIndex;
static u8 sTVDataStatesDisplayed;

bool8 NoharaDebugMenu_HandleInput(void);
bool8 NoharaDebugMenu_TV(void);
bool8 NoharaDebugMenu_TV_HandleInput(void);
void NoharaDebugMenu_TV_ShowSecretTypePrompt(void);
bool8 NoharaDebugMenu_TV_ClearAllActiveFlags(void);
bool8 NoharaDebugMenu_TV_SetPopulatedShowsActive(void);
bool8 NoharaDebugMenu_TV_ShowSlotMachineHitTable(void);
bool8 NoharaDebugMenu_TV_HandleSecretTypePrompt(void);
void NoharaDebugMenu_TV_PrintDataKinds(void);
void NoharaDebugMenu_TV_PrintDataStates(void);
bool8 NoharaDebugMenu_TV_EnableBroadcasts(void);
void NoharaDebugMenu_TV_OpenCreateShowMenu(void);
bool8 NoharaDebugMenu_TV_HandleCreateShowInput(void);
void NoharaDebugMenu_TV_CreateShow(u8, u8);
bool8 NoharaDebugMenu_TV_ClearShowAndNewsData(void);
void NoharaDebugMenu_TV_OpenCreateCommercialMenu(void);
bool8 NoharaDebugMenu_TV_HandleCreateCommercialInput(void);
void NoharaDebugMenu_TV_CreateCommercial(u8, u8);
bool8 NoharaDebugMenu_TV_FillEmptySlots(void);
bool8 NoharaDebugMenu_Fan(void);
bool8 NoharaDebugMenu_Fan_HandleInput(void);
bool8 NoharaDebugMenu_Fan_InitProgress(void);
bool8 NoharaDebugMenu_Fan_GainRandomFan(void);
bool8 NoharaDebugMenu_Fan_LoseRandomFan(void);
bool8 NoharaDebugMenu_Fan_ShowPoints(void);
bool8 NoharaDebugMenu_Fan_AddSixHours(void);
bool8 NoharaDebugMenu_Fan_ApplyDrakeFanCounter(void);
bool8 NoharaDebugMenu_Fan_ApplySecretBaseFanCounter(void);
bool8 NoharaDebugMenu_Fan_ApplyContestFanCounter(void);
bool8 NoharaDebugMenu_Fan_ApplyBattleTowerFanCounter(void);
bool8 NoharaDebugMenu_WaitForAButton(void);
bool8 NoharaDebugMenu_BattleVSDad(void);
bool8 NoharaDebugMenu_DadAfterBattle(void);
bool8 NoharaDebugMenu_SootopolisCity(void);
bool8 NoharaDebugMenu_ShowMrBrineyAtHome(void);
bool8 NoharaDebugMenu_SetAshCount9999(void);
bool8 NoharaDebugMenu_OpenRegiDoors(void);
bool8 NoharaDebugMenu_AddNumWinningStreaks(void);

const u8 gText_NoharaDebug_TV[] = _("TV");
const u8 gText_NoharaDebug_FanClub[] = DTR("Fan", "LILYCOVE TRAINER FAN CLUB");
const u8 gText_NoharaDebug_BattleVsDad[] = _("Battle (vs Dad)");
const u8 gText_NoharaDebug_DadAfterBattle[] = _("Dad after battle");
const u8 gText_NoharaDebug_SootopolisCity[] = _("SOOTOPOLIS CITY");
const u8 gText_NoharaDebug_ShowMrBrineyAtHome[] = DTR("Embark", "Reset Mr. BRINEY");
const u8 gText_NoharaDebug_SetAshCount9999[] = _("Yes 9999");
const u8 gText_NoharaDebug_OpenRegiDoors[] = _("Legends flag ON");
const u8 gText_NoharaDebug_AddWinningStreaks[] = _("Add num of winning streaks");

const struct MenuAction gMenuActions_NoharaDebug[] = {
    {gText_NoharaDebug_TV, {.u8_void = NoharaDebugMenu_TV}},
    {gText_NoharaDebug_FanClub, {.u8_void = NoharaDebugMenu_Fan}},
    {gText_NoharaDebug_BattleVsDad, {.u8_void = NoharaDebugMenu_BattleVSDad}},
    {gText_NoharaDebug_DadAfterBattle, {.u8_void = NoharaDebugMenu_DadAfterBattle}},
    {gText_NoharaDebug_SootopolisCity, {.u8_void = NoharaDebugMenu_SootopolisCity}},
    {gText_NoharaDebug_ShowMrBrineyAtHome, {.u8_void = NoharaDebugMenu_ShowMrBrineyAtHome}},
    {gText_NoharaDebug_SetAshCount9999, {.u8_void = NoharaDebugMenu_SetAshCount9999}},
    {gText_NoharaDebug_OpenRegiDoors, {.u8_void = NoharaDebugMenu_OpenRegiDoors}},
    {gText_NoharaDebug_AddWinningStreaks, {.u8_void = NoharaDebugMenu_AddNumWinningStreaks}}
};

bool8 InitNoharaDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 19, 19);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gMenuActions_NoharaDebug), gMenuActions_NoharaDebug);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMenuActions_NoharaDebug), 0, 18);
    gMenuCallback = NoharaDebugMenu_HandleInput;
    return FALSE;
}

bool8 NoharaDebugMenu_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    switch (input)
    {
        default:
            gMenuCallback = gMenuActions_NoharaDebug[input].func.u8_void;
            return FALSE;
        case MENU_NOTHING_CHOSEN:
            return FALSE;
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
    }
}

#if ENGLISH
const u8 gText_NoharaDebug_TV_SecretTypePrompt[] = _("ひみつがたを すぐみれるように    ひだりキーで\n"
                                       "データタイプを へんこうしますか？  きりかえ");
#else
const u8 gText_NoharaDebug_TV_SecretTypePrompt[] = _("Want to change data type{CLEAR_TO 143}Press　Left\n"
                                       "to see secret type now？{CLEAR_TO 143}to　switch");
#endif

const u8 gText_NoharaDebug_TV_CreateShowPrompt[] = _("Choose the TV data you wish to\n"
                                       "create to check a transmission。");

const u8 gText_NoharaDebug_TV_TransmissionFrequencyPrompt[] = DTR("ほうそうの　はっせいりつを　セット\n"
                                         "してください　？ぶんの1に　なります",
                                         "Please set the transmission frequency\n"
                                         "Part 1");

const u8 gText_NoharaDebug_TV_Survey[] = _("SURVEY");
const u8 gText_NoharaDebug_TV_RecentHappenings[] = _("RECENT HAPPENINGS");
const u8 gText_NoharaDebug_TV_PokemonFanClub[] = _("POKéMON FAN CLUB");
const u8 gText_NoharaDebug_TV_Gym[] = DTR("ジム", "GYM");
const u8 gText_NoharaDebug_TV_Outbreaks[] = _("OUTBREAKS");
const u8 gText_NoharaDebug_TV_NameRater[] = _("NAME RATER");
const u8 gText_NoharaDebug_TV_Contest[] = _("CONTEST");
const u8 gText_NoharaDebug_TV_Introduction[] = _("INTRODUCTION");
const u8 gText_NoharaDebug_TV_Shopping[] = _("SHOPPING");
const u8 gText_NoharaDebug_TV_Misfortune[] = _("MISFORTUNE");
const u8 gText_NoharaDebug_TV_Fishing[] = _("FISHING");
const u8 gText_NoharaDebug_TV_MemorableDay[] = _("MEMORABLE DAY");
const u8 gText_NoharaDebug_TV_BravoTrainer[] = _("BRAVO TRAINER");

const u8 gNoharaDebugTVShowKinds[] = {
    TVSHOW_FAN_CLUB_LETTER,
    TVSHOW_RECENT_HAPPENINGS,
    TVSHOW_PKMN_FAN_CLUB_OPINIONS,
    TVSHOW_MASS_OUTBREAK,
    TVSHOW_NAME_RATER_SHOW,
    TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE,
    TVSHOW_POKEMON_TODAY_CAUGHT,
    TVSHOW_SMART_SHOPPER,
    TVSHOW_POKEMON_TODAY_FAILED,
    TVSHOW_FISHING_ADVICE,
    TVSHOW_WORLD_OF_MASTERS,
    TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE
};

const u8 *const gNoharaDebugTVShowKindNames[ARRAY_COUNT(gNoharaDebugTVShowKinds)] = {
    gText_NoharaDebug_TV_Survey,
    gText_NoharaDebug_TV_RecentHappenings,
    gText_NoharaDebug_TV_PokemonFanClub,
    gText_NoharaDebug_TV_Outbreaks,
    gText_NoharaDebug_TV_NameRater,
    gText_NoharaDebug_TV_Contest,
    gText_NoharaDebug_TV_Introduction,
    gText_NoharaDebug_TV_Shopping,
    gText_NoharaDebug_TV_Misfortune,
    gText_NoharaDebug_TV_Fishing,
    gText_NoharaDebug_TV_MemorableDay,
    gText_NoharaDebug_TV_BravoTrainer
};

const u8 gText_NoharaDebug_TV_BigSale[] = _("BIG SALE");

const u8 gText_NoharaDebug_TV_ServiceDay[] = _("SERVICE DAY");
const u8 gText_NoharaDebug_TV_ClearOutSale[] = _("CLEAR-OUT SALE");
const u8 gNoharaDebugPokeNewsKinds[NUM_POKENEWS_TYPES] = {POKENEWS_SLATEPORT, POKENEWS_GAME_CORNER, POKENEWS_LILYCOVE};

const u8 *const gNoharaDebugPokeNewsKindNames[NUM_POKENEWS_TYPES] = {
    gText_NoharaDebug_TV_BigSale,
    gText_NoharaDebug_TV_ServiceDay,
    gText_NoharaDebug_TV_ClearOutSale
};

const u8 gText_NoharaDebug_TV_SecretType[] = _("Secret type");
const u8 gText_NoharaDebug_TV_Start[] = _("Start");
const u8 gText_NoharaDebug_TV_CreateTV[] = _("Create TV");
const u8 gText_NoharaDebug_TV_AllClear[] = _("All clear");
const u8 gText_NoharaDebug_TV_AllSeen[] = _("All seen");
const u8 gText_NoharaDebug_TV_CreateCM[] = _("Create CM");
const u8 gText_NoharaDebug_TV_NotYetSeen[] = _("Not yet seen");
const u8 gText_NoharaDebug_TV_HitTable[] = _("Hit Table");
const u8 gText_NoharaDebug_TV_SetFull[] = _("Set full");

// These callbacks return either void or bool8 and take no arguments.
// The void callbacks do not match either member of struct MenuAction's function union.
const struct {
    const u8 * text;
    void *func;
} gMenuActions_NoharaDebug_TV[] = {
    {gText_NoharaDebug_TV_SecretType, NoharaDebugMenu_TV_ShowSecretTypePrompt},
    {gText_NoharaDebug_TV_Start, NoharaDebugMenu_TV_EnableBroadcasts},
    {gText_NoharaDebug_TV_CreateTV, NoharaDebugMenu_TV_OpenCreateShowMenu},
    {gText_NoharaDebug_TV_AllClear, NoharaDebugMenu_TV_ClearShowAndNewsData},
    {gText_NoharaDebug_TV_AllSeen, NoharaDebugMenu_TV_ClearAllActiveFlags},
    {gText_NoharaDebug_TV_CreateCM, NoharaDebugMenu_TV_OpenCreateCommercialMenu},
    {gText_NoharaDebug_TV_NotYetSeen, NoharaDebugMenu_TV_SetPopulatedShowsActive},
    {gText_NoharaDebug_TV_HitTable, NoharaDebugMenu_TV_ShowSlotMachineHitTable},
    {gText_NoharaDebug_TV_SetFull, NoharaDebugMenu_TV_FillEmptySlots}
};

bool8 NoharaDebugMenu_TV(void)
{
    sTVDataStatesDisplayed = 0;
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 10, 19);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gMenuActions_NoharaDebug_TV), gMenuActions_NoharaDebug_TV);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMenuActions_NoharaDebug_TV), 0, 9);
    gMenuCallback = NoharaDebugMenu_TV_HandleInput;
    return FALSE;
}

bool8 NoharaDebugMenu_TV_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    switch (input)
    {
        default:
            gMenuCallback = (MenuFunc)gMenuActions_NoharaDebug_TV[input].func;
            return FALSE;
        case MENU_NOTHING_CHOSEN:
            return FALSE;
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
    }
}

void NoharaDebugMenu_TV_ShowSecretTypePrompt(void)
{
    NoharaDebugMenu_TV_PrintDataKinds();
    Menu_PrintTextWithStdFrame(gText_NoharaDebug_TV_SecretTypePrompt);
    DisplayYesNoMenu(3, 3, 1);
    gMenuCallback = NoharaDebugMenu_TV_HandleSecretTypePrompt;
}

void NoharaDebugMenu_TV_ActivateInactiveRecordMixShows(void)
{
    u8 i;

    for (i = 0; i < LAST_TVSHOW_IDX; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind >= TVSHOW_POKEMON_TODAY_CAUGHT &&
            gSaveBlock1.tvShows[i].common.kind < TVSHOW_MASS_OUTBREAK &&
            !gSaveBlock1.tvShows[i].common.active)
            gSaveBlock1.tvShows[i].common.active = TRUE;
    }
}

bool8 NoharaDebugMenu_TV_ClearAllActiveFlags(void)
{
    u8 i;

    for (i = 0; i < LAST_TVSHOW_IDX; i++)
        gSaveBlock1.tvShows[i].common.active = FALSE;
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_TV_SetPopulatedShowsActive(void)
{
    u8 i;

    for (i = 0; i < LAST_TVSHOW_IDX; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind != TVSHOW_OFF_AIR)
            gSaveBlock1.tvShows[i].common.active = TRUE;
    }
    CloseMenu();
    return TRUE;
}

const u8 gNoharaDebugSlotMachineHitTableCoords[][12] = {
    {0x0C, 0x04},
    {0x0C, 0x08},
    {0x0C, 0x0A},
    {0x0E, 0x06},
    {0x0E, 0x08},
    {0x0E, 0x0A},
    {0x10, 0x04},
    {0x10, 0x06},
    {0x10, 0x0A},
    {0x12, 0x04},
    {0x12, 0x06},
    {0x12, 0x0A}
};

bool8 NoharaDebugMenu_TV_ShowSlotMachineHitTable(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gNoharaDebugSlotMachineHitTableCoords); i++)
    {
        gSpecialVar_0x8004 = i;
        ConvertIntToDecimalStringN(gStringVar1, GetSlotMachineId(), STR_CONV_MODE_LEFT_ALIGN, 1);
        Menu_PrintText(gStringVar1, gNoharaDebugSlotMachineHitTableCoords[i][0], gNoharaDebugSlotMachineHitTableCoords[i][1]);
    }
    gSpecialVar_0x8004 = 0;
    gMenuCallback = NoharaDebugMenu_WaitForAButton;
    return FALSE;
}

bool8 NoharaDebugMenu_TV_HandleSecretTypePrompt(void)
{
    if (JOY_NEW(DPAD_LEFT))
    {
        Menu_EraseWindowRect(10, 0, 29, 13);
        sTVDataStatesDisplayed ^= 1;
        if (sTVDataStatesDisplayed)
            NoharaDebugMenu_TV_PrintDataStates();
        else
            NoharaDebugMenu_TV_PrintDataKinds();
        return FALSE;
    }
    else
    {
        s8 input = Menu_ProcessYesNoInputNoWrap();
        switch (input)
        {
            case MENU_NOTHING_CHOSEN:
                return FALSE;
            case 0:
                NoharaDebugMenu_TV_ActivateInactiveRecordMixShows();
                // fallthrough
            case MENU_B_PRESSED:
            default:
                CloseMenu();
                return TRUE;
        }
    }
}

void NoharaDebugMenu_TV_PrintDataKinds(void)
{
    u8 i;

    for (i = 0; i < NUM_NORMAL_TVSHOW_SLOTS; i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.tvShows[i].common.kind, STR_CONV_MODE_LEFT_ALIGN, 2);
        Menu_PrintText(gStringVar1, i * 2 + 10, 0);
    }

    for (i = NUM_NORMAL_TVSHOW_SLOTS; i < LAST_TVSHOW_IDX; i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.tvShows[i].common.kind, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (i < 15)
            Menu_PrintText(gStringVar1, i * 2, 3);
        else
            Menu_PrintText(gStringVar1, i * 2 - 20, 6);
    }

    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.pokeNews[i].kind, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (i < 8)
            Menu_PrintText(gStringVar1, i * 2 + 10, 9);
        else
            Menu_PrintText(gStringVar1, i * 2 - 6, 12);
    }
}

void NoharaDebugMenu_TV_PrintDataStates(void)
{
    u8 i;

    for (i = 0; i < NUM_NORMAL_TVSHOW_SLOTS; i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.tvShows[i].common.active, STR_CONV_MODE_LEFT_ALIGN, 2);
        Menu_PrintText(gStringVar1, i * 2 + 10, 0);
    }

    for (i = NUM_NORMAL_TVSHOW_SLOTS; i < LAST_TVSHOW_IDX; i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.tvShows[i].common.active, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (i < 15)
            Menu_PrintText(gStringVar1, i * 2, 3);
        else
            Menu_PrintText(gStringVar1, i * 2 - 20, 6);
    }

    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.pokeNews[i].state, STR_CONV_MODE_LEFT_ALIGN, 2);
        if (i < 8)
            Menu_PrintText(gStringVar1, i * 2 + 10, 9);
        else
            Menu_PrintText(gStringVar1, i * 2 - 6, 12);
    }
}

bool8 NoharaDebugMenu_TV_EnableBroadcasts(void)
{
    FlagSet(FLAG_SYS_TV_START);
    FlagSet(FLAG_VISITED_MAUVILLE_CITY);
    CloseMenu();
    return TRUE;
}

void NoharaDebugMenu_TV_OpenCreateShowMenu(void)
{
    sTVDataTypeIndex = 0;
    Menu_PrintTextWithStdFrame(gText_NoharaDebug_TV_CreateShowPrompt);
    Menu_BlankWindowRect(13, 6, 26, 8);
    Menu_PrintText(gNoharaDebugTVShowKindNames[0], 14, 7);
    Menu_BlankWindowRect(22, 1, 24, 2);
    ConvertIntToDecimalStringN(gStringVar1, 0, STR_CONV_MODE_LEFT_ALIGN, 2);
    Menu_PrintText(gStringVar1, 23, 1);
    gMenuCallback = NoharaDebugMenu_TV_HandleCreateShowInput;
}

bool8 NoharaDebugMenu_TV_HandleCreateShowInput(void)
{
    bool8 updateDisplay = FALSE;
    if (JOY_NEW(DPAD_UP))
    {
        sTVDataSlotIndex++;
        if (sTVDataSlotIndex == LAST_TVSHOW_IDX)
            sTVDataSlotIndex = 0;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        if (sTVDataSlotIndex == 0)
            sTVDataSlotIndex = LAST_TVSHOW_IDX;
        sTVDataSlotIndex--;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        sTVDataTypeIndex++;
        if (sTVDataTypeIndex == ARRAY_COUNT(gNoharaDebugTVShowKinds))
            sTVDataTypeIndex = 0;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (sTVDataTypeIndex == 0)
            sTVDataTypeIndex = ARRAY_COUNT(gNoharaDebugTVShowKinds);
        sTVDataTypeIndex--;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }
    if (updateDisplay)
    {
        Menu_BlankWindowRect(13, 6, 26, 8);
        Menu_PrintText(gNoharaDebugTVShowKindNames[sTVDataTypeIndex], 14, 7);
        Menu_BlankWindowRect(22, 1, 24, 2);
        ConvertIntToDecimalStringN(gStringVar1, sTVDataSlotIndex, STR_CONV_MODE_LEFT_ALIGN, 2);
        Menu_PrintText(gStringVar1, 23, 1);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_PIN);
        NoharaDebugMenu_TV_CreateShow(sTVDataSlotIndex, gNoharaDebugTVShowKinds[sTVDataTypeIndex]);
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CompactTVShowArray(gSaveBlock1.tvShows);
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

void NoharaDebugMenu_TV_CreateShow(u8 slot, u8 showKind)
{
    u8 i;
    u8 leadMonIndex = GetLeadMonIndex();
    u8 showGroup;

// This is garbage.
#define TV_FIXTURE_AS_STRUCT(type) ((struct type*)(&(gSaveBlock1.tvShows[slot])))
#define TV_FIXTURE_MEMBER(member) show->member
#define DECLARE_TV_FIXTURE_POINTER TVShow * show = gSaveBlock1.tvShows + slot

    gSaveBlock1.tvShows[slot].commonInit.kind = showKind;
    gSaveBlock1.tvShows[slot].commonInit.active = TRUE;
    for (i = 0; i < ARRAY_COUNT(gSaveBlock1.tvShows[slot].commonInit.data); i++)
        gSaveBlock1.tvShows[slot].commonInit.data[i] = 1;

    showGroup = GetTVGroupByShowId(showKind);
    switch (showGroup)
    {
        case TVGROUP_NORMAL:
        case TVGROUP_OUTBREAK:
            StorePlayerIdInNormalShow(&gSaveBlock1.tvShows[slot]);
            break;
        case TVGROUP_RECORD_MIX:
            StorePlayerIdInRecordMixShow(&gSaveBlock1.tvShows[slot]);
            break;
    }

#if ENGLISH
    switch (showKind)
    {
        case TVSHOW_FAN_CLUB_LETTER:
        case TVSHOW_RECENT_HAPPENINGS:
        {
            TV_FIXTURE_AS_STRUCT(TVShowFanClubLetter)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowFanClubLetter)->playerName, gSaveBlock2.playerName);
            TV_FIXTURE_AS_STRUCT(TVShowFanClubLetter)->language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_PKMN_FAN_CLUB_OPINIONS:
        {
            TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->playerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->nickname);
            TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->language = GAME_LANGUAGE;
            TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->pokemonNameLanguage = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_DUMMY:
        {
            break;
        }
        case TVSHOW_NAME_RATER_SHOW:
        {
            TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->species = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_SPECIES);
            TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->randomSpecies = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->trainerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->pokemonName);
            TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->language = GAME_LANGUAGE;
            TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->pokemonNameLanguage = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE:
        {
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->playerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->pokemonNickname);
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->language = GAME_LANGUAGE;
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->pokemonNameLanguage = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE:
        {
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->species = SPECIES_BULBASAUR;
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->defeatedSpecies = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->playerName, gSaveBlock2.playerName);
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->opponentName, gSaveBlock2.playerName);
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->playerLanguage = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_MASS_OUTBREAK:
        {
            TV_FIXTURE_AS_STRUCT(TVShowMassOutbreak)->species = SPECIES_BULBASAUR;
            TV_FIXTURE_AS_STRUCT(TVShowMassOutbreak)->daysBeforeOutbreak = 1;
            break;
        }
        case TVSHOW_POKEMON_TODAY_CAUGHT:
        {
            TV_FIXTURE_AS_STRUCT(TVShowPokemonToday)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowPokemonToday)->playerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowPokemonToday)->nickname);
            TV_FIXTURE_AS_STRUCT(TVShowPokemonToday)->language = GAME_LANGUAGE;
            TV_FIXTURE_AS_STRUCT(TVShowPokemonToday)->language2 = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_SMART_SHOPPER:
        {
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowSmartShopper)->playerName, gSaveBlock2.playerName);
            TV_FIXTURE_AS_STRUCT(TVShowSmartShopper)->language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_POKEMON_TODAY_FAILED:
        {
            TV_FIXTURE_AS_STRUCT(TVShowPokemonTodayFailed)->species = SPECIES_BULBASAUR;
            TV_FIXTURE_AS_STRUCT(TVShowPokemonTodayFailed)->species2 = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowPokemonTodayFailed)->playerName, gSaveBlock2.playerName);
            TV_FIXTURE_AS_STRUCT(TVShowPokemonTodayFailed)->language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_FISHING_ADVICE:
        {
            TV_FIXTURE_AS_STRUCT(TVShowPokemonAngler)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowPokemonAngler)->playerName, gSaveBlock2.playerName);
            TV_FIXTURE_AS_STRUCT(TVShowPokemonAngler)->language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_WORLD_OF_MASTERS:
        {
            TV_FIXTURE_AS_STRUCT(TVShowWorldOfMasters)->caughtPoke = SPECIES_BULBASAUR;
            TV_FIXTURE_AS_STRUCT(TVShowWorldOfMasters)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowWorldOfMasters)->playerName, gSaveBlock2.playerName);
            TV_FIXTURE_AS_STRUCT(TVShowWorldOfMasters)->language = GAME_LANGUAGE;
            break;
        }
    }
#else
#if ITALIAN
#define TV_FIXTURE_BALL ITEM_PREMIER_BALL
#define TV_FIXTURE_SPECIES SPECIES_CHARMANDER
#define TV_FIXTURE_LOCATION MAPSEC_UNDERWATER_126
#define TV_FIXTURE_ITEM ITEM_METAL_POWDER
#define TV_FIXTURE_CAUGHT_LOCATION TV_FIXTURE_LOCATION
#elif FRENCH
#define TV_FIXTURE_BALL ITEM_TIMER_BALL
#define TV_FIXTURE_SPECIES SPECIES_BULBASAUR
#define TV_FIXTURE_LOCATION MAPSEC_DEWFORD_TOWN
#define TV_FIXTURE_ITEM ITEM_WHITE_FLUTE
#define TV_FIXTURE_CAUGHT_LOCATION TV_FIXTURE_LOCATION
#elif SPANISH
#define TV_FIXTURE_BALL ITEM_REPEAT_BALL
#define TV_FIXTURE_SPECIES SPECIES_CHARMANDER
#define TV_FIXTURE_LOCATION MAPSEC_FORTREE_CITY
#define TV_FIXTURE_ITEM ITEM_ENERGY_POWDER
#define TV_FIXTURE_CAUGHT_LOCATION TV_FIXTURE_LOCATION
#else
#define TV_FIXTURE_BALL ITEM_PREMIER_BALL
#define TV_FIXTURE_SPECIES SPECIES_WIGGLYTUFF
#define TV_FIXTURE_LOCATION MAPSEC_ROUTE_125
#define TV_FIXTURE_ITEM ITEM_ENERGY_POWDER
#define TV_FIXTURE_CAUGHT_LOCATION MAPSEC_LAVARIDGE_TOWN
#endif

// Murakawa must have really hated working with GF code. He devised his own, less complicated
// access method after US rev0. Also, this iteration of the code has his self inserts: TERUKUN,
// TERU, and TERUDA. Who all love Wigglytuff.
    switch (showKind)
    {
        case TVSHOW_FAN_CLUB_LETTER:
        case TVSHOW_RECENT_HAPPENINGS:
        {
            DECLARE_TV_FIXTURE_POINTER;
            
            TV_FIXTURE_AS_STRUCT(TVShowFanClubLetter)->species = SPECIES_BULBASAUR; // Yet he didn't change Game Freak's lines.
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowFanClubLetter)->playerName, gSaveBlock2.playerName);
            TV_FIXTURE_MEMBER(fanclubLetter).language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_PKMN_FAN_CLUB_OPINIONS:
        {
            DECLARE_TV_FIXTURE_POINTER;
            
            TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->playerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowFanclubOpinions)->nickname);
            TV_FIXTURE_MEMBER(fanclubOpinions).language = GAME_LANGUAGE;
            TV_FIXTURE_MEMBER(fanclubOpinions).pokemonNameLanguage = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_DUMMY:
        {
            break;
        }
        case TVSHOW_NAME_RATER_SHOW:
        {
            u16 species = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_SPECIES);
            DECLARE_TV_FIXTURE_POINTER;
            
            TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->species = species;
            TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->randomSpecies = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->trainerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowNameRaterShow)->pokemonName);
            TV_FIXTURE_MEMBER(nameRaterShow).language = GAME_LANGUAGE;
            TV_FIXTURE_MEMBER(nameRaterShow).pokemonNameLanguage = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE:
        {
            DECLARE_TV_FIXTURE_POINTER;
            
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->species = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->playerName, gSaveBlock2.playerName);
            GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_NICKNAME, TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerPokemonProfiles)->pokemonNickname);
            TV_FIXTURE_MEMBER(bravoTrainer).language = GAME_LANGUAGE;
            TV_FIXTURE_MEMBER(bravoTrainer).pokemonNameLanguage = GetMonData(&gPlayerParty[leadMonIndex], MON_DATA_LANGUAGE);
            break;
        }
        case TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE:
        {
            DECLARE_TV_FIXTURE_POINTER;
            
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->species = SPECIES_BULBASAUR;
            TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->defeatedSpecies = SPECIES_BULBASAUR;
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->playerName, gSaveBlock2.playerName);
            StringCopy(TV_FIXTURE_AS_STRUCT(TVShowBravoTrainerBattleTowerSpotlight)->opponentName, gSaveBlock2.playerName);
            TV_FIXTURE_MEMBER(bravoTrainerTower).playerLanguage = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_MASS_OUTBREAK:
        {
            TV_FIXTURE_AS_STRUCT(TVShowMassOutbreak)->species = SPECIES_BULBASAUR;
            TV_FIXTURE_AS_STRUCT(TVShowMassOutbreak)->daysBeforeOutbreak = 1;
            break;
        }
        case TVSHOW_POKEMON_TODAY_CAUGHT:
        {
            DECLARE_TV_FIXTURE_POINTER;
            u8 fixturePlayerName[] = _("TERUKUN");
            u8 fixtureMonNickname[] = _("TERUTERUDA");

            TV_FIXTURE_MEMBER(pokemonToday).nBallsUsed = 255;
            StringCopy(TV_FIXTURE_MEMBER(pokemonToday).playerName, fixturePlayerName);
            StringCopy(TV_FIXTURE_MEMBER(pokemonToday).nickname, fixtureMonNickname);
            TV_FIXTURE_MEMBER(pokemonToday).ball = TV_FIXTURE_BALL;
            TV_FIXTURE_MEMBER(pokemonToday).species = TV_FIXTURE_SPECIES;
            TV_FIXTURE_MEMBER(pokemonToday).language = GAME_LANGUAGE;
            TV_FIXTURE_MEMBER(pokemonToday).language2 = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_SMART_SHOPPER:
        {
            DECLARE_TV_FIXTURE_POINTER;
            u8 fixturePlayerName[] = _("TERUKUN");
            int itemIndex;

            for (itemIndex = 0; itemIndex < SMARTSHOPPER_NUM_ITEMS; itemIndex++)
                TV_FIXTURE_MEMBER(smartshopperShow).itemAmounts[itemIndex] = 254;
            TV_FIXTURE_MEMBER(smartshopperShow).priceReduced = TRUE;
            TV_FIXTURE_MEMBER(smartshopperShow).shopLocation = TV_FIXTURE_LOCATION;
            for (itemIndex = 0; itemIndex < SMARTSHOPPER_NUM_ITEMS; itemIndex++)
                TV_FIXTURE_MEMBER(smartshopperShow).itemIds[itemIndex] = TV_FIXTURE_ITEM;
            StringCopy(TV_FIXTURE_MEMBER(smartshopperShow).playerName, fixturePlayerName);
            TV_FIXTURE_MEMBER(smartshopperShow).language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_POKEMON_TODAY_FAILED:
        {
            DECLARE_TV_FIXTURE_POINTER;
            u8 fixturePlayerName[] = _("TERUKUN");

            TV_FIXTURE_MEMBER(pokemonTodayFailed).species = TV_FIXTURE_SPECIES;
            TV_FIXTURE_MEMBER(pokemonTodayFailed).species2 = TV_FIXTURE_SPECIES;
            TV_FIXTURE_MEMBER(pokemonTodayFailed).location = TV_FIXTURE_CAUGHT_LOCATION;
            TV_FIXTURE_MEMBER(pokemonTodayFailed).nBallsUsed = 0xff;
            TV_FIXTURE_MEMBER(pokemonTodayFailed).outcome = 1;
            StringCopy(TV_FIXTURE_MEMBER(pokemonTodayFailed).playerName, fixturePlayerName);
            TV_FIXTURE_MEMBER(pokemonTodayFailed).language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_FISHING_ADVICE:
        {
            DECLARE_TV_FIXTURE_POINTER;
            u8 fixturePlayerName[] = _("TERUKUN");

            TV_FIXTURE_MEMBER(pokemonAngler).nBites = 0xff;
            TV_FIXTURE_MEMBER(pokemonAngler).nFails = 0;
            TV_FIXTURE_MEMBER(pokemonAngler).species = TV_FIXTURE_SPECIES;
            StringCopy(TV_FIXTURE_MEMBER(pokemonAngler).playerName, fixturePlayerName);
            TV_FIXTURE_MEMBER(pokemonAngler).language = GAME_LANGUAGE;
            break;
        }
        case TVSHOW_WORLD_OF_MASTERS:
        {
            DECLARE_TV_FIXTURE_POINTER;
            u8 fixturePlayerName[] = _("TERUKUN");

            TV_FIXTURE_MEMBER(worldOfMasters).numPokeCaught = 0xffff;
            TV_FIXTURE_MEMBER(worldOfMasters).steps = 0xffff;
            TV_FIXTURE_MEMBER(worldOfMasters).caughtPoke = TV_FIXTURE_SPECIES;
            TV_FIXTURE_MEMBER(worldOfMasters).species = TV_FIXTURE_SPECIES;
            TV_FIXTURE_MEMBER(worldOfMasters).location = TV_FIXTURE_CAUGHT_LOCATION;
            StringCopy(TV_FIXTURE_MEMBER(worldOfMasters).playerName, fixturePlayerName);
            TV_FIXTURE_MEMBER(worldOfMasters).language = GAME_LANGUAGE;
            break;
        }
    }
#endif
}

bool8 NoharaDebugMenu_TV_ClearShowAndNewsData(void)
{
    ClearTVShowData();
    CloseMenu();
    return TRUE;
}

void NoharaDebugMenu_TV_OpenCreateCommercialMenu(void)
{
    sTVDataTypeIndex = 0;
    Menu_PrintTextWithStdFrame(gText_NoharaDebug_TV_CreateShowPrompt);
    Menu_BlankWindowRect(13, 6, 23, 8);
    Menu_PrintText(gNoharaDebugPokeNewsKindNames[0], 14, 7);
    Menu_BlankWindowRect(22, 1, 24, 2);
    ConvertIntToDecimalStringN(gStringVar1, 0, STR_CONV_MODE_LEFT_ALIGN, 2);
    Menu_PrintText(gStringVar1, 23, 1);
    gMenuCallback = NoharaDebugMenu_TV_HandleCreateCommercialInput;
}

bool8 NoharaDebugMenu_TV_HandleCreateCommercialInput(void)
{
    bool8 updateDisplay = FALSE;

    if (JOY_NEW(DPAD_UP))
    {
        sTVDataSlotIndex++;
        if (sTVDataSlotIndex == POKE_NEWS_COUNT)
            sTVDataSlotIndex = 0;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }

    if (JOY_NEW(DPAD_DOWN))
    {
        if (sTVDataSlotIndex == 0)
            sTVDataSlotIndex = POKE_NEWS_COUNT;
        sTVDataSlotIndex--;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }

    if (JOY_NEW(DPAD_RIGHT))
    {
        sTVDataTypeIndex++;
        if (sTVDataTypeIndex == ARRAY_COUNT(gNoharaDebugPokeNewsKinds))
            sTVDataTypeIndex = 0;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }

    if (JOY_NEW(DPAD_LEFT))
    {
        if (sTVDataTypeIndex == 0)
            sTVDataTypeIndex = ARRAY_COUNT(gNoharaDebugPokeNewsKinds);
        sTVDataTypeIndex--;
        PlaySE(SE_SELECT);
        updateDisplay = TRUE;
    }

    if (updateDisplay)
    {
        Menu_BlankWindowRect(13, 6, 23, 8);
        Menu_PrintText(gNoharaDebugPokeNewsKindNames[sTVDataTypeIndex], 14, 7);
        Menu_BlankWindowRect(22, 1, 24, 2);
        ConvertIntToDecimalStringN(gStringVar1, sTVDataSlotIndex, STR_CONV_MODE_LEFT_ALIGN, 2);
        Menu_PrintText(gStringVar1, 23, 1);
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_PIN);
        NoharaDebugMenu_TV_CreateCommercial(sTVDataSlotIndex, gNoharaDebugPokeNewsKinds[sTVDataTypeIndex]);
    }

    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CompactPokeNews();
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

void NoharaDebugMenu_TV_CreateCommercial(u8 slot, u8 newsKind)
{
    gSaveBlock1.pokeNews[slot].kind = newsKind;
    gSaveBlock1.pokeNews[slot].state = POKENEWS_STATE_UPCOMING;
    gSaveBlock1.pokeNews[slot].dayCountdown = POKENEWS_COUNTDOWN;
}

bool8 NoharaDebugMenu_TV_FillEmptySlots(void)
{
    u8 i;
    u8 j;

    j = 0;
    for (i = 0; i < LAST_TVSHOW_IDX; i++)
    {
        if (gSaveBlock1.tvShows[i].common.kind == TVSHOW_OFF_AIR)
        {
            if (j == ARRAY_COUNT(gNoharaDebugTVShowKinds))
                j = 0;
            NoharaDebugMenu_TV_CreateShow(i, gNoharaDebugTVShowKinds[j]);
            gSaveBlock1.tvShows[i].common.active = FALSE;
            j++;
        }
    }

    j = 0;
    for (i = 0; i < POKE_NEWS_COUNT; i++)
    {
        if (gSaveBlock1.pokeNews[i].kind == POKENEWS_NONE)
        {
            if (j == ARRAY_COUNT(gNoharaDebugPokeNewsKinds))
                j = 0;
            NoharaDebugMenu_TV_CreateCommercial(i, gNoharaDebugPokeNewsKinds[j]);
            j++;
        }
    }

    CloseMenu();
    return TRUE;
}
// These represent the people in Lilycove Fan Club.
// TRN: These translations are probably wrong but it is really hard to tell with
// the abbreviations. They are mosly based on observation
// The first one is selected by default when there are no fans.
const u8 gText_NoharaDebug_Fan_Member1[] = DTR("1　スクル", "1 LASS/NONE"); // school (girl)
const u8 gText_NoharaDebug_Fan_Member2[] = DTR("2　ミドル", "2 MIDDLE AGE MAN"); // middle
const u8 gText_NoharaDebug_Fan_Member3[] = DTR("3　オジヨ", "3 DAUGHTER"); // おしょう (daughter)
const u8 gText_NoharaDebug_Fan_Member4[] = DTR("4　ボーヤ", "4 YOUNG BOY"); // 坊や (boy)
const u8 gText_NoharaDebug_Fan_Member5[] = DTR("5　ボーイ", "5 BOY"); // boy
const u8 gText_NoharaDebug_Fan_Member6[] = DTR("6　ヤング", "6 YOUNG MAN"); // young
const u8 gText_NoharaDebug_Fan_Member7[] = DTR("7　ヲーカ", "7 MOM"); // お母さん? (probably typo)
const u8 gText_NoharaDebug_Fan_Member8[] = DTR("8　オルド", "8 OLD LADY"); // old

const u8 *const gNoharaDebugFanClubMemberNames[NUM_TRAINER_FAN_CLUB_MEMBERS] = {
    gText_NoharaDebug_Fan_Member1,
    gText_NoharaDebug_Fan_Member2,
    gText_NoharaDebug_Fan_Member3,
    gText_NoharaDebug_Fan_Member4,
    gText_NoharaDebug_Fan_Member5,
    gText_NoharaDebug_Fan_Member6,
    gText_NoharaDebug_Fan_Member7,
    gText_NoharaDebug_Fan_Member8
};

const u8 gText_NoharaDebug_Fan_Start[] = _("Start"); // Starts the "Oh! I've heard of you' script"
const u8 gText_NoharaDebug_Fan_Increase[] = _("Increase"); // Increases popularity
const u8 gText_NoharaDebug_Fan_Reduce[] = _("Reduce"); // reduces popularity
const u8 gText_NoharaDebug_Fan_Points[] = _("Points");
const u8 gText_NoharaDebug_Fan_AddSixHours[] = _("Play time 6");
const u8 gText_NoharaDebug_Fan_EliteFour[] = _("P ELITE FOUR");
const u8 gText_NoharaDebug_Fan_SecretBase[] = _("P SECRET BASE");
const u8 gText_NoharaDebug_Fan_Contest[] = _("P CONTEST");
const u8 gText_NoharaDebug_Fan_BattleTower[] = _("P BATTLE TOWER");

const struct MenuAction gMenuActions_NoharaDebug_Fan[] = {
    {gText_NoharaDebug_Fan_Start, {.u8_void = NoharaDebugMenu_Fan_InitProgress}},
    {gText_NoharaDebug_Fan_Increase, {.u8_void = NoharaDebugMenu_Fan_GainRandomFan}},
    {gText_NoharaDebug_Fan_Reduce, {.u8_void = NoharaDebugMenu_Fan_LoseRandomFan}},
    {gText_NoharaDebug_Fan_Points, {.u8_void = NoharaDebugMenu_Fan_ShowPoints}},
    {gText_NoharaDebug_Fan_AddSixHours, {.u8_void = NoharaDebugMenu_Fan_AddSixHours}},
    {gText_NoharaDebug_Fan_EliteFour, {.u8_void = NoharaDebugMenu_Fan_ApplyDrakeFanCounter}},
    {gText_NoharaDebug_Fan_SecretBase, {.u8_void = NoharaDebugMenu_Fan_ApplySecretBaseFanCounter}},
    {gText_NoharaDebug_Fan_Contest, {.u8_void = NoharaDebugMenu_Fan_ApplyContestFanCounter}},
    {gText_NoharaDebug_Fan_BattleTower, {.u8_void = NoharaDebugMenu_Fan_ApplyBattleTowerFanCounter}}
};

bool8 NoharaDebugMenu_Fan(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 11, 19);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gMenuActions_NoharaDebug_Fan), gMenuActions_NoharaDebug_Fan);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMenuActions_NoharaDebug_Fan), 0, 10);
    gMenuCallback = NoharaDebugMenu_Fan_HandleInput;
    return FALSE;
}

bool8 NoharaDebugMenu_Fan_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    switch (input)
    {
        default:
            gMenuCallback = gMenuActions_NoharaDebug_Fan[input].func.u8_void;
            return FALSE;
        case MENU_NOTHING_CHOSEN:
            return FALSE;
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
    }
}

bool8 NoharaDebugMenu_Fan_InitProgress(void)
{
    ResetFanClub();
    UpdateTrainerFanClubGameClear();
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_Fan_GainRandomFan(void)
{
    u8 fanTableIndex = PlayerGainRandomTrainerFan();
    Menu_PrintText(gNoharaDebugFanClubMemberNames[gFanClubMemberIds_Gain[fanTableIndex] - FANCLUB_MEMBER1], 14, 7);
    gMenuCallback = NoharaDebugMenu_WaitForAButton;
    return FALSE;
}

bool8 NoharaDebugMenu_Fan_LoseRandomFan(void)
{
    u8 fanTableIndex = PlayerLoseRandomTrainerFan();
    Menu_PrintText(gNoharaDebugFanClubMemberNames[gFanClubMemberIds_Lose[fanTableIndex] - FANCLUB_MEMBER1], 14, 7);
    gMenuCallback = NoharaDebugMenu_WaitForAButton;
    return FALSE;
}

bool8 NoharaDebugMenu_WaitForAButton(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

bool8 NoharaDebugMenu_Fan_ShowPoints(void)
{
    ConvertIntToDecimalStringN(gStringVar1, gSaveBlock1.vars[VAR_FANCLUB_FAN_COUNTER - VARS_START] & FANCLUB_COUNTER, STR_CONV_MODE_LEFT_ALIGN, 2);
    Menu_PrintText(gStringVar1, 16, 7);
    gMenuCallback = NoharaDebugMenu_WaitForAButton;
    return FALSE;
}

bool8 NoharaDebugMenu_Fan_AddSixHours(void)
{
    gSaveBlock2.playTimeHours += 6;
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_Fan_ApplyDrakeFanCounter(void)
{
    TryGainNewFanFromCounter(FANCOUNTER_DEFEATED_DRAKE);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_Fan_ApplySecretBaseFanCounter(void)
{
    TryGainNewFanFromCounter(FANCOUNTER_BATTLED_AT_BASE);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_Fan_ApplyContestFanCounter(void)
{
    TryGainNewFanFromCounter(FANCOUNTER_FINISHED_CONTEST);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_Fan_ApplyBattleTowerFanCounter(void)
{
    TryGainNewFanFromCounter(FANCOUNTER_USED_BATTLE_TOWER);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_BattleVSDad(void)
{
    VarSet(VAR_PETALBURG_GYM_STATE, 6);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_DadAfterBattle(void)
{
    VarSet(VAR_PETALBURG_GYM_STATE, 7);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_SootopolisCity(void)
{
    FlagSet(FLAG_LEGEND_ESCAPED_SEAFLOOR_CAVERN);
    FlagSet(FLAG_LEGENDARY_BATTLE_COMPLETED);
    FlagClear(FLAG_HIDE_SOOTOPOLIS_GYM_WALLACE);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_ShowMrBrineyAtHome(void)
{
    FlagClear(FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY);
    VarSet(VAR_BRINEY_HOUSE_STATE, 1);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_SetAshCount9999(void)
{
    VarSet(VAR_ASH_GATHER_COUNT, 9999);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_OpenRegiDoors(void)
{
    FlagSet(FLAG_REGI_DOORS_OPENED);
    CloseMenu();
    return TRUE;
}

bool8 NoharaDebugMenu_AddNumWinningStreaks(void)
{
    if (gSaveBlock2.battleTower.bestBattleTowerWinStreak < 50)
        gSaveBlock2.battleTower.bestBattleTowerWinStreak = 50;
    else if (gSaveBlock2.battleTower.bestBattleTowerWinStreak < 100)
        gSaveBlock2.battleTower.bestBattleTowerWinStreak = 100;
    else if (gSaveBlock2.battleTower.bestBattleTowerWinStreak < 1000)
        gSaveBlock2.battleTower.bestBattleTowerWinStreak = 1000;
    else if (gSaveBlock2.battleTower.bestBattleTowerWinStreak < 5000)
        gSaveBlock2.battleTower.bestBattleTowerWinStreak = 9990;
    else if (gSaveBlock2.battleTower.bestBattleTowerWinStreak < 9990)
        gSaveBlock2.battleTower.bestBattleTowerWinStreak = 9999;
    CloseMenu();
    return TRUE;
}

#endif
