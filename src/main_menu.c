#include "global.h"
#include "constants/battle.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/trainers.h"
#include "main_menu.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "field_effect.h"
#include "menu.h"
#include "mystery_event_menu.h"
#include "naming_screen.h"
#include "option_menu.h"
#include "overworld.h"
#include "palette.h"
#include "pokeball.h"
#include "rtc.h"
#include "save_menu_util.h"
#include "save.h"
#include "scanline_effect.h"
#include "sound.h"
#include "strings.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "title_screen.h"
#include "ewram.h"

#define BirchSpeechUpdateWindowText() ((u8)Menu_UpdateWindowTextOverrideLineLength(24))

static void CB2_MainMenu(void);
static void VBlankCB_MainMenu(void);
static u32 InitMainMenu(bool8 returningFromOptionsMenu);
static void Task_MainMenuCheckSaveFile(u8 taskId);
static void Task_WaitForSaveFileErrorWindow(u8 taskId);
static void Task_MainMenuCheckBattery(u8 taskId);
static void Task_WaitForBatteryDryErrorWindow(u8 taskId);
static void Task_DisplayMainMenu(u8 taskId);
static void Task_HighlightSelectedMainMenuItem(u8 taskId);
static bool8 HandleMainMenuInput(u8 taskId);
static void Task_HandleMainMenuInput(u8 taskId);
static void Task_HandleMainMenuAPressed(u8 taskId);
static void Task_HandleMainMenuBPressed(u8 taskId);
static void HighlightSelectedMainMenuItem(u8 menuType, u8 selectedMenuItem);
static void PrintMainMenuItem(const u8 *text, u8 left, u8 top);
static void MainMenu_FormatSavegameText(void);
static void MainMenu_FormatSavegamePlayer(void);
static void MainMenu_FormatSavegameTime(void);
static void MainMenu_FormatSavegamePokedex(void);
static void MainMenu_FormatSavegameBadges(void);
static void Task_NewGameBirchSpeech_Init(u8 taskId);
static void Task_NewGameBirchSpeech_WaitToShowBirch(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome(u8 taskId);
static void Task_NewGameBirchSpeech_ThisIsAPokemon(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForPokemonText(u8 taskId);
static void Task_NewGameBirchSpeech_InitPokeBall(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForAzurill(u8 taskId);
static void Task_NewGameBirchSpeech_MainSpeech(u8 taskId);
static void Task_NewGameBirchSpeech_AndYouAre(u8 taskId);
static void Task_NewGameBirchSpeech_StartBirchAzurillPlatformFade(u8 taskId);
static void Task_NewGameBirchSpeech_SlidePlatformAway(u8 taskId);
static void Task_NewGameBirchSpeech_StartPlayerFadeIn(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForPlayerFadeIn(u8 taskId);
static void Task_NewGameBirchSpeech_BoyOrGirl(u8 taskId);
static void Task_NewGameBirchSpeech_WaitToShowGenderMenu(u8 taskId);
static void Task_NewGameBirchSpeech_ChooseGender(u8 taskId);
static void Task_NewGameBirchSpeech_SlideOutOldGenderSprite(u8 taskId);
static void Task_NewGameBirchSpeech_SlideInNewGenderSprite(u8 taskId);
static void Task_NewGameBirchSpeech_WhatsYourName(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint(u8 taskId);
static void Task_NewGameBirchSpeech_ProcessNameMenu(u8 taskId);
static void Task_NewGameBirchSpeech_StartNamingScreen(u8 taskId);
static void Task_NewGameBirchSpeech_SoItsPlayerName(u8 taskId);
static void Task_NewGameBirchSpeech_CreateNameYesNo(u8 taskId);
static void Task_NewGameBirchSpeech_ProcessNameYesNoMenu(u8 taskId);
static void Task_NewGameBirchSpeech_SlidePlatformAway2(u8 taskId);
static void Task_NewGameBirchSpeech_ReshowBirchAzurill(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter(u8 taskId);
static void Task_NewGameBirchSpeech_AreYouReady(u8 taskId);
static void Task_NewGameBirchSpeech_ShrinkPlayer(u8 taskId);
static void Task_NewGameBirchSpeech_WaitForPlayerShrink(u8 taskId);
static void Task_NewGameBirchSpeech_FadePlayerToWhite(u8 taskId);
static void Task_NewGameBirchSpeech_Cleanup(u8 taskId);
static void CB2_NewGameBirchSpeech_ReturnFromNamingScreen(void);
static void SpriteCB_Null(struct Sprite *sprite);
static void SpriteCB_MovePlayerDownWhileShrinking(struct Sprite *sprite);
static u8 NewGameBirchSpeech_CreateAzurillSprite(u8 x, u8 y);
static void AddBirchSpeechObjects(u8 taskId);
static void Task_NewGameBirchSpeech_FadeOutTarget1InTarget2(u8 taskId);
static void NewGameBirchSpeech_StartFadeOutTarget1InTarget2(u8 taskId, u8 delay);
static void Task_NewGameBirchSpeech_FadeInTarget1OutTarget2(u8 taskId);
static void NewGameBirchSpeech_StartFadeInTarget1OutTarget2(u8 taskId, u8 delay);
static void Task_NewGameBirchSpeech_FadePlatformIn(u8 taskId);
static void NewGameBirchSpeech_StartFadePlatformIn(u8 taskId, u8 delay);
static void Task_NewGameBirchSpeech_FadePlatformOut(u8 taskId);
static void NewGameBirchSpeech_StartFadePlatformOut(u8 taskId, u8 delay);
static void NewGameBirchSpeech_ShowGenderMenu(u8 left, u8 top);
static s8 NewGameBirchSpeech_ProcessGenderMenuInput(void);
static void CreateNameMenu(u8 left, u8 top);
static s8 NameMenuProcessInput(void);
static void NewGameBirchSpeech_SetDefaultPlayerName(u8 nameId);

// .rodata

static const u16 sBirchSpeechBgPals[][16] = {
    INCGFX_U16("graphics/birch_speech/bg0.pal", ".gbapal"),
    INCGFX_U16("graphics/birch_speech/bg1.pal", ".gbapal")
};

static const u32 sBirchSpeechShadowGfx[] = INCGFX_U32("graphics/birch_speech/shadow.png", ".4bpp.lz");
static const u32 sBirchSpeechBgMap[] = INCGFX_U32("graphics/birch_speech/map.bin", ".lz");
static const u16 sBirchSpeechBgGradientPal[] = INCGFX_U16("graphics/birch_speech/bg2.pal", ".gbapal");

#define MENU_LEFT 2
#define MENU_TOP_WIN0 1
#define MENU_TOP_WIN1 5
#define MENU_TOP_WIN2 1
#define MENU_TOP_WIN3 9
#define MENU_TOP_WIN4 13
#define MENU_TOP_WIN5 17
#define MENU_WIDTH 26
#define MENU_HEIGHT_WIN0 2
#define MENU_HEIGHT_WIN1 2
#define MENU_HEIGHT_WIN2 6
#define MENU_HEIGHT_WIN3 2
#define MENU_HEIGHT_WIN4 2
#define MENU_HEIGHT_WIN5 2

#define MENU_SHADOW_PADDING 1

#define MENU_WIN_HCOORDS WIN_RANGE(((MENU_LEFT - 1) * 8) + MENU_SHADOW_PADDING, (MENU_LEFT + MENU_WIDTH + 1) * 8 - MENU_SHADOW_PADDING)
#define MENU_WIN_VCOORDS(n) WIN_RANGE(((MENU_TOP_WIN##n - 1) * 8) + MENU_SHADOW_PADDING, (MENU_TOP_WIN##n + MENU_HEIGHT_WIN##n + 1) * 8 - MENU_SHADOW_PADDING)

static const u16 sMainMenuBgPal[] = INCGFX_U16("graphics/interface/main_menu_bg.pal", ".gbapal");

static const union AffineAnimCmd sSpriteAffineAnim_PlayerShrink[] = {
    AFFINEANIMCMD_FRAME(-2, -2, 0, 0x30),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sSpriteAffineAnimTable_PlayerShrink[] =
{
    sSpriteAffineAnim_PlayerShrink
};

static const struct MenuAction sMenuActions_Gender[] = {
    {gText_BirchBoy},
    {gText_BirchGirl}
};

static const struct MenuAction sMalePresetNames[] = {
    {gBirchText_NewName},
    {gDefaultBoyName1},
    {gDefaultBoyName2},
    {gDefaultBoyName3},
    {gDefaultBoyName4}
};

static const struct MenuAction sFemalePresetNames[] = {
    {gBirchText_NewName},
    {gDefaultGirlName1},
    {gDefaultGirlName2},
    {gDefaultGirlName3},
    {gDefaultGirlName4}
};

//Menu layouts
enum
{
    HAS_NO_SAVED_GAME,  //NEW GAME, OPTION
    HAS_SAVED_GAME,     //CONTINUE, NEW GAME, OPTION
    HAS_MYSTERY_EVENTS, //CONTINUE, NEW GAME, MYSTERY EVENTS, OPTION
};

enum
{
    ACTION_NEW_GAME,
    ACTION_CONTINUE,
    ACTION_OPTION,
    ACTION_MYSTERY_EVENTS
};

static void CB2_MainMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_MainMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitMainMenu(void)
{
    InitMainMenu(FALSE);
}

void CB2_ReinitMainMenu(void)
{
    InitMainMenu(TRUE);
}

#define tMenuType data[0]
#define tCurrItem data[1]

static u32 InitMainMenu(bool8 returningFromOptionsMenu)
{
    u16 savedIme;
    u8 taskId;

    SetVBlankCallback(NULL);

    REG_DISPCNT = 0;
    REG_BG2CNT = 0;
    REG_BG1CNT = 0;
    REG_BG0CNT = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)(PLTT + PLTT_SIZEOF(1)), PLTT_SIZE - PLTT_SIZEOF(1));

    ResetPaletteFade();
    LoadPalette(sMainMenuBgPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    FreeAllSpritePalettes();
    Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
    InitMenuWindow((struct WindowTemplate *)&gMenuTextWindowTemplate);

    if (returningFromOptionsMenu)
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
    else
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_WHITEALPHA);

    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WININ = 0;
    REG_WINOUT = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;

    SetVBlankCallback(VBlankCB_MainMenu);
    SetMainCallback2(CB2_MainMenu);

    REG_DISPCNT = DISPCNT_MODE_0
                | DISPCNT_OBJ_1D_MAP
                | DISPCNT_BG0_ON
                | DISPCNT_OBJ_ON
                | DISPCNT_WIN0_ON;

    taskId = CreateTask(Task_MainMenuCheckSaveFile, 0);
    gTasks[taskId].tCurrItem = 0;

    return 0;
}

static void Task_MainMenuCheckSaveFile(u8 taskId)
{
    if (gPaletteFade.active)
        return;

    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_OBJ | WININ_WIN1_BG0 | WININ_WIN1_OBJ;
    REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR;
    REG_BLDCNT = BLDCNT_EFFECT_DARKEN | BLDCNT_TGT1_BG0 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD;
    REG_BLDALPHA = 0;
    REG_BLDY = 7;

    switch (gSaveFileStatus)
    {
        case SAVE_STATUS_OK:
            if (IsMysteryEventEnabled() == TRUE)
                gTasks[taskId].tMenuType = HAS_MYSTERY_EVENTS;
            else
                gTasks[taskId].tMenuType = HAS_SAVED_GAME;
            gTasks[taskId].func = Task_MainMenuCheckBattery;
            break;
        case SAVE_STATUS_CORRUPT:
            Menu_DrawStdWindowFrame(2, 14, 27, 19);
            MenuPrintMessage(gText_SaveFileErased, 3, 15);
            REG_WIN0H = WIN_RANGE(17, 223);
            REG_WIN0V = WIN_RANGE(113, DISPLAY_HEIGHT - 1);
            gTasks[taskId].tMenuType = HAS_NO_SAVED_GAME;
            gTasks[taskId].func = Task_WaitForSaveFileErrorWindow;
            break;
        case SAVE_STATUS_ERROR:
            Menu_DrawStdWindowFrame(2, 14, 27, 19);
            MenuPrintMessage(gText_SaveFileCorrupted, 3, 15);
            REG_WIN0H = WIN_RANGE(17, 223);
            REG_WIN0V = WIN_RANGE(113, DISPLAY_HEIGHT - 1);
            gTasks[taskId].tMenuType = HAS_SAVED_GAME;
            gTasks[taskId].func = Task_WaitForSaveFileErrorWindow;

            if (IsMysteryEventEnabled() == TRUE)
                gTasks[taskId].tMenuType = HAS_MYSTERY_EVENTS;
            else
                gTasks[taskId].tMenuType = HAS_SAVED_GAME;
            break;
        case SAVE_STATUS_EMPTY:
        default:
            gTasks[taskId].tMenuType = HAS_NO_SAVED_GAME;
            gTasks[taskId].func = Task_MainMenuCheckBattery;
            break;
        case SAVE_STATUS_NO_FLASH:
            Menu_DrawStdWindowFrame(2, 14, 27, 19);
            MenuPrintMessage(gBoardNotInstalledMessage, 3, 15);
            REG_WIN0H = WIN_RANGE(17, 223);
            REG_WIN0V = WIN_RANGE(113, DISPLAY_HEIGHT - 1);
            gTasks[taskId].tMenuType = HAS_NO_SAVED_GAME;
            gTasks[taskId].func = Task_WaitForSaveFileErrorWindow;
            return;
    }
}

static void Task_WaitForSaveFileErrorWindow(u8 taskId)
{
    if (Menu_UpdateWindowText())
    {
        if (JOY_NEW(A_BUTTON))
        {
            Menu_EraseWindowRect(2, 14, 27, 19);
            gTasks[taskId].func = Task_MainMenuCheckBattery;
        }
    }
}

static void Task_MainMenuCheckBattery(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        REG_WIN0H = 0;
        REG_WIN0V = 0;
        REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_OBJ | WININ_WIN1_BG0 | WININ_WIN1_OBJ;
        REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR;
        REG_BLDCNT = BLDCNT_EFFECT_DARKEN | BLDCNT_TGT1_BG0 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD;
        REG_BLDALPHA = 0;
        REG_BLDY = 7;

        if (!(RtcGetErrorStatus() & RTC_ERR_FLAG_MASK))
        {
            gTasks[taskId].func = Task_DisplayMainMenu;
        }
        else
        {
            Menu_DrawStdWindowFrame(2, 14, 27, 19);
            MenuPrintMessage(gText_BatteryRunDry, 3, 15);
            REG_WIN0H = WIN_RANGE(17, 223);
            REG_WIN0V = WIN_RANGE(113, DISPLAY_HEIGHT - 1);
            gTasks[taskId].func = Task_WaitForBatteryDryErrorWindow;
        }
    }
}

static void Task_WaitForBatteryDryErrorWindow(u8 taskId)
{
    if (Menu_UpdateWindowText())
    {
        if (JOY_NEW(A_BUTTON))
        {
            Menu_EraseWindowRect(2, 14, 27, 19);
            gTasks[taskId].func = Task_DisplayMainMenu;
        }
    }
}

static void Task_DisplayMainMenu(u8 taskId)
{
    u16 palette;

    if (!gPaletteFade.active)
    {
        REG_WIN0H = 0;
        REG_WIN0V = 0;
        REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_OBJ | WININ_WIN1_BG0 | WININ_WIN1_OBJ;
        REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR;
        REG_BLDCNT = BLDCNT_EFFECT_DARKEN | BLDCNT_TGT1_BG0 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD;
        REG_BLDALPHA = 0;
        REG_BLDY = 7;

        palette = RGB_BLACK;
        LoadPalette(&palette, BG_PLTT_ID(15) + 14, PLTT_SIZEOF(1));

        if (gSaveBlock2.playerGender == MALE)
        {
            palette = RGB(4, 16, 31);
            LoadPalette(&palette, BG_PLTT_ID(15) + 1, PLTT_SIZEOF(1));
        }
        else
        {
            palette = RGB(31, 3, 21);
            LoadPalette(&palette, BG_PLTT_ID(15) + 1, PLTT_SIZEOF(1));
        }

        switch (gTasks[taskId].tMenuType)
        {
            case HAS_NO_SAVED_GAME:
            default:
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN0 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN0 + MENU_HEIGHT_WIN0);
                PrintMainMenuItem(gText_MainMenuNewGame, MENU_LEFT, MENU_TOP_WIN0);
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN1 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN1 + MENU_HEIGHT_WIN1);
                PrintMainMenuItem(gText_MainMenuOption, MENU_LEFT, MENU_TOP_WIN1);
                break;
            case HAS_SAVED_GAME:
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN2 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN2 + MENU_HEIGHT_WIN2);
                PrintMainMenuItem(gText_MainMenuContinue, MENU_LEFT, MENU_TOP_WIN2);
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN3 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN3 + MENU_HEIGHT_WIN3);
                PrintMainMenuItem(gText_MainMenuNewGame, MENU_LEFT, MENU_TOP_WIN3);
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN4 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN4 + MENU_HEIGHT_WIN4);
                PrintMainMenuItem(gText_MainMenuOption, MENU_LEFT, MENU_TOP_WIN4);
                MainMenu_FormatSavegameText();
                break;
            case HAS_MYSTERY_EVENTS:
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN2 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN2 + MENU_HEIGHT_WIN2);
                PrintMainMenuItem(gText_MainMenuContinue, MENU_LEFT, MENU_TOP_WIN2);
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN3 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN3 + MENU_HEIGHT_WIN3);
                PrintMainMenuItem(gText_MainMenuNewGame, MENU_LEFT, MENU_TOP_WIN3);
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN4 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN4 + MENU_HEIGHT_WIN4);
                PrintMainMenuItem(gText_MainMenuMysteryEvents, MENU_LEFT, MENU_TOP_WIN4);
                Menu_DrawStdWindowFrame(MENU_LEFT - 1, MENU_TOP_WIN5 - 1, MENU_LEFT + MENU_WIDTH, MENU_TOP_WIN5 + MENU_HEIGHT_WIN5);
                PrintMainMenuItem(gText_MainMenuOption, MENU_LEFT, MENU_TOP_WIN5);
                MainMenu_FormatSavegameText();
                break;
        }
        gTasks[taskId].func = Task_HighlightSelectedMainMenuItem;
    }
}

static void Task_HighlightSelectedMainMenuItem(u8 taskId)
{
    HighlightSelectedMainMenuItem(gTasks[taskId].tMenuType, gTasks[taskId].tCurrItem);
    gTasks[taskId].func = Task_HandleMainMenuInput;
}

static bool8 HandleMainMenuInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
        gTasks[taskId].func = Task_HandleMainMenuAPressed;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_WHITEALPHA);
        REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
        REG_WIN0V = WIN_RANGE(0, DISPLAY_HEIGHT);
        gTasks[taskId].func = Task_HandleMainMenuBPressed;
    }
    else
    {
        s32 menuItemCount;

        switch (gTasks[taskId].tMenuType)
        {
            case HAS_NO_SAVED_GAME:
            default:
                menuItemCount = 2;
                break;
            case HAS_SAVED_GAME:
                menuItemCount = 3;
                break;
            case HAS_MYSTERY_EVENTS:
                menuItemCount = 4;
                break;
        }

        if (JOY_NEW(DPAD_UP))
        {
            if (gTasks[taskId].tCurrItem > 0)
            {
                gTasks[taskId].tCurrItem--;
                return TRUE;
            }
        }
        if (JOY_NEW(DPAD_DOWN))
        {
            if (gTasks[taskId].tCurrItem < menuItemCount - 1)
            {
                gTasks[taskId].tCurrItem++;
                return TRUE;
            }
        }
    }
    return FALSE;
}

static void Task_HandleMainMenuInput(u8 taskId)
{
    bool8 currentMenuItemChanged = HandleMainMenuInput(taskId);
    if (currentMenuItemChanged)
        gTasks[taskId].func = Task_HighlightSelectedMainMenuItem;
}

static void Task_HandleMainMenuAPressed(u8 taskId)
{
    u8 action;

    if (gPaletteFade.active)
        return;

    switch (gTasks[taskId].tMenuType)
    {
        case HAS_NO_SAVED_GAME:
        default:
            switch (gTasks[taskId].tCurrItem)
            {
                case 0:
                default:
                    action = ACTION_NEW_GAME;
                    break;
                case 1:
                    action = ACTION_OPTION;
                    break;
            }
            break;
        case HAS_SAVED_GAME:
            switch (gTasks[taskId].tCurrItem)
            {
                case 0:
                default:
                    action = ACTION_CONTINUE;
                    break;
                case 1:
                    action = ACTION_NEW_GAME;
                    break;
                case 2:
                    action = ACTION_OPTION;
                    break;
            }
            break;
        case HAS_MYSTERY_EVENTS:
            switch (gTasks[taskId].tCurrItem)
            {
                case 0:
                default:
                    action = ACTION_CONTINUE;
                    break;
                case 1:
                    action = ACTION_NEW_GAME;
                    break;
                case 2:
                    action = ACTION_MYSTERY_EVENTS;
                    break;
                case 3:
                    action = ACTION_OPTION;
                    break;
            }
            break;
    }

    switch ((int)action)
    {
        case ACTION_NEW_GAME:
        default:
            gPlttBufferUnfaded[0] = RGB_BLACK;
            gPlttBufferFaded[0] = RGB_BLACK;
            gTasks[taskId].func = Task_NewGameBirchSpeech_Init;
            break;
        case ACTION_CONTINUE:
            gPlttBufferUnfaded[0] = RGB_BLACK;
            gPlttBufferFaded[0] = RGB_BLACK;
            SetMainCallback2(CB2_ContinueSavedGame);
            DestroyTask(taskId);
            break;
        case ACTION_OPTION:
            gMain.savedCallback = CB2_ReinitMainMenu;
            SetMainCallback2(CB2_InitOptionMenu);
            DestroyTask(taskId);
            break;
        case ACTION_MYSTERY_EVENTS:
            SetMainCallback2(CB2_InitMysteryEventMenu);
            DestroyTask(taskId);
            break;
    }
}

static void Task_HandleMainMenuBPressed(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_InitTitleScreen);
        DestroyTask(taskId);
    }
}

#undef tMenuType
#undef tCurrItem

static void HighlightSelectedMainMenuItem(u8 menuType, u8 selectedMenuItem)
{
    REG_WIN0H = MENU_WIN_HCOORDS;

    switch (menuType)
    {
        case HAS_NO_SAVED_GAME:
        default:
            switch (selectedMenuItem)
            {
                case 0:
                default:
                    REG_WIN0V = MENU_WIN_VCOORDS(0);
                    break;
                case 1:
                    REG_WIN0V = MENU_WIN_VCOORDS(1);
                    break;
            }
            break;
        case HAS_SAVED_GAME:
            switch (selectedMenuItem)
            {
                case 0:
                default:
                    REG_WIN0V = MENU_WIN_VCOORDS(2);
                    break;
                case 1:
                    REG_WIN0V = MENU_WIN_VCOORDS(3);
                    break;
                case 2:
                    REG_WIN0V = MENU_WIN_VCOORDS(4);
                    break;
            }
            break;
        case HAS_MYSTERY_EVENTS:
            switch (selectedMenuItem)
            {
                case 0:
                default:
                    REG_WIN0V = MENU_WIN_VCOORDS(2);
                    break;
                case 1:
                    REG_WIN0V = MENU_WIN_VCOORDS(3);
                    break;
                case 2:
                    REG_WIN0V = MENU_WIN_VCOORDS(4);
                    break;
                case 3:
                    REG_WIN0V = MENU_WIN_VCOORDS(5);
                    break;
            }
            break;
    }
}

void PrintMainMenuItem(const u8 *text, u8 left, u8 top)
{
    u8 i;
    u8 buffer[32];

    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_COLOR;
    buffer[2] = 14;

    for (i = 0; i < 26; i++)
        buffer[3 + i] = text[i];

    buffer[29] = EOS;

    Menu_PrintText(buffer, left, top);
}

static void MainMenu_FormatSavegameText(void)
{
    MainMenu_FormatSavegamePlayer();
    MainMenu_FormatSavegamePokedex();
    MainMenu_FormatSavegameTime();
    MainMenu_FormatSavegameBadges();
}

static void MainMenu_FormatSavegamePlayer(void)
{
    Menu_PrintText(gText_ContinueMenuPlayer, 2, 3);
    Menu_PrintText(gSaveBlock2.playerName, 9, 3);
}

static void MainMenu_FormatSavegameTime(void)
{
    u8 playTime[16];
    u8 alignedPlayTime[32];

#if !GERMAN && !FRENCH
    Menu_PrintText(gText_Time, 16, 3);
    FormatPlayTime(playTime, gSaveBlock2.playTimeHours, gSaveBlock2.playTimeMinutes, TRUE);
    AlignStringInMenuWindow(alignedPlayTime, playTime, 48, 1);
    Menu_PrintText(alignedPlayTime, 22, 3);
#else
    Menu_PrintTextPixelCoords(gText_Time, 124, 24, TRUE);
    FormatPlayTime(playTime, gSaveBlock2.playTimeHours, gSaveBlock2.playTimeMinutes, TRUE);
    AlignStringInMenuWindow(alignedPlayTime, playTime, 40, 1);
    Menu_PrintText(alignedPlayTime, 23, 3);
#endif
}

static void MainMenu_FormatSavegamePokedex(void)
{
    u8 buffer[16];

    Menu_PrintText(gText_ContinueMenuPokedex, 2, 5);
    AlignInt1InMenuWindow(buffer, GetCaughtMonsCount(), 18, 0);
    Menu_PrintText(buffer, 9, 5);
}

static void MainMenu_FormatSavegameBadges(void)
{
    u8 buffer[16];

#if !GERMAN && !FRENCH
    Menu_PrintText(gText_ContinueMenuBadges, 16, 5);
#else
    Menu_PrintTextPixelCoords(gText_ContinueMenuBadges, 124, 40, TRUE);
#endif
    ConvertIntToDecimalStringSimple(buffer, GetBadgeCount());
    Menu_PrintTextPixelCoords(buffer, 205, 40, 1);
}

#define tPlayerSpriteId data[2]
#define tBG1HOFS data[4]
#define tIsDoneFadingSprites data[5]
#define tPlayerGender data[6]
#define tTimer data[7]
#define tBirchSpriteId data[8]
#define tAzurillSpriteId data[9]
#define tBrendanSpriteId data[10]
#define tMaySpriteId data[11]

static void Task_NewGameBirchSpeech_Init(u8 taskId)
{
    Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
    InitMenuWindow((struct WindowTemplate *)&gMenuTextWindowTemplate);
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WININ = 0;
    REG_WINOUT = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
    LZ77UnCompVram(sBirchSpeechShadowGfx, (void *)BG_VRAM);
    LZ77UnCompVram(sBirchSpeechBgMap, BG_SCREEN_ADDR(7));
    LoadPalette(sBirchSpeechBgPals, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);
    LoadPalette(sBirchSpeechBgGradientPal + 8, BG_PLTT_ID(0) + 1, PLTT_SIZEOF(8));
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    AddBirchSpeechObjects(taskId);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    REG_BG1CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP;
    gTasks[taskId].tBG1HOFS = 0;
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitToShowBirch;
    gTasks[taskId].tPlayerSpriteId = SPRITE_NONE;
    gTasks[taskId].data[3] = 0xFF;
    gTasks[taskId].tTimer = 0xD8;  //Wait 3.6 seconds (216 frames) before starting speech

    PlayBGM(MUS_ROUTE122);
}

static void Task_NewGameBirchSpeech_WaitToShowBirch(u8 taskId)
{
    if (gTasks[taskId].tTimer != 0)
    {
        gTasks[taskId].tTimer--;
    }
    else
    {
        //Initialize Birch sprite
        u8 spriteId = gTasks[taskId].tBirchSpriteId;

        gSprites[spriteId].x = 136;
        gSprites[spriteId].y = 60;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 10);
        NewGameBirchSpeech_StartFadePlatformOut(taskId, 20);
        gTasks[taskId].tTimer = 80;
        gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome;
    }
}

static void Task_NewGameBirchSpeech_WaitForSpriteFadeInWelcome(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        if (gTasks[taskId].tTimer)
        {
            gTasks[taskId].tTimer--;
        }
        else
        {
            Menu_DrawStdWindowFrame(2, 13, 27, 18);
            //"Hi! Sorry to keep you waiting...
            //...But everyone calls me the POKEMON PROFESSOR."
            MenuPrintMessage(gText_Birch_Welcome, 3, 14);
            gTasks[taskId].func = Task_NewGameBirchSpeech_ThisIsAPokemon;
        }
    }
}

static void Task_NewGameBirchSpeech_ThisIsAPokemon(u8 taskId)
{
    if (!gPaletteFade.active && BirchSpeechUpdateWindowText())
    {
        gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForPokemonText;
        //"This is what we call a POKEMON."
        MenuPrintMessage(gText_ThisIsAPokemon, 3, 14);
    }
}

static void Task_NewGameBirchSpeech_WaitForPokemonText(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
        gTasks[taskId].func = Task_NewGameBirchSpeech_InitPokeBall;
}

static void Task_NewGameBirchSpeech_InitPokeBall(u8 taskId)
{
    u8 spriteId = gTasks[taskId].tAzurillSpriteId;

    gSprites[spriteId].x = 104;
    gSprites[spriteId].y = 72;
    gSprites[spriteId].invisible = FALSE;
    gSprites[spriteId].data[0] = 0;
    CreatePokeballSpriteToReleaseMon(spriteId, gSprites[spriteId].oam.paletteNum, 0x70, 0x3A, 0, 0, 0x20, PALETTES_BG);
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForAzurill;
    gTasks[taskId].tTimer = 0;
}

static void Task_NewGameBirchSpeech_WaitForAzurill(u8 taskId)
{
    if (IsCryFinished())
    {
        //Go on to next sentence after frame 95
        if (gTasks[taskId].tTimer > 95)
        {
            Menu_SetText(gSystemText_NewPara);
            gTasks[taskId].func = Task_NewGameBirchSpeech_MainSpeech;
        }
    }

    if (gTasks[taskId].tTimer < 16384)
    {
        gTasks[taskId].tTimer++;
        //Play Azurill cry at frame 32
        if (gTasks[taskId].tTimer == 32)
            PlayCry_Normal(SPECIES_AZURILL, 0);
    }
}

static void Task_NewGameBirchSpeech_MainSpeech(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
    {
        //"This world is widely inhabited by POKEMON...
        //...That's what I do."
        MenuPrintMessage(gText_Birch_MainSpeech, 3, 14);
        gTasks[taskId].func = Task_NewGameBirchSpeech_AndYouAre;
    }
}

static void Task_NewGameBirchSpeech_AndYouAre(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
    {
        Menu_DrawStdWindowFrame(2, 13, 27, 18);
        //"And you are?"
        MenuPrintMessage(gText_Birch_AndYouAre, 3, 14);
        gTasks[taskId].func = Task_NewGameBirchSpeech_StartBirchAzurillPlatformFade;
    }
}

static void Task_NewGameBirchSpeech_StartBirchAzurillPlatformFade(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
    {
        gSprites[gTasks[taskId].tBirchSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        gSprites[gTasks[taskId].tAzurillSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
        gTasks[taskId].tTimer = 64;
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlidePlatformAway;
    }
}

//Slide platform away to the right
static void Task_NewGameBirchSpeech_SlidePlatformAway(u8 taskId)
{
    if (gTasks[taskId].tBG1HOFS != -60)
    {
        gTasks[taskId].tBG1HOFS -= 2;
        REG_BG1HOFS = gTasks[taskId].tBG1HOFS;
    }
    else
    {
        gTasks[taskId].tBG1HOFS = -60;
        gTasks[taskId].func = Task_NewGameBirchSpeech_StartPlayerFadeIn;
    }
}

static void Task_NewGameBirchSpeech_StartPlayerFadeIn(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        //Hide Birch and Azurill
        gSprites[gTasks[taskId].tBirchSpriteId].invisible = TRUE;
        gSprites[gTasks[taskId].tAzurillSpriteId].invisible = TRUE;

        if (gTasks[taskId].tTimer)
        {
            gTasks[taskId].tTimer--;
        }
        else
        {
            //Initialize Brendan sprite
            u8 spriteId = gTasks[taskId].tBrendanSpriteId;

            gSprites[spriteId].x = 180;
            gSprites[spriteId].y = 60;
            gSprites[spriteId].invisible = FALSE;
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            gTasks[taskId].tPlayerSpriteId = spriteId;
            gTasks[taskId].tPlayerGender = MALE;
            NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 2);
            NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
            gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForPlayerFadeIn;
        }
    }
}

static void Task_NewGameBirchSpeech_WaitForPlayerFadeIn(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        gSprites[gTasks[taskId].tPlayerSpriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
        gTasks[taskId].func = Task_NewGameBirchSpeech_BoyOrGirl;
    }
}

static void Task_NewGameBirchSpeech_BoyOrGirl(u8 taskId)
{
    Menu_DrawStdWindowFrame(2, 13, 27, 18);
    //"Are you a boy? Or are you a girl?"
    MenuPrintMessage(gText_Birch_BoyOrGirl, 3, 14);
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitToShowGenderMenu;
}

static void Task_NewGameBirchSpeech_WaitToShowGenderMenu(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
    {
        NewGameBirchSpeech_ShowGenderMenu(2, 4);
        gTasks[taskId].func = Task_NewGameBirchSpeech_ChooseGender;
    }
}

//Process gender menu
static void Task_NewGameBirchSpeech_ChooseGender(u8 taskId)
{
    u8 cursorPos;

    switch (NewGameBirchSpeech_ProcessGenderMenuInput())
    {
        case MALE:
            Menu_DestroyCursor();
            PlaySE(SE_SELECT);
            gSaveBlock2.playerGender = MALE;
            Menu_EraseWindowRect(2, 4, 8, 9);
            gTasks[taskId].func = Task_NewGameBirchSpeech_WhatsYourName;
            break;
        case FEMALE:
            Menu_DestroyCursor();
            PlaySE(SE_SELECT);
            gSaveBlock2.playerGender = FEMALE;
            Menu_EraseWindowRect(2, 4, 8, 9);
            gTasks[taskId].func = Task_NewGameBirchSpeech_WhatsYourName;
            break;
    }

    cursorPos = Menu_GetCursorPos();

    if (cursorPos != gTasks[taskId].tPlayerGender)
    {
        //Menu selection changed. Slide Brendan or May out and slide the other in
        gTasks[taskId].tPlayerGender = cursorPos;
        gSprites[gTasks[taskId].tPlayerSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 0);
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlideOutOldGenderSprite;
    }
}

//Slide old trainer sprite off right of screen
static void Task_NewGameBirchSpeech_SlideOutOldGenderSprite(u8 taskId)
{
    u8 spriteId = gTasks[taskId].tPlayerSpriteId;

    if (gTasks[taskId].tIsDoneFadingSprites == FALSE)
    {
        gSprites[spriteId].x += 4;     //Move sprite right
    }
    else
    {
        gSprites[spriteId].invisible = TRUE;

        //Set up new trainer sprite
        if (gTasks[taskId].tPlayerGender)
            spriteId = gTasks[taskId].tMaySpriteId;
        else
            spriteId = gTasks[taskId].tBrendanSpriteId;
        gSprites[spriteId].x = DISPLAY_WIDTH;
        gSprites[spriteId].y = 60;
        gSprites[spriteId].invisible = FALSE;
        gTasks[taskId].tPlayerSpriteId = spriteId;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 0);
        gTasks[taskId].func = Task_NewGameBirchSpeech_SlideInNewGenderSprite;
    }
}

//Slide new trainer sprite from right of screen
static void Task_NewGameBirchSpeech_SlideInNewGenderSprite(u8 taskId)
{
    u8 spriteId = gTasks[taskId].tPlayerSpriteId;

    if (gSprites[spriteId].x > 180)
    {
        gSprites[spriteId].x -= 4;     //Move sprite left
    }
    else
    {
        gSprites[spriteId].x = 180;
        if (gTasks[taskId].tIsDoneFadingSprites)
        {
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_NORMAL;
            gTasks[taskId].func = Task_NewGameBirchSpeech_ChooseGender; //Go back to gender menu
        }
    }
}

static void Task_NewGameBirchSpeech_WhatsYourName(u8 taskId)
{
    Menu_DrawStdWindowFrame(2, 13, 27, 18);
    //"All right. What's your name?"
    MenuPrintMessage(gText_Birch_WhatsYourName, 3, 14);
    gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint;
}

static void Task_NewGameBirchSpeech_WaitForWhatsYourNameToPrint(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
    {
        CreateNameMenu(2, 1);
        gTasks[taskId].func = Task_NewGameBirchSpeech_ProcessNameMenu;
    }
}

//Handle name menu selection
static void Task_NewGameBirchSpeech_ProcessNameMenu(u8 taskId)
{
    s8 selection = NameMenuProcessInput();

    switch (selection)
    {
        case 1:     //preset names
        case 2:
        case 3:
        case 4:
            Menu_DestroyCursor();
            PlaySE(SE_SELECT);
            Menu_EraseWindowRect(2, 1, 22, 12);
            NewGameBirchSpeech_SetDefaultPlayerName(selection);
            gTasks[taskId].func = Task_NewGameBirchSpeech_SoItsPlayerName;
            break;
        case 0:     //NEW NAME
            PlaySE(SE_SELECT);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_NewGameBirchSpeech_StartNamingScreen;
            break;
        case MENU_B_PRESSED:    //B button
            Menu_DestroyCursor();
            PlaySE(SE_SELECT);
            Menu_EraseWindowRect(2, 1, 22, 12);
            gTasks[taskId].func = Task_NewGameBirchSpeech_BoyOrGirl;     //Go back to gender menu
            break;
    }
}

//Open naming screen
static void Task_NewGameBirchSpeech_StartNamingScreen(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        NewGameBirchSpeech_SetDefaultPlayerName(1);
        DoNamingScreen(NAMING_SCREEN_PLAYER, gSaveBlock2.playerName, gSaveBlock2.playerGender, 0, 0, CB2_NewGameBirchSpeech_ReturnFromNamingScreen);
    }
}

static void Task_NewGameBirchSpeech_SoItsPlayerName(u8 taskId)
{
    Menu_DrawStdWindowFrame(2, 13, 27, 18);
    //"So it's (PLAYER)?"
    StringExpandPlaceholders(gStringVar4, gText_Birch_SoItsPlayer);
    MenuPrintMessage(gStringVar4, 3, 14);
    gTasks[taskId].func = Task_NewGameBirchSpeech_CreateNameYesNo;
}

static void Task_NewGameBirchSpeech_CreateNameYesNo(u8 taskId)
{
    if (BirchSpeechUpdateWindowText())
    {
        DisplayYesNoMenu(2, 1, 1);
        gTasks[taskId].func = Task_NewGameBirchSpeech_ProcessNameYesNoMenu;
    }
}

//Handle yes/no menu selection
static void Task_NewGameBirchSpeech_ProcessNameYesNoMenu(u8 taskId)
{
    switch (Menu_ProcessYesNoInputNoWrap())
    {
        case 0:     //YES
            PlaySE(SE_SELECT);
            Menu_EraseWindowRect(2, 1, 8, 7);
            gSprites[gTasks[taskId].tPlayerSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
            NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
            gTasks[taskId].func = Task_NewGameBirchSpeech_SlidePlatformAway2;     //Continue
            break;
        case MENU_B_PRESSED:    //B button
        case 1:     //NO
            PlaySE(SE_SELECT);
            Menu_EraseWindowRect(2, 1, 8, 7);
            gTasks[taskId].func = Task_NewGameBirchSpeech_BoyOrGirl;     //Go back to gender menu
            break;
    }
}

static void Task_NewGameBirchSpeech_SlidePlatformAway2(u8 taskId)
{
    if (gTasks[taskId].tBG1HOFS)
    {
        gTasks[taskId].tBG1HOFS += 2;
        REG_BG1HOFS = gTasks[taskId].tBG1HOFS;
    }
    else
    {
        gTasks[taskId].func = Task_NewGameBirchSpeech_ReshowBirchAzurill;
    }
}

static void Task_NewGameBirchSpeech_ReshowBirchAzurill(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        s16 spriteId;

        //Hide Brendan and May sprites
        spriteId = gTasks[taskId].tBrendanSpriteId;
        gSprites[spriteId].invisible = TRUE;
        spriteId = gTasks[taskId].tMaySpriteId;
        gSprites[spriteId].invisible = TRUE;

        //Fade in Birch and Azurill
        spriteId = (u8)gTasks[taskId].tBirchSpriteId;
        gSprites[spriteId].x = 136;
        gSprites[spriteId].y = 64;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        spriteId = (u8)gTasks[taskId].tAzurillSpriteId;
        gSprites[spriteId].x = 104;
        gSprites[spriteId].y = 72;
        gSprites[spriteId].invisible = FALSE;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
        NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 2);
        NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
        Menu_DrawStdWindowFrame(2, 13, 27, 18);
        StringExpandPlaceholders(gStringVar4, gText_Birch_YourePlayer);
        //"Ah, okay! You're (PLAYER) who's moving...
        //...I get it now!"
        MenuPrintMessage(gStringVar4, 3, 14);
        gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter;
    }
}

static void Task_NewGameBirchSpeech_WaitForSpriteFadeInAndTextPrinter(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        s16 spriteId;

        spriteId = gTasks[taskId].tBirchSpriteId;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_NORMAL;

        spriteId = gTasks[taskId].tAzurillSpriteId;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_NORMAL;

        if (BirchSpeechUpdateWindowText())
        {
            //Fade out Birch and Azurill
            spriteId = gTasks[taskId].tBirchSpriteId;
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            spriteId = gTasks[taskId].tAzurillSpriteId;
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;

            NewGameBirchSpeech_StartFadeOutTarget1InTarget2(taskId, 2);
            NewGameBirchSpeech_StartFadePlatformIn(taskId, 1);
            gTasks[taskId].tTimer = 64;
            gTasks[taskId].func = Task_NewGameBirchSpeech_AreYouReady;
        }
    }
}

static void Task_NewGameBirchSpeech_AreYouReady(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        s16 spriteId;

        //Hide Birch and Azurill
        spriteId = gTasks[taskId].tBirchSpriteId;
        gSprites[spriteId].invisible = TRUE;
        spriteId = gTasks[taskId].tAzurillSpriteId;
        gSprites[spriteId].invisible = TRUE;

        if (gTasks[taskId].tTimer)
        {
            gTasks[taskId].tTimer--;
        }
        else
        {
            u8 spriteId;

            //Fade in trainer and background
            if (gSaveBlock2.playerGender)
                spriteId = (u8)gTasks[taskId].tMaySpriteId;
            else
                spriteId = (u8)gTasks[taskId].tBrendanSpriteId;
            gSprites[spriteId].x = 120;
            gSprites[spriteId].y = 60;
            gSprites[spriteId].invisible = FALSE;
            gSprites[spriteId].oam.objMode = ST_OAM_OBJ_BLEND;
            gTasks[taskId].tPlayerSpriteId = spriteId;

            NewGameBirchSpeech_StartFadeInTarget1OutTarget2(taskId, 2);
            NewGameBirchSpeech_StartFadePlatformOut(taskId, 1);
            Menu_DrawStdWindowFrame(2, 13, 27, 18);
            MenuPrintMessage(gText_Birch_AreYouReady, 3, 14);
            gTasks[taskId].func = Task_NewGameBirchSpeech_ShrinkPlayer;
        }
    }
}

static void Task_NewGameBirchSpeech_ShrinkPlayer(u8 taskId)
{
    if (gTasks[taskId].tIsDoneFadingSprites)
    {
        s16 spriteId;

        spriteId = gTasks[taskId].tPlayerSpriteId;
        gSprites[spriteId].oam.objMode = ST_OAM_OBJ_NORMAL;

        if (BirchSpeechUpdateWindowText())
        {
            u8 spriteId;

            spriteId = gTasks[taskId].tPlayerSpriteId;
            gSprites[spriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
            gSprites[spriteId].affineAnims = sSpriteAffineAnimTable_PlayerShrink;
            InitSpriteAffineAnim(&gSprites[spriteId]);
            StartSpriteAffineAnim(&gSprites[spriteId], 0);
            gSprites[spriteId].callback = SpriteCB_MovePlayerDownWhileShrinking;
            BeginNormalPaletteFade(PALETTES_BG, 0, 0, 16, RGB_BLACK);
            FadeOutBGM(4);
            gTasks[taskId].func = Task_NewGameBirchSpeech_WaitForPlayerShrink;
        }
    }
}

static void Task_NewGameBirchSpeech_WaitForPlayerShrink(u8 taskId)
{
    u8 spriteId = gTasks[taskId].tPlayerSpriteId;

    if (gSprites[spriteId].affineAnimEnded)
        gTasks[taskId].func = Task_NewGameBirchSpeech_FadePlayerToWhite;
}

static void Task_NewGameBirchSpeech_FadePlayerToWhite(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        u8 spriteId = gTasks[taskId].tPlayerSpriteId;
        gSprites[spriteId].callback = SpriteCB_Null;
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON;
        BeginNormalPaletteFade(PALETTES_OBJECTS, 0, 0, 16, RGB_WHITEALPHA);
        gTasks[taskId].func = Task_NewGameBirchSpeech_Cleanup;
    }
}

static void Task_NewGameBirchSpeech_Cleanup(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        //We're finished setting up. Start the new game!
        SetMainCallback2(CB2_NewGame);
        DestroyTask(taskId);
    }
}

// Re-initializes graphics state after running the naming screen
// and continues the new game speech
static void CB2_NewGameBirchSpeech_ReturnFromNamingScreen(void)
{
    u8 taskId;
    u8 spriteId;

    SetVBlankCallback(NULL);

    REG_DISPCNT = 0;
    REG_BG2CNT = 0;
    REG_BG1CNT = 0;
    REG_BG0CNT = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;

    DmaFill16(3, 0, (void *)VRAM, VRAM_SIZE);
    DmaFill32(3, 0, (void *)OAM, OAM_SIZE);
    DmaFill16(3, 0, (void *)PLTT, PLTT_SIZE);

    ResetPaletteFade();

    LZ77UnCompVram(sBirchSpeechShadowGfx, (void *)BG_VRAM);
    LZ77UnCompVram(sBirchSpeechBgMap, BG_SCREEN_ADDR(7));

    LoadPalette(sBirchSpeechBgPals, BG_PLTT_ID(0), 2 * PLTT_SIZE_4BPP);

    ResetTasks();

    taskId = CreateTask(Task_NewGameBirchSpeech_SoItsPlayerName, 0);

    gTasks[taskId].tBG1HOFS = -60;
    ScanlineEffect_Stop();
    ResetSpriteData();
    FreeAllSpritePalettes();
    AddBirchSpeechObjects(taskId);

    Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
    InitMenuWindow((struct WindowTemplate *)&gMenuTextWindowTemplate);

    if (gSaveBlock2.playerGender != MALE)
    {
        gTasks[taskId].tPlayerGender = FEMALE;
        spriteId = gTasks[taskId].tMaySpriteId;
    }
    else
    {
        gTasks[taskId].tPlayerGender = MALE;
        spriteId = gTasks[taskId].tBrendanSpriteId;
    }
    gSprites[spriteId].x = 180;
    gSprites[spriteId].y = 60;
    gSprites[spriteId].invisible = FALSE;
    gTasks[taskId].tPlayerSpriteId = spriteId;

    REG_BG1HOFS = -60;

    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);

    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WININ = 0;
    REG_WINOUT = 0;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;

    IntrEnable(INTR_FLAG_VBLANK);
    SetVBlankCallback(VBlankCB_MainMenu);
    SetMainCallback2(CB2_MainMenu);
    REG_BG1CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP |
      DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
}

static void SpriteCB_Null(struct Sprite *sprite)
{
}

static void SpriteCB_MovePlayerDownWhileShrinking(struct Sprite *sprite)
{
    u32 y = (sprite->y << 16) + sprite->data[0] + 0xC000;
    sprite->y = y >> 16;
    sprite->data[0] = y;
}

u8 NewGameBirchSpeech_CreateAzurillSprite(u8 x, u8 y)
{
    DecompressPicFromTable_2(
        &gMonFrontPicTable[SPECIES_AZURILL],
        gMonFrontPicCoords[SPECIES_AZURILL].size,
        gMonFrontPicCoords[SPECIES_AZURILL].y_offset,
        gMonSpriteGfxPtrs[B_POSITION_PLAYER_LEFT],
        gMonSpriteGfxPtrs[B_POSITION_OPPONENT_LEFT],
        SPECIES_AZURILL);
    LoadCompressedSpritePalette(&gMonPaletteTable[SPECIES_AZURILL]);
    SetMultiuseSpriteTemplateToPokemon(SPECIES_AZURILL, B_POSITION_OPPONENT_LEFT);
    return CreateSprite(&gMultiuseSpriteTemplate, x, y, 0);
}

static void AddBirchSpeechObjects(u8 taskId)
{
    u8 spriteId;

    spriteId = AddNewGameBirchObject(136, 60, 1);
    gSprites[spriteId].callback = SpriteCB_Null;
    gSprites[spriteId].oam.priority = 0;
    gSprites[spriteId].invisible = TRUE;
    gTasks[taskId].tBirchSpriteId = spriteId;

    spriteId = NewGameBirchSpeech_CreateAzurillSprite(0x68, 0x48);
    gSprites[spriteId].callback = SpriteCB_Null;
    gSprites[spriteId].oam.priority = 0;
    gSprites[spriteId].invisible = TRUE;
    gTasks[taskId].tAzurillSpriteId = spriteId;

    //Create Brendan sprite
    spriteId = CreateTrainerSprite(TRAINER_PIC_RS_BRENDAN, 120, 60, 0, &gSharedMem[0]);
    gSprites[spriteId].callback = SpriteCB_Null;
    gSprites[spriteId].invisible = TRUE;
    gSprites[spriteId].oam.priority = 0;
    gTasks[taskId].tBrendanSpriteId = spriteId;

    //Create May sprite
    spriteId = CreateTrainerSprite(TRAINER_PIC_RS_MAY, 120, 60, 0, &gSharedMem[TRAINER_PIC_SIZE]);
    gSprites[spriteId].callback = SpriteCB_Null;
    gSprites[spriteId].invisible = TRUE;
    gSprites[spriteId].oam.priority = 0;
    gTasks[taskId].tMaySpriteId = spriteId;
}

#undef tPlayerSpriteId
#undef tBG1HOFS
//#undef tIsDoneFadingSprites
#undef tPlayerGender
#undef tTimer
#undef tBirchSpriteId
#undef tAzurillSpriteId
#undef tBrendanSpriteId
#undef tMaySpriteId


// Sprite Fade task

#define tMainTask data[0]
#define tAlphaCoeff1 data[1]
#define tAlphaCoeff2 data[2]
#define tDelay data[3]
#define tDelayTimer data[4]

static void Task_NewGameBirchSpeech_FadeOutTarget1InTarget2(u8 taskId)
{
    if (gTasks[taskId].tAlphaCoeff1 == 0)
    {
        gTasks[gTasks[taskId].tMainTask].tIsDoneFadingSprites = TRUE;
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tAlphaCoeff1--;
        gTasks[taskId].tAlphaCoeff2++;
        REG_BLDALPHA = gTasks[taskId].tAlphaCoeff1 + (gTasks[taskId].tAlphaCoeff2 * 256);
    }
}

//Launches a helper task to fade out sprites
static void NewGameBirchSpeech_StartFadeOutTarget1InTarget2(u8 taskId, u8 delay)
{
    u8 newTaskId;

    REG_BLDCNT = BLDCNT_TGT2_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT1_OBJ;
    REG_BLDALPHA = BLDALPHA_BLEND(16, 0);
    REG_BLDY = 0;
    gTasks[taskId].tIsDoneFadingSprites = FALSE;
    newTaskId = CreateTask(Task_NewGameBirchSpeech_FadeOutTarget1InTarget2, 0);

    gTasks[newTaskId].tMainTask = taskId;
    gTasks[newTaskId].tAlphaCoeff1 = 16;
    gTasks[newTaskId].tAlphaCoeff2 = 0;
    gTasks[newTaskId].tDelay = delay;
    gTasks[newTaskId].tDelayTimer = delay;
}

static void Task_NewGameBirchSpeech_FadeInTarget1OutTarget2(u8 taskId)
{
    if (gTasks[taskId].tAlphaCoeff1 == 16)
    {
        gTasks[gTasks[taskId].tMainTask].tIsDoneFadingSprites = TRUE;
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tAlphaCoeff1++;
        gTasks[taskId].tAlphaCoeff2--;
        REG_BLDALPHA = gTasks[taskId].tAlphaCoeff1 + (gTasks[taskId].tAlphaCoeff2 * 256);
    }
}

//Launches a helper task to fade in sprites
static void NewGameBirchSpeech_StartFadeInTarget1OutTarget2(u8 taskId, u8 delay)
{
    u8 newTaskId;

    REG_BLDCNT = BLDCNT_TGT2_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT1_OBJ;
    REG_BLDALPHA = BLDALPHA_BLEND(0, 16);
    REG_BLDY = 0;
    gTasks[taskId].tIsDoneFadingSprites = FALSE;
    newTaskId = CreateTask(Task_NewGameBirchSpeech_FadeInTarget1OutTarget2, 0);

    gTasks[newTaskId].tMainTask = taskId;
    gTasks[newTaskId].tAlphaCoeff1 = 0;
    gTasks[newTaskId].tAlphaCoeff2 = 16;
    gTasks[newTaskId].tDelay = delay;
    gTasks[newTaskId].tDelayTimer = delay;
}

#undef tMainTask
#undef tAlphaCoeff1
#undef tAlphaCoeff2
#undef tDelay
#undef tDelayTimer

#undef tIsDoneFadingSprites

// Background fade task

#define tMainTask data[0]
#define tPalIndex data[1]
#define tDelayBefore data[2]
#define tDelay data[3]
#define tDelayTimer data[4]

static void Task_NewGameBirchSpeech_FadePlatformIn(u8 taskId)
{
    if (gTasks[taskId].tDelayBefore)
    {
        gTasks[taskId].tDelayBefore--;
    }
    else if (gTasks[taskId].tPalIndex == 8)
    {
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tPalIndex++;
        LoadPalette(&sBirchSpeechBgGradientPal[gTasks[taskId].tPalIndex], BG_PLTT_ID(0) + 1, PLTT_SIZEOF(8));
    }
}

//Launches a helper task to fade out the background
static void NewGameBirchSpeech_StartFadePlatformIn(u8 taskId, u8 delay)
{
    u8 newTaskId = CreateTask(Task_NewGameBirchSpeech_FadePlatformIn, 0);
    gTasks[newTaskId].tMainTask = taskId;
    gTasks[newTaskId].tPalIndex = 0;
    gTasks[newTaskId].tDelayBefore = 8;
    gTasks[newTaskId].tDelay = delay;
    gTasks[newTaskId].tDelayTimer = delay;
}

static void Task_NewGameBirchSpeech_FadePlatformOut(u8 taskId)
{
    if (gTasks[taskId].tDelayBefore)
    {
        gTasks[taskId].tDelayBefore--;
    }
    else if (gTasks[taskId].tPalIndex == 0)
    {
        DestroyTask(taskId);
    }
    else if (gTasks[taskId].tDelayTimer)
    {
        gTasks[taskId].tDelayTimer--;
    }
    else
    {
        gTasks[taskId].tDelayTimer = gTasks[taskId].tDelay;
        gTasks[taskId].tPalIndex--;
        LoadPalette(&sBirchSpeechBgGradientPal[gTasks[taskId].tPalIndex], BG_PLTT_ID(0) + 1, PLTT_SIZEOF(8));
    }
}

//Launches a helper task to fade in the background
static void NewGameBirchSpeech_StartFadePlatformOut(u8 taskId, u8 delay)
{
    u8 newTaskId = CreateTask(Task_NewGameBirchSpeech_FadePlatformOut, 0);
    gTasks[newTaskId].tMainTask = taskId;
    gTasks[newTaskId].tPalIndex = 8;
    gTasks[newTaskId].tDelayBefore = 8;
    gTasks[newTaskId].tDelay = delay;
    gTasks[newTaskId].tDelayTimer = delay;
}

#undef tMainTask
#undef tPalIndex
#undef tDelayBefore
#undef tDelay
#undef tDelayTimer

static void NewGameBirchSpeech_ShowGenderMenu(u8 left, u8 top)
{
    u8 menuLeft, menuTop;
    Menu_DrawStdWindowFrame(left, top, left + 6, top + 5);
    menuLeft = left + 1;
    menuTop = top + 1;
    PrintMenuActionTextsAtPos(menuLeft, menuTop, ARRAY_COUNT(sMenuActions_Gender), sMenuActions_Gender);
    InitMenu(0, menuLeft, menuTop, ARRAY_COUNT(sMenuActions_Gender), 0, 5);
}

static s8 NewGameBirchSpeech_ProcessGenderMenuInput(void)
{
    return Menu_ProcessInputNoWrap();
}

static void CreateNameMenu(u8 left, u8 top)
{
    Menu_DrawStdWindowFrame(left, top, left + 10, top + 11);

    if (gSaveBlock2.playerGender == MALE)
        PrintMenuActionTextsAtPos(left + 1, top + 1, ARRAY_COUNT(sMalePresetNames), sMalePresetNames);
    else
        PrintMenuActionTextsAtPos(left + 1, top + 1, ARRAY_COUNT(sFemalePresetNames), sFemalePresetNames);

    InitMenu(0, left + 1, top + 1, ARRAY_COUNT(sMalePresetNames), 0, 9);
}

static s8 NameMenuProcessInput(void)
{
    return Menu_ProcessInput();
}

static void NewGameBirchSpeech_SetDefaultPlayerName(u8 nameId)
{
    u8 i;
    const u8 *name;

    if (gSaveBlock2.playerGender == MALE)
        name = sMalePresetNames[nameId].text;
    else
        name = sFemalePresetNames[nameId].text;

    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
        gSaveBlock2.playerName[i] = name[i];

    gSaveBlock2.playerName[i] = EOS;
}
