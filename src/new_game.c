#include "global.h"
#include "item.h"
#include "new_game.h"
#include "battle_records.h"
#include "berry.h"
#include "clock.h"
#include "constants/maps.h"
#include "constants/species.h"
#include "contest.h"
#include "script_pokemon_util.h"
#include "decoration_inventory.h"
#include "dewford_trend.h"
#include "easy_chat.h"
#include "event_data.h"
#include "field_specials.h"
#include "item_menu.h"
#include "lottery_corner.h"
#include "mail.h"
#include "mauville_old_man.h"
#include "overworld.h"
#include "play_time.h"
#include "player_pc.h"
#include "pokemon.h"
#include "pokeblock.h"
#include "pokedex.h"
#include "pokemon_size_record.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "roamer.h"
#include "rtc.h"
#include "save.h"
#include "script.h"
#include "secret_base.h"
#include "start_menu.h"
#include "text.h"
#include "tv.h"
#include "constants/items.h"

static void InitPlayerTrainerId(void);
static void SetDefaultOptions(void);
static void ClearPokedexFlags(void);
static void WarpToTruck(void);

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA u8 gUnknown_020297ED = FALSE;


extern const u8 EventScript_ResetAllMapFlags[];

static const struct ContestWinner sEmptyMuseumPortrait =
{
    .monName = {EOS},
    .trainerName = {EOS},
};

#if DEBUG
#define MAX_MONEY 999999

const s8 gDebugWarpDestinations[][2] =
{
    { MAP_GROUP(MAP_INSIDE_OF_TRUCK),                   MAP_NUM(MAP_INSIDE_OF_TRUCK) },
    { MAP_GROUP(MAP_OLDALE_TOWN_POKEMON_CENTER_2F),     MAP_NUM(MAP_OLDALE_TOWN_POKEMON_CENTER_2F) },
    { MAP_GROUP(MAP_LITTLEROOT_TOWN),                   MAP_NUM(MAP_LITTLEROOT_TOWN) },
    { MAP_GROUP(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F), MAP_NUM(MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F) }
};

const u8 gText_DebugTreeckoNickname[] = _("KRÖTE");
#endif

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

static void InitPlayerTrainerId(void)
{
    SetTrainerId((Random() << 16) | Random(), gSaveBlock2.playerTrainerId);
}

// L=A isnt set here for some reason.
static void SetDefaultOptions(void)
{
    gSaveBlock2.optionsTextSpeed = OPTIONS_TEXT_SPEED_MID;
    gSaveBlock2.optionsWindowFrameType = 0;
    gSaveBlock2.optionsSound = OPTIONS_SOUND_MONO;
    gSaveBlock2.optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2.optionsBattleSceneOff = FALSE;
    gSaveBlock2.regionMapZoom = FALSE;
}

static void ClearPokedexFlags(void)
{
    gUnusedPokedexU8 = 0;
    memset(&gSaveBlock2.pokedex.owned, 0, sizeof(gSaveBlock2.pokedex.owned));
    memset(&gSaveBlock2.pokedex.seen, 0, sizeof(gSaveBlock2.pokedex.seen));
}

void ResetContestAndMuseumWinners(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();
    for (i = 0; i < (int)ARRAY_COUNT(gSaveBlock1.museumPortraits); i++)
        gSaveBlock1.museumPortraits[i] = sEmptyMuseumPortrait;
}

void ZeroBattleTowerData(void)
{
    CpuFill32(0, &gSaveBlock2.battleTower, sizeof(gSaveBlock2.battleTower));
}

#if DEBUG
void Debug_SetNextWarpDestination()
{
    u8 i;

    for (i = 0; i < (int)ARRAY_COUNT(gDebugWarpDestinations); i++)
    {
        if (gDebugWarpDestinations[i][0] == gSaveBlock1.location.mapGroup &&
            gDebugWarpDestinations[i][1] == gSaveBlock1.location.mapNum)
        {
            break;
        }
    }

    i++;
    if (i >= (int)ARRAY_COUNT(gDebugWarpDestinations))
    {
        i = 0;
    }

    SetWarpDestination(gDebugWarpDestinations[i][0], gDebugWarpDestinations[i][1], WARP_ID_NONE, -1, -1);
}
#endif

static void WarpToTruck(void)
{
    SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
    WarpIntoMap();
}

void Sav2_ClearSetDefault(void)
{
    CpuFill16(0, &gSaveBlock2, sizeof(gSaveBlock2));
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
#if DEBUG
    gUnknown_020297ED = FALSE;
#endif
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
}

void NewGameInitData(void)
{
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
        RtcReset();

    gDifferentSaveFile = TRUE;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ZeroBattleTowerData();
    memset(&gSaveBlock1, 0, sizeof(gSaveBlock1));
    ClearAllMail();
    gSaveBlock2.specialSaveWarp = FALSE;
    InitPlayerTrainerId();
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    gSaveBlock1.money = 3000;
    ResetLinkContestBoolean();
    ResetGameStats();
    ResetContestAndMuseumWinners();
    ClearPlayerLinkBattleRecords();
    InitShroomishSizeRecord();
    InitBarboachSizeRecord();
    gPlayerPartyCount = 0;
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    ClearRoamerData();
    ClearRoamerLocationData();
    gSaveBlock1.registeredItem = ITEM_NONE;
    ClearBag();
    NewGameInitPCItems();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    WarpToTruck();
    RunScriptImmediately(EventScript_ResetAllMapFlags);
}

#if DEBUG
extern void Debug_InitFirstStorageBoxMon(void);
extern void Debug_InitBagItems(void);
extern void Debug_FillPokeblockCase(void);

void Debug_NewGameInit(bool32 setKroteNickname)
{
    gUnknown_020297ED = TRUE;
    NewGameInitData();
    gSaveBlock1.money = MAX_MONEY;
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_SYS_POKENAV_GET);
    FlagSet(FLAG_SYS_B_DASH);
    ScriptGiveMon(SPECIES_TREECKO, 99, ITEM_NONE, 0, 0, 0);

    if (setKroteNickname == TRUE)
        SetMonData(&gPlayerParty[0], MON_DATA_NICKNAME, gText_DebugTreeckoNickname);

    Debug_InitFirstStorageBoxMon();
    Debug_InitBagItems();
    Debug_FillPokeblockCase();
    FlagSet(FLAG_UNLOCKED_TRENDY_SAYINGS);
    UnlockRandomTrendySaying();
    SetDexPokemonPokenavFlags();
    InitTimeBasedEvents();
}
#endif
