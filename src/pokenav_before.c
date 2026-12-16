#include "global.h"
#include "constants/rgb.h"
#include "main.h"
#include "pokenav.h"
#include "ewram.h"
#include "battle.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "graphics.h"
#include "constants/flags.h"
#include "landmark.h"
#include "link.h"
#include "menu.h"
#include "menu_specialized.h"
#include "overworld.h"
#include "palette.h"
#include "region_map.h"
#include "constants/songs.h"
#include "string_util.h"
#include "strings.h"
#include "sound.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "scanline_effect.h"
#include "pokemon_storage_system.h"
#include "pokemon_summary_screen.h"
#include "constants/game_stat.h"
#include "pokemon.h"

enum {
    POKENAV_SCREEN_MENU,
    POKENAV_SCREEN_REGION_MAP,
    POKENAV_SCREEN_CONDITION_GRAPH,
    POKENAV_SCREEN_RIBBONS_SUMMARY,
    POKENAV_SCREEN_MON_LIST,
    POKENAV_SCREEN_TRAINER_EYES,
};

static void InitPokenavResources(void);
static void VBlankCB_Pokenav(void);
static void CB2_Pokenav(void);
static void HandleRegionMapInput(void);
static void HandleConditionMenuInput(void);
static void HandleConditionSearchMenuInput(void);
static void HandleConditionSearchInput(void);
static void HandleRibbonsMonListInput(void);
static void RibbonsMonMenu_ReturnToMainMenu(void);
static void RibbonsSummaryHandleInput(void);
static bool8 UpdateMenuCursorPos(void);

static void (*sPokenavCallbackBeforeLinkWait)(void);

struct PokenavState *const gPokenavState = (struct PokenavState *)gSharedMem;

u8 *const gPokenavTileBuffer = gTileBuffer;

const u16 gPokenavMessageBox_Pal[] = INCGFX_U16("graphics/pokenav/message.pal", ".gbapal");

const u8 gPokenavMessageBox_Gfx[] = INCGFX_U8("graphics/pokenav/message.png", ".4bpp");
const u8 gPokenavMessageBox_Tilemap[] = INCGFX_U8("graphics/pokenav/message.bin", ".lz");
const u16 gPokenavBgDotsPal[] = INCGFX_U16("graphics/pokenav/bg_dots.pal", ".gbapal");

const u8 gPokenavBgDotsTiles[] = INCGFX_U8("graphics/pokenav/bg_dots.png", ".4bpp");
const u8 gPokenavBgDotsTilemap[] = INCGFX_U8("graphics/pokenav/bg_dots.bin", ".lz");
const u16 gMonFrame_Pal[] = INCBIN_U16("graphics/pokeblock/use_screen/mon_frame_pal.bin");

const u16 gPokenavRibbonsMonFrame_Pal[] = INCBIN_U16("graphics/pokenav/ribbons/mon_frame_pal.bin");

const u16 gUnknown_083E0164[] = INCBIN_U16("graphics/pokenav/83E0164.bin");//?

const u8 gPokenavOptions_Tilemap[] = INCBIN_U8("graphics/pokenav/options/options.bin");
const u8 gUsePokeblockNatureWin_Tilemap[] = INCBIN_U8("graphics/pokeblock/use_screen/nature.bin");
const u16 gConditionGraphData_Pal[] = INCGFX_U16("graphics/pokenav/condition/graph_data.pal", ".gbapal");
const u16 gMonRibbonListFramePal[] = INCGFX_U16("graphics/pokenav/ribbons/list_bg.pal", ".gbapal");

const u16 gConditionSearchResultFramePal[] = INCGFX_U16("graphics/pokenav/condition/search_results.png", ".gbapal");

const u16 gPokenavListBackground_Pal[] = INCGFX_U16("graphics/pokenav/list_background.pal", ".gbapal");

const u16 gUnknown_083E02D4[] =  INCBIN_U16("graphics/pokenav/83E02D4.bin");//?

const u8 gTrainerEyesList_Pal[] = INCGFX_U8("graphics/pokenav/trainereyes_list.pal", ".gbapal");
const u8 gTrainerEyesMisc_Pal[] = INCBIN_U8("graphics/pokenav/trainereyes_misc_pal.bin");

const u8 gTrainerEyesMisc_Gfx[] = INCGFX_U8("graphics/pokenav/trainereyes_misc.png", ".4bpp.lz");

const u8 gTrainerEyesRematchIcon_Tilemap[][4] =
{
    {0x80, 0x42, 0x82, 0x42},
};

const u8 gTrainerEyesBlankRematchIcon_Tilemap[][8] =
{
    {0x00, 0x40, 0x00, 0x40, 0x81, 0x42, 0x83, 0x42},
};

const u16 gPokenavRibbonsSummary_Pal[] = INCGFX_U16("graphics/pokenav/ribbons/summary.pal", ".gbapal");
const u16 gUnknown_083E03C8[] = INCBIN_U16("graphics/pokenav/83E03C8.bin");
const u8 gRibbonIconsSmall_Gfx[] = INCGFX_U8("graphics/pokenav/ribbons/icons.png", ".4bpp.lz");
const u16 gPokenavDeviceBgPal[] = INCGFX_U16("graphics/pokenav/device_outline.png", ".gbapal");
const u8 gPokenavDeviceBgTiles[] = INCGFX_U8("graphics/pokenav/device_outline.png", ".4bpp.lz", "-num_tiles 43");
const u8 gPokenavDeviceBgTilemap[] = INCGFX_U8("graphics/pokenav/device_outline_map.bin", ".lz");

#include "data/region_map/city_map_tilemaps.h"

#if GERMAN
#include "data/text/german/ribbon_descriptions.h"
#else
#include "data/text/ribbon_descriptions.h"
#endif

const u8 *const gRibbonDescriptionPointers[][2] =
{
    {gRibbonDescriptionPart1_Champion,      gRibbonDescriptionPart2_Champion},
    {gRibbonDescriptionPart1_CoolContest,   gRibbonDescriptionPart2_NormalRank},
    {gRibbonDescriptionPart1_CoolContest,   gRibbonDescriptionPart2_SuperRank},
    {gRibbonDescriptionPart1_CoolContest,   gRibbonDescriptionPart2_HyperRank},
    {gRibbonDescriptionPart1_CoolContest,   gRibbonDescriptionPart2_MasterRank},
    {gRibbonDescriptionPart1_BeautyContest, gRibbonDescriptionPart2_NormalRank},
    {gRibbonDescriptionPart1_BeautyContest, gRibbonDescriptionPart2_SuperRank},
    {gRibbonDescriptionPart1_BeautyContest, gRibbonDescriptionPart2_HyperRank},
    {gRibbonDescriptionPart1_BeautyContest, gRibbonDescriptionPart2_MasterRank},
    {gRibbonDescriptionPart1_CuteContest,   gRibbonDescriptionPart2_NormalRank},
    {gRibbonDescriptionPart1_CuteContest,   gRibbonDescriptionPart2_SuperRank},
    {gRibbonDescriptionPart1_CuteContest,   gRibbonDescriptionPart2_HyperRank},
    {gRibbonDescriptionPart1_CuteContest,   gRibbonDescriptionPart2_MasterRank},
    {gRibbonDescriptionPart1_SmartContest,  gRibbonDescriptionPart2_NormalRank},
    {gRibbonDescriptionPart1_SmartContest,  gRibbonDescriptionPart2_SuperRank},
    {gRibbonDescriptionPart1_SmartContest,  gRibbonDescriptionPart2_HyperRank},
    {gRibbonDescriptionPart1_SmartContest,  gRibbonDescriptionPart2_MasterRank},
    {gRibbonDescriptionPart1_ToughContest,  gRibbonDescriptionPart2_NormalRank},
    {gRibbonDescriptionPart1_ToughContest,  gRibbonDescriptionPart2_SuperRank},
    {gRibbonDescriptionPart1_ToughContest,  gRibbonDescriptionPart2_HyperRank},
    {gRibbonDescriptionPart1_ToughContest,  gRibbonDescriptionPart2_MasterRank},
    {gRibbonDescriptionPart1_Winning,       gRibbonDescriptionPart2_Winning},
    {gRibbonDescriptionPart1_Victory,       gRibbonDescriptionPart2_Victory},
    {gRibbonDescriptionPart1_Artist,        gRibbonDescriptionPart2_Artist},
    {gRibbonDescriptionPart1_Effort,        gRibbonDescriptionPart2_Effort},
};

#if GERMAN
#include "data/text/german/gift_ribbon_descriptions.h"
#else
#include "data/text/gift_ribbon_descriptions.h"
#endif

const u8 *const gGiftRibbonDescriptionPointers[][2] =
{
    {gGiftRibbonDescriptionPart1_2003RegionalTourney,   gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2003NationalTourney,   gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2003GlobalCup,         gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2003RegionalTourney,   gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2003NationalTourney,   gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2003GlobalCup,         gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2003RegionalTourney,   gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2003NationalTourney,   gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2003GlobalCup,         gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2004RegionalTourney,   gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2004NationalTourney,   gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2004GlobalCup,         gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2004RegionalTourney,   gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2004NationalTourney,   gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2004GlobalCup,         gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2004RegionalTourney,   gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2004NationalTourney,   gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2004GlobalCup,         gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2005RegionalTourney,   gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2005NationalTourney,   gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2005GlobalCup,         gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_2005RegionalTourney,   gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2005NationalTourney,   gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2005GlobalCup,         gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_2005RegionalTourney,   gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2005NationalTourney,   gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_2005GlobalCup,         gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_PokemonBattleCup,      gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_PokemonBattleCup,      gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_PokemonBattleCup,      gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_PokemonBattleCup,      gGiftRibbonDescriptionPart2_Participation},
    {gGiftRibbonDescriptionPart1_PokemonLeague,         gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_PokemonLeague,         gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_PokemonLeague,         gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_PokemonLeague,         gGiftRibbonDescriptionPart2_Participation},
    {gGiftRibbonDescriptionPart1_AdvanceCup,            gGiftRibbonDescriptionPart2_Champion},
    {gGiftRibbonDescriptionPart1_AdvanceCup,            gGiftRibbonDescriptionPart2_RunnerUp},
    {gGiftRibbonDescriptionPart1_AdvanceCup,            gGiftRibbonDescriptionPart2_Semifinalist},
    {gGiftRibbonDescriptionPart1_AdvanceCup,            gGiftRibbonDescriptionPart2_Participation},
    {gGiftRibbonDescriptionPart1_PokemonTournament,     gGiftRibbonDescriptionPart2_Participation2},
    {gGiftRibbonDescriptionPart1_PokemonEvent,          gGiftRibbonDescriptionPart2_Participation2},
    {gGiftRibbonDescriptionPart1_PokemonFestival,       gGiftRibbonDescriptionPart2_Participation2},
    {gGiftRibbonDescriptionPart1_DifficultyClearing,    gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_ClearingAllDifficulties, gGiftRibbonDescriptionPart2_ClearingAllDifficulties},
    {gGiftRibbonDescriptionPart1_100StraightWin,        gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_DarknessTower,         gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_RedTower,              gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_BlackironTower,        gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_FinalTower,            gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_LegendMaking,          gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_PokemonCenterTokyo,    gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_PokemonCenterOsaka,    gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_PokemonCenterNagoya,   gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_PokemonCenterNY,       gGiftRibbonDescriptionPart2_Commemorative},
    {gGiftRibbonDescriptionPart1_SummerHolidays,        gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_WinterHolidays,        gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_SpringHolidays,        gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_Evergreen,             gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_SpecialHoliday,        gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_HardWorker,            gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_LotsOfFriends,         gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_FullOfEnergy,          gGiftRibbonDescriptionPart2_EmptyString},
    {gGiftRibbonDescriptionPart1_LovedPokemon,          gGiftRibbonDescriptionPart2_LovedPokemon},
    {gGiftRibbonDescriptionPart1_LoveForPokemon,        gGiftRibbonDescriptionPart2_LoveForPokemon},
};

#if GERMAN
#include "data/text/german/trainer_eye_descriptions.h"
#else
#include "data/text/trainer_eye_descriptions.h"
#endif

const u8 *const gTrainerEyeDescriptions[TRAINER_EYES_COUNT] =
{
    [REMATCH_ROSE] = TrainerEyeDescription_AromaLady_Rose,
    [REMATCH_DUSTY] = TrainerEyeDescription_RuinManiac_Dusty,
    [REMATCH_LOLA] = TrainerEyeDescription_Tuber_Lola,
    [REMATCH_RICKY] = TrainerEyeDescription_Tuber_Ricky,
    [REMATCH_RITA_AND_SAM] = TrainerEyeDescription_SisAndBro_RitaAndSam,
    [REMATCH_BROOKE] = TrainerEyeDescription_Cooltrainer_Brooke,
    [REMATCH_WILTON] = TrainerEyeDescription_Cooltrainer_Wilton,
    [REMATCH_VALERIE] = TrainerEyeDescription_HexManiac_Valerie,
    [REMATCH_CINDY] = TrainerEyeDescription_Lady_Cindy,
    [REMATCH_JESSICA] = TrainerEyeDescription_Beauty_Jessica,
    [REMATCH_WINSTON] = TrainerEyeDescription_RichBoy_Winston,
    [REMATCH_STEVE] = TrainerEyeDescription_PokeManiac_Steve,
    [REMATCH_TONY] = TrainerEyeDescription_Swimmer_Tony,
    [REMATCH_NOB] = TrainerEyeDescription_BlackBelt_Nob,
    [REMATCH_DALTON] = TrainerEyeDescription_Guitarist_Dalton,
    [REMATCH_BERNIE] = TrainerEyeDescription_Kindler_Bernie,
    [REMATCH_ETHAN] = TrainerEyeDescription_Camper_Ethan,
    [REMATCH_JOHN_AND_JAY] = TrainerEyeDescription_OldCouple_JohnAndJay,
    [REMATCH_BRANDON] = TrainerEyeDescription_BugManiac_Brandon,
    [REMATCH_CAMERON] = TrainerEyeDescription_Psychic_Cameron,
    [REMATCH_JACKI] = TrainerEyeDescription_Psychic_Jacki,
    [REMATCH_WALTER] = TrainerEyeDescription_Gentleman_Walter,
    [REMATCH_KAREN] = TrainerEyeDescription_SchoolKid_Karen,
    [REMATCH_JERRY] = TrainerEyeDescription_SchoolKid_Jerry,
    [REMATCH_ANNA_AND_MEG] = TrainerEyeDescription_SrAndJr_AnnaAndMeg,
    [REMATCH_ISABEL] = TrainerEyeDescription_Pokefan_Isabel,
    [REMATCH_MIGUEL] = TrainerEyeDescription_Pokefan_Miguel,
    [REMATCH_TIMOTHY] = TrainerEyeDescription_Expert_Timothy,
    [REMATCH_SHELBY] = TrainerEyeDescription_Expert_Shelby,
    [REMATCH_CALVIN] = TrainerEyeDescription_Youngster_Calvin,
    [REMATCH_ELLIOT] = TrainerEyeDescription_Fisherman_Elliot,
    [REMATCH_ABIGAIL] = TrainerEyeDescription_Triathlete_Abigail,
    [REMATCH_BENJAMIN] = TrainerEyeDescription_Triathlete_Benjamin,
    [REMATCH_ISAIAH] = TrainerEyeDescription_Triathlete_Isaiah,
    [REMATCH_KATELYN] = TrainerEyeDescription_Triathlete_Katelyn,
    [REMATCH_MARIA] = TrainerEyeDescription_Triathlete_Maria,
    [REMATCH_DYLAN] = TrainerEyeDescription_Triathlete_Dylan,
    [REMATCH_NICOLAS] = TrainerEyeDescription_DragonTamer_Nicolas,
    [REMATCH_ROBERT] = TrainerEyeDescription_BirdKeeper_Robert,
    [REMATCH_LAO] = TrainerEyeDescription_NinjaBoy_Lao,
    [REMATCH_CYNDY] = TrainerEyeDescription_BattleGirl_Cyndy,
    [REMATCH_MADELINE] = TrainerEyeDescription_ParasolLady_Madeline,
    [REMATCH_JENNY] = TrainerEyeDescription_Swimmer_Jenny,
    [REMATCH_DIANA] = TrainerEyeDescription_Picnicker_Diana,
    [REMATCH_AMY_AND_LIV] = TrainerEyeDescription_Twins_AmyAndLiv,
    [REMATCH_ERNEST] = TrainerEyeDescription_Sailor_Ernest,
    [REMATCH_EDWIN] = TrainerEyeDescription_Collector_Edwin,
    [REMATCH_LYDIA] = TrainerEyeDescription_PkmnBreeder_Lydia,
    [REMATCH_ISAAC] = TrainerEyeDescription_PkmnBreeder_Isaac,
    [REMATCH_CATHERINE] = TrainerEyeDescription_PkmnRanger_Catherine,
    [REMATCH_JACKSON] = TrainerEyeDescription_PkmnRanger_Jackson,
    [REMATCH_HALEY] = TrainerEyeDescription_Lass_Haley,
    [REMATCH_JAMES] = TrainerEyeDescription_BugCatcher_James,
    [REMATCH_TRENT] = TrainerEyeDescription_Hiker_Trent,
    [REMATCH_LOIS_AND_HAL] = TrainerEyeDescription_YoungCouple_LoisAndHal,
    [REMATCH_WALLY_VR] = TrainerEyeDescription_PkmnTrainer_Wally,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_ROXANNE] = TrainerEyeDescription_Leader_Roxanne,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_BRAWLY] = TrainerEyeDescription_Leader_Brawly,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_WATTSON] = TrainerEyeDescription_Leader_Wattson,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_FLANNERY] = TrainerEyeDescription_Leader_Flannery,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_NORMAN] = TrainerEyeDescription_Leader_Norman,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_WINONA] = TrainerEyeDescription_Leader_Winona,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_TATE_AND_LIZA] = TrainerEyeDescription_Leader_TateAndLiza,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_WALLACE] = TrainerEyeDescription_Leader_Wallace,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_SIDNEY] = TrainerEyeDescription_EliteFour_Sidney,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_PHOEBE] = TrainerEyeDescription_EliteFour_Phoebe,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_GLACIA] = TrainerEyeDescription_EliteFour_Glacia,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_DRAKE] = TrainerEyeDescription_EliteFour_Drake,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_STEVEN] = TrainerEyeDescription_Champion_Steven,
};

const u8 *const gPokenavMainMenuDescriptions[] =
{
    [POKENAV_MENUITEM_MAP]            = gText_CheckMapOfHoenn,
    [POKENAV_MENUITEM_CONDITION]      = gText_CheckPokemonInDetail,
    [POKENAV_MENUITEM_TRAINER_EYES]   = PCText_CheckTrainer,
    [POKENAV_MENUITEM_RIBBONS]        = gText_CheckObtainedRibbons,
    [POKENAV_MENUITEM_SWITCH_OFF]     = gText_PutAwayPokenav,
    [POKENAV_DESCRIPTION_NO_RIBBONS]  = gText_NoRibbonWinners,
    [POKENAV_DESCRIPTION_NO_TRAINERS] = gText_NoTrainersRegistered,
};

const u8 *const gPokenavConditionMenuDescriptions[] =
{
    [POKENAV_MENUITEM_CONDITION_PARTY]  = gText_CheckPartyPokemonInDetail,
    [POKENAV_MENUITEM_CONDITION_SEARCH] = gText_CheckAllPokemonInDetail,
    [POKENAV_MENUITEM_CONDITION_CANCEL] = gText_ReturnToPokenavMenu,
};

const u8 *const gPokenavConditionSearchDescriptions[] =
{
    [POKENAV_MENUITEM_CONDITION_SEARCH_COOL]   = gText_FindCoolPokemon,
    [POKENAV_MENUITEM_CONDITION_SEARCH_BEAUTY] = gText_FindBeautifulPokemon,
    [POKENAV_MENUITEM_CONDITION_SEARCH_CUTE]   = gText_FindCutePokemon,
    [POKENAV_MENUITEM_CONDITION_SEARCH_SMART]  = gText_FindSmartPokemon,
    [POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH]  = gText_FindToughPokemon,
    [POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL] = gText_ReturnToConditionMenu,
};

#include "data/region_map/city_map_entries.h"

void (*const gPokenavListRowPrinters[])(u16, u16) =
{
    [POKENAV_LIST_CONDITION_SEARCH] = PrintPokenavMonListRow,
    [POKENAV_LIST_RIBBONS]          = PrintPokenavMonListRow,
    [POKENAV_LIST_TRAINER_EYES]     = PrintTrainerEyesListRow,
};

static const u16 sSpinningPokenav_Pal[] = INCGFX_U16("graphics/pokenav/nav_icon.png", ".gbapal");
const u8 gSpinningPokenav_Gfx[] = INCGFX_U8("graphics/pokenav/nav_icon.png", ".4bpp.lz");
static const u8 sConditionPokeball_Gfx[] = INCGFX_U8("graphics/pokenav/condition/pokeball.png", ".4bpp");
static const u8 sConditionPokeballPlaceholder_Gfx[] = INCGFX_U8("graphics/pokenav/condition/pokeball_placeholder.png", ".4bpp");
static const u16 sPokenavSparkle_Pal[] = INCGFX_U16("graphics/pokenav/condition/sparkle.png", ".gbapal");
static const u8 sPokenavSparkle_Gfx[] = INCGFX_U8("graphics/pokenav/condition/sparkle.png", ".4bpp");
static const u8 sListArrow_Gfx[] = INCGFX_U8("graphics/pokenav/list_arrows.png", ".4bpp");
const u8 gUnknown_083E3BC0[] =  INCBIN_U8("graphics/pokenav/83E3BC0.bin");
const u8 gTiles_083E3BE0[] = INCGFX_U8("graphics/unknown/unknown_3E3BE0.png", ".4bpp");

const u16 gRibbonIconPalettes[][16] =
{
    INCGFX_U16("graphics/pokenav/ribbons/icons1.pal", ".gbapal"),
    INCGFX_U16("graphics/pokenav/ribbons/icons2.pal", ".gbapal"),
    INCGFX_U16("graphics/pokenav/ribbons/icons3.pal", ".gbapal"),
    INCGFX_U16("graphics/pokenav/ribbons/icons4.pal", ".gbapal"),
    INCGFX_U16("graphics/pokenav/ribbons/icons5.pal", ".gbapal"),
};

const u8 gRibbonIconsBig_Gfx[] = INCGFX_U8("graphics/pokenav/ribbons/icons_big.png", ".4bpp.lz");
static const u16 sRematchBlueLightPal[] = INCGFX_U16("graphics/pokenav/blue_light.png", ".gbapal");
static const u8 sRematchBlueLightTiles[] = INCGFX_U8("graphics/pokenav/blue_light.png", ".4bpp");
static const u16 sTrainerEyesName_Pal[] = INCGFX_U16("graphics/pokenav/trainereyes_name.pal", ".gbapal");

const u16 gPokenavMenuOptionBlendAlphas[] =
{
    BLDALPHA_BLEND(8, 4),
    BLDALPHA_BLEND(8, 4),
    BLDALPHA_BLEND(7, 5),
    BLDALPHA_BLEND(7, 5),
    BLDALPHA_BLEND(6, 6),
    BLDALPHA_BLEND(6, 6),
    BLDALPHA_BLEND(5, 8),
    BLDALPHA_BLEND(5, 8),
    BLDALPHA_BLEND(4, 10),
    BLDALPHA_BLEND(4, 10),
    BLDALPHA_BLEND(3, 12),
    BLDALPHA_BLEND(3, 12),
    BLDALPHA_BLEND(2, 14),
    BLDALPHA_BLEND(2, 14),
    BLDALPHA_BLEND(0, 16),
    BLDALPHA_BLEND(0, 16),
};

static const struct OamData sOamData_MenuOption =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_MenuOption_Row0_Part0[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row0_Part1[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row0_Part2[] =
{
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row0_Part3[] =
{
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row1_Part0[] =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row1_Part1[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row1_Part2[] =
{
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row1_Part3[] =
{
    ANIMCMD_FRAME(56, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row2_Part0[] =
{
    ANIMCMD_FRAME(64, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row2_Part1[] =
{
    ANIMCMD_FRAME(72, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row2_Part2[] =
{
    ANIMCMD_FRAME(80, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row2_Part3[] =
{
    ANIMCMD_FRAME(88, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row3_Part0[] =
{
    ANIMCMD_FRAME(96, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row3_Part1[] =
{
    ANIMCMD_FRAME(104, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row3_Part2[] =
{
    ANIMCMD_FRAME(112, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row3_Part3[] =
{
    ANIMCMD_FRAME(120, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row4_Part0[] =
{
    ANIMCMD_FRAME(128, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row4_Part1[] =
{
    ANIMCMD_FRAME(136, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row4_Part2[] =
{
    ANIMCMD_FRAME(144, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row4_Part3[] =
{
    ANIMCMD_FRAME(152, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row5_Part0[] =
{
    ANIMCMD_FRAME(160, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row5_Part1[] =
{
    ANIMCMD_FRAME(168, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row5_Part2[] =
{
    ANIMCMD_FRAME(176, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_MenuOption_Row5_Part3[] =
{
    ANIMCMD_FRAME(184, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_MenuOption[] =
{
    sAnim_MenuOption_Row0_Part0,
    sAnim_MenuOption_Row0_Part1,
    sAnim_MenuOption_Row0_Part2,
    sAnim_MenuOption_Row0_Part3,
    sAnim_MenuOption_Row1_Part0,
    sAnim_MenuOption_Row1_Part1,
    sAnim_MenuOption_Row1_Part2,
    sAnim_MenuOption_Row1_Part3,
    sAnim_MenuOption_Row2_Part0,
    sAnim_MenuOption_Row2_Part1,
    sAnim_MenuOption_Row2_Part2,
    sAnim_MenuOption_Row2_Part3,
    sAnim_MenuOption_Row3_Part0,
    sAnim_MenuOption_Row3_Part1,
    sAnim_MenuOption_Row3_Part2,
    sAnim_MenuOption_Row3_Part3,
    sAnim_MenuOption_Row4_Part0,
    sAnim_MenuOption_Row4_Part1,
    sAnim_MenuOption_Row4_Part2,
    sAnim_MenuOption_Row4_Part3,
    sAnim_MenuOption_Row5_Part0,
    sAnim_MenuOption_Row5_Part1,
    sAnim_MenuOption_Row5_Part2,
    sAnim_MenuOption_Row5_Part3,
};

static const union AffineAnimCmd sAffineAnim_MenuOption_Zoom[] =
{
    AFFINEANIMCMD_FRAME(0x10, 0x10, 0, 16),
    AFFINEANIMCMD_END,
};

const union AffineAnimCmd *const gAffineAnims_MenuOptionZoom[] =
{
    sAffineAnim_MenuOption_Zoom,
};

const struct SpriteTemplate gMenuOptionSpriteTemplate =
{
    .tileTag = GFXTAG_OPTIONS,
    .paletteTag = PALTAG_OPTIONS_DEFAULT,
    .oam = &sOamData_MenuOption,
    .anims = sAnims_MenuOption,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const struct SpriteSheet gSpriteSheet_PokenavBlueLight = {sRematchBlueLightTiles, sizeof(sRematchBlueLightTiles), GFXTAG_BLUE_LIGHT};

const struct SpritePalette gSpritePalette_PokenavBlueLight = {sRematchBlueLightPal, PALTAG_BLUE_LIGHT};

static const struct OamData sBlueLightOamData =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate gRematchBlueLightSpriteTemplate =
{
    .tileTag = GFXTAG_BLUE_LIGHT,
    .paletteTag = PALTAG_BLUE_LIGHT,
    .oam = &sBlueLightOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_BlinkingBlueLight,
};

const struct SpritePalette gLeftHeaderSpritePalettes[] =
{
    {gPokenavLeftHeader_Pal, PALTAG_LEFT_HEADER},
    {gPokenavLeftHeaderAlt_Pal, PALTAG_LEFT_HEADER_ALT},
    {NULL, 0},
};

static const struct OamData sOamData_LeftHeader =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_LeftHeader_Left[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_LeftHeader_Right[] =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_LeftHeader_RightZoomed[] =
{
    ANIMCMD_FRAME(64, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_LeftHeader[] =
{
    sAnim_LeftHeader_Left,
    sAnim_LeftHeader_Right,
    sAnim_LeftHeader_RightZoomed,
};

const struct SpriteTemplate gLeftHeaderSpriteTemplate =
{
    .tileTag = GFXTAG_LEFT_HEADER,
    .paletteTag = PALTAG_LEFT_HEADER,
    .oam = &sOamData_LeftHeader,
    .anims = sAnims_LeftHeader,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MoveLeftHeader,
};

const struct SpriteTemplate gTrainerEyesLeftHeaderSpriteTemplate =
{
    .tileTag = GFXTAG_LEFT_HEADER,
    .paletteTag = PALTAG_LEFT_HEADER_ALT,
    .oam = &sOamData_LeftHeader,
    .anims = sAnims_LeftHeader,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MoveLeftHeader,
};

static const struct OamData sOamData_SubmenuLeftHeader =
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
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_SubmenuLeftHeader_Left[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_SubmenuLeftHeader_Right[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_SubmenuLeftHeader[] =
{
    sAnim_SubmenuLeftHeader_Left,
    sAnim_SubmenuLeftHeader_Right,
};

const struct SpriteTemplate gSubmenuLeftHeaderSpriteTemplate =
{
    .tileTag = GFXTAG_SUBMENU_LEFT_HEADER,
    .paletteTag = PALTAG_LEFT_HEADER,
    .oam = &sOamData_SubmenuLeftHeader,
    .anims = sAnims_SubmenuLeftHeader,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MoveLeftHeader,
};

const struct SpriteTemplate gSubmenuLeftHeaderAltPaletteSpriteTemplate =
{
    .tileTag = GFXTAG_SUBMENU_LEFT_HEADER,
    .paletteTag = PALTAG_LEFT_HEADER_ALT,
    .oam = &sOamData_SubmenuLeftHeader,
    .anims = sAnims_SubmenuLeftHeader,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_MoveLeftHeader,
};

static const struct OamData sOam_ConditionMonPic =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteSheet gSpriteSheet_ConditionMonPic = {NULL, MON_PIC_SIZE, GFXTAG_CONDITION_MON};

const struct SpriteTemplate gSpriteTemplate_ConditionMonPic =
{
    .tileTag = GFXTAG_CONDITION_MON,
    .paletteTag = PALTAG_CONDITION_MON,
    .oam = &sOam_ConditionMonPic,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = MonPicGfxSpriteCallback,
};

const struct SpritePalette gSpritePalette_ConditionMonPic = {NULL, PALTAG_CONDITION_MON};

const struct SpriteSheet gListArrowSpriteSheets[] =
{
    {gPokenavRightArrow_Gfx, 0x40, GFXTAG_RIGHT_ARROW},
    {sListArrow_Gfx, sizeof(sListArrow_Gfx), GFXTAG_LIST_ARROW},
    {},
};

const struct SpritePalette gListArrowSpritePalette = {gPokenavListArrows_Pal, PALTAG_LIST_ARROW};

static const struct OamData sOamData_RightArrow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate gSpriteTemplate_RightArrow =
{
    .tileTag = GFXTAG_RIGHT_ARROW,
    .paletteTag = PALTAG_LIST_ARROW,
    .oam = &sOamData_RightArrow,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_RightArrow,
};

static const union AnimCmd sAnim_UpDownArrow_Up[] =
{
    ANIMCMD_FRAME(0, 3),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_UpDownArrow_Down[] =
{
    ANIMCMD_FRAME(2, 3),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_UpDownArrow[] =
{
    sAnim_UpDownArrow_Up,
    sAnim_UpDownArrow_Down,
};

static const struct OamData sOamData_UpDownArrow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x8),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate gSpriteTemplate_UpDownArrow =
{
    .tileTag = GFXTAG_LIST_ARROW,
    .paletteTag = PALTAG_LIST_ARROW,
    .oam = &sOamData_UpDownArrow,
    .anims = sAnims_UpDownArrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_UpdatePokenavListUpDownArrow,
};

static const struct OamData sOam_ConditionSelectionIcon =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_ConditionSelectionIcon_Selected[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ConditionSelectionIcon_Unselected[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_ConditionSelectionIcon[] =
{
    sAnim_ConditionSelectionIcon_Selected,
    sAnim_ConditionSelectionIcon_Unselected,
};

const struct SpriteSheet gSpriteSheets_ConditionSelectionIcon[] =
{
    {sConditionPokeball_Gfx, sizeof(sConditionPokeball_Gfx), GFXTAG_CONDITION_BALL},
    {sConditionPokeballPlaceholder_Gfx, sizeof(sConditionPokeballPlaceholder_Gfx), GFXTAG_CONDITION_BALL_PLACEHOLDER},
    {gPokenavConditionCancel_Gfx, 0x100, GFXTAG_CONDITION_CANCEL},
    {},
};

const struct SpritePalette gSpritePalettes_ConditionSelectionIcon[] =
{
    {gPokenavConditionPokeball_Pal, PALTAG_CONDITION_BALL},
    {gPokenavConditionCancelUnselected_Pal, PALTAG_CONDITION_CANCEL},
    {NULL, 0},
};

const struct SpriteTemplate gSpriteTemplate_ConditionSelectionIcon =
{
    .tileTag = GFXTAG_CONDITION_BALL,
    .paletteTag = PALTAG_CONDITION_BALL,
    .oam = &sOam_ConditionSelectionIcon,
    .anims = sAnims_ConditionSelectionIcon,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_PartyPokeball,
};

const u16 gMonMarkings_Pal[] = INCGFX_U16("graphics/pokenav/condition/mon_markings.pal", ".gbapal");

enum {
    RIBBONGFX_CHAMPION,
    RIBBONGFX_CONTEST_NORMAL,
    RIBBONGFX_CONTEST_SUPER,
    RIBBONGFX_CONTEST_HYPER,
    RIBBONGFX_CONTEST_MASTER,
    RIBBONGFX_WINNING,
    RIBBONGFX_VICTORY,
    RIBBONGFX_ARTIST,
    RIBBONGFX_EFFORT,
    RIBBONGFX_GIFT_1,
    RIBBONGFX_GIFT_2,
    RIBBONGFX_GIFT_3,
};

#define TO_PAL_OFFSET(palNum) ((palNum) - PALTAG_RIBBON_ICONS_1)

const u16 gRibbonGfxData[][2] =
{
    [CHAMPION_RIBBON] = {RIBBONGFX_CHAMPION, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [COOL_RIBBON_NORMAL] = {RIBBONGFX_CONTEST_NORMAL, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [COOL_RIBBON_SUPER] = {RIBBONGFX_CONTEST_SUPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [COOL_RIBBON_HYPER] = {RIBBONGFX_CONTEST_HYPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [COOL_RIBBON_MASTER] = {RIBBONGFX_CONTEST_MASTER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [BEAUTY_RIBBON_NORMAL] = {RIBBONGFX_CONTEST_NORMAL, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
    [BEAUTY_RIBBON_SUPER] = {RIBBONGFX_CONTEST_SUPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
    [BEAUTY_RIBBON_HYPER] = {RIBBONGFX_CONTEST_HYPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
    [BEAUTY_RIBBON_MASTER] = {RIBBONGFX_CONTEST_MASTER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
    [CUTE_RIBBON_NORMAL] = {RIBBONGFX_CONTEST_NORMAL, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_3)},
    [CUTE_RIBBON_SUPER] = {RIBBONGFX_CONTEST_SUPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_3)},
    [CUTE_RIBBON_HYPER] = {RIBBONGFX_CONTEST_HYPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_3)},
    [CUTE_RIBBON_MASTER] = {RIBBONGFX_CONTEST_MASTER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_3)},
    [SMART_RIBBON_NORMAL] = {RIBBONGFX_CONTEST_NORMAL, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_4)},
    [SMART_RIBBON_SUPER] = {RIBBONGFX_CONTEST_SUPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_4)},
    [SMART_RIBBON_HYPER] = {RIBBONGFX_CONTEST_HYPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_4)},
    [SMART_RIBBON_MASTER] = {RIBBONGFX_CONTEST_MASTER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_4)},
    [TOUGH_RIBBON_NORMAL] = {RIBBONGFX_CONTEST_NORMAL, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_5)},
    [TOUGH_RIBBON_SUPER] = {RIBBONGFX_CONTEST_SUPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_5)},
    [TOUGH_RIBBON_HYPER] = {RIBBONGFX_CONTEST_HYPER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_5)},
    [TOUGH_RIBBON_MASTER] = {RIBBONGFX_CONTEST_MASTER, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_5)},
    [WINNING_RIBBON] = {RIBBONGFX_WINNING, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [VICTORY_RIBBON] = {RIBBONGFX_VICTORY, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [ARTIST_RIBBON] = {RIBBONGFX_ARTIST, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
    [EFFORT_RIBBON] = {RIBBONGFX_EFFORT, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_3)},
    [MARINE_RIBBON] = {RIBBONGFX_GIFT_1, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
    [LAND_RIBBON] = {RIBBONGFX_GIFT_1, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_4)},
    [SKY_RIBBON] = {RIBBONGFX_GIFT_1, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_5)},
    [COUNTRY_RIBBON] = {RIBBONGFX_GIFT_2, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_4)},
    [NATIONAL_RIBBON] = {RIBBONGFX_GIFT_2, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_5)},
    [EARTH_RIBBON] = {RIBBONGFX_GIFT_3, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_1)},
    [WORLD_RIBBON] = {RIBBONGFX_GIFT_3, TO_PAL_OFFSET(PALTAG_RIBBON_ICONS_2)},
};

static const struct OamData sOamData_RibbonIconBig =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AffineAnimCmd sAffineAnim_RibbonIconBig_Normal[] =
{
    AFFINEANIMCMD_FRAME(0x80, 0x80, 0, 0),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sAffineAnim_RibbonIconBig_ZoomIn[] =
{
    AFFINEANIMCMD_FRAME(0x80, 0x80, 0, 0),
    AFFINEANIMCMD_FRAME(0x20, 0x20, 0, 4),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sAffineAnim_RibbonIconBig_ZoomOut[] =
{
    AFFINEANIMCMD_FRAME(0x100, 0x100, 0, 0),
    AFFINEANIMCMD_FRAME(0xFFE0, 0xFFE0, 0, 4),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sAffineAnims_RibbonIconBig[] =
{
    sAffineAnim_RibbonIconBig_Normal,
    sAffineAnim_RibbonIconBig_ZoomIn,
    sAffineAnim_RibbonIconBig_ZoomOut,
};

const struct SpriteTemplate gSpriteTemplate_RibbonIconBig =
{
    .tileTag = GFXTAG_RIBBON_ICONS_BIG,
    .paletteTag = PALTAG_RIBBON_ICONS_1,
    .oam = &sOamData_RibbonIconBig,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_RibbonIconBig,
    .callback = SpriteCallbackDummy,
};

const struct SpriteSheet gSpriteSheet_ConditionSparkle = {sPokenavSparkle_Gfx, sizeof(sPokenavSparkle_Gfx), GFXTAG_CONDITION_SPARKLE};
const struct SpritePalette gSpritePalette_ConditionSparkle = {sPokenavSparkle_Pal, PALTAG_CONDITION_SPARKLE};

const s16 gConditionSparkleCoords[MAX_CONDITION_SPARKLES][2] =
{
    { 0 , -35},
    { 20, -28},
    { 33, -10},
    { 33,  10},
    { 20,  28},
    { 0 ,  35},
    {-20,  28},
    {-33,  10},
    {-33, -10},
    {-20, -28},
};

static const struct OamData sOam_ConditionSparkle =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_ConditionSparkle[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_FRAME(12, 5),
    ANIMCMD_FRAME(16, 5),
    ANIMCMD_FRAME(20, 5),
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

// sparkles around pokemon on condition page of pokenav
static const union AnimCmd *const sAnims_ConditionSparkle[] =
{
    &sAnim_ConditionSparkle[0],
    &sAnim_ConditionSparkle[2],
    &sAnim_ConditionSparkle[4],
    &sAnim_ConditionSparkle[6],
    &sAnim_ConditionSparkle[8],
    &sAnim_ConditionSparkle[10],
    &sAnim_ConditionSparkle[12],
};

const struct SpriteTemplate gSpriteTemplate_ConditionSparkle =
{
    .tileTag = GFXTAG_CONDITION_SPARKLE,
    .paletteTag = PALTAG_CONDITION_SPARKLE,
    .oam = &sOam_ConditionSparkle,
    .anims = sAnims_ConditionSparkle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_ConditionSparkle,
};

const struct SpritePalette gSpinningPokenavSpritePalette = {sSpinningPokenav_Pal, PALTAG_SPINNING_POKENAV};

static const union AnimCmd sSpinningPokenavAnims[] =
{
    ANIMCMD_FRAME(0, 12),
    ANIMCMD_FRAME(16, 12),
    ANIMCMD_FRAME(32, 12),
    ANIMCMD_FRAME(48, 12),
    ANIMCMD_FRAME(64, 12),
    ANIMCMD_FRAME(80, 12),
    ANIMCMD_FRAME(96, 12),
    ANIMCMD_FRAME(112, 12),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sSpinningPokenavAnimTable[] =
{
    sSpinningPokenavAnims,
};

static const struct OamData sSpinningPokenavSpriteOam =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate gSpinningPokenavSpriteTemplate =
{
    .tileTag = GFXTAG_SPINNING_POKENAV,
    .paletteTag = PALTAG_SPINNING_POKENAV,
    .oam = &sSpinningPokenavSpriteOam,
    .anims = sSpinningPokenavAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SpinningPokenav,
};

const struct SpritePalette gSpritePalette_TrainerEyesName = {sTrainerEyesName_Pal, PALTAG_TRAINER_EYES_NAME};

static const struct OamData sOamData_TrainerEyesName =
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
    .priority = 3,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate gSpriteTemplate_TrainerEyesName =
{
    .tileTag = GFXTAG_TRAINER_EYES_NAME,
    .paletteTag = PALTAG_TRAINER_EYES_NAME,
    .oam = &sOamData_TrainerEyesName,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const u8 gConditionToLineLength[MAX_CONDITION + 1] =
{   
    4,   5,  6,  7,  8,  9,  9, 10, 10, 11, 11, 12, 12, 13, 13, 13, 
    13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 16, 16, 16, 17, 
    17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 19, 19, 19, 19, 19, 
    19, 19, 19, 20, 20, 20, 20, 20, 20, 20, 20, 21, 21, 21, 21, 21, 
    21, 21, 21, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 23, 23, 23, 
    23, 23, 23, 23, 23, 23, 23, 24, 24, 24, 24, 24, 24, 24, 24, 24, 
    24, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 26, 26, 26, 
    26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 27, 27, 27, 27, 27, 27, 
    27, 27, 27, 27, 27, 27, 27, 28, 28, 28, 28, 28, 28, 28, 28, 28, 
    28, 28, 28, 28, 28, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 
    29, 29, 29, 29, 29, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 
    30, 30, 30, 30, 30, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 31, 
    31, 31, 31, 31, 31, 31, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 
    32, 32, 32, 32, 32, 32, 32, 32, 33, 33, 33, 33, 33, 33, 33, 33, 
    33, 33, 33, 33, 33, 33, 33, 33, 33, 33, 33, 34, 34, 34, 34, 34, 
    34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 34, 35,
};

const struct ScanlineEffectParams gConditionGraphScanline =
{
    .dmaDest = &REG_WIN0H,
    .dmaControl = SCANLINE_EFFECT_DMACNT_32BIT,
    .initState = 1,
    .unused9 = 0,
};

const u16 gRibbonSummaryMonDataFields[] =
{
    MON_DATA_CHAMPION_RIBBON,
    MON_DATA_COOL_RIBBON,
    MON_DATA_BEAUTY_RIBBON,
    MON_DATA_CUTE_RIBBON,
    MON_DATA_SMART_RIBBON,
    MON_DATA_TOUGH_RIBBON,
    MON_DATA_WINNING_RIBBON,
    MON_DATA_VICTORY_RIBBON,
    MON_DATA_ARTIST_RIBBON,
    MON_DATA_EFFORT_RIBBON,
    MON_DATA_MARINE_RIBBON,
    MON_DATA_LAND_RIBBON,
    MON_DATA_SKY_RIBBON,
    MON_DATA_COUNTRY_RIBBON,
    MON_DATA_NATIONAL_RIBBON,
    MON_DATA_EARTH_RIBBON,
    MON_DATA_WORLD_RIBBON,
};

void CB2_InitPokeNav(void)
{
    switch (gMain.state)
    {
    default:
        gMain.state = 0;
    case 0:
        gPokenavState->isLinkActive = IsOverworldLinkActive();
        if (!gPokenavState->isLinkActive)
        {
            gPokenavState->isPokenavInitialized = 0;
            gMain.state++;
            SetMainCallback2(&CB2_ContinueInitPokeNav);
        }
        break;
    case 1:
        SetVBlankCallback(NULL);
        break;
    case 2:
        ResetPaletteFade();
        break;
    case 3:
        ResetSpriteData();
        break;
    case 4:
        FreeAllSpritePalettes();
        break;
    case 5:
        ResetTasks();
        break;
    case 6:
        ScanlineEffect_Stop();
        break;
    case 7:
        InitPokenavMenuOptionGfx();
        gMain.state++;
    case 8:
        if (LoadPokenavMenuOptionGfxStep())
            return;
        break;
    case 9:
        InitPokenavMenuHeaderGfx();
        gMain.state++;
        // fall through
    case 10:
        if (LoadPokenavMenuHeaderGfxStep())
            return;
        break;
    case 11:
        InitRibbonIconGfx();
        gMain.state++;
    case 12:
        if (LoadRibbonIconGfxStep())
            return;
        break;
    case 13:
        InitPokenavResources();
        SetPokenavCallback(&OpenPokenavMenuInitial);
        break;
    case 14:
        gPokenavState->isPokenavInitialized = 1;
        PlaySE(SE_POKENAV_ON);
        SetMainCallback2(&CB2_Pokenav);
        SetVBlankCallback(&VBlankCB_Pokenav);
        StopRegionMapLinkLandmarks();
        break;
    }

    gMain.state++;
}

void CB2_ContinueInitPokeNav(void)
{
    while (!gPokenavState->isPokenavInitialized)
        CB2_InitPokeNav();
}

static void InitPokenavResources(void)
{
    u16 i;

    gKeyRepeatStartDelay = 0x14;
    gPokenavState->playerPartyCount = CalculatePlayerPartyCount();
    gPokenavState->mainMenuCursorPos = POKENAV_MENUITEM_MAP;
    gPokenavState->graph.needsDraw = FALSE;
    gPokenavState->portraitSprite = 0;
    gPokenavState->trainerEyesPortraitSprite = 0;

    for (i = 0; i < ARRAY_COUNT(gPokenavState->graph.conditions[CONDITION_GRAPH_LOAD_MAX - 1]); ++i)
    {
        gPokenavState->graph.conditions[CONDITION_GRAPH_LOAD_MAX - 1][i] = 0;
        gPokenavState->graph.savedPositions[CONDITION_GRAPH_LOAD_MAX - 1][i].x = CONDITION_GRAPH_CENTER_X;
        gPokenavState->graph.savedPositions[CONDITION_GRAPH_LOAD_MAX - 1][i].y = CONDITION_GRAPH_CENTER_Y;
    }

    gPokenavState->regionMap.needUpdateVideoRegs = FALSE;
    InitPokenavMenuOptions();
}

void InitPokenavMenuOptions(void)
{
    gPokenavState->mainMenuItemIds[POKENAV_MENUITEM_MAP] = POKENAV_MENUITEM_MAP + 1;
    gPokenavState->mainMenuItemIds[POKENAV_MENUITEM_CONDITION] = POKENAV_MENUITEM_CONDITION + 1;
    gPokenavState->mainMenuItemIds[POKENAV_MENUITEM_TRAINER_EYES] = POKENAV_MENUITEM_TRAINER_EYES + 1;

    if (FlagGet(FLAG_SYS_RIBBON_GET))
        gPokenavState->mainMenuItemIds[POKENAV_MENUITEM_RIBBONS] = POKENAV_MENUITEM_RIBBONS + 1;
    else
        gPokenavState->mainMenuItemIds[POKENAV_MENUITEM_RIBBONS] = 0;

    gPokenavState->mainMenuItemIds[POKENAV_MENUITEM_SWITCH_OFF] = POKENAV_MENUITEM_SWITCH_OFF + 1;
}

static void VBlankCB_Pokenav(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    UpdateMenuOptionBlendRegisters();
}

void VBlankCB_RegionMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    UpdateRegionMapVideoRegs();
    UpdateRegionMapCityBanner();
}

void VBlankCB_PokenavConditionGraph(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ConditionGraph_Draw();
    ScanlineEffect_InitHBlankDmaTransfer();
}

void VBlankCB_PokenavTrainerEyes(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    UpdateTrainerEyesRematchIconFlash();
}

void VBlankCB_PokenavSpritesOnly(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
}

static void CB2_Pokenav(void)
{
    gPokenavState->currentMenuCb1();
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
    PrintLandmarkNames();
}

void SetPokenavCallback(void (*callback)(void))
{
    gPokenavState->currentMenuCb1 = callback;
    gPokenavState->callbackStep = 0;
}

void OpenPokenavMenuInitial(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = DISPCNT_MODE_0;
        gPokenavState->cursorPos = gPokenavState->mainMenuCursorPos;
        gPokenavState->menuItemCount = POKENAV_MENUITEM_MAIN_COUNT;
        gPokenavState->callbackStep++;
        break;
    case 1:
        InitPokenavSpinningIconSprite();
        gPokenavState->callbackStep++;
        // fall through
    case 2:
        if (!InitPokenavMainMenuResources())
			gPokenavState->callbackStep++;
        break;
    case 3:
        CreateRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 4:
        InitPokenavBackground();
        gPokenavState->callbackStep++;
        // fall through
    case 5:
        if (!LoadPokenavBackgroundStep())
		{
			ResetPokenavSetupStep();
			gPokenavState->callbackStep++;
		}
        break;
    case 6:
        InitPokenavMenuGfx(POKENAV_MENU_TYPE_MAIN);
        gPokenavState->callbackStep++;
        // fall through
    case 7:
        if (!LoadPokenavMenuGfxStep(POKENAV_MENU_TYPE_MAIN))
			gPokenavState->callbackStep++;
        break;
    case 8:
        InitPokenavMenuOptionSprites(POKENAV_MENU_TYPE_MAIN);
        gPokenavState->callbackStep++;
		// fall through
    case 9:
        if (!CreateMenuOptionSprites(POKENAV_MENU_TYPE_MAIN))
			gPokenavState->callbackStep++;
        break;
    case 10:
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 11:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 12:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 13:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 14:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_MAIN_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 15:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_MAIN_MENU))
			gPokenavState->callbackStep++;
        break;
    case 16:
        StartOptionAnimations_Enter();
        gPokenavState->callbackStep++;
        break;
    case 17:
        if (!UpdateMenuOptionEntryHighlight())
        {
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, POKENAV_MENUITEM_MAP);
            SetPokenavCallback(&HandleMainMenuInput);
#if DEBUG
			if (gLinkOpen == TRUE)
				InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
        }
        break;
    }
}

void OpenPokenavMenuNotInitial(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        if (!SlideMenuHeaderDown())
        {
            SetVBlankCallback(&VBlankCB_PokenavSpritesOnly);
            SetPokenavDisplayForMenu();
            gPokenavState->cursorPos = gPokenavState->mainMenuCursorPos;
            gPokenavState->menuItemCount = POKENAV_MENUITEM_MAIN_COUNT;
            ResetPokenavSetupStep();
            gPokenavState->callbackStep++;
        }
        break;
    case 1:
        InitPokenavMenuGfx(POKENAV_MENU_TYPE_MAIN);
        gPokenavState->callbackStep++;
        // fall through
    case 2:
        if (!LoadPokenavMenuGfxStep(POKENAV_MENU_TYPE_MAIN))
			gPokenavState->callbackStep++;
        break;
    case 3:
        InitPokenavMenuOptionSprites(POKENAV_MENU_TYPE_MAIN);
        gPokenavState->callbackStep++;
        // fall through
    case 4:
        if (!CreateMenuOptionSprites(POKENAV_MENU_TYPE_MAIN))
			gPokenavState->callbackStep++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 6:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 7:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 8:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 9:
        CreateRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 10:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_MAIN_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 11:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_MAIN_MENU))
			gPokenavState->callbackStep++;
        break;
    case 12:
        StartOptionAnimations_Enter();
        gPokenavState->callbackStep++;
        break;
    case 13:
        if (!UpdateMenuOptionEntryHighlight())
        {
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, gPokenavState->cursorPos);
			SetPokenavCallback(&HandleMainMenuInput);
#if DEBUG
			if (gLinkOpen == TRUE)
				InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
		}
		break;
    }
}

void ReturnToMainMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_CONDITION_MENU);
        StartPokenavMenuTransition(POKENAV_MENU_TYPE_MAIN, gPokenavState->mainMenuCursorPos, POKENAV_GFX_MAIN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdatePokenavMenuTransition())
			SetPokenavCallback(&HandleMainMenuInput);
		break;
    }
}

void HandleMainMenuInput(void)
{
    u8 cursorMoved;

    switch (gPokenavState->callbackStep)
    {
    case 0:
        if (UpdateMainMenuCursorPos() != 0)
        {
            PlaySE(SE_SELECT);
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, gPokenavState->cursorPos);
            PausePokenavCallbackForLink();
        }
        else
        {
            if (JOY_NEW(A_BUTTON))
            {
                gPokenavState->mainMenuCursorPos = gPokenavState->cursorPos;
                switch (gPokenavState->mainMenuItemIds[gPokenavState->mainMenuCursorPos] - 1)
                {
                case POKENAV_MENUITEM_MAP:
                    PlaySE(SE_SELECT);
                    SetPokenavCallback(&OpenPokenavRegionMap);
                    break;
                case POKENAV_MENUITEM_CONDITION:
                    PlaySE(SE_SELECT);
                    SetPokenavCallback(&OpenPokenavConditionMenu);
                    break;
                case POKENAV_MENUITEM_SWITCH_OFF:
                    gPokenavState->callbackStep = 1;
                    break;
                case POKENAV_MENUITEM_RIBBONS:
                    gPokenavState->callbackStep = 2;
                    break;
                case POKENAV_MENUITEM_TRAINER_EYES:
                    gPokenavState->callbackStep = 6;
                    break;
                }
            }
            else if (JOY_NEW(B_BUTTON))
            {
                gPokenavState->callbackStep = 1;
            }
        }
        break;
    case 1:
        ResetMenuOptionBlendOnPokenavExit();
        SetPokenavCallback(&ShutdownPokenav);
        break;
    case 2:
        InitAnyMonHasRibbonScan();
        gPokenavState->callbackStep++;
        // fall through
    case 3:
        if (!AnyMonHasRibbonScanStep())
			gPokenavState->callbackStep++;
        break;
    case 4:
        if (!Overworld_IsRecvQueueAtMax())
        {
			if (gPokenavState->hasAnyRibbons != 0)
			{
				PlaySE(SE_SELECT);
				SetPokenavCallback(&OpenRibbonsMonList);
			}
			else
			{
				PlaySE(SE_FAILURE);
				PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, POKENAV_DESCRIPTION_NO_RIBBONS);
				gPokenavState->callbackStep = 0xFF;
			}
		}
		break;
    case 6:
        BuildTrainerEyesList();
        if (gPokenavState->numRegistered != 0)
        {
            PlaySE(SE_SELECT);
            SetPokenavCallback(&OpenTrainerEyesList);
        }
        else
        {
            PlaySE(SE_FAILURE);
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, POKENAV_DESCRIPTION_NO_TRAINERS);
            gPokenavState->callbackStep = 0xFF;
        }
        break;
    case 0xFF:
        if ((cursorMoved = UpdateMainMenuCursorPos()) != 0)
        {
            PlaySE(SE_SELECT);
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, gPokenavState->cursorPos);
            gPokenavState->callbackStep = 0;
            PausePokenavCallbackForLink();
        }
        else if (JOY_NEW(A_BUTTON | B_BUTTON))
		{
			PrintCurrentOptionDescription(POKENAV_MENU_TYPE_MAIN, gPokenavState->cursorPos);
			gPokenavState->callbackStep = cursorMoved;
		}
        break;
    }
}

void OpenPokenavRegionMap(void)
{
    u32 textId;

    switch (gPokenavState->callbackStep)
    {
    case 0:
        StartOptionAnimations_Exit();
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_MAIN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdateMenuOptionSpritesSlideOut())
        {
            if (gSaveBlock2.regionMapZoom)
                textId = HELPBAR_MAP_ZOOMED_IN;
            else
				textId = HELPBAR_MAP_ZOOMED_OUT;
            PrintHelpBarText(textId);
            gPokenavState->callbackStep++;
        }
        break;
    case 2:
        if (!SlideMenuHeaderUp())
        {
            BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
            gPokenavState->callbackStep++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			gPokenavState->callbackStep++;
		}
        break;
    case 4:
        DestroyRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 5:
        DestroyMovingDotsBgTask();
        gPokenavState->callbackStep++;
        break;
    case 6:
        InitPokenavRegionMapGfx();
        gPokenavState->callbackStep++;
        // fall through
    case 7:
        if (!LoadPokenavRegionMapGfxStep())
			gPokenavState->callbackStep++;
        break;
    case 8:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_MAP_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 9:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_MAP_MENU))
			gPokenavState->callbackStep++;
        break;
    case 0xA:
        CreatePokenavRegionMapIcons();
        SetVBlankCallback(&VBlankCB_RegionMap);
        gPokenavState->callbackStep++;
        break;
    case 0xB:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 0xC:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 0xD:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_REGION_MAP);
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x75E0), 0, (void *)(VRAM + 0xF800), 4);
#endif
        gPokenavState->callbackStep++;
        break;
    case 0xE:
        if (!gPaletteFade.active)
			SetPokenavCallback(&HandleRegionMapInput);
		break;
    }
}

static void HandleRegionMapInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        switch (DoRegionMapInputCallback())
        {
        case MAP_INPUT_MOVE_START:
            PausePokenavCallbackForLink();
            break;
        case MAP_INPUT_MOVE_END:
            UpdateMapSecInfoWindow();
            break;
        case MAP_INPUT_A_BUTTON:
            PlaySE(SE_SELECT);
            gPokenavState->callbackStep = 1;
            break;
        case MAP_INPUT_B_BUTTON:
            PlaySE(SE_SELECT);
            gPokenavState->callbackStep = 4;
            break;
        }
        break;
    case 1:
        if (!gPokenavState->regionMap.zoomed)
        {
            SetRegionMapDataForZoom();
            gPokenavState->callbackStep++;
        }
        else if (!UpdateRegionMapBgYForZoom(1))
        {
			SetRegionMapDataForZoom();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!UpdateRegionMapZoom())
        {
			if (!gPokenavState->regionMap.zoomed)
			{
				UpdateRegionMapHelpBar();
				gPokenavState->callbackStep = 0;
			}
			else
			{
				gPokenavState->callbackStep++;
			}
		}
        break;
    case 3:
        if (!UpdateRegionMapBgYForZoom(0))
        {
			UpdateRegionMapHelpBar();
			gPokenavState->callbackStep = 0;
		}
        break;
    case 4:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 5:
        if (!gPaletteFade.active)
        {
			FreePokenavRegionMapIcons();
			HideMainOrSubMenuLeftHeader(POKENAV_GFX_MAP_MENU);
			gSaveBlock2.regionMapZoom = (gPokenavState->regionMap.zoomed == TRUE) ? TRUE : FALSE;
			SetPokenavCallback(&OpenPokenavMenuNotInitial);
		}
		break;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 1, 1, 2, 4);
#endif
}

void OpenPokenavConditionMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_MAIN_MENU);
        StartPokenavMenuTransition(POKENAV_MENU_TYPE_CONDITION, POKENAV_MENUITEM_CONDITION_PARTY, POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdatePokenavMenuTransition())
			SetPokenavCallback(&HandleConditionMenuInput);
		break;
    }
}

static void HandleConditionMenuInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        if (UpdateMenuCursorPos())
        {
            PlaySE(SE_SELECT);
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_CONDITION, gPokenavState->cursorPos);
            PausePokenavCallbackForLink();
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            gPokenavState->conditionMenuCursorPos = gPokenavState->cursorPos;
            switch (gPokenavState->conditionMenuCursorPos)
            {
            case POKENAV_MENUITEM_CONDITION_PARTY:
                SetPokenavCallback(&PokenavCallback_Init_ConditionGraph_Party);
                break;
            case POKENAV_MENUITEM_CONDITION_SEARCH:
                SetPokenavCallback(&OpenPokenavConditionSearchMenu);
                break;
            case POKENAV_MENUITEM_CONDITION_CANCEL:
                SetPokenavCallback(&ReturnToMainMenu);
                break;
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gPokenavState->conditionMenuCursorPos = POKENAV_MENUITEM_CONDITION_CANCEL;
            gPokenavState->cursorPos = POKENAV_MENUITEM_CONDITION_CANCEL;
            gPokenavState->callbackStep++;
        }
        break;
    case 1:
        if (!AreMenuOptionSpritesMoving())
			SetPokenavCallback(&ReturnToMainMenu);
		break;
    }
}

void OpenPokenavConditionSearchMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        StartPokenavMenuTransition(POKENAV_MENU_TYPE_CONDITION_SEARCH, POKENAV_MENUITEM_CONDITION_SEARCH_COOL, POKENAV_GFX_SEARCH_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdatePokenavMenuTransition())
			SetPokenavCallback(&HandleConditionSearchMenuInput);
		break;
    }
}

void ReturnToConditionMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_SEARCH_MENU);
        StartPokenavMenuTransition(POKENAV_MENU_TYPE_CONDITION, gPokenavState->conditionMenuCursorPos, POKENAV_GFX_MENUS_END);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdatePokenavMenuTransition())
        {
			SetPokenavCallback(&HandleConditionMenuInput);
			PrintCurrentOptionDescription(POKENAV_MENU_TYPE_CONDITION, gPokenavState->cursorPos);
		}
		break;
    }
}

void RestorePokenavConditionMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        if (!SlideMenuHeaderDown())
        {
			SetVBlankCallback(&VBlankCB_PokenavSpritesOnly);
			SetPokenavDisplayForMenu();
			gPokenavState->cursorPos = gPokenavState->conditionMenuCursorPos;
			gPokenavState->menuItemCount = POKENAV_MENUITEM_CONDITION_COUNT;
			ResetPokenavSetupStep();
			gPokenavState->callbackStep++;
		}
        break;
    case 1:
        InitPokenavMenuGfx(POKENAV_MENU_TYPE_CONDITION);
        gPokenavState->callbackStep++;
    case 2:
        if (!LoadPokenavMenuGfxStep(POKENAV_MENU_TYPE_CONDITION))
			gPokenavState->callbackStep++;
        break;
    case 3:
        InitPokenavMenuOptionSprites(POKENAV_MENU_TYPE_CONDITION);
        gPokenavState->callbackStep++;
    case 4:
        if (!CreateMenuOptionSprites(POKENAV_MENU_TYPE_CONDITION))
			gPokenavState->callbackStep++;
        break;
    case 5:
        if (Overworld_IsRecvQueueAtMax()) return;
        gPokenavState->callbackStep++;
        break;
    case 6:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 7:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 8:
        CreateRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 9:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 10:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
		// fall through
    case 11:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_CONDITION_MENU))
			gPokenavState->callbackStep++;
        break;
    case 12:
        StartOptionAnimations_Enter();
        gPokenavState->callbackStep++;
        break;
    case 13:
        if (!UpdateMenuOptionEntryHighlight())
        {
			PrintCurrentOptionDescription(POKENAV_MENU_TYPE_CONDITION, gPokenavState->cursorPos);
			SetPokenavCallback(&HandleConditionMenuInput);
#if DEBUG
			if (gLinkOpen == TRUE)
				InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
		}
		break;
    }
}

static void HandleConditionSearchMenuInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        if (UpdateMenuCursorPos())
        {
            PlaySE(SE_SELECT);
            PrintCurrentOptionDescription(POKENAV_MENU_TYPE_CONDITION_SEARCH, gPokenavState->cursorPos);
            PausePokenavCallbackForLink();
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            switch ((s8)gPokenavState->cursorPos)
            {
            case POKENAV_MENUITEM_CONDITION_SEARCH_COOL:
                gPokenavState->conditionDataId = MON_DATA_COOL;
                break;
            case POKENAV_MENUITEM_CONDITION_SEARCH_BEAUTY:
                gPokenavState->conditionDataId = MON_DATA_BEAUTY;
                break;
            case POKENAV_MENUITEM_CONDITION_SEARCH_CUTE:
                gPokenavState->conditionDataId = MON_DATA_CUTE;
                break;
            case POKENAV_MENUITEM_CONDITION_SEARCH_SMART:
                gPokenavState->conditionDataId = MON_DATA_SMART;
                break;
            case POKENAV_MENUITEM_CONDITION_SEARCH_TOUGH:
                gPokenavState->conditionDataId = MON_DATA_TOUGH;
                break;
            case POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL:
                SetPokenavCallback(&ReturnToConditionMenu);
                return;
            }

            gPokenavState->conditionSearchCursorPos = gPokenavState->cursorPos;
            gPokenavState->inSearchMode = TRUE;
            SetPokenavCallback(&OpenConditionSearchResults);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gPokenavState->cursorPos = POKENAV_MENUITEM_CONDITION_SEARCH_CANCEL;
            gPokenavState->callbackStep++;
        }
        break;
    case 1:
        if (!AreMenuOptionSpritesMoving())
			SetPokenavCallback(&ReturnToConditionMenu);
        break;
    }
}

void ReturnToConditionSearchMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 2:
        if (!SlideMenuHeaderDown())
        {
			SetVBlankCallback(&VBlankCB_PokenavSpritesOnly);
			gPokenavState->callbackStep++;
		}
        break;
    case 3:
        SetPokenavDisplayForMenu();
        DestroyListArrows();
        gPokenavState->callbackStep++;
        break;
    case 4:
        DestroyPokenavLeftHeaderSprites(POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
        break;
    case 5:
        DestroyPokenavLeftHeaderSprites(POKENAV_GFX_SUBMENUS_START);
        gPokenavState->callbackStep++;
        break;
    case 6:
        gPokenavState->cursorPos = gPokenavState->conditionSearchCursorPos;
        gPokenavState->menuItemCount = POKENAV_MENUITEM_CONDITION_SEARCH_COUNT;
        ResetPokenavSetupStep();
        gPokenavState->callbackStep++;
        break;
    case 7:
        InitPokenavMenuGfx(POKENAV_MENU_TYPE_CONDITION_SEARCH);
        gPokenavState->callbackStep++;
        // fall through
    case 8:
        if (!LoadPokenavMenuGfxStep(POKENAV_MENU_TYPE_CONDITION_SEARCH))
			gPokenavState->callbackStep++;
        break;
    case 9:
        InitPokenavMenuOptionSprites(POKENAV_MENU_TYPE_CONDITION_SEARCH);
        gPokenavState->callbackStep++;
        // fall through
    case 10:
        if (!CreateMenuOptionSprites(POKENAV_MENU_TYPE_CONDITION_SEARCH))
			gPokenavState->callbackStep++;
        break;
    case 11:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 12:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 13:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 14:
        CreateRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 15:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 16:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 17:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_CONDITION_MENU))
        {
			gPokenavState->loadState = 0;
			gPokenavState->callbackStep++;
		}
        break;
    case 18:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_SEARCH_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 19:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_SEARCH_MENU))
        {
			StartOptionAnimations_Enter();
			gPokenavState->callbackStep++;
		}
        break;
    case 20:
        if (!UpdateMenuOptionEntryHighlight())
		{
			PrintCurrentOptionDescription(POKENAV_MENU_TYPE_CONDITION_SEARCH, gPokenavState->cursorPos);
			SetPokenavCallback(&HandleConditionSearchMenuInput);
#if DEBUG
			if (gLinkOpen == TRUE)
				InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
		}
		break;
    }
}

void OpenConditionSearchResults(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        StartOptionAnimations_Exit();
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_CONDITION_MENU);
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_SEARCH_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdateMenuOptionSpritesSlideOut())
        {
			PrintHelpBarText(HELPBAR_CONDITION_MON_LIST);
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!SlideMenuHeaderUp())
        {
			BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
			gPokenavState->callbackStep++;
		}
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			DestroyMovingDotsBgTask();
			gPokenavState->callbackStep++;
		}
        break;
    case 4:
        DestroyRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 5:
        InitConditionSearchResults();
        gPokenavState->callbackStep++;
        // fall through
    case 6:
        if (!BuildConditionSearchResultsStep())
            gPokenavState->callbackStep += 2;
        else
			gPokenavState->callbackStep += 1;
        break;
    case 7:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep--;
        break;
    case 8:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 9:
        InitPokenavListScreen(POKENAV_LIST_CONDITION_SEARCH);
        gPokenavState->callbackStep++;
        // fall through
    case 10:
        if (!LoadPokenavListScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 11:
        CreateListArrowSprites(0);
        gPokenavState->callbackStep++;
        break;
    case 12:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 13:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 14:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MON_LIST);
        gPokenavState->callbackStep++;
        break;
    case 15:
        if (!gPaletteFade.active)
        {
			gPokenavState->loadState = 0;
			gPokenavState->callbackStep++;
		}
        break;
    case 16:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 17:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_CONDITION_MENU))
        {
			gPokenavState->loadState = 0;
			gPokenavState->callbackStep++;
		}
        break;
    case 18:
        BeginPokenavLeftHeaderLoad(gPokenavState->conditionSearchCursorPos + POKENAV_GFX_COOL_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 19:
        if (!LoadPokenavLeftHeaderStep(gPokenavState->conditionSearchCursorPos + POKENAV_GFX_COOL_MENU))
		{
			SetPokenavCallback(&HandleConditionSearchInput);
#if DEBUG
			if (gLinkOpen == TRUE)
				InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
		}
        break;
    }
}

static void HandleConditionSearchInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        switch (HandlePokenavListDpadInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            PrintPokenavListIndexOrRank();
            return;
        case 2:
            PlaySE(SE_SELECT);
            gPokenavState->callbackStep++;
            return;
        default:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                SetPokenavCallback(&PokenavCallback_Init_ConditionGraph_Search);
				return;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                SetPokenavCallback(&ReturnToConditionSearchMenu);
				return;
            }
            break;
        }
        break;
    case 1:
        if (!UpdatePokenavListScroll())
        {
			PrintPokenavListIndexOrRank();
			RefreshPokenavListArrowVisibility();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep = 0;
        break;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 1, 8, 2, 4);
#endif
}

void OpenConditionSearchListFromGraph(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        SetVBlankCallback(NULL);
        gPokenavState->callbackStep++;
        break;
    case 1:
        SetPokenavDisplayForTransition();
        RestorePokenavListSelection();
        gPokenavState->callbackStep++;
        break;
    case 2:
        PrintHelpBarText(HELPBAR_CONDITION_MON_LIST);
        gPokenavState->callbackStep++;
        break;
    case 3:
        InitPokenavListScreen(POKENAV_LIST_CONDITION_SEARCH);
        gPokenavState->callbackStep++;
        // fall through
    case 4:
        if (!LoadPokenavListScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 6:
        CreateListArrowSprites(0);
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 7:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MON_LIST);
        gPokenavState->callbackStep++;
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
        break;
    case 8:
        if (!gPaletteFade.active)
			SetPokenavCallback(&HandleConditionSearchInput);
		break;
    }
}

void PokenavCallback_Init_ConditionGraph_Search(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			DestroyListArrows();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 3:
        InitSearchResultsConditionList();
        gPokenavState->callbackStep++;
        break;
    case 4:
        InitConditionGraphScreen();
        gPokenavState->callbackStep++;
        // fall through
    case 5:
        if (!LoadConditionGraphScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 6:
        CreateConditionMonMarkingsSprite();
        PrintHelpBarText(HELPBAR_CONDITION_MON_STATUS);
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_PokenavConditionGraph);
        gPokenavState->callbackStep++;
        break;
    case 7:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_CONDITION_GRAPH);
        gPokenavState->callbackStep++;
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF000), 4);
#endif
        break;
    case 8:
        if (!gPaletteFade.active)
			SetPokenavCallback(&HandlePokenavConditionGraph);
        break;
    }
}

void PokenavCallback_Init_ConditionGraph_Party(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        StartOptionAnimations_Exit();
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdateMenuOptionSpritesSlideOut())
        {
			PrintHelpBarText(HELPBAR_CONDITION_PARTY);
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!SlideMenuHeaderUp())
        {
            BeginNormalPaletteFade(gPokenavState->palettes, -1, 0x0, 16, RGB_BLACK);
            gPokenavState->callbackStep++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			DestroyMovingDotsBgTask();
			gPokenavState->inSearchMode = FALSE;
			gPokenavState->callbackStep++;
		}
        break;
    case 4:
        DestroyRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 5:
        gPokenavState->unkD162 = 0x2;
        InitPartyConditionListParameters();
        gPokenavState->callbackStep++;
        break;
    case 6:
        InitConditionGraphScreen();
        gPokenavState->callbackStep++;
        // fall through
    case 7:
        if (!LoadConditionGraphScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 8:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 9:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 10:
        CreateConditionPartyPokeballIndicators();
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_PokenavConditionGraph);
        gPokenavState->callbackStep++;
        break;
    case 11:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_CONDITION_GRAPH);
        gPokenavState->callbackStep++;
        break;
    case 12:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 13:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_CONDITION_MENU);
        gPokenavState->callbackStep++;
    case 14:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_CONDITION_MENU))
			gPokenavState->callbackStep++;
        break;
    case 15:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_PARTY_MENU);
        gPokenavState->callbackStep++;
        // fall through
    case 16:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_PARTY_MENU))
		{
			SetPokenavCallback(&HandlePokenavConditionGraph);
#if DEBUG
			if (gLinkOpen == TRUE)
				InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF000), 4);
#endif
		}
        break;
    }
}

void HandlePokenavConditionGraph(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        DoConditionGraphEnterTransition();
        ConditionGraph_InitResetScanline();
        gPokenavState->callbackStep = 1;
        break;
    case 1:
        if (!ConditionGraph_ResetScanline())
            gPokenavState->callbackStep = 2;
        break;
    case 2:
        ToggleGraphData(TRUE);
        gPokenavState->callbackStep = 3;
        break;
    case 3:
        if (!ConditionMenu_UpdateMonEnter())
        {
            LoadConditionSparkles();
            CreateConditionSparkleSprites();
            gPokenavState->callbackStep = 4;
        }
        break;
    case 4:
        if (JOY_HELD(DPAD_UP))
        {
            if (gPokenavState->canScrollConditionGraph && (
                gPokenavState->inSearchMode == FALSE
                || gPokenavState->currIndex != 0
            ))
            {
                PlaySE(SE_SELECT);
                UpdateSelection(TRUE);
                DestroyConditionSparkleSprites();
                gPokenavState->callbackStep = 5;
                break;
            }
        }
        if (JOY_HELD(DPAD_DOWN))
        {
            if (gPokenavState->canScrollConditionGraph && (
                gPokenavState->inSearchMode == FALSE
                || gPokenavState->currIndex < gPokenavState->lastListIndex
            ))
            {
                PlaySE(SE_SELECT);
                UpdateSelection(FALSE);
                DestroyConditionSparkleSprites();
                gPokenavState->callbackStep = 5;
                break;
            }
        }
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            DoConditionGraphExitTransition();
            DestroyConditionSparkleSprites();
            gPokenavState->callbackStep = 9;
            break;
        }
        if (JOY_NEW(A_BUTTON))
        {
            if (gPokenavState->inSearchMode == FALSE)
            {
                if (gPokenavState->currIndex == gPokenavState->conditionListCount - 1)
                {
                    PlaySE(SE_SELECT);
                    gPokenavState->callbackStep = 9;
                }
            }
            else
            {
                if (gPokenavState->isLinkActive == 0)
                {
                    PlaySE(SE_SELECT);
                    gPokenavState->callbackStep = 7;
                }
            }
            break;
        }
        break;
    case 5:
        if (!UpdateConditionGraphMonScroll())
        {
            CreateConditionSparkleSprites();
            gPokenavState->callbackStep = 6;
        }
        break;
    case 6:
        if (!Overworld_IsRecvQueueAtMax())
            gPokenavState->callbackStep = 4;
        break;
    case 7:
        PrintHelpBarText(HELPBAR_CONDITION_MARKINGS);
        OpenConditionMonMarkingsMenu();
        gPokenavState->callbackStep = 8;
        break;
    case 8:
        if (!HandleMonMarkingsMenuInput())
        {
            PrintHelpBarText(HELPBAR_CONDITION_MON_STATUS);
            SaveAndCloseConditionMonMarkingsMenu();
            gPokenavState->callbackStep = 4;
        }
        break;
    case 9:
        if (!ConditionMenu_UpdateMonExit())
        {
            ToggleGraphData(FALSE);
            DestroyPokenavPortraitSprite();
            BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
            gPokenavState->callbackStep = 11;
        }
        break;
    case 10:
        break;
    case 11:
        if (!gPaletteFade.active)
        {
            FreeConditionSparkles();
            StopConditionGraphScanlineEffect();
            if (!gPokenavState->inSearchMode)
            {
                DestroyConditionPartyPokeballIndicators();
                DestroyPokenavLeftHeaderSprites(POKENAV_GFX_CONDITION_MENU);
                DestroyPokenavLeftHeaderSprites(POKENAV_GFX_PARTY_MENU);
                SetPokenavCallback(RestorePokenavConditionMenu);
            }
            else
            {
                DestroyConditionMonMarkingsSprite();
                SetPokenavCallback(OpenConditionSearchListFromGraph);
            }
        }
        break;
    }

#if DEBUG
    if (gLinkOpen == TRUE)
        PrintDebugHex(gLink.recvQueue.count, 9, 6, 2, 4);
#endif
}

void OpenRibbonsMonList(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        StartOptionAnimations_Exit();
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_MAIN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdateMenuOptionSpritesSlideOut())
        {
			PrintHelpBarText(HELPBAR_RIBBONS_MON_LIST);
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!SlideMenuHeaderUp())
        {
            BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
            gPokenavState->callbackStep++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			DestroyMovingDotsBgTask();
			gPokenavState->callbackStep++;
		}
        break;
    case 4:
        DestroyRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 5:
        InitRibbonsMonList();
        gPokenavState->callbackStep++;
    case 6:
        if (!BuildRibbonsMonListStep())
            gPokenavState->callbackStep += 2;
        else
			gPokenavState->callbackStep += 1;
        break;
    case 7:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep--;
        break;
    case 8:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 9:
        InitPokenavListScreen(POKENAV_LIST_RIBBONS);
        gPokenavState->callbackStep++;
    case 10:
        if (!LoadPokenavListScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 11:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_RIBBONS_MENU);
        gPokenavState->callbackStep++;
    case 12:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_RIBBONS_MENU))
			gPokenavState->callbackStep++;
        break;
    case 13:
        CreateListArrowSprites(0x1);
        gPokenavState->callbackStep++;
        break;
    case 14:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 15:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 16:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MON_LIST);
        gPokenavState->callbackStep++;
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
        break;
    case 17:
        if (!gPaletteFade.active)
			SetPokenavCallback(&HandleRibbonsMonListInput);
        break;
    }
}

static void HandleRibbonsMonListInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        switch (HandlePokenavListDpadInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            PrintPokenavListIndexOrRank();
            return;
        case 2:
            PlaySE(SE_SELECT);
            gPokenavState->callbackStep++;
            return;
        default:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                SetPokenavCallback(&OpenRibbonsSummaryMenu);
				return;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                SetPokenavCallback(&RibbonsMonMenu_ReturnToMainMenu);
				return;
            }
            break;
        }
        break;
    case 1:
        if (!UpdatePokenavListScroll())
        {
			PrintPokenavListIndexOrRank();
			RefreshPokenavListArrowVisibility();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep = 0;
        break;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 1, 8, 2, 4);
#endif
}

static void RibbonsMonMenu_ReturnToMainMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			DestroyListArrows();
			DestroyPokenavLeftHeaderSprites(POKENAV_GFX_RIBBONS_MENU);
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        SetPokenavCallback(&OpenPokenavMenuNotInitial);
        break;
    }

}

void OpenRibbonsSummaryMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			DestroyListArrows();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        GetMonRibbons();
        ResetPokenavSetupStep();
        gPokenavState->callbackStep++;
        break;
    case 3:
        if (!LoadRibbonsSummaryScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 4:
        PrintHelpBarText(HELPBAR_RIBBONS_LIST);
        InitRibbonsSummarySpriteGfx();
        gPokenavState->callbackStep++;
    case 5:
        if (!LoadRibbonsSummarySpriteGfxStep())
			gPokenavState->callbackStep++;
        break;
    case 6:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 7:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 8:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_RIBBONS_SUMMARY);
        gPokenavState->callbackStep++;
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF000), 4);
#endif
        break;
    case 9:
        if (!gPaletteFade.active)
			gPokenavState->callbackStep++;
        break;
    case 10:
        if (!MoveConditionMonOnscreen())
			SetPokenavCallback(&RibbonsSummaryHandleInput);
        break;
    }
}

static void RibbonsSummaryHandleInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        PrintCurrentMonRibbonCount();
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (JOY_REPEAT(DPAD_UP) && (gPokenavState->currIndex))
        {
			PlaySE(SE_SELECT);
			BeginRibbonsSummaryMonSwitch(-1);
			gPokenavState->callbackStep++;
        }
		else if (JOY_REPEAT(DPAD_DOWN) && gPokenavState->currIndex < gPokenavState->lastListIndex)
		{
            PlaySE(SE_SELECT);
            BeginRibbonsSummaryMonSwitch(1);
            gPokenavState->callbackStep++;
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            PrintHelpBarText(HELPBAR_RIBBONS_CHECK);
            gPokenavState->callbackStep = 0x4;
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            SetPokenavCallback(&OpenRibbonsMonListFromRibbonsSummary);
        }
        break;
    case 2:
        if (!UpdateRibbonsSummaryMonSwitch())
			gPokenavState->callbackStep++;
        break;
    case 3:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep = 0;
        break;
    case 4:
        UpdateAndZoomInSelectedRibbon();
        gPokenavState->callbackStep++;
        break;
    case 5:
        if (!IsRibbonAnimating())
		{
			PrintRibbonNameAndDescription();
			gPokenavState->callbackStep++;
			PausePokenavCallbackForLink();
		}
        break;
    case 6:
        switch (HandleRibbonsSummaryCursorInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            ZoomOutSelectedRibbon();
            gPokenavState->callbackStep = 0x7;
            return;
        default:
        case 0:
            if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                ZoomOutSelectedRibbon();
                gPokenavState->callbackStep = 0x8;
            }
            break;
        }
        break;
    case 7:
        if (!UpdateRibbonZoomOutAndDestroySprite())
			gPokenavState->callbackStep = 0x4;
        break;
    case 8:
        if (!UpdateRibbonZoomOutAndDestroySprite())
		{
			PrintHelpBarText(HELPBAR_RIBBONS_LIST);
			gPokenavState->callbackStep = 0;
		}
        break;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 1, 4, 2, 4);
#endif
}

void OpenRibbonsMonListFromRibbonsSummary(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			FreeRibbonsSummarySprites();
			ResetPokenavSetupStep();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        RestorePokenavListSelection();
        InitPokenavListScreen(POKENAV_LIST_RIBBONS);
        gPokenavState->callbackStep++;
    case 3:
        if (!LoadPokenavListScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 4:
        PrintHelpBarText(HELPBAR_RIBBONS_MON_LIST);
        CreateListArrowSprites(0x1);
        SetVBlankCallback(&VBlankCB_Pokenav);
        gPokenavState->callbackStep++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 6:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 7:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_MON_LIST);
        gPokenavState->callbackStep++;
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
        break;
    case 8:
        if (!gPaletteFade.active)
			SetPokenavCallback(&HandleRibbonsMonListInput);
        break;
    }
}

void OpenTrainerEyesList(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        StartOptionAnimations_Exit();
        HideMainOrSubMenuLeftHeader(POKENAV_GFX_MAIN_MENU);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!UpdateMenuOptionSpritesSlideOut())
        {
			PrintHelpBarText(HELPBAR_TRAINER_EYES_LIST);
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!SlideMenuHeaderUp())
        {
            BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
            gPokenavState->callbackStep++;
        }
        break;
    case 3:
        if (!gPaletteFade.active)
        {
			SetVBlankCallback(NULL);
			SetPokenavDisplayForTransition();
			DestroyMovingDotsBgTask();
			ResetPokenavSetupStep();
			gPokenavState->callbackStep++;
		}
        break;
    case 4:
        DestroyRematchBlueLightSprite();
        gPokenavState->callbackStep++;
        break;
    case 5:
        InitPokenavListScreen(POKENAV_LIST_TRAINER_EYES);
        gPokenavState->callbackStep++;
    case 6:
        if (!LoadPokenavListScreenStep())
			gPokenavState->callbackStep++;
        break;
    case 7:
        BeginPokenavLeftHeaderLoad(POKENAV_GFX_TRAINER_EYES_MENU);
        gPokenavState->callbackStep++;
    case 8:
        if (!LoadPokenavLeftHeaderStep(POKENAV_GFX_TRAINER_EYES_MENU))
			gPokenavState->callbackStep++;
        break;
    case 9:
        CreateListArrowSprites(0x2);
        gPokenavState->callbackStep++;
        break;
    case 10:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep++;
        break;
    case 11:
        InitTrainerEyesRematchIconFlash();
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 16, 0, RGB_BLACK);
        SetVBlankCallback(&VBlankCB_PokenavTrainerEyes);
        gPokenavState->callbackStep++;
        break;
    case 12:
        SetPokenavDisplayForScreen(POKENAV_SCREEN_TRAINER_EYES);
        gPokenavState->callbackStep++;
#if DEBUG
		if (gLinkOpen == TRUE)
			InitDebugHexPrinter((void *)(VRAM + 0x7DE0), 0, (void *)(VRAM + 0xF800), 4);
#endif
        break;
    case 13:
        if (!gPaletteFade.active)
			SetPokenavCallback(&HandleTrainerEyesListInput);
        break;
    }
}

void HandleTrainerEyesListInput(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        switch (HandlePokenavListDpadInput())
        {
        case 1:
            PlaySE(SE_SELECT);
            PrintTrainerEyesLocation(gPokenavState->listSelectedIndex);
            return;
        case 2:
            PlaySE(SE_SELECT);
            gPokenavState->callbackStep++;
            return;
        default:
            if (JOY_NEW(A_BUTTON))
            {
                PlaySE(SE_SELECT);
                SetPokenavCallback(&HandleTrainerEyesDetails);
				return;
            }
            else if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                SetPokenavCallback(&TrainerEyes_ReturnToMainMenu);
				return;
            }
            break;
        }
        break;
    case 1:
        if (!UpdatePokenavListScroll())
        {
			PrintTrainerEyesLocation(gPokenavState->listSelectedIndex);
			RefreshPokenavListArrowVisibility();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep = 0;
        break;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 1, 3, 2, 4);
#endif
}

void HandleTrainerEyesDetails(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        ToggleListArrows(TRUE);
        PrintHelpBarText(HELPBAR_TRAINER_EYES_CHECK_PAGE);
        InitTrainerEyesListErase();
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!EraseTrainerEyesListStep())
			gPokenavState->callbackStep++;
        break;
    case 2:
        BeginTrainerEyesDetailEnterScroll();
        gPokenavState->callbackStep++;
        break;
    case 3:
        if (!UpdateTrainerEyesDetailScroll())
        {
			SetTrainerEyesRematchIconWindow(0x1);
			gPokenavState->callbackStep++;
		}
        break;
    case 4:
        InitTrainerEyesPortrait();
        gPokenavState->callbackStep++;
        break;
    case 5:
        BufferTrainerEyesListRowText((u8 *)(gSharedMem + 0x8788), *(u16 *)(gSharedMem + 0x8788 - 0x1A));
        CreateTrainerEyesNameSprites((u8 *)(gSharedMem + 0x8788));
        gPokenavState->callbackStep++;
        break;
    case 6:
        LoadTrainerEyesDescriptionLines();
        gPokenavState->callbackStep++;
    case 7:
        if (!SlideTrainerEyesPortraitIn() && !PrintTrainerEyesDescriptionStep())
			gPokenavState->callbackStep++;
        break;
    case 8:
        if (JOY_HELD(DPAD_UP) && gPokenavState->currIndex)
        {
			PlaySE(SE_SELECT);
			ChangeTrainerEyesDetailSelection(-1);
			gPokenavState->callbackStep = 0x10;
        }
        else if (JOY_HELD(DPAD_DOWN) && gPokenavState->currIndex < gPokenavState->lastListIndex)
        {
			PlaySE(SE_SELECT);
			ChangeTrainerEyesDetailSelection(1);
			gPokenavState->callbackStep = 0x10;
        }
		else if (JOY_NEW(B_BUTTON))
		{
            PlaySE(SE_SELECT);
            DestroyTrainerEyesNameSprites();
            InitTrainerEyesDescriptionErase();
            gPokenavState->callbackStep++;
        }
        break;
    case 9:
        if (!SlideTrainerEyesPortraitOut() && !EraseTrainerEyesDescriptionStep())
        {
			SetTrainerEyesRematchIconWindow(0);
			DestroyTrainerEyesPortrait();
			gPokenavState->callbackStep++;
		}
        break;
    case 10:
        RestorePokenavListSelection();
        gPokenavState->callbackStep++;
        break;
    case 11:
        BeginTrainerEyesDetailExitScroll();
        gPokenavState->callbackStep++;
        break;
    case 12:
        if (!UpdateTrainerEyesDetailScroll())
			gPokenavState->callbackStep++;
        break;
    case 13:
        InitTrainerEyesListRestore();
        gPokenavState->callbackStep++;
        break;
    case 14:
        if (!RestoreTrainerEyesListStep())
			gPokenavState->callbackStep++;
        break;
    case 15:
        PrintHelpBarText(HELPBAR_TRAINER_EYES_LIST);
        ToggleListArrows(FALSE);
        SetPokenavCallback(&HandleTrainerEyesListInput);
        PausePokenavCallbackForLink();
        break;
    case 16:
        if (!UpdateTrainerEyesDetailSelection())
			gPokenavState->callbackStep++;
        break;
    case 17:
        if (!Overworld_IsRecvQueueAtMax())
			gPokenavState->callbackStep = 0x8;
        break;
    }
}

void TrainerEyes_ReturnToMainMenu(void)
{
    switch (gPokenavState->callbackStep)
    {
    case 0:
        BeginNormalPaletteFade(gPokenavState->palettes, -1, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
			DestroyListArrows();
			DestroyPokenavLeftHeaderSprites(0x2);
			StopTrainerEyesRematchIconFlash();
			gPokenavState->callbackStep++;
		}
        break;
    case 2:
        SetPokenavCallback(&OpenPokenavMenuNotInitial);
        break;
    }
}

void ShutdownPokenav(void)
{
    if (!gPokenavState->callbackStep)
    {
        PlaySE(SE_POKENAV_OFF);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gPokenavState->callbackStep++;
    }
    else
    {
        if (!gPaletteFade.active)
        {
			StopConditionGraphScanlineEffect();
			CB2_ReturnToFieldWithOpenMenu();
		}
    }
}

void StartPokenavMenuTransition(u8 menuType, u8 cursorPos, u8 menuGfxId)
{
    StartOptionAnimations_Exit();
    gPokenavState->transitionMenuType = menuType;
    gPokenavState->transitionCursorPos = cursorPos;
    gPokenavState->transitionStep = 0;
    gPokenavState->transitionGfxId = menuGfxId;
}

bool8 UpdatePokenavMenuTransition(void)
{
    switch (gPokenavState->transitionStep)
    {
    case 0:
        if (!UpdateMenuOptionSpritesSlideOut())
        {
            if (gPokenavState->transitionGfxId != POKENAV_GFX_MENUS_END)
                gPokenavState->transitionStep = 1;
            else
                gPokenavState->transitionStep = 3;
        }
        break;
    case 1:
        BeginPokenavLeftHeaderLoad(gPokenavState->transitionGfxId);
        gPokenavState->transitionStep++;
        // fallthrough
    case 2:
        if (!LoadPokenavLeftHeaderStep(gPokenavState->transitionGfxId))
            gPokenavState->transitionStep++;
        break;
    case 3:
        gPokenavState->cursorPos = gPokenavState->transitionCursorPos;
        switch (gPokenavState->transitionMenuType)
        {
        case POKENAV_MENU_TYPE_MAIN:
            gPokenavState->menuItemCount = POKENAV_MENUITEM_MAIN_COUNT;
            break;
        case POKENAV_MENU_TYPE_CONDITION:
            gPokenavState->menuItemCount = POKENAV_MENUITEM_CONDITION_COUNT;
            break;
        case POKENAV_MENU_TYPE_CONDITION_SEARCH:
            gPokenavState->menuItemCount = POKENAV_MENUITEM_CONDITION_SEARCH_COUNT;
            break;
        }
        InitPokenavMenuOptionSprites(gPokenavState->transitionMenuType);
        gPokenavState->transitionStep++;
        // fallthrough
    case 4:
        if (!CreateMenuOptionSprites(gPokenavState->transitionMenuType))
            gPokenavState->transitionStep++;
        break;
    case 5:
        if (!Overworld_IsRecvQueueAtMax())
            gPokenavState->transitionStep++;
        break;
    case 6:
        StartOptionAnimations_Enter();
        StartPokenavPaletteTransition(gPokenavState->transitionMenuType);
        gPokenavState->transitionStep++;
        break;
    case 7:
        if (!UpdateMenuOptionEntryHighlight())
        {
            PrintCurrentOptionDescription(gPokenavState->transitionMenuType, gPokenavState->cursorPos);
            gPokenavState->transitionStep++;
        }
        break;
    case 8:
        if (!UpdatePokenavPaletteTransition())
        {
            gPokenavState->transitionStep++;
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

// cursorPos and menuItemCount must be s8 in this func
bool8 UpdateMainMenuCursorPos(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        do
        {
            if (--gPokenavState->cursorPos < 0)
                gPokenavState->cursorPos = gPokenavState->menuItemCount - 1;
        } while (!gPokenavState->mainMenuItemIds[gPokenavState->cursorPos]);
        return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        do
        {
            if (++gPokenavState->cursorPos >= gPokenavState->menuItemCount)
                gPokenavState->cursorPos = 0;
        } while (!gPokenavState->mainMenuItemIds[gPokenavState->cursorPos]);
        return TRUE;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 6, 10, 2, 4);
#endif
    return FALSE;
}

static bool8 UpdateMenuCursorPos(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        if (--gPokenavState->cursorPos < 0)
            gPokenavState->cursorPos = gPokenavState->menuItemCount - 1;
        return TRUE;
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        if (++gPokenavState->cursorPos >= gPokenavState->menuItemCount)
            gPokenavState->cursorPos = 0;
        return TRUE;
    }
#if DEBUG
	if (gLinkOpen == TRUE)
		PrintDebugHex(gLink.recvQueue.count, 6, 10, 2, 4);
#endif
    return FALSE;
}

void SetPokenavDisplayForTransition(void)
{
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_BG1_ON;
}

void SetPokenavDisplayForMenu(void)
{
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
}

void SetPokenavDisplayForScreen(u8 screenId)
{
    switch (screenId) {
    case POKENAV_SCREEN_MENU:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
        break;
    case POKENAV_SCREEN_REGION_MAP:
        REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
        break;
    case POKENAV_SCREEN_RIBBONS_SUMMARY:
    case POKENAV_SCREEN_MON_LIST:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
        break;
    case POKENAV_SCREEN_CONDITION_GRAPH:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        break;
    case POKENAV_SCREEN_TRAINER_EYES:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        break;
    }
}

void PausePokenavCallbackForLink(void)
{
    sPokenavCallbackBeforeLinkWait = gPokenavState->currentMenuCb1;
    gPokenavState->currentMenuCb1 = &WaitForPokenavLinkQueue;
    gPokenavState->currentMenuCb1();
}

void WaitForPokenavLinkQueue(void)
{
    if (Overworld_IsRecvQueueAtMax() != TRUE)
        gPokenavState->currentMenuCb1 = sPokenavCallbackBeforeLinkWait;
}
