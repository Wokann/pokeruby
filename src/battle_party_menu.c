#include "global.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "ewram.h"
#include "item_menu.h"
#include "item_use.h"
#include "load_save.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "reshow_battle_screen.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "constants/item_effects.h"
#include "constants/rgb.h"
#include "constants/songs.h"

EWRAM_DATA u8 gBattlePartyCurrentOrder[PARTY_SIZE / 2] = {};
EWRAM_DATA u8 gBattlePartyMenuAction = PARTY_ACTION_CHOOSE_MON;

static void BufferBattlePartyOrder(u8[PARTY_SIZE / 2], u8);
static void BufferBattlePartyOrderBySide(u8[PARTY_SIZE / 2], u8, u32);
static void UpdatePartyToFieldOrder(void);
static void Task_ClosePartyMenu(u8);
static void Task_ClosePartyMenuAndSetCB2(u8);
static void Task_ExitBattlePartyMenuFromItemUse(u8);
static void Task_ReturnToBattleBagAfterFade(u8);
static void CB2_InitBattlePartyMenuFromSummaryScreen(void);
static void Task_HandlePopupMenuInput(u8);
static void Task_BattlePartyMenuSummary(u8 taskId);
static void Task_BattlePartyMenuShift(u8 taskId);
static void Task_BattlePartyMenuCancel(u8 taskId);

enum {
    MENU_SUMMARY,
    MENU_CANCEL1,
    MENU_SHIFT,
    MENU_SEND_OUT,
};

enum {
    ACTIONS_SHIFT,
    ACTIONS_SEND_OUT,
    ACTIONS_SUMMARY_ONLY,
};

static const struct MenuAction sBattlePartyMenuActions[] =
{
    [MENU_SUMMARY] = {gText_Summary5, {Task_BattlePartyMenuSummary}},
    [MENU_CANCEL1] = {gText_Cancel2, {Task_BattlePartyMenuCancel}},
    [MENU_SHIFT] = {gText_Shift, {Task_BattlePartyMenuShift}},
    [MENU_SEND_OUT] = {gText_SendOut, {Task_BattlePartyMenuShift}},
};
static const u8 sPartyMenuAction_ShiftSummaryCancel[] = {MENU_SHIFT, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_SendOutSummaryCancel[] = {MENU_SEND_OUT, MENU_SUMMARY, MENU_CANCEL1};
static const u8 sPartyMenuAction_SummaryCancel[] = {MENU_SUMMARY, MENU_CANCEL1};
static const struct PartyPopupMenu sBattlePartyPopupMenus[] =
{
    [ACTIONS_SHIFT] = {ARRAY_COUNT(sPartyMenuAction_ShiftSummaryCancel), 9, sPartyMenuAction_ShiftSummaryCancel},
    [ACTIONS_SEND_OUT] = {ARRAY_COUNT(sPartyMenuAction_SendOutSummaryCancel), 9, sPartyMenuAction_SendOutSummaryCancel},
    [ACTIONS_SUMMARY_ONLY] = {ARRAY_COUNT(sPartyMenuAction_SummaryCancel), 9, sPartyMenuAction_SummaryCancel},
};

void CopyPokemonStorageToBuffer(struct PokemonStorage *dest)
{
    *dest = gPokemonStorage;
}

void CopyPokemonStorageFromBuffer(struct PokemonStorage *src)
{
    gPokemonStorage = *src;
}

void BufferBattlePartyCurrentOrder(void)
{
    BufferBattlePartyOrder(gBattlePartyCurrentOrder, GetPlayerFlankId());
}

void BufferBattlePartyCurrentOrderBySide(u8 battler, u8 flankId)
{
    BufferBattlePartyOrderBySide(gBattleStruct->battlerPartyOrders[battler], flankId, battler);
}

static void BufferBattlePartyOrder(u8 partyBattleOrder[PARTY_SIZE / 2], u8 flankId)
{
    u8 partyIds[PARTY_SIZE];
    int i;
    u32 pos;

    if (IsLinkDoubleBattle() == TRUE)
    {
        // Party ids are packed in 4 bits at a time
        // Even slots use the high nibble, so 0x30, 0x45, 0x12 give 3, 0, 4, 5, 1, 2.
        if (flankId != B_FLANK_LEFT)
        {
            partyBattleOrder[0] = 0 | (3 << 4);
            partyBattleOrder[1] = 5 | (4 << 4);
            partyBattleOrder[2] = 2 | (1 << 4);
        }
        else
        {
            partyBattleOrder[0] = 3 | (0 << 4);
            partyBattleOrder[1] = 2 | (1 << 4);
            partyBattleOrder[2] = 5 | (4 << 4);
        }
        return;
    }
    else if (IsDoubleBattle() == FALSE)
    {
        pos = 1;
        partyIds[0] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIds[0])
            {
                partyIds[pos] = i;
                pos++;
            }
        }
    }
    else
    {
        pos = 2;
        partyIds[0] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)];
        partyIds[1] = gBattlerPartyIndexes[GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT)];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIds[0] && i != partyIds[1])
            {
                partyIds[pos] = i;
                pos++;
            }
        }
    }
    for (i = 0; i < (int)ARRAY_COUNT(gBattlePartyCurrentOrder); i++)
        partyBattleOrder[i] = (partyIds[0 + (i * 2)] << 4) | partyIds[1 + (i * 2)];
}

static void BufferBattlePartyOrderBySide(u8 partyBattleOrder[PARTY_SIZE / 2], u8 flankId, u32 battler)
{
    u8 partyIndexes[PARTY_SIZE];
    int i, pos;
    u8 leftBattler;
    u8 rightBattler;

    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
    {
        leftBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        rightBattler = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
    }
    else
    {
        leftBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        rightBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
    }

    if (IsLinkDoubleBattle() == TRUE)
    {
        if (flankId != B_FLANK_LEFT)
        {
            partyBattleOrder[0] = 0 | (3 << 4);
            partyBattleOrder[1] = 5 | (4 << 4);
            partyBattleOrder[2] = 2 | (1 << 4);
        }
        else
        {
            partyBattleOrder[0] = 3 | (0 << 4);
            partyBattleOrder[1] = 2 | (1 << 4);
            partyBattleOrder[2] = 5 | (4 << 4);
        }
        return;
    }
    else if (IsDoubleBattle() == FALSE)
    {
        pos = 1;
        partyIndexes[0] = gBattlerPartyIndexes[leftBattler];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIndexes[0])
            {
                partyIndexes[pos] = i;
                pos++;
            }
        }
    }
    else
    {
        pos = 2;
        partyIndexes[0] = gBattlerPartyIndexes[leftBattler];
        partyIndexes[1] = gBattlerPartyIndexes[rightBattler];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (i != partyIndexes[0] && i != partyIndexes[1])
            {
                partyIndexes[pos] = i;
                pos++;
            }
        }
    }

    for (i = 0; i < PARTY_SIZE / 2; i++)
        partyBattleOrder[i] = (partyIndexes[0 + (i * 2)] << 4) | partyIndexes[1 + (i * 2)];
}

void SwitchPartyOrderLinkMulti(u8 battler, u8 slot, u8 slot2)
{
    u8 partyIds[PARTY_SIZE];
    u8 tempSlot = 0;
    s32 i, j;
    u8 *partyBattleOrder;
    u8 partyIdBuffer;

    if (IsLinkDoubleBattle())
    {
        partyBattleOrder = gBattleStruct->battlerPartyOrders[battler];
        for (i = j = 0; i < PARTY_SIZE / 2; j++, i++)
        {
            partyIds[j] = partyBattleOrder[i] >> 4;
            j++;
            partyIds[j] = partyBattleOrder[i] & 0xF;
        }
        partyIdBuffer = partyIds[slot2];
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (partyIds[i] == slot)
            {
                tempSlot = partyIds[i];
                partyIds[i] = partyIdBuffer;
                break;
            }
        }
        if (i != PARTY_SIZE)
        {
            partyIds[slot2] = tempSlot;
            partyBattleOrder[0] = (partyIds[0] << 4) | partyIds[1];
            partyBattleOrder[1] = (partyIds[2] << 4) | partyIds[3];
            partyBattleOrder[2] = (partyIds[4] << 4) | partyIds[5];
        }
    }
}

u8 GetPartyIdFromBattleSlot(u8 slot)
{
    u8 modResult = slot & 1;
    u8 retVal;

    slot /= 2;
    if (modResult != 0)
        retVal = gBattlePartyCurrentOrder[slot] & 0xF;
    else
        retVal = gBattlePartyCurrentOrder[slot] >> 4;
    return retVal;
}

static void SetPartyIdAtBattleSlot(u8 slot, u8 setVal)
{
    bool32 modResult = slot & 1;

    slot /= 2;
    if (modResult != 0)
        gBattlePartyCurrentOrder[slot] = (gBattlePartyCurrentOrder[slot] & 0xF0) | setVal;
    else
        gBattlePartyCurrentOrder[slot] = (gBattlePartyCurrentOrder[slot] & 0xF) | (setVal << 4);
}

void SwitchPartyMonSlots(u8 slot, u8 slot2)
{
    u8 partyId = GetPartyIdFromBattleSlot(slot);
    SetPartyIdAtBattleSlot(slot, GetPartyIdFromBattleSlot(slot2));
    SetPartyIdAtBattleSlot(slot2, partyId);
}

u8 GetPartyIdFromBattlePartyId(u8 battlePartyId)
{
    u8 i, j;

    for (j = i = 0; i < (int)ARRAY_COUNT(gBattlePartyCurrentOrder); j++, i++)
    {
        if ((gBattlePartyCurrentOrder[i] >> 4) != battlePartyId)
        {
            j++;
            if ((gBattlePartyCurrentOrder[i] & 0xF) == battlePartyId)
                return j;
        }
        else
        {
            return j;
        }
    }
    return 0;
}

static void UpdatePartyToBattleOrder(void)
{
    u8 i;

    memcpy(ePartyMenu2.partyBuffer, gPlayerParty, sizeof(gPlayerParty));
    for (i = 0; i < PARTY_SIZE; i++)
    {
        memcpy(&gPlayerParty[GetPartyIdFromBattlePartyId(i)], &ePartyMenu2.partyBuffer[i], sizeof(struct Pokemon));
    }
}

static void UpdatePartyToFieldOrder(void)
{
    struct Pokemon partyBuffer[PARTY_SIZE];
    u8 i;

    memcpy(partyBuffer, gPlayerParty, sizeof(gPlayerParty));
    for (i = 0; i < PARTY_SIZE; i++)
    {
        memcpy(&gPlayerParty[GetPartyIdFromBattleSlot(i)], &partyBuffer[i], sizeof(struct Pokemon));
    }
}

static void UNUSED SwitchAliveMonIntoLeadSlot(void)
{
    u8 i;
    struct Pokemon *mon;
    u8 partyId;

    for (i = 1; i < PARTY_SIZE; i++)
    {
        mon = &gPlayerParty[GetPartyIdFromBattleSlot(i)];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(mon, MON_DATA_HP) != 0)
        {
            partyId = GetPartyIdFromBattleSlot(0);
            SwitchPartyMonSlots(0, i);
            SwapPartyPokemon(&gPlayerParty[partyId], mon);
            break;
        }
    }
}

void OpenPartyMenuInBattle(u8 partyAction)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    gBattlePartyMenuAction = partyAction;
    ReshowBattleScreenDummy();
    UpdatePartyToBattleOrder();
    OpenPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, KEEP_BATTLE_TYPE_FLAGS);
}

void ChooseMonForInBattleItem(void)
{
    OpenPartyMenuInBattle(PARTY_ACTION_USE_ITEM);
}

bool8 SetUpBattlePartyMenu(void)
{
    switch (ePartyMenu2.pmSetupState)
    {
    case 0:
        // TODO: try to get rid of this duplicate code. The link check uses != instead of <.
        if (IsLinkDoubleBattle() == TRUE)
        {
            if (ePartyMenu2.pmMonIndex != PARTY_SIZE)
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
        }
        else
        {
            if (ePartyMenu2.pmMonIndex < PARTY_SIZE)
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
            ePartyMenu2.pmMonIndex++;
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
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) == TRUE)
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
        }
        else
            ePartyMenu2.pmMonIndex++;
        break;
    case 10:
        if (gBattlePartyMenuAction == PARTY_ACTION_USE_ITEM)
        {
            if (GetItemEffectType(gSpecialVar_ItemId) == ITEM_EFFECT_SACRED_ASH)
                ePartyMenu2.promptTextId = PARTY_MSG_NONE;
            else
                ePartyMenu2.promptTextId = PARTY_MSG_USE_ON_WHICH_MON;
        }
        return TRUE;
    }
    return FALSE;
}

#define tPopupMenuType data[4]
#define tSavedPopupMenuType data[5]

static void ShowBattlePartyPopupMenu(u8 taskId, u8 monIndex)
{
    if (!GetMonData(&gPlayerParty[monIndex], MON_DATA_IS_EGG))
    {
        if (gBattlePartyMenuAction == PARTY_ACTION_SEND_OUT)
        {
            gTasks[ePartyMenu2.menuHandlerTaskId].tPopupMenuType = ACTIONS_SEND_OUT;
            gTasks[ePartyMenu2.menuHandlerTaskId].tSavedPopupMenuType = ACTIONS_SEND_OUT;
        }
        else
        {
            gTasks[ePartyMenu2.menuHandlerTaskId].tPopupMenuType = ACTIONS_SHIFT;
            gTasks[ePartyMenu2.menuHandlerTaskId].tSavedPopupMenuType = ACTIONS_SHIFT;
        }
    }
    else
    {
        gTasks[ePartyMenu2.menuHandlerTaskId].tPopupMenuType = ACTIONS_SUMMARY_ONLY;
        gTasks[ePartyMenu2.menuHandlerTaskId].tSavedPopupMenuType = ACTIONS_SUMMARY_ONLY;
    }

    ShowPartyPopupMenu(gTasks[taskId].tPopupMenuType, sBattlePartyPopupMenus, sBattlePartyMenuActions, 0);
}

void HandleBattlePartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gBattlePartyMenuAction == PARTY_ACTION_USE_ITEM && GetItemEffectType(gSpecialVar_ItemId) == ITEM_EFFECT_SACRED_ASH)
        {
            gPokemonItemUseCallback(taskId, gSpecialVar_ItemId, Task_ExitBattlePartyMenuFromItemUse);
            return;
        }

        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            if (gBattlePartyMenuAction == PARTY_ACTION_USE_ITEM)
            {
                if (GetMonData(&gPlayerParty[GetCursorSelectionMonId(taskId)], MON_DATA_IS_EGG))
                    PlaySE(SE_FAILURE);
                else
                {
                    PartyMenuEraseMsgBoxAndFrame();
                    gPokemonItemUseCallback(taskId, gSpecialVar_ItemId, Task_ExitBattlePartyMenuFromItemUse);
                }
            }
            else
            {
                PlaySE(SE_SELECT);
                GetMonNickname(&gPlayerParty[GetCursorSelectionMonId(taskId)], gStringVar1);
                ShowBattlePartyPopupMenu(taskId, GetCursorSelectionMonId(taskId));
                SetTaskFuncWithFollowupFunc(taskId, Task_HandlePopupMenuInput, HandleBattlePartyMenu);
            }
            break;
        case B_BUTTON:
            if (gBattlePartyMenuAction == PARTY_ACTION_SEND_OUT)
                PlaySE(SE_FAILURE);
            else
            {
                PlaySE(SE_SELECT);
                if (gBattlePartyMenuAction == PARTY_ACTION_USE_ITEM)
                {
                    gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
                    gTasks[taskId].func = Task_ExitBattlePartyMenuFromItemUse;
                }
                else
                {
                    gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
                    gTasks[taskId].func = Task_ClosePartyMenu;
                }
            }
            break;
        }
    }
}

static void Task_ClosePartyMenu(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ClosePartyMenuAndSetCB2;
}

static void Task_ClosePartyMenuAndSetCB2(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        UpdatePartyToFieldOrder();
        DestroyTask(taskId);
        SetMainCallback2(CB2_SetUpReshowBattleScreenAfterMenu);
    }
}

static void Task_ExitBattlePartyMenuFromItemUse(u8 taskId)
{
    if (gPartyMenuActionResult != PARTY_MENU_RESULT_NONE)
        Task_ClosePartyMenu(taskId);
    else
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_ReturnToBattleBagAfterFade;
    }
}

static void Task_ReturnToBattleBagAfterFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        UpdatePartyToFieldOrder();
        DestroyTask(taskId);
        CB2_BagMenuFromBattle();
    }
}

static void CB2_ReturnToBattlePartyMenuFromSummaryScreen(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_IN_BATTLE, KEEP_BATTLE_TYPE_FLAGS, HandleBattlePartyMenu, PARTY_MSG_DO_WHAT_WITH_MON);
    SetMainCallback2(CB2_InitBattlePartyMenuFromSummaryScreen);
}

static void CB2_InitBattlePartyMenuFromSummaryScreen(void)
{
    do
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            GetMonNickname(&gPlayerParty[gLastViewedMonIndex], gStringVar1);
            ShowBattlePartyPopupMenu(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            SetTaskFuncWithFollowupFunc(
                ePartyMenu2.menuHandlerTaskId, Task_HandlePopupMenuInput, HandleBattlePartyMenu);
            SetMainCallback2(CB2_UpdatePartyMenu);
            return;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static void Task_HandlePopupMenuInput(u8 taskId)
{
    TaskFunc func;

    if (!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
            return;
        }
        if (JOY_REPEAT(DPAD_DOWN))
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
            return;
        }
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            func = PartyMenuGetPopupMenuFunc(gTasks[taskId].tPopupMenuType,
                               sBattlePartyPopupMenus,
                               sBattlePartyMenuActions,
                               Menu_GetCursorPos());
            func(taskId);
            return;
        }
        if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            Task_BattlePartyMenuCancel(taskId);
            return;
        }
    }
}

static void Task_ReturnToBattlePartyMenuAfterSwitchError(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting == FALSE)
        Task_BattlePartyMenuCancel(taskId);
}

static void Task_ShowPokemonSummaryScreen(u8 taskId)
{
    u8 partySelection = GetCursorSelectionMonId(taskId);

    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, partySelection, gPlayerPartyCount - 1, CB2_ReturnToBattlePartyMenuFromSummaryScreen, SUMMARY_MODE_LOCK_MOVES);
    }
}

static void Task_BattlePartyMenuSummary(u8 taskId)
{
    GetCursorSelectionMonId(taskId);  //an unused variable was probably set with this.
    gTasks[taskId].func = Task_ShowPokemonSummaryScreen;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void Task_BattlePartyMenuShift(u8 taskId)
{
    u8 partySelection;
    u8 i;
    u8 newSlot;

    ClosePartyPopupMenu(gTasks[taskId].tPopupMenuType, sBattlePartyPopupMenus);
    partySelection = GetCursorSelectionMonId(taskId);
    if (IsLinkDoubleBattle() == TRUE && (partySelection == 1 || partySelection == 4 || partySelection == 5))
    {
        PartyMenuEraseMsgBoxAndFrame();
        StringCopy(gStringVar1, GetTrainerPartnerName());
        StringExpandPlaceholders(gStringVar4, gText_CantSwitchWithAlly);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
        return;
    }
    if (GetMonData(&gPlayerParty[partySelection], MON_DATA_HP) == 0)
    {
        PartyMenuEraseMsgBoxAndFrame();
        GetMonNickname(&gPlayerParty[partySelection], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnHasNoEnergy);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
        return;
    }
    for (i = 0; i < gBattlersCount; i++)
    {
        if (GetBattlerSide(i) == B_SIDE_PLAYER
         && GetPartyIdFromBattleSlot(partySelection) == gBattlerPartyIndexes[i])
        {
            PartyMenuEraseMsgBoxAndFrame();
            GetMonNickname(&gPlayerParty[partySelection], gStringVar1);
            StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadyInBattle);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
            return;
        }
    }
    if (GetMonData(&gPlayerParty[partySelection], MON_DATA_IS_EGG))
    {
        PartyMenuEraseMsgBoxAndFrame();
        StringExpandPlaceholders(gStringVar4, gText_EggCantBattle);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
        return;
    }
    if (GetPartyIdFromBattleSlot(partySelection) == gBattleStruct->prevSelectedPartySlot)
    {
        PartyMenuEraseMsgBoxAndFrame();
        GetMonNickname(&gPlayerParty[partySelection], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnAlreadySelected);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
        return;
    }
    if (gBattlePartyMenuAction == PARTY_ACTION_ABILITY_PREVENTS)
    {
        PartyMenuEraseMsgBoxAndFrame();
        SetMonPreventsSwitchingString();
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
        return;
    }
    if (gBattlePartyMenuAction == PARTY_ACTION_CANT_SWITCH)
    {
        u8 currBattler = gBattlerInMenuId;

        PartyMenuEraseMsgBoxAndFrame();
        GetMonNickname(&gPlayerParty[GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[currBattler])], gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_PkmnCantSwitchOut);
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        gTasks[taskId].func = Task_ReturnToBattlePartyMenuAfterSwitchError;
        return;
    }
    gSelectedMonPartyId = GetPartyIdFromBattleSlot(partySelection);
    gPartyMenuActionResult = PARTY_MENU_RESULT_SUCCESS;
    newSlot = GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[gBattlerInMenuId]);
    SwitchPartyMonSlots(newSlot, partySelection);
    SwapPartyPokemon(&gPlayerParty[newSlot], &gPlayerParty[partySelection]);
    gTasks[taskId].func = Task_ClosePartyMenu;
}

static void Task_BattlePartyMenuCancel(u8 taskId)
{
    Menu_DestroyCursor();
    ClosePartyPopupMenu(gTasks[taskId].tPopupMenuType, sBattlePartyPopupMenus);
    gTasks[taskId].tPopupMenuType = gTasks[taskId].tSavedPopupMenuType;
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
    SwitchTaskToFollowupFunc(taskId);
}

#undef tPopupMenuType
#undef tSavedPopupMenuType
