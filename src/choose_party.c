#include "global.h"
#include "constants/rgb.h"
#include "battle_main.h"
#include "event_data.h"
#include "field_screen_effect.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "international_string_util.h"
#include "palette.h"
#include "party_menu.h"
#include "pokemon_menu.h"
#include "field_weather.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "overworld.h"
#include "script.h"
#include "constants/songs.h"
#include "constants/items.h"
#include "sound.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "ewram.h"
extern u8 gPartyMenuMessage_IsPrinting;
extern const u16 gBattleTowerBannedSpecies[];

EWRAM_DATA u8 gSelectedOrderFromParty[3] = {0};

extern void PartyMenuPrintHP();

static void ClearSelectedPartyOrder(void);
static bool8 GetBattleEntryEligibility(struct Pokemon *mon);
static void sub_812238C(u8 taskId);
static void Task_ExitPartyMenu(u8 taskId);
static void Task_ValidateChosenHalfParty(u8 taskId);
static void sub_8122728(u8 taskId);
static void BattleTowerEntryMenuCallback_Exit(u8 taskId);
static void sub_81228E8(u8);
static void sub_8122950(u8);
static void sub_81229B8(void);
static void Task_MultiPartnerPartySlideIn(u8 taskId);
static void sub_8122B10(u8 taskId);
static void Task_WaitAfterMultiPartnerPartySlideIn(u8 taskId);
static void Task_DaycareStorageMenu8122EAC(u8 taskId);
void sub_8123138(u8 taskId);
static void sub_8123170(u8 taskId);
static void CB2_FadeFromPartyMenu(void);

void InitChooseHalfPartyForBattle(void)
{
    ClearSelectedPartyOrder();
    ePartyMenu2.battleTowerSelectionMode = 0;
    OpenPartyMenu(PARTY_MENU_TYPE_BATTLE_TOWER, 0);
}

void sub_8121E34(void)
{
    ClearSelectedPartyOrder();
    ePartyMenu2.battleTowerSelectionMode = 1;
    OpenPartyMenu(PARTY_MENU_TYPE_BATTLE_TOWER, 0);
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
                    DrawMonDescriptorStatus(i, j * 14 + 0x1C);
                    break;
                }
            }
            if (j == ARRAY_COUNT(gSelectedOrderFromParty))
            {
                if (GetBattleEntryEligibility(&gPlayerParty[i]) == TRUE)
                    DrawMonDescriptorStatus(i, 0x70);
                else
                    DrawMonDescriptorStatus(i, 0x7E);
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
    u16 species;
    s32 i = 0;

    if (GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;

    if (ePartyMenu2.battleTowerSelectionMode == 0)
    {
        if (GetMonData(mon, MON_DATA_HP) == 0)
            return FALSE;
        else
            return TRUE;
    }

    if ((gSaveBlock2.battleTower.battleTowerLevelType) == 0
     && GetMonData(mon, MON_DATA_LEVEL) > 50)
        return FALSE;

    // Check if the pkmn is in the ban list
    species = GetMonData(mon, MON_DATA_SPECIES);
    while (gBattleTowerBannedSpecies[i] != 0xFFFF)
    {
        if (gBattleTowerBannedSpecies[i] == species)
            return FALSE;
        i++;
    }
    return TRUE;
}

static u8 CheckBattleEntriesAndGetMessage(void)
{
    u8 i;

    if (ePartyMenu2.battleTowerSelectionMode == 0)
        return 0xFF;
    if (gSelectedOrderFromParty[2] == 0)
        return 0x11;
    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty) - 1; i++)
    {
        u8 j;

        ePartyMenu2.pmUnk282 = GetMonData(&gPlayerParty[gSelectedOrderFromParty[i] - 1], MON_DATA_SPECIES);
        ePartyMenu2.pmUnk280 = GetMonData(&gPlayerParty[gSelectedOrderFromParty[i] - 1], MON_DATA_HELD_ITEM);
        for (j = i + 1; j < ARRAY_COUNT(gSelectedOrderFromParty); j++)
        {
            if (ePartyMenu2.pmUnk282 == GetMonData(&gPlayerParty[gSelectedOrderFromParty[j] - 1], MON_DATA_SPECIES))
                return PARTY_MSG_MONS_CANT_BE_SAME;
            if (ePartyMenu2.pmUnk280 != ITEM_NONE &&
                ePartyMenu2.pmUnk280 == GetMonData(&gPlayerParty[gSelectedOrderFromParty[j] - 1], MON_DATA_HELD_ITEM))
                return PARTY_MSG_NO_SAME_HOLD_ITEMS;
        }
    }
    return 0xFF;
}

//------------------------------------------------------------------------------
// Battle Tower Entry Menu
//------------------------------------------------------------------------------

static void BattleTowerEntryMenuCallback_Summary(u8 taskId);
static void CursorCb_Enter(u8 taskId);
static void CursorCb_NoEntry(u8 taskId);
static void BattleTowerEntryMenuCallback_Exit(u8 taskId);

static const struct MenuAction2 sBattleTowerEntryMenuItems[] =
{
    {gText_Summary5, BattleTowerEntryMenuCallback_Summary},
    {gText_Enter, CursorCb_Enter},
    {gText_NoEntry, CursorCb_NoEntry},
    {gText_Exit, BattleTowerEntryMenuCallback_Exit},
};

static const u8 sPartyMenuAction_EnterSummaryCancel[] = {1, 0, 3};
static const u8 sPartyMenuAction_NoEntrySummaryCancel[] = {2, 0, 3};
static const u8 gUnknown_084017D6[] = {0, 3};

static const struct PartyPopupMenu sBattleTowerEntryMenu[] =
{
    {ARRAY_COUNT(sPartyMenuAction_EnterSummaryCancel), 9, sPartyMenuAction_EnterSummaryCancel},
    {ARRAY_COUNT(sPartyMenuAction_NoEntrySummaryCancel), 9, sPartyMenuAction_NoEntrySummaryCancel},
    {ARRAY_COUNT(gUnknown_084017D6), 9, gUnknown_084017D6},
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

static void sub_81221F8(u8 taskId)
{
    PrintPartyMenuPromptText(PARTY_MSG_DO_WHAT_WITH_MON, 1);
    if (GetBattleEntryEligibility(&gPlayerParty[gLastFieldPokeMenuOpened]) == TRUE)
    {
        if (HasPartySlotAlreadyBeenSelected(gLastFieldPokeMenuOpened + 1) == TRUE)
        {
            gTasks[taskId].data[4] = 1;
            ShowPartyPopupMenu(1, sBattleTowerEntryMenu, sBattleTowerEntryMenuItems, 0);
        }
        else
        {
            gTasks[taskId].data[4] = 0;
            ShowPartyPopupMenu(0, sBattleTowerEntryMenu, sBattleTowerEntryMenuItems, 0);
        }
    }
    else
    {
        gTasks[taskId].data[4] = 2;
        ShowPartyPopupMenu(2, sBattleTowerEntryMenu, sBattleTowerEntryMenuItems, 0);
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
            gLastFieldPokeMenuOpened = GetCursorSelectionMonId(taskId);
            if (gLastFieldPokeMenuOpened != PARTY_SIZE)
            {
                GetMonNickname(&gPlayerParty[gLastFieldPokeMenuOpened], gStringVar1);
                sub_81221F8(taskId);
                gTasks[taskId].func = sub_812238C;
            }
            else
            {
                gTasks[taskId].func = Task_ValidateChosenHalfParty;
            }
            sub_808B5B4(taskId);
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
static void sub_812238C(u8 taskId)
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
              gTasks[taskId].data[4],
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

// Return from menu?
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

    if (msgId != 0xFF)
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

// CB2 for menu?
static void sub_8122530(void)
{
    while (TRUE)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangeBattleTowerPartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            GetMonNickname(&gPlayerParty[gLastViewedMonIndex], gStringVar1);
            gLastFieldPokeMenuOpened = gLastViewedMonIndex;
            sub_81221F8(ePartyMenu2.menuHandlerTaskId);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void sub_81225A4(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_BATTLE_TOWER, 0xFF, sub_812238C, PARTY_MSG_DO_WHAT_WITH_MON);
    SetMainCallback2(sub_8122530);
}

// Wait for fade, then show summary screen
static void sub_81225D4(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 slotId = gSprites[gTasks[taskId].data[3] >> 8].data[0];

        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, slotId, gPlayerPartyCount - 1, sub_81225A4, SUMMARY_MODE_NORMAL);
    }
}

// Summary callback?
static void BattleTowerEntryMenuCallback_Summary(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = sub_81225D4;
}

static void CursorCb_Enter(u8 taskId)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); i++)
    {
        if (gSelectedOrderFromParty[i] == 0)
        {
            gSelectedOrderFromParty[i] = gLastFieldPokeMenuOpened + 1;
            DrawMonDescriptorStatus(gLastFieldPokeMenuOpened, i * 14 + 0x1C);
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
    DisplayPartyMenuMessage(gOtherText_NoMoreThreePoke, TRUE);
    gTasks[taskId].func = sub_8122728;
}

static void sub_8122728(u8 taskId)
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
        if (gSelectedOrderFromParty[i] == gLastFieldPokeMenuOpened + 1)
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
    DrawMonDescriptorStatus(gLastFieldPokeMenuOpened, 0x70);
    if (gSelectedOrderFromParty[0] != 0)
        DrawMonDescriptorStatus(gSelectedOrderFromParty[0] - 1, 0x1C);
    if (gSelectedOrderFromParty[1] != 0)
        DrawMonDescriptorStatus(gSelectedOrderFromParty[1] - 1, 0x2A);
    BattleTowerEntryMenuCallback_Exit(taskId);
}

static void sub_81227FC(u8 taskId)
{
    Menu_EraseWindowRect(20, 10, 29, 19);
    Menu_DestroyCursor();
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
    gTasks[taskId].func = HandleBattleTowerPartyMenu;
}

static void BattleTowerEntryMenuCallback_Exit(u8 taskId)
{
    PlaySE(SE_SELECT);
    sub_81227FC(taskId);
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
        sub_81228E8(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 1:
        LoadHeldItemIcons();
        ePartyMenu2.pmSetupState++;
        break;
    case 2:
        sub_8122950(ePartyMenu2.menuHandlerTaskId);
        ePartyMenu2.pmSetupState++;
        break;
    case 3:
        sub_81229B8();
        ePartyMenu2.pmSetupState++;
        break;
    case 4:
        DrawLinkMultiBattlePartyMonBackgrounds();
        return TRUE;
    }
    return FALSE;
}

static void sub_81228E8(u8 a)
{
    u8 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
            CreatePartyMenuMonIcon(a, i, PARTY_LAYOUT_MULTI_SHOWCASE, &gPlayerParty[i]);
        if (gMultiPartnerParty[i].species != SPECIES_NONE)
        {
            CreateMonIcon_LinkMultiBattle(a, i + MULTI_PARTY_SIZE, PARTY_LAYOUT_MULTI_SHOWCASE, &gMultiPartnerParty[i]);
            OffsetLinkMultiBattlePartnerMonIcon(a, i + MULTI_PARTY_SIZE);
        }
    }
}

static void sub_8122950(u8 a)
{
    u8 i;

    for (i = 0; i < MULTI_PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            u16 item = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);

            CreatePartyMonHeldItemSprite(a, i, item);
        }
        if (gMultiPartnerParty[i].species != SPECIES_NONE)
            CreatePartyMonHeldItemSprite(a, i + MULTI_PARTY_SIZE, gMultiPartnerParty[i].heldItem);
    }
}

static void sub_81229B8(void)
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

void Task_InitMultiPartnerPartySlideIn(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gTasks[taskId].data[0] = 30;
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
    if (gTasks[taskId].data[0] == 0)
    {
        gTasks[taskId].func = sub_8122B10;
        ePartyMenu2.backgroundRedrawState = 2;
        PlaySE(SE_M_HARDEN);
    }
}

static void sub_8122B10(u8 taskId)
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
    gTasks[taskId].data[0]++;
    if (gTasks[taskId].data[0] == 256)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_ExitPartyMenu;
    }
}

// Exactly the same as SetupBattleTowerPartyMenu except for case 6
bool8 unref_sub_8122C60(void)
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

static const struct MenuAction2 sDaycareStorageMenuItems[] =
{
    {gText_Store, CursorCb_Store},
    {gText_Summary5, DaycareStorageMenuCallback_Summary},
    {gText_Exit, DaycareStorageMenuCallback_Exit},
};

static const u8 sPartyMenuAction_StoreSummaryCancel[] = {0, 1, 2};
static const u8 gUnknown_0840180B[] = {1, 2};

static const struct PartyPopupMenu sDaycareStorageMenus[] =
{
    {ARRAY_COUNT(sPartyMenuAction_StoreSummaryCancel), 9, sPartyMenuAction_StoreSummaryCancel},
    {ARRAY_COUNT(gUnknown_0840180B), 9, gUnknown_0840180B},
};

static void sub_8122D94(u8 taskId)
{
    if (!GetMonData(&gPlayerParty[gLastFieldPokeMenuOpened], MON_DATA_IS_EGG))
    {
        gTasks[taskId].data[4] = 0;
        ShowPartyPopupMenu(0, sDaycareStorageMenus, sDaycareStorageMenuItems, 0);
    }
    else
    {
        gTasks[taskId].data[4] = 1;
        ShowPartyPopupMenu(1, sDaycareStorageMenus, sDaycareStorageMenuItems, 0);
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
            gLastFieldPokeMenuOpened = GetCursorSelectionMonId(taskId);
            GetMonNickname(&gPlayerParty[gLastFieldPokeMenuOpened], gStringVar1);
            sub_8122D94(taskId);
            gTasks[taskId].func = Task_DaycareStorageMenu8122EAC;
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            gLastFieldPokeMenuOpened = PARTY_NOTHING_CHOSEN;
            gSpecialVar_0x8004 = PARTY_NOTHING_CHOSEN;
            sub_8123138(taskId);
            break;
        }
    }
}

static void Task_DaycareStorageMenu8122EAC(u8 taskId)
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
              gTasks[taskId].data[4],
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
    gSpecialVar_0x8004 = gLastFieldPokeMenuOpened;
    sub_8123138(taskId);
}

static void sub_8122F90(void)
{
    while (TRUE)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            GetMonNickname(&gPlayerParty[gLastViewedMonIndex], gStringVar1);
            gLastFieldPokeMenuOpened = gLastViewedMonIndex;
            sub_8122D94(ePartyMenu2.menuHandlerTaskId);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void sub_8123004(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_DAYCARE, 0xFF, Task_DaycareStorageMenu8122EAC, PARTY_MSG_DO_WHAT_WITH_MON);
    SetMainCallback2(sub_8122F90);
}

static void sub_8123034(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 slotId = gSprites[gTasks[taskId].data[3] >> 8].data[0];

        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, slotId, gPlayerPartyCount - 1, sub_8123004, SUMMARY_MODE_NORMAL);
    }
}

static void DaycareStorageMenuCallback_Summary(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = sub_8123034;
}

static void DaycareStorageMenuCallback_Exit(u8 taskId)
{
    PlaySE(SE_SELECT);
    Menu_EraseWindowRect(20, 10, 29, 19);
    Menu_DestroyCursor();
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON_2, 0);
    gTasks[taskId].func = HandleDaycarePartyMenu;
}

void sub_8123138(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = sub_8123170;
}

static void sub_8123170(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gFieldCallback = CB2_FadeFromPartyMenu;
        SetMainCallback2(CB2_ReturnToField);
        DestroyTask(taskId);
    }
}

// Do these last two functions really belong in here?

static void Task_PartyMenuWaitForFade(u8 taskId);

void CB2_FadeFromPartyMenu(void)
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
