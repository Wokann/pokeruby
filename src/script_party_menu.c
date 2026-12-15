#include "global.h"
#include "constants/rgb.h"
#include "constants/moves.h"
#include "choose_party.h"
#include "contest.h"
#include "data.h"
#include "event_data.h"
#include "party_menu.h"
#include "field_screen_effect.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "overworld.h"
#include "script.h"
#include "constants/songs.h"
#include "sound.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "ewram.h"

static void Task_OpenPartyMenuFromScript(u8 taskId);
static void DisplayPartyPokemonDataForContest(void);
static void DisplayPartyPokemonDataForRelearner(void);

#define tMenuType data[0]

void ChooseContestMon(void)
{
    u8 taskId;

    LockPlayerFieldControls();
    taskId = CreateTask(Task_OpenPartyMenuFromScript, 10);
    gTasks[taskId].tMenuType = PARTY_MENU_TYPE_CONTEST;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

void ChoosePartyMon(void)
{
    u8 taskId;

    LockPlayerFieldControls();
    taskId = CreateTask(Task_OpenPartyMenuFromScript, 10);
    gTasks[taskId].tMenuType = PARTY_MENU_TYPE_CHOOSE_MON;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

void ChooseMonForMoveRelearner(void)
{
    u8 taskId;

    LockPlayerFieldControls();
    taskId = CreateTask(Task_OpenPartyMenuFromScript, 10);
    gTasks[taskId].tMenuType = PARTY_MENU_TYPE_MOVE_RELEARNER;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void Task_OpenPartyMenuFromScript(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gPaletteFade.bufferTransferDisabled = TRUE;
        OpenPartyMenu((u8) gTasks[taskId].tMenuType, 0);
        DestroyTask(taskId);
    }
}

#undef tMenuType

bool8 SetupContestPartyMenu(void)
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
        if (CreatePartyMenuCursor(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) != TRUE)
        {
            ePartyMenu2.pmMonIndex++;
            break;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState++;
            break;
        }
    case 4:
        PartyMenuPrintMonsLevelOrStatus();
        ePartyMenu2.pmSetupState++;
        break;
    case 5:
        PrintPartyMenuMonNicknames();
        ePartyMenu2.pmSetupState++;
        break;
    case 6:
        DisplayPartyPokemonDataForContest();
        ePartyMenu2.pmSetupState++;
        break;
    case 7: // the only case that can return true.
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) != TRUE)
        {
            ePartyMenu2.pmMonIndex++;
            break;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
    }
    return FALSE;
}

static void DisplayPartyPokemonDataForContest(void)
{
    u8 slot;

    for (slot = 0; slot < gPlayerPartyCount; slot++)
    {
        switch (GetContestEntryEligibility(&gPlayerParty[slot]))
        {
        case CANT_ENTER_CONTEST:
        case CANT_ENTER_CONTEST_EGG:
        case CANT_ENTER_CONTEST_FAINTED:
            DrawMonDescriptorStatus(slot, PARTYBOX_DESC_NOT_ABLE);
            break;
        case CAN_ENTER_CONTEST_EQUAL_RANK:
        case CAN_ENTER_CONTEST_HIGH_RANK:
            DrawMonDescriptorStatus(slot, PARTYBOX_DESC_ABLE);
            break;
        }
    }
}

void HandleSelectPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            PlaySE(SE_SELECT);
            gContestMonPartyIndex = GetCursorSelectionMonId(taskId);
            gSpecialVar_0x8004 = gContestMonPartyIndex;
            StartPartyMenuExitToField(taskId);
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            gContestMonPartyIndex = PARTY_NOTHING_CHOSEN;
            gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
            StartPartyMenuExitToField(taskId);
            break;
        }
    }
}

bool8 SetupMoveRelearnerPartyMenu(void)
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
        if (CreatePartyMenuCursor(ePartyMenu2.menuHandlerTaskId, ePartyMenu2.pmMonIndex) != TRUE)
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
        DisplayPartyPokemonDataForRelearner();
        ePartyMenu2.pmSetupState++;
        break;
    case 7: // the only case that can return true.
        if (DrawPartyMonBackground(ePartyMenu2.pmMonIndex) != TRUE)
        {
            ePartyMenu2.pmMonIndex++;
        }
        else
        {
            ePartyMenu2.pmMonIndex = 0;
            ePartyMenu2.pmSetupState = 0;
            return TRUE;
        }
    }

    return FALSE;
}

static void DisplayPartyPokemonDataForRelearner(void)
{
    u8 slot;

    for (slot = 0; slot < gPlayerPartyCount; slot++)
    {
        if (!GetNumberOfRelearnableMoves(&gPlayerParty[slot]))
            DrawMonDescriptorStatus(slot, PARTYBOX_DESC_NOT_ABLE_2);
        else
            DrawMonDescriptorStatus(slot, PARTYBOX_DESC_ABLE_2);
    }
}

void HandleMoveRelearnerPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            PlaySE(SE_SELECT);
            gSpecialVar_0x8004 = GetCursorSelectionMonId(taskId);
            gSpecialVar_0x8005 = GetNumberOfRelearnableMoves(&gPlayerParty[gSpecialVar_0x8004]);
            StartPartyMenuExitToField(taskId);
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
            StartPartyMenuExitToField(taskId);
        }
    }
}

void MoveDeleterChooseMoveToForget(void)
{
    ShowSelectMovePokemonSummaryScreen(&gPlayerParty[0], gSpecialVar_0x8004, gPlayerPartyCount - 1, CB2_ReturnToField, MOVE_NONE);
    sMonSummaryScreen.mode = SUMMARY_MODE_MOVE_DELETER;
    gFieldCallback = FieldCB_ContinueScriptHandleMusic;
}

void GetNumMovesSelectedMonHas(void) // count pokemon moves
{
    u8 i;

    gSpecialVar_Result = 0;

    for (i = 0; i < MAX_MON_MOVES; i++) // checks MOVE1-MOVE4
        if (GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_MOVE1 + i) != MOVE_NONE)
            gSpecialVar_Result++;
}

void BufferMoveDeleterNicknameAndMove(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    u16 move = GetMonData(mon, MON_DATA_MOVE1 + gSpecialVar_0x8005);

    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gMoveNames[move]);
}

static void ShiftMoveSlot(struct Pokemon *mon, u8 slotTo, u8 slotFrom)
{
    u16 move1 = GetMonData(mon, MON_DATA_MOVE1 + slotTo);
    u16 move0 = GetMonData(mon, MON_DATA_MOVE1 + slotFrom);
    u8 pp1 = GetMonData(mon, MON_DATA_PP1 + slotTo);
    u8 pp0 = GetMonData(mon, MON_DATA_PP1 + slotFrom);
    u8 ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
    u8 ppBonusMask1 = gPPUpGetMask[slotTo];
    u8 ppBonusMove1 = (ppBonuses & ppBonusMask1) >> (slotTo * 2);
    u8 ppBonusMask2 = gPPUpGetMask[slotFrom];
    u8 ppBonusMove2 = (ppBonuses & ppBonusMask2) >> (slotFrom * 2);
    ppBonuses &= ~ppBonusMask1;
    ppBonuses &= ~ppBonusMask2;
    ppBonuses |= (ppBonusMove1 << (slotFrom * 2)) + (ppBonusMove2 << (slotTo * 2));
    SetMonData(mon, MON_DATA_MOVE1 + slotTo, &move0);
    SetMonData(mon, MON_DATA_MOVE1 + slotFrom, &move1);
    SetMonData(mon, MON_DATA_PP1 + slotTo, &pp0);
    SetMonData(mon, MON_DATA_PP1 + slotFrom, &pp1);
    SetMonData(mon, MON_DATA_PP_BONUSES, &ppBonuses);
}

void MoveDeleterForgetMove(void)
{
    u16 i;

    SetMonMoveSlot(&gPlayerParty[gSpecialVar_0x8004], MOVE_NONE, gSpecialVar_0x8005);
    RemoveMonPPBonus(&gPlayerParty[gSpecialVar_0x8004], gSpecialVar_0x8005);

    for (i = gSpecialVar_0x8005; i < MAX_MON_MOVES - 1; i++)
        ShiftMoveSlot(&gPlayerParty[gSpecialVar_0x8004], i, i + 1);
}

void IsSelectedMonEgg(void)
{
    struct Pokemon *mon = &gPlayerParty[gSpecialVar_0x8004];
    gSpecialVar_Result = FALSE;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        gSpecialVar_Result = TRUE;
}
