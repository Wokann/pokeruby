#include "global.h"
#include "main.h"
#include "battle_main.h"
#include "contest.h"
#include "contest_effect.h"
#include "data.h"
#include "event_data.h"
#include "ewram.h"
#include "field_screen_effect.h"
#include "move_relearner.h"
#include "menu.h"
#include "menu_cursor.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon.h"
#include "pokemon_summary_screen.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"

/*
 * Move relearner state machine
 * ------------------------
 *
 * Entry point: TeachMoveRelearnerMove
 *
 * TeachMoveRelearnerMove
 * Task_WaitForFadeOut
 * CB2_InitLearnMove
 *   - Builds the move list in shared memory and creates four arrow sprites
 *     and sixteen hearts. CB2_MoveRelearnerMain redraws the cursor, move list
 *     and current move information as requested by the menu.
 *   - Left and right switch display modes. L and R do the same in LR mode.
 * DoMoveRelearnerMain: MENU_STATE_FADE_TO_BLACK
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_FADE
 *   - Go to MENU_STATE_IDLE_BATTLE_MODE
 *
 * DoMoveRelearnerMain: MENU_STATE_SETUP_BATTLE_MODE
 * DoMoveRelearnerMain: MENU_STATE_IDLE_BATTLE_MODE
 *   - If the player selected a move (pressed A), go to MENU_STATE_PRINT_TEACH_MOVE_PROMPT.
 *   - If the player pressed B or selected Exit, go to MENU_STATE_PRINT_GIVE_UP_PROMPT.
 *   - If the player pressed left or right, swap the move display window to contest mode,
 *     and go to MENU_STATE_SETUP_CONTEST_MODE.
 *
 * DoMoveRelearnerMain: MENU_STATE_SETUP_CONTEST_MODE
 * DoMoveRelearnerMain: MENU_STATE_IDLE_CONTEST_MODE
 *   - If the player selected a move, go to MENU_STATE_PRINT_TEACH_MOVE_PROMPT.
 *   - If the player pressed B or selected Exit, go to MENU_STATE_PRINT_GIVE_UP_PROMPT.
 *   - If the player pressed left or right, swap the move display window to battle mode,
 *     and go to MENU_STATE_SETUP_BATTLE_MODE.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_TEACH_MOVE_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_TEACH_MOVE_CONFIRM
 *   - Wait for the player to confirm.
 *   - If cancelled, go to either MENU_STATE_SETUP_BATTLE_MODE or MENU_STATE_SETUP_CONTEST_MODE.
 *   - If confirmed and the pokemon had an empty move slot, set VAR_0x8004 to TRUE and go to
 *     MENU_STATE_PRINT_TEXT_THEN_FANFARE.
 *   - If confirmed and the pokemon doesn't have an empty move slot, go to
 *     MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_TRYING_TO_LEARN
 * DoMoveRelearnerMain: MENU_STATE_CONFIRM_DELETE_OLD_MOVE
 *   - If the player confirms, go to MENU_STATE_PRINT_WHICH_MOVE_PROMPT.
 *   - If the player cancels, go to MENU_STATE_PRINT_STOP_TEACHING
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_STOP_TEACHING
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_STOP_TEACHING
 * DoMoveRelearnerMain: MENU_STATE_CONFIRM_STOP_TEACHING
 *   - If the player confirms, go to MENU_STATE_CHOOSE_SETUP_STATE.
 *   - If the player cancels, go back to MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_WHICH_MOVE_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN
 *   - Go to ShowSelectMovePokemonSummaryScreen. When done, control returns to
 *     CB2_InitLearnMoveReturnFromSelectMove.
 *
 * DoMoveRelearnerMain: MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE
 * DoMoveRelearnerMain: MENU_STATE_PRINT_TEXT_THEN_FANFARE
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_FANFARE
 * DoMoveRelearnerMain: MENU_STATE_WAIT_FOR_A_BUTTON
 * DoMoveRelearnerMain: MENU_STATE_FADE_AND_RETURN
 * DoMoveRelearnerMain: MENU_STATE_RETURN_TO_FIELD
 *   - Return to the field via CB2_ReturnToField.
 *
 * DoMoveRelearnerMain: MENU_STATE_PRINT_GIVE_UP_PROMPT
 * DoMoveRelearnerMain: MENU_STATE_GIVE_UP_CONFIRM
 *   - If the player confirms, go to MENU_STATE_FADE_AND_RETURN, and set VAR_0x8004 to FALSE.
 *   - If the player cancels, go to either MENU_STATE_SETUP_BATTLE_MODE or
 *     MENU_STATE_SETUP_CONTEST_MODE.
 *
 * CB2_InitLearnMoveReturnFromSelectMove:
 *   - Do most of the same stuff as CB2_InitLearnMove.
 * DoMoveRelearnerMain: MENU_STATE_FADE_FROM_SUMMARY_SCREEN
 * DoMoveRelearnerMain: MENU_STATE_TRY_OVERWRITE_MOVE
 *   - If any of the pokemon's existing moves were chosen, overwrite the move and
 *     go to MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE and set VAR_0x8004 to TRUE.
 *   - If the player pressed B or selected the move being taught (MAX_MON_MOVES),
 *     go to MENU_STATE_PRINT_STOP_TEACHING.
 *
 */

#define MENU_STATE_FADE_TO_BLACK 0
#define MENU_STATE_WAIT_FOR_FADE 1
#define MENU_STATE_UNREACHABLE 2
#define MENU_STATE_SETUP_BATTLE_MODE 3
#define MENU_STATE_IDLE_BATTLE_MODE 4
#define MENU_STATE_SETUP_CONTEST_MODE 5
#define MENU_STATE_IDLE_CONTEST_MODE 6
// State 7 is skipped.
#define MENU_STATE_PRINT_TEACH_MOVE_PROMPT 8
#define MENU_STATE_TEACH_MOVE_CONFIRM 9
// States 10 and 11 are skipped.
#define MENU_STATE_PRINT_GIVE_UP_PROMPT 12
#define MENU_STATE_GIVE_UP_CONFIRM 13
#define MENU_STATE_FADE_AND_RETURN 14
#define MENU_STATE_RETURN_TO_FIELD 15
#define MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT 16
#define MENU_STATE_WAIT_FOR_TRYING_TO_LEARN 17
#define MENU_STATE_CONFIRM_DELETE_OLD_MOVE 18
#define MENU_STATE_PRINT_WHICH_MOVE_PROMPT 19
#define MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN 20
// The summary screen leads to state 28, bypassing cases 21 and 22. There is no case 23.
#define MENU_STATE_PRINT_STOP_TEACHING 24
#define MENU_STATE_WAIT_FOR_STOP_TEACHING 25
#define MENU_STATE_CONFIRM_STOP_TEACHING 26
#define MENU_STATE_CHOOSE_SETUP_STATE 27
#define MENU_STATE_FADE_FROM_SUMMARY_SCREEN 28
#define MENU_STATE_TRY_OVERWRITE_MOVE 29
#define MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE 30
#define MENU_STATE_PRINT_TEXT_THEN_FANFARE 31
#define MENU_STATE_WAIT_FOR_FANFARE 32
#define MENU_STATE_WAIT_FOR_A_BUTTON 33

// The different versions of hearts are selected using animation
// commands.
enum {
    APPEAL_HEART_EMPTY,
    APPEAL_HEART_FULL,
    JAM_HEART_EMPTY,
    JAM_HEART_FULL,
};

#define GFXTAG_UI       5525
#define PALTAG_UI       5526

#define MAX_RELEARNER_MOVES max(MAX_LEVEL_UP_MOVES, 25)
#define MOVE_TUTOR_MOVE_NAME_SIZE 25
#define MOVE_TUTOR_LIST_ROWS 3

struct MoveTutorMenu
{
    u8 state;
    u8 filler1;
    u8 unk2;
    u8 spriteIDs[20];
    u8 filler17;
    u8 cursorPos;
    u8 curMenuChoice;
    u8 numMenuChoices;
    u8 menuSelection;
    u8 previousCursorPos;
    bool8 redrawCursor;
    bool8 redrawMoveSelectionWindow;
    u16 movesToLearn[MAX_RELEARNER_MOVES];
    u8 moveNames[MAX_RELEARNER_MOVES][MOVE_TUTOR_MOVE_NAME_SIZE];
    bool8 redrawMoveInfoWindow;
    bool8 showContestInfo;
    u8 partyMonIndex;
    u8 forgetMoveIndex;
};

static struct MoveTutorMenu *sMoveRelearnerStruct;

static const u16 sUI_Pal[] = INCGFX_U16("graphics/interface/ui_learn_move.png", ".gbapal");

// The menu uses both the arrows and the hearts in this sheet.
static const u8 sUI_Tiles[] = INCGFX_U8("graphics/interface/ui_learn_move.png", ".4bpp");

const u8 gMoveTutorMenuWindowFrameDimensions[][4] =
{
    { 0,  0,  9, 13},
    {10,  0, 29,  7},
    { 2, 14, 27, 19},
    {10,  8, 29, 13},
};

struct MoveTutorMoveInfoHeaders
{
    const u8 *text;
    u8 left;
    u8 top;
    u8 index; // unused
};

const struct MoveTutorMoveInfoHeaders gMoveTutorMoveInfoHeaders[][4] =
{
    {
        {gText_MoveRelearnerBattleMoves,   1, 1, 0},
        {gText_MoveRelearnerPower,    1, 4, 1},
        {gText_MoveRelearnerAccuracy, 1, 9, 2},
        {NULL,               0, 0, 0},
    },
    {
        {gText_MoveRelearnerContestMovesTitle,  1, 1, 0},
        {gText_MoveRelearnerAppeal,   1, 4, 1},
        {gText_MoveRelearnerJam,      1, 9, 2},
        {NULL,               0, 0, 0},
    },
};

// XXX: What are these for?
const u32 unkDataFF00FFEF = 0xFF00FFEF;
const u8 *const gTileBuffer_ = gTileBuffer;

static const struct OamData sHeartSpriteOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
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

const struct OamData gHorizontalArrowSpriteOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct OamData gVerticalArrowSpriteOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gAnim_HorizontalArrowLeft[] =
{
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_END,
};

const union AnimCmd gAnim_HorizontalArrowRight[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gAnims_HorizontalArrow[] =
{
    gAnim_HorizontalArrowLeft,
    gAnim_HorizontalArrowRight,
};

static const struct SpriteSheet sMoveRelearnerSpriteSheet =
{
    .data = sUI_Tiles,
    .size = sizeof(sUI_Tiles),
    .tag = GFXTAG_UI
};

static const struct SpritePalette sMoveRelearnerPalette =
{
    .data = sUI_Pal,
    .tag = PALTAG_UI
};

static void UpdateMoveTutorMenuCursorPosition(struct Sprite *sprite);

const struct SpriteTemplate gHorizontalArrowSpriteTemplate =
{
    .tileTag = GFXTAG_UI,
    .paletteTag = PALTAG_UI,
    .oam = &gHorizontalArrowSpriteOamData,
    .anims = gAnims_HorizontalArrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateMoveTutorMenuCursorPosition,
};

const union AnimCmd gAnim_VerticalArrowDown[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd gAnim_VerticalArrowUp[] =
{
    ANIMCMD_FRAME(6, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gAnims_VerticalArrow[] =
{
    gAnim_VerticalArrowDown,
    gAnim_VerticalArrowUp,
};

const struct SpriteTemplate gVerticalArrowSpriteTemplate =
{
    .tileTag = GFXTAG_UI,
    .paletteTag = PALTAG_UI,
    .oam = &gVerticalArrowSpriteOamData,
    .anims = gAnims_VerticalArrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateMoveTutorMenuCursorPosition,
};

static const union AnimCmd sHeartSprite_AppealEmptyFrame[] =
{
    ANIMCMD_FRAME(8, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd sHeartSprite_AppealFullFrame[] =
{
    ANIMCMD_FRAME(9, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd sHeartSprite_JamEmptyFrame[] =
{
    ANIMCMD_FRAME(10, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd sHeartSprite_JamFullFrame[] =
{
    ANIMCMD_FRAME(11, 5, FALSE, FALSE),
    ANIMCMD_END
};

static const union AnimCmd *const sHeartSpriteAnimationCommands[] =
{
    [APPEAL_HEART_EMPTY] = sHeartSprite_AppealEmptyFrame,
    [APPEAL_HEART_FULL] = sHeartSprite_AppealFullFrame,
    [JAM_HEART_EMPTY] = sHeartSprite_JamEmptyFrame,
    [JAM_HEART_FULL] = sHeartSprite_JamFullFrame,
};

static const struct SpriteTemplate sConstestMoveHeartSprite =
{
    .tileTag = GFXTAG_UI,
    .paletteTag = PALTAG_UI,
    .oam = &sHeartSpriteOamData,
    .anims = sHeartSpriteAnimationCommands,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = UpdateMoveTutorMenuCursorPosition,
};

const u8 gString_AkitoMori[] = _("あきと");  // programmer Akito Mori?

static void DoMoveRelearnerMain(void);
static void CreateLearnableMovesList(void);
static void CreateUISprites(void);
static void CB2_MoveRelearnerMain(void);
static void Task_WaitForFadeOut(u8 taskId);
static void CB2_InitLearnMove(void);
static void CB2_InitLearnMoveReturnFromSelectMove(void);
static void DrawLearnMoveMenuWindow(void);
static void DrawBattleMoveInfoHeaders(bool8 noTeachMoveText);
static u8 ChangeToContestMoveInfoWindow(void);
static void DrawContestMoveInfoHeaders(bool8 noTeachMoveText);
static u8 ChangeToBattleMoveInfoWindow(void);
static void ResetMoveTutorMenu(void);
static void HandleMoveTutorMenuInput(void);
static void DrawMoveSelectionWindow(void);
static void DrawMoveInfoWindow(bool8 contestInfo, int unused);
static void RedrawMoveInfoWindow(void);

static void VBlankCB_MoveRelearner(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

// Script arguments: The Pokémon to teach is in VAR_0x8004
void TeachMoveRelearnerMove(void)
{
    LockPlayerFieldControls();
    CreateTask(Task_WaitForFadeOut, 10);
    // Fade to black
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
}

static void Task_WaitForFadeOut(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_InitLearnMove);
        gFieldCallback = FieldCB_ContinueScriptHandleMusic;
        DestroyTask(taskId);
    }
}

static void CB2_InitLearnMove(void)
{
    REG_DISPCNT = 0;
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    sMoveRelearnerStruct = eMoveTutorMenu;
    ResetMoveTutorMenu();
    sMoveRelearnerStruct->partyMonIndex = gSpecialVar_0x8004;
    CreateLearnableMovesList();
    SetVBlankCallback(VBlankCB_MoveRelearner);

    Text_LoadWindowTemplate(&gMoveTutorMenuFramesWindowTemplate);
    InitMenuWindow(&gMoveTutorMenuFramesWindowTemplate);
    Menu_EraseScreen();

    Text_LoadWindowTemplate(&gMenuTextWindowTemplate);
    InitMenuWindow(&gMenuTextWindowTemplate);
    Menu_EraseScreen();

    REG_BG0VOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1HOFS = 0;

    LoadSpriteSheet(&sMoveRelearnerSpriteSheet);
    LoadSpritePalette(&sMoveRelearnerPalette);
    CreateUISprites();
    FillPalette(RGB_BLACK, 0, PLTT_SIZEOF(1));
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    SetMainCallback2(CB2_MoveRelearnerMain);
}

static void CB2_InitLearnMoveReturnFromSelectMove(void)
{
    ResetSpriteData();
    FreeAllSpritePalettes();
    ResetTasks();
    sMoveRelearnerStruct = eMoveTutorMenu;
    CreateLearnableMovesList();
    sMoveRelearnerStruct->forgetMoveIndex = gSpecialVar_0x8005;
    SetVBlankCallback(VBlankCB_MoveRelearner);

    Text_LoadWindowTemplate(&gMoveTutorMenuFramesWindowTemplate);
    InitMenuWindow(&gMoveTutorMenuFramesWindowTemplate);
    Menu_EraseScreen();

    Text_LoadWindowTemplate(&gMenuTextWindowTemplate);
    InitMenuWindow(&gMenuTextWindowTemplate);
    Menu_EraseScreen();

    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
    REG_BG0VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1HOFS = 0;

    LoadSpriteSheet(&sMoveRelearnerSpriteSheet);
    LoadSpritePalette(&sMoveRelearnerPalette);
    CreateUISprites();
    FillPalette(RGB_BLACK, 0, PLTT_SIZEOF(1));
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
    SetMainCallback2(CB2_MoveRelearnerMain);
}

static void CB2_MoveRelearnerMain(void)
{
    DoMoveRelearnerMain();
    if (sMoveRelearnerStruct->redrawCursor)
    {
        sMoveRelearnerStruct->redrawCursor = FALSE;
        SetBlendedOutlineCursorPosition(0x58, (sMoveRelearnerStruct->cursorPos * 2 + 1) * 8);
    }
    if (sMoveRelearnerStruct->redrawMoveSelectionWindow)
    {
        sMoveRelearnerStruct->redrawMoveSelectionWindow = FALSE;
        DrawMoveSelectionWindow();
    }
    if (sMoveRelearnerStruct->redrawMoveInfoWindow)
    {
        DrawMoveInfoWindow(sMoveRelearnerStruct->showContestInfo, 1);
        sMoveRelearnerStruct->redrawMoveInfoWindow = FALSE;
    }
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void PrintMessageWithPlaceholders(const u8 *src)
{
    StringExpandPlaceholders(gStringVar4, src);
    MenuPrintMessage(gStringVar4, 3, 15);
}

// See the state machine doc at the top of the file.
static void DoMoveRelearnerMain(void)
{
    switch (sMoveRelearnerStruct->state)
    {
    case MENU_STATE_FADE_TO_BLACK:
        sMoveRelearnerStruct->state++;
        DrawLearnMoveMenuWindow();
        DrawBattleMoveInfoHeaders(FALSE);
        DrawMoveSelectionWindow();
        gSprites[1].x = 0x48;
        sMoveRelearnerStruct->redrawMoveInfoWindow = TRUE;
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_1D_MAP;
        break;
    case MENU_STATE_WAIT_FOR_FADE:
        if (!gPaletteFade.active)
        {
            sMoveRelearnerStruct->state = MENU_STATE_IDLE_BATTLE_MODE;
        }
        break;
    case MENU_STATE_UNREACHABLE:
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_SETUP_BATTLE_MODE:
        DrawBattleMoveInfoHeaders(FALSE);
        DrawMoveSelectionWindow();
        sMoveRelearnerStruct->redrawMoveInfoWindow = TRUE;
        sMoveRelearnerStruct->state++;
        gSprites[1].x = 0x48;
        break;
    case MENU_STATE_IDLE_BATTLE_MODE:
        if (!ChangeToContestMoveInfoWindow())
            HandleMoveTutorMenuInput();
        break;
    case MENU_STATE_SETUP_CONTEST_MODE:
        DrawContestMoveInfoHeaders(FALSE);
        DrawMoveSelectionWindow();
        sMoveRelearnerStruct->redrawMoveInfoWindow = TRUE;
        gSprites[1].x = 0x48;
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_IDLE_CONTEST_MODE:
        if (!ChangeToBattleMoveInfoWindow())
            HandleMoveTutorMenuInput();
        break;
    case MENU_STATE_PRINT_TEACH_MOVE_PROMPT:
        if (Menu_UpdateWindowText())
        {
            DisplayYesNoMenu(21, 7, 1);
            sMoveRelearnerStruct->state++;
        }
        break;
    case MENU_STATE_TEACH_MOVE_CONFIRM:
        {
            s8 selection = Menu_ProcessYesNoInputNoWrap();
            if (selection == 0)
            {
                RedrawMoveInfoWindow();
                if (GiveMoveToMon(&gPlayerParty[sMoveRelearnerStruct->partyMonIndex], sMoveRelearnerStruct->movesToLearn[sMoveRelearnerStruct->menuSelection]) != MON_HAS_MAX_MOVES)
                {
                    PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnLearnedMove);
                    gSpecialVar_0x8004 = TRUE;
                    sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEXT_THEN_FANFARE;
                }
                else
                {
                    sMoveRelearnerStruct->state = MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT;
                }
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                RedrawMoveInfoWindow();
                if (sMoveRelearnerStruct->showContestInfo == FALSE)
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                if (sMoveRelearnerStruct->showContestInfo == TRUE)
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
            }
        }
        break;
    case MENU_STATE_PRINT_GIVE_UP_PROMPT:
        if (Menu_UpdateWindowText())
        {
            DisplayYesNoMenu(21, 7, 1);
            sMoveRelearnerStruct->state++;
        }
        break;
    case MENU_STATE_GIVE_UP_CONFIRM:
        {
            s8 selection = Menu_ProcessYesNoInputNoWrap();

            if (selection == 0)
            {
                RedrawMoveInfoWindow();
                gSpecialVar_0x8004 = selection;
                sMoveRelearnerStruct->state = MENU_STATE_FADE_AND_RETURN;
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                RedrawMoveInfoWindow();
                if (sMoveRelearnerStruct->showContestInfo == FALSE)
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                if (sMoveRelearnerStruct->showContestInfo == TRUE)
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
            }
        }
        break;
    case MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT:
        PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnTryingToLearnMove);
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_WAIT_FOR_TRYING_TO_LEARN:
        if (Menu_UpdateWindowText())
        {
            DisplayYesNoMenu(21, 7, 1);
            sMoveRelearnerStruct->state = MENU_STATE_CONFIRM_DELETE_OLD_MOVE;
        }
        break;
    case MENU_STATE_CONFIRM_DELETE_OLD_MOVE:
        {
            s8 selection = Menu_ProcessYesNoInputNoWrap();

            if (selection == 0)
            {
                RedrawMoveInfoWindow();
                PrintMessageWithPlaceholders(gText_MoveRelearnerWhichMoveToForget);
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_WHICH_MOVE_PROMPT;
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                RedrawMoveInfoWindow();
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_STOP_TEACHING;
            }
        }
        break;
    case MENU_STATE_PRINT_STOP_TEACHING:
        PrintMessageWithPlaceholders(gText_MoveRelearnerStopTryingToTeachMove);
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_WAIT_FOR_STOP_TEACHING:
        if (Menu_UpdateWindowText())
        {
            sMoveRelearnerStruct->state = MENU_STATE_CONFIRM_STOP_TEACHING;
            DisplayYesNoMenu(21, 7, 1);
        }
        break;
    case MENU_STATE_CONFIRM_STOP_TEACHING:
        {
            s8 selection = Menu_ProcessYesNoInputNoWrap();

            if (selection == 0)
            {
                RedrawMoveInfoWindow();
                sMoveRelearnerStruct->state = MENU_STATE_CHOOSE_SETUP_STATE;
            }
            else if (selection == MENU_B_PRESSED || selection == 1)
            {
                RedrawMoveInfoWindow();

                // What's the point? It gets set to MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT, anyway.
                if (sMoveRelearnerStruct->showContestInfo == FALSE)
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
                if (sMoveRelearnerStruct->showContestInfo == TRUE)
                    sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_TRYING_TO_LEARN_PROMPT;
            }
        }
        break;
    case MENU_STATE_CHOOSE_SETUP_STATE:
        if (Menu_UpdateWindowText())
        {
            if (sMoveRelearnerStruct->showContestInfo == FALSE)
                sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
            if (sMoveRelearnerStruct->showContestInfo == TRUE)
                sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
        }
        break;
    case MENU_STATE_PRINT_WHICH_MOVE_PROMPT:
        if (Menu_UpdateWindowText())
        {
            sMoveRelearnerStruct->state = MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        break;
    case MENU_STATE_SHOW_MOVE_SUMMARY_SCREEN:
        if (!gPaletteFade.active)
        {
            ShowSelectMovePokemonSummaryScreen(gPlayerParty, sMoveRelearnerStruct->partyMonIndex, gPlayerPartyCount - 1, CB2_InitLearnMoveReturnFromSelectMove, sMoveRelearnerStruct->movesToLearn[sMoveRelearnerStruct->menuSelection]);
            sMoveRelearnerStruct->state = MENU_STATE_FADE_FROM_SUMMARY_SCREEN;
        }
        break;
    case 21:
        if (Menu_UpdateWindowText())
            sMoveRelearnerStruct->state = MENU_STATE_FADE_AND_RETURN;
        break;
    case 22:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        break;
    case MENU_STATE_FADE_AND_RETURN:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sMoveRelearnerStruct->state++;
        break;
    case MENU_STATE_RETURN_TO_FIELD:
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_ReturnToField);
        break;
    case MENU_STATE_FADE_FROM_SUMMARY_SCREEN:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        sMoveRelearnerStruct->state++;
        DrawLearnMoveMenuWindow();
        DrawMoveSelectionWindow();
        if (sMoveRelearnerStruct->showContestInfo == FALSE)
            DrawBattleMoveInfoHeaders(TRUE);
        if (sMoveRelearnerStruct->showContestInfo == TRUE)
        {
            gSprites[1].x = 0x48;
            DrawContestMoveInfoHeaders(TRUE);
        }
        DrawMoveInfoWindow(sMoveRelearnerStruct->showContestInfo, 1);
        break;
    case MENU_STATE_TRY_OVERWRITE_MOVE:
        if (!gPaletteFade.active)
        {
            if (sMoveRelearnerStruct->forgetMoveIndex == MAX_MON_MOVES)
            {
                sMoveRelearnerStruct->state = MENU_STATE_PRINT_STOP_TEACHING;
            }
            else
            {
                u16 moveId = GetMonData(&gPlayerParty[sMoveRelearnerStruct->partyMonIndex], MON_DATA_MOVE1 + sMoveRelearnerStruct->forgetMoveIndex);

                StringCopy(gStringVar3, gMoveNames[moveId]);
                RemoveMonPPBonus(&gPlayerParty[sMoveRelearnerStruct->partyMonIndex], sMoveRelearnerStruct->forgetMoveIndex);
                SetMonMoveSlot(&gPlayerParty[sMoveRelearnerStruct->partyMonIndex], sMoveRelearnerStruct->movesToLearn[sMoveRelearnerStruct->menuSelection], sMoveRelearnerStruct->forgetMoveIndex);
                StringCopy(gStringVar2, gMoveNames[sMoveRelearnerStruct->movesToLearn[sMoveRelearnerStruct->menuSelection]]);
                PrintMessageWithPlaceholders(gText_MoveRelearnerAndPoof);
                sMoveRelearnerStruct->state = MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE;
                gSpecialVar_0x8004 = TRUE;
            }
        }
        break;
    case MENU_STATE_DOUBLE_FANFARE_FORGOT_MOVE:
        if (Menu_UpdateWindowText())
        {
            PrintMessageWithPlaceholders(gText_MoveRelearnerPkmnForgotMoveAndLearnedNew);
            sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEXT_THEN_FANFARE;
            PlayFanfare(MUS_LEVEL_UP);
        }
        break;
    case MENU_STATE_PRINT_TEXT_THEN_FANFARE:
        if (Menu_UpdateWindowText())
        {
            PlayFanfare(MUS_LEVEL_UP);
            sMoveRelearnerStruct->state = MENU_STATE_WAIT_FOR_FANFARE;
        }
        break;
    case MENU_STATE_WAIT_FOR_FANFARE:
        if (IsFanfareTaskInactive())
        {
            sMoveRelearnerStruct->state = MENU_STATE_WAIT_FOR_A_BUTTON;
        }
        break;
    case MENU_STATE_WAIT_FOR_A_BUTTON:
        if (JOY_NEW(A_BUTTON))
        {
            PlaySE(SE_SELECT);
            sMoveRelearnerStruct->state = MENU_STATE_FADE_AND_RETURN;
        }
        break;
    }
}

static void DrawLearnMoveMenuWindow(void)
{
    u32 i;

    BasicInitMenuWindow(&gMoveTutorMenuFramesWindowTemplate);
    for (i = 0; i < ARRAY_COUNT(gMoveTutorMenuWindowFrameDimensions); i++)
    {
        Menu_DrawStdWindowFrame(
          gMoveTutorMenuWindowFrameDimensions[i][0],
          gMoveTutorMenuWindowFrameDimensions[i][1],
          gMoveTutorMenuWindowFrameDimensions[i][2],
          gMoveTutorMenuWindowFrameDimensions[i][3]);
    }
    BasicInitMenuWindow(&gMenuTextWindowTemplate);
}

static void DrawBattleMoveInfoHeaders(bool8 noTeachMoveText)
{
    s32 i;

    gSprites[sMoveRelearnerStruct->spriteIDs[0]].invisible = FALSE;
    gSprites[sMoveRelearnerStruct->spriteIDs[1]].invisible = FALSE;

    for (i = 0; i < 16; i++)
        gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]].invisible = TRUE;

    for (i = 0; gMoveTutorMoveInfoHeaders[0][i].text != NULL; i++)
    {
        AlignStringInMenuWindow(gTileBuffer, gMoveTutorMoveInfoHeaders[0][i].text, 64, 2);
        Menu_PrintText(gTileBuffer, gMoveTutorMoveInfoHeaders[0][i].left, gMoveTutorMoveInfoHeaders[0][i].top);
    }

    if (!noTeachMoveText)
        Menu_PrintTextAndClearRemainingRows(gText_TeachWhichMoveToPkmn, 24, 120, 192, 32, 1);
}

static u8 ChangeToContestMoveInfoWindow(void)
{
    u32 result = JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT);

    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR
     && (JOY_NEW(L_BUTTON) || JOY_NEW(R_BUTTON)))
        result++;

    if (result != 0)
    {
        PlaySE(SE_SELECT);
        sMoveRelearnerStruct->state = MENU_STATE_SETUP_CONTEST_MODE;
        sMoveRelearnerStruct->showContestInfo = TRUE;
    }

    return result;
}

static void DrawContestMoveInfoHeaders(bool8 noTeachMoveText)
{
    s32 i;

    gSprites[sMoveRelearnerStruct->spriteIDs[0]].invisible = FALSE;
    gSprites[sMoveRelearnerStruct->spriteIDs[1]].invisible = FALSE;

    for (i = 0; i < 16; i++)
        gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]].invisible = FALSE;

    for (i = 0; gMoveTutorMoveInfoHeaders[0][i].text != NULL; i++)
    {
        AlignStringInMenuWindow(gTileBuffer, gMoveTutorMoveInfoHeaders[1][i].text, 64, 2);
        Menu_PrintText(gTileBuffer, gMoveTutorMoveInfoHeaders[1][i].left, gMoveTutorMoveInfoHeaders[1][i].top);
        if (i != 0)
        {
            Menu_EraseWindowRect(
              gMoveTutorMoveInfoHeaders[1][i].left,
              gMoveTutorMoveInfoHeaders[1][i].top + 2,
              gMoveTutorMoveInfoHeaders[1][i].left + 7,
              gMoveTutorMoveInfoHeaders[1][i].top + 3);
        }
    }

    if (!noTeachMoveText)
        Menu_PrintTextAndClearRemainingRows(gText_TeachWhichMoveToPkmn, 24, 120, 192, 32, 1);
}

static u8 ChangeToBattleMoveInfoWindow(void)
{
    u32 result = JOY_NEW(DPAD_LEFT) || JOY_NEW(DPAD_RIGHT);

    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR
     && (JOY_NEW(L_BUTTON) || JOY_NEW(R_BUTTON)))
        result++;

    if (result != 0)
    {
        PlaySE(SE_SELECT);
        sMoveRelearnerStruct->state = MENU_STATE_SETUP_BATTLE_MODE;
        sMoveRelearnerStruct->showContestInfo = FALSE;
    }

    return result;
}

static void ResetMoveTutorMenu(void)
{
    s32 i;

    sMoveRelearnerStruct->state = MENU_STATE_FADE_TO_BLACK;
    sMoveRelearnerStruct->unk2 = 0;
    sMoveRelearnerStruct->curMenuChoice = 0;
    sMoveRelearnerStruct->cursorPos = 0;
    sMoveRelearnerStruct->previousCursorPos = 0;
    sMoveRelearnerStruct->numMenuChoices = 0;
    sMoveRelearnerStruct->menuSelection = 0;
    sMoveRelearnerStruct->redrawCursor = FALSE;
    sMoveRelearnerStruct->redrawMoveSelectionWindow = FALSE;
    sMoveRelearnerStruct->redrawMoveInfoWindow = FALSE;
    sMoveRelearnerStruct->showContestInfo = FALSE;
    for (i = 0; i < MAX_LEVEL_UP_MOVES; i++)
        sMoveRelearnerStruct->movesToLearn[i] = MOVE_NONE;
}

static void UpdateMoveTutorMenuCursorPosition(struct Sprite *sprite)
{
    s16 sineIndex = (sprite->data[1] * 10) & 0xFF;

    switch (sprite->data[0])
    {
    case 0:
        break;
    case 1:
        sprite->x2 = Sin(sineIndex, 3) * sprite->data[2];
        break;
    case 2:
        sprite->y2 = Sin(sineIndex, 1) * sprite->data[2];
        break;
    }
    sprite->data[1]++;
}

static void CreateUISprites(void)
{
    s32 i;

    sMoveRelearnerStruct->spriteIDs[0] = CreateSprite(&gHorizontalArrowSpriteTemplate, 8, 16, 0);
    gSprites[sMoveRelearnerStruct->spriteIDs[0]].data[0] = 1;
    gSprites[sMoveRelearnerStruct->spriteIDs[0]].data[2] = -1;

    sMoveRelearnerStruct->spriteIDs[1] = CreateSprite(&gHorizontalArrowSpriteTemplate, 72, 16, 0);
    StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[1]], 1);
    gSprites[sMoveRelearnerStruct->spriteIDs[1]].data[0] = 1;
    gSprites[sMoveRelearnerStruct->spriteIDs[1]].data[2] = 1;

    sMoveRelearnerStruct->spriteIDs[2] = CreateSprite(&gVerticalArrowSpriteTemplate, 160, 4, 0);
    StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[2]], 1);
    gSprites[sMoveRelearnerStruct->spriteIDs[2]].data[0] = 2;
    gSprites[sMoveRelearnerStruct->spriteIDs[2]].data[2] = -1;

    sMoveRelearnerStruct->spriteIDs[3] = CreateSprite(&gVerticalArrowSpriteTemplate, 160, 60, 0);
    gSprites[sMoveRelearnerStruct->spriteIDs[3]].data[0] = 2;
    gSprites[sMoveRelearnerStruct->spriteIDs[3]].data[2] = 1;

    // These are the appeal hearts.
    for (i = 0; i < 8; i++)
    {
        sMoveRelearnerStruct->spriteIDs[i + 4] = CreateSprite(&sConstestMoveHeartSprite, (i - (i / 4) * 4) * 8 + 0x1C, (i / 4) * 8 + 0x34, 0);
        StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]], JAM_HEART_EMPTY);
    }

    // These are the jam harts.
    // The animation is used to toggle between full/empty heart sprites.
    for (i = 0; i < 8; i++)
    {
        sMoveRelearnerStruct->spriteIDs[i + 12] = CreateSprite(&sConstestMoveHeartSprite, (i - (i / 4) * 4) * 8 + 0x1C, (i / 4) * 8 + 0x5C, 0);
        StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[i + 12]], JAM_HEART_EMPTY);
    }

    for (i = 0; i < (s32)ARRAY_COUNT(sMoveRelearnerStruct->spriteIDs); i++)
        gSprites[sMoveRelearnerStruct->spriteIDs[i]].invisible = TRUE;

    CreateBlendedOutlineCursor(16, 0xFFFF, 12, 0x2D9F, 18);
}

static void CreateLearnableMovesList(void)
{
    s32 i;
    u8 nickname[POKEMON_NAME_LENGTH + 1];

    sMoveRelearnerStruct->numMenuChoices = GetMoveRelearnerMoves(&gPlayerParty[sMoveRelearnerStruct->partyMonIndex], sMoveRelearnerStruct->movesToLearn);
    for (i = 0; i < sMoveRelearnerStruct->numMenuChoices; i++)
        StringCopy(sMoveRelearnerStruct->moveNames[i], gMoveNames[sMoveRelearnerStruct->movesToLearn[i]]);
    GetMonData(&gPlayerParty[sMoveRelearnerStruct->partyMonIndex], MON_DATA_NICKNAME, nickname);
    StringCopy_Nickname(gStringVar1, nickname);
    StringCopy(sMoveRelearnerStruct->moveNames[sMoveRelearnerStruct->numMenuChoices], gText_Exit);
    sMoveRelearnerStruct->numMenuChoices++;
}

static void MoveCursorPos(s8 delta)
{
    sMoveRelearnerStruct->previousCursorPos = sMoveRelearnerStruct->cursorPos;
    sMoveRelearnerStruct->cursorPos += delta;
    sMoveRelearnerStruct->redrawCursor = TRUE;
}

static void HandleMoveTutorMenuInput(void)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        if (sMoveRelearnerStruct->menuSelection != 0)
        {
            PlaySE(SE_SELECT);
            sMoveRelearnerStruct->menuSelection--;
            sMoveRelearnerStruct->redrawMoveInfoWindow = TRUE;
            if (sMoveRelearnerStruct->cursorPos != 0)
            {
                MoveCursorPos(-1);
            }
            else if (sMoveRelearnerStruct->curMenuChoice != 0)
            {
                sMoveRelearnerStruct->curMenuChoice--;
                sMoveRelearnerStruct->redrawMoveSelectionWindow++;
            }
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (sMoveRelearnerStruct->menuSelection < sMoveRelearnerStruct->numMenuChoices - 1)
        {
            PlaySE(SE_SELECT);
            sMoveRelearnerStruct->menuSelection++;
            sMoveRelearnerStruct->redrawMoveInfoWindow = TRUE;
            if (sMoveRelearnerStruct->cursorPos != MOVE_TUTOR_LIST_ROWS - 1)
            {
                MoveCursorPos(1);
            }
            else if (sMoveRelearnerStruct->curMenuChoice != sMoveRelearnerStruct->numMenuChoices - MOVE_TUTOR_LIST_ROWS)
            {
                sMoveRelearnerStruct->curMenuChoice++;
                sMoveRelearnerStruct->redrawMoveSelectionWindow++;
            }
        }
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (sMoveRelearnerStruct->menuSelection != sMoveRelearnerStruct->numMenuChoices - 1)
        {
            sMoveRelearnerStruct->state = MENU_STATE_PRINT_TEACH_MOVE_PROMPT;
            StringCopy(gStringVar2, sMoveRelearnerStruct->moveNames[sMoveRelearnerStruct->menuSelection]);
            StringExpandPlaceholders(gStringVar4, gText_MoveRelearnerTeachMoveConfirm);
            MenuPrintMessage(gStringVar4, 3, 15);
        }
        else
        {
            StringExpandPlaceholders(gStringVar4, gText_MoveRelearnerGiveUp);
            MenuPrintMessage(gStringVar4, 3, 15);
            sMoveRelearnerStruct->state = MENU_STATE_PRINT_GIVE_UP_PROMPT;
        }
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sMoveRelearnerStruct->state = MENU_STATE_PRINT_GIVE_UP_PROMPT;
        StringExpandPlaceholders(gStringVar4, gText_MoveRelearnerGiveUp);
        MenuPrintMessage(gStringVar4, 3, 15);
    }
    if (sMoveRelearnerStruct->numMenuChoices > MOVE_TUTOR_LIST_ROWS)
    {
        gSprites[2].invisible = FALSE;
        gSprites[3].invisible = FALSE;
        if (sMoveRelearnerStruct->curMenuChoice == 0)
            gSprites[2].invisible = TRUE;
        else if (sMoveRelearnerStruct->curMenuChoice == sMoveRelearnerStruct->numMenuChoices - MOVE_TUTOR_LIST_ROWS)
            gSprites[3].invisible = TRUE;
    }
}

static void DrawMoveSelectionWindow(void)
{
    u8 menuChoice = sMoveRelearnerStruct->curMenuChoice;
    u8 *str = gTileBuffer;
    s32 i;

    for (i = 0; i < MOVE_TUTOR_LIST_ROWS; i++)
    {
        if (menuChoice >= sMoveRelearnerStruct->numMenuChoices)
        {
            str = AlignStringInMenuWindow(str, gText_EmptyString, 0x90, 0);
        }
        else if (menuChoice == sMoveRelearnerStruct->numMenuChoices - 1)
        {
            str = AlignStringInMenuWindow(str, gText_Exit, 0x90, 0);
        }
        else
        {
            u16 moveId = sMoveRelearnerStruct->movesToLearn[menuChoice];

            if (sMoveRelearnerStruct->showContestInfo)
                str = AlignStringInMenuWindow(str, gContestMoveTypeTextPointers[gContestMoves[moveId].contestCategory], 0x27, 0);
            else
                str = AlignStringInMenuWindow(str, gTypeNames[gBattleMoves[moveId].type], 0x27, 0);

            str = AlignStringInMenuWindow(str, sMoveRelearnerStruct->moveNames[menuChoice], 0x72, 0);

            str[0] = CHAR_P;
            str[1] = CHAR_P;
            str[2] = CHAR_SLASH;
            str += 3;

            str = AlignInt1InMenuWindow(str, gBattleMoves[moveId].pp, 0x90, 0);
        }
        *str++ = CHAR_NEWLINE;
        menuChoice++;
    }
    *str = EOS;
    Menu_PrintText(gTileBuffer, 11, 1);
    MoveCursorPos(0);
}

static const u8 sMoveInfoTextCoords[7][3] =
{
    {11,  1,  1},
    { 3,  6,  2},
    {24,  1,  3},
    { 3, 11,  4},
    { 5,  4,  5},
    { 3,  6,  6},
    { 3, 11,  7},
};

static const u8 sBattleMoveInfoCoordIds[] = {0, 1, 2, 3};
static const u8 sContestMoveInfoCoordIds[] = {4, 5, 6};

void PrintMoveInfo(u16 moveId, const u8 *moveInfoCoords)
{
    u8 str[0x34];
    u8 numHearts;
    u8 i;

    StringCopy(str, gText_ExpandedPlaceholder_Empty);
    switch (moveInfoCoords[2])
    {
    case 1:
        break;
    case 2:
        if (gBattleMoves[moveId].power < 2)
            AlignStringInMenuWindow(str, gText_ThreeDashes, 32, 2);
        else
            AlignInt1InMenuWindow(str, gBattleMoves[moveId].power, 32, 2);
        Menu_PrintText(str, moveInfoCoords[0], moveInfoCoords[1]);
        break;
    case 4:
        if (gBattleMoves[moveId].accuracy == 0)
            AlignStringInMenuWindow(str, gText_ThreeDashes, 32, 2);
        else
            AlignInt1InMenuWindow(str, gBattleMoves[moveId].accuracy, 32, 2);
        Menu_PrintText(str, moveInfoCoords[0], moveInfoCoords[1]);
        break;
    case 6:
        Menu_EraseWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0], moveInfoCoords[1] + 1);
        numHearts = gContestEffects[gContestMoves[moveId].effect].appeal / 10;
        if (numHearts == 255)
            numHearts = 0;
        for (i = 0; i < 8; i++)
        {
            if (i < numHearts)
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]], APPEAL_HEART_FULL);
            else
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]], APPEAL_HEART_EMPTY);
        }
        break;
    case 7:
        Menu_EraseWindowRect(moveInfoCoords[0], moveInfoCoords[1], moveInfoCoords[0], moveInfoCoords[1] + 1);
        numHearts = gContestEffects[gContestMoves[moveId].effect].jam / 10;
        if (numHearts == 255)
            numHearts = 0;
        for (i = 0; i < 8; i++)
        {
            if (i < numHearts)
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[i + 12]], JAM_HEART_FULL);
            else
                StartSpriteAnim(&gSprites[sMoveRelearnerStruct->spriteIDs[i + 12]], JAM_HEART_EMPTY);
        }
        break;
    }
}

static void DrawMoveInfoWindow(bool8 contestInfo, int unused)
{
    u16 i;

    if (sMoveRelearnerStruct->menuSelection != sMoveRelearnerStruct->numMenuChoices - 1)
    {
        u16 moveId = sMoveRelearnerStruct->movesToLearn[sMoveRelearnerStruct->menuSelection];

        if (contestInfo)
        {
            for (i = 0; i < 16; i++)
                gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]].invisible = FALSE;
            for (i = 0; i < (s32)ARRAY_COUNT(sContestMoveInfoCoordIds); i++)
                PrintMoveInfo(moveId, sMoveInfoTextCoords[sContestMoveInfoCoordIds[i]]);
            Menu_PrintTextAndClearRemainingRows(gContestEffectDescriptionPointers[gContestMoves[moveId].effect], 0x58, 0x48, 0x90, 32, 1);
        }
        else
        {
            u8 numDescriptionLines;

            for (i = 0; i < (s32)ARRAY_COUNT(sBattleMoveInfoCoordIds); i++)
                PrintMoveInfo(moveId, sMoveInfoTextCoords[sBattleMoveInfoCoordIds[i]]);
            numDescriptionLines = Menu_PrintTextWithLineClearing(gMoveDescriptionPointers[moveId - 1], 0x58, 0x48, 0x90, 1);
            if (numDescriptionLines < 2)
            {
                u8 blankWindowTop = numDescriptionLines * 2 + 9;

                Menu_BlankWindowRect(11, blankWindowTop, 28, 12);
            }
        }
    }
    else
    {
        if (contestInfo)
        {
            Menu_EraseWindowRect(sMoveInfoTextCoords[5][0], sMoveInfoTextCoords[5][1], sMoveInfoTextCoords[5][0], sMoveInfoTextCoords[5][1] + 1);
            Menu_EraseWindowRect(sMoveInfoTextCoords[6][0], sMoveInfoTextCoords[6][1], sMoveInfoTextCoords[6][0], sMoveInfoTextCoords[6][1] + 1);
            for (i = 0; i < 16; i++)
                gSprites[sMoveRelearnerStruct->spriteIDs[i + 4]].invisible = TRUE;
        }
        else
        {
            Menu_EraseWindowRect(sMoveInfoTextCoords[1][0], sMoveInfoTextCoords[1][1], sMoveInfoTextCoords[1][0] + 3, sMoveInfoTextCoords[1][1] + 1);
            Menu_EraseWindowRect(sMoveInfoTextCoords[3][0], sMoveInfoTextCoords[3][1], sMoveInfoTextCoords[3][0] + 3, sMoveInfoTextCoords[3][1] + 1);
        }
        Menu_EraseWindowRect(11, 9, 28, 12);
    }
}

static void RedrawMoveInfoWindow(void)
{
    Menu_EraseWindowRect(21, 7, 27, 12);
    DrawMoveInfoWindow(sMoveRelearnerStruct->showContestInfo, 0);
}
