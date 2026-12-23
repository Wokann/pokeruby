#include "global.h"
#include "battle_main.h"
#include "battle_tower.h"
#include "event_data.h"
#include "ewram.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

enum {
    SELECT_HALF_PARTY,
    SELECT_BATTLE_TOWER_PARTY,
};

#define tActionType data[4]

EWRAM_DATA union BattleMessageOrPartyOrder gBattleMessageOrPartyOrder = {0};

static void ClearSelectedPartyOrder(void);
static bool8 GetBattleEntryEligibility(struct Pokemon *mon);
static void Task_HandleBattleTowerEntryPopup(u8 taskId);
static void Task_ExitPartyMenu(u8 taskId);
static void Task_ValidateChosenHalfParty(u8 taskId);
static void Task_WaitBattleTowerPartyFullMessage(u8 taskId);
static void CreateLinkMultiBattlePartyMonIcons(u8 taskId);
static void CreateLinkMultiBattleHeldItemIcons(u8 taskId);
static void PrintLinkMultiBattlePlayerPartyInfo(void);
static void Task_MultiPartnerPartySlideIn(u8 taskId);
static void Task_PrintLinkMultiPartnerPartyInfo(u8 taskId);
static void Task_WaitAfterMultiPartnerPartySlideIn(u8 taskId);
static void Task_HandleDaycareStoragePopup(u8 taskId);
static void Task_WaitPartyMenuExitFade(u8 taskId);
static void FieldCallback_FadeFromPartyMenu(void);
static void Task_PartyMenuWaitForFade(u8 taskId);

void InitChooseHalfPartyForBattle(void)
{
    ClearSelectedPartyOrder();
    ePartyMenu2.battleTowerSelectionMode = SELECT_HALF_PARTY;
    OpenPartyMenu(PARTY_MENU_TYPE_CHOOSE_HALF, 0);
}

void InitChooseBattleTowerParty(void)
{
    ClearSelectedPartyOrder();
    ePartyMenu2.battleTowerSelectionMode = SELECT_BATTLE_TOWER_PARTY;
    OpenPartyMenu(PARTY_MENU_TYPE_CHOOSE_HALF, 0);
}

static void ClearSelectedPartyOrder(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); i++)
        gSelectedOrderFromParty[i] = 0;
}

bool8 SetupBattleTowerPartyMenu(void)
{
    u8 i;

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
        if (CreatePartyMenuCursor(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) == TRUE)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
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
        for (i = 0; i < gPlayerPartyCount; i++)
        {
            u8 j;

            for (j = 0; j < ARRAY_COUNT(gSelectedOrderFromParty); j++)
            {
                if (gSelectedOrderFromParty[j] == i + 1)
                {
                    DrawMonDescriptorStatus(i, j * PARTYBOX_DESC_SIZE + PARTYBOX_DESC_FIRST);
                    break;
                }
            }
            if (j == ARRAY_COUNT(gSelectedOrderFromParty))
            {
                if (GetBattleEntryEligibility(&gPlayerParty[i]) == TRUE)
                    DrawMonDescriptorStatus(i, PARTYBOX_DESC_ABLE);
                else
                    DrawMonDescriptorStatus(i, PARTYBOX_DESC_NOT_ABLE);
            }
        }
        ePartyMenu2.pmSetupState++;
        break;
    case 7:
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == TRUE)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
        }
        break;
    }
    return FALSE;
}

static bool8 GetBattleEntryEligibility(struct Pokemon *mon)
{
    s32 i = 0;
    u16 species;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;

    if (ePartyMenu2.battleTowerSelectionMode == SELECT_HALF_PARTY)
    {
        if (GetMonData(mon, MON_DATA_HP) == 0)
            return FALSE;
        else
            return TRUE;
    }

    if (gSaveBlock2.battleTower.battleTowerLevelType == BATTLE_TOWER_LVL_50
        && GetMonData(mon, MON_DATA_LEVEL) > BATTLE_TOWER_MAX_LEVEL_50)
        return FALSE;

    // Check if the pkmn is in the ban list
    species = GetMonData(mon, MON_DATA_SPECIES);
    for (; gBattleTowerBannedSpecies[i] != 0xFFFF; i++)
    {
        if (gBattleTowerBannedSpecies[i] == species)
            return FALSE;
    }
    return TRUE;
}

static u8 CheckBattleEntriesAndGetMessage(void)
{
    u8 i;

    if (ePartyMenu2.battleTowerSelectionMode == SELECT_HALF_PARTY)
        return PARTY_MSG_NONE;
    if (gSelectedOrderFromParty[BATTLE_TOWER_PARTY_SIZE - 1] == 0)
        return PARTY_MSG_THREE_MONS_ARE_NEEDED;
    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty) - 1; i++)
    {
        u8 j;

        ePartyMenu2.pmBattleTowerSpecies = GetMonData(&gPlayerParty[gSelectedOrderFromParty[i] - 1], MON_DATA_SPECIES);
        ePartyMenu2.pmBattleTowerHeldItem = GetMonData(&gPlayerParty[gSelectedOrderFromParty[i] - 1], MON_DATA_HELD_ITEM);
        for (j = i + 1; j < ARRAY_COUNT(gSelectedOrderFromParty); j++)
        {
            if (ePartyMenu2.pmBattleTowerSpecies == GetMonData(&gPlayerParty[gSelectedOrderFromParty[j] - 1], MON_DATA_SPECIES))
                return PARTY_MSG_MONS_CANT_BE_SAME;
            if (ePartyMenu2.pmBattleTowerHeldItem != ITEM_NONE &&
                ePartyMenu2.pmBattleTowerHeldItem == GetMonData(&gPlayerParty[gSelectedOrderFromParty[j] - 1], MON_DATA_HELD_ITEM))
                return PARTY_MSG_NO_SAME_HOLD_ITEMS;
        }
    }
    return PARTY_MSG_NONE;
}

//------------------------------------------------------------------------------
// Battle Tower Entry Menu
//------------------------------------------------------------------------------

static void BattleTowerEntryMenuCallback_Summary(u8 taskId);
static void CursorCb_Enter(u8 taskId);
static void CursorCb_NoEntry(u8 taskId);
static void BattleTowerEntryMenuCallback_Exit(u8 taskId);

enum {
    MENU_TOWER_SUMMARY,
    MENU_TOWER_ENTER,
    MENU_TOWER_NO_ENTRY,
    MENU_TOWER_CANCEL,
};

enum {
    ACTIONS_TOWER_ENTER,
    ACTIONS_TOWER_NO_ENTRY,
    ACTIONS_TOWER_SUMMARY_ONLY,
};

static const struct MenuAction sBattleTowerEntryMenuItems[] =
{
    [MENU_TOWER_SUMMARY] = {gText_Summary5, {BattleTowerEntryMenuCallback_Summary}},
    [MENU_TOWER_ENTER] = {gText_Enter, {CursorCb_Enter}},
    [MENU_TOWER_NO_ENTRY] = {gText_NoEntry, {CursorCb_NoEntry}},
    [MENU_TOWER_CANCEL] = {gText_Exit, {BattleTowerEntryMenuCallback_Exit}},
};

static const u8 sPartyMenuAction_EnterSummaryCancel[] = {MENU_TOWER_ENTER, MENU_TOWER_SUMMARY, MENU_TOWER_CANCEL};
static const u8 sPartyMenuAction_NoEntrySummaryCancel[] = {MENU_TOWER_NO_ENTRY, MENU_TOWER_SUMMARY, MENU_TOWER_CANCEL};
static const u8 sBattleTowerEntryActions_Ineligible[] = {MENU_TOWER_SUMMARY, MENU_TOWER_CANCEL};

static const struct PartyPopupMenu sBattleTowerEntryMenu[] =
{
    [ACTIONS_TOWER_ENTER] = {ARRAY_COUNT(sPartyMenuAction_EnterSummaryCancel), 9, sPartyMenuAction_EnterSummaryCancel},
    [ACTIONS_TOWER_NO_ENTRY] = {ARRAY_COUNT(sPartyMenuAction_NoEntrySummaryCancel), 9, sPartyMenuAction_NoEntrySummaryCancel},
    [ACTIONS_TOWER_SUMMARY_ONLY] = {ARRAY_COUNT(sBattleTowerEntryActions_Ineligible), 9, sBattleTowerEntryActions_Ineligible},
};

static bool8 HasPartySlotAlreadyBeenSelected(u8 slot)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); i++)
    {
        if (gSelectedOrderFromParty[i] == slot)
            return TRUE;
    }
    return FALSE;
}

static void ShowBattleTowerEntryPopup(u8 taskId)
{
    PrintPartyMenuPromptText(PARTY_MSG_DO_WHAT_WITH_MON, 1);
    if (GetBattleEntryEligibility(&gPlayerParty[gMonMenuSelection]) == TRUE)
    {
        if (HasPartySlotAlreadyBeenSelected(gMonMenuSelection + 1) == TRUE)
        {
            gTasks[taskId].tActionType = ACTIONS_TOWER_NO_ENTRY;
            ShowPartyPopupMenu(ACTIONS_TOWER_NO_ENTRY, sBattleTowerEntryMenu, sBattleTowerEntryMenuItems, 0);
        }
        else
        {
            gTasks[taskId].tActionType = ACTIONS_TOWER_ENTER;
            ShowPartyPopupMenu(ACTIONS_TOWER_ENTER, sBattleTowerEntryMenu, sBattleTowerEntryMenuItems, 0);
        }
    }
    else
    {
        gTasks[taskId].tActionType = ACTIONS_TOWER_SUMMARY_ONLY;
        ShowPartyPopupMenu(ACTIONS_TOWER_SUMMARY_ONLY, sBattleTowerEntryMenu, sBattleTowerEntryMenuItems, 0);
    }
}

void HandleBattleTowerPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (HandleBattleTowerPartyMenuInput(taskId))
        {
        case A_BUTTON:
            PlaySE(SE_SELECT);
            gMonMenuSelection = GetCursorSelectionMonId(taskId);
            if (gMonMenuSelection != PARTY_SIZE)
            {
                GetMonNickname(&gPlayerParty[gMonMenuSelection], gStringVar1);
                ShowBattleTowerEntryPopup(taskId);
                gTasks[taskId].func = Task_HandleBattleTowerEntryPopup;
            }
            else
            {
                gTasks[taskId].func = Task_ValidateChosenHalfParty;
            }
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            ClearSelectedPartyOrder();
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_ExitPartyMenu;
            break;
        }
    }
}

// Handle input
static void Task_HandleBattleTowerEntryPopup(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            if (Menu_GetCursorPos() != 0)
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(-1);
            }
            return;
        }
        if (JOY_REPEAT(DPAD_DOWN))
        {
            if (Menu_GetCursorPos() != 3)
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(1);
            }
            return;
        }
        if (JOY_NEW(A_BUTTON))
        {
            TaskFunc popupMenuFunc;

            PlaySE(SE_SELECT);
            popupMenuFunc = PartyMenuGetPopupMenuFunc(
              gTasks[taskId].tActionType,
              sBattleTowerEntryMenu,
              sBattleTowerEntryMenuItems,
              Menu_GetCursorPos());
            popupMenuFunc(taskId);
            return;
        }
        if (JOY_NEW(B_BUTTON))
        {
            BattleTowerEntryMenuCallback_Exit(taskId);
            return;
        }
    }
}

// Return to the saved callback after the party menu fades out.
static void Task_ExitPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(gMain.savedCallback);
        DestroyTask(taskId);
    }
}

// Wait for A or B press
static void Task_ContinueChoosingHalfParty(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        BattleTowerEntryMenuCallback_Exit(taskId);
}

static void Task_ValidateChosenHalfParty(u8 taskId)
{
    u8 msgId = CheckBattleEntriesAndGetMessage();

    if (msgId != PARTY_MSG_NONE)
    {
        PrintPartyMenuPromptText(msgId, 0);
        gTasks[taskId].func = Task_ContinueChoosingHalfParty;
    }
    else
    {
        if (gSelectedOrderFromParty[0] != 0)
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_ExitPartyMenu;
        }
        else
        {
            PlaySE(SE_FAILURE);
            PrintPartyMenuPromptText(PARTY_MSG_NO_MON_FOR_BATTLE, 0);
            gTasks[taskId].func = Task_ContinueChoosingHalfParty;
        }
    }
}

// Restore the selected slot and reopen the entry menu after viewing the summary.
static void CB2_ReturnToBattleTowerPartyMenu(void)
{
    while (TRUE)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangeBattleTowerPartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            GetMonNickname(&gPlayerParty[gLastViewedMonIndex], gStringVar1);
            gMonMenuSelection = gLastViewedMonIndex;
            ShowBattleTowerEntryPopup(ePartyMenu2.menuHandlerTaskId);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void CB2_InitBattleTowerSummaryReturn(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_CHOOSE_HALF, KEEP_BATTLE_TYPE_FLAGS, Task_HandleBattleTowerEntryPopup, PARTY_MSG_DO_WHAT_WITH_MON);
    SetMainCallback2(CB2_ReturnToBattleTowerPartyMenu);
}

// Wait for fade, then show summary screen
static void Task_OpenBattleTowerSummary(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 slotId = gSprites[gTasks[taskId].data[3] >> 8].data[0];

        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, slotId, gPlayerPartyCount - 1, CB2_InitBattleTowerSummaryReturn, SUMMARY_MODE_NORMAL);
    }
}

// Fade out before opening the summary screen.
static void BattleTowerEntryMenuCallback_Summary(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OpenBattleTowerSummary;
}

static void CursorCb_Enter(u8 taskId)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); i++)
    {
        if (gSelectedOrderFromParty[i] == 0)
        {
            gSelectedOrderFromParty[i] = gMonMenuSelection + 1;
            DrawMonDescriptorStatus(gMonMenuSelection, i * PARTYBOX_DESC_SIZE + PARTYBOX_DESC_FIRST);
            if (i == ARRAY_COUNT(gSelectedOrderFromParty) - 1)
                SelectBattleTowerOKButton(taskId);
            BattleTowerEntryMenuCallback_Exit(taskId);
            return;
        }
    }
    PlaySE(SE_FAILURE);
    Menu_EraseWindowRect(20, 10, 29, 19);
    Menu_DestroyCursor();
    PartyMenuEraseMsgBoxAndFrame();
    DisplayPartyMenuMessage(gText_NoMoreThanThreePkmnMayEnter, TRUE);
    gTasks[taskId].func = Task_WaitBattleTowerPartyFullMessage;
}

static void Task_WaitBattleTowerPartyFullMessage(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == TRUE)
        return;

    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        Menu_EraseWindowRect(0, 14, 29, 19);
        Menu_DestroyCursor();
        BattleTowerEntryMenuCallback_Exit(taskId);
    }
}

static void CursorCb_NoEntry(u8 taskId)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); i++)
    {
        if (gSelectedOrderFromParty[i] == gMonMenuSelection + 1)
        {
            gSelectedOrderFromParty[i] = 0;
            switch (i)
            {
            case 0:
                gSelectedOrderFromParty[0] = gSelectedOrderFromParty[1];
                gSelectedOrderFromParty[1] = gSelectedOrderFromParty[2];
                gSelectedOrderFromParty[2] = 0;
                break;
            case 1:
                gSelectedOrderFromParty[1] = gSelectedOrderFromParty[2];
                gSelectedOrderFromParty[2] = 0;
                break;
            }
            break;  // exit loop
        }
    }
    DrawMonDescriptorStatus(gMonMenuSelection, PARTYBOX_DESC_ABLE);
    if (gSelectedOrderFromParty[0] != 0)
        DrawMonDescriptorStatus(gSelectedOrderFromParty[0] - 1, PARTYBOX_DESC_FIRST);
    if (gSelectedOrderFromParty[1] != 0)
        DrawMonDescriptorStatus(gSelectedOrderFromParty[1] - 1, PARTYBOX_DESC_SECOND);
    BattleTowerEntryMenuCallback_Exit(taskId);
}

static void CloseBattleTowerEntryPopup(u8 taskId)
{
    Menu_EraseWindowRect(20, 10, 29, 19);
    Menu_DestroyCursor();
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
    gTasks[taskId].func = HandleBattleTowerPartyMenu;
}

static void BattleTowerEntryMenuCallback_Exit(u8 taskId)
{
    PlaySE(SE_SELECT);
    CloseBattleTowerEntryPopup(taskId);
}

#if DEBUG

void Debug_CopyLastThreePartyMonsToMultiPartnerParty(void)
{
    u8 i;
    
    memset(gMultiPartnerParty, 0, sizeof(gMultiPartnerParty));
    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        gMultiPartnerParty[i].species = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_SPECIES_OR_EGG);
        if (gMultiPartnerParty[i].species != SPECIES_NONE)
        {
            gMultiPartnerParty[i].level = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_LEVEL);
            gMultiPartnerParty[i].hp = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_HP);
            gMultiPartnerParty[i].maxhp = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_MAX_HP);
            gMultiPartnerParty[i].status = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_STATUS);
            gMultiPartnerParty[i].heldItem = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_HELD_ITEM);
            gMultiPartnerParty[i].personality = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_PERSONALITY);
            gMultiPartnerParty[i].gender = GetMonGender(&gPlayerParty[MULTI_PARTY_SIZE + i]);
            GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_NICKNAME, gMultiPartnerParty[i].nickname);
            StripExtCtrlCodes(gMultiPartnerParty[i].nickname);
            gMultiPartnerParty[i].language = GetMonData(&gPlayerParty[MULTI_PARTY_SIZE + i], MON_DATA_LANGUAGE);
        }
    }
}

#endif

bool8 SetupLinkMultiBattlePartyMenu(void)
{
    switch (ePartyMenu2.pmSetupState)
    {
    case 0:
        CreateLinkMultiBattlePartyMonIcons(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 1:
        LoadHeldItemIcons();
        ePartyMenu2.pmSetupState++;
        break;
    case 2:
        CreateLinkMultiBattleHeldItemIcons(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 3:
        PrintLinkMultiBattlePlayerPartyInfo();
        ePartyMenu2.pmSetupState++;
        break;
    case 4:
        DrawLinkMultiBattlePartyMonBackgrounds();
        return TRUE;
    }
    return FALSE;
}

static void CreateLinkMultiBattlePartyMonIcons(u8 taskId)
{
    u8 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
            CreatePartyMenuMonIcon(taskId, i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
        if (gMultiPartnerParty[i].species != SPECIES_NONE)
        {
            CreateMonIcon_LinkMultiBattle(taskId, i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, &gMultiPartnerParty[i]);
            OffsetLinkMultiBattlePartnerMonIcon(taskId, i + MULTI_PARTY_SIZE);
        }
    }
}

static void CreateLinkMultiBattleHeldItemIcons(u8 taskId)
{
    u8 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            u16 item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);

            CreatePartyMonHeldItemSprite(taskId, i, item);
        }
        if (gMultiPartnerParty[i].species != SPECIES_NONE)
            CreatePartyMonHeldItemSprite(taskId, i + MULTI_PARTY_SIZE, gMultiPartnerParty[i].heldItem);
    }
}

static void PrintLinkMultiBattlePlayerPartyInfo(void)
{
    u8 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            u8 status;

            PartyMenuPrintHP(i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
            status = GetMonAilment(&gPlayerParty[i]);
            if (status && status != AILMENT_PKRS)
                PartyMenuPutStatusTilemap(i, PARTY_LAYOUT_MULTI_SHOWCASE, status - 1);
            else
                PartyMenuPrintLevel(i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
            PartyMenuPrintGenderIcon(i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
            PrintPartyMenuMonNickname(i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
            PartyMenuDrawHPBar(i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
        }
    }
}

#define tXPos  data[0]

void Task_InitMultiPartnerPartySlideIn(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].tXPos = 30;
        StartLinkMultiBattlePartnerMonIconSlide(taskId, gMultiPartnerParty[0].species, 0);
        StartLinkMultiBattlePartnerMonIconSlide(taskId, gMultiPartnerParty[1].species, 1);
        StartLinkMultiBattlePartnerMonIconSlide(taskId, gMultiPartnerParty[2].species, 2);
        gTasks[taskId].func = Task_MultiPartnerPartySlideIn;
        ePartyMenu2.backgroundRedrawState = 1;
    }
}

static void Task_MultiPartnerPartySlideIn(u8 taskId)
{
    UpdateLinkMultiBattlePartnerPartyBackgrounds(taskId, gMultiPartnerParty[1].species, gMultiPartnerParty[2].species);
    if (gTasks[taskId].tXPos == 0)
    {
        gTasks[taskId].func = Task_PrintLinkMultiPartnerPartyInfo;
        ePartyMenu2.backgroundRedrawState = 2;
        PlaySE(SE_M_HARDEN); // The Harden SE plays once the partners party mons have slid on screen
    }
}

#undef tXPos

static void Task_PrintLinkMultiPartnerPartyInfo(u8 taskId)
{
    u8 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        if (gMultiPartnerParty[i].species != SPECIES_NONE)
        {
            u8 primaryStatus;

            PartyMenuDoPrintHP(i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, gMultiPartnerParty[i].hp, gMultiPartnerParty[i].maxhp);
            if (gMultiPartnerParty[i].hp == 0)
                primaryStatus = AILMENT_FNT;
            else
                primaryStatus = GetAilmentFromStatus(gMultiPartnerParty[i].status);

            if (primaryStatus != AILMENT_NONE)
                PartyMenuPutStatusTilemap(i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, primaryStatus - 1);
            else
                PartyMenuDoPrintLevel(i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, gMultiPartnerParty[i].level);
            PartyMenuDoPrintGenderIcon(gMultiPartnerParty[i].species, gMultiPartnerParty[i].gender, PARTY_LAYOUT_MULTI_SHOWCASE, i + MULTI_PARTY_SIZE, gMultiPartnerParty[i].nickname);
            StringCopy(gStringVar1, gMultiPartnerParty[i].nickname);
            StringGet_Nickname(gStringVar1);
            ConvertInternationalPlayerName(gStringVar1);
            PartyMenuDoPrintMonNickname(i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, gStringVar1);
            PartyMenuDoDrawHPBar(i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, gMultiPartnerParty[i].hp, gMultiPartnerParty[i].maxhp);
        }
    }
    gTasks[taskId].func = Task_WaitAfterMultiPartnerPartySlideIn;
    gTasks[taskId].data[0] = 0;
}

static void Task_WaitAfterMultiPartnerPartySlideIn(u8 taskId)
{
    // data[0] used as a timer afterwards rather than the x pos
    if (++gTasks[taskId].data[0] == 256)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_ExitPartyMenu;
    }
}

// Exactly the same as SetupBattleTowerPartyMenu except for case 6
bool8 Unused_SetupBattleTowerPartyMenuWithGenderDescriptors(void)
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
        if (CreatePartyMenuCursor(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) == TRUE)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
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
        DrawPartyMonGenderDescriptorStatuses();
        ePartyMenu2.pmSetupState++;
        break;
    case 7:
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == TRUE)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
        else
        {
            ePartyMenu2.pmMonIndex++;
        }
        break;
    }
    return FALSE;
}

//------------------------------------------------------------------------------
// Daycare Pokemon Storage Menu
//------------------------------------------------------------------------------

static void CursorCb_Store(u8 taskId);
static void DaycareStorageMenuCallback_Summary(u8 taskId);
static void DaycareStorageMenuCallback_Exit(u8 taskId);

enum {
    MENU_DAYCARE_STORE,
    MENU_DAYCARE_SUMMARY,
    MENU_DAYCARE_CANCEL,
};

enum {
    ACTIONS_DAYCARE_STORE,
    ACTIONS_DAYCARE_SUMMARY_ONLY,
};

static const struct MenuAction sDaycareStorageMenuItems[] =
{
    [MENU_DAYCARE_STORE] = {gText_Store, {CursorCb_Store}},
    [MENU_DAYCARE_SUMMARY] = {gText_Summary5, {DaycareStorageMenuCallback_Summary}},
    [MENU_DAYCARE_CANCEL] = {gText_Exit, {DaycareStorageMenuCallback_Exit}},
};

static const u8 sPartyMenuAction_StoreSummaryCancel[] = {MENU_DAYCARE_STORE, MENU_DAYCARE_SUMMARY, MENU_DAYCARE_CANCEL};
static const u8 sDaycareStorageActions_Egg[] = {MENU_DAYCARE_SUMMARY, MENU_DAYCARE_CANCEL};

static const struct PartyPopupMenu sDaycareStorageMenus[] =
{
    [ACTIONS_DAYCARE_STORE] = {ARRAY_COUNT(sPartyMenuAction_StoreSummaryCancel), 9, sPartyMenuAction_StoreSummaryCancel},
    [ACTIONS_DAYCARE_SUMMARY_ONLY] = {ARRAY_COUNT(sDaycareStorageActions_Egg), 9, sDaycareStorageActions_Egg},
};

static void ShowDaycareStoragePopup(u8 taskId)
{
    if (!GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_IS_EGG))
    {
        gTasks[taskId].tActionType = ACTIONS_DAYCARE_STORE;
        ShowPartyPopupMenu(ACTIONS_DAYCARE_STORE, sDaycareStorageMenus, sDaycareStorageMenuItems, 0);
    }
    else
    {
        gTasks[taskId].tActionType = ACTIONS_DAYCARE_SUMMARY_ONLY;
        ShowPartyPopupMenu(ACTIONS_DAYCARE_SUMMARY_ONLY, sDaycareStorageMenus, sDaycareStorageMenuItems, 0);
    }
}

void HandleDaycarePartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            PlaySE(SE_SELECT);
            gMonMenuSelection = GetCursorSelectionMonId(taskId);
            GetMonNickname(&gPlayerParty[gMonMenuSelection], gStringVar1);
            ShowDaycareStoragePopup(taskId);
            gTasks[taskId].func = Task_HandleDaycareStoragePopup;
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            gMonMenuSelection = PARTY_NOTHING_CHOSEN;
            gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
            StartPartyMenuExitToField(taskId);
            break;
        }
    }
}

static void Task_HandleDaycareStoragePopup(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            if (Menu_GetCursorPos() != 0)
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(-1);
            }
            return;
        }
        if (JOY_REPEAT(DPAD_DOWN))
        {
            if (Menu_GetCursorPos() != 3)
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(1);
            }
            return;
        }
        if (JOY_NEW(A_BUTTON))
        {
            TaskFunc popupMenuFunc;

            PlaySE(SE_SELECT);
            popupMenuFunc = PartyMenuGetPopupMenuFunc(
              gTasks[taskId].tActionType,
              sDaycareStorageMenus,
              sDaycareStorageMenuItems,
              Menu_GetCursorPos());
            popupMenuFunc(taskId);
            return;
        }
        if (JOY_NEW(B_BUTTON))
        {
            DaycareStorageMenuCallback_Exit(taskId);
            return;
        }
    }
}

static void CursorCb_Store(u8 taskId)
{
    gSpecialVar_0x8004 = gMonMenuSelection;
    StartPartyMenuExitToField(taskId);
}

static void CB2_ReturnToDaycarePartyMenu(void)
{
    while (TRUE)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            GetMonNickname(&gPlayerParty[gLastViewedMonIndex], gStringVar1);
            gMonMenuSelection = gLastViewedMonIndex;
            ShowDaycareStoragePopup(ePartyMenu2.menuHandlerTaskId);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void CB2_InitDaycareSummaryReturn(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_DAYCARE, KEEP_BATTLE_TYPE_FLAGS, Task_HandleDaycareStoragePopup, PARTY_MSG_DO_WHAT_WITH_MON);
    SetMainCallback2(CB2_ReturnToDaycarePartyMenu);
}

static void Task_OpenDaycareSummary(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 slotId = gSprites[gTasks[taskId].data[3] >> 8].data[0];

        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, slotId, gPlayerPartyCount - 1, CB2_InitDaycareSummaryReturn, SUMMARY_MODE_NORMAL);
    }
}

static void DaycareStorageMenuCallback_Summary(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OpenDaycareSummary;
}

static void DaycareStorageMenuCallback_Exit(u8 taskId)
{
    PlaySE(SE_SELECT);
    Menu_EraseWindowRect(20, 10, 29, 19);
    Menu_DestroyCursor();
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON_2, 0);
    gTasks[taskId].func = HandleDaycarePartyMenu;
}

void StartPartyMenuExitToField(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_WaitPartyMenuExitFade;
}

static void Task_WaitPartyMenuExitFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gFieldCallback = FieldCallback_FadeFromPartyMenu;
        SetMainCallback2(CB2_ReturnToField);
        DestroyTask(taskId);
    }
}

// Resume the field script after the party menu fades back to the field.
static void FieldCallback_FadeFromPartyMenu(void)
{
    FadeInFromBlack();
    CreateTask(Task_PartyMenuWaitForFade, 10);
}

static void Task_PartyMenuWaitForFade(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        DestroyTask(taskId);
        UnlockPlayerFieldControls();
        ScriptContext_Enable();
    }
}
