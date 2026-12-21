#include "global.h"
#include "constants/rgb.h"
#include "constants/characters.h"
#include "constants/event_object_movement.h"
#include "pokemon_storage_system.h"
#include "naming_screen.h"
#include "data.h"
#include "graphics.h"
#include "field_effect.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"

#include "task.h"
#include "text.h"
#include "trig.h"
#include "util.h"
#include "ewram.h"

enum
{
    INPUT_NONE,
    INPUT_DPAD_UP,
    INPUT_DPAD_DOWN,
    INPUT_DPAD_LEFT,
    INPUT_DPAD_RIGHT,
    INPUT_A_BUTTON,
    INPUT_B_BUTTON,
    INPUT_SELECT = 8,
    INPUT_START,
};

#define KBROW_COUNT 4
#if GERMAN || FRENCH
#define KBCOL_COUNT 9
#else
#define KBCOL_COUNT 8
#endif

enum
{
    GFXTAG_BACK_BUTTON,
    GFXTAG_OK_BUTTON,
    GFXTAG_PAGE_SWAP_FRAME,
    GFXTAG_PAGE_SWAP_BUTTON,
    GFXTAG_PAGE_SWAP_LOWER,
    GFXTAG_PAGE_SWAP_UPPER,
    GFXTAG_PAGE_SWAP_OTHERS,
    GFXTAG_CURSOR,
    GFXTAG_CURSOR_SQUISHED,
    GFXTAG_CURSOR_FILLED,
    GFXTAG_INPUT_ARROW,
    GFXTAG_UNDERSCORE,
};

enum
{
    PALTAG_MENU,
    PALTAG_PAGE_SWAP_LOWER,
    PALTAG_PAGE_SWAP_UPPER,
    PALTAG_PAGE_SWAP_OTHERS,
    PALTAG_PAGE_SWAP,
    PALTAG_CURSOR,
    PALTAG_BACK_BUTTON,
    PALTAG_OK_BUTTON = PALTAG_BACK_BUTTON,
};

enum
{
    BUTTON_PAGE,
    BUTTON_BACK,
    BUTTON_OK,
    BUTTON_COUNT,
};

struct NamingScreenTemplate
{
    u8 copyExistingString;
    u8 maxChars;
    u8 iconFunction;
    u8 addGenderIcon;
    u8 initialPage;
    u8 filler[3];
    const u8 *title;
};

struct NamingScreenData
{
 /*0x00*/ u8 state;
 /*0x01*/ u8 templateNum;
 /*0x02*/ u16 nameLeftOffset;
 /*0x04*/ u16 bg1vOffset;
 /*0x06*/ u16 bg2vOffset;
 /*0x08*/ u16 bg1Priority;
 /*0x0A*/ u16 bg2Priority;
 /*0x0C*/ u8 bgToReveal;
 /*0x0D*/ u8 bgToHide;
 /*0x0E*/ u8 currentPage;
 /*0x0F*/ u8 cursorSpriteId;
 /*0x10*/ u8 swapBtnFrameSpriteId;
 /*0x11*/ u8 textBuffer[0x10];
 /*0x21*/ u8 filler21[0x13];
 /*0x34*/ const struct NamingScreenTemplate *template;
 /*0x38*/ u8 *destBuffer;
 /*0x3C*/ u16 keyRepeatStartDelayCopy;
 /*0x3E*/ u16 speciesOrPlayerGender;
 /*0x40*/ u16 monGender;
 /*0x44*/ u32 monPersonality;
 /*0x48*/ MainCallback returnCallback;
};

enum
{
    KBPAGE_LETTERS_UPPER,
    KBPAGE_LETTERS_LOWER,
    KBPAGE_SYMBOLS,
    KBPAGE_COUNT,
};

enum
{
    STATE_FADE_IN,
    STATE_WAIT_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_MOVE_TO_OK_BUTTON,
    STATE_START_PAGE_SWAP,
    STATE_WAIT_PAGE_SWAP,
    STATE_PRESSED_OK,
    STATE_WAIT_SENT_TO_PC_MESSAGE,
    STATE_FADE_OUT,
    STATE_EXIT,
};

enum
{
    INPUT_STATE_DISABLED,
    INPUT_STATE_ENABLED,
};

static const u8 sPCIconOff_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_off.png", ".4bpp");
static const u8 sPCIconOn_Gfx[] = INCGFX_U8("graphics/naming_screen/pc_icon_on.png", ".4bpp");

static struct NamingScreenData *const sNamingScreen = &namingScreenData;

static const struct SubspriteTable sSubspriteTable_PageSwapFrame[];
static const struct SubspriteTable sSubspriteTable_PageSwapText[];
static const struct SubspriteTable sSubspriteTable_Button[];
static const struct SubspriteTable sSubspriteTable_PCIcon[];
static const struct SpriteTemplate sSpriteTemplate_PageSwapFrame;
static const struct SpriteTemplate sSpriteTemplate_PageSwapButton;
static const struct SpriteTemplate sSpriteTemplate_PageSwapText;
static const struct SpriteTemplate sSpriteTemplate_BackButton;
static const struct SpriteTemplate sSpriteTemplate_OkButton;
static const struct SpriteTemplate sSpriteTemplate_Cursor;
static const struct SpriteTemplate sSpriteTemplate_InputArrow;
static const struct SpriteTemplate sSpriteTemplate_Underscore;
static const struct SpriteTemplate sSpriteTemplate_PCIcon;
static const struct SpriteSheet sSpriteSheets[];
static const struct SpritePalette sSpritePalettes[];

static void CB2_LoadNamingScreen(void);
static void CB2_NamingScreen(void);
static void StoreNamingScreenParameters(u8, u8 *, u16, u16, u32, MainCallback);
static void NamingScreen_TurnOffScreen(void);
static void NamingScreen_Init(void);
static void NamingScreen_ClearVram(void);
static void NamingScreen_ClearOam(void);
static void NamingScreen_SetUpVideoRegs(void);
static void NamingScreen_SetUpWindow(void);
static void NamingScreen_ResetObjects(void);
static void NamingScreen_LoadGfxAndDrawInitialScreen(void);
static void CreateSprites(void);
static void CreateHelperTasks(void);
static void NamingScreen_InitDisplayMode(void);
static void Task_NamingScreenParameterPlaceholder(u8);
static void LoadNamingScreenBgTilesAndPalettes(void);
static void LoadNamingScreenSpriteResources(void);
static void LoadNamingScreenBackgroundTilemap(void);
static void LoadInitialKeyboardPageTilemaps(void);
static void DrawInitialKeyboardPageKeys(void);
static void DrawTextEntryBox(void);
static void DrawTextEntry(void);
static void CreateCursorSprite(void);
static void CreatePageSwapButtonSprites(void);
static void CreateBackOkSprites(void);
static void CreateTextEntrySprites(void);
static void CreateInputTargetIcon(void);
static void CreateInputHandlerTask(void);
static void CreateButtonFlashTask(void);
static void CreateNamingScreenTask(void);
static void Task_NamingScreen(u8 taskId);
static void SetInputState(u8);
static void SetCursorFlashing(bool8 flashing);
static bool8 HandleKeyboardEvent(void);
static bool8 IsCursorAnimFinished(void);
static void MoveCursorToOKButton(void);
static void StartPageSwapButtonAnim(void);
static void StartPageSwapAnim(void);
static void SetCursorInvisibility(bool8 invisible);
static void TryStartButtonFlash(u8 button, bool8 keepFlashing, bool8 interruptCurFlash);
static bool8 IsPageSwapAnimNotInProgress(void);
static void LoadKeyboardPageOnDeckTilemap(void);
static void GetCursorPos(s16 *, s16 *);
static void SetCursorPos(s16, s16);
static void DrawKeyboardPageOnDeckKeys(void);
static void SaveInputText(void);
static void DisplaySentToPCMessage(void);
static u8 GetKeyRoleAtCursorPos(void);
static bool8 SwapKeyboardPage(void);
static void DeleteTextCharacter(void);
static void CycleLastKanaDiacritics(void);
static u8 GetInputEvent(void);
static bool8 AddTextCharacter(void);
static void SquishCursor(void);
static void Task_HandlePageSwapAnim(u8);
static void SetPageSwapButtonGfx(u8 page, struct Sprite *text, struct Sprite *button);
static u8 GetTextEntryPosition(void);
static u8 GetCharAtKeyboardPos(s16 x, s16 y);
static bool8 TryApplyDakutenToLastCharacter(void);
static bool8 TryApplyHandakutenToLastCharacter(void);
static void BufferCharacter(u8 ch);
static bool8 IsDakutenKana(u8);
static bool8 CanApplyHandakutenToKana(u8);
static void ApplyHandakutenToKana(u8, u8);
static void RemoveDakutenFromKana(u8, u8);
static bool8 IsHandakutenKana(u8);
static void RemoveHandakutenFromKana(u8, u8);
static void ApplyDakutenToKana(u8, u8);
static bool8 CanApplyDakutenToKana(u8);
static void LoadNamingScreenBgTiles(void);
static void LoadPalettes(void);
static void CopyKeyboardTilemapToVram(u16 *, const u16 *);
static void CopyBackgroundTilemapToVram();
static void NamingScreen_Dummy(u8, u8);
static void PrintKeyboardKeys(u8);

void DoNamingScreen(u8 templateNum, u8 *destBuffer, u16 speciesOrPlayerGender, u16 monGender, u32 monPersonality, MainCallback returnCallback)
{
    StoreNamingScreenParameters(templateNum, destBuffer, speciesOrPlayerGender, monGender, monPersonality, returnCallback);
    SetMainCallback2(CB2_LoadNamingScreen);
}

static void CB2_LoadNamingScreen(void)
{
    switch (gMain.state)
    {
    case 0:
        NamingScreen_TurnOffScreen();
        NamingScreen_Init();
        gMain.state++;
        break;
    case 1:
        NamingScreen_ClearVram();
        gMain.state++;
        break;
    case 2:
        NamingScreen_ClearOam();
        gMain.state++;
        break;
    case 3:
        NamingScreen_SetUpVideoRegs();
        gMain.state++;
        break;
    case 4:
        NamingScreen_SetUpWindow();
        gMain.state++;
        break;
    case 5:
        NamingScreen_ResetObjects();
        gMain.state++;
        break;
    case 6:
        NamingScreen_LoadGfxAndDrawInitialScreen();
        gMain.state++;
        break;
    case 7:
        CreateSprites();
        CreateHelperTasks();
        NamingScreen_InitDisplayMode();
        SetMainCallback2(CB2_NamingScreen);
        break;
    }
}

static void CB2_NamingScreen(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_NamingScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
    REG_BG1VOFS = sNamingScreen->bg1vOffset;
    REG_BG2VOFS = sNamingScreen->bg2vOffset;
    REG_BG1CNT &= 0xFFFC;
    REG_BG1CNT |= sNamingScreen->bg1Priority;
    REG_BG2CNT &= 0xFFFC;
    REG_BG2CNT |= sNamingScreen->bg2Priority;
}

#define tNamingScreenTemplateNum data[0]
#define tNamingScreenSpeciesOrPlayerGender data[1]
#define tNamingScreenMonGender data[2]
#define tNamingScreenMonPersonalityHigh data[3]
#define tNamingScreenMonPersonalityLow data[4]
#define tNamingScreenDestBuffer data[5]
#define tNamingScreenReturnCallback data[7]

static void StoreNamingScreenParameters(u8 templateNum, u8 *destBuffer, u16 speciesOrPlayerGender, u16 monGender, u32 monPersonality, MainCallback returnCallback)
{
    struct Task *task;

    //Create a task that does nothing, and use it as a temporary space to store parameters
    task = &gTasks[CreateTask(Task_NamingScreenParameterPlaceholder, 0xFF)];
    task->tNamingScreenTemplateNum = templateNum;
    task->tNamingScreenSpeciesOrPlayerGender = speciesOrPlayerGender;
    task->tNamingScreenMonGender = monGender;
    task->tNamingScreenMonPersonalityHigh = monPersonality >> 16;
    task->tNamingScreenMonPersonalityLow = monPersonality;
    StoreWordInTwoHalfwords(&task->tNamingScreenDestBuffer, (u32)destBuffer);
    StoreWordInTwoHalfwords(&task->tNamingScreenReturnCallback, (u32)returnCallback);
}

static void GetNamingScreenParameters(void)
{
    u8 taskId;
    struct Task *task;

    taskId = FindTaskIdByFunc(Task_NamingScreenParameterPlaceholder);
    task = &gTasks[taskId];
    sNamingScreen->templateNum = task->tNamingScreenTemplateNum;
    sNamingScreen->speciesOrPlayerGender = task->tNamingScreenSpeciesOrPlayerGender;
    sNamingScreen->monGender = task->tNamingScreenMonGender;
    sNamingScreen->monPersonality = (task->tNamingScreenMonPersonalityHigh << 16) | (u16)task->tNamingScreenMonPersonalityLow;
    LoadWordFromTwoHalfwords(&task->tNamingScreenDestBuffer, (u32 *)&sNamingScreen->destBuffer);
    LoadWordFromTwoHalfwords(&task->tNamingScreenReturnCallback, (u32 *)&sNamingScreen->returnCallback);
    DestroyTask(taskId);
}

#undef tNamingScreenTemplateNum
#undef tNamingScreenSpeciesOrPlayerGender
#undef tNamingScreenMonGender
#undef tNamingScreenMonPersonalityHigh
#undef tNamingScreenMonPersonalityLow
#undef tNamingScreenDestBuffer
#undef tNamingScreenReturnCallback

static void Task_NamingScreenParameterPlaceholder(u8 taskId)
{
}

static void NamingScreen_TurnOffScreen(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
    REG_DISPCNT = 0;
}

static void NamingScreen_InitDisplayMode(void)
{
    u16 savedIme;

    SetVBlankCallback(VBlankCB_NamingScreen);
    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
}

static void NamingScreen_ClearVram(void)
{
    DmaFillLarge16(3, 0, (void *)VRAM, BG_VRAM_SIZE, 0x1000);
}

static void NamingScreen_ClearOam(void)
{
    DmaClear16(3, (void *)OAM, OAM_SIZE);
}

static void NamingScreen_SetUpVideoRegs(void)
{
    REG_BG0CNT = 0;
    REG_BG1CNT = 0;
    REG_BG2CNT = 0;
    REG_BG3CNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(28) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(29) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2;
    REG_BLDALPHA = BLDALPHA_BLEND(12, 8);
}

static const struct NamingScreenTemplate *const sNamingScreenTemplates[];  //forward declaration

static void NamingScreen_Init(void)
{
    GetNamingScreenParameters();
    sNamingScreen->state = STATE_FADE_IN;
    sNamingScreen->bg1vOffset = 0;
    sNamingScreen->bg2vOffset = 0;
    sNamingScreen->bg1Priority = BGCNT_PRIORITY(1);
    sNamingScreen->bg2Priority = BGCNT_PRIORITY(2);
    sNamingScreen->bgToReveal = 0;
    sNamingScreen->bgToHide = 1;
    sNamingScreen->template = sNamingScreenTemplates[sNamingScreen->templateNum];
    sNamingScreen->currentPage = sNamingScreen->template->initialPage;
    sNamingScreen->nameLeftOffset = 14 - sNamingScreen->template->maxChars / 2;
    sNamingScreen->keyRepeatStartDelayCopy = gKeyRepeatStartDelay;
    memset(sNamingScreen->textBuffer, EOS, sizeof(sNamingScreen->textBuffer));
    if (sNamingScreen->template->copyExistingString)
        StringCopy(sNamingScreen->textBuffer, sNamingScreen->destBuffer);
    gKeyRepeatStartDelay = 16;
}

static void NamingScreen_SetUpWindow(void)
{
    Text_LoadWindowTemplate(&gNamingScreenWindowTemplate);
    InitMenuWindow(&gNamingScreenWindowTemplate);
}

static void NamingScreen_ResetObjects(void)
{
    ResetPaletteFade();
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
}

static void NamingScreen_LoadGfxAndDrawInitialScreen(void)
{
    LoadNamingScreenBgTilesAndPalettes();
    LoadNamingScreenSpriteResources();
    LoadNamingScreenBackgroundTilemap();
    LoadInitialKeyboardPageTilemaps();
    DrawInitialKeyboardPageKeys();
    DrawTextEntryBox();
    DrawTextEntry();
}

static void CreateSprites(void)
{
    CreateCursorSprite();
    CreatePageSwapButtonSprites();
    CreateBackOkSprites();
    CreateTextEntrySprites();
    CreateInputTargetIcon();
}

static void CreateHelperTasks(void)
{
    CreateInputHandlerTask();
    CreateButtonFlashTask();
    CreateNamingScreenTask();
}

//--------------------------------------------------
// Naming screen main
//--------------------------------------------------

static bool8 MainState_FadeIn(struct Task *task);
static bool8 MainState_WaitFadeIn(struct Task *);
static bool8 MainState_HandleInput(struct Task *);
static bool8 MainState_MoveToOKButton(struct Task *);
static bool8 MainState_StartPageSwap(struct Task *);
static bool8 MainState_WaitPageSwap(struct Task *);
static bool8 MainState_PressedOKButton(struct Task *task);
static bool8 MainState_WaitSentToPCMessage(struct Task *task);
static bool8 MainState_FadeOut(struct Task *task);
static bool8 MainState_Exit(struct Task *task);

static bool8 (*const sMainStateFuncs[])(struct Task *) =
{
    [STATE_FADE_IN]                 = MainState_FadeIn,
    [STATE_WAIT_FADE_IN]            = MainState_WaitFadeIn,
    [STATE_HANDLE_INPUT]            = MainState_HandleInput,
    [STATE_MOVE_TO_OK_BUTTON]       = MainState_MoveToOKButton,
    [STATE_START_PAGE_SWAP]         = MainState_StartPageSwap,
    [STATE_WAIT_PAGE_SWAP]          = MainState_WaitPageSwap,
    [STATE_PRESSED_OK]              = MainState_PressedOKButton,
    [STATE_WAIT_SENT_TO_PC_MESSAGE] = MainState_WaitSentToPCMessage,
    [STATE_FADE_OUT]                = MainState_FadeOut,
    [STATE_EXIT]                    = MainState_Exit,
};

static void CreateNamingScreenTask(void)
{
    u8 taskId;

    taskId = CreateTask(Task_NamingScreen, 2);
    Task_NamingScreen(taskId);
}

static void Task_NamingScreen(u8 taskId)
{
    while (sMainStateFuncs[sNamingScreen->state](&gTasks[taskId]) != FALSE)
        ;
}

static bool8 MainState_FadeIn(struct Task *task)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    sNamingScreen->state++;
    return FALSE;
}

static bool8 MainState_WaitFadeIn(struct Task *task)
{
    if (!gPaletteFade.active)
    {
        SetInputState(INPUT_STATE_ENABLED);
        SetCursorFlashing(TRUE);
        sNamingScreen->state++;
    }
    return FALSE;
}

static bool8 MainState_HandleInput(struct Task *task)
{
    return HandleKeyboardEvent();
}

static bool8 MainState_MoveToOKButton(struct Task *task)
{
    if (IsCursorAnimFinished())
    {
        SetInputState(INPUT_STATE_ENABLED);
        MoveCursorToOKButton();
        sNamingScreen->state = STATE_HANDLE_INPUT;
    }
    return FALSE;
}

static bool8 MainState_StartPageSwap(struct Task *task)
{
    SetInputState(INPUT_STATE_DISABLED);
    StartPageSwapButtonAnim();
    StartPageSwapAnim();
    SetCursorInvisibility(TRUE);
    TryStartButtonFlash(BUTTON_PAGE, FALSE, TRUE);
    PlaySE(SE_WIN_OPEN);
    sNamingScreen->state = STATE_WAIT_PAGE_SWAP;
    return FALSE;
}

static bool8 MainState_WaitPageSwap(struct Task *task)
{
    s16 cursorX;
    s16 cursorY;

    if (IsPageSwapAnimNotInProgress())
    {
        sNamingScreen->state = STATE_HANDLE_INPUT;
        sNamingScreen->currentPage++;
        sNamingScreen->currentPage %= KBPAGE_COUNT;
        LoadKeyboardPageOnDeckTilemap();
        DrawKeyboardPageOnDeckKeys();
        SetInputState(INPUT_STATE_ENABLED);
        GetCursorPos(&cursorX, &cursorY);
#if !GERMAN && !FRENCH
        if (sNamingScreen->currentPage == KBPAGE_SYMBOLS && (cursorX == 6 || cursorX == 7))
            cursorX = 5;
#else
        if (sNamingScreen->currentPage == KBPAGE_SYMBOLS && (cursorX == 7 || cursorX == 8))
            cursorX = 6;
#endif
        SetCursorPos(cursorX, cursorY);
        SetCursorInvisibility(FALSE);
    }
    return FALSE;
}

static bool8 MainState_PressedOKButton(struct Task *task)
{
    SaveInputText();
    SetInputState(INPUT_STATE_DISABLED);
    SetCursorFlashing(FALSE);
    TryStartButtonFlash(BUTTON_COUNT, FALSE, TRUE);
    gKeyRepeatStartDelay = sNamingScreen->keyRepeatStartDelayCopy;
    if (sNamingScreen->templateNum == NAMING_SCREEN_CAUGHT_MON
     && CalculatePlayerPartyCount() >= PARTY_SIZE)
    {
        DisplaySentToPCMessage();
        sNamingScreen->state = STATE_WAIT_SENT_TO_PC_MESSAGE;
        return FALSE;
    }
    else
    {
        sNamingScreen->state = STATE_FADE_OUT;
        return TRUE;  //Exit the naming screen
    }
}

static bool8 MainState_WaitSentToPCMessage(struct Task *task)
{
    if (Menu_UpdateWindowText())
        sNamingScreen->state++;
    return FALSE;
}

static bool8 MainState_FadeOut(struct Task *task)
{
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    sNamingScreen->state++;
    return FALSE;
}

static bool8 MainState_Exit(struct Task *task)
{
    if (!gPaletteFade.active)
        SetMainCallback2(sNamingScreen->returnCallback);
    return FALSE;
}

//--------------------------------------------------
// Keyboard handling
//--------------------------------------------------

enum
{
    KEY_ROLE_CHAR,
    KEY_ROLE_PAGE,
    KEY_ROLE_BACKSPACE,
    KEY_ROLE_OK,
};


static bool8 KeyboardKeyHandler_Character(u8 input);
static bool8 KeyboardKeyHandler_Page(u8 input);
static bool8 KeyboardKeyHandler_Backspace(u8 input);
static bool8 KeyboardKeyHandler_OK(u8 input);

static bool8 (*const sKeyboardKeyHandlers[])(u8) =
{
    [KEY_ROLE_CHAR]      = KeyboardKeyHandler_Character,
    [KEY_ROLE_PAGE]      = KeyboardKeyHandler_Page,
    [KEY_ROLE_BACKSPACE] = KeyboardKeyHandler_Backspace,
    [KEY_ROLE_OK]        = KeyboardKeyHandler_OK,
};

static bool8 HandleKeyboardEvent(void)
{
    u8 input = GetInputEvent();
    u8 keyRole = GetKeyRoleAtCursorPos();

    if (input == INPUT_SELECT)
        return SwapKeyboardPage();
    else if (input == INPUT_B_BUTTON)
    {
        DeleteTextCharacter();
        return FALSE;
    }
    else if (input == 7)
    {
        CycleLastKanaDiacritics();
        return FALSE;
    }
    return sKeyboardKeyHandlers[keyRole](input);
}

static bool8 KeyboardKeyHandler_Character(u8 input)
{
    TryStartButtonFlash(BUTTON_COUNT, FALSE, FALSE);
    if (input == INPUT_A_BUTTON)
    {
        u8 textFull = AddTextCharacter();

        SquishCursor();
        if (textFull)
        {
            SetInputState(INPUT_STATE_DISABLED);
            sNamingScreen->state = STATE_MOVE_TO_OK_BUTTON;
        }
    }
    return FALSE;
}

static bool8 KeyboardKeyHandler_Page(u8 input)
{
    TryStartButtonFlash(BUTTON_PAGE, TRUE, FALSE);
    if (input == INPUT_A_BUTTON)
        return SwapKeyboardPage();
    else
        return FALSE;
}

static bool8 KeyboardKeyHandler_Backspace(u8 input)
{
    TryStartButtonFlash(BUTTON_BACK, TRUE, FALSE);
    if (input == INPUT_A_BUTTON)
        DeleteTextCharacter();
    return FALSE;
}

static bool8 KeyboardKeyHandler_OK(u8 input)
{
    TryStartButtonFlash(BUTTON_OK, TRUE, FALSE);
    if (input == INPUT_A_BUTTON)
    {
        PlaySE(SE_SELECT);
        sNamingScreen->state = STATE_PRESSED_OK;
        return TRUE;
    }
    else
        return FALSE;
}

static bool8 SwapKeyboardPage(void)
{
    sNamingScreen->state = STATE_START_PAGE_SWAP;
    return TRUE;
}

//--------------------------------------------------
// Input handling
//--------------------------------------------------

#define tState data[0]
#define tKeyboardEvent data[1]
#define tButtonId data[2]

static void Input_Disabled(struct Task *task);
static void Input_Enabled(struct Task *task);

static void (*const sInputFuncs[])(struct Task *) =
{
    [INPUT_STATE_DISABLED] = Input_Disabled,
    [INPUT_STATE_ENABLED]  = Input_Enabled,
};

static void Task_HandleInput(u8);
static void HandleDpadMovement(struct Task *);

static void CreateInputHandlerTask(void)
{
    CreateTask(Task_HandleInput, 1);
}

static u8 GetInputEvent(void)
{
    u8 taskId = FindTaskIdByFunc(Task_HandleInput);

    return gTasks[taskId].tKeyboardEvent;
}

static void SetInputState(u8 state)
{
    u8 taskId = FindTaskIdByFunc(Task_HandleInput);

    gTasks[taskId].tState = state;
}

static void Task_HandleInput(u8 taskId)
{
    sInputFuncs[gTasks[taskId].tState](&gTasks[taskId]);
}

static void Input_Disabled(struct Task *task)
{
    task->tKeyboardEvent = INPUT_NONE;
}

static void Input_Enabled(struct Task *task)
{
    task->tKeyboardEvent = INPUT_NONE;
    if (JOY_NEW(A_BUTTON))
    {
        task->tKeyboardEvent = INPUT_A_BUTTON;
        return;
    }
    if (JOY_NEW(B_BUTTON))
    {
        task->tKeyboardEvent = INPUT_B_BUTTON;
        return;
    }
    if (JOY_NEW(SELECT_BUTTON))
    {
        task->tKeyboardEvent = INPUT_SELECT;
        return;
    }
    if (JOY_NEW(START_BUTTON))
    {
        task->tKeyboardEvent = INPUT_START;
        MoveCursorToOKButton();
        return;
    }
    HandleDpadMovement(task);
}

static const s16 sDpadDeltaX[] =
{
    [INPUT_NONE]       = 0,
    [INPUT_DPAD_UP]    = 0,
    [INPUT_DPAD_DOWN]  = 0,
    [INPUT_DPAD_LEFT]  = -1,
    [INPUT_DPAD_RIGHT] = 1
};

static const s16 sDpadDeltaY[] =
{
    [INPUT_NONE]       = 0,
    [INPUT_DPAD_UP]    = -1,
    [INPUT_DPAD_DOWN]  = 1,
    [INPUT_DPAD_LEFT]  = 0,
    [INPUT_DPAD_RIGHT] = 0
};

static const s16 sKeyRowToButtonRow[KBROW_COUNT] = {BUTTON_PAGE, BUTTON_BACK, BUTTON_BACK, BUTTON_OK};
static const s16 sButtonRowToKeyRow[BUTTON_COUNT + 1] = {0, 0, KBROW_COUNT - 1, 0};

static void HandleDpadMovement(struct Task *task)
{
    s16 cursorX;
    s16 cursorY;
    u16 dpadDir;
    s16 prevCursorX;

    GetCursorPos(&cursorX, &cursorY);
    dpadDir = INPUT_NONE;
    if (JOY_REPEAT(DPAD_UP))
        dpadDir = INPUT_DPAD_UP;
    if (JOY_REPEAT(DPAD_DOWN))
        dpadDir = INPUT_DPAD_DOWN;
    if (JOY_REPEAT(DPAD_LEFT))
        dpadDir = INPUT_DPAD_LEFT;
    if (JOY_REPEAT(DPAD_RIGHT))
        dpadDir = INPUT_DPAD_RIGHT;

    //Get new cursor position
    prevCursorX = cursorX;
    cursorX += sDpadDeltaX[dpadDir];
    cursorY += sDpadDeltaY[dpadDir];

    //Wrap cursor position in the X direction
    if (cursorX < 0)
        cursorX = KBCOL_COUNT;
    if (cursorX > KBCOL_COUNT)
        cursorX = 0;

    //Handle cursor movement in X direction
    if (sDpadDeltaX[dpadDir] != 0)
    {
        //The "others" page only has 5 columns
#if !GERMAN && !FRENCH
        if (sNamingScreen->currentPage == KBPAGE_SYMBOLS && (cursorX == 6 || cursorX == 7))
#else
        if (sNamingScreen->currentPage == KBPAGE_SYMBOLS && (cursorX == 6 || cursorX == 7 || cursorX == 8))
#endif
        {
            if (sDpadDeltaX[dpadDir] > 0)
                cursorX = KBCOL_COUNT;
            else
                cursorX = 5;
        }

        if (cursorX == KBCOL_COUNT)
        {
            //We are now on the last column
            task->tButtonId = cursorY;
            cursorY = sKeyRowToButtonRow[cursorY];
        }
        else if (prevCursorX == KBCOL_COUNT)
        {
            if (cursorY == BUTTON_COUNT / 2)
                cursorY = task->tButtonId;
            else
                cursorY = sButtonRowToKeyRow[cursorY];
        }
    }

    if (cursorX == KBCOL_COUNT)
    {
        //There are only 3 keys on the last column, unlike the others,
        //so wrap Y accordingly
        if (cursorY < 0)
            cursorY = BUTTON_COUNT - 1;
        if (cursorY > BUTTON_COUNT - 1)
            cursorY = 0;
        if (cursorY == 0)
            task->tButtonId = BUTTON_BACK;
        else if (cursorY == BUTTON_COUNT - 1)
            task->tButtonId = BUTTON_OK;
    }
    else
    {
        if (cursorY < 0)
            cursorY = KBROW_COUNT - 1;
        if (cursorY > KBROW_COUNT - 1)
            cursorY = 0;
    }
    SetCursorPos(cursorX, cursorY);
}

#undef tState
#undef tKeyboardEvent
#undef tButtonId

//--------------------------------------------------
//
//--------------------------------------------------

static void Task_UpdateButtonFlash(u8 taskId);
static u16 GetButtonPalOffset(u8 button);
static void RestoreButtonColor(u8 button);
static void StartButtonFlash(struct Task *task, u8 button, bool8 keepFlashing);

#define tButtonId     data[0]
#define tKeepFlashing data[1]
#define tAllowFlash   data[2]
#define tColor        data[3]
#define tColorIncr    data[4]
#define tColorDelay   data[5]

static void CreateButtonFlashTask(void)
{
    u8 taskId;

    taskId = CreateTask(Task_UpdateButtonFlash, 3);
    gTasks[taskId].tButtonId = BUTTON_COUNT;
}

static void TryStartButtonFlash(u8 button, bool8 keepFlashing, bool8 interruptCurFlash)
{
    struct Task *task = &gTasks[FindTaskIdByFunc(Task_UpdateButtonFlash)];

    if (button == task->tButtonId && interruptCurFlash == FALSE)
    {
        task->tKeepFlashing = keepFlashing;
        task->tAllowFlash = TRUE;
        return;
    }
    if (button == BUTTON_COUNT && task->tKeepFlashing == FALSE && interruptCurFlash == FALSE)
        return;
    if (task->tButtonId != BUTTON_COUNT)
        RestoreButtonColor(task->tButtonId);
    StartButtonFlash(task, button, keepFlashing);
}

static void Task_UpdateButtonFlash(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    if (task->tButtonId == BUTTON_COUNT || task->tAllowFlash == FALSE)
        return;
    MultiplyInvertedPaletteRGBComponents(GetButtonPalOffset(task->tButtonId), task->tColor, task->tColor, task->tColor);
    if (task->tColorDelay && --task->tColorDelay)
        return;
    task->tColorDelay = 2;
    task->tColor += task->tColorIncr;
    if (task->tColor == 16)
        task->tColorIncr = -task->tColorIncr;
    else if (task->tColor == 0)
    {
        task->tAllowFlash = task->tKeepFlashing;
        task->tColorIncr = -task->tColorIncr;
    }
}

static u16 GetButtonPalOffset(u8 button)
{
    const u16 palOffsets[BUTTON_COUNT] =
    {
        [BUTTON_PAGE] = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_PAGE_SWAP)) + 14,
        [BUTTON_BACK] = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_BACK_BUTTON)) + 12,
        [BUTTON_OK] = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_OK_BUTTON)) + 14,
    };

    return palOffsets[button];
}

static void RestoreButtonColor(u8 button)
{
    u16 index = GetButtonPalOffset(button);

    gPlttBufferFaded[index] = gPlttBufferUnfaded[index];
}

static void StartButtonFlash(struct Task *task, u8 button, bool8 keepFlashing)
{
    task->tButtonId = button;
    task->tKeepFlashing = keepFlashing;
    task->tAllowFlash = TRUE;
    task->tColor = 15;
    task->tColorIncr = 1;
    task->tColorDelay = 0;
}

#undef tButtonId
#undef tKeepFlashing
#undef tAllowFlash
#undef tColor
#undef tColorIncr
#undef tColorDelay

//--------------------------------------------------
// Page Swap
//--------------------------------------------------

#define tState data[0]
#define tFrameCount data[1]

static bool8 PageSwapAnimState_Init(struct Task *);
static bool8 PageSwapAnimState_1(struct Task *);
static bool8 PageSwapAnimState_2(struct Task *);
static bool8 PageSwapAnimState_Done(struct Task *);

static bool8 (*const sPageSwapAnimStateFuncs[])(struct Task *) =
{
    PageSwapAnimState_Init,
    PageSwapAnimState_1,
    PageSwapAnimState_2,
    PageSwapAnimState_Done,
};

static void StartPageSwapAnim(void)
{
    u8 taskId;

    taskId = CreateTask(Task_HandlePageSwapAnim, 0);
    Task_HandlePageSwapAnim(taskId);
}

static bool8 IsPageSwapAnimNotInProgress(void)
{
    if (FindTaskIdByFunc(Task_HandlePageSwapAnim) == TASK_NONE)
        return TRUE;
    else
        return FALSE;
}

static void Task_HandlePageSwapAnim(u8 taskId)
{
    while (sPageSwapAnimStateFuncs[gTasks[taskId].tState](&gTasks[taskId]) != FALSE)
        ;
}

static bool8 PageSwapAnimState_Init(struct Task *task)
{
    sNamingScreen->bg1vOffset = 0;
    sNamingScreen->bg2vOffset = 0;
    task->tState++;
    return FALSE;
}

static bool8 PageSwapAnimState_1(struct Task *task)
{
    u16 *const vOffsets[] =
    {
        &sNamingScreen->bg2vOffset,
        &sNamingScreen->bg1vOffset
    };

    task->tFrameCount += 4;
    *vOffsets[sNamingScreen->bgToReveal] = Sin(task->tFrameCount, 40);
    *vOffsets[sNamingScreen->bgToHide] = Sin((task->tFrameCount + 128) & 0xFF, 40);
    if (task->tFrameCount >= 64)
    {
        u8 temp = sNamingScreen->bg1Priority;
        sNamingScreen->bg1Priority = sNamingScreen->bg2Priority;
        sNamingScreen->bg2Priority = temp;
        task->tState++;
    }
    return FALSE;
}

static bool8 PageSwapAnimState_2(struct Task *task)
{
    u16 *const vOffsets[] = {&sNamingScreen->bg2vOffset, &sNamingScreen->bg1vOffset};

    task->tFrameCount += 4;
    *vOffsets[sNamingScreen->bgToReveal] = Sin(task->tFrameCount, 40);
    *vOffsets[sNamingScreen->bgToHide] = Sin((task->tFrameCount + 128) & 0xFF, 40);
    if (task->tFrameCount >= 128)
    {
        u8 temp = sNamingScreen->bgToReveal;

        sNamingScreen->bgToReveal = sNamingScreen->bgToHide;
        sNamingScreen->bgToHide = temp;
        task->tState++;
    }
    return FALSE;
}

static bool8 PageSwapAnimState_Done(struct Task *task)
{
    DestroyTask(FindTaskIdByFunc(Task_HandlePageSwapAnim));
    return FALSE;
}

#undef tState
#undef tFrameCount

//--------------------------------------------------
// Cursor
//--------------------------------------------------

#define sX          data[0]
#define sY          data[1]
#define sPrevX      data[2]
#define sPrevY      data[3]
#define sColor      data[5]
#define sColorIncr  data[6]
#define sColorDelay data[7]
#define sInvisible  data[4] & 0x00FF
#define sFlashing   data[4] & 0xFF00

static void CreateCursorSprite(void)
{
    sNamingScreen->cursorSpriteId = CreateSprite(&sSpriteTemplate_Cursor, 0, 0, 0);
    gSprites[sNamingScreen->cursorSpriteId].oam.priority = 1;
    gSprites[sNamingScreen->cursorSpriteId].oam.objMode = ST_OAM_OBJ_BLEND;
    gSprites[sNamingScreen->cursorSpriteId].sColorIncr = 1;
    gSprites[sNamingScreen->cursorSpriteId].sColorIncr = 2;
    SetCursorPos(0, 0);
}

static const u8 sKeyboardSymbolPositions[KBPAGE_COUNT][KBCOL_COUNT + 1] = {
#if !GERMAN && !FRENCH
    [KBPAGE_LETTERS_UPPER] = {1,  3,  5,  8, 10, 12, 14, 17, 19},  //Upper page
    [KBPAGE_LETTERS_LOWER] = {1,  3,  5,  8, 10, 12, 14, 17, 19},  //Lower page
    [KBPAGE_SYMBOLS] = {1,  4,  7, 10, 13, 16, 16, 16, 19},  //Others page
#else
    [KBPAGE_LETTERS_UPPER] = {2, 3, 4, 5,  9,  10, 11, 12, 16, 19},  //Upper page
    [KBPAGE_LETTERS_LOWER] = {2, 3, 4, 5,  9,  10, 11, 12, 16, 19},  //Lower page
    [KBPAGE_SYMBOLS] = {1, 4, 7, 10, 13, 16, 16, 16, 16, 19},  //Others page
#endif
};

static u8 CursorColToKeyboardCol(s16 x)
{
    return sKeyboardSymbolPositions[sNamingScreen->currentPage][x];
}

static void SetCursorPos(s16 x, s16 y)
{
    struct Sprite *cursorSprite = &gSprites[sNamingScreen->cursorSpriteId];

    cursorSprite->x = CursorColToKeyboardCol(x) * 8 + 27;
    cursorSprite->y = y * 16 + 80;
    cursorSprite->sPrevX = cursorSprite->sX;
    cursorSprite->sPrevY = cursorSprite->sY;
    cursorSprite->sX = x;
    cursorSprite->sY = y;
}

static void GetCursorPos(s16 *x, s16 *y)
{
    struct Sprite *cursorSprite = &gSprites[sNamingScreen->cursorSpriteId];

    *x = cursorSprite->sX;
    *y = cursorSprite->sY;
}

static void MoveCursorToOKButton(void)
{
    SetCursorPos(KBCOL_COUNT, BUTTON_OK);
}

static void SetCursorInvisibility(bool8 invisible)
{
    gSprites[sNamingScreen->cursorSpriteId].data[4] &= -256;
    gSprites[sNamingScreen->cursorSpriteId].data[4] |= invisible;
    StartSpriteAnim(&gSprites[sNamingScreen->cursorSpriteId], 0);
}

static void SetCursorFlashing(bool8 flashing)
{
    gSprites[sNamingScreen->cursorSpriteId].data[4] &= 0xFF;
    gSprites[sNamingScreen->cursorSpriteId].data[4] |= flashing << 8;
}

static void SquishCursor(void)
{
    StartSpriteAnim(&gSprites[sNamingScreen->cursorSpriteId], 1);
}

static bool8 IsCursorAnimFinished(void)
{
    return gSprites[sNamingScreen->cursorSpriteId].animEnded;
}

static u8 GetKeyRoleAtCursorPos(void)
{
    const u8 keyRoles[] = {KEY_ROLE_PAGE, KEY_ROLE_BACKSPACE, KEY_ROLE_OK};
    s16 cursorX;
    s16 cursorY;

    GetCursorPos(&cursorX, &cursorY);
    if (cursorX < KBCOL_COUNT)
        return KEY_ROLE_CHAR;
    else
        return keyRoles[cursorY];
}

static void SpriteCB_Cursor(struct Sprite *sprite)
{
    if (sprite->animEnded)
        StartSpriteAnim(sprite, 0);
    sprite->invisible = (sprite->sInvisible);
    if (sprite->sX == KBCOL_COUNT)
        sprite->invisible = TRUE;
    if (sprite->invisible || (sprite->sFlashing) == 0
     || sprite->sX != sprite->sPrevX || sprite->sY != sprite->sPrevY)
    {
        sprite->sColor = 0;
        sprite->sColorIncr = 1;
        sprite->sColorDelay = 2;
    }
    sprite->sColorDelay--;
    if (sprite->sColorDelay == 0)
    {
        sprite->sColor += sprite->sColorIncr;
        if (sprite->sColor == 16 || sprite->sColor == 0)
            sprite->sColorIncr = -sprite->sColorIncr;
        sprite->sColorDelay = 2;
    }
    if ((sprite->sFlashing) != 0)
    {
        s8 gb = sprite->sColor;
        s8 r = sprite->sColor >> 1;
        u16 index = OBJ_PLTT_ID(IndexOfSpritePaletteTag(PALTAG_CURSOR)) + 1;

        MultiplyInvertedPaletteRGBComponents(index, r, gb, gb);
    }
}

#undef sX
#undef sY
#undef sPrevX
#undef sPrevY
#undef sColor
#undef sColorIncr
#undef sColorDelay
#undef sInvisible
#undef sFlashing

#define sState          data[0]
#define sPage           data[1]
#define sTextSpriteId   data[6]
#define sButtonSpriteId data[7]

static void CreatePageSwapButtonSprites(void)
{
    u8 frameSpriteId;
    u8 textSpriteId;
    u8 buttonSpriteId;

    frameSpriteId = CreateSprite(&sSpriteTemplate_PageSwapFrame, 0xCC, 0x50, 0);
    sNamingScreen->swapBtnFrameSpriteId = frameSpriteId;
    SetSubspriteTables(&gSprites[frameSpriteId], sSubspriteTable_PageSwapFrame);

    textSpriteId = CreateSprite(&sSpriteTemplate_PageSwapText, 0xCC, 0x4C, 1);
    gSprites[frameSpriteId].sTextSpriteId = textSpriteId;
    SetSubspriteTables(&gSprites[textSpriteId], sSubspriteTable_PageSwapText);

    buttonSpriteId = CreateSprite(&sSpriteTemplate_PageSwapButton, 0xCC, 0x4B, 2);
    gSprites[buttonSpriteId].oam.priority = 1;
    gSprites[frameSpriteId].sButtonSpriteId = buttonSpriteId;
}

static void StartPageSwapButtonAnim(void)
{
    struct Sprite *sprite = &gSprites[sNamingScreen->swapBtnFrameSpriteId];

    sprite->sState = 2;
    sprite->sPage = sNamingScreen->currentPage;
}

static bool8 PageSwapSprite_Init(struct Sprite *sprite);
static bool8 PageSwapSprite_Idle(struct Sprite *sprite);
static bool8 PageSwapSprite_SlideOff(struct Sprite *sprite);
static bool8 PageSwapSprite_SlideOn(struct Sprite *sprite);

static u8 (*const sPageSwapSpriteFuncs[])(struct Sprite *) =
{
    PageSwapSprite_Init,
    PageSwapSprite_Idle,
    PageSwapSprite_SlideOff,
    PageSwapSprite_SlideOn,
};

static void SpriteCB_PageSwap(struct Sprite *sprite)
{
    while (sPageSwapSpriteFuncs[sprite->sState](sprite) != FALSE)
        ;
}

static bool8 PageSwapSprite_Init(struct Sprite *sprite)
{
    struct Sprite *text = &gSprites[sprite->sTextSpriteId];
    struct Sprite *button = &gSprites[sprite->sButtonSpriteId];

    SetPageSwapButtonGfx(sNamingScreen->currentPage, text, button);
    sprite->sState++;
    return FALSE;
}

static bool8 PageSwapSprite_Idle(struct Sprite *sprite)
{
    return FALSE;
}

static bool8 PageSwapSprite_SlideOff(struct Sprite *sprite)
{
    struct Sprite *text = &gSprites[sprite->sTextSpriteId];
    struct Sprite *button = &gSprites[sprite->sButtonSpriteId];

    text->y2++;
    if (text->y2 > 7)
    {
        sprite->sState++;
        text->y2 = -4;
        text->invisible = TRUE;
        SetPageSwapButtonGfx(((u8)sprite->sPage + 1) % KBPAGE_COUNT, text, button);
    }
    return FALSE;
}

static bool8 PageSwapSprite_SlideOn(struct Sprite *sprite)
{
    struct Sprite *text = &gSprites[sprite->sTextSpriteId];

    text->invisible = FALSE;
    text->y2++;
    if (text->y2 >= 0)
    {
        text->y2 = 0;
        sprite->sState = 1;
    }
    return FALSE;
}

static const u16 sPageSwapPalTags[] = {
    [KBPAGE_LETTERS_UPPER]  = PALTAG_PAGE_SWAP_LOWER,
    [KBPAGE_LETTERS_LOWER]  = PALTAG_PAGE_SWAP_OTHERS,
    [KBPAGE_SYMBOLS] = PALTAG_PAGE_SWAP_UPPER
};
static const u16 sPageSwapGfxTags[] = {
    [KBPAGE_LETTERS_UPPER]  = GFXTAG_PAGE_SWAP_LOWER,
    [KBPAGE_LETTERS_LOWER]  = GFXTAG_PAGE_SWAP_OTHERS,
    [KBPAGE_SYMBOLS] = GFXTAG_PAGE_SWAP_UPPER
};

static void SetPageSwapButtonGfx(u8 page, struct Sprite *text, struct Sprite *button)
{
    button->oam.paletteNum = IndexOfSpritePaletteTag(sPageSwapPalTags[page]);
    text->sheetTileStart = GetSpriteTileStartByTag(sPageSwapGfxTags[page]);
    text->subspriteTableNum = page;
}

#undef sState
#undef sPage
#undef sTextSpriteId
#undef sButtonSpriteId

//

static void CreateBackOkSprites(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_BackButton, 0xCC, 0x6C, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_Button);

    spriteId = CreateSprite(&sSpriteTemplate_OkButton, 0xCC, 0x84, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_Button);
}

static void CreateTextEntrySprites(void)
{
    u8 spriteId;
    s16 xPos;
    u8 i;

    xPos = (sNamingScreen->nameLeftOffset - 1) * 8 + 4;
    spriteId = CreateSprite(&sSpriteTemplate_InputArrow, xPos, 0x28, 0);
    gSprites[spriteId].oam.priority = 3;
    xPos = sNamingScreen->nameLeftOffset * 8 + 4;
    for (i = 0; i < sNamingScreen->template->maxChars; i++, xPos += 8)
    {
        spriteId = CreateSprite(&sSpriteTemplate_Underscore, xPos, 0x2C, 0);
        gSprites[spriteId].oam.priority = 3;
        gSprites[spriteId].data[0] = i;
    }
}

#define sDelay  data[0]
#define sXPosId data[1]

static void SpriteCB_InputArrow(struct Sprite *sprite)
{
    const s16 x[] = {0, -4, -2, -1};

    if (sprite->sDelay == 0 || --sprite->sDelay == 0)
    {
        sprite->sDelay = 8;
        sprite->sXPosId = (sprite->sXPosId + 1) & ((s32)ARRAY_COUNT(x) - 1);
    }
    sprite->x2 = x[sprite->sXPosId];
}

#undef sDelay
#undef sXPosId

#define sId     data[0]
#define sYPosId data[1]
#define sDelay  data[2]

static void SpriteCB_Underscore(struct Sprite *sprite)
{
    const s16 y[] = {2, 3, 2, 1};
    u8 pos;

    pos = GetTextEntryPosition();
    if (pos != (u8)sprite->sId)
    {
        sprite->y2 = 0;
        sprite->sYPosId = 0;
        sprite->sDelay = 0;
    }
    else
    {
        sprite->y2 = y[sprite->sYPosId];
        sprite->sDelay++;
        if (sprite->sDelay > 8)
        {
            sprite->sYPosId = (sprite->sYPosId + 1) & ((s32)ARRAY_COUNT(y) - 1);
            sprite->sDelay = 0;
        }
    }
}

#undef sId
#undef sYPosId
#undef sDelay

//

static void NamingScreen_NoIcon(void);
static void NamingScreen_CreatePlayerIcon(void);
static void NamingScreen_CreatePCIcon(void);
static void NamingScreen_CreateMonIcon(void);

static void (*const sIconFunctions[])(void) =
{
    NamingScreen_NoIcon,
    NamingScreen_CreatePlayerIcon,
    NamingScreen_CreatePCIcon,
    NamingScreen_CreateMonIcon,
};

static void CreateInputTargetIcon(void)
{
    sIconFunctions[sNamingScreen->template->iconFunction]();
}

static void NamingScreen_NoIcon(void)
{
}

static void NamingScreen_CreatePlayerIcon(void)
{
    u8 rivalGfxId;
    u8 spriteId;

    rivalGfxId = GetRivalAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, sNamingScreen->speciesOrPlayerGender);
    spriteId = CreateObjectGraphicsSprite(rivalGfxId, SpriteCallbackDummy, 0x38, 0x18, 0);
    gSprites[spriteId].oam.priority = 3;
    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_SOUTH);
}

static void NamingScreen_CreatePCIcon(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_PCIcon, 0x34, 0x18, 0);
    SetSubspriteTables(&gSprites[spriteId], sSubspriteTable_PCIcon);
    gSprites[spriteId].oam.priority = 3;
}

static void NamingScreen_CreateMonIcon(void)
{
    u8 spriteId;

    LoadMonIconPalettes();
    spriteId = CreateMonIcon(sNamingScreen->speciesOrPlayerGender, SpriteCallbackDummy, 0x34, 0x18, 0, sNamingScreen->monPersonality);
    gSprites[spriteId].oam.priority = 3;
}

static u8 GetTextEntryPosition(void)
{
    u8 i;

    for (i = 0; i < sNamingScreen->template->maxChars; i++)
    {
        if (sNamingScreen->textBuffer[i] == EOS)
            return i;
    }
    return sNamingScreen->template->maxChars - 1;
}

static u8 GetPreviousTextCaretPosition(void)
{
    s8 i;

    for (i = sNamingScreen->template->maxChars - 1; i > 0; i--)
    {
        if (sNamingScreen->textBuffer[i] != EOS)
            return i;
    }
    return 0;
}

static void DeleteTextCharacter(void)
{
    u8 index;
    u8 keyRole;

    index = GetPreviousTextCaretPosition();
    sNamingScreen->textBuffer[index] = CHAR_SPACE;
    DrawTextEntry();
    sNamingScreen->textBuffer[index] = EOS;
    keyRole = GetKeyRoleAtCursorPos();
    if (keyRole == KEY_ROLE_CHAR || keyRole == KEY_ROLE_BACKSPACE)
        TryStartButtonFlash(BUTTON_BACK, FALSE, TRUE);
    PlaySE(SE_BALL);
}

static bool8 AddTextCharacter(void)
{
    s16 x;
    s16 y;
    u8 ch;
    bool8 inputApplied;

    GetCursorPos(&x, &y);
    x = CursorColToKeyboardCol(x);
    ch = GetCharAtKeyboardPos(x, y);
    inputApplied = TRUE;
    if (ch == 0xFF)
        inputApplied = TryApplyDakutenToLastCharacter();
    else if (ch == 0xFE)
        inputApplied = TryApplyHandakutenToLastCharacter();
    else
        BufferCharacter(ch);
    DrawTextEntry();
    PlaySE(SE_SELECT);
    if (inputApplied)
    {
        if (GetPreviousTextCaretPosition() == sNamingScreen->template->maxChars - 1)
            return TRUE;
    }
    return FALSE;
}

static void CycleLastKanaDiacritics(void) // DoInput?
{
    u8 lastCharIndex;
    u8 lastChar;

    lastCharIndex = GetPreviousTextCaretPosition();
    lastChar = sNamingScreen->textBuffer[lastCharIndex];
    if (IsDakutenKana(lastChar))
    {
        if (CanApplyHandakutenToKana(lastChar))
            ApplyHandakutenToKana(lastChar, lastCharIndex);
        else
            RemoveDakutenFromKana(lastChar, lastCharIndex);
    }
    else
    {
        if (IsHandakutenKana(lastChar))
            RemoveHandakutenFromKana(lastChar, lastCharIndex);
        else
            ApplyDakutenToKana(lastChar, lastCharIndex);
    }
    DrawTextEntry();
    PlaySE(SE_SELECT);
}

static bool8 TryApplyDakutenToLastCharacter(void)
{
    u8 lastCharIndex;
    u8 lastChar;

    lastCharIndex = GetPreviousTextCaretPosition();
    lastChar = sNamingScreen->textBuffer[lastCharIndex];
    if (CanApplyDakutenToKana(lastChar))
    {
        ApplyDakutenToKana(lastChar, lastCharIndex);
        return TRUE;
    }
    return FALSE;
}

static bool8 TryApplyHandakutenToLastCharacter(void)
{
    u8 lastCharIndex;
    u8 lastChar;

    lastCharIndex = GetPreviousTextCaretPosition();
    lastChar = sNamingScreen->textBuffer[lastCharIndex];
    if (CanApplyHandakutenToKana(lastChar))
    {
        ApplyHandakutenToKana(lastChar, lastCharIndex);
        return TRUE;
    }
    return FALSE;
}

static void BufferCharacter(u8 ch)
{
    u8 index = GetTextEntryPosition();

    sNamingScreen->textBuffer[index] = ch;
}

static bool8 IsDakutenKana(u8 ch)
{
    if ((ch >= 55 && ch <= 74)
     || (ch >= 135 && ch <= 139)
     || (ch >= 140 && ch <= 144)
     || (ch >= 145 && ch <= 149)
     || (ch >= 150 && ch <= 154))
        return TRUE;
    else
        return FALSE;
}

static bool8 IsHandakutenKana(u8 ch)
{
    if ((ch >= 75 && ch <= 79)
     || (ch >= 155 && ch <= 159))
        return TRUE;
    else
        return FALSE;
}

static bool8 CanApplyDakutenToKana(u8 ch)
{
    if ((ch >= 6 && ch <= 20)
     || (ch >= 26 && ch <= 30)
     || (ch >= 75 && ch <= 79)
     || (ch >= 86 && ch <= 100)
     || (ch >= 106 && ch <= 110)
     || (ch >= 155 && ch <= 159))
        return TRUE;
    else
        return FALSE;
}

static bool8 CanApplyHandakutenToKana(u8 ch)
{
    if ((ch >= 26 && ch <= 30)
     || (ch >= 70 && ch <= 74)
     || (ch >= 106 && ch <= 110)
     || (ch >= 150 && ch <= 154))
        return TRUE;
    else
        return FALSE;
}

static void ApplyDakutenToKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 6 && ch <= 10)
        modifiedChar = ch + 0x31;
    else if (ch >= 11 && ch <= 15)
        modifiedChar = ch + 0x31;
    else if (ch >= 16 && ch <= 20)
        modifiedChar = ch + 0x31;
    else if (ch >= 26 && ch <= 30)
        modifiedChar = ch + 0x2C;
    else if (ch >= 75 && ch <= 79)
        modifiedChar = ch + 0xFB;
    else if (ch >= 86 && ch <= 90)
        modifiedChar = ch + 0x31;
    else if (ch >= 91 && ch <= 95)
        modifiedChar = ch + 0x31;
    else if (ch >= 96 && ch <= 100)
        modifiedChar = ch + 0x31;
    else if (ch >= 106 && ch <= 110)
        modifiedChar = ch + 0x2C;
    else if (ch >= 155 && ch <= 159)
        modifiedChar = ch + 0xFB;
    sNamingScreen->textBuffer[textIndex] = modifiedChar;
}

static void ApplyHandakutenToKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 26 && ch <= 30)
        modifiedChar = ch + 0x31;
    else if (ch >= 70 && ch <= 74)
        modifiedChar = ch + 5;
    else if (ch >= 106 && ch <= 110)
        modifiedChar = ch + 0x31;
    else if (ch >= 150 && ch <= 154)
        modifiedChar = ch + 5;
    sNamingScreen->textBuffer[textIndex] = modifiedChar;
}

static void RemoveDakutenFromKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 55 && ch <= 59)
        modifiedChar = ch + 0xCF;
    else if (ch >= 60 && ch <= 64)
        modifiedChar = ch + 0xCF;
    else if (ch >= 65 && ch <= 69)
        modifiedChar = ch + 0xCF;
    else if (ch >= 70 && ch <= 74)
        modifiedChar = ch + 0xD4;
    else if (ch >= 135 && ch <= 139)
        modifiedChar = ch + 0xCF;
    else if (ch >= 140 && ch <= 144)
        modifiedChar = ch + 0xCF;
    else if (ch >= 145 && ch <= 149)
        modifiedChar = ch + 0xCF;
    else if (ch >= 150 && ch <= 154)
        modifiedChar = ch + 0xD4;
    sNamingScreen->textBuffer[textIndex] = modifiedChar;
}

static void RemoveHandakutenFromKana(u8 ch, u8 textIndex)
{
    u8 modifiedChar = ch;

    if (ch >= 75 && ch <= 79)
        modifiedChar = ch + 0xCF;
    else if (ch >= 155 && ch <= 159)
        modifiedChar = ch + 0xCF;
    sNamingScreen->textBuffer[textIndex] = modifiedChar;
}

static void SaveInputText(void)
{
    u8 i;

    for (i = 0; i < sNamingScreen->template->maxChars; i++)
    {
        if (sNamingScreen->textBuffer[i] != CHAR_SPACE && sNamingScreen->textBuffer[i] != EOS)
        {
            StringCopyN(sNamingScreen->destBuffer, sNamingScreen->textBuffer, sNamingScreen->template->maxChars + 1);
            break;
        }
    }
}

static void DisplaySentToPCMessage(void)
{
    StringCopy(gStringVar1, sNamingScreen->destBuffer);
    StringExpandPlaceholders(gStringVar4, gText_PkmnSentToPC);
    BasicInitMenuWindow(&gNamingScreenWindowTemplate);
    Menu_DisplayDialogueFrame();
    MenuPrintMessageDefaultCoords(gStringVar4);
}

static void LoadNamingScreenSpriteResources(void)
{
    LoadSpriteSheets(sSpriteSheets);
    LoadSpritePalettes(sSpritePalettes);
}

static void LoadNamingScreenBgTilesAndPalettes(void)
{
    LoadNamingScreenBgTiles();
    LoadPalettes();
}

static void LoadNamingScreenBgTiles(void)
{
    DmaCopy16Defvars(3, gNamingScreenMenu_Gfx, (void *)(VRAM + gMenuMessageBoxContentTileOffset * TILE_SIZE_4BPP), 64 * TILE_SIZE_4BPP);
    DmaCopy16Defvars(3, gNamingScreenMenu_Gfx, (void *)(VRAM + 2 * BG_CHAR_SIZE + gMenuMessageBoxContentTileOffset * TILE_SIZE_4BPP), 64 * TILE_SIZE_4BPP);
}

static void LoadPalettes(void)
{
    LoadPalette(gNamingScreenMenu_Pal, BG_PLTT_ID(0), 4 * PLTT_SIZE_4BPP);
}

static void LoadLowercaseKeyboardTilemap(u16 *);
static void LoadUppercaseKeyboardTilemap(u16 *);
static void LoadSymbolsKeyboardTilemap(u16 *);

static void (*const sKeyboardPageTilemapLoaders[][2])(u16 *) =
{
    [KBPAGE_LETTERS_UPPER]  = {LoadUppercaseKeyboardTilemap, LoadLowercaseKeyboardTilemap},
    [KBPAGE_LETTERS_LOWER]  = {LoadLowercaseKeyboardTilemap, LoadSymbolsKeyboardTilemap},
    [KBPAGE_SYMBOLS] = {LoadSymbolsKeyboardTilemap, LoadUppercaseKeyboardTilemap},
};

static void LoadInitialKeyboardPageTilemaps(void)
{
    u16 *const bgTilemapBuffers[] =
    {
        (u16 *)(BG_SCREEN_ADDR(28)),
        (u16 *)(BG_SCREEN_ADDR(29)),
    };

    sKeyboardPageTilemapLoaders[sNamingScreen->currentPage][0](bgTilemapBuffers[sNamingScreen->bgToReveal]);
    sKeyboardPageTilemapLoaders[sNamingScreen->currentPage][1](bgTilemapBuffers[sNamingScreen->bgToHide]);
}

static void LoadKeyboardPageOnDeckTilemap(void)
{
    u16 *const bgTilemapBuffers[] =
    {
        (u16 *)(BG_SCREEN_ADDR(28)),
        (u16 *)(BG_SCREEN_ADDR(29)),
    };

    sKeyboardPageTilemapLoaders[sNamingScreen->currentPage][1](bgTilemapBuffers[sNamingScreen->bgToHide]);
}

static void LoadLowercaseKeyboardTilemap(u16 *vramBuffer)
{
    CopyKeyboardTilemapToVram(vramBuffer, gNamingScreenKeyboardLower_Tilemap);
}

static void LoadUppercaseKeyboardTilemap(u16 *vramBuffer)
{
    CopyKeyboardTilemapToVram(vramBuffer, gNamingScreenKeyboardUpper_Tilemap);
}

static void LoadSymbolsKeyboardTilemap(u16 *vramBuffer)
{
    CopyKeyboardTilemapToVram(vramBuffer, gNamingScreenKeyboardSymbols_Tilemap);
}

static void LoadNamingScreenBackgroundTilemap(void)
{
    CopyBackgroundTilemapToVram(BG_SCREEN_ADDR(30), (const u16 *)gNamingScreenBackground_Tilemap);
}

static void CopyKeyboardTilemapToVram(u16 *vramBuffer, const u16 *src)
{
    s16 row;
    s16 col;

    for (row = 0; row < DISPLAY_TILE_HEIGHT; row++)
    {
        for (col = 0; col < DISPLAY_TILE_WIDTH; col++, src++)
        {
            vramBuffer[row * 32 + col] = *src + gMenuMessageBoxContentTileOffset;
        }
    }
}

static void CopyBackgroundTilemapToVram(u16 *vramBuffer, const u16 *src)
{
    s16 row;
    s16 col;

    for (row = 0; row < DISPLAY_TILE_HEIGHT; row++)
    {
        for (col = 0; col < DISPLAY_TILE_WIDTH; col++, src++)
        {
            vramBuffer[row * 32 + col] = *src + gMenuMessageBoxContentTileOffset;
        }
        src += 2;
    }
}

static void CallCurrentKeyboardPageDummy(void)
{
    NamingScreen_Dummy(sNamingScreen->currentPage, sNamingScreen->bgToReveal);
}

static void CallNextKeyboardPageDummy(void)
{
    NamingScreen_Dummy((sNamingScreen->currentPage + 1) % KBPAGE_COUNT, sNamingScreen->bgToHide);
}

static void NamingScreen_Dummy(u8 page, u8 bg)
{
}

static void PrintLowercaseKeyboardKeys(void);
static void PrintUppercaseKeyboardKeys(void);
static void PrintSymbolsKeyboardKeys(void);

static void (*const sKeyboardPageKeyPrinters[][2])(void) =
{
    [KBPAGE_LETTERS_UPPER]  = {PrintUppercaseKeyboardKeys, PrintLowercaseKeyboardKeys},
    [KBPAGE_LETTERS_LOWER]  = {PrintLowercaseKeyboardKeys, PrintSymbolsKeyboardKeys},
    [KBPAGE_SYMBOLS] = {PrintSymbolsKeyboardKeys, PrintUppercaseKeyboardKeys},
};

static const struct WindowTemplate *const sKeyboardPageWindowTemplates[][2][2] =
{
    [KBPAGE_LETTERS_UPPER]  = {
        {&gNamingScreenKeyboardUpperWindowTemplateBg1, &gNamingScreenKeyboardUpperWindowTemplateBg2},
        {&gNamingScreenKeyboardLowerWindowTemplateBg1, &gNamingScreenKeyboardLowerWindowTemplateBg2},
    },
    [KBPAGE_LETTERS_LOWER]  = {
        {&gNamingScreenKeyboardLowerWindowTemplateBg1, &gNamingScreenKeyboardLowerWindowTemplateBg2},
        {&gNamingScreenKeyboardSymbolsWindowTemplateBg1, &gNamingScreenKeyboardSymbolsWindowTemplateBg2},
    },
    [KBPAGE_SYMBOLS] = {
        {&gNamingScreenKeyboardSymbolsWindowTemplateBg1, &gNamingScreenKeyboardSymbolsWindowTemplateBg2},
        {&gNamingScreenKeyboardUpperWindowTemplateBg1, &gNamingScreenKeyboardUpperWindowTemplateBg2},
    },
};

static void DummyTextEntryTitlePreparation(void);
static void BufferSpeciesNameForTitle(void);

static void (*const sPrepareTextEntryTitleFuncs[])(void) =
{
    [NAMING_SCREEN_PLAYER]     = DummyTextEntryTitlePreparation,
    [NAMING_SCREEN_BOX]        = DummyTextEntryTitlePreparation,
    [NAMING_SCREEN_CAUGHT_MON] = BufferSpeciesNameForTitle,
    [NAMING_SCREEN_NICKNAME]   = BufferSpeciesNameForTitle,
};

static void DummyGenderIcon(void);
static void DrawGenderIcon(void);

static void (*const sDrawGenderIconFuncs[])(void) =
{
    [FALSE] = DummyGenderIcon,
    [TRUE]  = DrawGenderIcon,
};

static const u8 sKeyboardCharacters[KBPAGE_COUNT][KBROW_COUNT][20];  //forward declaration

static u8 GetCharAtKeyboardPos(s16 x, s16 y)
{
    return sKeyboardCharacters[sNamingScreen->currentPage][y][x];
}

static void DrawInitialKeyboardPageKeys(void)
{
    BasicInitMenuWindow(sKeyboardPageWindowTemplates[sNamingScreen->currentPage][0][sNamingScreen->bgToReveal]);
    sKeyboardPageKeyPrinters[sNamingScreen->currentPage][0]();
    BasicInitMenuWindow(sKeyboardPageWindowTemplates[sNamingScreen->currentPage][1][sNamingScreen->bgToHide]);
    sKeyboardPageKeyPrinters[sNamingScreen->currentPage][1]();
    CallCurrentKeyboardPageDummy();
    CallNextKeyboardPageDummy();
}

static void DrawKeyboardPageOnDeckKeys(void)
{
    BasicInitMenuWindow(sKeyboardPageWindowTemplates[sNamingScreen->currentPage][1][sNamingScreen->bgToHide]);
    sKeyboardPageKeyPrinters[sNamingScreen->currentPage][1]();
    CallNextKeyboardPageDummy();
}

static void PrintLowercaseKeyboardKeys(void)
{
    PrintKeyboardKeys(KBPAGE_LETTERS_LOWER);
}

static void PrintUppercaseKeyboardKeys(void)
{
    PrintKeyboardKeys(KBPAGE_LETTERS_UPPER);
}

static void PrintSymbolsKeyboardKeys(void)
{
    PrintKeyboardKeys(KBPAGE_SYMBOLS);
}

static void PrintKeyboardKeys(u8 page)  //print letters on page
{
    s16 i;
    s16 y;

    for (i = 0, y = 9; i < KBROW_COUNT; i++, y += 2)
        Menu_PrintText(sKeyboardCharacters[page][i], 3, y);
}

static void DrawTextEntryBox(void)
{
    BasicInitMenuWindow(&gNamingScreenTextEntryWindowTemplate);
    sPrepareTextEntryTitleFuncs[sNamingScreen->templateNum]();
    sDrawGenderIconFuncs[sNamingScreen->template->addGenderIcon]();
    Menu_PrintText(sNamingScreen->template->title, 9, 2);
}

static void DummyTextEntryTitlePreparation(void)
{
}

static void BufferSpeciesNameForTitle(void)
{
    StringCopy(gStringVar1, gSpeciesNames[(s16)sNamingScreen->speciesOrPlayerGender]);
}

static void DummyGenderIcon(void)
{
}

static void DrawGenderIcon(void)
{
    u8 text[2] = _("♂");

    if ((s16)sNamingScreen->monGender != MON_GENDERLESS)
    {
        if ((s16)sNamingScreen->monGender == MON_FEMALE)
            text[0] = CHAR_FEMALE;  //female symbol
        Menu_PrintText(text, 0x14, 4);
    }
}

static void DrawTextEntry(void)
{
    u8 *string = gStringVar1;

    string[0] = EXT_CTRL_CODE_BEGIN;
    string[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
    string[2] = 8;
    string[3] = EXT_CTRL_CODE_BEGIN;
    string[4] = EXT_CTRL_CODE_CLEAR;
    string[5] = 1;
    string += 6;
    StringCopy(string, sNamingScreen->textBuffer);
    BasicInitMenuWindow(&gNamingScreenTextEntryWindowTemplate);
    Menu_PrintText(gStringVar1, sNamingScreen->nameLeftOffset, 4);
}

//--------------------------------------------------
// Forward-declared variables
//--------------------------------------------------

static const struct NamingScreenTemplate sPlayerNamingScreenTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = PLAYER_NAME_LENGTH,
    .iconFunction = 1,
    .addGenderIcon = FALSE,
    .initialPage = KBPAGE_LETTERS_UPPER,
    .title = gText_YourName,
};

static const struct NamingScreenTemplate sPCBoxNamingTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = BOX_NAME_LENGTH,
    .iconFunction = 2,
    .addGenderIcon = FALSE,
    .initialPage = KBPAGE_LETTERS_UPPER,
    .title = gText_BoxName,
};

static const struct NamingScreenTemplate sMonNamingScreenTemplate =
{
    .copyExistingString = FALSE,
    .maxChars = POKEMON_NAME_LENGTH,
    .iconFunction = 3,
    .addGenderIcon = TRUE,
    .initialPage = KBPAGE_LETTERS_UPPER,
    .title = gText_PkmnsNickname,
};

static const struct NamingScreenTemplate *const sNamingScreenTemplates[] =
{
    [NAMING_SCREEN_PLAYER]     = &sPlayerNamingScreenTemplate,
    [NAMING_SCREEN_BOX]        = &sPCBoxNamingTemplate,
    [NAMING_SCREEN_CAUGHT_MON] = &sMonNamingScreenTemplate,
    [NAMING_SCREEN_NICKNAME]   = &sMonNamingScreenTemplate,
};

static const u8 sKeyboardCharacters[KBPAGE_COUNT][KBROW_COUNT][20] =
{
#if ENGLISH || ITALIAN || SPANISH
    [KBPAGE_LETTERS_UPPER] = {
        _(" A B C  D E F    . "),
        _(" G H I  J K L    , "),
        _(" M N O  P Q R S    "),
        _(" T U V  W X Y Z    "),
    },
    [KBPAGE_LETTERS_LOWER] = {
        _(" a b c  d e f    . "),
        _(" g h i  j k l    , "),
        _(" m n o  p q r s    "),
        _(" t u v  w x y z    "),
    },
#elif GERMAN
    [KBPAGE_LETTERS_UPPER] = {
        _("  ABCD   EFGH   .  "),
        _("  IJKL   MNOP   ,  "),
        _("  QRST   UVWX      "),
        _("  YZ     ÄÖÜ       "),
    },
    [KBPAGE_LETTERS_LOWER] = {
        _("  abcd   efgh   .  "),
        _("  ijkl   mnop   ,  "),
        _("  qrst   uvwx      "),
        _("  yz     äöü       "),
    },
#elif FRENCH
    [KBPAGE_LETTERS_UPPER] = {
        _("  ABCD   EFGH   .  "),
        _("  IJKL   MNOP   ,  "),
        _("  QRST   UVWX      "),
        _("  YZ     -         "),
    },
    [KBPAGE_LETTERS_LOWER] = {
        _("  abcd   efgh   .  "),
        _("  ijkl   mnop   ,  "),
        _("  qrst   uvwx      "),
        _("  yz     -         "),
    },
#endif
#if FRENCH
    [KBPAGE_SYMBOLS] = {
        _(" 0  1  2  3  4     "),
        _(" 5  6  7  8  9     "),
        _(" !  ?  ♂  ♀  /     "),
        _(" …  “  ”  ‘  '     "),
    },
#else
    [KBPAGE_SYMBOLS] = {
        _(" 0  1  2  3  4     "),
        _(" 5  6  7  8  9     "),
        _(" !  ?  ♂  ♀  /  -  "),
        _(" …  “  ”  ‘  '     "),
    },
#endif
};

static const struct OamData sOam_8x8 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = 0,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_16x16 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = 0,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOam_32x16 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = 0,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};


static const struct Subsprite sSubsprites_PageSwapFrame[] =
{
    {
        .x = -20,
        .y = -16,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 12,
        .y = -16,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = -20,
        .y = -8,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 5,
        .priority = 1
    },
    {
        .x = 12,
        .y = -8,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 9,
        .priority = 1
    },
    {
        .x = -20,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 10,
        .priority = 1
    },
    {
        .x = 12,
        .y = 0,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 14,
        .priority = 1
    },
    {
        .x = -20,
        .y = 8,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 15,
        .priority = 1
    },
    {
        .x = 12,
        .y = 8,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 19,
        .priority = 1
    }
};

const struct Subsprite gSubspriteTable_83CE4F0[] =
{
    {
        .x = -12,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 4,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 1,
        .priority = 1
    }
};

static const struct Subsprite sSubsprites_PageSwapText[] =
{
    {
        .x = -12,
        .y = -4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 4,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 2,
        .priority = 1
    }
};

static const struct Subsprite sSubsprites_Button[] =
{
    {
        .x = -20,
        .y = -12,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 1
    },
    {
        .x = 12,
        .y = -12,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 4,
        .priority = 1
    },
    {
        .x = -20,
        .y = -4,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 5,
        .priority = 1
    },
    {
        .x = 12,
        .y = -4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 9,
        .priority = 1
    },
    {
        .x = -20,
        .y = 4,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 10,
        .priority = 1
    },
    {
        .x = 12,
        .y = 4,
        .shape = SPRITE_SHAPE(8x8),
        .size = SPRITE_SIZE(8x8),
        .tileOffset = 14,
        .priority = 1
    }
};

static const struct Subsprite sSubsprites_PCIcon[] =
{
    {
        .x = -8,
        .y = -12,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 0,
        .priority = 3
    },
    {
        .x = -8,
        .y = -4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 2,
        .priority = 3
    },
    {
        .x = -8,
        .y = 4,
        .shape = SPRITE_SHAPE(16x8),
        .size = SPRITE_SIZE(16x8),
        .tileOffset = 4,
        .priority = 3
    }
};

static const struct SubspriteTable sSubspriteTable_PageSwapFrame[] = {
    { ARRAY_COUNT(sSubsprites_PageSwapFrame), sSubsprites_PageSwapFrame }
};

static const struct SubspriteTable sSubspriteTable_PageSwapText[] = {
    { ARRAY_COUNT(sSubsprites_PageSwapText), sSubsprites_PageSwapText },
    { ARRAY_COUNT(sSubsprites_PageSwapText), sSubsprites_PageSwapText },
    { ARRAY_COUNT(sSubsprites_PageSwapText), sSubsprites_PageSwapText }
};

static const struct SubspriteTable sSubspriteTable_Button[] = {
    { ARRAY_COUNT(sSubsprites_Button), sSubsprites_Button }
};

static const struct SubspriteTable sSubspriteTable_PCIcon[] = {
    { ARRAY_COUNT(sSubsprites_PCIcon), sSubsprites_PCIcon }
};

static const struct SpriteFrameImage sImageTable_PCIcon[] = {
    { sPCIconOff_Gfx, sizeof(sPCIconOff_Gfx) },
    { sPCIconOn_Gfx, sizeof(sPCIconOn_Gfx) }
};

static const union AnimCmd sAnim_Loop[] = {
    ANIMCMD_FRAME(0, 1),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_CursorSquish[] = {
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_END
};

static const union AnimCmd sAnim_PCIcon[] = {
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_FRAME(1, 2),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Loop[] = {
    sAnim_Loop
};

static const union AnimCmd *const sAnims_Cursor[] = {
    sAnim_Loop,
    sAnim_CursorSquish
};

static const union AnimCmd *const sAnims_PCIcon[] = {
    sAnim_PCIcon
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapFrame =
{
    .tileTag = GFXTAG_PAGE_SWAP_FRAME,
    .paletteTag = PALTAG_PAGE_SWAP,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_PageSwap
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapButton =
{
    .tileTag = GFXTAG_PAGE_SWAP_BUTTON,
    .paletteTag = PALTAG_PAGE_SWAP_LOWER,
    .oam = &sOam_32x16,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_PageSwapText =
{
    .tileTag = GFXTAG_PAGE_SWAP_LOWER,
    .paletteTag = PALTAG_PAGE_SWAP,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_BackButton =
{
    .tileTag = GFXTAG_BACK_BUTTON,
    .paletteTag = PALTAG_BACK_BUTTON,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_OkButton =
{
    .tileTag = GFXTAG_OK_BUTTON,
    .paletteTag = PALTAG_OK_BUTTON,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteTemplate sSpriteTemplate_Cursor =
{
    .tileTag = GFXTAG_CURSOR,
    .paletteTag = PALTAG_CURSOR,
    .oam = &sOam_16x16,
    .anims = sAnims_Cursor,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Cursor
};

static const struct SpriteTemplate sSpriteTemplate_InputArrow =
{
    .tileTag = GFXTAG_INPUT_ARROW,
    .paletteTag = PALTAG_PAGE_SWAP_OTHERS,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_InputArrow
};

static const struct SpriteTemplate sSpriteTemplate_Underscore =
{
    .tileTag = GFXTAG_UNDERSCORE,
    .paletteTag = PALTAG_PAGE_SWAP_OTHERS,
    .oam = &sOam_8x8,
    .anims = sAnims_Loop,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Underscore
};

static const struct SpriteTemplate sSpriteTemplate_PCIcon =
{
    .tileTag = TAG_NONE,
    .paletteTag = PALTAG_MENU,
    .oam = &sOam_8x8,
    .anims = sAnims_PCIcon,
    .images = sImageTable_PCIcon,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct SpriteSheet sSpriteSheets[] = {
    { gNamingScreenBackButton_Gfx, 15 * TILE_SIZE_4BPP, GFXTAG_BACK_BUTTON },
    { gNamingScreenOKButton_Gfx, 15 * TILE_SIZE_4BPP, GFXTAG_OK_BUTTON },
    { gNamingScreenPageSwapFrame_Gfx, 20 * TILE_SIZE_4BPP, GFXTAG_PAGE_SWAP_FRAME },
    { gNamingScreenPageSwapButton_Gfx, 8 * TILE_SIZE_4BPP, GFXTAG_PAGE_SWAP_BUTTON },
    { gNamingScreenPageSwapLower_Gfx, 3 * TILE_SIZE_4BPP, GFXTAG_PAGE_SWAP_LOWER },
    { gNamingScreenPageSwapUpper_Gfx, 3 * TILE_SIZE_4BPP, GFXTAG_PAGE_SWAP_UPPER },
    { gNamingScreenPageSwapOthers_Gfx, 3 * TILE_SIZE_4BPP, GFXTAG_PAGE_SWAP_OTHERS },
    { gNamingScreenCursor_Gfx, 4 * TILE_SIZE_4BPP, GFXTAG_CURSOR },
    { gNamingScreenCursorSquished_Gfx, 4 * TILE_SIZE_4BPP, GFXTAG_CURSOR_SQUISHED },
    { gNamingScreenCursorFilled_Gfx, 4 * TILE_SIZE_4BPP, GFXTAG_CURSOR_FILLED },
    { gNamingScreenInputArrow_Gfx, TILE_SIZE_4BPP, GFXTAG_INPUT_ARROW },
    { gNamingScreenUnderscore_Gfx, TILE_SIZE_4BPP, GFXTAG_UNDERSCORE },
    {}
};

static const struct SpritePalette sSpritePalettes[] = {
    {gNamingScreenMenu_Pal[0], PALTAG_MENU},
    {gNamingScreenMenu_Pal[1], PALTAG_PAGE_SWAP_LOWER},
    {gNamingScreenMenu_Pal[2], PALTAG_PAGE_SWAP_UPPER},
    {gNamingScreenMenu_Pal[3], PALTAG_PAGE_SWAP_OTHERS},
    {gNamingScreenMenu_Pal[4], PALTAG_PAGE_SWAP},
    {gNamingScreenMenu_Pal[5], PALTAG_CURSOR},
    {gNamingScreenMenu_Pal[4], PALTAG_BACK_BUTTON},
    {}
};

const u16 gNamingScreenKeyboardLower_Tilemap[] = INCBIN_U16("graphics/naming_screen/keyboard_lower.bin");

const u16 gNamingScreenKeyboardUpper_Tilemap[] = INCBIN_U16("graphics/naming_screen/keyboard_upper.bin");

const u16 gNamingScreenKeyboardSymbols_Tilemap[] = INCBIN_U16("graphics/naming_screen/keyboard_symbols.bin");

