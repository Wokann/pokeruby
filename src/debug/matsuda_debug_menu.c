#include "global.h"
#include "constants/characters.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "matsuda_debug_menu.h"
#include "battle.h"
#include "contest.h"
#include "contest_link.h"
#include "contest_util.h"
#include "data.h"
#include "debug.h"
#include "ewram.h"
#include "link.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "text.h"

static bool8 MatsudaDebugMenu_ProcessInput(void);
static void Task_StartShowContestResults(u8 taskId);
static void Task_StartCommunication(u8 taskId);
static void Task_StartCommunicateRngRS(u8 taskId);
static void Task_StartCommunicateLeaderIdsRS(u8 taskId);
static void Task_LinkContest_SetUpContestRS(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_CommunicateTurnOrder(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_Finish(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_CheckCancel(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_OpenLink(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_WaitForPlayers(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_AdvanceMasterState(u8 taskId);
static void Task_MatsudaDebugMenu_LinkTest_WaitForRemotePlayers(u8 taskId);
static void OpenMatsudaDebugContestEditor(void);
static void PrintMatsudaDebugContestCategory(u8 category);
static void PrintMatsudaDebugContestantRound1Points(u8 contestantId, u8 category);
static void StartMatsudaDebugContest(struct Sprite *sprite, s8 delta);

// unused
const u8 gText_MatsudaDebugUnusedTest[] = DTR("テストです", "Test");
const u8 gMatsudaDebugMenu_ActionContestText[] = _("Contest");
const u8 gMatsudaDebugMenu_ActionContestResultsText[] = _("Contest results");
// unused
const u8 gMatsudaDebugMenu_ActionChangeParameterText[] = DTR("パラメータへんこう", "Change parameter");
// unused
const u8 gMatsudaDebugMenu_ActionChangeMoveText[] = DTR("わざ へんこう", "Change move"); // "Change move"
const u8 gMatsudaDebugMenu_ActionContestCommText[] = _("Contest (comm.)");
const u8 gMatsudaDebugMenu_ActionCommTestText[] = _("Init comm. data");
const u8 gMatsudaDebugMenu_ActionSetHighScoreText[] = _("Set highest score");
const u8 gMatsudaDebugMenu_ActionResetHighScoreText[] = _("Reset highest score");
const u8 gMatsudaDebugMenu_ActionSetAllArtMuseumText[] = _("Set all art museum items");

const struct MenuAction gMatsudaDebugMenuActions[] =
{
    {gMatsudaDebugMenu_ActionContestText, {.u8_void = MatsudaDebugMenu_Contest}},
    {gMatsudaDebugMenu_ActionContestResultsText, {.u8_void = MatsudaDebugMenu_ContestResults}},
    {gMatsudaDebugMenu_ActionContestCommText, {.u8_void = MatsudaDebugMenu_ContestComm}},
    {gMatsudaDebugMenu_ActionCommTestText, {.u8_void = MatsudaDebugMenu_CommTest}},
    {gMatsudaDebugMenu_ActionSetHighScoreText, {.u8_void = MatsudaDebugMenu_SetHighScore}},
    {gMatsudaDebugMenu_ActionResetHighScoreText, {.u8_void = MatsudaDebugMenu_ResetHighScore}},
    {gMatsudaDebugMenu_ActionSetAllArtMuseumText, {.u8_void = MatsudaDebugMenu_SetArtMuseumItems}},
};

bool8 InitMatsudaDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 17, 18);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gMatsudaDebugMenuActions), gMatsudaDebugMenuActions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMatsudaDebugMenuActions), 0, 16);
    gMenuCallback = MatsudaDebugMenu_ProcessInput;
    return FALSE;
}

static bool8 MatsudaDebugMenu_ProcessInput(void)
{
    s8 choice = Menu_ProcessInput();

    switch (choice)
    {
    case MENU_NOTHING_CHOSEN:
        return FALSE;
    default:
        gMenuCallback = gMatsudaDebugMenuActions[choice].func.u8_void;
        return FALSE;
    case MENU_B_PRESSED:
        CloseMenu();
        return TRUE;
    }
}

bool8 MatsudaDebugMenu_ContestResults(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB(0, 0, 0));
    CreateTask(Task_StartShowContestResults, 0xFF);
    return TRUE;
}

static void Task_StartShowContestResults(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);

        if (!(gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK))
            CalculateFinalScores();

        CB2_StartShowContestResults();
    }
}

bool8 MatsudaDebugMenu_Contest(void)
{
    gLinkContestFlags = 0;
    OpenMatsudaDebugContestEditor();
    return FALSE;
}

bool8 MatsudaDebugMenu_ContestComm(void)
{
    OpenMatsudaDebugContestEditor();
    return FALSE;
}

#define tMatsudaLinkTimer         data[0]
#define tMatsudaLinkPartnerTaskId data[10]

bool8 MatsudaDebugMenu_CommTest(void)
{
    u8 linkTaskId;
    u8 cancelTaskId;

    linkTaskId = CreateTask(Task_MatsudaDebugMenu_LinkTest_OpenLink, 0);
    SetTaskFuncWithFollowupFunc(linkTaskId, Task_MatsudaDebugMenu_LinkTest_OpenLink, Task_StartCommunication);
    cancelTaskId = CreateTask(Task_MatsudaDebugMenu_LinkTest_CheckCancel, 1);
    gTasks[cancelTaskId].tMatsudaLinkPartnerTaskId = linkTaskId;
    gTasks[linkTaskId].tMatsudaLinkPartnerTaskId = cancelTaskId;
    return TRUE;
}

static void Task_StartCommunication(u8 taskId)
{
    CreateContestMonFromParty(0);
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateMonsRS, Task_StartCommunicateRngRS);
}

static void Task_StartCommunicateRngRS(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateRngRS, Task_StartCommunicateLeaderIdsRS);
}

static void Task_StartCommunicateLeaderIdsRS(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateLeaderIdsRS, Task_LinkContest_SetUpContestRS);
}

static void Task_LinkContest_WaitDisconnect(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers == FALSE)
    {
        DestroyTask(gTasks[taskId].tMatsudaLinkPartnerTaskId);
        DestroyTask(taskId);
        CloseMenu();
    }
}

static void Task_LinkContest_Disconnect(u8 taskId)
{
    SetCloseLinkCallback();
    gTasks[taskId].func = Task_LinkContest_WaitDisconnect;
}

static void Task_LinkContest_SetUpContestRS(u8 taskId)
{
   int i;
   u8 leaderIds[CONTESTANT_COUNT];

   for (i = 0; i < CONTESTANT_COUNT; i++)
       leaderIds[i] = gTasks[taskId].data[5 + i];

   gContestLinkLeaderIndex = LinkContest_GetLeaderIndex(leaderIds);
   CalculateRound1Points((u8)gSpecialVar_ContestCategory);
   SortContestants(0);
   SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateRound1Points, Task_MatsudaDebugMenu_LinkTest_CommunicateTurnOrder);
}

static void Task_MatsudaDebugMenu_LinkTest_CommunicateTurnOrder(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateTurnOrder, Task_MatsudaDebugMenu_LinkTest_Finish);
}

static void Task_MatsudaDebugMenu_LinkTest_Finish(u8 taskId)
{
    DestroyTask(gTasks[taskId].tMatsudaLinkPartnerTaskId);
    DestroyTask(taskId);
    CloseMenu();
}

static void Task_MatsudaDebugMenu_LinkTest_CheckCancel(u8 taskId)
{
    if (gMain.newKeys == B_BUTTON)
        gTasks[(u8)gTasks[taskId].tMatsudaLinkPartnerTaskId].func = Task_LinkContest_Disconnect;
}

static void Task_MatsudaDebugMenu_LinkTest_OpenLink(u8 taskId)
{
    u8 i;

    OpenLink();

    for (i = 0; i < MAX_LINK_PLAYERS; i++)
        gBlockRecvBuffer[i][0] = 255;

    gTasks[taskId].tMatsudaLinkTimer = 0;
    gTasks[taskId].func = Task_MatsudaDebugMenu_LinkTest_WaitForPlayers;
}

static void Task_MatsudaDebugMenu_LinkTest_WaitForPlayers(u8 taskId)
{
    TaskFunc nextTaskFunc;

    if (gTasks[taskId].tMatsudaLinkTimer < 10)
        gTasks[taskId].tMatsudaLinkTimer++;
    else
    {
        if (GetLinkPlayerCount_2() > MAX_LINK_PLAYERS - 1)
        {
            gTasks[taskId].tMatsudaLinkTimer = 0;

            if (IsLinkMaster())
            {
                nextTaskFunc = Task_MatsudaDebugMenu_LinkTest_AdvanceMasterState;
                gTasks[taskId].func = (TaskFunc)nextTaskFunc;
            }
            else
            {
                nextTaskFunc = Task_MatsudaDebugMenu_LinkTest_WaitForRemotePlayers;
                gTasks[taskId].func = (TaskFunc)nextTaskFunc;
            }
        }
    }
}

static void Task_MatsudaDebugMenu_LinkTest_AdvanceMasterState(u8 taskId)
{
    gTasks[taskId].tMatsudaLinkTimer = gTasks[taskId].tMatsudaLinkTimer + 1;
    if ((gTasks[taskId].tMatsudaLinkTimer) == 101)
    {
        CheckShouldAdvanceLinkState();
        gTasks[taskId].tMatsudaLinkTimer = 0;
        gTasks[taskId].func = Task_MatsudaDebugMenu_LinkTest_WaitForRemotePlayers;
    }
}

static void Task_MatsudaDebugMenu_LinkTest_WaitForRemotePlayers(u8 taskId)
{
    if (gReceivedRemoteLinkPlayers)
    {
        gContestPlayerMonIndex = GetMultiplayerId();
        if (GetLinkPlayerCount() == MAX_LINK_PLAYERS)
        {
            gLinkContestFlags = LINK_CONTEST_FLAG_IS_LINK;
            SwitchTaskToFollowupFunc(taskId);
        }
    }
}

#undef tMatsudaLinkTimer
#undef tMatsudaLinkPartnerTaskId

static void InitMatsudaDebugContestEditorDisplay(void)
{
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP;
    REG_DISPCNT |= DISPCNT_OBJ_ON | DISPCNT_BG0_ON;
    Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
    Text_InitWindowWithTemplate(&gMenuWindow, &gDefaultMenuWindowTemplate);
    REG_MOSAIC = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;
}

static void InitMatsudaDebugContestEditorTextGraphics(void)
{
    u8 highlightedBlankText[] = _("{HIGHLIGHT WHITE2} ");
    DmaFillLarge32(3, 0, (void *)VRAM, VRAM_SIZE, 0x1000);
    RenderTextHandleBold((void *)VRAM, highlightedBlankText);
    LoadFontDefaultPalette(&gDefaultMenuWindowTemplate);
}

const u8 gMatsudaDebugContestCursor_Gfx[] = INCGFX_U8("graphics/contest/matsuda_debug_cursor.png", ".4bpp");
const u16 gMatsudaDebugContestCursor_Pal[] = INCGFX_U16("graphics/contest/matsuda_debug_cursor.png", ".gbapal");

const u8 gMatsudaDebugContestantNameCoords[CONTESTANT_COUNT][2] =
{
    {2,  0},
    {17, 0},
    {2,  2},
    {17, 2},
};

// Display order in the contest editor, including Sheen.
enum
{
    DEBUG_CONDITION_COOL,
    DEBUG_CONDITION_CUTE,
    DEBUG_CONDITION_BEAUTY,
    DEBUG_CONDITION_SMART,
    DEBUG_CONDITION_TOUGH,
    DEBUG_CONDITION_SHEEN,
};

const u8 gMatsudaDebugMenuContestTopLeft[][2] =
{
    [DEBUG_CONDITION_COOL]   = {0, 6},
    [DEBUG_CONDITION_CUTE]   = {15, 6},
    [DEBUG_CONDITION_BEAUTY] = {0, 8},
    [DEBUG_CONDITION_SMART]  = {15, 8},
    [DEBUG_CONDITION_TOUGH]  = {0, 10},
    [DEBUG_CONDITION_SHEEN]  = {15, 10},
};

const u8 gMatsudaDebugContestConditionValueCoords[][2] =
{
    [DEBUG_CONDITION_COOL]   = {7, 6},
    [DEBUG_CONDITION_CUTE]   = {22, 6},
    [DEBUG_CONDITION_BEAUTY] = {7, 8},
    [DEBUG_CONDITION_SMART]  = {22, 8},
    [DEBUG_CONDITION_TOUGH]  = {7, 10},
    [DEBUG_CONDITION_SHEEN]  = {22, 10},
};

const u8 gMatsudaDebugContestMoveCoords[MAX_MON_MOVES][2] =
    {
        {2,  14},
        {17, 14},
        {2,  16},
        {17, 16},
    };

const u8 gMatsudaDebugContestCursorXCoords[] = {0x08, 0x80, 0x08, 0x80, 0x10, 0x10, 0x30, 0xA8, 0x30, 0xA8, 0x30, 0xA8, 0x08, 0x80, 0x08, 0x80, 0x10, 0x88};
const u8 gMatsudaDebugContestCursorYCoords[] = {0x08, 0x18, 0x28, 0x38, 0x48, 0x58, 0x78, 0x88, 0x98};

#define TAG_CONTEST_CURSOR 1200

const struct SpriteSheet gMatsudaDebugContestCursorSpriteSheet[] = {gMatsudaDebugContestCursor_Gfx, TILE_SIZE_4BPP, TAG_CONTEST_CURSOR};
const struct SpritePalette gMatsudaDebugContestCursorSpritePalette[] = {gMatsudaDebugContestCursor_Pal, TAG_CONTEST_CURSOR};

const struct OamData gMatsudaDebugContestCursorOamData =
    {
        .y = 0,
        .affineMode = ST_OAM_AFFINE_OFF,
        .objMode = ST_OAM_OBJ_NORMAL,
        .mosaic = FALSE,
        .bpp = ST_OAM_4BPP,
        .shape = SPRITE_SHAPE(8x8),
        .x = 0,
        .matrixNum = 0,
        .size = SPRITE_SIZE(8x8),
        .tileNum = 0,
        .priority = 0,
        .paletteNum = 0,
        .affineParam = 0,
    };

const struct SpriteTemplate gMatsudaDebugContestCursorSpriteTemplate =
    {
        .tileTag = TAG_CONTEST_CURSOR,
        .paletteTag = TAG_CONTEST_CURSOR,
        .oam = &gMatsudaDebugContestCursorOamData,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_MatsudaDebugContestCursor,
    };

static void (* const sMatsudaDebugContestCursorActions[][2])(struct Sprite *, s8) =
    {
        {SelectMatsudaDebugContestant0, SelectMatsudaDebugContestant1},
        {SelectMatsudaDebugContestant2, SelectMatsudaDebugContestant3},
        {AdjustMatsudaDebugContestRank, AdjustMatsudaDebugContestRank},
        {AdjustMatsudaDebugContestantCool, AdjustMatsudaDebugContestantCute},
        {AdjustMatsudaDebugContestantBeauty, AdjustMatsudaDebugContestantSmart},
        {AdjustMatsudaDebugContestantTough, AdjustMatsudaDebugContestantSheen},
        {AdjustMatsudaDebugContestantMove1, AdjustMatsudaDebugContestantMove2},
        {AdjustMatsudaDebugContestantMove3, AdjustMatsudaDebugContestantMove4},
        {AdjustMatsudaDebugContestCategory, ReturnToFieldWithMatsudaDebugContestScores},
    };

static const u8 sMatsudaDebugSelectedContestantNamePrefix[] = _("{COLOR CYAN}{HIGHLIGHT RED}");
static const u8 sText_MatsudaDebugStart[] = DTR("かいし", "START");
static const u8 sText_MatsudaDebugBack[] = DTR("もどる", "BACK");

#ifndef ENGLISH
static const u8 sMatsudaDebugContestRound1PointsLabel[] = _("{COLOR MAGENTA}BP,");
#else
static const u8 sMatsudaDebugContestRound1PointsLabel[] = _("{COLOR MAGENTA}BP.");
#endif

static const u8 sText_MatsudaDebugCool[] = DTR("かっこよさ", "COOL");
static const u8 sText_MatsudaDebugCute[] = DTR("かわいさ", "CUTE");
static const u8 sText_MatsudaDebugBeauty[] = DTR("うつくしさ", "BEAUTY");
static const u8 sText_MatsudaDebugSmart[] = DTR("かしこさ", "SMART");
static const u8 sText_MatsudaDebugTough[] = DTR("たくましさ", "TOUGH");
static const u8 sText_MatsudaDebugSheen[] = DTR("けづや", "SHEEN");

static const u8 *const sMatsudaDebugContestConditionLabels[] =
{
    [DEBUG_CONDITION_COOL]   = sText_MatsudaDebugCool,
    [DEBUG_CONDITION_CUTE]   = sText_MatsudaDebugCute,
    [DEBUG_CONDITION_BEAUTY] = sText_MatsudaDebugBeauty,
    [DEBUG_CONDITION_SMART]  = sText_MatsudaDebugSmart,
    [DEBUG_CONDITION_TOUGH]  = sText_MatsudaDebugTough,
    [DEBUG_CONDITION_SHEEN]  = sText_MatsudaDebugSheen,
};

static const u8 sText_MatsudaDebugCoolContest[] = DTR("かっこよさコンテスト", "COOL CONTEST");
static const u8 sText_MatsudaDebugBeautyContest[] = DTR("うつくしさコンテスト", "BEAUTY CONTEST");
static const u8 sText_MatsudaDebugCuteContest[] = DTR("かわいさコンテスト　", "CUTE CONTEST");
static const u8 sText_MatsudaDebugSmartContest[] = DTR("かしこさコンテスト　", "SMART CONTEST");
static const u8 sText_MatsudaDebugToughContest[] = DTR("たくましさコンテスト", "TOUGH CONTEST");

static const u8 *const sMatsudaDebugContestCategoryTitles[] =
{
    [CONTEST_CATEGORY_COOL]   = sText_MatsudaDebugCoolContest,
    [CONTEST_CATEGORY_BEAUTY] = sText_MatsudaDebugBeautyContest,
    [CONTEST_CATEGORY_CUTE]   = sText_MatsudaDebugCuteContest,
    [CONTEST_CATEGORY_SMART]  = sText_MatsudaDebugSmartContest,
    [CONTEST_CATEGORY_TOUGH]  = sText_MatsudaDebugToughContest,
};

static const u8 sText_MatsudaDebugFallarbor[] = DTR("ハジツゲ/ノーマル", "FALLARBOR/NORMAL"); // Fallarbor / Normal
static const u8 sText_MatsudaDebugVerdanturf[] = DTR("シダケ/スーパー　", "VERDANTURF/SUPER"); // Verdanturf / Super
static const u8 sText_MatsudaDebugSlateport[] = DTR("カイナ/ハイパー　", "SLATEPORT/HYPER"); // Slateport / Hyper
static const u8 sText_MatsudaDebugLilycove[] = DTR("ミナモ/マスター　", "LILYCOVE/MASTER"); // Lilycove / Master

static const u8 *const sMatsudaDebugContestRankLabels[] =
{
    [CONTEST_RANK_NORMAL] = sText_MatsudaDebugFallarbor,
    [CONTEST_RANK_SUPER]  = sText_MatsudaDebugVerdanturf,
    [CONTEST_RANK_HYPER]  = sText_MatsudaDebugSlateport,
    [CONTEST_RANK_MASTER] = sText_MatsudaDebugLilycove,
};

static const struct OamData sMatsudaDebugTextSpriteOamData =
    {
        .y = 0,
        .affineMode = ST_OAM_AFFINE_OFF,
        .objMode = ST_OAM_OBJ_NORMAL,
        .mosaic = FALSE,
        .bpp = ST_OAM_4BPP,
        .shape = SPRITE_SHAPE(32x8),
        .x = 0,
        .matrixNum = 0,
        .size = SPRITE_SIZE(32x8),
        .tileNum = TOTAL_OBJ_TILE_COUNT - 1,
        .priority = 0,
        .paletteNum = 15,
        .affineParam = 0,
    };

static void CB2_MatsudaDebugContestEditor(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
    if (gMain.newKeys == SELECT_BUTTON)
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
}

static void VBlankCB_MatsudaDebugContestEditor(void)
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

#define sMatsudaContestCursorColumn       data[0]
#define sMatsudaContestCursorRow          data[1]
#define sMatsudaContestCursorContestantId data[2]
#define sMatsudaContestCursorCategory     data[3]

static void OpenMatsudaDebugContestEditor(void)
{
    u8 i;
    u8 zero;
    u8 spriteId;

    gPaletteFade.bufferTransferDisabled = TRUE;
    SetVBlankCallback(NULL);
    InitMatsudaDebugContestEditorDisplay();
    ScanlineEffect_Clear();
    ResetPaletteFade();
    ResetSpriteData();
    ResetTasks();
    FreeAllSpritePalettes();
    InitMatsudaDebugContestEditorTextGraphics();
    SetVBlankCallback(VBlankCB_MatsudaDebugContestEditor);
    SetMainCallback2(CB2_MatsudaDebugContestEditor);
    gPaletteFade.bufferTransferDisabled = FALSE;
    gContestMonPartyIndex = 0;

    if (!(gContestMons[0].nickname[0]))
        SetContestants(CONTEST_CATEGORY_COOL, CONTEST_RANK_NORMAL);

    CreateContestMonFromParty(gContestMonPartyIndex);

    for (i = 0; i < (s32)ARRAY_COUNT(sMatsudaDebugContestConditionLabels); i++)
    {
        Text_InitWindowAndPrintText(&gMenuWindow, sMatsudaDebugContestConditionLabels[i],
            (0xA * i + 0x2A), gMatsudaDebugMenuContestTopLeft[i][0],
            gMatsudaDebugMenuContestTopLeft[i][1]);
    }

    gSpecialVar_ContestCategory = gSpecialVar_ContestRank = 0;
    // Replacing all four uses of zero with literal 0 changes the code generated by agbcc.
    zero = 0; // it's possible this was some assignment that matsuda used to quickly edit and test things without changing whats passed to the later functions.
    PrintMatsudaDebugContestCategory(zero);
    PrintMatsudaDebugContestRank(gSpecialVar_ContestRank);
    Text_InitWindowAndPrintText(&gMenuWindow, sText_MatsudaDebugBack, 0xD6, 0x12, 0x12);
    Text_InitWindowAndPrintText(&gMenuWindow, sMatsudaDebugContestRound1PointsLabel, 0xDC, zero, 0xC);
    LoadSpriteSheet(gMatsudaDebugContestCursorSpriteSheet);
    LoadSpritePalette(gMatsudaDebugContestCursorSpritePalette);
    PrintMatsudaDebugContestantNames(CONTESTANT_COUNT - 1);
    PrintMatsudaDebugContestantData(CONTESTANT_COUNT - 1);
    PrintMatsudaDebugContestantRound1Points(CONTESTANT_COUNT - 1, zero);
    spriteId = CreateSprite(&gMatsudaDebugContestCursorSpriteTemplate, gMatsudaDebugContestCursorXCoords[3], gMatsudaDebugContestCursorYCoords[1], 5);
    gSprites[spriteId].sMatsudaContestCursorColumn = 1;
    gSprites[spriteId].sMatsudaContestCursorRow = 1;
    gSprites[spriteId].sMatsudaContestCursorContestantId = CONTESTANT_COUNT - 1;
    gSprites[spriteId].sMatsudaContestCursorCategory = zero;
}

// Highlight the selected contestant's trainer name.
void PrintMatsudaDebugContestantNames(u8 selectedContestantId)
{
    u8 i;

    Text_FillWindowRectDefPalette(&gMenuWindow, 0, 0, 0, 0x1E, 3);
    StringCopy(gSharedMem, sMatsudaDebugSelectedContestantNamePrefix);
    StringAppend(gSharedMem, gContestMons[selectedContestantId].trainerName);

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (selectedContestantId == i)
            Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 10 * i + 2, gMatsudaDebugContestantNameCoords[i][0], gMatsudaDebugContestantNameCoords[i][1]);
        else
            Text_InitWindowAndPrintText(&gMenuWindow, gContestMons[i].trainerName, 10 * i + 2, gMatsudaDebugContestantNameCoords[i][0], gMatsudaDebugContestantNameCoords[i][1]);
    }
}

static void PrintMatsudaDebugContestantCool(u8 contestantId)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[contestantId].cool, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x66, gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_COOL][0], gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_COOL][1]);
}

static void PrintMatsudaDebugContestantCute(u8 contestantId)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[contestantId].cute, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x6C, gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_CUTE][0], gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_CUTE][1]);
}

static void PrintMatsudaDebugContestantBeauty(u8 contestantId)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[contestantId].beauty, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x72, gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_BEAUTY][0], gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_BEAUTY][1]);
}

static void PrintMatsudaDebugContestantSmart(u8 contestantId)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[contestantId].smart, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x78, gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_SMART][0], gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_SMART][1]);
}

static void PrintMatsudaDebugContestantTough(u8 contestantId)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[contestantId].tough, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x7E, gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_TOUGH][0], gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_TOUGH][1]);
}

static void PrintMatsudaDebugContestantSheen(u8 contestantId)
{
    ConvertIntToDecimalStringN(gSharedMem, gContestMons[contestantId].sheen, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0x84, gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_SHEEN][0], gMatsudaDebugContestConditionValueCoords[DEBUG_CONDITION_SHEEN][1]);
}

static void PrintMatsudaDebugContestantMove(u8 contestantId, u8 moveSlot)
{
    Text_FillWindowRectDefPalette(&gMenuWindow, 0, gMatsudaDebugContestMoveCoords[moveSlot][0], gMatsudaDebugContestMoveCoords[moveSlot][1], gMatsudaDebugContestMoveCoords[moveSlot][0] + 7, gMatsudaDebugContestMoveCoords[moveSlot][1] + 1);
    Text_InitWindowAndPrintText(&gMenuWindow, gMoveNames[gContestMons[contestantId].moves[moveSlot]], 0x8A + moveSlot * 14, gMatsudaDebugContestMoveCoords[moveSlot][0], gMatsudaDebugContestMoveCoords[moveSlot][1]);
    ConvertIntToDecimalStringN(gStringVar1, gContestMons[contestantId].moves[moveSlot], STR_CONV_MODE_LEADING_ZEROS, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gStringVar1, 0xFA + moveSlot * 6, gMatsudaDebugContestMoveCoords[moveSlot][0] + 7, gMatsudaDebugContestMoveCoords[moveSlot][1]);
}

static void PrintMatsudaDebugContestCategory(u8 category)
{
    Text_InitWindowAndPrintText(&gMenuWindow, sMatsudaDebugContestCategoryTitles[category], 0xC2, 3, 0x12);
}

void PrintMatsudaDebugContestRank(u8 rank)
{
    Text_InitWindowAndPrintText(&gMenuWindow, sMatsudaDebugContestRankLabels[rank], 0xE8, 3, 4);
}

static void PrintMatsudaDebugContestantRound1Points(u8 contestantId, u8 category)
{
    u16 points = CalculateContestantRound1Points(contestantId, category);

    ConvertIntToDecimalStringN(gSharedMem, points, STR_CONV_MODE_RIGHT_ALIGN, 3);
    Text_InitWindowAndPrintText(&gMenuWindow, gSharedMem, 0xE2, 3, 0xC);
}

void PrintMatsudaDebugContestantData(u8 contestantId)
{
    u8 i;

    PrintMatsudaDebugContestantCool(contestantId);
    PrintMatsudaDebugContestantCute(contestantId);
    PrintMatsudaDebugContestantBeauty(contestantId);
    PrintMatsudaDebugContestantSmart(contestantId);
    PrintMatsudaDebugContestantTough(contestantId);
    PrintMatsudaDebugContestantSheen(contestantId);

    for (i = 0; i < MAX_MON_MOVES; i++)
        PrintMatsudaDebugContestantMove(contestantId, i);
}

void SetDebugMonForContest(void)
{
    SetMonData(&gPlayerParty[0], MON_DATA_COOL, &gContestMons[gContestPlayerMonIndex].cool);
    SetMonData(&gPlayerParty[0], MON_DATA_CUTE, &gContestMons[gContestPlayerMonIndex].cute);
    SetMonData(&gPlayerParty[0], MON_DATA_BEAUTY, &gContestMons[gContestPlayerMonIndex].beauty);
    SetMonData(&gPlayerParty[0], MON_DATA_SMART, &gContestMons[gContestPlayerMonIndex].smart);
    SetMonData(&gPlayerParty[0], MON_DATA_TOUGH, &gContestMons[gContestPlayerMonIndex].tough);
    SetMonData(&gPlayerParty[0], MON_DATA_SHEEN, &gContestMons[gContestPlayerMonIndex].sheen);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE1, &gContestMons[gContestPlayerMonIndex].moves[0]);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE2, &gContestMons[gContestPlayerMonIndex].moves[1]);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE3, &gContestMons[gContestPlayerMonIndex].moves[2]);
    SetMonData(&gPlayerParty[0], MON_DATA_MOVE4, &gContestMons[gContestPlayerMonIndex].moves[3]);
}

void SpriteCB_MatsudaDebugContestCursor(struct Sprite *sprite)
{
    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_RIGHT:
    case DPAD_LEFT:
        sprite->sMatsudaContestCursorColumn ^= 1;
        break;
    case DPAD_UP:
        if (sprite->sMatsudaContestCursorRow == 0)
            sprite->sMatsudaContestCursorRow = (s32)ARRAY_COUNT(sMatsudaDebugContestCursorActions) - 1;
        else
            sprite->sMatsudaContestCursorRow--;
        break;
    case DPAD_DOWN:
        if (sprite->sMatsudaContestCursorRow == (s32)ARRAY_COUNT(sMatsudaDebugContestCursorActions) - 1)
            sprite->sMatsudaContestCursorRow = 0;
        else
            sprite->sMatsudaContestCursorRow++;
        break;
    case A_BUTTON:
        sMatsudaDebugContestCursorActions[sprite->sMatsudaContestCursorRow][sprite->sMatsudaContestCursorColumn](sprite, 1);
        PrintMatsudaDebugContestantRound1Points(sprite->sMatsudaContestCursorContestantId, sprite->sMatsudaContestCursorCategory);
        break;
    case B_BUTTON:
        sMatsudaDebugContestCursorActions[sprite->sMatsudaContestCursorRow][sprite->sMatsudaContestCursorColumn](sprite, -1);
        PrintMatsudaDebugContestantRound1Points(sprite->sMatsudaContestCursorContestantId, sprite->sMatsudaContestCursorCategory);
        break;
    case R_BUTTON:
        sMatsudaDebugContestCursorActions[sprite->sMatsudaContestCursorRow][sprite->sMatsudaContestCursorColumn](sprite, 10);
        PrintMatsudaDebugContestantRound1Points(sprite->sMatsudaContestCursorContestantId, sprite->sMatsudaContestCursorCategory);
        break;
    case L_BUTTON:
        sMatsudaDebugContestCursorActions[sprite->sMatsudaContestCursorRow][sprite->sMatsudaContestCursorColumn](sprite, -10);
        PrintMatsudaDebugContestantRound1Points(sprite->sMatsudaContestCursorContestantId, sprite->sMatsudaContestCursorCategory);
        break;
    case START_BUTTON:
        StartMatsudaDebugContest(sprite, 1);
        break;
    }
    sprite->x = gMatsudaDebugContestCursorXCoords[sprite->sMatsudaContestCursorColumn + sprite->sMatsudaContestCursorRow * 2];
    sprite->y = gMatsudaDebugContestCursorYCoords[sprite->sMatsudaContestCursorRow];
}

static void SelectMatsudaDebugContestant(struct Sprite *sprite, s8 delta, u8 contestantId)
{
    if (delta == 1)
    {
        sprite->sMatsudaContestCursorContestantId = contestantId;
        PrintMatsudaDebugContestantNames(contestantId);
        PrintMatsudaDebugContestantData(sprite->sMatsudaContestCursorContestantId);
    }
}

void SelectMatsudaDebugContestant0(struct Sprite *sprite, s8 delta)
{
    SelectMatsudaDebugContestant(sprite, delta, 0);
}

void SelectMatsudaDebugContestant1(struct Sprite *sprite, s8 delta)
{
    SelectMatsudaDebugContestant(sprite, delta, 1);
}

void SelectMatsudaDebugContestant2(struct Sprite *sprite, s8 delta)
{
    SelectMatsudaDebugContestant(sprite, delta, 2);
}

void SelectMatsudaDebugContestant3(struct Sprite *sprite, s8 delta)
{
    SelectMatsudaDebugContestant(sprite, delta, 3);
}

static u8 AdjustMatsudaDebugContestCondition(u32 unusedContestantId, u8 condition, s8 delta) // first param is unused.
{
    s16 adjustedCondition = condition + delta;

    if (adjustedCondition > MAX_CONDITION)
        adjustedCondition = MAX_CONDITION;
    else if (adjustedCondition < 0)
        adjustedCondition = 0;

    return adjustedCondition;
}

void AdjustMatsudaDebugContestantCool(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].cool = AdjustMatsudaDebugContestCondition(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].cool, delta);
    PrintMatsudaDebugContestantCool(sprite->sMatsudaContestCursorContestantId);
}

void AdjustMatsudaDebugContestantCute(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].cute = AdjustMatsudaDebugContestCondition(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].cute, delta);
    PrintMatsudaDebugContestantCute(sprite->sMatsudaContestCursorContestantId);
}

void AdjustMatsudaDebugContestantBeauty(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].beauty = AdjustMatsudaDebugContestCondition(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].beauty, delta);
    PrintMatsudaDebugContestantBeauty(sprite->sMatsudaContestCursorContestantId);
}

void AdjustMatsudaDebugContestantSmart(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].smart = AdjustMatsudaDebugContestCondition(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].smart, delta);
    PrintMatsudaDebugContestantSmart(sprite->sMatsudaContestCursorContestantId);
}

void AdjustMatsudaDebugContestantTough(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].tough = AdjustMatsudaDebugContestCondition(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].tough, delta);
    PrintMatsudaDebugContestantTough(sprite->sMatsudaContestCursorContestantId);
}

void AdjustMatsudaDebugContestantSheen(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].sheen = AdjustMatsudaDebugContestCondition(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].sheen, delta);
    PrintMatsudaDebugContestantSheen(sprite->sMatsudaContestCursorContestantId);
}

// Unlike contest conditions, move IDs can exceed 255.
static u16 AdjustMatsudaDebugContestMoveId(u32 unusedContestantId, u16 moveId, s8 delta) // first param is unused.
{
    s16 adjustedMoveId = moveId + delta;

    if (adjustedMoveId > MOVES_COUNT - 1)
        adjustedMoveId = 1;
    else if (adjustedMoveId < 0)
        adjustedMoveId = MOVES_COUNT - 1;

    return adjustedMoveId;
}

void AdjustMatsudaDebugContestantMove1(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].moves[0] = AdjustMatsudaDebugContestMoveId(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].moves[0], delta);
    PrintMatsudaDebugContestantMove(sprite->sMatsudaContestCursorContestantId, 0);
}

void AdjustMatsudaDebugContestantMove2(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].moves[1] = AdjustMatsudaDebugContestMoveId(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].moves[1], delta);
    PrintMatsudaDebugContestantMove(sprite->sMatsudaContestCursorContestantId, 1);
}

void AdjustMatsudaDebugContestantMove3(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].moves[2] = AdjustMatsudaDebugContestMoveId(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].moves[2], delta);
    PrintMatsudaDebugContestantMove(sprite->sMatsudaContestCursorContestantId, 2);
}

void AdjustMatsudaDebugContestantMove4(struct Sprite *sprite, s8 delta)
{
    u8 contestantId = sprite->sMatsudaContestCursorContestantId;

    gContestMons[sprite->sMatsudaContestCursorContestantId].moves[3] = AdjustMatsudaDebugContestMoveId(contestantId, gContestMons[sprite->sMatsudaContestCursorContestantId].moves[3], delta);
    PrintMatsudaDebugContestantMove(sprite->sMatsudaContestCursorContestantId, 3);
}

void AdjustMatsudaDebugContestCategory(struct Sprite *sprite, s8 delta)
{
    s8 categoryStep = (delta > 0) ? 1 : -1;
    s8 category = sprite->sMatsudaContestCursorCategory + categoryStep;

    if (category < CONTEST_CATEGORY_COOL)
        category = CONTEST_CATEGORY_COOL;
    else if (category > CONTEST_CATEGORY_TOUGH)
        category = CONTEST_CATEGORY_TOUGH;
    PrintMatsudaDebugContestCategory(category);
    sprite->sMatsudaContestCursorCategory = category;
    gSpecialVar_ContestCategory = sprite->sMatsudaContestCursorCategory;
    SetContestants(sprite->sMatsudaContestCursorCategory, gSpecialVar_ContestRank);
    PrintMatsudaDebugContestantNames(sprite->sMatsudaContestCursorContestantId);
    PrintMatsudaDebugContestantData(sprite->sMatsudaContestCursorContestantId);
}

void AdjustMatsudaDebugContestRank(struct Sprite *sprite, s8 delta)
{
    if (delta > 0)
        gSpecialVar_ContestRank++;
    else if (gSpecialVar_ContestRank != CONTEST_RANK_NORMAL)
        gSpecialVar_ContestRank--;
    if (gSpecialVar_ContestRank > CONTEST_RANK_MASTER)
        gSpecialVar_ContestRank = CONTEST_RANK_MASTER;
    PrintMatsudaDebugContestRank(gSpecialVar_ContestRank);
    SetContestants(gSpecialVar_ContestCategory, gSpecialVar_ContestRank);
    PrintMatsudaDebugContestantNames(sprite->sMatsudaContestCursorContestantId);
    PrintMatsudaDebugContestantData(sprite->sMatsudaContestCursorContestantId);
}

void CB2_StartMatsudaDebugContest(void)
{
    UpdatePaletteFade();
    if (!gPaletteFade.active)
    {
        SetDebugMonForContest();
        if (!(gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK))
            CalculateRound1Points(gSharedMem[0]);
        SetMainCallback2(CB2_StartContest);
    }
}

static void StartMatsudaDebugContest(struct Sprite *sprite, s8 delta)
{
    if (delta == 1)
    {
        gSharedMem[0] = sprite->sMatsudaContestCursorCategory;
        SetMainCallback2(CB2_StartMatsudaDebugContest);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB(0, 0, 0));
    }
}

void ReturnToFieldWithMatsudaDebugContestScores(struct Sprite *sprite, s8 delta)
{
    if (delta == 1)
    {
        int i;

        SetDebugMonForContest();
        for (i = 0; i < CONTESTANT_COUNT; i++)
            gContestMonRound1Points[i] = CalculateContestantRound1Points(i, gSpecialVar_ContestCategory);
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
    }
}

#undef sMatsudaContestCursorColumn
#undef sMatsudaContestCursorRow
#undef sMatsudaContestCursorContestantId
#undef sMatsudaContestCursorCategory

void PrintMatsudaDebugTextSprite(u8 *string, u8 x, u8 y, u8 textSlot)
{
    u16 len;
    u8 oamIndex;
    s32 i;
    u8 renderBuffer[32];
    u8 dmaSource[32];
    u8 singleCharText[2];

    DmaClear32(3, (void *)(VRAM + VRAM_SIZE - (textSlot + 1) * 256), 0x100);

    len = StringLength(string);
    if (len > 8)
        len = 8;

    for (i = 0; i < len; i++)
    {
        singleCharText[0] = string[i];
        singleCharText[1] = EOS;
        RenderTextHandleBold(renderBuffer, singleCharText);
        DmaCopy32Defvars(3, dmaSource, (void *)(VRAM + VRAM_SIZE - (textSlot + 1) * 256 + i * 32), sizeof(renderBuffer));
    }

    oamIndex = 124 - textSlot * 2;

    gMain.oamBuffer[oamIndex] = sMatsudaDebugTextSpriteOamData;
    gMain.oamBuffer[oamIndex].tileNum = TOTAL_OBJ_TILE_COUNT - (textSlot + 1) * 8;
    gMain.oamBuffer[oamIndex].x = x;
    gMain.oamBuffer[oamIndex].y = y;

    gMain.oamBuffer[oamIndex + 1] = sMatsudaDebugTextSpriteOamData;
    gMain.oamBuffer[oamIndex + 1].tileNum = gMain.oamBuffer[oamIndex].tileNum + 4;
    gMain.oamBuffer[oamIndex + 1].x = x + 32;
    gMain.oamBuffer[oamIndex + 1].y = y;
}

void PrintMatsudaDebugSignedNumberSprite(s32 value, u8 x, u8 y, u8 textSlot)
{
    u8 string[12];
    u8 offset = 0;

    if (value < 0)
    {
        string[0] = CHAR_HYPHEN;
        offset = 1;
    }
    ConvertIntToDecimalStringN(string + offset, (value < 0) ? -value : value, STR_CONV_MODE_LEFT_ALIGN, 8);
    PrintMatsudaDebugTextSprite(string, x, y, textSlot);
}

void PrepareContestArtistDebugResult(void)
{
    s32 i;

    gContestArtistDebugActive = TRUE;
    gContestPlayerMonIndex = CONTESTANT_COUNT - 1;
    CreateContestMonFromParty(0);

    for (i = CONTESTANT_COUNT - 1; i > -1; i--)
        gContestFinalStandings[i] = CONTESTANT_COUNT - 1 - i;

    for (i = 0; i < CONTESTANT_COUNT - 1; i++)
    {
        gContestMonRound1Points[i] = 0;
        gContestMonAppealPointTotals[i] = 0;
        gContestMonTotalPoints[i] = 0;
        gContestMons[i] = gContestMons[CONTESTANT_COUNT - 1];
    }

    gContestMonRound1Points[CONTESTANT_COUNT - 1] = 0x12C;
    gContestMonAppealPointTotals[CONTESTANT_COUNT - 1] = 0x190;
    gContestMonTotalPoints[CONTESTANT_COUNT - 1] = 0x190;
    SaveContestWinner(CONTEST_SAVE_FOR_ARTIST);
}

bool8 MatsudaDebugMenu_SetHighScore(void)
{
    PrepareContestArtistDebugResult();
    CloseMenu();
    return TRUE;
}

bool8 MatsudaDebugMenu_ResetHighScore(void)
{
    s32 i;

    gContestArtistDebugActive = FALSE;
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        gContestMonRound1Points[i] = 0;
        gContestMonAppealPointTotals[i] = 0;
        gContestMonTotalPoints[i] = 0;
    }
    CloseMenu();
    return TRUE;
}

bool8 MatsudaDebugMenu_SetArtMuseumItems(void)
{
    s32 i;

    gContestPlayerMonIndex = CONTESTANT_COUNT - 1;
    CreateContestMonFromParty(0);
    for (i = CONTESTANT_COUNT - 1; i > -1; i--)
        gContestFinalStandings[i] = CONTESTANT_COUNT - 1 - i;
    for (gSpecialVar_ContestCategory = CONTEST_CATEGORY_COOL; gSpecialVar_ContestCategory < CONTEST_CATEGORIES_COUNT; gSpecialVar_ContestCategory++)
        SaveContestWinner(CONTEST_SAVE_FOR_MUSEUM);
    CloseMenu();
    return TRUE;
}
