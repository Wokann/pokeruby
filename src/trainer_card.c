#include "global.h"
#include "scanline_effect.h"
#include "palette.h"
#include "task.h"
#include "main.h"
#include "link.h"
#include "sound.h"
#include "sprite.h"
#include "overworld.h"
#include "menu.h"
#include "m4a.h"
#include "event_data.h"
#include "field_effect.h"
#include "easy_chat.h"
#include "ewram.h"
#include "money.h"
#include "strings.h"
#include "string_util.h"
#include "trainer_card.h"
#include "international_string_util.h"
#include "pokedex.h"
#include "save_menu_util.h"
#include "graphics.h"
#include "contest_util.h"
#include "util.h"
#include "constants/songs.h"
#include "constants/flags.h"
#include "constants/rgb.h"

struct TrainerCardData
{
    /*0x00*/ u8 mainState;
    /*0x01*/ bool8 isLink;
    /*0x02*/ u8 starCount;
    /*0x03*/ bool8 onBack;
    /*0x04*/ bool8 allowDMACopy;
    /*0x05*/ bool8 showColon;
    /*0x06*/ u8 timeColonBlinkTimer; /* Used to flash colon */
    /*0x07*/ bool8 hasPokedex;
    /*0x08*/ bool8 hasHofResult;
    /*0x09*/ bool8 hasLinkResults;
    /*0x0A*/ bool8 hasBattleTowerWins;
    /*0x0B*/ bool8 showContestRecord;
    /*0x0C*/ bool8 showMixingRecord;
    /*0x0D*/ bool8 hasTrades;
    /*0x0E*/ bool8 badgeCount[NUM_BADGES];
    /*0x16*/ u8 filler_16[10];
    /*0x20*/ u8 easyChatProfile[TRAINER_CARD_PROFILE_LENGTH][0x10];
    /*0x60*/ MainCallback callback2;
    /*0x64*/ struct TrainerCard trainerCard;
    /*0x9C*/ u8 language;
};

// EWRAM
EWRAM_DATA struct TrainerCard gTrainerCards[4] = {0};

//this file's functions

bool8 TrainerCard_Init(struct Task *);
bool8 TrainerCard_WaitForFadeInToFinish(struct Task *);
bool8 TrainerCard_WaitForKeys(struct Task *);
bool8 TrainerCard_StartFlipAnimation(struct Task *);
bool8 TrainerCard_WaitForFlipToFinish(struct Task *);
bool8 TrainerCard_FadeOut(struct Task *);
bool8 TrainerCard_WaitForFadeOutToFinishAndQuit(struct Task *);
static void CB2_InitTrainerCard(void);
static void CB2_TrainerCard(void);
static void VblankCb_TrainerCard(void);
static void TrainerCard_InitScreenForPlayer(MainCallback callback);
static void TrainerCard_InitScreenForLinkPlayer(u8 cardId, MainCallback callback);
void TrainerCard_FillTrainerCardStruct(void);
static void Task_TrainerCardData(u8);
static u32 GetCappedGameStat(u8 statId, u32 maxValue);
static u8 GetRubyTrainerStars(struct TrainerCard *);
static void ResetGpuRegs(void);
static void EnableTrainerCardDisplay(void);
static void TrainerCard_ClearBgVram(void);
static void TrainerCard_ClearOam(void);
static void InitTrainerCardBgs(void);
static void InitTrainerCardData(void);
static void SetDataFromTrainerCard(void);
static void TrainerCard_ResetRenderState(void);
static void InitTrainerCardWindow(void);
static void LoadTrainerCardGraphicsAndDrawCard(void);
static void TrainerCard_LoadTrainerGfx(void);
static void TrainerCard_InitNoop(void);
static void TrainerCard_StartStateMachine(void);
static void TrainerCard_CreateStateMachine(void);
static void Task_TrainerCard(u8 taskId);
static void TrainerCard_CreatePrintPlayTimeTask(void);
static void TrainerCard_DestroyPlayTimeTask(void);
static void Task_PrintTimeOnCard(u8 taskId);
static void FlipTrainerCard(void);
static bool8 IsCardFlipTaskActive(void);
static void Task_DoCardFlipTask(u8 taskId);
static bool8 Task_BeginCardFlip(struct Task *task);
static bool8 Task_AnimateCardFlipDown(struct Task *task);
static bool8 Task_DrawFlippedCardSide(struct Task *task);
static bool8 Task_AnimateCardFlipUp(struct Task *task);
static bool8 Task_EndCardFlip(struct Task *task);
static void HblankCb_TrainerCard(void);
static void TrainerCard_DrawCard(void);
static void TrainerCard_DrawCardFront(void);
static void TrainerCard_DrawCardBack(void);
static void TrainerCard_ResetOffsetRegisters(void);
static void TrainerCard_CopyGraphics(void);
static void TrainerCard_LoadPalettes(void);
static void TrainerCard_LoadTrainerGraphics(void);
static void TrainerCard_LoadFrontTilemap(void);
static void TrainerCard_LoadBackTilemap(void);
static void TrainerCard_LoadBackgroundTilemap(void);
static void TrainerCard_LoadTrainerTilemap(void);
static void TrainerCard_DrawStars(void);
static void TrainerCard_DisplayBadges(void);
static void TrainerCard_ClearTrainerGraphics(void);
static void TrainerCard_ClearPokedexLabel(void);
static void PrintAllOnCardFront(void);
static void PrintAllOnCardBack(void);
static void PrintIdOnCard(void);
static void PrintMoneyOnCard(void);
static void PrintPokedexOnCard(void);
static void TrainerCard_Front_GetPlayTimeString(u8 *playTimeString, s16 colon);
static void PrintProfilePhraseOnCard(void);
static void PrintNameOnCardBack(void);
static void TrainerCard_Back_PrintHallOfFameTime_Label(void);
static void PrintHofDebutTimeOnCard(void);
static void TrainerCard_Back_PrintLinkBattlesLabel(void);
static void PrintLinkBattleResultsOnCard(void);
static void TrainerCard_Back_PrintBattleTower_Label(void);
static void PrintBattleFacilityStringOnCard(void);
static void TrainerCard_Back_PrintLinkContests_Label(void);
static void PrintContestStringOnCard(void);
static void TrainerCard_Back_PrintLinkPokeblocks_Label(void);
static void PrintPokeblockStringOnCard(void);
static void TrainerCard_Back_PrintPokemonTrades_Label(void);
static void PrintTradesStringOnCard(void);
void TrainerCard_PrintPlayerGender(u16 left, u16 top);

static const u16 sHoennTrainerCardFemaleBg_Pal[];
static const u16 sHoennTrainerCardBadges_Pal[];
static const u16 sTrainerCardStar_Pal[];
static const u16 *const sHoennTrainerCardPals[];
extern const u16 gTrainerCardBackStatValues_Pal[];

#define BADGE_TILE_START 164

static const u8 sHoennTrainerCardBadges_Gfx[] = INCGFX_U8("graphics/trainer_card/badges.png", ".4bpp");

static struct TrainerCardData * const sData = (struct TrainerCardData *)gSharedMem;

#if DEBUG
static const struct TrainerCard sTestTrainerCard =
{
    .gender = FEMALE,
    .stars = 4,
    .hasPokedex = TRUE,
    .caughtAllHoenn = TRUE,
    .hasAllPaintings = TRUE,
    .hofDebutHours = 999,
    .hofDebutMinutes = 99,
    .hofDebutSeconds = 99,
    .caughtMonsCount = 411,
    .trainerId = 12345,
    .playTimeHours = 99,
    .playTimeMinutes = 99,
    .linkBattleWins = 9999,
    .linkBattleLosses = 9999,
    .battleTowerWins = 9999,
    .battleTowerStraightWins = 9999,
    .contestsWithFriends = 999,
    .pokeblocksWithFriends = 0xFFFF,
    .pokemonTrades = 0xFFFF,
    .money = 99999,
    .easyChatProfile = {1, 2, 3, 4},
    .playerName = DTR("てすと", "TEST"),
};
#endif

enum
{
    STATE_INIT,
    STATE_WAIT_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_START_FLIP,
    STATE_WAIT_FLIP_TO_BACK,
    STATE_CLOSE_CARD,
    STATE_WAIT_FADE_OUT,
};

static bool8 (*const sTrainerCardStateMachine[])(struct Task *) =
{
    [STATE_INIT]              = TrainerCard_Init,
    [STATE_WAIT_FADE_IN]      = TrainerCard_WaitForFadeInToFinish,
    [STATE_HANDLE_INPUT]      = TrainerCard_WaitForKeys,
    [STATE_START_FLIP]        = TrainerCard_StartFlipAnimation,
    [STATE_WAIT_FLIP_TO_BACK] = TrainerCard_WaitForFlipToFinish,
    [STATE_CLOSE_CARD]        = TrainerCard_FadeOut,
    [STATE_WAIT_FADE_OUT]     = TrainerCard_WaitForFadeOutToFinishAndQuit,
};

static bool8 (*const sTrainerCardFlipTasks[])(struct Task *) =
{
    Task_BeginCardFlip,
    Task_AnimateCardFlipDown,
    Task_DrawFlippedCardSide,
    Task_AnimateCardFlipUp,
    Task_EndCardFlip,
};

enum
{
    TD_SHOWING_LINK_CARD,
    TD_CARD_INDEX,
    TD_CALLBACK,
};

#if DEBUG
static u8 sDebugTrainerCardMode;
#endif

void ShowPlayerTrainerCard(MainCallback callback)
{
#if DEBUG
    sDebugTrainerCardMode = FALSE;
#endif
    TrainerCard_InitScreenForPlayer(callback);
    SetMainCallback2(CB2_InitTrainerCard);
    sData->language = GAME_LANGUAGE;
}

void ShowTrainerCardInLink(u8 cardId, MainCallback callback)
{
#if DEBUG
    sDebugTrainerCardMode = FALSE;
#endif
    TrainerCard_InitScreenForLinkPlayer(cardId, callback);
    SetMainCallback2(CB2_InitTrainerCard);
    sData->language = gLinkPlayers[gLinkPlayerObjectEvents[cardId].linkPlayerId].language;
}

#if DEBUG
void Debug_ShowPlayerTrainerCard(MainCallback callback)
{
    sDebugTrainerCardMode = TRUE;
    TrainerCard_InitScreenForPlayer(callback);
    SetMainCallback2(CB2_InitTrainerCard);
    sData->language = GAME_LANGUAGE;
}

void Debug_ShowTestLinkTrainerCard(MainCallback callback)
{
    memcpy(&gTrainerCards[0], &sTestTrainerCard, sizeof(struct TrainerCard));
    sDebugTrainerCardMode=TRUE;
    TrainerCard_InitScreenForLinkPlayer(0, callback);
    SetMainCallback2(CB2_InitTrainerCard);
    sData->language = GAME_LANGUAGE;
}

void Debug_FillTrainerCardsWithTestData()
{
    int i;

    for (i = 0; i < 4; i++)
        memcpy(&gTrainerCards[i], &sTestTrainerCard, sizeof(struct TrainerCard));
}
#endif

static void CB2_InitTrainerCard(void)
{
    switch (gMain.state)
    {
    case 0:
        ResetGpuRegs();
        InitTrainerCardData();
        gMain.state++;
        break;
    case 1:
        TrainerCard_ClearBgVram();
        gMain.state++;
        break;
    case 2:
        TrainerCard_ClearOam();
        gMain.state++;
        break;
    case 3:
        InitTrainerCardBgs();
        TrainerCard_ResetRenderState();
        gMain.state++;
        break;
    case 4:
        InitTrainerCardWindow();
        gMain.state++;
    case 5:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 6:
        TrainerCard_LoadTrainerGfx();
        gMain.state++;
        break;
    case 7:
        LoadTrainerCardGraphicsAndDrawCard();
        gMain.state++;
        break;
    case 8:
        TrainerCard_InitNoop();
        TrainerCard_StartStateMachine();
        EnableTrainerCardDisplay();
        SetMainCallback2(CB2_TrainerCard);
        break;
    }
}

static void CB2_TrainerCard(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VblankCb_TrainerCard(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    sData->timeColonBlinkTimer++;
    if (sData->timeColonBlinkTimer >= 60)
    {
        sData->timeColonBlinkTimer = 0;
        sData->showColon ^= 1;
    }
    if (sData->allowDMACopy)
        DmaCopy16(3, &gScanlineEffectRegBuffers[0], &gScanlineEffectRegBuffers[1], DISPLAY_HEIGHT * sizeof(u16));
}

static void TrainerCard_InitScreenForPlayer(MainCallback callback)
{
    u8 taskId = CreateTask(Task_TrainerCardData, 0xFF);
    struct Task *task = &gTasks[taskId];
    task->data[TD_SHOWING_LINK_CARD] = FALSE;
    StoreWordInTwoHalfwords(&task->data[TD_CALLBACK], (u32)callback);
}

static void TrainerCard_InitScreenForLinkPlayer(u8 cardId, MainCallback callback)
{
    u8 taskId = CreateTask(Task_TrainerCardData, 0xFF);

    struct Task *task = &gTasks[taskId];
    task->data[TD_SHOWING_LINK_CARD] = TRUE;
    task->data[TD_CARD_INDEX] = cardId;
    StoreWordInTwoHalfwords(&task->data[TD_CALLBACK], (u32)callback);
}

void TrainerCard_FillTrainerCardStruct(void)
{
    u8 taskId = FindTaskIdByFunc(Task_TrainerCardData);
    struct Task *task = &gTasks[taskId];
    sData->isLink = task->data[TD_SHOWING_LINK_CARD];

    LoadWordFromTwoHalfwords((u16 *)&task->data[TD_CALLBACK], (u32 *)&sData->callback2);

    if (sData->isLink)
    {
        sData->trainerCard = gTrainerCards[task->data[TD_CARD_INDEX]];
    }
    else
    {
        TrainerCard_GenerateCardForPlayer(&sData->trainerCard);
    }
}

static void Task_TrainerCardData(u8 taskId)
{
}

void TrainerCard_GenerateCardForPlayer(struct TrainerCard *trainerCard)
{
    u32 playTime;
    bool8 hasAllPaintings;
    u8 i;

    trainerCard->gender = gSaveBlock2.playerGender;
    trainerCard->playTimeHours = gSaveBlock2.playTimeHours;
    trainerCard->playTimeMinutes = gSaveBlock2.playTimeMinutes;

    playTime = GetGameStat(GAME_STAT_FIRST_HOF_PLAY_TIME);
    if (!GetGameStat(GAME_STAT_ENTERED_HOF))
        playTime = 0;
    trainerCard->hofDebutHours = playTime >> 16;
    trainerCard->hofDebutMinutes = (playTime >> 8) & 0xFF;
    trainerCard->hofDebutSeconds = playTime & 0xFF;

    trainerCard->hasPokedex = FlagGet(FLAG_SYS_POKEDEX_GET);
    trainerCard->caughtAllHoenn = HasAllHoennMons();
    trainerCard->caughtMonsCount = GetCaughtMonsCount();

    trainerCard->trainerId = (gSaveBlock2.playerTrainerId[1] << 8) | gSaveBlock2.playerTrainerId[0];

    // Link Cable Battles
    trainerCard->linkBattleWins = GetCappedGameStat(GAME_STAT_LINK_BATTLE_WINS, 9999);
    trainerCard->linkBattleLosses = GetCappedGameStat(GAME_STAT_LINK_BATTLE_LOSSES, 9999);

    // Contests w/ Friends
    trainerCard->contestsWithFriends = GetCappedGameStat(GAME_STAT_WON_LINK_CONTEST, 999);

    // Pokéblocks w/ Friends
    trainerCard->pokeblocksWithFriends = GetCappedGameStat(GAME_STAT_POKEBLOCKS_WITH_FRIENDS, 0xFFFF);

    // Pokémon Trades
    trainerCard->pokemonTrades = GetCappedGameStat(GAME_STAT_POKEMON_TRADES, 0xFFFF);

    // Battle Tower
    trainerCard->battleTowerWins = gSaveBlock2.battleTower.totalBattleTowerWins;
    trainerCard->battleTowerStraightWins = gSaveBlock2.battleTower.bestBattleTowerWinStreak;
    if (trainerCard->battleTowerWins > 9999)
    {
        trainerCard->battleTowerWins = 9999;
    }
    if (trainerCard->battleTowerStraightWins > 9999)
    {
        trainerCard->battleTowerStraightWins = 9999;
    }

    hasAllPaintings = FALSE;
    if (CountPlayerMuseumPaintings() >= CONTEST_CATEGORIES_COUNT)
    {
        hasAllPaintings = TRUE;
    }
    trainerCard->hasAllPaintings = hasAllPaintings;

    trainerCard->money = gSaveBlock1.money;

    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
    {
        trainerCard->easyChatProfile[i] = gSaveBlock1.easyChatProfile[i];
    }

    for (i = 0; i < (PLAYER_NAME_LENGTH + 1); i++)
    {
        trainerCard->playerName[i] = gSaveBlock2.playerName[i];
    }

    trainerCard->stars = GetRubyTrainerStars(trainerCard);
}

u8 GetTrainerCardStars(u8 cardId)
{
    return gTrainerCards[cardId].stars;
}

static u32 GetCappedGameStat(u8 statId, u32 maxValue)
{
    u32 statValue = GetGameStat(statId);

    return min(maxValue, statValue);
}

static u8 GetRubyTrainerStars(struct TrainerCard *trainerCard)
{
    u8 stars = 0;

    if (trainerCard->hofDebutHours || trainerCard->hofDebutMinutes || trainerCard->hofDebutSeconds)
        stars++;
    if (trainerCard->caughtAllHoenn)
        stars++;
    if (trainerCard->battleTowerStraightWins > 49)
        stars++;
    if (trainerCard->hasAllPaintings)
        stars++;

    return stars;
}

static void ResetGpuRegs(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    REG_DISPCNT = 0;
}

static void EnableTrainerCardDisplay(void)
{
    u16 savedIme;

    SetVBlankCallback(VblankCb_TrainerCard);

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK | INTR_FLAG_HBLANK;
    REG_IME = savedIme;

    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR | DISPSTAT_HBLANK_INTR;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
}

void TrainerCard_ClearBgVram(void)
{
    DmaFillLarge16(3, 0, (void *)VRAM, BG_VRAM_SIZE, 0x1000);
}

void TrainerCard_ClearOam(void)
{
    DmaFill16Defvars(3, 0, (void *)OAM, OAM_SIZE);
}

void InitTrainerCardBgs(void)
{
    REG_BG0CNT = 0;
    REG_BG1CNT = 0;
    REG_BG2CNT = 0;
    REG_BG3CNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;

    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(8)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(9)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(10) | BGCNT_16COLOR | BGCNT_TXT256x256;
}

static void InitTrainerCardData(void)
{
    u8 i;

    TrainerCard_FillTrainerCardStruct();
    sData->mainState = STATE_INIT;
    sData->onBack = FALSE;
    sData->allowDMACopy = FALSE;
    sData->starCount = sData->trainerCard.stars;
    sData->showColon = FALSE;
    sData->timeColonBlinkTimer = 0;
    for (i = 0; i < TRAINER_CARD_PROFILE_LENGTH; i++)
        CopyEasyChatWord(sData->easyChatProfile[i], sData->trainerCard.easyChatProfile[i]);
    SetDataFromTrainerCard();
}

static void SetDataFromTrainerCard(void)
{
    sData->hasPokedex = FALSE;
    sData->hasHofResult = FALSE;
    sData->hasLinkResults = FALSE;
    sData->hasBattleTowerWins = FALSE;
    sData->showContestRecord = FALSE;
    sData->showMixingRecord = FALSE;
    sData->hasTrades = FALSE;
    memset(sData->badgeCount, 0, sizeof(sData->badgeCount));
    if (sData->trainerCard.hasPokedex)
        sData->hasPokedex++;

    if (sData->trainerCard.hofDebutHours
     || sData->trainerCard.hofDebutMinutes
     || sData->trainerCard.hofDebutSeconds)
        sData->hasHofResult++;

    if (sData->trainerCard.linkBattleWins || sData->trainerCard.linkBattleLosses)
        sData->hasLinkResults++;

    if (sData->trainerCard.battleTowerWins || sData->trainerCard.battleTowerStraightWins)
        sData->hasBattleTowerWins++;

    if (sData->trainerCard.contestsWithFriends != 0)
        sData->showContestRecord++;

    if (sData->trainerCard.pokeblocksWithFriends != 0)
        sData->showMixingRecord++;

    if (sData->trainerCard.pokemonTrades)
        sData->hasTrades++;

    if (!sData->isLink)
    {
        u32 badgeFlag;
        int i;

        for (i = 0, badgeFlag = FLAG_BADGE01_GET; badgeFlag < FLAG_BADGE01_GET + NUM_BADGES; badgeFlag++, i++)
        {
            if (FlagGet(badgeFlag))
                sData->badgeCount[i]++;
        }
    }

#if DEBUG
    if (sDebugTrainerCardMode != FALSE)
    {
        sData->hasHofResult = TRUE;
        sData->hasLinkResults = TRUE;
        sData->hasBattleTowerWins = TRUE;
        sData->showContestRecord = TRUE;
        sData->showMixingRecord = TRUE;
        sData->hasTrades = TRUE;
        memset(sData->badgeCount, TRUE, sizeof(sData->badgeCount));
    }
#endif
}

void TrainerCard_ResetRenderState()
{
    ResetPaletteFade();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
}

void InitTrainerCardWindow()
{
    Text_LoadWindowTemplate(&gWindowTemplate_TrainerCard);
    MultistepInitMenuWindowBegin(&gWindowTemplate_TrainerCard);
}

static void LoadTrainerCardGraphicsAndDrawCard()
{
    TrainerCard_ResetOffsetRegisters();
    TrainerCard_CopyGraphics();
    TrainerCard_LoadBackgroundTilemap();
    TrainerCard_DrawCard();
}

static void TrainerCard_LoadTrainerGfx()
{
    TrainerCard_LoadTrainerGraphics();
}

static void TrainerCard_InitNoop(void)
{
}

static void TrainerCard_StartStateMachine()
{
    TrainerCard_CreateStateMachine();
}

static void TrainerCard_CreateStateMachine(void)
{
    u8 taskId;

    taskId = CreateTask(Task_TrainerCard, 0);
    Task_TrainerCard(taskId);
}

static void Task_TrainerCard(u8 taskId)
{
    while (sTrainerCardStateMachine[sData->mainState](&gTasks[taskId]) != 0)
        ;
}

bool8 TrainerCard_Init(struct Task *task)
{
    sData->showColon = gSaveBlock2.playTimeSeconds & 1;
    sData->timeColonBlinkTimer = gSaveBlock2.playTimeVBlanks;
    TrainerCard_CreatePrintPlayTimeTask();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    sData->mainState++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForFadeInToFinish(struct Task *task)
{
    if (!gPaletteFade.active)
        sData->mainState++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForKeys(struct Task *task)
{
    if (JOY_NEW(B_BUTTON))
    {
        sData->mainState = STATE_CLOSE_CARD;
        return TRUE;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        // A flips the card from front to back, then closes it on the next press.
        if (sData->onBack)
        {
            sData->mainState = STATE_CLOSE_CARD;
        }
        else
        {
            sData->onBack ^= 1;
            sData->mainState = STATE_START_FLIP;
        }
        return TRUE;
    }
#if DEBUG
    else if (sDebugTrainerCardMode && JOY_NEW(R_BUTTON))
    {
        sData->starCount++;
        sData->starCount %= 5;
        TrainerCard_LoadPalettes();
        if (sData->onBack == FALSE)
            TrainerCard_DrawStars();
    }
#endif

    return FALSE;
}

bool8 TrainerCard_StartFlipAnimation(struct Task *task)
{
    FlipTrainerCard();
    PlaySE(SE_CARD);
    sData->mainState++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForFlipToFinish(struct Task *task)
{
    if (IsCardFlipTaskActive())
        sData->mainState = STATE_HANDLE_INPUT;
    return FALSE;
}

bool8 TrainerCard_FadeOut(struct Task *task)
{
    TrainerCard_DestroyPlayTimeTask();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sData->mainState++; /* Advance state machine */
    return FALSE;
}

bool8 TrainerCard_WaitForFadeOutToFinishAndQuit(struct Task *task)
{
    if (!gPaletteFade.active)
        SetMainCallback2(sData->callback2);
    return FALSE;
}

static void TrainerCard_CreatePrintPlayTimeTask(void)
{
    CreateTask(Task_PrintTimeOnCard, 0);
    BasicInitMenuWindow(&gWindowTemplate_TrainerCard);
}

static void TrainerCard_DestroyPlayTimeTask(void)
{
    u8 taskId = FindTaskIdByFunc(Task_PrintTimeOnCard);

    if (taskId != TASK_NONE)
        DestroyTask(taskId);
}

#define tTimeColonVisible        data[0]
#define tLastTimeColonBlinkState data[1]

static void Task_PrintTimeOnCard(u8 taskId)
{
    u8 buffer[32];
    struct Task *task = &gTasks[taskId];

    // Blink the : in play time
    if (sData->showColon != task->tLastTimeColonBlinkState)
    {
        task->tLastTimeColonBlinkState = sData->showColon;
        task->tTimeColonVisible ^= TRUE;
    }
    TrainerCard_Front_GetPlayTimeString(buffer, task->tTimeColonVisible);
    Menu_PrintText(buffer, 10, 12);
}

#undef tTimeColonVisible
#undef tLastTimeColonBlinkState

#define tFlipState data[0]
#define tCardTop   data[1]

static void FlipTrainerCard(void)
{
    u8 taskId = CreateTask(Task_DoCardFlipTask, 0);
    Task_DoCardFlipTask(taskId);
}

// Returns TRUE once the flip task has finished.
static bool8 IsCardFlipTaskActive(void)
{
    if (FindTaskIdByFunc(Task_DoCardFlipTask) == TASK_NONE)
        return TRUE;
    else
        return FALSE;
}

static void Task_DoCardFlipTask(u8 taskId)
{
    while(sTrainerCardFlipTasks[gTasks[taskId].tFlipState](&gTasks[taskId]))
        ;
}

static bool8 Task_BeginCardFlip(struct Task *task)
{
    u32 i;

    sData->allowDMACopy = FALSE;
    ScanlineEffect_Clear();
    for (i = 0; i < DISPLAY_HEIGHT; i++)
        gScanlineEffectRegBuffers[1][i] = -4;
    SetHBlankCallback(HblankCb_TrainerCard);
    sData->allowDMACopy = TRUE;
    task->tFlipState++;
    return FALSE;
}

// Note: Cannot be DISPLAY_HEIGHT / 2, or cardHeight will be 0
#define CARD_FLIP_Y ((DISPLAY_HEIGHT / 2) - 1)

static bool8 Task_AnimateCardFlipDown(struct Task *task)
{
    u32 cardHeight, offsetStep, stepDelta, cardTop, offset, bottomOffset, cardBottom, bgVOffset;
    s16 i;

    sData->allowDMACopy = FALSE;
    task->tCardTop += 3;
    if (task->tCardTop > CARD_FLIP_Y)
        task->tCardTop = CARD_FLIP_Y;

    cardTop = task->tCardTop;
    cardBottom = DISPLAY_HEIGHT - cardTop;
    cardHeight = cardBottom - cardTop;
    offset = -cardTop << 16;
    offsetStep = (DISPLAY_HEIGHT << 16) / cardHeight;
    offsetStep -= 1 << 16;
    bottomOffset = offset;
    bottomOffset += offsetStep * cardHeight;
    stepDelta = offsetStep / cardHeight;
    offsetStep *= 2;

    for (i = 0; i < cardTop; i++)
        gScanlineEffectRegBuffers[0][i] = (u32)-i + -4;
    for (; i < (s16)cardBottom; i++)
    {
        bgVOffset = offset >> 16;
        offset += offsetStep;
        offsetStep -= stepDelta;
        gScanlineEffectRegBuffers[0][i] = bgVOffset + -4;
    }
    for (bgVOffset = bottomOffset >> 16; i < DISPLAY_HEIGHT;
        // WHAT?!
        gScanlineEffectRegBuffers[0][i] = bgVOffset + -4,
        i++);

    sData->allowDMACopy = TRUE;
    if (task->tCardTop > 74)
        task->tFlipState++;

    return FALSE;
}

static bool8 Task_DrawFlippedCardSide(struct Task *task)
{
    TrainerCard_DestroyPlayTimeTask();
    TrainerCard_DrawCard();
    if (!sData->onBack)
    {
        // Unreachable: TrainerCard_WaitForKeys only starts a flip after setting onBack.
        TrainerCard_CreatePrintPlayTimeTask();
    }
    task->tFlipState++;
    return TRUE;
}

static bool8 Task_AnimateCardFlipUp(struct Task *task)
{
    u32 cardHeight, offsetStep, stepDelta, cardTop, offset, bottomOffset, cardBottom, bgVOffset;
    s16 i;

    sData->allowDMACopy = FALSE;
    task->tCardTop -= 3;
    if (task->tCardTop <= 0)
        task->tCardTop = 0;

    cardTop = task->tCardTop;
    cardBottom = DISPLAY_HEIGHT - cardTop;
    cardHeight = cardBottom - cardTop;
    offset = -cardTop << 16;
    offsetStep = (DISPLAY_HEIGHT << 16) / cardHeight;
    offsetStep -= 1 << 16;
    bottomOffset = offset;
    bottomOffset += offsetStep * cardHeight;
    stepDelta = offsetStep / cardHeight;
    offsetStep /= 2;

    for (i = 0; i < cardTop; i++)
        gScanlineEffectRegBuffers[0][i] = (u32)-i + -4;
    for (; i < (s16)cardBottom; i++)
    {
        bgVOffset = offset >> 16;
        offset += offsetStep;
        offsetStep += stepDelta;
        gScanlineEffectRegBuffers[0][i] = bgVOffset + -4;
    }
    for (bgVOffset = bottomOffset >> 16; i < DISPLAY_HEIGHT;
        // WHAT?!
        gScanlineEffectRegBuffers[0][i] = bgVOffset + -4,
        i++);

    sData->allowDMACopy = TRUE;
    if (task->tCardTop <= 0)
        task->tFlipState++;

    return FALSE;
}

static bool8 Task_EndCardFlip(struct Task *task)
{
    sData->allowDMACopy = FALSE;
    SetHBlankCallback(NULL);
    TrainerCard_ResetOffsetRegisters();
    DestroyTask(FindTaskIdByFunc(Task_DoCardFlipTask));
    return FALSE;
}

#undef tFlipState
#undef tCardTop

static void HblankCb_TrainerCard(void)
{
    u16 bgVOffset = gScanlineEffectRegBuffers[1][REG_VCOUNT & 0xFF];

    REG_BG0VOFS = bgVOffset;
    REG_BG1VOFS = bgVOffset;
    REG_BG2VOFS = bgVOffset;
}

static void TrainerCard_DrawCard(void)
{
    if (sData->onBack)
        TrainerCard_DrawCardBack();
    else
        TrainerCard_DrawCardFront();
}

static void TrainerCard_DrawCardFront(void)
{
    Menu_EraseScreen();
    TrainerCard_ClearTrainerGraphics();
    TrainerCard_LoadFrontTilemap();
    TrainerCard_LoadTrainerTilemap();
    TrainerCard_DrawStars();
    TrainerCard_DisplayBadges();
    PrintAllOnCardFront();
}

static void TrainerCard_DrawCardBack(void)
{
    Menu_EraseScreen();
    TrainerCard_ClearTrainerGraphics();
    TrainerCard_LoadBackTilemap();
    PrintAllOnCardBack();
}

static void TrainerCard_ResetOffsetRegisters(void)
{
    REG_BG0VOFS = -4;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = -4;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = -4;
}

static void TrainerCard_CopyGraphics(void)
{
    TrainerCard_LoadPalettes();
    LoadPalette(gTrainerCardBackStatValues_Pal, BG_PLTT_ID(14), PLTT_SIZE_4BPP);
    // Preserve the Native 164-tile copy, including 4 tiles past the 160-tile gfx.
    DmaCopyLarge16(3, gHoennTrainerCard_Gfx, (void *)VRAM, (BADGE_TILE_START * TILE_SIZE_4BPP), 0x1000);
    DmaCopy16Defvars(3, sHoennTrainerCardBadges_Gfx, (void *)(VRAM + (BADGE_TILE_START * TILE_SIZE_4BPP)), sizeof(sHoennTrainerCardBadges_Gfx));
}

static void TrainerCard_LoadPalettes(void)
{
    LoadPalette(sHoennTrainerCardPals[sData->starCount], BG_PLTT_ID(0), 3 * PLTT_SIZE_4BPP);
    LoadPalette(sHoennTrainerCardBadges_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
    LoadPalette(sTrainerCardStar_Pal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);
    if (sData->trainerCard.gender != MALE)
        LoadPalette(sHoennTrainerCardFemaleBg_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
}

static void TrainerCard_LoadTrainerGraphics(void)
{
    LoadTrainerGfx_TrainerCard(sData->trainerCard.gender, BG_PLTT_ID(5), (void *)(VRAM + ((164 + 32) * TILE_SIZE_4BPP)));
}

static void TrainerCard_LoadFrontTilemap(void)
{
    const void *frontTilemaps[] = {gHoennTrainerCardFront_Tilemap, gHoennTrainerCardFrontLink_Tilemap};

    CpuFastCopy(frontTilemaps[sData->isLink], BG_SCREEN_ADDR(9), DISPLAY_TILE_HEIGHT * 32 * sizeof(u16));
}

// I don't really know where to put the data. It's in such a weird order.

const u8 gText_TrainerCardHofTimeSeparator[] = _(" : ");

static const u16 *const sHoennTrainerCardPals[] =
{
    gHoennTrainerCardGreen_Pal,  // Default (0 stars)
    gHoennTrainerCardBronze_Pal, // 1 star
    gHoennTrainerCardCopper_Pal, // 2 stars
    gHoennTrainerCardSilver_Pal, // 3 stars
    gHoennTrainerCardGold_Pal,   // 4 stars
};

static const u16 sHoennTrainerCardFemaleBg_Pal[] = INCGFX_U16("graphics/trainer_card/female_bg.pal", ".gbapal");
static const u16 sHoennTrainerCardBadges_Pal[]   = INCGFX_U16("graphics/trainer_card/badges.png", ".gbapal");
static const u16 sTrainerCardStar_Pal[]          = INCGFX_U16("graphics/trainer_card/star.pal", ".gbapal");
const u16 gTrainerCardBackStatValues_Pal[]       = INCGFX_U16("graphics/trainer_card/back_stat_values.pal", ".gbapal");
#define BADGE_TILES(offset) { BADGE_TILE_START + (offset), BADGE_TILE_START + (offset) + 1, \
                              BADGE_TILE_START + (offset) + 16, BADGE_TILE_START + (offset) + 17 }
const u16 gTrainerCardBadgesMap[NUM_BADGES][4] =
{
    BADGE_TILES(0),
    BADGE_TILES(2),
    BADGE_TILES(4),
    BADGE_TILES(6),
    BADGE_TILES(8),
    BADGE_TILES(10),
    BADGE_TILES(12),
    BADGE_TILES(14),
};
#undef BADGE_TILES

static void TrainerCard_LoadBackTilemap(void)
{
    CpuFastCopy(gHoennTrainerCardBack_Tilemap, BG_SCREEN_ADDR(9), DISPLAY_TILE_HEIGHT * 32 * sizeof(u16));
}

static void TrainerCard_LoadBackgroundTilemap(void)
{
    CpuFastCopy(gHoennTrainerCardBg_Tilemap, BG_SCREEN_ADDR(10), DISPLAY_TILE_HEIGHT * 32 * sizeof(u16));
}

static void TrainerCard_LoadTrainerTilemap(void)
{
    u16 tileId = 0xC4;
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(8);
    s16 i;
    s16 j;

    for (i = 5; i < 13; i++)
    {
        for (j = 19; j < 27; j++, tileId++)
            tilemap[i * 32 + j] = tileId | 0x5000;
    }
}

static void TrainerCard_DrawStars(void)
{
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(8);
    s16 i = 15;
    s16 starEndColumn = 15 + sData->starCount;

    while (i < starEndColumn)
    {
        tilemap[6 * 32 + i] = 0x408F;
        i++;
    }
    while (i < 0x13)
    {
        tilemap[6 * 32 + i] = 0;
        i++;
    }
}

static void TrainerCard_DisplayBadges(void)
{
    if (!sData->isLink)
    {
        u16 *tilemap = (u16 *)BG_SCREEN_ADDR(8);
        s16 i;
        s16 badgeColumn;

        for (i = 0, badgeColumn = 4; i < NUM_BADGES; i++, badgeColumn += 3)
        {
            if (sData->badgeCount[i] != 0)
            {
                tilemap[15 * 32 + badgeColumn + 0] = gTrainerCardBadgesMap[i][0] | 0x3000;
                tilemap[15 * 32 + badgeColumn + 1] = gTrainerCardBadgesMap[i][1] | 0x3000;
                tilemap[16 * 32 + badgeColumn + 0] = gTrainerCardBadgesMap[i][2] | 0x3000;
                tilemap[16 * 32 + badgeColumn + 1] = gTrainerCardBadgesMap[i][3] | 0x3000;
            }
        }
    }
}

static void TrainerCard_ClearTrainerGraphics(void)
{
    s16 i;
    u16 *tilemap;

    for (i = 0, tilemap = (u16 *)BG_SCREEN_ADDR(8); i < (int)(BG_SCREEN_SIZE / sizeof(u16)); i++, tilemap++)
        *tilemap = 0;
}

static void TrainerCard_ClearPokedexLabel(void)
{
    u16 *tilemap = (u16 *)BG_SCREEN_ADDR(9);
    u16 i;

    for (i = 3; i < 17; i++)
    {
        tilemap[10 * 32 + i] = 1;
        tilemap[11 * 32 + i] = 1;
    }
}

static void PrintAllOnCardFront(void)
{
    u8 *buffer;

    BasicInitMenuWindow(&gWindowTemplate_TrainerCard);

    buffer = gStringVar1;
    StringCopy(buffer, sData->trainerCard.playerName);
    ConvertInternationalString(buffer, sData->language);
    Menu_PrintText(buffer, LANG_VAL(7, 7, 7, 9, 7), 5);

    PrintIdOnCard();
    PrintMoneyOnCard();
    PrintPokedexOnCard();
    PrintProfilePhraseOnCard();
}

static void PrintAllOnCardBack(void)
{
    BasicInitMenuWindow(&gWindowTemplate_TrainerCard);
    PrintNameOnCardBack();
    TrainerCard_Back_PrintHallOfFameTime_Label();
    TrainerCard_Back_PrintLinkBattlesLabel();
    TrainerCard_Back_PrintBattleTower_Label();
    TrainerCard_Back_PrintLinkContests_Label();
    TrainerCard_Back_PrintLinkPokeblocks_Label();
    TrainerCard_Back_PrintPokemonTrades_Label();

    BasicInitMenuWindow(&gWindowTemplate_TrainerCard_Back_Values);
    PrintHofDebutTimeOnCard();
    PrintLinkBattleResultsOnCard();
    PrintBattleFacilityStringOnCard();
    PrintContestStringOnCard();
    PrintPokeblockStringOnCard();
    PrintTradesStringOnCard();
}

static void PrintIdOnCard(void)
{
    u8 buffer[8];

    ConvertIntToDecimalStringN(buffer, sData->trainerCard.trainerId, STR_CONV_MODE_LEADING_ZEROS, 5);
    Menu_PrintText(buffer, 20, 2);
}

static void PrintMoneyOnCard(void)
{
    PrintMoneyAmountRightAligned(sData->trainerCard.money, 16, 8);
}

static void PrintPokedexOnCard(void)
{
    u8 buffer[16];

    if (
#if DEBUG
     sDebugTrainerCardMode == FALSE &&
#endif
     !sData->hasPokedex)
    {
        TrainerCard_ClearPokedexLabel();
    }
    else
    {
        ConvertIntToDecimalStringN(buffer, sData->trainerCard.caughtMonsCount, STR_CONV_MODE_LEFT_ALIGN, 3);
        MenuPrint_RightAligned(buffer, 16, 10);
    }
}

static void TrainerCard_Front_GetPlayTimeString(u8 *playTimeString, s16 colon)
{
    u8 buffer[16];
    u16 playTimeHours;
    u16 playTimeMinutes;

    playTimeHours = gSaveBlock2.playTimeHours;
    playTimeMinutes = gSaveBlock2.playTimeMinutes;
    if (sData->isLink != FALSE)
    {
        playTimeHours = sData->trainerCard.playTimeHours;
        playTimeMinutes = sData->trainerCard.playTimeMinutes;
    }
    FormatPlayTime(buffer, playTimeHours, playTimeMinutes, colon);
    AlignStringInMenuWindow(playTimeString, buffer, 48, 1);
}

static void PrintProfilePhraseOnCard(void)
{
    u8 *writePtr;

    if (sData->isLink)
    {
        writePtr = gStringVar1;
        writePtr = StringCopy(writePtr, sData->easyChatProfile[0]);
        writePtr[0] = CHAR_SPACE;
        writePtr++;
        writePtr = StringCopy(writePtr, sData->easyChatProfile[1]);
        Menu_PrintText(gStringVar1, 2, 14);

        writePtr = gStringVar1;
        writePtr = StringCopy(writePtr, sData->easyChatProfile[2]);
        writePtr[0] = CHAR_SPACE;
        writePtr++;
        writePtr = StringCopy(writePtr, sData->easyChatProfile[3]);
        Menu_PrintText(gStringVar1, 2, 16);
    }
}

static void PrintNameOnCardBack(void)
{
    u8 *str;

    str = gStringVar1;
    StringCopy(str, sData->trainerCard.playerName);
    ConvertInternationalString(str, sData->language);

#if ENGLISH
    StringAppend(str, gText_PlayersTrainerCard);
#else
    LocalizedStringFormatName(str, gText_PlayersTrainerCard);
#endif

    MenuPrint_RightAligned(gStringVar1, 28, 2);
}

static void TrainerCard_Back_PrintHallOfFameTime_Label(void)
{
    if (sData->hasHofResult != FALSE)
        Menu_PrintText(gText_HallOfFameDebut, 3, 5);
}

static void PrintHofDebutTimeOnCard(void)
{
    u8 *writePtr;

    if (sData->hasHofResult)
    {
        writePtr = gStringVar1;
        writePtr = ConvertIntToDecimalStringN(writePtr, sData->trainerCard.hofDebutHours, STR_CONV_MODE_RIGHT_ALIGN, 3);
        writePtr = StringCopy(writePtr, gText_TrainerCardHofTimeSeparator);
        writePtr = ConvertIntToDecimalStringN(writePtr, sData->trainerCard.hofDebutMinutes, STR_CONV_MODE_LEADING_ZEROS, 2);
        writePtr = StringCopy(writePtr, gText_TrainerCardHofTimeSeparator);
        writePtr = ConvertIntToDecimalStringN(writePtr, sData->trainerCard.hofDebutSeconds, STR_CONV_MODE_LEADING_ZEROS, 2);
        MenuPrint_RightAligned(gStringVar1, 28, 5);
    }
}

static void TrainerCard_Back_PrintLinkBattlesLabel(void)
{
    if (sData->hasLinkResults != FALSE)
        Menu_PrintText(gText_LinkCableBattles, 3, 7);
}

static void PrintLinkBattleResultsOnCard(void)
{
    u8 buffer[16];

    if (sData->hasLinkResults)
    {
        ConvertIntToDecimalStringSimple(buffer, sData->trainerCard.linkBattleWins);
        MenuPrint_RightAligned(buffer, LANG_VAL(22, 20, 20, 22, 22), 7);

        ConvertIntToDecimalStringSimple(buffer, sData->trainerCard.linkBattleLosses);
        MenuPrint_RightAligned(buffer, 28, 7);
    }
}

static void TrainerCard_Back_PrintBattleTower_Label(void)
{
    if (sData->hasBattleTowerWins != FALSE)
        Menu_PrintText(gText_BattleTower, 3, 15);
}

static void PrintBattleFacilityStringOnCard(void)
{
    u8 buffer[16];

    if (sData->hasBattleTowerWins)
    {
        AlignInt2InMenuWindow(buffer, sData->trainerCard.battleTowerWins, 24, 1);
        Menu_PrintTextPixelCoords(buffer, LANG_VAL(112, 112, 112, 104, 112), 120, 0);

        AlignInt2InMenuWindow(buffer, sData->trainerCard.battleTowerStraightWins, 24, 1);
        Menu_PrintTextPixelCoords(buffer, LANG_VAL(149, 157, 149, 144, 149), 120, 0);
    }
}

static void TrainerCard_Back_PrintLinkContests_Label(void)
{
    if (sData->showContestRecord != FALSE)
        Menu_PrintText(gText_WonContestsWFriends, 3, 13);
}

static void PrintContestStringOnCard(void)
{
    u8 buffer[8];

    if (sData->showContestRecord != FALSE)
    {
        ConvertIntToDecimalStringN(buffer, sData->trainerCard.contestsWithFriends, STR_CONV_MODE_RIGHT_ALIGN, 3);
        MenuPrint_RightAligned(buffer, 28, 13);
    }
}

static void TrainerCard_Back_PrintLinkPokeblocks_Label(void)
{
    if (sData->showMixingRecord != FALSE)
        Menu_PrintText(gText_PokeblocksWithFriends, 3, 11);
}

static void PrintPokeblockStringOnCard(void)
{
    u8 buffer[8];

    if (sData->showMixingRecord != FALSE)
    {
        ConvertIntToDecimalStringN(buffer, sData->trainerCard.pokeblocksWithFriends, STR_CONV_MODE_RIGHT_ALIGN, 5);
        MenuPrint_RightAligned(buffer, 28, 11);
    }
}

static void TrainerCard_Back_PrintPokemonTrades_Label(void)
{
    if (sData->hasTrades != FALSE)
        Menu_PrintText(gText_PokemonTrades, 3, 9);
}

static void PrintTradesStringOnCard(void)
{
    u8 buffer[8];

    if (sData->hasTrades)
    {
        ConvertIntToDecimalStringN(buffer, sData->trainerCard.pokemonTrades, STR_CONV_MODE_RIGHT_ALIGN, 5);
        MenuPrint_RightAligned(buffer, 28, 9);
    }
}

void TrainerCard_PrintPlayerGender(u16 left, u16 top)
{
    const u8 *text = gText_TrainerCardBoy;

    if (gSaveBlock2.playerGender == FEMALE)
        text = gText_TrainerCardGirl;
    Menu_PrintText(text, left, top);
}
