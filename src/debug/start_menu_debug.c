#if DEBUG

#include "global.h"
#include "constants/battle_tower.h"
#include "constants/songs.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "battle.h"
#include "debug.h"
#include "link.h"
#include "main.h"
#include "menu.h"
#include "mystery_event_menu.h"
#include "overworld.h"
#include "reset_rtc_screen.h"
#include "rtc.h"
#include "save.h"
#include "sound.h"
#include "task.h"
#include "text.h"
#include "trade.h"
#include "start_menu.h"
#include "string_util.h"
#include "new_game.h"
#include "script.h"
#include "fieldmap.h"
#include "field_player_avatar.h"
#include "credits.h"
#include "event_data.h"
#include "berry.h"
#include "pokedex.h"
#include "mori_debug_menu.h"
#include "field_screen_effect.h"
#include "wild_encounter.h"
#include "battle_setup.h"
#include "safari_zone.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "party_menu.h"
#include "data.h"
#include "item.h"
#include "pokeblock.h"
#include "ewram.h"
#include "agb_flash.h"
#include "gba/flash_internal.h"
#include "gba/m4a_internal.h"
#include "berry_blender.h"


#if (ENGLISH && REVISION == 0)
u8 gDebugTextModeDisplayEnabled;
u8 gDebugTextModeDisplaySuspended;
#else
u32 gDebugForceFlashError;
#endif

void Task_DebugMenuTestMenuInput(u8);
void DebugMenu_DisplayBuildDate(u8 x, u8 y);
void DebugMenu_DisplayContinuousDate(u8 x, u8 y);
u8 DebugMenu_InitMainMenu(void);
u8 DebugMenu_HandleMainMenuInput(void);
void DebugMenu_DrawMainMenuPage(void);
void DebugMenu_DrawMapId(void);
void DebugMenu_DrawPlayerCoords(void);
u8 DebugMenu_ProcessActionMenuInput(const struct MenuAction *menuActions);
void DebugMenu_DrawActionMenu(const struct MenuAction *menuAction, u8 width, u8 itemCount);
u8 DebugMenu_OpenFieldMoveMenu(void);
bool8 DebugMenu_CloseMessageOnA(void);
void DebugMenu_OpenItemGrantMenu(void);
void Task_DebugMenuInitItemGrant(u8 taskId);
void Task_DebugMenuSelectItem(u8 taskId);
void Task_DebugMenuSelectItemQuantity(u8 taskId);
void Task_DebugMenuCloseItemGrant(u8 taskId);
void Task_DebugMenuSelectBattleTowerLevel(u8 taskId);
void Task_DebugMenuEditBattleTowerStage(u8 taskId);
void Task_DebugMenuCloseBattleTowerStageEditor(u8 taskId);
bool8 DebugMenu_PromptFlashWrite(void);
bool8 DebugMenu_HandleFlashWritePrompt(void);
bool8 DebugMenu_WriteSharedMemToFlash(void);
bool8 DebugMenu_ReadFlashToSharedMem(void);
bool8 DebugMenu_ShowFlashOperationResult(void);
bool8 DebugMenu_CloseFlashOperationResult(void);
bool8 DebugMenu_HandleFlashTestMenuInput(void);
bool32 DebugMenu_ProgramFlashSectorsWithSoundVSyncOff(u8 firstSector, u8 * source, u32 size);
void DebugMenu_ReadFlashSector(u8 sector, u8 * dest, u32 size);
void Task_DebugMenuEditPlayTime(u8 taskId);
void Task_DebugMenuClosePlayTimeEditor(u8 taskId);

u8 DebugMenu_Exit(void);
u8 DebugMenu_OpenWatanabe(void);
u8 DebugMenu_OpenSogabe(void);
u8 DebugMenu_OpenTamada(void);
u8 DebugMenu_OpenKagaya(void);
u8 DebugMenu_OpenMatsuda(void);
u8 DebugMenu_OpenNohara(void);
u8 DebugMenu_OpenNakamura(void);
u8 DebugMenu_Teleport(void);
u8 DebugMenu_EditPKMN(void);
u8 DebugMenu_SwitchBG(void);
u8 DebugMenu_OpenMori(void);
u8 DebugMenu_OpenTomomichi(void);
u8 DebugMenu_OpenAoki(void);
u8 DebugMenu_OpenTaya(void);
u8 DebugMenu_ToggleClearFlag(void);
u8 DebugMenu_ControlEncounter(void);
u8 DebugMenu_OpenPlayTimeEditor(void);
u8 DebugMenu_MakeItems(void);
u8 TayaDebugMenu_OpenFlyMap(void);
u8 DebugMenu_ViewPortraits(void);
u8 DebugMenu_TimeRecords(void);
u8 DebugMenu_SetTime(void);
u8 DebugMenu_NationalDex(void);
u8 DebugMenu_CreatePKMN(void);
u8 DebugMenu_ViewPokemonGraphics(void);
u8 DebugMenu_BattleForDebug(void);
u8 DebugMenu_AllBadges(void);
u8 DebugMenu_ToggleNationalDex(void);
u8 DebugMenu_SetRamBerry(void);
u8 DebugMenu_UseHM(void);
u8 DebugMenu_OpenIwasawa(void);
u8 DebugMenu_ToggleBGM(void);
u8 DebugMenu_OpenSizeComparison(void);
u8 DebugMenu_Safari(void);
u8 DebugMenu_RematchTrainers(void);
u8 DebugMenu_OpenMirageIslandRandomNumberEditor(void);
u8 DebugMenu_HallOfFame(void);
u8 DebugMenu_OpenMysteryEvent(void);
u8 DebugMenu_OpenGameStatMenu(void);
u8 DebugMenu_OpenWeatherEvents(void);
u8 DebugMenu_CellInfo(void);
u8 DebugMenu_OpenPokeblockCaseTest(void);
u8 DebugMenu_EffortValues(void);
u8 DebugMenu_HoennDex(void);
u8 DebugMenu_OpenSeeTrainers(void);
u8 DebugMenu_OpenBerryInfo(void);
u8 DebugMenu_BattleTowerStages(void);
u8 DebugMenu_EndSequenceDemo(void);
u8 DebugMenu_RandomNumberTest(void);
u8 DebugMenu_MeTooBackupMan(void);
u8 DebugMenu_OpenMurakawa(void);
#if !(ENGLISH && REVISION == 0)
u8 DebugMenu_OpenKiwa(void);
#endif
u8 DebugMenu_TestMenuHeaderNoOp(void);
u8 DebugMenu_OpenDisabledTest2(void);
u8 DebugMenu_BgTestNoOp(void);
u8 DebugMenu_OpenBattlePartyEditor(void);
u8 DebugMenu_OpenBerryBlender(void);
u8 DebugMenu_OpenLinkTest(void);
u8 DebugMenu_OpenSoundTest(void);
u8 DebugMenu_OpenFieldStartNameMenu(void);
u8 DebugMenu_ContinueSavedGame(void);
u8 DebugMenu_ClearSaveData(void);
u8 DebugMenu_OpenMysteryEventMenu(void);
u8 DebugMenu_StartInGameTradeDemo(void);
u8 DebugMenu_OpenMysteryEventDebugMenu(void);
u8 DebugMenu_OpenResetRtcScreen(void);
u8 DebugMenu_OpenRtcReset(void);
u8 DebugMenu_OpenSaveConverter(void);
void DebugMenu_ShowFieldStartNameMenu(void);

const u8 gDebugText_Watanabe[] = _("·WATANABE");
const u8 gDebugText_Sogabe[] = _("SOGABE");
const u8 gDebugText_Tamada[] = _("·TAMADA");
const u8 gDebugText_Kagaya[] = _("KAGAYA");
const u8 gDebugText_Matsuda[] = _("MATUDA");
const u8 gDebugText_Nohara[] = _("NOHARA");
const u8 gDebugText_Nakamura[] = _("NAKAMURA");
const u8 gDebugText_Exit[] = _("EXIT");
const u8 gDebugText_Teleport[] = _("Teleport");
const u8 gDebugText_SwitchBg[] = _("Switch BG");
const u8 gDebugText_EditPokemon[] = _("Edit your {PKMN}");
const u8 gDebugText_Mori[] = _("MORI");
const u8 gDebugText_Tomomichi[] = _("TOMOMITI");
const u8 gDebugText_Aoki[] = _("·AOKI");
const u8 gDebugText_Taya[] = _("TAYA");
const u8 gDebugText_ControlEncounter[] = _("Control Encounter");
const u8 gDebugText_PlayTime[] = _("PTIME");
const u8 gDebugText_MakeItems[] = _("Make items");
const u8 gDebugText_Transport[] = _("Transport");
const u8 gDebugText_ViewPortraits[] = _("See portraits");
const u8 gDebugText_TimeRecords[] = _("Time records");
const u8 gDebugText_SetTime[] = _("Set time");
const u8 gDebugText_NationalDex[] = _("National {POKE}Dex");
const u8 gDebugText_HoennDex[] = _("Hoenn {POKE}Dex");
const u8 gDebugText_CreatePokemon[] = _("Create {PKMN}");
const u8 gDebugText_ViewPokemonGraphics[] = _("See {PKMN} graphics");
const u8 gDebugText_SeeTrainers[] = _("See trainers");
const u8 gDebugText_BattleForDebug[] = _("Battle for debug");
const u8 gDebugText_AllBadges[] = _("Full set of badges");
const u8 gDebugText_HoennNationalDex[] = _("Hoenn National Dex");
const u8 gDebugText_SetRamBerry[] = _("Set Ram berry");
const u8 gDebugText_UseHm[] = _("Use HM");
const u8 gDebugText_Iwasawa[] = _("IWASAWA");
const u8 gDebugText_ToggleBgm[] = _("BGM ON/OFF");
const u8 gDebugText_SizeComparison[] = _("Size comparison");
const u8 gDebugText_ToggleClearFlag[] = _("Clear flag ON/OFF");
const u8 gDebugText_Safari[] = _("Safari");
const u8 gDebugText_TrainerRematches[] = _("Rematch trainers");
const u8 gDebugText_MirageIslandRandom[] = _("Mirage island RND");
const u8 gDebugText_HallOfFame[] = _("Hall of fame");
const u8 gDebugText_MysteryEvent[] = _("Mystery event");
const u8 gDebugText_LegendsRecords[] = _("Legends records");
const u8 gDebugText_WeatherEvents[] = _("Weather events");
const u8 gDebugText_OpenCellInfo[] = _("Cell info.");
#if ITALIAN
const u8 gDebugText_CheckPokeblock[] = _("Check {POKE}{MELLA}");
#else
const u8 gDebugText_CheckPokeblock[] = _("Check {POKEBLOCK}");
#endif
const u8 gDebugText_EffortValues[] = _("Effort values");
const u8 gDebugText_BerryInfo[] = _("Berrie Info");
const u8 gDebugText_BattleTowerStages[] = _("Battle Tower stages");
const u8 gDebugText_EndSequenceDemo[] = _("End sequence demo");
const u8 gDebugText_RandomNumberTest[] = _("Random number test");
const u8 gDebugText_MeTooBackupMan[] = _("Me-too BackupMan");
const u8 gDebugText_Murakawa[] = _("MURAKAWA");
#if !(ENGLISH && REVISION == 0)
const u8 gDebugText_KiwaFont[] = _("KINA(FONT)");
#endif

enum
{
    DEBUG_MENU_ACTION_EXIT,
    DEBUG_MENU_ACTION_WATANABE,
    DEBUG_MENU_ACTION_SOGABE,
    DEBUG_MENU_ACTION_TAMADA,
    DEBUG_MENU_ACTION_KAGAYA,
    DEBUG_MENU_ACTION_MATSUDA,
    DEBUG_MENU_ACTION_NOHARA,
    DEBUG_MENU_ACTION_NAKAMURA,
    DEBUG_MENU_ACTION_TELEPORT,
    DEBUG_MENU_ACTION_EDIT_POKEMON,
    DEBUG_MENU_ACTION_SWITCH_BG,
    DEBUG_MENU_ACTION_MORI,
    DEBUG_MENU_ACTION_TOMOMICHI,
    DEBUG_MENU_ACTION_AOKI,
    DEBUG_MENU_ACTION_TAYA,
    DEBUG_MENU_ACTION_TOGGLE_CLEAR_FLAG,
    DEBUG_MENU_ACTION_CONTROL_ENCOUNTER,
    DEBUG_MENU_ACTION_PLAY_TIME,
    DEBUG_MENU_ACTION_MAKE_ITEMS,
    DEBUG_MENU_ACTION_TRANSPORT,
    DEBUG_MENU_ACTION_VIEW_PORTRAITS,
    DEBUG_MENU_ACTION_TIME_RECORDS,
    DEBUG_MENU_ACTION_SET_TIME,
    DEBUG_MENU_ACTION_NATIONAL_DEX,
    DEBUG_MENU_ACTION_CREATE_POKEMON,
    DEBUG_MENU_ACTION_VIEW_POKEMON_GRAPHICS,
    DEBUG_MENU_ACTION_BATTLE_FOR_DEBUG,
    DEBUG_MENU_ACTION_ALL_BADGES,
    DEBUG_MENU_ACTION_HOENN_NATIONAL_DEX,
    DEBUG_MENU_ACTION_SET_RAM_BERRY,
    DEBUG_MENU_ACTION_USE_HM,
    DEBUG_MENU_ACTION_IWASAWA,
    DEBUG_MENU_ACTION_TOGGLE_BGM,
    DEBUG_MENU_ACTION_SIZE_COMPARISON,
    DEBUG_MENU_ACTION_SAFARI,
    DEBUG_MENU_ACTION_TRAINER_REMATCHES,
    DEBUG_MENU_ACTION_MIRAGE_ISLAND_RANDOM,
    DEBUG_MENU_ACTION_HALL_OF_FAME,
    DEBUG_MENU_ACTION_MYSTERY_EVENT,
    DEBUG_MENU_ACTION_LEGENDS_RECORDS,
    DEBUG_MENU_ACTION_WEATHER_EVENTS,
    DEBUG_MENU_ACTION_OPEN_CELL_INFO,
    DEBUG_MENU_ACTION_CHECK_POKEBLOCK,
    DEBUG_MENU_ACTION_EFFORT_VALUES,
    DEBUG_MENU_ACTION_HOENN_DEX,
    DEBUG_MENU_ACTION_SEE_TRAINERS,
    DEBUG_MENU_ACTION_BERRY_INFO,
    DEBUG_MENU_ACTION_BATTLE_TOWER_STAGES,
    DEBUG_MENU_ACTION_END_SEQUENCE_DEMO,
    DEBUG_MENU_ACTION_RANDOM_NUMBER_TEST,
    DEBUG_MENU_ACTION_ME_TOO_BACKUP_MAN,
    DEBUG_MENU_ACTION_MURAKAWA,
#if !(ENGLISH && REVISION == 0)
    DEBUG_MENU_ACTION_KIWA_FONT,
#endif
};

const struct MenuAction gDebugMenuActions[] =
{
    [DEBUG_MENU_ACTION_EXIT]                  = { gDebugText_Exit, {.u8_void = DebugMenu_Exit}},
    [DEBUG_MENU_ACTION_WATANABE]              = { gDebugText_Watanabe, {.u8_void = DebugMenu_OpenWatanabe}},
    [DEBUG_MENU_ACTION_SOGABE]                = { gDebugText_Sogabe, {.u8_void = DebugMenu_OpenSogabe}},
    [DEBUG_MENU_ACTION_TAMADA]                = { gDebugText_Tamada, {.u8_void = DebugMenu_OpenTamada}},
    [DEBUG_MENU_ACTION_KAGAYA]                = { gDebugText_Kagaya, {.u8_void = DebugMenu_OpenKagaya}},
    [DEBUG_MENU_ACTION_MATSUDA]               = { gDebugText_Matsuda, {.u8_void = DebugMenu_OpenMatsuda}},
    [DEBUG_MENU_ACTION_NOHARA]                = { gDebugText_Nohara, {.u8_void = DebugMenu_OpenNohara}},
    [DEBUG_MENU_ACTION_NAKAMURA]              = { gDebugText_Nakamura, {.u8_void = DebugMenu_OpenNakamura}},
    [DEBUG_MENU_ACTION_TELEPORT]              = { gDebugText_Teleport, {.u8_void = DebugMenu_Teleport}},
    [DEBUG_MENU_ACTION_EDIT_POKEMON]          = { gDebugText_EditPokemon, {.u8_void = DebugMenu_EditPKMN}},
    [DEBUG_MENU_ACTION_SWITCH_BG]             = { gDebugText_SwitchBg, {.u8_void = DebugMenu_SwitchBG}},
    [DEBUG_MENU_ACTION_MORI]                  = { gDebugText_Mori, {.u8_void = DebugMenu_OpenMori}},
    [DEBUG_MENU_ACTION_TOMOMICHI]             = { gDebugText_Tomomichi, {.u8_void = DebugMenu_OpenTomomichi}},
    [DEBUG_MENU_ACTION_AOKI]                  = { gDebugText_Aoki, {.u8_void = DebugMenu_OpenAoki}},
    [DEBUG_MENU_ACTION_TAYA]                  = { gDebugText_Taya, {.u8_void = DebugMenu_OpenTaya}},
    [DEBUG_MENU_ACTION_TOGGLE_CLEAR_FLAG]     = { gDebugText_ToggleClearFlag, {.u8_void = DebugMenu_ToggleClearFlag}},
    [DEBUG_MENU_ACTION_CONTROL_ENCOUNTER]     = { gDebugText_ControlEncounter, {.u8_void = DebugMenu_ControlEncounter}},
    [DEBUG_MENU_ACTION_PLAY_TIME]             = { gDebugText_PlayTime, {.u8_void = DebugMenu_OpenPlayTimeEditor}},
    [DEBUG_MENU_ACTION_MAKE_ITEMS]            = { gDebugText_MakeItems, {.u8_void = DebugMenu_MakeItems}},
    [DEBUG_MENU_ACTION_TRANSPORT]             = { gDebugText_Transport, {.u8_void = TayaDebugMenu_OpenFlyMap}},
    [DEBUG_MENU_ACTION_VIEW_PORTRAITS]        = { gDebugText_ViewPortraits, {.u8_void = DebugMenu_ViewPortraits}},
    [DEBUG_MENU_ACTION_TIME_RECORDS]          = { gDebugText_TimeRecords, {.u8_void = DebugMenu_TimeRecords}},
    [DEBUG_MENU_ACTION_SET_TIME]              = { gDebugText_SetTime, {.u8_void = DebugMenu_SetTime}},
    [DEBUG_MENU_ACTION_NATIONAL_DEX]          = { gDebugText_NationalDex, {.u8_void = DebugMenu_NationalDex}},
    [DEBUG_MENU_ACTION_CREATE_POKEMON]        = { gDebugText_CreatePokemon, {.u8_void = DebugMenu_CreatePKMN}},
    [DEBUG_MENU_ACTION_VIEW_POKEMON_GRAPHICS] = { gDebugText_ViewPokemonGraphics, {.u8_void = DebugMenu_ViewPokemonGraphics}},
    [DEBUG_MENU_ACTION_BATTLE_FOR_DEBUG]      = { gDebugText_BattleForDebug, {.u8_void = DebugMenu_BattleForDebug}},
    [DEBUG_MENU_ACTION_ALL_BADGES]            = { gDebugText_AllBadges, {.u8_void = DebugMenu_AllBadges}},
    [DEBUG_MENU_ACTION_HOENN_NATIONAL_DEX]    = { gDebugText_HoennNationalDex, {.u8_void = DebugMenu_ToggleNationalDex}},
    [DEBUG_MENU_ACTION_SET_RAM_BERRY]         = { gDebugText_SetRamBerry, {.u8_void = DebugMenu_SetRamBerry}},
    [DEBUG_MENU_ACTION_USE_HM]                = { gDebugText_UseHm, {.u8_void = DebugMenu_UseHM}},
    [DEBUG_MENU_ACTION_IWASAWA]               = { gDebugText_Iwasawa, {.u8_void = DebugMenu_OpenIwasawa}},
    [DEBUG_MENU_ACTION_TOGGLE_BGM]            = { gDebugText_ToggleBgm, {.u8_void = DebugMenu_ToggleBGM}},
    [DEBUG_MENU_ACTION_SIZE_COMPARISON]       = { gDebugText_SizeComparison, {.u8_void = DebugMenu_OpenSizeComparison}},
    [DEBUG_MENU_ACTION_SAFARI]                = { gDebugText_Safari, {.u8_void = DebugMenu_Safari}},
    [DEBUG_MENU_ACTION_TRAINER_REMATCHES]     = { gDebugText_TrainerRematches, {.u8_void = DebugMenu_RematchTrainers}},
    [DEBUG_MENU_ACTION_MIRAGE_ISLAND_RANDOM]  = { gDebugText_MirageIslandRandom, {.u8_void = DebugMenu_OpenMirageIslandRandomNumberEditor}},
    [DEBUG_MENU_ACTION_HALL_OF_FAME]          = { gDebugText_HallOfFame, {.u8_void = DebugMenu_HallOfFame}},
    [DEBUG_MENU_ACTION_MYSTERY_EVENT]         = { gDebugText_MysteryEvent, {.u8_void = DebugMenu_OpenMysteryEvent}},
    [DEBUG_MENU_ACTION_LEGENDS_RECORDS]       = { gDebugText_LegendsRecords, {.u8_void = DebugMenu_OpenGameStatMenu}},
    [DEBUG_MENU_ACTION_WEATHER_EVENTS]        = { gDebugText_WeatherEvents, {.u8_void = DebugMenu_OpenWeatherEvents}},
    [DEBUG_MENU_ACTION_OPEN_CELL_INFO]        = { gDebugText_OpenCellInfo, {.u8_void = DebugMenu_CellInfo}},
    [DEBUG_MENU_ACTION_CHECK_POKEBLOCK]       = { gDebugText_CheckPokeblock, {.u8_void = DebugMenu_OpenPokeblockCaseTest}},
    [DEBUG_MENU_ACTION_EFFORT_VALUES]         = { gDebugText_EffortValues, {.u8_void = DebugMenu_EffortValues}},
    [DEBUG_MENU_ACTION_HOENN_DEX]             = { gDebugText_HoennDex, {.u8_void = DebugMenu_HoennDex}},
    [DEBUG_MENU_ACTION_SEE_TRAINERS]          = { gDebugText_SeeTrainers, {.u8_void = DebugMenu_OpenSeeTrainers}},
    [DEBUG_MENU_ACTION_BERRY_INFO]            = { gDebugText_BerryInfo, {.u8_void = DebugMenu_OpenBerryInfo}},
    [DEBUG_MENU_ACTION_BATTLE_TOWER_STAGES]   = { gDebugText_BattleTowerStages, {.u8_void = DebugMenu_BattleTowerStages}},
    [DEBUG_MENU_ACTION_END_SEQUENCE_DEMO]     = { gDebugText_EndSequenceDemo, {.u8_void = DebugMenu_EndSequenceDemo}},
    [DEBUG_MENU_ACTION_RANDOM_NUMBER_TEST]    = { gDebugText_RandomNumberTest, {.u8_void = DebugMenu_RandomNumberTest}},
    [DEBUG_MENU_ACTION_ME_TOO_BACKUP_MAN]     = { gDebugText_MeTooBackupMan, {.u8_void = DebugMenu_MeTooBackupMan}},
    [DEBUG_MENU_ACTION_MURAKAWA]              = { gDebugText_Murakawa, {.u8_void = DebugMenu_OpenMurakawa}},
#if !(ENGLISH && REVISION == 0)
    [DEBUG_MENU_ACTION_KIWA_FONT]             = { gDebugText_KiwaFont, {.u8_void = DebugMenu_OpenKiwa}},
#endif
};

#define DEBUG_MENU_PAGE_SIZE 8

const u8 gDebugMenuPageActionOrders[] =
{
    DEBUG_MENU_ACTION_WATANABE,
    DEBUG_MENU_ACTION_SOGABE,
    DEBUG_MENU_ACTION_TAMADA,
    DEBUG_MENU_ACTION_KAGAYA,
    DEBUG_MENU_ACTION_MATSUDA,
    DEBUG_MENU_ACTION_NOHARA,
    DEBUG_MENU_ACTION_NAKAMURA,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_MORI,
    DEBUG_MENU_ACTION_TOMOMICHI,
    DEBUG_MENU_ACTION_AOKI,
    DEBUG_MENU_ACTION_TAYA,
    DEBUG_MENU_ACTION_IWASAWA,
    DEBUG_MENU_ACTION_MAKE_ITEMS,
    DEBUG_MENU_ACTION_TRANSPORT,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_TELEPORT,
    DEBUG_MENU_ACTION_EDIT_POKEMON,
    DEBUG_MENU_ACTION_SWITCH_BG,
    DEBUG_MENU_ACTION_USE_HM,
    DEBUG_MENU_ACTION_CONTROL_ENCOUNTER,
    DEBUG_MENU_ACTION_MIRAGE_ISLAND_RANDOM,
    DEBUG_MENU_ACTION_TOGGLE_CLEAR_FLAG,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_TIME_RECORDS,
    DEBUG_MENU_ACTION_SET_TIME,
    DEBUG_MENU_ACTION_NATIONAL_DEX,
    DEBUG_MENU_ACTION_CREATE_POKEMON,
    DEBUG_MENU_ACTION_VIEW_POKEMON_GRAPHICS,
    DEBUG_MENU_ACTION_BATTLE_FOR_DEBUG,
    DEBUG_MENU_ACTION_ALL_BADGES,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_HOENN_NATIONAL_DEX,
    DEBUG_MENU_ACTION_SET_RAM_BERRY,
    DEBUG_MENU_ACTION_VIEW_PORTRAITS,
    DEBUG_MENU_ACTION_TOGGLE_BGM,
    DEBUG_MENU_ACTION_SIZE_COMPARISON,
    DEBUG_MENU_ACTION_SAFARI,
    DEBUG_MENU_ACTION_TRAINER_REMATCHES,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_HALL_OF_FAME,
    DEBUG_MENU_ACTION_MYSTERY_EVENT,
    DEBUG_MENU_ACTION_LEGENDS_RECORDS,
    DEBUG_MENU_ACTION_WEATHER_EVENTS,
    DEBUG_MENU_ACTION_OPEN_CELL_INFO,
    DEBUG_MENU_ACTION_CHECK_POKEBLOCK,
    DEBUG_MENU_ACTION_EFFORT_VALUES,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_HOENN_DEX,
    DEBUG_MENU_ACTION_SEE_TRAINERS,
    DEBUG_MENU_ACTION_BERRY_INFO,
    DEBUG_MENU_ACTION_BATTLE_TOWER_STAGES,
    DEBUG_MENU_ACTION_END_SEQUENCE_DEMO,
    DEBUG_MENU_ACTION_RANDOM_NUMBER_TEST,
    DEBUG_MENU_ACTION_ME_TOO_BACKUP_MAN,
    DEBUG_MENU_ACTION_EXIT,

    DEBUG_MENU_ACTION_PLAY_TIME,
    DEBUG_MENU_ACTION_MURAKAWA,
#if (ENGLISH && REVISION == 0)
    DEBUG_MENU_ACTION_EXIT,
#else
    DEBUG_MENU_ACTION_KIWA_FONT,
#endif
    DEBUG_MENU_ACTION_EXIT,
    DEBUG_MENU_ACTION_EXIT,
    DEBUG_MENU_ACTION_EXIT,
    DEBUG_MENU_ACTION_EXIT,
    DEBUG_MENU_ACTION_EXIT,
};

#if ENGLISH
const u8 gDebugCreatedString[] = _("Created");
const u8 gDebugContinuousString[] = _("Continuous play\n"
                                      "available from");
#else
const u8 gDebugRomString[] = _("Debugging Version");
#endif
const u8 gDebugVersionString[] = _("{VERSION} Version");
const u8 gDebugRTCString[] = _("Normal RTC compatible");

const u8 gTestMenu_TestMenuHeaderText[] = DTR("か　の　じっけん", "TEST MENU"); // 科の実験 (Test section)
const u8 gTestMenu_Test2Text[] = DTR("じっけん2", "Test2");
const u8 gTestMenu_BGTestText[] = DTR("BGじっけん", "BG Test");
const u8 gTestMenu_BattleText[] = _("Battle");
const u8 gTestMenu_LinkTestText[] = DTR("つうしん　じっけん", "LINK Test");
const u8 gTestMenu_LinkTest2Text[] = _("LINK Test2");
const u8 gTestMenu_FieldStartText[] = DTR("フィールド　はじめる", "New game"); // "Field start"
const u8 gTestMenu_FieldContinueText[] = DTR("フィールド　つづき", "Continue game"); // "Field continue"
const u8 gTestMenu_SoundTestText[] = _("Sound test");
#if ITALIAN
const u8 gTestMenu_PokeblockTestText[] = _("{POKE}{MELLA} test");
#else
const u8 gTestMenu_PokeblockTestText[] = _("{POKEBLOCK} test");
#endif
const u8 gTestMenu_CrashBackupDataText[] = _("Crash backup data");
const u8 gTestMenu_eCardTestText[] = _("e-Card test");
const u8 gTestMenu_TradeDemoText[] = DTR("こうかんデモ　　　", "Trade demo");
const u8 gTestMenu_TimeInGameText[] = _("Time in game");
const u8 gTestMenu_FestaModeText[] = DTR("フェスタ　モード", "Festa mode");
const u8 gTestMenu_MimicECardText[] = _("Mimic e-Card");
const u8 gTestMenu_RTCResetText[] = _("RTC reset");
const u8 gTestMenu_ConverterText[] = _("Converter");

enum
{
    TEST_MENU_ACTION_HEADER,
    TEST_MENU_ACTION_TEST2,
    TEST_MENU_ACTION_BG_TEST,
    TEST_MENU_ACTION_BATTLE,
    TEST_MENU_ACTION_POKEBLOCK_TEST,
    TEST_MENU_ACTION_LINK_TEST2,
    TEST_MENU_ACTION_SOUND_TEST,
    TEST_MENU_ACTION_FIELD_START,
    TEST_MENU_ACTION_FIELD_CONTINUE,
    TEST_MENU_ACTION_CRASH_BACKUP_DATA,
    TEST_MENU_ACTION_ECARD_TEST,
    TEST_MENU_ACTION_TRADE_DEMO,
    TEST_MENU_ACTION_MIMIC_ECARD,
    TEST_MENU_ACTION_TIME_IN_GAME,
    TEST_MENU_ACTION_RTC_RESET,
    TEST_MENU_ACTION_CONVERTER,
    TEST_MENU_ACTION_END = 0xFF,
};

const struct MenuAction gDebugTestMenuActions[] =
{
    [TEST_MENU_ACTION_HEADER]            = { gTestMenu_TestMenuHeaderText,  {.u8_void = DebugMenu_TestMenuHeaderNoOp}}, // Disabled
    [TEST_MENU_ACTION_TEST2]             = { gTestMenu_Test2Text,           {.u8_void = DebugMenu_OpenDisabledTest2}}, // Disabled
    [TEST_MENU_ACTION_BG_TEST]            = { gTestMenu_BGTestText,          {.u8_void = DebugMenu_BgTestNoOp}}, // Disabled
    [TEST_MENU_ACTION_BATTLE]            = { gTestMenu_BattleText,          {.u8_void = DebugMenu_OpenBattlePartyEditor}},
    [TEST_MENU_ACTION_POKEBLOCK_TEST]    = { gTestMenu_PokeblockTestText,   {.u8_void = DebugMenu_OpenBerryBlender}},
    [TEST_MENU_ACTION_LINK_TEST2]        = { gTestMenu_LinkTest2Text,       {.u8_void = DebugMenu_OpenLinkTest}},
    [TEST_MENU_ACTION_SOUND_TEST]        = { gTestMenu_SoundTestText,       {.u8_void = DebugMenu_OpenSoundTest}},
    [TEST_MENU_ACTION_FIELD_START]       = { gTestMenu_FieldStartText,      {.u8_void = DebugMenu_OpenFieldStartNameMenu}}, // Disabled - starts new game w/o intro with preset name
    [TEST_MENU_ACTION_FIELD_CONTINUE]    = { gTestMenu_FieldContinueText,   {.u8_void = DebugMenu_ContinueSavedGame}}, // Disabled - continues game
    [TEST_MENU_ACTION_CRASH_BACKUP_DATA] = { gTestMenu_CrashBackupDataText, {.u8_void = DebugMenu_ClearSaveData}},
    [TEST_MENU_ACTION_ECARD_TEST]        = { gTestMenu_eCardTestText,       {.u8_void = DebugMenu_OpenMysteryEventMenu}},
    [TEST_MENU_ACTION_TRADE_DEMO]        = { gTestMenu_TradeDemoText,       {.u8_void = DebugMenu_StartInGameTradeDemo}}, // Disabled - starts a trade then crashes
    [TEST_MENU_ACTION_MIMIC_ECARD]       = { gTestMenu_MimicECardText,      {.u8_void = DebugMenu_OpenMysteryEventDebugMenu}},
    [TEST_MENU_ACTION_TIME_IN_GAME]      = { gTestMenu_TimeInGameText,      {.u8_void = DebugMenu_OpenResetRtcScreen}},
    [TEST_MENU_ACTION_RTC_RESET]          = { gTestMenu_RTCResetText,        {.u8_void = DebugMenu_OpenRtcReset}},
    [TEST_MENU_ACTION_CONVERTER]         = { gTestMenu_ConverterText,       {.u8_void = DebugMenu_OpenSaveConverter}},
};

// NOTE: When decompiling this file, I found out that having an extraneous extern
// in a C file can affect the generated asm. If this extern is commented out,
// Task_DebugMenuTestMenuInput will access the array differently and no longer match.
//extern const struct MenuAction gDebugTestMenuActions[];

const u8 gDebugTestMenuPageActionOrders[][10] =
{
    {
        TEST_MENU_ACTION_BATTLE,
        TEST_MENU_ACTION_SOUND_TEST,
        TEST_MENU_ACTION_POKEBLOCK_TEST,
        TEST_MENU_ACTION_END,
    },
    {
        TEST_MENU_ACTION_LINK_TEST2,
        TEST_MENU_ACTION_CRASH_BACKUP_DATA,
        TEST_MENU_ACTION_ECARD_TEST,
        TEST_MENU_ACTION_MIMIC_ECARD,
        TEST_MENU_ACTION_TIME_IN_GAME,
        TEST_MENU_ACTION_RTC_RESET,
        TEST_MENU_ACTION_CONVERTER,
        TEST_MENU_ACTION_END,
    },
};

const u8 Str_839BD26[] = {2, 0, 0, 0};  // doesn't appear to be referenced

const u8 gDebugText_RtcResetPrompt[] = DTR("RTCを　リセット　します\n"         // Reset RTC
                             "Aで　じっこう　　　Bでキャンセル",
                             "Reset RTC?\n"
                             "A: START    B: CANCEL");

const u8 gDebugText_RtcResetSuccess[] = DTR("RTCを　リセット　した！", "RTC reset successful!");

const u8 gDebugText_SaveConversionPrompt[] = DTR("セーブデータを　コンバートします\n"
                             "Aで　けってい　　Bで　キャンセル",
                             "Convert save data?\n"
                             "A: CONFIRM   B: CANCEL");

const u8 gDebugText_SaveConversionSuccess[] = DTR("へんかんが　しゅうりょう　しました！",
                             "Conversion finished!");

static u8 sDebugBgLayerCursorPos;

#ifndef ENGLISH
struct DebugBuildDateInfo {
    s32 max;
    s32 digitMultiplier;
    s32 numDigits;
    s32 offset;
};

static const struct DebugBuildDateInfo *sDebugBuildDate;
#endif
static u8 sDebugMenuCursorPos;
static u8 sDebugMenuPageIndex;
static const u8 * sDebugMenuPageActionOrder;
static u8 sDebugBgLayerEnableMask;

void DebugMenu_DrawTestMenuPage(u8 pageIndex)
{
    s32 itemCount;

    sDebugMenuPageActionOrder = gDebugTestMenuPageActionOrders[pageIndex];
    for (itemCount = 0; sDebugMenuPageActionOrder[itemCount] != TEST_MENU_ACTION_END; itemCount++)
        ;
    Menu_EraseWindowRect(16, 0, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    Menu_DrawStdWindowFrame(16, 0, DISPLAY_TILE_WIDTH - 1, itemCount * 2 + 1);
    PrintMenuActionTexts(17, 1, itemCount, gDebugTestMenuActions, sDebugMenuPageActionOrder);
    InitMenu(0, 17, 1, itemCount, 0, 12);
}

void DebugMenu_DestroyTestMenuTask(void)
{
    u8 taskId = FindTaskIdByFunc(Task_DebugMenuTestMenuInput);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
}

// Initializes test menu
void DebugMenu_InitTestMenu(void)
{
    Menu_PrintText(gDebugVersionString, 1, 1);
    Menu_PrintText(gDebugRTCString, 1, 3);
#if ENGLISH
    Menu_PrintText(gDebugCreatedString, 1, 7);
    DebugMenu_DisplayBuildDate(3, 9);
    Menu_PrintText(gDebugContinuousString, 1, 12);
    DebugMenu_DisplayContinuousDate(3, 16);
#else
    Menu_PrintText(gDebugRomString, 1, 9);
    DebugMenu_DisplayBuildDate(4, 11);
#endif
    DebugMenu_DrawTestMenuPage(0);
    CreateTask(Task_DebugMenuTestMenuInput, 1);
}

// Handles input for the test menu
#define tPage data[0]

void Task_DebugMenuTestMenuInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    switch (input)
    {
    default:
        gDebugTestMenuActions[sDebugMenuPageActionOrder[cursorPos]].func.u8_void();
        break;
    case MENU_NOTHING_CHOSEN:
        if (JOY_NEW(DPAD_LEFT))
        {
            if (tPage == 0)
                tPage = (s32)ARRAY_COUNT(gDebugTestMenuPageActionOrders) - 1;
            else
                tPage--;
            DebugMenu_DrawTestMenuPage(tPage);
            PlaySE(SE_SELECT);
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            if (tPage == (s32)ARRAY_COUNT(gDebugTestMenuPageActionOrders) - 1)
                tPage = 0;
            else
                tPage++;
            DebugMenu_DrawTestMenuPage(tPage);
            PlaySE(SE_SELECT);
        }
        break;
    case MENU_B_PRESSED:
        DoSoftReset();
        break;
    }
}

#undef tPage

u8 DebugMenu_OpenBattlePartyEditor(void)
{
    SetMainCallback2(CB2_StartDebugBattlePartyEditor);
    return FALSE;
}

u8 DebugMenu_OpenFieldStartNameMenu(void)
{
    DebugMenu_DestroyTestMenuTask();
    DebugMenu_ShowFieldStartNameMenu();
    return FALSE;
}

u8 DebugMenu_ContinueSavedGame(void)
{
    if (gSaveFileStatus == SAVE_STATUS_ERROR)
    {
        PlaySE(SE_BOO);
    }
    else
    {
        DebugMenu_DestroyTestMenuTask();
        SetMainCallback2(CB2_ContinueSavedGame);
    }
    return FALSE;
}

u8 DebugMenu_TestMenuHeaderNoOp(void)
{
    return FALSE;
}

u8 DebugMenu_OpenDisabledTest2(void)
{
    SetMainCallback2(CB2_DebugMenuTest2NoOp);
    return FALSE;
}

u8 DebugMenu_BgTestNoOp(void)
{
    return FALSE;
}

u8 DebugMenu_OpenBerryBlender(void)
{
    SetMainCallback2(CB2_InitBerryBlenderDebugMenu);
    return FALSE;
}

u8 DebugMenu_OpenMysteryEventMenu(void)
{
    SetMainCallback2(CB2_InitMysteryEventMenu);
    return FALSE;
}

u8 DebugMenu_OpenMysteryEventDebugMenu(void)
{
    SetMainCallback2(CB2_InitEReaderEmulation);
    return FALSE;
}

u8 DebugMenu_StartInGameTradeDemo(void)
{
    SetMainCallback2(CB2_InitInGameTrade);
    return FALSE;
}

u8 DebugMenu_OpenLinkTest(void)
{
    SetMainCallback2(LinkTestScreen);
    return FALSE;
}

u8 DebugMenu_OpenSoundTest(void)
{
    SetMainCallback2(CB2_StartSoundCheckMenu);
    return FALSE;
}

u8 DebugMenu_ClearSaveData(void)
{
    ClearSaveData();
    return FALSE;
}

u8 DebugMenu_OpenResetRtcScreen(void)
{
    DebugMenu_DestroyTestMenuTask();
    Debug_StartResetRtcScreen();
    return FALSE;
}

#define tState data[0]

void Task_DebugMenuConfirmRtcReset(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0:
        Menu_DisplayDialogueFrame();
        Menu_PrintText(gDebugText_RtcResetPrompt, 2, 15);
        tState++;
        break;
    case 1:
        if (JOY_NEW(A_BUTTON))
        {
            Menu_DisplayDialogueFrame();
            Menu_PrintText(gDebugText_RtcResetSuccess, 2, 15);
            PlaySE(SE_DING_DONG);
            RtcReset();
            tState++;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            DestroyTask(taskId);
            DoSoftReset();
        }
        break;
    case 2:
        if (JOY_NEW(A_BUTTON))
        {
            DestroyTask(taskId);
            DoSoftReset();
        }
        break;
    }
}

u8 DebugMenu_OpenRtcReset(void)
{
    DebugMenu_DestroyTestMenuTask();
    CreateTask(Task_DebugMenuConfirmRtcReset, 10);
    return FALSE;
}

void Task_DebugMenuConfirmSaveConversion(u8 taskId)
{
    s16 * data = gTasks[taskId].data;

    switch (tState)
    {
        case 0:
            Menu_DisplayDialogueFrame();
            Menu_PrintText(gDebugText_SaveConversionPrompt, 2, 15);
            tState++;
            break;
        case 1:
            if (JOY_NEW(A_BUTTON))
            {
                Menu_DisplayDialogueFrame();
                DebugFixSaveChecksums();
                Menu_PrintText(gDebugText_SaveConversionSuccess, 2, 15);
                PlaySE(SE_DING_DONG);
                tState++;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                DestroyTask(taskId);
                DoSoftReset(); // noreturn
            }
            break;
        case 2:
            if (JOY_NEW(A_BUTTON))
            {
                DestroyTask(taskId);
                DoSoftReset(); // noreturn
            }
            break;
    }
}

#undef tState

u8 DebugMenu_OpenSaveConverter(void)
{
    DebugMenu_DestroyTestMenuTask();
    CreateTask(Task_DebugMenuConfirmSaveConversion, 10);
    return FALSE;
}

#define FIELD_START_GENDER_MASK        1
#define FIELD_START_SET_KROTE_NICKNAME (1 << 7)

// A list of preset player names
const u8 gTestMenuStr_Junichi[] = DTR("ジュンイチ", "JUNICHI");
const u8 gTestMenuStr_Daigoro[] = DTR("ダイゴロウ", "DAIGORO");
const u8 gTestMenuStr_Tetsuji[] = DTR("テツジ",     "TETSUJI");
const u8 gTestMenuStr_Valencia[] = DTR("バレンシア", "VALENCY"); // Valencia is too long
const u8 gTestMenuStr_Harukomachi[] = DTR("ハルコマチ", "MAY");     // May town?
const u8 gTestMenuStr_Raymond[] = _("RAYMOND");
const u8 gTestMenuStr_Tiffany[] = _("TIFFANY");
const u8 gTestMenuStr_KumaXChie[] = DTR("くまxちえ",  "KUMA"); // Chie Kuma?

const struct {
    const u8 * text;
    u32 flags;
} gTestMenu_FieldStartNames[] = {
    {gTestMenuStr_Junichi, MALE},
    {gTestMenuStr_Daigoro, MALE},
    {gTestMenuStr_Valencia, FEMALE},
    {gTestMenuStr_Harukomachi, FEMALE},
    {gTestMenuStr_Raymond, MALE | FIELD_START_SET_KROTE_NICKNAME},
    {gTestMenuStr_Tiffany, FEMALE | FIELD_START_SET_KROTE_NICKNAME},
    {gTestMenuStr_Tetsuji, MALE},
    {gTestMenuStr_KumaXChie, FEMALE}
};

void DebugMenu_DrawFieldStartNameMenu(void)
{
    u8 i;

    Menu_DrawStdWindowFrame(0, 0, 11, 17);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(gTestMenu_FieldStartNames), gTestMenu_FieldStartNames);
    for (i = 0; i < ARRAY_COUNT(gTestMenu_FieldStartNames); i++)
    {
        Menu_PrintChar((gTestMenu_FieldStartNames[i].flags & FIELD_START_GENDER_MASK) == MALE ? CHAR_MALE : CHAR_FEMALE, 10, 2 * i + 1);
    }
    InitMenu(0, 1, 1, ARRAY_COUNT(gTestMenu_FieldStartNames), 0, 9);
}

void Task_DebugMenuHandleFieldStartNameMenu(u8 taskId)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    switch (input)
    {
        case MENU_NOTHING_CHOSEN:
            break;
        case MENU_B_PRESSED:
            Menu_EraseScreen();
            DebugMenu_InitTestMenu();
            DestroyTask(taskId);
            break;
        default:
        {
            u8 flags = gTestMenu_FieldStartNames[cursorPos].flags;
            gSaveBlock2.playerGender = flags & FIELD_START_GENDER_MASK;
            StringCopy(gSaveBlock2.playerName, gTestMenu_FieldStartNames[cursorPos].text);
            if ((flags & FIELD_START_SET_KROTE_NICKNAME) == 0)
                Debug_NewGameInit(FALSE);
            else
                Debug_NewGameInit(TRUE);
            DestroyTask(taskId);
            SetMainCallback2(CB2_DebugFieldStart);
            break;
        }
    }
}

void DebugMenu_ShowFieldStartNameMenu(void)
{
    DebugMenu_DrawFieldStartNameMenu();
    CreateTask(Task_DebugMenuHandleFieldStartNameMenu, 10);
}

void DebugMenu_SetMainMenuPageActionOrder(void)
{
    sDebugMenuPageActionOrder = gDebugMenuPageActionOrders + sDebugMenuPageIndex * DEBUG_MENU_PAGE_SIZE;
}

void Task_DebugMenuWaitForClose(u8 taskId)
{
    if (gMenuCallback() == TRUE)
        DestroyTask(taskId);
}

void DebugMenu_OpenMainMenu(void)
{
    gMenuCallback = DebugMenu_InitMainMenu;
    LockPlayerFieldControls();
    CreateTask(Task_DebugMenuWaitForClose, 80);
}

u8 DebugMenu_InitMainMenu(void)
{
#if (ENGLISH && REVISION == 0)
    // Suspend the text mode display while the menu is open.
    // English Rev1 and Rev2 use the flash error test instead.
    gDebugTextModeDisplaySuspended = TRUE;
#endif
    InitMenuWindow(&gMenuTextWindowTemplate);
    DebugMenu_SetMainMenuPageActionOrder();
    DebugMenu_DrawMainMenuPage();
    DebugMenu_DrawMapId();
    DebugMenu_DrawPlayerCoords();
    gMenuCallback = DebugMenu_HandleMainMenuInput;
    return FALSE;
}

u8 DebugMenu_HandleMainMenuInput(void)
{
    u8 actionRet;

    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sDebugMenuCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sDebugMenuCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        if (sDebugMenuPageIndex == 0)
            sDebugMenuPageIndex = (s32)ARRAY_COUNT(gDebugMenuPageActionOrders) / DEBUG_MENU_PAGE_SIZE - 1;
        else
            sDebugMenuPageIndex--;
        DebugMenu_SetMainMenuPageActionOrder();
        DebugMenu_DrawMainMenuPage();
    }
    if (JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        if (sDebugMenuPageIndex == (s32)ARRAY_COUNT(gDebugMenuPageActionOrders) / DEBUG_MENU_PAGE_SIZE - 1)
            sDebugMenuPageIndex = 0;
        else
            sDebugMenuPageIndex++;
        DebugMenu_SetMainMenuPageActionOrder();
        DebugMenu_DrawMainMenuPage();
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        actionRet = gDebugMenuActions[sDebugMenuPageActionOrder[sDebugMenuCursorPos]].func.u8_void();
#if (ENGLISH && REVISION == 0)
        if (actionRet == TRUE)
            gDebugTextModeDisplaySuspended = FALSE;
#endif
        return actionRet;
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CloseMenu();
#if (ENGLISH && REVISION == 0)
        gDebugTextModeDisplaySuspended = FALSE;
#endif
        return TRUE;
    }
    return FALSE;
}

void DebugMenu_DrawMainMenuPage(void)
{
    Menu_DrawStdWindowFrame(0, 0, 14, 17);
    PrintMenuActionTexts(1, 1, DEBUG_MENU_PAGE_SIZE, gDebugMenuActions, sDebugMenuPageActionOrder);
    sDebugMenuCursorPos = InitMenu(0, 1, 1, DEBUG_MENU_PAGE_SIZE, sDebugMenuCursorPos, 13);
}

const u8 gDebugText_MapId[] = _("ID");

void DebugMenu_DrawMapId(void)
{
    u8 * buf = gStringVar4;
    buf = StringCopy(buf, gDebugText_MapId);
    buf = ConvertIntToDecimalStringN(buf, gSaveBlock1.location.mapGroup, STR_CONV_MODE_RIGHT_ALIGN, 3);
    buf = ConvertIntToDecimalStringN(buf, gSaveBlock1.location.mapNum, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_DrawStdWindowFrame(19, 12, DISPLAY_TILE_WIDTH - 1, 15);
    Menu_PrintText(gStringVar4, 20, 13);
}

void DebugMenu_DrawPlayerCoords(void)
{
    u8 xLabel[] = _("X");
    u8 yLabel[] = _(" Y");
    u8 elevationLabel[] = _(" H");
    u8 numberText[4];

    s16 x;
    s16 y;
    u8 z;
    u16 textLength = 0;

    PlayerGetDestCoords(&x, &y);
    z = MapGridGetElevationAt(x, y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;

    StringCopy(gStringVar4, xLabel);
    ConvertIntToDecimalStringN(numberText, x, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(gStringVar4, numberText);
    StringAppend(gStringVar4, yLabel);
    ConvertIntToDecimalStringN(numberText, y, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringAppend(gStringVar4, numberText);
    StringAppend(gStringVar4, elevationLabel);
    ConvertIntToDecimalStringN(numberText, z, STR_CONV_MODE_LEFT_ALIGN, 2);
    StringAppend(gStringVar4, numberText);

    for (textLength = 0; gStringVar4[textLength] != EOS; textLength++)
        ;

    Menu_DrawStdWindowFrame(28 - textLength, 16, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    Menu_PrintText(gStringVar4, 29 - textLength, 17);
}

u8 DebugMenu_Exit(void)
{
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_OpenSogabe(void)
{
    return InitSogabeDebugMenu();
}

u8 DebugMenu_OpenTamada(void)
{
    return DebugMenu_StartDmaTimingTest();
}

u8 DebugMenu_OpenKagaya(void)
{
    return InitKagayaDebugMenu();
}

u8 DebugMenu_OpenMatsuda(void)
{
    return InitMatsudaDebugMenu();
}

u8 DebugMenu_OpenNohara(void)
{
    return InitNoharaDebugMenu();
}

u8 DebugMenu_OpenWatanabe(void)
{
    CloseMenu();
    SetMainCallback2(CB2_WatanabeDebugSaveGame);
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_EndSequenceDemo(void)
{
    CloseMenu();
    SetMainCallback2(CB2_StartCreditsSequence);
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_HallOfFame(void)
{
    CloseMenu();
    GameClear();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_OpenSizeComparison(void)
{
    CloseMenu();
    InitSizeComparison();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_ToggleNationalDex(void)
{
    if (IsNationalPokedexEnabled())
        DisableNationalPokedex();
    else
        EnableNationalPokedex();
    CloseMenu();
    return TRUE;
}

const u8 gDebugText_EnigmaBerryHp[] = _("HP");
const u8 gDebugText_EnigmaBerryParalysis[] = _("PAR");
const u8 gDebugText_EnigmaBerrySleep[] = _("SLP");
const u8 gDebugText_EnigmaBerryPoison[] = _("PSN");
const u8 gDebugText_EnigmaBerryUmai[] = KANA("ウマイ");

u8 DebugMenu_SetEnigmaBerryPreset(void)
{
    switch (Menu_GetCursorPos())
    {
        case 0:
            Debug_SetEnigmaBerry(gDebugText_EnigmaBerryHp, 1, 4);
            Debug_SetEnigmaBerryFlavorsAndSmoothness(0xff, 0xff, 0xff, 0, 0xff, 0xff);
            break;
        case 1:
            Debug_SetEnigmaBerry(gDebugText_EnigmaBerryParalysis, 2, 0);
            Debug_SetEnigmaBerryFlavorsAndSmoothness(0xff, 0xff, 0, 0xff, 0xff, 0xff);
            break;
        case 2:
            Debug_SetEnigmaBerry(gDebugText_EnigmaBerrySleep, 3, 0);
            Debug_SetEnigmaBerryFlavorsAndSmoothness(0xff, 0, 0xff, 0xff, 0xff, 0xff);
            break;
        case 3:
            Debug_SetEnigmaBerry(gDebugText_EnigmaBerryPoison, 4, 0);
            Debug_SetEnigmaBerryFlavorsAndSmoothness(0, 0xff, 0xff, 0xff, 0xff, 0xff);
            break;
        case 4:
            Debug_SetEnigmaBerry(gDebugText_EnigmaBerryUmai, 4, 0);
            Debug_SetEnigmaBerryFlavorsAndSmoothness(0xff, 0xff, 0xff, 0xff, 0xff, 0xff);
            break;
    }
    CloseMenu();
    return TRUE;
}

const struct MenuAction gDebugMenuEnigmaBerryPresetActions[] = {
    {gDebugText_EnigmaBerryHp, {.u8_void = DebugMenu_SetEnigmaBerryPreset}},
    {gDebugText_EnigmaBerryParalysis, {.u8_void = DebugMenu_SetEnigmaBerryPreset}},
    {gDebugText_EnigmaBerrySleep, {.u8_void = DebugMenu_SetEnigmaBerryPreset}},
    {gDebugText_EnigmaBerryPoison, {.u8_void = DebugMenu_SetEnigmaBerryPreset}},
    {gDebugText_EnigmaBerryUmai, {.u8_void = DebugMenu_SetEnigmaBerryPreset}}
};

u8 DebugMenu_HandleEnigmaBerryPresetInput(void)
{
    return DebugMenu_ProcessActionMenuInput(gDebugMenuEnigmaBerryPresetActions);
}

u8 DebugMenu_SetRamBerry(void)
{
    DebugMenu_DrawActionMenu(gDebugMenuEnigmaBerryPresetActions, 12, ARRAY_COUNT(gDebugMenuEnigmaBerryPresetActions));
    gMenuCallback = DebugMenu_HandleEnigmaBerryPresetInput;
    return FALSE;
}

u8 DebugMenu_ToggleBGM(void)
{
    gDisableMusic = gDisableMusic ? FALSE : TRUE;
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_BattleForDebug(void)
{
    CloseMenu();
    InitBattleForDebug();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_NationalDex(void)
{
    u16 i;

    for (i = 0; i < NATIONAL_DEX_COUNT; i++)
    {
        GetSetPokedexFlag(i + 1, FLAG_SET_SEEN);
        GetSetPokedexFlag(i + 1, FLAG_SET_CAUGHT);
    }
    gUnusedPokedexU8 = TRUE;
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_HoennDex(void)
{
    u16 i;

    for (i = 0; i < HOENN_DEX_COUNT; i++)
    {
        u16 nati = HoennToNationalOrder(i + 1);
        GetSetPokedexFlag(nati, FLAG_SET_SEEN);
        GetSetPokedexFlag(nati, FLAG_SET_CAUGHT);
    }
    gUnusedPokedexU8 = TRUE;
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_CreatePKMN(void)
{
    CloseMenu();
    InitCreatePokemon();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_ViewPokemonGraphics(void)
{
    CloseMenu();
    InitSeePokemonGraphics();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_OpenSeeTrainers(void)
{
    CloseMenu();
    InitSeeTrainers();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_OpenMori(void)
{
    return InitMoriDebugMenu();
}

u8 DebugMenu_OpenTomomichi(void)
{
    return InitTomomichiDebugWindow();
}

u8 DebugMenu_OpenAoki(void)
{
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_OpenTaya(void)
{
    return InitTayaDebugWindow();
}

u8 DebugMenu_OpenNakamura(void)
{
    return InitNakamuraDebugMenu();
}

u8 DebugMenu_OpenIwasawa(void)
{
    return Debug_OpenMiscMenu();
}

u8 DebugMenu_Teleport(void)
{
    SetWarpDestinationToLastHealLocation();
    DoWarp();
    LockPlayerFieldControls();
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_EditPKMN(void)
{
    Menu_EraseScreen();
    NakaGenderTest();
    return FALSE;
}

void DebugMenu_DrawBgLayerToggle(u8 bgNum)
{
    u8 layerStateText[] = __("OFF$"
                   "ON$");
    Menu_BlankWindowRect(25, bgNum * 2, DISPLAY_TILE_WIDTH - 1, bgNum * 2 + 1);
    Menu_PrintText(layerStateText + 4 * ((sDebugBgLayerEnableMask >> bgNum) & 1), 25, bgNum * 2);
}

void DebugMenu_DrawBgLayerToggleMenu(void)
{
    u8 layerLabels[] = _("BG0\n"
                  "BG1\n"
                  "BG2\n"
                  "BG3\n");
    Menu_BlankWindowRect(19, 0, DISPLAY_TILE_WIDTH - 1, 8);
    Menu_PrintText(layerLabels, 21, 0);
    sDebugBgLayerEnableMask = (REG_DISPCNT >> 8) & (DISPCNT_BG_ALL_ON >> 8);
    DebugMenu_DrawBgLayerToggle(0);
    DebugMenu_DrawBgLayerToggle(1);
    DebugMenu_DrawBgLayerToggle(2);
    DebugMenu_DrawBgLayerToggle(3);
}

u8 DebugMenu_HandleBgLayerToggleInput(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
        if (sDebugBgLayerCursorPos != 0)
            sDebugBgLayerCursorPos--;
        else
            sDebugBgLayerCursorPos = NUM_BACKGROUNDS - 1;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
        if (sDebugBgLayerCursorPos != NUM_BACKGROUNDS - 1)
            sDebugBgLayerCursorPos++;
        else
            sDebugBgLayerCursorPos = 0;
    }
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        sDebugBgLayerEnableMask ^= (1 << Menu_GetCursorPos());
        DebugMenu_DrawBgLayerToggle(Menu_GetCursorPos());
    }
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        REG_DISPCNT = (REG_DISPCNT & (u16)~DISPCNT_BG_ALL_ON) + (sDebugBgLayerEnableMask << 8);
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

u8 DebugMenu_SwitchBG(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawBgLayerToggleMenu();
    InitMenu(0, 20, 0, NUM_BACKGROUNDS, 0, 6);
    gMenuCallback = DebugMenu_HandleBgLayerToggleInput;
    return FALSE;
}

void DebugMenu_DrawOnOffToggle(u8 isOff)
{
    u8 toggleStateText[] = __("ON$"
                   "OFF$");

    Menu_DrawStdWindowFrame(25, 0, DISPLAY_TILE_WIDTH - 1, 3);
    Menu_PrintText(toggleStateText + 3 * isOff, 26, 1);
}

u8 DebugMenu_HandleWildEncounterToggle(void)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        gWildEncountersDisabled ^= 1;
        DebugMenu_DrawOnOffToggle(gWildEncountersDisabled);
    }
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

u8 DebugMenu_ControlEncounter(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawOnOffToggle(gWildEncountersDisabled);
    gMenuCallback = DebugMenu_HandleWildEncounterToggle;
    return FALSE;
}

u8 DebugMenu_UseHM()
{
    gMenuCallback = DebugMenu_OpenFieldMoveMenu;
    return FALSE;
}

u8 DebugMenu_SetAllTrainerRematchFlags(void)
{
    int i;

    for (i = 0; i < ARRAY_COUNT(gSaveBlock1.trainerRematches); i++)
        gSaveBlock1.trainerRematches[i] = 1;
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_ClearAllTrainerRematchFlags(void)
{
    int i;

    for (i = 0; i < ARRAY_COUNT(gSaveBlock1.trainerRematches); i++)
        gSaveBlock1.trainerRematches[i] = 0;
    CloseMenu();
    return TRUE;
}

const u8 gDebugText_TrainerRematchStatus[] = DTR("さいせんかのうトレーナー:{STR_VAR_1}\n"
                             "さいせんじょうたいトレーナー:{STR_VAR_2}",
                             "Rematchable TRAINERS: {STR_VAR_1}\n"
                             "TRAINERS in rematch state: {STR_VAR_2}");
const u8 gDebugText_On[] = DTR("いる", "ON");
const u8 gDebugText_Off[] = DTR("いない", "OFF");

bool8 DebugMenu_ShowTrainerRematchStatus(void)
{
    Menu_EraseScreen();
    if (IsRematchTrainerIn(gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum))
        StringCopy(gStringVar1, gDebugText_On);
    else
        StringCopy(gStringVar1, gDebugText_Off);
    if (DoesSomeoneWantRematchIn(gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum))
        StringCopy(gStringVar2, gDebugText_On);
    else
        StringCopy(gStringVar2, gDebugText_Off);
    Menu_PrintTextWithStdFrame(gDebugText_TrainerRematchStatus);
    gMenuCallback = DebugMenu_CloseMessageOnA;
    return FALSE;
}

bool8 DebugMenu_SetTrainerRematchCounterMax(void)
{
    gSaveBlock1.trainerRematchStepCounter = 255;
    CloseMenu();
    return TRUE;
}

bool8 DebugMenu_ClearTrainerRematchCounter(void)
{
    gSaveBlock1.trainerRematchStepCounter = 0;
    CloseMenu();
    return TRUE;
}

const u8 gDebugText_SetRematchCounterMax[] = _("Max num of steps");
const u8 gDebugText_ClearRematchCounter[] = _("Clear num of steps");
const u8 gDebugText_ShowRematchTrainers[] = _("See trainers");
const u8 gDebugText_ClearAllRematchFlags[] = _("Flag all clear");
const u8 gDebugText_SetAllRematchFlags[] = _("Flag all set");

const struct MenuAction gDebugMenuTrainerRematchActions[] = {
    {gDebugText_ShowRematchTrainers, {.u8_void = DebugMenu_ShowTrainerRematchStatus}},
    {gDebugText_SetRematchCounterMax, {.u8_void = DebugMenu_SetTrainerRematchCounterMax}},
    {gDebugText_ClearRematchCounter, {.u8_void = DebugMenu_ClearTrainerRematchCounter}},
    {gDebugText_SetAllRematchFlags, {.u8_void = DebugMenu_SetAllTrainerRematchFlags}},
    {gDebugText_ClearAllRematchFlags, {.u8_void = DebugMenu_ClearAllTrainerRematchFlags}}
};

u8 DebugMenu_HandleTrainerRematchMenuInput(void)
{
    return DebugMenu_ProcessActionMenuInput(gDebugMenuTrainerRematchActions);
}

u8 DebugMenu_RematchTrainers(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawActionMenu(gDebugMenuTrainerRematchActions, 13, ARRAY_COUNT(gDebugMenuTrainerRematchActions));
    gMenuCallback = DebugMenu_HandleTrainerRematchMenuInput;
    return FALSE;
}

bool8 DebugMenu_SetSafariBalls30(void)
{
    gNumSafariBalls = 30;
    CloseMenu();
    return TRUE;
}

bool8 DebugMenu_SetSafariBalls1(void)
{
    gNumSafariBalls = 1;
    CloseMenu();
    return TRUE;
}

bool8 DebugMenu_SetSafariSteps500(void)
{
    gSafariZoneStepCounter = 500;
    CloseMenu();
    return TRUE;
}

bool8 DebugMenu_SetSafariSteps1(void)
{
    gSafariZoneStepCounter = 1;
    CloseMenu();
    return TRUE;
}

const u8 gDebugText_SafariRemainingSteps[] = DTR("のこり　{STR_VAR_1}ほ", "Remaining steps: {STR_VAR_1}");
const u8 gDebugText_SafariFeederStatus[] = DTR("{STR_VAR_1}\n"
                             "のこり　{STR_VAR_2}ほ",
                             "{STR_VAR_1}\n"
                             "Remaining steps: {STR_VAR_2}");
const u8 gDebugText_NoPokeblockAtFeeder[] = DTR("めのまえには\n"
                             "キューブが　ありません！",
                             "There is no {POKEBLOCK}\n"
                             "in front of you!");

bool8 DebugMenu_ShowSafariFeederStatus(void)
{
    Menu_EraseScreen();
    if (GetInFrontFeederPokeblockAndSteps())
        Menu_PrintTextWithStdFrame(gDebugText_SafariFeederStatus);
    else
        Menu_PrintTextWithStdFrame(gDebugText_NoPokeblockAtFeeder);
    gMenuCallback = DebugMenu_CloseMessageOnA;
    return FALSE;
}

const u8 gDebugText_SafariOneStepRemaining[] = DTR("ほすうをのこり1にする", "One step remaining");
const u8 gDebugText_SafariOneBallRemaining[] = DTR("ボールをのこり1にする", "One BALL remaining");
const u8 gDebugText_SafariPokeblockFeeder[] = DTR("キューブおきば", "{POKEBLOCK} FEEDER");
const u8 gDebugText_SafariThirtyBallsRemaining[] = DTR("ボールをのこり30に", "30 BALLS remaining");
const u8 gDebugText_SafariFiveHundredStepsRemaining[] = DTR("ほすうをのこり500に", "500 steps remaining");

const struct MenuAction gDebugMenuSafariActions[] = {
    {gDebugText_SafariPokeblockFeeder, {.u8_void = DebugMenu_ShowSafariFeederStatus}},
    {gDebugText_SafariFiveHundredStepsRemaining, {.u8_void = DebugMenu_SetSafariSteps500}},
    {gDebugText_SafariOneStepRemaining, {.u8_void = DebugMenu_SetSafariSteps1}},
    {gDebugText_SafariThirtyBallsRemaining, {.u8_void = DebugMenu_SetSafariBalls30}},
    {gDebugText_SafariOneBallRemaining, {.u8_void = DebugMenu_SetSafariBalls1}}
};

bool8 DebugMenu_HandleSafariMenuInput(void)
{
    return DebugMenu_ProcessActionMenuInput(gDebugMenuSafariActions);
}

u8 DebugMenu_Safari(void)
{
    if (!GetSafariZoneFlag())
    {
        CloseMenu();
        PlaySE(SE_BOO);
        return TRUE;
    }
    Menu_EraseScreen();
    DebugMenu_DrawActionMenu(gDebugMenuSafariActions, 14, ARRAY_COUNT(gDebugMenuSafariActions));
    ConvertIntToDecimalStringN(gStringVar1, gSafariZoneStepCounter, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintTextWithStdFrame(gDebugText_SafariRemainingSteps);
    gMenuCallback = DebugMenu_HandleSafariMenuInput;
    LockPlayerFieldControls();
    return FALSE;
}

bool8 DebugMenu_UseCut(void)
{
    Debug_SetUpFieldMove_Cut();
    return TRUE;
}

bool8 DebugMenu_UseFlash(void)
{
    Debug_UseFlashInCave();
    return TRUE;
}

bool8 DebugMenu_UseRockSmash(void)
{
    Debug_UseRockSmashInFrontOfPlayer();
    return TRUE;
}

bool8 DebugMenu_UseStrength(void)
{
    Debug_UseStrength();
    return TRUE;
}

bool8 DebugMenu_UseWaterfall(void)
{
    Debug_TryUseWaterfall();
    CloseMenu();
    return TRUE;
}

bool8 DebugMenu_UseSecretPower(void)
{
    Debug_SetUpFieldMove_SecretPower();
    return TRUE;
}

const struct MenuAction gDebugMenuFieldMoveActions[] = {
    {gMoveNames[MOVE_CUT], {.u8_void = DebugMenu_UseCut}},
    {gMoveNames[MOVE_FLASH], {.u8_void = DebugMenu_UseFlash}},
    {gMoveNames[MOVE_ROCK_SMASH], {.u8_void = DebugMenu_UseRockSmash}},
    {gMoveNames[MOVE_STRENGTH], {.u8_void = DebugMenu_UseStrength}},
    {gMoveNames[MOVE_SURF], {.u8_void = Debug_TryUseSurf}},
    {gMoveNames[MOVE_FLY], {.u8_void = Debug_OpenFlyMap}},
    {gMoveNames[MOVE_WATERFALL], {.u8_void = DebugMenu_UseWaterfall}},
    {gMoveNames[MOVE_DIVE], {.u8_void = Debug_TryUseDive}},
    {gMoveNames[MOVE_SECRET_POWER], {.u8_void = DebugMenu_UseSecretPower}}
};

bool8 DebugMenu_HandleFieldMoveMenuInput(void)
{
    return DebugMenu_ProcessActionMenuInput(gDebugMenuFieldMoveActions);
}

u8 DebugMenu_OpenFieldMoveMenu(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawActionMenu(gDebugMenuFieldMoveActions, 10, ARRAY_COUNT(gDebugMenuFieldMoveActions));
    gMenuCallback = DebugMenu_HandleFieldMoveMenuInput;
    return FALSE;
}


const u8 gDebugText_PlayTimeHeader[] = DTR("　じかん　ふん　びょう", "  HOURS MINUTES SECONDS");

#if ENGLISH
const u8 gDebugContinuousDateTime[] = "2002 08 01 20:25";
#else
static const struct DebugBuildDateInfo sDebugBuildDateInfo[] = {
    { 99, 10, 2, 23 },
    { 99, 10, 2, 26 }
};
#endif

// Parses the version code in a highly inefficient and unsafe way.
void DebugMenu_ConvertBuildDate(const u8 *buildDateStr, u8 *out)
{
    s32 i;
#if ENGLISH
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minutes;

    for (year = 0, i = 0; i < 2; i++)
    {
        year *= 10;
        year += (buildDateStr[i+2] - '0');
    }

    month = (buildDateStr[5] - '0') * 10 + (buildDateStr[6] - '0');
    day = (buildDateStr[8] - '0') * 10 + (buildDateStr[9] - '0');
    hour = (buildDateStr[11] - '0') * 10 + (buildDateStr[12] - '0');
    minutes = (buildDateStr[14] - '0') * 10 + (buildDateStr[15] - '0');

    out = ConvertIntToDecimalStringN(out, year, STR_CONV_MODE_LEADING_ZEROS, 2);
    *out++ = CHAR_SLASH;
    out = ConvertIntToDecimalStringN(out, month, STR_CONV_MODE_LEADING_ZEROS, 2);
    *out++ = CHAR_SLASH;
    out = ConvertIntToDecimalStringN(out, day, STR_CONV_MODE_LEADING_ZEROS, 2);
    *out++ = CHAR_SPACE;
    out = ConvertIntToDecimalStringN(out, hour, STR_CONV_MODE_LEADING_ZEROS, 2);
    *out++ = CHAR_COLON;
    out = ConvertIntToDecimalStringN(out, minutes, STR_CONV_MODE_LEADING_ZEROS, 2);
#else
    // Prevents register allocation swap
    // Intended: r7 = out, r6 = sDebugBuildDate->numDigits
    // Observed: r6 = out, r7 = sDebugBuildDate->numDigits
    ++out; --out;

    sDebugBuildDate = sDebugBuildDateInfo;
    *out++ = CHAR_SPACE;
    *out++ = CHAR_SPACE;
    for (i = 0; i < (s32)ARRAY_COUNT(sDebugBuildDateInfo); i++, sDebugBuildDate++)
    {
        s32 j;
        s32 mul;
        u32 date = 0;
        for (mul = sDebugBuildDate->digitMultiplier, j = 0; j < sDebugBuildDate->numDigits; j++, mul /= 10)
            date += (buildDateStr[sDebugBuildDate->offset + j] - '0') * mul;
        if (sDebugBuildDate->max < date)
            date = sDebugBuildDate->max;
        out = ConvertIntToDecimalStringN(out, date, STR_CONV_MODE_LEADING_ZEROS, sDebugBuildDate->numDigits);
    }
    out[0] = buildDateStr[29] - 'A' + CHAR_A;
    if (out[0] > 0xf6) // prevent special characters
        out[0] = 0xf6;
    out[1] = EOS;
#endif
}

void DebugMenu_DisplayBuildDate(u8 x, u8 y)
{
    DebugMenu_ConvertBuildDate(BuildDateTime, gStringVar4);
    Menu_PrintText(gStringVar4, x, y);
}

#if ENGLISH
void DebugMenu_DisplayContinuousDate(u8 x, u8 y)
{
    DebugMenu_ConvertBuildDate(gDebugContinuousDateTime, gStringVar4);
    Menu_PrintText(gStringVar4, x, y);
}
#endif

void DebugMenu_DrawActionMenu(const struct MenuAction *menuAction, u8 width, u8 itemCount)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, width, 2 * itemCount + 1);
    PrintMenuActionTextsAtPos(1, 1, itemCount, menuAction);
    InitMenu(0, 1, 1, itemCount, 0, width - 1);
}

u8 DebugMenu_ProcessActionMenuInput(const struct MenuAction *menuActions)
{
    s8 input = Menu_ProcessInput();
    switch (input)
    {
        default:
            Menu_EraseScreen();
            gMenuCallback = menuActions[input].func.u8_void;
            return FALSE;
        case MENU_NOTHING_CHOSEN:
            return FALSE;
        case MENU_B_PRESSED:
            CloseMenu();
            return TRUE;
    }
}

bool8 DebugMenu_CloseMessageOnA(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

bool32 DebugMenu_AdjustValue(s16 * value, s32 minValue, s32 maxValue, u16 keys)
{
    if (keys & DPAD_DOWN)
    {
        *value -= 1;
        if (*value < minValue)
            *value = maxValue;
    }
    else if (keys & DPAD_UP)
    {
        *value += 1;
        if (*value > maxValue)
            *value = minValue;
    }
    else if (keys & DPAD_LEFT)
    {
        *value -= 10;
        if (*value < minValue)
            *value = maxValue;
    }
    else if (keys & DPAD_RIGHT)
    {
        *value += 10;
        if (*value > maxValue)
            *value = minValue;
    }
    else
        return FALSE;
    return TRUE;
}

int DebugMenu_HandleOnOffToggle(int isOn)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return -1;
    }
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        if (isOn)
        {
            DebugMenu_DrawOnOffToggle(1);
            return FALSE;
        }
        else
        {
            DebugMenu_DrawOnOffToggle(0);
            return TRUE;
        }
    }
    return isOn;
}

u8 DebugMenu_MakeItems()
{
    CloseMenu();
    DebugMenu_OpenItemGrantMenu();
    LockPlayerFieldControls();
    return TRUE;
}

#define tItemId   data[1]
#define tQuantity data[2]

void DebugMenu_OpenItemGrantMenu(void)
{
    u8 taskId = CreateTask(Task_DebugMenuInitItemGrant, 80);
    Menu_EraseScreen();
    gTasks[taskId].tItemId = ITEM_MASTER_BALL;
    gTasks[taskId].tQuantity = 1;
}

void DebugMenu_PrintItemGrantSelection(u16 itemId, u16 quantity)
{
    Menu_BlankWindowRect(4, 17, 22, 18);
    ConvertIntToDecimalStringN(gStringVar1, itemId, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(gStringVar1, 4, 17);
    Menu_PrintText(GetItemName(itemId), 8, 17);
    ConvertIntToDecimalStringN(gStringVar1, quantity, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(gStringVar1, 18, 17);
}

const u8 gDebugText_WhichItem[] = _("Which item?");

void Task_DebugMenuInitItemGrant(u8 taskId)
{
    struct Task *task = gTasks + taskId;
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gDebugText_WhichItem, 2, 15);
    DebugMenu_PrintItemGrantSelection(task->tItemId, task->tQuantity);
    task->func = Task_DebugMenuSelectItem;
}

const u8 gDebugText_ItemQuantity[] = _("How many？");

void Task_DebugMenuSelectItem(u8 taskId)
{
    struct Task *task = gTasks + taskId;
    if (JOY_NEW(A_BUTTON))
    {
        Menu_DisplayDialogueFrame();
        Menu_PrintText(gDebugText_ItemQuantity, 2, 15);
        DebugMenu_PrintItemGrantSelection(task->tItemId, task->tQuantity);
        task->func = Task_DebugMenuSelectItemQuantity;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        task->func = Task_DebugMenuCloseItemGrant;
    }
    else if (DebugMenu_AdjustValue(&task->tItemId, ITEM_MASTER_BALL, ITEMS_COUNT - 1, gMain.newAndRepeatedKeys) == TRUE)
    {
        DebugMenu_PrintItemGrantSelection(task->tItemId, task->tQuantity);
    }
}

void Task_DebugMenuSelectItemQuantity(u8 taskId)
{
    struct Task *task = gTasks + taskId;
    if (JOY_NEW(A_BUTTON))
    {
        if (AddBagItem(task->tItemId, task->tQuantity) == TRUE)
            PlaySE(SE_SELECT);
        task->func = Task_DebugMenuInitItemGrant;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        task->func = Task_DebugMenuInitItemGrant;
    }
    else if (DebugMenu_AdjustValue(&task->tQuantity, 1, 99, gMain.newAndRepeatedKeys) == TRUE)
    {
        DebugMenu_PrintItemGrantSelection(task->tItemId, task->tQuantity);
    }
}

#undef tItemId
#undef tQuantity

void Task_DebugMenuCloseItemGrant(u8 taskId)
{
    Menu_EraseScreen();
    UnlockPlayerFieldControls();
    DestroyTask(taskId);
    DebugMenu_OpenMainMenu();
}

const u8 gDebugText_ContestWinnerInfo[] = DTR("にがおえ　ばんごう\n"
                             "ポケモンナンバー\n"
                             "ポケモンめい\n"
                             "ブリーダーめい\n"
                             "しゅるい\n"
                             "こせいらんすう",
                             "PORTRAIT No.\n"
                             "POKéMON No.\n"
                             "POKéMON Name\n"
                             "BREEDER Name\n" // TRN ?
                             "TYPE\n"
                             "Personality");
const u8 gDebugText_NoContestWinnerData[] = DTR("データなし", "No data");

void DebugMenu_DrawContestWinnerInfo(u32 winnerNumber)
{
    u8 strbuf[11];
    struct ContestWinner *winner;

    if (winnerNumber == 0 || winnerNumber > 13)
        winnerNumber = 1;
    winner = gSaveBlock1.contestWinners + winnerNumber - 1;

    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 19, 17);
    Menu_PrintText(gDebugText_ContestWinnerInfo, 2, 2);

    ConvertIntToDecimalStringN(strbuf, winnerNumber, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(strbuf, 11, 2);

    ConvertIntToDecimalStringN(strbuf, winner->species, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(strbuf, 11, 4);

    if (StringLength(winner->monName) <= 11)
        Menu_PrintText(winner->monName, 11, 6);
    else
        Menu_PrintText(gDebugText_NoContestWinnerData, 11, 6);

    if (StringLength(winner->trainerName) <= 11)
        Menu_PrintText(winner->trainerName, 11, 8);
    else
        Menu_PrintText(gDebugText_NoContestWinnerData, 11, 8);

    ConvertIntToDecimalStringN(strbuf, winner->contestCategory, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(strbuf, 11, 10);

    ConvertIntToHexStringN(strbuf, winner->personality, STR_CONV_MODE_LEADING_ZEROS, 8);
    Menu_PrintText(strbuf, 11, 12);
}

void Task_DebugMenuCloseContestWinnerInfo(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        Menu_EraseScreen();
        DestroyTask(taskId);
        UnlockPlayerFieldControls();
    }
}

#define tWinnerNumber data[0]

void Task_DebugMenuSelectContestWinner(u8 taskId)
{
    struct Task *task = gTasks + taskId;

    if (task->tWinnerNumber == 0)
        task->tWinnerNumber++;
    else if (JOY_NEW(A_BUTTON))
    {
        DebugMenu_DrawContestWinnerInfo(task->tWinnerNumber);
        task->func = Task_DebugMenuCloseContestWinnerInfo;
        return;
    }
    else if (!DebugMenu_AdjustValue(&task->tWinnerNumber, 1, 13, JOY_REPEAT(DPAD_UP | DPAD_DOWN)))
        return;
    Menu_BlankWindowRect(4, 17, 22, 18);
    ConvertIntToDecimalStringN(gStringVar1, task->tWinnerNumber, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(gStringVar1, 4, 17);
}

#undef tWinnerNumber

u8 DebugMenu_ViewPortraits(void)
{
    CloseMenu();
    CreateTask(Task_DebugMenuSelectContestWinner, 80);
    LockPlayerFieldControls();
    return TRUE;
}

void DebugMenu_ShowContestWinnerInfo(u32 winnerNumber)
{
    DebugMenu_DrawContestWinnerInfo(winnerNumber);
}

u8 DebugMenu_AllBadges(void)
{
    FlagSet(FLAG_BADGE01_GET);
    FlagSet(FLAG_BADGE02_GET);
    FlagSet(FLAG_BADGE03_GET);
    FlagSet(FLAG_BADGE04_GET);
    FlagSet(FLAG_BADGE05_GET);
    FlagSet(FLAG_BADGE06_GET);
    FlagSet(FLAG_BADGE07_GET);
    FlagSet(FLAG_BADGE08_GET);
    CloseMenu();
    return TRUE;
}

u8 DebugMenu_TimeRecords(void)
{
    CloseMenu();
    CreateTask(Task_DebugDisplayRtcInfo, 80);
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_SetTime(void)
{
    CloseMenu();
    Debug_StartSetRtcTime();
    LockPlayerFieldControls();
    return TRUE;
}

const u8 gDebugText_MirageIslandRandomNumber[] = _("Miracle Island emerged\n"
                           "Random numbers:{STR_VAR_1}");

void DebugMenu_ShowMirageIslandRandomNumber(u16 randomNumber)
{
    ConvertIntToHexStringN(gStringVar1, randomNumber, STR_CONV_MODE_LEFT_ALIGN, 4);
    Menu_PrintTextWithStdFrame(gDebugText_MirageIslandRandomNumber);
}

#define tState      data[0]
#define tMirageRndH data[1]

void Task_DebugMenuEditMirageIslandRandomNumber(u8 taskId)
{
    s16 * data = gTasks[taskId].data;

    switch (tState)
    {
        case 0:
            tMirageRndH = VarGet(VAR_MIRAGE_RND_H);
            DebugMenu_ShowMirageIslandRandomNumber(tMirageRndH);
            tState++;
            break;
        case 1:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_DING_DONG);
                *GetVarPointer(VAR_MIRAGE_RND_H) = tMirageRndH;
                Menu_EraseScreen();
                DestroyTask(taskId);
                UnlockPlayerFieldControls();
            }
            else if (JOY_NEW(B_BUTTON))
            {
                Menu_EraseScreen();
                DestroyTask(taskId);
                UnlockPlayerFieldControls();
            }
            else if (DebugMenu_AdjustValue(&tMirageRndH, 0, 0xFFFF, gMain.newAndRepeatedKeys) == TRUE)
                DebugMenu_ShowMirageIslandRandomNumber(tMirageRndH);
            break;
    }
}

#undef tState
#undef tMirageRndH

u8 DebugMenu_OpenMirageIslandRandomNumberEditor(void)
{
    CloseMenu();
    CreateTask(Task_DebugMenuEditMirageIslandRandomNumber, 80);
    LockPlayerFieldControls();
    return TRUE;
}

bool8 DebugMenu_HandleGameClearFlagToggle(void)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        if (!FlagGet(FLAG_SYS_GAME_CLEAR))
        {
            FlagSet(FLAG_SYS_GAME_CLEAR);
            DebugMenu_DrawOnOffToggle(0);
        }
        else
        {
            FlagClear(FLAG_SYS_GAME_CLEAR);
            DebugMenu_DrawOnOffToggle(1);
        }
    }
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

u8 DebugMenu_ToggleClearFlag(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawOnOffToggle(FlagGet(FLAG_SYS_GAME_CLEAR) ^ TRUE);
    gMenuCallback = DebugMenu_HandleGameClearFlagToggle;
    return FALSE;
}

bool8 DebugMenu_HandleWeatherEventsToggle(void)
{
    switch (DebugMenu_HandleOnOffToggle(FlagGet(FLAG_SYS_WEATHER_CTRL)))
    {
        case FALSE:
            FlagClear(FLAG_SYS_WEATHER_CTRL);
            return FALSE;
        case TRUE:
            FlagSet(FLAG_SYS_WEATHER_CTRL);
            return FALSE;
        case -1:
            return TRUE;
    }
    return FALSE;
}

u8 DebugMenu_OpenWeatherEvents(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawOnOffToggle(FlagGet(FLAG_SYS_WEATHER_CTRL) ? FALSE : TRUE);
    gMenuCallback = DebugMenu_HandleWeatherEventsToggle;
    return FALSE;
}

bool8 DebugMenu_HandleMysteryEventToggle(void)
{
    switch (DebugMenu_HandleOnOffToggle(IsMysteryEventEnabled()))
    {
        case FALSE:
            DisableMysteryEvent();
            return FALSE;
        case TRUE:
            EnableMysteryEvent();
            return FALSE;
        case -1:
            return TRUE;
    }
    return FALSE;
}

u8 DebugMenu_OpenMysteryEvent(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawOnOffToggle(IsMysteryEventEnabled() ? FALSE : TRUE);
    gMenuCallback = DebugMenu_HandleMysteryEventToggle;
    return FALSE;
}

const u8 gDebugText_GameStatValue[] = _("{STR_VAR_1}:{STR_VAR_2}\n"
                           "{STR_VAR_3}");
const u8 gDebugText_UnusedGameStat[] = DTR("みしよう　データ", "Unused data");
const u8 gDebugText_GameStatView[] = _("Confirmation");
const u8 gDebugText_GameStatSetNearMax[] = _("Max-1 set");
const u8 gDebugText_GameStatClear[] = _("Zero clear");
const u8 gDebugText_GameStatSavedGames[] = DTR("レポート", "SAVES");
const u8 gDebugText_GameStatFirstHallOfFamePlayTime[] = DTR("クリア　じかん", "Clear time");
const u8 gDebugText_GameStatStartedTrends[] = DTR("りゅうこう　さくせい", "TRENDS created");
const u8 gDebugText_GameStatPlantedBerries[] = DTR("きのみを　うえたかいすう", "BERRIES planted");
const u8 gDebugText_GameStatTradedBikes[] = DTR("じてんしゃこうかん", "BIKE swaps");
const u8 gDebugText_GameStatSteps[] = DTR("ほすう", "Steps");
const u8 gDebugText_GameStatInterviews[] = DTR("インタビュー", "INTERVIEWS");
const u8 gDebugText_GameStatTotalBattles[] = DTR("バトル", "BATTLES");
const u8 gDebugText_GameStatWildBattles[] = DTR("やせいバトル", "Wild BATTLES");
const u8 gDebugText_GameStatTrainerBattles[] = DTR("トレーナーバトル", "TRAINER BATTLES");
const u8 gDebugText_GameStatEnteredHallOfFame[] = DTR("でんどういり", "HALL of FAME times");
const u8 gDebugText_GameStatPokemonCaptures[] = DTR("ポケモンほかく", "POKéMON caught");
const u8 gDebugText_GameStatFishingEncounters[] = DTR("つった　かいすう", "Times fished");
const u8 gDebugText_GameStatHatchedEggs[] = DTR("タマゴかえった", "EGGS hatched");
const u8 gDebugText_GameStatEvolvedPokemon[] = DTR("しんかした", "Evolutions");
const u8 gDebugText_GameStatUsedPokecenter[] = DTR("ポケセン　かいふく", "{PKMN} Center heals");
const u8 gDebugText_GameStatRestedAtHome[] = DTR("じたく　かいふく", "Home heals");
const u8 gDebugText_GameStatEnteredSafariZone[] = DTR("サファリ　りよう", "SAFARI times");
const u8 gDebugText_GameStatUsedCut[] = DTR("ひでん:いあいぎり", "HM: CUT");
const u8 gDebugText_GameStatUsedRockSmash[] = DTR("ひでん:いわくだき", "HM: ROCK SMASH");
const u8 gDebugText_GameStatMovedSecretBase[] = DTR("きち　ひっこし", "BASE relocations");
const u8 gDebugText_GameStatPokemonTrades[] = DTR("つうしんこうかん", "LINK TRADES");
const u8 gDebugText_GameStatLinkBattles[] = DTR("つうしんたいせん", "LINK BATTLES");
const u8 gDebugText_GameStatLinkBattleWins[] = DTR("つうしん　かち", "LINK WINS");
const u8 gDebugText_GameStatLinkBattleLosses[] = DTR("つうしん　まけ", "LINK LOSSES");
const u8 gDebugText_GameStatLinkBattleDraws[] = DTR("つうしん　ひきわけ", "LINK TIES");
// Idiot counter?
const u8 gDebugText_GameStatUsedSplash[] = DTR("わざ:はねる", "Move: SPLASH");
const u8 gDebugText_GameStatUsedStruggle[] = DTR("わざ:わるあがき", "Move: STRUGGLE");
const u8 gDebugText_GameStatSlotJackpots[] = DTR("スロットおおあたりかいすう", "SLOTS jackpots");
const u8 gDebugText_GameStatConsecutiveRouletteWins[] = DTR("ルーレット　れんしょう", "ROULETTE streak");
const u8 gDebugText_GameStatEnteredBattleTower[] = DTR("バトルタワー", "BATTLE TOWER");
const u8 gDebugText_GameStatBattleTowerWins[] = DTR("バトルタワーかち", "BATTLE TOWER wins");
const u8 gDebugText_GameStatBattleTowerBestStreak[] = DTR("バトルタワーれんしょう", "BATTLE TOWER streak");
const u8 gDebugText_GameStatPokeblocks[] = DTR("ポロックさくせい", "{POKEBLOCK}s created");
const u8 gDebugText_GameStatPokeblocksWithFriends[] = DTR("つうしんでポロックつくった", "LINK {POKEBLOCK}s made");
const u8 gDebugText_GameStatWonLinkContest[] = DTR("つうしんコンテストかち", "LINK CONTEST wins");
const u8 gDebugText_GameStatEnteredContest[] = DTR("CPUコンテストさんか", "CPU CONTEST entries");
const u8 gDebugText_GameStatWonContest[] = DTR("CPUコンテストかち", "CPU CONTEST wins");
const u8 gDebugText_GameStatShopped[] = DTR("かいもの", "Shopping");
const u8 gDebugText_GameStatUsedItemfinder[] = DTR("ダウジングマシン", "ITEMFINDER");
const u8 gDebugText_GameStatGotRainedOn[] = DTR("あめふり", "Rained");
const u8 gDebugText_GameStatCheckedPokedex[] = DTR("ずかんをみた", "POKéDEX reads");
const u8 gDebugText_GameStatReceivedRibbons[] = DTR("リボン　もらった", "RIBBONS awarded");
const u8 gDebugText_GameStatJumpedDownLedges[] = DTR("だんさ　とびおり", "Ledge hops");
const u8 gDebugText_GameStatWatchedTv[] = DTR("TVを　みた", "Watched TV");
const u8 gDebugText_GameStatCheckedClock[] = DTR("とけいを　みた", "Checked CLOCK");
const u8 gDebugText_GameStatWonPokemonLottery[] = DTR("くじが　あたった", "LOTTERY wins");
const u8 gDebugText_GameStatUsedDaycare[] = DTR("ポケモンあずけた", "POKéMON DAYCARE uses");
const u8 gDebugText_GameStatRodeCableCar[] = DTR("ロープウェイりよう", "CABLE CAR uses");
const u8 gDebugText_GameStatEnteredHotSprings[] = DTR("おんせん　はいった", "HOT SPRING uses");

const struct {
    u32 maxVal;
    const u8 * name;
} gDebugGameStatInfo[NUM_GAME_STATS] = {
    [GAME_STAT_SAVED_GAME]                = {0xFFFFFF, gDebugText_GameStatSavedGames},
    [GAME_STAT_FIRST_HOF_PLAY_TIME]       = {(999 << 16) | ((MINUTES_PER_HOUR - 1) << 8) | (SECONDS_PER_MINUTE - 1), gDebugText_GameStatFirstHallOfFamePlayTime},
    [GAME_STAT_STARTED_TRENDS]            = {0xFFFFFF, gDebugText_GameStatStartedTrends},
    [GAME_STAT_PLANTED_BERRIES]           = {0xFFFFFF, gDebugText_GameStatPlantedBerries},
    [GAME_STAT_TRADED_BIKES]              = {0xFFFFFF, gDebugText_GameStatTradedBikes},
    [GAME_STAT_STEPS]                     = {0xFFFFFF, gDebugText_GameStatSteps},
    [GAME_STAT_GOT_INTERVIEWED]           = {0xFFFFFF, gDebugText_GameStatInterviews},
    [GAME_STAT_TOTAL_BATTLES]             = {0xFFFFFF, gDebugText_GameStatTotalBattles},
    [GAME_STAT_WILD_BATTLES]              = {0xFFFFFF, gDebugText_GameStatWildBattles},
    [GAME_STAT_TRAINER_BATTLES]           = {0xFFFFFF, gDebugText_GameStatTrainerBattles},
    [GAME_STAT_ENTERED_HOF]               = {     999, gDebugText_GameStatEnteredHallOfFame},
    [GAME_STAT_POKEMON_CAPTURES]          = {0xFFFFFF, gDebugText_GameStatPokemonCaptures},
    [GAME_STAT_FISHING_ENCOUNTERS]        = {0xFFFFFF, gDebugText_GameStatFishingEncounters},
    [GAME_STAT_HATCHED_EGGS]              = {0xFFFFFF, gDebugText_GameStatHatchedEggs},
    [GAME_STAT_EVOLVED_POKEMON]           = {0xFFFFFF, gDebugText_GameStatEvolvedPokemon},
    [GAME_STAT_USED_POKECENTER]           = {0xFFFFFF, gDebugText_GameStatUsedPokecenter},
    [GAME_STAT_RESTED_AT_HOME]            = {0xFFFFFF, gDebugText_GameStatRestedAtHome},
    [GAME_STAT_ENTERED_SAFARI_ZONE]       = {0xFFFFFF, gDebugText_GameStatEnteredSafariZone},
    [GAME_STAT_USED_CUT]                  = {0xFFFFFF, gDebugText_GameStatUsedCut},
    [GAME_STAT_USED_ROCK_SMASH]           = {0xFFFFFF, gDebugText_GameStatUsedRockSmash},
    [GAME_STAT_MOVED_SECRET_BASE]         = {0xFFFFFF, gDebugText_GameStatMovedSecretBase},
    [GAME_STAT_POKEMON_TRADES]            = {0xFFFFFF, gDebugText_GameStatPokemonTrades},
    [GAME_STAT_LINK_BATTLES]              = {0xFFFFFF, gDebugText_GameStatLinkBattles},
    [GAME_STAT_LINK_BATTLE_WINS]          = {    9999, gDebugText_GameStatLinkBattleWins},
    [GAME_STAT_LINK_BATTLE_LOSSES]        = {    9999, gDebugText_GameStatLinkBattleLosses},
    [GAME_STAT_LINK_BATTLE_DRAWS]         = {    9999, gDebugText_GameStatLinkBattleDraws},
    [GAME_STAT_USED_SPLASH]               = {0xFFFFFF, gDebugText_GameStatUsedSplash},
    [GAME_STAT_USED_STRUGGLE]             = {0xFFFFFF, gDebugText_GameStatUsedStruggle},
    [GAME_STAT_SLOT_JACKPOTS]             = {0xFFFFFF, gDebugText_GameStatSlotJackpots},
    [GAME_STAT_CONSECUTIVE_ROULETTE_WINS] = {0xFFFFFF, gDebugText_GameStatConsecutiveRouletteWins},
    [GAME_STAT_ENTERED_BATTLE_TOWER]      = {0xFFFFFF, gDebugText_GameStatEnteredBattleTower},
    [GAME_STAT_BATTLE_TOWER_WINS]         = {     0x0, gDebugText_GameStatBattleTowerWins},
    [GAME_STAT_BATTLE_TOWER_BEST_STREAK]  = {     0x0, gDebugText_GameStatBattleTowerBestStreak},
    [GAME_STAT_POKEBLOCKS]                = {0xFFFFFF, gDebugText_GameStatPokeblocks},
    [GAME_STAT_POKEBLOCKS_WITH_FRIENDS]   = {0xFFFFFF, gDebugText_GameStatPokeblocksWithFriends},
    [GAME_STAT_WON_LINK_CONTEST]          = {0xFFFFFF, gDebugText_GameStatWonLinkContest},
    [GAME_STAT_ENTERED_CONTEST]           = {0xFFFFFF, gDebugText_GameStatEnteredContest},
    [GAME_STAT_WON_CONTEST]               = {0xFFFFFF, gDebugText_GameStatWonContest},
    [GAME_STAT_SHOPPED]                   = {0xFFFFFF, gDebugText_GameStatShopped},
    [GAME_STAT_USED_ITEMFINDER]           = {0xFFFFFF, gDebugText_GameStatUsedItemfinder},
    [GAME_STAT_GOT_RAINED_ON]             = {0xFFFFFF, gDebugText_GameStatGotRainedOn},
    [GAME_STAT_CHECKED_POKEDEX]           = {0xFFFFFF, gDebugText_GameStatCheckedPokedex},
    [GAME_STAT_RECEIVED_RIBBONS]          = {0xFFFFFF, gDebugText_GameStatReceivedRibbons},
    [GAME_STAT_JUMPED_DOWN_LEDGES]        = {0xFFFFFF, gDebugText_GameStatJumpedDownLedges},
    [GAME_STAT_WATCHED_TV]                = {0xFFFFFF, gDebugText_GameStatWatchedTv},
    [GAME_STAT_CHECKED_CLOCK]             = {0xFFFFFF, gDebugText_GameStatCheckedClock},
    [GAME_STAT_WON_POKEMON_LOTTERY]       = {0xFFFFFF, gDebugText_GameStatWonPokemonLottery},
    [GAME_STAT_USED_DAYCARE]              = {0xFFFFFF, gDebugText_GameStatUsedDaycare},
    [GAME_STAT_RODE_CABLE_CAR]            = {0xFFFFFF, gDebugText_GameStatRodeCableCar},
    [GAME_STAT_ENTERED_HOT_SPRINGS]       = {0xFFFFFF, gDebugText_GameStatEnteredHotSprings},
};

void DebugMenu_PrintGameStat(u16 gameStat)
{
    u32 statValue = GetGameStat(gameStat);

    ConvertIntToDecimalStringN(gStringVar1, gameStat, STR_CONV_MODE_LEADING_ZEROS, 2);
    StringCopy(gStringVar2, gDebugGameStatInfo[gameStat].name);
    if (gDebugGameStatInfo[gameStat].maxVal == 0)
        StringCopy(gStringVar3, gDebugText_UnusedGameStat);
    else if (gameStat != GAME_STAT_FIRST_HOF_PLAY_TIME)
        ConvertIntToDecimalStringN(gStringVar3, statValue, STR_CONV_MODE_RIGHT_ALIGN, 10);
    else
    {
        ConvertIntToDecimalStringN(gStringVar3, HIHALF(statValue), STR_CONV_MODE_RIGHT_ALIGN, 3);
        gStringVar3[3] = CHAR_COLON;
        ConvertIntToDecimalStringN(gStringVar3 + 4, (statValue >> 8) & 0xff, STR_CONV_MODE_LEADING_ZEROS, 2);
        gStringVar3[6] = CHAR_COLON;
        ConvertIntToDecimalStringN(gStringVar3 + 7, statValue & 0xff, STR_CONV_MODE_LEADING_ZEROS, 2);
    }
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gDebugText_GameStatValue, 2, 15);
}

#define tState    data[0]
#define tGameStat data[1]

bool32 DebugMenu_HandleGameStatInput(u8 taskId)
{
    s16 * data = gTasks[taskId].data;

    switch (tState)
    {
        case 0:
            DebugMenu_PrintGameStat(tGameStat);
            tState++;
            return FALSE;
        case 1:
            if (JOY_NEW(A_BUTTON))
            {
                tState--;
                return TRUE;
            }
            if (JOY_NEW(B_BUTTON))
            {
                tState++;
                return FALSE;
            }
            if (JOY_REPEAT(DPAD_UP))
            {
                tGameStat++;
                if (tGameStat == NUM_GAME_STATS)
                    tGameStat = 0;
            }
            else if (JOY_REPEAT(DPAD_DOWN))
            {
                tGameStat--;
                if (tGameStat < 0)
                    tGameStat = NUM_GAME_STATS - 1;
            }
            else
                return FALSE;
            DebugMenu_PrintGameStat(tGameStat);
            return FALSE;
        case 2:
            Menu_EraseScreen();
            UnlockPlayerFieldControls();
            DestroyTask(taskId);
            return FALSE;
    }
    return FALSE;
}

void Task_DebugMenuViewGameStats(u8 taskId)
{
    DebugMenu_HandleGameStatInput(taskId);
}

void Task_DebugMenuSetGameStatNearMax(u8 taskId)
{
    if (DebugMenu_HandleGameStatInput(taskId))
    {
        u8 gameStat = gTasks[taskId].tGameStat;
        if (gDebugGameStatInfo[gameStat].maxVal != 0)
        {
            SetGameStat(gameStat, gDebugGameStatInfo[gameStat].maxVal - 1);
            PlaySE(SE_PIN);
        }
    }
}

void Task_DebugMenuClearGameStat(u8 taskId)
{
    if (DebugMenu_HandleGameStatInput(taskId))
    {
        u8 gameStat = gTasks[taskId].tGameStat;
        if (gDebugGameStatInfo[gameStat].maxVal != 0)
        {
            SetGameStat(gameStat, 0);
            PlaySE(SE_PIN);
        }
    }
}

#undef tState
#undef tGameStat

bool8 DebugMenu_OpenGameStatTask(TaskFunc taskFunc)
{
    CloseMenu();
    LockPlayerFieldControls();
    CreateTask(taskFunc, 80);
    return TRUE;
}

bool8 DebugMenu_OpenGameStatViewer(void)
{
    return DebugMenu_OpenGameStatTask(Task_DebugMenuViewGameStats);
}

bool8 DebugMenu_OpenGameStatNearMaxEditor(void)
{
    return DebugMenu_OpenGameStatTask(Task_DebugMenuSetGameStatNearMax);
}

bool8 DebugMenu_OpenGameStatClearEditor()
{
    return DebugMenu_OpenGameStatTask(Task_DebugMenuClearGameStat);
}

const struct MenuAction gDebugMenuGameStatActions[] = {
    {gDebugText_GameStatView, {.u8_void = DebugMenu_OpenGameStatViewer}},
    {gDebugText_GameStatSetNearMax, {.u8_void = DebugMenu_OpenGameStatNearMaxEditor}},
    {gDebugText_GameStatClear, {.u8_void = DebugMenu_OpenGameStatClearEditor}}
};

bool8 DebugMenu_HandleGameStatMenuInput()
{
    return DebugMenu_ProcessActionMenuInput(gDebugMenuGameStatActions);
}

u8 DebugMenu_OpenGameStatMenu()
{
    Menu_EraseScreen();
    DebugMenu_DrawActionMenu(gDebugMenuGameStatActions, 12, ARRAY_COUNT(gDebugMenuGameStatActions));
    gMenuCallback = DebugMenu_HandleGameStatMenuInput;
    return FALSE;
}

const u8 gDebugText_CellInfo[] = _("ATTR:{STR_VAR_1}　HEIGHT:{STR_VAR_3}\n"
                           "CODE:{STR_VAR_2}");

void DebugMenu_BuildCellInfoText(void)
{
    s16 x;
    s16 y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    gSpecialVar_Result = MapGridGetMetatileBehaviorAt(x, y);
    ConvertIntToHexStringN(gStringVar1, gSpecialVar_Result, STR_CONV_MODE_LEADING_ZEROS, 4);
    gSpecialVar_Result = MapGridGetMetatileIdAt(x, y);
    ConvertIntToHexStringN(gStringVar2, gSpecialVar_Result, STR_CONV_MODE_LEADING_ZEROS, 4);
    gSpecialVar_Result = MapGridGetElevationAt(x, y);
    ConvertIntToHexStringN(gStringVar3, gSpecialVar_Result, STR_CONV_MODE_LEADING_ZEROS, 4);
    StringExpandPlaceholders(gStringVar4, gDebugText_CellInfo);
}

#define tState data[0]

void Task_DebugMenuShowCellInfo(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
        case 0:
            Menu_DisplayDialogueFrame();
            gTasks[taskId].tState++;
            break;
        case 1:
            Menu_PrintText(gStringVar4, 2, 15);
            gTasks[taskId].tState++;
            break;
        case 2:
            if (JOY_NEW(A_BUTTON))
            {
                Menu_EraseScreen();
                UnlockPlayerFieldControls();
                DestroyTask(taskId);
            }
            break;
    }
}

#undef tState

u8 DebugMenu_CellInfo(void)
{
    CloseMenu();
    CreateTask(Task_DebugMenuShowCellInfo, 80);
    DebugMenu_BuildCellInfoText();
    LockPlayerFieldControls();
    return TRUE;
}

u8 DebugMenu_OpenBerryInfo(void)
{
    const u8 * berryInfo = Debug_BuildBerryTreeInfoString();
    if (berryInfo != NULL)
    {
        Menu_DrawStdWindowFrame(0, 0, 19, DISPLAY_TILE_HEIGHT - 1);
        Menu_PrintText(berryInfo, 1, 1);
        gMenuCallback = DebugMenu_CloseMessageOnA;
        return FALSE;
    }
    CloseMenu();
    return TRUE;
}

const u8 gDebugText_BattleTowerLevelAndStage[] = DTR("レベル　　ステージ", "TOWER level stage");

void DebugMenu_PrintBattleTowerStagePrompt(void)
{
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gDebugText_BattleTowerLevelAndStage, 4, 15);
}

void DebugMenu_PrintBattleTowerLevelMode(u16 levelMode)
{
    if (levelMode == BATTLE_TOWER_LVL_50)
        ConvertIntToDecimalStringN(gStringVar1, BATTLE_TOWER_MAX_LEVEL_50, STR_CONV_MODE_LEADING_ZEROS, 3);
    else
        ConvertIntToDecimalStringN(gStringVar1, MAX_LEVEL, STR_CONV_MODE_LEADING_ZEROS, 3);
    Menu_PrintText(gStringVar1, 4, 17);
}

void DebugMenu_PrintBattleTowerStage(u16 stage)
{
    ConvertIntToDecimalStringN(gStringVar1, stage, STR_CONV_MODE_LEADING_ZEROS, 4);
    Menu_PrintText(gStringVar1, 9, 17);
}

#define tLevelMode data[0]
#define tStage     data[1]

void Task_DebugMenuInitBattleTowerStageEditor(u8 taskId)
{
    s16 * data = gTasks[taskId].data;
    tLevelMode = BATTLE_TOWER_LVL_50;
    tStage = gSaveBlock2.battleTower.curStreakChallengesNum[BATTLE_TOWER_LVL_50];
    DebugMenu_PrintBattleTowerStagePrompt();
    DebugMenu_PrintBattleTowerLevelMode(tLevelMode);
    gTasks[taskId].func = Task_DebugMenuSelectBattleTowerLevel;
}

void Task_DebugMenuSelectBattleTowerLevel(u8 taskId)
{
    s16 * data = gTasks[taskId].data;
    if (JOY_NEW(DPAD_UP | DPAD_DOWN))
    {
        tLevelMode = tLevelMode == BATTLE_TOWER_LVL_50 ? BATTLE_TOWER_LVL_100 : BATTLE_TOWER_LVL_50;
        DebugMenu_PrintBattleTowerLevelMode(tLevelMode);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        tStage = gSaveBlock2.battleTower.curStreakChallengesNum[tLevelMode];
        DebugMenu_PrintBattleTowerStage(tStage);
        gTasks[taskId].func = Task_DebugMenuEditBattleTowerStage;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_DebugMenuCloseBattleTowerStageEditor;
    }
}

void Task_DebugMenuEditBattleTowerStage(u8 taskId)
{
    s16 * data = gTasks[taskId].data;
    if (DebugMenu_AdjustValue(&tStage, 0, 2000, gMain.newAndRepeatedKeys) == TRUE)
    {
        DebugMenu_PrintBattleTowerStage(tStage);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        gSaveBlock2.battleTower.curStreakChallengesNum[tLevelMode] = tStage;
        PlaySE(SE_DING_DONG);
        gTasks[taskId].func = Task_DebugMenuCloseBattleTowerStageEditor;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        DebugMenu_PrintBattleTowerStagePrompt();
        DebugMenu_PrintBattleTowerLevelMode(tLevelMode);
        gTasks[taskId].func = Task_DebugMenuSelectBattleTowerLevel;
    }
}

#undef tLevelMode
#undef tStage

void Task_DebugMenuCloseBattleTowerStageEditor(u8 taskId)
{
    Menu_EraseScreen();
    UnlockPlayerFieldControls();
    DestroyTask(taskId);
}

u8 DebugMenu_BattleTowerStages(void)
{
    CloseMenu();
    LockPlayerFieldControls();
    CreateTask(Task_DebugMenuInitBattleTowerStageEditor, 80);
    return TRUE;
}

const u8 gDebugText_PokeblockGroup[] = DTR("ポロック　グループ{STR_VAR_1}", "{POKEBLOCK} GROUP{STR_VAR_1}");

void DebugMenu_ShowPokeblockGroup(u16 group)
{
    ConvertIntToHexStringN(gStringVar1, group, STR_CONV_MODE_LEFT_ALIGN, 1);
    Menu_PrintTextWithStdFrame(gDebugText_PokeblockGroup);
}

const struct Pokeblock gDebugPokeblockFillTemplate[] = {
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_BLACK, 0x03, 0x03, 0x03, 0x03, 0x1e, 0x00},
    {PBLOCK_CLR_NONE}
};

void DebugMenu_FillPokeblockCase(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSaveBlock1.pokeblocks); i++)
    {
        if (gDebugPokeblockFillTemplate[i].color == PBLOCK_CLR_NONE) break;
        gSaveBlock1.pokeblocks[i] = gDebugPokeblockFillTemplate[i];
    }
}

#define tState          data[0]
#define tPokeblockGroup data[1]

void Task_DebugMenuSelectPokeblockGroup(u8 taskId)
{
    s16 * data = gTasks[taskId].data;

    switch (tState)
    {
        case 0:
            DebugMenu_ShowPokeblockGroup(tPokeblockGroup);
            tState++;
            break;
        case 1:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_DING_DONG);
                Menu_EraseScreen();
                DestroyTask(taskId);
                UnlockPlayerFieldControls();
                DebugMenu_FillPokeblockCase();
            }
            else if (JOY_NEW(B_BUTTON))
            {
                Menu_EraseScreen();
                DestroyTask(taskId);
                UnlockPlayerFieldControls();
            }
            else if (DebugMenu_AdjustValue(&tPokeblockGroup, 0, 4, gMain.newAndRepeatedKeys) == TRUE)
            {
                DebugMenu_ShowPokeblockGroup(tPokeblockGroup);
            }
            break;
    }
}

#undef tState
#undef tPokeblockGroup

u8 DebugMenu_OpenPokeblockCaseTest()
{
    CloseMenu();
    CreateTask(Task_DebugMenuSelectPokeblockGroup, 80);
    LockPlayerFieldControls();
    return TRUE;
}

const u8 gDebugText_WriteToFlash[] = _("write to flash");
const u8 gDebugText_ReadFromFlash[] = _("read from flash");

const struct MenuAction gDebugMenuFlashTestActions[] = {
    {gDebugText_WriteToFlash, {.u8_void = DebugMenu_PromptFlashWrite}},
    {gDebugText_ReadFromFlash, {.u8_void = DebugMenu_ReadFlashToSharedMem}}
};

const u8 gDebugText_FlashWritePrompt[] = _("Press A, begin to write\n"
                           "Press B, cancel");

bool8 DebugMenu_PromptFlashWrite(void)
{
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gDebugText_FlashWritePrompt, 2, 15);
    gMenuCallback = DebugMenu_HandleFlashWritePrompt;
    return FALSE;
}

bool8 DebugMenu_HandleFlashWritePrompt(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        gMenuCallback = DebugMenu_WriteSharedMemToFlash;
        return FALSE;
    }
    if (JOY_NEW(B_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

const u8 gDebugText_FlashWriteSuccess[] = DTR("かきこみ　せいこう", "Write successful");
const u8 gDebugText_FlashReadSuccess[] = DTR("よみこみせいこう", "Read successful");
const u8 gDebugText_FlashWriteFailure[] = DTR("かきこみ　しっぱい", "Writing failed");
const u8 gDebugText_FlashReadFailure[] = DTR("よみこみ　しっぱい", "Reading failed");

bool8 DebugMenu_WriteSharedMemToFlash(void)
{
    if (DebugMenu_ProgramFlashSectorsWithSoundVSyncOff(0, gSharedMem, SECTORS_COUNT * SECTOR_SIZE) == TRUE)
        StringCopy(gStringVar4, gDebugText_FlashWriteSuccess);
    else
        StringCopy(gStringVar4, gDebugText_FlashWriteFailure);
    gMenuCallback = DebugMenu_ShowFlashOperationResult;
    return FALSE;
}

bool8 DebugMenu_ReadFlashToSharedMem(void)
{
    u8 * dest = gSharedMem;
    u8 i;

    for (i = 0; i < SECTORS_COUNT; i++)
    {
        DebugMenu_ReadFlashSector(i, dest, SECTOR_SIZE);
        dest += SECTOR_SIZE;
    }
    StringCopy(gStringVar4, gDebugText_FlashReadSuccess);
    gMenuCallback = DebugMenu_ShowFlashOperationResult;
    return FALSE;
}

bool8 DebugMenu_ShowFlashOperationResult(void)
{
    Menu_DisplayDialogueFrame();
    Menu_PrintText(gStringVar4, 2, 15);
    gMenuCallback = DebugMenu_CloseFlashOperationResult;
    return FALSE;
}

bool8 DebugMenu_CloseFlashOperationResult(void)
{
    if (JOY_NEW(A_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

u8 DebugMenu_MeTooBackupMan(void)
{
    Menu_EraseScreen();
    DebugMenu_DrawActionMenu(gDebugMenuFlashTestActions, 12, ARRAY_COUNT(gDebugMenuFlashTestActions));
    gMenuCallback = DebugMenu_HandleFlashTestMenuInput;
    return FALSE;
}

bool8 DebugMenu_HandleFlashTestMenuInput()
{
    return DebugMenu_ProcessActionMenuInput(gDebugMenuFlashTestActions);
}

bool32 DebugMenu_ProgramFlashSectors(u16 sector, u8 * source, u32 size)
{
    while (TRUE)
    {
        if (ProgramFlashSectorAndVerify(sector, source))
            return FALSE;
        if (size <= SECTOR_SIZE)
            break;
        size -= SECTOR_SIZE;
        source += SECTOR_SIZE;
        sector++;
    }
    return TRUE;
}

bool32 DebugMenu_ProgramFlashSectorsWithSoundVSyncOff(u8 firstSector, u8 * source, u32 size)
{
    bool32 result;
    m4aSoundVSyncOff();
    result = DebugMenu_ProgramFlashSectors(firstSector, source, size);
    m4aSoundVSyncOn();
    return result;
}

void DebugMenu_ReadFlashSector(u8 sector, u8 * dest, u32 size)
{
    ReadFlash(sector, 0, dest, size);
}

struct DebugPlayTimeField {
    u16 minValue;
    u16 maxValue;
    u8 cursorX;
    u8 taskDataIndex;
};

const struct DebugPlayTimeField gDebugPlayTimeFieldInfo[] = {
    {0, 999, 2, 1},
    {0, MINUTES_PER_HOUR - 1, 6, 2},
    {0, SECONDS_PER_MINUTE - 1, 9, 3}
};

#define tSelection data[0]
#define tHours     data[1]
#define tMinutes   data[2]
#define tSeconds   data[3]

void DebugMenu_DrawPlayTimeCursor(s16 *data)
{
    Menu_BlankWindowRect(2, 15, 22, 16);
    Menu_PrintChar(CHAR_V, gDebugPlayTimeFieldInfo[tSelection].cursorX, 15);
}

void DebugMenu_DrawPlayTime(s16 *data)
{
    ConvertIntToDecimalStringN(gStringVar1, tHours, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Menu_PrintText(gStringVar1, 2, 17);
    Menu_PrintChar(CHAR_COLON, 5, 17);
    ConvertIntToDecimalStringN(gStringVar1, tMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(gStringVar1, 6, 17);
    Menu_PrintChar(CHAR_COLON, 8, 17);
    ConvertIntToDecimalStringN(gStringVar1, tSeconds, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(gStringVar1, 9, 17);
}

void Task_DebugMenuInitPlayTimeEditor(u8 taskId)
{
    s16 * data = gTasks[taskId].data;

    tSelection = 0;
    tHours = gSaveBlock2.playTimeHours;
    tMinutes = gSaveBlock2.playTimeMinutes;
    tSeconds = gSaveBlock2.playTimeSeconds;

    Menu_DisplayDialogueFrame();
    DebugMenu_DrawPlayTime(data);
    DebugMenu_DrawPlayTimeCursor(data);
    gTasks[taskId].func = Task_DebugMenuEditPlayTime;
}

void Task_DebugMenuEditPlayTime(u8 taskId)
{
    s16 * data = gTasks[taskId].data;

    if (JOY_NEW(A_BUTTON))
    {
        gSaveBlock2.playTimeHours = tHours;
        gSaveBlock2.playTimeMinutes = tMinutes;
        gSaveBlock2.playTimeSeconds = tSeconds;
        PlaySE(SE_DING_DONG);
        gTasks[taskId].func = Task_DebugMenuClosePlayTimeEditor;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_DebugMenuClosePlayTimeEditor;
    }
    else if (JOY_NEW(DPAD_LEFT))
    {
        if ((u16)tSelection > 0)
        {
            tSelection--;
            DebugMenu_DrawPlayTimeCursor(data);
        }
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        if ((u16)tSelection < (s32)ARRAY_COUNT(gDebugPlayTimeFieldInfo) - 1)
        {
            tSelection++;
            DebugMenu_DrawPlayTimeCursor(data);
        }
    }
    else
    {
        const struct DebugPlayTimeField *field = gDebugPlayTimeFieldInfo + tSelection;
        if (DebugMenu_AdjustValue(data + field->taskDataIndex, field->minValue, field->maxValue, gMain.newAndRepeatedKeys) == TRUE)
            DebugMenu_DrawPlayTime(data);
    }
}

#undef tSelection
#undef tHours
#undef tMinutes
#undef tSeconds

void Task_DebugMenuClosePlayTimeEditor(u8 taskId)
{
    Menu_EraseScreen();
    UnlockPlayerFieldControls();
    DestroyTask(taskId);
}

u8 DebugMenu_OpenPlayTimeEditor(void)
{
    CloseMenu();
    CreateTask(Task_DebugMenuInitPlayTimeEditor, 80);
    LockPlayerFieldControls();
    return TRUE;
}

#if (ENGLISH && REVISION == 0)
const u8 gDebugText_MurakawaPrompt[] = _("switch DISP mode");
#else
const u8 gDebugText_MurakawaPrompt[] = _("Set FLASH ERR");
#endif

#define tState data[0]

void Task_DebugMenuMurakawa(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
        case 0:
#if (ENGLISH && REVISION == 0)
            gDebugTextModeDisplaySuspended = TRUE;
#else
            gDebugForceFlashError = FALSE;
#endif
            Menu_DisplayDialogueFrame();
            gTasks[taskId].tState++;
            break;
        case 1:
            Menu_PrintText(gDebugText_MurakawaPrompt, 4, 15);
            DisplayYesNoMenu(20, 8, 1);
            gTasks[taskId].tState++;
            break;
        case 2:
            switch (Menu_ProcessYesNoInputNoWrap())
            {
                case MENU_NOTHING_CHOSEN:
                    return;
                case 0:
#if (ENGLISH && REVISION == 0)
                    gDebugTextModeDisplayEnabled = TRUE;
#else
                    gDebugForceFlashError = TRUE;
#endif
                    break;
                default:
#if (ENGLISH && REVISION == 0)
                    gDebugTextModeDisplayEnabled = FALSE;
#else
                    gDebugForceFlashError = FALSE;
#endif
                    break;
            }
#if (ENGLISH && REVISION == 0)
            gDebugTextModeDisplaySuspended = FALSE;
#endif
            Menu_EraseScreen();
            UnlockPlayerFieldControls();
            DestroyTask(taskId);
            break;
    }
}

#undef tState

u8 DebugMenu_OpenMurakawa(void)
{
    CloseMenu();
    CreateTask(Task_DebugMenuMurakawa, 80);
    LockPlayerFieldControls();
    return TRUE;
}

#if !(ENGLISH && REVISION == 0)
const u8 gDebugText_KiwaFontTest[] = _(
#if !ENGLISH
    "abcde;　abcde:　ABCDE;　ABCDE:\p"
#endif
    "Tableaux　des　verbes　du　2{SUPER_E}　groupe.\p"
    "La1{SUPER_RE}　chose　à apprendre　c'est　de　lire.\p"
    "Tableaux　des　verbes　du　1{SUPER_ER}　groupe.\p"
    "“あいうえおかきくけコさしすせそたちつてとな”\n"
    "<にぬネのはひふへほマみむめもやゆよらりるれろわャッ>\p"
#if ITALIAN
    "をんゃゅょアイウエ{POKE}{MELLA}サシスルレロワ,");
#else
    "をんゃゅょアイウエオカキクケサシスルレロワ,");
#endif

#define tState data[0]

void Task_DebugMenuShowKiwaFontTest(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
        case 0:
            Menu_DisplayDialogueFrame();
            gTasks[taskId].tState++;
            break;
        case 1:
            MenuPrintMessage(gDebugText_KiwaFontTest, 2, 15);
            gTasks[taskId].tState++;
            break;
        case 2:
            if (Menu_UpdateWindowText() && JOY_NEW(A_BUTTON))
            {
                Menu_EraseScreen();
                UnlockPlayerFieldControls();
                DestroyTask(taskId);
            }
            break;
    }
}

#undef tState

u8 DebugMenu_OpenKiwa(void)
{
    CloseMenu();
    CreateTask(Task_DebugMenuShowKiwaFontTest, 80);
    LockPlayerFieldControls();
    // return TRUE;
}
#endif

#endif
