#if DEBUG
#include "global.h"
#include "constants/rgb.h"
#include "constants/easy_chat.h"
#include "load_save.h"
#include "constants/species.h"
#include "constants/opponents.h"
#include "random.h"
#include "palette.h"
#include "ewram.h"
#include "menu.h"
#include "easy_chat.h"
#include "event_data.h"
#include "string_util.h"
#include "main.h"
#include "start_menu.h"
#include "field_weather.h"
#include "mauville_old_man.h"
#include "pokemon_storage_system.h"
#include "lottery_corner.h"
#include "battle_setup.h"
#include "region_map.h"
#include "overworld.h"
bool8 TayaDebugMenu_TrendWaitForClose(void);
bool8 TayaDebugMenu_Weather(void);
bool8 TayaDebugMenu_LanettesPC(void);
bool8 TayaDebugMenu_SimpleText(void);
bool8 TayaDebugMenu_OldMan(void);
bool8 TayaDebugMenu_Trend(void);
bool8 TayaDebugMenu_TrendR(void);
bool8 TayaDebugMenu_TownFlags(void);
bool8 TayaDebugMenu_AwardARibbon(void);
bool8 TayaDebugMenu_PKMNLottery(void);
bool8 TayaDebugMenu_MarkTrainersAsDefeated(void);
bool8 TayaDebugMenu_FillPokenavTestData(void);
void TayaDebugRibbon_Init(void);
void TayaDebugRibbon_PrintOptions(void);

EWRAM_DATA s8 sTayaTopMenuPage = 0;

struct TayaLuckyNumberEwramStruct {
    u8 digit;
    u8 charbuf[7];
    u16 curLuckyId;
    s32 tempLuckyId;
    u16 digitDeltaMagnitude;
};

struct TayaRibbonEditorState {
    u8 ribbonValues[6][3];
    u8 rowTextBuffer[0x40];
    u8 inputMode;
    u8 cursorColumn;
    u8 cursorRow;
    u8 redraw;
    u8 maxRibbonValue;
};

#define eTayaLuckyNumber (*(struct TayaLuckyNumberEwramStruct *)gSharedMem)
#define eTayaRibbonEditor (*(struct TayaRibbonEditorState *)gSharedMem)

const u8 gText_TayaEasyChat_Profile[] = _("Profile");
const u8 gText_TayaEasyChat_BattleStart[] = _("Battle's　start");
const u8 gText_TayaEasyChat_GoodSaying[] = _("Good　saying");
const u8 gText_TayaEasyChat_BattleLoss[] = _("Lose　a　battle");
const u8 gText_TayaEasyChat_Mail[] = _("MAIL");
const u8 gText_TayaEasyChat_MailSalutation[] = _("MAIL　salutation");
const u8 gText_TayaEasyChat_BardsSong[] = _("BARD's　song");
const u8 gText_TayaEasyChat_Interview[] = _("Interview");
const u8 gText_TayaEasyChat_BattleTowerInterview[] = _("Interview(BT)");

const struct {
    const u8 * text;
    u32 screenType;
} gTayaEasyChatOptions[] = {
    {gText_TayaEasyChat_Profile, EASY_CHAT_TYPE_PROFILE},
    {gText_TayaEasyChat_BattleStart, EASY_CHAT_TYPE_BATTLE_START},
    {gText_TayaEasyChat_GoodSaying, EASY_CHAT_TYPE_GOOD_SAYING},
    {gText_TayaEasyChat_BattleLoss, EASY_CHAT_TYPE_BATTLE_LOST},
    {gText_TayaEasyChat_Mail, EASY_CHAT_TYPE_MAIL},
    {gText_TayaEasyChat_MailSalutation, EASY_CHAT_TYPE_INTERVIEW},
    {gText_TayaEasyChat_BardsSong, EASY_CHAT_TYPE_BARD_SONG},
    {gText_TayaEasyChat_Interview, EASY_CHAT_TYPE_FAN_CLUB},
    {gText_TayaEasyChat_BattleTowerInterview, EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW}
};

const u16 gTayaDebugBardTestWords[] = {EC_WORD_FLAME_BODY, EC_WORD_INNER_FOCUS, EC_WORD_GET};

const u8 gText_TayaOldMan_Bard[] = _("BARD");
const u8 gText_TayaOldMan_Hipster[] = _("HIPSTER");
const u8 gText_TayaOldMan_Trader[] = _("RECYCLE");
const u8 gText_TayaOldMan_Storyteller[] = _("STORYTELLER");
const u8 gText_TayaOldMan_GiddyGuy[] = _("GIDDY GUY");
const u8 gText_TayaOldMan_FlagOff[] = _("Flag OFF");
const u8 gText_TayaOldMan_21Letters[] = _("21 letters");
const u8 gText_TayaOldMan_BecomeHip[] = DTR("ナウくなる", "BECOME HIP");

const struct {
    const u8 * text;
    u8 filler[4];
} gTayaOldManOptions[] = {
    {gText_TayaOldMan_Bard},
    {gText_TayaOldMan_Hipster},
    {gText_TayaOldMan_Trader},
    {gText_TayaOldMan_Storyteller},
    {gText_TayaOldMan_GiddyGuy},
    {gText_TayaOldMan_FlagOff},
    {gText_TayaOldMan_21Letters},
    {gText_TayaOldMan_BecomeHip}
};

const u8 gText_TayaDebug_PleaseWait[] = DTR("しょうしょうおまちください！", "Please wait!");
const u8 gText_TayaDebug_Weather[] = _("Weather");
const u8 gText_TayaDebug_LanettesPC[] = _("LANETTE'S PC");
const u8 gText_TayaDebug_SimpleText[] = _("SimpleText");
const u8 gText_TayaDebug_OldMan[] = _("Old　man");
const u8 gText_TayaDebug_Trend[] = _("Trend");
const u8 gText_TayaDebug_TrendR[] = _("Trend R");
const u8 gText_TayaDebug_TownFlags[] = _("Town flag");
const u8 gText_TayaDebug_AwardRibbon[] = _("Award a ribbon");
const u8 gText_TayaDebug_PokemonLottery[] = _("{PKMN}LOTTERY");
const u8 gText_TayaDebug_Trainer[] = _("Trainer");
const u8 gText_TayaDebug_PokenavD[] = _("POKéNAV D");

const struct MenuAction gMenuActions_TayaDebug_Page1[] = {
    {gText_TayaDebug_Weather, {.u8_void = TayaDebugMenu_Weather}},
    {gText_TayaDebug_LanettesPC, {.u8_void = TayaDebugMenu_LanettesPC}},
    {gText_TayaDebug_SimpleText, {.u8_void = TayaDebugMenu_SimpleText}},
    {gText_TayaDebug_OldMan, {.u8_void = TayaDebugMenu_OldMan}},
    {gText_TayaDebug_Trend, {.u8_void = TayaDebugMenu_Trend}},
    {gText_TayaDebug_TrendR, {.u8_void = TayaDebugMenu_TrendR}},
    {gText_TayaDebug_TownFlags, {.u8_void = TayaDebugMenu_TownFlags}},
    {gText_TayaDebug_AwardRibbon, {.u8_void = TayaDebugMenu_AwardARibbon}},
    {gText_TayaDebug_PokemonLottery, {.u8_void = TayaDebugMenu_PKMNLottery}}
};

const struct MenuAction gMenuActions_TayaDebug_Page2[] = {
    {gText_TayaDebug_Trainer, {.u8_void = TayaDebugMenu_MarkTrainersAsDefeated}},
    {gText_TayaDebug_PokenavD, {.u8_void = TayaDebugMenu_FillPokenavTestData}}
};

const struct {
    const struct MenuAction *menuActions;
    u8 nitems;
} gTayaDebugMenuPages[] = {
    {gMenuActions_TayaDebug_Page1, ARRAY_COUNT(gMenuActions_TayaDebug_Page1)},
    {gMenuActions_TayaDebug_Page2, ARRAY_COUNT(gMenuActions_TayaDebug_Page2)}
};

const u8 gText_TayaRibbon_Champion[] = _("CHANP");
const u8 gText_TayaRibbon_Cool[] = _("COOL");
const u8 gText_TayaRibbon_Beauty[] = _("BEAUTY");
const u8 gText_TayaRibbon_Cute[] = _("CUTE");
const u8 gText_TayaRibbon_Smart[] = _("SMART");
const u8 gText_TayaRibbon_Tough[] = _("TOUGH");
const u8 gText_TayaRibbon_Winning[] = _("WIN");
const u8 gText_TayaRibbon_Victory[] = _("VICTORY");
const u8 gText_TayaRibbon_Artist[] = _("BROMIDE");
const u8 gText_TayaRibbon_Effort[] = _("ACCESSIT");
const u8 gText_TayaRibbon_Marine[] = _("MARINE");
const u8 gText_TayaRibbon_Land[] = _("LAND");
const u8 gText_TayaRibbon_Sky[] = _("SKY");
const u8 gText_TayaRibbon_Country[] = _("COUNTRY");
const u8 gText_TayaRibbon_National[] = _("NATIONAL");
const u8 gText_TayaRibbon_Earth[] = _("EARTH");
const u8 gText_TayaRibbon_World[] = _("WORLD");
const u8 gText_TayaRibbon_Blank[] = _("　　　　　");

const struct {
    const u8 * text;
    u16 monDataField;
} gTayaRibbonOptions[][3] = {
    {
        {gText_TayaRibbon_Champion, MON_DATA_CHAMPION_RIBBON},
        {gText_TayaRibbon_Cool, MON_DATA_COOL_RIBBON},
        {gText_TayaRibbon_Beauty, MON_DATA_BEAUTY_RIBBON}
    }, {
        {gText_TayaRibbon_Cute, MON_DATA_CUTE_RIBBON},
        {gText_TayaRibbon_Smart, MON_DATA_SMART_RIBBON},
        {gText_TayaRibbon_Tough, MON_DATA_TOUGH_RIBBON}
    }, {
        {gText_TayaRibbon_Winning, MON_DATA_WINNING_RIBBON},
        {gText_TayaRibbon_Victory, MON_DATA_VICTORY_RIBBON},
        {gText_TayaRibbon_Artist, MON_DATA_ARTIST_RIBBON}
    }, {
        {gText_TayaRibbon_Effort, MON_DATA_EFFORT_RIBBON},
        {gText_TayaRibbon_Marine, MON_DATA_MARINE_RIBBON},
        {gText_TayaRibbon_Land, MON_DATA_LAND_RIBBON}
    }, {
        {gText_TayaRibbon_Sky, MON_DATA_SKY_RIBBON},
        {gText_TayaRibbon_Country, MON_DATA_COUNTRY_RIBBON},
        {gText_TayaRibbon_National, MON_DATA_NATIONAL_RIBBON}
    }, {
        {gText_TayaRibbon_Earth, MON_DATA_EARTH_RIBBON},
        {gText_TayaRibbon_World, MON_DATA_WORLD_RIBBON},
        {gText_TayaRibbon_Blank, 0 /* sentinel */}
    }
};

const u8 gText_TayaRibbon_Select[] = _("Select Ribbon");

bool8 TayaDebugMenu_Trend(void)
{
    u8 trendLine[32];
    u8 wordBuffer[8];
    u16 i;
    struct DewfordTrend *trend;

    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 30, 11);
    trend = gSaveBlock1.dewfordTrends;

    for (i = 0; i < SAVED_TRENDS_COUNT; i++)
    {
        u8 * writePtr;

        trendLine[0] = trend->gainingTrendiness ? CHAR_0 + 1 : CHAR_0 + 0;
        CopyEasyChatWord(wordBuffer, trend->words[0]);
        writePtr = StringCopyPadded(trendLine + 1, wordBuffer, CHAR_SPACE, 7);
        CopyEasyChatWord(wordBuffer, trend->words[1]);
        writePtr = StringCopyPadded(writePtr, wordBuffer, CHAR_SPACE, 8);
        writePtr = ConvertIntToDecimalStringN(writePtr, trend->trendiness, STR_CONV_MODE_RIGHT_ALIGN, 3);
        *writePtr++ = CHAR_SPACE;
        writePtr = ConvertIntToDecimalStringN(writePtr, trend->maxTrendiness, STR_CONV_MODE_RIGHT_ALIGN, 3);
        *writePtr++ = CHAR_SPACE;
        ConvertIntToDecimalStringN(writePtr, trend->rand, STR_CONV_MODE_RIGHT_ALIGN, 5);
        Menu_PrintText(trendLine, 1, 2 * i + 1);
        trend++;
    }
    gMenuCallback = TayaDebugMenu_TrendWaitForClose;
    return FALSE;
}

bool8 TayaDebugMenu_TrendWaitForClose(void)
{
    if (JOY_NEW(A_BUTTON | B_BUTTON))
    {
        Menu_EraseScreen();
        CloseMenu();
        return TRUE;
    }

    return FALSE;
}

bool8 TayaDebugMenu_TrendR(void)
{
    u16 i;
    u16 j;

    for (i = 0; i < SAVED_TRENDS_COUNT; i++)
    {
        for (j = 0; j < (int)ARRAY_COUNT(gSaveBlock1.dewfordTrends[i].words); j++)
        {
            gSaveBlock1.dewfordTrends[i].words[j] = GetRandomEasyChatWordFromGroup(Random() % EC_NUM_GROUPS);
        }
    }
    Menu_EraseScreen();
    CloseMenu();
    return TRUE;
}

bool8 TayaDebugMenu_WaitForEasyChatFade(void)
{
    if (!UpdatePaletteFade())
    {
        ShowEasyChatScreen();
        return TRUE;
    }

    return FALSE;
}

bool8 TayaDebugMenu_HandleEasyChatInput(void)
{
    s8 input = Menu_ProcessInput();

    switch (input)
    {
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
        case MENU_NOTHING_CHOSEN:
            return FALSE;
        default:
            gSpecialVar_0x8004 = gTayaEasyChatOptions[input].screenType;
            switch (gSpecialVar_0x8004)
            {
                case EASY_CHAT_TYPE_INTERVIEW:
                case EASY_CHAT_TYPE_FAN_CLUB:
                case EASY_CHAT_TYPE_DUMMY_SHOW:
                case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
                case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
                    gSpecialVar_0x8005 = 0;
                    gSpecialVar_0x8006 = 0;
                default:
                    FadeScreen(FADE_TO_BLACK, 0);
                    gMenuCallback = TayaDebugMenu_WaitForEasyChatFade;
                    break;
            }
            return FALSE;
    }
}

bool8 TayaDebugMenu_SimpleText(void)
{
    Menu_DrawStdWindowFrame(0, 0, 12, 19);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gTayaEasyChatOptions), gTayaEasyChatOptions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gTayaEasyChatOptions), 0, 11);
    gMenuCallback = TayaDebugMenu_HandleEasyChatInput;
    return FALSE;
}

bool8 TayaDebugMenu_HandleOldManInput(void)
{
    s8 input = Menu_ProcessInput();

    switch (input)
    {
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
        default:
            if (input < 5)
            {
                DebugSetMauvilleOldMan(input);
                CloseMenu();
                return TRUE;
            }
            break;
        case MENU_NOTHING_CHOSEN:
            return FALSE;
    }

    if (input == 5)
    {
        ResetMauvilleOldManFlag();
    }
    else if (input == 6)
    {
        u16 i;

        for (i = 0; i < (int)ARRAY_COUNT(gTayaDebugBardTestWords); i++)
        {
            union OldMan *mauvilleMan = &gSaveBlock1.oldMan;
            mauvilleMan->bard.songLyrics[i] = gTayaDebugBardTestWords[i];
            mauvilleMan->bard.newSongLyrics[i] = gTayaDebugBardTestWords[i];
            gSaveBlock1.easyChatBattleStart[i] = gTayaDebugBardTestWords[i];
        }
    }
    else if (input == 7)
    {
        u16 i;

        for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
        {
            UnlockTrendySaying(i);
        }
    }
    CloseMenu();
    return TRUE;
}

bool8 TayaDebugMenu_OldMan(void)
{
    Menu_DrawStdWindowFrame(0, 0, 10, 17);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gTayaOldManOptions), gTayaOldManOptions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gTayaOldManOptions), GetCurrentMauvilleOldMan(), 9);
    gMenuCallback = TayaDebugMenu_HandleOldManInput;
    return FALSE;
}

bool8 TayaDebugMenu_LanettesPC(void)
{
    Menu_EraseScreen();
    ShowPokemonStorageSystemPC();
    return TRUE;
}

bool8 TayaDebugMenu_TownFlags(void)
{
    FlagSet(FLAG_VISITED_LITTLEROOT_TOWN);
    FlagSet(FLAG_VISITED_OLDALE_TOWN);
    FlagSet(FLAG_VISITED_DEWFORD_TOWN);
    FlagSet(FLAG_VISITED_LAVARIDGE_TOWN);
    FlagSet(FLAG_VISITED_FALLARBOR_TOWN);
    FlagSet(FLAG_VISITED_VERDANTURF_TOWN);
    FlagSet(FLAG_VISITED_PACIFIDLOG_TOWN);
    FlagSet(FLAG_VISITED_PETALBURG_CITY);
    FlagSet(FLAG_VISITED_SLATEPORT_CITY);
    FlagSet(FLAG_VISITED_MAUVILLE_CITY);
    FlagSet(FLAG_VISITED_RUSTBORO_CITY);
    FlagSet(FLAG_VISITED_FORTREE_CITY);
    FlagSet(FLAG_VISITED_LILYCOVE_CITY);
    FlagSet(FLAG_VISITED_MOSSDEEP_CITY);
    FlagSet(FLAG_VISITED_SOOTOPOLIS_CITY);
    FlagSet(FLAG_VISITED_EVER_GRANDE_CITY);
    FlagSet(FLAG_LANDMARK_BATTLE_TOWER);
    FlagSet(FLAG_LANDMARK_SOUTHERN_ISLAND);
    FlagSet(FLAG_LANDMARK_FIERY_PATH);
    FlagSet(FLAG_LANDMARK_POKEMON_LEAGUE);
    FlagSet(FLAG_LANDMARK_ISLAND_CAVE);
    FlagSet(FLAG_LANDMARK_DESERT_RUINS);
    FlagSet(FLAG_LANDMARK_FOSSIL_MANIACS_HOUSE);
    FlagSet(FLAG_LANDMARK_SCORCHED_SLAB);
    FlagSet(FLAG_LANDMARK_ANCIENT_TOMB);
    FlagSet(FLAG_LANDMARK_TUNNELERS_REST_HOUSE);
    FlagSet(FLAG_LANDMARK_HUNTERS_HOUSE);
    FlagSet(FLAG_LANDMARK_SEALED_CHAMBER);
    FlagSet(FLAG_LANDMARK_FLOWER_SHOP);
    FlagSet(FLAG_LANDMARK_MR_BRINEY_HOUSE);
    FlagSet(FLAG_LANDMARK_ABANDONED_SHIP);
    FlagSet(FLAG_LANDMARK_SEASHORE_HOUSE);
    FlagSet(FLAG_LANDMARK_NEW_MAUVILLE);
    FlagSet(FLAG_LANDMARK_OLD_LADY_REST_SHOP);
    FlagSet(FLAG_LANDMARK_TRICK_HOUSE);
    FlagSet(FLAG_LANDMARK_WINSTRATE_FAMILY);
    FlagSet(FLAG_LANDMARK_GLASS_WORKSHOP);
    FlagSet(FLAG_LANDMARK_LANETTES_HOUSE);
    FlagSet(FLAG_LANDMARK_POKEMON_DAYCARE);
    FlagSet(FLAG_LANDMARK_SEAFLOOR_CAVERN);
    FlagSet(FLAG_SYS_RIBBON_GET);
    CloseMenu();
    return TRUE;
}

bool8 TayaDebugMenu_AwardARibbon(void)
{
    BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
    SetMainCallback2(TayaDebugRibbon_Init);
    CloseMenu();
    return TRUE;
}

void TayaDebugMenu_PrintLotteryNumber(void)
{
    ConvertIntToDecimalStringN(eTayaLuckyNumber.charbuf, eTayaLuckyNumber.curLuckyId, STR_CONV_MODE_LEADING_ZEROS, 5);
    Menu_PrintText(eTayaLuckyNumber.charbuf, 1, 1);
    StringFill(eTayaLuckyNumber.charbuf, CHAR_SPACE, 5);
    eTayaLuckyNumber.charbuf[eTayaLuckyNumber.digit] = CHAR_UP_ARROW;
    Menu_PrintText(eTayaLuckyNumber.charbuf, 1, 3);
}

bool8 TayaDebugMenu_HandleLotteryNumberInput(void)
{
    bool8 shouldRedraw = TRUE;

    do
    {
        if (JOY_NEW(DPAD_LEFT) && eTayaLuckyNumber.digit != 0)
        {
            eTayaLuckyNumber.digit--;
            break;
        }
        if (JOY_NEW(DPAD_RIGHT) && eTayaLuckyNumber.digit < 4)
        {
            eTayaLuckyNumber.digit++;
            break;
        }
        if (JOY_REPEAT(DPAD_UP))
        {
            u8 digitIndex;

            eTayaLuckyNumber.tempLuckyId = eTayaLuckyNumber.curLuckyId;
            eTayaLuckyNumber.digitDeltaMagnitude = 10000;
            for (digitIndex = 0; digitIndex < eTayaLuckyNumber.digit; digitIndex++)
                eTayaLuckyNumber.digitDeltaMagnitude /= 10;
            eTayaLuckyNumber.tempLuckyId += eTayaLuckyNumber.digitDeltaMagnitude;
            if (eTayaLuckyNumber.tempLuckyId > USHRT_MAX)
                eTayaLuckyNumber.tempLuckyId = USHRT_MAX;
            if (eTayaLuckyNumber.curLuckyId != eTayaLuckyNumber.tempLuckyId)
            {
                eTayaLuckyNumber.curLuckyId = eTayaLuckyNumber.tempLuckyId;
                break;
            }
        }
        if (JOY_REPEAT(DPAD_DOWN))
        {
            u8 digitIndex;

            eTayaLuckyNumber.tempLuckyId = eTayaLuckyNumber.curLuckyId;
            eTayaLuckyNumber.digitDeltaMagnitude = 10000;
            for (digitIndex = 0; digitIndex < eTayaLuckyNumber.digit; digitIndex++)
                eTayaLuckyNumber.digitDeltaMagnitude /= 10;
            eTayaLuckyNumber.tempLuckyId -= eTayaLuckyNumber.digitDeltaMagnitude;
            if (eTayaLuckyNumber.tempLuckyId < 0)
                eTayaLuckyNumber.tempLuckyId = 0;
            if (eTayaLuckyNumber.curLuckyId != eTayaLuckyNumber.tempLuckyId)
            {
                eTayaLuckyNumber.curLuckyId = eTayaLuckyNumber.tempLuckyId;
                break;
            }
        }
        if (JOY_NEW(B_BUTTON))
        {
            CloseMenu();
            return TRUE;
        }
        if (JOY_NEW(A_BUTTON))
        {
            SetLotteryNumber16(eTayaLuckyNumber.curLuckyId);
            CloseMenu();
            return TRUE;
        }
        shouldRedraw = FALSE;
    } while (0);

    if (shouldRedraw)
        TayaDebugMenu_PrintLotteryNumber();
    return FALSE;
}

bool8 TayaDebugMenu_PKMNLottery(void)
{
    Menu_DrawStdWindowFrame(0, 0, 6, 5);
    RetrieveLotteryNumber();
    eTayaLuckyNumber.curLuckyId = gSpecialVar_Result;
    eTayaLuckyNumber.digit = 0;
    TayaDebugMenu_PrintLotteryNumber();
    gMenuCallback = TayaDebugMenu_HandleLotteryNumberInput;
    return FALSE;
}

bool8 TayaDebugMenu_MarkTrainersAsDefeated(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gRematchTable); i++)
        SetTrainerFlag(gRematchTable[i].trainerIds[0]);

    SetTrainerFlag(TRAINER_ROXANNE);
    SetTrainerFlag(TRAINER_BRAWLY);
    SetTrainerFlag(TRAINER_WATTSON);
    SetTrainerFlag(TRAINER_FLANNERY);
    SetTrainerFlag(TRAINER_NORMAN);
    SetTrainerFlag(TRAINER_WINONA);
    SetTrainerFlag(TRAINER_TATE_AND_LIZA);
    SetTrainerFlag(TRAINER_WALLACE);
    SetTrainerFlag(TRAINER_SIDNEY);
    SetTrainerFlag(TRAINER_PHOEBE);
    SetTrainerFlag(TRAINER_GLACIA);
    SetTrainerFlag(TRAINER_DRAKE);
    SetTrainerFlag(TRAINER_STEVEN);
    CloseMenu();
    return TRUE;
}

bool8 TayaDebugMenu_FillPokenavTestData(void)
{
    u16 i;
    u16 j;
    
    Menu_DisplayDialogueFrame();
    
    for (i = 0; i < TOTAL_BOXES_COUNT; i++)
    {
        StringCopy(gSharedMem, gText_TayaDebug_PleaseWait);
        gSharedMem[i + 1] = EOS;
        Menu_PrintText(gSharedMem, 2, 15);
        for (j = 0; j < IN_BOX_COUNT; j++)
        {
            struct BoxPokemon *boxPokemon;
            u32 randomValue = Random() + 1;
            u16 level = (Random() % MAX_LEVEL) + MIN_LEVEL;
            u16 species = (Random() % NATIONAL_DEX_COUNT) + 1;
            if (species >= SPECIES_OLD_UNOWN_B)
            {
                species += SPECIES_TREECKO - SPECIES_OLD_UNOWN_B;
                if (species >= NUM_SPECIES)
                    species = SPECIES_BULBASAUR;
            }
            boxPokemon = gPokemonStorage.boxes[i] + j;
            CreateBoxMon(boxPokemon, species, level, USE_RANDOM_IVS, FALSE, 0, OT_ID_PRESET, randomValue);

            randomValue = Random() & MAX_CONDITION;
            SetBoxMonData(boxPokemon, MON_DATA_COOL, &randomValue);

            randomValue = Random() & MAX_CONDITION;
            SetBoxMonData(boxPokemon, MON_DATA_BEAUTY, &randomValue);

            randomValue = Random() & MAX_CONDITION;
            SetBoxMonData(boxPokemon, MON_DATA_CUTE, &randomValue);

            randomValue = Random() & MAX_CONDITION;
            SetBoxMonData(boxPokemon, MON_DATA_SMART, &randomValue);

            randomValue = Random() & MAX_CONDITION;
            SetBoxMonData(boxPokemon, MON_DATA_TOUGH, &randomValue);

            randomValue = Random() & MAX_SHEEN;
            SetBoxMonData(boxPokemon, MON_DATA_SHEEN, &randomValue);

            randomValue = (Random() & 3) + 1;
            SetBoxMonData(boxPokemon, MON_DATA_COOL_RIBBON, &randomValue);

            randomValue = (Random() & 3) + 1;
            SetBoxMonData(boxPokemon, MON_DATA_BEAUTY_RIBBON, &randomValue);

            randomValue = (Random() & 3) + 1;
            SetBoxMonData(boxPokemon, MON_DATA_CUTE_RIBBON, &randomValue);

            randomValue = (Random() & 3) + 1;
            SetBoxMonData(boxPokemon, MON_DATA_TOUGH_RIBBON, &randomValue);

            randomValue = (Random() & 3) + 1;
            SetBoxMonData(boxPokemon, MON_DATA_SMART_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_CHAMPION_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_WINNING_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_VICTORY_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_ARTIST_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_EFFORT_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_MARINE_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_LAND_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_SKY_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_COUNTRY_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_NATIONAL_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_EARTH_RIBBON, &randomValue);

            randomValue = Random() & 1;
            SetBoxMonData(boxPokemon, MON_DATA_WORLD_RIBBON, &randomValue);
        }
    }
    TayaDebugMenu_TownFlags();
    TayaDebugMenu_MarkTrainersAsDefeated();
    CloseMenu();
    return TRUE;
}

bool8 TayaDebugMenu_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 previousPage;

    switch (input)
    {
        default:
            gMenuCallback = gTayaDebugMenuPages[sTayaTopMenuPage].menuActions[input].func.u8_void;
            return FALSE;
        case MENU_NOTHING_CHOSEN:
            previousPage = sTayaTopMenuPage;
            if (JOY_NEW(DPAD_LEFT))
            {
                sTayaTopMenuPage--;
                if (sTayaTopMenuPage < 0)
                    sTayaTopMenuPage = ((int)ARRAY_COUNT(gTayaDebugMenuPages) - 1);
            }

            if (JOY_NEW(DPAD_RIGHT))
            {
                sTayaTopMenuPage++;
                if ((u8)sTayaTopMenuPage > ((int)ARRAY_COUNT(gTayaDebugMenuPages) - 1))
                    sTayaTopMenuPage = 0;
            }
            if (previousPage != sTayaTopMenuPage)
            {
                Menu_EraseScreen();
                Menu_DrawStdWindowFrame(0, 0, 11, 19);
                PrintMenuActionTextsAtPos(1, 1, gTayaDebugMenuPages[sTayaTopMenuPage].nitems, gTayaDebugMenuPages[sTayaTopMenuPage].menuActions);
                InitMenu(0, 1, 1, gTayaDebugMenuPages[sTayaTopMenuPage].nitems, 0, 10);
            }
            return FALSE;
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
    }
}

bool8 InitTayaDebugWindow(void)
{
    sTayaTopMenuPage = 0;
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 11, 19);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gMenuActions_TayaDebug_Page1), gTayaDebugMenuPages[0].menuActions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMenuActions_TayaDebug_Page1), 0, 10);
    gMenuCallback = TayaDebugMenu_HandleInput;
    return FALSE;
}

bool8 TayaDebugMenu_WaitForFlyMapFade(void)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_OpenDebugRegionMap);
        return TRUE;
    }
    return FALSE;
}

bool8 TayaDebugMenu_OpenFlyMap(void)
{
    FadeScreen(FADE_TO_BLACK, 0);
    gMenuCallback = TayaDebugMenu_WaitForFlyMapFade;
    return FALSE;
}

void TayaDebugRibbon_VBlankCallback(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void TayaDebugRibbon_MainCallback(void)
{
    AnimateSprites();
    BuildOamBuffer();

    switch (eTayaRibbonEditor.inputMode)
    {
        case 0:
            eTayaRibbonEditor.redraw = FALSE;
            if (JOY_NEW(DPAD_UP))
            {
                if (eTayaRibbonEditor.cursorRow != 0)
                {
                    eTayaRibbonEditor.cursorRow--;
                    eTayaRibbonEditor.redraw = TRUE;
                }
            }
            if (JOY_NEW(DPAD_DOWN))
            {
                if (eTayaRibbonEditor.cursorColumn != ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues[0]) - 1))
                {
                    if (eTayaRibbonEditor.cursorRow < ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues) - 1))
                    {
                        eTayaRibbonEditor.cursorRow++;
                        eTayaRibbonEditor.redraw = TRUE;
                    }
                }
                else
                {
                    if (eTayaRibbonEditor.cursorRow < ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues) - 2))
                    {
                        eTayaRibbonEditor.cursorRow++;
                        eTayaRibbonEditor.redraw = TRUE;
                    }
                }
            }
            if (JOY_NEW(DPAD_LEFT))
            {
                if (eTayaRibbonEditor.cursorColumn != 0)
                {
                    eTayaRibbonEditor.cursorColumn--;
                    eTayaRibbonEditor.redraw = TRUE;
                }
            }
            if (JOY_NEW(DPAD_RIGHT))
            {
                if (eTayaRibbonEditor.cursorRow != ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues) - 1))
                {
                    if (eTayaRibbonEditor.cursorColumn < ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues[0]) - 1))
                    {
                        eTayaRibbonEditor.cursorColumn++;
                        eTayaRibbonEditor.redraw = TRUE;
                    }
                }
                else
                {
                    if (eTayaRibbonEditor.cursorColumn < ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues[0]) - 2))
                    {
                        eTayaRibbonEditor.cursorColumn++;
                        eTayaRibbonEditor.redraw = TRUE;
                    }
                }
            }
            if (eTayaRibbonEditor.redraw)
            {
                TayaDebugRibbon_PrintOptions();
            }
            else if (JOY_NEW(A_BUTTON))
            {
                u16 monDataField = gTayaRibbonOptions[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn].monDataField;
                if (monDataField >= MON_DATA_COOL_RIBBON && monDataField <= MON_DATA_TOUGH_RIBBON)
                    eTayaRibbonEditor.maxRibbonValue = 4;
                else
                    eTayaRibbonEditor.maxRibbonValue = 1;
                eTayaRibbonEditor.inputMode = 1;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
                SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
            }
            break;
        case 1:
            eTayaRibbonEditor.redraw = FALSE;
            if (JOY_NEW(DPAD_UP))
            {
                if (eTayaRibbonEditor.ribbonValues[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn] < eTayaRibbonEditor.maxRibbonValue)
                {
                    eTayaRibbonEditor.ribbonValues[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn]++;
                    eTayaRibbonEditor.redraw = TRUE;
                }
            }
            if (JOY_NEW(DPAD_DOWN))
            {
                if (eTayaRibbonEditor.ribbonValues[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn] != 0)
                {
                    eTayaRibbonEditor.ribbonValues[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn]--;
                    eTayaRibbonEditor.redraw = TRUE;
                }
            }
            if (eTayaRibbonEditor.redraw)
            {
                TayaDebugRibbon_PrintOptions();
            }
            else
            {
                if (JOY_NEW(B_BUTTON))
                {
                    eTayaRibbonEditor.ribbonValues[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn] = GetMonData(gPlayerParty, gTayaRibbonOptions[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn].monDataField);
                    TayaDebugRibbon_PrintOptions();
                    eTayaRibbonEditor.inputMode = 0;
                }
                if (JOY_NEW(A_BUTTON))
                {
                    if (gTayaRibbonOptions[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn].monDataField)
                        SetMonData(gPlayerParty, gTayaRibbonOptions[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn].monDataField, &eTayaRibbonEditor.ribbonValues[eTayaRibbonEditor.cursorRow][eTayaRibbonEditor.cursorColumn]);
                    eTayaRibbonEditor.inputMode = 0;
                }
            }
            break;
    }
}

void TayaDebugRibbon_Init(void)
{
    u8 i;
    u8 j;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    for (i = 0; i < (int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues); i++)
    {
        for (j = 0; j < (int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues[0]); j++)
        {
            u16 monDataField = gTayaRibbonOptions[i][j].monDataField;
            if (monDataField)
                eTayaRibbonEditor.ribbonValues[i][j] = GetMonData(gPlayerParty, monDataField);
            else
                eTayaRibbonEditor.ribbonValues[i][j] = 0;
        }
    }
    Text_LoadWindowTemplate(&gPokenavAndRegionMapWindowTemplate);
    InitMenuWindow(&gPokenavAndRegionMapWindowTemplate);
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 3);
    Menu_PrintText(gText_TayaRibbon_Select, 1, 1);
    Menu_DrawStdWindowFrame(0, 4, 29, 17);
    Menu_DrawStdWindowFrame(0, 18, 29, 21);
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON;
    eTayaRibbonEditor.cursorColumn = 0;
    eTayaRibbonEditor.cursorRow = 0;
    eTayaRibbonEditor.inputMode = 0;
    TayaDebugRibbon_PrintOptions();
    SetVBlankCallback(TayaDebugRibbon_VBlankCallback);
    SetMainCallback2(TayaDebugRibbon_MainCallback);
}

void TayaDebugRibbon_PrintOptions(void)
{
    u8 i;
    u8 j;

    for (i = 0; i < (int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues); i++)
    {
        u8 * buffer = eTayaRibbonEditor.rowTextBuffer;
        for (j = 0; j < (int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues[0]) && !(i == ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues) - 1) && j == ((int)ARRAY_COUNT(eTayaRibbonEditor.ribbonValues[0]) - 1)); j++)
        {
            if (eTayaRibbonEditor.cursorColumn == j && eTayaRibbonEditor.cursorRow == i)
                *buffer++ = CHAR_BLACK_TRIANGLE;
            else
            {
                *buffer++ = CHAR_SPACE;
                *buffer++ = CHAR_SPACE;
            }
            buffer = StringCopy(buffer, gTayaRibbonOptions[i][j].text);
            *buffer++ = CHAR_SPACE;
            buffer = ConvertIntToDecimalStringN(buffer, eTayaRibbonEditor.ribbonValues[i][j], STR_CONV_MODE_LEFT_ALIGN, 1);
            *buffer++ = CHAR_SPACE;
        }
        buffer[-1] = EOS;
        Menu_PrintText(eTayaRibbonEditor.rowTextBuffer, 1, i * 2 + 5);
    }
}

#endif // DEBUG
