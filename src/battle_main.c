#include "global.h"
#include "constants/rgb.h"
#include "constants/abilities.h"
#include "constants/battle_move_effects.h"
#include "constants/hold_effects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "agb_flash.h"
#include "gba/flash_internal.h"
#include "battle.h"
#include "battle_gfx_sfx_util.h"
#include "battle_main.h"
#include "battle_script_commands.h"
#include "battle_scripts.h"
#include "battle_ai_script_commands.h"
#include "battle_ai_switch_items.h"
#include "battle_controllers.h"
#include "battle_interface.h"
#include "battle_message.h"
#include "battle_setup.h"
#include "battle_util.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "graphics.h"
#include "item.h"
#include "item_menu.h"
#include "link.h"
#include "main.h"
#include "m4a.h"
#include "international_string_util.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokeball.h"
#include "pokeblock.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "roamer.h"
#include "battle_anim.h"
#include "safari_zone.h"
#include "save.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "tv.h"
#include "scanline_effect.h"
#include "util.h"
#include "ewram.h"
#include "constants/battle_string_ids.h"
#include "constants/trainers.h"

static void CB2_InitBattleInternal(void);
void CB2_PreInitMultiBattle(void);
static void CB2_HandleStartMultiBattle(void);
static void CB2_HandleStartBattle(void);
static u8 CreateNPCTrainerParty(struct Pokemon *party, u16 trainerNum);
static void BattleMainCB1(void);
void CB2_EndLinkBattle(void);
void EndLinkBattleInSteps(void);
static void SpriteCB_DebugBattleTransition(struct Sprite *sprite);
void SpriteCB_DebugBattleTransition_Main(struct Sprite *sprite);
void SpriteCB_MoveWildMonToRight(struct Sprite *sprite);
void SpriteCB_WildMonShowHealthbox(struct Sprite *sprite);
void SpriteCB_Flicker(struct Sprite *sprite);
void SpriteCB_AnimFaintOpponent(struct Sprite *sprite);
static void SpriteCB_BlinkVisible(struct Sprite *sprite);
static void SpriteCB_Idle(struct Sprite *sprite);
static void SpriteCB_BattleSpriteSlideLeft(struct Sprite *sprite);
static void TurnValuesCleanUp(bool8 partialCleanup);
void SpriteCB_BounceEffect(struct Sprite *sprite);
static void BattleStartClearSetData(void);
static void BattleIntroGetMonsData(void);
static void BattleIntroPrepareBackgroundSlide(void);
void BattleIntroDrawTrainersOrMonsSprites(void);
void BattleIntroDrawPartySummaryScreens(void);
void BattleIntroPrintTrainerWantsToBattle(void);
void BattleIntroPrintWildMonAttacked(void);
void BattleIntroPrintOpponentSendsOut(void);
static void BattleIntroPrintPlayerSendsOut(void);
void BattleIntroOpponentSendsOutMonAnimation(void);
void BattleIntroRecordMonsToDex(void);
void BattleIntroPlayerSendsOutMonAnimation(void);
void TryDoEventsBeforeFirstTurn(void);
void HandleTurnActionSelectionState(void);
static void RunTurnActionsFunctions(void);
void SetActionsAndBattlersTurnOrder(void);
static void CheckFocusPunch_ClearVarsBeforeTurnStarts(void);
static void FreeResetData_ReturnToOvOrDoEvolutions(void);
static void ReturnFromBattleToOverworld(void);
static void TryEvolvePokemon(void);
static void WaitForEvoSceneToFinish(void);

struct UnknownStruct7
{
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
};

struct UnknownStruct8
{
    u8 unk0[7];
    u8 unk7;
    u8 unk8[18];
    u8 unk1A;
};

#if DEBUG
extern void HandleInputChooseAction(void);
#endif

extern const u8 gText_DebugFlyingMonHeight[];
extern const struct MonCoords gCastformFrontSpriteCoords[];
extern const u8 gText_DebugFlyingMonLoadConfirm[];
extern const u8 gText_DebugFlyingMonSaveConfirm[];
extern u8 sUnusedBattlersArray[];
//extern u8 gDisableStructs[][0x1C];
extern u8 gBattleCommunicationTail[]; // gBattleCommunication[1] through [7]
extern const u8 *const gBattleScriptsForMoveEffects[];
extern const u8 *const gBattlescriptsForBallThrow[];
extern const u8 *const gBattlescriptsForRunningByItem[];
extern const u8 *const gBattlescriptsForUsingItem[];
extern const u8 *const gBattlescriptsForSafariActions[];

COMMON_DATA MainCallback gPreBattleCallback1 = NULL;
COMMON_DATA void (*gBattleMainFunc)(void) = NULL;
COMMON_DATA struct BattleResults gBattleResults = {0};
COMMON_DATA u8 gLeveledUpInBattle = 0;
COMMON_DATA void (*gBattlerControllerFuncs[MAX_BATTLERS_COUNT])(void) = {0};
COMMON_DATA u8 gHealthboxSpriteIds[MAX_BATTLERS_COUNT] = {0};
COMMON_DATA u8 gMultiUsePlayerCursor = 0;
COMMON_DATA u8 gNumberOfMovesToChoose = 0;
COMMON_DATA u8 gBattleControllerData[MAX_BATTLERS_COUNT] = {0}; // Used by the battle controllers to store misc sprite/task IDs for each battler

u16 gBattle_BG0_X;
u16 gBattle_BG0_Y;
u16 gBattle_BG1_X;
u16 gBattle_BG1_Y;
u16 gBattle_BG2_X;
u16 gBattle_BG2_Y;
u16 gBattle_BG3_X;
u16 gBattle_BG3_Y;
u16 gBattle_WIN0H;
u16 gBattle_WIN0V;
u16 gBattle_WIN1H;
u16 gBattle_WIN1V;

u8 gBattleTextBuff1[TEXT_BUFF_ARRAY_COUNT];
u8 gBattleTextBuff2[TEXT_BUFF_ARRAY_COUNT];
u8 gBattleTextBuff3[TEXT_BUFF_ARRAY_COUNT];

u8 gBattleEnvironment;

u32 gUnknown_03004284;
struct Window gSharedTextWindow;
struct Window gBattleWindowBg1;
struct Window gBattleWindowBg2;

static const struct ScanlineEffectParams sIntroScanlineParams16Bit =
{
    &REG_BG3HOFS, SCANLINE_EFFECT_DMACNT_16BIT, 1
};

const struct LinkResultWindow gLinkResultWindows[] =
{
    {&gBattleWindowBg1, 0x20, 19, 16, (u8 *)(BG_VRAM + 0xE104)},
    {&gBattleWindowBg2, 0x40, 19, 16, (u8 *)(BG_VRAM + 0xF104)},
    {&gBattleWindowBg1, 0x60, 19, 48, (u8 *)(BG_VRAM + 0xE204)},
    {&gBattleWindowBg2, 0x80, 19, 48, (u8 *)(BG_VRAM + 0xF204)},
    {&gBattleWindowBg1, 0x20, 19, 24, (u8 *)(BG_VRAM + 0xE1C4)},
    {&gBattleWindowBg2, 0x40, 19, 24, (u8 *)(BG_VRAM + 0xF1C4)},
};

static const u8 sText_ShedinjaJpnName[] = _("ヌケニン"); // Nukenin

const struct SpriteTemplate gDebugBattleTransitionSprite =
{
    .tileTag = 0,
    .paletteTag = 0,
    .oam = &gDummyOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_DebugBattleTransition,
};

#if DEBUG
const u8 UnkDebug0[108] = {0};

// Title battle menu window positions
// Field offset, left, top, maximum, initial value
static const u16 sDebugBattlePartyFieldData[][5] =
{
    {2, 1, 2, NUM_SPECIES - 1, SPECIES_BULBASAUR},
    {18, 10, 2, MAX_LEVEL, MIN_LEVEL},
    {24, 14, 2, ITEMS_COUNT - 1, ITEM_NONE},
    {46, 26, 2, 5, 0},
    {48, 28, 2, 2, 0},
    {52, 1, 4, NUM_SPECIES - 1, SPECIES_NONE},
    {68, 10, 4, MAX_LEVEL, MIN_LEVEL},
    {74, 14, 4, ITEMS_COUNT - 1, ITEM_NONE},
    {96, 26, 4, 5, 0},
    {98, 28, 4, 2, 0},
    {102, 1, 6, NUM_SPECIES - 1, SPECIES_NONE},
    {118, 10, 6, MAX_LEVEL, MIN_LEVEL},
    {124, 14, 6, ITEMS_COUNT - 1, ITEM_NONE},
    {146, 26, 6, 5, 0},
    {148, 28, 6, 2, 0},
    {152, 1, 8, NUM_SPECIES - 1, SPECIES_NONE},
    {168, 10, 8, MAX_LEVEL, MIN_LEVEL},
    {174, 14, 8, ITEMS_COUNT - 1, ITEM_NONE},
    {196, 26, 8, 5, 0},
    {198, 28, 8, 2, 0},
    {202, 1, 10, NUM_SPECIES - 1, SPECIES_NONE},
    {218, 10, 10, MAX_LEVEL, MIN_LEVEL},
    {224, 14, 10, ITEMS_COUNT - 1, ITEM_NONE},
    {246, 26, 10, 5, 0},
    {248, 28, 10, 2, 0},
    {252, 1, 12, NUM_SPECIES - 1, SPECIES_NONE},
    {268, 10, 12, MAX_LEVEL, MIN_LEVEL},
    {274, 14, 12, ITEMS_COUNT - 1, ITEM_NONE},
    {296, 26, 12, 5, 0},
    {298, 28, 12, 2, 0},
    {302, 6, 18, 9, 1},
    {308, 26, 18, 9, 1},
};

static const u16 sDebugBattleMoveFieldData[MAX_MON_MOVES][5] =
{
    {310, 1, 14, MOVES_COUNT - 1, MOVE_POUND},
    {330, 12, 14, MOVES_COUNT - 1, MOVE_NONE},
    {350, 1, 16, MOVES_COUNT - 1, MOVE_NONE},
    {370, 12, 16, MOVES_COUNT - 1, MOVE_NONE},
};

static const u16 sDebugBattleAbilityFieldData[] =
{
    390, 23, 14,
    404, 23, 16,
};

static const u16 sDebugBattleTypeFlags[] =
{
    0,
    BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE,
    BATTLE_TYPE_TRAINER,
    BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE,
    BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK,
    BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_DOUBLE,
    BATTLE_TYPE_LINK_DOUBLE,
    BATTLE_TYPE_WALLY_TUTORIAL,
    BATTLE_TYPE_SAFARI,
    0,
};

static const struct Pokeblock sDebugBattlePokeblocks[] =
{
    {PBLOCK_CLR_RED, 20, 0, 0, 0, 0, 20},
    {PBLOCK_CLR_BLUE, 0, 20, 0, 0, 0, 20},
    {PBLOCK_CLR_PINK, 0, 0, 20, 0, 0, 20},
    {PBLOCK_CLR_GREEN, 0, 0, 0, 20, 0, 20},
    {PBLOCK_CLR_YELLOW, 0, 0, 0, 0, 20, 20},
    {PBLOCK_CLR_PURPLE, 20, 0, 20, 0, 0, 20},
    {PBLOCK_CLR_INDIGO, 0, 20, 0, 20, 0, 20},
    {PBLOCK_CLR_BROWN, 0, 0, 20, 0, 20, 20},
    {PBLOCK_CLR_LITE_BLUE, 20, 0, 0, 20, 0, 20},
    {PBLOCK_CLR_OLIVE, 0, 20, 0, 0, 20, 20},
    {PBLOCK_CLR_GRAY, 0, 2, 0, 2, 2, 0},
    {PBLOCK_CLR_BLACK, 3, 3, 3, 3, 3, 0},
    {PBLOCK_CLR_WHITE, 1, 1, 1, 1, 1, 1},
    {PBLOCK_CLR_GOLD, 20, 0, 0, 0, 0, 20},
    {PBLOCK_CLR_NONE, 0, 0, 0, 0, 0, 0},
};

#endif

void CB2_InitBattle(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        HandleLinkBattleSetup();
        SetMainCallback2(CB2_PreInitMultiBattle);
        gBattleCommunication[MULTIUSE_STATE] = 0;
    }
    else
    {
        CB2_InitBattleInternal();
    }
}

static void CB2_InitBattleInternal(void)
{
    s32 i;

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);

    CpuFill32(0, (void *)VRAM, VRAM_SIZE);

    REG_MOSAIC = 0;
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(80, 81);
    REG_WININ = 0;
    REG_WINOUT = 0;
    gBattle_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    gBattle_WIN0V = WIN_RANGE(80, 81);
    ScanlineEffect_Clear();

    for (i = 0; i < 80; i++)
    {
        gScanlineEffectRegBuffers[0][i] = WIN_RANGE(0, DISPLAY_WIDTH);
        gScanlineEffectRegBuffers[1][i] = WIN_RANGE(0, DISPLAY_WIDTH);
    }
    for (; i < DISPLAY_HEIGHT; i++)
    {
        gScanlineEffectRegBuffers[0][i] = WIN_RANGE(255, 16);
        gScanlineEffectRegBuffers[1][i] = WIN_RANGE(255, 16);
    }
    ScanlineEffect_SetParams(sIntroScanlineParams16Bit);
    Text_LoadWindowTemplate(&gBattleAndEvolutionWindowTemplate);
    ResetPaletteFade();
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;

#if DEBUG
    if (!(gDebugBattleFlags & BATTLE_DEBUG_USE_EDITOR_SETUP))
        gBattleEnvironment = BattleSetup_GetEnvironmentId();
#else
    gBattleEnvironment = BattleSetup_GetEnvironmentId();
#endif

    Text_InitWindowWithTemplate(&gSharedTextWindow, &gBattleAndEvolutionWindowTemplate);
    Text_InitWindowWithTemplate(&gBattleWindowBg1, &gBattleWindowTemplateBg1);
    Text_InitWindowWithTemplate(&gBattleWindowBg2, &gBattleWindowTemplateBg2);
    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    ResetTasks();
    DrawBattleEntryBackground();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = MAX_BATTLERS_COUNT;
    SetVBlankCallback(VBlankCB_Battle);
    SetUpBattleVarsAndBirchPoochyena();
    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
        SetMainCallback2(CB2_HandleStartMultiBattle);
    else
        SetMainCallback2(CB2_HandleStartBattle);
    if (!(gBattleTypeFlags & BATTLE_TYPE_LINK)
#if DEBUG
     && !(gDebugBattleFlags & BATTLE_DEBUG_USE_EDITOR_SETUP)
#endif
       )
    {
        CreateNPCTrainerParty(gEnemyParty, gTrainerBattleOpponent_A);
        SetWildMonHeldItem();
    }
    gMain.inBattle = TRUE;
    for (i = 0; i < PARTY_SIZE; i++)
        AdjustFriendship(&gPlayerParty[i], FRIENDSHIP_EVENT_LEAGUE_BATTLE);
    gBattleCommunication[MULTIUSE_STATE] = 0;
}

#define BUFFER_PARTY_VS_SCREEN_STATUS(party, flags, i)                      \
    for ((i) = 0; (i) < PARTY_SIZE; (i)++)                                  \
    {                                                                       \
        u16 species = GetMonData(&(party)[(i)], MON_DATA_SPECIES_OR_EGG);   \
        u16 hp = GetMonData(&(party)[(i)], MON_DATA_HP);                    \
        u32 status = GetMonData(&(party)[(i)], MON_DATA_STATUS);            \
                                                                            \
        if (species == SPECIES_NONE)                                        \
            continue;                                                       \
                                                                            \
        /* Is healthy mon? */                                               \
        if (species != SPECIES_EGG && hp != 0 && status == 0)               \
            (flags) |= 1 << (i) * 2;                                        \
                                                                            \
        if (species == SPECIES_NONE) /* Redundant */                        \
            continue;                                                       \
                                                                            \
        /* Is Egg or statused? */                                           \
        if (hp != 0 && (species == SPECIES_EGG || status != 0))             \
            (flags) |= 2 << (i) * 2;                                        \
                                                                            \
        if (species == SPECIES_NONE) /* Redundant */                        \
            continue;                                                       \
                                                                            \
        /* Is fainted? */                                                   \
        if (species != SPECIES_EGG && hp == 0)                              \
            (flags) |= 3 << (i) * 2;                                        \
    }

static void BufferPartyVsScreenHealth_AtStart(void)
{
    u16 flags = 0;
    s32 i;

    BUFFER_PARTY_VS_SCREEN_STATUS(gPlayerParty, flags, i);
    eMultiTxBuffer.linkBattlerHeader.vsScreenHealthFlagsLo = flags;
    eMultiTxBuffer.linkBattlerHeader.vsScreenHealthFlagsHi = flags >> 8;
}

static void SetPlayerBerryDataInBattleStruct(void)
{
    s32 i;
    struct BattleEnigmaBerry * battleBerry = &eMultiTxBuffer.linkBattlerHeader.battleEnigmaBerry;

    for (i = 0; i < BERRY_NAME_LENGTH + 1; i++)
        battleBerry->name[i] = gSaveBlock1.enigmaBerry.berry.name[i];
    for (i = 0; i < BERRY_ITEM_EFFECT_COUNT; i++)
        battleBerry->itemEffect[i] = gSaveBlock1.enigmaBerry.itemEffect[i];
    battleBerry->holdEffect = gSaveBlock1.enigmaBerry.holdEffect;
    battleBerry->holdEffectParam = gSaveBlock1.enigmaBerry.holdEffectParam;
}

static void SetAllPlayersBerryData(void)
{
    s32 i;
    s32 j;

    if (!(gBattleTypeFlags & BATTLE_TYPE_LINK))
    {
        for (i = 0; i < BERRY_NAME_LENGTH + 1; i++)
        {
            gEnigmaBerries[0].name[i] = gSaveBlock1.enigmaBerry.berry.name[i];
            gEnigmaBerries[2].name[i] = gSaveBlock1.enigmaBerry.berry.name[i];
        }
        for (i = 0; i < BERRY_ITEM_EFFECT_COUNT; i++)
        {
            gEnigmaBerries[0].itemEffect[i] = gSaveBlock1.enigmaBerry.itemEffect[i];
            gEnigmaBerries[2].itemEffect[i] = gSaveBlock1.enigmaBerry.itemEffect[i];
        }
        gEnigmaBerries[0].holdEffect = gSaveBlock1.enigmaBerry.holdEffect;
        gEnigmaBerries[2].holdEffect = gSaveBlock1.enigmaBerry.holdEffect;
        gEnigmaBerries[0].holdEffectParam = gSaveBlock1.enigmaBerry.holdEffectParam;
        gEnigmaBerries[2].holdEffectParam = gSaveBlock1.enigmaBerry.holdEffectParam;
    }
    else
    {
        s32 numPlayers;
        struct BattleEnigmaBerry *src;
        u8 battler;

        if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
            numPlayers = MAX_LINK_PLAYERS;
        else
            numPlayers = 2;
        for (i = 0; i < numPlayers; i++)
        {
            src = (struct BattleEnigmaBerry *)(gBlockRecvBuffer[i] + 2);
            battler = gLinkPlayers[i].id;

            for (j = 0; j < BERRY_NAME_LENGTH + 1; j++)
                gEnigmaBerries[battler].name[j] = src->name[j];
            for (j = 0; j < BERRY_ITEM_EFFECT_COUNT; j++)
                gEnigmaBerries[battler].itemEffect[j] = src->itemEffect[j];
            gEnigmaBerries[battler].holdEffect = src->holdEffect;
            gEnigmaBerries[battler].holdEffectParam = src->holdEffectParam;
        }
    }
}

static void TryCorrectShedinjaLanguage(struct Pokemon *mon)
{
    u8 nickname[POKEMON_NAME_LENGTH + 1];
    u8 language = 1;

    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_SHEDINJA
     && GetMonData(mon, MON_DATA_LANGUAGE) != language)
    {
        GetMonData(mon, MON_DATA_NICKNAME, nickname);
        if (StringCompareWithoutExtCtrlCodes(nickname, sText_ShedinjaJpnName) == 0)
            SetMonData(mon, MON_DATA_LANGUAGE, &language);
    }
}

static void CB2_HandleStartBattle(void)
{
    u8 playerMultiplayerId;
    u8 enemyMultiplayerId;
    s32 id;

    RunTasks();
    AnimateSprites();
    BuildOamBuffer();

    playerMultiplayerId = GetMultiplayerId();
    gBattleStruct->multiplayerId = playerMultiplayerId;
    enemyMultiplayerId = playerMultiplayerId ^ 1;

    switch (gBattleCommunication[MULTIUSE_STATE])
    {
    case 0:
        if (gBattleTypeFlags & BATTLE_TYPE_LINK)
        {
            if (gReceivedRemoteLinkPlayers != 0 && IsLinkTaskFinished())
            {
                eMultiTxBuffer.linkBattlerHeader.versionSignatureLo = 1;
                eMultiTxBuffer.linkBattlerHeader.versionSignatureHi = 1;
                BufferPartyVsScreenHealth_AtStart();
                SetPlayerBerryDataInBattleStruct();
#if DEBUG
                if (gDebugBattleFlags & BATTLE_DEBUG_USE_EDITOR_SETUP)
                {
                    for (id = 0; id < 2; id++)  // Why < 2 here?
                    {
                        gLinkPlayers[id].id = id;
                        gLinkPlayers[id].linkType = LINKTYPE_BATTLE;
                    }
                }
#endif
                SendBlock(BitmaskAllOtherLinkPlayers(), &eMultiTxBuffer.linkBattlerHeader, sizeof(eMultiTxBuffer.linkBattlerHeader));
                gBattleCommunication[MULTIUSE_STATE] = 1;
            }
        }
        else
        {
            gBattleTypeFlags |= BATTLE_TYPE_IS_MASTER;
            gBattleCommunication[MULTIUSE_STATE] = 8;
            SetAllPlayersBerryData();
        }
        break;
    case 1:
        if ((GetBlockReceivedStatus() & 3) == 3)
        {
            u8 taskId;

            ResetBlockReceivedFlags();
            id = 0;
            if (gBlockRecvBuffer[0][0] == 0x100)
            {
                if (playerMultiplayerId == 0)
                    gBattleTypeFlags |= BATTLE_TYPE_TRAINER | BATTLE_TYPE_IS_MASTER;
                else
                    gBattleTypeFlags |= BATTLE_TYPE_TRAINER;
                id++;
            }
            if (id == 0)
            {
                if (gBlockRecvBuffer[0][0] == gBlockRecvBuffer[1][0])
                {
                    if (playerMultiplayerId == 0)
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER | BATTLE_TYPE_IS_MASTER;
                    else
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER;
                    id++;
                }
                if (id == 0)
                {
                    while (id < 2)
                    {
                        if (gBlockRecvBuffer[id][0] > 0x0101 && id != playerMultiplayerId)
                            break;
                        id++;
                    }
                    if (id == 2)
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER | BATTLE_TYPE_IS_MASTER;
                    else
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER;
                }
            }
            SetAllPlayersBerryData();
            taskId = CreateTask(InitLinkBattleVsScreen, 0);
            gTasks[taskId].data[1] = 0x10E;
            gTasks[taskId].data[2] = 0x5A;
            gTasks[taskId].data[5] = 0;
            gTasks[taskId].data[3] = eMultiTxBuffer.linkBattlerHeader.vsScreenHealthFlagsLo | (eMultiTxBuffer.linkBattlerHeader.vsScreenHealthFlagsHi << 8);
            gTasks[taskId].data[4] = gBlockRecvBuffer[enemyMultiplayerId][1];
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 2:
        if (IsLinkTaskFinished())
        {
            SendBlock(BitmaskAllOtherLinkPlayers(), gPlayerParty, sizeof(*gPlayerParty) * 2);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 3:
        if ((GetBlockReceivedStatus() & 3) == 3)
        {
            ResetBlockReceivedFlags();
            memcpy(gEnemyParty, gBlockRecvBuffer[enemyMultiplayerId], sizeof(*gEnemyParty) * 2);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 4:
        if (IsLinkTaskFinished())
        {
            SendBlock(BitmaskAllOtherLinkPlayers(), gPlayerParty + 2, sizeof(*gPlayerParty) * 2);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 5:
        if ((GetBlockReceivedStatus() & 3) == 3)
        {
            ResetBlockReceivedFlags();
            memcpy(gEnemyParty + 2, gBlockRecvBuffer[enemyMultiplayerId], sizeof(*gEnemyParty) * 2);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 6:
        if (IsLinkTaskFinished())
        {
            SendBlock(BitmaskAllOtherLinkPlayers(), gPlayerParty + 4, sizeof(*gPlayerParty) * 2);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 7:
        if ((GetBlockReceivedStatus() & 3) == 3)
        {
            ResetBlockReceivedFlags();
            memcpy(gEnemyParty + 4, gBlockRecvBuffer[enemyMultiplayerId], sizeof(*gEnemyParty) * 2);
            TryCorrectShedinjaLanguage(&gEnemyParty[0]);
            TryCorrectShedinjaLanguage(&gEnemyParty[1]);
            TryCorrectShedinjaLanguage(&gEnemyParty[2]);
            TryCorrectShedinjaLanguage(&gEnemyParty[3]);
            TryCorrectShedinjaLanguage(&gEnemyParty[4]);
            TryCorrectShedinjaLanguage(&gEnemyParty[5]);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 8:
        InitBattleControllers();
        gBattleCommunication[MULTIUSE_STATE]++;
        gBattleCommunication[SPRITES_INIT_STATE1] = 0;
        gBattleCommunication[SPRITES_INIT_STATE2] = 0;
        break;
    case 9:
        if (BattleInitAllSprites(gBattleCommunicationTail, gBattleCommunicationTail + 1) != 0)
        {
            gPreBattleCallback1 = gMain.callback1;
            gMain.callback1 = BattleMainCB1;
            SetMainCallback2(BattleMainCB2);
            if (gBattleTypeFlags & BATTLE_TYPE_LINK)
            {
                gTrainerBattleOpponent_A = TRAINER_LINK_OPPONENT;
                gBattleTypeFlags |= BATTLE_TYPE_LINK_IN_BATTLE;
            }
        }
        break;
    }
}

void PrepareOwnMultiPartnerBuffer(void)
{
    s32 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        u8 *nickname = gMultiPartnerParty[i].nickname;

        gMultiPartnerParty[i].species     = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        gMultiPartnerParty[i].heldItem    = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
        GetMonData(&gPlayerParty[i], MON_DATA_NICKNAME, nickname);
        gMultiPartnerParty[i].level       = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
        gMultiPartnerParty[i].hp          = GetMonData(&gPlayerParty[i], MON_DATA_HP);
        gMultiPartnerParty[i].maxhp       = GetMonData(&gPlayerParty[i], MON_DATA_MAX_HP);
        gMultiPartnerParty[i].status      = GetMonData(&gPlayerParty[i], MON_DATA_STATUS);
        gMultiPartnerParty[i].personality = GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY);
        gMultiPartnerParty[i].gender      = GetMonGender(&gPlayerParty[i]);
        StripExtCtrlCodes(nickname);
        gMultiPartnerParty[i].language    = GetMonData(&gPlayerParty[i], MON_DATA_LANGUAGE);
        if (gMultiPartnerParty[i].language != LANGUAGE_JAPANESE)
            PadNameString(nickname, 0);
    }
    memcpy(eMultiTxBuffer.multiBattleMons, gMultiPartnerParty, MULTI_PARTY_SIZE * sizeof(struct MultiPartnerMenuPokemon));
}

void CB2_PreInitMultiBattle(void)
{
    u8 playerMultiplayerId;
    MainCallback *pSavedCallback;
    u16 *savedBattleTypeFlags;
    s32 i;

    playerMultiplayerId = GetMultiplayerId();
    gBattleStruct->multiplayerId = playerMultiplayerId;
    // Seriously, Game Freak?
    pSavedCallback = &gBattleStruct->savedCallback;
    savedBattleTypeFlags = &gBattleStruct->savedBattleTypeFlags;
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();

    switch (gBattleCommunication[MULTIUSE_STATE])
    {
    case 0:
        if (gReceivedRemoteLinkPlayers != 0)
        {
#if DEBUG
            if (gDebugBattleFlags & BATTLE_DEBUG_USE_EDITOR_SETUP)
            {
                for (i = 0; i < MAX_LINK_PLAYERS; i++)
                {
                    gLinkPlayers[i].id = i;
                    gLinkPlayers[i].linkType = LINKTYPE_BATTLE;
                }
            }
#endif
            if (IsLinkTaskFinished())
            {
                PrepareOwnMultiPartnerBuffer();
                SendBlock(BitmaskAllOtherLinkPlayers(), eMultiTxBuffer.multiBattleMons, MULTI_PARTY_SIZE * sizeof(struct MultiPartnerMenuPokemon));
                gBattleCommunication[MULTIUSE_STATE]++;
            }
        }
        break;
    case 1:
        if ((GetBlockReceivedStatus() & 0xF) == 0xF)
        {
            //s32 i;
            // Get your multi battle partner's party
            ResetBlockReceivedFlags();
            for (i = 0; i < MAX_LINK_PLAYERS; i++)
            {
                if (i != playerMultiplayerId)
                {
                    if ((!(gLinkPlayers[i].id & 1) && !(gLinkPlayers[playerMultiplayerId].id & 1))
                     || ((gLinkPlayers[i].id & 1) && (gLinkPlayers[playerMultiplayerId].id & 1)))
                        memcpy(gMultiPartnerParty, gBlockRecvBuffer[i], MULTI_PARTY_SIZE * sizeof(struct MultiPartnerMenuPokemon));
                }
            }
            gBattleCommunication[MULTIUSE_STATE]++;
            *pSavedCallback = gMain.savedCallback;
            *savedBattleTypeFlags = gBattleTypeFlags;
            gMain.savedCallback = CB2_PreInitMultiBattle;
            OpenPartyMenu(PARTY_MENU_TYPE_MULTI_SHOWCASE, 0);
        }
        break;
    case 2:
        if (!gPaletteFade.active)
        {
            gBattleCommunication[MULTIUSE_STATE] = 3;
            SetCloseLinkCallback();
        }
        break;
    case 3:
        if (gReceivedRemoteLinkPlayers == 0)
        {
            gBattleTypeFlags = *savedBattleTypeFlags;
            gMain.savedCallback = *pSavedCallback;
            SetMainCallback2(CB2_InitBattleInternal);
        }
        break;
    }
}

static void CB2_HandleStartMultiBattle(void)
{
    u8 playerMultiplayerId;
    s32 id;

    playerMultiplayerId = GetMultiplayerId();
    gBattleStruct->multiplayerId = playerMultiplayerId;
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    switch (gBattleCommunication[MULTIUSE_STATE])
    {
    case 0:
        if (gReceivedRemoteLinkPlayers != 0)
        {
#if DEBUG
            if (gDebugBattleFlags & BATTLE_DEBUG_USE_EDITOR_SETUP)
            {
                for (id = 0; id < MAX_LINK_PLAYERS; id++)
                {
                    gLinkPlayers[id].id = id;
                    gLinkPlayers[id].linkType = LINKTYPE_BATTLE;
                }
            }
#endif
            if (IsLinkTaskFinished())
            {
                *(&eMultiTxBuffer.linkBattlerHeader.versionSignatureLo) = 1;
                *(&eMultiTxBuffer.linkBattlerHeader.versionSignatureHi) = 1;
                BufferPartyVsScreenHealth_AtStart();
                SetPlayerBerryDataInBattleStruct();
                SendBlock(BitmaskAllOtherLinkPlayers(), &eMultiTxBuffer.linkBattlerHeader, sizeof(eMultiTxBuffer.linkBattlerHeader));
                gBattleCommunication[MULTIUSE_STATE]++;
            }
        }
        break;
    case 1:
        if ((GetBlockReceivedStatus() & 0xF) == 0xF)
        {
            u8 taskId;

            ResetBlockReceivedFlags();
            // LinkBattleComputeBattleTypeFlags
            id = 0;
            if (gBlockRecvBuffer[0][0] == 0x100)
            {
                if (playerMultiplayerId == 0)
                    gBattleTypeFlags |= BATTLE_TYPE_TRAINER | BATTLE_TYPE_IS_MASTER;
                else
                    gBattleTypeFlags |= BATTLE_TYPE_TRAINER;
                id++;
            }
            if (id == 0)
            {
                s32 i;

                for (i = 0; i < MAX_LINK_PLAYERS; i++)
                {
                    if (gBlockRecvBuffer[0][0] != gBlockRecvBuffer[i][0])
                        break;
                }
                if (i == MAX_LINK_PLAYERS)
                {
                    if (playerMultiplayerId == 0)
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER | BATTLE_TYPE_IS_MASTER;
                    else
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER;
                    id++;
                }
                if (id == 0)
                {
                    while (id < MAX_LINK_PLAYERS)
                    {
                        if (gBlockRecvBuffer[id][0] == 0x0101 && id != playerMultiplayerId)
                            if (id < playerMultiplayerId)
                                break;
                        if (gBlockRecvBuffer[id][0] > 0x0101 && id != playerMultiplayerId)
                            break;
                        id++;
                    }
                    if (id == MAX_LINK_PLAYERS)
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER | BATTLE_TYPE_IS_MASTER;
                    else
                        gBattleTypeFlags |= BATTLE_TYPE_TRAINER;
                }
            }
            SetAllPlayersBerryData();
            memcpy(eMultiBattleSetupPartySendBuffer, gPlayerParty, sizeof(struct Pokemon) * MULTI_PARTY_SIZE);
            taskId = CreateTask(InitLinkBattleVsScreen, 0);
            gTasks[taskId].data[1] = 270;
            gTasks[taskId].data[2] = 90;
            gTasks[taskId].data[5] = 0;
            gTasks[taskId].data[3] = 0;
            gTasks[taskId].data[4] = 0;
            for (id = 0; id < MAX_LINK_PLAYERS; id++)
            {
                switch (gLinkPlayers[id].id)
                {
                case 0:
                    gTasks[taskId].data[3] |= gBlockRecvBuffer[id][1] & 0x3F;
                    break;
                case 1:
                    gTasks[taskId].data[4] |= gBlockRecvBuffer[id][1] & 0x3F;
                    break;
                case 2:
                    gTasks[taskId].data[3] |= (gBlockRecvBuffer[id][1] & 0x3F) << 6;
                    break;
                case 3:
                    gTasks[taskId].data[4] |= (gBlockRecvBuffer[id][1] & 0x3F) << 6;
                    break;
                }
            }
            ZeroPlayerPartyMons();
            ZeroEnemyPartyMons();
            gBattleCommunication[MULTIUSE_STATE]++;
            // fallthrough
    case 2:
            if (IsLinkTaskFinished())
            {
                SendBlock(BitmaskAllOtherLinkPlayers(), eMultiBattleSetupPartySendBuffer, sizeof(struct Pokemon) * 2);
                gBattleCommunication[MULTIUSE_STATE]++;
            }
	}
        break;
    case 3:
        if ((GetBlockReceivedStatus() & 0xF) == 0xF)
        {
            ResetBlockReceivedFlags();
            for (id = 0; id < MAX_LINK_PLAYERS; id++)
            {
                if (id == playerMultiplayerId)
                {
                    switch (gLinkPlayers[id].id)
                    {
                    case 0:
                    case 3:
                        memcpy(gPlayerParty, gBlockRecvBuffer[id], sizeof(struct Pokemon) * 2);
                        break;
                    case 1:
                    case 2:
                        memcpy(gPlayerParty + MULTI_PARTY_SIZE, gBlockRecvBuffer[id], sizeof(struct Pokemon) * 2);
                        break;
                    }
                }
                else
                {
                    if ((!(gLinkPlayers[id].id & 1) && !(gLinkPlayers[playerMultiplayerId].id & 1))
                     || ((gLinkPlayers[id].id & 1) && (gLinkPlayers[playerMultiplayerId].id & 1)))
                    {
                        switch (gLinkPlayers[id].id)
                        {
                        case 0:
                        case 3:
                            memcpy(gPlayerParty, gBlockRecvBuffer[id], sizeof(struct Pokemon) * 2);
                            break;
                        case 1:
                        case 2:
                            memcpy(gPlayerParty + MULTI_PARTY_SIZE, gBlockRecvBuffer[id], sizeof(struct Pokemon) * 2);
                            break;
                        }
                    }
                    else
                    {
                        switch (gLinkPlayers[id].id)
                        {
                        case 0:
                        case 3:
                            memcpy(gEnemyParty, gBlockRecvBuffer[id], sizeof(struct Pokemon) * 2);
                            break;
                        case 1:
                        case 2:
                            memcpy(gEnemyParty + MULTI_PARTY_SIZE, gBlockRecvBuffer[id], sizeof(struct Pokemon) * 2);
                            break;
                        }
                    }
                }
            }
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 4:
        if (IsLinkTaskFinished())
        {
            SendBlock(BitmaskAllOtherLinkPlayers(), eMultiBattleSetupPartySendBuffer + 2, sizeof(struct Pokemon));
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 5:
        if ((GetBlockReceivedStatus() & 0xF) == 0xF)
        {
            ResetBlockReceivedFlags();
            for (id = 0; id < MAX_LINK_PLAYERS; id++)
            {
                if (id == playerMultiplayerId)
                {
                    switch (gLinkPlayers[id].id)
                    {
                    case 0:
                    case 3:
                        memcpy(gPlayerParty + 2, gBlockRecvBuffer[id], sizeof(struct Pokemon));
                        break;
                    case 1:
                    case 2:
                        memcpy(gPlayerParty + 5, gBlockRecvBuffer[id], sizeof(struct Pokemon));
                        break;
                    }
                }
                else
                {
                    if ((!(gLinkPlayers[id].id & 1) && !(gLinkPlayers[playerMultiplayerId].id & 1))
                     || ((gLinkPlayers[id].id & 1) && (gLinkPlayers[playerMultiplayerId].id & 1)))
                    {
                        switch (gLinkPlayers[id].id)
                        {
                        case 0:
                        case 3:
                            memcpy(gPlayerParty + 2, gBlockRecvBuffer[id], sizeof(struct Pokemon));
                            break;
                        case 1:
                        case 2:
                            memcpy(gPlayerParty + 5, gBlockRecvBuffer[id], sizeof(struct Pokemon));
                            break;
                        }
                    }
                    else
                    {
                        switch (gLinkPlayers[id].id)
                        {
                        case 0:
                        case 3:
                            memcpy(gEnemyParty + 2, gBlockRecvBuffer[id], sizeof(struct Pokemon));
                            break;
                        case 1:
                        case 2:
                            memcpy(gEnemyParty + 5, gBlockRecvBuffer[id], sizeof(struct Pokemon));
                            break;
                        }
                    }
                }
            }

            TryCorrectShedinjaLanguage(&gPlayerParty[0]);
            TryCorrectShedinjaLanguage(&gPlayerParty[1]);
            TryCorrectShedinjaLanguage(&gPlayerParty[2]);
            TryCorrectShedinjaLanguage(&gPlayerParty[3]);
            TryCorrectShedinjaLanguage(&gPlayerParty[4]);
            TryCorrectShedinjaLanguage(&gPlayerParty[5]);

            TryCorrectShedinjaLanguage(&gEnemyParty[0]);
            TryCorrectShedinjaLanguage(&gEnemyParty[1]);
            TryCorrectShedinjaLanguage(&gEnemyParty[2]);
            TryCorrectShedinjaLanguage(&gEnemyParty[3]);
            TryCorrectShedinjaLanguage(&gEnemyParty[4]);
            TryCorrectShedinjaLanguage(&gEnemyParty[5]);

            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 6:
        InitBattleControllers();
        gBattleCommunication[MULTIUSE_STATE]++;
        gBattleCommunication[SPRITES_INIT_STATE1] = 0;
        gBattleCommunication[SPRITES_INIT_STATE2] = 0;
        break;
    case 7:
        if (BattleInitAllSprites(gBattleCommunicationTail, gBattleCommunicationTail + 1) != 0)
        {
            gPreBattleCallback1 = gMain.callback1;
            gMain.callback1 = BattleMainCB1;
            SetMainCallback2(BattleMainCB2);
            if (gBattleTypeFlags & BATTLE_TYPE_LINK)
            {
                gTrainerBattleOpponent_A = TRAINER_LINK_OPPONENT;
                gBattleTypeFlags |= BATTLE_TYPE_LINK_IN_BATTLE;
            }
        }
        break;
    }
}

void BattleMainCB2(void)
{
    AnimateSprites();
    BuildOamBuffer();

#if DEBUG
    if (JOY_HELD(R_BUTTON | SELECT_BUTTON) == ((R_BUTTON | SELECT_BUTTON)))
    {
        gSpecialVar_Result = gBattleOutcome = 1;
        gMain.inBattle = FALSE;
        gScanlineEffect.state = 3;
        gMain.callback1 = gPreBattleCallback1;
        ZeroEnemyPartyMons();
        m4aSongNumStop(SE_LOW_HEALTH);
        if (gBattleTypeFlags & BATTLE_TYPE_LINK)
            SetMainCallback2(CB2_ReturnToFieldFromMultiplayer);
        else
            SetMainCallback2(gMain.savedCallback);
    }
    if (gBattleTypeFlags & BATTLE_TYPE_LINK)
    {
        PrintDebugHex((gBattleTypeFlags >> 2) % 2, 1, 1, 1, 1);
        PrintDebugHex((gBattleTypeFlags >> 2) % 2, 1, 21, 1, 1);
        PrintDebugHex((gBattleTypeFlags >> 2) % 2, 1, 41, 1, 1);
    }
#endif

    Text_UpdateWindowInBattle(&gSharedTextWindow);
    UpdatePaletteFade();
    RunTasks();
}

#define sState data[0]
#define sDelay data[4]

static void SpriteCB_DebugBattleTransition(struct Sprite *sprite)
{
    sprite->sState = 0;
    sprite->callback = SpriteCB_DebugBattleTransition_Main;
}

void SpriteCB_DebugBattleTransition_Main(struct Sprite *sprite)
{
    u16 *arr = (u16 *)gSharedMem;

    switch (sprite->sState)
    {
    case 0:
        sprite->sState++;
        sprite->data[1] = 0;
        sprite->data[2] = 0x281;
        sprite->data[3] = 0;
        sprite->sDelay = 1;
        // fall through
    case 1:
        sprite->sDelay--;
        if (sprite->sDelay == 0)
        {
            s32 i;
            s32 topRowOffset;
            s32 bottomRowOffset;

            sprite->sDelay = 2;
            topRowOffset = sprite->data[1] + sprite->data[3] * 32;
            bottomRowOffset = sprite->data[2] - sprite->data[3] * 32;
            for (i = 0; i < 29; i += 2)
            {
                arr[topRowOffset + i] = 0x3D;
                arr[bottomRowOffset + i] = 0x3D;
            }
            sprite->data[3]++;
            if (sprite->data[3] == 21)
            {
                sprite->sState++;
                sprite->data[1] = 32;
            }
        }
        break;
    case 2:
        sprite->data[1]--;
        if (sprite->data[1] == 20)
            SetMainCallback2(CB2_InitBattle);
        break;
    }
}

#undef sState
#undef sDelay

static u8 CreateNPCTrainerParty(struct Pokemon *party, u16 trainerNum)
{
    u32 nameHash = 0;
    s32 i;

    if (trainerNum == TRAINER_SECRET_BASE)
        return 0;

    if ((gBattleTypeFlags & (BATTLE_TYPE_TRAINER | BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_EREADER_TRAINER)) == BATTLE_TYPE_TRAINER)
    {
        ZeroEnemyPartyMons();
        for (i = 0; i < gTrainers[trainerNum].partySize; i++)
        {
            u32 personalityValue;
            s32 j;
            u8 fixedIV;

            if (gTrainers[trainerNum].doubleBattle == TRUE)
                personalityValue = 0x80;
            else if (gTrainers[trainerNum].encounterMusic_gender & (F_TRAINER_FEMALE))
                personalityValue = 0x78;
            else
                personalityValue = 0x88;

            for (j = 0; gTrainers[trainerNum].trainerName[j] != EOS; j++)
                nameHash += gTrainers[trainerNum].trainerName[j];

            switch (gTrainers[trainerNum].partyFlags)
            {
            case 0:
            {
                const struct TrainerMonNoItemDefaultMoves *partyData = gTrainers[trainerNum].party.NoItemDefaultMoves;

                for (j = 0; gSpeciesNames[partyData[i].species][j] != EOS; j++)
                    nameHash += gSpeciesNames[partyData[i].species][j];
                personalityValue += nameHash << 8;
                fixedIV = partyData[i].iv * MAX_PER_STAT_IVS / 255;
                CreateMon(&party[i], partyData[i].species, partyData[i].lvl, fixedIV, TRUE, personalityValue, OT_ID_RANDOM_NO_SHINY, 0);
                break;
            }
            case F_TRAINER_PARTY_CUSTOM_MOVESET:
            {
                const struct TrainerMonNoItemCustomMoves *partyData = gTrainers[trainerNum].party.NoItemCustomMoves;

                for (j = 0; gSpeciesNames[partyData[i].species][j] != EOS; j++)
                    nameHash += gSpeciesNames[partyData[i].species][j];
                personalityValue += nameHash << 8;
                fixedIV = partyData[i].iv * MAX_PER_STAT_IVS / 255;
                CreateMon(&party[i], partyData[i].species, partyData[i].lvl, fixedIV, TRUE, personalityValue, OT_ID_RANDOM_NO_SHINY, 0);

                for (j = 0; j < MAX_MON_MOVES; j++)
                {
                    SetMonData(&party[i], MON_DATA_MOVE1 + j, &partyData[i].moves[j]);
                    SetMonData(&party[i], MON_DATA_PP1 + j, &gBattleMoves[partyData[i].moves[j]].pp);
                }
                break;
            }
            case F_TRAINER_PARTY_HELD_ITEM:
            {
                const struct TrainerMonItemDefaultMoves *partyData = gTrainers[trainerNum].party.ItemDefaultMoves;

                for (j = 0; gSpeciesNames[partyData[i].species][j] != EOS; j++)
                    nameHash += gSpeciesNames[partyData[i].species][j];
                personalityValue += nameHash << 8;
                fixedIV = partyData[i].iv * MAX_PER_STAT_IVS / 255;
                CreateMon(&party[i], partyData[i].species, partyData[i].lvl, fixedIV, TRUE, personalityValue, OT_ID_RANDOM_NO_SHINY, 0);

                SetMonData(&party[i], MON_DATA_HELD_ITEM, &partyData[i].heldItem);
                break;
            }
            case F_TRAINER_PARTY_CUSTOM_MOVESET | F_TRAINER_PARTY_HELD_ITEM:
            {
                const struct TrainerMonItemCustomMoves *partyData = gTrainers[trainerNum].party.ItemCustomMoves;

                for (j = 0; gSpeciesNames[partyData[i].species][j] != EOS; j++)
                    nameHash += gSpeciesNames[partyData[i].species][j];
                personalityValue += nameHash << 8;
                fixedIV = partyData[i].iv * MAX_PER_STAT_IVS / 255;
                CreateMon(&party[i], partyData[i].species, partyData[i].lvl, fixedIV, TRUE, personalityValue, OT_ID_RANDOM_NO_SHINY, 0);

                SetMonData(&party[i], MON_DATA_HELD_ITEM, &partyData[i].heldItem);
                for (j = 0; j < MAX_MON_MOVES; j++)
                {
                    SetMonData(&party[i], MON_DATA_MOVE1 + j, &partyData[i].moves[j]);
                    SetMonData(&party[i], MON_DATA_PP1 + j, &gBattleMoves[partyData[i].moves[j]].pp);
                }
                break;
            }
            }
        }
        gBattleTypeFlags |= gTrainers[trainerNum].doubleBattle;
    }
    return gTrainers[trainerNum].partySize;
}

void HBlankCB_Battle(void)
{
    if (REG_VCOUNT < DISPLAY_HEIGHT && REG_VCOUNT >= 0x6F )
        REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(24) | BGCNT_TXT256x512;
}

void VBlankCB_Battle(void)
{
    Random();  // unused return value
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    REG_WIN0H = gBattle_WIN0H;
    REG_WIN0V = gBattle_WIN0V;
    REG_WIN1H = gBattle_WIN1H;
    REG_WIN1V = gBattle_WIN1V;
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

void SpriteCB_VsLetterDummy(struct Sprite *sprite)
{
}

static void SpriteCB_VsLetter(struct Sprite *sprite)
{
    if (sprite->data[0] != 0)
        sprite->x = sprite->data[1] + ((sprite->data[2] & 0xFF00) >> 8);
    else
        sprite->x = sprite->data[1] - ((sprite->data[2] & 0xFF00) >> 8);
    sprite->data[2] += 0x180;
    if (sprite->affineAnimEnded)
    {
        FreeSpriteTilesByTag(TAG_VS_LETTERS);
        FreeSpritePaletteByTag(TAG_VS_LETTERS);
        FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
    }
}

void SpriteCB_VsLetterInit(struct Sprite *sprite)
{
    StartSpriteAffineAnim(sprite, 1);
    sprite->callback = SpriteCB_VsLetter;
    PlaySE(SE_MUGSHOT);
}

void BufferPartyVsScreenHealth_AtEnd(u8 taskId)
{
    struct Pokemon *party1 = NULL;
    struct Pokemon *party2 = NULL;
    u8 multiplayerId = gBattleStruct->multiplayerId;
    u32 flags;
    s32 i;

    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        switch (gLinkPlayers[multiplayerId].id)
        {
        case 0:
        case 2:
            party1 = gPlayerParty;
            party2 = gEnemyParty;
            break;
        case 1:
        case 3:
            party1 = gEnemyParty;
            party2 = gPlayerParty;
            break;
        }
    }
    else
    {
        party1 = gPlayerParty;
        party2 = gEnemyParty;
    }

    flags = 0;
    BUFFER_PARTY_VS_SCREEN_STATUS(party1, flags, i);
    gTasks[taskId].data[3] = flags;

    flags = 0;
    BUFFER_PARTY_VS_SCREEN_STATUS(party2, flags, i);
    gTasks[taskId].data[4] = flags;
}

void CB2_InitEndLinkBattle(void)
{
    s32 i;
    u8 taskId;

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void *)VRAM, VRAM_SIZE);
    REG_MOSAIC = 0;
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(80, 81);
    REG_WININ = 0;
    REG_WINOUT = 0;
    gBattle_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    gBattle_WIN0V = WIN_RANGE(80, 81);
    ScanlineEffect_Clear();

    for (i = 0; i < 80; i++)
    {
        gScanlineEffectRegBuffers[0][i] = WIN_RANGE(0, DISPLAY_WIDTH);
        gScanlineEffectRegBuffers[1][i] = WIN_RANGE(0, DISPLAY_WIDTH);
    }
    for (; i < DISPLAY_HEIGHT; i++)
    {
        gScanlineEffectRegBuffers[0][i] = WIN_RANGE(255, 16);
        gScanlineEffectRegBuffers[1][i] = WIN_RANGE(255, 16);
    }
    Text_LoadWindowTemplate(&gBattleAndEvolutionWindowTemplate);
    ResetPaletteFade();
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;

    Text_InitWindowWithTemplate(&gSharedTextWindow, &gBattleAndEvolutionWindowTemplate);
    Text_InitWindowWithTemplate(&gBattleWindowBg1, &gBattleWindowTemplateBg1);
    Text_InitWindowWithTemplate(&gBattleWindowBg2, &gBattleWindowTemplateBg2);
    InitBattleBgsVideo();
    LoadCompressedPalette(gBattleTextboxPalette, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadBattleMenuWindowGfx();
    ResetSpriteData();
    ResetTasks();
    DrawBattleEntryBackground();
    REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR;
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = MAX_BATTLERS_COUNT;
    SetVBlankCallback(VBlankCB_Battle);
    taskId = CreateTask(InitLinkBattleVsScreen, 0);
    gTasks[taskId].data[1] = 0x10E;
    gTasks[taskId].data[2] = 0x5A;
    gTasks[taskId].data[5] = 1;
    BufferPartyVsScreenHealth_AtEnd(taskId);
    SetMainCallback2(CB2_EndLinkBattle);
    gBattleCommunication[MULTIUSE_STATE] = 0;
}

void CB2_EndLinkBattle(void)
{
    EndLinkBattleInSteps();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    RunTasks();
}

void EndLinkBattleInSteps(void)
{
    switch (gBattleCommunication[MULTIUSE_STATE])
    {
    case 0:
        gBattleCommunication[1] = 0xFF;
        gBattleCommunication[MULTIUSE_STATE]++;
        break;
    case 1:
        gBattleCommunication[1]--;
        if (gBattleCommunication[1] == 0)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gBattleCommunication[MULTIUSE_STATE]++;
        }
        break;
    case 2:
        if (!gPaletteFade.active)
            SetMainCallback2(gMain.savedCallback);
        break;
    }
}

#if DEBUG

extern u8 gDebugFlyingMonSpriteOffsets[];
extern const u8 gText_DebugFlyingMonEditorMenu[];
extern const u8 gText_DebugFlyingMonLoadSaveMenu[];

void ResetDebugBattlePartyData(void);
void CB2_InitDebugBattlePartyEditor(void);
void CB2_DebugBattlePartyEditor(void);
void CB2_DebugBattleMoveEditor(void);
void StartDebugBattleFromPartyEditor(void);
void VBlankCB_DebugBattlePartyEditor(void);
void DrawAllDebugBattlePartyFields(void);
void DrawAllDebugBattleMoves(void);
void DrawDebugBattlePartyField(u8);
void DrawDebugBattleMove(void);
void DrawDebugBattleAbilities(u8);
void DrawDebugBattleModeValue(void);
void debug_ShowCurrentAnimAudioOptions(void);
void ShowDebugBattlePartyCursor(void);
void HideDebugBattlePartyCursor(void);
void ShowDebugBattleMoveCursor(void);
void HideDebugBattleMoveCursor(void);
void InitDebugFlyingMonSpriteOffsetEditor(void);
void CB2_DebugFlyingMonSpriteOffsetEditor(void);
void Task_DebugFlyingMonSpriteOffsetEditor(u8);
u32 WriteDebugDataToFlash(u8, void *, u32);
void ReadDebugDataFromFlash(u8, void *, u32);

// The final row follows six party records with five fields each.
enum
{
    DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT = PARTY_SIZE * 5,
    DEBUG_BATTLE_FIELD_RESET,
    DEBUG_BATTLE_FIELD_LOAD,
    DEBUG_BATTLE_FIELD_SAVE,
    DEBUG_BATTLE_FIELD_MODE,
    DEBUG_BATTLE_FIELD_COUNT
};

extern s16 gDebugBattlePartyData[NUM_BATTLE_SIDES][DEBUG_BATTLE_FIELD_COUNT];
extern s16 gDebugBattlePartyMoves[NUM_BATTLE_SIDES][PARTY_SIZE][MAX_MON_MOVES];

// Both arrays are contiguous in sym_ewram.txt and saved together.
#define DEBUG_BATTLE_PARTY_SAVE_SIZE (sizeof(gDebugBattlePartyData) + sizeof(gDebugBattlePartyMoves))

u8 gDebugBattlePartyEditorSide;
struct Window gDebugBattlePartyEditorWindow;
u8 gDebugBattlePartyEditorColumn;
u8 gDebugBattlePartyEditorRow;
u8 gDebugBattlePartyEditorMoveSlot;

extern const u32 gDebugBattleMoveCursorTilemapOffsets[][4];

void CB2_StartDebugBattlePartyEditor(void)
{
    ResetDebugBattlePartyData();
    CB2_InitDebugBattlePartyEditor();
    *(u32 *)(gBattleBuffersTransferData + 0x100) = 0;
}

void ResetDebugBattlePartyData(void)
{
	s32 i;

	gDebugBattlePartyData[0][0] = SPECIES_TREECKO;
	gDebugBattlePartyData[1][0] = SPECIES_TREECKO;
	for (i = 1; i <= DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT; i++)
	{
		gDebugBattlePartyData[0][i] = sDebugBattlePartyFieldData[i][4];
		gDebugBattlePartyData[1][i] = sDebugBattlePartyFieldData[i][4];
	}

	for (i = 0; i < PARTY_SIZE; i++)
	{
		for (gDebugBattlePartyEditorMoveSlot = 0; gDebugBattlePartyEditorMoveSlot < MAX_MON_MOVES; gDebugBattlePartyEditorMoveSlot++)
		{
			gDebugBattlePartyMoves[0][i][gDebugBattlePartyEditorMoveSlot] = sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][4];
			gDebugBattlePartyMoves[1][i][gDebugBattlePartyEditorMoveSlot] = sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][4];
		}
	}
}

void CB2_InitDebugBattlePartyEditor(void)
{
	s32 i;

	m4aSoundVSyncOff();
	SetHBlankCallback(NULL);
	SetVBlankCallback(NULL);
	DmaFill32(3, 0, (void *)VRAM, VRAM_SIZE);
	REG_IE = INTR_FLAG_VBLANK;
	REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
	gBattle_BG0_X = 0;
	gBattle_BG0_Y = 0;
	gBattle_BG1_X = 0;
	gBattle_BG1_Y = 0;
	gBattle_BG2_X = 0;
	gBattle_BG2_Y = 0;
	gBattle_BG3_X = 0;
	gBattle_BG3_Y = 0;
	REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x256;
	REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(8) | BGCNT_TXT512x256;
	REG_BLDCNT = 0;
	REG_BLDY = 0;
	LZDecompressVram((const u32 *)gDebugBattleCharmap_Gfx_lz, (void *)VRAM);
	LZDecompressWram((const u32 *)gDebugBattleCharmap_Tilemap_lz, gSharedMem);
	LZDecompressVram((const u32 *)gDebugBattleCharmap_Pal_lz, (void *)PLTT);
	LZDecompressVram((const u32 *)gDebugBattleCharmap_Pal_lz, (void *)(BG_PLTT + PLTT_OFFSET_4BPP(15)));
	m4aSoundVSyncOn();
	SetVBlankCallback(VBlankCB_DebugBattlePartyEditor);
	SetMainCallback2(CB2_DebugBattlePartyEditor);
	ResetTasks();
	ResetSpriteData();
	ScanlineEffect_Stop();
	Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
	Text_InitWindowWithTemplate(&gDebugBattlePartyEditorWindow, &gDefaultMenuWindowTemplate);
	gDebugBattlePartyEditorSide = 0;
	gDebugBattlePartyEditorColumn = 0;
	gDebugBattlePartyEditorRow = 0;
	for (i = 0; i <= DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT; i++)
		DrawDebugBattlePartyField(i);
	for (gDebugBattlePartyEditorMoveSlot = 0; gDebugBattlePartyEditorMoveSlot < MAX_MON_MOVES; gDebugBattlePartyEditorMoveSlot++)
		DrawDebugBattleMove();
	DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
	DrawDebugBattleModeValue();
	debug_ShowCurrentAnimAudioOptions();
	gDebugBattlePartyEditorMoveSlot = 0;
	ShowDebugBattlePartyCursor();
	if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] == 8)
	{
		StartDebugBattleFromPartyEditor();
	}
	else
	{
		for (i = 0; i < 8; i++)
			gSharedMem[BSTRUCT_OFF(debugMetronomeNextMove) + i] = 0;
	}
}

void FillDebugBattleTextBuffer(u8 fillByte, u8 count)
{
    s32 i;

    for (i = 0; i < count; i++)
        gBattleTextBuff1[i] = fillByte;
    gBattleTextBuff1[i] = B_BUFF_EOS;
}

void SetDebugBattleMonGender(u8 toggle)
{
	switch (gSpeciesInfo[gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5]].genderRatio)
	{
	case MON_MALE:
		gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + 4] = 2;
		break;
	case MON_FEMALE:
		gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + 4] = 3;
		break;
	case MON_GENDERLESS:
		gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + 4] = 4;
		break;
	default:
		gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + 4] &= 1;
		if (toggle != 0)
			gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + 4] ^= 1;
		else
			gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + 4] = 0;
		break;
	}
}

// gDebugBattlePartyData 2D array
void AdjustDebugBattleModeDigits(u8 adjustment)
{
	s8 tens = 0;
	s8 ones = gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5];

	while (ones >= 10)
	{
		ones -= 10;
		tens++;
	}

	if (adjustment & 2)
	{
		if (adjustment & 1)
			tens++;
		else
			tens--;
		if (tens < 0)
			tens = 9;
		if (tens > 9)
			tens = 0;
	}
	else
	{
		if (adjustment & 1)
			ones++;
		else
			ones--;
		if (ones < 1)
			ones = 9;
		if (ones > 9)
			ones = 1;
	}
	gDebugBattlePartyData[gDebugBattlePartyEditorSide ^ 1][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5]
	= gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5]
	= tens * 10 + ones;
}

void CB2_DebugBattlePartyEditor(void)
{
    s32 moveSlotOrOptions;

    if (gMain.heldKeysRaw == (L_BUTTON | SELECT_BUTTON))
        DoSoftReset();
    if (gMain.newKeysRaw == SELECT_BUTTON)
    {
        if (gDebugBattlePartyEditorRow < 6)
        {
            gDebugBattlePartyEditorMoveSlot = 0;
            ShowDebugBattleMoveCursor();
            SetMainCallback2(CB2_DebugBattleMoveEditor);
        }
        if (gDebugBattlePartyEditorColumn == 0 && gDebugBattlePartyEditorRow == 6)
        {
            gMain.savedCallback = CB2_InitDebugBattlePartyEditor;
            CreateMon(
              &gPlayerParty[0],
              gDebugBattlePartyData[0][0 * 5 + 0],
              gDebugBattlePartyData[0][0 * 5 + 1],
              USE_RANDOM_IVS,
              FALSE, 0, OT_ID_PLAYER_ID, 0);
            for (moveSlotOrOptions = 0; moveSlotOrOptions < MAX_MON_MOVES; moveSlotOrOptions++)
            {
                SetMonData(&gPlayerParty[0], MON_DATA_MOVE1 + moveSlotOrOptions, &gDebugBattlePartyMoves[0][0][moveSlotOrOptions]);
                SetMonData(&gPlayerParty[0], MON_DATA_PP1 + moveSlotOrOptions, &gBattleMoves[gDebugBattlePartyMoves[0][0][moveSlotOrOptions]].pp);
            }
            switch (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT])
            {
            case 1:
                gCB2_AfterEvolution = CB2_InitDebugBattlePartyEditor;
                EvolutionScene(&gPlayerParty[0], gDebugBattlePartyData[0][1 * 5 + 0], 1, 0);
                break;
            case 2:
                InitDebugFlyingMonSpriteOffsetEditor();
                break;
            }
        }
        if (gDebugBattlePartyEditorColumn == 1 && gDebugBattlePartyEditorRow == 6)
        {
            // This is really weird
            moveSlotOrOptions = (gSaveBlock2.optionsBattleSceneOff | (gSaveBlock2.optionsSound << 1));
            moveSlotOrOptions++;
            if (moveSlotOrOptions == 4)
                moveSlotOrOptions = 0;
            gSaveBlock2.optionsBattleSceneOff = (moveSlotOrOptions & 1);
            gSaveBlock2.optionsSound = (moveSlotOrOptions & 2) >> 1;
            SetPokemonCryStereo(gSaveBlock2.optionsSound);
            debug_ShowCurrentAnimAudioOptions();
        }
    }
    if (gMain.newKeysRaw == START_BUTTON)
        StartDebugBattleFromPartyEditor();
    if (gMain.newKeysRaw == DPAD_UP)
    {
        HideDebugBattlePartyCursor();
        if (gDebugBattlePartyEditorRow != 0)
            gDebugBattlePartyEditorRow--;
        else
            gDebugBattlePartyEditorRow = 6;
        DrawAllDebugBattleMoves();
        DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
        ShowDebugBattlePartyCursor();
    }
    if (gMain.newKeysRaw == DPAD_DOWN)
    {
        HideDebugBattlePartyCursor();
        if (gDebugBattlePartyEditorRow == 6)
            gDebugBattlePartyEditorRow = 0;
        else
            gDebugBattlePartyEditorRow++;
        DrawAllDebugBattleMoves();
        DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
        ShowDebugBattlePartyCursor();
    }
    if (gMain.newKeysRaw == DPAD_LEFT)
    {
        HideDebugBattlePartyCursor();
        if (gDebugBattlePartyEditorColumn != 0)
        {
            gDebugBattlePartyEditorColumn--;
        }
        else
        {
            if (gDebugBattlePartyEditorSide != 0)
            {
                gDebugBattlePartyEditorSide = 0;
                gDebugBattlePartyEditorColumn = 4;
                gBattle_BG1_X = 0;
                DrawAllDebugBattlePartyFields();
                DrawAllDebugBattleMoves();
                DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            }
        }
        ShowDebugBattlePartyCursor();
    }
    if (gMain.newKeysRaw == DPAD_RIGHT)
    {
        HideDebugBattlePartyCursor();
        if (gDebugBattlePartyEditorColumn != 4)
        {
            gDebugBattlePartyEditorColumn++;
        }
        else
        {
            if (gDebugBattlePartyEditorSide == 0)
            {
                gDebugBattlePartyEditorSide = 1;
                gDebugBattlePartyEditorColumn = 0;
                gBattle_BG1_X = 0x100;
                DrawAllDebugBattlePartyFields();
                DrawAllDebugBattleMoves();
                DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            }
        }
        ShowDebugBattlePartyCursor();
    }
    if (JOY_REPEAT(B_BUTTON))
    {
        switch (gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5)
        {
        case DEBUG_BATTLE_FIELD_RESET:
            ResetDebugBattlePartyData();
            DrawAllDebugBattlePartyFields();
            DrawAllDebugBattleMoves();
            DrawDebugBattleModeValue();
            debug_ShowCurrentAnimAudioOptions();
            DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            break;
        case DEBUG_BATTLE_FIELD_LOAD:
            ReadDebugDataFromFlash(31, gDebugBattlePartyData, DEBUG_BATTLE_PARTY_SAVE_SIZE);
            DrawAllDebugBattlePartyFields();
            DrawAllDebugBattleMoves();
            DrawDebugBattleModeValue();
            debug_ShowCurrentAnimAudioOptions();
            DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            break;
        case DEBUG_BATTLE_FIELD_SAVE:
            WriteDebugDataToFlash(31, gDebugBattlePartyData, DEBUG_BATTLE_PARTY_SAVE_SIZE);
            break;
        case DEBUG_BATTLE_FIELD_MODE:
            if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] != 0)
            {
                gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE]--;
                gDebugBattlePartyData[1][DEBUG_BATTLE_FIELD_MODE]--;
            }
            else
            {
                gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] = 8;
                gDebugBattlePartyData[1][DEBUG_BATTLE_FIELD_MODE] = 8;
            }
            DrawDebugBattleModeValue();
            break;
        case DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT:
            AdjustDebugBattleModeDigits(0);
            DrawDebugBattlePartyField(gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5);
            break;
        default:
            if (gDebugBattlePartyEditorColumn == 4 && gDebugBattlePartyEditorRow < 6)
            {
                SetDebugBattleMonGender(1);
            }
            else
            {
                gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5]--;
                if (gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5] < sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][4])
                    gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5] = sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][3];
            }
            if (gDebugBattlePartyEditorColumn == 0)
            {
                SetDebugBattleMonGender(0);
                DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + 4);
            }
            DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn);
            DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            break;
        }
    }
    if (JOY_REPEAT(A_BUTTON))
    {
        switch (gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5)
        {
        case DEBUG_BATTLE_FIELD_RESET:
            ResetDebugBattlePartyData();
            DrawAllDebugBattlePartyFields();
            DrawAllDebugBattleMoves();
            DrawDebugBattleModeValue();
            debug_ShowCurrentAnimAudioOptions();
            DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            break;
        case DEBUG_BATTLE_FIELD_LOAD:
            ReadDebugDataFromFlash(31, gDebugBattlePartyData, DEBUG_BATTLE_PARTY_SAVE_SIZE);
            DrawAllDebugBattlePartyFields();
            DrawAllDebugBattleMoves();
            DrawDebugBattleModeValue();
            debug_ShowCurrentAnimAudioOptions();
            DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            break;
        case DEBUG_BATTLE_FIELD_SAVE:
            WriteDebugDataToFlash(31, gDebugBattlePartyData, DEBUG_BATTLE_PARTY_SAVE_SIZE);
            break;
        case DEBUG_BATTLE_FIELD_MODE:
            if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] < 8)
            {
                gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE]++;
                gDebugBattlePartyData[1][DEBUG_BATTLE_FIELD_MODE]++;
            }
            else
            {
                gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] = 0;
                gDebugBattlePartyData[1][DEBUG_BATTLE_FIELD_MODE] = 0;
            }
            DrawDebugBattleModeValue();
            break;
        case DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT:
            AdjustDebugBattleModeDigits(1);
            DrawDebugBattlePartyField(gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5);
            break;
        default:
            if (gDebugBattlePartyEditorColumn == 4 && gDebugBattlePartyEditorRow < 6)
            {
                SetDebugBattleMonGender(1);
            }
            else
            {
                gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5]++;
                if (gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] > sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][3])
                    gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] = sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][4];
            }
            if (gDebugBattlePartyEditorColumn == 0)
            {
                SetDebugBattleMonGender(0);
                DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + 4);
            }
            DrawDebugBattlePartyField(gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5);
            DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
            break;
        }
    }
    if (JOY_REPEAT(L_BUTTON))
    {
        if (gDebugBattlePartyEditorColumn == 4 && gDebugBattlePartyEditorRow < 6)
        {
            SetDebugBattleMonGender(1);
        }
        else
        {
            if (gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn == DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT)
            {
                AdjustDebugBattleModeDigits(2);
            }
            else
            {
                gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] -= 10;
                while (gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] < sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][4])
                    gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] += sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][3];
            }
        }
        if (gDebugBattlePartyEditorColumn == 0)
        {
            SetDebugBattleMonGender(0);
            DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + 4);
        }
        DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn);
        DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
    }
    if (JOY_REPEAT(R_BUTTON))
    {
        if (gDebugBattlePartyEditorColumn == 4 && gDebugBattlePartyEditorRow < 6)
        {
            SetDebugBattleMonGender(1);
        }
        else
        {
            if (gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn == DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT)
            {
                AdjustDebugBattleModeDigits(3);
            }
            else
            {
                gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] += 10;
                while (gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] > sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][3])
                    gDebugBattlePartyData[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn] -= sDebugBattlePartyFieldData[gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn][3];
            }
        }
        if (gDebugBattlePartyEditorColumn == 0)
        {
            SetDebugBattleMonGender(0);
            DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + 4);
        }
        DrawDebugBattlePartyField(gDebugBattlePartyEditorRow * 5 + gDebugBattlePartyEditorColumn);
        DrawDebugBattleAbilities(gDebugBattlePartyEditorRow * 5);
    }
    AnimateSprites();
    BuildOamBuffer();
}

void CB2_DebugBattleMoveEditor(void)
{
	u8 fieldIndex = gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5;

	if (gMain.heldKeysRaw == (L_BUTTON | SELECT_BUTTON))
		DoSoftReset();
	if (gMain.newKeysRaw == SELECT_BUTTON)
	{
		HideDebugBattleMoveCursor();
		SetMainCallback2(CB2_DebugBattlePartyEditor);
	}
	if (gMain.newKeysRaw == START_BUTTON)
		StartDebugBattleFromPartyEditor();
	if (gMain.newKeysRaw == DPAD_UP || gMain.newKeysRaw == DPAD_DOWN)
	{
		HideDebugBattleMoveCursor();
		gDebugBattlePartyEditorMoveSlot ^= 2;
		ShowDebugBattleMoveCursor();
	}
	if (gMain.newKeysRaw == DPAD_LEFT || gMain.newKeysRaw == DPAD_RIGHT)
	{
		HideDebugBattleMoveCursor();
		gDebugBattlePartyEditorMoveSlot ^= 1;
		ShowDebugBattleMoveCursor();
	}
	if (JOY_REPEAT(B_BUTTON))
	{
		gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot]--;
		if (gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] < sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][4])
			gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] = sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][3];
		DrawDebugBattleMove();
	}
	if (JOY_REPEAT(A_BUTTON))
	{
		gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot]++;
		if (gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] > sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][3])
			gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] = sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][4];
		DrawDebugBattleMove();
	}
	if (JOY_REPEAT(L_BUTTON))
	{
		gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] -= 10;
		while (gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] < sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][4])
			gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] += sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][3];
		DrawDebugBattleMove();
	}
	if (JOY_REPEAT(R_BUTTON))
	{
		gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] += 10;
		while (gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] > sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][3])
			gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot] -= sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][3];
		DrawDebugBattleMove();
	}
	AnimateSprites();
	BuildOamBuffer();
}

extern const u8 gDebugBattlePlayerNames[][6];
extern const u8 gText_DebugBattleOtName[];

void StartDebugBattleFromPartyEditor(void)
{
	u8 unownLetter = 0;
	u8 playerNameIndexOrMonGender;
	s32 i;
	s32 setupValue; // Battle environment, ability number, then party slot.
	u16 ballItemIndex;

	gIsDebugMode = TRUE;
	playerNameIndexOrMonGender = Random() % 4;
	StringCopy(gSaveBlock2.playerName, gDebugBattlePlayerNames[playerNameIndexOrMonGender]);
	gSaveBlock2.playerGender = playerNameIndexOrMonGender >> 1;
	ZeroPlayerPartyMons();
	ZeroEnemyPartyMons();
	i = gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT];
	setupValue = 0;
	if (i >= 10)
	{
		setupValue = 0;
		while (i >= 10)
		{
			i -= 10;
			setupValue++;
		}
	}
	gBattleTypeFlags = sDebugBattleTypeFlags[i - 1];
	gDebugBattleFlags = BATTLE_DEBUG_USE_EDITOR_SETUP;
	gBattleEnvironment = setupValue;
	if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
		EnterSafariMode();
	if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT] >= 2 && gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT] <= 4)
		gTrainerBattleOpponent_A = (Random() & 7) + 1;

	gPlayerPartyCount = 0;
	for (i = 0; i < PARTY_SIZE * 5; i += 5)
	{
		if (gDebugBattlePartyData[0][i] != 0)
		{
			switch (gDebugBattlePartyData[0][i + 4])
			{
			case 0:
			case 2:
				playerNameIndexOrMonGender = MON_MALE;
				break;
			case 1:
            case 3:
				playerNameIndexOrMonGender = MON_FEMALE;
				break;
			default:
				playerNameIndexOrMonGender = MON_GENDERLESS;
				break;
			}
			if (gDebugBattlePartyData[0][i] == SPECIES_UNOWN && i + 5 < PARTY_SIZE * 5)
				unownLetter = gDebugBattlePartyData[0][i + 7];
			else
				unownLetter = 0;
			CreateMonWithGenderNatureLetter(
				&gEnemyParty[i / 5],
				gDebugBattlePartyData[0][i],
				gDebugBattlePartyData[0][i + 1],
				0,
				playerNameIndexOrMonGender,
				0,
				unownLetter);
		}
		SetMonData(&gEnemyParty[i / 5], MON_DATA_HELD_ITEM, &gDebugBattlePartyData[0][i + 2]);
		ballItemIndex = gDebugBattlePartyData[0][i + 2] - 1;
		if (ballItemIndex <= 11)
			SetMonData(&gEnemyParty[i / 5], MON_DATA_POKEBALL, &gDebugBattlePartyData[0][i + 2]);
		if (gDebugBattlePartyData[0][i + 3] != 0 && gDebugBattlePartyData[0][i + 3] != 3)
		{
			if (gDebugBattlePartyData[0][i + 3] <= 2)
				setupValue = gDebugBattlePartyData[0][i + 3] - 1;
			else
				setupValue = gDebugBattlePartyData[0][i + 3] - 4;
			SetMonData(&gEnemyParty[i / 5], MON_DATA_ABILITY_NUM, &setupValue);
		}

		if (gDebugBattlePartyData[1][i] != 0)
		{
			switch (gDebugBattlePartyData[1][i + 4])
			{
			case 0:
			case 2:
				playerNameIndexOrMonGender = MON_MALE;
				break;
			case 1:
            case 3:
				playerNameIndexOrMonGender = MON_FEMALE;
				break;
			default:
				playerNameIndexOrMonGender = MON_GENDERLESS;
				break;
			}
			if (gDebugBattlePartyData[1][i] == SPECIES_UNOWN && i + 5 < PARTY_SIZE * 5)
				unownLetter = gDebugBattlePartyData[1][i + 7];
			else
				unownLetter = 0;
			CreateMonWithGenderNatureLetter(
				&gPlayerParty[i / 5],
				gDebugBattlePartyData[1][i],
				gDebugBattlePartyData[1][i + 1],
				0,
				playerNameIndexOrMonGender,
				0,
				unownLetter);
			gPlayerPartyCount++;
		}
		SetMonData(&gPlayerParty[i / 5], MON_DATA_HELD_ITEM, &gDebugBattlePartyData[1][i + 2]);
		ballItemIndex = gDebugBattlePartyData[0][i + 2] - 1;
		if (ballItemIndex <= 11)
			SetMonData(&gPlayerParty[i / 5], MON_DATA_POKEBALL, &gDebugBattlePartyData[1][i + 2]);
		if (gDebugBattlePartyData[1][i + 3] != 0 && gDebugBattlePartyData[1][i + 3] != 3)
		{
			if (gDebugBattlePartyData[1][i + 3] <= 2)
				setupValue = gDebugBattlePartyData[1][i + 3] - 1;
			else
				setupValue = gDebugBattlePartyData[1][i + 3] - 4;
			SetMonData(&gPlayerParty[i / 5], MON_DATA_ABILITY_NUM, &setupValue);
		}
		if (gDebugBattlePartyData[1][i + 3] > 2)
		{
			SetMonData(&gPlayerParty[i / 5], MON_DATA_OT_NAME, gText_DebugBattleOtName);
			gDebugBattleFlags |= BATTLE_DEBUG_OBEDIENCE_LEVEL_10;
		}
	}

    for (setupValue = 0; setupValue < PARTY_SIZE; setupValue++)
    {
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            SetMonData(&gEnemyParty[setupValue], MON_DATA_MOVE1 + i, &gDebugBattlePartyMoves[0][setupValue][i]);
            SetMonData(&gEnemyParty[setupValue], MON_DATA_PP1 + i, &gBattleMoves[gDebugBattlePartyMoves[0][setupValue][i]].pp);
            SetMonData(&gPlayerParty[setupValue], MON_DATA_MOVE1 + i, &gDebugBattlePartyMoves[1][setupValue][i]);
            SetMonData(&gPlayerParty[setupValue], MON_DATA_PP1 + i, &gBattleMoves[gDebugBattlePartyMoves[1][setupValue][i]].pp);
        }
    }

    if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] == 8)
    {
        gDebugBattleFlags |= BATTLE_DEBUG_AUTO_ACTIONS;
        PlayBattleBGM();
    }
    else if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] == 7)
    {
        gDebugBattleFlags |= BATTLE_DEBUG_NO_TRAINER_ITEMS;
        PlayBattleBGM();
    }
    else if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] == 6)
    {
        gDebugBattleFlags |= BATTLE_DEBUG_OVERRIDE_TRAINER_PIC;
        if (gDebugBattlePartyData[0][2] > 5)
            gBattleStruct->debugTrainerPicIndex = gDebugBattlePartyData[0][2] - 2;
        else
            gBattleStruct->debugTrainerPicIndex = gDebugBattlePartyData[0][2];
        PlayBattleBGM();
    }
    else if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] == 5)
    {
        gDebugBattleFlags |= BATTLE_DEBUG_NO_TRAINER_ITEMS | BATTLE_DEBUG_OVERRIDE_AI_FLAGS;
        PlayBattleBGM();
    }
    else
    {
        if (!(gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] & 1))
            PlayBattleBGM();
        if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] & 2)
            gDebugBattleFlags |= BATTLE_DEBUG_CYCLE_MOVES;
        if (gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE] & 4)
            gDebugBattleFlags |= BATTLE_DEBUG_CYCLE_MOVES | BATTLE_DEBUG_TARGET_PARTNER;
    }

    gMain.savedCallback = CB2_InitDebugBattlePartyEditor;
    SetMainCallback2(CB2_InitDebugBattleTransition);

    ClearBag();

    AddBagItem(ITEM_MASTER_BALL, 10);
    AddBagItem(ITEM_ULTRA_BALL, 10);
    AddBagItem(ITEM_GREAT_BALL, 10);
    AddBagItem(ITEM_POKE_BALL, 10);
    AddBagItem(ITEM_SAFARI_BALL, 10);
    AddBagItem(ITEM_NET_BALL, 10);
    AddBagItem(ITEM_DIVE_BALL, 10);
    AddBagItem(ITEM_NEST_BALL, 10);
    AddBagItem(ITEM_REPEAT_BALL, 10);
    AddBagItem(ITEM_TIMER_BALL, 10);
    AddBagItem(ITEM_LUXURY_BALL, 10);
    AddBagItem(ITEM_PREMIER_BALL, 10);

    AddBagItem(ITEM_FULL_RESTORE, 99);
    AddBagItem(ITEM_MAX_POTION, 99);
    AddBagItem(ITEM_MAX_REVIVE, 99);
    AddBagItem(ITEM_ETHER, 99);
    AddBagItem(ITEM_MAX_ETHER, 99);
    AddBagItem(ITEM_MAX_ELIXIR, 99);

    AddBagItem(ITEM_GUARD_SPEC, 99);
    AddBagItem(ITEM_DIRE_HIT, 99);
    AddBagItem(ITEM_X_ATTACK, 99);
    AddBagItem(ITEM_X_DEFEND, 99);
    AddBagItem(ITEM_X_SPEED, 99);
    AddBagItem(ITEM_X_ACCURACY, 99);
    // hmm... no X Special? Why do we need Poke Doll?
    AddBagItem(ITEM_POKE_DOLL, 99);

    for (i = 0; i < 15; i++)
        AddPokeblock(&sDebugBattlePokeblocks[i]);
}

void VBlankCB_DebugBattlePartyEditor(void)
{
    DmaCopy16(3, gSharedMem, (void *)(BG_SCREEN_ADDR(8)), 2 * BG_SCREEN_SIZE);
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    LoadOam();
    ProcessSpriteCopyRequests();
}

void HBlankCB_DebugFlyingMonSpriteOffsetEditorDummy()
{
}

void VBlankCB_DebugFlyingMonSpriteOffsetEditor(void)
{
    REG_BG0CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(24) | BGCNT_TXT256x512;

    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;

    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;

    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;

    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ScanlineEffect_InitHBlankDmaTransfer();
}

void DrawAllDebugBattlePartyFields(void)
{
    s32 i;

    for (i = 0; i <= DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT; i++)
        DrawDebugBattlePartyField(i);
}

extern u8 gDebugBattlePartyEditorMoveSlot;

void DrawAllDebugBattleMoves(void)
{
    u8 savedMoveSlot = gDebugBattlePartyEditorMoveSlot;

    for (gDebugBattlePartyEditorMoveSlot = 0; gDebugBattlePartyEditorMoveSlot < MAX_MON_MOVES; gDebugBattlePartyEditorMoveSlot++)
        DrawDebugBattleMove();

    gDebugBattlePartyEditorMoveSlot = savedMoveSlot;
}

extern const u8 gText_DebugBattleNoHeldItem[];

void DrawDebugBattlePartyField(u8 fieldIndex)
{
    u32 length;

    switch (fieldIndex)
    {
    case 0:
    case 5:
    case 10:
    case 15:
    case 20:
    case 25:
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        FillDebugBattleTextBuffer(0, 8);
#else
        FillDebugBattleTextBuffer(0, 20);
#endif
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        ConvertIntToDecimalStringN(gBattleTextBuff1, gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex], STR_CONV_MODE_LEADING_ZEROS, 3);
// TODO: check other revisions
#if !(ENGLISH && REVISION == 0)
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            422,
            gDebugBattlePartyEditorSide * 32 + 25,
            0);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        gBattleTextBuff1[0] = B_BUFF_EOS;
#endif
        StringAppend(gBattleTextBuff1, gSpeciesNames[gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex]]);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        break;
    case 1:
    case 6:
    case 11:
    case 16:
    case 21:
    case 26:
    case DEBUG_BATTLE_FIELD_TYPE_AND_ENVIRONMENT:
        ConvertIntToDecimalStringN(gBattleTextBuff1, gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex], STR_CONV_MODE_LEADING_ZEROS, 3);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        break;
    case 2:
    case 7:
    case 12:
    case 17:
    case 22:
    case 27:
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        FillDebugBattleTextBuffer(0, 11);
#else
        FillDebugBattleTextBuffer(0, 24);
#endif
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        ConvertIntToDecimalStringN(gBattleTextBuff1, gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex], STR_CONV_MODE_LEADING_ZEROS, 3);
// TODO: check other revisions
#if !(ENGLISH && REVISION == 0)
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            422,
            gDebugBattlePartyEditorSide * 32 + 25,
            0);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        gBattleTextBuff1[0] = B_BUFF_EOS;
#endif
        if (gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex] != 0)
            StringAppend(gBattleTextBuff1, GetItemName(gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex]));
        else
            StringAppend(gBattleTextBuff1, gText_DebugBattleNoHeldItem);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        break;
    case 4:
    case 9:
    case 14:
    case 19:
    case 24:
    case 29:
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        FillDebugBattleTextBuffer(0, 2);
#else
        FillDebugBattleTextBuffer(0, 4);
#endif
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        length = 0;
        switch (gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex])
        {
        case 0:
            gBattleTextBuff1[0] = CHAR_MALE;
            length = 1;
            break;
        case 1:
            gBattleTextBuff1[0] = CHAR_FEMALE;
            length = 1;
            break;
        case 2:
            gBattleTextBuff1[0] = CHAR_MALE;
            gBattleTextBuff1[1] = CHAR_MALE;
            length = 2;
            break;
        case 3:
            gBattleTextBuff1[0] = CHAR_FEMALE;
            gBattleTextBuff1[1] = CHAR_FEMALE;
            length = 2;
            break;
        default:
            gBattleTextBuff1[length] = CHAR_QUESTION_MARK;
            length++;
            break;
        }
        gBattleTextBuff1[length] = B_BUFF_EOS;
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        break;
    case 3:
    case 8:
    case 13:
    case 18:
    case 23:
    case 28:
    default:
        ConvertIntToDecimalStringN(gBattleTextBuff1, gDebugBattlePartyData[gDebugBattlePartyEditorSide][fieldIndex], STR_CONV_MODE_LEADING_ZEROS, 1);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattlePartyFieldData[fieldIndex][0],
            sDebugBattlePartyFieldData[fieldIndex][1],
            sDebugBattlePartyFieldData[fieldIndex][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        break;
    case DEBUG_BATTLE_FIELD_RESET:
    case DEBUG_BATTLE_FIELD_LOAD:
    case DEBUG_BATTLE_FIELD_SAVE:
    case DEBUG_BATTLE_FIELD_MODE:
        break;
    }
}

void DrawDebugBattleMove(void)
{
    u8 fieldIndex = gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5;
    
    if (fieldIndex < PARTY_SIZE * 5)
    {
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        FillDebugBattleTextBuffer(0, 10);
#else
        FillDebugBattleTextBuffer(0, 24);
#endif
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][0],
            sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][1],
            sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        ConvertIntToDecimalStringN(gBattleTextBuff1, gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot], STR_CONV_MODE_LEADING_ZEROS, 3);
// TODO: check other revisions
#if !(ENGLISH && REVISION == 0)
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            422,
            gDebugBattlePartyEditorSide * 32 + 25,
            0);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        gBattleTextBuff1[0] = B_BUFF_EOS;
#endif
        StringAppend(gBattleTextBuff1, gMoveNames[gDebugBattlePartyMoves[gDebugBattlePartyEditorSide][fieldIndex / 5][gDebugBattlePartyEditorMoveSlot]]);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][0],
            sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][1],
            sDebugBattleMoveFieldData[gDebugBattlePartyEditorMoveSlot][2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
    }
}

void DrawDebugBattleAbilities(u8 monRecordOffset)
{
    if (monRecordOffset < PARTY_SIZE * 5)
    {
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        FillDebugBattleTextBuffer(0, 7);
#else
        FillDebugBattleTextBuffer(0, 18);
#endif
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleAbilityFieldData[0],
            sDebugBattleAbilityFieldData[1],
            sDebugBattleAbilityFieldData[2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        StringCopy(gBattleTextBuff1, gAbilityNames[gSpeciesInfo[gDebugBattlePartyData[gDebugBattlePartyEditorSide][monRecordOffset]].abilities[0]]);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleAbilityFieldData[0],
            sDebugBattleAbilityFieldData[1],
            sDebugBattleAbilityFieldData[2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
        FillDebugBattleTextBuffer(0, 7);
#else
        FillDebugBattleTextBuffer(0, 18);
#endif
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleAbilityFieldData[3],
            sDebugBattleAbilityFieldData[4],
            sDebugBattleAbilityFieldData[5]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        StringCopy(gBattleTextBuff1, gAbilityNames[gSpeciesInfo[gDebugBattlePartyData[gDebugBattlePartyEditorSide][monRecordOffset]].abilities[1]]);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleAbilityFieldData[3],
            sDebugBattleAbilityFieldData[4],
            sDebugBattleAbilityFieldData[5]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
    }
    else
    {
        StringCopy(gBattleTextBuff1, gAbilityNames[0]);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleAbilityFieldData[0],
            sDebugBattleAbilityFieldData[1],
            sDebugBattleAbilityFieldData[2]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gBattleTextBuff1,
            sDebugBattleAbilityFieldData[3],
            sDebugBattleAbilityFieldData[4],
            sDebugBattleAbilityFieldData[5]);
        Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
    }
}

void DrawDebugBattleModeValue(void)
{
    ConvertIntToDecimalStringN(gBattleTextBuff1, gDebugBattlePartyData[0][DEBUG_BATTLE_FIELD_MODE], STR_CONV_MODE_LEFT_ALIGN, 1);
    Text_InitWindow(
        &gDebugBattlePartyEditorWindow,
        gBattleTextBuff1,
        sDebugBattlePartyFieldData[31][0],
        sDebugBattlePartyFieldData[31][1],
        sDebugBattlePartyFieldData[31][2]);
    Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
}

// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
extern const u8 gText_DebugBattleSceneOn[];
extern const u8 gText_DebugBattleSceneOff[];
extern const u8 gText_DebugBattleSoundMono[];
extern const u8 gText_DebugBattleSoundStereo[];
#endif

void debug_ShowCurrentAnimAudioOptions(void)
{
// TODO: check other revisions
#if (ENGLISH && REVISION == 0)
    if (gSaveBlock2.optionsBattleSceneOff)
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gText_DebugBattleSceneOff,
            418,
            gDebugBattlePartyEditorSide * 32 + 21,
            0);
    else
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gText_DebugBattleSceneOn,
            418,
            gDebugBattlePartyEditorSide * 32 + 21,
            0);
    Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);

    if (gSaveBlock2.optionsSound)
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gText_DebugBattleSoundStereo,
            422,
            gDebugBattlePartyEditorSide * 32 + 24,
            0);
    else
        Text_InitWindow(
            &gDebugBattlePartyEditorWindow,
            gText_DebugBattleSoundMono,
            422,
            gDebugBattlePartyEditorSide * 32 + 24,
            0);
    Text_PrintWindowToEnd(&gDebugBattlePartyEditorWindow);
#endif
}

extern const u32 gDebugBattlePartyCursorTilemapOffsets[][0x23];

// Shows a cursor
void ShowDebugBattlePartyCursor(void)
{
    gSharedMem[gDebugBattlePartyCursorTilemapOffsets[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5]] = 0x6D;
}

// Hides a cursor
void HideDebugBattlePartyCursor(void)
{
    gSharedMem[gDebugBattlePartyCursorTilemapOffsets[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorColumn + gDebugBattlePartyEditorRow * 5]] = 0x81;
}

void ShowDebugBattleMoveCursor(void)
{
	gSharedMem[gDebugBattleMoveCursorTilemapOffsets[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorMoveSlot]] = 0x6D;
}

void HideDebugBattleMoveCursor(void)
{
	gSharedMem[gDebugBattleMoveCursorTilemapOffsets[gDebugBattlePartyEditorSide][gDebugBattlePartyEditorMoveSlot]] = 0x81;
}

void InitDebugFlyingMonSpriteOffsetEditor(void)
{
	s32 i;
	u8 spriteId;
	u8 taskId;

	for (i = 0; i < (NUM_SPECIES - 1); i++)
		gDebugFlyingMonSpriteOffsets[i] = 0;
	SetHBlankCallback(NULL);
	SetVBlankCallback(NULL);
	DmaFill32(3, 0, (void *)VRAM, VRAM_SIZE);
	REG_MOSAIC = 0;
	REG_WIN0H = 0;
	REG_WIN0V = 0;
	REG_WIN1H = 0;
	REG_WIN1V = 0;
	REG_WININ = 0;
	REG_WINOUT = 0;
	Text_LoadWindowTemplate(&gBattleAndEvolutionWindowTemplate);
	ResetPaletteFade();
	gBattle_BG0_X = 0;
	gBattle_BG0_Y = DISPLAY_HEIGHT;
	gBattle_BG1_X = 0;
	gBattle_BG1_Y = 0;
	gBattle_BG2_X = 0;
	gBattle_BG2_Y = 0;
	gBattle_BG3_X = 0;
	gBattle_BG3_Y = 0;
	gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;
	InitBattleBgsVideo();
	LoadBattleTextboxAndBackground();
	ResetSpriteData();
	ResetTasks();
	FreeAllSpritePalettes();
	gReservedSpritePaletteCount = MAX_BATTLERS_COUNT;
	gCurrentMove = 1;
	Text_InitWindowWithTemplate(&gSharedTextWindow, &gBattleAndEvolutionWindowTemplate);
	DecompressPicFromTable_2(
	  &gMonFrontPicTable[gCurrentMove],
	  gMonFrontPicCoords[gCurrentMove].size,
	  gMonFrontPicCoords[gCurrentMove].y_offset,
	  (void *)EWRAM_START,
	  gMonSpriteGfxPtrs[1],
	  gCurrentMove);
	LoadCompressedPalette(gMonPaletteTable[gCurrentMove].data, OBJ_PLTT_ID(1), PLTT_SIZE_4BPP);
	SetMultiuseSpriteTemplateToPokemon(gCurrentMove, 1);
	spriteId = CreateSprite(&gMultiuseSpriteTemplate, 176, 40 + gMonFrontPicCoords[gCurrentMove].y_offset, 40);
	gSprites[spriteId].callback = SpriteCallbackDummy_2;
	gSprites[spriteId].oam.paletteNum = 1;
	REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
	SetHBlankCallback(HBlankCB_DebugFlyingMonSpriteOffsetEditorDummy);
	SetVBlankCallback(VBlankCB_DebugFlyingMonSpriteOffsetEditor);
	m4aMPlayAllStop();
	taskId = CreateTask(Task_DebugFlyingMonSpriteOffsetEditor, 0);
	gTasks[taskId].data[0] = 0;
	gTasks[taskId].data[1] = spriteId;
	SetMainCallback2(CB2_DebugFlyingMonSpriteOffsetEditor);
}

void CB2_DebugFlyingMonSpriteOffsetEditor(void)
{
	AnimateSprites();
	BuildOamBuffer();
	Text_UpdateWindowInBattle(&gSharedTextWindow);
	UpdatePaletteFade();
	RunTasks();
	if (gMain.heldKeys == (SELECT_BUTTON | R_BUTTON))
		SetMainCallback2(CB2_InitDebugBattlePartyEditor);
}

void DrawDebugFlyingMonSpecies(void)
{
    FillDebugBattleTextBuffer(0, 9);
    Text_InitWindow(&gSharedTextWindow, gBattleTextBuff1, 144, 2, 35);
    Text_PrintWindowToEnd(&gSharedTextWindow);
    ConvertIntToDecimalStringN(gBattleTextBuff1, gCurrentMove, STR_CONV_MODE_LEADING_ZEROS, 3);
    gBattleTextBuff1[3] = CHAR_SPACE;
    gBattleTextBuff1[4] = B_BUFF_EOS;
    StringAppend(gBattleTextBuff1, gSpeciesNames[gCurrentMove]);
    Text_InitWindow(&gSharedTextWindow, gBattleTextBuff1, 144, 2, 35);
    Text_PrintWindowToEnd(&gSharedTextWindow);
}

void DrawDebugFlyingMonSpriteOffset(u8 taskId)
{
    FillDebugBattleTextBuffer(0, 7);
    Text_InitWindow(&gSharedTextWindow, gBattleTextBuff1, 162, 2, 37);
    Text_PrintWindowToEnd(&gSharedTextWindow);
    StringCopy(gBattleTextBuff1, gText_DebugFlyingMonHeight);
    ConvertIntToDecimalStringN(gBattleTextBuff1 + 4, gDebugFlyingMonSpriteOffsets[gCurrentMove - 1], STR_CONV_MODE_LEADING_ZEROS, 3);
    Text_InitWindow(&gSharedTextWindow, gBattleTextBuff1, 162, 2, 37);
    Text_PrintWindowToEnd(&gSharedTextWindow);
    gSprites[gTasks[taskId].data[1]].y2 = -gDebugFlyingMonSpriteOffsets[gCurrentMove - 1];
}

void ReloadDebugFlyingMonSprite(u8 taskId)
{
    DecompressPicFromTable_2(
      &gMonFrontPicTable[gCurrentMove],
      gMonFrontPicCoords[gCurrentMove].size,
      gMonFrontPicCoords[gCurrentMove].y_offset,
      (void *)EWRAM_START,
      gMonSpriteGfxPtrs[1],
      gCurrentMove);
    LoadCompressedPalette(gMonPaletteTable[gCurrentMove].data, OBJ_PLTT_ID(1), PLTT_SIZE_4BPP);
    gSprites[gTasks[taskId].data[1]].y = gMonFrontPicCoords[gCurrentMove].y_offset + 40;
    gSprites[gTasks[taskId].data[1]].y2 = -gDebugFlyingMonSpriteOffsets[gCurrentMove - 1];
    StartSpriteAnim(&gSprites[gTasks[taskId].data[1]], 0);
}

void ChangeDebugFlyingMonSpecies(s8 direction, u8 taskId)
{
    do
    {
        gCurrentMove += direction;
        if (gCurrentMove == 0)
            gCurrentMove = (NUM_SPECIES - 1);
        if (gCurrentMove == (NUM_SPECIES - 1))
            gCurrentMove = 1;
    } while (gSpeciesInfo[gCurrentMove].types[0] != TYPE_FLYING && gSpeciesInfo[gCurrentMove].types[1] != TYPE_FLYING);
    DrawDebugFlyingMonSpecies();
    DrawDebugFlyingMonSpriteOffset(taskId);
    ReloadDebugFlyingMonSprite(taskId);
}

void ShowDebugFlyingMonYesNoCursor(u8 choice)
{
    *(u16 *)(BG_SCREEN_ADDR(24) + 0x772 + (choice * 4 + 0) * 0x20) = 1;
    *(u16 *)(BG_SCREEN_ADDR(24) + 0x772 + (choice * 4 + 2) * 0x20) = 2;
}

void HideDebugFlyingMonYesNoCursor(u8 choice)
{
    *(u16 *)(BG_SCREEN_ADDR(24) + 0x772 + (choice * 4 + 0) * 0x20) = 0x1016;
    *(u16 *)(BG_SCREEN_ADDR(24) + 0x772 + (choice * 4 + 2) * 0x20) = 0x1016;
}

void SetDebugFlyingMonEditorMenuState(u8 taskId, u8 returnToHeightEditor)
{
    if (returnToHeightEditor != 0)
    {
        HandleBattleWindow(24, 28, 29, 33, WINDOW_CLEAR);
        DrawDebugFlyingMonSpecies();
        DrawDebugFlyingMonSpriteOffset(taskId);
        ReloadDebugFlyingMonSprite(taskId);
        gTasks[taskId].data[0] = 1;
    }
    else
    {
        HandleBattleWindow(24, 28, 29, 33, FALSE);
        gTasks[taskId].data[0] = 2;
        Text_InitWindow(&gSharedTextWindow, gText_DebugFlyingMonLoadSaveMenu, 656, 26, 29);
        Text_PrintWindowToEnd(&gSharedTextWindow);
        gTasks[taskId].data[3] = 0;
        ShowDebugFlyingMonYesNoCursor(0);
    }
}

void ShowDebugFlyingMonFlashConfirmation(u8 taskId, u8 save)
{
    FillDebugBattleTextBuffer(0, 9);
    Text_InitWindow(&gSharedTextWindow, gBattleTextBuff1, 144, 2, 35);
    Text_PrintWindowToEnd(&gSharedTextWindow);
    FillDebugBattleTextBuffer(0, 7);
    Text_InitWindow(&gSharedTextWindow, gBattleTextBuff1, 162, 2, 37);
    Text_PrintWindowToEnd(&gSharedTextWindow);
    HandleBattleWindow(24, 28, 29, 33, FALSE);
    if (save != 0)
    {
        gTasks[taskId].data[0] = 4;
        Text_InitWindow(&gSharedTextWindow, gText_DebugFlyingMonSaveConfirm, 144, 2, 35);
    }
    else
    {
        gTasks[taskId].data[0] = 3;
        Text_InitWindow(&gSharedTextWindow, gText_DebugFlyingMonLoadConfirm, 144, 2, 35);
    }
    Text_PrintWindowToEnd(&gSharedTextWindow);
    Text_InitWindow(&gSharedTextWindow, gText_BattleYesNoChoice, 656, 26, 29);
    Text_PrintWindowToEnd(&gSharedTextWindow);
    gTasks[taskId].data[3] = 1;
    ShowDebugFlyingMonYesNoCursor(1);
}

void Task_DebugFlyingMonSpriteOffsetEditor(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
    case 0:
        DrawDebugFlyingMonSpecies();
        DrawDebugFlyingMonSpriteOffset(taskId);
        Text_InitWindow(&gSharedTextWindow, gText_DebugFlyingMonEditorMenu, 400, 19, 35);
        Text_PrintWindowToEnd(&gSharedTextWindow);
        gTasks[taskId].data[0]++;
        ActionSelectionCreateCursorAt(gTasks[taskId].data[2], 0);
        break;
    case 1:
        if (JOY_NEW(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            ActionSelectionDestroyCursorAtDummy(gTasks[taskId].data[2]);
            gTasks[taskId].data[2] &= ~2;
            ActionSelectionCreateCursorAt(gTasks[taskId].data[2], 0);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            ActionSelectionDestroyCursorAtDummy(gTasks[taskId].data[2]);
            gTasks[taskId].data[2] |= 2;
            ActionSelectionCreateCursorAt(gTasks[taskId].data[2], 0);
        }
        else if (JOY_NEW(DPAD_LEFT))
        {
            PlaySE(SE_SELECT);
            ActionSelectionDestroyCursorAtDummy(gTasks[taskId].data[2]);
            gTasks[taskId].data[2] &= ~1;
            ActionSelectionCreateCursorAt(gTasks[taskId].data[2], 0);
        }
        else if (JOY_NEW(DPAD_RIGHT))
        {
            PlaySE(SE_SELECT);
            ActionSelectionDestroyCursorAtDummy(gTasks[taskId].data[2]);
            gTasks[taskId].data[2] |= 1;
            ActionSelectionCreateCursorAt(gTasks[taskId].data[2], 0);
        }
        else if (JOY_REPEAT(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            switch (gTasks[taskId].data[2])
            {
            case 0:
                if (gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] < MON_PIC_HEIGHT)
                {
                    gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] += 1;
                    DrawDebugFlyingMonSpriteOffset(taskId);
                }
                break;
            case 1:
                ChangeDebugFlyingMonSpecies(1, taskId);
                break;
            case 2:
                if (gCurrentMove < (NUM_SPECIES - 1))
                    gCurrentMove++;
                else
                    gCurrentMove = 1;
                DrawDebugFlyingMonSpecies();
                DrawDebugFlyingMonSpriteOffset(taskId);
                ReloadDebugFlyingMonSprite(taskId);
                break;
            case 3:
                SetDebugFlyingMonEditorMenuState(taskId, 0);
                break;
            }
        }
        else if (JOY_REPEAT(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            switch (gTasks[taskId].data[2])
            {
            case 0:
                if (gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] > 0)
                {
                    gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] -= 1;
                    DrawDebugFlyingMonSpriteOffset(taskId);
                }
                break;
            case 1:
                ChangeDebugFlyingMonSpecies(-1, taskId);
                break;
            case 2:
                if (gCurrentMove > 1)
                    gCurrentMove--;
                else
                    gCurrentMove = (NUM_SPECIES - 1);
                DrawDebugFlyingMonSpecies();
                DrawDebugFlyingMonSpriteOffset(taskId);
                ReloadDebugFlyingMonSprite(taskId);
                break;
            case 3:
                SetDebugFlyingMonEditorMenuState(taskId, 0);
                break;
            }
        }
        else if (JOY_REPEAT(R_BUTTON))
        {
            PlaySE(SE_SELECT);
            switch (gTasks[taskId].data[2])
            {
            case 0:
                if (gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] < MON_PIC_HEIGHT)
                {
                    gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] += 8;
                    if (gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] > MON_PIC_HEIGHT)
                        gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] = MON_PIC_HEIGHT;
                    DrawDebugFlyingMonSpriteOffset(taskId);
                }
                break;
            case 1:
                ChangeDebugFlyingMonSpecies(1, taskId);
                break;
            case 2:
                if (gCurrentMove + 10 < NUM_SPECIES)
                    gCurrentMove += 10;
                else
                    gCurrentMove -= 400;
                DrawDebugFlyingMonSpecies();
                DrawDebugFlyingMonSpriteOffset(taskId);
                ReloadDebugFlyingMonSprite(taskId);
                break;
            case 3:
                SetDebugFlyingMonEditorMenuState(taskId, 0);
                break;
            }
        }
        else if (JOY_REPEAT(L_BUTTON))
        {
            PlaySE(SE_SELECT);
            switch (gTasks[taskId].data[2])
            {
            case 0:
                if (gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] > 0)
                {
                    if (gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] > 8)
                        gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] -= 8;
                    else
                        gDebugFlyingMonSpriteOffsets[gCurrentMove - 1] = 0;
                    DrawDebugFlyingMonSpriteOffset(taskId);
                }
                break;
            case 1:
                ChangeDebugFlyingMonSpecies(-1, taskId);
                break;
            case 2:
                if (gCurrentMove - 10 > 1)
                    gCurrentMove -= 10;
                else
                    gCurrentMove += 400;
                DrawDebugFlyingMonSpecies();
                DrawDebugFlyingMonSpriteOffset(taskId);
                ReloadDebugFlyingMonSprite(taskId);
                break;
            case 3:
                SetDebugFlyingMonEditorMenuState(taskId, 0);
                break;
            }
        }
        break;
    case 2:
        if (JOY_NEW(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            HideDebugFlyingMonYesNoCursor(gTasks[taskId].data[3]);
            gTasks[taskId].data[3] = 0;
            ShowDebugFlyingMonYesNoCursor(0);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            HideDebugFlyingMonYesNoCursor(gTasks[taskId].data[3]);
            gTasks[taskId].data[3] = 1;
            ShowDebugFlyingMonYesNoCursor(1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            ShowDebugFlyingMonFlashConfirmation(taskId, gTasks[taskId].data[3]);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            asm("");
            SetDebugFlyingMonEditorMenuState(taskId, 1);
        }
        return;
    case 3:
        if (JOY_NEW(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            HideDebugFlyingMonYesNoCursor(gTasks[taskId].data[3]);
            gTasks[taskId].data[3] = 0;
            ShowDebugFlyingMonYesNoCursor(0);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            HideDebugFlyingMonYesNoCursor(gTasks[taskId].data[3]);
            gTasks[taskId].data[3] = 1;
            ShowDebugFlyingMonYesNoCursor(1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (gTasks[taskId].data[3] == 0)
                ReadDebugDataFromFlash(31, gDebugFlyingMonSpriteOffsets, (NUM_SPECIES - 1));
            SetDebugFlyingMonEditorMenuState(taskId, 1);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            SetDebugFlyingMonEditorMenuState(taskId, 1);
        }
        break;
    case 4:
        if (JOY_NEW(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            HideDebugFlyingMonYesNoCursor(gTasks[taskId].data[3]);
            gTasks[taskId].data[3] = 0;
            ShowDebugFlyingMonYesNoCursor(0);
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            HideDebugFlyingMonYesNoCursor(gTasks[taskId].data[3]);
            gTasks[taskId].data[3] = 1;
            ShowDebugFlyingMonYesNoCursor(1);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (gTasks[taskId].data[3] == 0)
                WriteDebugDataToFlash(31, gDebugFlyingMonSpriteOffsets, (NUM_SPECIES - 1));
            SetDebugFlyingMonEditorMenuState(taskId, 1);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            SetDebugFlyingMonEditorMenuState(taskId, 1);
        }
        break;
    }
}

u8 IsDebugFlashUnavailable(void)
{
    if (IdentifyFlash() == 0)
        return 0;
    else
        return 1;
}

u32 ProgramDebugFlashSectors(u16 sectorNum, u8 *src, u32 size)
{
    while (1)
    {
        if (ProgramFlashSectorAndVerify(sectorNum, src) != 0)
            return 0;
        if (size <= SECTOR_SIZE)
            break;
        size -= SECTOR_SIZE;
        src += SECTOR_SIZE;
        sectorNum++;
    }
    return 1;
}

u32 WriteDebugDataToFlash(u8 sectorNum, void *src, u32 size)
{
    u32 result;

    if (IsDebugFlashUnavailable() != 0)
        return 0;
    m4aSoundVSyncOff();
    result = ProgramDebugFlashSectors(sectorNum, src, size);
    m4aSoundVSyncOn();
    return result;
}

void ReadDebugDataFromFlash(u8 sectorNum, void *dest, u32 size)
{
    if (IsDebugFlashUnavailable() == 0)
        ReadFlash(sectorNum, 0, dest, size);
}
#endif

#define sBattler   data[0]
#define sSpeciesId data[2]

void SpriteCB_WildMon(struct Sprite *sprite)
{
    sprite->callback = SpriteCB_MoveWildMonToRight;
    StartSpriteAnimIfDifferent(sprite, 0);
    BeginNormalPaletteFade(0x00020000, 0, 10, 10, RGB(15, 15, 15));
}

void SpriteCB_MoveWildMonToRight(struct Sprite *sprite)
{
    if ((gIntroSlideFlags & 1) == 0)
    {
        sprite->x2 += 2;
        if (sprite->x2 == 0)
        {
            sprite->callback = SpriteCB_WildMonShowHealthbox;
            PlayCry_Normal(sprite->sSpeciesId, 25);
        }
    }
}

void SpriteCB_WildMonShowHealthbox(struct Sprite *sprite)
{
    if (sprite->animEnded)
    {
        StartHealthboxSlideIn(sprite->sBattler);
        SetHealthboxSpriteVisible(gHealthboxSpriteIds[sprite->sBattler]);
        sprite->callback = SpriteCallbackDummy_2;
        StartSpriteAnimIfDifferent(sprite, 0);
        BeginNormalPaletteFade(0x00020000, 0, 10, 0, RGB(15, 15, 15));
    }
}

void SpriteCallbackDummy_2(struct Sprite *sprite)
{
}

#define sNumFlickers data[3]
#define sDelay       data[4]

void SpriteCB_InitFlicker(struct Sprite *sprite)
{
    sprite->sNumFlickers = 6;
    sprite->sDelay = 1;
    sprite->callback = SpriteCB_Flicker;
}

void SpriteCB_Flicker(struct Sprite *sprite)
{
    sprite->sDelay--;
    if (sprite->sDelay == 0)
    {
        sprite->sDelay = 8;
        sprite->invisible ^= 1;
        sprite->sNumFlickers--;
        if (sprite->sNumFlickers == 0)
        {
            sprite->invisible = FALSE;
            sprite->callback = SpriteCallbackDummy_2;
            gUnknown_03004284 = 0;
        }
    }
}

#undef sNumFlickers
#undef sDelay

void SpriteCB_FaintOpponentMon(struct Sprite *sprite)
{
    u8 battler = sprite->sBattler;
    u16 species;
    u8 yOffset;

    if (gBattleSpriteInfo[battler].transformSpecies != 0)
        species = gBattleSpriteInfo[battler].transformSpecies;
    else
        species = sprite->sSpeciesId;

    GetMonData(&gEnemyParty[gBattlerPartyIndexes[battler]], MON_DATA_PERSONALITY);  // Unused return value

    if (species == SPECIES_UNOWN)
    {
        u32 personalityValue = GetMonData(&gEnemyParty[gBattlerPartyIndexes[battler]], MON_DATA_PERSONALITY);
        u16 unownForm = GET_UNOWN_LETTER(personalityValue);
        u16 unownSpecies;

        if (unownForm == 0)
            unownSpecies = SPECIES_UNOWN;  // Use the A Unown form
        else
            unownSpecies = NUM_SPECIES + unownForm;  // Use one of the other Unown letters

        yOffset = gMonFrontPicCoords[unownSpecies].y_offset;
    }
    else if (species == SPECIES_CASTFORM)
    {
        yOffset = gCastformFrontSpriteCoords[gBattleMonForms[battler]].y_offset;
    }
    else if (species > NUM_SPECIES)
    {
        yOffset = gMonFrontPicCoords[SPECIES_NONE].y_offset;
    }
    else
    {
        yOffset = gMonFrontPicCoords[species].y_offset;
    }

    sprite->data[3] = MON_PIC_HEIGHT / TILE_HEIGHT - yOffset / TILE_HEIGHT;
    sprite->data[4] = 1;
    sprite->callback = SpriteCB_AnimFaintOpponent;
}

void SpriteCB_AnimFaintOpponent(struct Sprite *sprite)
{
    s32 i;
    u8 *dst;

    sprite->data[4]--;
    if (sprite->data[4] == 0)
    {
        sprite->data[4] = 2;
        sprite->y2 += TILE_HEIGHT;
        sprite->data[3]--;
        if (sprite->data[3] < 0)
        {
            FreeSpriteOamMatrix(sprite);
            DestroySprite(sprite);
        }
        else
        {
            dst = (u8 *)gMonSpriteGfxPtrs[GetBattlerPosition(sprite->sBattler)] + (gBattleMonForms[sprite->sBattler] * MON_PIC_SIZE) + (sprite->data[3] * (MON_PIC_WIDTH / TILE_WIDTH * TILE_SIZE_4BPP));
            for (i = 0; i < MON_PIC_WIDTH / TILE_WIDTH * TILE_SIZE_4BPP; i++)
                *(dst++) = 0;
            StartSpriteAnim(sprite, gBattleMonForms[sprite->sBattler]);
        }
    }
}

#undef sBattler
#undef sSpeciesId

void SpriteCB_ShowAsMoveTarget(struct Sprite *sprite)
{
    sprite->data[3] = 8;
    sprite->data[4] = sprite->invisible;
    sprite->callback = SpriteCB_BlinkVisible;
}

static void SpriteCB_BlinkVisible(struct Sprite *sprite)
{
    sprite->data[3]--;
    if (sprite->data[3] == 0)
    {
        sprite->invisible ^= 1;
        sprite->data[3] = 8;
    }
}

void SpriteCB_HideAsMoveTarget(struct Sprite *sprite)
{
    sprite->invisible = sprite->data[4];
    sprite->data[4] = FALSE;
    sprite->callback = SpriteCallbackDummy_2;
}

void SpriteCB_BattleSpriteStartSlideLeft(struct Sprite *sprite)
{
    sprite->callback = SpriteCB_BattleSpriteSlideLeft;
}

static void SpriteCB_BattleSpriteSlideLeft(struct Sprite *sprite)
{
    if ((gIntroSlideFlags & 1) == 0)
    {
        sprite->x2 -= 2;
        if (sprite->x2 == 0)
        {
            sprite->callback = SpriteCB_Idle;
            sprite->data[1] = 0;
        }
    }
}

void SetIdleSpriteCallback(struct Sprite *sprite)
{
    sprite->callback = SpriteCB_Idle;
}

static void SpriteCB_Idle(struct Sprite *sprite)
{
}

#define sSpeedX data[1]
#define sSpeedY data[2]

void SpriteCB_FaintSlideAnim(struct Sprite *sprite)
{
    if ((gIntroSlideFlags & 1) == 0)
    {
        sprite->x2 += sprite->sSpeedX;
        sprite->y2 += sprite->sSpeedY;
    }
}

#undef sSpeedX
#undef sSpeedY

#define sSinIndex        data[0]
#define sDelta           data[1]
#define sAmplitude       data[2]
#define sBouncerSpriteId data[3]
#define sWhich           data[4]

void DoBounceEffect(u8 battler, u8 which, s8 delta, s8 amplitude)
{
    u8 invisibleSpriteId;
    u8 bouncerSpriteId;

    if (which)
    {
        if (gBattleHealthBoxInfo[battler].healthboxIsBouncing)
            return;
    }
    else
    {
        if (gBattleHealthBoxInfo[battler].battlerIsBouncing)
            return;
    }

    invisibleSpriteId = CreateInvisibleSpriteWithCallback(SpriteCB_BounceEffect);
    if (which == BOUNCE_HEALTHBOX)
    {
        bouncerSpriteId = gHealthboxSpriteIds[battler];
        gBattleHealthBoxInfo[battler].healthboxBounceSpriteId = invisibleSpriteId;
        gBattleHealthBoxInfo[battler].healthboxIsBouncing = TRUE;
        gSprites[invisibleSpriteId].sSinIndex = 0x80;
    }
    else
    {
        bouncerSpriteId = gBattlerSpriteIds[battler];
        gBattleHealthBoxInfo[battler].battlerBounceSpriteId = invisibleSpriteId;
        gBattleHealthBoxInfo[battler].battlerIsBouncing = TRUE;
        gSprites[invisibleSpriteId].sSinIndex = 0xC0;
    }
    gSprites[invisibleSpriteId].sDelta = delta;
    gSprites[invisibleSpriteId].sAmplitude = amplitude;
    gSprites[invisibleSpriteId].sBouncerSpriteId = bouncerSpriteId;
    gSprites[invisibleSpriteId].sWhich = which;
    gSprites[bouncerSpriteId].x2 = 0;
    gSprites[bouncerSpriteId].y2 = 0;
}

void EndBounceEffect(u8 battler, u8 which)
{
    u8 bouncerSpriteId;

    if (which == BOUNCE_HEALTHBOX)
    {
        if (!gBattleHealthBoxInfo[battler].healthboxIsBouncing)
            return;
        bouncerSpriteId = gSprites[gBattleHealthBoxInfo[battler].healthboxBounceSpriteId].sBouncerSpriteId;
        DestroySprite(&gSprites[gBattleHealthBoxInfo[battler].healthboxBounceSpriteId]);
        gBattleHealthBoxInfo[battler].healthboxIsBouncing = FALSE;
    }
    else
    {
        if (!gBattleHealthBoxInfo[battler].battlerIsBouncing)
            return;
        bouncerSpriteId = gSprites[gBattleHealthBoxInfo[battler].battlerBounceSpriteId].sBouncerSpriteId;
        DestroySprite(&gSprites[gBattleHealthBoxInfo[battler].battlerBounceSpriteId]);
        gBattleHealthBoxInfo[battler].battlerIsBouncing = FALSE;
    }
    gSprites[bouncerSpriteId].x2 = 0;
    gSprites[bouncerSpriteId].y2 = 0;
}

void SpriteCB_BounceEffect(struct Sprite *sprite)
{
    u8 bouncerSpriteId = sprite->sBouncerSpriteId;
    s32 index;

    if (sprite->sWhich == BOUNCE_HEALTHBOX)
        index = sprite->sSinIndex;
    else
        index = sprite->sSinIndex;

    gSprites[bouncerSpriteId].y2 = Sin(index, sprite->sAmplitude) + sprite->sAmplitude;
    sprite->sSinIndex = (sprite->sSinIndex + sprite->sDelta) & 0xFF;
}

#undef sSinIndex
#undef sDelta
#undef sAmplitude
#undef sBouncerSpriteId
#undef sWhich

void BeginBattleIntroDummy(void)
{
}

void BeginBattleIntro(void)
{
    BattleStartClearSetData();
    gBattleCommunication[1] = 0;
    gBattleMainFunc = BattleIntroGetMonsData;
}

#if DEBUG
void DebugAutoAdvancePlayerBattleAction(void)
{
    if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
    {
        switch (gBattleStruct->debugAutoActionState)
        {
        case 0:
            if (gBattlerControllerFuncs[gActiveBattler] == HandleInputChooseAction)
                gBattleStruct->debugAutoActionState++;
            break;
        case 1:
            gMain.heldKeys = A_BUTTON;
            gMain.newKeys = A_BUTTON;
            gBattleStruct->debugAutoActionState++;
            gBattleStruct->debugAutoActionDelay = 0x80;
            break;
        case 2:
            gBattleStruct->debugAutoActionDelay--;
            if (gBattleStruct->debugAutoActionDelay == 0)
            {
                gMain.heldKeys = A_BUTTON;
                gMain.newKeys = A_BUTTON;
                gBattleStruct->debugAutoActionState++;
                gBattleStruct->debugAutoActionDelay = 0x80;
            }
            break;
        case 3:
            gBattleStruct->debugAutoActionDelay--;
            if (gBattleStruct->debugAutoActionDelay == 0)
            {
                gMain.heldKeys = A_BUTTON;
                gMain.newKeys = A_BUTTON;
                gBattleStruct->debugAutoActionState++;
            }
            break;
        case 4:
            gBattleStruct->debugAutoActionState = 0;
            break;
        }
    }
}
#endif

static void BattleMainCB1(void)
{
#if DEBUG
    if (gDebugBattleFlags & BATTLE_DEBUG_AUTO_ACTIONS)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            DebugAutoAdvancePlayerBattleAction();
        gBattleMainFunc();
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            gBattlerControllerFuncs[gActiveBattler]();
    }
    else
#endif
    {
        gBattleMainFunc();
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            gBattlerControllerFuncs[gActiveBattler]();
    }
}

static void BattleStartClearSetData(void)
{
    s32 i;
    u32 j;
    u8 *dataPtr;

    TurnValuesCleanUp(FALSE);
    SpecialStatusesClear();

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        gStatuses3[i] = 0;

        dataPtr = (u8 *)&gDisableStructs[i];
        for (j = 0; j < sizeof(struct DisableStruct); j++)
            dataPtr[j] = 0;
        gDisableStructs[i].isFirstTurn = 2;
        sUnusedBattlersArray[i] = 0;
        gLastMoves[i] = MOVE_NONE;
        gLastLandedMoves[i] = MOVE_NONE;
        gLastHitByType[i] = 0;
        gLastResultingMoves[i] = MOVE_NONE;
        gLastHitBy[i] = 0xFF;
        gLockedMoves[i] = MOVE_NONE;
        gLastPrintedMoves[i] = MOVE_NONE;
        eBattleFlagsArr.flags[i] = 0;
    }

    for (i = 0; i < NUM_BATTLE_SIDES; i++)
    {
        gSideStatuses[i] = 0;
        dataPtr = (u8 *)&gSideTimers[i];
        for (j = 0; j < sizeof(struct SideTimer); j++)
            dataPtr[j] = 0;
    }

    gBattlerAttacker = 0;
    gBattlerTarget = 0;
    gBattleWeather = 0;

    dataPtr = (u8 *)&gWishFutureKnock;
    for (i = 0; i < sizeof(struct WishFutureKnock); i++)
        dataPtr[i] = 0;

    gHitMarker = 0;
    if ((gBattleTypeFlags & BATTLE_TYPE_LINK) == 0 && gSaveBlock2.optionsBattleSceneOff == TRUE)
        gHitMarker = HITMARKER_NO_ANIMATIONS;

    gBattleStruct->battleStyle = gSaveBlock2.optionsBattleStyle;

    gMultiHitCounter = 0;
    gBattleOutcome = 0;
    gBattleControllerExecFlags = 0;
    gPaydayMoney = 0;
    (*(u8 *)&B_BATTLESCRIPTS_STACK->size) = 0;
    (*(u8 *)&B_FUNCTION_STACK->size) = 0;

    for (i = 0; i < BATTLE_COMMUNICATION_ENTRIES_COUNT; i++)
        gBattleCommunication[i] = 0;

    gPauseCounterBattle = 0;
    gBattleMoveDamage = 0;
    gIntroSlideFlags = 0;
    gBattleStruct->animTurn = 0;
    gBattleStruct->animTargetsHit = 0;
    gLeveledUpInBattle = 0;
    gAbsentBattlerFlags = 0;
    gBattleStruct->runTries = 0;
    gBattleStruct->safariGoNearCounter = 0;
    gBattleStruct->safariPkblThrowCounter = 0;
    gBattleStruct->safariCatchFactor = gSpeciesInfo[GetMonData(&gEnemyParty[0], MON_DATA_SPECIES)].catchRate * 100 / 1275;
    gBattleStruct->safariEscapeFactor = 3;
    gBattleStruct->wildVictorySong = 0;
    gBattleStruct->moneyMultiplier = 1;

    for (i = 0; i < 8; i++)
    {
        gSharedMem[BSTRUCT_OFF(lastTakenMove)             + i] = 0;
        gSharedMem[BSTRUCT_OFF(usedHeldItems)             + i] = 0;
        gSharedMem[BSTRUCT_OFF(choicedMove)               + i] = 0;
        gSharedMem[BSTRUCT_OFF(changedItems)              + i] = 0;
        gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 0 * 8 + i] = 0;
        gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 1 * 8 + i] = 0;
    }

    gBattleStruct->AI_monToSwitchIntoId[0] = PARTY_SIZE;
    gBattleStruct->AI_monToSwitchIntoId[1] = PARTY_SIZE;

    gBattleStruct->givenExpMons = 0;

    // Reset gBattleResults
    for (i = 0; i < (s32)ARRAY_COUNT(gBattleResults.catchAttempts); i++)
        gBattleResults.catchAttempts[i] = 0;
    gBattleResults.battleTurnCounter = 0;
    gBattleResults.playerFaintCounter = 0;
    gBattleResults.opponentFaintCounter = 0;
    gBattleResults.totalMonSwitchCounter = 0;
    gBattleResults.numHealingItemsUsed = 0;
    gBattleResults.numRevivesUsed = 0;
    gBattleResults.playerMonWasDamaged = 0;
    gBattleResults.usedMasterBall = 0;
    gBattleResults.lastOpponentSpecies = SPECIES_NONE;
    gBattleResults.lastUsedMovePlayer = MOVE_NONE;
    gBattleResults.lastUsedMoveOpponent = MOVE_NONE;
    gBattleResults.playerMon1Species = SPECIES_NONE;
    gBattleResults.playerMon2Species = SPECIES_NONE;
    gBattleResults.caughtMonSpecies = SPECIES_NONE;
    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
    {
        gBattleResults.playerMon1Name[i] = 0;
        gBattleResults.playerMon2Name[i] = 0;
        gBattleResults.caughtMonNick[i] = 0;
    }
#if DEBUG
    gSharedMem[BSTRUCT_OFF(dbgAICycleMoveTracker) + 0] = 0;
    gSharedMem[BSTRUCT_OFF(dbgAICycleMoveTracker) + 1] = 0;
#endif
}

void SwitchInClearSetData(void)
{
    struct DisableStruct disableStructCopy = gDisableStructs[gActiveBattler];
    s32 i;
    u8 *ptr;

    if (gBattleMoves[gCurrentMove].effect != EFFECT_BATON_PASS)
    {
        for (i = 0; i < NUM_BATTLE_STATS; i++)
            gBattleMons[gActiveBattler].statStages[i] = DEFAULT_STAT_STAGE;
        for (i = 0; i < gBattlersCount; i++)
        {
            if ((gBattleMons[i].status2 & STATUS2_ESCAPE_PREVENTION) && gDisableStructs[i].battlerPreventingEscape == gActiveBattler)
                gBattleMons[i].status2 &= ~STATUS2_ESCAPE_PREVENTION;
            if ((gStatuses3[i] & STATUS3_ALWAYS_HITS) && gDisableStructs[i].battlerWithSureHit == gActiveBattler)
            {
                gStatuses3[i] &= ~STATUS3_ALWAYS_HITS;
                gDisableStructs[i].battlerWithSureHit = 0;
            }
        }
    }
    if (gBattleMoves[gCurrentMove].effect == EFFECT_BATON_PASS)
    {
        gBattleMons[gActiveBattler].status2 &= (STATUS2_CONFUSION | STATUS2_FOCUS_ENERGY | STATUS2_SUBSTITUTE | STATUS2_ESCAPE_PREVENTION | STATUS2_CURSED);
        gStatuses3[gActiveBattler] &= (STATUS3_LEECHSEED_BATTLER | STATUS3_LEECHSEED | STATUS3_ALWAYS_HITS | STATUS3_PERISH_SONG | STATUS3_ROOTED | STATUS3_MUDSPORT | STATUS3_WATERSPORT);

        for (i = 0; i < gBattlersCount; i++)
        {
            if (GetBattlerSide(gActiveBattler) != GetBattlerSide(i)
             && (gStatuses3[i] & STATUS3_ALWAYS_HITS) != 0
             && (gDisableStructs[i].battlerWithSureHit == gActiveBattler))
            {
                gStatuses3[i] &= ~STATUS3_ALWAYS_HITS;
                gStatuses3[i] |= STATUS3_ALWAYS_HITS_TURN(2);
            }
        }
    }
    else
    {
        gBattleMons[gActiveBattler].status2 = 0;
        gStatuses3[gActiveBattler] = 0;
    }

    for (i = 0; i < gBattlersCount; i++)
    {
        if (gBattleMons[i].status2 & STATUS2_INFATUATED_WITH(gActiveBattler))
            gBattleMons[i].status2 &= ~STATUS2_INFATUATED_WITH(gActiveBattler);
        if ((gBattleMons[i].status2 & STATUS2_WRAPPED) && gSharedMem[BSTRUCT_OFF(wrappedBy) + i] == gActiveBattler)
            gBattleMons[i].status2 &= ~STATUS2_WRAPPED;
    }

    gActionSelectionCursor[gActiveBattler] = 0;
    gMoveSelectionCursor[gActiveBattler] = 0;

    ptr = (u8 *)&gDisableStructs[gActiveBattler];
    for (i = 0; i < sizeof(struct DisableStruct); i++)
        ptr[i] = 0;

    if (gBattleMoves[gCurrentMove].effect == EFFECT_BATON_PASS)
    {
        gDisableStructs[gActiveBattler].substituteHP = disableStructCopy.substituteHP;
        gDisableStructs[gActiveBattler].battlerWithSureHit = disableStructCopy.battlerWithSureHit;
        gDisableStructs[gActiveBattler].perishSongTimer = disableStructCopy.perishSongTimer;
        gDisableStructs[gActiveBattler].perishSongTimerStartValue = disableStructCopy.perishSongTimerStartValue;
    }

    gDisableStructs[gActiveBattler].isFirstTurn= 2;
    gLastMoves[gActiveBattler] = MOVE_NONE;
    gLastLandedMoves[gActiveBattler] = MOVE_NONE;
    gLastHitByType[gActiveBattler] = 0;
    gLastResultingMoves[gActiveBattler] = MOVE_NONE;
    gLastPrintedMoves[gActiveBattler] = MOVE_NONE;
    gLastHitBy[gActiveBattler] = 0xFF;

    gSharedMem[BSTRUCT_OFF(lastTakenMove)     + 2 * gActiveBattler + 0] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMove)     + 2 * gActiveBattler + 1] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 0] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 1] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 2] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 3] = 0;
    gSharedMem[BSTRUCT_OFF(choicedMove)       + 2 * gActiveBattler + 0] = 0;
    gSharedMem[BSTRUCT_OFF(choicedMove)       + 2 * gActiveBattler + 1] = 0;

    eBattleFlagsArr.flags[gActiveBattler] = 0;

    gCurrentMove = MOVE_NONE;
}

void FaintClearSetData(void)
{
    s32 i;
    u8 *ptr;

    for (i = 0; i < NUM_BATTLE_STATS; i++)
        gBattleMons[gActiveBattler].statStages[i] = DEFAULT_STAT_STAGE;
    gBattleMons[gActiveBattler].status2 = 0;
    gStatuses3[gActiveBattler] = 0;
    for (i = 0; i < gBattlersCount; i++)
    {
        if ((gBattleMons[i].status2 & STATUS2_ESCAPE_PREVENTION) && gDisableStructs[i].battlerPreventingEscape == gActiveBattler)
            gBattleMons[i].status2 &= ~STATUS2_ESCAPE_PREVENTION;
        if (gBattleMons[i].status2 & STATUS2_INFATUATED_WITH(gActiveBattler))
            gBattleMons[i].status2 &= ~STATUS2_INFATUATED_WITH(gActiveBattler);
        if ((gBattleMons[i].status2 & STATUS2_WRAPPED) && gSharedMem[BSTRUCT_OFF(wrappedBy) + i] == gActiveBattler)
            gBattleMons[i].status2 &= ~STATUS2_WRAPPED;
    }
    gActionSelectionCursor[gActiveBattler] = 0;
    gMoveSelectionCursor[gActiveBattler] = 0;

    ptr = (u8 *)&gDisableStructs[gActiveBattler];
    for (i = 0; i < sizeof(struct DisableStruct); i++)
        ptr[i] = 0;
    gProtectStructs[gActiveBattler].protected = FALSE;
    gProtectStructs[gActiveBattler].endured = FALSE;
    gProtectStructs[gActiveBattler].noValidMoves = FALSE;
    gProtectStructs[gActiveBattler].helpingHand = FALSE;
    gProtectStructs[gActiveBattler].bounceMove = FALSE;
    gProtectStructs[gActiveBattler].stealMove = FALSE;
    gProtectStructs[gActiveBattler].flag0Unknown = FALSE;
    gProtectStructs[gActiveBattler].prlzImmobility = FALSE;
    gProtectStructs[gActiveBattler].confusionSelfDmg = FALSE;
    gProtectStructs[gActiveBattler].targetNotAffected = FALSE;
    gProtectStructs[gActiveBattler].chargingTurn = FALSE;
    gProtectStructs[gActiveBattler].fleeType = 0;
    gProtectStructs[gActiveBattler].usedImprisonedMove = FALSE;
    gProtectStructs[gActiveBattler].loveImmobility = FALSE;
    gProtectStructs[gActiveBattler].usedDisabledMove = FALSE;
    gProtectStructs[gActiveBattler].usedTauntedMove = FALSE;
    gProtectStructs[gActiveBattler].flag2Unknown = FALSE;
    gProtectStructs[gActiveBattler].flinchImmobility = FALSE;
    gProtectStructs[gActiveBattler].notFirstStrike = FALSE;

    gDisableStructs[gActiveBattler].isFirstTurn= 2;
    gLastMoves[gActiveBattler] = MOVE_NONE;
    gLastLandedMoves[gActiveBattler] = MOVE_NONE;
    gLastHitByType[gActiveBattler] = 0;
    gLastResultingMoves[gActiveBattler] = MOVE_NONE;
    gLastPrintedMoves[gActiveBattler] = MOVE_NONE;
    gLastHitBy[gActiveBattler] = 0xFF;

    gSharedMem[BSTRUCT_OFF(choicedMove) + 2 * gActiveBattler + 0] = 0;
    gSharedMem[BSTRUCT_OFF(choicedMove) + 2 * gActiveBattler + 1] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMove) + 2 * gActiveBattler + 0] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMove) + 2 * gActiveBattler + 1] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 0] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 1] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 2] = 0;
    gSharedMem[BSTRUCT_OFF(lastTakenMoveFrom) + 4 * gActiveBattler + 3] = 0;

    eBattleFlagsArr.flags[gActiveBattler] = 0;

    gBattleMons[gActiveBattler].types[0] = gSpeciesInfo[gBattleMons[gActiveBattler].species].types[0];
    gBattleMons[gActiveBattler].types[1] = gSpeciesInfo[gBattleMons[gActiveBattler].species].types[1];
}

static void BattleIntroGetMonsData(void)
{
    switch (gBattleCommunication[MULTIUSE_STATE])
    {
    case 0:
        gActiveBattler = gBattleCommunication[1];
        BtlController_EmitGetMonData(B_COMM_TO_CONTROLLER, REQUEST_ALL_BATTLE, 0);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattleCommunication[MULTIUSE_STATE]++;
        break;
    case 1:
        if (gBattleControllerExecFlags == 0)
        {
            gBattleCommunication[1]++;
            if (gBattleCommunication[1] == gBattlersCount)
                gBattleMainFunc = BattleIntroPrepareBackgroundSlide;
            else
                gBattleCommunication[MULTIUSE_STATE] = 0;
        }
        break;
    }
}

static void BattleIntroPrepareBackgroundSlide(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        BtlController_EmitIntroSlide(B_COMM_TO_CONTROLLER, gBattleEnvironment);
        MarkBattlerForControllerExec(gActiveBattler);
        gBattleMainFunc = BattleIntroDrawTrainersOrMonsSprites;
        gBattleCommunication[MULTIUSE_STATE] = 0;
        gBattleCommunication[1] = 0;
    }
}

void BattleIntroDrawTrainersOrMonsSprites(void)
{
    u8 *ptr;
    s32 i;

    if (gBattleControllerExecFlags == 0)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if ((gBattleTypeFlags & BATTLE_TYPE_SAFARI)
             && GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
            {
                ptr = (u8 *)&gBattleMons[gActiveBattler];
                for (i = 0; i < sizeof(struct BattlePokemon); i++)
                    ptr[i] = 0;
            }
            else
            {
                u16 *hpOnSwitchout;

                ptr = (u8 *)&gBattleMons[gActiveBattler];
                for (i = 0; i < sizeof(struct BattlePokemon); i++)
                    ptr[i] = gBattleBufferB[gActiveBattler][4 + i];
                gBattleMons[gActiveBattler].types[0] = gSpeciesInfo[gBattleMons[gActiveBattler].species].types[0];
                gBattleMons[gActiveBattler].types[1] = gSpeciesInfo[gBattleMons[gActiveBattler].species].types[1];
                gBattleMons[gActiveBattler].ability = GetAbilityBySpecies(gBattleMons[gActiveBattler].species, gBattleMons[gActiveBattler].abilityNum);

                hpOnSwitchout = &gBattleStruct->hpOnSwitchout[GetBattlerSide(gActiveBattler)];
                *hpOnSwitchout = gBattleMons[gActiveBattler].hp;
                for (i = 0; i < NUM_BATTLE_STATS; i++)
                    gBattleMons[gActiveBattler].statStages[i] = DEFAULT_STAT_STAGE;
                gBattleMons[gActiveBattler].status2 = 0;
            }

            if (GetBattlerPosition(gActiveBattler) == B_POSITION_PLAYER_LEFT)
            {
                BtlController_EmitDrawTrainerPic(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(gActiveBattler);
            }

            if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
            {
                if (GetBattlerPosition(gActiveBattler) == B_POSITION_OPPONENT_LEFT)
                {
                    BtlController_EmitDrawTrainerPic(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
                if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT
                 && !(gBattleTypeFlags & (BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_LINK)))
                    GetSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleMons[gActiveBattler].species), FLAG_SET_SEEN);
            }
            else
            {
                if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT
                 && !(gBattleTypeFlags & (BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_LINK)))
                {
                    GetSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleMons[gActiveBattler].species), FLAG_SET_SEEN);
                    BtlController_EmitLoadMonSprite(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
            }

            if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
            {
                if (GetBattlerPosition(gActiveBattler) == B_POSITION_PLAYER_RIGHT
                 || GetBattlerPosition(gActiveBattler) == B_POSITION_OPPONENT_RIGHT)
                {
                    BtlController_EmitDrawTrainerPic(B_COMM_TO_CONTROLLER);
                    MarkBattlerForControllerExec(gActiveBattler);
                }
            }
        }
        gBattleMainFunc = BattleIntroDrawPartySummaryScreens;
    }
}

void BattleIntroDrawPartySummaryScreens(void)
{
    s32 i;

    if (gBattleControllerExecFlags == 0)
    {
		struct HpAndStatus hpStatus[PARTY_SIZE];

        if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        {
            for (i = 0; i < PARTY_SIZE; i++)
            {
                if (GetMonData(&gEnemyParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE
                 || GetMonData(&gEnemyParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
                {
                    hpStatus[i].hp = HP_EMPTY_SLOT;
                    hpStatus[i].status = 0;
                }
                else
                {
                    hpStatus[i].hp = GetMonData(&gEnemyParty[i], MON_DATA_HP);
                    hpStatus[i].status = GetMonData(&gEnemyParty[i], MON_DATA_STATUS);
                }
            }
            gActiveBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
            BtlController_EmitDrawPartyStatusSummary(B_COMM_TO_CONTROLLER, hpStatus, PARTY_SUMM_SKIP_DRAW_DELAY);
            MarkBattlerForControllerExec(gActiveBattler);

            for (i = 0; i < PARTY_SIZE; i++)
            {
                if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE
                 || GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
                {
                    hpStatus[i].hp = HP_EMPTY_SLOT;
                    hpStatus[i].status = 0;
                }
                else
                {
                    hpStatus[i].hp = GetMonData(&gPlayerParty[i], MON_DATA_HP);
                    hpStatus[i].status = GetMonData(&gPlayerParty[i], MON_DATA_STATUS);
                }
            }
            gActiveBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
            BtlController_EmitDrawPartyStatusSummary(B_COMM_TO_CONTROLLER, hpStatus, PARTY_SUMM_SKIP_DRAW_DELAY);
            MarkBattlerForControllerExec(gActiveBattler);

            gBattleMainFunc = BattleIntroPrintTrainerWantsToBattle;
        }
        else
        {
            // The array gets set here, but nothing is ever done with it.
            // Likely unfinished code.

            for (i = 0; i < PARTY_SIZE; i++)
            {
                if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE
                 || GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG) == SPECIES_EGG)
                {
                    hpStatus[i].hp = HP_EMPTY_SLOT;
                    hpStatus[i].status = 0;
                }
                else
                {
                    hpStatus[i].hp = GetMonData(&gPlayerParty[i], MON_DATA_HP);
                    hpStatus[i].status = GetMonData(&gPlayerParty[i], MON_DATA_STATUS);
                }
            }

            gBattleMainFunc = BattleIntroPrintWildMonAttacked;
        }
    }
}

void BattleIntroPrintTrainerWantsToBattle(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        gActiveBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        PrepareStringBattle(STRINGID_INTROMSG, gActiveBattler);
        gBattleMainFunc = BattleIntroPrintOpponentSendsOut;
    }
}

void BattleIntroPrintWildMonAttacked(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        gBattleMainFunc = BattleIntroPrintPlayerSendsOut;
        PrepareStringBattle(STRINGID_INTROMSG, 0);
    }
}

void BattleIntroPrintOpponentSendsOut(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        PrepareStringBattle(STRINGID_INTROSENDOUT, GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT));
        gBattleMainFunc = BattleIntroOpponentSendsOutMonAnimation;
    }
}

void BattleIntroOpponentSendsOutMonAnimation(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if (GetBattlerPosition(gActiveBattler) == B_POSITION_OPPONENT_LEFT)
            {
                BtlController_EmitIntroTrainerBallThrow(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(gActiveBattler);
            }
            if ((gBattleTypeFlags & BATTLE_TYPE_MULTI)
             && GetBattlerPosition(gActiveBattler) == B_POSITION_OPPONENT_RIGHT)
            {
                BtlController_EmitIntroTrainerBallThrow(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
        gBattleMainFunc = BattleIntroRecordMonsToDex;
    }
}

void BattleIntroRecordMonsToDex(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if (GetBattlerSide(gActiveBattler) == B_SIDE_OPPONENT
             && !(gBattleTypeFlags & (BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_LINK)))
                GetSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleMons[gActiveBattler].species), FLAG_SET_SEEN);
        }
        gBattleMainFunc = BattleIntroPrintPlayerSendsOut;
    }
}

static void UNUSED BattleIntroSkipRecordMonsToDex(void)
{
    if (gBattleControllerExecFlags == 0)
        gBattleMainFunc = BattleIntroPrintPlayerSendsOut;
}

static void BattleIntroPrintPlayerSendsOut(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        if (!(gBattleTypeFlags & BATTLE_TYPE_SAFARI))
            PrepareStringBattle(STRINGID_INTROSENDOUT, GetBattlerAtPosition(B_POSITION_PLAYER_LEFT));
        gBattleMainFunc = BattleIntroPlayerSendsOutMonAnimation;
    }
}

void BattleIntroPlayerSendsOutMonAnimation(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if (GetBattlerPosition(gActiveBattler) == B_POSITION_PLAYER_LEFT)
            {
                BtlController_EmitIntroTrainerBallThrow(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(gActiveBattler);
            }
            if ((gBattleTypeFlags & BATTLE_TYPE_MULTI)
             && GetBattlerPosition(gActiveBattler) == B_POSITION_PLAYER_RIGHT)
            {
                BtlController_EmitIntroTrainerBallThrow(B_COMM_TO_CONTROLLER);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
        gBattleStruct->switchInAbilitiesCounter = 0;
        gBattleStruct->switchInItemsCounter = 0;
        gBattleStruct->overworldWeatherDone = 0;
        gBattleMainFunc = TryDoEventsBeforeFirstTurn;
    }
}

void BattleIntroSwitchInPlayerMons(void)
{
    if (gBattleControllerExecFlags == 0)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
            {
                BtlController_EmitSwitchInAnim(B_COMM_TO_CONTROLLER, gBattlerPartyIndexes[gActiveBattler], 0);
                MarkBattlerForControllerExec(gActiveBattler);
            }
        }
        gBattleStruct->switchInAbilitiesCounter = 0;
        gBattleStruct->switchInItemsCounter = 0;
        gBattleStruct->overworldWeatherDone = 0;
        gBattleMainFunc = TryDoEventsBeforeFirstTurn;
    }
}

void TryDoEventsBeforeFirstTurn(void)
{
    s32 i;
    s32 j;
    u8 effect = 0;

    if (gBattleControllerExecFlags == 0)
    {
        if (gBattleStruct->switchInAbilitiesCounter == 0)
        {
            for (i = 0; i < gBattlersCount; i++)
                gBattlerByTurnOrder[i] = i;
            for (i = 0; i < gBattlersCount - 1; i++)
            {
                for (j = i + 1; j < gBattlersCount; j++)
                {
                    if (GetWhoStrikesFirst(gBattlerByTurnOrder[i], gBattlerByTurnOrder[j], TRUE) != 0)
                        SwapTurnOrder(i, j);
                }
            }
        }
        if (gBattleStruct->overworldWeatherDone == 0 && AbilityBattleEffects(ABILITYEFFECT_ON_SWITCHIN, 0, 0, ABILITYEFFECT_SWITCH_IN_WEATHER, 0) != 0)
        {
            gBattleStruct->overworldWeatherDone = TRUE;
            return;
        }
        while (gBattleStruct->switchInAbilitiesCounter < gBattlersCount)
        {
            if (AbilityBattleEffects(ABILITYEFFECT_ON_SWITCHIN, gBattlerByTurnOrder[gBattleStruct->switchInAbilitiesCounter], 0, 0, 0) != 0)
                effect++;
            gBattleStruct->switchInAbilitiesCounter++;
            if (effect != 0)
                return;
        }
        if (AbilityBattleEffects(ABILITYEFFECT_INTIMIDATE1, 0, 0, 0, 0) != 0)
            return;
        if (AbilityBattleEffects(ABILITYEFFECT_TRACE, 0, 0, 0, 0) != 0)
            return;
        while (gBattleStruct->switchInItemsCounter < gBattlersCount)
        {
            if (ItemBattleEffects(ITEMEFFECT_ON_SWITCH_IN, gBattlerByTurnOrder[gBattleStruct->switchInItemsCounter], 0) != 0)
                effect++;
            gBattleStruct->switchInItemsCounter++;
            if (effect != 0)
                return;
        }
        // Absolutely pointless for-loop that somehow doesn't get optimized out
        for (i = 0; i < gBattlersCount; i++)
            ;
        for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        {
            gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + i] = PARTY_SIZE;
            gChosenActionByBattler[i] = B_ACTION_NONE;
            gChosenMoveByBattler[i] = MOVE_NONE;
        }
        TurnValuesCleanUp(FALSE);
        SpecialStatusesClear();
        gBattleStruct->absentBattlerFlags = gAbsentBattlerFlags;
        gBattleMainFunc = HandleTurnActionSelectionState;
        ResetSentPokesToOpponentValue();
        for (i = 0; i < BATTLE_COMMUNICATION_ENTRIES_COUNT; i++)
            gBattleCommunication[i] = 0;
        for (i = 0; i < gBattlersCount; i++)
            gBattleMons[i].status2 &= ~STATUS2_FLINCHED;
        gBattleStruct->turnEffectsTracker = 0;
        gBattleStruct->turnEffectsBattlerId = 0;
        gBattleStruct->wishPerishSongState = 0;
        gBattleStruct->wishPerishSongBattlerId = 0;
        gBattleStruct->moveendState = 0;
        gBattleStruct->faintedActionsState = 0;
        gBattleStruct->turnCountersTracker = 0;
        gMoveResultFlags = 0;
        gRandomTurnNumber = Random();
    }
}

void HandleEndTurn_ContinueBattle(void)
{
    s32 i;

    if (gBattleControllerExecFlags == 0)
    {
        gBattleMainFunc = BattleTurnPassed;
        for (i = 0; i < BATTLE_COMMUNICATION_ENTRIES_COUNT; i++)
            gBattleCommunication[i] = 0;
        for (i = 0; i < gBattlersCount; i++)
        {
            gBattleMons[i].status2 &= ~STATUS2_FLINCHED;
            if ((gBattleMons[i].status1 & STATUS1_SLEEP) && (gBattleMons[i].status2 & STATUS2_MULTIPLETURNS))
                CancelMultiTurnMoves(i);
        }
        gBattleStruct->turnEffectsTracker = 0;
        gBattleStruct->turnEffectsBattlerId = 0;
        gBattleStruct->wishPerishSongState = 0;
        gBattleStruct->wishPerishSongBattlerId = 0;
        gBattleStruct->turnCountersTracker = 0;
        gMoveResultFlags = 0;
    }
}

void BattleTurnPassed(void)
{
    s32 i;

    TurnValuesCleanUp(TRUE);
    if (gBattleOutcome == 0)
    {
        if (DoFieldEndTurnEffects() != 0)
            return;
        if (DoBattlerEndTurnEffects() != 0)
            return;
    }
    if (HandleFaintedMonActions() != 0)
        return;
    gBattleStruct->faintedActionsState = 0;
    if (HandleWishPerishSongOnTurnEnd() != 0)
        return;
    TurnValuesCleanUp(FALSE);
    gHitMarker &= ~HITMARKER_NO_ATTACKSTRING;
    gHitMarker &= ~HITMARKER_UNABLE_TO_USE_MOVE;
    gHitMarker &= ~HITMARKER_PLAYER_FAINTED;
    gHitMarker &= ~HITMARKER_PASSIVE_HP_UPDATE;
    gBattleStruct->animTurn = 0;
    gBattleStruct->animTargetsHit = 0;
    gBattleStruct->moveendState = 0;
    gBattleMoveDamage = 0;
    gMoveResultFlags = 0;
    for (i = 0; i < 5; i++)
        gBattleCommunication[i] = 0;
    if (gBattleOutcome != 0)
    {
        gCurrentActionFuncId = B_ACTION_FINISHED;
        gBattleMainFunc = RunTurnActionsFunctions;
        return;
    }
    if (gBattleResults.battleTurnCounter < 0xFF)
        gBattleResults.battleTurnCounter++;
    for (i = 0; i < gBattlersCount; i++)
    {
        gChosenActionByBattler[i] = B_ACTION_NONE;
        gChosenMoveByBattler[i] = MOVE_NONE;
    }
    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + i] = PARTY_SIZE;
    gBattleStruct->absentBattlerFlags = gAbsentBattlerFlags;
    gBattleMainFunc = HandleTurnActionSelectionState;
    gRandomTurnNumber = Random();
}

u8 IsRunningFromBattleImpossible(void)
{
    u8 holdEffect;
    u8 side;
    s32 i;

    if (gBattleMons[gActiveBattler].item == ITEM_ENIGMA_BERRY)
        holdEffect = gEnigmaBerries[gActiveBattler].holdEffect;
    else
        holdEffect = GetItemHoldEffect(gBattleMons[gActiveBattler].item);
    gPotentialItemEffectBattler = gActiveBattler;
    if (holdEffect == HOLD_EFFECT_CAN_ALWAYS_RUN)
        return BATTLE_RUN_SUCCESS;
    if (gBattleTypeFlags & BATTLE_TYPE_LINK)
        return BATTLE_RUN_SUCCESS;
    if (gBattleMons[gActiveBattler].ability == ABILITY_RUN_AWAY)
        return BATTLE_RUN_SUCCESS;
    side = GetBattlerSide(gActiveBattler);
    for (i = 0; i < gBattlersCount; i++)
    {
        if (side != GetBattlerSide(i)
         && gBattleMons[i].ability == ABILITY_SHADOW_TAG)
        {
            gBattleStruct->battler = i;
            gLastUsedAbility = gBattleMons[i].ability;
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_PREVENTS_ESCAPE;
            return BATTLE_RUN_FAILURE;
        }
        if (side != GetBattlerSide(i)
         && gBattleMons[gActiveBattler].ability != ABILITY_LEVITATE
         && gBattleMons[gActiveBattler].types[0] != TYPE_FLYING
         && gBattleMons[gActiveBattler].types[1] != TYPE_FLYING
         && gBattleMons[i].ability == ABILITY_ARENA_TRAP)
        {
            gBattleStruct->battler = i;
            gLastUsedAbility = gBattleMons[i].ability;
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_PREVENTS_ESCAPE;
            return BATTLE_RUN_FAILURE;
        }
    }
    i = AbilityBattleEffects(ABILITYEFFECT_CHECK_FIELD_EXCEPT_BATTLER, gActiveBattler, ABILITY_MAGNET_PULL, 0, 0);
    if (i != 0 && (gBattleMons[gActiveBattler].types[0] == TYPE_STEEL || gBattleMons[gActiveBattler].types[1] == TYPE_STEEL))
    {
        gBattleStruct->battler = i - 1;
        gLastUsedAbility = gBattleMons[i - 1].ability;
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_PREVENTS_ESCAPE;
        return BATTLE_RUN_FAILURE;
    }
    if ((gBattleMons[gActiveBattler].status2 & (STATUS2_ESCAPE_PREVENTION | STATUS2_WRAPPED)) || (gStatuses3[gActiveBattler] & STATUS3_ROOTED))
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CANT_ESCAPE;
        return BATTLE_RUN_FORBIDDEN;
    }
    if (gBattleTypeFlags & BATTLE_TYPE_FIRST_BATTLE)
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_DONT_LEAVE_BIRCH;
        return BATTLE_RUN_FORBIDDEN;
    }
    return BATTLE_RUN_SUCCESS;
}

void SwitchPartyOrder(u8 battler)
{
    s32 i;
    u8 partyId1;
    u8 partyId2;

    for (i = 0; i < 3; i++)
        gBattlePartyCurrentOrder[i] = gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + i + battler * 3];
    partyId1 = GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[battler]);
    partyId2 = GetPartyIdFromBattlePartyId(gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + battler]);
    SwitchPartyMonSlots(partyId1, partyId2);
    if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
    {
        for (i = 0; i < 3; i++)
        {
            gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + i + battler * 3] = gBattlePartyCurrentOrder[i];
            gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + i + (battler ^ BIT_FLANK) * 3] =
                gBattlePartyCurrentOrder[i];
        }
    }
    else
    {
        for (i = 0; i < 3; i++)
        {
            gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + i + battler * 3] = gBattlePartyCurrentOrder[i];
        }
    }
}

enum
{
    STATE_BEFORE_ACTION_CHOSEN,
    STATE_WAIT_ACTION_CHOSEN,
    STATE_WAIT_ACTION_CASE_CHOSEN,
    STATE_WAIT_ACTION_CONFIRMED_STANDBY,
    STATE_WAIT_ACTION_CONFIRMED,
    STATE_SELECTION_SCRIPT,
    STATE_WAIT_SET_BEFORE_ACTION,
    STATE_SELECTION_SCRIPT_MAY_RUN
};


void HandleTurnActionSelectionState(void)
{
    u8 position;
    s32 i;

    gBattleCommunication[ACTIONS_CONFIRMED_COUNT] = 0;
    // inverted loop
    //_0801234C
    for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
    {
        position = GetBattlerPosition(gActiveBattler);
        switch (gBattleCommunication[gActiveBattler])
        {
            case STATE_BEFORE_ACTION_CHOSEN:
                gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + gActiveBattler] = PARTY_SIZE;
                if (!(gBattleTypeFlags & BATTLE_TYPE_MULTI)
                    && (position & BIT_FLANK) != B_FLANK_LEFT
                    && !(gBattleStruct->absentBattlerFlags & gBitTable[GetBattlerAtPosition(BATTLE_PARTNER(position))])
                    && gBattleCommunication[GetBattlerAtPosition(BATTLE_PARTNER(position))] != STATE_WAIT_ACTION_CONFIRMED)
                    break;
                //_080123F8
                if (gBattleStruct->absentBattlerFlags & gBitTable[gActiveBattler])
                {
                    gChosenActionByBattler[gActiveBattler] = B_ACTION_NOTHING_FAINTED;
                    if (!(gBattleTypeFlags & BATTLE_TYPE_MULTI))
                        gBattleCommunication[gActiveBattler] = STATE_WAIT_ACTION_CONFIRMED;
                        //_08012454
                    else
                        gBattleCommunication[gActiveBattler] = STATE_WAIT_ACTION_CONFIRMED_STANDBY;
                    break;
                }
                //_08012468
                if ((gBattleMons[gActiveBattler].status2 & STATUS2_MULTIPLETURNS)
                    || (gBattleMons[gActiveBattler].status2 & STATUS2_RECHARGE))
                {
                    gChosenActionByBattler[gActiveBattler] = B_ACTION_USE_MOVE;
                    gBattleCommunication[gActiveBattler] = STATE_WAIT_ACTION_CONFIRMED_STANDBY;
                }
                else
                {
                    BtlController_EmitChooseAction(B_COMM_TO_CONTROLLER, gChosenActionByBattler[0], gBattleBufferB[0][1] | (gBattleBufferB[0][2] << 8));
                    MarkBattlerForControllerExec(gActiveBattler);
                    gBattleCommunication[gActiveBattler]++;
                }
                break;
            case STATE_WAIT_ACTION_CHOSEN:
                if (!(IS_BATTLE_CONTROLLER_ACTIVE_OR_PENDING_SYNC_ANYWHERE(gActiveBattler)))
                {
                    gChosenActionByBattler[gActiveBattler] = gBattleBufferB[gActiveBattler][1];
                    switch (gBattleBufferB[gActiveBattler][1])
                    {
                        case B_ACTION_USE_MOVE:
                            if (AreAllMovesUnusable())
                            {
                                gBattleCommunication[gActiveBattler] = STATE_SELECTION_SCRIPT;
                                gSharedMem[BSTRUCT_OFF(selectionScriptFinished) + gActiveBattler] = FALSE;
                                gSharedMem[BSTRUCT_OFF(stateIdAfterSelScript) + gActiveBattler] = STATE_WAIT_ACTION_CONFIRMED_STANDBY;
                                gSharedMem[BSTRUCT_OFF(moveTarget) + gActiveBattler] = gBattleBufferB[gActiveBattler][3];
                                return;
                            }
                            else if (gDisableStructs[gActiveBattler].encoredMove != MOVE_NONE)
                            {
                                gChosenMoveByBattler[gActiveBattler] = gDisableStructs[gActiveBattler].encoredMove;
                                gBattleCommunication[gActiveBattler] = STATE_WAIT_ACTION_CONFIRMED_STANDBY;
                                return;
                            }
                            else
                            {
                                struct ChooseMoveStruct moveInfo;

                                moveInfo.species = gBattleMons[gActiveBattler].species;
                                moveInfo.monTypes[0] = gBattleMons[gActiveBattler].types[0];
                                moveInfo.monTypes[1] = gBattleMons[gActiveBattler].types[1];

                                for (i = 0; i < MAX_MON_MOVES; i++)
                                {
                                    moveInfo.moves[i] = gBattleMons[gActiveBattler].moves[i];
                                    moveInfo.currentPP[i] = gBattleMons[gActiveBattler].pp[i];
                                    moveInfo.maxPP[i] = CalculatePPWithBonus(
                                        gBattleMons[gActiveBattler].moves[i],
                                        gBattleMons[gActiveBattler].ppBonuses,
                                        i);
                                }

                                BtlController_EmitChooseMove(B_COMM_TO_CONTROLLER, (gBattleTypeFlags & BATTLE_TYPE_DOUBLE) != 0, FALSE, &moveInfo);
                                MarkBattlerForControllerExec(gActiveBattler);
                            }
                            break;
                        case B_ACTION_USE_ITEM:
                            if (gBattleTypeFlags & (BATTLE_TYPE_LINK
                                                    | BATTLE_TYPE_BATTLE_TOWER
                                                    | BATTLE_TYPE_EREADER_TRAINER))
                            {
                                gSelectionBattleScripts[gActiveBattler] = BattleScript_ActionSelectionItemsCantBeUsed;
                                gBattleCommunication[gActiveBattler] = STATE_SELECTION_SCRIPT;
                                gSharedMem[BSTRUCT_OFF(selectionScriptFinished) + gActiveBattler] = FALSE;
                                gSharedMem[BSTRUCT_OFF(stateIdAfterSelScript) + gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                                return;
                            }
                            else
                            {
                                BtlController_EmitChooseItem(B_COMM_TO_CONTROLLER, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                                MarkBattlerForControllerExec(gActiveBattler);
                            }
                            break;
                        case B_ACTION_SWITCH:
                            gSharedMem[BSTRUCT_OFF(battlerPartyIndexes) + gActiveBattler] = gBattlerPartyIndexes[gActiveBattler];
                            if (gBattleMons[gActiveBattler].status2 & (STATUS2_WRAPPED | STATUS2_ESCAPE_PREVENTION)
                                || gStatuses3[gActiveBattler] & STATUS3_ROOTED)
                            {
                                BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, PARTY_ACTION_CANT_SWITCH, PARTY_SIZE, ABILITY_NONE, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                            }
                            else if ((i = ABILITY_ON_OPPOSING_FIELD(gActiveBattler, ABILITY_SHADOW_TAG))
                                     || ((i = ABILITY_ON_OPPOSING_FIELD(gActiveBattler, ABILITY_ARENA_TRAP))
                                         && !IS_BATTLER_OF_TYPE(gActiveBattler, TYPE_FLYING)
                                         && gBattleMons[gActiveBattler].ability != ABILITY_LEVITATE)
                                     || ((i = AbilityBattleEffects(ABILITYEFFECT_CHECK_FIELD_EXCEPT_BATTLER, gActiveBattler, ABILITY_MAGNET_PULL, 0, 0))
                                         && IS_BATTLER_OF_TYPE(gActiveBattler, TYPE_STEEL)))
                            {
                                BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, ((i - 1) << 4) | PARTY_ACTION_ABILITY_PREVENTS, PARTY_SIZE, gLastUsedAbility, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                            }
                            else
                            {
                                if (gActiveBattler == 2 && gChosenActionByBattler[0] == B_ACTION_SWITCH)
                                    BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, PARTY_ACTION_CHOOSE_MON, gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + 0], ABILITY_NONE, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                                else if (gActiveBattler == 3 && gChosenActionByBattler[1] == B_ACTION_SWITCH)
                                    BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, PARTY_ACTION_CHOOSE_MON, gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + 1], ABILITY_NONE, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                                else
                                    BtlController_EmitChoosePokemon(B_COMM_TO_CONTROLLER, PARTY_ACTION_CHOOSE_MON, PARTY_SIZE, ABILITY_NONE, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                            }
                            MarkBattlerForControllerExec(gActiveBattler);
                            break;
                        case B_ACTION_SAFARI_BALL:
                            if (IsPlayerPartyAndPokemonStorageFull())
                            {
                                gSelectionBattleScripts[gActiveBattler] = BattleScript_PrintFullBox;
                                gBattleCommunication[gActiveBattler] = STATE_SELECTION_SCRIPT;
                                gSharedMem[BSTRUCT_OFF(selectionScriptFinished) + gActiveBattler] = FALSE;
                                gSharedMem[BSTRUCT_OFF(stateIdAfterSelScript) + gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                                return;
                            }
                            break;
                        case B_ACTION_SAFARI_POKEBLOCK:
                            BtlController_EmitChooseItem(B_COMM_TO_CONTROLLER, &gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0]);
                            MarkBattlerForControllerExec(gActiveBattler);
                            break;
                        case B_ACTION_CANCEL_PARTNER:
                            gBattleCommunication[gActiveBattler] = STATE_WAIT_SET_BEFORE_ACTION;
                            gBattleCommunication[GetBattlerAtPosition(BATTLE_PARTNER(GetBattlerPosition(gActiveBattler)))] = STATE_BEFORE_ACTION_CHOSEN;
                            BtlController_EmitEndBounceEffect(B_COMM_TO_CONTROLLER);
                            MarkBattlerForControllerExec(gActiveBattler);
                            return;
                    }

                    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER
                             && !(gBattleTypeFlags & (BATTLE_TYPE_LINK))
                             && gBattleBufferB[gActiveBattler][1] == B_ACTION_RUN)
                    {
                        BattleScriptExecute(BattleScript_PrintCantRunFromTrainer);
                        gBattleCommunication[gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                    }
                    else if (IsRunningFromBattleImpossible()
                             && gBattleBufferB[gActiveBattler][1] == B_ACTION_RUN)
                    {
                        gSelectionBattleScripts[gActiveBattler] = BattleScript_PrintCantEscapeFromBattle;
                        gBattleCommunication[gActiveBattler] = STATE_SELECTION_SCRIPT;
                        gSharedMem[BSTRUCT_OFF(selectionScriptFinished) + gActiveBattler] = FALSE;
                        gSharedMem[BSTRUCT_OFF(stateIdAfterSelScript) + gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                        return;
                    }
                    else
                    {
                        gBattleCommunication[gActiveBattler]++;
                    }
                }
                break;
            case STATE_WAIT_ACTION_CASE_CHOSEN:
                if (!(IS_BATTLE_CONTROLLER_ACTIVE_OR_PENDING_SYNC_ANYWHERE(gActiveBattler)))
                {
                    switch (gChosenActionByBattler[gActiveBattler])
                    {
                        case B_ACTION_USE_MOVE:
                            switch (gBattleBufferB[gActiveBattler][1])
                            {
                                case B_ACTION_RUN:
                                case B_ACTION_SAFARI_WATCH_CAREFULLY:
                                case B_ACTION_SAFARI_BALL:
                                case B_ACTION_SAFARI_POKEBLOCK:
                                case B_ACTION_SAFARI_GO_NEAR:
                                case B_ACTION_SAFARI_RUN:
                                case B_ACTION_WALLY_THROW:
                                    gChosenActionByBattler[gActiveBattler] = gBattleBufferB[gActiveBattler][1];
                                    return;
                                default:
                                    if ((gBattleBufferB[gActiveBattler][2] | (gBattleBufferB[gActiveBattler][3] << 8)) == 0xFFFF)
                                    {
                                        gBattleCommunication[gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                                    }
                                    else if (TrySetCantSelectMoveBattleScript())
                                    {
                                        gBattleCommunication[gActiveBattler] = STATE_SELECTION_SCRIPT;
                                        gSharedMem[BSTRUCT_OFF(selectionScriptFinished) + gActiveBattler] = FALSE;
                                        gBattleBufferB[gActiveBattler][1] = 0;
                                        gSharedMem[BSTRUCT_OFF(stateIdAfterSelScript) + gActiveBattler] = STATE_WAIT_ACTION_CHOSEN;
                                        return;
                                    }
                                    else
                                    {
                                        gSharedMem[BSTRUCT_OFF(chosenMovePositions) + gActiveBattler] = gBattleBufferB[gActiveBattler][2];
                                        gChosenMoveByBattler[gActiveBattler] = gBattleMons[gActiveBattler].moves[gSharedMem[BSTRUCT_OFF(chosenMovePositions) + gActiveBattler]];
                                        gSharedMem[BSTRUCT_OFF(moveTarget) + gActiveBattler] = gBattleBufferB[gActiveBattler][3];
                                        gBattleCommunication[gActiveBattler]++;
                                    }
                                    break;
                            }
                            break;
                        case B_ACTION_USE_ITEM:
                            if ((gBattleBufferB[gActiveBattler][1] | (gBattleBufferB[gActiveBattler][2] << 8)) == 0)
                            {
                                gBattleCommunication[gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                            }
                            else
                            {
                                gLastUsedItem = (gBattleBufferB[gActiveBattler][1] | (gBattleBufferB[gActiveBattler][2] << 8));
                                gBattleCommunication[gActiveBattler]++;
                            }
                            break;
                        case B_ACTION_SWITCH:
                            if (gBattleBufferB[gActiveBattler][1] == PARTY_SIZE)
                            {
                                gBattleCommunication[gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                            }
                            else
                            {
                                gSharedMem[BSTRUCT_OFF(monToSwitchIntoId) + gActiveBattler] = gBattleBufferB[gActiveBattler][1];

                                if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
                                {
                                    gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0] &= 0xF;
                                    gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 0] |= (gBattleBufferB[gActiveBattler][2] & 0xF0);
                                    gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * gActiveBattler + 1] = gBattleBufferB[gActiveBattler][3];

                                    gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * (gActiveBattler ^ BIT_FLANK) + 0] &= (0xF0);
                                    gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * (gActiveBattler ^ BIT_FLANK) + 0] |= (gBattleBufferB[gActiveBattler][2] & 0xF0) >> 4;
                                    gSharedMem[BSTRUCT_OFF(battlerPartyOrders) + 3 * (gActiveBattler ^ BIT_FLANK) + 2] = gBattleBufferB[gActiveBattler][3];
                                }
                                gBattleCommunication[gActiveBattler]++;
                            }
                            break;
                        case B_ACTION_RUN:
                            gHitMarker |= HITMARKER_RUN;
                            gBattleCommunication[gActiveBattler]++;
                            break;
                        case B_ACTION_SAFARI_WATCH_CAREFULLY:
                            gBattleCommunication[gActiveBattler]++;
                            break;
                        case B_ACTION_SAFARI_BALL:
                            gBattleCommunication[gActiveBattler]++;
                            break;
                        case B_ACTION_SAFARI_POKEBLOCK:
                            if ((gBattleBufferB[gActiveBattler][1] | (gBattleBufferB[gActiveBattler][2] << 8)) != 0)
                            {
                                gBattleCommunication[gActiveBattler]++;
                            }
                            else
                            {
                                gBattleCommunication[gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                            }
                            break;
                        case B_ACTION_SAFARI_GO_NEAR:
                            gBattleCommunication[gActiveBattler]++;
                            break;
                        case B_ACTION_SAFARI_RUN:
                            gHitMarker |= HITMARKER_RUN;
                            gBattleCommunication[gActiveBattler]++;
                            break;
                        case B_ACTION_WALLY_THROW:
                            gBattleCommunication[gActiveBattler]++;
                            break;
                    }
                }
                break;
            case STATE_WAIT_ACTION_CONFIRMED_STANDBY:
                if (!(IS_BATTLE_CONTROLLER_ACTIVE_OR_PENDING_SYNC_ANYWHERE(gActiveBattler)))
                {
                    if (((gBattleTypeFlags & (BATTLE_TYPE_MULTI | BATTLE_TYPE_DOUBLE)) != BATTLE_TYPE_DOUBLE)
                        || (position & BIT_FLANK) != B_FLANK_LEFT
                        || (gBattleStruct->absentBattlerFlags & gBitTable[GetBattlerAtPosition(position ^ BIT_FLANK)]))
                    {
                        BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_MSG_STOP_BOUNCE);
                    }
                    else
                    {
                        BtlController_EmitLinkStandbyMsg(B_COMM_TO_CONTROLLER, LINK_STANDBY_STOP_BOUNCE_ONLY);
                    }
                    MarkBattlerForControllerExec(gActiveBattler);
                    gBattleCommunication[gActiveBattler]++;
                }
                break;
            case STATE_WAIT_ACTION_CONFIRMED:
                if (!(IS_BATTLE_CONTROLLER_ACTIVE_OR_PENDING_SYNC_ANYWHERE(gActiveBattler)))
                {
                    gBattleCommunication[ACTIONS_CONFIRMED_COUNT]++;
                }
                break;
            case STATE_SELECTION_SCRIPT:
                if (gSharedMem[BSTRUCT_OFF(selectionScriptFinished) + gActiveBattler])
                {
                    gBattleCommunication[gActiveBattler] = gSharedMem[BSTRUCT_OFF(stateIdAfterSelScript) + gActiveBattler];
                }
                else
                {
                    gBattlerAttacker = gActiveBattler;
                    gBattlescriptCurrInstr = gSelectionBattleScripts[gActiveBattler];
                    if (!(IS_BATTLE_CONTROLLER_ACTIVE_OR_PENDING_SYNC_ANYWHERE(gActiveBattler)))
                    {
                        gBattleScriptingCommandsTable[gBattlescriptCurrInstr[0]]();
                    }
                    gSelectionBattleScripts[gActiveBattler] = gBattlescriptCurrInstr;
                }
                break;
            case STATE_WAIT_SET_BEFORE_ACTION:
                if (!(IS_BATTLE_CONTROLLER_ACTIVE_OR_PENDING_SYNC_ANYWHERE(gActiveBattler)))
                {
                    gBattleCommunication[gActiveBattler] = STATE_BEFORE_ACTION_CHOSEN;
                }
                break;
        }
    }

    // Check if everyone chose actions.
    if (gBattleCommunication[ACTIONS_CONFIRMED_COUNT] == gBattlersCount)
    {
        gBattleMainFunc = SetActionsAndBattlersTurnOrder;
    }
}

void SwapTurnOrder(u8 id1, u8 id2)
{
    int temp;

    temp = gActionsByTurnOrder[id1];
    gActionsByTurnOrder[id1] = gActionsByTurnOrder[id2];
    gActionsByTurnOrder[id2] = temp;

    temp = gBattlerByTurnOrder[id1];
    gBattlerByTurnOrder[id1] = gBattlerByTurnOrder[id2];
    gBattlerByTurnOrder[id2] = temp;
}

// Determines which of the two given mons will strike first in a battle.
// Returns:
// 0 = first mon moves first
// 1 = second mon moves first
// 2 = second mon moves first because it won a 50/50 roll
u8 GetWhoStrikesFirst(u8 battler1, u8 battler2, bool8 ignoreChosenMoves)
{
    int speedMultiplierBattler1, speedMultiplierBattler2;
    u32 speedBattler1, speedBattler2;
    u8 holdEffect;
    u8 holdEffectParam;
    u16 moveBattler1;
    u16 moveBattler2;
    u8 strikesFirst = 0;

    // Check for abilities that boost speed in weather.
    if (WEATHER_HAS_EFFECT)
    {
        if ((gBattleMons[battler1].ability == ABILITY_SWIFT_SWIM && (gBattleWeather & B_WEATHER_RAIN))
            || (gBattleMons[battler1].ability == ABILITY_CHLOROPHYLL && (gBattleWeather & B_WEATHER_SUN)))
            speedMultiplierBattler1 = 2;
        else
            speedMultiplierBattler1 = 1;

        if ((gBattleMons[battler2].ability == ABILITY_SWIFT_SWIM && (gBattleWeather & B_WEATHER_RAIN))
            || (gBattleMons[battler2].ability == ABILITY_CHLOROPHYLL && (gBattleWeather & B_WEATHER_SUN)))
            speedMultiplierBattler2 = 2;
        else
            speedMultiplierBattler2 = 1;
    }
    else
    {
        speedMultiplierBattler1 = 1;
        speedMultiplierBattler2 = 1;
    }

    // Calculate adjusted speed for first mon.
    speedBattler1 = (gBattleMons[battler1].speed * speedMultiplierBattler1)
        * gStatStageRatios[gBattleMons[battler1].statStages[STAT_SPEED]][0] / gStatStageRatios[gBattleMons[battler1].statStages[STAT_SPEED]][1];

    if (gBattleMons[battler1].item == ITEM_ENIGMA_BERRY)
    {
        holdEffect = gEnigmaBerries[battler1].holdEffect;
        holdEffectParam = gEnigmaBerries[battler1].holdEffectParam;
    }
    else
    {
        holdEffect = GetItemHoldEffect(gBattleMons[battler1].item);
        holdEffectParam = GetItemHoldEffectParam(gBattleMons[battler1].item);
    }

    // Only give badge speed boost to the player's mon.
    if (!(gBattleTypeFlags & BATTLE_TYPE_LINK) && FlagGet(FLAG_BADGE03_GET) && GetBattlerSide(battler1) == B_SIDE_PLAYER)
        speedBattler1 = (speedBattler1 * 110) / 100;

    if (holdEffect == HOLD_EFFECT_MACHO_BRACE)
        speedBattler1 /= 2;

    if (gBattleMons[battler1].status1 & STATUS1_PARALYSIS)
        speedBattler1 /= 4;

    if (holdEffect == HOLD_EFFECT_QUICK_CLAW && gRandomTurnNumber < (holdEffectParam * 0xFFFF) / 100)
        speedBattler1 = UINT_MAX;

    // Calculate adjusted speed for second mon.
    speedBattler2 = gBattleMons[battler2].speed * speedMultiplierBattler2
        * gStatStageRatios[gBattleMons[battler2].statStages[STAT_SPEED]][0] / gStatStageRatios[gBattleMons[battler2].statStages[STAT_SPEED]][1];

    if (gBattleMons[battler2].item == ITEM_ENIGMA_BERRY)
    {
        holdEffect = gEnigmaBerries[battler2].holdEffect;
        holdEffectParam = gEnigmaBerries[battler2].holdEffectParam;
    }
    else
    {
        holdEffect = GetItemHoldEffect(gBattleMons[battler2].item);
        holdEffectParam = GetItemHoldEffectParam(gBattleMons[battler2].item);
    }

    // Only give badge speed boost to the player's mon.
    if (!(gBattleTypeFlags & BATTLE_TYPE_LINK) && FlagGet(FLAG_BADGE03_GET) && GetBattlerSide(battler2) == B_SIDE_PLAYER)
    {
        speedBattler2 = (speedBattler2 * 110) / 100;
    }

    if (holdEffect == HOLD_EFFECT_MACHO_BRACE)
        speedBattler2 /= 2;

    if (gBattleMons[battler2].status1 & STATUS1_PARALYSIS)
        speedBattler2 /= 4;

    if (holdEffect == HOLD_EFFECT_QUICK_CLAW && gRandomTurnNumber < (holdEffectParam * 0xFFFF) / 100)
        speedBattler2 = UINT_MAX;

    if (ignoreChosenMoves)
    {
        moveBattler1 = MOVE_NONE;
        moveBattler2 = MOVE_NONE;
    }
    else
    {
        if (gChosenActionByBattler[battler1] == 0)
        {
            if (gProtectStructs[battler1].noValidMoves)
                moveBattler1 = MOVE_STRUGGLE;
            else
                moveBattler1 = gBattleMons[battler1].moves[gSharedMem[BSTRUCT_OFF(chosenMovePositions) + battler1]];
        }
        else
            moveBattler1 = MOVE_NONE;

        if (gChosenActionByBattler[battler2] == 0)
        {
            if (gProtectStructs[battler2].noValidMoves)
                moveBattler2 = MOVE_STRUGGLE;
            else
                moveBattler2 = gBattleMons[battler2].moves[gSharedMem[BSTRUCT_OFF(chosenMovePositions) + battler2]];
        }
        else
            moveBattler2 = MOVE_NONE;
    }

    if (gBattleMoves[moveBattler1].priority != 0 || gBattleMoves[moveBattler2].priority != 0)
    {
        if (gBattleMoves[moveBattler1].priority == gBattleMoves[moveBattler2].priority)
        {
            if (speedBattler1 == speedBattler2 && (Random() & 1))
                strikesFirst = 2;
            else if (speedBattler1 < speedBattler2)
                strikesFirst = 1;
        }
        else if (gBattleMoves[moveBattler1].priority < gBattleMoves[moveBattler2].priority)
            strikesFirst = 1;
    }
    else
    {
        if (speedBattler1 == speedBattler2 && (Random() & 1))
            strikesFirst = 2;
        else if (speedBattler1 < speedBattler2)
            strikesFirst = 1;
    }

    return strikesFirst;
}

void SetActionsAndBattlersTurnOrder(void)
{
    s32 turnOrderId = 0;
    s32 i, j;

    if (gBattleTypeFlags & BATTLE_TYPE_SAFARI)
    {
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            gActionsByTurnOrder[turnOrderId] = gChosenActionByBattler[gActiveBattler];
            gBattlerByTurnOrder[turnOrderId] = gActiveBattler;
            turnOrderId++;
        }
    }
    else
    {
        if (gBattleTypeFlags & BATTLE_TYPE_LINK)
        {
            for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            {
                if (gChosenActionByBattler[gActiveBattler] == B_ACTION_RUN)
                {
                    turnOrderId = 5;
                    break;
                }
            }
        }
        else
        {
            if (gChosenActionByBattler[0] == B_ACTION_RUN)
            {
                gActiveBattler = 0;
                turnOrderId = 5;
            }
        }

        if (turnOrderId == 5)
        {
            gActionsByTurnOrder[0] = gChosenActionByBattler[gActiveBattler];
            gBattlerByTurnOrder[0] = gActiveBattler;
            turnOrderId = 1;
            for (i = 0; i < gBattlersCount; i++)
            {
                if (i != gActiveBattler)
                {
                    gActionsByTurnOrder[turnOrderId] = gChosenActionByBattler[i];
                    gBattlerByTurnOrder[turnOrderId] = i;
                    turnOrderId++;
                }
            }
            gBattleMainFunc = CheckFocusPunch_ClearVarsBeforeTurnStarts;
            gBattleStruct->focusPunchBattlerId = 0;
            return;
        }
        else
        {
            for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            {
                if (gChosenActionByBattler[gActiveBattler] == B_ACTION_USE_ITEM || gChosenActionByBattler[gActiveBattler] == B_ACTION_SWITCH)
                {
                    gActionsByTurnOrder[turnOrderId] = gChosenActionByBattler[gActiveBattler];
                    gBattlerByTurnOrder[turnOrderId] = gActiveBattler;
                    turnOrderId++;
                }
            }
            for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            {
                if (gChosenActionByBattler[gActiveBattler] != B_ACTION_USE_ITEM && gChosenActionByBattler[gActiveBattler] != B_ACTION_SWITCH)
                {
                    gActionsByTurnOrder[turnOrderId] = gChosenActionByBattler[gActiveBattler];
                    gBattlerByTurnOrder[turnOrderId] = gActiveBattler;
                    turnOrderId++;
                }
            }
            for (i = 0; i < gBattlersCount - 1; i++)
            {
                for (j = i + 1; j < gBattlersCount; j++)
                {
                    u8 battler1 = gBattlerByTurnOrder[i];
                    u8 battler2 = gBattlerByTurnOrder[j];
                    if (gActionsByTurnOrder[i] != B_ACTION_USE_ITEM
                        && gActionsByTurnOrder[j] != B_ACTION_USE_ITEM
                        && gActionsByTurnOrder[i] != B_ACTION_SWITCH
                        && gActionsByTurnOrder[j] != B_ACTION_SWITCH)
                    {
                        if (GetWhoStrikesFirst(battler1, battler2, FALSE))
                            SwapTurnOrder(i, j);
                    }
                }
            }
        }
    }

    gBattleMainFunc = CheckFocusPunch_ClearVarsBeforeTurnStarts;
    gBattleStruct->focusPunchBattlerId = 0;
}

static void TurnValuesCleanUp(bool8 partialCleanup)
{
    s32 i;
    u8 *dataPtr;

    for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
    {
        if (partialCleanup)
        {
            gProtectStructs[gActiveBattler].protected = 0;
            gProtectStructs[gActiveBattler].endured = 0;
        }
        else
        {
            dataPtr = (u8*)(&gProtectStructs[gActiveBattler]);
            for (i = 0; i < sizeof(struct ProtectStruct); i++)
                dataPtr[i] = 0;

            if (gDisableStructs[gActiveBattler].isFirstTurn)
                gDisableStructs[gActiveBattler].isFirstTurn--;

            if (gDisableStructs[gActiveBattler].rechargeTimer)
            {
                gDisableStructs[gActiveBattler].rechargeTimer--;
                if (gDisableStructs[gActiveBattler].rechargeTimer == 0)
                    gBattleMons[gActiveBattler].status2 &= ~(STATUS2_RECHARGE);
            }
        }

        if (gDisableStructs[gActiveBattler].substituteHP == 0)
                gBattleMons[gActiveBattler].status2 &= ~(STATUS2_SUBSTITUTE);
    }

    gSideTimers[0].followmeTimer = 0;
    gSideTimers[1].followmeTimer = 0;
}

void SpecialStatusesClear(void)
{
    for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
    {
        s32 i;
        u8 *dataPtr = (u8*)(&gSpecialStatuses[gActiveBattler]);

        for (i = 0; i < sizeof(struct SpecialStatus); i++)
            dataPtr[i] = 0;
    }
}

static void CheckFocusPunch_ClearVarsBeforeTurnStarts(void)
{
    if (!(gHitMarker & HITMARKER_RUN))
    {
        while (gBattleStruct->focusPunchBattlerId < gBattlersCount)
        {
            gActiveBattler = gBattlerAttacker = gBattleStruct->focusPunchBattlerId;
            gBattleStruct->focusPunchBattlerId++;
            if (gChosenMoveByBattler[gActiveBattler] == MOVE_FOCUS_PUNCH
                && !(gBattleMons[gActiveBattler].status1 & STATUS1_SLEEP)
                && !(gDisableStructs[gBattlerAttacker].truantCounter)
                && !(gProtectStructs[gActiveBattler].noValidMoves))
            {
                BattleScriptExecute(BattleScript_FocusPunchSetUp);
                return;
            }
        }
    }

    TryClearRageStatuses();
    gCurrentTurnActionNumber = 0;
    gCurrentActionFuncId = gActionsByTurnOrder[gCurrentTurnActionNumber];

    gDynamicBasePower = 0;
    gBattleStruct->dynamicMoveType = 0;
    gBattleMainFunc = RunTurnActionsFunctions;
    gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
    gBattleCommunication[ACTIONS_CONFIRMED_COUNT] = 0;
    gBattleStruct->multihitMoveEffect = 0;
    B_BATTLESCRIPTS_STACK->size = 0;
}

static void RunTurnActionsFunctions(void)
{
    if (gBattleOutcome != 0)
        gCurrentActionFuncId = B_ACTION_FINISHED;

    gBattleStruct->savedTurnActionNumber = gCurrentTurnActionNumber;
    gTurnActionsFuncsTable[gCurrentActionFuncId]();

    if (gCurrentTurnActionNumber >= gBattlersCount) // everyone did their actions, turn finished
    {
        gHitMarker &= ~(HITMARKER_PASSIVE_HP_UPDATE);
        gBattleMainFunc = gEndTurnFuncsTable[gBattleOutcome & (u8)~B_OUTCOME_LINK_BATTLE_RAN];
    }
    else
    {
        if (gBattleStruct->savedTurnActionNumber != gCurrentTurnActionNumber) // action turn has been done, clear hitmarker bits for another bank
        {
            gHitMarker &= ~(HITMARKER_NO_ATTACKSTRING);
            gHitMarker &= ~(HITMARKER_UNABLE_TO_USE_MOVE);
        }
    }
}

void HandleEndTurn_BattleWon(void)
{
    gCurrentActionFuncId = 0;

    if (gBattleTypeFlags & BATTLE_TYPE_LINK)
    {
        gBattleTextBuff1[0] = gBattleOutcome;
        gBattlerAttacker = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        gBattlescriptCurrInstr = BattleScript_LinkBattleWonOrLost;
        gBattleOutcome &= ~(B_OUTCOME_LINK_BATTLE_RAN);
    }
    else if (gBattleTypeFlags & (BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_EREADER_TRAINER))
    {
        gBattlescriptCurrInstr = BattleScript_BattleTowerOrEReaderTrainerBattleWon;
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_TRAINER && !(gBattleTypeFlags & BATTLE_TYPE_LINK))
    {
        BattleStopLowHpSound();
        gBattlescriptCurrInstr = BattleScript_LocalTrainerBattleWon;

        switch (gTrainers[gTrainerBattleOpponent_A].trainerClass)
        {
        case TRAINER_CLASS_ELITE_FOUR:
        case TRAINER_CLASS_CHAMPION:
            PlayBGM(MUS_VICTORY_LEAGUE);
            break;
        case TRAINER_CLASS_TEAM_AQUA:
        case TRAINER_CLASS_TEAM_MAGMA:
        case TRAINER_CLASS_AQUA_ADMIN:
        case TRAINER_CLASS_AQUA_LEADER:
        case TRAINER_CLASS_MAGMA_ADMIN:
        case TRAINER_CLASS_MAGMA_LEADER:
            PlayBGM(MUS_VICTORY_AQUA_MAGMA);
            break;
        case TRAINER_CLASS_LEADER:
            PlayBGM(MUS_VICTORY_GYM_LEADER);
            break;
        default:
            PlayBGM(MUS_VICTORY_TRAINER);
            break;
        }
    }
    else
    {
        gBattlescriptCurrInstr = BattleScript_PayDayMoneyAndPickUpItems;
    }

    gBattleMainFunc = HandleEndTurn_FinishBattle;
}

void HandleEndTurn_BattleLost(void)
{
    gCurrentActionFuncId = 0;

    if (gBattleTypeFlags & BATTLE_TYPE_LINK)
    {
        gBattleTextBuff1[0] = gBattleOutcome;
        gBattlerAttacker = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        gBattlescriptCurrInstr = BattleScript_LinkBattleWonOrLost;
        gBattleOutcome &= ~(B_OUTCOME_LINK_BATTLE_RAN);
    }
    else
    {
        gBattlescriptCurrInstr = BattleScript_LocalBattleLost;
    }

    gBattleMainFunc = HandleEndTurn_FinishBattle;
}

void HandleEndTurn_RanFromBattle(void)
{
    gCurrentActionFuncId = 0;

    switch (gProtectStructs[gBattlerAttacker].fleeType)
    {
    default:
        gBattlescriptCurrInstr = BattleScript_GotAwaySafely;
        break;
    case FLEE_ITEM:
        gBattlescriptCurrInstr = BattleScript_SmokeBallEscape;
        break;
    case FLEE_ABILITY:
        gBattlescriptCurrInstr = BattleScript_RanAwayUsingMonAbility;
        break;
    }

    gBattleMainFunc = HandleEndTurn_FinishBattle;
}

void HandleEndTurn_MonFled(void)
{
    gCurrentActionFuncId = 0;

    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, gBattlerAttacker, gBattlerPartyIndexes[gBattlerAttacker]);
    gBattlescriptCurrInstr = BattleScript_WildMonFled;

    gBattleMainFunc = HandleEndTurn_FinishBattle;
}

void HandleEndTurn_FinishBattle(void)
{
    if (gCurrentActionFuncId == B_ACTION_TRY_FINISH || gCurrentActionFuncId == B_ACTION_FINISHED)
    {
        if (!(gBattleTypeFlags & (BATTLE_TYPE_LINK
                                  | BATTLE_TYPE_FIRST_BATTLE
                                  | BATTLE_TYPE_SAFARI
                                  | BATTLE_TYPE_EREADER_TRAINER
                                  | BATTLE_TYPE_WALLY_TUTORIAL
                                  | BATTLE_TYPE_BATTLE_TOWER)))
        {
            for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
            {
                if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
                {
                    if (gBattleResults.playerMon1Species == SPECIES_NONE)
                    {
                        gBattleResults.playerMon1Species = gBattleMons[gActiveBattler].species;
                        StringCopy(gBattleResults.playerMon1Name, gBattleMons[gActiveBattler].nickname);
                    }
                    else
                    {
                        gBattleResults.playerMon2Species = gBattleMons[gActiveBattler].species;
                        StringCopy(gBattleResults.playerMon2Name, gBattleMons[gActiveBattler].nickname);
                    }
                }
            }
            TryPutPokemonTodayOnAir();
        }

        BeginFastPaletteFade(FAST_FADE_OUT_TO_BLACK);
        FadeOutMapMusic(5);
        gBattleMainFunc = FreeResetData_ReturnToOvOrDoEvolutions;
        gCB2_AfterEvolution = BattleMainCB2;
    }
    else
    {
        if (gBattleControllerExecFlags == 0)
            gBattleScriptingCommandsTable[gBattlescriptCurrInstr[0]]();
    }
}

static void FreeResetData_ReturnToOvOrDoEvolutions(void)
{
    if (!gPaletteFade.active)
    {
        ResetSpriteData();
        if (gLeveledUpInBattle == 0 || gBattleOutcome != B_OUTCOME_WON)
        {
            gBattleMainFunc = ReturnFromBattleToOverworld;
            return;
        }
        else
        {
            gBattleMainFunc = TryEvolvePokemon;
        }
    }
}

static void TryEvolvePokemon(void)
{
    s32 i;

    while (gLeveledUpInBattle != 0)
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (gLeveledUpInBattle & gBitTable[i])
            {
                u16 species;
                u8 levelUpBits = gLeveledUpInBattle;

                levelUpBits &= ~(gBitTable[i]);
                gLeveledUpInBattle = levelUpBits;

                species = GetEvolutionTargetSpecies(&gPlayerParty[i], 0, levelUpBits);
                if (species != SPECIES_NONE)
                {
                    gBattleMainFunc = WaitForEvoSceneToFinish;
                    EvolutionScene(&gPlayerParty[i], species, 0x81, i);
                    return;
                }
            }
        }
    }

    gBattleMainFunc = ReturnFromBattleToOverworld;
}

static void WaitForEvoSceneToFinish(void)
{
    if (gMain.callback2 == BattleMainCB2)
        gBattleMainFunc = TryEvolvePokemon;
}

static void ReturnFromBattleToOverworld(void)
{
    if (!(gBattleTypeFlags & BATTLE_TYPE_LINK))
    {
        RandomlyGivePartyPokerus(gPlayerParty);
        PartySpreadPokerus(gPlayerParty);
    }

    if (gBattleTypeFlags & BATTLE_TYPE_LINK && gReceivedRemoteLinkPlayers != 0)
        return;

    gSpecialVar_Result = gBattleOutcome;
    gMain.inBattle = FALSE;
    gMain.callback1 = gPreBattleCallback1;

    if (gBattleTypeFlags & BATTLE_TYPE_ROAMER)
    {
        UpdateRoamerHPStatus(&gEnemyParty[0]);
        if (gBattleOutcome == B_OUTCOME_WON || gBattleOutcome == B_OUTCOME_CAUGHT)
            SetRoamerInactive();
    }

    m4aSongNumStop(SE_LOW_HEALTH);
    SetMainCallback2(gMain.savedCallback);
}

void RunBattleScriptCommands_PopCallbacksStack(void)
{
    if (gCurrentActionFuncId == B_ACTION_TRY_FINISH || gCurrentActionFuncId == B_ACTION_FINISHED)
    {
        if (B_FUNCTION_STACK->size != 0)
            B_FUNCTION_STACK->size--;
        gBattleMainFunc = B_FUNCTION_STACK->function[B_FUNCTION_STACK->size];
    }
    else
    {
        if (gBattleControllerExecFlags == 0)
            gBattleScriptingCommandsTable[gBattlescriptCurrInstr[0]]();
    }
}

void RunBattleScriptCommands(void)
{
    if (gBattleControllerExecFlags == 0)
        gBattleScriptingCommandsTable[gBattlescriptCurrInstr[0]]();
}

void HandleAction_UseMove(void)
{
    u8 side;
    u8 var = MAX_BATTLERS_COUNT;

    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];

    if (gBattleStruct->absentBattlerFlags & gBitTable[gBattlerAttacker])
    {
        gCurrentActionFuncId = B_ACTION_FINISHED;
        return;
    }

    gCritMultiplier = 1;
    gBattleStruct->dmgMultiplier = 1;
    gBattleStruct->atkCancelerTracker = 0;
    gMoveResultFlags = 0;
    gMultiHitCounter = 0;
    gBattleCommunication[MISS_TYPE] = 0;
    gCurrMovePos = gChosenMovePos = gSharedMem[BSTRUCT_OFF(chosenMovePositions) + gBattlerAttacker];

    // choose move
    if (gProtectStructs[gBattlerAttacker].noValidMoves)
    {
        gProtectStructs[gBattlerAttacker].noValidMoves = FALSE;
        gCurrentMove = gChosenMove = MOVE_STRUGGLE;
        gHitMarker |= HITMARKER_NO_PPDEDUCT;
        gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker] = GetMoveTarget(MOVE_STRUGGLE, NO_TARGET_OVERRIDE);
    }
    else if (gBattleMons[gBattlerAttacker].status2 & STATUS2_MULTIPLETURNS || gBattleMons[gBattlerAttacker].status2 & STATUS2_RECHARGE)
    {
        gCurrentMove = gChosenMove = gLockedMoves[gBattlerAttacker];
    }
    // encore forces you to use the same move
    else if (gDisableStructs[gBattlerAttacker].encoredMove != MOVE_NONE
             && gDisableStructs[gBattlerAttacker].encoredMove == gBattleMons[gBattlerAttacker].moves[gDisableStructs[gBattlerAttacker].encoredMovePos])
    {
        gCurrentMove = gChosenMove = gDisableStructs[gBattlerAttacker].encoredMove;
        gCurrMovePos = gChosenMovePos = gDisableStructs[gBattlerAttacker].encoredMovePos;
        gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker] = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
    }
    // check if the encored move wasn't overwritten
    else if (gDisableStructs[gBattlerAttacker].encoredMove != MOVE_NONE
             && gDisableStructs[gBattlerAttacker].encoredMove != gBattleMons[gBattlerAttacker].moves[gDisableStructs[gBattlerAttacker].encoredMovePos])
    {
        gCurrMovePos = gChosenMovePos = gDisableStructs[gBattlerAttacker].encoredMovePos;
        gCurrentMove = gChosenMove = gBattleMons[gBattlerAttacker].moves[gCurrMovePos];
        gDisableStructs[gBattlerAttacker].encoredMove = MOVE_NONE;
        gDisableStructs[gBattlerAttacker].encoredMovePos = 0;
        gDisableStructs[gBattlerAttacker].encoreTimer = 0;
        gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker] = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
    }
    else if (gBattleMons[gBattlerAttacker].moves[gCurrMovePos] != gChosenMoveByBattler[gBattlerAttacker])
    {
        gCurrentMove = gChosenMove = gBattleMons[gBattlerAttacker].moves[gCurrMovePos];
        gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker] = GetMoveTarget(gCurrentMove, NO_TARGET_OVERRIDE);
    }
    else
    {
        gCurrentMove = gChosenMove = gBattleMons[gBattlerAttacker].moves[gCurrMovePos];
    }

    if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
        gBattleResults.lastUsedMovePlayer = gCurrentMove;
    else
        gBattleResults.lastUsedMoveOpponent = gCurrentMove;

    // choose target
    side = GetBattlerSide(gBattlerAttacker) ^ BIT_SIDE;
    if (gSideTimers[side].followmeTimer != 0
        && gBattleMoves[gCurrentMove].target == MOVE_TARGET_SELECTED
        && GetBattlerSide(gBattlerAttacker) != GetBattlerSide(gSideTimers[side].followmeTarget)
        && gBattleMons[gSideTimers[side].followmeTarget].hp != 0)
    {
        gBattlerTarget = gSideTimers[side].followmeTarget;
    }
    else if ((gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
             && gSideTimers[side].followmeTimer == 0
             && (gBattleMoves[gCurrentMove].power != 0
                 || gBattleMoves[gCurrentMove].target != MOVE_TARGET_USER)
             && gBattleMons[gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker]].ability != ABILITY_LIGHTNING_ROD
             && gBattleMoves[gCurrentMove].type == TYPE_ELECTRIC)
    {
        side = GetBattlerSide(gBattlerAttacker);
        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if (side != GetBattlerSide(gActiveBattler)
                && gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker] != gActiveBattler
                && gBattleMons[gActiveBattler].ability == ABILITY_LIGHTNING_ROD
                && GetBattlerTurnOrderNum(gActiveBattler) < var)
            {
                var = GetBattlerTurnOrderNum(gActiveBattler);
            }
        }
        if (var == MAX_BATTLERS_COUNT)
        {
            if (gBattleMoves[gChosenMove].target & MOVE_TARGET_RANDOM)
            {
                if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
                {
                    if (Random() & 1)
                        gBattlerTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
                    else
                        gBattlerTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
                }
                else
                {
                    if (Random() & 1)
                        gBattlerTarget = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
                    else
                        gBattlerTarget = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
                }
            }
            else
            {
                gBattlerTarget = gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker];
            }

            if (gAbsentBattlerFlags & gBitTable[gBattlerTarget])
            {
                if (GetBattlerSide(gBattlerAttacker) != GetBattlerSide(gBattlerTarget))
                {
                    gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerTarget) ^ BIT_FLANK);
                }
                else
                {
                    gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerAttacker) ^ BIT_SIDE);
                    if (gAbsentBattlerFlags & gBitTable[gBattlerTarget])
                        gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerTarget) ^ BIT_FLANK);
                }
            }
        }
        else
        {
            gActiveBattler = gBattlerByTurnOrder[var];
            RecordAbilityBattle(gActiveBattler, gBattleMons[gActiveBattler].ability);
            gSpecialStatuses[gActiveBattler].lightningRodRedirected = TRUE;
            gBattlerTarget = gActiveBattler;
        }
    }
    else if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE
             && gBattleMoves[gChosenMove].target & MOVE_TARGET_RANDOM)
    {
        if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
        {
            if (Random() & 1)
                gBattlerTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
            else
                gBattlerTarget = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
        }
        else
        {
            if (Random() & 1)
                gBattlerTarget = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
            else
                gBattlerTarget = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
        }

        if (gAbsentBattlerFlags & gBitTable[gBattlerTarget]
            && GetBattlerSide(gBattlerAttacker) != GetBattlerSide(gBattlerTarget))
        {
            gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerTarget) ^ BIT_FLANK);
        }
    }
    else
    {
        gBattlerTarget = gSharedMem[BSTRUCT_OFF(moveTarget) + gBattlerAttacker];
        if (gAbsentBattlerFlags & gBitTable[gBattlerTarget])
        {
            if (GetBattlerSide(gBattlerAttacker) != GetBattlerSide(gBattlerTarget))
            {
                gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerTarget) ^ BIT_FLANK);
            }
            else
            {
                gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerAttacker) ^ BIT_SIDE);
                if (gAbsentBattlerFlags & gBitTable[gBattlerTarget])
                    gBattlerTarget = GetBattlerAtPosition(GetBattlerPosition(gBattlerTarget) ^ BIT_FLANK);
            }
        }
    }

    gBattlescriptCurrInstr = gBattleScriptsForMoveEffects[gBattleMoves[gCurrentMove].effect];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

void HandleAction_Switch(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gActionSelectionCursor[gBattlerAttacker] = 0;
    gMoveSelectionCursor[gBattlerAttacker] = 0;

    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, gBattlerAttacker, gSharedMem[BSTRUCT_OFF(battlerPartyIndexes) + gBattlerAttacker])

    gBattleStruct->battler = gBattlerAttacker;
    gBattlescriptCurrInstr = BattleScript_ActionSwitch;
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;

    if (gBattleResults.totalMonSwitchCounter < 255)
        gBattleResults.totalMonSwitchCounter++;
}

void HandleAction_UseItem(void)
{
    gBattlerAttacker = gBattlerTarget = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gDisableStructs[gBattlerAttacker].furyCutterCounter = 0;
    gLastUsedItem = gBattleBufferB[gBattlerAttacker][1] | (gBattleBufferB[gBattlerAttacker][2] << 8);

    if (gLastUsedItem <= ITEM_PREMIER_BALL) // is ball
    {
        gBattlescriptCurrInstr = gBattlescriptsForBallThrow[gLastUsedItem];
    }
    else if (gLastUsedItem == ITEM_POKE_DOLL || gLastUsedItem == ITEM_FLUFFY_TAIL)
    {
        gBattlescriptCurrInstr = gBattlescriptsForRunningByItem[0];
    }
    else if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
    {
        gBattlescriptCurrInstr = gBattlescriptsForUsingItem[0];
    }
    else
    {

        switch (gSharedMem[BSTRUCT_OFF(AI_itemType) + ((gBattleStruct->battler = gBattlerAttacker) / 2)])
        {
        case AI_ITEM_FULL_RESTORE:
        case AI_ITEM_HEAL_HP:
            break;
        case AI_ITEM_CURE_CONDITION:
            gBattleCommunication[MULTISTRING_CHOOSER] = AI_HEAL_CONFUSION;
            if (gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] & (1 << AI_HEAL_CONFUSION))
            {
                if (gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] & ((1 << AI_HEAL_PARALYSIS) | (1 << AI_HEAL_FREEZE) | (1 << AI_HEAL_BURN) | (1 << AI_HEAL_POISON) | (1 << AI_HEAL_SLEEP)))
                    gBattleCommunication[MULTISTRING_CHOOSER] = AI_HEAL_SLEEP;
            }
            else
            {
                while (!(gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] & 1))
                {
                    gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] >>= 1;
                    gBattleCommunication[MULTISTRING_CHOOSER]++;
                }
            }
            break;
        case AI_ITEM_X_STAT:
            gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_STAT_ROSE_ITEM;
            if (gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] & (1 << AI_DIRE_HIT))
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_USED_DIRE_HIT;
            }
            else
            {
                PREPARE_STAT_BUFFER(gBattleTextBuff1, STAT_ATK)
                PREPARE_STRING_BUFFER(gBattleTextBuff2, STRINGID_STATROSE)

                while (!(gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] & 1))
                {
                    gSharedMem[BSTRUCT_OFF(AI_itemFlags) + (gBattlerAttacker >> 1)] >>= 1;
                    gBattleTextBuff1[2]++;
                }

                gBattleStruct->animArg1 = gBattleTextBuff1[2] + STAT_ANIM_PLUS1;
                gBattleStruct->animArg2 = 0;
            }
            break;
        case AI_ITEM_GUARD_SPEC:
            if (gBattleTypeFlags & BATTLE_TYPE_DOUBLE)
                gBattleCommunication[MULTISTRING_CHOOSER] = 2;
            else
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_SET_MIST;
            break;
        }

        gBattlescriptCurrInstr = gBattlescriptsForUsingItem[gSharedMem[BSTRUCT_OFF(AI_itemType) + (gBattlerAttacker / 2)]];
    }
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

bool8 TryRunFromBattle(u8 battler)
{
    bool8 effect = FALSE;
    u8 holdEffect;
    u8 speedVar;

    if (gBattleMons[battler].item == ITEM_ENIGMA_BERRY)
        holdEffect = gEnigmaBerries[battler].holdEffect;
    else
        holdEffect = GetItemHoldEffect(gBattleMons[battler].item);

    gPotentialItemEffectBattler = battler;

    if (holdEffect == HOLD_EFFECT_CAN_ALWAYS_RUN)
    {
        gLastUsedItem = gBattleMons[battler].item ;
        gProtectStructs[battler].fleeType = FLEE_ITEM;
        effect++;
    }
    else if (gBattleMons[battler].ability == ABILITY_RUN_AWAY)
    {
        gLastUsedAbility = ABILITY_RUN_AWAY;
        gProtectStructs[battler].fleeType = FLEE_ABILITY;
        effect++;
    }
    else
    {
        if (!(gBattleTypeFlags & BATTLE_TYPE_DOUBLE))
        {
            if (gBattleMons[battler].speed < gBattleMons[battler ^ BIT_SIDE].speed)
            {
                speedVar = (gBattleMons[battler].speed * 128) / (gBattleMons[battler ^ BIT_SIDE].speed) + (gBattleStruct->runTries * 30);
                if (speedVar > (Random() & 0xFF))
                    effect++;
            }
            else // same speed or faster
            {
                effect++;
            }
        }

        gBattleStruct->runTries++;
    }

    if (effect)
    {
        gCurrentTurnActionNumber = gBattlersCount;
        gBattleOutcome = B_OUTCOME_RAN;
    }

    return effect;
}

void HandleAction_Run(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];

    if (gBattleTypeFlags & BATTLE_TYPE_LINK)
    {
        gCurrentTurnActionNumber = gBattlersCount;

        for (gActiveBattler = 0; gActiveBattler < gBattlersCount; gActiveBattler++)
        {
            if (GetBattlerSide(gActiveBattler) == B_SIDE_PLAYER)
            {
                if (gChosenActionByBattler[gActiveBattler] == B_ACTION_RUN)
                    gBattleOutcome |= B_OUTCOME_LOST;
            }
            else
            {
                if (gChosenActionByBattler[gActiveBattler] == B_ACTION_RUN)
                    gBattleOutcome |= B_OUTCOME_WON;
            }
        }

        gBattleOutcome |= B_OUTCOME_LINK_BATTLE_RAN;
    }
    else
    {
        if (GetBattlerSide(gBattlerAttacker) == B_SIDE_PLAYER)
        {
            if (!TryRunFromBattle(gBattlerAttacker)) // failed to run away
            {
                gBattleMons[gBattlerAttacker].status2 &= ~STATUS2_DESTINY_BOND;
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_CANT_ESCAPE_2;
                gBattlescriptCurrInstr = BattleScript_PrintFailedToRunString;
                gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
            }
        }
        else
        {
            if (gBattleMons[gBattlerAttacker].status2 & (STATUS2_WRAPPED | STATUS2_ESCAPE_PREVENTION))
            {
                gBattleCommunication[MULTISTRING_CHOOSER] = B_MSG_ATTACKER_CANT_ESCAPE;
                gBattlescriptCurrInstr = BattleScript_PrintFailedToRunString;
                gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
            }
            else
            {
                gCurrentTurnActionNumber = gBattlersCount;
                gBattleOutcome = B_OUTCOME_MON_FLED;
            }
        }
    }
}

void HandleAction_WatchesCarefully(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[0];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

void HandleAction_SafariZoneBallThrow(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gNumSafariBalls--;
    gLastUsedItem = ITEM_SAFARI_BALL;
    gBattlescriptCurrInstr = gBattlescriptsForBallThrow[ITEM_SAFARI_BALL];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

void HandleAction_ThrowPokeblock(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattleCommunication[MULTISTRING_CHOOSER] = gBattleBufferB[gBattlerAttacker][1] - 1;
    gLastUsedItem = gBattleBufferB[gBattlerAttacker][2];

    if (gBattleStruct->safariPkblThrowCounter < 3)
        gBattleStruct->safariPkblThrowCounter++;
    if (gBattleStruct->safariEscapeFactor > 1)
    {
        if (gBattleStruct->safariEscapeFactor < gPkblToEscapeFactor[gBattleStruct->safariPkblThrowCounter][gBattleCommunication[MULTISTRING_CHOOSER]])
            gBattleStruct->safariEscapeFactor = 1;
        else
            gBattleStruct->safariEscapeFactor -= gPkblToEscapeFactor[gBattleStruct->safariPkblThrowCounter][gBattleCommunication[MULTISTRING_CHOOSER]];
    }

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[2];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

void HandleAction_GoNear(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    gBattleStruct->safariCatchFactor += gGoNearCounterToCatchFactor[gBattleStruct->safariGoNearCounter];
    if (gBattleStruct->safariCatchFactor > 20)
        gBattleStruct->safariCatchFactor = 20;

    gBattleStruct->safariEscapeFactor += gGoNearCounterToEscapeFactor[gBattleStruct->safariGoNearCounter];
    if (gBattleStruct->safariEscapeFactor > 20)
        gBattleStruct->safariEscapeFactor = 20;

    if (gBattleStruct->safariGoNearCounter < 3)
    {
        gBattleStruct->safariGoNearCounter++;
        gBattleCommunication[MULTISTRING_CHOOSER] = 0;
    }
    else
    {
        gBattleCommunication[MULTISTRING_CHOOSER] = 1;
    }
    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[1];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
}

void HandleAction_SafariZoneRun(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    PlaySE(SE_FLEE);
    gCurrentTurnActionNumber = gBattlersCount;
    gBattleOutcome = B_OUTCOME_RAN;
}

void HandleAction_WallyBallThrow(void)
{
    gBattlerAttacker = gBattlerByTurnOrder[gCurrentTurnActionNumber];
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;

    PREPARE_MON_NICK_BUFFER(gBattleTextBuff1, gBattlerAttacker, gBattlerPartyIndexes[gBattlerAttacker])

    gBattlescriptCurrInstr = gBattlescriptsForSafariActions[3];
    gCurrentActionFuncId = B_ACTION_EXEC_SCRIPT;
    gActionsByTurnOrder[1] = B_ACTION_FINISHED;
}

void HandleAction_TryFinish(void)
{
    if (!HandleFaintedMonActions())
    {
        gBattleStruct->faintedActionsState = 0;
        gCurrentActionFuncId = B_ACTION_FINISHED;
    }
}

void HandleAction_NothingIsFainted(void)
{
    gCurrentTurnActionNumber++;
    gCurrentActionFuncId = gActionsByTurnOrder[gCurrentTurnActionNumber];
    gHitMarker &= ~(HITMARKER_DESTINYBOND | HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_ATTACKSTRING_PRINTED
                    | HITMARKER_NO_PPDEDUCT | HITMARKER_STATUS_ABILITY_EFFECT | HITMARKER_IGNORE_ON_AIR
                    | HITMARKER_IGNORE_UNDERGROUND | HITMARKER_IGNORE_UNDERWATER | HITMARKER_PASSIVE_HP_UPDATE
                    | HITMARKER_OBEYS | HITMARKER_WAKE_UP_CLEAR | HITMARKER_SYNCHRONIZE_EFFECT
                    | HITMARKER_CHARGING | HITMARKER_NEVER_SET);
}

void HandleAction_ActionFinished(void)
{
    gCurrentTurnActionNumber++;
    gCurrentActionFuncId = gActionsByTurnOrder[gCurrentTurnActionNumber];
    SpecialStatusesClear();
    gHitMarker &= ~(HITMARKER_DESTINYBOND | HITMARKER_IGNORE_SUBSTITUTE | HITMARKER_ATTACKSTRING_PRINTED
                    | HITMARKER_NO_PPDEDUCT | HITMARKER_STATUS_ABILITY_EFFECT | HITMARKER_IGNORE_ON_AIR
                    | HITMARKER_IGNORE_UNDERGROUND | HITMARKER_IGNORE_UNDERWATER | HITMARKER_PASSIVE_HP_UPDATE
                    | HITMARKER_OBEYS | HITMARKER_WAKE_UP_CLEAR | HITMARKER_SYNCHRONIZE_EFFECT
                    | HITMARKER_CHARGING | HITMARKER_NEVER_SET);

    gBattleMoveDamage = 0;
    gBattleStruct->animTurn = 0;
    gBattleStruct->animTargetsHit = 0;
    gLastLandedMoves[gBattlerAttacker] = MOVE_NONE;
    gLastHitByType[gBattlerAttacker] = 0;
    gBattleStruct->dynamicMoveType = 0;
    gDynamicBasePower = 0;
    gBattleStruct->moveendState = 0;
    gBattleCommunication[MOVE_EFFECT_BYTE] = 0;
    gBattleCommunication[ACTIONS_CONFIRMED_COUNT] = 0;
    gBattleStruct->multihitMoveEffect = 0;
    B_BATTLESCRIPTS_STACK->size = 0;
}
