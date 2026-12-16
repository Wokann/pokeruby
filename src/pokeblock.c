#include "global.h"
#include "list_menu.h"
#include "constants/rgb.h"
#include "battle_controllers.h"
#include "overworld.h"
#include "sprite.h"
#include "script.h"
#include "strings.h"
#include "task.h"
#include "scanline_effect.h"
#include "string_util.h"
#include "text.h"
#include "main.h"
#include "menu.h"
#include "field_screen_effect.h"
#include "palette.h"
#include "graphics.h"
#include "decompress.h"
#include "menu_helpers.h"
#include "battle.h"
#include "item_menu.h"
#include "item_use.h"
#include "item.h"
#include "constants/items.h"
#include "sound.h"
#include "constants/songs.h"
#include "safari_zone.h"
#include "event_data.h"
#include "pokeblock.h"
#include "pokemon.h"
#include "ewram.h"
struct PokeblockMenuStruct
{
    u8 selectedRow;
    u8 scrollOffset;
    u8 numPokeblocks;
    u8 maxVisibleCursorRow;
};

static EWRAM_DATA u8 sPokeblockCaseId = PBLOCK_CASE_BAG;
static EWRAM_DATA struct PokeblockMenuStruct sPokeblockMenu = {0};
static EWRAM_DATA u8 sNumPokeblockActions = 0;

// function declarations

// sPokeblockMenuActions
static void PokeblockAction_UseOnField(u8 taskId);
static void PokeblockAction_Toss(u8 taskId);
static void PokeblockAction_Cancel(u8 taskId);
static void PokeblockAction_UseInBattle(u8 taskId);
static void PokeblockAction_UseOnPokeblockFeeder(u8 taskId);

// sTossYesNoFuncTable
static void TossedPokeblockMessage(u8 taskId);
static void CloseTossPokeblockWindow(u8 taskId);

// InitPokeblockMenu
static bool8 LoadPokeblockMenuGfx(void);
static void CompactPokeblockSlots(void);
static void UpdatePokeblockMenuItemBounds(void);
static void DrawPokeblockMenuTitleText(void);
static void PrintPokeblockFlavorLabels(void);
static void RedrawPokeblockListAndInfo(u8);

// CB2_InitPokeblockMenu
static void Task_HandlePokeblockMenuInput(u8 taskId);

// RedrawPokeblockListAndInfo
static void DrawPokeblockInfo(bool8);

// DrawPokeblockInfo
static void SpriteCB_ShakePokeblockCase(struct Sprite *sprite);

// Task_HandlePokeblockMenuInput
static void Task_HandlePokeblocksSwapInput(u8 taskId);
static void FadePaletteAndSetTaskToClosePokeblockCase(u8 taskId);
static void ShowPokeblockActionsWindow(u8 taskId);

// Task_HandlePokeblocksSwapInput
static void DrawPokeblockSwapSourceHighlight(u8 taskId, u8 isHighlighted);
static void SwapPokeblockMenuItems(u8 taskId);

// ShowPokeblockActionsWindow
static void Task_HandlePokeblockActionsInput(u8 taskId);

// ShowTossPokeblockPrompt
static void CreateTossPokeblockYesNoMenu(u8 taskId);

// TossedPokeblockMessage
static void RefreshPokeblockListAfterToss(u8 taskId);

static const u8 *sPokeblockActionIds;

// rodata

#define MAX_MENU_ITEMS 9
#define TILE_HIGHLIGHT_NONE 0x0005 // Tile number for the bg of an unselected menu item
#define TILE_HIGHLIGHT_BLUE 0x1005 // Tile number for the bg of a selected menu item
#define TILE_HIGHLIGHT_RED  0x2005 // Tile number for the bg of a menu item to swap
#define POKEBLOCK_MAX_FEEL 99

#define TAG_POKEBLOCK_CASE 14800

enum
{
    PKBL_USE_ON_FIELD,
    PKBL_TOSS,
    PKBL_CANCEL,
    PKBL_USE_IN_BATTLE,
    PKBL_USE_ON_FEEDER,
};

const s8 gPokeblockFlavorCompatibilityTable[NUM_NATURES * FLAVOR_COUNT] =
{
    // Spicy, Dry, Sweet, Bitter, Sour
          0,      0,    0,     0,     0, // Hardy
          1,      0,    0,     0,    -1, // Lonely
          1,      0,   -1,     0,     0, // Brave
          1,     -1,    0,     0,     0, // Adamant
          1,      0,    0,    -1,     0, // Naughty
         -1,      0,    0,     0,     1, // Bold
          0,      0,    0,     0,     0, // Docile
          0,      0,   -1,     0,     1, // Relaxed
          0,     -1,    0,     0,     1, // Impish
          0,      0,    0,    -1,     1, // Lax
         -1,      0,    1,     0,     0, // Timid
          0,      0,    1,     0,    -1, // Hasty
          0,      0,    0,     0,     0, // Serious
          0,     -1,    1,     0,     0, // Jolly
          0,      0,    1,    -1,     0, // Naive
         -1,      1,    0,     0,     0, // Modest
          0,      1,    0,     0,    -1, // Mild
          0,      1,   -1,     0,     0, // Quiet
          0,      0,    0,     0,     0, // Bashful
          0,      1,    0,    -1,     0, // Rash
         -1,      0,    0,     1,     0, // Calm
          0,      0,    0,     1,    -1, // Gentle
          0,      0,   -1,     1,     0, // Sassy
          0,     -1,    0,     1,     0, // Careful
          0,      0,    0,     0,     0  // Quirky
};

void (*const gPokeblockCaseExitCallbacks[])(void) =
{
    [PBLOCK_CASE_BAG]    = CB2_ReturnToBagMenuPocket,
    [PBLOCK_CASE_FIELD]  = CB2_ReturnToField,
    [PBLOCK_CASE_BATTLE] = CB2_SetUpReshowBattleScreenAfterMenu2,
    [PBLOCK_CASE_FEEDER] = CB2_ReturnToField,
};

const u8 *const gPokeblockNames[] =
{
    [PBLOCK_CLR_NONE] = NULL,
    [PBLOCK_CLR_RED] = gText_RedPokeblock,
    [PBLOCK_CLR_BLUE] = gText_BluePokeblock,
    [PBLOCK_CLR_PINK] = gText_PinkPokeblock,
    [PBLOCK_CLR_GREEN] = gText_GreenPokeblock,
    [PBLOCK_CLR_YELLOW] = gText_YellowPokeblock,
    [PBLOCK_CLR_PURPLE] = gText_PurplePokeblock,
    [PBLOCK_CLR_INDIGO] = gText_IndigoPokeblock,
    [PBLOCK_CLR_BROWN] = gText_BrownPokeblock,
    [PBLOCK_CLR_LITE_BLUE] = gText_LiteBluePokeblock,
    [PBLOCK_CLR_OLIVE] = gText_OlivePokeblock,
    [PBLOCK_CLR_GRAY] = gText_GrayPokeblock,
    [PBLOCK_CLR_BLACK] = gText_BlackPokeblock,
    [PBLOCK_CLR_WHITE] = gText_WhitePokeblock,
    [PBLOCK_CLR_GOLD] = gText_GoldPokeblock
};

static const struct MenuAction sPokeblockMenuActions[] =
{
    [PKBL_USE_ON_FIELD] = {gMenuText_Use,     {PokeblockAction_UseOnField}},
    [PKBL_TOSS] = {gMenuText_Toss,    {PokeblockAction_Toss}},
    [PKBL_CANCEL] = {gText_Cancel2, {PokeblockAction_Cancel}},
    [PKBL_USE_IN_BATTLE] = {gMenuText_Use,     {PokeblockAction_UseInBattle}},
    [PKBL_USE_ON_FEEDER] = {gMenuText_Use,     {PokeblockAction_UseOnPokeblockFeeder}},
};

static const u8 sActionsOnField[] = {PKBL_USE_ON_FIELD, PKBL_TOSS, PKBL_CANCEL};
static const u8 sActionsInBattle[] = {PKBL_USE_IN_BATTLE, PKBL_CANCEL};
static const u8 sActionsOnPokeblockFeeder[] = {PKBL_USE_ON_FEEDER, PKBL_CANCEL};

static const struct YesNoFuncTable sTossYesNoFuncTable = {TossedPokeblockMessage, CloseTossPokeblockWindow};

static const u8 sContestStatsMonData[] = {MON_DATA_COOL, MON_DATA_BEAUTY, MON_DATA_CUTE, MON_DATA_SMART, MON_DATA_TOUGH};

static const struct OamData sOamData_PokeblockCase =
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
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sSpriteAnim_PokeblockCase[] =
{
    ANIMCMD_FRAME(.imageValue = 0, .duration = 0),
    ANIMCMD_END
};

static const union AnimCmd *const sSpriteAnimTable_PokeblockCase[] =
{
    sSpriteAnim_PokeblockCase
};

static const union AffineAnimCmd sAffineAnim_PokeblockCaseShake[] =
{
    AFFINEANIMCMD_FRAME(0, 0, -2,  2),
    AFFINEANIMCMD_FRAME(0, 0,  2,  4),
    AFFINEANIMCMD_FRAME(0, 0, -2,  4),
    AFFINEANIMCMD_FRAME(0, 0,  2,  2),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_PokeblockCaseShake[] =
{
    sAffineAnim_PokeblockCaseShake
};

const struct CompressedSpriteSheet gPokeblockCase_SpriteSheet =
{
    gMenuPokeblockDevice_Gfx,
    0x800,
    TAG_POKEBLOCK_CASE
};

const struct CompressedSpritePalette gPokeblockCase_SpritePal =
{
    gMenuPokeblockDevice_Pal,
    TAG_POKEBLOCK_CASE
};

static const struct SpriteTemplate sSpriteTemplate_PokeblockCase =
{
    .tileTag = TAG_POKEBLOCK_CASE,
    .paletteTag = TAG_POKEBLOCK_CASE,
    .oam = &sOamData_PokeblockCase,
    .anims = sSpriteAnimTable_PokeblockCase,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct Pokeblock sFavoritePokeblocksTable[] =
{
    [FLAVOR_SPICY] = { PBLOCK_CLR_RED,      20,  0,  0,  0,  0, 20 },
    [FLAVOR_DRY] = { PBLOCK_CLR_BLUE,      0, 20,  0,  0,  0, 20 },
    [FLAVOR_SWEET] = { PBLOCK_CLR_PINK,      0,  0, 20,  0,  0, 20 },
    [FLAVOR_BITTER] = { PBLOCK_CLR_GREEN,     0,  0,  0, 20,  0, 20 },
    [FLAVOR_SOUR] = { PBLOCK_CLR_YELLOW,    0,  0,  0,  0, 20, 20 },
#if DEBUG
    { PBLOCK_CLR_PURPLE,   20,  0, 20,  0,  0, 20 },
    { PBLOCK_CLR_INDIGO,    0, 20,  0, 20,  0, 20 },
    { PBLOCK_CLR_BROWN,     0,  0, 20,  0, 20, 20 },
	{ PBLOCK_CLR_LITE_BLUE, 20,  0,  0, 20,  0, 20 },
    { PBLOCK_CLR_OLIVE,     0, 20,  0,  0, 20, 20 },
    { PBLOCK_CLR_GRAY,      0,  2,  0,  2,  2,  0 },
	{ PBLOCK_CLR_BLACK,     3,  3,  3,  4,  3,  0 },
    { PBLOCK_CLR_WHITE,     1,  1,  1,  1,  1,  1 },
    { PBLOCK_CLR_GOLD,     20,  0,  0,  0,  0, 20 },
	{ PBLOCK_CLR_NONE },
#endif
};

// text

static void CB2_PokeblockMenu(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void VBlankCB_PokeblockMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    DmaCopy16Defvars(3, gBGTilemapBuffers[2], BG_SCREEN_ADDR(15), sizeof gBGTilemapBuffers[2]);
}

static bool8 InitPokeblockMenu(void)
{
    u16 ime;
    switch (gMain.state)
    {
        case  0:
            SetVBlankHBlankCallbacksToNull();
            ResetVramOamAndBgCntRegs();
            REG_BG2CNT = BGCNT_SCREENBASE(15) | BGCNT_CHARBASE(2) | BGCNT_PRIORITY(2);
            REG_BLDCNT = 0;
            gMain.state++;
            break;
        case  1:
            ScanlineEffect_Stop();
            gMain.state++;
            break;
        case  2:
            ResetPaletteFade();
            gPaletteFade.bufferTransferDisabled = TRUE;
            gMain.state++;
            break;
        case  3:
            ResetSpriteData();
            gMain.state++;
            break;
        case  4:
            if (sPokeblockCaseId != PBLOCK_CASE_BATTLE)
            {
                ResetTasks();
            }
            gMain.state++;
            break;
        case  5:
            Text_LoadWindowTemplate(&gPokeblockCaseWindowTemplate);
            gMain.state++;
            break;
        case  6:
            Text_LoadWindowTemplate(&gPokeblockWindowTemplate);
            gMain.state++;
            break;
        case  7:
            MultistepInitMenuWindowBegin(&gPokeblockCaseWindowTemplate);
            gMain.state++;
            break;
        case  8:
            if (MultistepInitMenuWindowContinue())
            {
                gMain.state++;
            }
            break;
        case  9:
            MultistepInitMenuWindowBegin(&gPokeblockWindowTemplate);
            gMain.state++;
            break;
        case 10:
            if (MultistepInitMenuWindowContinue())
            {
                ePokeblockGfxState = 0;
                gMain.state++;
            }
            break;
        case 11:
            if (LoadPokeblockMenuGfx())
            {
                gMain.state++;
            }
            break;
        case 12:
            ResetScrollIndicatorState();
            LoadScrollIndicatorPalette();
            CreateScrollIndicatorArrow(SCROLL_ARROW_UP, 0xb0, 0x08);
            CreateScrollIndicatorArrow(SCROLL_ARROW_DOWN, 0xb0, 0x98);
            gMain.state++;
            break;
        case 13:
            ePokeblockCaseSpriteId = CreatePokeblockCaseSprite(0x38, 0x40, 0);
            gMain.state++;
            break;
        case 14:
            CompactPokeblockSlots();
            UpdatePokeblockMenuItemBounds();
            gMain.state++;
            break;
        case 15:
            DrawPokeblockMenuTitleText();
            PrintPokeblockFlavorLabels();
            RedrawPokeblockListAndInfo(sPokeblockMenu.scrollOffset);
            gMain.state++;
            break;
        case 16:
            ime = REG_IME;
            REG_IME = 0;
            REG_IE |= INTR_FLAG_VBLANK;
            REG_IME = ime;
            REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
            SetVBlankCallback(VBlankCB_PokeblockMenu);
            REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG2_ON | DISPCNT_BG1_ON | DISPCNT_BG0_ON | DISPCNT_OBJ_1D_MAP;
            gMain.state++;
            break;
        case 17:
            if (Overworld_IsRecvQueueAtMax() != TRUE)
            {
                gMain.state++;
            }
            break;
        case 18:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            gPaletteFade.bufferTransferDisabled = FALSE;
            SetMainCallback2(CB2_PokeblockMenu);
            return TRUE;
    }
    return FALSE;
}

void CB2_InitPokeblockMenu(void)
{
    do {
        if (InitPokeblockMenu() == TRUE)
        {
            CreateTask(Task_HandlePokeblockMenuInput, 0);
            break;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static bool8 LoadPokeblockMenuGfx(void)
{
    switch (ePokeblockGfxState)
    {
        case 0:
            LZDecompressVram(gMenuPokeblock_Gfx, BG_CHAR_ADDR(2));
            ePokeblockGfxState++;
            break;
        case 1:
            LZDecompressWram(gMenuPokeblock_Tilemap, gBGTilemapBuffers[2]);
            ePokeblockGfxState++;
            break;
        case 2:
            LoadCompressedPalette(gMenuPokeblock_Pal, BG_PLTT_ID(0), 6 * PLTT_SIZE_4BPP);
            ePokeblockGfxState++;
            break;
        case 3:
            LoadCompressedSpriteSheet(&gPokeblockCase_SpriteSheet);
            ePokeblockGfxState++;
            break;
        case 4:
            LoadCompressedSpritePalette(&gPokeblockCase_SpritePal);
            ePokeblockGfxState = 0;
            return TRUE;
    }
    return FALSE;
}

u8 CreatePokeblockCaseSprite(s16 x, s16 y, u8 subpriority)
{
    return CreateSprite(&sSpriteTemplate_PokeblockCase, x, y, subpriority);
}

void SetPokeblockCaseContext(u8 caseId)
{
    sPokeblockCaseId = caseId;
    switch (sPokeblockCaseId)
    {
        default:
            sPokeblockActionIds = sActionsOnField;
            sNumPokeblockActions = ARRAY_COUNT(sActionsOnField);
            break;
        case PBLOCK_CASE_BATTLE:
            sPokeblockActionIds = sActionsInBattle;
            sNumPokeblockActions = ARRAY_COUNT(sActionsInBattle);
            break;
        case PBLOCK_CASE_FEEDER:
            sPokeblockActionIds = sActionsOnPokeblockFeeder;
            sNumPokeblockActions = ARRAY_COUNT(sActionsOnPokeblockFeeder);
            break;
    }
}

void OpenPokeblockCaseInBattle(void)
{
    SetPokeblockCaseContext(PBLOCK_CASE_BATTLE);
    SetMainCallback2(CB2_InitPokeblockMenu);
}

void OpenPokeblockCaseOnFeeder(void)
{
    SetPokeblockCaseContext(PBLOCK_CASE_FEEDER);
    SetMainCallback2(CB2_InitPokeblockMenu);
}

#if DEBUG
void Debug_FillPokeblockCase(void)
{
    u8 i;

    for (i = 0; i < POKEBLOCKS_COUNT && sFavoritePokeblocksTable[i].color != PBLOCK_CLR_NONE; i++)
        gSaveBlock1.pokeblocks[i] = sFavoritePokeblocksTable[i];
}
#endif

static void DrawPokeblockMenuTitleText(void)
{
    BasicInitMenuWindow(&gPokeblockCaseWindowTemplate);
    MenuPrint_Centered(GetItemName(ITEM_POKEBLOCK_CASE), 2, 1, 0x48);
}

static void PrintPokeblockFlavorLabels(void)
{
    BasicInitMenuWindow(&gPokeblockCaseWindowTemplate);
    Menu_PrintText(gText_Spicy,   2, 13);
    Menu_PrintText(gText_Dry,     2, 15);
    Menu_PrintText(gText_Sweet,   2, 17);
    Menu_PrintText(gText_Bitter,  8, 13);
    Menu_PrintText(gText_Sour,    8, 15);
}

static void UpdatePokeblockList(u8 scrollOffset)
{
    u8 i;
    u8 y;
    u8 *buf;
    BasicInitMenuWindow(&gPokeblockCaseWindowTemplate);
    for (i = scrollOffset; i <= scrollOffset + (MAX_MENU_ITEMS - 1); i++)
    {
        y = (i - scrollOffset) << 1;
        if (i == sPokeblockMenu.numPokeblocks)
        {
            buf = AlignStringInMenuWindow(gStringVar1, gText_StowCase, 0x78, 0);
            Menu_PrintText(gStringVar1, 15, y + 1);
            if (i != scrollOffset + (MAX_MENU_ITEMS - 1))
            {
                Menu_EraseWindowRect(15, y + 3, 29, 18);
            }
            break;
        }
        buf = AlignStringInMenuWindow(gStringVar1, gPokeblockNames[gSaveBlock1.pokeblocks[i].color], 0x5e, 0);
        buf[0] = EXT_CTRL_CODE_BEGIN;
        buf[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        buf[2] = 0x06;
        buf += 3;
        ConvertIntToDecimalStringN(buf, GetHighestPokeblocksFlavorLevel(&gSaveBlock1.pokeblocks[i]), STR_CONV_MODE_RIGHT_ALIGN, 3);
        Menu_PrintText(gStringVar1, 15, y + 1);
    }
}

static void RedrawPokeblockListAndInfo(u8 scrollOffset)
{
    UpdatePokeblockList(scrollOffset);
    DrawPokeblockInfo(FALSE);
}

static void CompactPokeblockSlots(void)
{
    u16 i, j;
    struct Pokeblock temp;
    for (i=0; i<POKEBLOCKS_COUNT - 1; i++)
    {
        for (j=i+1; j<POKEBLOCKS_COUNT; j++)
        {
            if (gSaveBlock1.pokeblocks[i].color == PBLOCK_CLR_NONE)
            {
                temp = gSaveBlock1.pokeblocks[i];
                gSaveBlock1.pokeblocks[i] = gSaveBlock1.pokeblocks[j];
                gSaveBlock1.pokeblocks[j] = temp;
            }
        }
    }
}

static void UpdatePokeblockMenuItemBounds(void)
{
    u8 i;
    sPokeblockMenu.numPokeblocks = 0;
    for (i=0; i<POKEBLOCKS_COUNT; i++)
    {
        if (gSaveBlock1.pokeblocks[i].color != PBLOCK_CLR_NONE)
            sPokeblockMenu.numPokeblocks++;
    }
    if (sPokeblockMenu.numPokeblocks < MAX_MENU_ITEMS - 1)
    {
        sPokeblockMenu.maxVisibleCursorRow = sPokeblockMenu.numPokeblocks;
    }
    else
    {
        sPokeblockMenu.maxVisibleCursorRow = MAX_MENU_ITEMS - 1;
    }
    if (sPokeblockMenu.scrollOffset + (MAX_MENU_ITEMS - 1) > sPokeblockMenu.numPokeblocks && sPokeblockMenu.scrollOffset != 0)
    {
        sPokeblockMenu.scrollOffset--;
    }
}

static void DrawPokeblockMenuHighlight(u16 tileNum, u16 unusedTileNum)
{
    u8 i;
    int tileColumn;
    for (i=0; i<14; i++)
    {
        gBGTilemapBuffers[2][(2 * sPokeblockMenu.selectedRow + 1) * 32 + (tileColumn = i + 15)] = tileNum;
        gBGTilemapBuffers[2][(2 * sPokeblockMenu.selectedRow + 2) * 32 + tileColumn] = tileNum;
    }
}

static void DrawPokeblockInfo(bool8 isSwapping)
{
    u8 i;
    u16 flavorTilemapIndex;
    if (!isSwapping)
    {
        DrawPokeblockMenuHighlight(TILE_HIGHLIGHT_BLUE, 0x1014);
    }
    else
    {
        DrawPokeblockMenuHighlight(TILE_HIGHLIGHT_RED, 0x2014);
    }
    if (sPokeblockMenu.scrollOffset)
    {
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, VISIBLE);
    }
    else
    {
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_UP, INVISIBLE);
    }
    if (sPokeblockMenu.numPokeblocks > sPokeblockMenu.maxVisibleCursorRow && sPokeblockMenu.scrollOffset + sPokeblockMenu.maxVisibleCursorRow != sPokeblockMenu.numPokeblocks)
    {
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, VISIBLE);
    }
    else
    {
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
    }
    for (i=0; i<FLAVOR_COUNT; i++)
    {
        flavorTilemapIndex = ((i % 3) << 6) + 0x1a1 + (i / 3) * 6;
        if (sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset != sPokeblockMenu.numPokeblocks)
        {
            if (GetPokeblockData(&gSaveBlock1.pokeblocks[sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset], PBLOCK_SPICY + i) > 0)
            {
                gBGTilemapBuffers[2][flavorTilemapIndex] = (i << 12) + 23;
                gBGTilemapBuffers[2][flavorTilemapIndex + 32] = (i << 12) + 24;
            }
            else
            {
                gBGTilemapBuffers[2][flavorTilemapIndex] = 15;
                gBGTilemapBuffers[2][flavorTilemapIndex + 32] = 15;
            }
        }
        else
        {
            gBGTilemapBuffers[2][flavorTilemapIndex] = 15;
            gBGTilemapBuffers[2][flavorTilemapIndex + 32] = 15;
        }
    }
    BasicInitMenuWindow(&gPokeblockCaseWindowTemplate);
    if (sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset != sPokeblockMenu.numPokeblocks)
    {
        AlignInt1InMenuWindow(gStringVar1, GetPokeblocksFeel(&gSaveBlock1.pokeblocks[sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset]), 16, 1);
        Menu_PrintText(gStringVar1, 11, 17);
    }
    else
    {
        Menu_EraseWindowRect(11, 17, 12, 18);
    }
}

static void MovePokeblockMenuCursor(bool8 isSwapping)
{
    PlaySE(SE_SELECT);
    gSprites[ePokeblockCaseSpriteId].callback = SpriteCB_ShakePokeblockCase;
    DrawPokeblockInfo(isSwapping);
}

#define tToSwapId data[0]

static void Task_HandlePokeblockMenuInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_UP))
        {
            if (sPokeblockMenu.selectedRow != 0)
            {
                DrawPokeblockMenuHighlight(TILE_HIGHLIGHT_NONE, 20);
                sPokeblockMenu.selectedRow--;
                MovePokeblockMenuCursor(FALSE);
            }
            else if (sPokeblockMenu.scrollOffset != 0)
            {
                sPokeblockMenu.scrollOffset--;
                UpdatePokeblockList(sPokeblockMenu.scrollOffset);
                MovePokeblockMenuCursor(FALSE);
            }
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            if (sPokeblockMenu.selectedRow != sPokeblockMenu.maxVisibleCursorRow)
            {
                DrawPokeblockMenuHighlight(TILE_HIGHLIGHT_NONE, 20);
                sPokeblockMenu.selectedRow++;
                MovePokeblockMenuCursor(FALSE);
            }
            else if (sPokeblockMenu.scrollOffset + sPokeblockMenu.selectedRow != sPokeblockMenu.numPokeblocks)
            {
                sPokeblockMenu.scrollOffset++;
                UpdatePokeblockList(sPokeblockMenu.scrollOffset);
                MovePokeblockMenuCursor(FALSE);
            }
        }
        else if (JOY_NEW(SELECT_BUTTON))
        {
            if (sPokeblockMenu.scrollOffset + sPokeblockMenu.selectedRow != sPokeblockMenu.numPokeblocks)
            {
                PlaySE(SE_SELECT);
                DrawPokeblockInfo(TRUE);
                gTasks[taskId].tToSwapId = sPokeblockMenu.scrollOffset + sPokeblockMenu.selectedRow;
                gTasks[taskId].func = Task_HandlePokeblocksSwapInput;
            }
        }
        else if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            if (sPokeblockMenu.scrollOffset + sPokeblockMenu.selectedRow == sPokeblockMenu.numPokeblocks)
            {
                gSpecialVar_Result = 0xffff;
                FadePaletteAndSetTaskToClosePokeblockCase(taskId);
            }
            else
            {
                ShowPokeblockActionsWindow(taskId);
            }
        }
        else if (JOY_NEW(B_BUTTON))
        {
            PlaySE(SE_SELECT);
            gSpecialVar_Result = 0xffff;
            FadePaletteAndSetTaskToClosePokeblockCase(taskId);
        }
    }
}

static void Task_HandlePokeblocksSwapInput(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        if (sPokeblockMenu.selectedRow != 0)
        {
            DrawPokeblockMenuHighlight(TILE_HIGHLIGHT_NONE, 20);
            sPokeblockMenu.selectedRow--;
            MovePokeblockMenuCursor(TRUE);
            DrawPokeblockSwapSourceHighlight(taskId, TRUE);
        }
        else if (sPokeblockMenu.scrollOffset != 0)
        {
            DrawPokeblockSwapSourceHighlight(taskId, FALSE);
            sPokeblockMenu.scrollOffset--;
            UpdatePokeblockList(sPokeblockMenu.scrollOffset);
            MovePokeblockMenuCursor(TRUE);
            DrawPokeblockSwapSourceHighlight(taskId, TRUE);
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (sPokeblockMenu.selectedRow != sPokeblockMenu.maxVisibleCursorRow)
        {
            DrawPokeblockMenuHighlight(TILE_HIGHLIGHT_NONE, 20);
            sPokeblockMenu.selectedRow++;
            MovePokeblockMenuCursor(TRUE);
            DrawPokeblockSwapSourceHighlight(taskId, TRUE);
        }
        else if (sPokeblockMenu.scrollOffset + sPokeblockMenu.selectedRow != sPokeblockMenu.numPokeblocks)
        {
            DrawPokeblockSwapSourceHighlight(taskId, FALSE);
            sPokeblockMenu.scrollOffset++;
            UpdatePokeblockList(sPokeblockMenu.scrollOffset);
            MovePokeblockMenuCursor(TRUE);
            DrawPokeblockSwapSourceHighlight(taskId, TRUE);
        }
    }
    else if (JOY_NEW(A_BUTTON) || JOY_NEW(SELECT_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawPokeblockSwapSourceHighlight(taskId, FALSE);
        SwapPokeblockMenuItems(taskId);
        gTasks[taskId].func = Task_HandlePokeblockMenuInput;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DrawPokeblockSwapSourceHighlight(taskId, FALSE);
        DrawPokeblockInfo(FALSE);
        gTasks[taskId].func = Task_HandlePokeblockMenuInput;
    }
}

static void DrawPokeblockSwapSourceHighlight(u8 taskId, u8 isHighlighted)
{
    u8 i;
    u32 tileColumn;
    s16 sourceRow;
    u16 tileNum = TILE_HIGHLIGHT_BLUE;
    if (!isHighlighted)
    {
        tileNum = TILE_HIGHLIGHT_NONE;
    }
    sourceRow = gTasks[taskId].tToSwapId - sPokeblockMenu.scrollOffset;
    if ((u16)sourceRow <= MAX_MENU_ITEMS - 1 && sourceRow != sPokeblockMenu.selectedRow)
    {
        for (i=0; i<14; i++)
        {
            gBGTilemapBuffers[2][(2 * sourceRow + 1) * 32 + (tileColumn = i + 15)] = tileNum;
            gBGTilemapBuffers[2][(2 * sourceRow + 2) * 32 + tileColumn] = tileNum;
        }
    }
}

static void SwapPokeblockMenuItems(u8 taskId)
{
    struct Pokeblock buf;
    u8 swappedFromId = sPokeblockMenu.scrollOffset + sPokeblockMenu.selectedRow;
    if (swappedFromId == sPokeblockMenu.numPokeblocks)
    {
        DrawPokeblockInfo(FALSE);
    }
    else
    {
        buf = gSaveBlock1.pokeblocks[swappedFromId];
        gSaveBlock1.pokeblocks[swappedFromId] = gSaveBlock1.pokeblocks[gTasks[taskId].tToSwapId];
        gSaveBlock1.pokeblocks[gTasks[taskId].tToSwapId] = buf;
        UpdatePokeblockList(sPokeblockMenu.scrollOffset);
        DrawPokeblockInfo(FALSE);
    }
}

#undef tToSwapId

static void FreePokeblockMenuScrollIndicators(void)
{
    DestroyScrollIndicatorArrow(SCROLL_ARROW_UP);
    DestroyScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    FreeScrollIndicatorPalette();
}

static void Task_FreeDataAndExitPokeblockCase(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sPokeblockCaseId == PBLOCK_CASE_FEEDER)
        {
            gFieldCallback = FieldCB_ContinueScriptHandleMusic;
        }
        FreePokeblockMenuScrollIndicators();
        SetMainCallback2(gPokeblockCaseExitCallbacks[sPokeblockCaseId]);
        DestroyTask(taskId);
    }
}

static void FadePaletteAndSetTaskToClosePokeblockCase(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    if (sPokeblockCaseId > PBLOCK_CASE_FIELD)
    {
        gSpecialVar_ItemId = ITEM_NONE;
    }
    gTasks[taskId].func = Task_FreeDataAndExitPokeblockCase;
}

static void ShowPokeblockActionsWindow(u8 taskId)
{
    int topOffset = 0;
    if (sPokeblockCaseId > PBLOCK_CASE_FIELD)
        topOffset = 2;
    StopScrollIndicatorArrow(SCROLL_ARROW_UP);
    StopScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    BasicInitMenuWindow(&gPokeblockWindowTemplate);
    Menu_DrawStdWindowFrame(7, topOffset + 4, 13, 11);
    PrintMenuActionTexts(8, topOffset + 5, sNumPokeblockActions, sPokeblockMenuActions, sPokeblockActionIds);
    InitMenu(0, 8, topOffset + 5, sNumPokeblockActions, 0, 5);
    gSpecialVar_ItemId = sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset;
    gTasks[taskId].func = Task_HandlePokeblockActionsInput;
}

static void Task_HandlePokeblockActionsInput(u8 taskId)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        if (Menu_GetCursorPos())
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(-1);
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (Menu_GetCursorPos() != sNumPokeblockActions - 1)
        {
            PlaySE(SE_SELECT);
            Menu_MoveCursor(+1);
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sPokeblockMenuActions[sPokeblockActionIds[Menu_GetCursorPos()]].func.void_u8(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        PokeblockAction_Cancel(taskId);
    }
}

static void UsePokeblockOnField(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        FreePokeblockMenuScrollIndicators();
        ChooseMonToGivePokeblock(&gSaveBlock1.pokeblocks[gSpecialVar_ItemId], CB2_InitPokeblockMenu);
        DestroyTask(taskId);
    }
}

static void PokeblockAction_UseOnField(u8 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = UsePokeblockOnField;
}

static void ShowTossPokeblockPrompt(u8 taskId)
{
    BasicInitMenuWindow(&gPokeblockWindowTemplate);
    Menu_DestroyCursor();
    Menu_EraseWindowRect(7, 4, 13, 11);
    StringCopy(gStringVar1, gPokeblockNames[gSaveBlock1.pokeblocks[sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset].color]);
    StringExpandPlaceholders(gStringVar4, gText_ThrowAwayVar1);
    DisplayItemMessageOnField(taskId, gStringVar4, CreateTossPokeblockYesNoMenu, 0);
}

static void PokeblockAction_Toss(u8 taskId)
{
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
    gTasks[taskId].func = ShowTossPokeblockPrompt;
}

static void CreateTossPokeblockYesNoMenu(u8 taskId)
{
    DisplayYesNoMenu(7, 6, 1);
    DoYesNoFuncWithChoice(taskId, &sTossYesNoFuncTable);
}

static void TossedPokeblockMessage(u8 taskId)
{
    Menu_EraseWindowRect(7, 6, 13, 11);
    TryClearPokeblock((sPokeblockMenu.selectedRow + sPokeblockMenu.scrollOffset));
    StringExpandPlaceholders(gStringVar4, gText_Var1ThrownAway);
    DisplayItemMessageOnField(taskId, gStringVar4, RefreshPokeblockListAfterToss, 0);
    CompactPokeblockSlots();
    UpdatePokeblockMenuItemBounds();
}

static void CloseTossPokeblockWindow(u8 taskId)
{
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    if (sPokeblockMenu.numPokeblocks > sPokeblockMenu.maxVisibleCursorRow && sPokeblockMenu.scrollOffset + sPokeblockMenu.maxVisibleCursorRow != sPokeblockMenu.numPokeblocks)
    {
        SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, VISIBLE);
    }
    BasicInitMenuWindow(&gPokeblockWindowTemplate);
    Menu_EraseWindowRect(7, 6, 13, 11);
    Menu_EraseWindowRect(0, 14, 29, 19);
    gTasks[taskId].func = Task_HandlePokeblockMenuInput;
}

static void Task_WaitTossMessageDismissal(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        CloseTossPokeblockWindow(taskId);
    }
}

static void RefreshPokeblockListAfterToss(u8 taskId)
{
    BasicInitMenuWindow(&gPokeblockCaseWindowTemplate);
    RedrawPokeblockListAndInfo(sPokeblockMenu.scrollOffset);
    SetScrollIndicatorArrowInvisibility(SCROLL_ARROW_DOWN, INVISIBLE);
    gTasks[taskId].func = Task_WaitTossMessageDismissal;
}

static void PokeblockAction_Cancel(u8 taskId)
{
    StartScrollIndicatorArrow(SCROLL_ARROW_UP);
    StartScrollIndicatorArrow(SCROLL_ARROW_DOWN);
    Menu_DestroyCursor();
    Menu_EraseWindowRect(7, 4, 13, 11);
    gTasks[taskId].func = Task_HandlePokeblockMenuInput;
}

static void PokeblockAction_UseInBattle(u8 taskId)
{
    s16 gain = PokeblockGetGain(GetNature(&gEnemyParty[0]), &gSaveBlock1.pokeblocks[gSpecialVar_ItemId]);
    StringCopy(gBattleTextBuff1, gPokeblockNames[gSaveBlock1.pokeblocks[gSpecialVar_ItemId].color]);
    TryClearPokeblock(gSpecialVar_ItemId);
    gSpecialVar_ItemId = gSaveBlock1.pokeblocks[gSpecialVar_ItemId].color << 8;
    if (gain == 0)
    {
        gSpecialVar_ItemId += 1;
    }
    if (gain > 0)
    {
        gSpecialVar_ItemId += 2;
    }
    if (gain < 0)
    {
        gSpecialVar_ItemId += 3;
    }
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_FreeDataAndExitPokeblockCase;
}

static void PokeblockAction_UseOnPokeblockFeeder(u8 taskId)
{
    SafariZoneActivatePokeblockFeeder(gSpecialVar_ItemId);
    StringCopy(gStringVar1, gPokeblockNames[gSaveBlock1.pokeblocks[gSpecialVar_ItemId].color]);
    gSpecialVar_Result = gSpecialVar_ItemId;
    TryClearPokeblock(gSpecialVar_ItemId);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_FreeDataAndExitPokeblockCase;
}

#define sState data[0]
#define sTimer data[1]

static void SpriteCB_ShakePokeblockCase(struct Sprite *sprite)
{
    if (sprite->sState > 1)
    {
        sprite->sState = 0;
    }
    switch (sprite->sState)
    {
        case 0:
            sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
            sprite->affineAnims = sAffineAnims_PokeblockCaseShake;
            InitSpriteAffineAnim(sprite);
            sprite->sState = 1;
            sprite->sTimer = 0;
            break;
        case 1:
            if (++sprite->sTimer > 11)
            {
                sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
                sprite->sState = 0;
                sprite->sTimer = 0;
                FreeOamMatrix(sprite->oam.matrixNum);
                sprite->callback = SpriteCallbackDummy;
            }
            break;
    }
}

#undef sState
#undef sTimer

static void ClearPokeblock(u8 pokeblockIdx)
{
    gSaveBlock1.pokeblocks[pokeblockIdx].color  = PBLOCK_CLR_NONE;
    gSaveBlock1.pokeblocks[pokeblockIdx].spicy  = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].dry    = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].sweet  = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].bitter = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].sour   = 0;
    gSaveBlock1.pokeblocks[pokeblockIdx].feel   = 0;
}

void ClearPokeblocks(void)
{
    u8 pokeblockIdx;
    for (pokeblockIdx=0; pokeblockIdx<ARRAY_COUNT(gSaveBlock1.pokeblocks); pokeblockIdx++)
    {
        ClearPokeblock(pokeblockIdx);
    }
}

u8 GetHighestPokeblocksFlavorLevel(const struct Pokeblock *pokeblock)
{
    u8 contestStat;
    u8 currFlavor;
    u8 maxFlavor = GetPokeblockData(pokeblock, PBLOCK_SPICY);
    for (contestStat=FLAVOR_SPICY + 1; contestStat<FLAVOR_COUNT; contestStat++)
    {
        currFlavor = GetPokeblockData(pokeblock, PBLOCK_SPICY + contestStat);
        if (maxFlavor < currFlavor)
        {
            maxFlavor = currFlavor;
        }
    }
    return maxFlavor;
}

u8 GetPokeblocksFeel(const struct Pokeblock *pokeblock)
{
    u8 feel = GetPokeblockData(pokeblock, PBLOCK_FEEL);
    if (feel > POKEBLOCK_MAX_FEEL)
        feel = POKEBLOCK_MAX_FEEL;
    return feel;
}

s8 GetFirstFreePokeblockSlot(void)
{
    u8 i;
    for (i=0; i<ARRAY_COUNT(gSaveBlock1.pokeblocks); i++)
    {
        if (gSaveBlock1.pokeblocks[i].color == PBLOCK_CLR_NONE)
        {
            return i;
        }
    }
    return -1;
}

bool8 AddPokeblock(const struct Pokeblock *pokeblock)
{
    s8 slot = GetFirstFreePokeblockSlot();
    if (slot == -1)
    {
        return FALSE;
    }
    gSaveBlock1.pokeblocks[slot] = *pokeblock;
    return TRUE;
}

bool8 TryClearPokeblock(u8 pokeblockIdx)
{
    if (gSaveBlock1.pokeblocks[pokeblockIdx].color == PBLOCK_CLR_NONE)
    {
        return FALSE;
    }
    ClearPokeblock(pokeblockIdx);
    return TRUE;
}

s16 GetPokeblockData(const struct Pokeblock *pokeblock, u8 field)
{
    if (field == PBLOCK_COLOR)
        return pokeblock->color;
    if (field == PBLOCK_SPICY)
        return pokeblock->spicy;
    if (field == PBLOCK_DRY)
        return pokeblock->dry;
    if (field == PBLOCK_SWEET)
        return pokeblock->sweet;
    if (field == PBLOCK_BITTER)
        return pokeblock->bitter;
    if (field == PBLOCK_SOUR)
        return pokeblock->sour;
    if (field == PBLOCK_FEEL)
        return pokeblock->feel;
    return 0;
}

s16 PokeblockGetGain(u8 nature, const struct Pokeblock *pokeblock)
{
    u8 flavor;
    s16 curGain;
    s16 totalGain = 0;
    for (flavor=0; flavor<FLAVOR_COUNT; flavor++)
    {
        curGain = GetPokeblockData(pokeblock, PBLOCK_SPICY + flavor);
        if (curGain > 0)
        {
            totalGain += curGain * gPokeblockFlavorCompatibilityTable[FLAVOR_COUNT * nature + flavor];
        }
    }
    return totalGain;
}

void PokeblockCopyName(const struct Pokeblock *pokeblock, u8 *dest)
{
    u8 color = GetPokeblockData(pokeblock, PBLOCK_COLOR);
    StringCopy(dest, gPokeblockNames[color]);
}

bool8 CopyMonFavoritePokeblockName(u8 nature, u8 *dest)
{
    u8 flavor;
    for (flavor=0; flavor<FLAVOR_COUNT; flavor++)
    {
        if (PokeblockGetGain(nature, &sFavoritePokeblocksTable[flavor]) > 0)
        {
            StringCopy(dest, gPokeblockNames[PBLOCK_CLR_RED + flavor]);
            return TRUE;
        }
    }
    return FALSE;
}
