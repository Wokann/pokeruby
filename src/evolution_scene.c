#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_message.h"
#include "battle_script_commands.h"
#include "data.h"
#include "decompress.h"
#include "evolution_scene.h"
#include "evolution_graphics.h"
#include "ewram.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "menu_cursor.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "trade.h"
#include "constants/battle_string_ids.h"
#include "constants/songs.h"
#include "constants/rgb.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"

struct EvoInfo
{
    u8 preEvoSpriteId;
    u8 postEvoSpriteId;
    u8 evoTaskId;
    u8 delayTimer;

    u8 sourceRunCounts[0x40];
    u8 targetRunCounts[0x40];
    u8 transitionCounts[0x40];

    u8 leftActions[0x40][0x20];             // 0x20148C4
    u8 rightActions[0x40][0x20];            // 0x20150C4
    u8 sourceLeftX[0x40][0x20];             // 0x20158C4
    u8 sourceRightX[0x40][0x20];            // 0x20160C4
    u8 targetLeftX[0x40][0x20];             // 0x20168C4
    u8 targetRightX[0x40][0x20];            // 0x20170C4
    u8 currentLeftX[0x40][0x20];            // 0x20178C4
    u8 currentRightX[0x40][0x20];           // 0x20180C4

    u8 *pixelBytePtrs[0x40][0x20];          // 0x20188C4

    u16 leftStepRemainders[0x40][0x20];     // 0x201A8C4
    u16 rightStepRemainders[0x40][0x20];    // 0x201B8C4
    u16 leftStepIncrements[0x40][0x20];     // 0x201C8C4
    u16 rightStepIncrements[0x40][0x20];    // 0x201D8C4

    u8 updatesLeft;                         // 0x201E8C4
};

COMMON_DATA MainCallback gCB2_AfterEvolution = NULL;

#define sEvoCursorPos           gBattleCommunication[CURSOR_POSITION] // when learning a new move
#define sEvoGraphicsTaskId      gBattleCommunication[2]

static void Task_EvolutionScene(u8 taskId);
static void Task_TradeEvolutionScene(u8 taskId);
static void CB2_EvolutionSceneUpdate(void);
static void CB2_TradeEvolutionSceneUpdate(void);
static void EvoDummyFunc(void);
static void EvoDummyFunc2(void);
static void VBlankCB_EvolutionScene(void);
static void VBlankCB_TradeEvolutionScene(void);
static void UpdateEvolutionMoveMenuCursor(void);
void EvoScene_UnusedPrototypeSetTransition(s32 sourceRun, s32 targetRun, s32 row);
void EvoScene_UnusedPrototypeCenterTransition(u32 run, u32 row);
void EvoScene_UnusedPrototypeSetTileNibble(u32 row, u8 x);
void EvoScene_UnusedPrototypeClearTileNibble(u32 row, u8 x);
bool8 EvoScene_UnusedPrototypeCanUpdatePixel(int row, u8 x);

static const u8 sText_ShedinjaJapaneseName[] = _("ヌケニン");
static const u8 sText_DarkGrayOnWhite2[] = _("{COLOR DARK_GRAY}{HIGHLIGHT WHITE2}{SHADOW LIGHT_GRAY}");
static const u8 sText_TopLeftArrow[] = _("▶\n ");
static const u8 sText_BottomRightArrow[] = _("       \n▶");
static const u8 sText_BlankArrowRows[] = _("       \n ");
static const u8 sPadding[9] = {0};

static void CB2_BeginEvolutionScene(void)
{
    UpdatePaletteFade();
    RunTasks();
}

#define tState              data[0]
#define tMonPtrLo           data[1]
#define tMonPtrHi           data[2]
#define tPreEvoSpecies      data[3]
#define tPostEvoSpecies     data[4]
#define tCanStop            data[5] // Task_BeginEvolutionScene passes the cancellation flag here.
#define tBits               data[5] // Task_EvolutionScene also tracks move learning in this slot.
#define tLearnsFirstMove    data[6]
#define tLearnMoveState     data[8]
#define tLearnMoveYesState  data[9]
#define tLearnMoveNoState   data[10]
#define tEvoWasStopped      data[11]
#define tPartyId            data[12]

#define TASK_BIT_CAN_STOP       (1 << 0)
#define TASK_BIT_LEARN_MOVE     (1 << 7)

static void Task_BeginEvolutionScene(u8 taskId)
{
    struct Pokemon *mon = NULL;
    switch (gTasks[taskId].tState)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
        gTasks[taskId].tState++;
        break;
    case 1:
        if (!gPaletteFade.active)
        {
            u16 postEvoSpecies;
            bool8 canStopEvo;
            u8 partyId;

#if MODERN
            mon = (struct Pokemon *)((u16)gTasks[taskId].tMonPtrLo | (gTasks[taskId].tMonPtrHi << 0x10));
#else
            mon = (struct Pokemon *)(gTasks[taskId].tMonPtrLo | (gTasks[taskId].tMonPtrHi << 0x10));
#endif
            postEvoSpecies = gTasks[taskId].tPostEvoSpecies;
            canStopEvo = gTasks[taskId].tCanStop;
            partyId = gTasks[taskId].tPartyId;

            DestroyTask(taskId);
            EvolutionScene(mon, postEvoSpecies, canStopEvo, partyId);
        }
        break;
    }
}

void BeginEvolutionScene(struct Pokemon *mon, u16 postEvoSpecies, bool8 canStopEvo, u8 partyId)
{
    u8 taskId = CreateTask(Task_BeginEvolutionScene, 0);
    gTasks[taskId].tState = 0;
    gTasks[taskId].tMonPtrLo = LOHALF((u32)mon);
    gTasks[taskId].tMonPtrHi = HIHALF((u32)mon);
    gTasks[taskId].tPostEvoSpecies = postEvoSpecies;
    gTasks[taskId].tCanStop = canStopEvo;
    gTasks[taskId].tPartyId = partyId;
    SetMainCallback2(CB2_BeginEvolutionScene);
}

void EvolutionScene(struct Pokemon *mon, u16 postEvoSpecies, bool8 canStopEvo, u8 partyId)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u16 currSpecies;
    u32 trainerId, personality;
    const struct CompressedSpritePalette *pokePal;
    u8 id;

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void *)(VRAM), VRAM_SIZE);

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
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    Text_InitWindowWithTemplate(&gSharedTextWindow, &gBattleAndEvolutionWindowTemplate);
    gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;

    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    ScanlineEffect_Stop();
    ResetTasks();
    FreeAllSpritePalettes();

    gReservedSpritePaletteCount = 4;

    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringCopy_Nickname(gStringVar1, name);
    StringCopy(gStringVar2, gSpeciesNames[postEvoSpecies]);

    // preEvo sprite
    currSpecies = GetMonData(mon, MON_DATA_SPECIES);
    trainerId = GetMonData(mon, MON_DATA_OT_ID);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    DecompressPicFromTable_2(&gMonFrontPicTable[currSpecies],
                             gMonFrontPicCoords[currSpecies].size,
                             gMonFrontPicCoords[currSpecies].y_offset,
                             (void *)EWRAM_START,
                             gMonSpriteGfxPtrs[B_POSITION_OPPONENT_LEFT], currSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(currSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(1), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(currSpecies, B_POSITION_OPPONENT_LEFT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.preEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 1;
    gSprites[id].invisible = TRUE;

    // postEvo sprite
    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonFrontPicCoords[postEvoSpecies].size,
                             gMonFrontPicCoords[postEvoSpecies].y_offset,
                             (void *)EWRAM_START,
                             gMonSpriteGfxPtrs[B_POSITION_OPPONENT_RIGHT], postEvoSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_RIGHT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);
    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 2;
    gSprites[id].invisible = TRUE;

    LoadEvoSparkleSpriteAndPal();

    sEvoInfo.evoTaskId = id = CreateTask(Task_EvolutionScene, 0);
    gTasks[id].tState = 0;
    gTasks[id].tPreEvoSpecies = currSpecies;
    gTasks[id].tPostEvoSpecies = postEvoSpecies;
    gTasks[id].tMonPtrLo = LOHALF((u32)mon);
    gTasks[id].tMonPtrHi = HIHALF((u32)mon);
    gTasks[id].tCanStop = canStopEvo;
    gTasks[id].tLearnsFirstMove = TRUE;
    gTasks[id].tEvoWasStopped = FALSE;
    gTasks[id].tPartyId = partyId;

    memcpy((void *)(EWRAM_START + 0x9000), &gPlttBufferUnfaded[BG_PLTT_ID(2)], 3 * PLTT_SIZE_4BPP);

    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP;
    SetHBlankCallback(EvoDummyFunc);
    SetVBlankCallback(VBlankCB_EvolutionScene);
    m4aMPlayAllStop();
    SetMainCallback2(CB2_EvolutionSceneUpdate);
}

static void CB2_EvolutionSceneLoadGraphics(void)
{
    u8 id;
    const struct CompressedSpritePalette *pokePal;
    u16 postEvoSpecies;
    u32 trainerId, personality;
    struct Pokemon *mon = &gPlayerParty[gTasks[sEvoInfo.evoTaskId].tPartyId];

    postEvoSpecies = gTasks[sEvoInfo.evoTaskId].tPostEvoSpecies;
    trainerId = GetMonData(mon, MON_DATA_OT_ID);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);

    SetHBlankCallback(NULL);
    SetVBlankCallback(NULL);
    CpuFill32(0, (void *)(VRAM), VRAM_SIZE);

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
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 256;
    gBattle_BG3_Y = 0;

    Text_InitWindowWithTemplate(&gSharedTextWindow, &gBattleAndEvolutionWindowTemplate);
    gBattleEnvironment = BATTLE_ENVIRONMENT_PLAIN;

    InitBattleBgsVideo();
    LoadBattleTextboxAndBackground();
    ResetSpriteData();
    FreeAllSpritePalettes();
    gReservedSpritePaletteCount = 4;

    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonFrontPicCoords[postEvoSpecies].size,
                             gMonFrontPicCoords[postEvoSpecies].y_offset,
                             (void *)EWRAM_START,
                             gMonSpriteGfxPtrs[B_POSITION_OPPONENT_RIGHT], postEvoSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);

    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_RIGHT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 2;

    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP;
    SetHBlankCallback(EvoDummyFunc);
    SetVBlankCallback(VBlankCB_EvolutionScene);
    SetMainCallback2(CB2_EvolutionSceneUpdate);

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
}

static void CB2_TradeEvolutionSceneLoadGraphics(void)
{
    struct Pokemon *mon = &gPlayerParty[gTasks[sEvoInfo.evoTaskId].tPartyId];
    u16 postEvoSpecies = gTasks[sEvoInfo.evoTaskId].tPostEvoSpecies;

    switch (gMain.state)
    {
    case 0:
        REG_DISPCNT = 0;
        SetHBlankCallback(NULL);
        SetVBlankCallback(NULL);
        ResetSpriteData();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 4;
        gBattle_BG0_X = 0;
        gBattle_BG0_Y = 0;
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = 0;
        gBattle_BG2_X = 0;
        gBattle_BG2_Y = 0;
        gBattle_BG3_X = 256;
        gBattle_BG3_Y = 0;
        gMain.state++;
        break;
    case 1:
        Text_LoadWindowTemplate(&gTradeAndHatchMessageWindowTemplate);
        Text_InitWindowWithTemplate(&gTradeAnim->window, &gTradeAndHatchMessageWindowTemplate);
        gMain.state++;
        break;
    case 2:
        TextWindow_LoadStdFrameGraphics(&gTradeAnim->window);
        gTradeAnim->textWindowBaseTileNum = TextWindow_SetBaseTileNum(2);
        TextWindow_LoadStdFrameGraphics(&gTradeAnim->window);
        Menu_EraseScreen();
        ResetPaletteFade();
        gMain.state++;
        SetHBlankCallback(EvoDummyFunc);
        SetVBlankCallback(VBlankCB_TradeEvolutionScene);
        break;
    case 3:
        LoadTradeAnimGfx();
        gMain.state++;
        break;
    case 4:
        {
            const struct CompressedSpritePalette *pokePal;
            u32 trainerId = GetMonData(mon, MON_DATA_OT_ID);
            u32 personality = GetMonData(mon, MON_DATA_PERSONALITY);
            DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                                     gMonFrontPicCoords[postEvoSpecies].size,
                                     gMonFrontPicCoords[postEvoSpecies].y_offset,
                                     (void *)EWRAM_START,
                                     gMonSpriteGfxPtrs[B_POSITION_OPPONENT_RIGHT], postEvoSpecies);
            pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
            LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);
            gMain.state++;
        }
        break;
    case 5:
        {
            u8 id;

            SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_RIGHT);
            gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
            sEvoInfo.postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

            gSprites[id].callback = SpriteCallbackDummy_2;
            gSprites[id].oam.paletteNum = 2;
            gMain.state++;
        }
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        SetMainCallback2(CB2_TradeEvolutionSceneUpdate);
        REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
        break;
    }
}

void TradeEvolutionScene(struct Pokemon *mon, u16 postEvoSpecies, u8 preEvoSpriteId, u8 partyId)
{
    u8 name[POKEMON_NAME_BUFFER_SIZE];
    u16 currSpecies;
    u32 trainerId, personality;
    const struct CompressedSpritePalette *pokePal;
    u8 id;

    GetMonData(mon, MON_DATA_NICKNAME, name);
    StringCopy_Nickname(gStringVar1, name);
    StringCopy(gStringVar2, gSpeciesNames[postEvoSpecies]);

    gAffineAnimsDisabled = TRUE;

    // preEvo sprite
    currSpecies = GetMonData(mon, MON_DATA_SPECIES);
    personality = GetMonData(mon, MON_DATA_PERSONALITY);
    trainerId = GetMonData(mon, MON_DATA_OT_ID);
    sEvoInfo.preEvoSpriteId = preEvoSpriteId;
    DecompressPicFromTable_2(&gMonFrontPicTable[postEvoSpecies],
                             gMonFrontPicCoords[postEvoSpecies].size,
                             gMonFrontPicCoords[postEvoSpecies].y_offset,
                             (void *)EWRAM_START,
                             gMonSpriteGfxPtrs[B_POSITION_OPPONENT_LEFT], postEvoSpecies);
    pokePal = GetMonSpritePalStructFromOtIdPersonality(postEvoSpecies, trainerId, personality);
    LoadCompressedPalette(pokePal->data, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);

    SetMultiuseSpriteTemplateToPokemon(postEvoSpecies, B_POSITION_OPPONENT_LEFT);
    gMultiuseSpriteTemplate.affineAnims = gDummySpriteAffineAnimTable;
    sEvoInfo.postEvoSpriteId = id = CreateSprite(&gMultiuseSpriteTemplate, 120, 64, 30);

    gSprites[id].callback = SpriteCallbackDummy_2;
    gSprites[id].oam.paletteNum = 2;
    gSprites[id].invisible = TRUE;

    LoadEvoSparkleSpriteAndPal();

    sEvoInfo.evoTaskId = id = CreateTask(Task_TradeEvolutionScene, 0);
    gTasks[id].tState = 0;
    gTasks[id].tPreEvoSpecies = currSpecies;
    gTasks[id].tPostEvoSpecies = postEvoSpecies;
    gTasks[id].tMonPtrLo = LOHALF((u32)mon);
    gTasks[id].tMonPtrHi = HIHALF((u32)mon);
    gTasks[id].tLearnsFirstMove = TRUE;
    gTasks[id].tEvoWasStopped = FALSE;
    gTasks[id].tPartyId = partyId;

    SetMainCallback2(CB2_TradeEvolutionSceneUpdate);
}

static void CB2_EvolutionSceneUpdate(void)
{
    AnimateSprites();
    BuildOamBuffer();
    Text_UpdateWindowInBattle(&gSharedTextWindow);
    UpdatePaletteFade();
    RunTasks();
}

static void CB2_TradeEvolutionSceneUpdate(void)
{
    AnimateSprites();
    BuildOamBuffer();
    Text_UpdateWindow(&gTradeAnim->window);
    UpdatePaletteFade();
    RunTasks();
}

static void CreateShedinja(u16 preEvoSpecies, struct Pokemon *mon)
{
    u32 data = 0;
    if (gEvolutionTable[preEvoSpecies][0].method == EVO_LEVEL_NINJASK && gPlayerPartyCount < PARTY_SIZE)
    {
        s32 i;
        struct Pokemon *shedinja = &gPlayerParty[gPlayerPartyCount];

        CopyMon(shedinja, mon, sizeof(struct Pokemon));
        SetMonData(shedinja, MON_DATA_SPECIES, &gEvolutionTable[preEvoSpecies][1].targetSpecies);
        SetMonData(shedinja, MON_DATA_NICKNAME, gSpeciesNames[gEvolutionTable[preEvoSpecies][1].targetSpecies]);
        SetMonData(shedinja, MON_DATA_HELD_ITEM, &data);
        SetMonData(shedinja, MON_DATA_MARKINGS, &data);
        SetMonData(shedinja, MON_DATA_ENCRYPT_SEPARATOR, &data);
        for (i = MON_DATA_COOL_RIBBON; i < MON_DATA_COOL_RIBBON + CONTEST_CATEGORIES_COUNT; i++)
            SetMonData(shedinja, i, &data);
        for (i = MON_DATA_CHAMPION_RIBBON; i <= MON_DATA_EVENT_LEGAL; i++)
            SetMonData(shedinja, i, &data);
        SetMonData(shedinja, MON_DATA_STATUS, &data);
        data = MAIL_NONE;
        SetMonData(shedinja, MON_DATA_MAIL, &data);

        CalculateMonStats(shedinja);
        CalculatePlayerPartyCount();

        GetSetPokedexFlag(SpeciesToNationalPokedexNum(gEvolutionTable[preEvoSpecies][1].targetSpecies), FLAG_SET_SEEN);
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(gEvolutionTable[preEvoSpecies][1].targetSpecies), FLAG_SET_CAUGHT);

        if (GetMonData(shedinja, MON_DATA_SPECIES) == SPECIES_SHEDINJA
            && GetMonData(shedinja, MON_DATA_LANGUAGE) == LANGUAGE_JAPANESE
            && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NINJASK)
                SetMonData(shedinja, MON_DATA_NICKNAME, sText_ShedinjaJapaneseName);
    }
}

// States for the main switch in Task_EvolutionScene
enum {
    EVOSTATE_FADE_IN,
    EVOSTATE_INTRO_MSG,
    EVOSTATE_INTRO_CRY = 2,
    EVOSTATE_INTRO_SOUND = 3,
    EVOSTATE_START_MUSIC,
    EVOSTATE_START_SPARKLE_SPIRAL = 5,
    EVOSTATE_SPARKLE_ARC = 6,
    EVOSTATE_CYCLE_MON_SPRITE,
    EVOSTATE_WAIT_CYCLE_MON_SPRITE,
    EVOSTATE_SPARKLE_CIRCLE,
    EVOSTATE_SPARKLE_SPRAY,
    EVOSTATE_EVO_SOUND,
    EVOSTATE_RESTORE_SCREEN,
    EVOSTATE_SET_MON_EVOLVED,
    EVOSTATE_TRY_LEARN_MOVE,
    EVOSTATE_END,
    EVOSTATE_CANCEL,
    EVOSTATE_CANCEL_CRY = 17,
    EVOSTATE_CANCEL_MSG = 18,
    EVOSTATE_LEARNED_MOVE,
    EVOSTATE_TRY_LEARN_ANOTHER_MOVE,
    EVOSTATE_REPLACE_MOVE,
};

// States for the switch in EVOSTATE_REPLACE_MOVE
enum {
    MVSTATE_INTRO_MSG_1,
    MVSTATE_INTRO_MSG_2,
    MVSTATE_INTRO_MSG_3,
    MVSTATE_PRINT_YES_NO,
    MVSTATE_HANDLE_YES_NO,
    MVSTATE_SHOW_MOVE_SELECT,
    MVSTATE_HANDLE_MOVE_SELECT,
    MVSTATE_FORGET_MSG_2,
    MVSTATE_LEARNED_MOVE,
    MVSTATE_ASK_CANCEL,
    MVSTATE_CANCEL,
    MVSTATE_RETRY_AFTER_HM,
};

// Task data from CycleEvolutionMonSprite
#define tEvoStopped data[8]

static void Task_EvolutionScene(u8 taskId)
{
    u32 var;
    struct Pokemon *mon = (struct Pokemon *)(gTasks[taskId].tMonPtrLo | (gTasks[taskId].tMonPtrHi << 0x10));

    // check if B Button was held, so the evolution gets stopped
    if (gMain.heldKeys == B_BUTTON
        && gTasks[taskId].tState == EVOSTATE_WAIT_CYCLE_MON_SPRITE
        && gTasks[taskId].tBits & TASK_BIT_CAN_STOP)
    {
        gTasks[taskId].tState = EVOSTATE_CANCEL;
        if (gTasks[sEvoGraphicsTaskId].isActive)
            gTasks[sEvoGraphicsTaskId].tEvoStopped = TRUE;
    }

    switch (gTasks[taskId].tState)
    {
    case EVOSTATE_FADE_IN:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        gSprites[sEvoInfo.preEvoSpriteId].invisible = FALSE;
        gTasks[taskId].tState++;
        break;
    case EVOSTATE_INTRO_MSG:
        if (!gPaletteFade.active)
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnIsEvolving);
            Text_StartPrinter(&gSharedTextWindow, gStringVar4, 144, 2, 15);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_INTRO_CRY: // wait for string, play cry
        if (gSharedTextWindow.state == 0)
        {
            PlayCry_Normal(gTasks[taskId].tPreEvoSpecies, 0);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_INTRO_SOUND:
        if (IsCryFinished())
        {
            PlaySE(MUS_EVOLUTION_INTRO);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_START_MUSIC:
        if (!IsSEPlaying())
        {
            // Start music, fade background to black
            PlayNewMapMusic(MUS_EVOLUTION);
            gTasks[taskId].tState++;
            BeginNormalPaletteFade(0x1C, 4, 0, 0x10, RGB_BLACK);
        }
        break;
    case EVOSTATE_START_SPARKLE_SPIRAL: // after screen fade, prepare evo sparkles
        if (!gPaletteFade.active)
        {
            sEvoGraphicsTaskId = EvolutionSparkles_SpiralUpward(17);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_SPARKLE_ARC:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            gTasks[taskId].tState++;
            sEvoInfo.delayTimer = 1;
            sEvoGraphicsTaskId = EvolutionSparkles_ArcDown();
        }
        break;
    case EVOSTATE_CYCLE_MON_SPRITE: // launch task that flashes pre evo with post evo sprites
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            sEvoGraphicsTaskId = CycleEvolutionMonSprite(sEvoInfo.preEvoSpriteId, sEvoInfo.postEvoSpriteId);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_WAIT_CYCLE_MON_SPRITE:
        if (--sEvoInfo.delayTimer == 0)
        {
            sEvoInfo.delayTimer = 3;
            if (!gTasks[sEvoGraphicsTaskId].isActive)
                gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_SPARKLE_CIRCLE:
        sEvoGraphicsTaskId = EvolutionSparkles_CircleInward();
        gTasks[taskId].tState++;
        break;
    case EVOSTATE_SPARKLE_SPRAY:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            sEvoGraphicsTaskId = EvolutionSparkles_SprayAndFlash(gTasks[taskId].tPostEvoSpecies);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_EVO_SOUND:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            PlaySE(SE_EXP);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_RESTORE_SCREEN: // stop music, return screen to pre-fade state
        if (IsSEPlaying())
        {
            m4aMPlayAllStop();
            PlayCry_Normal(gTasks[taskId].tPostEvoSpecies, 0);
            memcpy(&gPlttBufferUnfaded[BG_PLTT_ID(2)], (void *)(EWRAM_START + 0x9000), 3 * PLTT_SIZE_4BPP);
            BeginNormalPaletteFade(0x1C, 0, 0x10, 0, RGB_BLACK);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_SET_MON_EVOLVED:
        if (IsCryFinished() && !gPaletteFade.active)
        {
            StringExpandPlaceholders(gStringVar4, gText_CongratsPkmnEvolved);
            Text_StartPrinter(&gSharedTextWindow, gStringVar4, 144, 2, 15);
            PlayBGM(MUS_EVOLVED);
            gTasks[taskId].tState++;
            SetMonData(mon, MON_DATA_SPECIES, (void *)(&gTasks[taskId].tPostEvoSpecies));
            CalculateMonStats(mon);
            EvolutionRenameMon(mon, gTasks[taskId].tPreEvoSpecies, gTasks[taskId].tPostEvoSpecies);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskId].tPostEvoSpecies), FLAG_SET_SEEN);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskId].tPostEvoSpecies), FLAG_SET_CAUGHT);
            IncrementGameStat(GAME_STAT_EVOLVED_POKEMON);
        }
        break;
    case EVOSTATE_TRY_LEARN_MOVE:
        if (gSharedTextWindow.state == 0)
        {
            var = MonTryLearningNewMove(mon, gTasks[taskId].tLearnsFirstMove);
            if (var != MOVE_NONE && !gTasks[taskId].tEvoWasStopped)
            {
                u8 nickname[POKEMON_NAME_BUFFER_SIZE];

                Overworld_PlaySpecialMapMusic();
                gTasks[taskId].tBits |= TASK_BIT_LEARN_MOVE;
                gTasks[taskId].tLearnsFirstMove = FALSE;
                gTasks[taskId].tLearnMoveState = MVSTATE_INTRO_MSG_1;
                GetMonData(mon, MON_DATA_NICKNAME, nickname);
                StringCopy_Nickname(gBattleTextBuff1, nickname);

                if (var == MON_HAS_MAX_MOVES)
                    gTasks[taskId].tState = EVOSTATE_REPLACE_MOVE;
                else if (var == MON_ALREADY_KNOWS_MOVE)
                    break;
                else
                    gTasks[taskId].tState = EVOSTATE_LEARNED_MOVE;
            }
            else // no move to learn, or evolution was canceled
            {
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
                gTasks[taskId].tState++;
            }
        }
        break;
    case EVOSTATE_END:
        if (!gPaletteFade.active)
        {
            if (!(gTasks[taskId].tBits & TASK_BIT_LEARN_MOVE))
                Overworld_PlaySpecialMapMusic();
            if (!gTasks[taskId].tEvoWasStopped)
                CreateShedinja(gTasks[taskId].tPreEvoSpecies, mon);

            DestroyTask(taskId);
            SetMainCallback2(gCB2_AfterEvolution);
        }
        break;
    case EVOSTATE_CANCEL:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            m4aMPlayAllStop();
            BeginNormalPaletteFade(0x6001C, 0, 0x10, 0, RGB_WHITE);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_CANCEL_CRY: // play cry of the pokemon trying to evolve again, evolution has been stopped
        if (!gPaletteFade.active)
        {
            PlayCry_Normal(gTasks[taskId].tPreEvoSpecies, 0);
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_CANCEL_MSG:
        if (IsCryFinished())
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnStoppedEvolving);
            Text_StartPrinter(&gSharedTextWindow, gStringVar4, 144, 2, 15);
            gTasks[taskId].tEvoWasStopped = TRUE;
            gTasks[taskId].tState = EVOSTATE_TRY_LEARN_MOVE;
        }
        break;
    case EVOSTATE_LEARNED_MOVE:
        if (gSharedTextWindow.state == 0 && !IsSEPlaying())
        {
            BufferMoveToLearnIntoBattleTextBuff2();
            PlayFanfare(MUS_LEVEL_UP);
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_PKMNLEARNEDMOVE - BATTLESTRINGS_TABLE_START]);
            Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
            gTasks[taskId].tLearnsFirstMove = 0x40; // re-used as a counter
            gTasks[taskId].tState++;
        }
        break;
    case EVOSTATE_TRY_LEARN_ANOTHER_MOVE:
        if (gSharedTextWindow.state == 0 && !IsSEPlaying() && --gTasks[taskId].tLearnsFirstMove == 0)
            gTasks[taskId].tState = EVOSTATE_TRY_LEARN_MOVE;
        break;
    case EVOSTATE_REPLACE_MOVE:
        switch (gTasks[taskId].tLearnMoveState)
        {
        case MVSTATE_INTRO_MSG_1:
            if (gSharedTextWindow.state == 0 && !IsSEPlaying())
            {
                // "{mon} is trying to learn {move}"
                BufferMoveToLearnIntoBattleTextBuff2();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_TRYTOLEARNMOVE1 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case MVSTATE_INTRO_MSG_2:
            if (gSharedTextWindow.state == 0 && !IsSEPlaying())
            {
                // "But, {mon} can't learn more than four moves"
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_TRYTOLEARNMOVE2 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case MVSTATE_INTRO_MSG_3:
            if (gSharedTextWindow.state != 0)
                break;
            if (!IsSEPlaying())
            {
                // "Delete a move to make room for {move}?"
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_TRYTOLEARNMOVE3 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskId].tLearnMoveYesState = MVSTATE_SHOW_MOVE_SELECT;
                gTasks[taskId].tLearnMoveNoState = MVSTATE_ASK_CANCEL;
                gTasks[taskId].tLearnMoveState++;
            }
        case MVSTATE_PRINT_YES_NO:
            if (gSharedTextWindow.state == 0 && !IsSEPlaying())
            {
                ShowBattleYesNoMenu();
                gTasks[taskId].tLearnMoveState++;
                sEvoCursorPos = 0;
                UpdateBattleYesNoCursor();
            }
            break;
        case MVSTATE_HANDLE_YES_NO:
            // This Yes/No is used for both the initial "delete move?" prompt
            // and for the "stop learning move?" prompt
            // What Yes/No do next is determined by tLearnMoveYesState / tLearnMoveNoState
            if (JOY_NEW(DPAD_UP) && sEvoCursorPos != 0)
            {
                // Moved onto YES
                PlaySE(SE_SELECT);
                BattleDestroyYesNoCursorDummy();
                sEvoCursorPos = 0;
                UpdateBattleYesNoCursor();
            }
            if (JOY_NEW(DPAD_DOWN) && sEvoCursorPos == 0)
            {
                // Moved onto NO
                PlaySE(SE_SELECT);
                BattleDestroyYesNoCursorDummy();
                sEvoCursorPos = 1;
                UpdateBattleYesNoCursor();
            }
            if (JOY_NEW(A_BUTTON))
            {
                HideBattleYesNoMenu();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_EMPTYSTRING3 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                PlaySE(SE_SELECT);

                if (sEvoCursorPos != 0)
                {
                    // NO
                    gTasks[taskId].tLearnMoveState = gTasks[taskId].tLearnMoveNoState;
                }
                else
                {
                    // YES
                    gTasks[taskId].tLearnMoveState = gTasks[taskId].tLearnMoveYesState;
                    if (gTasks[taskId].tLearnMoveState == MVSTATE_SHOW_MOVE_SELECT)
                        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
                }
            }
            if (JOY_NEW(B_BUTTON))
            {
                // Equivalent to selecting NO
                HideBattleYesNoMenu();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_EMPTYSTRING3 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                PlaySE(SE_SELECT);
                gTasks[taskId].tLearnMoveState = gTasks[taskId].tLearnMoveNoState;
            }
            break;
        case MVSTATE_SHOW_MOVE_SELECT:
            if (!gPaletteFade.active)
            {
                ShowSelectMovePokemonSummaryScreen(gPlayerParty, gTasks[taskId].tPartyId,
                            gPlayerPartyCount - 1, CB2_EvolutionSceneLoadGraphics,
                            gMoveToLearn);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case MVSTATE_HANDLE_MOVE_SELECT:
            if (!gPaletteFade.active && gMain.callback2 == CB2_EvolutionSceneUpdate)
            {
                var = GetMoveSlotToReplace();
                if (var == MAX_MON_MOVES)
                {
                    // Didn't select move slot
                    gTasks[taskId].tLearnMoveState = MVSTATE_ASK_CANCEL;
                }
                else
                {
                    // Selected move to forget
                    u16 move = GetMonData(mon, var + MON_DATA_MOVE1);
                    if (IsHMMove2(move))
                    {
                        // Can't forget HMs
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_HMMOVESCANTBEFORGOTTEN - BATTLESTRINGS_TABLE_START]);
                        Text_StartPrinter(&gSharedTextWindow,
                            gDisplayedStringBattle,
                            144,
                            2,
                            15);
                        gTasks[taskId].tLearnMoveState = MVSTATE_RETRY_AFTER_HM;
                    }
                    else
                    {
                        // Forget move
                        PREPARE_MOVE_BUFFER(gBattleTextBuff2, move)

                        RemoveMonPPBonus(mon, var);
                        SetMonMoveSlot(mon, gMoveToLearn, var);
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_123POOF - BATTLESTRINGS_TABLE_START]);
                        Text_StartPrinter(&gSharedTextWindow,
                            gDisplayedStringBattle,
                            144,
                            2,
                            15);
                        gTasks[taskId].tLearnMoveState++;
                    }
                }
            }
            break;
        case MVSTATE_FORGET_MSG_2:
            if (gSharedTextWindow.state == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_PKMNFORGOTMOVE - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case MVSTATE_LEARNED_MOVE:
            if (gSharedTextWindow.state == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_ANDELLIPSIS - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
                gTasks[taskId].tState = EVOSTATE_LEARNED_MOVE;
            }
            break;
        case MVSTATE_ASK_CANCEL:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_STOPLEARNINGMOVE - BATTLESTRINGS_TABLE_START]);
            Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
            gTasks[taskId].tLearnMoveYesState = MVSTATE_CANCEL;
            gTasks[taskId].tLearnMoveNoState = MVSTATE_INTRO_MSG_1;
            gTasks[taskId].tLearnMoveState = MVSTATE_PRINT_YES_NO;
            break;
        case MVSTATE_CANCEL:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_DIDNOTLEARNMOVE - BATTLESTRINGS_TABLE_START]);
            Text_StartPrinter(&gSharedTextWindow, gDisplayedStringBattle, 144, 2, 15);
            gTasks[taskId].tState = EVOSTATE_TRY_LEARN_MOVE;
            break;
        case MVSTATE_RETRY_AFTER_HM:
            if (gSharedTextWindow.state == 0 && !IsSEPlaying())
                gTasks[taskId].tLearnMoveState = MVSTATE_SHOW_MOVE_SELECT;
            break;
        }
        break;
    }
}

// States for the main switch in Task_TradeEvolutionScene
enum {
    T_EVOSTATE_INTRO_MSG,
    T_EVOSTATE_INTRO_CRY,
    T_EVOSTATE_INTRO_SOUND,
    T_EVOSTATE_START_MUSIC,
    T_EVOSTATE_START_SPARKLE_SPIRAL = 4,
    T_EVOSTATE_SPARKLE_ARC = 5,
    T_EVOSTATE_CYCLE_MON_SPRITE,
    T_EVOSTATE_WAIT_CYCLE_MON_SPRITE,
    T_EVOSTATE_SPARKLE_CIRCLE,
    T_EVOSTATE_SPARKLE_SPRAY,
    T_EVOSTATE_EVO_SOUND,
    T_EVOSTATE_EVO_CRY = 11,
    T_EVOSTATE_SET_MON_EVOLVED = 12,
    T_EVOSTATE_TRY_LEARN_MOVE,
    T_EVOSTATE_END,
    T_EVOSTATE_LEARNED_MOVE,
    T_EVOSTATE_TRY_LEARN_ANOTHER_MOVE,
    T_EVOSTATE_REPLACE_MOVE,
};

// States for the switch in T_EVOSTATE_REPLACE_MOVE
enum {
    T_MVSTATE_INTRO_MSG_1,
    T_MVSTATE_INTRO_MSG_2,
    T_MVSTATE_INTRO_MSG_3,
    T_MVSTATE_PRINT_YES_NO,
    T_MVSTATE_HANDLE_YES_NO,
    T_MVSTATE_SHOW_MOVE_SELECT,
    T_MVSTATE_HANDLE_MOVE_SELECT,
    T_MVSTATE_FORGET_MSG,
    T_MVSTATE_LEARNED_MOVE,
    T_MVSTATE_ASK_CANCEL,
    T_MVSTATE_CANCEL,
    T_MVSTATE_RETRY_AFTER_HM,
};

// Compare to Task_EvolutionScene, very similar
static void Task_TradeEvolutionScene(u8 taskId)
{
    u32 var;
    struct Pokemon *mon = (struct Pokemon *)(gTasks[taskId].tMonPtrLo | (gTasks[taskId].tMonPtrHi << 0x10));

    switch (gTasks[taskId].tState)
    {
    case T_EVOSTATE_INTRO_MSG:
        StringExpandPlaceholders(gStringVar4, gText_PkmnIsEvolving);
        Text_StartPrinter(&gTradeAnim->window,
            gStringVar4,
            gTradeAnim->textWindowBaseTileNum,
            2,
            15);
        gTasks[taskId].tState++;
        break;
    case T_EVOSTATE_INTRO_CRY:
        if (gTradeAnim->window.state == 0)
        {
            PlayCry_Normal(gTasks[taskId].tPreEvoSpecies, 0);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_INTRO_SOUND:
        if (IsCryFinished())
        {
            m4aSongNumStop(MUS_EVOLUTION);
            PlaySE(MUS_EVOLUTION_INTRO);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_START_MUSIC:
        if (!IsSEPlaying())
        {
            PlayBGM(MUS_EVOLUTION);
            gTasks[taskId].tState++;
            BeginNormalPaletteFade(0x1C, 4, 0, 0x10, RGB_BLACK);
        }
        break;
    case T_EVOSTATE_START_SPARKLE_SPIRAL:
        if (!gPaletteFade.active)
        {
            REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
            sEvoGraphicsTaskId = EvolutionSparkles_SpiralUpward(17);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_SPARKLE_ARC:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            gTasks[taskId].tState++;
            sEvoInfo.delayTimer = 1;
            sEvoGraphicsTaskId = EvolutionSparkles_ArcDown();
        }
        break;
    case T_EVOSTATE_CYCLE_MON_SPRITE:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            sEvoGraphicsTaskId = CycleEvolutionMonSprite(sEvoInfo.preEvoSpriteId, sEvoInfo.postEvoSpriteId);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_WAIT_CYCLE_MON_SPRITE:
        if (--sEvoInfo.delayTimer == 0)
        {
            sEvoInfo.delayTimer = 3;
            if (!gTasks[sEvoGraphicsTaskId].isActive)
                gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_SPARKLE_CIRCLE:
        sEvoGraphicsTaskId = EvolutionSparkles_CircleInward();
        gTasks[taskId].tState++;
        break;
    case T_EVOSTATE_SPARKLE_SPRAY:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            sEvoGraphicsTaskId = EvolutionSparkles_SprayAndFlash_Trade(gTasks[taskId].tPostEvoSpecies);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_EVO_SOUND:
        if (!gTasks[sEvoGraphicsTaskId].isActive)
        {
            PlaySE(SE_EXP);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_EVO_CRY:
        if (IsSEPlaying())
        {
            PlayCry_Normal(gTasks[taskId].tPostEvoSpecies, 0);
            memcpy(&gPlttBufferUnfaded[BG_PLTT_ID(2)], (void *)(EWRAM_START + 0x9000), 3 * PLTT_SIZE_4BPP);
            BeginNormalPaletteFade(0x1, 0, 16, 0, RGB_BLACK);
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_SET_MON_EVOLVED:
        if (IsCryFinished() && !gPaletteFade.active)
        {
            StringExpandPlaceholders(gStringVar4, gText_CongratsPkmnEvolved);
            Text_StartPrinter(&gTradeAnim->window,
                gStringVar4,
                gTradeAnim->textWindowBaseTileNum,
                2,
                15);
            PlayFanfare(MUS_EVOLVED);
            gTasks[taskId].tState++;
            SetMonData(mon, MON_DATA_SPECIES, (&gTasks[taskId].tPostEvoSpecies));
            CalculateMonStats(mon);
            EvolutionRenameMon(mon, gTasks[taskId].tPreEvoSpecies, gTasks[taskId].tPostEvoSpecies);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskId].tPostEvoSpecies), FLAG_SET_SEEN);
            GetSetPokedexFlag(SpeciesToNationalPokedexNum(gTasks[taskId].tPostEvoSpecies), FLAG_SET_CAUGHT);
            IncrementGameStat(GAME_STAT_EVOLVED_POKEMON);
        }
        break;
    case T_EVOSTATE_TRY_LEARN_MOVE:
        if (gTradeAnim->window.state == 0 && IsFanfareTaskInactive() == TRUE)
        {
            var = MonTryLearningNewMove(mon, gTasks[taskId].tLearnsFirstMove);
            if (var != MOVE_NONE && !gTasks[taskId].tEvoWasStopped)
            {
                u8 nickname[POKEMON_NAME_BUFFER_SIZE];
                gTasks[taskId].tBits |= TASK_BIT_LEARN_MOVE;
                gTasks[taskId].tLearnsFirstMove = FALSE;
                gTasks[taskId].tLearnMoveState = T_MVSTATE_INTRO_MSG_1;
                GetMonData(mon, MON_DATA_NICKNAME, nickname);
                StringCopy_Nickname(gBattleTextBuff1, nickname);

                if (var == MON_HAS_MAX_MOVES)
                    gTasks[taskId].tState = T_EVOSTATE_REPLACE_MOVE;
                else if (var == MON_ALREADY_KNOWS_MOVE)
                    break;
                else
                    gTasks[taskId].tState = T_EVOSTATE_LEARNED_MOVE;
            }
            else
            {
                PlayBGM(MUS_EVOLUTION);
                Text_StartPrinter(&gTradeAnim->window,
                    gText_CommunicationStandby5,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                gTasks[taskId].tState++;
            }
        }
        break;
    case T_EVOSTATE_END:
        if (gTradeAnim->window.state == 0)
        {
            DestroyTask(taskId);
            SetMainCallback2(gCB2_AfterEvolution);
        }
        break;
    case T_EVOSTATE_LEARNED_MOVE:
        if (gTradeAnim->window.state == 0 && !IsSEPlaying())
        {
            BufferMoveToLearnIntoBattleTextBuff2();
            PlayFanfare(MUS_LEVEL_UP);
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_PKMNLEARNEDMOVE - BATTLESTRINGS_TABLE_START]);
            Text_StartPrinter(&gTradeAnim->window,
                gDisplayedStringBattle,
                gTradeAnim->textWindowBaseTileNum,
                2,
                15);
            gTasks[taskId].tLearnsFirstMove = 0x40; // re-used as a counter
            gTasks[taskId].tState++;
        }
        break;
    case T_EVOSTATE_TRY_LEARN_ANOTHER_MOVE:
        if (gTradeAnim->window.state == 0 && IsFanfareTaskInactive() == TRUE && --gTasks[taskId].tLearnsFirstMove == 0)
            gTasks[taskId].tState = T_EVOSTATE_TRY_LEARN_MOVE;
        break;
    case T_EVOSTATE_REPLACE_MOVE:
        switch (gTasks[taskId].tLearnMoveState)
        {
        case T_MVSTATE_INTRO_MSG_1:
            if (gTradeAnim->window.state == 0 && !IsSEPlaying())
            {
                // "{mon} is trying to learn {move}"
                BufferMoveToLearnIntoBattleTextBuff2();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_TRYTOLEARNMOVE1 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case T_MVSTATE_INTRO_MSG_2:
            if (gTradeAnim->window.state == 0 && !IsSEPlaying())
            {
                // "But, {mon} can't learn more than four moves"
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_TRYTOLEARNMOVE2 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case T_MVSTATE_INTRO_MSG_3:
            if (gTradeAnim->window.state != 0)
                break;
            if (!IsSEPlaying())
            {
                // "Delete a move to make room for {move}?"
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_TRYTOLEARNMOVE3 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                gTasks[taskId].tLearnMoveYesState = T_MVSTATE_SHOW_MOVE_SELECT;
                gTasks[taskId].tLearnMoveNoState = T_MVSTATE_ASK_CANCEL;
                gTasks[taskId].tLearnMoveState++;
            }
        case T_MVSTATE_PRINT_YES_NO:
            if (gTradeAnim->window.state == 0 && !IsSEPlaying())
            {
                TextWindow_DrawStdFrame(&gTradeAnim->window, 24, 8, 29, 13);
                sEvoCursorPos = 0;
                Text_InitWindow(&gTradeAnim->window, gText_YesNo, gTradeAnim->textWindowBaseTileNum + 128, 25, 9);
                Text_PrintWindowToEnd(&gTradeAnim->window);
                CreateOutlineCursor(0, TAG_NONE, 0xC, RGB(31, 12, 11), 0x20);
                UpdateEvolutionMoveMenuCursor();
                gTasks[taskId].tLearnMoveState++;
                sEvoCursorPos = 0;
            }
            break;
        case T_MVSTATE_HANDLE_YES_NO:
            // This Yes/No is used for both the initial "delete move?" prompt
            // and for the "stop learning move?" prompt
            // What Yes/No do next is determined by tLearnMoveYesState / tLearnMoveNoState
            if (JOY_NEW(DPAD_UP) && sEvoCursorPos != 0)
            {
                // Moved onto YES
                PlaySE(SE_SELECT);
                EvoDummyFunc2();
                sEvoCursorPos = 0;
                UpdateEvolutionMoveMenuCursor();
            }
            if (JOY_NEW(DPAD_DOWN) && sEvoCursorPos == 0)
            {
                // Moved onto NO
                PlaySE(SE_SELECT);
                EvoDummyFunc2();
                sEvoCursorPos = 1;
                UpdateEvolutionMoveMenuCursor();
            }
            if (JOY_NEW(A_BUTTON))
            {
                Text_EraseWindowRect(&gTradeAnim->window, 0x18, 8, 0x1D, 0xD);
                DestroyMenuCursor();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_EMPTYSTRING3 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                PlaySE(SE_SELECT);
                if (sEvoCursorPos != 0)
                {
                    // NO
                    gTasks[taskId].tLearnMoveState = gTasks[taskId].tLearnMoveNoState;
                }
                else
                {
                    // YES
                    gTasks[taskId].tLearnMoveState = gTasks[taskId].tLearnMoveYesState;
                    if (gTasks[taskId].tLearnMoveState == T_MVSTATE_SHOW_MOVE_SELECT)
                        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
                }
            }
            if (JOY_NEW(B_BUTTON))
            {
                // Equivalent to selecting NO
                Text_EraseWindowRect(&gTradeAnim->window, 0x18, 8, 0x1D, 0xD);
                DestroyMenuCursor();
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_EMPTYSTRING3 - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                PlaySE(SE_SELECT);
                gTasks[taskId].tLearnMoveState = gTasks[taskId].tLearnMoveNoState;
            }
            break;
        case T_MVSTATE_SHOW_MOVE_SELECT:
            if (!gPaletteFade.active)
            {
                ShowSelectMovePokemonSummaryScreen(gPlayerParty, gTasks[taskId].tPartyId,
                            gPlayerPartyCount - 1, CB2_TradeEvolutionSceneLoadGraphics,
                            gMoveToLearn);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case T_MVSTATE_HANDLE_MOVE_SELECT:
            if (!gPaletteFade.active && gMain.callback2 == CB2_TradeEvolutionSceneUpdate)
            {
                var = GetMoveSlotToReplace();
                if (var == MAX_MON_MOVES)
                {
                    // Didn't select move slot
                    gTasks[taskId].tLearnMoveState = T_MVSTATE_ASK_CANCEL;
                }
                else
                {
                    // Selected move to forget
                    u16 move = GetMonData(mon, var + MON_DATA_MOVE1);
                    if (IsHMMove2(move))
                    {
                        // Can't forget HMs
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_HMMOVESCANTBEFORGOTTEN - BATTLESTRINGS_TABLE_START]);
                        Text_StartPrinter(&gTradeAnim->window,
                            gDisplayedStringBattle,
                            gTradeAnim->textWindowBaseTileNum,
                            2,
                            15);
                        gTasks[taskId].tLearnMoveState = T_MVSTATE_RETRY_AFTER_HM;
                    }
                    else
                    {
                        // Forget move
                        PREPARE_MOVE_BUFFER(gBattleTextBuff2, move)

                        RemoveMonPPBonus(mon, var);
                        SetMonMoveSlot(mon, gMoveToLearn, var);
                        BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_123POOF - BATTLESTRINGS_TABLE_START]);
                        Text_StartPrinter(&gTradeAnim->window,
                            gDisplayedStringBattle,
                            gTradeAnim->textWindowBaseTileNum,
                            2,
                            15);
                        gTasks[taskId].tLearnMoveState++;
                    }
                }
            }
            break;
        case T_MVSTATE_FORGET_MSG:
            if (gTradeAnim->window.state == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_PKMNFORGOTMOVE - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                gTasks[taskId].tLearnMoveState++;
            }
            break;
        case T_MVSTATE_LEARNED_MOVE:
            if (gTradeAnim->window.state == 0 && !IsSEPlaying())
            {
                BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_ANDELLIPSIS - BATTLESTRINGS_TABLE_START]);
                Text_StartPrinter(&gTradeAnim->window,
                    gDisplayedStringBattle,
                    gTradeAnim->textWindowBaseTileNum,
                    2,
                    15);
                gTasks[taskId].tState = T_EVOSTATE_LEARNED_MOVE;
            }
            break;
        case T_MVSTATE_ASK_CANCEL:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_STOPLEARNINGMOVE - BATTLESTRINGS_TABLE_START]);
            Text_StartPrinter(&gTradeAnim->window,
                gDisplayedStringBattle,
                gTradeAnim->textWindowBaseTileNum,
                2,
                15);
            gTasks[taskId].tLearnMoveYesState = T_MVSTATE_CANCEL;
            gTasks[taskId].tLearnMoveNoState = T_MVSTATE_INTRO_MSG_1;
            gTasks[taskId].tLearnMoveState = T_MVSTATE_PRINT_YES_NO;
            break;
        case T_MVSTATE_CANCEL:
            BattleStringExpandPlaceholdersToDisplayedString(gBattleStringsTable[STRINGID_DIDNOTLEARNMOVE - BATTLESTRINGS_TABLE_START]);
            Text_StartPrinter(&gTradeAnim->window,
                gDisplayedStringBattle,
                gTradeAnim->textWindowBaseTileNum,
                2,
                15);
            gTasks[taskId].tState = T_EVOSTATE_TRY_LEARN_MOVE;
            break;
        case T_MVSTATE_RETRY_AFTER_HM:
            if (gTradeAnim->window.state == 0 && !IsSEPlaying())
                gTasks[taskId].tLearnMoveState = T_MVSTATE_SHOW_MOVE_SELECT;
            break;
        }
        break;
    }
}

#undef tState
#undef tMonPtrLo
#undef tMonPtrHi
#undef tPreEvoSpecies
#undef tPostEvoSpecies
#undef tCanStop
#undef tBits
#undef tLearnsFirstMove
#undef tLearnMoveState
#undef tLearnMoveYesState
#undef tLearnMoveNoState
#undef tEvoWasStopped
#undef tPartyId

/*
DizzyEgg, 27.08.2017
NOTE:
    Functions below are all unused.
    What's more, they do NOT exist in Emerald.
    That's why I think there is no reason to decompile those,
    as they probably were prototypes for the evolution
    functions.
*/

void EvoScene_UnusedPrototypeLayout(u8 *sourceTiles, u8 *targetTiles)
{
    u32 inRun;
    u8 *pixelByte;
    s32 distance;
    s32 row;
    s32 sourceRun = 0;
    s32 targetRun = 0;
    s32 bestDistance;
    s32 i;
    u32 rowOffset;

    for (row = 0; row < 64; row++)
    {
        sEvoInfo.transitionCounts[row] = 0;
        sEvoInfo.sourceRunCounts[row] = 0;
        sEvoInfo.targetRunCounts[row] = 0;
        for (i = 0; i < 32; i++)
        {
            sEvoInfo.sourceLeftX[row][i] = 0;
            sEvoInfo.sourceRightX[row][i] = 0;
            sEvoInfo.targetLeftX[row][i] = 0;
            sEvoInfo.targetRightX[row][i] = 0;
            sEvoInfo.leftActions[row][i] = 0;
            sEvoInfo.rightActions[row][i] = 0;
            sEvoInfo.currentLeftX[row][i] = 0;
            sEvoInfo.currentRightX[row][i] = 0;
            sEvoInfo.leftStepRemainders[row][i] = 0;
            sEvoInfo.rightStepRemainders[row][i] = 0;
            sEvoInfo.leftStepIncrements[row][i] = 0;
            sEvoInfo.rightStepIncrements[row][i] = 0;
        }
    }

    sEvoInfo.updatesLeft = 64;

    // Scan each row of the 4bpp tiles for nontransparent runs.
    rowOffset = 0;
    for (row = 0; row < 64; row++)
    {
        inRun = 0;
        pixelByte = sourceTiles + rowOffset;

        for (i = 0; i < 64; i++)
        {
            sEvoInfo.pixelBytePtrs[row][i >> 1] = pixelByte;
            switch (inRun)
            {
            case 0:
                switch (i & 1)
                {
                case 0:
                    if (*pixelByte & 0xF)
                    {
                        sEvoInfo.sourceLeftX[row][sEvoInfo.sourceRunCounts[row]] = i;
                        inRun = 1;
                    }
                    break;
                case 1:
                    if (*pixelByte & 0xF0)
                    {
                        sEvoInfo.sourceLeftX[row][sEvoInfo.sourceRunCounts[row]] = i;
                        inRun = 1;
                    }
                    break;
                }
                break;
            case 1:
                switch (i & inRun)
                {
                 case 0:
                    if ((*pixelByte & 0xF) == 0)
                    {
                        sEvoInfo.sourceRightX[row][sEvoInfo.sourceRunCounts[row]] = i - 1;
                        sEvoInfo.sourceRunCounts[row]++;
                        inRun = 0;
                    }
                    break;
                case 1:
                    if ((*pixelByte & 0xF0) == 0)
                    {
                        sEvoInfo.sourceRightX[row][sEvoInfo.sourceRunCounts[row]] = i - 1;
                        sEvoInfo.sourceRunCounts[row]++;
                        inRun = 0;
                    }
                    break;
                }
            }
            if ((i + 1) % 8 == 0)
                pixelByte += TILE_SIZE_4BPP - 3;
            else if (i & 1)
                pixelByte += 1;
        }
        if (inRun)
        {
            sEvoInfo.sourceRightX[row][sEvoInfo.sourceRunCounts[row]] = i;
            sEvoInfo.sourceRunCounts[row]++;
        }
        if (!((row + 1) & 7))
            rowOffset += 8 * TILE_SIZE_4BPP - 7 * 4;
        else
            rowOffset += 4;
    }
    rowOffset = 0;
    for (row = 0; row < 64; row++)
    {
        inRun = 0;
        pixelByte = targetTiles + rowOffset;

        for (i = 0; i < 64; i++)
        {
            switch (inRun)
            {
            case 0:
                switch (i & 1)
                {
                case 0:
                    if (*pixelByte & 0xF)
                    {
                        sEvoInfo.targetLeftX[row][sEvoInfo.targetRunCounts[row]] = i;
                        inRun = 1;
                    }
                    break;
                case 1:
                    if (*pixelByte & 0xF0)
                    {
                        sEvoInfo.targetLeftX[row][sEvoInfo.targetRunCounts[row]] = i;
                        inRun = 1;
                    }
                    break;
                }
                break;
            case 1:
                switch (i & inRun)
                {
                 case 0:
                    if ((*pixelByte & 0xF) == 0)
                    {
                        sEvoInfo.targetRightX[row][sEvoInfo.targetRunCounts[row]] = i - 1;
                        sEvoInfo.targetRunCounts[row]++;
                        inRun = 0;
                    }
                    break;
                case 1:
                    if ((*pixelByte & 0xF0) == 0)
                    {
                        sEvoInfo.targetRightX[row][sEvoInfo.targetRunCounts[row]] = i - 1;
                        sEvoInfo.targetRunCounts[row]++;
                        inRun = 0;
                    }
                    break;
                }
            }
            if (!((i + 1) & 7))
                pixelByte += TILE_SIZE_4BPP - 3;
            else if (i & 1)
                pixelByte += 1;

        }
        if (inRun)
        {
            sEvoInfo.targetRightX[row][sEvoInfo.targetRunCounts[row]] = i;
            sEvoInfo.targetRunCounts[row]++;
        }
        if ((row + 1) % 8 == 0)
            rowOffset += 8 * TILE_SIZE_4BPP - 7 * 4;
        else
            rowOffset += 4;
    }

    // Pair runs by the distance between their endpoints.
    for (row = 0; row < 64; row++)
    {
        if (sEvoInfo.sourceRunCounts[row] < sEvoInfo.targetRunCounts[row])
        {
            for (sourceRun = 0; sourceRun < sEvoInfo.sourceRunCounts[row]; sourceRun++)
            {
                bestDistance = 0x100;

                for (i = 0; i < sEvoInfo.targetRunCounts[row]; i++)
                {
                    if (sEvoInfo.sourceLeftX[row][sourceRun] > sEvoInfo.targetLeftX[row][i])
                        distance = sEvoInfo.sourceLeftX[row][sourceRun] - sEvoInfo.targetLeftX[row][i];
                    else
                        distance = sEvoInfo.targetLeftX[row][i] - sEvoInfo.sourceLeftX[row][sourceRun];

                    if (sEvoInfo.sourceRightX[row][sourceRun] > sEvoInfo.targetRightX[row][i])
                        distance += sEvoInfo.sourceRightX[row][sourceRun] - sEvoInfo.targetRightX[row][i];
                    else
                        distance += sEvoInfo.targetRightX[row][i] - sEvoInfo.sourceRightX[row][sourceRun];

                    if (bestDistance > distance && sEvoInfo.leftActions[row][i] == 0 && sEvoInfo.rightActions[row][i] == 0)
                    {
                        targetRun = i;
                        bestDistance = distance;
                    }
                }
                EvoScene_UnusedPrototypeSetTransition(sourceRun, targetRun, row);
            }

            for (i = 0; i < sEvoInfo.targetRunCounts[row]; i++)
            {
                if (sEvoInfo.leftActions[row][i] == 0 && sEvoInfo.rightActions[row][i] == 0)
                    EvoScene_UnusedPrototypeCenterTransition(i, row);
            }
        }
        if (sEvoInfo.sourceRunCounts[row] == sEvoInfo.targetRunCounts[row])
        {
            for (i = 0; i < sEvoInfo.sourceRunCounts[row]; i++)
                EvoScene_UnusedPrototypeSetTransition(i, i, row);
        }
        if (sEvoInfo.sourceRunCounts[row] > sEvoInfo.targetRunCounts[row])
        {
            for (targetRun = 0; targetRun < sEvoInfo.targetRunCounts[row]; targetRun++)
            {
                bestDistance = 0x100;

                for (i = 0; i < sEvoInfo.sourceRunCounts[row]; i++)
                {
                    if (sEvoInfo.sourceLeftX[row][i] > sEvoInfo.targetLeftX[row][targetRun])
                        distance = sEvoInfo.sourceLeftX[row][i] - sEvoInfo.targetLeftX[row][targetRun];
                    else
                        distance = sEvoInfo.targetLeftX[row][targetRun] - sEvoInfo.sourceLeftX[row][i];

                    if (sEvoInfo.sourceRightX[row][i] > sEvoInfo.targetRightX[row][targetRun])
                        distance += sEvoInfo.sourceRightX[row][i] - sEvoInfo.targetRightX[row][targetRun];
                    else
                        distance += sEvoInfo.targetRightX[row][targetRun] - sEvoInfo.sourceRightX[row][i];

                    if (bestDistance > distance && sEvoInfo.leftActions[row][i] == 0)
                    {
                        sourceRun = i;
                        bestDistance = distance;
                    }
                }
                sEvoInfo.currentLeftX[row][sourceRun] = sEvoInfo.targetLeftX[row][targetRun];
                sEvoInfo.currentRightX[row][sourceRun] = sEvoInfo.targetRightX[row][targetRun];
                sEvoInfo.leftActions[row][sourceRun] = 1;
            }
            for (i = 0; i < sEvoInfo.sourceRunCounts[row]; i++)
            {
                sEvoInfo.targetLeftX[row][i] = sEvoInfo.currentLeftX[row][i];
                sEvoInfo.targetRightX[row][i] = sEvoInfo.currentRightX[row][i];
                if (sEvoInfo.leftActions[row][i] != 0)
                {
                    sEvoInfo.leftActions[row][i] = 0;
                    EvoScene_UnusedPrototypeSetTransition(i, i, row);
                }
                else
                {
                    sEvoInfo.targetLeftX[row][i] = sEvoInfo.targetRightX[row][i] =
                        sEvoInfo.sourceLeftX[row][i] + (sEvoInfo.sourceRightX[row][i] - sEvoInfo.sourceLeftX[row][i]) / 2;
                    sEvoInfo.targetRightX[row][i]--;
                    EvoScene_UnusedPrototypeSetTransition(i, i, row);
                }
            }
        }
    }
}

// Actions for the two ends of each pixel run in the evolution prototype.
enum
{
    EVO_ACTION_NONE,
    EVO_ACTION_SET_LEFT,
    EVO_ACTION_CLEAR_LEFT,
    EVO_ACTION_SET_RIGHT,
    EVO_ACTION_CLEAR_RIGHT,
    EVO_ACTION_WAIT_TO_SET_LEFT,
    EVO_ACTION_WAIT_TO_CLEAR_LEFT,
    EVO_ACTION_WAIT_TO_SET_RIGHT,
    EVO_ACTION_WAIT_TO_CLEAR_RIGHT,
    EVO_ACTION_START_SET_LEFT,
    EVO_ACTION_START_CLEAR_LEFT,
    EVO_ACTION_START_SET_RIGHT,
    EVO_ACTION_START_CLEAR_RIGHT,
};

void EvoScene_UnusedPrototypeSetTransition(s32 sourceRun, s32 targetRun, s32 row)
{
    u32 distance;

    sEvoInfo.currentLeftX[row][targetRun] = sEvoInfo.sourceLeftX[row][sourceRun];
    sEvoInfo.currentRightX[row][targetRun] = sEvoInfo.sourceRightX[row][sourceRun];

    distance = 0;
    if (sEvoInfo.sourceLeftX[row][sourceRun] < sEvoInfo.targetLeftX[row][targetRun])
    {
        sEvoInfo.leftActions[row][targetRun] = EVO_ACTION_CLEAR_RIGHT;
        distance = sEvoInfo.targetLeftX[row][targetRun] - sEvoInfo.sourceLeftX[row][sourceRun];
    }
    else if (sEvoInfo.sourceLeftX[row][sourceRun] > sEvoInfo.targetLeftX[row][targetRun])
    {
        sEvoInfo.leftActions[row][targetRun] = EVO_ACTION_SET_LEFT;
        distance = sEvoInfo.sourceLeftX[row][sourceRun] - sEvoInfo.targetLeftX[row][targetRun];
    }
    sEvoInfo.leftStepIncrements[row][targetRun] = distance * 16;

    distance = 0;
    if (sEvoInfo.sourceRightX[row][sourceRun] < sEvoInfo.targetRightX[row][targetRun])
    {
        sEvoInfo.rightActions[row][targetRun] = EVO_ACTION_SET_RIGHT;
        distance = sEvoInfo.targetRightX[row][targetRun] - sEvoInfo.sourceRightX[row][sourceRun];
    }
    else if (sEvoInfo.sourceRightX[row][sourceRun] > sEvoInfo.targetRightX[row][targetRun])
    {
        sEvoInfo.rightActions[row][targetRun] = EVO_ACTION_CLEAR_LEFT;
        distance = sEvoInfo.sourceRightX[row][sourceRun] - sEvoInfo.targetRightX[row][targetRun];
    }
    sEvoInfo.rightStepIncrements[row][targetRun] = distance * 16;

    sEvoInfo.transitionCounts[row]++;
}

void EvoScene_UnusedPrototypeCenterTransition(u32 run, u32 row)
{
    u8 targetRight = sEvoInfo.targetRightX[row][run];
    u8 targetLeft = sEvoInfo.targetLeftX[row][run];
    s32 distance = targetRight - targetLeft;

    sEvoInfo.currentLeftX[row][run] = sEvoInfo.currentRightX[row][run] = targetLeft + distance / 2;
    sEvoInfo.leftActions[row][run] = EVO_ACTION_WAIT_TO_SET_LEFT;
    sEvoInfo.rightActions[row][run] = EVO_ACTION_WAIT_TO_SET_RIGHT;
    sEvoInfo.transitionCounts[row]++;
    distance = sEvoInfo.currentLeftX[row][run] - sEvoInfo.targetLeftX[row][run];
    sEvoInfo.leftStepIncrements[row][run] = distance * 16;
    distance = sEvoInfo.targetRightX[row][run] - sEvoInfo.currentRightX[row][run];
    sEvoInfo.rightStepIncrements[row][run] = distance * 16;
}

bool32 EvoScene_UnusedPrototypeUpdate(void)
{
    int row, run, step;
    bool32 finished = TRUE;
    int steps;

    if (sEvoInfo.updatesLeft != 0)
        sEvoInfo.updatesLeft--;

    // Each edge accumulates fractional steps and moves by the whole pixels.
    for (row = 0; row < MON_PIC_HEIGHT; row++)
    {
        for (run = 0; run < sEvoInfo.transitionCounts[row]; run++)
        {
            switch (sEvoInfo.leftActions[row][run])
            {
            case EVO_ACTION_NONE:
                break;
            case EVO_ACTION_SET_LEFT:
                finished = FALSE;
                sEvoInfo.leftStepRemainders[row][run] += sEvoInfo.leftStepIncrements[row][run];
                steps = (sEvoInfo.leftStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.leftStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    sEvoInfo.currentLeftX[row][run]--;
                    EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                    if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    {
                        sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                }
                break;
            case EVO_ACTION_CLEAR_LEFT:
                finished = FALSE;
                sEvoInfo.leftStepRemainders[row][run] += sEvoInfo.leftStepIncrements[row][run];
                steps = (sEvoInfo.leftStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.leftStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    {
                        sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                    EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                    sEvoInfo.currentLeftX[row][run]--;
                }
                break;
            case EVO_ACTION_SET_RIGHT:
                finished = FALSE;
                sEvoInfo.leftStepRemainders[row][run] += sEvoInfo.leftStepIncrements[row][run];
                steps = (sEvoInfo.leftStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.leftStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    sEvoInfo.currentLeftX[row][run]++;
                    EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                    if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    {
                        sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                }
                break;
            case EVO_ACTION_CLEAR_RIGHT:
                finished = FALSE;
                sEvoInfo.leftStepRemainders[row][run] += sEvoInfo.leftStepIncrements[row][run];
                steps = (sEvoInfo.leftStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.leftStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    {
                        sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                    EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                    sEvoInfo.currentLeftX[row][run]++;
                }
                break;
            case EVO_ACTION_WAIT_TO_SET_LEFT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentLeftX[row][run]))
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_START_SET_LEFT;
                break;
            case EVO_ACTION_WAIT_TO_CLEAR_LEFT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentLeftX[row][run]))
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_START_CLEAR_LEFT;
                break;
            case EVO_ACTION_WAIT_TO_SET_RIGHT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentLeftX[row][run]))
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_START_SET_RIGHT;
                break;
            case EVO_ACTION_WAIT_TO_CLEAR_RIGHT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentLeftX[row][run]))
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_START_CLEAR_RIGHT;
                break;
            case EVO_ACTION_START_SET_LEFT:
                finished = FALSE;
                EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_SET_LEFT;
                break;
            case EVO_ACTION_START_CLEAR_LEFT:
                finished = FALSE;
                EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_CLEAR_LEFT;
                break;
            case EVO_ACTION_START_SET_RIGHT:
                finished = FALSE;
                EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_SET_RIGHT;
                break;
            case EVO_ACTION_START_CLEAR_RIGHT:
                finished = FALSE;
                EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentLeftX[row][run]);
                if (sEvoInfo.currentLeftX[row][run] == sEvoInfo.targetLeftX[row][run])
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.leftActions[row][run] = EVO_ACTION_CLEAR_RIGHT;
                break;
            }

            switch (sEvoInfo.rightActions[row][run])
            {
            case EVO_ACTION_NONE:
                break;
            case EVO_ACTION_SET_LEFT:
                finished = FALSE;
                sEvoInfo.rightStepRemainders[row][run] += sEvoInfo.rightStepIncrements[row][run];
                steps = (sEvoInfo.rightStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.rightStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    sEvoInfo.currentRightX[row][run]--;
                    EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentRightX[row][run]);
                    if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    {
                        sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                }
                break;
            case EVO_ACTION_CLEAR_LEFT:
                finished = FALSE;
                sEvoInfo.rightStepRemainders[row][run] += sEvoInfo.rightStepIncrements[row][run];
                steps = (sEvoInfo.rightStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.rightStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    {
                        sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                    EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentRightX[row][run]);
                    sEvoInfo.currentRightX[row][run]--;
                }
                break;
            case EVO_ACTION_SET_RIGHT:
                finished = FALSE;
                sEvoInfo.rightStepRemainders[row][run] += sEvoInfo.rightStepIncrements[row][run];
                steps = (sEvoInfo.rightStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.rightStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    sEvoInfo.currentRightX[row][run]++;
                    EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentRightX[row][run]);
                    if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    {
                        sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                }
                break;
            case EVO_ACTION_CLEAR_RIGHT:
                finished = FALSE;
                sEvoInfo.rightStepRemainders[row][run] += sEvoInfo.rightStepIncrements[row][run];
                steps = (sEvoInfo.rightStepRemainders[row][run] & 0xFF00) >> 8;
                sEvoInfo.rightStepRemainders[row][run] &= 0xFF;
                for (step = 0; step < steps; step++)
                {
                    if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    {
                        sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                        break;
                    }
                    EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentRightX[row][run]);
                    sEvoInfo.currentRightX[row][run]++;
                }
                break;
            case EVO_ACTION_WAIT_TO_SET_LEFT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentRightX[row][run]))
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_START_SET_LEFT;
                break;
            case EVO_ACTION_WAIT_TO_CLEAR_LEFT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentRightX[row][run]))
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_START_CLEAR_LEFT;
                break;
            case EVO_ACTION_WAIT_TO_SET_RIGHT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentRightX[row][run]))
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_START_SET_RIGHT;
                break;
            case EVO_ACTION_WAIT_TO_CLEAR_RIGHT:
                finished = FALSE;
                if (EvoScene_UnusedPrototypeCanUpdatePixel(row, sEvoInfo.currentRightX[row][run]))
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_START_CLEAR_RIGHT;
                break;
            case EVO_ACTION_START_SET_LEFT:
                finished = FALSE;
                EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentRightX[row][run]);
                if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_SET_LEFT;
                break;
            case EVO_ACTION_START_CLEAR_LEFT:
                finished = FALSE;
                EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentRightX[row][run]);
                if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_CLEAR_LEFT;
                break;
            case EVO_ACTION_START_SET_RIGHT:
                finished = FALSE;
                EvoScene_UnusedPrototypeSetTileNibble(row, sEvoInfo.currentRightX[row][run]);
                if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_SET_RIGHT;
                break;
            case EVO_ACTION_START_CLEAR_RIGHT:
                finished = FALSE;
                EvoScene_UnusedPrototypeClearTileNibble(row, sEvoInfo.currentRightX[row][run]);
                if (sEvoInfo.currentRightX[row][run] == sEvoInfo.targetRightX[row][run])
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_NONE;
                else
                    sEvoInfo.rightActions[row][run] = EVO_ACTION_CLEAR_RIGHT;
                break;
            }
        }
    }
    return finished;
}

void EvoScene_UnusedPrototypeSetTileNibble(u32 row, u8 x)
{
    u8 *pixelByte = sEvoInfo.pixelBytePtrs[row][x / 2];

    if (x % 2 != 0)
        *pixelByte |= 0xF0;
    else
        *pixelByte |= 0x0F;
}

void EvoScene_UnusedPrototypeClearTileNibble(u32 row, u8 x)
{
    u8 *pixelByte = sEvoInfo.pixelBytePtrs[row][x / 2];
    u8 *comparisonByte = pixelByte + 0x6000;

    if (x % 2 != 0)
    {
        if (!(*comparisonByte & 0xF0))
            *pixelByte &= 0x0F;
    }
    else
    {
        if (!(*comparisonByte & 0x0F))
            *pixelByte &= 0xF0;
    }
}

bool8 EvoScene_UnusedPrototypeCanUpdatePixel(int row, u8 x)
{
    int i;
    s8 inactiveRows;
    s8 left, right;

    if (sEvoInfo.updatesLeft == 0)
        return TRUE;

    // An edge or a row without any actions counts as inactive.
    inactiveRows = 0;
    for (i = 0; i < (int)ARRAY_COUNT(sEvoInfo.leftActions[0]); i++)
    {
        if (row == 0)
        {
            inactiveRows++;
            break;
        }
        if (sEvoInfo.leftActions[row - 1][i] != 0 || sEvoInfo.rightActions[row - 1][i] != 0)
            break;
    }
    if (i == ARRAY_COUNT(sEvoInfo.leftActions[0]))
        inactiveRows++;

    for (i = 0; i < (int)ARRAY_COUNT(sEvoInfo.leftActions[0]); i++)
    {
        if (row == MON_PIC_HEIGHT - 1)
        {
            inactiveRows++;
            break;
        }
        if (sEvoInfo.leftActions[row + 1][i] != 0 || sEvoInfo.rightActions[row + 1][i] != 0)
            break;
    }
    if (i == ARRAY_COUNT(sEvoInfo.leftActions[0]))
        inactiveRows++;

    if (inactiveRows == 2)
        return TRUE;

    // Check nearby 4bpp pixels in the rows above and below.
    left = x - 2;
    if (left < 0)
        left = 0;
    right = x + 2;
    if (right > MON_PIC_WIDTH - 1)
        right = MON_PIC_WIDTH - 1;

    for (i = left; i < right; i++)
    {
        const u8 *pixels;

        if (row == 0)
            break;
        pixels = sEvoInfo.pixelBytePtrs[row - 1][i >> 1];
        if (i & 1)
        {
            if (*pixels & 0xF0)
                return TRUE;
        }
        else if (*pixels & 0x0F)
        {
            return TRUE;
        }
    }

    for (i = left; i < right; i++)
    {
        const u8 *pixels;

        if (row == MON_PIC_HEIGHT - 1)
            break;
        pixels = sEvoInfo.pixelBytePtrs[row + 1][i >> 1];
        if (i & 1)
        {
            if (*pixels & 0xF0)
                return TRUE;
        }
        else if (*pixels & 0x0F)
        {
            return TRUE;
        }
    }

    return FALSE;
}

static void EvoDummyFunc(void)
{
}

static void VBlankCB_EvolutionScene(void)
{
    REG_BG0CNT = BGCNT_SCREENBASE(24) | BGCNT_16COLOR | BGCNT_TXT256x256 | BGCNT_AFF512x512 | BGCNT_PRIORITY(3); // 0x9803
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

static void VBlankCB_TradeEvolutionScene(void)
{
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

static void UpdateEvolutionMoveMenuCursor(void)
{
    SetOutlineCursorPosition(200, 72 + (sEvoCursorPos * 16));
}

static void EvoDummyFunc2(void)
{

}
