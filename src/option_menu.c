#include "global.h"
#include "option_menu.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "gba/m4a_internal.h"
#include "constants/rgb.h"

// Task data
#define tMenuSelection data[0]
#define tTextSpeed data[1]
#define tBattleSceneOff data[2]
#define tBattleStyle data[3]
#define tSound data[4]
#define tButtonMode data[5]
#define tWindowFrameType data[6]

// Menu items
enum
{
    MENUITEM_TEXTSPEED,
    MENUITEM_BATTLESCENE,
    MENUITEM_BATTLESTYLE,
    MENUITEM_SOUND,
    MENUITEM_BUTTONMODE,
    MENUITEM_FRAMETYPE,
    MENUITEM_CANCEL,
};

#if SPANISH
#define OPTION_WINDOW_LEFT 1
#define OPTION_WINDOW_RIGHT 28
#define OPTION_LABEL_LEFT 3
#define OPTION_CHOICE_LEFT 112
#else
#define OPTION_WINDOW_LEFT 2
#define OPTION_WINDOW_RIGHT 27
#define OPTION_LABEL_LEFT 4
#define OPTION_CHOICE_LEFT 120
#endif

// Ruby draws choices in screen coordinates, starting at pixel 40.
#define YPOS_TEXTSPEED    (MENUITEM_TEXTSPEED * 16 + 40)
#define YPOS_BATTLESCENE  (MENUITEM_BATTLESCENE * 16 + 40)
#define YPOS_BATTLESTYLE  (MENUITEM_BATTLESTYLE * 16 + 40)
#define YPOS_SOUND        (MENUITEM_SOUND * 16 + 40)
#define YPOS_BUTTONMODE   (MENUITEM_BUTTONMODE * 16 + 40)
#define YPOS_FRAMETYPE    (MENUITEM_FRAMETYPE * 16 + 40)
#define YPOS_CANCEL       (MENUITEM_CANCEL * 16 + 40)

static void Task_OptionMenuFadeIn(u8 taskId);
static void Task_OptionMenuProcessInput(u8 taskId);
static void Task_OptionMenuSave(u8 taskId);
static void Task_OptionMenuFadeOut(u8 taskId);
static void HighlightOptionMenuItem(u8 selection);
static u8 TextSpeed_ProcessInput(u8 selection);
static void TextSpeed_DrawChoices(u8 selection);
static u8 BattleScene_ProcessInput(u8 selection);
static void BattleScene_DrawChoices(u8 selection);
static u8 BattleStyle_ProcessInput(u8 selection);
static void BattleStyle_DrawChoices(u8 selection);
static u8 Sound_ProcessInput(u8 selection);
static void Sound_DrawChoices(u8 selection);
static u8 FrameType_ProcessInput(u8 selection);
static void FrameType_DrawChoices(u8 selection);
static u8 ButtonMode_ProcessInput(u8 selection);
static void ButtonMode_DrawChoices(u8 selection);

static const u16 sOptionMenuText_Pal[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");
// Ruby copies the equals sign to VRAM during option menu initialization.
static const u8 ALIGNED(2) sEqualSignGfx[] = INCGFX_U8("graphics/interface/option_menu_equals_sign.png", ".4bpp");

static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitOptionMenu(void)
{
    switch (gMain.state)
    {
    default:
    case 0:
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
        DmaClearLarge16(3, (void *)(VRAM), VRAM_SIZE, 0x1000);
        DmaClear32(3, OAM, OAM_SIZE);
        DmaClear16(3, PLTT, PLTT_SIZE);
        gMain.state++;
        break;
    case 1:
        ResetPaletteFade();
        ScanlineEffect_Stop();
        ResetTasks();
        ResetSpriteData();
        gMain.state++;
        break;
    case 2:
        Text_LoadWindowTemplate(&gHallOfFameAndOptionsWindowTemplate);
        gMain.state++;
        break;
    case 3:
        MultistepInitMenuWindowBegin(&gHallOfFameAndOptionsWindowTemplate);
        gMain.state++;
        break;
    case 4:
        if (!MultistepInitMenuWindowContinue())
            return;
        gMain.state++;
        break;
    case 5:
        LoadPalette(sOptionMenuText_Pal, BG_PLTT_ID(8), sizeof(sOptionMenuText_Pal));
        CpuCopy16(sEqualSignGfx, (void *)(VRAM + 0xBEE0), sizeof(sEqualSignGfx));
        gMain.state++;
        break;
    case 6:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        gMain.state++;
        break;
    case 7:
    {
        u16 savedIme;

        REG_WIN0H = 0;
        REG_WIN0V = 0;
        REG_WIN1H = 0;
        REG_WIN1V = 0;
        REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_OBJ | WININ_WIN1_BG0 | WININ_WIN1_OBJ;
        REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_OBJ | WINOUT_WIN01_CLR;
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
        REG_BLDALPHA = 0;
        REG_BLDY = 7;
        savedIme = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
        REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
        SetVBlankCallback(VBlankCB);
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON |
          DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        gMain.state++;
        break;
    }
    case 8:
    {
        u8 taskId = CreateTask(Task_OptionMenuFadeIn, 0);

        gTasks[taskId].tMenuSelection = 0;
        gTasks[taskId].tTextSpeed = gSaveBlock2.optionsTextSpeed;
        gTasks[taskId].tBattleSceneOff = gSaveBlock2.optionsBattleSceneOff;
        gTasks[taskId].tBattleStyle = gSaveBlock2.optionsBattleStyle;
        gTasks[taskId].tSound = gSaveBlock2.optionsSound;
        gTasks[taskId].tButtonMode = gSaveBlock2.optionsButtonMode;
        gTasks[taskId].tWindowFrameType = gSaveBlock2.optionsWindowFrameType;

        // Draw title window frame
        Menu_DrawStdWindowFrame(OPTION_WINDOW_LEFT, 0, OPTION_WINDOW_RIGHT, 3);

        // Draw options list window frame
        Menu_DrawStdWindowFrame(OPTION_WINDOW_LEFT, 4, OPTION_WINDOW_RIGHT, 19);

        Menu_PrintText(gText_Option,  OPTION_LABEL_LEFT,  1);

        Menu_PrintText(gText_TextSpeed, OPTION_LABEL_LEFT, YPOS_TEXTSPEED / TILE_HEIGHT);
        Menu_PrintText(gText_BattleScene, OPTION_LABEL_LEFT, YPOS_BATTLESCENE / TILE_HEIGHT);
        Menu_PrintText(gText_BattleStyle, OPTION_LABEL_LEFT, YPOS_BATTLESTYLE / TILE_HEIGHT);
        Menu_PrintText(gText_Sound, OPTION_LABEL_LEFT, YPOS_SOUND / TILE_HEIGHT);
        Menu_PrintText(gText_ButtonMode, OPTION_LABEL_LEFT, YPOS_BUTTONMODE / TILE_HEIGHT);
        Menu_PrintText(gText_Frame, OPTION_LABEL_LEFT, YPOS_FRAMETYPE / TILE_HEIGHT);
        Menu_PrintText(gText_OptionMenuCancel, OPTION_LABEL_LEFT, YPOS_CANCEL / TILE_HEIGHT);

        TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
        BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
        BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
        Sound_DrawChoices(gTasks[taskId].tSound);
        ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
        FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);

        REG_WIN0H = WIN_RANGE(LANG_VAL(17, 17, 17, 8, 17), LANG_VAL(223, 223, 223, 232, 223));
        REG_WIN0V = WIN_RANGE(1, 31);

        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
        gMain.state++;
        break;
    }
    case 9:
        SetMainCallback2(MainCB2);
        return;
    }
}

static void Task_OptionMenuFadeIn(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_OptionMenuProcessInput;
}

static void Task_OptionMenuProcessInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        if (gTasks[taskId].tMenuSelection == MENUITEM_CANCEL)
            gTasks[taskId].func = Task_OptionMenuSave;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_OptionMenuSave;
    }
    else if (JOY_NEW(DPAD_UP))
    {
        if (gTasks[taskId].tMenuSelection > 0)
            gTasks[taskId].tMenuSelection--;
        else
            gTasks[taskId].tMenuSelection = MENUITEM_CANCEL;
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        if (gTasks[taskId].tMenuSelection < MENUITEM_CANCEL)
            gTasks[taskId].tMenuSelection++;
        else
            gTasks[taskId].tMenuSelection = 0;
        HighlightOptionMenuItem(gTasks[taskId].tMenuSelection);
    }
    else
    {
        switch (gTasks[taskId].tMenuSelection)
        {
        case MENUITEM_TEXTSPEED:
            gTasks[taskId].tTextSpeed = TextSpeed_ProcessInput(gTasks[taskId].tTextSpeed);
            TextSpeed_DrawChoices(gTasks[taskId].tTextSpeed);
            break;
        case MENUITEM_BATTLESCENE:
            gTasks[taskId].tBattleSceneOff = BattleScene_ProcessInput(gTasks[taskId].tBattleSceneOff);
            BattleScene_DrawChoices(gTasks[taskId].tBattleSceneOff);
            break;
        case MENUITEM_BATTLESTYLE:
            gTasks[taskId].tBattleStyle = BattleStyle_ProcessInput(gTasks[taskId].tBattleStyle);
            BattleStyle_DrawChoices(gTasks[taskId].tBattleStyle);
            break;
        case MENUITEM_SOUND:
            gTasks[taskId].tSound = Sound_ProcessInput(gTasks[taskId].tSound);
            Sound_DrawChoices(gTasks[taskId].tSound);
            break;
        case MENUITEM_BUTTONMODE:
            gTasks[taskId].tButtonMode = ButtonMode_ProcessInput(gTasks[taskId].tButtonMode);
            ButtonMode_DrawChoices(gTasks[taskId].tButtonMode);
            break;
        case MENUITEM_FRAMETYPE:
            gTasks[taskId].tWindowFrameType = FrameType_ProcessInput(gTasks[taskId].tWindowFrameType);
            FrameType_DrawChoices(gTasks[taskId].tWindowFrameType);
            break;
        default:
            return;
        }
    }
}

static void Task_OptionMenuSave(u8 taskId)
{
    gSaveBlock2.optionsTextSpeed = gTasks[taskId].tTextSpeed;
    gSaveBlock2.optionsBattleSceneOff = gTasks[taskId].tBattleSceneOff;
    gSaveBlock2.optionsBattleStyle = gTasks[taskId].tBattleStyle;
    gSaveBlock2.optionsSound = gTasks[taskId].tSound;
    gSaveBlock2.optionsButtonMode = gTasks[taskId].tButtonMode;
    gSaveBlock2.optionsWindowFrameType = gTasks[taskId].tWindowFrameType;

    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_OptionMenuFadeOut;
}

static void Task_OptionMenuFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        SetMainCallback2(gMain.savedCallback);
    }
}

// This version uses addition '+' instead of OR '|'.
#define WIN_RANGE_ADD(a, b) (((a) << 8) + (b))

static void HighlightOptionMenuItem(u8 index)
{
    REG_WIN1H = WIN_RANGE(LANG_VAL(24, 24, 24, 15, 24), LANG_VAL(215, 215, 215, 225, 215));
    REG_WIN1V = WIN_RANGE_ADD(index * 16 + 40, index * 16 + 56);
}

static void DrawOptionMenuChoice(const u8 *text, u8 x, u8 y, u8 style)
{
    u8 dst[16];
    u16 i;

    for (i = 0; *text != EOS && i < ARRAY_COUNT(dst) - 1; i++)
        dst[i] = *(text++);

    dst[2] = style;
    dst[i] = EOS;
    Menu_PrintTextPixelCoords(dst, x, y, 1);
}

static u8 TextSpeed_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_TEXT_SPEED_FAST)
            selection++;
        else
            selection = OPTIONS_TEXT_SPEED_SLOW;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != OPTIONS_TEXT_SPEED_SLOW)
            selection--;
        else
            selection = OPTIONS_TEXT_SPEED_FAST;
    }
    return selection;
}

#if ENGLISH
#define TEXTSPEED_SLOW_LEFT (120)
#define TEXTSPEED_MID_LEFT (155)
#define TEXTSPEED_FAST_LEFT (184)
#elif SPANISH
#define TEXTSPEED_SLOW_LEFT (112)
#define TEXTSPEED_MID_LEFT (149)
#define TEXTSPEED_FAST_LEFT (184)
#else
#define TEXTSPEED_SLOW_LEFT (120)
#define TEXTSPEED_MID_LEFT (161)
#define TEXTSPEED_FAST_LEFT (202)
#endif

static void TextSpeed_DrawChoices(u8 selection)
{
    u8 styles[3];

    styles[OPTIONS_TEXT_SPEED_SLOW] = 0xF;
    styles[OPTIONS_TEXT_SPEED_MID] = 0xF;
    styles[OPTIONS_TEXT_SPEED_FAST] = 0xF;
    styles[selection] = 0x8;

    DrawOptionMenuChoice(gText_TextSpeedSlow, TEXTSPEED_SLOW_LEFT, YPOS_TEXTSPEED, styles[OPTIONS_TEXT_SPEED_SLOW]);
    DrawOptionMenuChoice(gText_TextSpeedMid,  TEXTSPEED_MID_LEFT, YPOS_TEXTSPEED, styles[OPTIONS_TEXT_SPEED_MID]);
    DrawOptionMenuChoice(gText_TextSpeedFast, TEXTSPEED_FAST_LEFT, YPOS_TEXTSPEED, styles[OPTIONS_TEXT_SPEED_FAST]);
}

static u8 BattleScene_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
        selection ^= 1;
    return selection;
}

static void BattleScene_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[0] = 0xF;
    styles[1] = 0xF;
    styles[selection] = 0x8;

    DrawOptionMenuChoice(gText_BattleSceneOn,  OPTION_CHOICE_LEFT, YPOS_BATTLESCENE, styles[0]);
    DrawOptionMenuChoice(gText_BattleSceneOff, LANG_VAL(190, 190, 196, 172, 190), YPOS_BATTLESCENE, styles[1]);
}

static u8 BattleStyle_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
        selection ^= 1;
    return selection;
}

#if ENGLISH
#define BATTLESTYLE_SHIFT (120)
#define BATTLESTYLE_SET (190)
#elif FRENCH || SPANISH
#define BATTLESTYLE_SHIFT OPTION_CHOICE_LEFT
#define BATTLESTYLE_SET (172)
#else
#define BATTLESTYLE_SHIFT (120)
#define BATTLESTYLE_SET (178)
#endif

static void BattleStyle_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[OPTIONS_BATTLE_STYLE_SHIFT] = 0xF;
    styles[OPTIONS_BATTLE_STYLE_SET] = 0xF;
    styles[selection] = 0x8;

    DrawOptionMenuChoice(gText_BattleStyleShift, BATTLESTYLE_SHIFT, YPOS_BATTLESTYLE, styles[OPTIONS_BATTLE_STYLE_SHIFT]);
    DrawOptionMenuChoice(gText_BattleStyleSet,   BATTLESTYLE_SET, YPOS_BATTLESTYLE, styles[OPTIONS_BATTLE_STYLE_SET]);
}

static u8 Sound_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_LEFT | DPAD_RIGHT))
    {
        selection ^= 1;
        SetPokemonCryStereo(selection);
    }

    return selection;
}

static void Sound_DrawChoices(u8 selection)
{
    u8 styles[2];

    styles[OPTIONS_SOUND_MONO] = 0xF;
    styles[OPTIONS_SOUND_STEREO] = 0xF;
    styles[selection] = 0x8;

    DrawOptionMenuChoice(gText_SoundMono,   OPTION_CHOICE_LEFT, YPOS_SOUND, styles[OPTIONS_SOUND_MONO]);
    DrawOptionMenuChoice(gText_SoundStereo, 172, YPOS_SOUND, styles[OPTIONS_SOUND_STEREO]);
}

static u8 FrameType_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < WINDOW_FRAMES_COUNT - 1)
            selection++;
        else
            selection = 0;
        Menu_LoadStdFrameGraphicsOverrideStyle(selection);
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != 0)
            selection--;
        else
            selection = WINDOW_FRAMES_COUNT - 1;
        Menu_LoadStdFrameGraphicsOverrideStyle(selection);
    }
    return selection;
}

static void FrameType_DrawChoices(u8 selection)
{
#if ENGLISH
    u8 text[6];
    u8 n = selection + 1;
    u16 i;

    for (i = 0; gText_FrameTypeNumber[i] != EOS && i < (int)ARRAY_COUNT(text); i++)
        text[i] = gText_FrameTypeNumber[i];

    // Convert a number to decimal string
    if (n / 10 != 0)
    {
        text[i] = n / 10 + CHAR_0;
        i++;
        text[i] = n % 10 + CHAR_0;
        i++;
    }
    else
    {
        text[i] = n % 10 + CHAR_0;
        i++;
        text[i] = CHAR_SPACE;
        i++;
    }

    text[i] = EOS;
    Menu_PrintText(gText_FrameType, 15, YPOS_FRAMETYPE / TILE_HEIGHT);
    Menu_PrintText(text, 18, YPOS_FRAMETYPE / TILE_HEIGHT);
#else
    u8 text[16];
    u8 n = selection + 1;
    u8 *writePtr;

    StringCopy(text, gText_FrameType);
    writePtr = StringAppend(text, gText_FrameTypeNumber);

    if (n / 10 != 0)
    {
        *writePtr++ = n / 10 + CHAR_0;
        *writePtr++ = n % 10 + CHAR_0;
    }
    else
    {
        *writePtr++ = n % 10 + CHAR_0;
        *writePtr++ = CHAR_SPACE;
    }
    *writePtr = EOS;
#if SPANISH
    Menu_PrintTextPixelCoords(text, OPTION_CHOICE_LEFT, YPOS_FRAMETYPE, 1);
#else
    Menu_PrintText(text, 15, YPOS_FRAMETYPE / TILE_HEIGHT);
#endif
#endif
}

static u8 ButtonMode_ProcessInput(u8 selection)
{
    if (JOY_NEW(DPAD_RIGHT))
    {
        if (selection < OPTIONS_BUTTON_MODE_L_EQUALS_A)
            selection++;
        else
            selection = OPTIONS_BUTTON_MODE_NORMAL;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        if (selection != OPTIONS_BUTTON_MODE_NORMAL)
            selection--;
        else
            selection = OPTIONS_BUTTON_MODE_L_EQUALS_A;
    }
    return selection;
}

static void ButtonMode_DrawChoices(u8 selection)
{
    u8 styles[3];

    styles[OPTIONS_BUTTON_MODE_NORMAL] = 0xF;
    styles[OPTIONS_BUTTON_MODE_LR] = 0xF;
    styles[OPTIONS_BUTTON_MODE_L_EQUALS_A] = 0xF;
    styles[selection] = 0x8;

    DrawOptionMenuChoice(gText_ButtonTypeNormal, OPTION_CHOICE_LEFT, YPOS_BUTTONMODE, styles[OPTIONS_BUTTON_MODE_NORMAL]);
    DrawOptionMenuChoice(gText_ButtonTypeLR,     LANG_VAL(166, 166, 168, 167, 166), YPOS_BUTTONMODE, styles[OPTIONS_BUTTON_MODE_LR]);
    DrawOptionMenuChoice(gText_ButtonTypeLEqualsA,     LANG_VAL(188, 188, 188, 200, 188), YPOS_BUTTONMODE, styles[OPTIONS_BUTTON_MODE_L_EQUALS_A]);
}
