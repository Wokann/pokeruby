#include "global.h"
#include "constants/rgb.h"
#include "clear_save_data_menu.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "save.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
extern const u8 gText_ClearAllSaveData[];
extern const u8 gText_ClearingData[];

static void VBlankCB_ClearSaveDataScreen(void);
static void Task_DoClearSaveDataScreenYesNo(u8);
static void Task_ClearSaveDataScreenYesNoChoice(u8);
static void Task_ClearSaveData(u8);
static void CB2_ClearSaveDataScreen(void);
static void VBlankCB_InitClearSaveDataScreen(void);
static bool8 SetupClearSaveDataScreen(void);
static void CB2_FadeAndDoReset(void);

void CB2_InitClearSaveDataScreen(void)
{
    if (SetupClearSaveDataScreen())
    {
        CreateTask(Task_DoClearSaveDataScreenYesNo, 0);
    }
}

static void VBlankCB_ClearSaveDataScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void Task_DoClearSaveDataScreenYesNo(u8 taskId)
{
    ResetSpriteData();

    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;

    SetVBlankCallback(VBlankCB_ClearSaveDataScreen);
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    Menu_PrintText(gText_ClearAllSaveData, 3, 15);

    Menu_DrawStdWindowFrame(2, 1, 8, 6);
    PrintMenuActionTextsAtPos(3, 2, 2, gMenuYesNoItems);
    InitMenu(0, 3, 2, 2, 1, 5);

    gTasks[taskId].func = Task_ClearSaveDataScreenYesNoChoice;
}

static void Task_ClearSaveDataScreenYesNoChoice(u8 taskId)
{
    switch (Menu_ProcessInputNoWrap_())
    {
    case 0:
        PlaySE(SE_SELECT);
        Menu_PrintTextWithStdFrame(gText_ClearingData);
        gTasks[taskId].func = Task_ClearSaveData;
        break;
    case MENU_B_PRESSED:
    case 1:
        PlaySE(SE_SELECT);
        DestroyTask(taskId);
        SetMainCallback2(CB2_FadeAndDoReset);
        break;
    }
    AnimateSprites();
    BuildOamBuffer();
}

static void Task_ClearSaveData(u8 taskId)
{
    ClearSaveData();
    DestroyTask(taskId);
    SetMainCallback2(CB2_FadeAndDoReset);
}

static void CB2_ClearSaveDataScreen(void)
{
    RunTasks();
    UpdatePaletteFade();
}

static void VBlankCB_InitClearSaveDataScreen(void)
{
    TransferPlttBuffer();
}

static bool8 SetupClearSaveDataScreen(void)
{
    u16 i;
    u16 ime;

    switch (gMain.state)
    {
    case 0:
    default:
        SetVBlankCallback(NULL);

        REG_DISPCNT = DISPCNT_MODE_0;
        REG_BG0HOFS = 0;
        REG_BG0VOFS = 0;
        REG_BG3HOFS = 0;
        REG_BG3VOFS = 0;
        REG_WIN0H = 0;
        REG_WIN0V = 0;
        REG_WININ = 0;
        REG_WINOUT = 0;
        REG_BLDCNT = 0;
        REG_BLDALPHA = 0;
        REG_BLDY = 0;

        DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
        DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
        DmaFill16(3, 0, (void *)(PLTT + PLTT_SIZEOF(1)), PLTT_SIZE - PLTT_SIZEOF(1));

        ResetPaletteFade();

        gPlttBufferUnfaded[0] = RGB_WHITE;
        gPlttBufferFaded[0] = RGB_WHITE;
        gPlttBufferUnfaded[1] = RGB(5, 10, 14);
        gPlttBufferFaded[1] = RGB(5, 10, 14);

        for (i = 0; i < TILE_SIZE_4BPP / sizeof(u16); i++)
            ((u16 *)(VRAM + TILE_SIZE_4BPP))[i] = 0x1111;

        for (i = 0; i < 0x500; i++)
            ((u16 *)BG_SCREEN_ADDR(7))[i] = 0x0001;

        ResetTasks();
        ResetSpriteData();

        Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
        InitMenuWindow(&gMenuTextWindowTemplate);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_WHITEALPHA);

        ime = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = ime;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;

        SetVBlankCallback(VBlankCB_InitClearSaveDataScreen);

        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_BG0_ON | DISPCNT_BG3_ON;
        gMain.state = 1;
        break;
    case 1:
        UpdatePaletteFade();
        if (!gPaletteFade.active)
        {
            SetMainCallback2(CB2_ClearSaveDataScreen);
            return TRUE;
        }
    }
    return FALSE;
}

static void CB2_FadeAndDoReset(void)
{
    switch (gMain.state)
    {
    case 0:
    default:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_WHITEALPHA);
        gMain.state = 1;
        break;
    case 1:
        UpdatePaletteFade();
        if (!gPaletteFade.active)
        {
            DoSoftReset();
        }
        break;
    }
}
