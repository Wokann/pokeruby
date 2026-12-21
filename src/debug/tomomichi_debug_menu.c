#if DEBUG
#include "global.h"
#include "constants/rgb.h"
#include "ewram.h"
#include "string_util.h"
#include "palette.h"
#include "data.h"
#include "event_data.h"
#include "constants/flags.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "overworld.h"
#include "script.h"
#include "menu.h"
#include "start_menu.h"
#include "main.h"
#include "contest.h"
#include "contest_painting.h"
#include "sound.h"
// TRN: If anyone wants to translate the dummy options, they are welcome to :P

static u16 sPicTest_Species;
static u32 sPicTest_OTID;
static u32 sPicTest_Personality;
static u8 sPicTest_ContestType;
static u8 sPicTest_MuseumArtTitleType;
static u8 sPicTest_PreviewType;
static u8 sFlagAndVarTest_WhichSubmenu;
static u8 sPicTest_StringBuffer[POKEMON_NAME_LENGTH + 3];
static u8 sTopMenuCursorPos;
static u8 sTrickRelatedMenuCursorPos;
static u8 sControlEventsCursorPos;
static u8 sControlFlagsCursorPos;
static u8 sControlWORKCursorPos;

static bool8 ArtMusGraphics(void);
static bool8 DummyMenuAction(void);
static bool8 ContestGraphics(void);
static bool8 ContestGraphics_Show(void);
static bool8 ControlEvents(void);
static bool8 ControlFlags(void);
static bool8 ControlWorks(void);
static bool8 MuseumGraphics_Show(void);
static bool8 PreviewData(void);
static bool8 TrickHouse(void);
static bool8 InitDebugWindow(void);
static bool8 TopMenu_HandleInput(void);
static bool8 ContestGraphics_HandleInput(void);
static bool8 ArtMusGraphics_HandleInput(void);
static bool8 PreviewData_HandleInput(void);
static bool8 TrickHouse_HandleInput(void);
static bool8 ControlEvents_HandleInput(void);
static bool8 ControlFlags_HandleInput(void);
static bool8 ControlWorks_HandleInput(void);
static bool8 ControlEvents_InitSubmenu1(void);
static bool8 ControlEvents_InitSubmenu2(void);
static bool8 ControlEvents_Events1_HandleInput(void);
static bool8 ControlEvents_Events2_HandleInput(void);
static bool8 CallScript_DoHallOfFame(void);
static bool8 CallScript_GiveCoinCaseIfNotAlreadyOwned(void);
static bool8 CallScript_SetOldaleStateAfterRoute103Rival(void);
static bool8 CallScript_OpenNewMauville(void);
static bool8 CallScript_GiveSSTicketAndDoHallOfFame(void);
static bool8 CallScript_GiveKyogreEgg(void);
static bool8 CallScript_FillBag(void);
static bool8 CallScript_FillDecorationStorage(void);
static bool8 CallScript_GiveAllCoins(void);
static bool8 CallScript_OpenSootopolisGym(void);
static bool8 CallScript_SetMoneyTo0(void);
static bool8 CallScript_FillPartyWithShroomish(void);
static bool8 CallScript_FillPartyWithBarboach(void);
static bool8 CallScript_GiveShroomishEgg(void);
static bool8 CallScript_GiveBarboachEgg(void);
static bool8 ContestGraphics_WaitForFade(void);
static bool8 MuseumGraphics_WaitForFade(void);
static bool8 ControlFlags_EventFlag_InitSubmenu(void);
static bool8 ControlFlags_EventFlag_HandleCategoryInput(void);
static bool8 ControlFlags_EventFlag_FieldMovesAndDevon_InitPage(void);
static bool8 ControlFlags_EventFlag_KeyItems_InitPage(void);
static bool8 ControlFlags_EventFlag_Other1_InitPage(void);
static bool8 ControlFlags_EventFlag_WallyAndDoors_InitPage(void);
static bool8 ControlFlags_EventFlag_TrickHouseAndGym_InitPage(void);
static bool8 ControlFlags_EventFlag_SupportAndOther_InitPage(void);
static bool8 ControlFlags_EventFlag_FanClubAndOther_InitPage(void);
static bool8 ControlFlags_EventFlag_Other2_InitPage(void);
static bool8 ControlFlags_EventFlag_Other6_InitPage(void);
static bool8 ControlFlags_EventFlag_HandlePageInput(void);
static void ControlFlags_EventFlag_ToggleSelection(u8, u8);
static void ControlFlags_EventFlag_PrintPageValues(u8);
static bool8 ControlFlags_VanishFlag_InitSubmenu(void);
static bool8 ControlFlags_VanishFlag_HandleCategoryInput(void);
static bool8 ControlFlags_VanishFlag_Kecleon_InitPage(void);
static bool8 ControlFlags_VanishFlag_OtherAndSupport_InitPage(void);
static bool8 ControlFlags_VanishFlag_BirchAndFighter_InitPage(void);
static bool8 ControlFlags_VanishFlag_WallyAndWeather_InitPage(void);
static bool8 ControlFlags_VanishFlag_OtherAndSteven_InitPage(void);
static bool8 ControlFlags_VanishFlag_Pokemon_InitPage(void);
static bool8 ControlFlags_VanishFlag_MomAndSupport_InitPage(void);
static bool8 ControlFlags_VanishFlag_MrBriney_InitPage(void);
static bool8 ControlFlags_VanishFlag_Support_InitPage(void);
static bool8 ControlFlags_VanishFlag_HandlePageInput(void);
static void ControlFlags_VanishFlag_ToggleSelection(u8, u8);
static void ControlFlags_VanishFlag_PrintPageValues(u8);
static bool8 ControlFlags_TrainerFlag_InitSubmenu(void);
static bool8 ControlFlags_TrainerFlag_HandleCategoryInput(void);
static bool8 ControlFlags_TrainerFlag_GymLeaders_InitPage(void);
static bool8 ControlFlags_TrainerFlag_EliteFour_InitPage(void);
static bool8 ControlFlags_TrainerFlag_Wally_InitPage(void);
static bool8 ControlFlags_TrainerFlag_HandlePageInput(void);
static void ControlFlags_TrainerFlag_ToggleSelection(u8, u8);
static void ControlFlags_TrainerFlag_PrintPageValues(u8);
static bool8 ControlFlags_SysFlag_InitSubmenu(void);
static bool8 ControlFlags_SysFlag_HandleCategoryInput(void);
static bool8 ControlFlags_SysFlag_Badges_InitPage(void);
static bool8 ControlFlags_SysFlag_TownsVisited_InitPage(void);
static bool8 ControlFlags_SysFlag_CitiesVisited_InitPage(void);
static bool8 ControlFlags_SysFlag_Acquired_InitPage(void);
static bool8 ControlFlags_SysFlag_Other1_InitPage(void);
static bool8 ControlFlags_SysFlag_Other2_InitPage(void);
static bool8 ControlFlags_SysFlag_Other3_InitPage(void);
static bool8 ControlFlags_SysFlag_Other4_InitPage(void);
static bool8 ControlFlags_SysFlag_Landmarks_InitPage(void);
static bool8 ControlFlags_SysFlag_HandlePageInput(void);
static void ControlFlags_SysFlag_ToggleSelection(u8, u8);
static void ControlFlags_SysFlag_PrintPageValues(u8);
static bool8 ControlFlags_FH_OBJ_InitSubmenu(void);
static bool8 ControlFlags_FH_OBJ_HandleInput(void);
static bool8 ControlFlags_FH_OBJ00_08_InitSubsubmenu(void);
static bool8 ControlFlags_FH_OBJ09_15_InitSubsubmenu(void);
static bool8 ControlFlags_FH_OBJ_Subsubmenu_HandleInput(void);
static void ControlFlags_FH_OBJ_FlagToggle(u8, u8);
static void ControlFlags_FH_OBJ_UpdateDisplay(u8);
static bool8 ControlFlags_FH_InitSubmenu(void);
static bool8 ControlFlags_FH_HandleInput(void);
static bool8 ControlFlags_FH00_08_InitSubsubmenu(void);
static bool8 ControlFlags_FH09_15_InitSubsubmenu(void);
static bool8 ControlFlags_FH_Subsubmenu_HandleInput(void);
static void ControlFlags_FH_FlagToggle(u8, u8);
static void ControlFlags_FH_UpdateDisplay(u8);
static bool8 ControlFlags_BallVanishFlag_InitSubmenu(void);
static bool8 ControlFlags_BallVanishFlag_HandleCategoryInput(void);
static bool8 ControlFlags_BallVanishFlag_Part1_InitPage(void);
static bool8 ControlFlags_BallVanishFlag_HandlePageInput(void);
static void ControlFlags_BallVanishFlag_ToggleSelection(u8, u8);
static void ControlFlags_BallVanishFlag_PrintPageValues(u8);
static bool8 ControlWorks_AnsWork_InitSubmenu(void);
static bool8 ControlWorks_AnsWork_HandleInput(void);
static void ControlWorks_AnsWork_PrintRESULT(void);
static void ControlWorks_AnsWork_AdjustRESULT(void);
static bool8 ControlWorks_SaveWork_InitSubmenu(void);
static bool8 ControlWorks_SaveWork_HandleInput(void);
static bool8 ControlWorks_SaveWork_Town_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_City_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_Route101To109_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_Route110To118_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_Route119To127_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_Route128To134_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_RoomTown_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_RoomCity_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_Dungeon_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWork_Subsubmenu_HandleInput(void);
static void ControlWorks_SaveWork_PrintPageValues(u8);
static void ControlWorks_SaveWork_AdjustSelection(u8, u8);
static bool8 ControlWorks_SaveWorkPart2_InitSubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_HandleInput(void);
static bool8 ControlWorks_SaveWorkPart2_SP_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_RoomR110Part1TrickHouse_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_RoomR110Part2_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_RoomLoad_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_Other1_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_Other2_InitSubsubmenu(void);
static bool8 ControlWorks_SaveWorkPart2_HandlePageInput(void);
static void ControlWorks_SaveWorkPart2_PrintPageValues(u8);
static void ControlWorks_SaveWorkPart2_AdjustSelection(u8, u8);
static bool8 ControlWorks_SysWork_InitSubmenu(void);
static bool8 ControlWorks_SysWork_HandleCategoryInput(void);
static bool8 ControlWorks_SysWork_CyclingRoad_InitPage(void);
static bool8 ControlWorks_SysWork_SizeRecords_InitPage(void);
static bool8 ControlWorks_SysWork_Counters_InitPage(void);
static bool8 ControlWorks_SysWork_Other1_InitPage(void);
static bool8 ControlWorks_SysWork_Other2_InitPage(void);
static bool8 ControlWorks_SysWork_HandlePageInput(void);
static void ControlWorks_SysWork_AdjustSelection(u8, u8);
static void ControlWorks_SysWork_PrintPageValues(u8);
static bool8 ControlWorks_LocalWork_InitSubmenu(void);
static bool8 ControlWorks_LocalWork_HandleCategoryInput(void);
static bool8 ControlWorks_LocalWork_0To8_InitPage(void);
static bool8 ControlWorks_LocalWork_9To15_InitPage(void);
static bool8 ControlWorks_LocalWork_HandlePageInput(void);
static void ControlWorks_LocalWork_AdjustSelection(u8, u8);
static void ControlWorks_LocalWork_PrintPageValues(u8);
static bool8 ControlWorks_ObjWork_InitSubmenu(void);
static bool8 ControlWorks_ObjWork_HandleCategoryInput(void);
static bool8 ControlWorks_ObjWork_0To8_InitPage(void);
static bool8 ControlWorks_ObjWork_9To15_InitPage(void);
static bool8 ControlWorks_ObjWork_HandlePageInput(void);
static void ControlWorks_ObjWork_PrintPageValues(u8);
static void ControlWorks_ObjWork_AdjustSelection(u8, u8);
static bool8 TrickRelated_Level_InitSubmenu(void);
static bool8 TrickRelated_TrickMaster_InitSubmenu(void);
static bool8 TrickRelated_Level_HandleInput(void);
static bool8 TrickRelated_TrickMaster_HandleInput(void);
static bool8 PreviewGraphics_Show(void);
static bool8 PreviewGraphics_WaitForFade(void);
static void PicTest_SelectPokemon(void);
static void PicTest_SelectPersonality(void);
static void ContestPicTest_SelectContestType(void);
static void MuseumArtPicTest_SelectTitleType(void);
static void PreviewPicTest_SelectType(void);
static void PicTest_Redraw(u8 picTestMode);
static void PrepareDebugOverlayBeforeShowingContestPainting(u8 picTestMode);
static void PrintBool(u8, u8, bool8);
static void PrintUnsignedShort(u8, u8, u16);

extern const u8 DebugScript_SetGameClearFlags[];
extern const u8 DebugScript_GiveCoinCaseIfMissing[];
extern const u8 DebugScript_FinishRoute103RivalEvent[];
extern const u8 DebugScript_OpenNewMauville[];
extern const u8 DebugScript_GiveSSTicketAndSetGameClearFlags[];
extern const u8 DebugScript_GiveKyogreEgg[];
extern const u8 DebugScript_FillBag[];
extern const u8 DebugScript_FillDecorationStorage[];
extern const u8 DebugScript_AddMaxCoins[];
extern const u8 DebugScript_OpenSootopolisGym[];
extern const u8 DebugScript_ClearMoney[];
extern const u8 DebugScript_FillPartyWithShroomish[];
extern const u8 DebugScript_FillPartyWithBarboach[];
extern const u8 DebugScript_GiveShroomishEgg[];
extern const u8 DebugScript_GiveBarboachEgg[];

static const u8 sString_ContestGraphics[] = _("Contest graphics");
static const u8 sString_ArtMuseumGraphics[] = _("Art Mus. graphics");
static const u8 sString_PreviewData[] = _("Preview data");
static const u8 sString_TrickHouse[] = _("TRICK HOUSE");
static const u8 sString_ControlEvents[] = _("Control events");
static const u8 sString_ControlFlags[] = _("Control flags");
static const u8 sString_ControlWORK[] = _("Control WORK");

static const struct MenuAction sMenuActions_TopMenu[] = {
    {sString_ContestGraphics, {.u8_void = ContestGraphics}},
    {sString_ArtMuseumGraphics, {.u8_void = ArtMusGraphics}},
    {sString_PreviewData, {.u8_void = PreviewData}},
    {sString_TrickHouse, {.u8_void = TrickHouse}},
    {sString_ControlEvents, {.u8_void = ControlEvents}},
    {sString_ControlFlags, {.u8_void = ControlFlags}},
    {sString_ControlWORK, {.u8_void = ControlWorks}},
};

#if (ENGLISH && REVISION == 0)
static const u8 sString_ContestMenuTitle[] = _("コンテスト");

static const u8 sString_Contest_PokemonNo[] = _("ポケモンナンバー");
static const u8 sString_Contest_Personality[] = _("こせいらんすう");
static const u8 sString_Contest_Type[] = _("コンテストしゅるい");
static const u8 sString_Contest_PokeArt[] = _("ひょうじ");
#else
static const u8 sString_ContestMenuTitle[] = _("Contest");

static const u8 sString_Contest_PokemonNo[] = _("Pokémon No.");
static const u8 sString_Contest_Personality[] = _("ID rnd. digit");
static const u8 sString_Contest_Type[] = _("Contest Type");
static const u8 sString_Contest_PokeArt[] = _("Poké Art");
#endif

static const struct MenuAction sMenuActions_ContestPicTest[] = {
    {sString_Contest_PokemonNo, {.u8_void = DummyMenuAction}},
    {sString_Contest_Personality, {.u8_void = DummyMenuAction}},
    {sString_Contest_Type, {.u8_void = DummyMenuAction}},
    {sString_Contest_PokeArt, {.u8_void = ContestGraphics_Show}}
};

#if (ENGLISH && REVISION == 0)
static const u8 sString_Contest_ArtMuseumTitle[] = _("びじゅつかん");

static const u8 sString_Contest_ArtMuseum_PokemonNo[] = _("ポケモンナンバー");
static const u8 sString_Contest_ArtMuseum_Personality[] = _("こせいらんすう");
static const u8 sString_Contest_ArtMuseum_Type[] = _("タイトルしゅるい");
static const u8 sString_Contest_ArtMuseum_PokeArt[] = _("ひょうじ");
#else
static const u8 sString_Contest_ArtMuseumTitle[] = _("Art Mus.");

static const u8 sString_Contest_ArtMuseum_PokemonNo[] = _("Pokémon No.");
static const u8 sString_Contest_ArtMuseum_Personality[] = _("ID rnd. digit");
static const u8 sString_Contest_ArtMuseum_Type[] = _("Title Type");
static const u8 sString_Contest_ArtMuseum_PokeArt[] = _("Poké Art");
#endif

static const struct MenuAction sMenuActions_ArtMuseumPicTest[] = {
    {sString_Contest_ArtMuseum_PokemonNo, {.u8_void = DummyMenuAction}},
    {sString_Contest_ArtMuseum_Personality, {.u8_void = DummyMenuAction}},
    {sString_Contest_ArtMuseum_Type, {.u8_void = DummyMenuAction}},
    {sString_Contest_ArtMuseum_PokeArt, {.u8_void = MuseumGraphics_Show}}
};

#if (ENGLISH && REVISION == 0)
static const u8 sString_Contest_PreviewTitle[] = _("プレビュー");

static const u8 sString_Contest_Preview_PokemonNo[] = _("ポケモンナンバー");
static const u8 sString_Contest_Preview_Personality[] = _("こせいらんすう");
static const u8 sString_Contest_Preview_Type[] = _("しゅるい");
static const u8 sString_Contest_Preview_PokeArt[] = _("ひょうじ");
#else
static const u8 sString_Contest_PreviewTitle[] = _("Preview");

static const u8 sString_Contest_Preview_PokemonNo[] = _("Pokémon No.");
static const u8 sString_Contest_Preview_Personality[] = _("ID rnd. digit");
static const u8 sString_Contest_Preview_Type[] = _("Type");
static const u8 sString_Contest_Preview_PokeArt[] = _("Poké Art");
#endif

static const struct MenuAction sMenuActions_PreviewPicTest[] = {
    {sString_Contest_Preview_PokemonNo, {.u8_void = DummyMenuAction}},
    {sString_Contest_Preview_Personality, {.u8_void = DummyMenuAction}},
    {sString_Contest_Preview_Type, {.u8_void = DummyMenuAction}},
    {sString_Contest_Preview_PokeArt, {.u8_void = PreviewGraphics_Show}}
};

#if (ENGLISH && REVISION == 0)
static const u8 sString_TrickRelated[] = _("カラクリかんれん");
#else
static const u8 sString_TrickRelated[] = _("Trick related");
#endif

static const u8 sString_TrickRelated_Level[] = _("Level");

#if (ENGLISH && REVISION == 0)
static const u8 sString_TrickRelated_TrickMaster[] = _("MASTER");
#else
static const u8 sString_TrickRelated_TrickMaster[] = _("Trick Master");
#endif

static const struct MenuAction sMenuActions_TrickRelated[] = {
    {sString_TrickRelated_Level, {.u8_void = TrickRelated_Level_InitSubmenu}},
    {sString_TrickRelated_TrickMaster, {.u8_void = TrickRelated_TrickMaster_InitSubmenu}}
};

static const u8 sString_Event1[] = DTR("パート1", "PART 1");
static const u8 sString_Event2[] = DTR("パート2", "PART 2");

static const struct MenuAction sMenuActions_ControlEvents[] = {
    {sString_Event1, {.u8_void = ControlEvents_InitSubmenu1}},
    {sString_Event2, {.u8_void = ControlEvents_InitSubmenu2}}
};

static const u8 sString_EventFlag[] = DTR("イベントFLAG", "EVENT FLAG");
static const u8 sString_VanishFlag[] = DTR("バニシュFLAG", "VANISH FLAG");
static const u8 sString_TrainerFlag[] = DTR("トレーナーFLAG", "TRAINER FLAG");
static const u8 sString_SysFlag[] = _("SYSFLAG");
static const u8 sString_BallVanishFlag[] = DTR("BALLバニシュFLAG", "VANISH FLAG");
static const u8 sString_FH[] = _("FH");
static const u8 sString_FH_OBJ[] = _("FH-OBJ");

static const struct MenuAction sMenuActions_ControlFlags[] = {
    {sString_EventFlag, {.u8_void = ControlFlags_EventFlag_InitSubmenu}},
    {sString_VanishFlag, {.u8_void = ControlFlags_VanishFlag_InitSubmenu}},
    {sString_TrainerFlag, {.u8_void = ControlFlags_TrainerFlag_InitSubmenu}},
    {sString_SysFlag, {.u8_void = ControlFlags_SysFlag_InitSubmenu}},
    {sString_BallVanishFlag, {.u8_void = ControlFlags_BallVanishFlag_InitSubmenu}},
    {sString_FH, {.u8_void = ControlFlags_FH_InitSubmenu}},
    {sString_FH_OBJ, {.u8_void = ControlFlags_FH_OBJ_InitSubmenu}}
};

static const u8 sString_SaveWork[] = _("SAVEWORK");
static const u8 sString_SysWork[] = _("SYSWORK");
static const u8 sString_LocalWork[] = _("LOCALWORK");
static const u8 sString_ObjWork[] = _("OBJWORK");
static const u8 sString_AnsWork[] = _("ANSWORK");
static const u8 sString_SaveWorkPart2[] = DTR("SAVEWORK パート2", "SAVEWORK PART 2");

static const struct MenuAction sMenuActions_ControlWorks[] = {
    {sString_SaveWork, {.u8_void = ControlWorks_SaveWork_InitSubmenu}},
    {sString_SysWork, {.u8_void = ControlWorks_SysWork_InitSubmenu}},
    {sString_LocalWork, {.u8_void = ControlWorks_LocalWork_InitSubmenu}},
    {sString_ObjWork, {.u8_void = ControlWorks_ObjWork_InitSubmenu}},
    {sString_AnsWork, {.u8_void = ControlWorks_AnsWork_InitSubmenu}},
    {sString_SaveWorkPart2, {.u8_void = ControlWorks_SaveWorkPart2_InitSubmenu}}
};

static const u8 sString_Clear_go[] = DTR("クリアご", "POSTGAME");
static const u8 sString_Coin_kounyuuka[] = DTR("コインこうにゅうかのう", ",Get COIN CASE");
static const u8 sString_Oldale_supporter_set[] = DTR("コトキサポーターセット", "OLDALE POST RIVAL");
static const u8 sString_New_Mauville_open[] = DTR("ニューキンセツOPEN", "Open NEW MAUVILLE");
static const u8 sString_Renrakusen_ni_noreru[] = DTR("れんらくせんにのれる", "Get S.S. TICKET");
static const u8 sString_Egg_tsuika[] = DTR("タマゴついか", "Get KYOGRE EGG");
static const u8 sString_Item_ippai[] = DTR("アイテムいっぱい", "Max Items");
static const u8 sString_Gezzu_ippai[] = DTR("グッズいっぱい", "Max Decorations");
static const u8 sString_Coin_ippai[] = DTR("COINいっぱい", "Max COINS");

static const struct MenuAction sMenuActions_ControlEvents_Events1[] = {
    {sString_Clear_go, {.u8_void = CallScript_DoHallOfFame}},
    {sString_Coin_kounyuuka, {.u8_void = CallScript_GiveCoinCaseIfNotAlreadyOwned}},
    {sString_Oldale_supporter_set, {.u8_void = CallScript_SetOldaleStateAfterRoute103Rival}},
    {sString_New_Mauville_open, {.u8_void = CallScript_OpenNewMauville}},
    {sString_Renrakusen_ni_noreru, {.u8_void = CallScript_GiveSSTicketAndDoHallOfFame}},
    {sString_Egg_tsuika, {.u8_void = CallScript_GiveKyogreEgg}},
    {sString_Item_ippai, {.u8_void = CallScript_FillBag}},
    {sString_Gezzu_ippai, {.u8_void = CallScript_FillDecorationStorage}},
    {sString_Coin_ippai, {.u8_void = CallScript_GiveAllCoins}}
};

// Note: JP text says Dewford Gym for some reason.
static const u8 sString_SootpolisGymOpen[] = DTR("ムロジムOPEN", "Open SOOTOPOLIS GYM");
static const u8 sString_MoneyTo0[] = DTR("おかねを0へ", "Set money to 0");
static const u8 sString_BarboachFull[] = DTR("ドジョッチ　FULL", "Full BARBOACH PARTY");
static const u8 sString_ShroomishFull[] = DTR("キノココ　FULL", "Full SHROOMISH PARTY");
static const u8 sString_BarboachEgg[] = DTR("ドジョッチ　タマゴ", "Get BARBOACH EGG");
static const u8 sString_ShroomishEgg[] = DTR("キノココ　タマゴ", "Get SHROOMISH EGG");

static const struct MenuAction sMenuActions_ControlEvents_Events2[] = {
    {sString_SootpolisGymOpen, {.u8_void = CallScript_OpenSootopolisGym}},
    {sString_MoneyTo0, {.u8_void = CallScript_SetMoneyTo0}},
    {sString_BarboachFull, {.u8_void = CallScript_FillPartyWithShroomish}},
    {sString_ShroomishFull, {.u8_void = CallScript_FillPartyWithBarboach}},
    {sString_BarboachEgg, {.u8_void = CallScript_GiveShroomishEgg}},
    {sString_ShroomishEgg, {.u8_void = CallScript_GiveBarboachEgg}}
};

static const u8 sString_Answork_Mikansei[] = DTR("ANSWORK　みかんせい", "ANSWORK Incomplete");

static const struct MenuAction sMenuActions_ControlEvents_AnsWork[] = {
    {sString_Answork_Mikansei, {.u8_void = DummyMenuAction}}
};

static const u8 sString_FH_OBJ00_08[] = _("FHーOBJ00ー08");
static const u8 sString_FH_OBJ09_15[] = _("FHーOBJ09ー15");

static const struct MenuAction sMenuActions_ControlFlags_FH_OBJ[] = {
    {sString_FH_OBJ00_08, {.u8_void = ControlFlags_FH_OBJ00_08_InitSubsubmenu}},
    {sString_FH_OBJ09_15, {.u8_void = ControlFlags_FH_OBJ09_15_InitSubsubmenu}}
};

static const u8 sString_FH_OBJ00[] = _("FHーOBJ00");
static const u8 sString_FH_OBJ01[] = _("FHーOBJ01");
static const u8 sString_FH_OBJ02[] = _("FHーOBJ02");
static const u8 sString_FH_OBJ03[] = _("FHーOBJ03");
static const u8 sString_FH_OBJ04[] = _("FHーOBJ04");
static const u8 sString_FH_OBJ05[] = _("FHーOBJ05");
static const u8 sString_FH_OBJ06[] = _("FHーOBJ06");
static const u8 sString_FH_OBJ07[] = _("FHーOBJ07");
static const u8 sString_FH_OBJ08[] = _("FHーOBJ08");

static const struct MenuAction sMenuActions_ControlFlags_FH_OBJ00_08[] = {
    {sString_FH_OBJ00, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ01, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ02, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ03, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ04, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ05, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ06, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ07, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ08, {.u8_void = DummyMenuAction}}
};

static const u8 sString_FH_OBJ09[] = _("FH-OBJ09");
static const u8 sString_FH_OBJ10[] = _("FH-OBJ10");
static const u8 sString_FH_OBJ11[] = _("FH-OBJ11");
static const u8 sString_FH_OBJ12[] = _("FH-OBJ12");
static const u8 sString_FH_OBJ13[] = _("FH-OBJ13");
static const u8 sString_FH_OBJ14[] = _("FH-OBJ14");
static const u8 sString_FH_OBJ15[] = _("FH-OBJ15");
static const u8 sText_FH_OBJ09_15_Empty1[] = _("");
static const u8 sText_FH_OBJ09_15_Empty2[] = _("");

static const struct MenuAction sMenuActions_ControlFlags_FH_OBJ09_15[] = {
    {sString_FH_OBJ09, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ10, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ11, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ12, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ13, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ14, {.u8_void = DummyMenuAction}},
    {sString_FH_OBJ15, {.u8_void = DummyMenuAction}},
    {sText_FH_OBJ09_15_Empty1, {.u8_void = DummyMenuAction}},
    {sText_FH_OBJ09_15_Empty2, {.u8_void = DummyMenuAction}}
};

static const u8 sControlFlags_FH_OBJ_CountsArray[] = {9, 7};

static const u16 sControlFlags_FH_OBJ_FlagsArrays[][9] = {
    {FLAG_TEMP_11, FLAG_TEMP_12, FLAG_TEMP_13, FLAG_TEMP_14, FLAG_TEMP_15, FLAG_TEMP_16, FLAG_TEMP_17, FLAG_TEMP_18, FLAG_TEMP_19},
    {FLAG_TEMP_1A, FLAG_TEMP_1B, FLAG_TEMP_1C, FLAG_TEMP_1D, FLAG_TEMP_1E, FLAG_TEMP_1F, FLAG_TEMP_20}
};

static const u8 sText_FH00_08[] = _("FH-00-08");
static const u8 sText_FH09_15[] = _("FH-09-15");

static const struct MenuAction sMenuActions_ControlFlags_FH[] = {
    {sText_FH00_08, {.u8_void = ControlFlags_FH00_08_InitSubsubmenu}},
    {sText_FH09_15, {.u8_void = ControlFlags_FH09_15_InitSubsubmenu}}
};

static const u8 sText_FH00[] = _("FH-00");
static const u8 sText_FH01[] = _("FH-01");
static const u8 sText_FH02[] = _("FH-02");
static const u8 sText_FH03[] = _("FH-03");
static const u8 sText_FH04[] = _("FH-04");
static const u8 sText_FH05[] = _("FH-05");
static const u8 sText_FH06[] = _("FH-06");
static const u8 sText_FH07[] = _("FH-07");
static const u8 sText_FH08[] = _("FH-08");

static const struct MenuAction sMenuActions_ControlFlags_FH00_08[] = {
    {sText_FH00, {.u8_void = DummyMenuAction}},
    {sText_FH01, {.u8_void = DummyMenuAction}},
    {sText_FH02, {.u8_void = DummyMenuAction}},
    {sText_FH03, {.u8_void = DummyMenuAction}},
    {sText_FH04, {.u8_void = DummyMenuAction}},
    {sText_FH05, {.u8_void = DummyMenuAction}},
    {sText_FH06, {.u8_void = DummyMenuAction}},
    {sText_FH07, {.u8_void = DummyMenuAction}},
    {sText_FH08, {.u8_void = DummyMenuAction}}
};

static const u8 sText_FH09[] = _("FHー09");
static const u8 sText_FH10[] = _("FHー10");
static const u8 sText_FH11[] = _("FHー11");
static const u8 sText_FH12[] = _("FHー12");
static const u8 sText_FH13[] = _("FHー13");
static const u8 sText_FH14[] = _("FHー14");
static const u8 sText_FH15[] = _("FHー15");
static const u8 sText_FH09_15_Empty1[] = _("");
static const u8 sText_FH09_15_Empty2[] = _("");

static const struct MenuAction sMenuActions_ControlFlags_FH09_15[] = {
    {sText_FH09, {.u8_void = DummyMenuAction}},
    {sText_FH10, {.u8_void = DummyMenuAction}},
    {sText_FH11, {.u8_void = DummyMenuAction}},
    {sText_FH12, {.u8_void = DummyMenuAction}},
    {sText_FH13, {.u8_void = DummyMenuAction}},
    {sText_FH14, {.u8_void = DummyMenuAction}},
    {sText_FH15, {.u8_void = DummyMenuAction}},
    {sText_FH09_15_Empty1, {.u8_void = DummyMenuAction}},
    {sText_FH09_15_Empty2, {.u8_void = DummyMenuAction}}
};

static const u8 sControlFlags_FH_CountsArray[] = {9, 7};

static const u16 sControlFlags_FH_FlagsArrays[][9] = {
    {FLAG_TEMP_1, FLAG_TEMP_2, FLAG_TEMP_3, FLAG_TEMP_4, FLAG_TEMP_5, FLAG_TEMP_6, FLAG_TEMP_7, FLAG_TEMP_8, FLAG_TEMP_9},
    {FLAG_TEMP_A, FLAG_TEMP_B, FLAG_TEMP_C, FLAG_TEMP_D, FLAG_TEMP_E, FLAG_TEMP_F, FLAG_TEMP_10}
};

static const u8 sText_SysFlag_Badges[] = DTR("BATCH", "BADGE");
static const u8 sText_SysFlag_TownsVisited[] = DTR("タウンとうちゃく", "Towns arrived");
static const u8 sText_SysFlag_CitiesVisited[] = DTR("シティとうちゃく", "Cities arrived");
static const u8 sText_SysFlag_Acquired[] = _("GET");
static const u8 sText_SysFlag_Other1[] = DTR("そのた1", "Other 1");
static const u8 sText_SysFlag_Other2[] = DTR("そのた2", "Other 2");
static const u8 sText_SysFlag_Other3[] = DTR("そのた3", "Other 3");
static const u8 sText_SysFlag_Other4[] = DTR("そのた4", "Other 4");
static const u8 sText_SysFlag_Landmarks[] = DTR("そのた　とうちゃく", "Others arrived");

static const struct MenuAction sMenuActions_SysFlagCategories[] = {
    {sText_SysFlag_Badges, {.u8_void = ControlFlags_SysFlag_Badges_InitPage}},
    {sText_SysFlag_TownsVisited, {.u8_void = ControlFlags_SysFlag_TownsVisited_InitPage}},
    {sText_SysFlag_CitiesVisited, {.u8_void = ControlFlags_SysFlag_CitiesVisited_InitPage}},
    {sText_SysFlag_Acquired, {.u8_void = ControlFlags_SysFlag_Acquired_InitPage}},
    {sText_SysFlag_Other1, {.u8_void = ControlFlags_SysFlag_Other1_InitPage}},
    {sText_SysFlag_Other2, {.u8_void = ControlFlags_SysFlag_Other2_InitPage}},
    {sText_SysFlag_Other3, {.u8_void = ControlFlags_SysFlag_Other3_InitPage}},
    {sText_SysFlag_Other4, {.u8_void = ControlFlags_SysFlag_Other4_InitPage}},
    {sText_SysFlag_Landmarks, {.u8_void = ControlFlags_SysFlag_Landmarks_InitPage}}
};

static const u8 sText_SysFlag_GetBadge01[] = _("BATCH01ーGET");
static const u8 sText_SysFlag_GetBadge02[] = _("BATCH02ーGET");
static const u8 sText_SysFlag_GetBadge03[] = _("BATCH03ーGET");
static const u8 sText_SysFlag_GetBadge04[] = _("BATCH04ーGET");
static const u8 sText_SysFlag_GetBadge05[] = _("BATCH05ーGET");
static const u8 sText_SysFlag_GetBadge06[] = _("BATCH06ーGET");
static const u8 sText_SysFlag_GetBadge07[] = _("BATCH07ーGET");
static const u8 sText_SysFlag_GetBadge08[] = _("BATCH08ーGET");

static const struct MenuAction sMenuActions_SysFlags_Badges[] = {
    {sText_SysFlag_GetBadge01, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge02, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge03, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge04, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge05, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge06, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge07, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_GetBadge08, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_VisitedLittlerootTown[] = _("T101ARRIVE");
static const u8 sText_SysFlag_VisitedOldaleTown[] = _("T102ARRIVE");
static const u8 sText_SysFlag_VisitedDewfordTown[] = _("T103ARRIVE");
static const u8 sText_SysFlag_VisitedLavaridgeTown[] = _("T104ARRIVE");
static const u8 sText_SysFlag_VisitedFallarborTown[] = _("T105ARRIVE");
static const u8 sText_SysFlag_VisitedVerdanturfTown[] = _("T106ARRIVE");
static const u8 sText_SysFlag_VisitedPacifidlogTown[] = _("T107ARRIVE");

static const struct MenuAction sMenuActions_SysFlags_TownsVisited[] = {
    {sText_SysFlag_VisitedLittlerootTown, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedOldaleTown, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedDewfordTown, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedLavaridgeTown, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedFallarborTown, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedVerdanturfTown, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedPacifidlogTown, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_VisitedPetalburgCity[] = _("C101ARRIVE");
static const u8 sText_SysFlag_VisitedSlateportCity[] = _("C102ARRIVE");
static const u8 sText_SysFlag_VisitedMauvilleCity[] = _("C103ARRIVE");
static const u8 sText_SysFlag_VisitedRustboroCity[] = _("C104ARRIVE");
static const u8 sText_SysFlag_VisitedFortreeCity[] = _("C105ARRIVE");
static const u8 sText_SysFlag_VisitedLilycoveCity[] = _("C106ARRIVE");
static const u8 sText_SysFlag_VisitedMossdeepCity[] = _("C107ARRIVE");
static const u8 sText_SysFlag_VisitedSootopolisCity[] = _("C108ARRIVE");
static const u8 sText_SysFlag_VisitedEverGrandeCity[] = _("C109ARRIVE");

static const struct MenuAction sMenuActions_SysFlags_CitiesVisited[] = {
    {sText_SysFlag_VisitedPetalburgCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedSlateportCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedMauvilleCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedRustboroCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedFortreeCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedLilycoveCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedMossdeepCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedSootopolisCity, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_VisitedEverGrandeCity, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_PokemonGet[] = _("SYSーPOKEMONーGET");
static const u8 sText_SysFlag_PokedexGet[] = _("SYSーZUKANーGET");
static const u8 sText_SysFlag_PokenavGet[] = _("SYSーPOKEGEARーGET");
static const u8 sText_SysFlag_RibbonGet[] = _("SYSーRIBBONーGET");

static const struct MenuAction sMenuActions_SysFlags_Acquired[] = {
    {sText_SysFlag_PokemonGet, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_PokedexGet, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_PokenavGet, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_RibbonGet, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_GameClear[] = _("SYSーGAMEーCLEAR");
static const u8 sText_SysFlag_ChatUsed[] = _("SYSーKAIWAーUSED");
static const u8 sText_SysFlag_UnlockedTrendySayings[] = _("SYSーNOWーOYAJIーMEET");
static const u8 sText_SysFlag_UseFlash[] = _("SYSーUSEーWAZAーFLASH");
static const u8 sText_SysFlag_UseStrength[] = _("SYSーUSEーWAZAーKAIRIKI");
static const u8 sText_SysFlag_WeatherControl[] = _("SYSーWEATHERーCTRL");
static const u8 sText_SysFlag_CyclingRoad[] = _("SYSーCYCLINGーROAD");
static const u8 sText_SysFlag_SafariMode[] = _("SYSーSAFARIーMODE");
static const u8 sText_SysFlag_CruiseMode[] = _("SYSーCRUISEーMODE");

static const struct MenuAction sMenuActions_SysFlags_Other1[] = {
    {sText_SysFlag_GameClear, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_ChatUsed, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_UnlockedTrendySayings, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_UseFlash, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_UseStrength, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_WeatherControl, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_CyclingRoad, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_SafariMode, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_CruiseMode, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_TvHome[] = _("SYSーTVーHOME");
static const u8 sText_SysFlag_TvWatch[] = _("SYSーTVーWATCH");
static const u8 sText_SysFlag_TvStart[] = _("SYSーTVSTART");
static const u8 sText_SysFlag_ChangedDewfordTrend[] = _("SYSーPOPWORDーINPUT");
static const u8 sText_SysFlag_MixRecord[] = _("SYSーMIXーRECORD");
static const u8 sText_SysFlag_ClockSet[] = _("SYSーCLOCKーSET");
static const u8 sText_SysFlag_CaveShip[] = _("SYSーCAVEーSHIP");
static const u8 sText_SysFlag_CaveWonder[] = _("SYSーCAVEーWONDER");
static const u8 sText_SysFlag_CaveBattle[] = _("SYSーCAVEーBATTLE");

static const struct MenuAction sMenuActions_SysFlags_Other2[] = {
    {sText_SysFlag_TvHome, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_TvWatch, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_TvStart, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_ChangedDewfordTrend, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_MixRecord, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_ClockSet, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_CaveShip, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_CaveWonder, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_CaveBattle, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_NationalDex[] = _("SYSーSPECIALーZUKAN");
static const u8 sText_SysFlag_ShoalTide[] = _("SYSーASASEーTIDE");
static const u8 sText_SysFlag_RibbonGetOther3[] = _("SYSーRIBBONーGET");
static const u8 sText_SysFlag_LanettePc[] = _("SYSーPASOーMAYUMI");
static const u8 sText_SysFlag_MysteryEventEnabled[] = _("SYSーEXDATAーENABLE");
static const u8 sText_SysFlag_BrailleDig[] = _("SYSーTENJIーANAWOHORU");
static const u8 sText_SysFlag_RegirockPuzzleCompleted[] = _("SYSーTENJIーKAIRIKI");
static const u8 sText_SysFlag_RegicePuzzleCompleted[] = _("SYSーTENJIーWAIT");
static const u8 sText_SysFlag_RegisteelPuzzleCompleted[] = _("SYSーTENJIーSORAWOTOBU");

static const struct MenuAction sMenuActions_SysFlags_Other3[] = {
    {sText_SysFlag_NationalDex, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_ShoalTide, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_RibbonGetOther3, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_LanettePc, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_MysteryEventEnabled, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_BrailleDig, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_RegirockPuzzleCompleted, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_RegicePuzzleCompleted, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_RegisteelPuzzleCompleted, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_EncounterUpItem[] = _("SYSーENCーUPーITEM");
static const u8 sText_SysFlag_EncounterDownItem[] = _("SYSーENEーDOWNーITEM");
static const u8 sText_SysFlag_SouthernIslandShipEnabled[] = _("SYSーKOKOROーEVENT");
static const u8 sText_SysFlag_TvLati[] = _("SYSーMOVEーPOKEーNEWS");
static const u8 sText_SysFlag_ShoalItem[] = _("SYSーASASEーITEM");
static const u8 sText_SysFlag_BDash[] = _("SYSーBーDASH");
static const u8 sText_SysFlag_ControlObjectDelete[] = _("SYSーCTRLーOBJーDELETE");
static const u8 sText_SysFlag_Other4_Empty1[] = _("");
static const u8 sText_SysFlag_Other4_Empty2[] = _("");

static const struct MenuAction sMenuActions_SysFlags_Other4[] = {
    {sText_SysFlag_EncounterUpItem, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_EncounterDownItem, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_SouthernIslandShipEnabled, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_TvLati, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_ShoalItem, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_BDash, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_ControlObjectDelete, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_Other4_Empty1, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_Other4_Empty2, {.u8_void = DummyMenuAction}}
};

static const u8 sText_SysFlag_SeafloorCavernLandmark[] = _("SYSーARRIVEーSUBMARINECAVE");
static const u8 sText_SysFlag_BattleTowerLandmark[] = _("SYSーARRIVEーBATTLETOWER");
static const u8 sText_SysFlag_SouthernIslandLandmark[] = _("SYSーARRIVEーISLAND");
static const u8 sText_SysFlag_PokemonLeagueFly[] = _("SYSーARRIVEーLEAGUE");
static const u8 sText_SysFlag_SkyPillarLandmark[] = _("SYSーARRIVEーSORANOHASHIRA");
static const u8 sText_SysFlag_Landmarks_Empty1[] = _("");
static const u8 sText_SysFlag_Landmarks_Empty2[] = _("");
static const u8 sText_SysFlag_Landmarks_Empty3[] = _("");
static const u8 sText_SysFlag_Landmarks_Empty4[] = _("");

static const struct MenuAction sMenuActions_SysFlags_Landmarks[] = {
    {sText_SysFlag_SeafloorCavernLandmark, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_BattleTowerLandmark, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_SouthernIslandLandmark, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_PokemonLeagueFly, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_SkyPillarLandmark, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_Landmarks_Empty1, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_Landmarks_Empty2, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_Landmarks_Empty3, {.u8_void = DummyMenuAction}},
    {sText_SysFlag_Landmarks_Empty4, {.u8_void = DummyMenuAction}}
};

static const u8 sSysFlagPageCounts[] = {8, 7, 9, 4, 9, 9, 9, 7, 5};

static const u16 sSysFlagPageFlags[][9] = {
    {FLAG_BADGE01_GET, FLAG_BADGE02_GET, FLAG_BADGE03_GET, FLAG_BADGE04_GET, FLAG_BADGE05_GET, FLAG_BADGE06_GET, FLAG_BADGE07_GET, FLAG_BADGE08_GET},
    {FLAG_VISITED_LITTLEROOT_TOWN, FLAG_VISITED_OLDALE_TOWN, FLAG_VISITED_DEWFORD_TOWN, FLAG_VISITED_LAVARIDGE_TOWN, FLAG_VISITED_FALLARBOR_TOWN, FLAG_VISITED_VERDANTURF_TOWN, FLAG_VISITED_PACIFIDLOG_TOWN},
    {FLAG_VISITED_PETALBURG_CITY, FLAG_VISITED_SLATEPORT_CITY, FLAG_VISITED_MAUVILLE_CITY, FLAG_VISITED_RUSTBORO_CITY, FLAG_VISITED_FORTREE_CITY, FLAG_VISITED_LILYCOVE_CITY, FLAG_VISITED_MOSSDEEP_CITY, FLAG_VISITED_SOOTOPOLIS_CITY, FLAG_VISITED_EVER_GRANDE_CITY},
    {FLAG_SYS_POKEMON_GET, FLAG_SYS_POKEDEX_GET, FLAG_SYS_POKENAV_GET, FLAG_SYS_RIBBON_GET},
    {FLAG_SYS_GAME_CLEAR, FLAG_SYS_CHAT_USED, FLAG_UNLOCKED_TRENDY_SAYINGS, FLAG_SYS_USE_FLASH, FLAG_SYS_USE_STRENGTH, FLAG_SYS_WEATHER_CTRL, FLAG_SYS_CYCLING_ROAD, FLAG_SYS_SAFARI_MODE, FLAG_SYS_CRUISE_MODE},
    {FLAG_SYS_TV_HOME, FLAG_SYS_TV_WATCH, FLAG_SYS_TV_START, FLAG_SYS_CHANGED_DEWFORD_TREND, FLAG_SYS_MIX_RECORD, FLAG_SYS_CLOCK_SET, FLAG_SYS_CAVE_SHIP, FLAG_SYS_CAVE_WONDER, FLAG_SYS_CAVE_BATTLE},
    {FLAG_SYS_NATIONAL_DEX, FLAG_SYS_SHOAL_TIDE, FLAG_SYS_RIBBON_GET, FLAG_SYS_PC_LANETTE, FLAG_SYS_MYSTERY_EVENT_ENABLE, FLAG_SYS_BRAILLE_DIG, FLAG_SYS_REGIROCK_PUZZLE_COMPLETED, FLAG_SYS_BRAILLE_REGICE_COMPLETED, FLAG_SYS_REGISTEEL_PUZZLE_COMPLETED},
    {FLAG_SYS_ENC_UP_ITEM, FLAG_SYS_ENC_DOWN_ITEM, FLAG_ENABLE_SHIP_SOUTHERN_ISLAND, FLAG_SYS_TV_LATIAS_LATIOS, FLAG_SYS_SHOAL_ITEM, FLAG_SYS_B_DASH, FLAG_SYS_CTRL_OBJ_DELETE},
    {FLAG_LANDMARK_SEAFLOOR_CAVERN, FLAG_LANDMARK_BATTLE_TOWER, FLAG_LANDMARK_SOUTHERN_ISLAND, FLAG_LANDMARK_POKEMON_LEAGUE, FLAG_LANDMARK_SKY_PILLAR}
};

static const u8 sText_BallVanishFlag_Part1[] = DTR("FVーBALL　パート1", "FV-BALL PART 1");

static const struct MenuAction sMenuActions_BallVanishFlagCategories[] = {
	{sText_BallVanishFlag_Part1, {.u8_void = ControlFlags_BallVanishFlag_Part1_InitPage}}
};

static const u8 sText_BallVanishFlag_AbandonedShipScanner[] = _("FVーBALL1ー78");
static const u8 sText_BallVanishFlag_StevensHouseHM08[] = _("FVーBALL1ー133");

static const struct MenuAction sMenuActions_BallVanishFlags_Part1[] = {
	{sText_BallVanishFlag_AbandonedShipScanner, {.u8_void = DummyMenuAction}},
	{sText_BallVanishFlag_StevensHouseHM08, {.u8_void = DummyMenuAction}}
};

static const u8 sBallVanishFlagPageCounts[] = {2};

static const u16 sBallVanishFlagPageFlags[][9] = {
    {FLAG_ITEM_ABANDONED_SHIP_HIDDEN_FLOOR_ROOM_2_SCANNER, FLAG_ITEM_MOSSDEEP_STEVENS_HOUSE_HM08}
};

static const u8 sText_TrainerFlag_GymLeaders[] = DTR("ジムリーダー", "GYM LEADER");
static const u8 sText_TrainerFlag_EliteFour[] = DTR("してんのう", "ELITE FOUR");
static const u8 sText_TrainerFlag_Wally[] = DTR("みつる/Champロード", "WALLY/VICTORY ROAD");

static const struct MenuAction sMenuActions_TrainerFlagCategories[] = {
	{sText_TrainerFlag_GymLeaders, {.u8_void = ControlFlags_TrainerFlag_GymLeaders_InitPage}},
	{sText_TrainerFlag_EliteFour, {.u8_void = ControlFlags_TrainerFlag_EliteFour_InitPage}},
	{sText_TrainerFlag_Wally, {.u8_void = ControlFlags_TrainerFlag_Wally_InitPage}}
};

static const u8 sText_TrainerFlag_RustboroGym[] = _("FTーGYMー01ーLEADER");
static const u8 sText_TrainerFlag_DewfordGym[] = _("FTーGYMー02ーLEADER");
static const u8 sText_TrainerFlag_MauvilleGym[] = _("FTーGYMー03ーLEADER");
static const u8 sText_TrainerFlag_LavaridgeGym[] = _("FTーGYMー04ーLEADER");
static const u8 sText_TrainerFlag_PetalburgGym[] = _("FTーGYMー05ーLEADER");
static const u8 sText_TrainerFlag_FortreeGym[] = _("FTーGYMー06ーLEADER");
static const u8 sText_TrainerFlag_MossdeepGym[] = _("FTーGYMー07ーLEADER");
static const u8 sText_TrainerFlag_SootopolisGym[] = _("FTーGYMー08ーLEADER");

static const struct MenuAction sMenuActions_TrainerFlags_GymLeaders[] = {
	{sText_TrainerFlag_RustboroGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_DewfordGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_MauvilleGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_LavaridgeGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_PetalburgGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_FortreeGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_MossdeepGym, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_SootopolisGym, {.u8_void = DummyMenuAction}}
};

static const u8 sText_TrainerFlag_EliteFourSidney[] = _("FTーSHITENー01");
static const u8 sText_TrainerFlag_EliteFourPhoebe[] = _("FTーSHITENー02");
static const u8 sText_TrainerFlag_EliteFourGlacia[] = _("FTーSHITENー03");
static const u8 sText_TrainerFlag_EliteFourDrake[] = _("FTーSHITENー04");

static const struct MenuAction sMenuActions_TrainerFlags_EliteFour[] = {
	{sText_TrainerFlag_EliteFourSidney, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_EliteFourPhoebe, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_EliteFourGlacia, {.u8_void = DummyMenuAction}},
	{sText_TrainerFlag_EliteFourDrake, {.u8_void = DummyMenuAction}}
};

static const u8 sText_TrainerFlag_WallyVictoryRoadCaption[] = _("FTーMITSURUー01ーCAVEーD1301");

static const struct MenuAction sMenuActions_TrainerFlags_Wally[] = {
	{sText_TrainerFlag_WallyVictoryRoadCaption, {.u8_void = DummyMenuAction}}
};

static const u8 sTrainerFlagPageCounts[] = {8, 4, 1};
static const u16 sTrainerFlagPageFlags[][9] = {
    {FLAG_DEFEATED_RUSTBORO_GYM, FLAG_DEFEATED_DEWFORD_GYM, FLAG_DEFEATED_MAUVILLE_GYM, FLAG_DEFEATED_LAVARIDGE_GYM, FLAG_DEFEATED_PETALBURG_GYM, FLAG_DEFEATED_FORTREE_GYM, FLAG_DEFEATED_MOSSDEEP_GYM, FLAG_DEFEATED_SOOTOPOLIS_GYM},
    {FLAG_DEFEATED_ELITE_4_SIDNEY, FLAG_DEFEATED_ELITE_4_PHOEBE, FLAG_DEFEATED_ELITE_4_GLACIA, FLAG_DEFEATED_ELITE_4_DRAKE},
    {0x04E1}
};

static const u8 sText_VanishFlag_Kecleon[] = DTR("120/119ばんどうろカクレオン", "ROUTE 120/119 KECLEON");
static const u8 sText_VanishFlag_OtherAndSupport[] = DTR("そのた1　/　SUPPORTM/W", "Other 1/SUPPORT/M/W");
static const u8 sText_VanishFlag_BirchAndFighter[] = DTR("ODAMAKI/FIGHTER1", "BIRCH/FIGHTER1");
static const u8 sText_VanishFlag_WallyAndWeather[] = DTR("MITSURU/TENKI", "WALLY/WEATHER");
static const u8 sText_VanishFlag_OtherAndSteven[] = DTR("そのた2　/DAIGO", "Other 2/STEVEN");
static const u8 sText_VanishFlag_Pokemon[] = _("POKE/POKEMON");
static const u8 sText_VanishFlag_MomAndSupport[] = _("MAMA/SUPPORT02");
static const u8 sText_VanishFlag_MrBriney[] = DTR("HAGI", "Mr. BRINEY");
static const u8 sText_VanishFlag_Support[] = _("SUPPORT01");

static const struct MenuAction sMenuActions_VanishFlagCategories[] = {
	{sText_VanishFlag_Kecleon, {.u8_void = ControlFlags_VanishFlag_Kecleon_InitPage}},
	{sText_VanishFlag_OtherAndSupport, {.u8_void = ControlFlags_VanishFlag_OtherAndSupport_InitPage}},
	{sText_VanishFlag_BirchAndFighter, {.u8_void = ControlFlags_VanishFlag_BirchAndFighter_InitPage}},
	{sText_VanishFlag_WallyAndWeather, {.u8_void = ControlFlags_VanishFlag_WallyAndWeather_InitPage}},
	{sText_VanishFlag_OtherAndSteven, {.u8_void = ControlFlags_VanishFlag_OtherAndSteven_InitPage}},
	{sText_VanishFlag_Pokemon, {.u8_void = ControlFlags_VanishFlag_Pokemon_InitPage}},
	{sText_VanishFlag_MomAndSupport, {.u8_void = ControlFlags_VanishFlag_MomAndSupport_InitPage}},
	{sText_VanishFlag_MrBriney, {.u8_void = ControlFlags_VanishFlag_MrBriney_InitPage}},
	{sText_VanishFlag_Support, {.u8_void = ControlFlags_VanishFlag_Support_InitPage}}
};

static const u8 sText_VanishFlag_Route120KecleonBridgeShadow[] = _("FVーKAKUREONBー01ーFIELDーR120");
static const u8 sText_VanishFlag_Route120KecleonBridge[] = _("FVーKAKUREー01ーFIELDーR120");
static const u8 sText_VanishFlag_Route120Kecleon1[] = _("FVーKAKUREー02ーFIELDーR120");
static const u8 sText_VanishFlag_Route120Kecleon2[] = _("FVーKAKUREー03ーFIELDーR120");
static const u8 sText_VanishFlag_Route120Kecleon3[] = _("FVーKAKUREー04ーFIELDーR120");
static const u8 sText_VanishFlag_Route120Kecleon4[] = _("FVーKAKUREー05ーFIELDーR120");
static const u8 sText_VanishFlag_Route120Kecleon5[] = _("FVーKAKUREー06ーFIELDーR120");
static const u8 sText_VanishFlag_Route119Kecleon1[] = _("FVーKAKUREー01ーFIELDーR119");
static const u8 sText_VanishFlag_Route119Kecleon2[] = _("FVーKAKUREー02ーFIELDーR119");

static const struct MenuAction sMenuActions_VanishFlags_Kecleon[] = {
	{sText_VanishFlag_Route120KecleonBridgeShadow, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120KecleonBridge, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120Kecleon1, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120Kecleon2, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120Kecleon3, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120Kecleon4, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120Kecleon5, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route119Kecleon1, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route119Kecleon2, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_BeldumBallStevensHouse[] = _("FVーBALLー01ーC107ーR0501");
static const u8 sText_VanishFlag_RustboroCityDevonEmployee[] = _("FVーWORKERM1ー04ーFIELDーC104");
static const u8 sText_VanishFlag_UnderwaterSubmarineInteraction[] = _("FVーSUBMARINEー06ーCAVEーD1101");
static const u8 sText_VanishFlag_LilycoveMotelPeople[] = _("FVーGUESTーALLーC106ーR0102");
static const u8 sText_VanishFlag_RooftopLadyLilycoveMart[] = _("FVーHORIDASIー01ーC106ーR1106");
static const u8 sText_VanishFlag_TrickHouseEntranceMan[] = _("FVーMIDDLEM1ー01ーR110ーR0101");
static const u8 sText_VanishFlag_SlateportCityHarborShipCaption[] = _("FVーFUNEー01ーC102ーR0601");
static const u8 sText_VanishFlag_LittlerootTownMaysHouseRivalBedroom[] = _("FVーSUPPORTWー01ーT101ーR0202");
static const u8 sText_VanishFlag_LittlerootTownBrendansHouseRivalBedroom[] = _("FVーSUPPORTMー01ーT101ーR0102");

static const struct MenuAction sMenuActions_VanishFlags_OtherAndSupport[] = {
	{sText_VanishFlag_BeldumBallStevensHouse, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RustboroCityDevonEmployee, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_UnderwaterSubmarineInteraction, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LilycoveMotelPeople, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RooftopLadyLilycoveMart, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_TrickHouseEntranceMan, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_SlateportCityHarborShipCaption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownMaysHouseRivalBedroom, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownBrendansHouseRivalBedroom, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_Route101BirchPoochyenaBattle[] = _("FVーODAMAKIー01ーFIELDーR101");
static const u8 sText_VanishFlag_LittlerootTownBirchsLabBirch[] = _("FVーODAMAKIー01ーT101ーR0301");
static const u8 sText_VanishFlag_BirchsLabBirchEvaluationCaption[] = _("FVーODAMAKIーHYOKAーT101ーR0301");
static const u8 sText_VanishFlag_Route101Birch[] = _("FVーODAMAKIーHYOKAーFIELDーR101");
static const u8 sText_VanishFlag_Route103Birch[] = _("FVーODAMAKIーHYOKAーFIELDーR103");
static const u8 sText_VanishFlag_BirchChampionsRoom[] = _("FVーODAMAKIー01ーC109ーR0105");
static const u8 sText_VanishFlag_RusturfTunnelWandasBoyfriend[] = _("FVーFIGHTERー01ーCAVEーD0201");
static const u8 sText_VanishFlag_VerdanturfTownWandasHouseWandasBoyfriend[] = _("FVーFIGHTERー01ーT106ーR0201");
static const u8 sText_VanishFlag_Route116WandasBoyfriend[] = _("FVーFIGHTERー01ーFIELDーR116");

static const struct MenuAction sMenuActions_VanishFlags_BirchAndFighter[] = {
	{sText_VanishFlag_Route101BirchPoochyenaBattle, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownBirchsLabBirch, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_BirchsLabBirchEvaluationCaption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route101Birch, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route103Birch, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_BirchChampionsRoom, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RusturfTunnelWandasBoyfriend, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_VerdanturfTownWandasHouseWandasBoyfriend, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route116WandasBoyfriend, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_PetalburgCityWally[] = _("FVーMITSURUー01ーFIELDーC101");
static const u8 sText_VanishFlag_VictoryRoadExitWally[] = _("FVーMITSURUー02ーCAVEーD1301");
static const u8 sText_VanishFlag_MauvilleCityWally[] = _("FVーMITSURUー01ーFIELDーC103");
static const u8 sText_VanishFlag_VerdanturfTownWandasHouseWally[] = _("FVーMITSURUー01ーT106ーR0201");
static const u8 sText_VanishFlag_VictoryRoadBattleWally[] = _("FVーMITSURUー01ーCAVEーD1301");
static const u8 sText_VanishFlag_PetalburgGymWally[] = _("FVーMITSURUー01ーC101ーR0201");
static const u8 sText_VanishFlag_Route102WallyCaption[] = _("FVーMITSURUー01ーFIELDーR102");
static const u8 sText_VanishFlag_WeatherInstitute1FWorkers[] = _("FVーTENKIー01ーR119ーR101");
static const u8 sText_VanishFlag_WeatherInstitute2FWorkers[] = _("FVーTENKIー01ーR119ーR102");

static const struct MenuAction sMenuActions_VanishFlags_WallyAndWeather[] = {
	{sText_VanishFlag_PetalburgCityWally, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_VictoryRoadExitWally, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_MauvilleCityWally, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_VerdanturfTownWandasHouseWally, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_VictoryRoadBattleWally, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_PetalburgGymWally, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route102WallyCaption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_WeatherInstitute1FWorkers, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_WeatherInstitute2FWorkers, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_StevenGraniteCave[] = _("FVーDAIGOー01ーCAVEーD0504");
static const u8 sText_VanishFlag_StevenRoute128[] = _("FVーDAIGOー01ーFIELDーR128");
static const u8 sText_VanishFlag_Route118Steven[] = _("FVーDAIGOー01ーFIELDーR118");
static const u8 sText_VanishFlag_StevenStevensHouse[] = _("FVーDAIGOー01ーC107ーR0501");
static const u8 sText_VanishFlag_Route120Steven[] = _("FVーDAIGOー01ーFIELDーR120");
static const u8 sText_VanishFlag_StevenSootopolis[] = _("FVーDAIGOー01ーFIELDーR108");

static const struct MenuAction sMenuActions_VanishFlags_OtherAndSteven[] = {
	{sText_VanishFlag_StevenGraniteCave, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_StevenRoute128, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route118Steven, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_StevenStevensHouse, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route120Steven, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_StevenSootopolis, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_SeafloorCavernRoom9SleepingLegendary[] = _("FVーPOKE1ー02ーCAVEーD1111");
static const u8 sText_VanishFlag_D0601Pokemon1Caption[] = _("FVーPOKE1ー01ーCAVEーD0601");
static const u8 sText_VanishFlag_D0601Pokemon2Caption[] = _("FVーPOKE1ー02ーCAVEーD0601");
static const u8 sText_VanishFlag_Route101Poochyena[] = _("FVーPOKE1ー01ーFIELDーR101");
static const u8 sText_VanishFlag_LittlerootTownPlayersHouseMachoke1[] = _("FVーPOKE1ー01ーOPENINGーROOM01");
static const u8 sText_VanishFlag_LittlerootTownPlayersHouseMachoke2[] = _("FVーPOKE1ー02ーOPENINGーROOM01");
static const u8 sText_VanishFlag_SkyPillarTopRayquaza[] = _("FVーPOKE1ー01ーCAVEーD2308");
static const u8 sText_VanishFlag_RusturfTunnelPeeko[] = _("FVーPOKEMONー01ーCAVEーD0201");
static const u8 sText_VanishFlag_BrineysHousePeeko[] = _("FVーPOKEMONー01ーR104ーR0101");

static const struct MenuAction sMenuActions_VanishFlags_Pokemon[] = {
	{sText_VanishFlag_SeafloorCavernRoom9SleepingLegendary, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_D0601Pokemon1Caption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_D0601Pokemon2Caption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route101Poochyena, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownPlayersHouseMachoke1, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownPlayersHouseMachoke2, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_SkyPillarTopRayquaza, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RusturfTunnelPeeko, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_BrineysHousePeeko, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_LittlerootTownMomOutside[] = _("FVーMAMAー01ーFIELDーT101");
static const u8 sText_VanishFlag_LittlerootTownPlayersBedroomMom[] = _("FVーMAMAー01ーOPENINGーROOM02");
static const u8 sText_VanishFlag_LittlerootTownBrendansHouseMom[] = _("FVーMAMAー01ーT101ーR0101");
static const u8 sText_VanishFlag_LittlerootTownMaysHouseMom[] = _("FVーMAMAー01ーT101ーR0201");
static const u8 sText_VanishFlag_LittlerootTownBrendansHouseMom2Caption[] = _("FVーMAMAー02ーT101ーR0101");
static const u8 sText_VanishFlag_LittlerootTownMaysHouseMom2Caption[] = _("FVーMAMAー02ーT101ーR0201");
static const u8 sText_VanishFlag_Route110RivalOnBike[] = _("FVーSUPPORTー02ーFIELDーR110");
static const u8 sText_VanishFlag_Route119RivalOnBike[] = _("FVーSUPPORTー02ーFIELDーR119");
static const u8 sText_VanishFlag_LavaridgeTownRivalOnBike[] = _("FVーSUPPORTー02ーFIELDーT104");

static const struct MenuAction sMenuActions_VanishFlags_MomAndSupport[] = {
	{sText_VanishFlag_LittlerootTownMomOutside, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownPlayersBedroomMom, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownBrendansHouseMom, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownMaysHouseMom, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownBrendansHouseMom2Caption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LittlerootTownMaysHouseMom2Caption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route110RivalOnBike, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route119RivalOnBike, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LavaridgeTownRivalOnBike, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_Route104MrBriney[] = _("FVーHAGIー01ーFIELDーR104");
static const u8 sText_VanishFlag_BrineysHouseMrBriney[] = _("FVーHAGIー01ーR104ーR0101");
static const u8 sText_VanishFlag_MrBrineyDewfordTown[] = _("FVーHAGIー01ーFIELDーT103");
static const u8 sText_VanishFlag_Route109MrBriney[] = _("FVーHAGIー01ーFIELDーR109");
static const u8 sText_VanishFlag_SlateportCityHarborMrBrineyCaption[] = _("FVーHAGIー01ーC102ーR0601");
static const u8 sText_VanishFlag_SlateportCitySternsShipyardMrBriney[] = _("FVーHAGIー01ーC102ーR0101");
static const u8 sText_VanishFlag_RusturfTunnelBriney[] = _("FVーHAGIー01ーCAVEーD0201");
static const u8 sText_VanishFlag_Route116MrBriney[] = _("FVーHAGIー01ーFIELDーR116");
static const u8 sText_VanishFlag_BrineyAndPeekoSsTidal[] = _("FVーHAGIー01ーSPーSHIP01");

static const struct MenuAction sMenuActions_VanishFlags_MrBriney[] = {
	{sText_VanishFlag_Route104MrBriney, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_BrineysHouseMrBriney, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_MrBrineyDewfordTown, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route109MrBriney, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_SlateportCityHarborMrBrineyCaption, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_SlateportCitySternsShipyardMrBriney, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RusturfTunnelBriney, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route116MrBriney, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_BrineyAndPeekoSsTidal, {.u8_void = DummyMenuAction}}
};

static const u8 sText_VanishFlag_LittlerootTownBirchsLabRival[] = _("FVーSUPPORTー01ーT101ーR0301");
static const u8 sText_VanishFlag_RivalChampionsRoom[] = _("FVーSUPPORTー01ーC109ーR0105");
static const u8 sText_VanishFlag_RustboroCityRival[] = _("FVーSUPPORTー01ーFIELDーC104");
static const u8 sText_VanishFlag_RivalLilycoveMart[] = _("FVーSUPPORTー01ーFIELDーC106");
static const u8 sText_VanishFlag_Route103Rival[] = _("FVーSUPPORTー01ーFIELDーR103");
static const u8 sText_VanishFlag_Route110Rival[] = _("FVーSUPPORTー01ーFIELDーR110");
static const u8 sText_VanishFlag_Route119Rival[] = _("FVーSUPPORTー01ーFIELDーR119");
static const u8 sText_VanishFlag_LavaridgeTownRival[] = _("FVーSUPPORTー01ーFIELDーT104");
static const u8 sText_VanishFlag_OldaleTownRival[] = _("FVーSUPPORTー01ーFIELDーT102");

static const struct MenuAction sMenuActions_VanishFlags_Support[] = {
	{sText_VanishFlag_LittlerootTownBirchsLabRival, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RivalChampionsRoom, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RustboroCityRival, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_RivalLilycoveMart, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route103Rival, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route110Rival, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_Route119Rival, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_LavaridgeTownRival, {.u8_void = DummyMenuAction}},
	{sText_VanishFlag_OldaleTownRival, {.u8_void = DummyMenuAction}}
};

static const u8 sVanishFlagPageCounts[] = {9, 9, 9, 9, 6, 9, 9, 9, 9};

static const u16 sVanishFlagPageFlags[][9] = {
    {FLAG_HIDE_ROUTE_120_KECLEON_BRIDGE_SHADOW, FLAG_HIDE_ROUTE_120_KECLEON_BRIDGE, FLAG_HIDE_ROUTE_120_KECLEON_1, FLAG_HIDE_ROUTE_120_KECLEON_2, FLAG_HIDE_ROUTE_120_KECLEON_3, FLAG_HIDE_ROUTE_120_KECLEON_4, FLAG_HIDE_ROUTE_120_KECLEON_5, FLAG_HIDE_ROUTE_119_KECLEON_1, FLAG_HIDE_ROUTE_119_KECLEON_2},
    {FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_BELDUM_POKEBALL, FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1, FLAG_HIDE_UNDERWATER_SEA_FLOOR_CAVERN_STOLEN_SUBMARINE, FLAG_HIDE_LILYCOVE_MOTEL_GAME_DESIGNERS, FLAG_HIDE_LILYCOVE_DEPARTMENT_STORE_ROOFTOP_SALE_WOMAN, FLAG_HIDE_TRICK_HOUSE_ENTRANCE_MAN, 0x352, FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM, FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM},
    {FLAG_HIDE_ROUTE_101_BIRCH_POOCHYENA_BATTLE, FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH, FLAG_DISABLE_BIRCH_LAB_POKEDEX_RATING, FLAG_HIDE_ROUTE_101_BIRCH, FLAG_HIDE_ROUTE_103_BIRCH, FLAG_HIDE_CHAMPIONS_ROOM_BIRCH, FLAG_HIDE_RUSTURF_TUNNEL_WANDAS_BOYFRIEND, FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WANDAS_BOYFRIEND, FLAG_HIDE_ROUTE_116_WANDAS_BOYFRIEND},
    {FLAG_HIDE_PETALBURG_CITY_WALLY, FLAG_HIDE_VICTORY_ROAD_EXIT_WALLY, FLAG_HIDE_MAUVILLE_CITY_WALLY, FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY, FLAG_HIDE_VICTORY_ROAD_BATTLE_WALLY, FLAG_HIDE_PETALBURG_GYM_WALLY, FLAG_UNKNOWN_363, FLAG_HIDE_WEATHER_INSTITUTE_1F_WORKERS, FLAG_HIDE_WEATHER_INSTITUTE_2F_WORKERS},
    {FLAG_HIDE_GRANITE_CAVE_STEVEN, FLAG_HIDE_ROUTE_128_STEVEN, FLAG_HIDE_ROUTE_118_STEVEN, FLAG_HIDE_MOSSDEEP_CITY_STEVENS_HOUSE_STEVEN, FLAG_HIDE_ROUTE_120_STEVEN, FLAG_HIDE_SOOTOPOLIS_CITY_STEVEN},
    {FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_LEGENDARY_ASLEEP, FLAG_UNKNOWN_2E1, FLAG_UNKNOWN_2EC, FLAG_HIDE_ROUTE_101_POOCHYENA, FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_MACHOKE_MOVER_1, FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_MACHOKE_MOVER_2, FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA, FLAG_HIDE_RUSTURF_TUNNEL_PEEKO, FLAG_HIDE_BRINEYS_HOUSE_PEEKO},
    {FLAG_HIDE_LITTLEROOT_TOWN_MOM_OUTSIDE, FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_BEDROOM_MOM, FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM, FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM, FLAG_UNKNOWN_30E, FLAG_UNKNOWN_30F, FLAG_HIDE_ROUTE_110_RIVAL_ON_BIKE, FLAG_HIDE_ROUTE_119_RIVAL_ON_BIKE, FLAG_HIDE_LAVARIDGE_TOWN_RIVAL_ON_BIKE},
    {FLAG_HIDE_ROUTE_104_MR_BRINEY, FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY, FLAG_HIDE_MR_BRINEY_DEWFORD_TOWN, FLAG_HIDE_ROUTE_109_MR_BRINEY, FLAG_UNKNOWN_34F, FLAG_HIDE_SLATEPORT_CITY_STERNS_SHIPYARD_MR_BRINEY, FLAG_HIDE_RUSTURF_TUNNEL_BRINEY, FLAG_HIDE_ROUTE_116_MR_BRINEY, FLAG_HIDE_SS_TIDAL_CORRIDOR_MR_BRINEY_AND_PEEKO},
    {FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_RIVAL, FLAG_HIDE_CHAMPIONS_ROOM_RIVAL, FLAG_HIDE_RUSTBORO_CITY_RIVAL, FLAG_HIDE_LILYCOVE_CITY_RIVAL, FLAG_HIDE_ROUTE_103_RIVAL, FLAG_HIDE_ROUTE_110_RIVAL, FLAG_HIDE_ROUTE_119_RIVAL, FLAG_HIDE_LAVARIDGE_TOWN_RIVAL, FLAG_HIDE_OLDALE_TOWN_RIVAL}
};

static const u8 sText_EventFlag_FieldMovesAndDevon[] = DTR("FEひでんわざ/デボンかんれん", "Field HMs/DEVON-related");
static const u8 sText_EventFlag_KeyItems[] = DTR("FEだいじなアイテムPART1", "Field Key Items Part 1");
static const u8 sText_EventFlag_Other1[] = DTR("そのた1", "Other 1");
static const u8 sText_EventFlag_WallyAndDoors[] = DTR("MITSURU/DOOR", "WALLY/Door");
static const u8 sText_EventFlag_TrickHouseAndGym[] = DTR("カラクリやしき10のやじるし/GYM07",
                                                "TRICK HOUSE 10 Arrows/GYM 7");
static const u8 sText_EventFlag_SupportAndOther[] = DTR("SUPPORT/そのた4", "Support/Other 4");
static const u8 sText_EventFlag_FanClubAndOther[] = DTR("DAISUKI/そのた5", "FAN CLUB/Other 5");
static const u8 sText_EventFlag_Other2[] = DTR("そのた2", "Other 2");
static const u8 sText_EventFlag_Other6[] = DTR("そのた6", "Other 6");

static const struct MenuAction sMenuActions_EventFlagCategories[] = {
	{sText_EventFlag_FieldMovesAndDevon, {.u8_void = ControlFlags_EventFlag_FieldMovesAndDevon_InitPage}},
	{sText_EventFlag_KeyItems, {.u8_void = ControlFlags_EventFlag_KeyItems_InitPage}},
	{sText_EventFlag_Other1, {.u8_void = ControlFlags_EventFlag_Other1_InitPage}},
	{sText_EventFlag_WallyAndDoors, {.u8_void = ControlFlags_EventFlag_WallyAndDoors_InitPage}},
	{sText_EventFlag_TrickHouseAndGym, {.u8_void = ControlFlags_EventFlag_TrickHouseAndGym_InitPage}},
	{sText_EventFlag_SupportAndOther, {.u8_void = ControlFlags_EventFlag_SupportAndOther_InitPage}},
	{sText_EventFlag_FanClubAndOther, {.u8_void = ControlFlags_EventFlag_FanClubAndOther_InitPage}},
	{sText_EventFlag_Other2, {.u8_void = ControlFlags_EventFlag_Other2_InitPage}},
	{sText_EventFlag_Other6, {.u8_void = ControlFlags_EventFlag_Other6_InitPage}}
};

static const u8 sText_EventFlag_ReceivedHMCut[] = _("FEーHWAZA01ーGET");
static const u8 sText_EventFlag_ReceivedHMFly[] = _("FEーHWAZA02ー01ーFIELDR119");
static const u8 sText_EventFlag_ReceivedHMSurf[] = _("FEーHWAZA03ーGET");
static const u8 sText_EventFlag_ReceivedHMStrength[] = _("FEーHWAZA04ー01ーT106ーR0201");
static const u8 sText_EventFlag_ReceivedHMFlash[] = _("FEーHWAZA05ー01ーCAVEーD0502");
static const u8 sText_EventFlag_ReceivedHMRockSmash[] = _("FEーHWAZA04ー01ーC103ーR0301");
static const u8 sText_EventFlag_ReturnedDevonGoods[] = _("FEーDEBONーNIMOTSUーRETURN");
static const u8 sText_EventFlag_DevonGoodsStolen[] = _("FEーDEBONー01ーFIELDーC104");
static const u8 sText_EventFlag_RecoveredDevonGoods[] = _("FEーDEBONー02ーFIELDーC104");

static const struct MenuAction sMenuActions_EventFlags_FieldMovesAndDevon[] = {
    {sText_EventFlag_ReceivedHMCut, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedHMFly, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedHMSurf, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedHMStrength, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedHMFlash, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedHMRockSmash, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReturnedDevonGoods, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DevonGoodsStolen, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_RecoveredDevonGoods, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_ReceivedBike[] = _("FEーCYCLEー01ーP01ーP01ーC103ーR0201");
static const u8 sText_EventFlag_Route115ScoopCaption[] = _("FEーSCOOPー01ーP01ーFIELDーR115");
static const u8 sText_EventFlag_Route114RopeCaption[] = _("FEーROPEー01ーP01ーFIELDーR114");
static const u8 sText_EventFlag_Route119KamaCaption[] = _("FEーKAMAー01ーP01ーFIELDーR119");
static const u8 sText_EventFlag_ReceivedWailmerPail[] = _("FEーZYOUROーGET");
static const u8 sText_EventFlag_ReceivedPokeblockCase[] = _("FEーCUBECASEーGET");
static const u8 sText_EventFlag_ReceivedOldRod[] = _("FEーBORONOTURIZAOーGET");
static const u8 sText_EventFlag_ReceivedGoodRod[] = _("FEーIITURIZAOーGET");
static const u8 sText_EventFlag_ReceivedSuperRod[] = _("FEーSUGOITURIZAOーGET");

static const struct MenuAction sMenuActions_EventFlags_KeyItems[] = {
    {sText_EventFlag_ReceivedBike, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Route115ScoopCaption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Route114RopeCaption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Route119KamaCaption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedWailmerPail, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedPokeblockCase, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedOldRod, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedGoodRod, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedSuperRod, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_DefeatedEvilTeamMtChimney[] = _("FEーBOSSー01ーCAVEーD0701");
static const u8 sText_EventFlag_ExchangedScanner[] = _("FEーTANTIKIーRETURN");
static const u8 sText_EventFlag_LegendEscapedSeafloorCavern[] = _("FEーPOKE1ー01ーCAVEーD1111");
static const u8 sText_EventFlag_LegendaryBattleCompleted[] = _("FEーPOKE1ー01ーCAVEーD1206");
static const u8 sText_EventFlag_ReceivedRepeatBall[] = _("FEーSHOPー01ーC104ーFS01");
static const u8 sText_EventFlag_ReceivedSSTicket[] = _("FEーHUNENOTIKETTーGET");
static const u8 sText_EventFlag_KecleonFledFortree[] = _("FEーKAKUREー01ーFIELDーC105");
static const u8 sText_EventFlag_ReceivedRevivedFossilMon[] = _("FEーKASEKIーRETURN");
static const u8 sText_EventFlag_DefeatedSSTidalTrainers[] = _("FEーWINー01ーSPーSHIP01");

static const struct MenuAction sMenuActions_EventFlags_Other1[] = {
    {sText_EventFlag_DefeatedEvilTeamMtChimney, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ExchangedScanner, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_LegendEscapedSeafloorCavern, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_LegendaryBattleCompleted, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedRepeatBall, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedSSTicket, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_KecleonFledFortree, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedRevivedFossilMon, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DefeatedSSTidalTrainers, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_VerdanturfTownWandasHouseWallyCaption[] = _("FEーMITSURUー01ーT106ーR0201");
static const u8 sText_EventFlag_DefeatedWallyVictoryRoad[] = _("FEーMITSURUー01ーCAVEーD1301");
static const u8 sText_EventFlag_DefeatedWallyMauville[] = _("FEーMITSURUー02ーFIELDーC103");
static const u8 sText_EventFlag_WallySpeech[] = _("FEーMITSURUー02ーT106ーR0201");
static const u8 sText_EventFlag_DeclinedWallyBattleMauville[] = _("FEーMITSURUー01ーFIELDーC103");
static const u8 sText_EventFlag_UsedRoom1Key[] = _("FEーDOORーOPENー01ーCAVEーD1712");
static const u8 sText_EventFlag_UsedRoom2Key[] = _("FEーDOORーOPENー02ーCAVEーD1712");
static const u8 sText_EventFlag_UsedRoom4Key[] = _("FEーDOORーOPENー04ーCAVEーD1712");
static const u8 sText_EventFlag_UsedRoom6Key[] = _("FEーDOORーOPENー06ーCAVEーD1712");

static const struct MenuAction sMenuActions_EventFlags_WallyAndDoors[] = {
    {sText_EventFlag_VerdanturfTownWandasHouseWallyCaption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DefeatedWallyVictoryRoad, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DefeatedWallyMauville, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_WallySpeech, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DeclinedWallyBattleMauville, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_UsedRoom1Key, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_UsedRoom2Key, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_UsedRoom4Key, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_UsedRoom6Key, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_TrickHousePuzzle7Switch1[] = _("FEーKARAKURI10ーSWITCHー01");
static const u8 sText_EventFlag_TrickHousePuzzle7Switch2[] = _("FEーKARAKURI10ーSWITCHー02");
static const u8 sText_EventFlag_TrickHousePuzzle7Switch3[] = _("FEーKARAKURI10ーSWITCHー03");
static const u8 sText_EventFlag_TrickHousePuzzle7Switch4[] = _("FEーKARAKURI10ーSWITCHー04");
static const u8 sText_EventFlag_TrickHousePuzzle7Switch5[] = _("FEーKARAKURI10ーSWITCHー05");
static const u8 sText_EventFlag_MossdeepGymSwitch1[] = _("FEーGYM07ーSWITCHー01");
static const u8 sText_EventFlag_MossdeepGymSwitch2[] = _("FEーGYM07ーSWITCHー02");
static const u8 sText_EventFlag_MossdeepGymSwitch3[] = _("FEーGYM07ーSWITCHー03");
static const u8 sText_EventFlag_MossdeepGymSwitch4[] = _("FEーGYM07ーSWITCHー04");

static const struct MenuAction sMenuActions_EventFlags_TrickHouseAndGym[] = {
    {sText_EventFlag_TrickHousePuzzle7Switch1, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_TrickHousePuzzle7Switch2, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_TrickHousePuzzle7Switch3, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_TrickHousePuzzle7Switch4, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_TrickHousePuzzle7Switch5, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MossdeepGymSwitch1, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MossdeepGymSwitch2, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MossdeepGymSwitch3, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MossdeepGymSwitch4, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_DefeatedRivalRoute103[] = _("FEーSUPPORTー01ーFIELDーR103");
static const u8 sText_EventFlag_DeclinedRivalBattleLilycove[] = _("FEーSUPPORTー01ーFIELDーC106");
static const u8 sText_EventFlag_MetRivalRustboro[] = _("FEーSUPPORTー01ーFIELDーR104");
static const u8 sText_EventFlag_MetRivalLilycove[] = _("FEーSUPPORTー02ーFIELDーC106");
static const u8 sText_EventFlag_MetRivalInHouseAfterLilycove[] = _("FEーSUPPORTー01ーT101ーR0202");
static const u8 sText_EventFlag_LittlerootTownBrendansHouseMomCaption[] = _("FEーMAMAー01ーP01ーT101ーR0101");
static const u8 sText_EventFlag_SetWallClock[] = _("FEーCLOCKーSET");
static const u8 sText_EventFlag_RescuedBirch[] = _("FEーODAMAKIー01ーP01ーT101ーR03");
static const u8 sText_EventFlag_PetalburgGymDadCaption[] = _("FEーPAPAー01ーP01ーC101ーR0201");

static const struct MenuAction sMenuActions_EventFlags_SupportAndOther[] = {
    {sText_EventFlag_DefeatedRivalRoute103, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DeclinedRivalBattleLilycove, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MetRivalRustboro, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MetRivalLilycove, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MetRivalInHouseAfterLilycove, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_LittlerootTownBrendansHouseMomCaption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_SetWallClock, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_RescuedBirch, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_PetalburgGymDadCaption, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_ReceivedRedScarf[] = _("FEーDAISUKIーGOODSーFLAG01");
static const u8 sText_EventFlag_ReceivedBlueScarf[] = _("FEーDAISUKIーGOODSーFLAG02");
static const u8 sText_EventFlag_ReceivedPinkScarf[] = _("FEーDAISUKIーGOODSーFLAG03");
static const u8 sText_EventFlag_ReceivedGreenScarf[] = _("FEーDAISUKIーGOODSーFLAG04");
static const u8 sText_EventFlag_ReceivedYellowScarf[] = _("FEーDAISUKIーGOODSーFLAG05");
static const u8 sText_EventFlag_PetalburgCityBasha1Caption[] = _("FEーBASHAー01ーP01ーFIELDーC101ー");
static const u8 sText_EventFlag_PetalburgCityBasha2Caption[] = _("FEーBASHAー01ーP02ーFIELDーC101ー");
static const u8 sText_EventFlag_LinkContestRoomPokeball[] = _("FEーBALLー01ーP01ーSPーCONTEST");
static const u8 sText_EventFlag_MetRivalMom[] = _("FEーWOMAN2ー01ーP01ーT101ーR0201");

static const struct MenuAction sMenuActions_EventFlags_FanClubAndOther[] = {
    {sText_EventFlag_ReceivedRedScarf, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedBlueScarf, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedPinkScarf, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedGreenScarf, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedYellowScarf, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_PetalburgCityBasha1Caption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_PetalburgCityBasha2Caption, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_LinkContestRoomPokeball, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MetRivalMom, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_UsedStorageKey[] = _("FEーSOUKOーOPENーCAVEーD1704");
static const u8 sText_EventFlag_MetProfCosmo[] = _("FEーSORAISIー01ーCAVEーD0101");
static const u8 sText_EventFlag_ReceivedDollLanette[] = _("FEーMAYUMIー01ーーR114ーR0201");
static const u8 sText_EventFlag_EvilTeamEscapedSternSpoke[] = _("FEーKUSUNOKIー01ーC102ーR0601");
static const u8 sText_EventFlag_ReturnedRedOrBlueOrb[] = _("FEーOLDWOMAN1ー01ーCAVEーD0808");
static const u8 sText_EventFlag_EnteredEliteFour[] = _("FEーTRAINERM1ー01ーC109ーR0206");
static const u8 sText_EventFlag_ReceivedLavaridgeEgg[] = _("FEーSOONANOーTAMAGOーGET");
static const u8 sText_EventFlag_ReceivedRunningShoes[] = _("FEーDASHーSHOESーGET");
static const u8 sText_EventFlag_ReceivedDevonScope[] = _("FEーDEBONSUKOOPUーGET");

static const struct MenuAction sMenuActions_EventFlags_Other2[] = {
    {sText_EventFlag_UsedStorageKey, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_MetProfCosmo, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedDollLanette, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_EvilTeamEscapedSternSpoke, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReturnedRedOrBlueOrb, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_EnteredEliteFour, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedLavaridgeEgg, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedRunningShoes, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedDevonScope, {.u8_void = DummyMenuAction}}
};

static const u8 sText_EventFlag_BirchAideMet[] = _("FEーSTUDYM1ー01ーP01ーT101R0301");
static const u8 sText_EventFlag_DeclinedBike[] = _("FEーWORKERM1ー01ーC103ーR0201");
static const u8 sText_EventFlag_ReceivedSecretPower[] = _("FEーHIMITSUーGET");
static const u8 sText_EventFlag_Other6_Empty1[] = _("");
static const u8 sText_EventFlag_Other6_Empty2[] = _("");
static const u8 sText_EventFlag_Other6_Empty3[] = _("");
static const u8 sText_EventFlag_Other6_Empty4[] = _("");
static const u8 sText_EventFlag_Other6_Empty5[] = _("");
static const u8 sText_EventFlag_Other6_Empty6[] = _("");

static const struct MenuAction sMenuActions_EventFlags_Other6[] = {
    {sText_EventFlag_BirchAideMet, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_DeclinedBike, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_ReceivedSecretPower, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Other6_Empty1, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Other6_Empty2, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Other6_Empty3, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Other6_Empty4, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Other6_Empty5, {.u8_void = DummyMenuAction}},
    {sText_EventFlag_Other6_Empty6, {.u8_void = DummyMenuAction}}
};

static const u8 sEventFlagPageCounts[] = {9, 9, 9, 9, 9, 9, 9, 9, 3};

static const u16 sEventFlagPageFlags[][9] = {
    {FLAG_RECEIVED_HM_CUT, FLAG_RECEIVED_HM_FLY, FLAG_RECEIVED_HM_SURF, FLAG_RECEIVED_HM_STRENGTH, FLAG_RECEIVED_HM_FLASH, FLAG_RECEIVED_HM_ROCK_SMASH, FLAG_RETURNED_DEVON_GOODS, FLAG_DEVON_GOODS_STOLEN, FLAG_RECOVERED_DEVON_GOODS},
    {FLAG_RECEIVED_BIKE, 0x05B, 0x05C, 0x05D, FLAG_RECEIVED_WAILMER_PAIL, FLAG_RECEIVED_POKEBLOCK_CASE, FLAG_RECEIVED_OLD_ROD, FLAG_RECEIVED_GOOD_ROD, FLAG_RECEIVED_SUPER_ROD},
    {FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FLAG_EXCHANGED_SCANNER, FLAG_LEGEND_ESCAPED_SEAFLOOR_CAVERN, FLAG_LEGENDARY_BATTLE_COMPLETED, FLAG_RECEIVED_REPEAT_BALL, FLAG_RECEIVED_SS_TICKET, FLAG_KECLEON_FLED_FORTREE, FLAG_RECEIVED_REVIVED_FOSSIL_MON, FLAG_DEFEATED_SS_TIDAL_TRAINERS},
    {0x06C, FLAG_DEFEATED_WALLY_VICTORY_ROAD, FLAG_DEFEATED_WALLY_MAUVILLE, FLAG_WALLY_SPEECH, FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, FLAG_USED_ROOM_1_KEY, FLAG_USED_ROOM_2_KEY, FLAG_USED_ROOM_4_KEY, FLAG_USED_ROOM_6_KEY},
    {FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_1, FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_2, FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_3, FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_4, FLAG_TRICK_HOUSE_PUZZLE_7_SWITCH_5, FLAG_MOSSDEEP_GYM_SWITCH_1, FLAG_MOSSDEEP_GYM_SWITCH_2, FLAG_MOSSDEEP_GYM_SWITCH_3, FLAG_MOSSDEEP_GYM_SWITCH_4},
    {FLAG_DEFEATED_RIVAL_ROUTE103, FLAG_DECLINED_RIVAL_BATTLE_LILYCOVE, FLAG_MET_RIVAL_RUSTBORO, FLAG_MET_RIVAL_LILYCOVE, FLAG_MET_RIVAL_IN_HOUSE_AFTER_LILYCOVE, 0x050, FLAG_SET_WALL_CLOCK, FLAG_RESCUED_BIRCH, 0x055},
    {FLAG_RECEIVED_RED_SCARF, FLAG_RECEIVED_BLUE_SCARF, FLAG_RECEIVED_PINK_SCARF, FLAG_RECEIVED_GREEN_SCARF, FLAG_RECEIVED_YELLOW_SCARF, 0x053, 0x054, FLAG_HIDE_CONTEST_POKE_BALL, FLAG_MET_RIVAL_MOM},
    {FLAG_USED_STORAGE_KEY, FLAG_MET_PROF_COZMO, FLAG_RECEIVED_DOLL_LANETTE, FLAG_EVIL_TEAM_ESCAPED_STERN_SPOKE, FLAG_RETURNED_RED_OR_BLUE_ORB, FLAG_ENTERED_ELITE_FOUR, FLAG_RECEIVED_LAVARIDGE_EGG, FLAG_RECEIVED_RUNNING_SHOES, FLAG_RECEIVED_DEVON_SCOPE},
    {FLAG_BIRCH_AIDE_MET, FLAG_DECLINED_BIKE, FLAG_RECEIVED_SECRET_POWER}
};

static const u8 sText_SysWork_CyclingRoad[] = DTR("CYCLEかんれん", "CYCLE-related");
static const u8 sText_SysWork_SizeRecords[] = DTR("おおきさくらべ", "Size comparison");
static const u8 sText_SysWork_Counters[] = DTR("カウンタ", "Counter");
static const u8 sText_SysWork_Other1[] = DTR("そのた1", "Other 1");
static const u8 sText_SysWork_Other2[] = DTR("そのた2", "Other 2");

static const struct MenuAction sMenuActions_SysWorkCategories[] = {
    {sText_SysWork_CyclingRoad, {.u8_void = ControlWorks_SysWork_CyclingRoad_InitPage}},
    {sText_SysWork_SizeRecords, {.u8_void = ControlWorks_SysWork_SizeRecords_InitPage}},
    {sText_SysWork_Counters, {.u8_void = ControlWorks_SysWork_Counters_InitPage}},
    {sText_SysWork_Other1, {.u8_void = ControlWorks_SysWork_Other1_InitPage}},
    {sText_SysWork_Other2, {.u8_void = ControlWorks_SysWork_Other2_InitPage}}
};

static const u8 sText_SysWork_CyclingRoadCollisions[] = _("WKーCYCLEーROADーHIT");
static const u8 sText_SysWork_CyclingRoadTimeLow[] = _("WKーCYCLEーROADーTIMエ1");
static const u8 sText_SysWork_CyclingRoadTimeHigh[] = _("WKーCYCLEーROADーTIMエ2");

static const u8 sText_SysWork_ShroomishSizeRecord[] = _("WKーSIZEーKINOKOKOーOYAJI");
static const u8 sText_SysWork_BarboachSizeRecord[] = _("WKーSIZEーNAMAZOーOYAJI");

static const u8 sText_SysWork_RepelSteps[] = _("WKーSPRAYーCOUNT");
static const u8 sText_SysWork_IceSteps[] = _("WKーICEーCOUNT");
static const u8 sText_SysWork_AshGatherCount[] = _("WKーASHーGATHERーCOUNT");
static const u8 sText_SysWork_CruiseSteps[] = _("WKーCRUISEーCOUNT");
static const u8 sText_SysWork_FriendshipSteps[] = _("WKーFRIENDLYーSTEPーCOUNT");
static const u8 sText_SysWork_PoisonSteps[] = _("WKーPOISONーSTEPーCOUNT");

static const u8 sText_SysWork_RecycleGoods[] = _("WKRECYCLEーGOODS");
static const u8 sText_SysWork_StarterMon[] = _("WKーFIRSTーPOKE");
static const u8 sText_SysWork_MirageRandomHigh[] = _("WKーMABOROSIRNDーH");
static const u8 sText_SysWork_MirageRandomLow[] = _("WKーMABOROSIRNDーL");
static const u8 sText_SysWork_Days[] = _("EVーONEーDAYーWORK");
static const u8 sText_SysWork_FanClubFanCounter[] = _("EVーFANWORK");
static const u8 sText_SysWork_FanClubLoseFanTimer[] = _("EVーFANTIME");
static const u8 sText_SysWork_TrickHouseRoomsCompleted[] = _("WKーKARAKURIーLEVEL");
static const u8 sText_SysWork_LotteryPrizeItem[] = _("WKーPOKELOTーPRIZE");

static const u8 sText_SysWork_NationalDex[] = _("WKーSPECIALーZUKN");
static const u8 sText_SysWork_BirchState[] = _("WKーHYOUKAーDAYS");
static const u8 sText_SysWork_LotteryRandomLow[] = _("WKーPOKELOTーRND1");
static const u8 sText_SysWork_LotteryRandomHigh[] = _("WKーPOKELOTーRND2");
static const u8 sText_SysWork_SecretBaseMap[] = _("WKーBASEーMAPNO");

static const struct MenuAction sMenuActions_SysWork_CyclingRoad[] = {
    {sText_SysWork_CyclingRoadCollisions, {.u8_void = DummyMenuAction}},
    {sText_SysWork_CyclingRoadTimeLow, {.u8_void = DummyMenuAction}},
    {sText_SysWork_CyclingRoadTimeHigh, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SysWork_SizeRecords[] = {
    {sText_SysWork_ShroomishSizeRecord, {.u8_void = DummyMenuAction}},
    {sText_SysWork_BarboachSizeRecord, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SysWork_Counters[] = {
    {sText_SysWork_RepelSteps, {.u8_void = DummyMenuAction}},
    {sText_SysWork_IceSteps, {.u8_void = DummyMenuAction}},
    {sText_SysWork_AshGatherCount, {.u8_void = DummyMenuAction}},
    {sText_SysWork_CruiseSteps, {.u8_void = DummyMenuAction}},
    {sText_SysWork_FriendshipSteps, {.u8_void = DummyMenuAction}},
    {sText_SysWork_PoisonSteps, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SysWork_Other1[] = {
    {sText_SysWork_RecycleGoods, {.u8_void = DummyMenuAction}},
    {sText_SysWork_StarterMon, {.u8_void = DummyMenuAction}},
    {sText_SysWork_MirageRandomHigh, {.u8_void = DummyMenuAction}},
    {sText_SysWork_MirageRandomLow, {.u8_void = DummyMenuAction}},
    {sText_SysWork_Days, {.u8_void = DummyMenuAction}},
    {sText_SysWork_FanClubFanCounter, {.u8_void = DummyMenuAction}},
    {sText_SysWork_FanClubLoseFanTimer, {.u8_void = DummyMenuAction}},
    {sText_SysWork_TrickHouseRoomsCompleted, {.u8_void = DummyMenuAction}},
    {sText_SysWork_LotteryPrizeItem, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SysWork_Other2[] = {
    {sText_SysWork_NationalDex, {.u8_void = DummyMenuAction}},
    {sText_SysWork_BirchState, {.u8_void = DummyMenuAction}},
    {sText_SysWork_LotteryRandomLow, {.u8_void = DummyMenuAction}},
    {sText_SysWork_LotteryRandomHigh, {.u8_void = DummyMenuAction}},
    {sText_SysWork_SecretBaseMap, {.u8_void = DummyMenuAction}}
};

static const u8 sSysWorkPageCounts[] = {3, 2, 6, 9, 5};

static const u16 sSysWorkPageVars[][9] = {
    {VAR_CYCLING_ROAD_RECORD_COLLISIONS, VAR_CYCLING_ROAD_RECORD_TIME_L, VAR_CYCLING_ROAD_RECORD_TIME_H},
    {VAR_SHROOMISH_SIZE_RECORD, VAR_BARBOACH_SIZE_RECORD},
    {VAR_REPEL_STEP_COUNT, VAR_ICE_STEP_COUNT, VAR_ASH_GATHER_COUNT, VAR_CRUISE_STEP_COUNT, VAR_FRIENDSHIP_STEP_COUNTER, VAR_POISON_STEP_COUNTER},
    {VAR_RECYCLE_GOODS, VAR_STARTER_MON, VAR_MIRAGE_RND_H, VAR_MIRAGE_RND_L, VAR_DAYS, VAR_FANCLUB_FAN_COUNTER, VAR_FANCLUB_LOSE_FAN_TIMER, VAR_TRICK_HOUSE_ROOMS_COMPLETED, VAR_POKELOT_PRIZE_ITEM},
    {VAR_NATIONAL_DEX, VAR_BIRCH_STATE, VAR_LOTTERY_RND_L, VAR_LOTTERY_RND_H, VAR_SECRET_BASE_MAP}
};

static const u8 sText_ObjWork_0To8[] = _("OBJCHRWORK0ー8");
static const u8 sText_ObjWork_9To15[] = _("OBJCHRWORK9ー15");

static const struct MenuAction sMenuActions_ObjWorkCategories[] = {
    {sText_ObjWork_0To8, {.u8_void = ControlWorks_ObjWork_0To8_InitPage}},
    {sText_ObjWork_9To15, {.u8_void = ControlWorks_ObjWork_9To15_InitPage}}
};

static const u8 sText_ObjWork1[] = _("OBJCHRWORK1");
static const u8 sText_ObjWork2[] = _("OBJCHRWORK2");
static const u8 sText_ObjWork3[] = _("OBJCHRWORK3");
static const u8 sText_ObjWork4[] = _("OBJCHRWORK4");
static const u8 sText_ObjWork5[] = _("OBJCHRWORK5");
static const u8 sText_ObjWork6[] = _("OBJCHRWORK6");
static const u8 sText_ObjWork7[] = _("OBJCHRWORK7");
static const u8 sText_ObjWork8[] = _("OBJCHRWORK8");
static const u8 sText_ObjWork9[] = _("OBJCHRWORK9");

static const u8 sText_ObjWork10[] = _("OBJCHRWORK10");
static const u8 sText_ObjWork11[] = _("OBJCHRWORK11");
static const u8 sText_ObjWork12[] = _("OBJCHRWORK12");
static const u8 sText_ObjWork13[] = _("OBJCHRWORK13");
static const u8 sText_ObjWork14[] = _("OBJCHRWORK14");
static const u8 sText_ObjWork15[] = _("OBJCHRWORK15");
static const u8 sText_ObjWork16[] = _("OBJCHRWORK16");

static const struct MenuAction sMenuActions_ObjWork_0To8[] = {
    {sText_ObjWork1, {.u8_void = DummyMenuAction}},
    {sText_ObjWork2, {.u8_void = DummyMenuAction}},
    {sText_ObjWork3, {.u8_void = DummyMenuAction}},
    {sText_ObjWork4, {.u8_void = DummyMenuAction}},
    {sText_ObjWork5, {.u8_void = DummyMenuAction}},
    {sText_ObjWork6, {.u8_void = DummyMenuAction}},
    {sText_ObjWork7, {.u8_void = DummyMenuAction}},
    {sText_ObjWork8, {.u8_void = DummyMenuAction}},
    {sText_ObjWork9, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_ObjWork_9To15[] = {
    {sText_ObjWork10, {.u8_void = DummyMenuAction}},
    {sText_ObjWork11, {.u8_void = DummyMenuAction}},
    {sText_ObjWork12, {.u8_void = DummyMenuAction}},
    {sText_ObjWork13, {.u8_void = DummyMenuAction}},
    {sText_ObjWork14, {.u8_void = DummyMenuAction}},
    {sText_ObjWork15, {.u8_void = DummyMenuAction}},
    {sText_ObjWork16, {.u8_void = DummyMenuAction}}
};

static const u8 sObjWorkPageCounts[] = {9, 7};

static const u16 sObjWorkPageVars[][9] = {
    {VAR_OBJ_GFX_ID_0, VAR_OBJ_GFX_ID_1, VAR_OBJ_GFX_ID_2, VAR_OBJ_GFX_ID_3, VAR_OBJ_GFX_ID_4, VAR_OBJ_GFX_ID_5, VAR_OBJ_GFX_ID_6, VAR_OBJ_GFX_ID_7, VAR_OBJ_GFX_ID_8},
    {VAR_OBJ_GFX_ID_9, VAR_OBJ_GFX_ID_A, VAR_OBJ_GFX_ID_B, VAR_OBJ_GFX_ID_C, VAR_OBJ_GFX_ID_D, VAR_OBJ_GFX_ID_E, VAR_OBJ_GFX_ID_F}
};

static const u8 sText_SaveWorkPart2_CategorySpecial[] = _("SP");
static const u8 sText_SaveWorkPart2_CategoryTrickHousePart1[] = DTR("ルーム　R110　PART1/カラクリ", "Room R110 Part 1/TRICK");
static const u8 sText_SaveWorkPart2_CategoryTrickHousePart2[] = DTR("ルーム　R110　PART2", "Room R110 Part 2");
static const u8 sText_SaveWorkPart2_CategoryRoomRoute[] = DTR("ルーム　ロード", "Room road"); // TRN
static const u8 sText_SaveWorkPart2_Other1[] = DTR("ソノタ1", "Other 1");
static const u8 sText_SaveWorkPart2_Other2[] = DTR("ソノタ2", "Other 2");

static const struct MenuAction sMenuActions_ControlWorks_SaveWorkPart2[] = {
    {sText_SaveWorkPart2_CategorySpecial, {.u8_void = ControlWorks_SaveWorkPart2_SP_InitSubsubmenu}},
    {sText_SaveWorkPart2_CategoryTrickHousePart1, {.u8_void = ControlWorks_SaveWorkPart2_RoomR110Part1TrickHouse_InitSubsubmenu}},
    {sText_SaveWorkPart2_CategoryTrickHousePart2, {.u8_void = ControlWorks_SaveWorkPart2_RoomR110Part2_InitSubsubmenu}},
    {sText_SaveWorkPart2_CategoryRoomRoute, {.u8_void = ControlWorks_SaveWorkPart2_RoomLoad_InitSubsubmenu}},
    {sText_SaveWorkPart2_Other1, {.u8_void = ControlWorks_SaveWorkPart2_Other1_InitSubsubmenu}},
    {sText_SaveWorkPart2_Other2, {.u8_void = ControlWorks_SaveWorkPart2_Other2_InitSubsubmenu}}
};

static const u8 sText_SaveWorkPart2_ContestHallState[] = _("WKーSCENEーSPーCONTEST");
static const u8 sText_SaveWorkPart2_CableClubState[] = _("WKーSCENEーSPーPC");
static const u8 sText_SaveWorkPart2_ContestType[] = _("WKーSCENEーSPーCONTEST03");
static const u8 sText_SaveWorkPart2_ContestPrizePickup[] = _("WKーSCENEーSPーCONTESTITEM");
static const u8 sText_SaveWorkPart2_LittlerootIntroState[] = _("WKーSCENEーSPーOPENING");
static const u8 sText_SaveWorkPart2_SSTidalState[] = _("WKーSCENEーSPーSHIP01");
static const u8 sText_SaveWorkPart2_SP_Empty1[] = _("");
static const u8 sText_SaveWorkPart2_SP_Empty2[] = _("");
static const u8 sText_SaveWorkPart2_Empty[] = _("");

static const u8 sText_SaveWorkPart2_TrickHouseFoundTrickMaster[] = _("WKーSCENEーR110ーR0101");
static const u8 sText_SaveWorkPart2_TrickHousePrizePickup[] = _("WKーSCENEーR110ーR0102");
static const u8 sText_SaveWorkPart2_TrickHouseEnterFromCorridor[] = _("WKーSCENEーR110ーR0103");
static const u8 sText_SaveWorkPart2_TrickHouseEntranceState[] = _("WKーKARAKURIーDAIOU");
static const u8 sText_SaveWorkPart2_TrickHouseBeingWatchedState[] = _("WKーSCENEーSHISEN");
static const u8 sText_SaveWorkPart2_TrickHousePart1_Empty1[] = _("");
static const u8 sText_SaveWorkPart2_TrickHousePart1_Empty2[] = _("");
static const u8 sText_SaveWorkPart2_TrickHousePart1_Empty3[] = _("");
static const u8 sText_SaveWorkPart2_TrickHousePart1_Empty4[] = _("");

static const u8 sText_SaveWorkPart2_TrickHousePuzzle1State[] = _("WKーSCENEーR110ーR0104");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle2State[] = _("WKーSCENEーR110ーR0105");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle3State[] = _("WKーSCENEーR110ーR0106");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle4State[] = _("WKーSCENEーR110ーR0107");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle5State[] = _("WKーSCENEーR110ーR0108");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle6State[] = _("WKーSCENEーR110ーR0109");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle7State[] = _("WKーSCENEーR110ーR0110");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle8State[] = _("WKーSCENEーR110ーR0111");
static const u8 sText_SaveWorkPart2_TrickHousePuzzle7State2[] = _("WKーSCENEー02ーR110ーR0110");

static const u8 sText_SaveWorkPart2_BrineyHouseState[] = _("WKーSCENEーR104ーR0101");
static const u8 sText_SaveWorkPart2_GlassWorkshopState[] = _("WKーSCENEーR113ーR0101");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty1[] = _("");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty2[] = _("");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty3[] = _("");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty4[] = _("");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty5[] = _("");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty6[] = _("");
static const u8 sText_SaveWorkPart2_RoomRoute_Empty7[] = _("");

static const u8 sText_SaveWorkPart2_SecretBaseInitialized[] = _("WKーSCENEーBASEーGDOODS");
static const u8 sText_SaveWorkPart2_BoardBrineyBoatState[] = _("WKーSCENEーHAGIーFUNE");
static const u8 sText_SaveWorkPart2_BrineyLocation[] = _("WKーSCENEーFUNEーPOS");
static const u8 sText_SaveWorkPart2_InitSecretBase[] = _("WKーSCENEーBASEーMAKE");
static const u8 sText_SaveWorkPart2_LilycoveContestLobbyState[] = _("WKーSCENEーARTISTーC106ーR");
static const u8 sText_SaveWorkPart2_EliteFourState[] = _("WKーSCENEーPOKEーLEAGUE");
static const u8 sText_SaveWorkPart2_CableCarStationState[] = _("WKーSCENEーROPEWAY");
static const u8 sText_SaveWorkPart2_SafariZoneState[] = _("WKーSCENEーSAFARIーZONE");
static const u8 sText_SaveWorkPart2_CyclingChallengeState[] = _("WKーSCENEーCYCLEーROAD");

static const u8 sText_SaveWorkPart2_WeatherInstituteState[] = _("WKーSCENEーR119ーTENKI");
static const u8 sText_SaveWorkPart2_SlateportFanClubState[] = _("WKーSCENEー01ーC102ーR0401");
static const u8 sText_SaveWorkPart2_Route104TwinsCaption[] = _("WKーFUTAGOー01ーFIELDーR104");
static const u8 sText_SaveWorkPart2_BattleTowerBravoTrainerOn[] = _("WKーSCENEーBATTLEーTOWER");
static const u8 sText_SaveWorkPart2_MossdeepMysteryEventsState[] = _("WKーSCENEーTRーHOUSE");
static const u8 sText_SaveWorkPart2_WhichFossilRevived[] = _("WKーKASEKIーTYPE");
static const u8 sText_SaveWorkPart2_Other2_Empty1[] = _("");
static const u8 sText_SaveWorkPart2_Other2_Empty2[] = _("");
static const u8 sText_SaveWorkPart2_Other2_Empty3[] = _("");

static const struct MenuAction sMenuActions_SaveWorkPart2_SP[] = {
    {sText_SaveWorkPart2_ContestHallState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_CableClubState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_ContestType, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_ContestPrizePickup, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_LittlerootIntroState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_SSTidalState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_SP_Empty1, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_SP_Empty2, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWorkPart2_RoomR110Part1TrickHouse[] = {
    {sText_SaveWorkPart2_TrickHouseFoundTrickMaster, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePrizePickup, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHouseEnterFromCorridor, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHouseEntranceState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHouseBeingWatchedState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePart1_Empty1, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePart1_Empty2, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePart1_Empty3, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePart1_Empty4, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWorkPart2_RoomR110Part2[] = {
    {sText_SaveWorkPart2_TrickHousePuzzle1State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle2State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle3State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle4State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle5State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle6State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle7State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle8State, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_TrickHousePuzzle7State2, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWorkPart2_RoomRoute[] = {
    {sText_SaveWorkPart2_BrineyHouseState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_GlassWorkshopState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty1, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty2, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty3, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty4, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty5, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty6, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_RoomRoute_Empty7, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWorkPart2_Other1[] = {
    {sText_SaveWorkPart2_SecretBaseInitialized, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_BoardBrineyBoatState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_BrineyLocation, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_InitSecretBase, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_LilycoveContestLobbyState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_EliteFourState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_CableCarStationState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_SafariZoneState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_CyclingChallengeState, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWorkPart2_Other2[] = {
    {sText_SaveWorkPart2_WeatherInstituteState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_SlateportFanClubState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_Route104TwinsCaption, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_BattleTowerBravoTrainerOn, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_MossdeepMysteryEventsState, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_WhichFossilRevived, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_Other2_Empty1, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_Other2_Empty2, {.u8_void = DummyMenuAction}},
    {sText_SaveWorkPart2_Other2_Empty3, {.u8_void = DummyMenuAction}}
};

static const u8 sControlWorks_SaveWork_CountsArray[] = {6, 5, 9, 2, 9, 6};

static const u16 sControlWorks_SaveWork_ItemArrays[][9] = {
    {VAR_CONTEST_HALL_STATE, VAR_CABLE_CLUB_STATE, VAR_CONTEST_TYPE, VAR_CONTEST_PRIZE_PICKUP, VAR_LITTLEROOT_INTRO_STATE, VAR_SS_TIDAL_STATE},
    {VAR_TRICK_HOUSE_FOUND_TRICK_MASTER, VAR_TRICK_HOUSE_PRIZE_PICKUP, VAR_TRICK_HOUSE_ENTER_FROM_CORRIDOR, VAR_TRICK_HOUSE_ENTRANCE_STATE, VAR_TRICK_HOUSE_BEING_WATCHED_STATE},
    {VAR_TRICK_HOUSE_PUZZLE_1_STATE, VAR_TRICK_HOUSE_PUZZLE_2_STATE, VAR_TRICK_HOUSE_PUZZLE_3_STATE, VAR_TRICK_HOUSE_PUZZLE_4_STATE, VAR_TRICK_HOUSE_PUZZLE_5_STATE, VAR_TRICK_HOUSE_PUZZLE_6_STATE, VAR_TRICK_HOUSE_PUZZLE_7_STATE, VAR_TRICK_HOUSE_PUZZLE_8_STATE, VAR_TRICK_HOUSE_PUZZLE_7_STATE_2},
    {VAR_BRINEY_HOUSE_STATE, VAR_GLASS_WORKSHOP_STATE},
    {VAR_SECRET_BASE_INITIALIZED, VAR_BOARD_BRINEY_BOAT_ROUTE104_STATE, VAR_BRINEY_LOCATION, VAR_INIT_SECRET_BASE, VAR_LILYCOVE_CONTEST_LOBBY_STATE, VAR_ELITE_4_STATE, VAR_CABLE_CAR_STATION_STATE, VAR_SAFARI_ZONE_STATE, VAR_CYCLING_CHALLENGE_STATE},
    {VAR_WEATHER_INSTITUTE_STATE, VAR_SLATEPORT_FAN_CLUB_STATE, 0x40BB, VAR_BRAVO_TRAINER_BATTLE_TOWER_ON, VAR_MOSSDEEP_MYSTERY_EVENTS_STATE, VAR_WHICH_FOSSIL_REVIVED}
};

static const u8 sString_Town[] = DTR("タウン", "TOWN");
static const u8 sString_City[] = DTR("シティ", "CITY");
static const u8 sString_Route_101_to_109[] = DTR("ロード101ー109", "ROUTE 101-109");
static const u8 sString_Route_110_to_118[] = DTR("ロード110ー118", "ROUTE 110-118");
static const u8 sString_Route_119_to_127[] = DTR("ロード119ー127", "ROUTE 119-127");
static const u8 sString_Route_128_to_134[] = DTR("ロード128ー134", "ROUTE 128-134");
static const u8 sString_Room_Town[] = DTR("ルーム　タウン", "Room Town"); // TRN
static const u8 sString_Room_City[] = DTR("ルーム　シティ", "Room City");
static const u8 sString_Dungeon_nai[] = DTR("ダンジョンない", "DUNGEON");

static const struct MenuAction sMenuAction_ControlWorks_SaveWork[] = {
    {sString_Town, {.u8_void = ControlWorks_SaveWork_Town_InitSubsubmenu}},
    {sString_City, {.u8_void = ControlWorks_SaveWork_City_InitSubsubmenu}},
    {sString_Route_101_to_109, {.u8_void = ControlWorks_SaveWork_Route101To109_InitSubsubmenu}},
    {sString_Route_110_to_118, {.u8_void = ControlWorks_SaveWork_Route110To118_InitSubsubmenu}},
    {sString_Route_119_to_127, {.u8_void = ControlWorks_SaveWork_Route119To127_InitSubsubmenu}},
    {sString_Route_128_to_134, {.u8_void = ControlWorks_SaveWork_Route128To134_InitSubsubmenu}},
    {sString_Room_Town, {.u8_void = ControlWorks_SaveWork_RoomTown_InitSubsubmenu}},
    {sString_Room_City, {.u8_void = ControlWorks_SaveWork_RoomCity_InitSubsubmenu}},
    {sString_Dungeon_nai, {.u8_void = ControlWorks_SaveWork_Dungeon_InitSubsubmenu}}
};

static const u8 sString_WK_SCENE_FIELD_T101[] = _("WKーSCENEーFIELDーT101");
static const u8 sString_WK_SCENE_FIELD_T102[] = _("WKーSCENEーFIELDーT102");
static const u8 sString_WK_SCENE_FIELD_T103[] = _("WKーSCENEーFIELDーT103");
static const u8 sString_WK_SCENE_FIELD_T104[] = _("WKーSCENEーFIELDーT104");
static const u8 sString_WK_BASE_POSNO[] = _("WKーBASEーPOSNO");
static const u8 sString_WK_SCENE_FIELD_T106[] = _("WKーSCENEーFIELDーT106");
static const u8 sString_WK_SCENE_FIELD_T107[] = _("WKーSCENEーFIELDーT107");
static const u8 sString_WK_SCENE_2_FIELD_T102[] = _("WKーSCENEー02ーFIELDーT102");

static const u8 sString_WK_SCENE_FIELD_C101[] = _("WKーSCENEーFIELDーC101");
static const u8 sString_WK_SCENE_FIELD_C102[] = _("WKーSCENEーFIELDーC102");
static const u8 sString_WK_SCENE_FIELD_C103[] = _("WKーSCENEーFIELDーC103");
static const u8 sString_WK_SCENE_FIELD_C104[] = _("WKーSCENEーFIELDーC104");
static const u8 sString_WK_SCENE_FIELD_C105[] = _("WKーSCENEーFIELDーC105");
static const u8 sString_WK_SCENE_FIELD_C106[] = _("WKーSCENEーFIELDーC106");
static const u8 sString_WK_SCENE_FIELD_C107[] = _("WKーSCENEーFIELDーC107");
static const u8 sString_WK_SCENE_FIELD_C108[] = _("WKーSCENEーFIELDーC108");
static const u8 sString_WK_SCENE_FIELD_C109[] = _("WKーSCENEーFIELDーC109");

static const u8 sString_WK_SCENE_FIELD_R101[] = _("WKーSCENEーFIELDーR101");
static const u8 sString_WK_SCENE_FIELD_R102[] = _("WKーSCENEーFIELDーR102");
static const u8 sString_WK_SCENE_FIELD_R103[] = _("WKーSCENEーFIELDーR103");
static const u8 sString_WK_SCENE_FIELD_R104[] = _("WKーSCENEーFIELDーR104");
static const u8 sString_WK_SCENE_FIELD_R105[] = _("WKーSCENEーFIELDーR105");
static const u8 sString_WK_SCENE_FIELD_R106[] = _("WKーSCENEーFIELDーR106");
static const u8 sString_WK_SCENE_FIELD_R107[] = _("WKーSCENEーFIELDーR107");
static const u8 sString_WK_SCENE_FIELD_R108[] = _("WKーSCENEーFIELDーR108");
static const u8 sString_WK_SCENE_FIELD_R109[] = _("WKーSCENEーFIELDーR109");

static const u8 sString_WK_SCENE_FIELD_R110[] = _("WKーSCENEーFIELDーR110");
static const u8 sString_WK_SCENE_FIELD_R111[] = _("WKーSCENEーFIELDーR111");
static const u8 sString_WK_SCENE_FIELD_R112[] = _("WKーSCENEーFIELDーR112");
static const u8 sString_WK_SCENE_FIELD_R113[] = _("WKーSCENEーFIELDーR113");
static const u8 sString_WK_SCENE_FIELD_R114[] = _("WKーSCENEーFIELDーR114");
static const u8 sString_WK_SCENE_FIELD_R115[] = _("WKーSCENEーFIELDーR115");
static const u8 sString_WK_SCENE_FIELD_R116[] = _("WKーSCENEーFIELDーR116");
static const u8 sString_WK_SCENE_FIELD_R117[] = _("WKーSCENEーFIELDーR117");
static const u8 sString_WK_SCENE_FIELD_R118[] = _("WKーSCENEーFIELDーR118");

static const u8 sString_WK_SCENE_FIELD_R119[] = _("WKーSCENEーFIELDーR119");
static const u8 sString_WK_SCENE_FIELD_R120[] = _("WKーSCENEーFIELDーR120");
static const u8 sString_WK_SCENE_FIELD_R121[] = _("WKーSCENEーFIELDーR121");
static const u8 sString_WK_SCENE_FIELD_R122[] = _("WKーSCENEーFIELDーR122");
static const u8 sString_WK_SCENE_FIELD_R123[] = _("WKーSCENEーFIELDーR123");
static const u8 sString_WK_SCENE_FIELD_R124[] = _("WKーSCENEーFIELDーR124");
static const u8 sString_WK_SCENE_FIELD_R125[] = _("WKーSCENEーFIELDーR125");
static const u8 sString_WK_SCENE_FIELD_R126[] = _("WKーSCENEーFIELDーR126");
static const u8 sString_WK_SCENE_FIELD_R127[] = _("WKーSCENEーFIELDーR127");

static const u8 sString_WK_SCENE_FIELD_R128[] = _("WKーSCENEーFIELDーR128");
static const u8 sString_WK_SCENE_FIELD_R129[] = _("WKーSCENEーFIELDーR129");
static const u8 sString_WK_SCENE_FIELD_R130[] = _("WKーSCENEーFIELDーR130");
static const u8 sString_WK_SCENE_FIELD_R131[] = _("WKーSCENEーFIELDーR131");
static const u8 sString_WK_SCENE_FIELD_R132[] = _("WKーSCENEーFIELDーR132");
static const u8 sString_WK_SCENE_FIELD_R133[] = _("WKーSCENEーFIELDーR133");
static const u8 sString_WK_SCENE_FIELD_R134[] = _("WKーSCENEーFIELDーR134");

static const u8 sString_WK_SCENE_T101_R0101[] = _("WKーSCENEーT101ーR0101");
static const u8 sString_WK_SCENE_T101_R0102[] = _("WKーSCENEーT101ーR0102");
static const u8 sString_WK_SCENE_T101_R0301[] = _("WKーSCENEーT101ーR0301");
static const u8 sString_WK_SCENE_T101_R0201[] = _("WKーSCENEーT101ーR0201");
static const u8 sString_WK_SCENE_T101_R0202[] = _("WKーSCENEーT101ーR0202");
static const u8 sString_WK_SCENE_T107_R0201[] = _("WKーSCENEーT107ーR0201"); // unused string

static const u8 sString_WK_SCENE_C101_R0201[] = _("WKーSCENEーC101ーR0201");
static const u8 sString_WK_SCENE_C104_R0103[] = _("WKーSCENEーC104ーR0103");
static const u8 sString_WK_SCENE_C103_R0101[] = _("WKーSCENEーC103ーR0101");
static const u8 sString_WK_SCENE_C106_R0202[] = _("WKーSCENEーC106ーR0202");
static const u8 sString_WK_SCENE_C106_R0401[] = _("WKーSCENEーC106ーR0401");
static const u8 sString_WK_SCENE_C101_R0601[] = _("WKーSCENEーC102ーR0601");
static const u8 sString_WK_SCENE_C102_R0501[] = _("WKーSCENEーC102ーR0501");
static const u8 sString_WK_SCENE_C104_R0102[] = _("WKーSCENEーC104ーR0102");
static const u8 sString_WK_SCENE_C107_R0501[] = _("WKーSCENEーC107ーR0501");

static const u8 sString_WK_SCENE_CAVE_D0601[] = _("WKーSCENEーCAVEーD0601");
static const u8 sString_WK_SCENE_CAVE_D0201[] = _("WKーSCENEーCAVEーD0201");
static const u8 sString_WK_SCENE_CAVE_D1206[] = _("WKーSCENEーCAVEーD1206");
static const u8 sString_WK_SCENE_CAVE_D1111[] = _("WKーSCENEーCAVEーD1111");
static const u8 sString_WK_SCENE_CAVE_D0701[] = _("WKーSCENEーCAVEーD0701");
static const u8 sString_WK_SCENE_CAVE_D0808[] = _("WKーSCENEーCAVEーD0808");
static const u8 sString_WK_SCENE_CAVE_D1602[] = _("WKーSCENEーCAVEーD1602");
static const u8 sString_WK_SCENE_CAVE_D0101[] = _("WKーSCENEーCAVEーD0101");
static const u8 sString_WK_SCENE_CAVE_D1301[] = _("WKーSCENEーCAVEーD1301");

static const struct MenuAction sMenuActions_SaveWork_Town[] = {
    {sString_WK_SCENE_FIELD_T101, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_T102, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_T103, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_T104, {.u8_void = DummyMenuAction}},
    {sString_WK_BASE_POSNO, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_T106, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_T107, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_2_FIELD_T102, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_City[] = {
    {sString_WK_SCENE_FIELD_C101, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C102, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C103, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C104, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C105, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C106, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C107, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C108, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_C109, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_Route101To109[] = {
    {sString_WK_SCENE_FIELD_R101, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R102, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R103, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R104, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R105, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R106, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R107, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R108, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R109, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_Route110To118[] = {
    {sString_WK_SCENE_FIELD_R110, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R111, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R112, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R113, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R114, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R115, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R116, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R117, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R118, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_Route119To127[] = {
    {sString_WK_SCENE_FIELD_R119, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R120, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R121, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R122, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R123, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R124, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R125, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R126, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R127, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_Route128To134[] = {
    {sString_WK_SCENE_FIELD_R128, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R129, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R130, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R131, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R132, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R133, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_FIELD_R134, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_RoomTown[] = {
    {sString_WK_SCENE_T101_R0101, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_T101_R0102, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_T101_R0301, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_T101_R0201, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_T101_R0202, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_RoomCity[] = {
    {sString_WK_SCENE_C101_R0201, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C104_R0103, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C103_R0101, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C106_R0202, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C106_R0401, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C101_R0601, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C102_R0501, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C104_R0102, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_C107_R0501, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_SaveWork_Dungeon[] = {
    {sString_WK_SCENE_CAVE_D0601, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D0201, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D1206, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D1111, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D0701, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D0808, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D1602, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D0101, {.u8_void = DummyMenuAction}},
    {sString_WK_SCENE_CAVE_D1301, {.u8_void = DummyMenuAction}}
};

static const u8 sControlWorks_SaveWorkPageCounts[] = {8, 9, 9, 9, 9, 7, 6, 9, 9};

static const u16 sControlWorks_SaveWorkPageVars[][9] = {
    {VAR_LITTLEROOT_TOWN_STATE, VAR_ROUTE102_ACCESSIBLE, VAR_DEWFORD_TOWN_STATE, VAR_LAVARIDGE_RIVAL_STATE, VAR_CURRENT_SECRET_BASE, VAR_VERDANTURF_TOWN_STATE, VAR_PACIFIDLOG_TOWN_STATE, VAR_OLDALE_RIVAL_STATE},
    {VAR_PETALBURG_CITY_STATE, VAR_SLATEPORT_CITY_STATE, VAR_MAUVILLE_CITY_STATE, VAR_RUSTBORO_CITY_STATE, VAR_FORTREE_CITY_STATE, VAR_LILYCOVE_CITY_STATE, VAR_MOSSDEEP_CITY_STATE, VAR_SOOTOPOLIS_CITY_STATE, VAR_EVER_GRANDE_CITY_STATE},
    {VAR_ROUTE101_STATE, VAR_ROUTE102_STATE, VAR_ROUTE103_STATE, VAR_ROUTE104_STATE, VAR_ROUTE105_STATE, VAR_ROUTE106_STATE, VAR_ROUTE107_STATE, VAR_ROUTE108_STATE, VAR_ROUTE109_STATE},
    {VAR_ROUTE110_STATE, VAR_ROUTE111_STATE, VAR_ROUTE112_STATE, VAR_ROUTE113_STATE, VAR_ROUTE114_STATE, VAR_ROUTE115_STATE, VAR_ROUTE116_STATE, VAR_ROUTE117_STATE, VAR_ROUTE118_STATE},
    {VAR_ROUTE119_STATE, VAR_ROUTE120_STATE, VAR_ROUTE121_STATE, VAR_ROUTE122_STATE, VAR_ROUTE123_STATE, VAR_ROUTE124_STATE, VAR_ROUTE125_STATE, VAR_ROUTE126_STATE, VAR_ROUTE127_STATE},
    {VAR_ROUTE128_STATE, VAR_ROUTE129_STATE, VAR_ROUTE130_STATE, VAR_ROUTE131_STATE, VAR_ROUTE132_STATE, VAR_ROUTE133_STATE, VAR_ROUTE134_STATE},
    {VAR_LITTLEROOT_HOUSES_STATE_MAY, 0x4083, VAR_BIRCH_LAB_STATE, VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, VAR_LITTLEROOT_RIVAL_STATE, VAR_PACIFIDLOG_TM_RECEIVED_DAY},
    {VAR_PETALBURG_GYM_STATE, VAR_DEVON_CORP_3F_STATE, VAR_MAUVILLE_GYM_STATE, VAR_LILYCOVE_MUSEUM_2F_STATE, VAR_LILYCOVE_FAN_CLUB_STATE, VAR_SLATEPORT_HARBOR_STATE, VAR_SLATEPORT_MUSEUM_1F_STATE, VAR_FOSSIL_RESURRECTION_STATE, VAR_STEVENS_HOUSE_STATE},
    {VAR_PETALBURG_WOODS_STATE, VAR_RUSTURF_TUNNEL_STATE, VAR_CAVE_OF_ORIGIN_B4F_STATE, VAR_SEAFLOOR_CAVERN_STATE, 0x40A8, VAR_MT_PYRE_STATE, VAR_NEW_MAUVILLE_STATE, VAR_METEOR_FALLS_STATE, VAR_VICTORY_ROAD_1F_STATE}
};

static const u8 sText_LocalWork_0To8[] = _("LOCALWORK0ー8");
static const u8 sText_LocalWork_9To15[] = _("LOCALWORK9ー15");

static const struct MenuAction sMenuActions_LocalWorkCategories[] = {
    {sText_LocalWork_0To8, {.u8_void = ControlWorks_LocalWork_0To8_InitPage}},
    {sText_LocalWork_9To15, {.u8_void = ControlWorks_LocalWork_9To15_InitPage}}
};

static const u8 sText_LocalWork0[] = _("LOCALWORK0");
static const u8 sText_LocalWork1[] = _("LOCALWORK1");
static const u8 sText_LocalWork2[] = _("LOCALWORK2");
static const u8 sText_LocalWork3[] = _("LOCALWORK3");
static const u8 sText_LocalWork4[] = _("LOCALWORK4");
static const u8 sText_LocalWork5[] = _("LOCALWORK5");
static const u8 sText_LocalWork6[] = _("LOCALWORK6");
static const u8 sText_LocalWork7[] = _("LOCALWORK7");
static const u8 sText_LocalWork8[] = _("LOCALWORK8");

static const u8 sText_LocalWork9[] = _("LOCALWORK9");
static const u8 sText_LocalWork10[] = _("LOCALWORK10");
static const u8 sText_LocalWork11[] = _("LOCALWORK11");
static const u8 sText_LocalWork12[] = _("LOCALWORK12");
static const u8 sText_LocalWork13[] = _("LOCALWORK13");
static const u8 sText_LocalWork14[] = _("LOCALWORK14");
static const u8 sText_LocalWork15[] = _("LOCALWORK15");

static const struct MenuAction sMenuActions_LocalWork_0To8[] = {
    {sText_LocalWork0, {.u8_void = DummyMenuAction}},
    {sText_LocalWork1, {.u8_void = DummyMenuAction}},
    {sText_LocalWork2, {.u8_void = DummyMenuAction}},
    {sText_LocalWork3, {.u8_void = DummyMenuAction}},
    {sText_LocalWork4, {.u8_void = DummyMenuAction}},
    {sText_LocalWork5, {.u8_void = DummyMenuAction}},
    {sText_LocalWork6, {.u8_void = DummyMenuAction}},
    {sText_LocalWork7, {.u8_void = DummyMenuAction}},
    {sText_LocalWork8, {.u8_void = DummyMenuAction}}
};

static const struct MenuAction sMenuActions_LocalWork_9To15[] = {
    {sText_LocalWork9, {.u8_void = DummyMenuAction}},
    {sText_LocalWork10, {.u8_void = DummyMenuAction}},
    {sText_LocalWork11, {.u8_void = DummyMenuAction}},
    {sText_LocalWork12, {.u8_void = DummyMenuAction}},
    {sText_LocalWork13, {.u8_void = DummyMenuAction}},
    {sText_LocalWork14, {.u8_void = DummyMenuAction}},
    {sText_LocalWork15, {.u8_void = DummyMenuAction}}
};

static const u8 sLocalWorkPageCounts[] = {9, 7};

static const u16 sLocalWorkPageVars[][9] = {
    {VAR_TEMP_0, VAR_TEMP_1, VAR_TEMP_2, VAR_TEMP_3, VAR_TEMP_4, VAR_TEMP_5, VAR_TEMP_6, VAR_TEMP_7, VAR_TEMP_8},
    {VAR_TEMP_9, VAR_TEMP_A, VAR_TEMP_B, VAR_TEMP_C, VAR_TEMP_D, VAR_TEMP_E, VAR_TEMP_F}
};

#if (ENGLISH && REVISION == 0)
static const u8 sText_TrickHouseLevelHeading[] = _("レベル");
static const u8 sText_TrickHouseScene1[] = _("シーン1");
static const u8 sText_TrickHouseScene2[] = _("シーン2");
static const u8 sText_TrickHouseScene3[] = _("シーン3");
static const u8 sText_TrickHouseScene4[] = _("シーン4");
static const u8 sText_TrickHouseScene5[] = _("シーン5");
static const u8 sText_TrickHouseScene6[] = _("シーン6");
static const u8 sText_TrickHouseScene7[] = _("シーン7");
static const u8 sText_TrickHouseScene8[] = _("シーン8");
#else
static const u8 sText_TrickHouseLevelHeading[] = _("Level");
static const u8 sText_TrickHouseScene1[] = _("Scene1");
static const u8 sText_TrickHouseScene2[] = _("Scene2");
static const u8 sText_TrickHouseScene3[] = _("Scene3");
static const u8 sText_TrickHouseScene4[] = _("Scene4");
static const u8 sText_TrickHouseScene5[] = _("Scene5");
static const u8 sText_TrickHouseScene6[] = _("Scene6");
static const u8 sText_TrickHouseScene7[] = _("Scene7");
static const u8 sText_TrickHouseScene8[] = _("Scene8");
#endif

static const struct MenuAction sMenuActions_TrickHouseLevels[] = {
    {sText_TrickHouseScene1, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene2, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene3, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene4, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene5, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene6, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene7, {.u8_void = DummyMenuAction}},
    {sText_TrickHouseScene8, {.u8_void = DummyMenuAction}}
};

#if (ENGLISH && REVISION == 0)
static const u8 sText_TrickMasterHeading[] = _("カラクリだいおう");
#else
static const u8 sText_TrickMasterHeading[] = _("Trick Master");
#endif

static const u8 sText_TrickMasterHidden[] = _("Hidden MASTER");
static const u8 sText_TrickMasterInsideHouse[] = _("Inside the HOUSE");
static const u8 sText_TrickMasterPassReward[] = _("Pass a reward");
static const u8 sText_TrickMasterRigTrick[] = _("Rig a trick");
static const u8 sText_TrickMasterGone[] = _("MASTER is gone");

static const struct MenuAction sMenuActions_TrickMasterEntranceStates[] = {
    {sText_TrickMasterHidden, {.u8_void = DummyMenuAction}},
    {sText_TrickMasterInsideHouse, {.u8_void = DummyMenuAction}},
    {sText_TrickMasterPassReward, {.u8_void = DummyMenuAction}},
    {sText_TrickMasterRigTrick, {.u8_void = DummyMenuAction}},
    {sText_TrickMasterGone, {.u8_void = DummyMenuAction}}
};

#if (ENGLISH && REVISION == 0)
static const u8 sDummyNickname[] = _("ポケモンめい");
static const u8 sDummyTrainerName[] = _("ブリーダーめい");
#else
static const u8 sDummyNickname[] = _("PMNICKNAME");
static const u8 sDummyTrainerName[] = _("BREEDER");
#endif

bool8 InitTomomichiDebugWindow(void)
{
    InitDebugWindow();
    return FALSE;
}

static void CB2_ReturnFromPaintingPreview(void)
{
    CB2_ReturnToFieldContinueScriptPlayMapMusic();
}

static bool8 InitDebugWindow(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 13, 15);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(sMenuActions_TopMenu), sMenuActions_TopMenu);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_TopMenu), sTopMenuCursorPos, 12);
    gMenuCallback = TopMenu_HandleInput;
    return FALSE;
}

static bool8 TopMenu_HandleInput(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sTopMenuCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sTopMenuCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenuActions_TopMenu[sTopMenuCursorPos].func.u8_void();
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static bool8 ContestGraphics(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 20, 11);
    Menu_PrintText(sString_ContestMenuTitle, 1, 1);
    PrintMenuActionTextsAtPos(2, 3, ARRAY_COUNT(sMenuActions_ContestPicTest), sMenuActions_ContestPicTest);
    InitMenu(0, 1, 3, ARRAY_COUNT(sMenuActions_ContestPicTest), 0, 19);
    gMenuCallback = ContestGraphics_HandleInput;
    sPicTest_Species = SPECIES_BULBASAUR;
    sPicTest_OTID = 28467;
    sPicTest_Personality = 0;
    sPicTest_ContestType = CONTEST_CATEGORY_COOL + 1;
    return FALSE;
}

static bool8 ArtMusGraphics(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 20, 11);
    Menu_PrintText(sString_Contest_ArtMuseumTitle, 1, 1);
    PrintMenuActionTextsAtPos(2, 3, ARRAY_COUNT(sMenuActions_ArtMuseumPicTest), sMenuActions_ArtMuseumPicTest);
    InitMenu(0, 1, 3, ARRAY_COUNT(sMenuActions_ArtMuseumPicTest), 0, 19);
    gMenuCallback = ArtMusGraphics_HandleInput;
    sPicTest_Species = SPECIES_BULBASAUR;
    sPicTest_OTID = 28467;
    sPicTest_Personality = 0;
    sPicTest_MuseumArtTitleType = 1;
    return FALSE;
}

static bool8 PreviewData(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 20, 11);
    Menu_PrintText(sString_Contest_PreviewTitle, 1, 1);
    PrintMenuActionTextsAtPos(2, 3, ARRAY_COUNT(sMenuActions_PreviewPicTest), sMenuActions_PreviewPicTest);
    InitMenu(0, 1, 3, ARRAY_COUNT(sMenuActions_PreviewPicTest), 0, 19);
    gMenuCallback = PreviewData_HandleInput;
    sPicTest_Species = SPECIES_BULBASAUR;
    sPicTest_OTID = 28467;
    sPicTest_Personality = 0;
    sPicTest_PreviewType = 1;
    return FALSE;
}

static bool8 TrickHouse(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 7);
    Menu_PrintText(sString_TrickRelated, 1, 1);
    PrintMenuActionTextsAtPos(2, 3, ARRAY_COUNT(sMenuActions_TrickRelated), sMenuActions_TrickRelated);
    InitMenu(0, 1, 3, ARRAY_COUNT(sMenuActions_TrickRelated), sTrickRelatedMenuCursorPos, 23);
    gMenuCallback = TrickHouse_HandleInput;
    return FALSE;
}

static bool8 ControlEvents(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 5);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlEvents), sMenuActions_ControlEvents);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlEvents), sControlEventsCursorPos, 23);
    gMenuCallback = ControlEvents_HandleInput;
    return FALSE;
}

static bool8 ControlFlags(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 15);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlFlags), sMenuActions_ControlFlags);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlFlags), sControlFlagsCursorPos, 23);
    gMenuCallback = ControlFlags_HandleInput;
    return FALSE;
}

static bool8 ControlWorks(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 13);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlWorks), sMenuActions_ControlWorks);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlWorks), sControlWORKCursorPos, 23);
    gMenuCallback = ControlWorks_HandleInput;
    return FALSE;
}

static bool8 ContestGraphics_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    switch (cursorPos)
    {
        case 0:
            PicTest_SelectPokemon();
            break;
        case 1:
            PicTest_SelectPersonality();
            break;
        case 2:
            ContestPicTest_SelectContestType();
            break;
    }
    PicTest_Redraw(0);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    if (input == 3)
    {
        gMenuCallback = sMenuActions_ContestPicTest[3].func.u8_void;
        return FALSE;
    }
    return FALSE;
}

static bool8 ArtMusGraphics_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    switch (cursorPos)
    {
        case 0:
            PicTest_SelectPokemon();
            break;
        case 1:
            PicTest_SelectPersonality();
            break;
        case 2:
            MuseumArtPicTest_SelectTitleType();
            break;
    }
    PicTest_Redraw(1);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    if (input == 3)
    {
        gMenuCallback = sMenuActions_ArtMuseumPicTest[3].func.u8_void;
        return FALSE;
    }
    return FALSE;
}

static bool8 PreviewData_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    switch (cursorPos)
    {
        case 0:
            PicTest_SelectPokemon();
            break;
        case 1:
            PicTest_SelectPersonality();
            break;
        case 2:
            PreviewPicTest_SelectType();
            break;
    }
    PicTest_Redraw(2);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    if (input == 3)
    {
        gMenuCallback = sMenuActions_PreviewPicTest[3].func.u8_void;
        return FALSE;
    }
    return FALSE;
}

static bool8 TrickHouse_HandleInput(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sTrickRelatedMenuCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sTrickRelatedMenuCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenuActions_TrickRelated[sTrickRelatedMenuCursorPos].func.u8_void();
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static bool8 ControlEvents_HandleInput(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sControlEventsCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sControlEventsCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenuActions_ControlEvents[sControlEventsCursorPos].func.u8_void();
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static bool8 ControlFlags_HandleInput(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sControlFlagsCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sControlFlagsCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenuActions_ControlFlags[sControlFlagsCursorPos].func.u8_void();
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static bool8 ControlWorks_HandleInput(void)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        sControlWORKCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        sControlWORKCursorPos = Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sMenuActions_ControlWorks[sControlWORKCursorPos].func.u8_void();
    }
    if (JOY_NEW(B_BUTTON | START_BUTTON))
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static bool8 ControlEvents_InitSubmenu1(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 19);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlEvents_Events1), sMenuActions_ControlEvents_Events1);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlEvents_Events1), 0, 27);
    gMenuCallback = ControlEvents_Events1_HandleInput;
    return FALSE;
}

static bool8 ControlEvents_InitSubmenu2(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 13);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlEvents_Events2), sMenuActions_ControlEvents_Events2);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlEvents_Events2), 0, 27);
    gMenuCallback = ControlEvents_Events2_HandleInput;
    return FALSE;
}

static bool8 ControlEvents_Events1_HandleInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_ControlEvents_Events1[input].func.u8_void;
    return FALSE;
}

static bool8 ControlEvents_Events2_HandleInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_ControlEvents_Events2[input].func.u8_void;
    return FALSE;
}

static bool8 CallScript_DoHallOfFame(void)
{
    ScriptContext_SetupScript(DebugScript_SetGameClearFlags);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_GiveCoinCaseIfNotAlreadyOwned(void)
{
    ScriptContext_SetupScript(DebugScript_GiveCoinCaseIfMissing);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_SetOldaleStateAfterRoute103Rival(void)
{
    ScriptContext_SetupScript(DebugScript_FinishRoute103RivalEvent);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_OpenNewMauville(void)
{
    ScriptContext_SetupScript(DebugScript_OpenNewMauville);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_GiveSSTicketAndDoHallOfFame(void)
{
    ScriptContext_SetupScript(DebugScript_GiveSSTicketAndSetGameClearFlags);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_GiveKyogreEgg(void)
{
    ScriptContext_SetupScript(DebugScript_GiveKyogreEgg);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_FillBag(void)
{
    ScriptContext_SetupScript(DebugScript_FillBag);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_FillDecorationStorage(void)
{
    ScriptContext_SetupScript(DebugScript_FillDecorationStorage);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_GiveAllCoins(void)
{
    ScriptContext_SetupScript(DebugScript_AddMaxCoins);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_OpenSootopolisGym(void)
{
    ScriptContext_SetupScript(DebugScript_OpenSootopolisGym);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_SetMoneyTo0(void)
{
    ScriptContext_SetupScript(DebugScript_ClearMoney);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_FillPartyWithShroomish(void)
{
    ScriptContext_SetupScript(DebugScript_FillPartyWithShroomish);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_FillPartyWithBarboach(void)
{
    ScriptContext_SetupScript(DebugScript_FillPartyWithBarboach);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_GiveShroomishEgg(void)
{
    ScriptContext_SetupScript(DebugScript_GiveShroomishEgg);
    CloseMenu();
    return TRUE;
}

static bool8 CallScript_GiveBarboachEgg(void)
{
    ScriptContext_SetupScript(DebugScript_GiveBarboachEgg);
    CloseMenu();
    return TRUE;
}

static bool8 ContestGraphics_Show(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = ContestGraphics_WaitForFade;
    return FALSE;
}

static bool8 ContestGraphics_WaitForFade(void)
{
    if (!UpdatePaletteFade())
    {
        CloseMenu();
        PrepareDebugOverlayBeforeShowingContestPainting(0);
        SetMainCallback2(CB2_ContestPainting);
        gMain.savedCallback = CB2_ReturnFromPaintingPreview;
        return TRUE;
    }
    return FALSE;
}

static bool8 MuseumGraphics_Show(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = MuseumGraphics_WaitForFade;
    return FALSE;
}

static bool8 MuseumGraphics_WaitForFade(void)
{
    if (!UpdatePaletteFade())
    {
        CloseMenu();
        PrepareDebugOverlayBeforeShowingContestPainting(1);
        SetMainCallback2(CB2_ContestPainting);
        gMain.savedCallback = CB2_ReturnFromPaintingPreview;
        return TRUE;
    }
    return FALSE;
}

static bool8 ControlFlags_EventFlag_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 19);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlagCategories), sMenuActions_EventFlagCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlagCategories), 0, 27);
    gMenuCallback = ControlFlags_EventFlag_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_EventFlagCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_FieldMovesAndDevon_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_FieldMovesAndDevon) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_FieldMovesAndDevon), sMenuActions_EventFlags_FieldMovesAndDevon);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_FieldMovesAndDevon), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_KeyItems_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_KeyItems) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_KeyItems), sMenuActions_EventFlags_KeyItems);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_KeyItems), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_Other1_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_Other1) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_Other1), sMenuActions_EventFlags_Other1);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_Other1), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_WallyAndDoors_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_WallyAndDoors) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_WallyAndDoors), sMenuActions_EventFlags_WallyAndDoors);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_WallyAndDoors), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 3;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_TrickHouseAndGym_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_TrickHouseAndGym) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_TrickHouseAndGym), sMenuActions_EventFlags_TrickHouseAndGym);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_TrickHouseAndGym), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 4;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_SupportAndOther_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_SupportAndOther) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_SupportAndOther), sMenuActions_EventFlags_SupportAndOther);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_SupportAndOther), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 5;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_FanClubAndOther_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_FanClubAndOther) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_FanClubAndOther), sMenuActions_EventFlags_FanClubAndOther);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_FanClubAndOther), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 6;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_Other2_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_EventFlags_Other2) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_EventFlags_Other2), sMenuActions_EventFlags_Other2);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_EventFlags_Other2), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 7;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_Other6_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 3 + 1);
    PrintMenuActionTextsAtPos(2, 1, 3, sMenuActions_EventFlags_Other6);
    InitMenu(0, 1, 1, 3, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 8;
    gMenuCallback = ControlFlags_EventFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_EventFlag_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_EventFlag_ToggleSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_EventFlag_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_EventFlag_ToggleSelection(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sEventFlagPageFlags[whichMenu][cursorPos]))
            FlagSet(sEventFlagPageFlags[whichMenu][cursorPos]);
        else
            FlagClear(sEventFlagPageFlags[whichMenu][cursorPos]);
    }
}

static void ControlFlags_EventFlag_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sEventFlagPageCounts[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sEventFlagPageFlags[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlFlags_VanishFlag_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 19);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlagCategories), sMenuActions_VanishFlagCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlagCategories), 0, 27);
    gMenuCallback = ControlFlags_VanishFlag_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_VanishFlagCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_Kecleon_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_Kecleon) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_Kecleon), sMenuActions_VanishFlags_Kecleon);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_Kecleon), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_OtherAndSupport_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_OtherAndSupport) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_OtherAndSupport), sMenuActions_VanishFlags_OtherAndSupport);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_OtherAndSupport), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_BirchAndFighter_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_BirchAndFighter) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_BirchAndFighter), sMenuActions_VanishFlags_BirchAndFighter);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_BirchAndFighter), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_WallyAndWeather_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_WallyAndWeather) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_WallyAndWeather), sMenuActions_VanishFlags_WallyAndWeather);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_WallyAndWeather), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 3;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_OtherAndSteven_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_OtherAndSteven) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_OtherAndSteven), sMenuActions_VanishFlags_OtherAndSteven);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_OtherAndSteven), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 4;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_Pokemon_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_Pokemon) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_Pokemon), sMenuActions_VanishFlags_Pokemon);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_Pokemon), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 5;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_MomAndSupport_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_MomAndSupport) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_MomAndSupport), sMenuActions_VanishFlags_MomAndSupport);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_MomAndSupport), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 6;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_MrBriney_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_MrBriney) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_MrBriney), sMenuActions_VanishFlags_MrBriney);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_MrBriney), 0, 27);
    sFlagAndVarTest_WhichSubmenu = 7;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_Support_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_VanishFlags_Support) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_VanishFlags_Support), sMenuActions_VanishFlags_Support);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_VanishFlags_Support), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 8;
    gMenuCallback = ControlFlags_VanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_VanishFlag_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_VanishFlag_ToggleSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_VanishFlag_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_VanishFlag_ToggleSelection(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sVanishFlagPageFlags[whichMenu][cursorPos]))
            FlagSet(sVanishFlagPageFlags[whichMenu][cursorPos]);
        else
            FlagClear(sVanishFlagPageFlags[whichMenu][cursorPos]);
    }
}

static void ControlFlags_VanishFlag_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sVanishFlagPageCounts[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sVanishFlagPageFlags[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlFlags_TrainerFlag_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 2 * ARRAY_COUNT(sMenuActions_TrainerFlagCategories) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_TrainerFlagCategories), sMenuActions_TrainerFlagCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_TrainerFlagCategories), 0, 27);
    gMenuCallback = ControlFlags_TrainerFlag_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlFlags_TrainerFlag_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_TrainerFlagCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_TrainerFlag_GymLeaders_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_TrainerFlags_GymLeaders) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_TrainerFlags_GymLeaders), sMenuActions_TrainerFlags_GymLeaders);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_TrainerFlags_GymLeaders), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_TrainerFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_TrainerFlag_EliteFour_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_TrainerFlags_EliteFour) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_TrainerFlags_EliteFour), sMenuActions_TrainerFlags_EliteFour);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_TrainerFlags_EliteFour), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlFlags_TrainerFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_TrainerFlag_Wally_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_TrainerFlags_Wally) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_TrainerFlags_Wally), sMenuActions_TrainerFlags_Wally);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_TrainerFlags_Wally), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlFlags_TrainerFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_TrainerFlag_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_TrainerFlag_ToggleSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_TrainerFlag_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_TrainerFlag_ToggleSelection(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sTrainerFlagPageFlags[whichMenu][cursorPos]))
            FlagSet(sTrainerFlagPageFlags[whichMenu][cursorPos]);
        else
            FlagClear(sTrainerFlagPageFlags[whichMenu][cursorPos]);
    }
}

static void ControlFlags_TrainerFlag_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sTrainerFlagPageCounts[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sTrainerFlagPageFlags[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlFlags_SysFlag_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 2 * ARRAY_COUNT(sMenuActions_SysFlagCategories) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlagCategories), sMenuActions_SysFlagCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlagCategories), 0, 27);
    gMenuCallback = ControlFlags_SysFlag_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_SysFlagCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Badges_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_Badges) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_Badges), sMenuActions_SysFlags_Badges);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_Badges), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_TownsVisited_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_TownsVisited) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_TownsVisited), sMenuActions_SysFlags_TownsVisited);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_TownsVisited), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_CitiesVisited_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_CitiesVisited) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_CitiesVisited), sMenuActions_SysFlags_CitiesVisited);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_CitiesVisited), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Acquired_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_Acquired) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_Acquired), sMenuActions_SysFlags_Acquired);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_Acquired), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 3;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Other1_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_Other1) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_Other1), sMenuActions_SysFlags_Other1);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_Other1), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 4;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Other2_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_Other2) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_Other2), sMenuActions_SysFlags_Other2);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_Other2), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 5;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Other3_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysFlags_Other3) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysFlags_Other3), sMenuActions_SysFlags_Other3);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysFlags_Other3), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 6;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Other4_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 7 + 1);
    PrintMenuActionTextsAtPos(2, 1, 7, sMenuActions_SysFlags_Other4);
    InitMenu(0, 1, 1, 7, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 7;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_Landmarks_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 5 + 1);
    PrintMenuActionTextsAtPos(2, 1, 5, sMenuActions_SysFlags_Landmarks);
    InitMenu(0, 1, 1, 5, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 8;
    gMenuCallback = ControlFlags_SysFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_SysFlag_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_SysFlag_ToggleSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_SysFlag_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_SysFlag_ToggleSelection(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sSysFlagPageFlags[whichMenu][cursorPos]))
            FlagSet(sSysFlagPageFlags[whichMenu][cursorPos]);
        else
            FlagClear(sSysFlagPageFlags[whichMenu][cursorPos]);
    }
}

static void ControlFlags_SysFlag_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sSysFlagPageCounts[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sSysFlagPageFlags[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlFlags_FH_OBJ_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 2 * ARRAY_COUNT(sMenuActions_ControlFlags_FH_OBJ) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH_OBJ), sMenuActions_ControlFlags_FH_OBJ);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH_OBJ), 0, 27);
    gMenuCallback = ControlFlags_FH_OBJ_HandleInput;
    return FALSE;
}

static bool8 ControlFlags_FH_OBJ_HandleInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_ControlFlags_FH_OBJ[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_FH_OBJ00_08_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_ControlFlags_FH_OBJ00_08) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH_OBJ00_08), sMenuActions_ControlFlags_FH_OBJ00_08);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH_OBJ00_08), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_FH_OBJ_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlFlags_FH_OBJ09_15_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 7 + 1);
    PrintMenuActionTextsAtPos(2, 1, 7, sMenuActions_ControlFlags_FH_OBJ09_15);
    InitMenu(0, 1, 1, 7, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlFlags_FH_OBJ_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlFlags_FH_OBJ_Subsubmenu_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_FH_OBJ_FlagToggle(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_FH_OBJ_UpdateDisplay(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_FH_OBJ_FlagToggle(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sControlFlags_FH_OBJ_FlagsArrays[whichMenu][cursorPos]))
            FlagSet(sControlFlags_FH_OBJ_FlagsArrays[whichMenu][cursorPos]);
        else
            FlagClear(sControlFlags_FH_OBJ_FlagsArrays[whichMenu][cursorPos]);
    }
}

static void ControlFlags_FH_OBJ_UpdateDisplay(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sControlFlags_FH_OBJ_CountsArray[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sControlFlags_FH_OBJ_FlagsArrays[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlFlags_FH_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 2 * ARRAY_COUNT(sMenuActions_ControlFlags_FH) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH), sMenuActions_ControlFlags_FH);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH), 0, 27);
    gMenuCallback = ControlFlags_FH_HandleInput;
    return FALSE;
}

static bool8 ControlFlags_FH_HandleInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_ControlFlags_FH[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_FH00_08_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_ControlFlags_FH00_08) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH00_08), sMenuActions_ControlFlags_FH00_08);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlFlags_FH00_08), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_FH_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlFlags_FH09_15_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 7 + 1);
    PrintMenuActionTextsAtPos(2, 1, 7, sMenuActions_ControlFlags_FH09_15);
    InitMenu(0, 1, 1, 7, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlFlags_FH_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlFlags_FH_Subsubmenu_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_FH_FlagToggle(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_FH_UpdateDisplay(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_FH_FlagToggle(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sControlFlags_FH_FlagsArrays[whichMenu][cursorPos]))
            FlagSet(sControlFlags_FH_FlagsArrays[whichMenu][cursorPos]);
        else
            FlagClear(sControlFlags_FH_FlagsArrays[whichMenu][cursorPos]);
    }
}

static void ControlFlags_FH_UpdateDisplay(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sControlFlags_FH_CountsArray[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sControlFlags_FH_FlagsArrays[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlFlags_BallVanishFlag_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 28, 2 * ARRAY_COUNT(sMenuActions_BallVanishFlagCategories) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_BallVanishFlagCategories), sMenuActions_BallVanishFlagCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_BallVanishFlagCategories), 0, 27);
    gMenuCallback = ControlFlags_BallVanishFlag_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlFlags_BallVanishFlag_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_BallVanishFlagCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlFlags_BallVanishFlag_Part1_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_BallVanishFlags_Part1) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_BallVanishFlags_Part1), sMenuActions_BallVanishFlags_Part1);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_BallVanishFlags_Part1), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlFlags_BallVanishFlag_HandlePageInput;
    return FALSE;
}

static bool8 ControlFlags_BallVanishFlag_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlFlags_BallVanishFlag_ToggleSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlFlags_BallVanishFlag_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlFlags_BallVanishFlag_ToggleSelection(u8 whichMenu, u8 cursorPos)
{
    if (JOY_NEW(R_BUTTON))
    {
        if (!FlagGet(sBallVanishFlagPageFlags[whichMenu][cursorPos]))
            FlagSet(sBallVanishFlagPageFlags[whichMenu][cursorPos]);
        else
            FlagClear(sBallVanishFlagPageFlags[whichMenu][cursorPos]);
    }
}

static void ControlFlags_BallVanishFlag_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sBallVanishFlagPageCounts[whichMenu]; i++)
    {
        PrintBool(28, 2 * i + 1, FlagGet(sBallVanishFlagPageFlags[whichMenu][i]) ? TRUE : FALSE);
    }
}

static bool8 ControlWorks_AnsWork_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_ControlEvents_AnsWork) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlEvents_AnsWork), sMenuActions_ControlEvents_AnsWork);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlEvents_AnsWork), 0, 28);
    gMenuCallback = ControlWorks_AnsWork_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_AnsWork_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    /*s8 cursorPos = */Menu_GetCursorPos();

    ControlWorks_AnsWork_AdjustRESULT();
    ControlWorks_AnsWork_PrintRESULT();
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlWorks_AnsWork_PrintRESULT(void)
{
    PrintUnsignedShort(24, 1, gSpecialVar_Result);
}

static void ControlWorks_AnsWork_AdjustRESULT(void)
{
    u16 delta;

    if (JOY_NEW(R_BUTTON))
    {
        delta = +1;
    }
    else if (JOY_NEW(L_BUTTON))
    {
        delta = -1;
    }
    else
        return;
    gSpecialVar_Result += delta;
}

static bool8 ControlWorks_SaveWork_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 2 * ARRAY_COUNT(sMenuAction_ControlWorks_SaveWork) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuAction_ControlWorks_SaveWork), sMenuAction_ControlWorks_SaveWork);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuAction_ControlWorks_SaveWork), 0, 23);
    gMenuCallback = ControlWorks_SaveWork_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_HandleInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuAction_ControlWorks_SaveWork[input].func.u8_void;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Town_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_Town) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_Town), sMenuActions_SaveWork_Town);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_Town), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_City_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_City) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_City), sMenuActions_SaveWork_City);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_City), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Route101To109_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_Route101To109) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route101To109), sMenuActions_SaveWork_Route101To109);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route101To109), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Route110To118_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_Route110To118) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route110To118), sMenuActions_SaveWork_Route110To118);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route110To118), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 3;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Route119To127_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_Route119To127) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route119To127), sMenuActions_SaveWork_Route119To127);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route119To127), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 4;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Route128To134_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_Route128To134) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route128To134), sMenuActions_SaveWork_Route128To134);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_Route128To134), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 5;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_RoomTown_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 6 + 1);
    PrintMenuActionTextsAtPos(2, 1, 6, sMenuActions_SaveWork_RoomTown); // overflows into the next menu
    InitMenu(0, 1, 1, 6, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 6;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_RoomCity_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_RoomCity) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_RoomCity), sMenuActions_SaveWork_RoomCity);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_RoomCity), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 7;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Dungeon_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWork_Dungeon) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWork_Dungeon), sMenuActions_SaveWork_Dungeon);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWork_Dungeon), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 8;
    gMenuCallback = ControlWorks_SaveWork_Subsubmenu_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWork_Subsubmenu_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlWorks_SaveWork_AdjustSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlWorks_SaveWork_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlWorks_SaveWork_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sControlWorks_SaveWorkPageCounts[whichMenu]; i++)
    {
        PrintUnsignedShort(24, 2 * i + 1, VarGet(sControlWorks_SaveWorkPageVars[whichMenu][i]));
    }
}

static void ControlWorks_SaveWork_AdjustSelection(u8 whichMenu, u8 cursorPos)
{
    u16 delta;

    if (JOY_NEW(R_BUTTON))
        delta = +1;
    else if (JOY_NEW(L_BUTTON))
        delta = -1;
    else
        return;
    VarSet(sControlWorks_SaveWorkPageVars[whichMenu][cursorPos], VarGet(sControlWorks_SaveWorkPageVars[whichMenu][cursorPos]) + delta);
}

static bool8 ControlWorks_SaveWorkPart2_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 2 * ARRAY_COUNT(sMenuActions_ControlWorks_SaveWorkPart2) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ControlWorks_SaveWorkPart2), sMenuActions_ControlWorks_SaveWorkPart2);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ControlWorks_SaveWorkPart2), 0, 23);
    gMenuCallback = ControlWorks_SaveWorkPart2_HandleInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_HandleInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_ControlWorks_SaveWorkPart2[input].func.u8_void;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_SP_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 6 + 1);
    PrintMenuActionTextsAtPos(2, 1, 6, sMenuActions_SaveWorkPart2_SP);
    InitMenu(0, 1, 1, 6, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlWorks_SaveWorkPart2_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_RoomR110Part1TrickHouse_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 5 + 1);
    PrintMenuActionTextsAtPos(2, 1, 5, sMenuActions_SaveWorkPart2_RoomR110Part1TrickHouse);
    InitMenu(0, 1, 1, 5, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlWorks_SaveWorkPart2_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_RoomR110Part2_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWorkPart2_RoomR110Part2) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWorkPart2_RoomR110Part2), sMenuActions_SaveWorkPart2_RoomR110Part2);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWorkPart2_RoomR110Part2), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlWorks_SaveWorkPart2_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_RoomLoad_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 2 + 1);
    PrintMenuActionTextsAtPos(2, 1, 2, sMenuActions_SaveWorkPart2_RoomRoute);
    InitMenu(0, 1, 1, 2, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 3;
    gMenuCallback = ControlWorks_SaveWorkPart2_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_Other1_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SaveWorkPart2_Other1) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SaveWorkPart2_Other1), sMenuActions_SaveWorkPart2_Other1);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SaveWorkPart2_Other1), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 4;
    gMenuCallback = ControlWorks_SaveWorkPart2_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_Other2_InitSubsubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * 6 + 1);
    PrintMenuActionTextsAtPos(2, 1, 6, sMenuActions_SaveWorkPart2_Other2);
    InitMenu(0, 1, 1, 6, 0, 28);
    sFlagAndVarTest_WhichSubmenu = 5;
    gMenuCallback = ControlWorks_SaveWorkPart2_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SaveWorkPart2_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlWorks_SaveWorkPart2_AdjustSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlWorks_SaveWorkPart2_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlWorks_SaveWorkPart2_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sControlWorks_SaveWork_CountsArray[whichMenu]; i++)
    {
        PrintUnsignedShort(24, 2 * i + 1, VarGet(sControlWorks_SaveWork_ItemArrays[whichMenu][i]));
    }
}

static void ControlWorks_SaveWorkPart2_AdjustSelection(u8 whichMenu, u8 cursorPos)
{
    u16 delta;

    if (JOY_NEW(R_BUTTON))
        delta = +1;
    else if (JOY_NEW(L_BUTTON))
        delta = -1;
    else
        return;
    VarSet(sControlWorks_SaveWork_ItemArrays[whichMenu][cursorPos], VarGet(sControlWorks_SaveWork_ItemArrays[whichMenu][cursorPos]) + delta);
}

static bool8 ControlWorks_SysWork_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 2 * ARRAY_COUNT(sMenuActions_SysWorkCategories) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysWorkCategories), sMenuActions_SysWorkCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysWorkCategories), 0, 23);
    gMenuCallback = ControlWorks_SysWork_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlWorks_SysWork_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_SysWorkCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlWorks_SysWork_CyclingRoad_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysWork_CyclingRoad) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysWork_CyclingRoad), sMenuActions_SysWork_CyclingRoad);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysWork_CyclingRoad), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlWorks_SysWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SysWork_SizeRecords_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysWork_SizeRecords) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysWork_SizeRecords), sMenuActions_SysWork_SizeRecords);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysWork_SizeRecords), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlWorks_SysWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SysWork_Counters_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysWork_Counters) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysWork_Counters), sMenuActions_SysWork_Counters);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysWork_Counters), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 2;
    gMenuCallback = ControlWorks_SysWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SysWork_Other1_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysWork_Other1) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysWork_Other1), sMenuActions_SysWork_Other1);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysWork_Other1), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 3;
    gMenuCallback = ControlWorks_SysWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SysWork_Other2_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_SysWork_Other2) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_SysWork_Other2), sMenuActions_SysWork_Other2);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_SysWork_Other2), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 4;
    gMenuCallback = ControlWorks_SysWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_SysWork_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlWorks_SysWork_AdjustSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlWorks_SysWork_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlWorks_SysWork_AdjustSelection(u8 whichMenu, u8 cursorPos)
{
    u16 delta;

    if (JOY_REPEAT(R_BUTTON))
        delta = +1;
    else if (JOY_REPEAT(L_BUTTON))
        delta = -1;
    else
        return;
    VarSet(sSysWorkPageVars[whichMenu][cursorPos], VarGet(sSysWorkPageVars[whichMenu][cursorPos]) + delta);
}

static void ControlWorks_SysWork_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sSysWorkPageCounts[whichMenu]; i++)
    {
        PrintUnsignedShort(24, 2 * i + 1, VarGet(sSysWorkPageVars[whichMenu][i]));
    }
}

static bool8 ControlWorks_LocalWork_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 2 * ARRAY_COUNT(sMenuActions_LocalWorkCategories) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_LocalWorkCategories), sMenuActions_LocalWorkCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_LocalWorkCategories), 0, 23);
    gMenuCallback = ControlWorks_LocalWork_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlWorks_LocalWork_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_LocalWorkCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlWorks_LocalWork_0To8_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_LocalWork_0To8) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_LocalWork_0To8), sMenuActions_LocalWork_0To8);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_LocalWork_0To8), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlWorks_LocalWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_LocalWork_9To15_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_LocalWork_9To15) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_LocalWork_9To15), sMenuActions_LocalWork_9To15);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_LocalWork_9To15), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlWorks_LocalWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_LocalWork_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlWorks_LocalWork_AdjustSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlWorks_LocalWork_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlWorks_LocalWork_AdjustSelection(u8 whichMenu, u8 cursorPos)
{
    u16 delta;

    if (JOY_NEW(R_BUTTON))
        delta = +1;
    else if (JOY_NEW(L_BUTTON))
        delta = -1;
    else
        return;
    VarSet(sLocalWorkPageVars[whichMenu][cursorPos], VarGet(sLocalWorkPageVars[whichMenu][cursorPos]) + delta);
}

static void ControlWorks_LocalWork_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sLocalWorkPageCounts[whichMenu]; i++)
    {
        PrintUnsignedShort(24, 2 * i + 1, VarGet(sLocalWorkPageVars[whichMenu][i]));
    }
}

static bool8 ControlWorks_ObjWork_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 24, 2 * ARRAY_COUNT(sMenuActions_ObjWorkCategories) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ObjWorkCategories), sMenuActions_ObjWorkCategories);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ObjWorkCategories), 0, 23);
    gMenuCallback = ControlWorks_ObjWork_HandleCategoryInput;
    return FALSE;
}

static bool8 ControlWorks_ObjWork_HandleCategoryInput(void)
{
    s8 input = Menu_ProcessInput();

    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    gMenuCallback = sMenuActions_ObjWorkCategories[input].func.u8_void;
    return FALSE;
}

static bool8 ControlWorks_ObjWork_0To8_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_ObjWork_0To8) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ObjWork_0To8), sMenuActions_ObjWork_0To8);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ObjWork_0To8), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 0;
    gMenuCallback = ControlWorks_ObjWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_ObjWork_9To15_InitPage(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 29, 2 * ARRAY_COUNT(sMenuActions_ObjWork_9To15) + 1);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(sMenuActions_ObjWork_9To15), sMenuActions_ObjWork_9To15);
    InitMenu(0, 1, 1, ARRAY_COUNT(sMenuActions_ObjWork_9To15), 0, 28);
    sFlagAndVarTest_WhichSubmenu = 1;
    gMenuCallback = ControlWorks_ObjWork_HandlePageInput;
    return FALSE;
}

static bool8 ControlWorks_ObjWork_HandlePageInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    ControlWorks_ObjWork_AdjustSelection(sFlagAndVarTest_WhichSubmenu, cursorPos);
    ControlWorks_ObjWork_PrintPageValues(sFlagAndVarTest_WhichSubmenu);
    if (input == MENU_NOTHING_CHOSEN)
        return FALSE;
    if (input == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    return FALSE;
}

static void ControlWorks_ObjWork_PrintPageValues(u8 whichMenu)
{
    u8 i;

    for (i = 0; i < sObjWorkPageCounts[whichMenu]; i++)
    {
        PrintUnsignedShort(24, 2 * i + 1, VarGet(sObjWorkPageVars[whichMenu][i]));
    }
}

static void ControlWorks_ObjWork_AdjustSelection(u8 whichMenu, u8 cursorPos)
{
    u16 delta;

    if (JOY_NEW(R_BUTTON))
        delta = +1;
    else if (JOY_NEW(L_BUTTON))
        delta = -1;
    else
        return;
    VarSet(sObjWorkPageVars[whichMenu][cursorPos], VarGet(sObjWorkPageVars[whichMenu][cursorPos]) + delta);
}

static bool8 TrickRelated_Level_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 12, 2 * ARRAY_COUNT(sMenuActions_TrickHouseLevels) + 3);
    Menu_PrintText(sText_TrickHouseLevelHeading, 1, 1);
    PrintMenuActionTextsAtPos(2, 3, ARRAY_COUNT(sMenuActions_TrickHouseLevels), sMenuActions_TrickHouseLevels);
    InitMenu(0, 1, 3, ARRAY_COUNT(sMenuActions_TrickHouseLevels), 0, 11);
    gMenuCallback = TrickRelated_Level_HandleInput;
    return FALSE;
}

static bool8 TrickRelated_TrickMaster_InitSubmenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 13, 2 * ARRAY_COUNT(sMenuActions_TrickMasterEntranceStates) + 3);
    Menu_PrintText(sText_TrickMasterHeading, 1, 1);
    PrintMenuActionTextsAtPos(2, 3, ARRAY_COUNT(sMenuActions_TrickMasterEntranceStates), sMenuActions_TrickMasterEntranceStates);
    InitMenu(0, 1, 3, ARRAY_COUNT(sMenuActions_TrickMasterEntranceStates), 0, 12);
    gMenuCallback = TrickRelated_TrickMaster_HandleInput;
    return FALSE;
}

static bool8 TrickRelated_Level_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    if (input == MENU_NOTHING_CHOSEN)
    {
        return FALSE;
    }
    if (input == MENU_B_PRESSED)
    {
        return FALSE;
    }
    gSaveBlock1.vars[VAR_TRICK_HOUSE_ROOMS_COMPLETED - VARS_START] = cursorPos;
    CloseMenu();
    return TRUE;
}

static bool8 TrickRelated_TrickMaster_HandleInput(void)
{
    s8 input = Menu_ProcessInput();
    s8 cursorPos = Menu_GetCursorPos();

    if (input == MENU_NOTHING_CHOSEN)
    {
        return FALSE;
    }
    if (input == MENU_B_PRESSED)
    {
        return FALSE;
    }
    VarSet(VAR_TRICK_HOUSE_ENTRANCE_STATE, cursorPos);
    CloseMenu();
    return TRUE;
}

static bool8 PreviewGraphics_Show(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gMenuCallback = PreviewGraphics_WaitForFade;
    return FALSE;
}

static bool8 PreviewGraphics_WaitForFade(void)
{
    if (!UpdatePaletteFade())
    {
        CloseMenu();
        PrepareDebugOverlayBeforeShowingContestPainting(2);
        SetMainCallback2(CB2_ContestPainting);
        gMain.savedCallback = CB2_ReturnFromPaintingPreview;
        return TRUE;
    }
    return FALSE;
}

static bool8 DummyMenuAction(void)
{
    return FALSE;
}

static void PicTest_SelectPokemon(void)
{
    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (sPicTest_Species != SPECIES_BULBASAUR)
            sPicTest_Species--;
    }
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sPicTest_Species != SPECIES_CHIMECHO)
            sPicTest_Species++;
    }
    if (JOY_REPEAT(L_BUTTON))
    {
        if (sPicTest_Species >= SPECIES_BULBASAUR + 10)
            sPicTest_Species -= 10;
        else
            sPicTest_Species = SPECIES_BULBASAUR;
    }
    if (JOY_REPEAT(R_BUTTON))
    {
        if (sPicTest_Species <= SPECIES_CHIMECHO - 10)
            sPicTest_Species += 10;
        else
            sPicTest_Species = SPECIES_CHIMECHO;
    }
}

static void PicTest_SelectPersonality(void)
{
    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (sPicTest_Personality != 0)
            sPicTest_Personality--;
    }
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sPicTest_Personality != UINT32_MAX)
            sPicTest_Personality++;
    }
    if (JOY_REPEAT(L_BUTTON))
    {
        if (sPicTest_Personality >= 0x10)
            sPicTest_Personality -= 0x10;
        else
            sPicTest_Personality = 0;
    }
    if (JOY_REPEAT(R_BUTTON))
    {
        if (sPicTest_Personality <= UINT32_MAX - 0x10)
            sPicTest_Personality += 0x10;
        else
            sPicTest_Personality = UINT32_MAX;
    }
    if (JOY_NEW(L_BUTTON | R_BUTTON) == (L_BUTTON | R_BUTTON))
    {
        sPicTest_Personality = UINT32_MAX;
    }
}

static void ContestPicTest_SelectContestType(void)
{
    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (sPicTest_ContestType != CONTEST_CATEGORY_COOL + 1)
            sPicTest_ContestType--;
    }
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sPicTest_ContestType != CONTEST_CATEGORY_TOUGH + 1)
            sPicTest_ContestType++;
    }
    if (JOY_REPEAT(L_BUTTON))
        sPicTest_ContestType = CONTEST_CATEGORY_COOL + 1;
    if (JOY_REPEAT(R_BUTTON))
        sPicTest_ContestType = CONTEST_CATEGORY_TOUGH + 1;
}

static void MuseumArtPicTest_SelectTitleType(void)
{
    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (sPicTest_MuseumArtTitleType != 1)
            sPicTest_MuseumArtTitleType--;
    }
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sPicTest_MuseumArtTitleType != 15)
            sPicTest_MuseumArtTitleType++;
    }
    if (JOY_REPEAT(L_BUTTON))
    {
        if (sPicTest_MuseumArtTitleType >= 11)
            sPicTest_MuseumArtTitleType -= 10;
        else
            sPicTest_MuseumArtTitleType = 0; // Causes underflow when pressing left on the dpad shortly thereafter.
    }
    if (JOY_REPEAT(R_BUTTON))
    {
        if (sPicTest_MuseumArtTitleType <= 5)
            sPicTest_MuseumArtTitleType += 10;
        else
            sPicTest_MuseumArtTitleType = 15;
    }
}

static void PreviewPicTest_SelectType(void)
{
    if (JOY_REPEAT(DPAD_LEFT))
    {
        if (sPicTest_PreviewType != 1)
            sPicTest_PreviewType--;
    }
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (sPicTest_PreviewType != 15)
            sPicTest_PreviewType++;
    }
    if (JOY_REPEAT(L_BUTTON))
    {
        if (sPicTest_PreviewType >= 11)
            sPicTest_PreviewType -= 10;
        else
            sPicTest_PreviewType = 0; // Causes underflow when pressing left on the dpad shortly thereafter.
    }
    if (JOY_REPEAT(R_BUTTON))
    {
        if (sPicTest_PreviewType <= 5)
            sPicTest_PreviewType += 10;
        else
            sPicTest_PreviewType = 15;
    }
}

static void PicTest_Redraw(u8 picTestMode)
{
    u8 i;
    u16 value;

    switch (picTestMode)
    {
        case 0:
        case 1:
        case 2:
            for (i = 0; i < 8; i++)
            {
                value = (sPicTest_Personality >> (4 * (7 - i))) & 0xf;
                if (value < 10)
                    sPicTest_StringBuffer[i] = value + CHAR_0;
                else
                    sPicTest_StringBuffer[i] = value + CHAR_A - 10;
            }
            sPicTest_StringBuffer[8] = EOS;
            Menu_PrintText(sPicTest_StringBuffer, 12, 5);
            break;
    }
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
    {
        sPicTest_StringBuffer[i + 1] = CHAR_SPACE;
    }

    for (i = 0, value = sPicTest_Species; gSpeciesNames[value][i] != EOS && i < POKEMON_NAME_LENGTH; i++)
    {
        sPicTest_StringBuffer[i + 1] = gSpeciesNames[value][i];
    }

    sPicTest_StringBuffer[0] = CHAR_DBL_QUOTE_LEFT;
    sPicTest_StringBuffer[POKEMON_NAME_LENGTH + 1] = CHAR_DBL_QUOTE_RIGHT;
    sPicTest_StringBuffer[POKEMON_NAME_LENGTH + 2] = EOS;
    switch (picTestMode)
    {
        case 0:
        case 1:
        case 2:
            Menu_PrintText(sPicTest_StringBuffer, 8, 1);
            break;
        default:
            Menu_PrintText(sPicTest_StringBuffer, 12, 1);
            break;
    }
    sPicTest_StringBuffer[3] = EOS;
    sPicTest_StringBuffer[0] = sPicTest_Species / 100 + CHAR_0;
    sPicTest_StringBuffer[1] = (sPicTest_Species % 100) / 10 + CHAR_0;
    sPicTest_StringBuffer[2] = sPicTest_Species % 10 + CHAR_0;
    Menu_PrintText(sPicTest_StringBuffer, 12, 3);

    switch (picTestMode)
    {
        case 0:
            sPicTest_StringBuffer[0] = sPicTest_ContestType / 100 + CHAR_0;
            sPicTest_StringBuffer[1] = (sPicTest_ContestType % 100) / 10 + CHAR_0;
            sPicTest_StringBuffer[2] = sPicTest_ContestType % 10 + CHAR_0;
            Menu_PrintText(sPicTest_StringBuffer, 12, 7);
            break;
        case 1:
            sPicTest_StringBuffer[0] = sPicTest_MuseumArtTitleType / 100 + CHAR_0;
            sPicTest_StringBuffer[1] = (sPicTest_MuseumArtTitleType % 100) / 10 + CHAR_0;
            sPicTest_StringBuffer[2] = sPicTest_MuseumArtTitleType % 10 + CHAR_0;
            Menu_PrintText(sPicTest_StringBuffer, 12, 7);
            break;
        case 2:
            sPicTest_StringBuffer[0] = sPicTest_PreviewType / 100 + CHAR_0;
            sPicTest_StringBuffer[1] = (sPicTest_PreviewType % 100) / 10 + CHAR_0;
            sPicTest_StringBuffer[2] = sPicTest_PreviewType % 10 + CHAR_0;
            Menu_PrintText(sPicTest_StringBuffer, 12, 7);
            break;
    }
}

static void PrepareDebugOverlayBeforeShowingContestPainting(u8 picTestMode)
{
    struct ContestWinner *contestEntry = &gCurContestWinner;
    contestEntry->species = sPicTest_Species;
    contestEntry->trainerId = sPicTest_OTID;
    contestEntry->personality = sPicTest_Personality;
    switch (picTestMode)
    {
        case 0:
            gCurContestWinnerIsForArtist = FALSE;
            gCurContestWinnerSaveIdx = 0;
            contestEntry->contestCategory = sPicTest_ContestType - 1;
            StringCopy(contestEntry->trainerName, sDummyTrainerName);
            StringCopy(contestEntry->monName, sDummyNickname);
            break;
        case 1:
            gCurContestWinnerIsForArtist = FALSE;
            gCurContestWinnerSaveIdx = 8;
            contestEntry->contestCategory = sPicTest_MuseumArtTitleType - 1;
            StringCopy(contestEntry->monName, sDummyNickname);
            break;
        case 2:
            gCurContestWinnerIsForArtist = TRUE;
            gCurContestWinnerSaveIdx = 8;
            contestEntry->contestCategory = sPicTest_PreviewType - 1;
            break;
        case 3:
            gCurContestWinnerIsForArtist = FALSE;
            gCurContestWinnerSaveIdx = 8;
            contestEntry->contestCategory = 0;
            StringCopy(contestEntry->monName, sDummyNickname);
            break;
        case 4:
            gCurContestWinnerIsForArtist = FALSE;
            gCurContestWinnerSaveIdx = 8;
            contestEntry->contestCategory = 3;
            StringCopy(contestEntry->monName, sDummyNickname);
            break;
        case 5:
            gCurContestWinnerIsForArtist = FALSE;
            gCurContestWinnerSaveIdx = 8;
            contestEntry->contestCategory = 9;
            StringCopy(contestEntry->monName, sDummyNickname);
            break;
    }
}

static void PrintBool(u8 left, u8 top, bool8 value)
{
    if (value == FALSE)
        sPicTest_StringBuffer[0] = CHAR_0;
    else
        sPicTest_StringBuffer[0] = CHAR_0 + 1;
    sPicTest_StringBuffer[1] = EOS;
    Menu_PrintText(sPicTest_StringBuffer, left, top);
}

static void PrintUnsignedShort(u8 left, u8 top, u16 value)
{
    sPicTest_StringBuffer[0] = value / 10000 + CHAR_0;
    sPicTest_StringBuffer[1] = (value % 10000) / 1000 + CHAR_0;
    sPicTest_StringBuffer[2] = (value % 1000) / 100 + CHAR_0;
    sPicTest_StringBuffer[3] = (value % 100) / 10 + CHAR_0;
    sPicTest_StringBuffer[4] = value % 10 + CHAR_0;
    sPicTest_StringBuffer[5] = EOS;
    Menu_PrintText(sPicTest_StringBuffer, left, top);
}

void CB2_DebugMenuTest2NoOp(void)
{
// This function likely serves as the entry point into this file.
}

#endif // DEBUG
