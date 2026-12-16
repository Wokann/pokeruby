#include "global.h"
#include "constants/songs.h"
#include "decoration.h"
#include "event_scripts.h"
#include "ewram.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "international_string_util.h"
#include "item.h"
#include "item_menu.h"
#include "constants/items.h"
#include "constants/item.h"
#include "constants/rgb.h"
#include "list_menu.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "player_pc.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"

// Top level PC menu options
enum {
    MENU_ITEMSTORAGE,
    MENU_MAILBOX,
    MENU_DECORATION,
    MENU_TURNOFF
};

// Item storage menu options
enum {
    MENU_WITHDRAW,
    MENU_DEPOSIT,
    MENU_TOSS,
    MENU_EXIT
};

// Mailbox mail options
enum {
    MAILBOX_READ,
    MAILBOX_MOVE_TO_BAG,
    MAILBOX_GIVE,
    MAILBOX_CANCEL,
};

// Message IDs for Item Storage
enum {
    MSG_SWITCH_WHICH_ITEM = 0xFFF7,
    MSG_OKAY_TO_THROW_AWAY,
    MSG_TOO_IMPORTANT,
    MSG_NO_MORE_ROOM,
    MSG_THREW_AWAY_ITEM,
    MSG_HOW_MANY_TO_TOSS,
    MSG_WITHDREW_ITEM,
    MSG_HOW_MANY_TO_WITHDRAW,
    MSG_GO_BACK_TO_PREV
};

#define tCursorPos        data[0]
#define tItemsAbove       data[1]
#define tUsedSlots        data[2]
#define tQuantity         data[3]
#define tPageItems        data[4]
#define tStorageMenu      data[6]
#define tSwapItemIndex    data[8]
#define tSwitchModeActive data[9]

// Read the ROM item table as pairs of halfwords to match the original indexing.
#define NEW_GAME_PC_ITEMS(i, type) ((u16)((u16 *)sNewGamePCItems + type)[i * 2])

// defined and used in the above macro
enum
{
    PC_ITEM_ID,
    PC_QUANTITY
};

static EWRAM_DATA const u8 *sTopMenuOptionOrder = NULL;

static u8 sTopMenuNumOptions;

static void InitPlayerPCMenu(u8 taskId);
static void PlayerPCProcessMenuInput(u8 taskId);
static void InitItemStorageMenu(u8 var);
static void ItemStorageMenuPrint(const u8 *textPtr);
static void ItemStorageMenuProcessInput(u8 taskId);
static void ItemStorage_ProcessInput(u8 taskId);
static void SetPlayerPCListCount(u8 taskId);
static void ItemStorage_DoItemAction(u8 taskId);
static void ItemStorage_ExitItemList(u8 taskId);
static void ItemStorage_HandleQuantityRolling(u8 taskId);
static void ItemStorage_DoItemWithdraw(u8 taskId);
static void ItemStorage_DoItemToss(u8 taskId);
static void ItemStorage_HandleRemoveItem(u8 taskId);
static void ItemStorage_HandleErrorMessageInput(u8 taskId);
static void ItemStorage_ReturnToListInput(u8 taskId);
static void ItemStorage_FinishItemSwap(u8 taskId, bool8 canceled);
static void ItemStorage_DrawItemList(u8);
static void ItemStorage_PrintItemPcResponse(u16);
static void ItemStorage_DrawBothListAndDescription(u8);
static void ItemStorage_CreateListMenu(u8 taskId, u8 var);
static void ItemStorage_LoadPalette(void);
static u8 GetMailboxMailCount(void);
static void Mailbox_CompactMailList(void);
static void Mailbox_DrawMailboxMenu(u8 taskId);
static void Mailbox_ProcessInput(u8 taskId);
static void Mailbox_CloseScrollIndicators(void);
static void Mailbox_PrintWhatToDoWithPlayerMailText(u8 taskId);
static void Mailbox_TurnOff(u8);
static void Mailbox_PrintMailOptions(u8 taskId);
static void Mailbox_MailOptionsProcessInput(u8 taskId);
static void Mailbox_FadeAndReadMail(u8 taskId);
static void Mailbox_ReturnToFieldFromReadMail(void);
static void Mailbox_AskConfirmMoveToBag(u8 taskId);
static void Mailbox_DoGiveMailPokeMenu(u8 taskId);
static void Mailbox_NoPokemonForMail(u8 taskId);
static void Mailbox_Cancel(u8 taskId);
static void Mailbox_DrawMailMenuAndDoProcessInput(u8);
static void PlayerPC_ItemStorage(u8 taskId);
static void PlayerPC_Mailbox(u8 taskId);
static void PlayerPC_Decoration(u8 taskId);
static void PlayerPC_TurnOff(u8 taskId);
static void ItemStorage_Withdraw(u8 taskId);
static void ItemStorage_Deposit(u8 taskId);
static void ItemStorage_Toss(u8 taskId);
static void ItemStorage_Exit(u8 taskId);
static void ItemStorage_TossItemYes(u8 taskId);
static void ItemStorage_TossItemNo(u8 taskId);
static void Mailbox_DoMailMoveToBag(u8 taskId);
static void Mailbox_CancelMoveToBag(u8 taskId);
static void Mailbox_DoMailRead(u8 taskId);
static void Mailbox_MoveToBag(u8 taskId);
static void Mailbox_Give(u8 taskId);
static void Mailbox_Cancel(u8 taskId);

static const u8 *const sItemStorage_OptionDescriptions[] =
{
    [MENU_WITHDRAW] = gText_TakeOutItemsFromPC,
    [MENU_DEPOSIT]  = gText_StoreItemsInPC,
    [MENU_TOSS]     = gText_ThrowAwayItemsInPC,
    [MENU_EXIT]     = gText_GoBackPrevMenu
};

static const struct MenuAction sPlayerPCMenuActions[] =
{
    [MENU_ITEMSTORAGE] = { gText_ItemStorage, {PlayerPC_ItemStorage} },
    [MENU_MAILBOX]     = { gText_Mailbox,     {PlayerPC_Mailbox} },
    [MENU_DECORATION]  = { gText_Decoration,  {PlayerPC_Decoration} },
    [MENU_TURNOFF]     = { gText_TurnOff,     {PlayerPC_TurnOff} }
};

static const u8 sBedroomPC_OptionOrder[] =
{
    MENU_ITEMSTORAGE,
    MENU_MAILBOX,
    MENU_DECORATION,
    MENU_TURNOFF
};
#define NUM_BEDROOM_PC_OPTIONS ARRAY_COUNT(sBedroomPC_OptionOrder)

static const u8 sPlayerPC_OptionOrder[] =
{
    MENU_ITEMSTORAGE,
    MENU_MAILBOX,
    MENU_TURNOFF
};
#define NUM_PLAYER_PC_OPTIONS ARRAY_COUNT(sPlayerPC_OptionOrder)

static const struct MenuAction sItemStorage_MenuActions[] =
{
    [MENU_WITHDRAW] = { gText_WithdrawItem, {ItemStorage_Withdraw} },
    [MENU_DEPOSIT]  = { gText_DepositItem, {ItemStorage_Deposit} },
    [MENU_TOSS]     = { gText_TossItem, {ItemStorage_Toss} },
    [MENU_EXIT]     = { gText_Exit, {ItemStorage_Exit} }
};

static const struct YesNoFuncTable ItemTossYesNoFuncs = // ItemTossYesNoFuncs
{
    ItemStorage_TossItemYes,
    ItemStorage_TossItemNo
};

static const struct YesNoFuncTable ResumeFromWithdrawYesNoFuncList = // ResumeFromWithdrawYesNoFuncList
{
    Mailbox_DoMailMoveToBag,
    Mailbox_CancelMoveToBag
};

static const struct ItemSlot sNewGamePCItems[] =
{
    { ITEM_POTION, 1 },
    { ITEM_NONE, 0 }
};

static const struct MenuAction gMailboxMailOptions[] =
{
    [MAILBOX_READ]        = { gText_Read, {Mailbox_DoMailRead} },
    [MAILBOX_MOVE_TO_BAG] = { gText_MoveToBag, {Mailbox_MoveToBag} },
    [MAILBOX_GIVE]        = { gText_Give2, {Mailbox_Give} },
    [MAILBOX_CANCEL]      = { gText_Cancel2, {Mailbox_Cancel} }
};

static const u8 gNonSelectedItemFormattedText[] = _("{STR_VAR_1}{CLEAR_TO 80}");
static const u8 gSelectedItemFormattedText[] = _("{COLOR RED}{STR_VAR_1}{CLEAR_TO 80}");
static const u8 gNonSelectedItemQuantityFormatText[] = _("{STR_VAR_1}");
static const u8 gSelectedItemQuantityFormatText[] = _("{COLOR RED}{STR_VAR_1}");
static const u8 sEmptyItemQuantityText[] = _("{CLEAR_TO 32}");

void NewGameInitPCItems(void)
{
    u8 i = 0;
    ClearItemSlots(gSaveBlock1.pcItems, ARRAY_COUNT(gSaveBlock1.pcItems));

    while (TRUE)
    {
        if (NEW_GAME_PC_ITEMS(i, PC_ITEM_ID) == ITEM_NONE || NEW_GAME_PC_ITEMS(i, PC_QUANTITY) == 0)
            break;
        if (AddPCItem(NEW_GAME_PC_ITEMS(i, PC_ITEM_ID), NEW_GAME_PC_ITEMS(i, PC_QUANTITY)) != TRUE)
            break;
        i++;
    }
}

void BedroomPC(void)
{
    sTopMenuOptionOrder = sBedroomPC_OptionOrder;
    sTopMenuNumOptions = NUM_BEDROOM_PC_OPTIONS;
    DisplayItemMessageOnField(CreateTask(TaskDummy, 0), gText_WhatWouldYouLike, InitPlayerPCMenu, 0);
}

void PlayerPC(void)
{
    sTopMenuOptionOrder = sPlayerPC_OptionOrder;
    sTopMenuNumOptions = NUM_PLAYER_PC_OPTIONS;
    DisplayItemMessageOnField(CreateTask(TaskDummy, 0), gText_WhatWouldYouLike, InitPlayerPCMenu, 0);
}

static void InitPlayerPCMenu(u8 taskId)
{
    Menu_DrawStdWindowFrame(0, 0, 10, sTopMenuNumOptions * 2 + 1);
    PrintMenuActionTexts(1, 1, sTopMenuNumOptions, sPlayerPCMenuActions, sTopMenuOptionOrder);
    InitMenu(0, 1, 1, sTopMenuNumOptions, 0, 9);
    gTasks[taskId].func = PlayerPCProcessMenuInput;
}

static void PlayerPCProcessMenuInput(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(-1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(1);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        Menu_DestroyCursor();
        PlaySE(SE_SELECT);
        sPlayerPCMenuActions[sTopMenuOptionOrder[Menu_GetCursorPos()]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        Menu_DestroyCursor();
        PlaySE(SE_SELECT);
        sPlayerPCMenuActions[sTopMenuOptionOrder[sTopMenuNumOptions - 1]].func.void_u8(taskId); // run EXIT.
    }
}

void ReshowPlayerPC(u8 var)
{
    DisplayItemMessageOnField(var, gText_WhatWouldYouLike, InitPlayerPCMenu, 0);
}

static void PlayerPC_ItemStorage(u8 taskId)
{
    InitItemStorageMenu(MENU_WITHDRAW);
    gTasks[taskId].func = ItemStorageMenuProcessInput;
}

static void PlayerPC_Mailbox(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 10, 9);
    gPlayerPCItemPageInfo.count = GetMailboxMailCount();

    if (gPlayerPCItemPageInfo.count == 0)
        DisplayItemMessageOnField(taskId, gText_NoMailHere, ReshowPlayerPC, 0);
    else
    {
        gPlayerPCItemPageInfo.cursorPos = 0;
        gPlayerPCItemPageInfo.itemsAbove = 0;
        Mailbox_CompactMailList();
        SetPlayerPCListCount(taskId);
        Mailbox_DrawMailboxMenu(taskId);
        gTasks[taskId].func = Mailbox_ProcessInput;
    }
}

static void PlayerPC_Decoration(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 10, 9);
    DoPlayerRoomDecorationMenu(taskId);
}

static void PlayerPC_TurnOff(u8 taskId)
{
    if (sTopMenuNumOptions == NUM_BEDROOM_PC_OPTIONS) // if the option count is 4, we are at the bedroom PC and not player PC, so do gender specific handling.
    {
        Menu_EraseWindowRect(0, 0, 0x1D, 0x13);

        if (gSaveBlock2.playerGender == MALE)
            ScriptContext_SetupScript(LittlerootTown_BrendansHouse_2F_EventScript_TurnOffPlayerPC);
        else
            ScriptContext_SetupScript(LittlerootTown_MaysHouse_2F_EventScript_TurnOffPlayerPC);
    }
    else
    {
        Menu_EraseWindowRect(0, 0, 10, 9);
        ScriptContext_Enable();
    }
    DestroyTask(taskId);
}

static void InitItemStorageMenu(u8 var)
{
    Menu_EraseWindowRect(0, 0, 10, 9);
    Menu_DrawStdWindowFrame(0, 0, 11, 9);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(sItemStorage_MenuActions), (struct MenuAction *)sItemStorage_MenuActions);
    InitMenu(0, 1, 1, ARRAY_COUNT(sItemStorage_MenuActions), var, 10);
    ItemStorageMenuPrint(sItemStorage_OptionDescriptions[var]);
}

static void ItemStorageMenuPrint(const u8 *textPtr)
{
    Menu_BlankWindowRect(2, 15, 27, 18);
    Menu_PrintText(textPtr, 2, 15);
}

static void ItemStorageMenuProcessInput(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(-1);
        ItemStorageMenuPrint(sItemStorage_OptionDescriptions[Menu_GetCursorPos()]);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(1);
        ItemStorageMenuPrint(sItemStorage_OptionDescriptions[Menu_GetCursorPos()]);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sItemStorage_MenuActions[Menu_GetCursorPos()].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        Menu_DestroyCursor();
        PlaySE(SE_SELECT);
        sItemStorage_MenuActions[MENU_EXIT].func.void_u8(taskId);
    }
}

static void Task_ItemStorage_Deposit(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        CB2_GoToItemDepositMenu();
        DestroyTask(taskId);
    }
}

static void ItemStorage_Deposit(u8 taskId)
{
    gTasks[taskId].func = Task_ItemStorage_Deposit;
    FadeScreen(FADE_TO_BLACK, 0);
}

static void ItemStorage_HandleReturnToProcessInput(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
        gTasks[taskId].func = ItemStorageMenuProcessInput;
}

void ItemStorage_ReshowAfterBagMenu(void)
{
    Menu_DisplayDialogueFrame();
    InitItemStorageMenu(MENU_DEPOSIT);
    CreateTask(ItemStorage_HandleReturnToProcessInput, 0);
    FadeInFromBlack();
}

static void ItemStorage_Withdraw(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    Menu_DestroyCursor();
    Menu_EraseWindowRect(0, 0, 11, 9);
    tUsedSlots = CountUsedPCItemSlots();

    if (tUsedSlots != 0)
    {
        Menu_EraseWindowRect(0, 14, 29, 19);
        tStorageMenu = MENU_WITHDRAW;
        tCursorPos = 0;
        tItemsAbove = 0;
        SetPlayerPCListCount(taskId);
        ItemStorage_CreateListMenu(taskId, MENU_WITHDRAW);
        gTasks[taskId].func = ItemStorage_ProcessInput;
    }
    else
        DisplayItemMessageOnField(taskId, gText_NoItems, PlayerPC_ItemStorage, 0);
}

static void ItemStorage_Toss(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    Menu_DestroyCursor();
    Menu_EraseWindowRect(0, 0, 11, 9);
    tUsedSlots = CountUsedPCItemSlots();

    if (tUsedSlots != 0)
    {
        Menu_EraseWindowRect(0, 14, 29, 19);
        tStorageMenu = MENU_TOSS;
        tCursorPos = 0;
        tItemsAbove = 0;
        SetPlayerPCListCount(taskId);
        ItemStorage_CreateListMenu(taskId, MENU_TOSS);
        gTasks[taskId].func = ItemStorage_ProcessInput;
    }
    else
        DisplayItemMessageOnField(taskId, gText_NoItems, PlayerPC_ItemStorage, 0);
}

static void ItemStorage_Exit(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(0, 0, 11, 9);
    ReshowPlayerPC(taskId);
}

static void SetPlayerPCListCount(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tUsedSlots > 7) // we have a full page, so set the num of page items appropriately.
        tPageItems = 8;
    else
        tPageItems = tUsedSlots + 1; // there are not enough items to fill a full page; take the # of items and add 1 for the cancel button.

    if (gPlayerPCItemPageInfo.count > 7)
        gPlayerPCItemPageInfo.pageItems = 8;
    else
        gPlayerPCItemPageInfo.pageItems = gPlayerPCItemPageInfo.count + 1;
}

static void ItemStorage_ProcessInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 trueIndex;

    if (JOY_REPEAT(DPAD_UP))
    {
        if(tCursorPos != 0) // did the cursor move physically upwards?
        {
            PlaySE(SE_SELECT);
            tCursorPos = Menu_MoveCursor(-1);
            trueIndex = tItemsAbove + tCursorPos;
            if (tSwitchModeActive == FALSE) // are we not currently switching items?
            {
                if (trueIndex == tUsedSlots) // if the cursor is on top of cancel, print the go back to prev description.
                {
                    ItemStorage_PrintItemPcResponse(MSG_GO_BACK_TO_PREV);
                }
                else
                {
                    ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[trueIndex].itemId);
                }
            }
        }
        else // the page cursor is at the top. but we may not be at the top of the true index list, so do another check.
        {
            if (tItemsAbove == 0) // did the cursor not move due to being at the top of the list?
                return;

            PlaySE(SE_SELECT);
            tItemsAbove--;
            ItemStorage_DrawBothListAndDescription(taskId);

            if (tSwitchModeActive != FALSE)
                Menu_MoveCursor(0); // don't move the cursor. it's at the top of the page index, but not the true index.
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN)) // _0813A306
    {
        if(tCursorPos != tPageItems - 1)
        {
            PlaySE(SE_SELECT);
            tCursorPos = Menu_MoveCursor(1);
            trueIndex = tItemsAbove + tCursorPos;

            if(tSwitchModeActive != FALSE)
                return;

            if (trueIndex == tUsedSlots)
                ItemStorage_PrintItemPcResponse(MSG_GO_BACK_TO_PREV); // probably further down
            else
                ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[trueIndex].itemId);
        }
        else if(tItemsAbove + tCursorPos != tUsedSlots)
        {
            PlaySE(SE_SELECT);
            tItemsAbove++;
            ItemStorage_DrawBothListAndDescription(taskId);

            if (tSwitchModeActive != FALSE)
                Menu_MoveCursor(0);
        }
    }
    else if (JOY_NEW(SELECT_BUTTON)) // _0813A3A0
    {
        if (tSwitchModeActive == FALSE)
        {
            if (tCursorPos + tItemsAbove != tUsedSlots) // you cannot swap the Cancel button.
            {
                PlaySE(SE_SELECT);
                tSwitchModeActive = TRUE;
                tSwapItemIndex = tItemsAbove + tCursorPos;
                ItemStorage_PrintItemPcResponse(MSG_SWITCH_WHICH_ITEM);
            }
            // _0813A3DC
            ItemStorage_DrawItemList(taskId);
        }
        else // _0813A3E8
        {
            PlaySE(SE_SELECT);
            ItemStorage_FinishItemSwap(taskId, FALSE);
            ItemStorage_DrawBothListAndDescription(taskId);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if(tSwitchModeActive == FALSE)
        {
            if(tItemsAbove + tCursorPos != tUsedSlots)
            {
                ItemStorage_DoItemAction(taskId);
            }
            else
            {
                ItemStorage_ExitItemList(taskId);
            }
        }
        else
        {
            ItemStorage_FinishItemSwap(taskId, FALSE);
            ItemStorage_DrawBothListAndDescription(taskId);
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if(tSwitchModeActive == FALSE)
        {
            Menu_DestroyCursor();
            ItemStorage_ExitItemList(taskId);
        }
        else
        {
            ItemStorage_FinishItemSwap(taskId, TRUE);
            ItemStorage_DrawBothListAndDescription(taskId);
        }
    }
}

static void ItemStorage_ExitItemList(u8 taskId)
{
    FreeScrollIndicatorPalette();
    DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);
    DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    Menu_EraseWindowRect(0, 0, 29, 19);
    Menu_DisplayDialogueFrame();
    InitItemStorageMenu(gTasks[taskId].tStorageMenu);
    gTasks[taskId].func = ItemStorageMenuProcessInput;
}

static void ItemStorage_DoItemAction(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 trueIndex = tCursorPos + tItemsAbove;

    PauseScrollIndicatorArrow(SCROLL_ARROW_UP);
    PauseScrollIndicatorArrow(SCROLL_ARROW_DOWN);

    if(tStorageMenu == MENU_WITHDRAW)
    {
        if(gSaveBlock1.pcItems[trueIndex].quantity == 1)
        {
            tQuantity = 1;
            ItemStorage_DoItemWithdraw(taskId);
            return;
        }
        else // _0813A50C
        {
            ItemStorage_PrintItemPcResponse(MSG_HOW_MANY_TO_WITHDRAW);
        }
    }
    else if(gSaveBlock1.pcItems[trueIndex].quantity == 1) // _0813A518
    {
        tQuantity = 1;
        ItemStorage_DoItemToss(taskId);
        return;
    }
    else
    {
        ItemStorage_PrintItemPcResponse(MSG_HOW_MANY_TO_TOSS);
    }
    tQuantity = 1;
    Menu_DrawStdWindowFrame(6, 8, 13, 11);
    PrintItemQuantityAt(tQuantity, STR_CONV_MODE_RIGHT_ALIGN, 8, 9, 3);
    gTasks[taskId].func = ItemStorage_HandleQuantityRolling;
}

static void ItemStorage_HandleQuantityRolling(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 trueIndex = tCursorPos + tItemsAbove;

    if (JOY_REPEAT(DPAD_UP))
    {
        if(tQuantity != gSaveBlock1.pcItems[trueIndex].quantity)
            tQuantity++;
        else
            tQuantity = 1; // you are at the max amount of items you have when you press Up, set your quantity back to 1.

        PrintItemQuantityAt(tQuantity, STR_CONV_MODE_RIGHT_ALIGN, 8, 9, 3); // print quantity?
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if(tQuantity != 1)
            tQuantity--;
        else
            tQuantity = gSaveBlock1.pcItems[trueIndex].quantity; // you are at 0 when you press down, set your quantity to the amount you have.

        PrintItemQuantityAt(tQuantity, STR_CONV_MODE_RIGHT_ALIGN, 8, 9, 3); // print quantity?
    }
    else if (JOY_REPEAT(DPAD_LEFT)) // reduce by 10.
    {
        tQuantity -= 10;

        if(tQuantity <= 0)
            tQuantity = 1; // dont underflow or allow 0!

        PrintItemQuantityAt(tQuantity, STR_CONV_MODE_RIGHT_ALIGN, 8, 9, 3); // print quantity?
    }
    else if (JOY_REPEAT(DPAD_RIGHT)) // add 10.
    {
        tQuantity += 10;

        if(tQuantity > gSaveBlock1.pcItems[trueIndex].quantity)
            tQuantity = gSaveBlock1.pcItems[trueIndex].quantity; // dont overflow!

        PrintItemQuantityAt(tQuantity, STR_CONV_MODE_RIGHT_ALIGN, 8, 9, 3); // print quantity?
    }
    else if (JOY_NEW(A_BUTTON)) // confirm quantity.
    {
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(6, 6, 0xD, 0xB);

        if(tStorageMenu == MENU_WITHDRAW)
            ItemStorage_DoItemWithdraw(taskId);
        else
            ItemStorage_DoItemToss(taskId);
    }
    else if (JOY_NEW(B_BUTTON)) // cancel quantity.
    {
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(6, 6, 0xD, 0xB);
        StartScrollIndicatorArrow(SCROLL_ARROW_UP);
        StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
        ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[tItemsAbove + tCursorPos].itemId); // why not use trueIndex?
        gTasks[taskId].func = ItemStorage_ProcessInput;
    }
}

static void ItemStorage_DoItemWithdraw(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 trueIndex = tCursorPos + tItemsAbove;

    if(AddBagItem(gSaveBlock1.pcItems[trueIndex].itemId, tQuantity) == TRUE) // add item works.
    {
        CopyItemName(gSaveBlock1.pcItems[trueIndex].itemId, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, tQuantity, STR_CONV_MODE_LEFT_ALIGN, 3);
        ItemStorage_PrintItemPcResponse(MSG_WITHDREW_ITEM);
        gTasks[taskId].func = ItemStorage_HandleRemoveItem;
    }
    else
    {
        tQuantity = 0;
        ItemStorage_PrintItemPcResponse(MSG_NO_MORE_ROOM);
        gTasks[taskId].func = ItemStorage_HandleErrorMessageInput;
    }
}

static void ItemStorage_DoItemToss(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    u8 pos = tCursorPos + tItemsAbove;

    if (!GetItemImportance(gSaveBlock1.pcItems[pos].itemId))
    {
        CopyItemName(gSaveBlock1.pcItems[pos].itemId, gStringVar1);
        ConvertIntToDecimalStringN(gStringVar2, tQuantity, STR_CONV_MODE_LEFT_ALIGN, 3);
        ItemStorage_PrintItemPcResponse(MSG_OKAY_TO_THROW_AWAY);
        DisplayYesNoMenu(7, 6, 1);
        DoYesNoFuncWithChoice(taskId, (struct YesNoFuncTable *)&ItemTossYesNoFuncs);
    }
    else
    {
        tQuantity = 0;
        ItemStorage_PrintItemPcResponse(MSG_TOO_IMPORTANT);
        gTasks[taskId].func = ItemStorage_HandleRemoveItem;
    }
}

static void ItemStorage_TossItemYes(u8 taskId)
{
    Menu_EraseWindowRect(0x6, 0x6, 0xD, 0xB);
    ItemStorage_PrintItemPcResponse(MSG_THREW_AWAY_ITEM);
    gTasks[taskId].func = ItemStorage_HandleRemoveItem;
}

static void ItemStorage_TossItemNo(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    Menu_EraseWindowRect(0x6, 0x6, 0xD, 0xB);
    InitMenu(0, 16, 2, tPageItems, tCursorPos, 0xD);
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[tItemsAbove + tCursorPos].itemId);
    gTasks[taskId].func = ItemStorage_ProcessInput;
}

static void ItemStorage_HandleRemoveItem(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 oldNumItems;

    if (JOY_NEW(A_BUTTON) || gMain.newKeys == B_BUTTON)
    {
        RemovePCItem(tCursorPos + tItemsAbove, tQuantity);
        oldNumItems = tUsedSlots;
        tUsedSlots = CountUsedPCItemSlots();

        if(oldNumItems != tUsedSlots && oldNumItems < tPageItems + tItemsAbove && tItemsAbove != 0)
            tItemsAbove--;

        SetPlayerPCListCount(taskId);
        ItemStorage_ReturnToListInput(taskId);
        InitMenu(0, 16, 2, tPageItems, tCursorPos, 0xD);
    }
}

static void ItemStorage_HandleErrorMessageInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_NEW(A_BUTTON) || gMain.newKeys == B_BUTTON)
    {
        ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[tItemsAbove + tCursorPos].itemId);
        StartScrollIndicatorArrow(SCROLL_ARROW_UP);
        StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
        gTasks[taskId].func = ItemStorage_ProcessInput;
    }
}

static void ItemStorage_ReturnToListInput(u8 taskId)
{
    Menu_EraseWindowRect(0x6, 0x6, 0xD, 0xB);
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    ItemStorage_DrawBothListAndDescription(taskId);
    gTasks[taskId].func = ItemStorage_ProcessInput;
}

static void ItemStorage_FinishItemSwap(u8 taskId, bool8 canceled)
{
    s16 *data = gTasks[taskId].data;
    u8 trueIndex = tItemsAbove + tCursorPos;

    tSwitchModeActive = FALSE;

    if((u8)tUsedSlots > trueIndex && (u8)tSwapItemIndex != trueIndex && canceled == FALSE)
    {
        struct ItemSlot itemSlot;
        SWAP(gSaveBlock1.pcItems[tSwapItemIndex], gSaveBlock1.pcItems[trueIndex], itemSlot);
        return;
    }
    else if(trueIndex == tUsedSlots)
    {
        ItemStorage_PrintItemPcResponse(MSG_GO_BACK_TO_PREV);
    }
    else
    {
        ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[trueIndex].itemId);
    }

    /*
    THEORY: This check produces essentially dead code, but it might have been working in an earlier build
    in which case it allows a programmer to easily duplicate items without the use of a debug menu.
    This gets the page index of the swap index for some reason. It is currently unknown what it would have been used
    for, but perhaps it was used to increase the quantity of the item without a debug menu.
    With the removal of a lot of the debug menus close to release, a programmer may have added this to
    help test things with a low key (such as planting a lot of duplicated berries, which requires this lazy "cheat")
    without bringing the relevent debug menus back. The commented out line is intentionally left in below to show
    what it may have looked like.
    */
    if(tSwapItemIndex - tItemsAbove <= 0) { // this check is arbitrary and used to generate the correct assembly using the subtraction, which is what matters. the 0 check doesn't.
        //gSaveBlock1.pcItems[tSwapItemIndex].quantity += 100;
        gSaveBlock1.pcItems[tSwapItemIndex].quantity += 0; // do not enforce item cap.
    }
}

static void ItemStorage_DrawItemQuantity(u16 quantity, enum StringConvertMode mode, u8 y, u8 n, int isSwapSelected)
{
    ConvertIntToItemQuantityString(gStringVar1, quantity, mode, n);

    if(isSwapSelected != FALSE)
        Menu_PrintText(gSelectedItemQuantityFormatText, 0x1A, y);
    else
        Menu_PrintText(gNonSelectedItemQuantityFormatText, 0x1A, y);
}

static void ItemStorage_DrawItemVoidQuantity(u8 y)
{
    Menu_PrintText(sEmptyItemQuantityText, 0x19, y);
}

static void ItemStorage_DrawItemName(struct ItemSlot *itemSlot, u8 y, int isSwapSelected)
{
    CopyItemName(itemSlot->itemId, gStringVar1);

    if(isSwapSelected != FALSE)
        Menu_PrintText(gSelectedItemFormattedText, 16, y);
    else
        Menu_PrintText(gNonSelectedItemFormattedText, 16, y);
}

static void ItemStorage_DrawNormalItemEntry(struct ItemSlot *itemSlot, u8 y, int isSwapSelected)
{
    ItemStorage_DrawItemName(itemSlot, y, isSwapSelected);
    ItemStorage_DrawItemQuantity(itemSlot->quantity, STR_CONV_MODE_RIGHT_ALIGN, y, 3, isSwapSelected);
}

static void ItemStorage_DrawKeyItemEntry(struct ItemSlot *itemSlot, u8 y, int isSwapSelected)
{
    ItemStorage_DrawItemName(itemSlot, y, isSwapSelected);
    ItemStorage_DrawItemVoidQuantity(y);
}

static void ItemStorage_DrawTMHMEntry(struct ItemSlot *itemSlot, u8 y, int isSwapSelected)
{
    ItemStorage_DrawItemName(itemSlot, y, isSwapSelected);

    if(itemSlot->itemId < ITEM_HM01)
        ItemStorage_DrawItemQuantity(itemSlot->quantity, STR_CONV_MODE_RIGHT_ALIGN, y, 3, isSwapSelected);
    else
        ItemStorage_DrawItemVoidQuantity(y); // HMs do not have a quantity.
}

static void ItemStorage_DrawItemList(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    int isSwapSelected;
    u16 i;
    u16 yCoord = 0;

    for (i = tItemsAbove; i < tItemsAbove + tPageItems; i++)
    {
        yCoord = (i - tItemsAbove) * 2;

        if (i == tUsedSlots)
        {
            Menu_PrintTextWithLineClearing(gText_Cancel2, 0x80, (yCoord + 2) * 8, 0x68, 1);
            break;
        }
        else
        {
            isSwapSelected = 0;

            if (tSwitchModeActive != FALSE && i == tSwapItemIndex)
                isSwapSelected = 1;

            switch (GetPocketByItemId(gSaveBlock1.pcItems[i].itemId) - 1)
            {
            case ITEMS_POCKET:
            case BALLS_POCKET:
            case BERRIES_POCKET:
                ItemStorage_DrawNormalItemEntry((struct ItemSlot *)&gSaveBlock1.pcItems[i], yCoord + 2, isSwapSelected);
                break;
            case KEYITEMS_POCKET:
                ItemStorage_DrawKeyItemEntry((struct ItemSlot *)&gSaveBlock1.pcItems[i], yCoord + 2, isSwapSelected);
                break;
            case TMHM_POCKET:
                ItemStorage_DrawTMHMEntry((struct ItemSlot *)&gSaveBlock1.pcItems[i], yCoord + 2, isSwapSelected);
                break;
            }
        }
    }

    if (i - tItemsAbove < 8)
        Menu_BlankWindowRect(16, yCoord + 4, 0x1C, 0x12);

    if (tItemsAbove != 0)
        CreateScrollIndicatorArrow(SCROLL_ARROW_UP, 0xB8, 8);
    else
        DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);

    if (tItemsAbove + tPageItems <= tUsedSlots)
        CreateScrollIndicatorArrow(SCROLL_ARROW_DOWN, 0xB8, 0x98);
    else
        DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
}

static void ItemStorage_PrintItemPcResponse(u16 itemId)
{
    const u8 *string;

    switch(itemId)
    {
        case MSG_GO_BACK_TO_PREV:
            string = gText_GoBackPrevMenu;
            break;
        case MSG_HOW_MANY_TO_WITHDRAW:
            string = gText_WithdrawHowMany;
            break;
        case MSG_WITHDREW_ITEM:
            string = gText_WithdrawXItems;
            break;
        case MSG_HOW_MANY_TO_TOSS:
            string = gText_TossHowMany;
            break;
        case MSG_THREW_AWAY_ITEM:
            string = gText_ThrewAwayVar2Var1s;
            break;
        case MSG_NO_MORE_ROOM:
            string = gText_NoRoomInBag;
            break;
        case MSG_TOO_IMPORTANT:
            string = gText_TooImportantToToss;
            break;
        case MSG_OKAY_TO_THROW_AWAY:
            string = gText_ConfirmTossItems;
            break;
        case MSG_SWITCH_WHICH_ITEM:
            string = gText_SwitchWhichItem;
            break;
        default:
            string = GetItemDescription(itemId);
            break;
    }

    Menu_PrintTextAndClearRemainingRows(string, 8, 0x68, 0x68, 0x30, 1);
}

static void ItemStorage_DrawBothListAndDescription(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    s16 trueIndex = tItemsAbove + tCursorPos;

    ItemStorage_DrawItemList(taskId);

    if(tSwitchModeActive == FALSE)
    {
        if(trueIndex == tUsedSlots)
            ItemStorage_PrintItemPcResponse(MSG_GO_BACK_TO_PREV);
        else
            ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[trueIndex].itemId);
    }
}

static void ItemStorage_CreateListMenu(u8 taskId, u8 var)
{
    s16 *data = gTasks[taskId].data;

    ResetScrollIndicatorState();
    LoadScrollIndicatorPalette();
    ItemStorage_LoadPalette();
    Menu_DrawStdWindowFrame(0xF, 0, 0x1D, 0x13);
    Menu_DrawStdWindowFrame(0, 0xC, 0xE, 0x13);
    Menu_DrawStdWindowFrame(0, 0, 0xB, 3);
    ItemStorage_PrintItemPcResponse(gSaveBlock1.pcItems[0].itemId);
    Menu_PrintText(sItemStorage_MenuActions[var].text, 1, 1);
    ItemStorage_DrawItemList(taskId);
    InitMenu(0, 0x10, 2, tPageItems, tCursorPos, 0xD);
}

static void ItemStorage_LoadPalette(void)
{
    u16 arr[] = {
        RGB(20, 20, 20),
        RGB(26, 26, 26),
        RGB_WHITE
    };

    LoadPalette(&arr[2], BG_PLTT_ID(13) + 15, PLTT_SIZEOF(1));
    LoadPalette(&arr[1], BG_PLTT_ID(13) + 1, PLTT_SIZEOF(1));
    LoadPalette(&arr[0], BG_PLTT_ID(13) + 8, PLTT_SIZEOF(1));
}

static u8 GetMailboxMailCount(void)
{
    u8 mailInPC, i;

    for(mailInPC = 0, i = PARTY_SIZE; i < MAIL_COUNT; i++)
        if(gSaveBlock1.mail[i].itemId != ITEM_NONE)
            mailInPC++;

    return mailInPC;
}

static void Mailbox_CompactMailList(void)
{
    struct Mail mailBuffer;
    u8 i, j;

    for (i=PARTY_SIZE; i<MAIL_COUNT - 1; i++)
    {
        for (j=i+1; j<MAIL_COUNT; j++)
        {
            if (gSaveBlock1.mail[i].itemId == ITEM_NONE)
            {
                SWAP(gSaveBlock1.mail[i], gSaveBlock1.mail[j], mailBuffer);
            }
        }
    }
}

static void Mailbox_DrawMailList(u8 taskId) // taskId is unused
{
    u16 yCoord = 0;
    u16 i;

    for (i = gPlayerPCItemPageInfo.itemsAbove; i < gPlayerPCItemPageInfo.itemsAbove + gPlayerPCItemPageInfo.pageItems; i++)
    {
        yCoord = (i - gPlayerPCItemPageInfo.itemsAbove) * 2;
        Menu_BlankWindowRect(0x15, yCoord + 2, 0x1C, yCoord + 3);
        if (i == gPlayerPCItemPageInfo.count)
        {
            Menu_PrintText(gText_Cancel2, 0x15, yCoord + 2);
            break;
        }
        else
        {
            StringCopy(gStringVar1, gSaveBlock1.mail[i + PARTY_SIZE].playerName);
            ConvertInternationalPlayerName(gStringVar1);
            Menu_PrintText(gStringVar1, 0x15, yCoord + 2);
        }
    }

    if (i - gPlayerPCItemPageInfo.itemsAbove != 8)
        Menu_BlankWindowRect(0x15, yCoord + 4, 0x1C, 0x12);

    if (gPlayerPCItemPageInfo.itemsAbove != 0)
        CreateScrollIndicatorArrow(SCROLL_ARROW_UP, 0xC8, 8);
    else
        DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);

    if (gPlayerPCItemPageInfo.itemsAbove + gPlayerPCItemPageInfo.pageItems <= gPlayerPCItemPageInfo.count)
        CreateScrollIndicatorArrow(SCROLL_ARROW_DOWN, 0xC8, 0x98);
    else
        DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
}

static void Mailbox_DrawMailboxMenu(u8 taskId)
{
    ResetScrollIndicatorState();
    LoadScrollIndicatorPalette();
    Menu_EraseWindowRect(0, 0, 0x1D, 0x13);
    Menu_DrawStdWindowFrame(0, 0, 0x8, 0x3);
    Menu_PrintText(gText_Mailbox, 1, 1);
    Menu_DrawStdWindowFrame(0x14, 0, 0x1D, 0x13);
    Mailbox_DrawMailList(taskId);
    InitMenu(0, 0x15, 2, gPlayerPCItemPageInfo.pageItems, gPlayerPCItemPageInfo.cursorPos, 8);
}

// Mailbox_ProcessInput
static void Mailbox_ProcessInput(u8 taskId)
{
    if(!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            if(gPlayerPCItemPageInfo.cursorPos != 0)
            {
                PlaySE(SE_SELECT);
                gPlayerPCItemPageInfo.cursorPos = Menu_MoveCursor(-1);
            }
            else if(gPlayerPCItemPageInfo.itemsAbove != 0)
            {
                PlaySE(SE_SELECT);
                gPlayerPCItemPageInfo.itemsAbove--;
                Mailbox_DrawMailList(taskId);
            }
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            if(gPlayerPCItemPageInfo.cursorPos != gPlayerPCItemPageInfo.pageItems - 1)
            {
                PlaySE(SE_SELECT);
                gPlayerPCItemPageInfo.cursorPos = Menu_MoveCursor(1);
            }
            else if(gPlayerPCItemPageInfo.itemsAbove + gPlayerPCItemPageInfo.cursorPos != gPlayerPCItemPageInfo.count)
            {
                PlaySE(SE_SELECT);
                gPlayerPCItemPageInfo.itemsAbove++;
                Mailbox_DrawMailList(taskId);
            }
        }
        else if (JOY_NEW(A_BUTTON))
        {
            Menu_DestroyCursor();
            PlaySE(SE_SELECT);

            if(gPlayerPCItemPageInfo.itemsAbove + gPlayerPCItemPageInfo.cursorPos == gPlayerPCItemPageInfo.count)
            {
                Mailbox_TurnOff(taskId);
            }
            else
            {
                Mailbox_CloseScrollIndicators();
                gTasks[taskId].func = Mailbox_PrintWhatToDoWithPlayerMailText;
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            Menu_DestroyCursor();
            PlaySE(SE_SELECT);
            Mailbox_TurnOff(taskId);
        }
    }
}

static void Mailbox_CloseScrollIndicators(void)
{
    FreeScrollIndicatorPalette();
    DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);
    DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
}

static void Mailbox_PrintWhatToDoWithPlayerMailText(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 0x1D, 0x13);
    StringCopy(gStringVar1, gSaveBlock1.mail[gPlayerPCItemPageInfo.itemsAbove + PARTY_SIZE + gPlayerPCItemPageInfo.cursorPos].playerName);
    ConvertInternationalPlayerName(gStringVar1);
    StringExpandPlaceholders(gStringVar4, gText_WhatToDoWithVar1sMail);
    DisplayItemMessageOnField(taskId, gStringVar4, Mailbox_PrintMailOptions, 0);
}

static void Mailbox_ReturnToPlayerPC(u8 taskId)
{
    Menu_EraseWindowRect(0, 0, 0x1D, 0x13);
    ReshowPlayerPC(taskId);
}

static void Mailbox_TurnOff(u8 taskId)
{
    Mailbox_CloseScrollIndicators();
    gTasks[taskId].func = Mailbox_ReturnToPlayerPC;
}

static void Mailbox_PrintMailOptions(u8 taskId) // Mailbox_PrintMailOptions
{
    Menu_DrawStdWindowFrame(0, 0, 0xC, 0x9);
    PrintMenuActionTextsAtPos(1, 1, ARRAY_COUNT(gMailboxMailOptions), (struct MenuAction *)gMailboxMailOptions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gMailboxMailOptions), 0, 0xB);
    gTasks[taskId].func = Mailbox_MailOptionsProcessInput;
}

static void Mailbox_MailOptionsProcessInput(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(-1);
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        PlaySE(SE_SELECT);
        Menu_MoveCursor(1);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gMailboxMailOptions[Menu_GetCursorPos()].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        Mailbox_Cancel(taskId);
    }
}

static void Mailbox_DoMailRead(u8 taskId)
{
    FadeScreen(FADE_TO_BLACK, 0);
    gTasks[taskId].func = Mailbox_FadeAndReadMail;
}

static void Mailbox_FadeAndReadMail(u8 taskId)
{
    if(!gPaletteFade.active)
    {
        ReadMail(&gSaveBlock1.mail[gPlayerPCItemPageInfo.itemsAbove + PARTY_SIZE + gPlayerPCItemPageInfo.cursorPos], Mailbox_ReturnToFieldFromReadMail, TRUE);
        DestroyTask(taskId);
    }
}

static void Mailbox_HandleReturnToProcessInput(u8 taskId) // Mailbox_HandleReturnToProcessInput
{
    if (IsWeatherNotFadingIn() == TRUE) // is black fade finished? why not gPaletteFade.active?
        gTasks[taskId].func = Mailbox_ProcessInput;
}

static void Mailbox_ReshowAfterMail(void)
{
    Mailbox_DrawMailboxMenu(CreateTask(Mailbox_HandleReturnToProcessInput, 0));
    FadeInFromBlack();
}

static void Mailbox_ReturnToFieldFromReadMail(void)
{
    gFieldCallback = Mailbox_ReshowAfterMail;
    SetMainCallback2(CB2_ReturnToField);
}

static const u8 gHighlightedMoveToBagFormatText[] = _("{COLOR RED}{STR_VAR_1}");

static void Mailbox_MoveToBag(u8 taskId)
{
    Menu_DestroyCursor();
    StringCopy(gStringVar1, gText_MoveToBag);
    Menu_PrintText(gHighlightedMoveToBagFormatText, 1, 3); // gHighlightedMoveToBagFormatText
    DisplayItemMessageOnField(taskId, gText_MessageWillBeLost, Mailbox_AskConfirmMoveToBag, 0);
}

static void Mailbox_AskConfirmMoveToBag(u8 taskId)
{
    DisplayYesNoMenu(0x14, 0x8, 0x1);
    DoYesNoFuncWithChoice(taskId, (struct YesNoFuncTable *)&ResumeFromWithdrawYesNoFuncList);
}

static void Mailbox_DoMailMoveToBag(u8 taskId)
{
    struct Mail *mail = &gSaveBlock1.mail[gPlayerPCItemPageInfo.itemsAbove + PARTY_SIZE + gPlayerPCItemPageInfo.cursorPos];

    Menu_EraseWindowRect(0x14, 8, 0x1A, 0xD);

    if (!AddBagItem(mail->itemId, 1))
    {
        DisplayItemMessageOnField(taskId, gText_BagIsFull, Mailbox_DrawMailMenuAndDoProcessInput, 0);
    }
    else
    {
        DisplayItemMessageOnField(taskId, gText_MailToBagMessageErased, Mailbox_DrawMailMenuAndDoProcessInput, 0);
        ClearMail(mail);
        Mailbox_CompactMailList();

        gPlayerPCItemPageInfo.count--;

        if(gPlayerPCItemPageInfo.count < gPlayerPCItemPageInfo.pageItems + gPlayerPCItemPageInfo.itemsAbove && gPlayerPCItemPageInfo.itemsAbove != 0)
            gPlayerPCItemPageInfo.itemsAbove--;

        SetPlayerPCListCount(taskId);
    }
}

static void Mailbox_CancelMoveToBag(u8 taskId) // Mailbox_CancelMoveToBag
{
    Menu_EraseWindowRect(0x14, 0x8, 0x1A, 0xD);
    Mailbox_DrawMailMenuAndDoProcessInput(taskId);
}

static void Mailbox_Give(u8 taskId)
{
    if(CalculatePlayerPartyCount() == 0)
        Mailbox_NoPokemonForMail(taskId); // cannot be reached normally
    else
    {
        FadeScreen(FADE_TO_BLACK, 0);
        gTasks[taskId].func = Mailbox_DoGiveMailPokeMenu;
    }
}

static void Mailbox_DoGiveMailPokeMenu(u8 taskId) // Mailbox_DoGiveMailPokeMenu
{
    if(!gPaletteFade.active)
    {
        SetMainCallback2(CB2_ShowPartyMenuForItemUse);
        gPokemonItemUseType = ITEM_USE_GIVE_MAIL;
        DestroyTask(taskId);
    }
}

static void Mailbox_UpdateMailListAfterDeposit(void)
{
    u8 taskId = CreateTask(Mailbox_HandleReturnToProcessInput, 0);
    u8 prevCount = gPlayerPCItemPageInfo.count;

    gPlayerPCItemPageInfo.count = GetMailboxMailCount();
    Mailbox_CompactMailList();

    if(prevCount != gPlayerPCItemPageInfo.count && gPlayerPCItemPageInfo.count < gPlayerPCItemPageInfo.pageItems + gPlayerPCItemPageInfo.itemsAbove && gPlayerPCItemPageInfo.itemsAbove != 0) // did the count update?
        gPlayerPCItemPageInfo.itemsAbove--;

    SetPlayerPCListCount(taskId);
    Mailbox_DrawMailboxMenu(taskId);
    FadeInFromBlack();
}

void Mailbox_ReturnToMailListAfterDeposit(void)
{
    gFieldCallback = Mailbox_UpdateMailListAfterDeposit;
    SetMainCallback2(CB2_ReturnToField);
}

// you always have at least 1 POKeMON and you cannot receive mail before you leave Littleroot: therefore this function cannot be reached normally.
static void Mailbox_NoPokemonForMail(u8 taskId)
{
    DisplayItemMessageOnField(taskId, gText_NoPokemon, Mailbox_DrawMailMenuAndDoProcessInput, 0);
}

static void Mailbox_Cancel(u8 taskId)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(0, 0, 0xC, 0x9);
    Mailbox_DrawMailMenuAndDoProcessInput(taskId);
}

static void Mailbox_DrawMailMenuAndDoProcessInput(u8 taskId)
{
    Mailbox_DrawMailboxMenu(taskId);
    gTasks[taskId].func = Mailbox_ProcessInput;
}
