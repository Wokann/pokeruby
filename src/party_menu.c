#include "global.h"
#include "constants/rgb.h"
#include "battle_gfx_sfx_util.h"
#include "constants/items.h"
#include "constants/item_effects.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trade.h"
#include "party_menu.h"
#include "text.h"
#include "player_pc.h"
#include "battle.h"
#include "battle_interface.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "graphics.h"
#include "item.h"
#include "item_use.h"
#include "item_menu.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "new_game.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "battle_anim.h"
#include "sound.h"
#include "sprite.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "scanline_effect.h"
#include "util.h"
#include "ewram.h"

#define TAG_HELD_ITEM 55120
#define MENU_DIR_DOWN     1
#define MENU_DIR_UP      -1
#define MENU_DIR_RIGHT    2
#define MENU_DIR_LEFT    -2

struct PartyMenuWindowCoords
{
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
};

struct PartyMonTextSettingsStruct
{
    u8 xOffset;
    u8 yOffset;
    const u16 *oamSettings;
};

struct PartyMenuHandlersStruct
{
    /*0x0*/TaskFunc menuHandler;
    /*0x4*/bool8 (*menuSetup)(void);
    /*0x8*/u8 initialPromptTextId; // element in sActionStringTable
};

static void DisplayLevelUpStatsPg1(u8 taskId);
static void DisplayLevelUpStatsPg2(u8 taskId);
static void StopLearningMovePrompt(u8 taskId);
static void Task_DisplayLevelUpStatsPg1(u8 taskId);
static void Task_DisplayLevelUpStatsPg2(u8 taskId);
static void Task_DoLearnedMoveFanfareAfterText(u8 taskId);
static void Task_HandleReplaceMoveYesNoInput(u8 taskId);
static void Task_HandleStopLearningMoveYesNoInput(u8 taskId);
static void Task_LearnedMove(u8 taskId);
static void Task_PartyMenuReplaceMove(u8 taskId);
static void Task_ReplaceMoveYesNo(u8 taskId);
static void Task_SacredAshLoop(u8 taskId);
static void Task_SendMailToPCYesNo(u8 taskId);
static void Task_ShowSummaryScreenToForgetMove(u8 taskId);
static void Task_StopLearningMoveYesNo(u8 taskId);
static void Task_SwitchItemsYesNo(u8 taskId);
static void Task_TryLearnNewMoves(u8 taskId);
static void Task_TryLearningNextMove(u8 taskId);
static void TryUsePPItem(u8 taskId);
static void UpdateMonDisplayInfoAfterRareCandy(u8 monIndex, struct Pokemon *pokemon);
static void UseSacredAsh(u8 taskId);

static void DummyPartyMenuAfterMonHP(u8 monIndex, struct Pokemon *pokemon);
static void TryPrintPartyMenuMonNickname(u8 monIndex, struct Pokemon *pokemon);
static void PartyMenuTryPrintHP(u8 monIndex, struct Pokemon *pokemon);
static void Task_SlideSelectedSlotsOnscreenMainAndWide(u8 taskId);
static void Task_SlideSelectedSlotsOnscreenWide(u8 taskId);
static void Task_SwitchPartyMon(u8 taskId);
static void Task_PrintAndWaitForText(u8 taskId);
static void Task_FinishPartyMenuMoveLearning(u8 taskId);
static void ClearPartyMenuMonText(u8 monIndex);
static void Task_SlideSelectedSlotsOffscreenMainAndWide(u8 taskId);
static void Task_SlideSelectedSlotsOffscreenWide(u8 taskId);
static void CB2_InitPartyMenu(void);
static void ReDrawPartyMonBackgrounds(void);
static void DrawPartyMenuLargeMonBackground(s16 x, u16 y, u8 isEmpty, u8 paletteNum);
static void DrawPartyMenuSmallMonBackground(s16 x, u16 y, u8 paletteNum);
static void SetPartyMenuCursorSpriteId(u8 taskId, u8 spriteId);
static void ChangeDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
static void ChangeDefaultPartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
void ChangeLinkDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed);
static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite);
static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite);
static void AnimateSelectedPartyIcon(u8 taskId, u8 monIndex, u8 animNum);
static u8 GetPartyMenuCursorSpriteId(u8 taskId);
static void SpriteCB_PartyMonIconSlide(struct Sprite *sprite);
static u8 GetMonIconSpriteId(u8 taskId, u8 monIndex);
void SpriteCB_UpdateHeldItemIconPosition(struct Sprite *sprite);
static void SetSelectedMoveForPPItem(u8 taskId);
static void ReturnToUseOnWhichMon(u8 taskId);
static bool8 SetupDefaultPartyMenu(void);
/*static*/ void InitPartyMenuGpuRegs(void);
static void VBlankCB_PartyMenu(void);
/*static*/ bool8 LoadPartyMenuGraphics(u8 loadStep);
static void DrawPartyMenuMonBackgroundWithStatus(const u8 *coords, u8 monIndex, u8 paletteNum, u8 useAlternatePalette);
static void DrawBattleTowerOkButton(u8 paletteNum);
static void DrawPartyMenuCancelButton(u8 paletteNum);

COMMON_DATA void (*gPokemonItemUseCallback)(u8 taskId, u16 itemId, TaskFunc task) = NULL;

EWRAM_DATA u8 gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
EWRAM_DATA u8 gSelectedMonPartyId = 0;
EWRAM_DATA u8 gPartyMenuMessage_IsPrinting = FALSE;
EWRAM_DATA u16 gPartyMenuItemId = 0;
static EWRAM_DATA u8 sPartyMenuLayout = PARTY_LAYOUT_SINGLE;

#include "data/party_menu.h"

static void GetMedicineItemEffectMessage(u16);

extern const u8 gPartyMenuMisc_Gfx[];
extern const u8 gPartyMenuMisc_Tilemap[];
extern const u8 gPartyMenuMisc_Pal[];
extern const u8 gPartyMenuHpBar_Gfx[];
extern const u8 gPartyMenuOrderText_Gfx[];
extern const u32 gStatusGfx_Icons[];
extern const u32 gStatusPal_Icons[];

void CB2_UpdatePartyMenu(void)
{
    const struct PartyMonTextSettingsStruct *textSettings;
    s32 i;

    AnimateSprites();
    BuildOamBuffer();

    textSettings = sPartyMonTextSettings[sPartyMenuLayout];
    for (i = 0; i < PARTY_SIZE; i++)
    {
        // Draw mon name, level, and hp sprites
        DrawPartyMenuMonText(
            textSettings->xOffset * TILE_WIDTH,
            textSettings->yOffset * TILE_HEIGHT,
            textSettings->oamSettings,
            0,
            (i << 5) | 0x200);
        textSettings++;
    }

    RunTasks();
    UpdatePaletteFade();

#if DEBUG
    if (gLinkOpen == TRUE)
        PrintDebugHex(gLink.recvQueue.count, 1, 1, 2, 2);
#endif
}

static void VBlankCB_PartyMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    ReDrawPartyMonBackgrounds();
}

void SetPartyMenuSettings(u8 menuType, u8 battleTypeFlags, TaskFunc menuHandlerFunc, u8 textId)
{
    if (battleTypeFlags != KEEP_BATTLE_TYPE_FLAGS)
    {
        gBattleTypeFlags = battleTypeFlags;
    }

    ePartyMenu2.menuType = menuType;
    ePartyMenu2.menuHandler = menuHandlerFunc;
    ePartyMenu2.promptTextId = textId;
}

void DoOpenPartyMenu(u8 menuType, u8 battleFlags, TaskFunc menuHandlerFunc, u8 textId)
{
    SetPartyMenuSettings(menuType, battleFlags, menuHandlerFunc, textId);
    SetMainCallback2(CB2_InitPartyMenu);
}

void OpenPartyMenu(u8 menuType, u8 battleFlags)
{
    DoOpenPartyMenu(menuType, battleFlags, sPartyMenuHandlers[menuType].menuHandler, sPartyMenuHandlers[menuType].initialPromptTextId);
}

// This is a Task which is repeatedly called until it eventually returns TRUE when finished.
bool8 SetupDefaultPartyMenu(void)
{
    switch (ePartyMenu2.pmSetupState)
    {
    case 0:
        if (ePartyMenu2.pmMonIndex < gPlayerPartyCount)
        {
            TryCreatePartyMenuMonIcon(ePartyMenu2.menuHandlerTaskId,
                ePartyMenu2.pmMonIndex, &gPlayerParty[ePartyMenu2.pmMonIndex]);
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 1:
        LoadHeldItemIcons();
        ePartyMenu2.pmSetupState++;
        break;
    case 2:
        CreatePartyMenuHeldItemSprites(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 3:
        if (CreatePartyMenuCursor(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) != 1)
        {
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 4:
        PartyMenuPrintMonsLevelOrStatus();
        ePartyMenu2.pmSetupState++;
        break;
    case 5:
        PrintPartyMenuMonNicknames();
        ePartyMenu2.pmSetupState++;
        break;
    case 6:
        PartyMenuTryPrintMonsHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 7:
        DummyPartyMenuAfterMonsHP();
        ePartyMenu2.pmSetupState++;
        break;
    case 8:
        PartyMenuDrawHPBars();
        ePartyMenu2.pmSetupState++;
        break;
    case 9:
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == 1)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
            break;
        }
    }

    return FALSE;
}

bool8 InitPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        DmaFill16Large(3, 0, (void *)(VRAM + 0x0), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        InitPartyMenuGpuRegs();
        ePartyMenu2.pmSetupState = 0;
        ePartyMenu2.pmMonIndex = 0;
        ePartyMenu2.pmUnk268 = 0;
        gMain.state++;
        break;
    case 3:
        ResetSpriteData();
        gMain.state++;
        break;
    case 4:
        if (ePartyMenu2.menuType != PARTY_MENU_TYPE_IN_BATTLE &&
            ePartyMenu2.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE)
            ResetTasks();
        gMain.state++;
        break;
    case 5:
        FreeAllSpritePalettes();
        gMain.state++;
        break;
    case 6:
        ePartyMenu2.menuHandlerTaskId = CreateTask(ePartyMenu2.menuHandler, 0);
        gMain.state++;
        break;
    case 7:
        Text_LoadWindowTemplate(&gPartyMenuWindowTemplate);
        gMain.state++;
        break;
    case 8:
        Text_InitWindowWithTemplate(&gSharedTextWindow, &gPartyMenuWindowTemplate);
        MultistepInitWindowTileData(&gSharedTextWindow, 1);
        gMain.state++;
        break;
    case 9:
        if (MultistepLoadFont())
        {
            ePartyMenu2.pmSetupState = 1;
            gMain.state++;
        }
        break;
    case 10:
        if (LoadPartyMenuGraphics(ePartyMenu2.pmSetupState) == TRUE)
        {
            ePartyMenu2.pmSetupState = 0;
            gMain.state++;
        }
        else
        {
            ePartyMenu2.pmSetupState++;
        }
        break;
    case 11:
        LoadMonIconPalettes();
        gMain.state++;
        break;
    case 12:
        if (sPartyMenuHandlers[ePartyMenu2.menuType].menuSetup() == TRUE)
            gMain.state++;
        break;
    case 13:
        MultistepInitMenuWindowBegin(&gPartyMenuActionWindowTemplate);
        gMain.state++;
        break;
    case 14:
        if (MultistepInitMenuWindowContinue())
            gMain.state++;
        break;
    case 15:
        PrintPartyMenuPromptText(ePartyMenu2.promptTextId, 0);
        gMain.state++;
        break;
    case 16:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 17:
        SetVBlankCallback(VBlankCB_PartyMenu);
#if DEBUG
        if (gLinkOpen == TRUE)
            InitDebugHexPrinter((void *)(VRAM + 0xE5E0), 0x8000, (void *)(VRAM + 0x7800), 2);
#endif
        return TRUE;
    }

    return FALSE;
}

static void CB2_InitPartyMenu(void)
{
    while (InitPartyMenu() != TRUE)
    {
        if (MenuHelpers_IsLinkActive() == TRUE)
            return;
    }

    if (ePartyMenu2.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE)
        ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);

    SetMainCallback2(CB2_UpdatePartyMenu);
}

void InitPartyMenuGpuRegs(void)
{
    SetHBlankCallback(NULL);
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
    REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(30);
    REG_BG1CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7);
    REG_BG2CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(15);
    REG_BG3CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6);
    REG_BLDCNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG3VOFS = -1;
}

bool8 IsLinkDoubleBattle()
{
    if ((gBattleTypeFlags & BATTLE_TYPE_LINK_DOUBLE) == BATTLE_TYPE_LINK_DOUBLE)
        return TRUE;
    else
        return FALSE;
}

// Draws the blue rectangular regions surrounding each of the party mons.
void ReDrawPartyMonBackgrounds(void)
{
    if (ePartyMenu2.backgroundRedrawState)
    {
        DmaCopy16Defvars(3, gBGTilemapBuffers[2], (void *)(BG_VRAM + 6 * BG_SCREEN_SIZE), BG_SCREEN_SIZE);

        if (ePartyMenu2.backgroundRedrawState == 2)
            ePartyMenu2.backgroundRedrawState = 0;
    }
}

bool8 DrawPartyMonBackground(u8 monIndex)
{
    const u8 *coords;

    if (!IsDoubleBattle())
        sPartyMenuLayout = PARTY_LAYOUT_SINGLE;
    else if (IsLinkDoubleBattle() == TRUE)
        sPartyMenuLayout = PARTY_LAYOUT_MULTI;
    else
        sPartyMenuLayout = PARTY_LAYOUT_DOUBLE;

    coords = &sPartyMenuMonBackgroundCoords[sPartyMenuLayout * PARTY_SIZE * 2];

    switch (monIndex)
    {
    case 0:
        memset(&gBGTilemapBuffers[2], 0, BG_SCREEN_SIZE);
        break;
    case 1:
        DrawPartyMenuSmallMonBackground(coords[0], coords[1], 3);
        DrawPartyMenuMonBackgroundWithStatus(&coords[0], 0, 3, 0);
        break;
    case 2:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 1)
            {
                DrawPartyMenuLargeMonBackground(coords[2], coords[3], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[2], 1, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[2], coords[3], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            DrawPartyMenuSmallMonBackground(coords[2], coords[3], 4);
            DrawPartyMenuMonBackgroundWithStatus(&coords[2], 1, 4, 0);
        }
        else
        {
            DrawPartyMenuSmallMonBackground(coords[2], coords[3], 3);
            DrawPartyMenuMonBackgroundWithStatus(&coords[2], 1, 3, 0);
        }
        break;
    case 3:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 2)
            {
                DrawPartyMenuLargeMonBackground(coords[4], coords[5], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[4], 2, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[4], coords[5], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES))
            {
                DrawPartyMenuLargeMonBackground(coords[4], coords[5], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[4], 2, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[4], coords[5], 1, 3);
            }
        }
        else if (gPlayerPartyCount > 2)
        {
            DrawPartyMenuLargeMonBackground(coords[4], coords[5], 0, 3);
            DrawPartyMenuMonBackgroundWithStatus(&coords[4], 2, 3, 0);
        }
        else
        {
            DrawPartyMenuLargeMonBackground(coords[4], coords[5], 1, 3);
        }
        break;
    case 4:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 3)
            {
                DrawPartyMenuLargeMonBackground(coords[6], coords[7], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[6], 3, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[6], coords[7], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES))
            {
                DrawPartyMenuLargeMonBackground(coords[6], coords[7], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[6], 3, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[6], coords[7], 1, 3);
            }
        }
        else if (gPlayerPartyCount > 3)
        {
            DrawPartyMenuLargeMonBackground(coords[6], coords[7], 0, 3);
            DrawPartyMenuMonBackgroundWithStatus(&coords[6], 3, 3, 0);
        }
        else
        {
            DrawPartyMenuLargeMonBackground(coords[6], coords[7], 1, 3);
        }
        break;
    case 5:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 4)
            {
                DrawPartyMenuLargeMonBackground(coords[8], coords[9], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[8], 4, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[8], coords[9], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES))
            {
                DrawPartyMenuLargeMonBackground(coords[8], coords[9], 0, 4);
                DrawPartyMenuMonBackgroundWithStatus(&coords[8], 4, 4, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[8], coords[9], 1, 4);
            }
        }
        else if (gPlayerPartyCount > 4)
        {
            DrawPartyMenuLargeMonBackground(coords[8], coords[9], 0, 3);
            DrawPartyMenuMonBackgroundWithStatus(&coords[8], 4, 3, 0);
        }
        else
        {
            DrawPartyMenuLargeMonBackground(coords[8], coords[9], 1, 3);
        }
        break;
    case 6:
        if (!IsDoubleBattle())
        {
            if (gPlayerPartyCount > 5)
            {
                DrawPartyMenuLargeMonBackground(coords[10], coords[11], 0, 3);
                DrawPartyMenuMonBackgroundWithStatus(&coords[10], 5, 3, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[10], coords[11], 1, 3);
            }
        }
        else if (IsLinkDoubleBattle() == TRUE)
        {
            if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES))
            {
                DrawPartyMenuLargeMonBackground(coords[10], coords[11], 0, 4);
                DrawPartyMenuMonBackgroundWithStatus(&coords[10], 5, 4, 0);
            }
            else
            {
                DrawPartyMenuLargeMonBackground(coords[10], coords[11], 1, 4);
            }
        }
        else if (gPlayerPartyCount > 5)
        {
            DrawPartyMenuLargeMonBackground(coords[10], coords[11], 0, 3);
            DrawPartyMenuMonBackgroundWithStatus(&coords[10], 5, 3, 0);
        }
        else
        {
            DrawPartyMenuLargeMonBackground(coords[10], coords[11], 1, 3);
        }
        break;
    case 7:
        if (ePartyMenu2.menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
            DrawBattleTowerOkButton(1);
        DrawPartyMenuCancelButton(1);
        break;
    case 8:
        ePartyMenu2.backgroundRedrawState = 2;
        return TRUE;
    }

    return FALSE;
}

void DrawLinkMultiBattlePartyMonBackgrounds(void)
{
    const u8 *baseCoords;
    const u8 *coords;
    struct Pokemon *pokemon;
    memset(&gBGTilemapBuffers[2], 0, BG_SCREEN_SIZE);
    sPartyMenuLayout = PARTY_LAYOUT_MULTI_SHOWCASE;

    baseCoords = sPartyMenuMonBackgroundCoords;
    coords = baseCoords + PARTY_LAYOUT_MULTI_SHOWCASE * PARTY_SIZE * 2;
    pokemon = &gPlayerParty[1];
    DrawPartyMenuSmallMonBackground(coords[0], coords[1], 3);

    if (GetMonData(pokemon, MON_DATA_SPECIES))
        DrawPartyMenuLargeMonBackground(coords[4], coords[5], 0, 3);
    else
        DrawPartyMenuLargeMonBackground(coords[4], coords[5], 1, 3);

    if (GetMonData(pokemon + 1, MON_DATA_SPECIES))
        DrawPartyMenuLargeMonBackground(coords[6], coords[7], 0, 3);
    else
        DrawPartyMenuLargeMonBackground(coords[6], coords[7], 1, 3);

    ePartyMenu2.backgroundRedrawState = 2;
}

void DrawPartyMenuSmallMonBackground(s16 x, u16 y, u8 paletteNum)
{
    u8 i;
    u16 tilemapRowOffset = y * 32;

    for (i = 0; i <= 6; i++)
    {
        u8 j = 0;

        if (x <= 0x1F)
        {
            for (; j <= 10 && x + j <= 0x1F; j++)
            {
                if (x + j >= 0)
                    gBGTilemapBuffers[2][tilemapRowOffset + (i * 32) + (x + j)] = (paletteNum << 12) | sSlotTilemap_Main[i * 11 + j];
            }
        }
    }
}

void ClearPartyMenuSmallMonBackground(s16 x, u16 y)
{
    u8 i;
    u16 tilemapRowOffset = y * 32;

    for (i = 0; i <= 6; i++)
    {
        u8 j = 0;

        if (x <= 0x1F)
        {
            for (; j <= 10 && x + j <= 0x1F; j++)
            {
                if (x + j >= 0)
                    gBGTilemapBuffers[2][tilemapRowOffset + (i * 32) + (x + j)] = 0;
            }
        }
    }
}

void DrawPartyMenuLargeMonBackground(s16 x, u16 y, u8 isEmpty, u8 paletteNum)
{
    u8 i;
    const u8 *tiles;
    u16 tilemapRowOffset;

    if (isEmpty == 0)
        tiles = sSlotTilemap_Wide;
    else
        tiles = sSlotTilemap_WideEmpty;

    tilemapRowOffset = y * 32;

    for (i = 0; i < 3; i++)
    {
        u8 j = 0;

        if (x <= 0x1F)
        {
            while (j <= 0x12 && x + j <= 0x1F)
            {
                if (x + j >= 0)
                {
                    gBGTilemapBuffers[2][tilemapRowOffset + (i * 32) + (x + j)] = (paletteNum << 12) | tiles[i * 19 + j];
                }

                j++;
            }
        }
    }
}

void ClearPartyMenuLargeMonBackground(s16 x, u16 y)
{
    u8 i;
    u16 tilemapRowOffset = (y * 32);

    for (i = 0; i < 3; i++)
    {
        u8 j = 0;

        if (x <= 0x1F)
        {
            for (; j <= 0x12 && x + j <= 0x1F; j++)
            {
                if (x + j >= 0)
                {
                    gBGTilemapBuffers[2][tilemapRowOffset + (i * 32) + (x + j)] = 0;
                }
            }
        }
    }
}

void DrawBattleTowerOkButton(u8 paletteNum)
{
    u8 i;
    u16 tiles[12] =
    {
        0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
        0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    };
    u16 *vramPtr = (u16 *)(BG_VRAM + 0x3C30);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        vramPtr[i] = tiles[i] + (paletteNum << 12);
        vramPtr[i + 0x20] = tiles[i + PARTY_SIZE] + (paletteNum << 12);
    }
}

void DrawPartyMenuCancelButton(u8 paletteNum)
{
    u8 i;
    u16 tiles[12] =
    {
        0x2A, 0x0B, 0x0C, 0x0D, 0x0E, 0x2F,
        0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    };
    u16 *vramPtr = (u16 *)(BG_VRAM + 0x3CB0);

    for (i = 0; i < PARTY_SIZE; i++)
    {
        vramPtr[i] = tiles[i] + (paletteNum << 12);
        vramPtr[i + 0x20] = tiles[i + PARTY_SIZE] + (paletteNum << 12);
    }
}

// Draws the descriptor text in the mon's party bubble.
// Descriptor texts are things like "ABLE", "NOT ABLE", "LEARNED", etc.
void DrawMonDescriptorStatus(u8 monIndex, u8 descriptorOffset)
{
    u8 i;
    u32 offset;
    u16 *vramPtr = sPartyMenuDescriptorStatusTilemapPtrs[IsDoubleBattle()][monIndex];
    int paletteNum = 0;

    for (i = 0; i < 7; i++)
    {
        offset = i + (descriptorOffset / 7) * 32;
        vramPtr[i] = paletteNum | (gPartyMenuDescriptorStatus_Tilemap[offset] + 0x10C);
        vramPtr[i + 0x20] = paletteNum | (gPartyMenuDescriptorStatus_Tilemap[offset + 0x20] + 0x10C);
    }
}

void DrawAllPartyMonDescriptorStatuses(u8 descriptorOffset)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        DrawMonDescriptorStatus(i, descriptorOffset);
}

// This is ultimately unreferenced, since it's caller is unreferenced.
void DrawPartyMonGenderDescriptorStatuses()
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            switch (GetMonGender(&gPlayerParty[i]))
            {
            case MON_MALE:
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_MALE);
                break;
            case MON_FEMALE:
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_FEMALE);
                break;
            default:
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_GENDERLESS);
                break;
            }
        }
        else
        {
            DrawMonDescriptorStatus(i, PARTYBOX_DESC_GENDERLESS);
        }
    }
}

u8 CreatePartyMenuCursor(u8 taskId, u8 unused)
{
    u8 spriteId = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);
    SetPartyMenuCursorSpriteId(taskId, spriteId);
    return 1;
}

u16 HandleDefaultPartyMenuInput(u8 taskId)
{
    s8 menuDirectionPressed = 0x0;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        menuDirectionPressed = MENU_DIR_UP;
        break;
    case DPAD_DOWN:
        menuDirectionPressed = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        menuDirectionPressed = MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        menuDirectionPressed = MENU_DIR_RIGHT;
        break;
    }

    if (menuDirectionPressed == 0)
    {
        // Check L/R input
        u8 lrInput = GetLRKeysPressedAndHeld();
        switch (lrInput)
        {
        case MENU_L_PRESSED:
            menuDirectionPressed = MENU_DIR_UP;
            break;
        case MENU_R_PRESSED:
            menuDirectionPressed = MENU_DIR_DOWN;
            break;
        }
    }

    if (menuDirectionPressed != 0)
    {
        ChangePartyMenuSelection(taskId, menuDirectionPressed);
        return gMain.newAndRepeatedKeys;
    }
    else if (JOY_NEW(A_BUTTON) && gSprites[GetPartyMenuCursorSpriteId(taskId)].data[0] == (PARTY_SIZE + 1))
    {
        // Selected "CANCEL"
        return B_BUTTON;
    }
    else
    {
        return JOY_NEW(A_BUTTON | B_BUTTON);
    }
}

u16 HandleBattleTowerPartyMenuInput(u8 taskId)
{
    u8 menuDirectionPressed = 0x0;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        menuDirectionPressed = (u8)MENU_DIR_UP;
        break;
    case DPAD_DOWN:
        menuDirectionPressed = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        menuDirectionPressed = (u8)MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        menuDirectionPressed = MENU_DIR_RIGHT;
        break;
    }

    if (menuDirectionPressed == 0)
    {
        switch (GetLRKeysPressedAndHeld())
        {
        case MENU_L_PRESSED:
            menuDirectionPressed = (u8)MENU_DIR_UP;
            break;
        case MENU_R_PRESSED:
            menuDirectionPressed = MENU_DIR_DOWN;
            break;
        }
    }

    if (JOY_NEW(START_BUTTON))
    {
        SelectBattleTowerOKButton(taskId);
        return START_BUTTON;
    }
    else
    {
        s8 signedMenuDirection = menuDirectionPressed;
        if (signedMenuDirection)
        {
            ChangeBattleTowerPartyMenuSelection(taskId, signedMenuDirection);
            return gMain.newAndRepeatedKeys;
        }
        else
        {
            if (JOY_NEW(A_BUTTON))
            {
                if (gSprites[GetPartyMenuCursorSpriteId(taskId)].data[0] == (PARTY_SIZE + 1))
                    return B_BUTTON;
            }
        }
    }

    return JOY_NEW(A_BUTTON | B_BUTTON);
}

void DrawPartyMenuMonBackgroundAt(const u8 *coords, u8 paletteNum)
{
    if (coords[0])
        DrawPartyMenuLargeMonBackground(coords[0], coords[1], 0, paletteNum);
    else
        DrawPartyMenuSmallMonBackground(coords[0], coords[1], paletteNum);
}

void DrawPartyMenuMonBackgroundWithStatus(const u8 *coords, u8 monIndex, u8 paletteNum, u8 useAlternatePalette)
{
    if (GetMonData(&gPlayerParty[monIndex], MON_DATA_SPECIES) && GetMonData(&gPlayerParty[monIndex], MON_DATA_HP) == 0)
        paletteNum = PARTY_SIZE - 1;

    if (useAlternatePalette == 1)
        paletteNum += 4;

    DrawPartyMenuMonBackgroundAt(coords, paletteNum);
}

void ChangePartyMenuSelection(u8 taskId, s8 directionPressed)
{
    bool8 isLinkDoubleBattle;
    u8 spriteId = GetPartyMenuCursorSpriteId(taskId);
    u8 menuIndex = gSprites[spriteId].data[0];

    AnimateSelectedPartyIcon(taskId, menuIndex, 0);

    isLinkDoubleBattle = IsLinkDoubleBattle();
    if (isLinkDoubleBattle == 1)
    {
        if (menuIndex == 0 || menuIndex == 2 || menuIndex == 3)
            DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[PARTY_LAYOUT_MULTI * (PARTY_SIZE * 2) + menuIndex * 2], menuIndex, 3, 0);
        if (menuIndex == 1 || menuIndex == 4 || menuIndex == 5)
            DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[PARTY_LAYOUT_MULTI * (PARTY_SIZE * 2) + menuIndex * 2], menuIndex, 4, 0);
        if (menuIndex == (PARTY_SIZE + 1))
            DrawPartyMenuCancelButton(1);

        ChangeLinkDoubleBattlePartyMenuSelection(spriteId, menuIndex, directionPressed);

        if (gSprites[spriteId].data[0] == 0 || gSprites[spriteId].data[0] == 2 || gSprites[spriteId].data[0] == 3)
            DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[PARTY_LAYOUT_MULTI * (PARTY_SIZE * 2) + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 3, 1);
        if (gSprites[spriteId].data[0] == 1 || gSprites[spriteId].data[0] == 4 || gSprites[spriteId].data[0] == 5)
                DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[PARTY_LAYOUT_MULTI * (PARTY_SIZE * 2) + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 4, 1);
        if (gSprites[spriteId].data[0] == (PARTY_SIZE + 1))
            DrawPartyMenuCancelButton(2);

        ePartyMenu2.backgroundRedrawState = 2;

        gSprites[spriteId].x = sPartyMenuCursorCoords[PARTY_LAYOUT_MULTI][gSprites[spriteId].data[0]].x;
        gSprites[spriteId].y = sPartyMenuCursorCoords[PARTY_LAYOUT_MULTI][gSprites[spriteId].data[0]].y;
    }
    else
    {
        u8 isDoubleBattle = IsDoubleBattle();

        if (menuIndex < PARTY_SIZE)
            DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[isDoubleBattle * (PARTY_SIZE * 2) + menuIndex * 2], menuIndex, 3, 0);
        else
            DrawPartyMenuCancelButton(1);

        if (!isDoubleBattle)
            ChangeDefaultPartyMenuSelection(spriteId, menuIndex, directionPressed);
        else
            ChangeDoubleBattlePartyMenuSelection(spriteId, menuIndex, directionPressed);

        if (gSprites[spriteId].data[0] < PARTY_SIZE)
            DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[isDoubleBattle * (PARTY_SIZE * 2) + gSprites[spriteId].data[0] * 2], gSprites[spriteId].data[0], 3, 1);
        else
            DrawPartyMenuCancelButton(2);

        ePartyMenu2.backgroundRedrawState = 2;

        gSprites[spriteId].x = sPartyMenuCursorCoords[isDoubleBattle][gSprites[spriteId].data[0]].x;
        gSprites[spriteId].y = sPartyMenuCursorCoords[isDoubleBattle][gSprites[spriteId].data[0]].y;
    }

    AnimateSelectedPartyIcon(taskId, gSprites[spriteId].data[0], 1);

    if (menuIndex != gSprites[spriteId].data[0])
        PlaySE(SE_SELECT);
}

void ChangeDefaultPartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    u8 nextIndex;
    s8 menuMovement = directionPressed + 2;

    switch (menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_UP + 2): // moving up
        if (menuIndex == 0)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_DOWN + 2): // moving down
        if (menuIndex == gPlayerPartyCount - 1)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = 0;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_RIGHT + 2): // moving right
        if (gPlayerPartyCount > 1 && menuIndex == 0)
        {
            if (gSprites[spriteId].data[1] == 0)
                gSprites[spriteId].data[1] = 1;
            gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
        }
        break;
    case (MENU_DIR_LEFT + 2): // moving left
        // Only move the selection to the left side if one of the mons in the right-hand column are currently selected
        nextIndex = menuIndex - 1;
        if (nextIndex <= 4)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        break;
    }
}

void ChangeDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    u8 slotPairOffset;
    s8 menuMovement = directionPressed + 2;

    switch(menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_DOWN + 2): // moving down
        if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = 0;
        }
        else if (menuIndex == gPlayerPartyCount - 1)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_UP + 2): // moving up
        if (menuIndex == 0)
        {
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        }
        else if (menuIndex == (PARTY_SIZE + 1))
        {
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        }
        else
        {
            s8 diff = directionPressed;
            gSprites[spriteId].data[0] += diff;
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_RIGHT + 2): // moving right
        if (menuIndex == 0)
        {
            if (gPlayerPartyCount > 2)
            {
                u16 slotPairOffset = gSprites[spriteId].data[1] - 2;
                if (slotPairOffset > 1)
                    gSprites[spriteId].data[0] = 2;
                else
                    gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            }
        }
        else if (menuIndex == 1)
        {
            if (gPlayerPartyCount > 4)
            {
                u16 slotPairOffset = gSprites[spriteId].data[1] - 4;
                if (slotPairOffset <= 1)
                    gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
                else
                    gSprites[spriteId].data[0] = 4;
            }
        }
        break;
    case (MENU_DIR_LEFT + 2): // moving left
        slotPairOffset = menuIndex - 2;
        if (slotPairOffset <= 1)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        else
        {
            u8 alternatePairOffset = menuIndex - 4;
            if (alternatePairOffset <= 1)
            {
                gSprites[spriteId].data[0] = 1;
                gSprites[spriteId].data[1] = menuIndex;
            }
        }
        break;
    }
}

void ChangeLinkDoubleBattlePartyMenuSelection(u8 spriteId, u8 menuIndex, s8 directionPressed)
{
    switch (directionPressed)
    {
    case 0: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case MENU_DIR_DOWN: // moving down
        if (menuIndex == (PARTY_SIZE + 1)) {
            gSprites[spriteId].data[0] = 0;
        }
        else
        {
            while (TRUE)
            {
                if (menuIndex == PARTY_SIZE - 1)
                {
                    gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
                    break;
                }
                menuIndex++;
                if (GetMonData(&gPlayerParty[menuIndex], MON_DATA_SPECIES) != SPECIES_NONE)
                {
                    gSprites[spriteId].data[0] = menuIndex;
                    break;
                }
            }
        }
        gSprites[spriteId].data[1] = 0;
        break;
    case MENU_DIR_UP: // moving up
        while (TRUE)
        {
            if (menuIndex == 0)
            {
                gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
                break;
            }
            menuIndex--;
            if (menuIndex != PARTY_SIZE && GetMonData(&gPlayerParty[menuIndex], MON_DATA_SPECIES) != SPECIES_NONE)
            {
                gSprites[spriteId].data[0] = menuIndex;
                break;
            }
        }

        gSprites[spriteId].data[1] = 0;
        break;
    case MENU_DIR_RIGHT: // moving right
        if (menuIndex == 0) {
            if (gSprites[spriteId].data[1] < 2 || gSprites[spriteId].data[1] > 3) {
                if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 2;
                } else if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 3;
                }
            } else {
                gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            }
        } else if (menuIndex == 1) {
            if (gSprites[spriteId].data[1] >= 4 && gSprites[spriteId].data[1] <= 5) {
                gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
            } else {
                if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 4;
                } else if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES) != SPECIES_NONE) {
                    gSprites[spriteId].data[0] = 5;
                }
            }
        }
        break;
    case MENU_DIR_LEFT: // moving left
        if (menuIndex > 1 && menuIndex < 4) {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        } else {
            if (menuIndex > 3 && menuIndex < PARTY_SIZE) {
                gSprites[spriteId].data[0] = 1;
                gSprites[spriteId].data[1] = menuIndex;
            }
        }
        break;
    }
}

void ChangeBattleTowerPartyMenuSelection(u8 taskId, s8 directionPressed)
{
    u16 newMenuIndex;
    u8 newMenuIndex2;
    u8 newMenuIndex3;
    s8 menuMovement;
    u8 spriteId = GetPartyMenuCursorSpriteId(taskId);
    u8 menuIndex = gSprites[spriteId].data[0];

    AnimateSelectedPartyIcon(taskId, menuIndex, 0);

    if (menuIndex < PARTY_SIZE)
        DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[menuIndex * 2], menuIndex, 3, 0);
    else if (menuIndex == PARTY_SIZE)
        DrawBattleTowerOkButton(1);
    else
        DrawPartyMenuCancelButton(1);

    menuMovement = directionPressed + 2;
    switch (menuMovement)
    {
    case 2: // no movement
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_UP + 2): // moving up
        if (menuIndex == 0)
            gSprites[spriteId].data[0] = (PARTY_SIZE + 1);
        else if (menuIndex == PARTY_SIZE)
            gSprites[spriteId].data[0] = gPlayerPartyCount - 1;
        else
            gSprites[spriteId].data[0] += directionPressed;
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_DOWN + 2): // moving down
        if (menuIndex == gPlayerPartyCount - 1)
            gSprites[spriteId].data[0] = PARTY_SIZE;
        else if (menuIndex == (PARTY_SIZE + 1))
            gSprites[spriteId].data[0] = 0;
        else
            gSprites[spriteId].data[0] += directionPressed;
        gSprites[spriteId].data[1] = 0;
        break;
    case (MENU_DIR_RIGHT + 2): // moving right
        if (gPlayerPartyCount > 1 && menuIndex == 0)
        {
            if (gSprites[spriteId].data[1] == 0)
                gSprites[spriteId].data[1] = 1;
            gSprites[spriteId].data[0] = gSprites[spriteId].data[1];
        }
        break;
    case (MENU_DIR_LEFT + 2): // moving left
        newMenuIndex3 = menuIndex - 1;
        if (newMenuIndex3 <= 4)
        {
            gSprites[spriteId].data[0] = 0;
            gSprites[spriteId].data[1] = menuIndex;
        }
        break;
    }

    gSprites[spriteId].x = sPartyMenuCursorCoords[PARTY_LAYOUT_SINGLE][gSprites[spriteId].data[0]].x;
    gSprites[spriteId].y = sPartyMenuCursorCoords[PARTY_LAYOUT_SINGLE][gSprites[spriteId].data[0]].y;


    newMenuIndex = gSprites[spriteId].data[0];
    if (gSprites[spriteId].data[0] < PARTY_SIZE)
        DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[gSprites[spriteId].data[0] * 2], newMenuIndex, 3, 1);
    else if (gSprites[spriteId].data[0] == PARTY_SIZE)
        DrawBattleTowerOkButton(2);
    else
        DrawPartyMenuCancelButton(2);

    ePartyMenu2.backgroundRedrawState = 2;

    newMenuIndex2 = gSprites[spriteId].data[0];
    AnimateSelectedPartyIcon(taskId, newMenuIndex2, 1);

    if (menuIndex != gSprites[spriteId].data[0])
        PlaySE(SE_SELECT);
}

// Selects the "OK" button in the Battle Tower party menu.
void SelectBattleTowerOKButton(u8 taskId)
{
    u8 spriteId = GetPartyMenuCursorSpriteId(taskId);

    u8 menuIndex = gSprites[spriteId].data[0];
    if (menuIndex != PARTY_SIZE)
    {
        AnimateSelectedPartyIcon(taskId, menuIndex, 0);

        if (menuIndex < PARTY_SIZE)
            DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[menuIndex * 2], menuIndex, 3, 0);
        else
            DrawPartyMenuCancelButton(1);

        gSprites[spriteId].data[1] = 0;
        gSprites[spriteId].data[0] = PARTY_SIZE;
        gSprites[spriteId].x = sPartyMenuCursorCoords[PARTY_LAYOUT_SINGLE][PARTY_SIZE].x;
        gSprites[spriteId].y = sPartyMenuCursorCoords[PARTY_LAYOUT_SINGLE][PARTY_SIZE].y;

        DrawBattleTowerOkButton(2);

        ePartyMenu2.backgroundRedrawState = 2;
        PlaySE(SE_SELECT);
    }
}

void UpdatePartyMenuCursorColumnSelection(u8 spriteId)
{
    u8 menuIndex1 = gSprites[spriteId].data[0];
    u8 menuIndex2 = gSprites[spriteId].data[1];

    if (!IsDoubleBattle())
    {
        if (menuIndex1 < 1)
        {
            if (menuIndex2 < 1)
                menuIndex2 = 1;
        }
        else
        {
            if (menuIndex2 >= 1)
                menuIndex2 = 0;
        }
    }
    else
    {
        if (menuIndex1 < 2)
        {
            if (menuIndex2 < 2)
                menuIndex2 = 2;
        }
        else
        {
            if (menuIndex2 >= 2)
                menuIndex2 = 0;
        }
    }

    gSprites[spriteId].data[1] = menuIndex2;
}

void SetPartyMenuCursorSelection(u8 taskId, u8 selection)
{
    u8 spriteId = GetPartyMenuCursorSpriteId(taskId);

    gSprites[spriteId].data[0] = selection;
    UpdatePartyMenuCursorColumnSelection(spriteId);
}

void CopyPartyMenuCursorPosition(u8 taskId, u8 destSpriteId)
{
    u8 cursorSpriteId = GetPartyMenuCursorSpriteId(taskId);

    gSprites[destSpriteId].x = gSprites[cursorSpriteId].x;
    gSprites[destSpriteId].y = gSprites[cursorSpriteId].y;
    gSprites[destSpriteId].data[0] = gSprites[cursorSpriteId].data[0];
}

u8 GetPartyMenuCursorSpriteId(u8 taskId)
{
    return gTasks[taskId].data[3] >> 8;
}

void SetPartyMenuCursorSpriteId(u8 taskId, u8 spriteId)
{
    u8 savedLowByte = gTasks[taskId].data[3];
    gTasks[taskId].data[3] = savedLowByte | (spriteId << 8);
}

u8 GetCursorSelectionMonId(u8 taskId)
{
    u8 spriteId = GetPartyMenuCursorSpriteId(taskId);
    return gSprites[spriteId].data[0];
}

void SetupDefaultPartyMenuSwitchPokemon(u8 taskId)
{
    gTasks[taskId].func = TaskDummy;
    ePartyMenu.partyMenuTaskId = taskId;

    CreateTask(HandlePartyMenuSwitchPokemonInput, 0);
    ePartyMenu.slotId = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);

    CopyPartyMenuCursorPosition(taskId, ePartyMenu.slotId);
    ePartyMenu.slotId2 = GetPartyMenuCursorSpriteId(taskId);

    PrintPartyMenuPromptText(ePartyMenu2.pmTwoMonActionPromptTextId, 0);

    DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[gSprites[ePartyMenu.slotId].data[0] * 2], gSprites[ePartyMenu.slotId].data[0], 6, 0);
    ePartyMenu2.backgroundRedrawState = 2;
}

// Handles changing the the current mon selection when choosing mons to swap places.
void ChangePartyMenuSwitchPokemonSelection(u8 taskId, s16 menuDirectionPressed)
{
    struct Sprite *sprite1 = &gSprites[ePartyMenu.slotId];
    struct Sprite *sprite2 = &gSprites[ePartyMenu.slotId2];

    ChangePartyMenuSelection(taskId, menuDirectionPressed);

    if (sprite1->data[0] != sprite2->data[0])
        DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[sprite1->data[0] * 2], sprite1->data[0], 6, 1);
    else
        DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[sprite1->data[0] * 2], sprite1->data[0], 6, 0);
}

void HandlePartyMenuSwitchPokemonInput(u8 taskId)
{
    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.partyMenuTaskId, MENU_DIR_UP);
        break;
    case DPAD_DOWN:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.partyMenuTaskId, MENU_DIR_DOWN);
        break;
    case DPAD_LEFT:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.partyMenuTaskId, MENU_DIR_LEFT);
        break;
    case DPAD_RIGHT:
        ChangePartyMenuSwitchPokemonSelection(ePartyMenu.partyMenuTaskId, MENU_DIR_RIGHT);
        break;
    }

    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].func = ePartyMenu.twoMonActionCallback;
        gTasks[taskId].func(taskId);
    }
    else if (gMain.newKeys == B_BUTTON)
    {
        PlaySE(SE_SELECT);
        CancelTwoMonAction(taskId);
    }
}

void FinishTwoMonAction(u8 taskId)
{
    DestroySprite(&gSprites[ePartyMenu.slotId]);
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);

    ePartyMenu2.backgroundRedrawState = 2;
    SwitchTaskToFollowupFunc(ePartyMenu.partyMenuTaskId);
    DestroyTask(taskId);
}

void FinishSwitchingPartyMons(u8 taskId)
{
    DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[gSprites[ePartyMenu.slotId2].data[0] * 2], gSprites[ePartyMenu.slotId2].data[0], 3, 1);
    DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[gSprites[ePartyMenu.slotId].data[0] * 2], gSprites[ePartyMenu.slotId].data[0], 3, 0);
    FinishTwoMonAction(taskId);
}

void RestoreTwoMonActionPalettes()
{
    u8 monIndex1 = gSprites[ePartyMenu.slotId].data[0];
    u8 monIndex2 = gSprites[ePartyMenu.slotId2].data[0];

    if (monIndex1 <= (PARTY_SIZE - 1))
        DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[monIndex1 * 2], monIndex1, 3, 0);
    if (monIndex2 <= (PARTY_SIZE - 1))
        DrawPartyMenuMonBackgroundWithStatus(&sPartyMenuMonBackgroundCoords[monIndex2 * 2], monIndex2, 3, 1);
}

void CancelTwoMonAction(u8 taskId)
{
    RestoreTwoMonActionPalettes();
    FinishTwoMonAction(taskId);
}

void SwitchSelectedMons(u8 taskId)
{
    u8 monIndex1 = gSprites[ePartyMenu.slotId].data[0];
    u8 monIndex2 = gSprites[ePartyMenu.slotId2].data[0];

    if (monIndex1 == monIndex2 || monIndex1 == (PARTY_SIZE + 1) || monIndex2 == (PARTY_SIZE + 1))
    {
        CancelTwoMonAction(taskId);
    }
    else
    {
        u8 firstSwitchIndex;

        ClearPartyMenuMonText(monIndex1);
        ClearPartyMenuMonText(monIndex2);

        if (monIndex1 > monIndex2)
        {
            ePartyMenu.lowerMonIndex = monIndex2;
            ePartyMenu.higherMonIndex = monIndex1;
        }
        else
        {
            ePartyMenu.lowerMonIndex = monIndex1;
            ePartyMenu.higherMonIndex = monIndex2;
        }

        ePartyMenu.lowerMonIconSpriteId = GetMonIconSpriteId(ePartyMenu.partyMenuTaskId, ePartyMenu.lowerMonIndex);
        ePartyMenu.higherMonIconSpriteId = GetMonIconSpriteId(ePartyMenu.partyMenuTaskId, ePartyMenu.higherMonIndex);

        firstSwitchIndex = ePartyMenu.lowerMonIndex;
        if (!firstSwitchIndex)
        {
            gSprites[ePartyMenu.lowerMonIconSpriteId].data[0] = -8;
            gSprites[ePartyMenu.lowerMonIconSpriteId].data[2] = -0xA8;
            ePartyMenu.lowerMonBackgroundX = firstSwitchIndex;
            ePartyMenu.higherMonBackgroundX = 11;

            gTasks[taskId].func = Task_SlideSelectedSlotsOffscreenMainAndWide;
            ePartyMenu2.backgroundRedrawState = 1;
        }
        else
        {
            gSprites[ePartyMenu.lowerMonIconSpriteId].data[0] = 8;
            gSprites[ePartyMenu.lowerMonIconSpriteId].data[2] = 0xA8;
            ePartyMenu.lowerMonBackgroundX = 11;
            ePartyMenu.higherMonBackgroundX = 11;

            gTasks[taskId].func = Task_SlideSelectedSlotsOffscreenWide;
            ePartyMenu2.backgroundRedrawState = 1;
        }

        gSprites[ePartyMenu.lowerMonIconSpriteId].callback = SpriteCB_PartyMonIconSlide;

        gSprites[ePartyMenu.higherMonIconSpriteId].data[0] = 8;
        gSprites[ePartyMenu.higherMonIconSpriteId].data[2] = 0xA8;
        gSprites[ePartyMenu.higherMonIconSpriteId].callback = SpriteCB_PartyMonIconSlide;

        gSprites[ePartyMenu.lowerMonIconSpriteId].callback(&gSprites[ePartyMenu.lowerMonIconSpriteId]);
        gSprites[ePartyMenu.higherMonIconSpriteId].callback(&gSprites[ePartyMenu.higherMonIconSpriteId]);
    }
}

void SwapValues_s16(s16 *a, s16 *b)
{
    s16 temp = *a;
    *a = *b;
    *b = temp;
}

void SwapPartyMenuMonIconPositions(void)
{
    SwapValues_s16(&gSprites[ePartyMenu.lowerMonIconSpriteId].x, &gSprites[ePartyMenu.higherMonIconSpriteId].x);
    SwapValues_s16(&gSprites[ePartyMenu.lowerMonIconSpriteId].y, &gSprites[ePartyMenu.higherMonIconSpriteId].y);
    SwapValues_s16(&gSprites[ePartyMenu.lowerMonIconSpriteId].x2, &gSprites[ePartyMenu.higherMonIconSpriteId].x2);
    SwapValues_s16(&gSprites[ePartyMenu.lowerMonIconSpriteId].data[0], &gSprites[ePartyMenu.higherMonIconSpriteId].data[0]);

    gSprites[ePartyMenu.lowerMonIconSpriteId].callback = SpriteCB_PartyMonIconSlide;
    gSprites[ePartyMenu.higherMonIconSpriteId].callback = SpriteCB_PartyMonIconSlide;
}

void AnimatePartyMenuLeftColumnSwitchBackgrounds(u8 unusedTaskId, u8 slideOnscreen)
{
    u8 higherMonBackgroundY = ((ePartyMenu.higherMonIndex - 1) * 3) + 1;

    ClearPartyMenuSmallMonBackground(ePartyMenu.lowerMonBackgroundX, 3);
    ClearPartyMenuLargeMonBackground(ePartyMenu.higherMonBackgroundX, higherMonBackgroundY);

    if (!slideOnscreen)
    {
        ePartyMenu.lowerMonBackgroundX--;
        ePartyMenu.higherMonBackgroundX++;
    }
    else
    {
        ePartyMenu.lowerMonBackgroundX++;
        ePartyMenu.higherMonBackgroundX--;
    }

    DrawPartyMenuSmallMonBackground(ePartyMenu.lowerMonBackgroundX, 3, 10);
    DrawPartyMenuLargeMonBackground(ePartyMenu.higherMonBackgroundX, higherMonBackgroundY, 0, 10);
}

void Task_SlideSelectedSlotsOffscreenMainAndWide(u8 taskId)
{
    AnimatePartyMenuLeftColumnSwitchBackgrounds(taskId, 0);

    if (ePartyMenu.lowerMonBackgroundX < -13 && ePartyMenu.higherMonBackgroundX > 32)
    {
        SwapPartyMenuMonIconPositions();
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreenMainAndWide;
    }
}

void Task_SlideSelectedSlotsOnscreenMainAndWide(u8 taskId)
{
    AnimatePartyMenuLeftColumnSwitchBackgrounds(taskId, 1);

    if (ePartyMenu.lowerMonBackgroundX == 0 && ePartyMenu.higherMonBackgroundX == 11)
        gTasks[taskId].func = Task_SwitchPartyMon;
}

void AnimatePartyMenuRightColumnSwitchBackgrounds(u8 unusedTaskId, u8 slideOnscreen)
{
    u8 lowerMonBackgroundY = ((ePartyMenu.lowerMonIndex - 1) * 3) + 1;
    u8 higherMonBackgroundY = ((ePartyMenu.higherMonIndex - 1) * 3) + 1;

    ClearPartyMenuLargeMonBackground(ePartyMenu.lowerMonBackgroundX, lowerMonBackgroundY);
    ClearPartyMenuLargeMonBackground(ePartyMenu.higherMonBackgroundX, higherMonBackgroundY);

    if (!slideOnscreen)
    {
        ePartyMenu.lowerMonBackgroundX++;
        ePartyMenu.higherMonBackgroundX++;
    }
    else
    {
        ePartyMenu.lowerMonBackgroundX--;
        ePartyMenu.higherMonBackgroundX--;
    }

    DrawPartyMenuLargeMonBackground(ePartyMenu.lowerMonBackgroundX, lowerMonBackgroundY, 0, 10);
    DrawPartyMenuLargeMonBackground(ePartyMenu.higherMonBackgroundX, higherMonBackgroundY, 0, 10);
}

void Task_SlideSelectedSlotsOffscreenWide(u8 taskId)
{
    AnimatePartyMenuRightColumnSwitchBackgrounds(taskId, 0);

    if (ePartyMenu.lowerMonBackgroundX > 32 && ePartyMenu.higherMonBackgroundX > 32)
    {
        SwapPartyMenuMonIconPositions();
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreenWide;
    }
}

void Task_SlideSelectedSlotsOnscreenWide(u8 taskId)
{
    AnimatePartyMenuRightColumnSwitchBackgrounds(taskId, 1);

    if (ePartyMenu.lowerMonBackgroundX == 11 && ePartyMenu.higherMonBackgroundX == 11)
        gTasks[taskId].func = Task_SwitchPartyMon;
}

void Task_SwitchPartyMon(u8 taskId)
{
    u8 spriteId;

    SetMonIconSpriteId(ePartyMenu.partyMenuTaskId, ePartyMenu.lowerMonIndex, ePartyMenu.higherMonIconSpriteId);
    SetMonIconSpriteId(ePartyMenu.partyMenuTaskId, ePartyMenu.higherMonIndex, ePartyMenu.lowerMonIconSpriteId);

    gSprites[ePartyMenu.lowerMonIconSpriteId].x = sPartyMenuMonIconCoords[IsDoubleBattle()][ePartyMenu.higherMonIndex].x;
    gSprites[ePartyMenu.lowerMonIconSpriteId].y = sPartyMenuMonIconCoords[IsDoubleBattle()][ePartyMenu.higherMonIndex].y;
    gSprites[ePartyMenu.lowerMonIconSpriteId].x2 = 0;
    gSprites[ePartyMenu.lowerMonIconSpriteId].y2 = 0;
    gSprites[ePartyMenu.lowerMonIconSpriteId].callback = SpriteCB_UpdatePartyMonIcon;

    gSprites[ePartyMenu.higherMonIconSpriteId].x = sPartyMenuMonIconCoords[IsDoubleBattle()][ePartyMenu.lowerMonIndex].x;
    gSprites[ePartyMenu.higherMonIconSpriteId].y = sPartyMenuMonIconCoords[IsDoubleBattle()][ePartyMenu.lowerMonIndex].y;
    gSprites[ePartyMenu.higherMonIconSpriteId].x2 = 0;
    gSprites[ePartyMenu.higherMonIconSpriteId].y2 = 0;
    gSprites[ePartyMenu.higherMonIconSpriteId].callback = SpriteCB_UpdatePartyMonIcon;

    spriteId = GetMonIconSpriteId(ePartyMenu.partyMenuTaskId, gSprites[ePartyMenu.slotId2].data[0]);
    gSprites[spriteId].callback = SpriteCB_BouncePartyMonIcon;

    SwapPartyPokemon(&gPlayerParty[ePartyMenu.lowerMonIndex], &gPlayerParty[ePartyMenu.higherMonIndex]);

    PartyMenuPrintMonLevelOrStatus(ePartyMenu.lowerMonIndex, &gPlayerParty[ePartyMenu.lowerMonIndex]);
    TryPrintPartyMenuMonNickname(ePartyMenu.lowerMonIndex, &gPlayerParty[ePartyMenu.lowerMonIndex]);
    PartyMenuTryPrintHP(ePartyMenu.lowerMonIndex, &gPlayerParty[ePartyMenu.lowerMonIndex]);
    DummyPartyMenuAfterMonHP(ePartyMenu.lowerMonIndex, &gPlayerParty[ePartyMenu.lowerMonIndex]);

    PartyMenuPrintMonLevelOrStatus(ePartyMenu.higherMonIndex, &gPlayerParty[ePartyMenu.higherMonIndex]);
    TryPrintPartyMenuMonNickname(ePartyMenu.higherMonIndex, &gPlayerParty[ePartyMenu.higherMonIndex]);
    PartyMenuTryPrintHP(ePartyMenu.higherMonIndex, &gPlayerParty[ePartyMenu.higherMonIndex]);
    DummyPartyMenuAfterMonHP(ePartyMenu.higherMonIndex, &gPlayerParty[ePartyMenu.higherMonIndex]);

    PartyMenuDrawHPBars();
    FinishSwitchingPartyMons(taskId);
}

void SpriteCB_PartyMonIconSlide(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);

    if (sprite->x2 == sprite->data[2])
    {
        sprite->data[0] *= -1;
        sprite->data[2] = 0;
        sprite->callback = SpriteCB_UpdatePartyMonIcon;
    }
    else
    {
        sprite->x2 += sprite->data[0];
    }
}

void UpdateLinkMultiBattlePartnerPartyBackgrounds(u8 taskId, u16 species1, u16 species2)
{
    const u8 *coords = &sPartyMenuMonBackgroundCoords[PARTY_LAYOUT_MULTI * PARTY_SIZE * 2];

    ClearPartyMenuSmallMonBackground(coords[2] + gTasks[taskId].data[0], coords[3]);
    ClearPartyMenuLargeMonBackground(coords[8] + gTasks[taskId].data[0], coords[9]);
    ClearPartyMenuLargeMonBackground(coords[10] + gTasks[taskId].data[0], coords[11]);

    gTasks[taskId].data[0]--;

    DrawPartyMenuSmallMonBackground(coords[2] + gTasks[taskId].data[0], coords[3], 4);

    if (species1)
        DrawPartyMenuLargeMonBackground(coords[8] + gTasks[taskId].data[0], coords[9], 0, 4);
    else
        DrawPartyMenuLargeMonBackground(coords[8] + gTasks[taskId].data[0], coords[9], 1, 4);

    if (species2)
        DrawPartyMenuLargeMonBackground(coords[10] + gTasks[taskId].data[0], coords[11], 0, 4);
    else
        DrawPartyMenuLargeMonBackground(coords[10] + gTasks[taskId].data[0], coords[11], 1, 4);
}

void StartLinkMultiBattlePartnerMonIconSlide(u8 taskId, u16 species, u8 partnerMonIndex)
{
    if (species)
    {
        u8 monIndex = partnerMonIndex + 3;
        u8 spriteId = GetMonIconSpriteId(taskId, monIndex);

        gSprites[spriteId].data[0] = -8;
        gSprites[spriteId].data[2] = gTasks[taskId].data[0] * -8;
        gSprites[spriteId].callback = SpriteCB_PartyMonIconSlide;
    }
}

void OffsetLinkMultiBattlePartnerMonIcon(u8 taskId, u8 monIndex)
{
    gSprites[GetMonIconSpriteId(taskId, monIndex)].x += 0xF0;
}

void PrintPartyMenuPromptText(u8 textId, u8 frameWidthId)
{
    if (textId != PARTY_MSG_NONE)
    {
        switch (frameWidthId)
        {
        case 0:
            Menu_DrawStdWindowFrame(0, 16, 23, DISPLAY_TILE_HEIGHT - 1);
            break;
        case 1:
            Menu_DrawStdWindowFrame(0, 16, 19, DISPLAY_TILE_HEIGHT - 1);
            break;
        case 2:
            Menu_DrawStdWindowFrame(0, 16, 22, DISPLAY_TILE_HEIGHT - 1);
            break;
        case 3:
            Menu_DrawStdWindowFrame(0, 16, 18, DISPLAY_TILE_HEIGHT - 1);
            break;
        }

        Menu_PrintText(sActionStringTable[textId], 1, 17);
    }
}

void PartyMenuEraseMsgBoxAndFrame(void)
{
    Menu_EraseWindowRect(0, 16, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
}

void ClearPartyMenuMonText(u8 monIndex)
{
    u8 left = sPartyMenuMonTextWindowCoords[IsDoubleBattle()][monIndex].left;
    u8 top = sPartyMenuMonTextWindowCoords[IsDoubleBattle()][monIndex].top;
    u8 right = sPartyMenuMonTextWindowCoords[IsDoubleBattle()][monIndex].right;
    u8 bottom = sPartyMenuMonTextWindowCoords[IsDoubleBattle()][monIndex].bottom;

    Text_EraseWindowRect(&gSharedTextWindow, left, top, right, bottom);

    CpuFastFill(0, OBJ_VRAM1 + monIndex * (32 * TILE_SIZE_4BPP), (32 * TILE_SIZE_4BPP));
}

void ClearPartyMonDescriptorStatus(u8 monIndex)
{
    u8 left = sPartyMenuDescriptorStatusWindowCoords[IsDoubleBattle()][monIndex].left;
    u8 top = sPartyMenuDescriptorStatusWindowCoords[IsDoubleBattle()][monIndex].top;
    u8 right = sPartyMenuDescriptorStatusWindowCoords[IsDoubleBattle()][monIndex].right;
    u8 bottom = sPartyMenuDescriptorStatusWindowCoords[IsDoubleBattle()][monIndex].bottom;

    Text_EraseWindowRect(&gSharedTextWindow, left, top, right, bottom);

    CpuFastFill(0, OBJ_VRAM1 + (24 * TILE_SIZE_4BPP) + monIndex * (32 * TILE_SIZE_4BPP), (8 * TILE_SIZE_4BPP));
}

bool8 LoadPartyMenuGraphics(u8 loadStep)
{
    u16 palette = RGB_WHITE;
    bool8 retVal = FALSE;

    if (loadStep < 2)
        LZDecompressVram((const u32 *)gPartyMenuMisc_Gfx, (void *)BG_VRAM);

    if (loadStep == 2 || loadStep == 0)
        LZDecompressVram((const u32 *)gPartyMenuMisc_Tilemap, (void *)(BG_VRAM + 7 * BG_SCREEN_SIZE));

    if (loadStep == 3 || loadStep == 0)
        LoadCompressedPalette(gPartyMenuMisc_Pal, BG_PLTT_ID(0), 11 * PLTT_SIZE_4BPP);

    if (loadStep == 4 || loadStep == 0)
    {
        LoadPalette(&palette, BG_PLTT_ID(0), sizeof(palette));
        LoadPalette(gFontDefaultPalette, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    }

    if (loadStep == 5 || loadStep == 0)
        LZDecompressVram((const u32 *)gPartyMenuHpBar_Gfx, (void *)(BG_VRAM + 0x6000));

    if (loadStep == 6 || loadStep == 0)
        LZDecompressVram((const u32 *)gPartyMenuOrderText_Gfx, (void *)(BG_VRAM + 0x6180));

    if (loadStep == 7 || loadStep == 0)
        LZDecompressVram(gStatusGfx_Icons, (void *)(BG_VRAM + 0x7180));

    if (loadStep == 8 || loadStep == 0)
    {
        LoadCompressedPalette(gStatusPal_Icons, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        retVal = TRUE;
    }

    return retVal;
}

static void UpdateHPBar(u8 spriteId, u16 currentHP, u16 maxHP)
{
    u8 hpBarLevel = GetHPBarLevel(currentHP, maxHP);
    u8 animNum = 0;

    if (currentHP != maxHP)
    {
        if (hpBarLevel == HP_BAR_GREEN)
            animNum = 1;
        else if (hpBarLevel == HP_BAR_YELLOW)
            animNum = 2;
        else if (hpBarLevel == HP_BAR_RED)
            animNum = 3;
        else
            animNum = 4;
    }

    SetPartyHPBarSprite(&gSprites[spriteId], animNum);
}

static void UpdatePartyMonHPBar(u8 spriteId, struct Pokemon *mon)
{
    u16 currentHP = GetMonData(mon, MON_DATA_HP);
    u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);

    UpdateHPBar(spriteId, currentHP, maxHP);
}

void CreatePartyMenuMonIcon(u8 taskId, u8 monIndex, u8 menuType, struct Pokemon *pokemon)
{
    u8 x = sPartyMenuMonIconCoords[menuType][monIndex].x;
    u8 y = sPartyMenuMonIconCoords[menuType][monIndex].y;

    u16 species2 = GetMonData(pokemon, MON_DATA_SPECIES_OR_EGG);
    u32 personality = GetMonData(pokemon, MON_DATA_PERSONALITY);

    u8 spriteId = CreateMonIcon(species2, SpriteCB_MonIcon, x, y, 5, personality);
    SetMonIconSpriteId(taskId, monIndex, spriteId);
    UpdatePartyMonHPBar(spriteId, pokemon);
}

void TryCreatePartyMenuMonIcon(u8 taskId, u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES))
    {
        if (IsLinkDoubleBattle() == TRUE)
            CreatePartyMenuMonIcon(taskId, monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            CreatePartyMenuMonIcon(taskId, monIndex, IsDoubleBattle(), pokemon);
    }
}

void CreatePartyMenuMonIcons(u8 taskId)
{
    u8 i;

    for (i = 0; i < gPlayerPartyCount; i++)
        TryCreatePartyMenuMonIcon(taskId, i, &gPlayerParty[i]);
}

void CreateMonIcon_LinkMultiBattle(u8 taskId, u8 monIndex, u8 menuType, struct MultiPartnerMenuPokemon *pokemon)
{
    u8 x = sPartyMenuMonIconCoords[menuType][monIndex].x;
    u8 y = sPartyMenuMonIconCoords[menuType][monIndex].y;

    u8 spriteId = CreateMonIcon(pokemon->species, SpriteCB_MonIcon, x, y, 5, pokemon->personality);
    SetMonIconSpriteId(taskId, monIndex, spriteId);
    UpdateHPBar(spriteId, pokemon->hp, pokemon->maxhp);
}

static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite)
{
    u8 animCmd = UpdateMonIconFrame(sprite);

    if (animCmd != 0)
    {
        if (animCmd & 1)
            sprite->y2 = -3;
        else
            sprite->y2 = 1;
    }
}

static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

void AnimateSelectedPartyIcon(u8 taskId, u8 monIndex, u8 animNum)
{
    u8 spriteId;

    if (monIndex < PARTY_SIZE)
    {
        spriteId = GetMonIconSpriteId(taskId, monIndex);
        gSprites[spriteId].y2 = 0;
        gSprites[spriteId].data[0] = 0;

        if (!animNum)
            gSprites[spriteId].callback = SpriteCB_UpdatePartyMonIcon;
        else
            gSprites[spriteId].callback = SpriteCB_BouncePartyMonIcon;
    }
}

void LoadHeldItemIcons(void)
{
    LoadSpriteSheet(&sSpriteSheet_HeldItem);
    LoadSpritePalette(&sSpritePalette_HeldItem);
}

static void SpriteCB_HeldItem(struct Sprite *sprite)
{
    u8 otherSpriteId = sprite->data[7];

    if (gSprites[otherSpriteId].invisible)
    {
        sprite->invisible = TRUE;
    }
    else
    {
        sprite->invisible = FALSE;
        sprite->x = gSprites[otherSpriteId].x + gSprites[otherSpriteId].x2;
        sprite->y = gSprites[otherSpriteId].y + gSprites[otherSpriteId].y2;
    }
}

static void CreateHeldItemSpriteForTrade(u8 spriteId, bool8 isMail)
{
    u8 subpriority = gSprites[spriteId].subpriority;
    u8 newSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 0xFA, 0xAA, subpriority - 1);

    gSprites[newSpriteId].x2 = 4;
    gSprites[newSpriteId].y2 = 10;
    gSprites[newSpriteId].callback = SpriteCB_HeldItem;
    gSprites[newSpriteId].data[7] = spriteId;

    StartSpriteAnim(&gSprites[newSpriteId], isMail);
    gSprites[newSpriteId].callback(&gSprites[newSpriteId]);
}

void DrawHeldItemIconsForTrade(u8 *partyCounts, u8 *partySpriteIds, u8 whichParty)
{
    u16 i;
    u16 heldItem;

    switch (whichParty)
    {
    case TRADE_PLAYER:
        for (i = 0; i < partyCounts[TRADE_PLAYER]; i++)
        {
            heldItem = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            if (heldItem)
                CreateHeldItemSpriteForTrade(partySpriteIds[i], ItemIsMail(heldItem));
        }
        break;
    case TRADE_PARTNER:
        for (i = 0; i < partyCounts[TRADE_PARTNER]; i++)
        {
            heldItem = GetMonData(&gEnemyParty[i], MON_DATA_HELD_ITEM);
            if (heldItem)
                CreateHeldItemSpriteForTrade(partySpriteIds[i + PARTY_SIZE], ItemIsMail(heldItem));
        }
        break;
    }
}

void CreatePartyMenuHeldItemSprites(u8 taskId)
{
    u8 i;
    u8 monIconSpriteId;
    u8 heldItemSpriteId;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            monIconSpriteId = GetMonIconSpriteId(taskId, i);
            heldItemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 0xFA, 0xAA, 4);

            gSprites[heldItemSpriteId].x2 = 4;
            gSprites[heldItemSpriteId].y2 = 10;
            gSprites[heldItemSpriteId].data[7] = monIconSpriteId;
            gSprites[monIconSpriteId].data[7] = heldItemSpriteId;

            SetHeldItemIconVisibility(taskId, i);
            gSprites[heldItemSpriteId].callback(&gSprites[heldItemSpriteId]);
        }
    }
}

void CreatePartyMonHeldItemSprite(u8 taskId, u8 monIndex, u16 item)
{
    u8 monIconSpriteId;
    u8 heldItemSpriteId;
    struct Sprite * sprites;
    struct Sprite * heldItemSprite;

    monIconSpriteId = GetMonIconSpriteId(taskId, monIndex);
    heldItemSpriteId = CreateSprite(&sSpriteTemplate_HeldItem, 0xFA, 0xAA, 4);

    sprites = gSprites;
    heldItemSprite = sprites + heldItemSpriteId;
    heldItemSprite->x2 = 4;
    heldItemSprite->y2 = 10;
    heldItemSprite->data[7] = monIconSpriteId;
    gSprites[monIconSpriteId].data[7] = heldItemSpriteId;

    if (item == ITEM_NONE)
    {
        heldItemSprite->invisible = TRUE;
    }
    else if (ItemIsMail(item))
    {
        StartSpriteAnim(heldItemSprite, 1);
        heldItemSprite->invisible = FALSE;
    }
    else
    {
        StartSpriteAnim(heldItemSprite, 0);
        heldItemSprite->invisible = FALSE;
    }

    gSprites[heldItemSpriteId].callback(&gSprites[heldItemSpriteId]);
}

void SpriteCB_UpdateHeldItemIconPosition(struct Sprite *sprite)
{
    u8 spriteId = sprite->data[7];

    sprite->x = gSprites[spriteId].x + gSprites[spriteId].x2;
    sprite->y = gSprites[spriteId].y;
}

// Soft casting of gTasks[taskId].data to u8* but big-endian.
u8 GetMonIconSpriteId(u8 taskId, u8 monIndex)
{
    switch (monIndex)
    {
    case 1:
        return gTasks[taskId].data[0];
        break;
    case 2:
        return gTasks[taskId].data[1] >> 8;
        break;
    case 3:
        return gTasks[taskId].data[1];
        break;
    case 4:
        return gTasks[taskId].data[2] >> 8;
        break;
    case 5:
        return gTasks[taskId].data[2];
        break;
    case 0:
    default:
        return gTasks[taskId].data[0] >> 8;
        break;
    }
}

void SetMonIconSpriteId(u8 taskId, u8 monIndex, u8 spriteId)
{
    switch (monIndex)
    {
    case 0:
        gTasks[taskId].data[0] = (u8)gTasks[taskId].data[0] | (spriteId << 8);
        break;
    case 1:
        gTasks[taskId].data[0] = (gTasks[taskId].data[0] & ~0xFF) | spriteId;
        break;
    case 2:
        gTasks[taskId].data[1] = (u8)gTasks[taskId].data[1] | (spriteId << 8);
        break;
    case 3:
        gTasks[taskId].data[1] = (gTasks[taskId].data[1] & ~0xFF) | spriteId;
        break;
    case 4:
        gTasks[taskId].data[2] = (u8)gTasks[taskId].data[2] | (spriteId << 8);
        break;
    case 5:
        gTasks[taskId].data[2] = (gTasks[taskId].data[2] & ~0xFF) | spriteId;
        break;
    }
}

u16 GetMonHeldItemIconSpriteId(u8 taskId, u8 monIndex)
{
    u8 spriteId = GetMonIconSpriteId(taskId, monIndex);
    u8 retVal = gSprites[spriteId].data[7];
    return retVal;
}

// #ifdef NONMATCHING (for grep)
void SetHeldItemIconVisibility(u8 taskId, u8 monIndex)
{
    u8 spriteId;
    u16 heldItem;

    spriteId = GetMonHeldItemIconSpriteId(taskId, monIndex);
    if (!GetMonData(&gPlayerParty[monIndex], MON_DATA_HELD_ITEM))
    {
        gSprites[spriteId].invisible = TRUE;
    }
    else
    {
        register struct Sprite *sprite asm("r4");
// sprite2 is required to mimic a failed optimization where r0 would have been loaded at the end of the if statement
        struct Sprite *sprite2;
        u8 animNum;
        heldItem = GetMonData(&gPlayerParty[monIndex], MON_DATA_HELD_ITEM);
        if (ItemIsMail(heldItem))
        {
            sprite = &gSprites[spriteId];
            sprite2 = sprite; // hack
            animNum = 1;
        }
        else
        {
            sprite = &gSprites[spriteId];
            sprite2 = sprite; // hack
            animNum = 0;
        }
        StartSpriteAnim(sprite2, animNum);
        sprite->invisible = FALSE;
    }
}

void PartyMenuDoPrintMonNickname(u8 monIndex, int unusedMenuLayout, const u8 *nameBuffer)
{
    CpuFastFill(0, gTileBufferPtr, (32 * TILE_SIZE_4BPP));
    Text_RenderToTileBuffer((struct WindowTemplate *)&gPartyMenuMonDataWindowTemplate, gTileBufferPtr, nameBuffer);
    CpuFastCopy(gTileBufferPtr, OBJ_VRAM1 + (monIndex * (32 * TILE_SIZE_4BPP)), (16 * TILE_SIZE_4BPP));
}

void PrintPartyMenuMonNickname(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u8 nameBuffer[12];
    GetMonNickname(pokemon, nameBuffer);
    PartyMenuDoPrintMonNickname(monIndex, menuLayout, nameBuffer);
}

void TryPrintPartyMenuMonNickname(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PrintPartyMenuMonNickname(monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            PrintPartyMenuMonNickname(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PrintPartyMenuMonNicknames(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        TryPrintPartyMenuMonNickname(i, &gPlayerParty[i]);
}

u8 *GetMonNickname(struct Pokemon *mon, u8 *dest)
{
    GetMonData(mon, MON_DATA_NICKNAME, dest);
    return StringGet_Nickname(dest);
}

void PartyMenuPutStatusTilemap(u8 monIndex, u8 menuLayout, u8 status)
{
    u8 i;
    u8 x = sPartyMenuMonTextTileCoords[menuLayout][monIndex].x - 1;
    u8 y = sPartyMenuMonTextTileCoords[menuLayout][monIndex].y + 1;
    u16 *vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    u8 statusTileOffset = status * 4;

    for (i = 0; i < 4; i++)
        vramPtr[i] = (0x18C + statusTileOffset + i) | -0x5000;
}

static void PartyMenuClearLevelStatusTilemap(u8 monIndex)
{
    u8 menuLayout;
    u8 x;
    u8 y;
    u16 *vramPtr;
    u8 i;

    if (IsLinkDoubleBattle() == TRUE)
        menuLayout = PARTY_LAYOUT_MULTI;
    else
        menuLayout = IsDoubleBattle();

    x = sPartyMenuMonTextTileCoords[menuLayout][monIndex].x - 1;
    y = sPartyMenuMonTextTileCoords[menuLayout][monIndex].y + 1;

    vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    for (i = 0; i < 4; i++)
        vramPtr[i] = 0;
}

static void PartyMenuWriteTilemap(u8 tileOffset, u8 x, u8 y)
{
    u16 *vramPtr = (u16*)(VRAM + 0xF000) + (x + y * 32);
    *vramPtr = tileOffset + 0x10C;
}

void PartyMenuDoPrintLevel(u8 monIndex, u8 menuLayout, u8 level)
{
    u8 *stringVar;
    u8 x = sPartyMenuMonTextTileCoords[menuLayout][monIndex].x;
    u8 y = sPartyMenuMonTextTileCoords[menuLayout][monIndex].y;

    PartyMenuWriteTilemap(0x40, x - 1, y + 1);

    stringVar = gStringVar1;
    stringVar[0] = EXT_CTRL_CODE_BEGIN;
    stringVar[1] = EXT_CTRL_CODE_SKIP_TO;
    stringVar[2] = 0x8;

    ConvertIntToDecimalStringSimple(&stringVar[3], level);

    CpuFastFill(0, gTileBufferPtr + (8 * TILE_SIZE_4BPP), (4 * TILE_SIZE_4BPP));
    Text_RenderToTileBuffer((struct WindowTemplate *)&gPartyMenuMonDataWindowTemplate, gTileBufferPtr, gStringVar1);
    CpuFastCopy(gTileBufferPtr + (8 * TILE_SIZE_4BPP), OBJ_VRAM1 + (16 * TILE_SIZE_4BPP) + (monIndex * (32 * TILE_SIZE_4BPP)), (4 * TILE_SIZE_4BPP));
}

void PartyMenuPrintLevel(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 level = GetMonData(pokemon, MON_DATA_LEVEL);
    PartyMenuDoPrintLevel(monIndex, menuLayout, level);
}

void PartyMenuPrintMonLevelOrStatus(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        u8 statusAndPkrs = GetMonAilment(pokemon);
        u8 menuLayout;

        if (IsLinkDoubleBattle() == TRUE)
            menuLayout = PARTY_LAYOUT_MULTI;
        else
            menuLayout = IsDoubleBattle();

        if (statusAndPkrs && statusAndPkrs != AILMENT_PKRS)
            PartyMenuPutStatusTilemap(monIndex, menuLayout, statusAndPkrs - 1);
        else
            PartyMenuPrintLevel(monIndex, menuLayout, pokemon);

        PartyMenuPrintGenderIcon(monIndex, menuLayout, pokemon);
    }
}

void PartyMenuPrintMonsLevelOrStatus(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuPrintMonLevelOrStatus(i, &gPlayerParty[i]);
}

void PartyMenuDoPrintGenderIcon(u16 species, u8 gender, u8 menuLayout, u8 monIndex, u8 *nickname)
{
    if (!ShouldHideGenderIcon(species, nickname))
    {
        u8 x = sPartyMenuMonTextTileCoords[menuLayout][monIndex].x + 3;
        u8 y = sPartyMenuMonTextTileCoords[menuLayout][monIndex].y + 1;

        switch (gender)
        {
        case MON_MALE:
            PartyMenuWriteTilemap(0x42, x, y);
            break;
        case MON_FEMALE:
            PartyMenuWriteTilemap(0x44, x, y);
            break;
        }
    }
}

void PartyMenuPrintGenderIcon(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 species2;
    u8 gender;

    GetMonNickname(pokemon, gStringVar1);
    species2 = GetMonData(pokemon, MON_DATA_SPECIES_OR_EGG);
    gender = GetMonGender(pokemon);
    PartyMenuDoPrintGenderIcon(species2, gender, menuLayout, monIndex, gStringVar1);
}

void PartyMenuDoPrintHP(u8 monIndex, u8 unusedMenuLayout, u16 currentHP, u16 maxHP)
{
    u8 *textPtr = gStringVar1;
    textPtr = AlignInt1InMenuWindow(textPtr, currentHP, 15, 1);
    textPtr[0] = CHAR_SLASH;

    AlignInt1InMenuWindow(++textPtr, maxHP, 35, 1);
    CpuFastFill(0, gTileBufferPtr + (8 * TILE_SIZE_4BPP), (8 * TILE_SIZE_4BPP));
    Text_RenderToTileBuffer((struct WindowTemplate *)&gPartyMenuMonDataWindowTemplate, gTileBufferPtr, gStringVar1);
    CpuFastCopy(gTileBufferPtr + (8 * TILE_SIZE_4BPP), OBJ_VRAM1 + (24 * TILE_SIZE_4BPP) + (monIndex * (32 * TILE_SIZE_4BPP)), (8 * TILE_SIZE_4BPP));
}

void PartyMenuPrintHP(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    PartyMenuDoPrintHP(monIndex, menuLayout, currentHP, maxHP);
}

void PartyMenuTryPrintHP(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuPrintHP(monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            PartyMenuPrintHP(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuTryPrintMonsHP(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryPrintHP(i, &gPlayerParty[i]);
}

void unref_sub_806E564(void) { }
void unref_sub_806E568(void) { }
void DummyPartyMenuAfterMonHP(u8 monIndex, struct Pokemon *pokemon) { }
void DummyPartyMenuAfterMonsHP(void) { }

void PartyMenuDoDrawHPBar(u8 monIndex, u8 menuLayout, u16 currentHP, u16 maxHP)
{
    u8 hpBarLevel;
    u16 *vramPtr;
    int var = -32768;
    struct PartyMenuHpBarInfo battleInterface;
    battleInterface.maxValue = maxHP;
    battleInterface.oldValue = currentHP;
    battleInterface.receivedValue = 0;

    hpBarLevel = GetHPBarLevel(currentHP, maxHP);
    if (hpBarLevel > HP_BAR_YELLOW)
        battleInterface.paletteNum = 4;
    if (hpBarLevel == HP_BAR_YELLOW)
        battleInterface.paletteNum = 5;
    if (hpBarLevel < HP_BAR_YELLOW)
        battleInterface.paletteNum = 6;

    battleInterface.baseTileNum = 0x100;

    vramPtr = sPartyMenuHpBarTilemapPtrs[menuLayout][monIndex];
    UpdatePartyMenuHpBar(&battleInterface, &var, vramPtr, 0);

    vramPtr -= 2;

    vramPtr[0] = 0x3109;
    vramPtr[1] = 0x310A;
    vramPtr[8] = 0x310B;
}

void PartyMenuDrawHPBar(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon)
{
    u16 currentHP = GetMonData(pokemon, MON_DATA_HP);
    u16 maxHP = GetMonData(pokemon, MON_DATA_MAX_HP);

    PartyMenuDoDrawHPBar(monIndex, menuLayout, currentHP, maxHP);
}

void PartyMenuTryDrawHPBar(u8 monIndex, struct Pokemon *pokemon)
{
    if (GetMonData(pokemon, MON_DATA_SPECIES) && !GetMonData(pokemon, MON_DATA_IS_EGG))
    {
        if (IsLinkDoubleBattle() == TRUE)
            PartyMenuDrawHPBar(monIndex, PARTY_LAYOUT_MULTI, pokemon);
        else
            PartyMenuDrawHPBar(monIndex, IsDoubleBattle(), pokemon);
    }
}

void PartyMenuDrawHPBars(void)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
        PartyMenuTryDrawHPBar(i, &gPlayerParty[i]);
}

void SwapPartyPokemon(struct Pokemon *mon1, struct Pokemon *mon2)
{
    struct Pokemon temp = *mon1;
    *mon1 = *mon2;
    *mon2 = temp;
}

void SetPartyPopupMenuOffsets(u8 menuIndex, u8 *left, u8 *top, const struct PartyPopupMenu *menu)
{
    u8 bottomOffset = (2 * menu[menuIndex].numChoices) + 2;
    u8 rightOffset = menu[menuIndex].width + 1;

    *left = DISPLAY_TILE_WIDTH - rightOffset;
    *top = DISPLAY_TILE_HEIGHT - bottomOffset;
}

void ShowPartyPopupMenu(u8 menuIndex, const struct PartyPopupMenu *menu, const struct MenuAction2 *menuActions, u8 cursorPos)
{
    u8 left;
    u8 top;

    SetPartyPopupMenuOffsets(menuIndex, &left, &top, menu);
    DrawPartyPopupMenu(left, top, menu[menuIndex].width, menu[menuIndex].numChoices, menuActions, menu[menuIndex].items);

    InitMenu(0, left + 1, top + 1, menu[menuIndex].numChoices, cursorPos, menu[menuIndex].width - 1);
}

void ClosePartyPopupMenu(u8 index, const struct PartyPopupMenu *menu)
{
    u8 left;
    u8 top;

    SetPartyPopupMenuOffsets(index, &left, &top, menu);

    Menu_EraseWindowRect(left, top, left + menu[index].width, menu[index].numChoices * 2 + top + 1);
    Menu_DestroyCursor();
}

TaskFunc PartyMenuGetPopupMenuFunc(u8 menuIndex, const struct PartyPopupMenu *menus, const struct MenuAction2 *menuActions, u8 itemIndex)
{
    u8 action = menus[menuIndex].items[itemIndex];
    return menuActions[action].func;
}

#define tKeepOpen data[0]

u8 DisplayPartyMenuMessage(const u8 *message, bool8 keepOpen)
{
    u8 taskId;

    gPartyMenuMessage_IsPrinting = TRUE;

    Menu_DrawStdWindowFrame(PARTY_MSG_WINDOW_LEFT, 14, PARTY_MSG_WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
    MenuPrintMessage(message, PARTY_MSG_WINDOW_LEFT + 1, 15);

    taskId = CreateTask(Task_PrintAndWaitForText, 1);
    gTasks[taskId].tKeepOpen = keepOpen;

    return taskId;
}

static void Task_PrintAndWaitForText(u8 taskId)
{
    if (Menu_UpdateWindowText())
    {
        gPartyMenuMessage_IsPrinting = FALSE;
        if (gTasks[taskId].tKeepOpen == FALSE)
            Menu_EraseWindowRect(PARTY_MSG_WINDOW_LEFT, 14, PARTY_MSG_WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
        DestroyTask(taskId);
    }
}

#undef tKeepOpen

void SetPartyMenuItemUseContext(u8 taskId, u16 itemId, TaskFunc callback)
{
    gPartyMenu.followupCallback = callback;
    gPartyMenu.menuTaskId = taskId;
    gPartyMenu.primarySelectedMonIndex = GetCursorSelectionMonId(taskId);
    gPartyMenu.secondarySelectedIndex = itemId;
    gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
}

bool8 PartyMenuUpdateMonHeldItem(struct Pokemon *mon, u16 item)
{
    u8 itemBytes[2];

    if (ItemIsMail(item) == TRUE)
    {
        if (GiveMailToMonByItemId(mon, item) == MAIL_NONE)
            return TRUE;
        gPartyMenuActionResult = PARTY_MENU_RESULT_WRITE_MAIL;
    }
    else
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_SUCCESS;
    }

    itemBytes[0] = item;
    itemBytes[1] = item >> 8;
    SetMonData(mon, MON_DATA_HELD_ITEM, itemBytes);
    return FALSE;
}

void PartyMenuTryGiveMonHeldItem(u8 taskId, u16 newItem, TaskFunc returnTask)
{
    u16 currentItem;

    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, newItem, returnTask);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
    gPartyMenuItemId = 0;
    if (currentItem != ITEM_NONE)
    {
        if (ItemIsMail(currentItem) == TRUE)
        {
            DisplayPartyMenuMessage(gText_RemoveMailBeforeItem, TRUE);
            CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
        }
        else
        {
            GetMonNickname(gPartyMenu.pokemon, gStringVar1);
            CopyItemName(currentItem, gStringVar2);
            StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyHoldingItemSwitch);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            CreateTask(Task_SwitchItemsYesNo, 5);
            if (ItemIsMail(newItem) == TRUE)
                gPartyMenuItemId = currentItem;
        }
    }
    else
    {
        PartyMenuUpdateMonHeldItem(gPartyMenu.pokemon, newItem);
        RemoveBagItem(newItem, 1);
        if (ItemIsMail(newItem))
        {
            gTasks[taskId].func = returnTask;
        }
        else
        {
            DisplayGiveHeldItemMessage(gPartyMenu.primarySelectedMonIndex, newItem, TRUE);
            CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
        }
    }
}

void Task_UpdateHeldItemSpriteAndResumeParent(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        SetHeldItemIconVisibility(gPartyMenu.menuTaskId, gPartyMenu.primarySelectedMonIndex);
        gTasks[gPartyMenu.menuTaskId].func = gPartyMenu.followupCallback;
        DestroyTask(taskId);
    }
}

void Task_HandleSwitchItemsYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        u16 currentItem;

        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        if (AddBagItem(currentItem, 1) == TRUE)
        {
            PartyMenuUpdateMonHeldItem(gPartyMenu.pokemon, gPartyMenu.secondarySelectedIndex);
            if (ItemIsMail(gPartyMenu.secondarySelectedIndex))
            {
                DisplayTakeHeldItemMessage(gPartyMenu.primarySelectedMonIndex, currentItem, TRUE);
            }
            else
            {
                CopyItemName(gPartyMenu.secondarySelectedIndex, gStringVar1);
                StringExpandPlaceholders(gStringVar4, gText_SwitchedPkmnItem);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
            }
        }
        else
        {
            DisplayPartyMenuMessage(gText_BagFullCouldNotRemoveItem, FALSE);
            AddBagItem(gPartyMenu.secondarySelectedIndex, 1);
        }
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
    }
    gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
}

static void Task_SwitchItemsYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleSwitchItemsYesNoInput;
    }
}

void DisplayGiveHeldItemMessage(u8 monIndex, u16 item, bool8 keepOpen)
{
    GetMonNickname(&gPlayerParty[monIndex], gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_PkmnWasGivenItem);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
}

void PartyMenuTryGiveMonMail(u8 taskId, TaskFunc func)
{
    u32 mailboxCursorSlot;
    u16 currentItem;
    struct Mail *mail;

    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, 0, func);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
    mailboxCursorSlot = eMailboxInfo.cursorPos + PARTY_SIZE;
    mail = &gSaveBlock1.mail[mailboxCursorSlot + eMailboxInfo.itemsAbove];

    if (currentItem != ITEM_NONE)
    {
        DisplayPartyMenuMessage(gText_PkmnHoldingItemCantHoldMail, TRUE);
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
    else
    {
        GiveMailToMon(gPartyMenu.pokemon, mail);
        ClearMail(mail);
        DisplayPartyMenuMessage(gText_MailTransferredFromMailbox, TRUE);
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
}

void PartyMenuTryTakeMonHeldItem(u8 taskId, TaskFunc func)
{
    u16 currentItem;

    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, 0, func);
    currentItem = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    if (currentItem == ITEM_NONE)
    {
        StringExpandPlaceholders(gStringVar4, gText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
    else
    {
        u8 itemData[2];

        itemData[0] = 0;
        itemData[1] = 0;
        if (AddBagItem(currentItem, 1) == TRUE)
        {
            if (ItemIsMail(currentItem) == TRUE)
                TakeMailFromMon(gPartyMenu.pokemon);
            DisplayTakeHeldItemMessage(gPartyMenu.primarySelectedMonIndex, currentItem, FALSE);
            SetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM, itemData);
        }
        else
        {
            DisplayPartyMenuMessage(gText_BagFullCouldNotRemoveItem, FALSE);
        }
        CreateTask(Task_UpdateHeldItemSpriteAndResumeParent, 5);
    }
}

void DisplayTakeHeldItemMessage(u8 monIndex, u16 item, bool8 keepOpen)
{
    GetMonNickname(&gPlayerParty[monIndex], gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_ReceivedItemFromPkmn);
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
}

void DoTakeMail(u8 taskId, TaskFunc func)
{
    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, 0, func);
    gPartyMenu.secondarySelectedIndex = GetMonData(gPartyMenu.pokemon, MON_DATA_HELD_ITEM);
    DisplayPartyMenuMessage(gText_SendMailToPC, TRUE);
    CreateTask(Task_SendMailToPCYesNo, 5);
}

void Task_HandleLoseMailMessageYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        if (AddBagItem(gPartyMenu.secondarySelectedIndex, 1) == TRUE)
        {
            TakeMailFromMon(gPartyMenu.pokemon);
            DisplayPartyMenuMessage(gText_MailTakenFromPkmn, FALSE);
        }
        else
        {
            DisplayPartyMenuMessage(gText_BagFullCouldNotRemoveItem, FALSE);
        }
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        Menu_EraseWindowRect(0, 14, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
}

void Task_LoseMailMessageYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleLoseMailMessageYesNoInput;
    }
}

void Task_HandleSendMailToPCYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        if (TakeMailFromMonAndSave(gPartyMenu.pokemon) != MAIL_NONE)
            DisplayPartyMenuMessage(gText_MailSentToPC, FALSE);
        else
            DisplayPartyMenuMessage(gText_PCMailboxFull, FALSE);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        DisplayPartyMenuMessage(gText_MailMessageWillBeLost, TRUE);
        gTasks[taskId].func = Task_LoseMailMessageYesNo;
    }
}

static void Task_SendMailToPCYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleSendMailToPCYesNoInput;
    }
}

u16 ItemIdToBattleMoveId(u16 item)
{
    u16 machineNumber = item - ITEM_TM_FOCUS_PUNCH;
    return sTMHMMoves[machineNumber];
}

bool8 MonKnowsMove(struct Pokemon *mon, u16 move)
{
    u8 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

void ItemUseCB_TMHM(u8 taskId, u16 itemId, TaskFunc task)
{
    PlaySE(SE_SELECT);
    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, itemId, task);
    CreateTask(Task_TryLearnTMMove, 5);
}

void Task_TryLearnTMMove(u8 taskId)
{
    GetMonNickname(gPartyMenu.pokemon, gStringVar1);
    gPartyMenu.moveToLearn = ItemIdToBattleMoveId(gPartyMenu.secondarySelectedIndex);
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.moveToLearn]);
    ePartyMenu2.pmMoveLearningFromLevelUp = FALSE;
    if (MonKnowsMove(gPartyMenu.pokemon, gPartyMenu.moveToLearn))
    {
        StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyKnows);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
    }
    else
    {
        if (
#if DEBUG
         !gIsDebugMode &&
#endif
         !CanMonLearnTMHM(gPartyMenu.pokemon, gPartyMenu.secondarySelectedIndex - (u8)ITEM_TM_FOCUS_PUNCH))
        {
            StringExpandPlaceholders(gStringVar4, gText_PkmnCantLearnMove);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndResumeParent;
        }
        else
        {
            if (GiveMoveToMon(gPartyMenu.pokemon, gPartyMenu.moveToLearn) != MON_HAS_MAX_MOVES)
            {
                Task_LearnedMove(taskId);
            }
            else
            {
                StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                gTasks[taskId].func = Task_ReplaceMoveYesNo;
            }
        }
    }
}

static void Task_LearnedMove(u8 taskId)
{
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.moveToLearn]);
    StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    AdjustFriendship(gPartyMenu.pokemon, FRIENDSHIP_EVENT_LEARN_TMHM);
    if (ePartyMenu2.pmMoveLearningFromLevelUp == FALSE && gPartyMenu.secondarySelectedIndex < ITEM_HM_CUT)
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
    gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
}

static void Task_DoLearnedMoveFanfareAfterText(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskId].func = Task_LearnNextMoveOrResumeParent;
    }
}

void Task_LearnNextMoveOrResumeParent(u8 taskId)
{
    if (IsFanfareTaskInactive())
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            SetHeldItemIconVisibility(gPartyMenu.menuTaskId, gPartyMenu.primarySelectedMonIndex);
            if (ePartyMenu2.pmMoveLearningFromLevelUp == TRUE)
            {
                Task_TryLearningNextMove(taskId);
            }
            else
            {
                gTasks[gPartyMenu.menuTaskId].func = gPartyMenu.followupCallback;
                DestroyTask(taskId);
            }
        }
    }
}

void Task_TryLearningNextMoveAfterText(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        SetHeldItemIconVisibility(gPartyMenu.menuTaskId, gPartyMenu.primarySelectedMonIndex);
        if (ePartyMenu2.pmMoveLearningFromLevelUp == TRUE)
        {
            Task_TryLearningNextMove(taskId);
        }
        else
        {
            gTasks[gPartyMenu.menuTaskId].func = gPartyMenu.followupCallback;
            DestroyTask(taskId);
        }
    }
}

static void Task_ReplaceMoveYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleReplaceMoveYesNoInput;
    }
}

static void Task_HandleReplaceMoveYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        DisplayPartyMenuMessage(gText_WhichMoveToForget, TRUE);
        gTasks[taskId].func = Task_ShowSummaryScreenToForgetMove;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        StopLearningMovePrompt(taskId);
    }
}

void Task_WaitFadeAndShowSummaryScreenToForgetMove(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        ShowSelectMovePokemonSummaryScreen(gPlayerParty, gPartyMenu.primarySelectedMonIndex, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuWhileLearningMove, gPartyMenu.moveToLearn);
        DestroyTask(taskId);
    }
}

static void Task_ShowSummaryScreenToForgetMove(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_WaitFadeAndShowSummaryScreenToForgetMove;
    }
}

void Task_DisplayPartyMenuForgotMoveMessage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 moveIndex;
        u16 move;

        gTasks[taskId].func = TaskDummy;
        SetPartyMenuItemUseContext(taskId, gSpecialVar_ItemId, Task_ExitPartyMenuToBag);
        moveIndex = GetMoveSlotToReplace();
        move = GetMonData(gPartyMenu.pokemon, MON_DATA_MOVE1 + moveIndex);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[move]);
        StringExpandPlaceholders(gStringVar4, gText_12PoofForgotMove);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        CreateTask(Task_PartyMenuReplaceMove, 5);
    }
}

static void Task_PartyMenuReplaceMove(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        RemoveMonPPBonus(gPartyMenu.pokemon, GetMoveSlotToReplace());
        SetMonMoveSlot(gPartyMenu.pokemon, gPartyMenu.moveToLearn, GetMoveSlotToReplace());
        Task_LearnedMove(taskId);
    }
}

void Task_ReturnToPartyMenuAndStopLearningMove(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].func = TaskDummy;
        SetPartyMenuItemUseContext(taskId, gSpecialVar_ItemId, Task_ExitPartyMenuToBag);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.moveToLearn]);
        StringExpandPlaceholders(gStringVar4, gText_StopLearningMove2);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        CreateTask(Task_StopLearningMoveYesNo, 5);
    }
}

static void StopLearningMovePrompt(u8 taskId)
{
    Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
    StringCopy(gStringVar2, gMoveNames[gPartyMenu.moveToLearn]);
    StringExpandPlaceholders(gStringVar4, gText_StopLearningMove2);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_StopLearningMoveYesNo;
}

static void Task_StopLearningMoveYesNo(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        DisplayYesNoMenu(23, 8, 1);
        gTasks[taskId].func = Task_HandleStopLearningMoveYesNoInput;
    }
}

static void Task_HandleStopLearningMoveYesNoInput(u8 taskId)
{
    s8 selection = Menu_ProcessInputNoWrap_();

    if (selection == 0)
    {
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.moveToLearn]);
        StringExpandPlaceholders(gStringVar4, gText_MoveNotLearned);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
    }
    else
    {
        if (selection != 1 && selection != -1)
            return;
        if (selection == -1)
            PlaySE(SE_SELECT);
        Menu_EraseWindowRect(23, 8, DISPLAY_TILE_WIDTH - 1, 13);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gPartyMenu.moveToLearn]);
        StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
    }
}

bool8 IsMoveHm(u16 move)
{
    u8 i;

    for (i = 0; i < NUM_HIDDEN_MACHINES; i++)
    {
        if (sTMHMMoves[i + NUM_TECHNICAL_MACHINES] == move)
            return TRUE;
    }

    return FALSE;
}

#define tMaxHP   data[10]
#define tStartHP data[11]
#define tHPToAdd data[12]

s16 UpdatePartyMenuHpBarAnimation(u8 taskId, struct PartyMenuHpBarInfo *barInfo, s8 hpChangeDirection)
{
    s16 *data;
    u8 hpBarLevel;
    void *vramPtr;

    data = gTasks[taskId].data;

    barInfo->maxValue = tMaxHP;
    barInfo->oldValue = tStartHP;
    barInfo->receivedValue = tHPToAdd * hpChangeDirection;
    barInfo->baseTileNum = 0x100;
    hpBarLevel = GetHPBarLevel(ePartyMenu2.pmPartyMenuHpBarValue, barInfo->maxValue);
    if (hpBarLevel > HP_BAR_YELLOW)
        barInfo->paletteNum = 4;
    if (hpBarLevel == HP_BAR_YELLOW)
        barInfo->paletteNum = 5;
    if (hpBarLevel < HP_BAR_YELLOW)
        barInfo->paletteNum = 6;
    vramPtr = sPartyMenuHpBarTilemapPtrs[IsDoubleBattle()][gPartyMenu.primarySelectedMonIndex];
    return UpdatePartyMenuHpBar(barInfo, (int *)&gPartyMenu.hpBarAnimationState, vramPtr, 0);
}

void Task_AnimatePartyMenuHpRestore(u8 taskId)
{
    struct PartyMenuHpBarInfo barInfo;
    u16 hp;

    ePartyMenu2.pmPartyMenuHpBarValue = UpdatePartyMenuHpBarAnimation(taskId, &barInfo, -1);
    if (ePartyMenu2.pmPartyMenuHpBarValue == -1)
    {
        gPartyMenu.hpBarAnimationState = 0;
        if (-barInfo.receivedValue + barInfo.oldValue > barInfo.maxValue)
            hp = barInfo.maxValue - barInfo.oldValue;
        else
            hp = -barInfo.receivedValue;
        gBattleMoveDamage = -hp;
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, hp, STR_CONV_MODE_LEFT_ALIGN, 3);
        if (gTasks[taskId].data[14] == 0)
            StringExpandPlaceholders(gStringVar4, gText_PkmnHPRestoredByVar2);
        else
            StringExpandPlaceholders(gStringVar4, gText_PkmnRegainhedHealth);
        UpdatePartyMonHPBar(GetMonIconSpriteId(gPartyMenu.menuTaskId, gPartyMenu.primarySelectedMonIndex), gPartyMenu.pokemon);
        DrawPartyMenuMonBackgroundAt(&sPartyMenuMonBackgroundCoords[IsDoubleBattle() * (PARTY_SIZE * 2) + gPartyMenu.primarySelectedMonIndex * 2], 7);
        ePartyMenu2.backgroundRedrawState = 2;
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        hp += barInfo.oldValue;
        SetMonData(gPartyMenu.pokemon, MON_DATA_HP, &hp);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        HandleBattleLowHpMusicChange();
        gTasks[taskId].func = Task_WaitForPartyMenuMessageThenFollowup;
    }
    else
    {
        PartyMenuDoPrintHP(gPartyMenu.primarySelectedMonIndex, IsDoubleBattle(), ePartyMenu2.pmPartyMenuHpBarValue, barInfo.maxValue);
    }
}

void Task_SoftboiledReduceUserHp(u8 taskId)
{
    struct PartyMenuHpBarInfo barInfo;

    ePartyMenu2.pmPartyMenuHpBarValue = UpdatePartyMenuHpBarAnimation(taskId, &barInfo, 1);
    if (ePartyMenu2.pmPartyMenuHpBarValue == -1)
    {
        PlaySE(SE_USE_ITEM);
        gPartyMenu.hpBarAnimationState = 0;
        gTasks[taskId].tStartHP -= gTasks[taskId].tHPToAdd;
        SetMonData(gPartyMenu.pokemon, MON_DATA_HP, &gTasks[taskId].tStartHP);
        UpdatePartyMonHPBar(GetMonIconSpriteId(gPartyMenu.menuTaskId, ePartyMenu.slotId), gPartyMenu.pokemon);
        gPartyMenu.primarySelectedMonIndex = gSprites[ePartyMenu.slotId2].data[0];
        gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
        gTasks[taskId].tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
        gTasks[taskId].tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
        gPartyMenu.hpBarAnimationState = -32768;
        gPartyMenu.afterHpAnimationCallback = gPartyMenu.followupCallback;
        gTasks[taskId].func = Task_AnimatePartyMenuHpRestore;
        ePartyMenu2.pmPartyMenuHpBarValue = gTasks[taskId].tStartHP;
    }
    else
    {
        PartyMenuDoPrintHP(gPartyMenu.primarySelectedMonIndex, IsDoubleBattle(), ePartyMenu2.pmPartyMenuHpBarValue, barInfo.maxValue);
    }
}

void Task_WaitForPartyMenuMessage(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        gTasks[gPartyMenu.menuTaskId].func = gPartyMenu.followupCallback;
        DestroyTask(taskId);
    }
}

void Task_WaitForPartyMenuMessageThenFollowup(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
    {
        gTasks[gPartyMenu.menuTaskId].func = gPartyMenu.afterHpAnimationCallback;
        DestroyTask(taskId);
    }
}

static bool8 IsHPRecoveryItem(u16 item)
{
    const u8 *itemEffect;

    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];

    if (itemEffect[4] & ITEM4_HEAL_HP)
        return TRUE;
    else
        return FALSE;
}

void PartyMenuUpdateLevelOrStatus(struct Pokemon *pkmn, u8 monIndex)
{
    PartyMenuClearLevelStatusTilemap(monIndex);
    PartyMenuPrintMonLevelOrStatus(monIndex, pkmn);
}

static void GetMedicineItemEffectMessage(u16 item)
{
    switch (GetItemEffectType(item))
    {
    case ITEM_EFFECT_CURE_POISON:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCuredOfPoison);
        break;
    case ITEM_EFFECT_CURE_SLEEP:
        StringExpandPlaceholders(gStringVar4, gText_PkmnWokeUp2);
        break;
    case ITEM_EFFECT_CURE_BURN:
        StringExpandPlaceholders(gStringVar4, gText_PkmnBurnHealed);
        break;
    case ITEM_EFFECT_CURE_FREEZE:
        StringExpandPlaceholders(gStringVar4, gText_PkmnThawedOut);
        break;
    case ITEM_EFFECT_CURE_PARALYSIS:
        StringExpandPlaceholders(gStringVar4, gText_PkmnCuredOfParalysis);
        break;
    case ITEM_EFFECT_CURE_CONFUSION:
        StringExpandPlaceholders(gStringVar4, gText_PkmnSnappedOutOfConfusion);
        break;
    case ITEM_EFFECT_CURE_INFATUATION:
        StringExpandPlaceholders(gStringVar4, gText_PkmnGotOverInfatuation);
        break;
    case ITEM_EFFECT_CURE_ALL_STATUS:
        StringExpandPlaceholders(gStringVar4, gText_PkmnBecameHealthy);
        break;
    case ITEM_EFFECT_HP_EV:
        StringCopy(gStringVar2, gText_HP3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_ATK_EV:
        StringCopy(gStringVar2, gText_Attack3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_DEF_EV:
        StringCopy(gStringVar2, gText_Defense3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPEED_EV:
        StringCopy(gStringVar2, gText_Speed2);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPATK_EV:
        StringCopy(gStringVar2, gText_SpAtk3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_SPDEF_EV:
        StringCopy(gStringVar2, gText_SpDef3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnBaseVar2StatIncreased);
        break;
    case ITEM_EFFECT_PP_UP:
    case ITEM_EFFECT_PP_MAX:
        StringExpandPlaceholders(gStringVar4, gText_MovesPPIncreased);
        break;
    case ITEM_EFFECT_HEAL_PP:
        StringExpandPlaceholders(gStringVar4, gText_PPWasRestored);
        break;
    default:
        StringExpandPlaceholders(gStringVar4, gText_WontHaveEffect);
        break;
    }
}

bool8 IsMedicineIneffective(struct Pokemon *pkmn, u16 item)
{
    if (GetItemEffectType(item) == ITEM_EFFECT_HP_EV
     && GetMonData(pkmn, MON_DATA_SPECIES) == SPECIES_SHEDINJA)
        return TRUE;
    else
        return FALSE;
}

bool8 ExecuteTableBasedItemEffect_(u8 partyMonIndex, u16 item, u8 monMoveIndex)
{
    if (gMain.inBattle)
        return ExecuteTableBasedItemEffect(&gPlayerParty[partyMonIndex], item, GetPartyIdFromBattleSlot(partyMonIndex), monMoveIndex);
    else
        return ExecuteTableBasedItemEffect(&gPlayerParty[partyMonIndex], item, partyMonIndex, monMoveIndex);
}

void ItemUseCB_Medicine(u8 taskId, u16 itemId, TaskFunc task)
{
    u8 itemEffectTaskId;
    bool8 canHeal = FALSE;
    bool8 cannotUse;

    gTasks[taskId].func = TaskDummy;
    itemEffectTaskId = CreateTask(TaskDummy, 5);
    SetPartyMenuItemUseContext(taskId, itemId, task);
    if (!IsMedicineIneffective(gPartyMenu.pokemon, itemId))
    {
        canHeal = IsHPRecoveryItem(itemId);
        if (canHeal == TRUE)
        {
            gTasks[itemEffectTaskId].tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
            gTasks[itemEffectTaskId].tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
            if (gTasks[itemEffectTaskId].tMaxHP == gTasks[itemEffectTaskId].tStartHP)
            {
                canHeal = FALSE;
                gTasks[itemEffectTaskId].tMaxHP = 0;
                gTasks[itemEffectTaskId].tStartHP = 0;
            }
        }
        cannotUse = ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, itemId, 0);
    }
    else
    {
        cannotUse = TRUE;
    }

    if (cannotUse)
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        gTasks[itemEffectTaskId].func = Task_WaitForPartyMenuMessage;
    }
    else
    {
        u8 statusAndPkrs;

        gPartyMenuActionResult = PARTY_MENU_RESULT_SUCCESS;
        if (!IsBlueYellowRedFlute(itemId))
            PlaySE(SE_USE_ITEM);
        else
            PlaySE(SE_GLASS_FLUTE);
        statusAndPkrs = GetMonAilment(gPartyMenu.pokemon);
        if (statusAndPkrs == AILMENT_PKRS || statusAndPkrs == AILMENT_NONE)
            PartyMenuUpdateLevelOrStatus(gPartyMenu.pokemon, gPartyMenu.primarySelectedMonIndex);
        if (canHeal == TRUE)
        {
            gTasks[itemEffectTaskId].tHPToAdd = GetMonData(gPartyMenu.pokemon, MON_DATA_HP) - gTasks[itemEffectTaskId].tStartHP;
            gPartyMenu.hpBarAnimationState = -32768;
            if (gTasks[itemEffectTaskId].tStartHP == 0)
                gTasks[itemEffectTaskId].data[14] = 1;
            else
                gTasks[itemEffectTaskId].data[14] = 0;
            gPartyMenu.afterHpAnimationCallback = gPartyMenu.followupCallback;
            gTasks[itemEffectTaskId].func = Task_AnimatePartyMenuHpRestore;
            ePartyMenu2.pmPartyMenuHpBarValue = gTasks[itemEffectTaskId].tStartHP;
        }
        else
        {
            GetMonNickname(gPartyMenu.pokemon, gStringVar1);
            if (!IsBlueYellowRedFlute(itemId))
                RemoveBagItem(itemId, 1);
            GetMedicineItemEffectMessage(itemId);
            TryPrintPartyMenuMonNickname(gPartyMenu.primarySelectedMonIndex, gPartyMenu.pokemon);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            gTasks[itemEffectTaskId].func = Task_WaitForPartyMenuMessage;
        }
    }
}

bool8 IsBlueYellowRedFlute(u16 item)
{
    if (item == ITEM_BLUE_FLUTE
     || item == ITEM_RED_FLUTE
     || item == ITEM_YELLOW_FLUTE)
        return TRUE;
    else
        return FALSE;
}

void ItemUseCB_SacredAsh(u8 taskId, u16 itemId, TaskFunc task)
{
    gPartyMenu.followupCallback = task;
    gPartyMenu.menuTaskId = taskId;
    gPartyMenu.secondarySelectedIndex = itemId;
    gPartyMenu.primarySelectedMonIndex = 0;
    gPartyMenu.afterHpAnimationCallback = Task_SacredAshLoop;
    ePartyMenu2.pmSacredAshRestoreInProgress = 0;
    ePartyMenu2.pmSacredAshHadEffect = FALSE;
    UseSacredAsh(taskId);
}

static void UseSacredAsh(u8 taskId)
{
    u8 taskId2;

    gTasks[taskId].func = TaskDummy;
    if (GetMonData(&gPlayerParty[gPartyMenu.primarySelectedMonIndex], MON_DATA_SPECIES) == SPECIES_NONE)
    {
        gTasks[taskId].func = Task_SacredAshLoop;
    }
    else
    {
        s16 *data;

        taskId2 = CreateTask(TaskDummy, 5);
        data = gTasks[taskId2].data;
        gPartyMenu.pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
        tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
        tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
        if (ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, gPartyMenu.secondarySelectedIndex, 0))
        {
            DestroyTask(taskId2);
            gTasks[taskId].func = Task_SacredAshLoop;
        }
        else
        {
            gPartyMenuActionResult = PARTY_MENU_RESULT_SUCCESS;
            Menu_EraseWindowRect(PARTY_MSG_WINDOW_LEFT, 14, PARTY_MSG_WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
            PlaySE(SE_USE_ITEM);
            PartyMenuUpdateLevelOrStatus(gPartyMenu.pokemon, gPartyMenu.primarySelectedMonIndex);
            DrawPartyMenuMonBackgroundAt(&sPartyMenuMonBackgroundCoords[IsDoubleBattle() * (PARTY_SIZE * 2) + gPartyMenu.primarySelectedMonIndex * 2], 9);
            ePartyMenu2.backgroundRedrawState = 2;
            tHPToAdd = GetMonData(gPartyMenu.pokemon, MON_DATA_HP) - tStartHP;
            data[14] = 1;
            ePartyMenu2.pmSacredAshRestoreInProgress = 1;
            ePartyMenu2.pmSacredAshHadEffect = TRUE;
            ePartyMenu2.pmPartyMenuHpBarValue = tStartHP;
            gPartyMenu.hpBarAnimationState = -32768;
            gTasks[taskId2].func = Task_AnimatePartyMenuHpRestore;
        }
    }
}

static void Task_SacredAshLoop(u8 taskId)
{
    if (ePartyMenu2.pmSacredAshRestoreInProgress == 1)
    {
        AddBagItem(gPartyMenu.secondarySelectedIndex, 1);
        if (GetMonData(&gPlayerParty[gPartyMenu.primarySelectedMonIndex], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            DrawPartyMenuMonBackgroundAt(&sPartyMenuMonBackgroundCoords[IsDoubleBattle() * (PARTY_SIZE * 2) + gPartyMenu.primarySelectedMonIndex * 2], 3);
            ePartyMenu2.backgroundRedrawState = 2;
        }
        ePartyMenu2.pmSacredAshRestoreInProgress = 0;
    }
    gPartyMenu.primarySelectedMonIndex++;
    if (gPartyMenu.primarySelectedMonIndex == PARTY_SIZE)
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
        if (ePartyMenu2.pmSacredAshHadEffect == FALSE)
        {
            gTasks[taskId].func = TaskDummy;
            DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
            CreateTask(Task_WaitForPartyMenuMessage, 8);
        }
        else
        {
            RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
            gTasks[taskId].func = gPartyMenu.followupCallback;
        }
        gMonMenuSelection = 0;
    }
    else
    {
        UseSacredAsh(taskId);
    }
}

#undef tMaxHP
#undef tStartHP
#undef tHPToAdd

void ShowMoveSelectWindow(u8 partyMonIndex)
{
    u8 moveCount;
    u8 i;

    moveCount = 0;
    Menu_DrawStdWindowFrame(19, 10, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = GetMonData(&gPlayerParty[partyMonIndex], MON_DATA_MOVE1 + i);

        Menu_PrintText(gMoveNames[move], 20, i * 2 + 11);
        if (move != MOVE_NONE)
            moveCount++;
    }
    InitMenu(0, 20, 11, moveCount, 0, 9);
}

void Task_HandleWhichMoveInput(u8 taskId)
{
    if (JOY_NEW(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        sPartyMenuPPItemMoveMenuCallbacks[0](taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sPartyMenuPPItemMoveMenuCallbacks[1](taskId);
    }
}

void ItemUseCB_PPRecovery(u8 taskId, u16 itemId, TaskFunc task)
{
    const u8 *itemEffect;
    u8 taskId2;

    if (itemId == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[itemId - ITEM_POTION];
    gTasks[taskId].func = TaskDummy;
    taskId2 = CreateTask(TaskDummy, 5);
    SetPartyMenuItemUseContext(taskId, itemId, task);
    if (!(itemEffect[4] & ITEM4_HEAL_PP_ONE))
    {
        gTasks[taskId2].data[11] = 0;
        TryUsePPItem(taskId2);
    }
    else
    {
        PlaySE(SE_SELECT);
        PrintPartyMenuPromptText(PARTY_MSG_RESTORE_WHICH_MOVE, 3);
        ShowMoveSelectWindow(gPartyMenu.primarySelectedMonIndex);
        gTasks[taskId2].func = Task_HandleWhichMoveInput;
        gMain.newKeys = 0;
    }
}

void SetSelectedMoveForPPItem(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(19, 10, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    PartyMenuEraseMsgBoxAndFrame();
    gTasks[taskId].data[11] = Menu_GetCursorPos();
    TryUsePPItem(taskId);
}

void ReturnToUseOnWhichMon(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(19, 10, DISPLAY_TILE_WIDTH - 1, DISPLAY_TILE_HEIGHT - 1);
    if (gMain.inBattle)
        gTasks[gPartyMenu.menuTaskId].func = HandleBattlePartyMenu;
    else
        gTasks[gPartyMenu.menuTaskId].func = Task_HandlePartyMenuItemUseInput;
    PrintPartyMenuPromptText(PARTY_MSG_USE_ON_WHICH_MON, 0);
    DestroyTask(taskId);
}

static void TryUsePPItem(u8 taskId)
{
    u16 move = MOVE_NONE;

    if (ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, gPartyMenu.secondarySelectedIndex, gTasks[taskId].data[11]))
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
    }
    else
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_SUCCESS;
        PlaySE(SE_USE_ITEM);
        RemoveBagItem(gPartyMenu.secondarySelectedIndex, 1);
        move = GetMonData(gPartyMenu.pokemon, MON_DATA_MOVE1 + gTasks[taskId].data[11]);
        StringCopy(gStringVar1, gMoveNames[move]);
        GetMedicineItemEffectMessage(gPartyMenu.secondarySelectedIndex);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
    }
    gTasks[taskId].func = Task_WaitForPartyMenuMessage;
}

void ItemUseCB_PPUp(u8 taskId, u16 itemId, TaskFunc task)
{
    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, itemId, task);
    PlaySE(SE_SELECT);
    PrintPartyMenuPromptText(PARTY_MSG_BOOST_PP_WHICH_MOVE, 3);
    ShowMoveSelectWindow(gPartyMenu.primarySelectedMonIndex);
    CreateTask(Task_HandleWhichMoveInput, 5);
    gMain.newKeys = 0;
}

static const u8 *const sStatNames[] =
{
    gText_HP4,
    gText_Attack3,
    gText_Defense3,
    gText_SpAtk4,
    gText_SpDef4,
    gText_Speed2,
};

static const u8 sStatDataTypes[] =
{
    MON_DATA_MAX_HP,
    MON_DATA_ATK,
    MON_DATA_DEF,
    MON_DATA_SPATK,
    MON_DATA_SPDEF,
    MON_DATA_SPEED,
};

#if DEBUG

const u8 gDebugEnigmaBerryItemEffect[] = {0x40, 0, 0, 0, 0x44, 0, 0xFF, 0, 0, 0};

const u8 gDebugText_ExecutionCountAndTime[] = _(
    "{STR_VAR_1}かい　じっこう\n"
    "{STR_VAR_2}たんいじかん　しょうひ");

#endif

void ItemUseCB_RareCandy(u8 taskId, u16 itemId, TaskFunc task)
{
    u8 i;
    bool8 noEffect;

    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, itemId, task);

    if (GetMonData(gPartyMenu.pokemon, MON_DATA_LEVEL) != MAX_LEVEL)
    {
        for (i = 0; i < NUM_STATS; i++)
            ePartyMenu2.pmStatGrowths[i] = GetMonData(gPartyMenu.pokemon, sStatDataTypes[i]);
        noEffect = ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, itemId, 0);
    }
    else
        noEffect = TRUE;

    if (noEffect)
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
        PlaySE(SE_SELECT);
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        CreateTask(Task_WaitForPartyMenuMessage, 5);
    }
    else
    {
        u8 level;

        gPartyMenuActionResult = PARTY_MENU_RESULT_SUCCESS;
        PlayFanfareByFanfareNum(FANFARE_LEVEL_UP);
        UpdateMonDisplayInfoAfterRareCandy(gPartyMenu.primarySelectedMonIndex, gPartyMenu.pokemon);
        RemoveBagItem(itemId, 1);
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        level = GetMonData(gPartyMenu.pokemon, MON_DATA_LEVEL);
        ConvertIntToDecimalStringN(gStringVar2, level, STR_CONV_MODE_LEFT_ALIGN, 3);
        StringExpandPlaceholders(gStringVar4, gText_PkmnElevatedToLvVar2);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        CreateTask(Task_DisplayLevelUpStatsPg1, 5);
    }
}

static void Task_DisplayLevelUpStatsPg1(u8 taskId)
{
    if (WaitFanfare(0) && gPartyMenuMessage_IsPrinting == FALSE)
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            DisplayLevelUpStatsPg1(taskId);
            gTasks[taskId].func = Task_DisplayLevelUpStatsPg2;
        }
    }
}

static void Task_DisplayLevelUpStatsPg2(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DisplayLevelUpStatsPg2(taskId);
        gTasks[taskId].func = Task_TryLearnNewMoves;
    }
}

static void DisplayLevelUpStatsPg1(u8 taskId)
{
    u8 i;

    Menu_DrawStdWindowFrame(11, 0, DISPLAY_TILE_WIDTH - 1, 7);

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 x;
        u8 y;
        u32 stat;
#if GERMAN
        u8 *ptr;
#endif

        stat = GetMonData(gPartyMenu.pokemon, sStatDataTypes[i]);

        ePartyMenu2.pmStatGrowths[i + NUM_STATS] = stat;
        ePartyMenu2.pmStatGrowths[i] = stat - ePartyMenu2.pmStatGrowths[i];

        x = (i / 3) * 9 + 11;
        y = ((i % 3) << 1) + 1;

#if GERMAN
        ptr = StringCopy(gStringVar1, sStatNames[i]);
        *ptr++ = EXT_CTRL_CODE_BEGIN;
        *ptr++ = EXT_CTRL_CODE_CLEAR_TO;
        *ptr++ = 0x2E;
        ptr = StringCopy(ptr, gText_PlusSymbol);
        *ptr++ = EXT_CTRL_CODE_BEGIN;
        *ptr++ = EXT_CTRL_CODE_CLEAR_TO;
        *ptr++ = 0x34;
        ConvertIntToDecimalStringN(ptr, ePartyMenu2.pmStatGrowths[i], STR_CONV_MODE_RIGHT_ALIGN, 2);
        Menu_PrintText(gStringVar1, x + 1, y);
#else
        Menu_PrintTextPixelCoords(sStatNames[i], (x + 1) * TILE_WIDTH, y * TILE_HEIGHT, 1);
        if (i == 2)
            Menu_PrintTextPixelCoords(gText_PlusSymbol, (x + 6) * TILE_WIDTH + 6, y * TILE_HEIGHT, 0);
        else
            Menu_PrintTextPixelCoords(gText_PlusSymbol, (x + 6) * TILE_WIDTH + 6, y * TILE_HEIGHT, 1);
        gStringVar1[0] = EXT_CTRL_CODE_BEGIN;
        gStringVar1[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        gStringVar1[2] = 0x06;
        ConvertIntToDecimalStringN(gStringVar1 + 3, ePartyMenu2.pmStatGrowths[i], STR_CONV_MODE_RIGHT_ALIGN, 2);
        Menu_PrintTextPixelCoords(gStringVar1, (x + 6) * TILE_WIDTH + 12, y * TILE_HEIGHT, 0);
#endif
    }
}

static void DisplayLevelUpStatsPg2(u8 taskId)
{
    u8 i;

    for (i = 0; i < NUM_STATS; i++)
    {
        u8 x;
        u8 y;
        u32 stat;
        u32 newStatIndex;

        stat = GetMonData(gPartyMenu.pokemon, sStatDataTypes[i]);
        newStatIndex = i + NUM_STATS;
        ePartyMenu2.pmStatGrowths[newStatIndex] = stat;

        x = ((i / 3) * 9) + 11;
        y = ((i % 3) << 1) + 1;

        gStringVar1[0] = EXT_CTRL_CODE_BEGIN;
        gStringVar1[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        gStringVar1[2] = 0x06;

        ConvertIntToDecimalStringN(gStringVar1 + 3, ePartyMenu2.pmStatGrowths[newStatIndex], STR_CONV_MODE_RIGHT_ALIGN, 3);
        Menu_PrintTextPixelCoords(gStringVar1, (x + 6) * TILE_WIDTH + 6, y * TILE_HEIGHT, 0);
    }
}

static void UpdateMonDisplayInfoAfterRareCandy(u8 monIndex, struct Pokemon *pokemon)
{
    u8 statusAndPkrs = GetMonAilment(pokemon);
    u8 icon;

    if (statusAndPkrs == AILMENT_NONE || statusAndPkrs == AILMENT_PKRS)
        PartyMenuUpdateLevelOrStatus(pokemon, monIndex);

    PartyMenuDoPrintHP(monIndex, IsDoubleBattle(), GetMonData(pokemon, MON_DATA_HP), GetMonData(pokemon, MON_DATA_MAX_HP));
    PartyMenuTryDrawHPBar(monIndex, pokemon);

    icon = GetMonIconSpriteId(gPartyMenu.menuTaskId, monIndex);
    UpdatePartyMonHPBar(icon, pokemon);

    DrawPartyMenuMonBackgroundAt(&sPartyMenuMonBackgroundCoords[IsDoubleBattle() * (PARTY_SIZE * 2) + monIndex * 2], 7);
    ePartyMenu2.backgroundRedrawState = 2;
}

static void Task_TryLearnNewMoves(u8 taskId)
{
    if (WaitFanfare(0))
    {
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            u16 learnedMove;
            u16 evolutionSpecies;

            Menu_EraseWindowRect(11, 0, DISPLAY_TILE_WIDTH - 1, 7);

            learnedMove = MonTryLearningNewMove(gPartyMenu.pokemon, TRUE);
            ePartyMenu2.pmMoveLearningFromLevelUp = TRUE;

            switch (learnedMove)
            {
            case MOVE_NONE:
                // No move is learned.
                evolutionSpecies = GetEvolutionTargetSpecies(gPartyMenu.pokemon, EVO_MODE_NORMAL, ITEM_NONE);
                if (evolutionSpecies != SPECIES_NONE)
                {
                    gCB2_AfterEvolution = CB2_BagMenuFromStartMenu;
                    BeginEvolutionScene(gPartyMenu.pokemon, evolutionSpecies, TRUE, gPartyMenu.primarySelectedMonIndex);
                    DestroyTask(taskId);
                }
                else
                {
                    Task_FinishPartyMenuMoveLearning(taskId);
                }
                break;
            case MON_HAS_MAX_MOVES:
                // Mon already knows 4 moves.
                GetMonNickname(gPartyMenu.pokemon, gStringVar1);
                StringCopy(gStringVar2, gMoveNames[gMoveToLearn]);

                StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
                DisplayPartyMenuMessage(gStringVar4, TRUE);

                gPartyMenu.moveToLearn = gMoveToLearn;
                gTasks[taskId].func = Task_ReplaceMoveYesNo;
                break;
            case MON_ALREADY_KNOWS_MOVE:
                // Move was already known by the mon.
                gTasks[taskId].func = Task_TryLearningNextMove;
                break;
            default:
                // Mon automatically learned a move because it knew less than four moves.
                GetMonNickname(gPartyMenu.pokemon, gStringVar1);
                StringCopy(gStringVar2, gMoveNames[learnedMove]);

                StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
                DisplayPartyMenuMessage(gStringVar4, TRUE);

                gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
                break;
            }
        }
    }
}

static void Task_TryLearningNextMove(u8 taskId)
{
    u16 learnedMove;
    u16 evolutionSpecies;

    learnedMove = MonTryLearningNewMove(gPartyMenu.pokemon, FALSE);
    switch (learnedMove)
    {
    case MOVE_NONE:
        // No move is learned.
        evolutionSpecies = GetEvolutionTargetSpecies(gPartyMenu.pokemon, EVO_MODE_NORMAL, ITEM_NONE);
        if (evolutionSpecies != SPECIES_NONE)
        {
            gCB2_AfterEvolution = CB2_BagMenuFromStartMenu;
            BeginEvolutionScene(gPartyMenu.pokemon, evolutionSpecies, TRUE, gPartyMenu.primarySelectedMonIndex);
            DestroyTask(taskId);
        }
        else
        {
            Task_FinishPartyMenuMoveLearning(taskId);
        }
        break;
    case MON_HAS_MAX_MOVES:
        // Mon already knows 4 moves.
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[gMoveToLearn]);

        StringExpandPlaceholders(gStringVar4, gText_PkmnNeedsToReplaceMove);
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        gPartyMenu.moveToLearn = gMoveToLearn;
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
        break;
    case MON_ALREADY_KNOWS_MOVE:
        // Move was already known by the mon. Go on the the next move to be learned.
        Task_TryLearningNextMove(taskId);
        break;
    default:
        // Mon automatically learned a move because it knew less than four moves.
        GetMonNickname(gPartyMenu.pokemon, gStringVar1);
        StringCopy(gStringVar2, gMoveNames[learnedMove]);

        StringExpandPlaceholders(gStringVar4, gText_PkmnLearnedMove3);
        DisplayPartyMenuMessage(gStringVar4, TRUE);

        gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
        break;
    }
}

static void Task_FinishPartyMenuMoveLearning(u8 taskId)
{
    gTasks[gPartyMenu.menuTaskId].func = gPartyMenu.followupCallback;
    DestroyTask(taskId);
}

void ItemUseCB_EvolutionStone(u8 taskId, u16 evolutionStoneItem, TaskFunc task)
{
    PlaySE(SE_SELECT);

    gTasks[taskId].func = TaskDummy;
    SetPartyMenuItemUseContext(taskId, evolutionStoneItem, task);

    gCB2_AfterEvolution = CB2_BagMenuFromStartMenu;

    if (ExecuteTableBasedItemEffect_(gPartyMenu.primarySelectedMonIndex, evolutionStoneItem, 0))
    {
        gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);

        CreateTask(Task_WaitForPartyMenuMessage, 5);
    }
    else
    {
        RemoveBagItem(evolutionStoneItem, 1);
    }
}

u8 GetItemEffectType(u16 item)
{
    const u8 *itemEffect;
    u32 statusCure;

#ifdef UBFIX
    // Enforces that the item ID is within the bounds of gItemEffectTable.
    // In the retail ROM, the otherwise situation will never arise.
    // Nevertheless, GameFreak added this sanity check in FireRed.
    if (!ITEM_HAS_EFFECT(item))
        return ITEM_EFFECT_NONE;
#endif

    // Read the item's effect properties.
    if (item == ITEM_ENIGMA_BERRY)
        itemEffect = gSaveBlock1.enigmaBerry.itemEffect;
    else
        itemEffect = gItemEffectTable[item - ITEM_POTION];

    if ((itemEffect[0] & (ITEM0_DIRE_HIT | ITEM0_X_ATTACK)) || itemEffect[1] || itemEffect[2] || (itemEffect[3] & ITEM3_GUARD_SPEC))
        return ITEM_EFFECT_X_ITEM;
    else if (itemEffect[0] & ITEM0_SACRED_ASH)
        return ITEM_EFFECT_SACRED_ASH;
    else if (itemEffect[3] & ITEM3_LEVEL_UP)
        return ITEM_EFFECT_RAISE_LEVEL;

    statusCure = itemEffect[3] & ITEM3_STATUS_ALL;
    if (statusCure || (itemEffect[0] >> 7))
    {
        if (statusCure == ITEM3_SLEEP)
            return ITEM_EFFECT_CURE_SLEEP;
        else if (statusCure == ITEM3_POISON)
            return ITEM_EFFECT_CURE_POISON;
        else if (statusCure == ITEM3_BURN)
            return ITEM_EFFECT_CURE_BURN;
        else if (statusCure == ITEM3_FREEZE)
            return ITEM_EFFECT_CURE_FREEZE;
        else if (statusCure == ITEM3_PARALYSIS)
            return ITEM_EFFECT_CURE_PARALYSIS;
        else if (statusCure == ITEM3_CONFUSION)
            return ITEM_EFFECT_CURE_CONFUSION;
        else if (itemEffect[0] >> 7 && !statusCure)
            return ITEM_EFFECT_CURE_INFATUATION;
        else
            return ITEM_EFFECT_CURE_ALL_STATUS;
    }

    if (itemEffect[4] & (ITEM4_REVIVE | ITEM4_HEAL_HP))
        return ITEM_EFFECT_HEAL_HP;
    else if (itemEffect[4] & ITEM4_EV_ATK)
        return ITEM_EFFECT_ATK_EV;
    else if (itemEffect[4] & ITEM4_EV_HP)
        return ITEM_EFFECT_HP_EV;
    else if (itemEffect[5] & ITEM5_EV_SPATK)
        return ITEM_EFFECT_SPATK_EV;
    else if (itemEffect[5] & ITEM5_EV_SPDEF)
        return ITEM_EFFECT_SPDEF_EV;
    else if (itemEffect[5] & ITEM5_EV_SPEED)
        return ITEM_EFFECT_SPEED_EV;
    else if (itemEffect[5] & ITEM5_EV_DEF)
        return ITEM_EFFECT_DEF_EV;
    else if (itemEffect[4] & ITEM4_EVO_STONE)
        return ITEM_EFFECT_EVO_STONE;
    else if (itemEffect[4] & ITEM4_PP_UP)
        return ITEM_EFFECT_PP_UP;
    else if (itemEffect[5] & ITEM5_PP_MAX)
        return ITEM_EFFECT_PP_MAX;
    else if (itemEffect[4] & (ITEM4_HEAL_PP | ITEM4_HEAL_PP_ONE))
        return ITEM_EFFECT_HEAL_PP;
    else
        return ITEM_EFFECT_NONE;
}

// Maybe this goes in start_menu.c
#if !DEBUG
void SetDexPokemonPokenavFlags(void)
{
    FlagSet(FLAG_SYS_POKEDEX_GET);
    FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKENAV_GET);
}
#endif
