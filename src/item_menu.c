#include "global.h"
#include "item_menu.h"
#include "battle.h"
#include "battle_controllers.h"
#include "berry.h"
#include "berry_blender.h"
#include "berry_tag_screen.h"
#include "data.h"
#include "decompress.h"
#include "event_object_lock.h"
#include "event_object_movement.h"
#include "event_scripts.h"
#include "ewram.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "graphics.h"
#include "item.h"
#include "item_menu_icons.h"
#include "item_use.h"
#include "list_menu.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "map_name_popup.h"
#include "menu.h"
#include "menu_cursor.h"
#include "money.h"
#include "overworld.h"
#include "palette.h"
#include "party_menu.h"
#include "player_pc.h"
#include "pokemon_storage_system.h"
#include "scanline_effect.h"
#include "script.h"
#include "shop.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "menu_helpers.h"
#include "constants/items.h"
#include "constants/rgb.h"
#include "constants/songs.h"

// Up to 8 item slots can be visible at a time
#define MAX_ITEMS_SHOWN 8

#define TAG_BAG_GFX 30000
#define TAG_ROTATING_BALL_GFX 8

enum {
    ACTION_USE,
    ACTION_TOSS,
    ACTION_CANCEL,
    ACTION_REGISTER,
    ACTION_BATTLE_USE,
    ACTION_BATTLE_CANCEL,
    ACTION_GIVE,
    ACTION_CHECK_TAG,
    ACTION_DUMMY,
    ACTION_CONFIRM,
};

struct BagDescriptionPrinter
{
    u8 state;
    u8 textLine;
    u8 messageId;
};

struct BagItemListPrinter
{
    u8 isActive;
    u8 nextRow;
    u8 stopAfterSixRows;
};

struct DeferredBagItemMessage
{
    u8 isPending;
    u8 taskId;
    u16 fillTile;
    const u8 *text;
    TaskFunc callback;
};

struct BagContextMenuPrinter
{
    u8 state;
    u8 nextOption;
    u8 layout;
    u8 topRow;
};

struct BagItemListRedrawState
{
    u8 isPending;
};

static void BagMenu_InitBGs(void);
static bool8 LoadBagMenu_Graphics(void);
static void Task_WallyTutorialBagMenu(u8);
static void Task_BagMenu_HandleInput(u8);
static void PrintThereIsNoPokemon(u8);
static void ItemMenu_Cancel(u8);
static void DisplayCurrentMoneyWindow(void);
static void InitSellHowManyInput(u8);
static void Task_ChooseHowManyToSell(u8);
static void UpdatePocketItemLists(void);
static void ItemMenu_UseOutOfBattle(u8);
static void ItemMenu_Toss(u8);
static void ItemMenu_Register(u8);
static void ItemMenu_Give(u8);
static void ItemMenu_UseInBattle(u8);
static void ItemMenu_CheckTag(u8);
static void Task_ItemContext_Normal(u8);
static void Task_ItemContext_GiveToParty(u8);
static void Task_ItemContext_Sell(u8);
static void Task_ItemContext_Deposit(u8);
static void ConfirmToss(u8);
static void CancelToss(u8);
static void ConfirmSell(u8);
static void CancelSell(u8);
static void ItemMenu_CancelBattle(u8);
static void HandlePopupMenuAction_Confirm(u8);
static void OnBagClose_Field(u8);
static void OnBagClose_PkmnList(u8);
static void OnBagClose_Shop(u8);
static void OnBagClose_BerryTree(u8);
static void OnItemSelect_BerryTree(u8);
static void OnBagClose_BerryBlender(u8);
static void OnBagClose_PC(u8);
static void OnItemSelect_Battle(u8);
static void OnBagClose_Battle(u8);
static void ClampBagScrollPositions(void);
static void LoadBagMenuTextPaletteColors(void);
static void FillBagItemListRows(u16 *, u8, u8, u8);
static void CopyBagPocketNameTilemap(u16 *, u8);
static void ScrollBagPocketNameTilemap(u16 *, u8, u8, s8);
static void DrawPocketIndicatorDots(u16 *, u8);
static void SortBerriesOrTMHMs(struct BagPocket);
static void UpdateBagPocketCursorMax(u8);
static void UpdateAllBagPocketCursorMax(void);
static void RemoveSelectIconFromRegisteredItem(void);
static void PrintBagItemRows(u16, int, int);
static void ItemListMenu_InitDescription(s16);
static void ItemListMenu_ChangeDescription(s16, int);
static void Task_HandlePocketSwitchWhileAnimating(u8);
static void BeginBagMenuCloseWithSound(u8);
static void Task_CallItemUseOnFieldCallback(u8);
static void CloseSellErrorMessage(u8);
static void CloseBagSellWindows(u8);
static void PrintBagSalePrice(u16, u16);
static void AddBagSaleMoney(u16, u8);
static void SetBerryBlenderBagContextActions(void);
static void ItemListMenu_InitMenu(void);
static void SetBagListCursorPosition(void);
static void HideBagListCursor(void);
static void DestroyBagListCursor(void);
static void UpdateBagMenuPrinters(void);
static void UpdateBagDescriptionPrinter(void);
static void ResetBagDescriptionPrinter(void);
static void StartBagDescriptionPrinter(u8);
static void ClearBagItemDescription(void);
static void UpdateBagItemListPrinter(void);
static void ResetBagItemListPrinter(void);
static void StartBagItemListPrinter(void);
static void ClearBagItemList(void);
static void ResetDeferredBagItemMessage(void);
static void DisplayOrDeferBagItemMessage(int, const u8 *, TaskFunc, int);
static void UpdateBagContextMenuPrinter(void);
static void ResetBagContextMenuPrinter(void);
static void StartBagContextMenuPrinter(int, int);
static bool32 IsBagContextMenuPrinterIdle(void);
static void ResetBagItemListRedrawPause(void);
static bool32 PrepareBagItemListRedraw(void);
static void ResumeBagContextMenuAfterItemList(void);
static int GetBagDescriptionPrintSchedule(void);
static void DisplayBagItemMessageAfterDescription(void);
static int PrepareBagItemMessage(void);
static int PrepareBagContextMenuPrinter(void);
static void ResumeBagDescriptionAfterContextMenu(void);
static void RequestBagItemListRedrawPause(void);
static int ConsumeBagItemListRedrawPause(void);
static void SpriteCB_BagVisual(struct Sprite *);
static void UpdateBagVisualPocketSwitch(struct Sprite *);
static void UpdateBagSpriteShake(struct Sprite *);
static void ResetBagSpriteShake(struct Sprite *);
static void CreateBagSprite(void);
static void SpriteCB_SwitchPocketRotatingBallContinue(struct Sprite *);
static void CreateBagPokeballSprite(u8);
static void RemoveSwitchPocketRotatingBallSprite(void);

// ewram
EWRAM_DATA static struct BagDescriptionPrinter sBagDescriptionPrinter = {0};
EWRAM_DATA static struct BagItemListPrinter sBagItemListPrinter = {0};
EWRAM_DATA static struct DeferredBagItemMessage sDeferredBagItemMessage = {0};
EWRAM_DATA static struct BagContextMenuPrinter sBagContextMenuPrinter = {0};
EWRAM_DATA static struct BagItemListRedrawState sBagItemListRedrawState = {0};  // There are 3 bytes of padding after this, so I assume it's a struct
EWRAM_DATA static u8 sDrawRegisteredIconDuringPocketSwitch = 0;
EWRAM_DATA static s8 sCurrentBagPocket = ITEMS_POCKET;
EWRAM_DATA static u8 sPocketSwitchTimer = 0;
EWRAM_DATA static s8 sBagVisualAnimRequest = 0;
EWRAM_DATA static s8 sBagShakeRequested = 0;
EWRAM_DATA u16 gSpecialVar_ItemId = ITEM_NONE;
EWRAM_DATA u8 gCurSelectedItemSlotIndex = 0;
EWRAM_DATA u8 gPokemonItemUseType = ITEM_USE_SINGLE_MON;
EWRAM_DATA static u8 sPocketSwitchDescriptionLine = 0;
EWRAM_DATA static u8 sBagMenuTaskId = 0;
EWRAM_DATA static u8 sContextMenuNumItems = 0;
EWRAM_DATA static u8 sPokeballSpriteId ALIGNED(4) = 0;  // HACK: why is there a space before this variable?

// bss
static u8 sPopupMenuSelection;
static u8 sReturnLocation;
static const u8 *sContextMenuItemsPtr;

// common
TaskFunc gItemUseOnFieldCB = NULL;
struct PocketScrollState gBagPocketScrollStates[POCKETS_COUNT];
struct ItemSlot *gCurrentBagPocketItemSlots;  // selected pocket item slots

const struct BagPocket gBagPockets[POCKETS_COUNT] =
{
    [ITEMS_POCKET]     = {gSaveBlock1.bagPocket_Items, BAG_ITEMS_COUNT},
    [BALLS_POCKET]     = {gSaveBlock1.bagPocket_PokeBalls, BAG_POKEBALLS_COUNT},
    [TMHM_POCKET]      = {gSaveBlock1.bagPocket_TMHM, BAG_TMHM_COUNT},
    [BERRIES_POCKET]   = {gSaveBlock1.bagPocket_Berries, BAG_BERRIES_COUNT},
    [KEYITEMS_POCKET]  = {gSaveBlock1.bagPocket_KeyItems, BAG_KEYITEMS_COUNT},
};

#if GERMAN
#define KEY_ITEM_NAME_WIDTH 99
#else
#define KEY_ITEM_NAME_WIDTH 96
#endif

static const struct MenuAction sItemMenuActions[] = {
    [ACTION_USE]               = {gMenuText_Use,      {ItemMenu_UseOutOfBattle}},
    [ACTION_TOSS]              = {gMenuText_Toss,     {ItemMenu_Toss}},
    [ACTION_CANCEL]            = {gText_Cancel2,      {ItemMenu_Cancel}},
    [ACTION_REGISTER]          = {gMenuText_Register, {ItemMenu_Register}},
    [ACTION_BATTLE_USE]        = {gMenuText_Use,      {ItemMenu_UseInBattle}},
    [ACTION_BATTLE_CANCEL]     = {gText_Cancel2,      {ItemMenu_CancelBattle}},
    [ACTION_GIVE]              = {gMenuText_Give,     {ItemMenu_Give}},
    [ACTION_CHECK_TAG]         = {gMenuText_CheckTag, {ItemMenu_CheckTag}},
    [ACTION_DUMMY]             = {gText_EmptyString2, {NULL}},
    [ACTION_CONFIRM]           = {gMenuText_Confirm,  {HandlePopupMenuAction_Confirm}},
};

// Each pocket's actions are listed by column, with three rows for Berries and two otherwise.
// ACTION_DUMMY is used to represent blank spaces
static const u8 sContextMenuItems_ByPocket[][6] =
{
    [ITEMS_POCKET] =
    {
        ACTION_USE,
        ACTION_TOSS,
        ACTION_GIVE,
        ACTION_CANCEL,
    },

    [BALLS_POCKET] =
    {
        ACTION_GIVE,
        ACTION_TOSS,
        ACTION_DUMMY,
        ACTION_CANCEL,
    },

    [TMHM_POCKET] =
    {
        ACTION_USE,
        ACTION_DUMMY,
        ACTION_GIVE,
        ACTION_CANCEL,
    },

    [BERRIES_POCKET] =
    {
        ACTION_CHECK_TAG,
        ACTION_USE,
        ACTION_TOSS,
        ACTION_DUMMY,
        ACTION_GIVE,
        ACTION_CANCEL
    },

    [KEYITEMS_POCKET] =
    {
        ACTION_USE,
        ACTION_DUMMY,
        ACTION_REGISTER,
        ACTION_CANCEL,
    },
};

static const u8 sContextMenuItems_LinkByPocket[][2] =
{
    [ITEMS_POCKET]     = {ACTION_GIVE, ACTION_CANCEL},
    [BALLS_POCKET]     = {ACTION_GIVE, ACTION_CANCEL},
    [TMHM_POCKET]      = {ACTION_GIVE, ACTION_CANCEL},
    [BERRIES_POCKET]   = {ACTION_GIVE, ACTION_CANCEL},
    [KEYITEMS_POCKET]  = {ACTION_CANCEL, 0},
};

static const u8 sContextMenuItems_BerryBlender[] = {ACTION_CHECK_TAG, ACTION_CONFIRM, ACTION_DUMMY, ACTION_CANCEL};

static const struct {TaskFunc onItemSelect; TaskFunc onBagClose;} sItemSelectFuncs[] =
{
    [ITEMMENULOCATION_FIELD]         = {Task_ItemContext_Normal,      OnBagClose_Field},
    [ITEMMENULOCATION_BATTLE]        = {OnItemSelect_Battle,          OnBagClose_Battle},
    [ITEMMENULOCATION_PARTY]         = {Task_ItemContext_GiveToParty, OnBagClose_PkmnList},
    [ITEMMENULOCATION_SHOP]          = {Task_ItemContext_Sell,        OnBagClose_Shop},
    [ITEMMENULOCATION_BERRY_TREE]    = {OnItemSelect_BerryTree,       OnBagClose_BerryTree},
    [ITEMMENULOCATION_BERRY_BLENDER] = {Task_ItemContext_Normal,      OnBagClose_BerryBlender},
    [ITEMMENULOCATION_ITEMPC]        = {Task_ItemContext_Deposit,     OnBagClose_PC},
};

static const struct YesNoFuncTable sYesNoTossFunctions = {ConfirmToss, CancelToss};

static const struct YesNoFuncTable sYesNoSellItemFunctions = {ConfirmSell, CancelSell};

static void CB2_BagMenuRun(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdateBagMenuPrinters();
    UpdatePaletteFade();
}

static void VBlankCB_BagMenuRun(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    DmaCopy16Defvars(3, gBGTilemapBuffers[1], BG_SCREEN_ADDR(4), BG_SCREEN_SIZE);
    DmaCopy16Defvars(3, gBGTilemapBuffers[2], BG_SCREEN_ADDR(12), BG_SCREEN_SIZE);
}

#define tItemCount        data[1]
#define tPocketSwitchDir  data[5]

#define tUsingRegisteredKeyItem data[2] // See usage in item_use.c

#define tBagExitCallbackHi         data[8]
#define tBagExitCallbackLo         data[9]
#define tBagHighlightedSlotPlusOne data[10] // Absolute item slot plus one, or zero if not highlighted.
#define tQuantityWindowX           data[2]
#define tQuantityWindowY           data[3]

static bool8 SetupBagMenu(void)
{
    u32 index;
    u16 savedIme;

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        BagMenu_InitBGs();
        gMain.state++;
        break;
    case 1:
        ScanlineEffect_Stop();
        gMain.state++;
        break;
    case 2:
        FreeAndReserveObjectSpritePalettes();
        gMain.state++;
        break;
    case 3:
        ClearBGTilemapBuffers();
        ewramBagSetupStep = 0;
        gMain.state++;
        break;
    case 4:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 5:
        ResetSpriteData();
        gMain.state++;
        break;
    case 6:
        if (LoadBagMenu_Graphics() == FALSE)
            break;
        gMain.state++;
        break;
    case 7:
        Text_LoadWindowTemplate(&gMenuWindowTemplate);
        gMain.state++;
        break;
    case 8:
        MultistepInitMenuWindowBegin(&gMenuWindowTemplate);
        gMain.state++;
        break;
    case 9:
        if (!MultistepInitMenuWindowContinue())
            break;
        gMain.state++;
        break;
    case 10:
        ResetScrollIndicatorState();
        LoadScrollIndicatorPalette();
        CreateScrollIndicatorArrow(SCROLL_ARROW_UP, 172, 12);
        CreateScrollIndicatorArrow(SCROLL_ARROW_DOWN, 172, 148);
        CreateScrollIndicatorArrow(SCROLL_ARROW_LEFT, 28, 88);
        CreateScrollIndicatorArrow(SCROLL_ARROW_RIGHT, 100, 88);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_UP, 2);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_DOWN, 2);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_LEFT, 2);
        SetScrollIndicatorArrowPriority(SCROLL_ARROW_RIGHT, 2);
        if (sReturnLocation == ITEMMENULOCATION_BERRY_TREE || sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
        {
            SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_LEFT, INVISIBLE);
            SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_RIGHT, INVISIBLE);
        }
        gMain.state++;
        break;
    case 11:
        sPocketSwitchTimer = 16;
        CopyBagPocketNameTilemap(gBGTilemapBuffers[2], sCurrentBagPocket + 1);
        DrawPocketIndicatorDots(gBGTilemapBuffers[2], sCurrentBagPocket);
        UpdatePocketItemLists();
        SortBerriesOrTMHMs(gBagPockets[TMHM_POCKET]);
        SortBerriesOrTMHMs(gBagPockets[BERRIES_POCKET]);
        UpdateAllBagPocketCursorMax();
        gCurrentBagPocketItemSlots = gBagPockets[sCurrentBagPocket].itemSlots;
        ClampBagScrollPositions();
        gMain.state++;
        break;
    case 12:
        PrintBagItemRows(0xFFFF, 0, MAX_ITEMS_SHOWN - 1);
        index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
        ItemListMenu_InitDescription(gCurrentBagPocketItemSlots[index].itemId);
        ItemListMenu_InitMenu();
        sBagVisualAnimRequest = sCurrentBagPocket + 1;
        sBagShakeRequested = 0;
        gMain.state++;
        break;
    case 13:
        CreateBagSprite();
        CreateBagPokeballSprite(0);
        LoadBagMenuTextPaletteColors();
        gMain.state++;
        break;
    case 14:
        savedIme = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        gMain.state++;
        break;
    case 15:
        if (Overworld_IsRecvQueueAtMax() == TRUE)
            break;
        gMain.state++;
        break;
    case 16:
        SetVBlankCallback(VBlankCB_BagMenuRun);
        SetMainCallback2(CB2_BagMenuRun);
        ResetBagDescriptionPrinter();
        ResetBagItemListPrinter();
        ResetDeferredBagItemMessage();
        ResetBagContextMenuPrinter();
        ResetBagItemListRedrawPause();
#if DEBUG
        if (gLinkOpen == TRUE)
            InitDebugHexPrinter((void *)(VRAM + 0xF5E0), 0x8000, (void *)(VRAM + 0xF800), 0);
#endif
        return TRUE;
    }
    return FALSE;
}

static bool8 TrySetupBagMenu(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            sPopupMenuSelection = 0;
            ResetTasks();
            return TRUE;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
    return FALSE;
}

static void BagMenu_InitBGs(void)
{
    ResetVramOamAndBgCntRegs();
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(12) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(4)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    REG_BLDCNT = 0;
}

static bool8 LoadBagMenu_Graphics(void)
{
    switch (ewramBagSetupStep)
    {
    case 0:
        LZDecompressVram(gBagScreen_Gfx, BG_CHAR_ADDR(1));
        ewramBagSetupStep++;
        break;
    case 1:
        CpuCopy16(gBagScreen_GfxTileMap, gBGTilemapBuffers[2], BG_SCREEN_SIZE);
        ewramBagSetupStep++;
        break;
    case 2:
        if (gSaveBlock2.playerGender == MALE || sReturnLocation == ITEMMENULOCATION_WALLY)
            LoadCompressedPalette(gBagScreenMale_Pal, 0, 2 * PLTT_SIZE_4BPP);
        else
            LoadCompressedPalette(gBagScreenFemale_Pal, 0, 2 * PLTT_SIZE_4BPP);
        ewramBagSetupStep++;
        break;
    case 3:
        if (gSaveBlock2.playerGender == MALE || sReturnLocation == ITEMMENULOCATION_WALLY)
            LoadCompressedSpriteSheet(&gBagMaleSpriteSheet);
        else
            LoadCompressedSpriteSheet(&gBagFemaleSpriteSheet);
        ewramBagSetupStep++;
        break;
    case 4:
        LoadCompressedSpritePalette(&gBagPaletteTable);
        ewramBagSetupStep = 0;
        return TRUE;
    }
    return FALSE;
}

static void ClampBagScrollPositions(void)
{
    u8 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        u8 lastSelectableIndex;

        if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            lastSelectableIndex = gBagPocketScrollStates[i].numSlots - 1;
        else
            lastSelectableIndex = gBagPocketScrollStates[i].numSlots;

        if (gBagPocketScrollStates[i].scrollPosition != 0)
        {
            if (gBagPocketScrollStates[i].scrollPosition + gBagPocketScrollStates[i].cursorMax > lastSelectableIndex)
                gBagPocketScrollStates[i].scrollPosition = lastSelectableIndex - gBagPocketScrollStates[i].cursorMax;
        }
        else
        {
            if (gBagPocketScrollStates[i].cursorPosition > lastSelectableIndex)
                gBagPocketScrollStates[i].cursorPosition = lastSelectableIndex;
        }
    }
}

void ResetBagScrollPositions(void)
{
    u16 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        gBagPocketScrollStates[i].cursorPosition = 0;
        gBagPocketScrollStates[i].scrollPosition = 0;
        gBagPocketScrollStates[i].numSlots = 0;
        gBagPocketScrollStates[i].cursorMax = 0;
    }
    sCurrentBagPocket = ITEMS_POCKET;
}

static void ClearBagTilemapRect(u16 *tilemap, u8 left, u8 top, u8 rightOffset, u8 bottomOffset)
{
    u16 i;
    u16 j;

    for (i = top; i <= top + bottomOffset; i++)
    {
        for (j = left; j <= left + rightOffset; j++)
        {
            u32 index = j + i * 32;

            tilemap[index] = 0;
        }
    }
}

void ClearBag(void)
{
    u16 i;

    for (i = 0; i < POCKETS_COUNT; i++)
        ClearItemSlots(gBagPockets[i].itemSlots, gBagPockets[i].capacity);
    ResetBagScrollPositions();
}

#if DEBUG

const struct ItemSlot gDebugInitialBagItems[60] =
{
    {ITEM_POKE_BALL,      10},
    {ITEM_ULTRA_BALL,     15},
    {ITEM_GREAT_BALL,     20},
    {ITEM_MASTER_BALL,    25},
    {ITEM_ACRO_BIKE,      1 },
    {ITEM_OLD_ROD,        1 },
    {ITEM_GOOD_ROD,       1 },
    {ITEM_SUPER_ROD,      1 },
    {ITEM_POKEBLOCK_CASE, 1 },
    {ITEM_WAILMER_PAIL,   1 },
    {ITEM_ITEMFINDER,     1 },
    {ITEM_NONE,           1 },
};

void Debug_InitBagItems(void)
{
    u16 nextPocketSlots[POCKETS_COUNT];
    u16 i;

    for (i = 0; i < POCKETS_COUNT; i++)
        nextPocketSlots[i] = 0;
    for (i = 0; i < ARRAY_COUNT(gDebugInitialBagItems); i++)
    {
        u16 pocket;

        if (gDebugInitialBagItems[i].itemId == ITEM_NONE)
            break;
        pocket = GetItemPocket(gDebugInitialBagItems[i].itemId) - 1;
        gBagPockets[pocket].itemSlots[nextPocketSlots[pocket]] = gDebugInitialBagItems[i];
        nextPocketSlots[pocket]++;
    }
}

#endif

static void LoadBagMenuTextPaletteColors(void)
{
    const u16 colors[2] = {RGB(14, 15, 16), RGB_WHITE};

    LoadPalette(&colors[1], 0xD1, sizeof(colors[1]));
    LoadPalette(&colors[0], 0xD8, sizeof(colors[0]));
}

static void SetFieldBagContextActions(void)
{
    if (sReturnLocation == ITEMMENULOCATION_FIELD)
    {
        sContextMenuItemsPtr = sContextMenuItems_ByPocket[sCurrentBagPocket];
        if (sCurrentBagPocket != BERRIES_POCKET)
            sContextMenuNumItems = 4;
        else
            sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_ByPocket[BERRIES_POCKET]);
    }
}

static void ReturnToItemList(u8 taskId)
{
    gTasks[taskId].func = Task_BagMenu_HandleInput;
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    StartScrollIndicatorArrow(SCROLL_ARROW_LEFT);
    StartScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
}

static void Task_SwitchBagPocket(u8 taskId)
{
    u8 previousTimer = sPocketSwitchTimer;

    if (previousTimer < 16)
    {
        sPocketSwitchTimer++;
        FillBagItemListRows(gBGTilemapBuffers[2], previousTimer, sPocketSwitchTimer, 0x4F);
        ScrollBagPocketNameTilemap(gBGTilemapBuffers[2], sCurrentBagPocket + 1, sPocketSwitchTimer / 2, gTasks[taskId].tPocketSwitchDir);
        sDrawRegisteredIconDuringPocketSwitch = 1;
        PrintBagItemRows(taskId, previousTimer / 2, sPocketSwitchTimer / 2 - 1);
        sDrawRegisteredIconDuringPocketSwitch = 0;
        return;
    }

    if (gLinkOpen == TRUE)
    {
        u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;

        ItemListMenu_ChangeDescription(gCurrentBagPocketItemSlots[index].itemId, sPocketSwitchDescriptionLine);
        sPocketSwitchDescriptionLine++;
    }
    else
    {
        while (sPocketSwitchDescriptionLine < 3)
        {
            u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;

            ItemListMenu_ChangeDescription(gCurrentBagPocketItemSlots[index].itemId, sPocketSwitchDescriptionLine);
            sPocketSwitchDescriptionLine++;
        }
    }
    if (sPocketSwitchDescriptionLine == 3)
    {
        sPocketSwitchTimer = 16;
        sBagVisualAnimRequest = sCurrentBagPocket + 1;
        ReturnToItemList(FindTaskIdByFunc(Task_HandlePocketSwitchWhileAnimating));
        DestroyTask(taskId);
        ItemListMenu_InitMenu();
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_LEFT, VISIBLE);
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_RIGHT, VISIBLE);
    }
}

static void CopyBagScreenTilemap(u16 *tilemap)
{
    CpuCopy16(gBagScreen_GfxTileMap, tilemap, BG_SCREEN_SIZE);
}

static void FillBagItemListRows(u16 *tilemap, u8 firstRow, u8 endRow, u8 tile)
{
    u16 *dst = tilemap + 14 + (firstRow + 2) * 32;
    u16 i;

    while (endRow > firstRow++)
    {
        for (i = 0; i < 15; i++)
            dst[i] = tile;
        dst += 32;
    }
}

static void CopyBagPocketNameTilemap(u16 *tilemap, u8 pocket)
{
    u8 labelSourceY = pocket * 2;

    CopyTilemapRectFixedWidth((void *)tilemap, 4, 10, gBagScreenLabels_Tilemap, 0, labelSourceY, 8, 2);
}

static void ScrollBagPocketNameTilemap(u16 *tilemap, u8 pocket, u8 revealWidth, s8 direction)
{
    u16 labelSourceY = pocket * 2;
    u16 adjacentLabelSourceY;

    if (direction == -1)
    {
        adjacentLabelSourceY = (pocket + 1) * 2;
        if (pocket == POCKET_KEY_ITEMS)
            adjacentLabelSourceY = 2;

        CopyTilemapRectFixedWidth((void *)tilemap, 4, 10, gBagScreenLabels_Tilemap, 8 - revealWidth, labelSourceY, revealWidth, 2);
        CopyTilemapRectFixedWidth((void *)tilemap, revealWidth + 4, 10, gBagScreenLabels_Tilemap, 0, adjacentLabelSourceY, 8 - revealWidth, 2);
    }
    else if (direction == 1)
    {
        adjacentLabelSourceY = (pocket - 1) * 2;
        if (pocket == POCKET_ITEMS)
            adjacentLabelSourceY = POCKET_KEY_ITEMS * 2;

        CopyTilemapRectFixedWidth((void *)tilemap, 4, 10, gBagScreenLabels_Tilemap, revealWidth, adjacentLabelSourceY, 8 - revealWidth, 2);
        CopyTilemapRectFixedWidth((void *)tilemap, 12 - revealWidth, 10, gBagScreenLabels_Tilemap, 0, labelSourceY, revealWidth, 2);
    }
}

// Draws dots under the bag sprite, showing which pocket is selected
static void DrawPocketIndicatorDots(u16 *tileMapBuffer, u8 selectedPocket)
{
    u8 i;

    for (i = 0; i < POCKETS_COUNT; i++)
    {
        if (i == selectedPocket)
            tileMapBuffer[0x125 + i] = 0x107D;
        else
            tileMapBuffer[0x125 + i] = 0x107C;
    }
}

static void ChangePocket(u16 *tileMapBuffer, s8 delta)
{
    u8 taskId;

    sCurrentBagPocket += delta;
    // Wrap around
    if (sCurrentBagPocket >= POCKETS_COUNT)
        sCurrentBagPocket = ITEMS_POCKET;
    if (sCurrentBagPocket < 0)
        sCurrentBagPocket = POCKETS_COUNT - 1;

    ClearBagItemList();
    ClearBagItemDescription();
    gCurrentBagPocketItemSlots = gBagPockets[sCurrentBagPocket].itemSlots;
    UpdateBagPocketCursorMax(sCurrentBagPocket);
    sPocketSwitchTimer = 0;
    CopyBagScreenTilemap(tileMapBuffer);
    FillBagItemListRows(tileMapBuffer, 0, 16, 3);
    CopyBagPocketNameTilemap(tileMapBuffer, 0);
    sBagVisualAnimRequest = 6;
    sPocketSwitchDescriptionLine = 0;
    taskId = FindTaskIdByFunc(Task_SwitchBagPocket);
    if (taskId == TASK_NONE)
        taskId = CreateTask(Task_SwitchBagPocket, 8);
    gTasks[taskId].tPocketSwitchDir = delta;
}

static void SwapItemSlots(struct ItemSlot *firstSlot, struct ItemSlot *secondSlot)
{
    struct ItemSlot temp = *firstSlot;

    *firstSlot = *secondSlot;
    *secondSlot = temp;
}

static void CompactItemsInBagPocket(struct BagPocket bagPocket)
{
    u16 i;
    u16 j;

    for (i = 0; i < bagPocket.capacity - 1; i++)
    {
        for (j = i + 1; j < bagPocket.capacity; j++)
        {
            if (bagPocket.itemSlots[i].quantity == 0)
                SwapItemSlots(&bagPocket.itemSlots[i], &bagPocket.itemSlots[j]);
        }
    }
}

static void SortBerriesOrTMHMs(struct BagPocket bagPocket)
{
    u16 i;
    u16 j;

    for (i = 0; i < bagPocket.capacity; i++)
    {
        for (j = i + 1; j < bagPocket.capacity; j++)
        {
            if (bagPocket.itemSlots[i].quantity != 0 && bagPocket.itemSlots[j].quantity != 0
             && bagPocket.itemSlots[i].itemId > bagPocket.itemSlots[j].itemId)
                SwapItemSlots(&bagPocket.itemSlots[i], &bagPocket.itemSlots[j]);
        }
    }
}

static void UpdatePocketItemList(u8 pocketId)
{
    u16 i;

    gBagPocketScrollStates[pocketId].numSlots = 0;
    for (i = 0; i < gBagPockets[pocketId].capacity; i++)
    {
        if (gBagPockets[pocketId].itemSlots[i].quantity != 0)
            gBagPocketScrollStates[pocketId].numSlots++;
    }
    CompactItemsInBagPocket(gBagPockets[pocketId]);
}

static void UpdatePocketItemLists(void)
{
    u8 i;

    for (i = 0; i < POCKETS_COUNT; i++)
        UpdatePocketItemList(i);
}

static void UpdateBagPocketCursorMax(u8 pocketNum)
{
    if (gBagPocketScrollStates[pocketNum].numSlots >= (MAX_ITEMS_SHOWN - 1))
        gBagPocketScrollStates[pocketNum].cursorMax = MAX_ITEMS_SHOWN - 1;
    else
        gBagPocketScrollStates[pocketNum].cursorMax = gBagPocketScrollStates[pocketNum].numSlots;
}

static void UpdateAllBagPocketCursorMax(void)
{
    u8 i;

    for (i = 0; i < POCKETS_COUNT; i++)
        UpdateBagPocketCursorMax(i);
}

static void RemoveCurrentBagItemQuantity(u8 taskId)
{
    u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;

    gCurrentBagPocketItemSlots[index].quantity -= gTasks[taskId].tItemCount;
    if (gCurrentBagPocketItemSlots[index].quantity == 0)  // item slot will be removed if the quantity is zero
    {
        // Un-register the item if registered
        if (gSaveBlock1.registeredItem == gCurrentBagPocketItemSlots[index].itemId)
        {
            RemoveSelectIconFromRegisteredItem();
            gSaveBlock1.registeredItem = ITEM_NONE;
        }

        gCurrentBagPocketItemSlots[index].itemId = ITEM_NONE;
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + (MAX_ITEMS_SHOWN - 1) == gBagPocketScrollStates[sCurrentBagPocket].numSlots
         && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
            gBagPocketScrollStates[sCurrentBagPocket].scrollPosition--;
        UpdatePocketItemList(sCurrentBagPocket);
    }
    UpdateBagPocketCursorMax(sCurrentBagPocket);
}

void RefreshCurrentBagItemSlot(void)
{
    u32 index = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;

    if (gCurrentBagPocketItemSlots[index].quantity == 0)
    {
        gCurrentBagPocketItemSlots[index].itemId = ITEM_NONE;
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + (MAX_ITEMS_SHOWN - 1) == gBagPocketScrollStates[sCurrentBagPocket].numSlots
         && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
            gBagPocketScrollStates[sCurrentBagPocket].scrollPosition--;
        UpdatePocketItemList(sCurrentBagPocket);
    }
    UpdateBagPocketCursorMax(sCurrentBagPocket);
}

static void BagItemSwapNoop(void)
{
}

static void SwapBagItemSlotsByIndex(u8 firstSlot, u8 secondSlot)
{
    struct ItemSlot temp = gCurrentBagPocketItemSlots[firstSlot];

    gCurrentBagPocketItemSlots[firstSlot] = gCurrentBagPocketItemSlots[secondSlot];
    gCurrentBagPocketItemSlots[secondSlot] = temp;
}

static void DoItemSwap(u8 taskId)
{
    PlaySE(SE_SELECT);
    BagItemSwapNoop();
    SwapBagItemSlotsByIndex(
      gTasks[taskId].tBagHighlightedSlotPlusOne - 1,
      gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + gBagPocketScrollStates[sCurrentBagPocket].scrollPosition);
    gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
    StartBagItemListPrinter();
    StartBagDescriptionPrinter(0);
    ItemListMenu_InitMenu();
}

static void CancelItemSwap(u8 taskId)
{
    u8 sourceVisibleRow;

    PlaySE(SE_SELECT);
    BagItemSwapNoop();
    sourceVisibleRow = gTasks[taskId].tBagHighlightedSlotPlusOne - gBagPocketScrollStates[sCurrentBagPocket].scrollPosition - 1;
    gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
    if (sourceVisibleRow < MAX_ITEMS_SHOWN)
        PrintBagItemRows(taskId, sourceVisibleRow, sourceVisibleRow);
    StartBagDescriptionPrinter(0);
}

static void StartItemSwap(u8 taskId)
{
    gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
    PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    StartBagDescriptionPrinter(1);
}

void FillTilemapRectFixedWidth(u16 *tilemap, u8 left, u8 top, u8 width, u8 height, u16 tile)
{
    s16 i;
    s16 j;

    for (i = top; i < top + height; i++)
    {
        for (j = left; j < left + width; j++)
        {
            u32 index = j + i * 32;

            tilemap[index] = tile;
        }
    }
}

static void FillBagTilemapRectWithOne(u16 *tilemap, u8 left, u8 top, u8 width, u8 height)
{
    FillTilemapRectFixedWidth(tilemap, left, top, width, height, 1);
}

static void DrawSelectIcon(u32 itemPos)
{
    u16 *tilemap = gBGTilemapBuffers[2] + 0x5A;

    tilemap += itemPos * 64;
    tilemap[0] = 0x5A;
    tilemap[1] = 0x5B;
    tilemap[2] = 0x5C;
    tilemap[32] = 0x6A;
    tilemap[33] = 0x6B;
    tilemap[34] = 0x6C;
}

static void MoveSelectIcon(u8 itemPos)
{
    u16 i;
    u16 *tilemap;

    tilemap = gBGTilemapBuffers[2] + 0x5A;
    for (i = 0; i < 16; i++)
    {
        tilemap[0] = 0x4F;
        tilemap[1] = 0x4F;
        tilemap[2] = 0x4F;
        tilemap += 32;
    }

    tilemap = gBGTilemapBuffers[2] + 0x5A + itemPos * 64;
    tilemap[0] = 0x5A;
    tilemap[1] = 0x5B;
    tilemap[2] = 0x5C;
    tilemap[32] = 0x6A;
    tilemap[33] = 0x6B;
    tilemap[34] = 0x6C;
}

static void EraseSelectIcon(u8 itemPos)
{
    u16 *tilemap = gBGTilemapBuffers[2] + 0x5A;

    tilemap += itemPos * 64;
    tilemap[0] = 0x4F;
    tilemap[1] = 0x4F;
    tilemap[2] = 0x4F;
    tilemap[32] = 0x4F;
    tilemap[33] = 0x4F;
    tilemap[34] = 0x4F;
}

static void RemoveSelectIconFromRegisteredItem(void)
{
    u8 i;

    for (i = 0; i < MAX_ITEMS_SHOWN; i++)
    {
        if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
            break;
        if (gCurrentBagPocketItemSlots[gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i].itemId == gSaveBlock1.registeredItem)
        {
            EraseSelectIcon(i);
            break;
        }
    }
}

static void AddSelectIconToRegisteredItem(void)
{
    RemoveSelectIconFromRegisteredItem();
    MoveSelectIcon(gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
}

void ConvertIntToItemQuantityString(u8 *dest, u16 quantity, enum StringConvertMode mode, u8 digits)
{
    *dest++ = CHAR_MULT_SIGN;
    dest[0] = EXT_CTRL_CODE_BEGIN;
    dest[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
    dest[2] = 6;
    dest += 3;
    ConvertIntToDecimalStringN(dest, quantity, mode, digits);
}

void PrintItemQuantityAt(u16 quantity, enum StringConvertMode mode, u8 left, u8 top, u8 digits)
{
    ConvertIntToItemQuantityString(gStringVar1, quantity, mode, digits);
    Menu_PrintText(gStringVar1, left, top);
}

static void RefreshBagItemList(u8 taskId)
{
    StartBagItemListPrinter();
}

static void FormatNumberedBagItem(u8 *dest, u16 itemNumber, const u8 *itemName, u16 quantity, u8 quantityDigits)
{
    dest[0] = EXT_CTRL_CODE_BEGIN;
    dest[1] = EXT_CTRL_CODE_CLEAR_TO;
    dest[2] = 8;
    dest += 3;
    dest = ConvertIntToDecimalStringN(dest, itemNumber, STR_CONV_MODE_LEADING_ZEROS, 2);
    dest[0] = EXT_CTRL_CODE_BEGIN;
    dest[1] = EXT_CTRL_CODE_CLEAR_TO;
    dest[2] = 0x18;
    dest += 3;
    dest = AlignStringInMenuWindow(dest, itemName, 0x78 - (quantityDigits + 1) * 6, 0);
    *dest++ = CHAR_MULT_SIGN;
    AlignInt1InMenuWindow(dest, quantity, 0x78, 1);
}

static u8 *SetBagHighlightedItemTextColor(u8 taskId, u8 *text, u8 itemSlot)
{
    if (gTasks[taskId].tBagHighlightedSlotPlusOne - gBagPocketScrollStates[sCurrentBagPocket].scrollPosition - 1 == itemSlot)
    {
        text[0] = EXT_CTRL_CODE_BEGIN;
        text[1] = EXT_CTRL_CODE_COLOR;
        text[2] = TEXT_COLOR_RED;
        text += 3;
    }
    return text;
}

static bool8 TryPrintCloseBagListEntry(u8 itemPos, int drawMode)
{
    u8 y;
    u16 *tilemap;
    struct BagItemListPrinter *printer = &sBagItemListPrinter;

    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + itemPos > gBagPocketScrollStates[sCurrentBagPocket].numSlots)
        return TRUE;
    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + itemPos == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            return TRUE;
        y = itemPos * 2 + 2;
        AlignStringInMenuWindow(gStringVar1, gText_CloseBag, 0x78, 0);
        Menu_PrintText(gStringVar1, 14, y);
        tilemap = gBGTilemapBuffers[2] + 14 + y * 32;
        tilemap[0] = 0x4F;
        tilemap[1] = 0x4F;
        tilemap[32] = 0x4F;
        tilemap[33] = 0x4F;
        if (itemPos == (MAX_ITEMS_SHOWN - 1))
            return TRUE;
        if ((drawMode == 1 && printer->stopAfterSixRows != 0) || drawMode == 2)
            Menu_BlankWindowRect(14, y + 2, 29, 13);
        else
            Menu_BlankWindowRect(14, y + 2, 29, 17);
        return TRUE;
    }
    return FALSE;
}

static void PrintStandardBagItemRows(u16 taskId, int topItemOffset, int bottomItemOffset, int drawMode)
{
    u8 i;

    for (i = topItemOffset; i <= bottomItemOffset; i++)
    {
        u8 slot;
        u8 y;
        u8 *text;

        if (TryPrintCloseBagListEntry(i, drawMode) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        text = gStringVar1;
        text = SetBagHighlightedItemTextColor(taskId, text, i);
        text = AlignStringInMenuWindow(text, GetItemName(gCurrentBagPocketItemSlots[slot].itemId), 0x66, 0);
        *text++ = CHAR_MULT_SIGN;
        AlignInt1InMenuWindow(text, gCurrentBagPocketItemSlots[slot].quantity, 0x78, 1);
        Menu_PrintText(gStringVar1, 14, y);
    }
}

static void PrintKeyItemRows(u16 taskId, int topItemOffset, int bottomItemOffset, int drawMode)
{
    u8 i;

    for (i = topItemOffset; i <= bottomItemOffset; i++)
    {
        u8 slot;
        u8 y;
        u8 *text;

        if (TryPrintCloseBagListEntry(i, drawMode) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        text = gStringVar1;
        text = SetBagHighlightedItemTextColor(taskId, text, i);
        AlignStringInMenuWindow(text, GetItemName(gCurrentBagPocketItemSlots[slot].itemId), KEY_ITEM_NAME_WIDTH, 0);
        Menu_PrintText(gStringVar1, 14, y);
        if (sDrawRegisteredIconDuringPocketSwitch)
        {
            if (gCurrentBagPocketItemSlots[slot].itemId == gSaveBlock1.registeredItem)
                DrawSelectIcon(i);
        }
        else
        {
            if (gCurrentBagPocketItemSlots[slot].itemId == gSaveBlock1.registeredItem)
                MoveSelectIcon(i);
            else
                EraseSelectIcon(i);
        }
    }
}

static void PrintTMHMItemRows(u16 taskId, int topItemOffset, int bottomItemOffset, int drawMode)
{
    u8 i;

    for (i = topItemOffset; i <= bottomItemOffset; i++)
    {
        u8 slot;
        u8 y;
        u16 tilemapOffset;
        u8 *text;

        if (TryPrintCloseBagListEntry(i, drawMode) == TRUE)
            break;

        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;
        tilemapOffset = y * 32 + 14;
        text = gStringVar1;
        text = SetBagHighlightedItemTextColor(taskId, text, i);

        if (gCurrentBagPocketItemSlots[slot].itemId < ITEM_HM_CUT)
        {
            const u8 *moveName;
            gBGTilemapBuffers[2][tilemapOffset + 0] = 0x59;
            gBGTilemapBuffers[2][tilemapOffset + 1] = 0x4F;
            gBGTilemapBuffers[2][tilemapOffset + 32] = 0x69;
            gBGTilemapBuffers[2][tilemapOffset + 33] = 0x4F;
            moveName = gMoveNames[ItemIdToBattleMoveId(gCurrentBagPocketItemSlots[slot].itemId)];
            FormatNumberedBagItem(text, gCurrentBagPocketItemSlots[slot].itemId - (ITEM_TM_FOCUS_PUNCH - 1), moveName, gCurrentBagPocketItemSlots[slot].quantity, 2);
        }
        else
        {
            const u8 *moveName;
            gBGTilemapBuffers[2][tilemapOffset + 0] = 0x105D;
            gBGTilemapBuffers[2][tilemapOffset + 1] = 0x105E;
            gBGTilemapBuffers[2][tilemapOffset + 32] = 0x106D;
            gBGTilemapBuffers[2][tilemapOffset + 33] = 0x106E;
            text[0] = EXT_CTRL_CODE_BEGIN;
            text[1] = EXT_CTRL_CODE_CLEAR_TO;
            text[2] = 0x11;
            text += 3;
            text = ConvertIntToDecimalStringSimple(text, gCurrentBagPocketItemSlots[slot].itemId - (ITEM_HM_CUT - 1));
            text[0] = EXT_CTRL_CODE_BEGIN;
            text[1] = EXT_CTRL_CODE_CLEAR_TO;
            text[2] = 0x18;
            text += 3;
            moveName = gMoveNames[ItemIdToBattleMoveId(gCurrentBagPocketItemSlots[slot].itemId)];
            AlignStringInMenuWindow(text, moveName, 0x78, 0);
        }

        Menu_PrintText(gStringVar1, 14, y);
    }
}

static void PrintBerryItemRows(u16 taskId, int topItemOffset, int bottomItemOffset, int drawMode)
{
    u8 i;

    for (i = topItemOffset; i <= bottomItemOffset; i++)
    {
        u8 slot;
        u8 y;
        u8 *text;
        u16 tilemapOffset;

        if (TryPrintCloseBagListEntry(i, drawMode) == TRUE)
            break;
        slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + i;
        y = i * 2 + 2;

        tilemapOffset = 14 + y * 32;
        gBGTilemapBuffers[2][tilemapOffset] = 0x59;
        tilemapOffset += 32;
        gBGTilemapBuffers[2][tilemapOffset] = 0x69;

        text = gStringVar1;
        text = SetBagHighlightedItemTextColor(taskId, text, i);
        CopyItemName(gCurrentBagPocketItemSlots[slot].itemId, gStringVar2);
        FormatNumberedBagItem(text, gCurrentBagPocketItemSlots[slot].itemId - (FIRST_BERRY_INDEX - 1), gStringVar2, gCurrentBagPocketItemSlots[slot].quantity, 3);
        Menu_PrintText(gStringVar1, 14, y);
    }
}

static void PrintBagItemRowsAndScrollArrows(u16 taskId, int topItemOffset, int bottomItemOffset, int drawMode)
{
    switch (sCurrentBagPocket)
    {
    case ITEMS_POCKET:
    case BALLS_POCKET:
        PrintStandardBagItemRows(taskId, topItemOffset, bottomItemOffset, drawMode);
        break;
    case KEYITEMS_POCKET:
        PrintKeyItemRows(taskId, topItemOffset, bottomItemOffset, drawMode);
        break;
    case TMHM_POCKET:
        PrintTMHMItemRows(taskId, topItemOffset, bottomItemOffset, drawMode);
        break;
    case BERRIES_POCKET:
        PrintBerryItemRows(taskId, topItemOffset, bottomItemOffset, drawMode);
        break;
    }
    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, VISIBLE);
    else
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, INVISIBLE);
    if ((sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + MAX_ITEMS_SHOWN < gBagPocketScrollStates[sCurrentBagPocket].numSlots + 1)
     || (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER && gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + MAX_ITEMS_SHOWN < gBagPocketScrollStates[sCurrentBagPocket].numSlots))
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, VISIBLE);
    else
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
}

static void PrintBagItemRows(u16 taskId, int topItemOffset, int bottomItemOffset)
{
    PrintBagItemRowsAndScrollArrows(taskId, topItemOffset, bottomItemOffset, 0);
}

static void PrintBagItemRowsAboveMessage(u16 taskId)
{
    PrintBagItemRowsAndScrollArrows(taskId, 0, 5, 2);
}

static void ItemListMenu_InitDescription(s16 itemId)
{
    u8 linesPrinted;

    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        linesPrinted = Menu_PrintTextWithLineClearing(gText_ReturnTo, 4, 0x68, 0x68, 1);
        linesPrinted += Menu_PrintTextWithLineClearing(gBagMenu_ReturnToStrings[sReturnLocation], 4, 0x78, 0x68, 1);
    }
    else
    {
        linesPrinted = Menu_PrintTextWithLineClearing(GetItemDescription(itemId), 4, 0x68, 0x68, 1);
    }

    if (linesPrinted < 3)
        Menu_EraseWindowRect(0, 13 + linesPrinted * 2, 13, 20);
}

static void ItemListMenu_ChangeDescription(s16 itemId, int line)
{
    u8 description[100];

    if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
    {
        if (line == 0)
        {
            Menu_EraseWindowRect(0, 13, 13, 20);
            Menu_PrintTextPixelCoords(gText_ReturnTo, 4, 0x68, 0);
        }
        else if (line == 1)
        {
            Menu_PrintTextPixelCoords(gBagMenu_ReturnToStrings[sReturnLocation], 4, 0x78, 0);
        }
    }
    else
    {
        if (line == 0)
            Menu_EraseWindowRect(0, 13, 13, 20);
        if (CopyItemDescriptionLine(description, itemId, line))
            Menu_PrintTextPixelCoords(description, 4, 104 + line * 16, 0);
    }
}

static bool32 CopyTextLine(u8 *destination, const u8 *source, u32 line)
{
    u32 linesRemaining = line + 1;
    const u8 *src = source;
    u8 *dst = destination;

    while (1)
    {
        if (*src == CHAR_NEWLINE || *src == EOS)
        {
            linesRemaining--;
            if (linesRemaining == 0)
            {
                *dst = EOS;
                return TRUE;
            }
            if (*src == EOS)
                return FALSE;
            // got a new line - reset dst pointer
            dst = destination;
            src++;
        }
        else
        {
            *dst++ = *src++;
        }
    }
}

static void PrintBagDescriptionLine(const u8 *text, u32 line)
{
    u8 buffer[100];

    if (line == 0)
        Menu_EraseWindowRect(0, 13, 13, 20);
    if (CopyTextLine(buffer, text, line))
        Menu_PrintTextPixelCoords(buffer, 4, 104 + line * 16, 0);
}

static void OnBagItemCursorMoved(u8 taskId)
{
    if (gTasks[taskId].tBagHighlightedSlotPlusOne == 0)
        StartBagDescriptionPrinter(0);
    PlaySE(SE_SELECT);
    sBagShakeRequested = 1;
}

static void ScrollBagItemList(s8 delta, u8 taskId)
{
    gBagPocketScrollStates[sCurrentBagPocket].scrollPosition += delta;
    Menu_MoveCursor(0);
    SetBagListCursorPosition();
    StartBagItemListPrinter();
    OnBagItemCursorMoved(taskId);
}

static void MoveBagItemCursor(s8 delta, u8 taskId)
{
    gBagPocketScrollStates[sCurrentBagPocket].cursorPosition = Menu_MoveCursor(delta);
    SetBagListCursorPosition();
    OnBagItemCursorMoved(taskId);
}

static const u8 *GetFirstFieldBagContextActionText(u16 itemId)
{
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_MACH_BIKE | PLAYER_AVATAR_FLAG_ACRO_BIKE))
    {
        if (itemId == ITEM_MACH_BIKE || itemId == ITEM_ACRO_BIKE)
            return gMenuText_Walk;
    }
    if (ItemIsMail(itemId) == TRUE)
        return gMenuText_Check;
    return sItemMenuActions[sContextMenuItemsPtr[0]].text;
}

static void DrawFieldBagContextMenu(u16 *tilemap)
{
    u8 i;

    if (sContextMenuNumItems == 4)
    {
        Menu_DrawStdWindowFrame(0, 7, 13, 12);
        FillBagTilemapRectWithOne(tilemap, 1, 8, 12, 4);
        if (MenuHelpers_IsLinkActive() == TRUE && sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
        {
            StartBagContextMenuPrinter(1, 0);
        }
        else
        {
            for (i = 0; i < sContextMenuNumItems; i++)
            {
                const u8 *text;

                if (i == 0)
                    text = GetFirstFieldBagContextActionText(gSpecialVar_ItemId);
                else
                    text = sItemMenuActions[sContextMenuItemsPtr[i]].text;
                Menu_PrintText(text, 1 + (i / 2) * 6, 8 + (i % 2) * 2);
            }
        }
        if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            InitMenu(0, 1, 8, sContextMenuNumItems, sPopupMenuSelection, 1);
        else
            InitMenu(0, 1, 8, sContextMenuNumItems, 0, 1);
        Menu_SetCursorWidthInPixels(0x2F);
    }
    else
    {
        Menu_DrawStdWindowFrame(0, 5, 13, 12);
        FillBagTilemapRectWithOne(tilemap, 1, 6, 12, 6);
        for (i = 0; i < sContextMenuNumItems; i++)
            Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[i]].text, 1 + (i / 3) * 6, 6 + (i % 3) * 2);
        InitMenu(0, 1, 6, sContextMenuNumItems, 0, 1);
        Menu_SetCursorWidthInPixels(0x2F);
    }
    StartBagDescriptionPrinter(2);
}

static void CloseBagContextMenu(u16 *tilemap)
{
    DestroyBagListCursor();
    ClearBagTilemapRect(tilemap, 0, 6, 13, 6);
    Menu_EraseWindowRect(0, 5, 13, 12);
    ClearBagItemDescription();
}

static void DrawBagQuantityWindow(u8 taskId, u8 left, u8 top, u8 width, u8 height, u8 digits)
{
    gTasks[taskId].tItemCount = 1;
    gTasks[taskId].tQuantityWindowX = left + 2;
    gTasks[taskId].tQuantityWindowY = top + 1;
    Menu_DrawStdWindowFrame(left, top, left + width, top + height);
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], left + 1, top + 1, width - 1, height - 1);
    PrintItemQuantityAt(1, STR_CONV_MODE_RIGHT_ALIGN, left + 2, top + 1, digits);
}

static void StartBagPocketSwitch(s8 delta, u8 ballRotation)
{
    PlaySE(SE_SELECT);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, INVISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_LEFT, INVISIBLE);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_RIGHT, INVISIBLE);
    PauseScrollIndicatorArrow(SCROLL_ARROW_UP);
    PauseScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    PauseScrollIndicatorArrow(SCROLL_ARROW_LEFT);
    PauseScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
    ChangePocket(gBGTilemapBuffers[2], delta);
    DrawPocketIndicatorDots(gBGTilemapBuffers[2], sCurrentBagPocket);
    SetFieldBagContextActions();
    RemoveSwitchPocketRotatingBallSprite();
    CreateBagPokeballSprite(ballRotation);
}

static bool8 HandleBagPocketSwitchInput(void)
{
    if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER || sReturnLocation == ITEMMENULOCATION_BERRY_TREE)
        return FALSE;
    if (gMain.newKeys == DPAD_RIGHT || GetLRKeysPressed() == MENU_R_PRESSED)
    {
        StartBagPocketSwitch(1, 2);
        return TRUE;
    }
    if (gMain.newKeys == DPAD_LEFT || GetLRKeysPressed() == MENU_L_PRESSED)
    {
        StartBagPocketSwitch(-1, 1);
        return TRUE;
    }
    return FALSE;
}

static void Task_HandlePocketSwitchWhileAnimating(u8 taskId)
{
    HandleBagPocketSwitchInput();
}

static bool8 HandleBagItemListNavigation(u8 taskId)
{
    bool8 retVal = FALSE;

    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != 0)
            MoveBagItemCursor(-1, taskId);
        else if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition != 0)
            ScrollBagItemList(-1, taskId);
        if (gLinkOpen == TRUE && gMain.keyRepeatCounter == 5)
            gMain.keyRepeatCounter = 11;
        retVal = TRUE;
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER)
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].cursorMax)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                    ScrollBagItemList(1, taskId);
            }
            else
            {
                MoveBagItemCursor(1, taskId);
            }
        }
        else
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots - 1)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].cursorMax)
                    MoveBagItemCursor(1, taskId);
                else
                    ScrollBagItemList(1, taskId);
            }
        }
        retVal = TRUE;
        if (gLinkOpen == TRUE && gMain.keyRepeatCounter == 5)
            gMain.keyRepeatCounter = 11;
    }
    else
    {
        if (gTasks[taskId].tBagHighlightedSlotPlusOne == 0 && HandleBagPocketSwitchInput() == TRUE)
        {
            HideBagListCursor();
            gTasks[taskId].func = Task_HandlePocketSwitchWhileAnimating;
            retVal = TRUE;
        }
        else
        {
            SetBagListCursorPosition();
        }
    }
    return retVal;
}

static void Task_BagMenu_HandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        if (HandleBagItemListNavigation(taskId) == TRUE)
        {
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
            return;
        }

        if (JOY_NEW(SELECT_BUTTON)
         && !(sCurrentBagPocket == BERRIES_POCKET || sCurrentBagPocket == TMHM_POCKET)
         && (sReturnLocation == ITEMMENULOCATION_FIELD || sReturnLocation == ITEMMENULOCATION_BATTLE))
        {
            if (tBagHighlightedSlotPlusOne == 0)
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                {
                    PlaySE(SE_SELECT);
                    StartItemSwap(taskId);
                }
                SetTaskToWaitForLinkRecvQueueSpace(taskId);
            }
            else
            {
                if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition != gBagPocketScrollStates[sCurrentBagPocket].numSlots)
                {
                    PlaySE(SE_SELECT);
                    DoItemSwap(taskId);
                }
                else
                {
                    CancelItemSwap(taskId);
                }
                SetTaskToWaitForLinkRecvQueueSpace(taskId);
            }
            return;
        }

        if (JOY_NEW(A_BUTTON))
        {
            if (gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition == gBagPocketScrollStates[sCurrentBagPocket].numSlots)
            {
                if (tBagHighlightedSlotPlusOne == 0)
                {
                    gSpecialVar_ItemId = ITEM_NONE;
                    sItemSelectFuncs[sReturnLocation].onBagClose(taskId);
                }
                else
                {
                    CancelItemSwap(taskId);
                }
                SetTaskToWaitForLinkRecvQueueSpace(taskId);
            }
            else
            {
                if (tBagHighlightedSlotPlusOne == 0)
                {
                    PlaySE(SE_SELECT);
                    gCurSelectedItemSlotIndex = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
                    gSpecialVar_ItemId = gCurrentBagPocketItemSlots[gCurSelectedItemSlotIndex].itemId;
                    sItemSelectFuncs[sReturnLocation].onItemSelect(taskId);
                    StopScrollIndicatorArrow(SCROLL_ARROW_UP);
                    StopScrollIndicatorArrow(SCROLL_ARROW_DOWN);
                    StopScrollIndicatorArrow(SCROLL_ARROW_LEFT);
                    StopScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
                    RequestBagItemListRedrawPause();
                }
                else
                {
                    DoItemSwap(taskId);
                }
                SetTaskToWaitForLinkRecvQueueSpace(taskId);
            }
            return;
        }

        if (JOY_NEW(B_BUTTON))
        {
            if (tBagHighlightedSlotPlusOne == 0)
            {
                if (sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER)
                {
                    gSpecialVar_ItemId = ITEM_NONE;
                    sItemSelectFuncs[sReturnLocation].onBagClose(taskId);
                }
            }
            else
            {
                CancelItemSwap(taskId);
            }
            SetTaskToWaitForLinkRecvQueueSpace(taskId);
            return;
        }
    }
}

bool8 AdjustQuantityAccordingToDPadInput(u8 taskId, u16 max)
{
    s16 *data = gTasks[taskId].data;

    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (tItemCount != max)
            tItemCount++;
        else
            tItemCount = 1;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (tItemCount != 1)
            tItemCount--;
        else
            tItemCount = max;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
    {
        if (tItemCount + 10 < max)
            tItemCount += 10;
        else
            tItemCount = max;
        return TRUE;
    }

    if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
    {
        if (tItemCount > 10)
            tItemCount -= 10;
        else
            tItemCount = 1;
        return TRUE;
    }

    return FALSE;
}

static bool8 UpdateBagItemQuantityInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (AdjustQuantityAccordingToDPadInput(taskId, gCurrentBagPocketItemSlots[gCurSelectedItemSlotIndex].quantity) == TRUE)
    {
        // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
        if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
            PrintItemQuantityAt(tItemCount, STR_CONV_MODE_RIGHT_ALIGN, tQuantityWindowX, tQuantityWindowY, BERRY_CAPACITY_DIGITS);
        else
            PrintItemQuantityAt(tItemCount, STR_CONV_MODE_RIGHT_ALIGN, tQuantityWindowX, tQuantityWindowY, BAG_ITEM_CAPACITY_DIGITS);
        return TRUE;
    }
    return FALSE;
}

static void CB2_InitBagMenuFromStartMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
    {
        SetFieldBagContextActions();
        sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
    }
}

void CB2_BagMenuFromStartMenu(void)
{
    sReturnLocation = ITEMMENULOCATION_FIELD;
    SetMainCallback2(CB2_InitBagMenuFromStartMenu);
}

static void Task_HandleTwoRowBagContextMenu(u8 taskId)
{
    TaskFunc action = NULL;
    if (IsBagContextMenuPrinterIdle())
    {
        while (1)
        {
            if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
            {
                if ((sPopupMenuSelection & 1) && sContextMenuItemsPtr[sPopupMenuSelection - 1] != ACTION_DUMMY)
                {
                    PlaySE(SE_SELECT);
                    sPopupMenuSelection = MoveMenuCursorInTwoColumns(-1);
                }
                break;
            }
            if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
            {
                if ((!(sPopupMenuSelection & 1)) && sContextMenuItemsPtr[sPopupMenuSelection + 1] != ACTION_DUMMY)
                {
                    PlaySE(SE_SELECT);
                    sPopupMenuSelection = MoveMenuCursorInTwoColumns(1);
                }
                break;
            }
            if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
            {
                if ((sPopupMenuSelection >= 2) && sContextMenuItemsPtr[sPopupMenuSelection - 2] != ACTION_DUMMY)
                {
                    PlaySE(SE_SELECT);
                    sPopupMenuSelection = MoveMenuCursorInTwoColumns(-2);
                }
                break;
            }
            if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
            {
                if ((sPopupMenuSelection < 2) && sContextMenuItemsPtr[sPopupMenuSelection + 2] != ACTION_DUMMY)
                {
                    PlaySE(SE_SELECT);
                    sPopupMenuSelection = MoveMenuCursorInTwoColumns(2);
                }
                break;
            }
            if (JOY_NEW(A_BUTTON))
            {
                gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
                CloseBagContextMenu(gBGTilemapBuffers[1]);
                action = sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8;
                action(taskId);
                break;
            }
            if (JOY_NEW(B_BUTTON))
            {
                gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
                PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
                CloseBagContextMenu(gBGTilemapBuffers[1]);
                action = sItemMenuActions[sContextMenuItemsPtr[3]].func.void_u8;
                action(taskId);
                break;
            }
            break;
        }
    }
    if (action == NULL)
    {
        if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
        {
            if (sPopupMenuSelection == 0)
                Menu_SetCursorWidthInTiles(12);
            else if (sPopupMenuSelection < 2)
                Menu_SetCursorWidthInPixels(47);
            else
                Menu_SetCursorWidthInPixels(48);
        }
        else
        {
            if (sPopupMenuSelection < 2)
                Menu_SetCursorWidthInPixels(47);
            else
                Menu_SetCursorWidthInPixels(48);
        }
    }
}

static void Task_HandleThreeRowBagContextMenu(u8 taskId)
{
    TaskFunc action = NULL;

    while (1)
    {
        if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
        {
            if (sPopupMenuSelection != 0 && sContextMenuItemsPtr[sPopupMenuSelection - 1] != ACTION_DUMMY)
            {
                PlaySE(SE_SELECT);
                sPopupMenuSelection = MoveMenuCursorInTwoColumns(-1);
            }
            break;
        }
        if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
        {
            if (sPopupMenuSelection != sContextMenuNumItems - 1 && sPopupMenuSelection != 2 && sContextMenuItemsPtr[sPopupMenuSelection + 1] != ACTION_DUMMY)
            {
                PlaySE(SE_SELECT);
                sPopupMenuSelection = MoveMenuCursorInTwoColumns(1);
            }
            break;
        }
        if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
        {
            if ((sPopupMenuSelection >= 3) && sContextMenuItemsPtr[sPopupMenuSelection - 3] != ACTION_DUMMY)
            {
                PlaySE(SE_SELECT);
                sPopupMenuSelection = MoveMenuCursorInTwoColumns(-3);
            }
            break;
        }
        if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
        {
            if ((sPopupMenuSelection < 3) && sContextMenuItemsPtr[sPopupMenuSelection + 3] != ACTION_DUMMY)
            {
                PlaySE(SE_SELECT);
                sPopupMenuSelection = MoveMenuCursorInTwoColumns(3);
            }
            break;
        }
        if (JOY_NEW(A_BUTTON))
        {
            gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
            CloseBagContextMenu(gBGTilemapBuffers[1]);
            action = sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8;
            action(taskId);
            break;
        }
        if (JOY_NEW(B_BUTTON))
        {
            gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
            PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
            CloseBagContextMenu(gBGTilemapBuffers[1]);
            action = sItemMenuActions[sContextMenuItemsPtr[5]].func.void_u8;
            action(taskId);
            break;
        }
        break;
    }
    if (action == NULL)
    {
        if (sPopupMenuSelection == 0)
        {
            Menu_SetCursorWidthInTiles(12);
        }
        else if (sPopupMenuSelection < 3)
        {
            Menu_SetCursorWidthInPixels(47);
        }
        else
        {
            Menu_SetCursorWidthInPixels(48);
        }
    }
}

static void DrawLinkBagContextMenu(void)
{
    u8 topRow;

    sContextMenuItemsPtr = sContextMenuItems_LinkByPocket[sCurrentBagPocket];
    if (sCurrentBagPocket == KEYITEMS_POCKET)
    {
        sContextMenuNumItems = 1;
        topRow = 9;
    }
    else if (IsHoldingItemAllowed(gSpecialVar_ItemId) == FALSE)
    {
        sContextMenuItemsPtr = sContextMenuItems_LinkByPocket[KEYITEMS_POCKET];
        sContextMenuNumItems = 1;
        topRow = 9;
    }
    else
    {
        sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_LinkByPocket[sCurrentBagPocket]);
        topRow = 7;
    }
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 7, topRow + 1, 6, sContextMenuNumItems * 2);
    Menu_DrawStdWindowFrame(6, topRow, 13, sContextMenuNumItems * 2 + 1 + topRow);
    StartBagContextMenuPrinter(0, topRow);
    InitMenu(0, 7, topRow + 1, sContextMenuNumItems, 0, 6);
}

static void Task_HandleLinkBagContextMenu(u8 taskId)
{
    if (IsBagContextMenuPrinterIdle() != FALSE)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            if (sPopupMenuSelection != 0)
            {
                PlaySE(SE_SELECT);
                sPopupMenuSelection = Menu_MoveCursor(-1);
            }
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            if (sPopupMenuSelection != sContextMenuNumItems - 1)
            {
                PlaySE(SE_SELECT);
                sPopupMenuSelection = Menu_MoveCursor(1);
            }
        }
        else if (JOY_NEW(A_BUTTON))
        {
            gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
            PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
            CloseBagContextMenu(gBGTilemapBuffers[1]);
            sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8(taskId);
        }
        else if (JOY_NEW(B_BUTTON))
        {
            gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
            CloseBagContextMenu(gBGTilemapBuffers[1]);
            sItemMenuActions[ACTION_CANCEL].func.void_u8(taskId);
        }
    }
}

static void OnBagClose_Field(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToFieldWithOpenMenu >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToFieldWithOpenMenu;
    gMonMenuSelection = 0;
    BeginBagMenuCloseWithSound(taskId);
}

static void Task_ItemContext_Normal(u8 taskId)
{
    sPopupMenuSelection = 0;
    if (sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
        sPopupMenuSelection = 1;
    gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
    PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    DestroyBagListCursor();
    if (MenuHelpers_IsLinkActive() == TRUE && sReturnLocation != ITEMMENULOCATION_BERRY_BLENDER)
    {
        DrawLinkBagContextMenu();
        gTasks[taskId].func = Task_HandleLinkBagContextMenu;
    }
    else
    {
        DrawFieldBagContextMenu(gBGTilemapBuffers[1]);
        if (sCurrentBagPocket != BERRIES_POCKET || sReturnLocation == ITEMMENULOCATION_BERRY_BLENDER)
            gTasks[taskId].func = Task_HandleTwoRowBagContextMenu;
        else
            gTasks[taskId].func = Task_HandleThreeRowBagContextMenu;
    }
}

static void Task_FadeAndCloseBagMenu(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_CloseBagMenu;
}

static void BeginBagMenuCloseWithSound(u8 taskId)
{
    PlaySE(SE_SELECT);
    Task_FadeAndCloseBagMenu(taskId);
}

void Task_CloseBagMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active)
    {
        MainCallback cb = (MainCallback)((u16)tBagExitCallbackHi << 16 | (u16)tBagExitCallbackLo);

        SetMainCallback2(cb);
        FreeAndReserveObjectSpritePalettes();
        DestroyTask(taskId);
    }
}

void CB2_ReturnToBagMenuPocket(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            ResetTasks();
            sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void ItemMenu_UseOutOfBattle(u8 taskId)
{
    if (GetItemFieldFunc(gSpecialVar_ItemId) != NULL)
    {
        PlaySE(SE_SELECT);
        if (CalculatePlayerPartyCount() == 0 && GetItemType(gSpecialVar_ItemId) == ITEM_USE_PARTY_MENU)
        {
            PrintThereIsNoPokemon(taskId);
        }
        else
        {
            gTasks[taskId].tUsingRegisteredKeyItem = FALSE;
            if (sCurrentBagPocket != BERRIES_POCKET)
                GetItemFieldFunc(gSpecialVar_ItemId)(taskId);
            else
                ItemUseOutOfBattle_Berry(taskId);
        }
    }
}

static void PrintThereIsNoPokemon(u8 taskId)
{
    DestroyBagListCursor();
    ClearBagItemDescription();
    DisplayOrDeferBagItemMessage(taskId, gText_NoPokemon, CloseItemMessage, 1);
}

static void Task_ReturnToBagAfterItemMessage(u8 taskId)
{
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

void CloseItemMessage(u8 taskId)
{
    ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
    Menu_EraseWindowRect(7, 7, 13, 12);
    Menu_EraseWindowRect(0, 14, 29, 19);
    gTasks[taskId].func = Task_ReturnToBagAfterItemMessage;
}

void CleanUpOverworldMessage(u8 taskId)
{
    Menu_EraseWindowRect(0, 13, 29, 19);
    DestroyTask(taskId);
    ScriptUnfreezeObjectEvents();
    UnlockPlayerFieldControls();
}

void ExecuteItemUseFromBlackPalette(void)
{
    FadeInFromBlack();
    CreateTask(Task_CallItemUseOnFieldCallback, 8);
}

static void Task_CallItemUseOnFieldCallback(u8 taskId)
{
    if (IsWeatherNotFadingIn() == TRUE)
        gItemUseOnFieldCB(taskId);
}

void CB2_ReturnToBagMenuAfterMail(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

static void ReturnToBagAfterQuantityAction(u8 taskId)
{
    gTasks[taskId].tItemCount = 0;
    CloseBagContextMenu(gBGTilemapBuffers[1]);
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

static void DrawBagConfirmYesNoWindow(void)
{
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 8, 8, 5, 4);
    DisplayYesNoMenu(7, 7, 1);
}

static void ShowTossItemConfirmation(u16 itemId, u16 quantity)
{
    CopyItemName(itemId, gStringVar1);
    if (quantity >= 100)
        ConvertIntToDecimalStringN(gStringVar2, quantity, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
    else
        ConvertIntToDecimalStringN(gStringVar2, quantity, STR_CONV_MODE_LEFT_ALIGN, BAG_ITEM_CAPACITY_DIGITS);
    CloseBagContextMenu(gBGTilemapBuffers[1]);
    StartBagDescriptionPrinter(5);
    DrawBagConfirmYesNoWindow();
}

static void ShowTossedItemMessage(void)
{
    CloseBagContextMenu(gBGTilemapBuffers[1]);
    Menu_EraseWindowRect(7, 6, 11, 13);
    StartBagDescriptionPrinter(4);
}

static void Task_WaitForBagItemRemovalMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
        RefreshBagItemList(taskId);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void ConfirmToss(u8 taskId)
{
    ShowTossedItemMessage();
    RemoveCurrentBagItemQuantity(taskId);
    gTasks[taskId].func = Task_WaitForBagItemRemovalMessage;
}

static void CancelToss(u8 taskId)
{
    ReturnToBagAfterQuantityAction(taskId);
}

static void Task_ChooseHowManyToToss(u8 taskId)
{
    if (UpdateBagItemQuantityInput(taskId) == TRUE)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        ShowTossItemConfirmation(gSpecialVar_ItemId, gTasks[taskId].tItemCount);
        DoYesNoFuncWithChoice(taskId, &sYesNoTossFunctions);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void ItemMenu_Toss(u8 taskId)
{
    PlaySE(SE_SELECT);
    gTasks[taskId].func = Task_ChooseHowManyToToss;
    StartBagDescriptionPrinter(3);
    // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
    if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
        DrawBagQuantityWindow(taskId, 6, 9, 7, 3, BERRY_CAPACITY_DIGITS);
    else
        DrawBagQuantityWindow(taskId, 7, 9, 6, 3, BAG_ITEM_CAPACITY_DIGITS);
}

static void ItemMenu_Cancel(u8 taskId)
{
    PlaySE(SE_SELECT);
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

static void ItemMenu_Register(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (gSaveBlock1.registeredItem == gSpecialVar_ItemId)
    {
        // Un-register the registered item
        RemoveSelectIconFromRegisteredItem();
        gSaveBlock1.registeredItem = ITEM_NONE;
    }
    else
    {
        AddSelectIconToRegisteredItem();
        gSaveBlock1.registeredItem = gSpecialVar_ItemId;
    }
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

static void Task_ReturnToBagAfterGiveItemError(u8 taskId)
{
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

static void HandleErrorMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
        Menu_EraseWindowRect(0, 14, 29, 19);
        gTasks[taskId].func = Task_ReturnToBagAfterGiveItemError;
    }
}

static void PrintItemCantBeHeld(u8 taskId)
{
    DestroyBagListCursor();
    CopyItemName(gSpecialVar_ItemId, gStringVar1);
    StringExpandPlaceholders(gStringVar4, gText_Var1CantBeHeld);
    ClearBagItemDescription();
    DisplayOrDeferBagItemMessage(taskId, gStringVar4, HandleErrorMessage, 1);
}

static void ItemMenu_Give(u8 taskId)
{
    PlaySE(SE_SELECT);
    if (IsWritingMailAllowed(gSpecialVar_ItemId) == FALSE)
    {
        DestroyBagListCursor();
        ClearBagItemDescription();
        DisplayOrDeferBagItemMessage(taskId, gText_CantWriteMail, HandleErrorMessage, 1);
    }
    else if (GetItemImportance(gSpecialVar_ItemId) == 0)
    {
        if (CalculatePlayerPartyCount() == 0)
        {
            PrintThereIsNoPokemon(taskId);
        }
        else
        {
            gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ShowPartyMenuForItemUse >> 16;
            gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ShowPartyMenuForItemUse;
            gTasks[taskId].func = Task_CloseBagMenu;
            gPokemonItemUseType = ITEM_USE_GIVE_ITEM;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
    }
    else
    {
        PrintItemCantBeHeld(taskId);
    }
}

static void ItemMenu_CheckTag(u8 taskId)
{
    BeginBagMenuCloseWithSound(taskId);
    gTasks[taskId].tBagExitCallbackHi = (u32)DoBerryTagScreen >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)DoBerryTagScreen;
}

static void CB2_InitBagMenuFromParty(void)
{
    if (TrySetupBagMenu() == TRUE)
        sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
}

void CB2_BagMenuFromParty(void)
{
    sReturnLocation = ITEMMENULOCATION_PARTY;
    SetMainCallback2(CB2_InitBagMenuFromParty);
}

static void OnBagClose_PkmnList(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_GiveHoldItem >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_GiveHoldItem;
    BeginBagMenuCloseWithSound(taskId);
}

static void Task_ItemContext_GiveToParty(u8 taskId)
{
    u8 pocket = sCurrentBagPocket + 1;

    if (IsWritingMailAllowed(gSpecialVar_ItemId) == FALSE)
    {
        DestroyBagListCursor();
        ClearBagItemDescription();
        DisplayOrDeferBagItemMessage(taskId, gText_CantWriteMail, HandleErrorMessage, 1);
    }
    else if (IsHoldingItemAllowed(gSpecialVar_ItemId) == FALSE)
    {
        DestroyBagListCursor();
        CopyItemName(gSpecialVar_ItemId, gStringVar1);
        StringExpandPlaceholders(gStringVar4, gText_Var1CantBeHeldHere);
        ClearBagItemDescription();
        DisplayOrDeferBagItemMessage(taskId, gStringVar4, HandleErrorMessage, 1);
    }
    else if (pocket != POCKET_KEY_ITEMS && GetItemImportance(gSpecialVar_ItemId) == 0)
    {
        gTasks[taskId].tBagExitCallbackHi = (u32)CB2_GiveHoldItem >> 16;
        gTasks[taskId].tBagExitCallbackLo = (u32)CB2_GiveHoldItem;
        Task_FadeAndCloseBagMenu(taskId);
    }
    else
    {
        PrintItemCantBeHeld(taskId);
    }
}

static void CB2_InitSellBagMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
        sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
}

void CB2_GoToSellMenu(void)
{
    sReturnLocation = ITEMMENULOCATION_SHOP;
    SetMainCallback2(CB2_InitSellBagMenu);
}

static void OnBagClose_Shop(u8 taskId)
{
    gFieldCallback = MapPostLoadHook_ReturnToShopMenu;
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToField >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToField;
    BeginBagMenuCloseWithSound(taskId);
}

static void Task_ItemContext_Sell(u8 taskId)
{
    ClearBagItemDescription();
    gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
    PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    DestroyBagListCursor();
    CopyItemName(gSpecialVar_ItemId, gStringVar2);
    if (GetItemPrice(gSpecialVar_ItemId) == 0)
    {
        StringExpandPlaceholders(gStringVar4, gText_CantBuyKeyItem);
        DisplayOrDeferBagItemMessage(taskId, gStringVar4, CloseSellErrorMessage, 1);
    }
    else
    {
        StringExpandPlaceholders(gStringVar4, gText_HowManyToSell);
        DisplayOrDeferBagItemMessage(taskId, gStringVar4, InitSellHowManyInput, 1);
    }
}

static void Task_ReturnToBagAfterSellError(u8 taskId)
{
    gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

static void CloseSellErrorMessage(u8 taskId)
{
    ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
    Menu_EraseWindowRect(0, 14, 29, 19);
    gTasks[taskId].func = Task_ReturnToBagAfterSellError;
}

static void InitSellHowManyInput(u8 taskId)
{
    gTasks[taskId].func = Task_ChooseHowManyToSell;
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 1, 11, 12, 2);
    Menu_DrawStdWindowFrame(0, 10, 13, 13);
    gTasks[taskId].tItemCount = 1;
    gTasks[taskId].tQuantityWindowX = 1;
    gTasks[taskId].tQuantityWindowY = 11;
    // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
    if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
        PrintItemQuantityAt(1, STR_CONV_MODE_RIGHT_ALIGN, 1, 11, BERRY_CAPACITY_DIGITS);
    else
        PrintItemQuantityAt(1, STR_CONV_MODE_RIGHT_ALIGN, 1, 11, BAG_ITEM_CAPACITY_DIGITS);
    PrintBagSalePrice(gSpecialVar_ItemId, 1);
    DisplayCurrentMoneyWindow();
}

static void WaitAfterItemSell(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBagSellWindows(taskId);
    }
}

static void Task_RedrawBagListAfterSell(u8 taskId)
{
    PrintBagItemRowsAboveMessage(taskId);
    gTasks[taskId].func = WaitAfterItemSell;
}

static void SellItem(u8 taskId)
{
    PlaySE(SE_SHOP);
    AddBagSaleMoney(gSpecialVar_ItemId, gTasks[taskId].tItemCount);
    gTasks[taskId].func = Task_RedrawBagListAfterSell;
}

static void ConfirmSell(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 12);
    ClearBagTilemapRect(gBGTilemapBuffers[1], 7, 6, 6, 6);
    CopyItemName(gSpecialVar_ItemId, gStringVar2);
    StringExpandPlaceholders(gStringVar4, gText_TurnedOverVar1ForVar2);
    DisplayOrDeferBagItemMessage(taskId, gStringVar4, SellItem, 1);
    RemoveCurrentBagItemQuantity(taskId);
}

static void CancelSell(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 12);
    ClearBagTilemapRect(gBGTilemapBuffers[1], 7, 6, 6, 6);
    CloseBagSellWindows(taskId);
}

static void AskSellItems(u8 taskId)
{
    DrawBagConfirmYesNoWindow();
    DoYesNoFuncWithChoice(taskId, &sYesNoSellItemFunctions);
}

static void Task_ChooseHowManyToSell(u8 taskId)
{
    if (UpdateBagItemQuantityInput(taskId) == TRUE)
    {
        Menu_EraseWindowRect(6, 11, 12, 11);
        PrintBagSalePrice(gSpecialVar_ItemId, gTasks[taskId].tItemCount);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(0, 10, 13, 13);
        ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 10, 13, 3);
        ConvertIntToDecimalStringN(gStringVar1, GetItemPrice(gSpecialVar_ItemId) / 2 * gTasks[taskId].tItemCount, STR_CONV_MODE_LEFT_ALIGN, 6);
        StringExpandPlaceholders(gStringVar4, gText_ICanPayVar1);
        DisplayOrDeferBagItemMessage(taskId, gStringVar4, AskSellItems, 1);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBagSellWindows(taskId);
    }
}

static void Task_ReturnToBagAfterSell(u8 taskId)
{
    gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

static void CloseBagSellWindows(u8 taskId)
{
    ClearBagTilemapRect(gBGTilemapBuffers[1], 0, 0, 31, 31);
    HideMoneyBox(0, 0);
    Menu_EraseWindowRect(0, 4, 13, 13);
    Menu_EraseWindowRect(0, 14, 29, 19);
    gTasks[taskId].func = Task_ReturnToBagAfterSell;
}

static void PrintBagSalePrice(u16 itemId, u16 quantity)
{
    PrintMoneyAmount(GetItemPrice(itemId) / 2 * quantity, 6, 6, 11);
    ConvertIntToDecimalStringN(gStringVar1, GetItemPrice(itemId) / 2 * quantity, STR_CONV_MODE_LEFT_ALIGN, 6);
}

static void DisplayCurrentMoneyWindow(void)
{
    DrawMoneyBox(gSaveBlock1.money, 0, 0);
    FillBagTilemapRectWithOne(gBGTilemapBuffers[1], 1, 1, 12, 2);
}

static void AddBagSaleMoney(u16 itemId, u8 quantity)
{
    AddMoney(&gSaveBlock1.money, GetItemPrice(itemId) / 2 * quantity);
    ChangeAmountInMoneyBox(gSaveBlock1.money, 0, 0);
}

static void CB2_InitBerrySelectionBagMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
        sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
}

// Choosing berry to plant
void CB2_ChooseBerry(void)
{
    sCurrentBagPocket = BERRIES_POCKET;
    sReturnLocation = ITEMMENULOCATION_BERRY_TREE;
    SetMainCallback2(CB2_InitBerrySelectionBagMenu);
}

static void OnBagClose_BerryTree(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToFieldContinueScript >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToFieldContinueScript;
    BeginBagMenuCloseWithSound(taskId);
}

static void OnItemSelect_BerryTree(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToFieldContinueScript >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToFieldContinueScript;
    Task_FadeAndCloseBagMenu(taskId);
}

static void CB2_InitBerryBlenderBagMenu(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
            SetBerryBlenderBagContextActions();
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

// Choosing berry for Berry Blender
void ChooseBerryForMachine(void)
{
    sCurrentBagPocket = BERRIES_POCKET;
    sReturnLocation = ITEMMENULOCATION_BERRY_BLENDER;
    SetMainCallback2(CB2_InitBerryBlenderBagMenu);
}

static void SetBerryBlenderBagContextActions(void)
{
    sContextMenuItemsPtr = sContextMenuItems_BerryBlender;
    sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_BerryBlender);
}

static void OnBagClose_BerryBlender(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)StartBlender >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)StartBlender;
    BeginBagMenuCloseWithSound(taskId);
}

static void HandlePopupMenuAction_Confirm(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)StartBlender >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)StartBlender;
    Task_FadeAndCloseBagMenu(taskId);
}

static void CB2_InitItemDepositBagMenu(void)
{
    if (TrySetupBagMenu() == TRUE)
        sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
}

void CB2_GoToItemDepositMenu(void)
{
    sReturnLocation = ITEMMENULOCATION_ITEMPC;
    SetMainCallback2(CB2_InitItemDepositBagMenu);
}

static void OnBagClose_PC(u8 taskId)
{
    gFieldCallback = ItemStorage_ReshowAfterBagMenu;
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_ReturnToField >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_ReturnToField;
    BeginBagMenuCloseWithSound(taskId);
}

static void FinishBagItemDeposit(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    CloseBagContextMenu(gBGTilemapBuffers[1]);
    CopyItemName(gSpecialVar_ItemId, gStringVar1);
    ConvertIntToDecimalStringN(gStringVar2, tItemCount, STR_CONV_MODE_LEFT_ALIGN, MAX_ITEM_DIGITS);
    Menu_EraseWindowRect(7, 6, 11, 13);
    StartBagDescriptionPrinter(7);
    RemoveCurrentBagItemQuantity(taskId);
    gTasks[taskId].func = Task_WaitForBagItemRemovalMessage;
}

static void WaitDepositErrorMessage(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
        PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
        PlaySE(SE_SELECT);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void TryDepositItem(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (GetItemImportance(gSpecialVar_ItemId) == 2)
    {
        // Only items with importance 2 are blocked here.
        gTasks[taskId].func = WaitDepositErrorMessage;
        StartBagDescriptionPrinter(9);
    }
    else
    {
        if (AddPCItem(gSpecialVar_ItemId, tItemCount) == TRUE)
        {
            // Successfully deposited
            FinishBagItemDeposit(taskId);
        }
        else
        {
            // No room to deposit
            gTasks[taskId].func = WaitDepositErrorMessage;
            StartBagDescriptionPrinter(8);
        }
    }
}

static void Task_ChooseHowManyToDeposit(u8 taskId)
{
    if (UpdateBagItemQuantityInput(taskId) == TRUE)
        return;
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        TryDepositItem(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
        PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
        PlaySE(SE_SELECT);
        ReturnToBagAfterQuantityAction(taskId);
    }
}

static void Task_ItemContext_Deposit(u8 taskId)
{
    gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
    PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    DestroyBagListCursor();
    PlaySE(SE_SELECT);
    ClearBagItemDescription();
    if (sCurrentBagPocket != KEYITEMS_POCKET)
    {
        gTasks[taskId].func = Task_ChooseHowManyToDeposit;
        StartBagDescriptionPrinter(6);
        // if (sCurrentBagPocket == BERRIES_POCKET)  Can't get it to match this way
        if (sCurrentBagPocket + 1 == BERRIES_POCKET + 1)
            DrawBagQuantityWindow(taskId, 6, 9, 7, 3, BERRY_CAPACITY_DIGITS);
        else
            DrawBagQuantityWindow(taskId, 7, 9, 6, 3, BAG_ITEM_CAPACITY_DIGITS);
    }
    else
    {
        gTasks[taskId].tItemCount = 1;
        TryDepositItem(taskId);
    }
}

bool32 UseRegisteredKeyItemOnField(void)
{
    HideMapNamePopUpWindow();
    if (gSaveBlock1.registeredItem != ITEM_NONE)
    {
        if (CheckBagHasItem(gSaveBlock1.registeredItem, 1) == TRUE)
        {
            u8 taskId;

            LockPlayerFieldControls();
            FreezeObjectEvents();
            PlayerFreeze();
            StopPlayerAvatar();
            gSpecialVar_ItemId = gSaveBlock1.registeredItem;
            taskId = CreateTask(GetItemFieldFunc(gSaveBlock1.registeredItem), 8);
            gTasks[taskId].tUsingRegisteredKeyItem = TRUE;
            return TRUE;
        }
        gSaveBlock1.registeredItem = ITEM_NONE;
    }
    ScriptContext_SetupScript(EventScript_SelectWithoutRegisteredItem);
    return TRUE;
}

static void CB2_InitBagMenuFromBattle(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            sBagMenuTaskId = CreateTask(Task_BagMenu_HandleInput, 0);
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void CB2_BagMenuFromBattle(void)
{
    sPopupMenuSelection = 0;
    sReturnLocation = ITEMMENULOCATION_BATTLE;
    SetMainCallback2(CB2_InitBagMenuFromBattle);
}

static void DrawBattleBagContextMenu(u16 *tilemap)
{
    u8 rowOffset = (sContextMenuNumItems - 1) * 2;

    Menu_DrawStdWindowFrame(7, 9 - rowOffset, 13, 12);
    FillBagTilemapRectWithOne(tilemap, 8, 10 - rowOffset, 5, rowOffset + 2);
    if (sContextMenuNumItems == 1)
    {
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[0]].text, 8, 10);
    }
    else
    {
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[0]].text, 8, 8);
        Menu_PrintText(sItemMenuActions[sContextMenuItemsPtr[1]].text, 8, 10);
    }
    InitMenu(0, 8, 10 - rowOffset, sContextMenuNumItems, 0, 5);
    StartBagDescriptionPrinter(2);
}

static void Task_HandleBattleBagContextMenu(u8 taskId)
{
    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        if (sPopupMenuSelection == 1)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (sPopupMenuSelection + 1 < sContextMenuNumItems)
        {
            PlaySE(SE_SELECT);
            sPopupMenuSelection = Menu_MoveCursor(1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
        PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[sContextMenuItemsPtr[sPopupMenuSelection]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].tBagHighlightedSlotPlusOne = 0;
        PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
        CloseBagContextMenu(gBGTilemapBuffers[1]);
        sItemMenuActions[ACTION_BATTLE_CANCEL].func.void_u8(taskId);
    }
}

static const u8 sContextMenuItems_BattleUse[] = {ACTION_BATTLE_USE, ACTION_BATTLE_CANCEL};
static const u8 sContextMenuItems_Cancel[] = {ACTION_BATTLE_CANCEL, 0};

static void SetBattleBagContextActions(void)
{
    if (GetItemBattleUsage(gSpecialVar_ItemId) != ITEM_B_USE_NONE)
    {
        sContextMenuItemsPtr = sContextMenuItems_BattleUse;
        sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_BattleUse);
    }
    else
    {
        sContextMenuItemsPtr = sContextMenuItems_Cancel;
        sContextMenuNumItems = 1;
    }
}

static void OnItemSelect_Battle(u8 taskId)
{
    sPopupMenuSelection = 0;
    SetBattleBagContextActions();
    gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
    PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
    DestroyBagListCursor();
    DrawBattleBagContextMenu(gBGTilemapBuffers[1]);
    gTasks[taskId].func = Task_HandleBattleBagContextMenu;
}

void CloseBagMenuForBattle(u8 taskId)
{
    gTasks[taskId].tBagExitCallbackHi = (u32)CB2_SetUpReshowBattleScreenAfterMenu2 >> 16;
    gTasks[taskId].tBagExitCallbackLo = (u32)CB2_SetUpReshowBattleScreenAfterMenu2;
    gTasks[taskId].func = Task_CloseBagMenu;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
}

static void OnBagClose_Battle(u8 taskId)
{
    PlaySE(SE_SELECT);
    CloseBagMenuForBattle(taskId);
}

static void ItemMenu_UseInBattle(u8 taskId)
{
    if (GetItemBattleFunc(gSpecialVar_ItemId) != NULL)
    {
        PlaySE(SE_SELECT);
        GetItemBattleFunc(gSpecialVar_ItemId)(taskId);
    }
}

static void ItemMenu_CancelBattle(u8 taskId)
{
    PlaySE(SE_SELECT);
    StartBagDescriptionPrinter(0);
    RefreshBagItemList(taskId);
    ItemListMenu_InitMenu();
    ReturnToItemList(taskId);
}

#define tTimer data[15]

static void CB2_InitWallyTutorialBagMenu(void)
{
    while (1)
    {
        if (SetupBagMenu() == TRUE)
        {
            sBagMenuTaskId = CreateTask(Task_WallyTutorialBagMenu, 0);
            gTasks[sBagMenuTaskId].tTimer = 0;
            break;
        }
        if (MenuHelpers_IsLinkActive() == TRUE)
            break;
    }
}

void DoWallyTutorialBagMenu(void)
{
    u8 i;

    sPopupMenuSelection = 0;
    sCurrentBagPocket = ITEMS_POCKET;
    for (i = 0; i < POCKETS_COUNT; i++)
    {
        gBagPocketScrollStates[i].cursorPosition = 0;
        gBagPocketScrollStates[i].scrollPosition = 0;
    }

    // Save player's items
    memcpy(ewramSavedItemsPocket, gSaveBlock1.bagPocket_Items, sizeof(gSaveBlock1.bagPocket_Items));
    memcpy(ewramSavedPokeballsPocket, gSaveBlock1.bagPocket_PokeBalls, sizeof(gSaveBlock1.bagPocket_PokeBalls));

    // Add Wally's items to the bag
    ClearItemSlots(gSaveBlock1.bagPocket_Items, ARRAY_COUNT(gSaveBlock1.bagPocket_Items));
    ClearItemSlots(gSaveBlock1.bagPocket_PokeBalls, ARRAY_COUNT(gSaveBlock1.bagPocket_PokeBalls));
    AddBagItem(ITEM_POTION, 1);
    AddBagItem(ITEM_POKE_BALL, 1);

    sReturnLocation = ITEMMENULOCATION_WALLY;
    SetMainCallback2(CB2_InitWallyTutorialBagMenu);
}

#define WALLY_BAG_DELAY 102 // The number of frames between each action Wally takes in the bag

static void Task_WallyTutorialBagMenu(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tTimer)
    {
    case WALLY_BAG_DELAY * 1:
        PlaySE(SE_SELECT);
        StartBagPocketSwitch(1, 2);
        break;
    case WALLY_BAG_DELAY * 2:
        PlaySE(SE_SELECT);
        StopScrollIndicatorArrow(SCROLL_ARROW_LEFT);
        StopScrollIndicatorArrow(SCROLL_ARROW_RIGHT);
        gSpecialVar_ItemId = ITEM_POKE_BALL;
        sContextMenuItemsPtr = sContextMenuItems_BattleUse;
        sContextMenuNumItems = ARRAY_COUNT(sContextMenuItems_BattleUse);
        gTasks[taskId].tBagHighlightedSlotPlusOne = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition + 1;
        PrintBagItemRows(taskId, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition);
        DestroyBagListCursor();
        DrawBattleBagContextMenu(gBGTilemapBuffers[1]);
        break;
    case WALLY_BAG_DELAY * 3:
        PlaySE(SE_SELECT);
        CloseBagContextMenu(gBGTilemapBuffers[1]);

        // Restore player's items
        memcpy(gSaveBlock1.bagPocket_Items, ewramSavedItemsPocket, sizeof(gSaveBlock1.bagPocket_Items));
        memcpy(gSaveBlock1.bagPocket_PokeBalls, ewramSavedPokeballsPocket, sizeof(gSaveBlock1.bagPocket_PokeBalls));

        tBagExitCallbackHi = (u32)CB2_SetUpReshowBattleScreenAfterMenu2 >> 16;
        tBagExitCallbackLo = (u32)CB2_SetUpReshowBattleScreenAfterMenu2;
        gTasks[taskId].func = Task_CloseBagMenu;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        return;
    }
    tTimer++;
}

#undef tTimer

#undef tBagExitCallbackHi
#undef tBagExitCallbackLo
#undef tBagHighlightedSlotPlusOne
#undef tQuantityWindowX
#undef tQuantityWindowY
static void ItemListMenu_InitMenu(void)
{
    InitMenu(0, 14, 2, gBagPocketScrollStates[sCurrentBagPocket].cursorMax + 1, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition, 0);
    CreateBlendedOutlineCursor(16, 0xFFFF, 12, 0x2D9F, 15);
    SetBagListCursorPosition();
}

static void SetBagListCursorPosition(void)
{
    SetBlendedOutlineCursorPosition(0x70, gBagPocketScrollStates[sCurrentBagPocket].cursorPosition * 16 + 16);
}

static void HideBagListCursor(void)
{
    HideBlendedOutlineCursor();
}

static void DestroyBagListCursor(void)
{
    Menu_DestroyCursor();
    DestroyBlendedOutlineCursor();
}

static void UpdateBagMenuPrinters(void)
{
    UpdateBagItemListPrinter();
    UpdateBagContextMenuPrinter();
    UpdateBagDescriptionPrinter();
#if DEBUG
    if (gLinkOpen == TRUE)
        PrintDebugHex(gLink.recvQueue.count, 1, 1, 2, 0);
#endif
}

static void UpdateBagDescriptionPrinter(void)
{
    struct BagDescriptionPrinter *printer = &sBagDescriptionPrinter;
    int slot;

    switch (printer->state)
    {
    case 3:
        printer->state = 2;
        break;
    case 2:
        switch (printer->messageId)
        {
        case 0:
            slot = gBagPocketScrollStates[sCurrentBagPocket].scrollPosition + gBagPocketScrollStates[sCurrentBagPocket].cursorPosition;
            ItemListMenu_ChangeDescription(gCurrentBagPocketItemSlots[slot].itemId, printer->textLine);
            break;
        case 1:
            PrintBagDescriptionLine(gText_SwitchWhichItem, printer->textLine);
            break;
        case 2:
            PrintBagDescriptionLine(gText_WhatWouldYouLikeToDo, printer->textLine);
            break;
        case 3:
            PrintBagDescriptionLine(gText_TossHowMany, printer->textLine);
            break;
        case 4:
            PrintBagDescriptionLine(gText_ThrewAwayVar2Var1s, printer->textLine);
            break;
        case 5:
            PrintBagDescriptionLine(gText_ConfirmTossItems, printer->textLine);
            break;
        case 6:
            PrintBagDescriptionLine(gText_DepositHowMany, printer->textLine);
            break;
        case 7:
            PrintBagDescriptionLine(gText_DepositedVar2Var1s, printer->textLine);
            break;
        case 8:
            PrintBagDescriptionLine(gText_NoRoomForItems, printer->textLine);
            break;
        case 9:
            PrintBagDescriptionLine(gText_CantStoreSomeoneElsesItem, printer->textLine);
            break;
        }
        printer->textLine++;
        if (printer->textLine == 3)
        {
            printer->state = 0;
            DisplayBagItemMessageAfterDescription();
        }
        break;
    }
}

static void ResetBagDescriptionPrinter(void)
{
    sBagDescriptionPrinter.state = 0;
}

static void StartBagDescriptionPrinter(u8 messageId)
{
    sBagDescriptionPrinter.textLine = 0;
    sBagDescriptionPrinter.messageId = messageId;
    switch (GetBagDescriptionPrintSchedule())
    {
    case 0:
        sBagDescriptionPrinter.state = 2;
        while (sBagDescriptionPrinter.state != 0)
            UpdateBagDescriptionPrinter();
        break;
    case 1:
        sBagDescriptionPrinter.state = 3;
        break;
    case 2:
        sBagDescriptionPrinter.state = 1;
        break;
    }
}

static void StopBagDescriptionPrinter(void)
{
    if (sBagDescriptionPrinter.state == 2 || sBagDescriptionPrinter.state == 3)
        DisplayBagItemMessageAfterDescription();
    sBagDescriptionPrinter.state = 0;
}

static void ClearBagItemDescription(void)
{
    Menu_EraseWindowRect(0, 13, 13, 20);
    StopBagDescriptionPrinter();
}

static void PauseBagDescriptionPrinter(void)
{
    if (sBagDescriptionPrinter.state == 2 || sBagDescriptionPrinter.state == 3)
        sBagDescriptionPrinter.state = 1;
}

static void ResumeBagDescriptionPrinter(void)
{
    switch (sBagDescriptionPrinter.state)
    {
    case 1:
        sBagDescriptionPrinter.state = 3;
        break;
    case 0:
        DisplayBagItemMessageAfterDescription();
        break;
    }
}

static void UpdateBagItemListPrinter(void)
{
    if (sBagItemListPrinter.isActive == 1 && ConsumeBagItemListRedrawPause() == 0)
    {
        int lastRow;

        PrintBagItemRowsAndScrollArrows(sBagMenuTaskId, sBagItemListPrinter.nextRow, sBagItemListPrinter.nextRow, 1);
        sBagItemListPrinter.nextRow++;
        if (sBagItemListPrinter.stopAfterSixRows != 0)
            lastRow = 5;
        else
            lastRow = MAX_ITEMS_SHOWN - 1;
        if (lastRow < sBagItemListPrinter.nextRow)
        {
            sBagItemListPrinter.isActive = 0;
            ResumeBagContextMenuAfterItemList();
        }
    }
}

static void ResetBagItemListPrinter(void)
{
    sBagItemListPrinter.isActive = 0;
}

static void StartBagItemListPrinter(void)
{
    struct BagItemListPrinter *printer = &sBagItemListPrinter;

    switch (PrepareBagItemListRedraw())
    {
    case FALSE:
        PrintBagItemRows(sBagMenuTaskId, 0, MAX_ITEMS_SHOWN - 1);
        break;
    case TRUE:
        printer->isActive = 1;
        printer->nextRow = 0;
        printer->stopAfterSixRows = 0;
        break;
    }
}

static void StopBagItemListPrinter(void)
{
    if (sBagItemListPrinter.isActive == 1)
        ResumeBagContextMenuAfterItemList();
    sBagItemListPrinter.isActive = 0;
}

static void LimitBagItemListPrinterToSixRows(void)
{
    sBagItemListPrinter.stopAfterSixRows = 1;
}

static void ClearBagItemList(void)
{
    Menu_EraseWindowRect(14, 2, 29, 18);
    StopBagItemListPrinter();
}

static bool32 IsBagItemListPrinterIdle(void)
{
    struct BagItemListPrinter *printer = &sBagItemListPrinter;

    return (printer->isActive == 0);
}

static bool32 HasBagItemListPrinterDrawnSixRows(void)
{
    struct BagItemListPrinter *printer = &sBagItemListPrinter;

    return (printer->nextRow > 5);
}

static void DisplayDeferredBagItemMessage(void)
{
    if (sDeferredBagItemMessage.isPending == 1)
    {
        DisplayItemMessageOnField(
          sDeferredBagItemMessage.taskId,
          sDeferredBagItemMessage.text,
          sDeferredBagItemMessage.callback,
          sDeferredBagItemMessage.fillTile);
        sDeferredBagItemMessage.isPending = 0;
    }
}

static void ResetDeferredBagItemMessage(void)
{
    sDeferredBagItemMessage.isPending = 0;
}

static void DisplayOrDeferBagItemMessage(int taskId, const u8 *string, TaskFunc callback, int fillTile)
{
    struct DeferredBagItemMessage *message = &sDeferredBagItemMessage;

    switch (PrepareBagItemMessage())
    {
    case 0:
        DisplayItemMessageOnField(taskId, string, callback, fillTile);
        break;
    case 2:
        message->isPending = 1;
        message->taskId = taskId;
        message->text = string;
        message->callback = callback;
        message->fillTile = fillTile;
        break;
    }
}

static void UpdateBagContextMenuPrinter(void)
{
    struct BagContextMenuPrinter *printer = &sBagContextMenuPrinter;

    if (printer->state == 2)
    {
        if (printer->nextOption != 0)
        {
            if (printer->layout != 1)
            {
                const u8 *text = sItemMenuActions[sContextMenuItemsPtr[printer->nextOption - 1]].text;
                int optionIndex = printer->nextOption - 1;

                Menu_PrintText(text, 7, optionIndex * 2 + 1 + printer->topRow);
            }
            else
            {
                const u8 *text;
                int optionIndex;

                if (printer->nextOption == 1)
                    text = GetFirstFieldBagContextActionText(gSpecialVar_ItemId);
                else
                    text = sItemMenuActions[sContextMenuItemsPtr[printer->nextOption - 1]].text;
                optionIndex = printer->nextOption - 1;
                Menu_PrintText(text, (optionIndex >> 1) * 6 + 1, (optionIndex & 1) * 2 + 8);
            }
            if (printer->nextOption == sContextMenuNumItems)
            {
                printer->state = 0;
                ResumeBagDescriptionAfterContextMenu();
            }
        }
        printer->nextOption++;
    }
}

static void ResetBagContextMenuPrinter(void)
{
    sBagContextMenuPrinter.state = 0;
}

static void StartBagContextMenuPrinter(int layout, int topRow)
{
    struct BagContextMenuPrinter *printer = &sBagContextMenuPrinter;

    switch (PrepareBagContextMenuPrinter())
    {
    case 1:
        printer->state = 2;
        printer->nextOption = 0;
        printer->layout = layout;
        printer->topRow = topRow;
        break;
    case 2:
        printer->state = 1;
        printer->nextOption = 0;
        printer->layout = layout;
        printer->topRow = topRow;
        break;
    }
}

static void PauseBagContextMenuPrinter(void)
{
    if (sBagContextMenuPrinter.state == 2)
        sBagContextMenuPrinter.state = 1;
}

static void ResumeBagContextMenuPrinter(void)
{
    switch (sBagContextMenuPrinter.state)
    {
    case 1:
        sBagContextMenuPrinter.state = 2;
        break;
    case 0:
        ResumeBagDescriptionAfterContextMenu();
        break;
    }
}

static bool32 IsBagContextMenuPrinterIdle(void)
{
    struct BagContextMenuPrinter *printer = &sBagContextMenuPrinter;

    return (printer->state == 0);
}

static void ResetBagItemListRedrawPause(void)
{
    sBagItemListRedrawState.isPending = 0;
}

static bool32 PrepareBagItemListRedraw(void)
{
    bool32 retVal;

    if (gLinkOpen == TRUE)
    {
        PauseBagContextMenuPrinter();
        PauseBagDescriptionPrinter();
        retVal = TRUE;
    }
    else
    {
        retVal = FALSE;
    }
    return retVal;
}

static void ResumeBagContextMenuAfterItemList(void)
{
    ResumeBagContextMenuPrinter();
}

static int GetBagDescriptionPrintSchedule(void)
{
    int retVal;

    if (gLinkOpen == TRUE)
    {
        if (IsBagItemListPrinterIdle() != FALSE)
            retVal = 1;
        else
            retVal = 2;
    }
    else
    {
        retVal = 0;
    }
    return retVal;
}

static void DisplayBagItemMessageAfterDescription(void)
{
    DisplayDeferredBagItemMessage();
}

static int PrepareBagItemMessage(void)
{
    if (gLinkOpen == TRUE && IsBagItemListPrinterIdle() == FALSE)
    {
        if (HasBagItemListPrinterDrawnSixRows() != FALSE)
        {
            StopBagItemListPrinter();
            return 0;
        }
    }
    else
    {
        return 0;
    }
    LimitBagItemListPrinterToSixRows();
    return 2;
}

static int PrepareBagContextMenuPrinter(void)
{
    if (IsBagItemListPrinterIdle() == FALSE)
        return 2;
    PauseBagDescriptionPrinter();
    return 1;
}

static void ResumeBagDescriptionAfterContextMenu(void)
{
    ResumeBagDescriptionPrinter();
}

static void RequestBagItemListRedrawPause(void)
{
    sBagItemListRedrawState.isPending = 1;
}

static int ConsumeBagItemListRedrawPause(void)
{
    int pause = sBagItemListRedrawState.isPending;

    sBagItemListRedrawState.isPending = 0;
    return pause;
}

static const u16 sRotatingBall_Pal[] = INCGFX_U16("graphics/bag/rotating_ball.pal", ".gbapal");
static const u8 sRotatingBall_Gfx[] = INCGFX_U8("graphics/bag/rotating_ball.png", ".4bpp");

const u8 gDebugEnigmaBerry_Gfx[] = INCGFX_U8("graphics/unused/cherry.png", ".4bpp");
const u16 gDebugEnigmaBerry_Pal[] = INCGFX_U16("graphics/unused/cherry.png", ".gbapal");

//------------------------------------------------------------------------------
// Bag Sprite
//------------------------------------------------------------------------------

static const struct OamData sBagOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 7,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_Bag_Closed[] =
{
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_Items[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_KeyItems[] =
{
    ANIMCMD_FRAME(128, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_Pokeballs[] =
{
    ANIMCMD_FRAME(192, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_TMsHMs[] =
{
    ANIMCMD_FRAME(256, 4),
    ANIMCMD_END,
};

static const union AnimCmd sSpriteAnim_Bag_Berries[] =
{
    ANIMCMD_FRAME(320, 4),
    ANIMCMD_END,
};

static const union AnimCmd *const sBagSpriteAnimTable[] =
{
    [POCKET_NONE]       = sSpriteAnim_Bag_Closed,
    [POCKET_ITEMS]      = sSpriteAnim_Bag_Items,
    [POCKET_POKE_BALLS] = sSpriteAnim_Bag_Pokeballs,
    [POCKET_TM_HM]      = sSpriteAnim_Bag_TMsHMs,
    [POCKET_BERRIES]    = sSpriteAnim_Bag_Berries,
    [POCKET_KEY_ITEMS]  = sSpriteAnim_Bag_KeyItems,
};

static const union AffineAnimCmd sSpriteAffineAnim_BagShake[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -2, 2),
    AFFINEANIMCMD_FRAME(0, 0, 2, 4),
    AFFINEANIMCMD_FRAME(0, 0, -2, 4),
    AFFINEANIMCMD_FRAME(0, 0, 2, 2),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sBagAffineAnimCmds[] =
{
    sSpriteAffineAnim_BagShake,
};

const struct CompressedSpriteSheet gBagMaleSpriteSheet = {gBagMaleTiles, (POCKETS_COUNT + 1) * 64 * TILE_SIZE_4BPP, TAG_BAG_GFX};
const struct CompressedSpriteSheet gBagFemaleSpriteSheet = {gBagFemaleTiles, (POCKETS_COUNT + 1) * 64 * TILE_SIZE_4BPP, TAG_BAG_GFX};
const struct CompressedSpritePalette gBagPaletteTable = {gBagPalette, TAG_BAG_GFX};

#define sBagSettlePixels     data[0]
#define sBagSettleStepParity data[1]
#define sBagShakeTimer       data[2]
#define sBagSettleState      data[3]
#define sBagShakeState       data[4]

static void SpriteCB_InitBagVisual(struct Sprite *sprite)
{
    sprite->animNum = POCKET_NONE;
    sprite->sBagSettlePixels = 0;
    sprite->sBagSettleStepParity = 0;
    sprite->sBagShakeTimer = 0;
    sprite->sBagSettleState = 0;
    sprite->sBagShakeState = 0;
    sprite->callback = SpriteCB_BagVisual;
}

static void SpriteCB_BagVisual(struct Sprite *sprite)
{
    if (sBagVisualAnimRequest != -1)
        UpdateBagVisualPocketSwitch(sprite);
    if (sBagShakeRequested != 0)
        UpdateBagSpriteShake(sprite);
}

static void UpdateBagVisualPocketSwitch(struct Sprite *sprite)
{
    switch (sprite->sBagSettleState)
    {
    case 0:
        if (sBagVisualAnimRequest != 6)
        {
            sprite->animBeginning = TRUE;
            sprite->animNum = sBagVisualAnimRequest;
            sBagVisualAnimRequest = -1;
        }
        else
        {
            sprite->animBeginning = TRUE;
            sprite->animNum = POCKET_NONE;
            sprite->y -= 4;
            sprite->sBagSettlePixels = 4;
            sprite->sBagSettleState = 1;
            ResetBagSpriteShake(sprite);
        }
        break;
    case 1:
        if (sprite->sBagSettlePixels != 0)
        {
            if (sprite->sBagSettleStepParity != 0)
            {
                sprite->y++;
                sprite->sBagSettlePixels--;
            }
            sprite->sBagSettleStepParity = (sprite->sBagSettleStepParity + 1) & 1;
        }
        else
        {
            sBagVisualAnimRequest = -1;
            sprite->sBagSettleStepParity = 0;
            sprite->sBagSettleState = 0;
        }
        break;
    }
}

static void UpdateBagSpriteShake(struct Sprite *sprite)
{
    switch (sprite->sBagShakeState)
    {
    case 0:
        sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        sprite->affineAnims = sBagAffineAnimCmds;
        InitSpriteAffineAnim(sprite);
        sprite->sBagShakeState = 1;
        break;
    case 1:
        sprite->sBagShakeTimer++;
        if (sprite->sBagShakeTimer == 12)
            ResetBagSpriteShake(sprite);
        break;
    }
}

static void ResetBagSpriteShake(struct Sprite *sprite)
{
    sBagShakeRequested = 0;
    sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
    sprite->sBagShakeTimer = 0;
    sprite->sBagShakeState = 0;
    FreeOamMatrix(sprite->oam.matrixNum);
}

#undef sBagSettlePixels
#undef sBagSettleStepParity
#undef sBagShakeTimer
#undef sBagSettleState
#undef sBagShakeState
static const struct SpriteTemplate sBagSpriteTemplate =
{
    .tileTag = TAG_BAG_GFX,
    .paletteTag = TAG_BAG_GFX,
    .oam = &sBagOamData,
    .anims = sBagSpriteAnimTable,
    .images = NULL,
    .affineAnims = sBagAffineAnimCmds,
    .callback = SpriteCB_InitBagVisual,
};

static void CreateBagSprite(void)
{
    CreateSprite(&sBagSpriteTemplate, 58, 40, 0);
}

//------------------------------------------------------------------------------
// Pokeball Sprite
//------------------------------------------------------------------------------

static const struct OamData sRotatingBallOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 4,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 8,
    .affineParam = 0,
};

static const union AffineAnimCmd sSpriteAffineAnim_RotatingBallRotation1[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 8, 32),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd sSpriteAffineAnim_RotatingBallRotation2[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -8, 32),
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd *const sRotatingBallAffineAnimTable[] =
{
    sSpriteAffineAnim_RotatingBallRotation1,
    sSpriteAffineAnim_RotatingBallRotation2,
};

static const struct SpriteFrameImage sRotatingBallSpriteImageTable[] =
{
    {sRotatingBall_Gfx, sizeof(sRotatingBall_Gfx)},
};

static const struct SpritePalette sRotatingBallPaletteTable = {sRotatingBall_Pal, TAG_ROTATING_BALL_GFX};

#define sRotationTimer       data[0]
#define sRotationState       data[3]
#define sBaseCenterToCornerX data[5]
#define sBaseCenterToCornerY data[6]
#define sRotationDirection   data[7]

static void SpriteCB_SwitchPocketRotatingBallInit(struct Sprite *sprite)
{
    sprite->sRotationState = 0;
    sprite->sRotationTimer = 0;
    SpriteCB_SwitchPocketRotatingBallContinue(sprite);
    sprite->callback = SpriteCB_SwitchPocketRotatingBallContinue;
}

static void UpdateSwitchPocketRotatingBallCoords(struct Sprite *sprite)
{
    sprite->centerToCornerVecX = sprite->sBaseCenterToCornerX - ((sprite->sRotationTimer + 1) & 1);
    sprite->centerToCornerVecY = sprite->sBaseCenterToCornerY - ((sprite->sRotationTimer + 1) & 1);
}

static void SpriteCB_SwitchPocketRotatingBallContinue(struct Sprite *sprite)
{
    if (sprite->sRotationDirection != 0)
    {
        switch (sprite->sRotationState)
        {
        case 0:
            sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
            if (sprite->sRotationDirection == 1)
                sprite->affineAnims = sRotatingBallAffineAnimTable;
            else
                sprite->affineAnims = sRotatingBallAffineAnimTable + 1;
            InitSpriteAffineAnim(sprite);
            sprite->sRotationState = 1;
            sprite->sBaseCenterToCornerX = sprite->centerToCornerVecX;
            sprite->sBaseCenterToCornerY = sprite->centerToCornerVecY;
            UpdateSwitchPocketRotatingBallCoords(sprite);
            break;
        case 1:
            sprite->sRotationTimer++;
            UpdateSwitchPocketRotatingBallCoords(sprite);
            if (sprite->sRotationTimer == 32)
            {
                sprite->sRotationTimer = 0;
                sprite->sRotationState = 0;
                sprite->centerToCornerVecX = sprite->sBaseCenterToCornerX;
                sprite->centerToCornerVecY = sprite->sBaseCenterToCornerY;
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
                sprite->callback = SpriteCallbackDummy;
            }
            break;
        }
    }
}

static const struct SpriteTemplate sRotatingBallSpriteTemplate =
{
    .tileTag = TAG_NONE,
    .paletteTag = TAG_ROTATING_BALL_GFX,
    .oam = &sRotatingBallOamData,
    .anims = sBagSpriteAnimTable,
    .images = sRotatingBallSpriteImageTable,
    .affineAnims = sRotatingBallAffineAnimTable,
    .callback = SpriteCB_SwitchPocketRotatingBallInit,
};

static void CreateBagPokeballSprite(u8 rotation)
{
    LoadSpritePalette(&sRotatingBallPaletteTable);
    sPokeballSpriteId = CreateSprite(&sRotatingBallSpriteTemplate, 16, 88, 0);
    gSprites[sPokeballSpriteId].sRotationDirection = rotation;
}

#undef sRotationTimer
#undef sRotationState
#undef sBaseCenterToCornerX
#undef sBaseCenterToCornerY
#undef sRotationDirection
static void RemoveSwitchPocketRotatingBallSprite(void)
{
    FreeSpritePaletteByTag(TAG_ROTATING_BALL_GFX);
    FreeOamMatrix(gSprites[sPokeballSpriteId].oam.matrixNum);
    DestroySprite(&gSprites[sPokeballSpriteId]);
}
