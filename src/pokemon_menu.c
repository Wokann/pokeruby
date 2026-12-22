#include "global.h"
#include "braille_puzzles.h"
#include "data.h"
#include "easy_chat.h"
#include "event_data.h"
#include "ewram.h"
#include "field_control_avatar.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "fldeff_misc.h"
#include "item.h"
#include "item_menu.h"
#include "item_use.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "metatile_behavior.h"
#include "new_game.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "player_pc.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "region_map.h"
#include "script.h"
#include "sound.h"
#include "start_menu.h"
#include "string_util.h"
#include "strings.h"
#include "constants/easy_chat.h"
#include "constants/field_effects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Actions available when selecting a Pokémon in the field party menu.
enum {
    MENU_SUMMARY,
    MENU_SWITCH,
    MENU_ITEM,
    MENU_CANCEL1,
    MENU_GIVE,
    MENU_TAKE_ITEM,
    MENU_TAKE_MAIL,
    MENU_MAIL,
    MENU_READ,
    MENU_CANCEL2,
    MENU_FIELD_MOVES
};

// In CursorCb_FieldMove, field moves <= FIELD_MOVE_WATERFALL are assumed to line up with the badge flags.
// Badge flag names are commented here for people searching for references to remove the badge requirement.
enum {
    FIELD_MOVE_CUT,         // FLAG_BADGE01_GET
    FIELD_MOVE_FLASH,       // FLAG_BADGE02_GET
    FIELD_MOVE_ROCK_SMASH,  // FLAG_BADGE03_GET
    FIELD_MOVE_STRENGTH,    // FLAG_BADGE04_GET
    FIELD_MOVE_SURF,        // FLAG_BADGE05_GET
    FIELD_MOVE_FLY,         // FLAG_BADGE06_GET
    FIELD_MOVE_DIVE,        // FLAG_BADGE07_GET
    FIELD_MOVE_WATERFALL,   // FLAG_BADGE08_GET
    FIELD_MOVE_TELEPORT,
    FIELD_MOVE_DIG,
    FIELD_MOVE_SECRET_POWER,
    FIELD_MOVE_MILK_DRINK,
    FIELD_MOVE_SOFT_BOILED,
    FIELD_MOVE_SWEET_SCENT,
    FIELD_MOVES_COUNT
};

struct PokeMenuFieldMoveFunc
{
    bool8 (*fieldMoveFunc)(void);
    u8 msgId;
};

void CB2_BagMenuFromParty(void);

static void CB2_ReturnToPartyMenuFromWritingMail(void);
static void CB2_ReturnToPartyMenuFromReadingMail(void);
static void CB2_ReturnToPartyOrBagMenuFromWritingMail(void);
static void Task_HandleSelectionMenuInput(u8 taskId);
static void Task_ReturnToFieldWithOpenMenu(u8 taskId);
static void Task_DisplayGaveMailFromPartyMessage(u8 taskId);
static void Task_ResetFieldPartyMenu(u8 taskId);
static void Task_HandleMailPopupInput(u8 taskId);
static void Task_ReadHeldMail(u8 taskId);
static void Task_ReturnToChooseMonAfterBadgeMessage(u8 taskId);
static void Task_CancelAfterAorBPress(u8 taskId);
static void Task_ClosePartyMenuAndSetFieldMoveCB2(u8 taskId);
static void Task_FieldMoveWaitForFade(u8 taskId);
static void Task_ClosePartyMenuAndReturnToBag(u8 taskId);
static void Task_HandleBagGiveItemResult(u8 taskId);
static void Task_FadeOutToMailbox(u8 taskId);
static void Task_ReturnToBagMenu(u8 taskId);
static void Task_UseItemOnAllPartyMons(u8 taskId);
static void Task_WriteMailToGiveMonFromBag(u8 taskId);
static void Task_DisplayGaveMailFromBagMessage(u8 taskId);
static void Task_ClosePartyMenuAndReturnToBagAfterText(u8 taskId);
static void Task_WaitForLinkRecvQueueSpace(u8 taskId);
static void CursorCb_Summary(u8 taskId);
static void CursorCb_Switch(u8 taskId);
static void CursorCb_Item(u8 taskId);
static void CursorCb_Cancel1(u8 taskId);
static void CursorCb_Give(u8 taskId);
static void CursorCb_TakeItem(u8 taskId);
static void CursorCb_TakeMail(u8 taskId);
static void CursorCb_Mail(u8 taskId);
static void CursorCb_Read(u8 taskId);
static void CursorCb_Cancel2(u8 taskId);
static void CursorCb_FieldMove(u8 taskId);
static bool8 SetUpFieldMove_Waterfall(void);
static bool8 SetUpFieldMove_Surf(void);
static bool8 SetUpFieldMove_Fly(void);
static bool8 SetUpFieldMove_Dive(void);

// ewram data

EWRAM_DATA static u8 sPokeMenuCursorPos = 0;
EWRAM_DATA static u8 sPokeMenuOptionsNo = 0;
EWRAM_DATA static u8 sPokeMenuOptionsOrder[8] = {0}; // 4 possible field moves and 4 default options

// iwram common
COMMON_DATA u8 gMonMenuSelection = 0;
COMMON_DATA MainCallback gPostMenuFieldCallback = NULL;

// const data

static const struct MenuAction sCursorOptions[] =
{
    [MENU_SUMMARY] = {gText_Summary5, {CursorCb_Summary}},
    [MENU_SWITCH] = {gText_Switch2, {CursorCb_Switch}},
    [MENU_ITEM] = {gText_Item, {CursorCb_Item}},
    [MENU_CANCEL1] = {gText_Cancel2, {CursorCb_Cancel1}},
    [MENU_GIVE] = {gMenuText_Give, {CursorCb_Give}},
    [MENU_TAKE_ITEM] = {gText_Take, {CursorCb_TakeItem}},
    [MENU_TAKE_MAIL] = {gText_Take2, {CursorCb_TakeMail}},
    [MENU_MAIL] = {gText_Mail, {CursorCb_Mail}},
    [MENU_READ] = {gText_Read2, {CursorCb_Read}},
    [MENU_CANCEL2] = {gText_Cancel2, {CursorCb_Cancel2}},
    [MENU_FIELD_MOVES + FIELD_MOVE_CUT] = {gMoveNames[MOVE_CUT], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_FLASH] = {gMoveNames[MOVE_FLASH], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_ROCK_SMASH] = {gMoveNames[MOVE_ROCK_SMASH], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_STRENGTH] = {gMoveNames[MOVE_STRENGTH], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_SURF] = {gMoveNames[MOVE_SURF], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_FLY] = {gMoveNames[MOVE_FLY], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_DIVE] = {gMoveNames[MOVE_DIVE], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_WATERFALL] = {gMoveNames[MOVE_WATERFALL], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_TELEPORT] = {gMoveNames[MOVE_TELEPORT], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_DIG] = {gMoveNames[MOVE_DIG], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_SECRET_POWER] = {gMoveNames[MOVE_SECRET_POWER], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_MILK_DRINK] = {gMoveNames[MOVE_MILK_DRINK], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_SOFT_BOILED] = {gMoveNames[MOVE_SOFT_BOILED], {CursorCb_FieldMove}},
    [MENU_FIELD_MOVES + FIELD_MOVE_SWEET_SCENT] = {gMoveNames[MOVE_SWEET_SCENT], {CursorCb_FieldMove}},
};

#define FIELD_MOVES_TERMINATOR 0xFF

static const u16 sFieldMoves[FIELD_MOVES_COUNT + 1] =
{
    [FIELD_MOVE_CUT]          = MOVE_CUT,
    [FIELD_MOVE_FLASH]        = MOVE_FLASH,
    [FIELD_MOVE_ROCK_SMASH]   = MOVE_ROCK_SMASH,
    [FIELD_MOVE_STRENGTH]     = MOVE_STRENGTH,
    [FIELD_MOVE_SURF]         = MOVE_SURF,
    [FIELD_MOVE_FLY]          = MOVE_FLY,
    [FIELD_MOVE_DIVE]         = MOVE_DIVE,
    [FIELD_MOVE_WATERFALL]    = MOVE_WATERFALL,
    [FIELD_MOVE_TELEPORT]     = MOVE_TELEPORT,
    [FIELD_MOVE_DIG]          = MOVE_DIG,
    [FIELD_MOVE_SECRET_POWER] = MOVE_SECRET_POWER,
    [FIELD_MOVE_MILK_DRINK]   = MOVE_MILK_DRINK,
    [FIELD_MOVE_SOFT_BOILED]  = MOVE_SOFT_BOILED,
    [FIELD_MOVE_SWEET_SCENT]  = MOVE_SWEET_SCENT,
    // NOTE: The terminator shares its value with MOVE_SPIT_UP. To add it as a field move,
    //       change the terminator to 0xFFFF or use the table length instead.
    [FIELD_MOVES_COUNT]       = FIELD_MOVES_TERMINATOR,
};

static const u8 sPartyMenuAction_GiveTakeItemCancel[] = {MENU_GIVE, MENU_TAKE_ITEM, MENU_CANCEL2, 0};
static const struct PartyPopupMenu sPartyPopupMenu_HeldItem = {3, 6, sPartyMenuAction_GiveTakeItemCancel};

static const u8 sPartyMenuAction_ReadTakeMailCancel[] = {MENU_READ, MENU_TAKE_MAIL, MENU_CANCEL2, 0};
static const struct PartyPopupMenu sPartyPopupMenu_Mail = {3, 9, sPartyMenuAction_ReadTakeMailCancel};

static const struct PokeMenuFieldMoveFunc sFieldMoveCursorCallbacks[FIELD_MOVES_COUNT] =
{
    [FIELD_MOVE_CUT]          = {SetUpFieldMove_Cut,         PARTY_MSG_NOTHING_TO_CUT},
    [FIELD_MOVE_FLASH]        = {SetUpFieldMove_Flash,       PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_ROCK_SMASH]   = {SetUpFieldMove_RockSmash,   PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_STRENGTH]     = {SetUpFieldMove_Strength,    PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_SURF]         = {SetUpFieldMove_Surf,        PARTY_MSG_CANT_SURF_HERE},
    [FIELD_MOVE_FLY]          = {SetUpFieldMove_Fly,         PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_DIVE]         = {SetUpFieldMove_Dive,        PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_WATERFALL]    = {SetUpFieldMove_Waterfall,   PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_TELEPORT]     = {SetUpFieldMove_Teleport,    PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_DIG]          = {SetUpFieldMove_Dig,         PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_SECRET_POWER] = {SetUpFieldMove_SecretPower, PARTY_MSG_CANT_USE_HERE},
    [FIELD_MOVE_MILK_DRINK]   = {SetUpFieldMove_SoftBoiled,  PARTY_MSG_NOT_ENOUGH_HP},
    [FIELD_MOVE_SOFT_BOILED]  = {SetUpFieldMove_SoftBoiled,  PARTY_MSG_NOT_ENOUGH_HP},
    [FIELD_MOVE_SWEET_SCENT]  = {SetUpFieldMove_SweetScent,  PARTY_MSG_CANT_USE_HERE},
};

void CB2_PartyMenuFromStartMenu(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    OpenPartyMenu(PARTY_MENU_TYPE_FIELD, 0);
}

static void SetPartyMonFieldSelectionActions(void)
{
    u16 i, j;

    sPokeMenuOptionsNo = 0;

    // Eggs have no field move or held item actions.
    if (GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_IS_EGG))
    {
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_SUMMARY);
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_SWITCH);
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_CANCEL1);
    }
    else
    {
        // Add field moves to action list
        for (i = 0; i < MAX_MON_MOVES; i++)
        {
            for (j = 0; sFieldMoves[j] != FIELD_MOVES_TERMINATOR; j++)
            {
                if (GetMonData(&gPlayerParty[gMonMenuSelection], i + MON_DATA_MOVE1) == sFieldMoves[j])
                {
                    u8 fieldMoveAction = j + MENU_FIELD_MOVES;
                    AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, fieldMoveAction);
                    break;
                }
            }
        }
        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_SUMMARY);

        // Only offer Switch if there is a second Pokémon.
        if (GetMonData(&gPlayerParty[1], MON_DATA_SPECIES) != SPECIES_NONE)
            AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_SWITCH);

        if (ItemIsMail(GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HELD_ITEM)))
            AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_MAIL);
        else
            AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_ITEM);

        AppendToList(sPokeMenuOptionsOrder, &sPokeMenuOptionsNo, MENU_CANCEL1);
    }
}

static void DrawPartyPopupMenuWithPrompt(u8 left, u8 top, u8 width, u8 noOfOptions, const struct MenuAction *menuActions, const u8 *order, u8 frameWidthId)
{
    PrintPartyMenuPromptText(PARTY_MSG_DO_WHAT_WITH_MON, frameWidthId);
    Menu_DrawStdWindowFrame(left, top, left + width, (noOfOptions * 2) + top + 1);
    PrintMenuActionTexts(left + 1, top + 1, noOfOptions, menuActions, order);
}

void DrawPartyPopupMenu(u8 left, u8 top, u8 width, u8 noOfOptions, const struct MenuAction *menuActions, const u8 *order)
{
    DrawPartyPopupMenuWithPrompt(left, top, width, noOfOptions, menuActions, order, 1);
}

static void ShowFieldPartyMenu(u8 cursorPos)
{
    u32 top = (u8)(18 - (sPokeMenuOptionsNo << 1));

    DrawPartyPopupMenuWithPrompt(19, top, 10, sPokeMenuOptionsNo, sCursorOptions, sPokeMenuOptionsOrder, 3);
    top |= 1;
    InitMenu(0, 20, top, sPokeMenuOptionsNo, cursorPos, 9);
}

void HandleDefaultPartyMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            PlaySE(SE_SELECT);
            gMonMenuSelection = GetCursorSelectionMonId(taskId);
            GetMonNickname(&gPlayerParty[gMonMenuSelection], gStringVar1);
            SetPartyMonFieldSelectionActions();
            sPokeMenuCursorPos = 0;
            ShowFieldPartyMenu(0);
            gTasks[taskId].func = Task_HandleSelectionMenuInput;
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
            break;
        case B_BUTTON:
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_ReturnToFieldWithOpenMenu;
            break;
        }
    }
}

static void Task_HandleSelectionMenuInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
        {
            PlaySE(SE_SELECT);
            sPokeMenuCursorPos = Menu_MoveCursor(-1);
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
        }
        else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
        {
            PlaySE(SE_SELECT);
            sPokeMenuCursorPos = Menu_MoveCursor(1);
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sCursorOptions[sPokeMenuOptionsOrder[sPokeMenuCursorPos]].func.void_u8(taskId);
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            CursorCb_Cancel1(taskId);
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
        }
    }
}

static void Task_ReturnToFieldWithOpenMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        gMonMenuSelection = 0;
        SetMainCallback2(CB2_ReturnToFieldWithOpenMenu);
        DestroyTask(taskId);
    }
}

static void ShowFieldPartyMenuForSelectedMon(void)
{
    GetMonNickname(&gPlayerParty[gMonMenuSelection], gStringVar1);
    SetPartyMonFieldSelectionActions();
    sPokeMenuCursorPos = 0;
    ShowFieldPartyMenu(0);
}

static void CB2_InitPartyMenuFromSummaryScreen(void)
{
    do
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            gMonMenuSelection = gLastViewedMonIndex;
            ShowFieldPartyMenuForSelectedMon();
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static void CB2_ReturnToPartyMenuFromSummaryScreen(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, KEEP_BATTLE_TYPE_FLAGS, Task_HandleSelectionMenuInput, PARTY_MSG_DO_WHAT_WITH_MON);
    SetMainCallback2(CB2_InitPartyMenuFromSummaryScreen);
}

static void Task_ShowPokemonSummaryScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 monIndex = gSprites[gTasks[taskId].data[3] >> 8].data[0];
        DestroyTask(taskId);
        ePartyMenu2.unk262 = 1;
        ShowPokemonSummaryScreen(gPlayerParty, monIndex, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuFromSummaryScreen, SUMMARY_MODE_NORMAL);
    }
}

static void CursorCb_Summary(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ShowPokemonSummaryScreen;
}

void DoPokemonMenu_Switch(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, SetupDefaultPartyMenuSwitchPokemon, HandleDefaultPartyMenu);
    Menu_EraseWindowRect(19, 0, 29, 19);
}

static void CursorCb_Switch(u8 taskId)
{
    Menu_DestroyCursor();
    ePartyMenu.twoMonActionCallback = SwitchSelectedMons;
    ePartyMenu2.pmTwoMonActionPromptTextId = PARTY_MSG_MOVE_TO_WHERE;
    DoPokemonMenu_Switch(taskId);
}

static void Task_HandleHeldItemPopupInput(u8 taskId)
{
    if (gMain.newKeys == DPAD_UP && sPokeMenuCursorPos != 0)
    {
        sPokeMenuCursorPos = Menu_MoveCursor(-1);
        PlaySE(SE_SELECT);
    }
    if (gMain.newKeys == DPAD_DOWN && sPokeMenuCursorPos != 2)
    {
        sPokeMenuCursorPos = Menu_MoveCursor(1);
        PlaySE(SE_SELECT);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        PartyMenuGetPopupMenuFunc(0, &sPartyPopupMenu_HeldItem, sCursorOptions, sPokeMenuCursorPos)(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        ClosePartyPopupMenu(0, &sPartyPopupMenu_HeldItem);
        CursorCb_Cancel2(taskId);
    }
}

static void Task_ShowHeldItemPopup(u8 taskId)
{
    ShowPartyPopupMenu(0, &sPartyPopupMenu_HeldItem, (void*)(sCursorOptions), 0);
    PrintPartyMenuPromptText(PARTY_MSG_DO_WHAT_WITH_ITEM, 2);
    gTasks[taskId].func = Task_HandleHeldItemPopupInput;
}

static void CursorCb_Item(u8 taskId)
{
    Menu_DestroyCursor();
    sPokeMenuCursorPos = 0;
    Menu_EraseWindowRect(19, 0, 29, 19);
    gTasks[taskId].func = Task_ShowHeldItemPopup;
}

static void Task_WriteMailToGiveMonAfterFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 mail = GetMonData(&gPlayerParty[GetCursorSelectionMonId(taskId)], MON_DATA_MAIL);
        DestroyTask(taskId);
        DoEasyChatScreen(EASY_CHAT_TYPE_MAIL, gSaveBlock1.mail[mail].words, CB2_ReturnToPartyMenuFromWritingMail, EASY_CHAT_PERSON_DISPLAY_NONE);
    }
}

static void Task_UpdateHeldItemSprite(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting != TRUE)
    {
        SetHeldItemIconVisibility(taskId, GetCursorSelectionMonId(taskId));
        PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
        gTasks[taskId].func = HandleDefaultPartyMenu;
    }
}

static void Task_HandleGiveHeldItemResult(u8 taskId)
{
    if (ItemIsMail(gSpecialVar_ItemId) && gPartyMenuActionResult != PARTY_MENU_RESULT_NONE)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_WriteMailToGiveMonAfterFade;
    }
    else
    {
        Menu_EraseWindowRect(0, 0, 29, 19);
        PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
        gTasks[taskId].func = HandleDefaultPartyMenu;
    }
}

static void Task_GiveHeldItemFromBag(u8 taskId)
{
    if (!gPaletteFade.active)
        PartyMenuTryGiveMonHeldItem(taskId, gSpecialVar_ItemId, Task_HandleGiveHeldItemResult);
}

static void Task_WriteMailToGiveMon(u8 taskId)
{
    u8 mail = GetMonData(&gPlayerParty[GetCursorSelectionMonId(taskId)], MON_DATA_MAIL);
    DestroyTask(taskId);
    DoEasyChatScreen(EASY_CHAT_TYPE_MAIL, gSaveBlock1.mail[mail].words, CB2_ReturnToPartyMenuFromWritingMail, EASY_CHAT_PERSON_DISPLAY_NONE);
}

static void Task_GiveMailFromFieldBag(u8 taskId)
{
    PartyMenuTryGiveMonHeldItem(taskId, gSpecialVar_ItemId, Task_WriteMailToGiveMon);
}

static void CB2_RunTasksForFieldPartyMenu(void)
{
    RunTasks();
}

static void CB2_InitPartyMenuForHeldItemFromBag(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gMonMenuSelection);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void CB2_InitPartyMenuAfterCancelingBag(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gMonMenuSelection);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            ePartyMenu2.unk262 = 3;
            ShowFieldPartyMenuForSelectedMon();
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void CB2_GiveHoldItem(void)
{
    if (ItemIsMail(gSpecialVar_ItemId))
    {
        u8 taskId = CreateTask(Task_GiveMailFromFieldBag, 0);
        gPaletteFade.bufferTransferDisabled = TRUE;
        CreatePartyMenuCursor(taskId, 0);
        SetPartyMenuCursorSelection(taskId, gMonMenuSelection);
        ChangePartyMenuSelection(taskId, 0);
        if (!(bool8)(GetMonData(&gPlayerParty[GetCursorSelectionMonId(taskId)], MON_DATA_HELD_ITEM)))
        {
            SetMainCallback2(CB2_RunTasksForFieldPartyMenu);
            return;
        }
        else
            DestroyTask(taskId);
    }
    gPaletteFade.bufferTransferDisabled = TRUE;
    if (gSpecialVar_ItemId)
    {
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, KEEP_BATTLE_TYPE_FLAGS, Task_GiveHeldItemFromBag, PARTY_MSG_NONE);
        SetMainCallback2(CB2_InitPartyMenuForHeldItemFromBag);
    }
    else
    {
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, KEEP_BATTLE_TYPE_FLAGS, Task_HandleSelectionMenuInput, PARTY_MSG_DO_WHAT_WITH_MON);
        SetMainCallback2(CB2_InitPartyMenuAfterCancelingBag);
    }
}

static void CB2_InitPartyMenuAfterWritingMail(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gMonMenuSelection);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void CB2_ReturnToPartyMenuFromWritingMail(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    if (gSpecialVar_Result == FALSE)
    {
        if (gPartyMenuItemId)
            RemoveBagItem(gPartyMenuItemId, 1);
        AddBagItem(GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HELD_ITEM), 1);
        TakeMailFromMon(&gPlayerParty[gMonMenuSelection]);
        SetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HELD_ITEM, &gPartyMenuItemId);
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, KEEP_BATTLE_TYPE_FLAGS, HandleDefaultPartyMenu, PARTY_MSG_CHOOSE_MON);
    }
    else
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, KEEP_BATTLE_TYPE_FLAGS, Task_DisplayGaveMailFromPartyMessage, PARTY_MSG_NONE);
    SetMainCallback2(CB2_InitPartyMenuAfterWritingMail);
}

static void Task_DisplayGaveMailFromPartyMessage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DisplayGiveHeldItemMessage(gMonMenuSelection, gSpecialVar_ItemId, FALSE);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

static void Task_SelectBagItemToGive(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_BagMenuFromParty);
        DestroyTask(taskId);
    }
}

static void CursorCb_Give(u8 taskId)
{
    gSelectedMonPartyId = GetCursorSelectionMonId(taskId);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_SelectBagItemToGive;
}

static void Task_ResetFieldPartyMenuAfterItemAction(u8 taskId)
{
    Task_ResetFieldPartyMenu(taskId);
}

static void CursorCb_TakeItem(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(19, 0, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    PartyMenuTryTakeMonHeldItem(taskId, Task_ResetFieldPartyMenuAfterItemAction);
}

static void CursorCb_TakeMail(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(19, 0, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    DoTakeMail(taskId, Task_ResetFieldPartyMenuAfterItemAction);
}

static void CursorCb_Mail(u8 taskId)
{
    Menu_DestroyCursor();
    sPokeMenuCursorPos = 0;
    Menu_EraseWindowRect(19, 0, 29, 19);
    ShowPartyPopupMenu(0, &sPartyPopupMenu_Mail, (void*) sCursorOptions, 0);
    gTasks[taskId].func = Task_HandleMailPopupInput;
}

static void Task_HandleMailPopupInput(u8 taskId)
{
    if (gMain.newAndRepeatedKeys == DPAD_UP)
    {
        PlaySE(SE_SELECT);
        if (sPokeMenuCursorPos == 0)
            sPokeMenuCursorPos = Menu_MoveCursor(sPartyPopupMenu_Mail.numChoices - 1);
        else
            sPokeMenuCursorPos = Menu_MoveCursor(-1);
    }
    if (gMain.newAndRepeatedKeys == DPAD_DOWN)
    {
        PlaySE(SE_SELECT);
        if (sPokeMenuCursorPos == sPartyPopupMenu_Mail.numChoices - 1)
            sPokeMenuCursorPos = Menu_MoveCursor(1 - sPartyPopupMenu_Mail.numChoices);
        else
            sPokeMenuCursorPos = Menu_MoveCursor(1);
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        PartyMenuGetPopupMenuFunc(0, &sPartyPopupMenu_Mail, sCursorOptions, sPokeMenuCursorPos)(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        ClosePartyPopupMenu(0, &sPartyPopupMenu_Mail);
        CursorCb_Cancel1(taskId);
    }
}

static void CursorCb_Read(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ReadHeldMail;
}

static void Task_ReadHeldMail(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 mail = GetMonData(&gPlayerParty[GetCursorSelectionMonId(taskId)], MON_DATA_MAIL);
        DestroyTask(taskId);
        ReadMail(&gSaveBlock1.mail[mail], CB2_ReturnToPartyMenuFromReadingMail, TRUE);
    }
}

static void CB2_ReturnToPartyMenuFromReadingMail(void)
{
    gLastViewedMonIndex = gMonMenuSelection;
    ePartyMenu2.unk262 = 4;
    CB2_ReturnToPartyMenuFromSummaryScreen();
}

static void Task_ResetFieldPartyMenu(u8 taskId)
{
    sPokeMenuCursorPos = 0;
    Menu_EraseWindowRect(19, 0, 29, 19);
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
    gTasks[taskId].func = HandleDefaultPartyMenu;
}

static void CursorCb_Cancel1(u8 taskId)
{
    Menu_DestroyCursor();
    PlaySE(SE_SELECT);
    Task_ResetFieldPartyMenu(taskId);
}

static void CursorCb_Cancel2(u8 taskId)
{
    Menu_DestroyCursor();
    PlaySE(SE_SELECT);
    Menu_EraseWindowRect(19, 0, 29, 19);
    PartyMenuEraseMsgBoxAndFrame();
    ShowFieldPartyMenu(sPokeMenuCursorPos);
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

#define IS_SOFTBOILED_MILKDRINK(ID)((ID == (FIELD_MOVE_MILK_DRINK) || ID == (FIELD_MOVE_SOFT_BOILED)))
#define IS_SURF(ID)((ID == (FIELD_MOVE_SURF)))
#define IS_FLY(ID)((ID == (FIELD_MOVE_FLY)))

#define tFieldMoveId data[11]

static void CursorCb_FieldMove(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    Menu_DestroyCursor();
    tFieldMoveId = sPokeMenuOptionsOrder[sPokeMenuCursorPos] - MENU_FIELD_MOVES;
    if (MenuHelpers_IsLinkActive() == TRUE)
    {
        Menu_EraseWindowRect(19, 0, 29, 19);
        if (IS_SOFTBOILED_MILKDRINK(tFieldMoveId))
            PrintPartyMenuPromptText(PARTY_MSG_CANT_USE_HERE, 0);
        else
            PrintPartyMenuPromptText(sFieldMoveCursorCallbacks[tFieldMoveId].msgId, 0);
        gTasks[taskId].func = Task_CancelAfterAorBPress;
    }
    else if (tFieldMoveId <= FIELD_MOVE_WATERFALL && FlagGet(FLAG_BADGE01_GET + tFieldMoveId) != TRUE)
    {
        // Field moves up to and including Waterfall require the corresponding Badge.
        Menu_EraseWindowRect(19, 0, 29, 19);
        PartyMenuEraseMsgBoxAndFrame();
        DisplayPartyMenuMessage(gText_CantUseUntilNewBadge, TRUE);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterBadgeMessage;
    }
    else
    {
        if (sFieldMoveCursorCallbacks[tFieldMoveId].fieldMoveFunc() == TRUE)
        {
            sPokeMenuCursorPos = 0;
            if (!IS_SOFTBOILED_MILKDRINK(tFieldMoveId))
            {
                gTasks[taskId].func = Task_ClosePartyMenuAndSetFieldMoveCB2;
                BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            }
            else
                ChooseMonForSoftboiled(taskId);
        }
        else
        {
            Menu_EraseWindowRect(19, 0, 29, 19);
            if (IS_SURF(tFieldMoveId) && TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
                PrintPartyMenuPromptText(PARTY_MSG_ALREADY_SURFING, 0);
            else
                PrintPartyMenuPromptText(sFieldMoveCursorCallbacks[tFieldMoveId].msgId, 0);
            gTasks[taskId].func = Task_CancelAfterAorBPress;
        }
    }
}

static void Task_ReturnToChooseMonAfterBadgeMessage(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting != TRUE && (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON)))
    {
        Menu_EraseWindowRect(0, 14, 29, 19);
        CursorCb_Cancel1(taskId);
    }
}

static void Task_ClosePartyMenuAndSetFieldMoveCB2(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (!IS_FLY(gTasks[taskId].tFieldMoveId) || ShouldDoBrailleRegisteelEffect())
            SetMainCallback2(CB2_ReturnToField);
        else
            SetMainCallback2(CB2_OpenFlyMap);
        DestroyTask(taskId);
    }
}

#undef tFieldMoveId

void FieldCallback_PrepareFadeInFromMenu(void)
{
    FadeInFromBlack();
    CreateTask(Task_FieldMoveWaitForFade, 8);
}

static void Task_FieldMoveWaitForFade(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
    {
        gFieldEffectArguments[0] = GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_SPECIES);
        gPostMenuFieldCallback();
        DestroyTask(taskId);
    }
}

static void Task_CancelAfterAorBPress(u8 taskId)
{
    if ((JOY_NEW(A_BUTTON)) || (JOY_NEW(B_BUTTON)))
    {
        Menu_EraseWindowRect(1, 17, 28, 18);
        CursorCb_Cancel1(taskId);
    }
}

static void FieldCallback_Surf(void)
{
    gFieldEffectArguments[0] = gMonMenuSelection;
    FieldEffectStart(FLDEFF_USE_SURF);
}

static bool8 SetUpFieldMove_Surf(void)
{
    if (PartyHasMonWithSurf() == TRUE && IsPlayerFacingSurfableFishableWater() == TRUE)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Surf;
        return TRUE;
    }
    return FALSE;
}

static void FieldCallback_Fly(void)
{
    gFieldEffectArguments[0] = gMonMenuSelection;
    FieldEffectStart(FLDEFF_USE_FLY);
}

static bool8 SetUpFieldMove_Fly(void)
{
    if (ShouldDoBrailleRegisteelEffect())
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = SetUpPuzzleEffectRegisteel;
        return TRUE;
    }
    if (Overworld_MapTypeAllowsTeleportAndFly(gMapHeader.mapType) == TRUE)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Fly;
        return TRUE;
    }
    return FALSE;
}

static void CB2_InitPartyMenuAfterFlyMap(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gMonMenuSelection);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void CB2_ReturnToPartyMenuFromFlyMap(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, KEEP_BATTLE_TYPE_FLAGS, HandleDefaultPartyMenu, PARTY_MSG_CHOOSE_MON);
    SetMainCallback2(CB2_InitPartyMenuAfterFlyMap);
}

static u16 UNUSED GetFieldMoveMonSpecies(void)
{
    return GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_SPECIES);
}

static void FieldCallback_Dive(void)
{
    gFieldEffectArguments[0] = gMonMenuSelection;
    FieldEffectStart(FLDEFF_USE_DIVE);
}

static bool8 SetUpFieldMove_Dive(void)
{
    gFieldEffectArguments[1] = TrySetDiveWarp();
    if (gFieldEffectArguments[1] != 0)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Dive;
        return TRUE;
    }
    return FALSE;
}

static void FieldCallback_Waterfall(void)
{
    gFieldEffectArguments[0] = gMonMenuSelection;
    FieldEffectStart(FLDEFF_USE_WATERFALL);
}

static bool8 SetUpFieldMove_Waterfall(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) == TRUE && IsPlayerSurfingNorth() == TRUE)
    {
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Waterfall;
        return TRUE;
    }
    return FALSE;
}

#if DEBUG
void Debug_TryUseWaterfall(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    if (MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) == TRUE
     && IsPlayerSurfingNorth() == TRUE)
        FieldCallback_Waterfall();
    else
        UnlockPlayerFieldControls();
}
#endif

static void UpdatePartyMenuForTMHM(void)
{
    u8 i;
    u8 tmHmIndex = gSpecialVar_ItemId - ITEM_TM_FOCUS_PUNCH;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            ClearPartyMonDescriptorStatus(i);
            if (
#if DEBUG
             gIsDebugMode == 0 &&
#endif
             (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) || !CanMonLearnTMHM(&gPlayerParty[i], tmHmIndex)))
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_NOT_ABLE_2);
            else if (MonKnowsMove(&gPlayerParty[i], ItemIdToBattleMoveId(gSpecialVar_ItemId)))
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_LEARNED);
            else
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_ABLE_2);
        }
    }
}

static void UpdatePartyMenuForEvolutionItem(void)
{
    u8 i;
    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES))
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG) || !GetEvolutionTargetSpecies(&gPlayerParty[i], EVO_MODE_ITEM_CHECK, gSpecialVar_ItemId))
            {
                ClearPartyMonDescriptorStatus(i);
                DrawMonDescriptorStatus(i, PARTYBOX_DESC_NO_USE);
            }
        }
    }
}

static void CB2_InitPartyMenuForItemUse(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            if (gPokemonItemUseType == ITEM_USE_SINGLE_MON)
            {
                switch (CheckIfItemIsTMHMOrEvolutionStone(gSpecialVar_ItemId))
                {
                case ITEM_IS_TM_HM:
                    UpdatePartyMenuForTMHM();
                    break;
                case ITEM_IS_EVOLUTION_STONE:
                    UpdatePartyMenuForEvolutionItem();
                    break;
                }
            }
            if (gMonMenuSelection > (PARTY_SIZE - 1) || !GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_SPECIES))
                gMonMenuSelection = 0;
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gMonMenuSelection);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void CB2_ShowPartyMenuForItemUse(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    switch (gPokemonItemUseType)
    {
    case ITEM_USE_SINGLE_MON:
        if (CheckIfItemIsTMHMOrEvolutionStone(gSpecialVar_ItemId) == ITEM_IS_TM_HM)
            SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_HandlePartyMenuItemUseInput, PARTY_MSG_TEACH_WHICH_MON);
        else
            SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_HandlePartyMenuItemUseInput, PARTY_MSG_USE_ON_WHICH_MON);
        break;
    case ITEM_USE_ALL_MONS:
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_UseItemOnAllPartyMons, PARTY_MSG_NONE);
        break;
    case ITEM_USE_GIVE_ITEM:
    case ITEM_USE_GIVE_MAIL:
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_HandlePartyMenuItemUseInput, PARTY_MSG_GIVE_TO_WHICH_MON);
        break;
    }
    SetMainCallback2(CB2_InitPartyMenuForItemUse);
}

void Task_HandlePartyMenuItemUseInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (HandleDefaultPartyMenuInput(taskId))
        {
        case A_BUTTON:
            gMonMenuSelection = GetCursorSelectionMonId(taskId);
            if (GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_IS_EGG))
                PlaySE(SE_FAILURE);
            else
            {
                PartyMenuEraseMsgBoxAndFrame();
                if (gPokemonItemUseType == ITEM_USE_SINGLE_MON)
                    gPokemonItemUseCallback(taskId, gSpecialVar_ItemId, Task_ClosePartyMenuAndReturnToBag);
                if (gPokemonItemUseType == ITEM_USE_GIVE_ITEM)
                {
                    PlaySE(SE_SELECT);
                    PartyMenuTryGiveMonHeldItem(taskId, gSpecialVar_ItemId, Task_HandleBagGiveItemResult);
                }
                if (gPokemonItemUseType == ITEM_USE_GIVE_MAIL)
                {
                    PlaySE(SE_SELECT);
                    PartyMenuTryGiveMonMail(taskId, Task_FadeOutToMailbox);
                }
            }
            break;
        case B_BUTTON:
            gMonMenuSelection = GetCursorSelectionMonId(taskId);
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            if (gPokemonItemUseType == ITEM_USE_SINGLE_MON || gPokemonItemUseType == ITEM_USE_GIVE_ITEM)
                gTasks[taskId].func = Task_ReturnToBagMenu;
            if (gPokemonItemUseType == ITEM_USE_GIVE_MAIL)
                gTasks[taskId].func = Task_FadeOutToMailbox;
            break;
        }
    }
}

static void Task_UseItemOnAllPartyMons(u8 taskId)
{
    if (!gPaletteFade.active)
        gPokemonItemUseCallback(taskId, gSpecialVar_ItemId, Task_ClosePartyMenuAndReturnToBag);
}

static void Task_ClosePartyMenuAndReturnToBag(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ReturnToBagMenu;
}

static void Task_ReturnToBagMenu(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_ReturnToBagMenuPocket);
        DestroyTask(taskId);
    }
}

static void Task_ReturnToMailboxAfterFade(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(Mailbox_ReturnToMailListAfterDeposit);
        DestroyTask(taskId);
    }
}

static void Task_FadeOutToMailbox(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ReturnToMailboxAfterFade;
}

static void Task_HandleBagGiveItemResult(u8 taskId)
{
    if (gPartyMenuActionResult == PARTY_MENU_RESULT_WRITE_MAIL)
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_WriteMailToGiveMonFromBag;
    }
    else
        Task_ClosePartyMenuAndReturnToBag(taskId);
}

static void Task_WriteMailToGiveMonFromBag(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 mail;

        gMonMenuSelection = GetCursorSelectionMonId(taskId);
        mail = GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_MAIL);
        DestroyTask(taskId);
        DoEasyChatScreen(EASY_CHAT_TYPE_MAIL, gSaveBlock1.mail[mail].words, CB2_ReturnToPartyOrBagMenuFromWritingMail, EASY_CHAT_PERSON_DISPLAY_NONE);
    }
}

static void CB2_InitPartyMenuAfterWritingBagMail(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gMonMenuSelection);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void CB2_ReturnToPartyOrBagMenuFromWritingMail(void)
{
    MainCallback callback;

    gPaletteFade.bufferTransferDisabled = TRUE;
    if (gSpecialVar_Result == FALSE)
    {
        if (gPartyMenuItemId)
            RemoveBagItem(gPartyMenuItemId, 1);
        AddBagItem(GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HELD_ITEM), 1);
        TakeMailFromMon(&gPlayerParty[gMonMenuSelection]);
        SetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HELD_ITEM, &gPartyMenuItemId);
        CreateTask(Task_ReturnToBagMenu, 5);
        gPaletteFade.bufferTransferDisabled = FALSE;
        callback = CB2_UpdatePartyMenu;
    }
    else
    {
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_DisplayGaveMailFromBagMessage, PARTY_MSG_NONE);
        callback = CB2_InitPartyMenuAfterWritingBagMail;
    }
    SetMainCallback2(callback);
}

static void Task_DisplayGaveMailFromBagMessage(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DisplayGiveHeldItemMessage(gMonMenuSelection, gSpecialVar_ItemId, TRUE);
        gTasks[taskId].func = Task_ClosePartyMenuAndReturnToBagAfterText;
    }
}

static void Task_ClosePartyMenuAndReturnToBagAfterText(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting != TRUE)
        Task_ClosePartyMenuAndReturnToBag(taskId);
}

void Task_ExitPartyMenuToBag(u8 taskId)
{
    Task_ClosePartyMenuAndReturnToBag(taskId);
}

static void CB2_InitPartyMenuForMoveLearning(void)
{
    while (1)
    {
        if (InitPartyMenu() == TRUE)
        {
            SetPartyMenuCursorSelection(ePartyMenu2.menuHandlerTaskId, gLastViewedMonIndex);
            ChangePartyMenuSelection(ePartyMenu2.menuHandlerTaskId, 0);
            SetMainCallback2(CB2_UpdatePartyMenu);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void CB2_ReturnToPartyMenuWhileLearningMove(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    if (GetMoveSlotToReplace() != MAX_MON_MOVES)
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_DisplayPartyMenuForgotMoveMessage, PARTY_MSG_NONE);
    else
        SetPartyMenuSettings(PARTY_MENU_TYPE_FIELD, 0, Task_ReturnToPartyMenuAndStopLearningMove, PARTY_MSG_NONE);
    SetMainCallback2(CB2_InitPartyMenuForMoveLearning);
}

void SetTaskToWaitForLinkRecvQueueSpace(u32 taskId)
{
    gSavedTaskFuncForLinkRecvQueueSpace = gTasks[taskId].func;
    gTasks[taskId].func = Task_WaitForLinkRecvQueueSpace;
    Task_WaitForLinkRecvQueueSpace(taskId);
}

static void Task_WaitForLinkRecvQueueSpace(u8 taskId)
{
    if (Overworld_IsRecvQueueAtMax() != TRUE)
        gTasks[taskId].func = gSavedTaskFuncForLinkRecvQueueSpace;
}
