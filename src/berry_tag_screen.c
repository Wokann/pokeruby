#include "global.h"
#include "constants/rgb.h"
#include "battle.h"
#include "item_menu_icons.h"
#include "berry_tag_screen.h"
#include "berry.h"
#include "decompress.h"
#include "event_object_movement.h"
#include "ewram.h"
#include "graphics.h"
#include "item_menu.h"
#include "constants/items.h"
#include "item_use.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "palette.h"
#include "overworld.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#define BERRY_ITEM_TO_INDEX_OFFSET (123)

struct BerryTagScreenStruct
{
    /*0x00*/ u8 filler_0[0x1FFFF];
    /*0x1FFFF*/ u8 gfxState;
};


static EWRAM_DATA u8 sBerrySpriteId = 0;
static EWRAM_DATA s16 sFlavorCircleIds[FLAVOR_COUNT] = {0};

static const u8 *const sBerryFirmnessStrings[] =
{
    gBerryFirmnessString_VerySoft,
    gBerryFirmnessString_Soft,
    gBerryFirmnessString_Hard,
    gBerryFirmnessString_VeryHard,
    gBerryFirmnessString_SuperHard,
};

static void CB2_BerryTagScreen(void);
static void VblankCB(void);
static bool8 InitBerryTagScreen(void);
static void HandleInitBackgrounds(void);
static bool8 LoadBerryTagGfx(void);
static void Task_CloseBerryTagScreen(u8 taskId);
static void PrepareToCloseBerryTagScreen(u8 taskId);
static void Task_HandleInput(u8 taskId);
static void PrintAllBerryData(void);
static void CreateFlavorCircleSprites(u8 berryIndex);
static void DestroyFlavorCircleSprites(void);
static void TryChangeDisplayedBerry(u8 taskId, s8 toMove);
static void Task_DisplayAnotherBerry(u8 taskId);
static void HandleBagCursorPositionChange(s8 toMove);
static void PrintBerryDataAndCreateSprites(void);

static void CB2_BerryTagScreen(void)
{
    AnimateSprites();
    BuildOamBuffer();
    RunTasks();
    UpdatePaletteFade();
}

static void VblankCB(void)
{
    REG_BG0VOFS = gBattle_BG1_Y;
    REG_BG1VOFS = gBattle_BG1_Y;

    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static bool8 InitBerryTagScreen(void)
{
    u8 berryIndex;
    u16 backup;

    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        HandleInitBackgrounds();
        REG_BLDCNT = 0;
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        gMain.state++;
        break;
    case 2:
        ResetSpriteData();
        gMain.state++;
        break;
    case 3:
        Text_LoadWindowTemplate(&gBerryTagWindowTemplate);
        gMain.state++;
        break;
    case 4:
        MultistepInitMenuWindowBegin(&gBerryTagWindowTemplate);
        gMain.state++;
        break;
    case 5:
        if (!MultistepInitMenuWindowContinue())
            break;
        eBerryTagScreen.gfxState = 0;
        gMain.state++;
        break;
    case 6:
        if (!LoadBerryTagGfx())
            break;
        eBerryTagScreen.gfxState = 0;
        gMain.state++;
        break;
    case 7:
        PrintAllBerryData();
        gMain.state++;
        break;
    case 8:
        berryIndex = gSpecialVar_ItemId + BERRY_ITEM_TO_INDEX_OFFSET;
        sBerrySpriteId = CreateBerryTagSprite(berryIndex, 56, 64);
        gMain.state++;
        break;
    case 9:
        CreateFlavorCircleSprites(gSpecialVar_ItemId + BERRY_ITEM_TO_INDEX_OFFSET);
        gMain.state++;
        break;
    case 10:
        backup = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = backup;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        SetVBlankCallback(VblankCB);
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_ON | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_1D_MAP;
        gMain.state++;
        break;
    case 11:
        if (Overworld_IsRecvQueueAtMax() == TRUE)
            break;
        gMain.state++;
        break;
    case 12:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        SetMainCallback2(CB2_BerryTagScreen);
        return TRUE;
    }

    return FALSE;
}

void DoBerryTagScreen(u8 taskId)
{
    do
    {
        if (InitBerryTagScreen() == TRUE)
        {
            CreateTask(Task_HandleInput, 0);
            return;
        }
    } while (MenuHelpers_IsLinkActive() != TRUE);
}

static void HandleInitBackgrounds(void)
{
    REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(5) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
    gBattle_BG1_Y = 0;
}

#define BG_TILE 0x42

static bool8 LoadBerryTagGfx(void)
{
    u16 i;

    switch (eBerryTagScreen.gfxState)
    {
    case 0:
        LZDecompressVram(gBerryCheck_Gfx, (void *)VRAM);
        eBerryTagScreen.gfxState++;
        break;
    case 1:
        LZDecompressVram(gBerryTag_Gfx, BG_SCREEN_ADDR(5));
        eBerryTagScreen.gfxState++;
        break;
    case 2:
        LZDecompressVram(gBerryTag_Tilemap, BG_SCREEN_ADDR(6));
        eBerryTagScreen.gfxState++;
        break;
    case 3:
        for (i = 0; i < ARRAY_COUNT(gBGTilemapBuffers[2]); i++)
        {
            if (gSaveBlock2.playerGender == MALE)
                gBGTilemapBuffers[2][i] = (4 << 12) | BG_TILE;
            else
                gBGTilemapBuffers[2][i] = (5 << 12) | BG_TILE;
        }
        DmaCopy16Defvars(3, gBGTilemapBuffers[2], BG_SCREEN_ADDR(7), sizeof(gBGTilemapBuffers[2]));
        eBerryTagScreen.gfxState++;
        break;
    case 4:
        LoadCompressedPalette(gBerryCheck_Pal, BG_PLTT_ID(0), 6 * PLTT_SIZE_4BPP);
        eBerryTagScreen.gfxState++;
        break;
    case 5:
        LoadCompressedSpriteSheet(&gBerryCheckCircleSpriteSheet);
        eBerryTagScreen.gfxState++;
        break;
    case 6:
        LoadCompressedSpritePalette(&gBerryCheckCirclePaletteTable);
        eBerryTagScreen.gfxState = 0;
        return TRUE;
    }

    return FALSE;
}

static void Task_CloseBerryTagScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_ReturnToBagMenuPocket);
        FreeBerryTagSpritePalette();
        FreeAndReserveObjectSpritePalettes();
        DestroyTask(taskId);
    }
}

static void PrepareToCloseBerryTagScreen(u8 taskId)
{
    PlaySE(SE_SELECT);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_CloseBerryTagScreen;
}

static void Task_HandleInput(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
            TryChangeDisplayedBerry(taskId, -1);
        if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
            TryChangeDisplayedBerry(taskId, 1);
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
            PrepareToCloseBerryTagScreen(taskId);
    }
}

static void PrintAllBerryData(void)
{
    const struct Berry *berryInfo = GetBerryInfo(gSpecialVar_ItemId + BERRY_ITEM_TO_INDEX_OFFSET + 1);
#ifdef UNITS_IMPERIAL
    u32 size;
    u32 sizeMajor;
    u32 sizeMinor;
#endif
#if GERMAN || ITALIAN
    u8 buffer[16];
#endif

    ConvertIntToDecimalStringN(gStringVar1, gSpecialVar_ItemId - FIRST_BERRY_INDEX + 1, STR_CONV_MODE_LEADING_ZEROS, 2);
    Menu_PrintText(gStringVar1, 12, 4);

#if ITALIAN
    StringCopy(buffer, gText_Berry2);
    StringAppend(buffer, berryInfo->name);
    Menu_PrintText(buffer, 14, 4);
#elif !GERMAN
    Menu_PrintText(berryInfo->name, 14, 4);
#elif GERMAN
    StringCopy(buffer, berryInfo->name);
    StringAppend(buffer, gText_Berry2);
    Menu_PrintText(buffer, 14, 4);
#endif

    Menu_PrintText(berryInfo->description1, 4, 14);
    Menu_PrintText(berryInfo->description2, 4, 16);

#ifdef UNITS_IMPERIAL
    size = (1000 * berryInfo->size) / 254;
    if (size % 10 > 4)
        size += 10;
    sizeMinor = (size % 100) / 10;
    sizeMajor = size / 100;
#endif

    Menu_PrintText(gText_SizeSlash, 11, 7);
    if (berryInfo->size != 0)
    {
#ifdef UNITS_IMPERIAL
        ConvertIntToDecimalStringN(gStringVar1, sizeMajor, STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, sizeMinor, STR_CONV_MODE_LEFT_ALIGN, 2);
#else
        ConvertIntToDecimalStringN(gStringVar1, berryInfo->size / 10, STR_CONV_MODE_LEFT_ALIGN, 2);
        ConvertIntToDecimalStringN(gStringVar2, berryInfo->size % 10, STR_CONV_MODE_LEFT_ALIGN, 2);
#endif
        Menu_PrintText(gText_Var1DotVar2, 16, 7);
    }
    else
    {
        Menu_PrintText(gText_ThreeMarks, 16, 7);
    }

    Menu_PrintText(gText_FirmSlash, 11, 9);
    if (berryInfo->firmness != BERRY_FIRMNESS_UNKNOWN)
        Menu_PrintText(sBerryFirmnessStrings[berryInfo->firmness - 1], 16, 9);
    else
        Menu_PrintText(gText_ThreeMarks, 16, 9);
}

static void CreateFlavorCircleSprites(u8 berryIndex)
{
    const struct Berry *berryInfo = GetBerryInfo(berryIndex + 1);
    u16 i;

    for (i = 0; i < FLAVOR_COUNT; i++)
        sFlavorCircleIds[i] = (u16)sFlavorCircleIds[i] | 0xFFFF;

    // argument is the center of the circle
    if (berryInfo->spicy)
        sFlavorCircleIds[FLAVOR_SPICY] = CreateBerryFlavorCircleSprite(48);
    if (berryInfo->dry)
        sFlavorCircleIds[FLAVOR_DRY] = CreateBerryFlavorCircleSprite(88);
    if (berryInfo->sweet)
        sFlavorCircleIds[FLAVOR_SWEET] = CreateBerryFlavorCircleSprite(128);
    if (berryInfo->bitter)
        sFlavorCircleIds[FLAVOR_BITTER] = CreateBerryFlavorCircleSprite(168);
    if (berryInfo->sour)
        sFlavorCircleIds[FLAVOR_SOUR] = CreateBerryFlavorCircleSprite(208);
}

static void DestroyFlavorCircleSprites(void)
{
    u16 i;

    for (i = 0; i < FLAVOR_COUNT; i++)
    {
        if (sFlavorCircleIds[i] != -1)
        {
            DestroySprite(&gSprites[sFlavorCircleIds[i]]);
            sFlavorCircleIds[i] = -1;
        }
    }
}

#define DISPLAY_SPEED 16

#define tScrollSpeed data[0]
#define tCursorDelta data[1]

static void TryChangeDisplayedBerry(u8 taskId, s8 toMove)
{
    u8 berryPocket = BERRIES_POCKET;
    s16 *data = gTasks[taskId].data;

    if (gBagPocketScrollStates[berryPocket].scrollPosition + gBagPocketScrollStates[berryPocket].cursorPosition == 0
     && toMove < 0)
        return;
    if (gBagPocketScrollStates[berryPocket].scrollPosition + gBagPocketScrollStates[berryPocket].cursorPosition + 1 == gBagPocketScrollStates[berryPocket].numSlots
     && toMove > 0)
        return;

    PlaySE(SE_SELECT);
    if (gBagPocketScrollStates[berryPocket].scrollPosition + gBagPocketScrollStates[berryPocket].cursorPosition + toMove < 0)
        tCursorDelta = -(gBagPocketScrollStates[berryPocket].scrollPosition + gBagPocketScrollStates[berryPocket].cursorPosition);
    else if (gBagPocketScrollStates[berryPocket].scrollPosition + gBagPocketScrollStates[berryPocket].cursorPosition + toMove >= gBagPocketScrollStates[berryPocket].numSlots)
        tCursorDelta = gBagPocketScrollStates[berryPocket].numSlots - gBagPocketScrollStates[berryPocket].scrollPosition - gBagPocketScrollStates[berryPocket].cursorPosition - 1;
    else
        tCursorDelta = toMove;

    gTasks[taskId].func = Task_DisplayAnotherBerry;

    if (toMove < 0)
        tScrollSpeed = -DISPLAY_SPEED;
    else
        tScrollSpeed = DISPLAY_SPEED;

}

static void Task_DisplayAnotherBerry(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    gBattle_BG1_Y = (gBattle_BG1_Y + tScrollSpeed) & 0xFF;
    if ((tScrollSpeed > 0 && gBattle_BG1_Y == 144)
     || (tScrollSpeed < 0 && gBattle_BG1_Y == 112))
    {
        HandleBagCursorPositionChange(gTasks[taskId].tCursorDelta);
        PrintBerryDataAndCreateSprites();
    }
    if (gBattle_BG1_Y == 0)
    {
        gTasks[taskId].tScrollSpeed = gBattle_BG1_Y;
        gTasks[taskId].tCursorDelta = gBattle_BG1_Y;
        gTasks[taskId].func = Task_HandleInput;
    }
}

#undef tScrollSpeed
#undef tCursorDelta

static void HandleBagCursorPositionChange(s8 toMove)
{
    u8 berryPocket = BERRIES_POCKET;

    if (toMove > 0)
    {
        if (gBagPocketScrollStates[berryPocket].cursorPosition + toMove > 7)
        {
            gBagPocketScrollStates[berryPocket].scrollPosition += gBagPocketScrollStates[berryPocket].cursorPosition - 7 + toMove;
            gBagPocketScrollStates[berryPocket].cursorPosition = 7;
        }
        else
        {
            gBagPocketScrollStates[berryPocket].cursorPosition += toMove;
        }
    }
    else
    {
        if (gBagPocketScrollStates[berryPocket].cursorPosition + toMove < 0)
        {
            gBagPocketScrollStates[berryPocket].scrollPosition += gBagPocketScrollStates[berryPocket].cursorPosition + toMove;
            gBagPocketScrollStates[berryPocket].cursorPosition = 0;
        }
        else
        {
            gBagPocketScrollStates[berryPocket].cursorPosition += toMove;
        }
    }
    gSpecialVar_ItemId = gCurrentBagPocketItemSlots[gBagPocketScrollStates[berryPocket].scrollPosition + gBagPocketScrollStates[berryPocket].cursorPosition].itemId;
    DestroySprite(&gSprites[sBerrySpriteId]);
    DestroyFlavorCircleSprites();
    FreeBerryTagSpritePalette();
}

static void PrintBerryDataAndCreateSprites(void)
{
    Menu_EraseWindowRect(0, 4, 29, 19);
    PrintAllBerryData();

    // center of berry sprite
    sBerrySpriteId = CreateBerryTagSprite(gSpecialVar_ItemId + BERRY_ITEM_TO_INDEX_OFFSET, 56, 64);

    CreateFlavorCircleSprites(gSpecialVar_ItemId + BERRY_ITEM_TO_INDEX_OFFSET);
}
