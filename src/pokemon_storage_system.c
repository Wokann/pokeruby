#include "global.h"
#include "data.h"
#include "decompress.h"
#include "dma3.h"
#include "event_data.h"
#include "ewram.h"
#include "field_screen_effect.h"
#include "field_weather.h"
#include "fldeff_misc.h"
#include "graphics.h"
#include "international_string_util.h"
#include "load_save.h"
#include "mail.h"
#include "main.h"
#include "menu.h"
#include "naming_screen.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon_summary_screen.h"
#include "pokemon_storage_system.h"
#include "pokemon_storage_system_internal.h"
#include "random.h"
#include "script.h"
#include "sound.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// Special box ids for the choose box menu
#define BOXID_NONE_CHOSEN 200
#define BOXID_CANCELED    201

EWRAM_DATA static u8 sPreviousBoxOption = OPTION_WITHDRAW;
EWRAM_DATA static struct ChooseBoxMenu *sChooseBoxMenu = NULL;

// Main callbacks
static void EnterPokeStorage(u8 boxOption);
void CB2_InitPokeStorage(void);
static void VBlankCB_PokeStorage(void);
static void CB2_PokeStorage(void);
void SetPSSCallback(void (*newFunc)(void));
void PokeStorageCB_Show(void);
void PokeStorageCB_Reshow(void);
void PokeStorageCB_Main(void);
void PokeStorageCB_ShowPartyPokemon(void);
void PokeStorageCB_HidePartyPokemon(void);
void PokeStorageCB_OnSelectedMon(void);
void PokeStorageCB_MoveMon(void);
void PokeStorageCB_PlaceMon(void);
void PokeStorageCB_ShiftMon(void);
void PokeStorageCB_WithdrawMon(void);
void PokeStorageCB_DepositMenu(void);
void PokeStorageCB_ReleaseMon(void);
void PokeStorageCB_ShowMonSummary(void);
void PokeStorageCB_ShowMarkMenu(void);
void PokeStorageCB_HandleMovingMonFromParty(void);
void PokeStorageCB_HandleBoxOptions(void);
void PokeStorageCB_HandleWallpapers(void);
void PokeStorageCB_JumpBox(void);
void PokeStorageCB_NameBox(void);
void PokeStorageCB_OnCloseBoxPressed(void);
void PokeStorageCB_OnBPressed(void);

// Choose box menu
static void ChooseBoxMenu_CreateSprites(u8 curBox);
static void ChooseBoxMenu_DestroySprites(void);
static void ChooseBoxMenu_MoveLeft(void);
static void ChooseBoxMenu_MoveRight(void);
static void ChooseBoxMenu_PrintInfo(void);
void DrawChooseBoxMenuText(const u8 *sourceString, u16 tileX, u16 tileY);
static void SpriteCB_ChooseBoxArrow(struct Sprite *sprite);

// Wallpaper
static void AddWallpaperSetsMenu(void);
static void AddWallpapersMenu(u8 wallpaperSet);

// Misc
static void CreateMainMenu(u8 whichMenu);
static void ScrollBackground(void);
static void UpdateCloseBoxButtonFlash(void);
static void SetUpHidePartyMenu(void);
static void SetScrollingBackground(void);
static void InitPalettesAndSprites(void);
static void RefreshDisplayMonData(void);
static void CreateDisplayMonSprite(void);
static void CreateMarkingComboSprite(void);
static void CreateWaveformSprites(void);
static void ClearBottomWindow(void);
static void InitSupplementalTilemaps(void);
static void PrintDisplayMonInfo(void);
static void UpdateWaveformAnimation(void);
static void SetPartySlotTilemaps(void);
static void StopFlashingCloseBoxButton(void);
static void UpdatePartySlotColors(void);
static void StartFlashingCloseBoxButton(void);
static void SetUpDoShowPartyMenu(void);
static void StartDisplayMonMosaicEffect(void);
static bool8 DoShowPartyMenu(void);
static bool8 HidePartyMenu(void);
static void ShowYesNoWindow(s8);
static void UpdateCloseBoxButtonTilemap(bool8 normal);
static void PrintMessage(u8 id);
static void LoadDisplayMonGfx(u16 species, u32 pid);
static void SpriteCB_DisplayMonMosaic(struct Sprite *sprite);

struct {
    const u8 *text;
    const u8 *desc;
} static const sMainMenuTexts[OPTIONS_COUNT] =
{
    [OPTION_WITHDRAW]   = {gText_WithdrawPokemon, gText_WithdrawMonDescription},
    [OPTION_DEPOSIT]    = {gText_DepositPokemon,  gText_DepositMonDescription},
    [OPTION_MOVE_MONS]  = {gText_MovePokemon,     gText_MoveMonDescription},
    [OPTION_EXIT]       = {gText_SeeYa,           gText_SeeYaDescription}
};

#if DEBUG
const u16 gDebugStorageBoxMonSpecies[2] = {0};
#endif

static const union AnimCmd sAnim_ChooseBoxMenu_TopLeft[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ChooseBoxMenu_BottomLeft[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ChooseBoxMenu_TopRight[] =
{
    ANIMCMD_FRAME(6, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_ChooseBoxMenu_BottomRight[] =
{
    ANIMCMD_FRAME(10, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_ChooseBoxMenu[] =
{
    sAnim_ChooseBoxMenu_TopLeft,
    sAnim_ChooseBoxMenu_BottomLeft,
    sAnim_ChooseBoxMenu_TopRight,
    sAnim_ChooseBoxMenu_BottomRight
};

static const union AffineAnimCmd sAffineAnim_ChooseBoxMenu[] =
{
    AFFINEANIMCMD_FRAME(Q_8_8(0.875), Q_8_8(0.875), 0, 0),
    AFFINEANIMCMD_END
};

// Unused
static const union AffineAnimCmd *const sAffineAnims_ChooseBoxMenu[] =
{
    sAffineAnim_ChooseBoxMenu
};

static const u16 sChooseBoxMenu_Pal[]        = INCGFX_U16("graphics/pokemon_storage/box_selection_popup.pal", ".gbapal");
static const u8 sChooseBoxMenuCenter_Gfx[]   = INCGFX_U8("graphics/pokemon_storage/box_selection_popup_center.png", ".4bpp");
static const u8 sChooseBoxMenuSides_Gfx[]    = INCGFX_U8("graphics/pokemon_storage/box_selection_popup_sides.png", ".4bpp");

//------------------------------------------------------------------------------
//  SECTION: Misc utility
//------------------------------------------------------------------------------

u8 CountMonsInBox(u8 boxId)
{
    u16 i, count;

    for (i = 0, count = 0; i < IN_BOX_COUNT; i++)
    {
        if (GetBoxMonData(&gPokemonStorage.boxes[boxId][i], MON_DATA_SPECIES) != SPECIES_NONE)
            count++;
    }

    return count;
}

s16 GetFirstFreeBoxSpot(u8 boxId)
{
    u16 i;

    for (i = 0; i < IN_BOX_COUNT; i++)
    {
        if (GetBoxMonData(&gPokemonStorage.boxes[boxId][i], MON_DATA_SPECIES) == SPECIES_NONE)
            return i;
    }

    return -1; // all spots are taken
}

u8 CountPartyNonEggMons(void)
{
    u16 i, count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
            && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            count++;
        }
    }

    return count;
}

u8 CountPartyAliveNonEggMonsExcept(u8 slotToIgnore)
{
    u16 i, count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        if (i != slotToIgnore
            && GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE
            && !GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG)
            && GetMonData(&gPlayerParty[i], MON_DATA_HP) != 0)
        {
            count++;
        }
    }

    return count;
}

u16 CountPartyAliveNonEggMons_IgnoreVar0x8004Slot(void)
{
    return CountPartyAliveNonEggMonsExcept(gSpecialVar_0x8004);
}

u8 CountPartyMons(void)
{
    u16 i, count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) != SPECIES_NONE)
        {
            count++;
        }
    }

    return count;
}

u8 *StringCopyAndFillWithSpaces(u8 *dst, const u8 *src, u16 n)
{
    u8 *str;

    for (str = StringCopy(dst, src); str < dst + n; str++)
        *str = CHAR_SPACE;

    *str = EOS;
    return str;
}

void WriteRectCpu(u16 *dest, u16 dest_left, u16 dest_top, const u16 *src, u16 src_left, u16 src_top, u16 dest_width, u16 dest_height, u16 src_width)
{
    u16 i;

    dest_width *= (int)sizeof(u16);
    dest += dest_top * 0x20 + dest_left;
    src += src_top * src_width + src_left;
    for (i = 0; i < dest_height; i++)
    {
        CpuCopy16(src, dest, dest_width);
        dest += 0x20;
        src += src_width;
    }
}

static void UNUSED UnusedWriteRectDma(u16 *dest, u16 dest_left, u16 dest_top, u16 width, u16 height)
{
    u16 i;

    dest += dest_top * 0x20 + dest_left;
    width *= (int)sizeof(u16);
    for (i = 0; i < height; dest += 0x20, i++)
        Dma3FillLarge16_(0, dest, width);
}

s16 AdvanceStorageMonIndex(struct BoxPokemon *boxMons, u8 currIndex, u8 maxIndex, u8 mode)
{
    s16 i;
    s16 direction;

    // Modes 0 and 2 move forward. Modes 2 and 3 include Eggs on the summary info page.
    if (mode == 0 || mode == 2)
        direction = 1;
    else
        direction = -1;

    if (mode == 2 || mode == 3)
    {
        for (i = (s8)currIndex + direction; i >= 0 && i <= maxIndex; i += direction)
        {
            if (GetBoxMonData(&boxMons[i], MON_DATA_SPECIES) != SPECIES_NONE)
                return i;
        }
    }
    else
    {
        for (i = (s8)currIndex + direction; i >= 0 && i <= maxIndex; i += direction)
        {
            if (GetBoxMonData(&boxMons[i], MON_DATA_SPECIES) != SPECIES_NONE
                && !GetBoxMonData(&boxMons[i], MON_DATA_IS_EGG))
                return i;
        }
    }

    return -1;
}

void StorageSystemClearMessageWindow(void)
{
    Menu_BlankWindowRect(2, 15, 27, 18);
}

//------------------------------------------------------------------------------
//  SECTION: Main menu
//
//  The below functions generally handle the PC main menu where the main
//  options can be selected (Withdraw, Deposit, etc.), as well as exiting
//  Pokémon Storage back to this menu.
//------------------------------------------------------------------------------


enum {
    STATE_LOAD,
    STATE_FADE_IN,
    STATE_HANDLE_INPUT,
    STATE_ERROR_MSG,
    STATE_ENTER_PC,
};

#define tState          data[0]
#define tSelectedOption data[1]
#define tInput          data[2]
#define tNextOption     data[3]

static void Task_PCMainMenu(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case STATE_LOAD:
        CreateMainMenu(task->tSelectedOption);
        Menu_DisplayDialogueFrame();
        Menu_PrintText(sMainMenuTexts[task->tSelectedOption].desc, 2, 15);
        task->tState++;
        break;
    case STATE_FADE_IN:
        if (IsWeatherNotFadingIn())
            task->tState++;
        break;
    case STATE_HANDLE_INPUT:
        task->tInput = Menu_ProcessInput();
        switch(task->tInput)
        {
        case MENU_NOTHING_CHOSEN:
            task->tNextOption = task->tSelectedOption;
            if (JOY_NEW(DPAD_UP) && --task->tNextOption < 0)
                task->tNextOption = OPTIONS_COUNT - 1;
            if (JOY_NEW(DPAD_DOWN) && ++task->tNextOption > OPTIONS_COUNT - 1)
                task->tNextOption = OPTION_WITHDRAW;

            if (task->tSelectedOption != task->tNextOption)
            {
                task->tSelectedOption = task->tNextOption;
                StorageSystemClearMessageWindow();
                Menu_PrintText(sMainMenuTexts[task->tSelectedOption].desc, 2, 15);
            }
            break;
        case MENU_B_PRESSED:
        case OPTION_EXIT:
            Menu_DestroyCursor();
            Menu_EraseWindowRect(0, 0, 13, 9);
            UnlockPlayerFieldControls();
            ScriptContext_Enable();
            DestroyTask(taskId);
            break;
        default:
            if (task->tInput == OPTION_WITHDRAW && CountPartyMons() == PARTY_SIZE)
            {
                // Can't withdraw
                StorageSystemClearMessageWindow();
                Menu_PrintText(gText_PartyFull, 2, 15);
                task->tState = STATE_ERROR_MSG;
            }
            else if (task->tInput == OPTION_DEPOSIT && CountPartyMons() == 1)
            {
                // Can't deposit
                StorageSystemClearMessageWindow();
                Menu_PrintText(gText_JustOnePkmn, 2, 15);
                task->tState = STATE_ERROR_MSG;
            }
            else
            {
                // Enter PC
                FadeScreen(FADE_TO_BLACK, 0);
                task->tState = STATE_ENTER_PC;
            }
            break;
        }
        break;
    case STATE_ERROR_MSG:
        // Printed "can't do PC option message"
        // Wait for new input after message
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            StorageSystemClearMessageWindow();
            Menu_PrintText(sMainMenuTexts[task->tSelectedOption].desc, 2, 15);
            task->tState = STATE_HANDLE_INPUT;
        }
        else if (JOY_NEW(DPAD_UP))
        {
            if (--task->tSelectedOption < 0)
                task->tSelectedOption = OPTIONS_COUNT - 1;
            Menu_MoveCursor(MENU_CURSOR_DELTA_UP);
            task->tSelectedOption = Menu_GetCursorPos();
            StorageSystemClearMessageWindow();
            Menu_PrintText(sMainMenuTexts[task->tSelectedOption].desc, 2, 15);
            task->tState = STATE_HANDLE_INPUT;
        }
        else if (JOY_NEW(DPAD_DOWN))
        {
            if (++task->tSelectedOption > (OPTIONS_COUNT - 1))
                task->tSelectedOption = OPTION_WITHDRAW;
            Menu_MoveCursor(MENU_CURSOR_DELTA_DOWN);
            task->tSelectedOption = Menu_GetCursorPos();
            StorageSystemClearMessageWindow();
            Menu_PrintText(sMainMenuTexts[task->tSelectedOption].desc, 2, 15);
            task->tState = STATE_HANDLE_INPUT;
        }
        break;
    case STATE_ENTER_PC:
        if (!gPaletteFade.active)
        {
            EnterPokeStorage(task->tInput);
            DestroyTask(taskId);
        }
        break;
    }
}

void ShowPokemonStorageSystemPC(void)
{
    u8 taskId = CreateTask(Task_PCMainMenu, 80);
    gTasks[taskId].tState = STATE_LOAD;
    gTasks[taskId].tSelectedOption = OPTION_WITHDRAW;
    LockPlayerFieldControls();
}

static void FieldTask_ReturnToPcMenu(void)
{
    u8 taskId = CreateTask(Task_PCMainMenu, 80);
    gTasks[taskId].tState = STATE_LOAD;
    gTasks[taskId].tSelectedOption = sPreviousBoxOption;
    FadeInFromBlack();
}

#undef tState
#undef tSelectedOption
#undef tInput
#undef tNextOption

static void CreateMainMenu(u8 whichMenu)
{
    Menu_DrawStdWindowFrame(0, 0, 13, 9);
    PrintMenuActionTextsAtPos(1, 1, OPTIONS_COUNT, (const struct MenuAction *)sMainMenuTexts);
    InitMenu(0, 1, 1, OPTIONS_COUNT, whichMenu, 12);
}

static void CB2_ExitPokeStorage(void)
{
    sPreviousBoxOption = gPokemonStorageSystemPtr->boxOption;
    gFieldCallback = FieldTask_ReturnToPcMenu;
    SetMainCallback2(CB2_ReturnToField);
}

void ResetPokemonStorageSystem(void)
{
    u16 boxId, boxPosition;

    gPokemonStorage.currentBox = 0;
    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            ZeroBoxMonData(gPokemonStorage.boxes[boxId] + boxPosition);
        }
    }
    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        u8 *dest = StringCopy(gPokemonStorage.boxNames[boxId], gText_Box);
        ConvertIntToDecimalStringN(dest, boxId + 1, STR_CONV_MODE_LEFT_ALIGN, 2);
    }

    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        gPokemonStorage.boxWallpapers[boxId] = boxId & 0x03;
    }
}

#if DEBUG
void Debug_InitFirstStorageBoxMon(void)
{
    u16 boxId;
    u16 slot;
    u16 speciesIndex = 0;
    u16 ribbonsLeft;
    u8 isEgg;
    u32 data;
    struct BoxPokemon *boxMon;

    for (boxId = 0, speciesIndex = 0, ribbonsLeft = 20; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (slot = 0; slot < IN_BOX_COUNT; slot++)
        {
            if (speciesIndex != 0)
            {
                boxId = TOTAL_BOXES_COUNT;
                break;
            }

            data = Random();
            boxMon = &gPokemonStorage.boxes[boxId][slot];
            CreateBoxMon(boxMon, gDebugStorageBoxMonSpecies[speciesIndex], slot + 1, USE_RANDOM_IVS, FALSE, 0, OT_ID_PRESET, data);
            if (gDebugStorageBoxMonSpecies[speciesIndex] == SPECIES_NONE)
            {
                speciesIndex++;
                continue;
            }

            if (gDebugStorageBoxMonSpecies[speciesIndex] == SPECIES_PICHU)
            {
                isEgg = TRUE;
                SetBoxMonData(boxMon, MON_DATA_IS_EGG, &isEgg);
            }

            data = Random() & 0xFF;
            SetBoxMonData(boxMon, MON_DATA_COOL, &data);
            data = Random() & 0xFF;
            SetBoxMonData(boxMon, MON_DATA_BEAUTY, &data);
            data = Random() & 0xFF;
            SetBoxMonData(boxMon, MON_DATA_CUTE, &data);
            data = Random() & 0xFF;
            SetBoxMonData(boxMon, MON_DATA_SMART, &data);
            data = Random() & 0xFF;
            SetBoxMonData(boxMon, MON_DATA_TOUGH, &data);
            data = Random() & 0xFF;
            SetBoxMonData(boxMon, MON_DATA_SHEEN, &data);

            if (ribbonsLeft != 0)
            {
                ribbonsLeft--;
                data = 1;
                SetBoxMonData(boxMon, MON_DATA_COOL_RIBBON, &data);
            }
            speciesIndex++;
        }
    }
}
#endif

//------------------------------------------------------------------------------
//  SECTION: Choose Box menu
//
//  The below functions handle the popup menu that allows the player to cycle
//  through the boxes and select one. Used when storing Pokémon in Deposit mode
//  and for the Jump feature.
//------------------------------------------------------------------------------

static void LoadChooseBoxMenuGfx(struct ChooseBoxMenu *menu, u16 tileTag, u16 palTag, u8 subpriority)
{
    struct SpritePalette palette =
    {
        sChooseBoxMenu_Pal, palTag
    };
    struct SpriteSheet sheets[] =
    {
        {sChooseBoxMenuCenter_Gfx, sizeof(sChooseBoxMenuCenter_Gfx), tileTag},
        {sChooseBoxMenuSides_Gfx,  sizeof(sChooseBoxMenuSides_Gfx), tileTag + 1},
        {}
    };

    // The popup has its own palette tag, separate from the hand cursor.
    LoadSpritePalette(&palette);
    LoadSpriteSheets(sheets);
    sChooseBoxMenu = menu;
    menu->tileTag = tileTag;
    menu->paletteTag = palTag;
    menu->subpriority = subpriority;
}

static void FreeChooseBoxMenu(void)
{
    FreeSpritePaletteByTag(sChooseBoxMenu->paletteTag);
    FreeSpriteTilesByTag(sChooseBoxMenu->tileTag);
    FreeSpriteTilesByTag(sChooseBoxMenu->tileTag + 1);
}

static void CreateChooseBoxMenuSprites(u8 curBox)
{
    ChooseBoxMenu_CreateSprites(curBox);
}

static void DestroyChooseBoxMenuSprites(void)
{
    ChooseBoxMenu_DestroySprites();
}

// For the popout window when choosing a box to deposit in or jump to
static u8 HandleChooseBoxMenuInput(void)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        return BOXID_CANCELED;
    }
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        return sChooseBoxMenu->curBox;
    }
    if (JOY_NEW(DPAD_LEFT))
    {
        PlaySE(SE_SELECT);
        ChooseBoxMenu_MoveLeft();
    }
    else if (JOY_NEW(DPAD_RIGHT))
    {
        PlaySE(SE_SELECT);
        ChooseBoxMenu_MoveRight();
    }
    return BOXID_NONE_CHOSEN;
}

static void ChooseBoxMenu_CreateSprites(u8 curBox)
{
    u16 i;
    u8 spriteId;
    struct SpriteTemplate template;
    struct OamData oamData = {};
    oamData.size = SPRITE_SIZE(64x64);
    oamData.paletteNum = 1;
    template = (struct SpriteTemplate){
        0, 0, &oamData, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    };

    sChooseBoxMenu->curBox = curBox;
    template.tileTag = sChooseBoxMenu->tileTag;
    template.paletteTag = sChooseBoxMenu->paletteTag;

    spriteId = CreateSprite(&template, 160, 96, 0);
    sChooseBoxMenu->menuSprite = &gSprites[spriteId];

    oamData.shape = SPRITE_SHAPE(8x32);
    oamData.size = SPRITE_SIZE(8x32);
    template.tileTag = sChooseBoxMenu->tileTag + 1;
    template.anims = sAnims_ChooseBoxMenu;
    for (i = 0; i < ARRAY_COUNT(sChooseBoxMenu->menuSideSprites); i++)
    {
        u16 anim;
        spriteId = CreateSprite(&template, 124, 80, sChooseBoxMenu->subpriority);
        sChooseBoxMenu->menuSideSprites[i] = &gSprites[spriteId];
        anim = 0;
        if (i & 2)
        {
            sChooseBoxMenu->menuSideSprites[i]->x = 196;
            anim = 2;
        }
        if (i & 1)
        {
            sChooseBoxMenu->menuSideSprites[i]->y = 112;
            sChooseBoxMenu->menuSideSprites[i]->oam.size = SPRITE_SIZE(8x16);
            anim++;
        }
        StartSpriteAnim(sChooseBoxMenu->menuSideSprites[i], anim);
    }
    for (i = 0; i < ARRAY_COUNT(sChooseBoxMenu->arrowSprites); i++)
    {
        sChooseBoxMenu->arrowSprites[i] = CreateChooseBoxArrows(72 * i + 124, 88, i, 0, sChooseBoxMenu->subpriority);
        if (sChooseBoxMenu->arrowSprites[i])
        {
            sChooseBoxMenu->arrowSprites[i]->data[0] = (i == 0 ? -1 : 1);
            sChooseBoxMenu->arrowSprites[i]->callback = SpriteCB_ChooseBoxArrow;
        }
    }
    ChooseBoxMenu_PrintInfo();
}

static void ChooseBoxMenu_DestroySprites(void)
{
    u16 i;
    if (sChooseBoxMenu->menuSprite)
    {
        DestroySprite(sChooseBoxMenu->menuSprite);
        sChooseBoxMenu->menuSprite = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(sChooseBoxMenu->menuSideSprites); i++)
    {
        if (sChooseBoxMenu->menuSideSprites[i])
        {
            DestroySprite(sChooseBoxMenu->menuSideSprites[i]);
            sChooseBoxMenu->menuSideSprites[i] = NULL;
        }
    }
    for (i = 0; i < ARRAY_COUNT(sChooseBoxMenu->arrowSprites); i++)
    {
        if (sChooseBoxMenu->arrowSprites[i])
            DestroySprite(sChooseBoxMenu->arrowSprites[i]);
    }
}

static void ChooseBoxMenu_MoveRight(void)
{
    if (++sChooseBoxMenu->curBox >= TOTAL_BOXES_COUNT)
        sChooseBoxMenu->curBox = 0;
    ChooseBoxMenu_PrintInfo();
}

static void ChooseBoxMenu_MoveLeft(void)
{
    sChooseBoxMenu->curBox = (sChooseBoxMenu->curBox == 0 ? TOTAL_BOXES_COUNT - 1 : sChooseBoxMenu->curBox - 1);
    ChooseBoxMenu_PrintInfo();
}

static void ChooseBoxMenu_PrintInfo(void)
{
    u8 numInBox = CountMonsInBox(sChooseBoxMenu->curBox);
    u8 *stringVar = gStringVar1;

    stringVar[0] = EXT_CTRL_CODE_BEGIN;
    stringVar[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
    stringVar[2] = TEXT_COLOR_WHITE2;
    stringVar[3] = TEXT_COLOR_DARK_GRAY;
    stringVar[4] = TEXT_COLOR_LIGHT_BLUE;
    stringVar += 5;

    // Print box name
    stringVar = StringCopy(stringVar, gPokemonStorage.boxNames[sChooseBoxMenu->curBox]);

    stringVar[0] = CHAR_NEWLINE;
    stringVar[1] = EXT_CTRL_CODE_BEGIN;
    stringVar[2] = EXT_CTRL_CODE_CLEAR;
    if (numInBox < 10)
        stringVar[3] = 0x28;
    else
        stringVar[3] = 0x22;
    stringVar += 4;

    // Print #/30 for number of Pokémon in the box
    stringVar = ConvertIntToDecimalStringSimple(stringVar, numInBox);

    stringVar[0] = CHAR_SLASH;
    stringVar[1] = CHAR_0 + 3;
    stringVar[2] = CHAR_0 + 0;
    stringVar[3] = EOS;
    DrawChooseBoxMenuText(gStringVar1, 0, 1);
}

void DrawChooseBoxMenuText(const u8 *sourceString, u16 tileX, u16 tileY)
{
    u16 *vramDest = (u16 *)(OBJ_VRAM0 + (GetSpriteTileStartByTag(sChooseBoxMenu->tileTag) * TILE_SIZE_4BPP) + tileY * TILE_OFFSET_4BPP(8) + tileX * TILE_SIZE_4BPP);
    u8 *tileBuffer = gPokeStorageTextTileBuffer;
    DmaFill16(3, 0x1111, tileBuffer, TILE_OFFSET_4BPP(8 * 4));
    Text_RenderToTileBuffer(&gPokemonStorageBoxTextWindowTemplate, tileBuffer, sourceString);
    DmaCopy16(3, tileBuffer, vramDest, TILE_OFFSET_4BPP(8 * 4));
}

static void SpriteCB_ChooseBoxArrow(struct Sprite *sprite)
{
    if (++sprite->data[1] > 3)
    {
        sprite->data[1] = 0;
        sprite->x2 += sprite->data[0];
        if (++sprite->data[2] > 5)
        {
            sprite->data[2] = 0;
            sprite->x2 = 0;
        }
    }
}

// IDs for messages to print with PrintMessage
enum {
    MSG_EXIT_BOX,
    MSG_WHAT_YOU_DO,
    MSG_PICK_A_THEME,
    MSG_PICK_A_WALLPAPER,
    MSG_IS_SELECTED,
    MSG_JUMP_TO_WHICH_BOX,
    MSG_DEPOSIT_IN_WHICH_BOX,
    MSG_WAS_DEPOSITED,
    MSG_BOX_IS_FULL,
    MSG_RELEASE_POKE,
    MSG_WAS_RELEASED,
    MSG_BYE_BYE,
    MSG_MARK_POKE,
    MSG_LAST_POKE,
    MSG_PARTY_FULL,
    MSG_HOLDING_POKE,
    MSG_WHICH_ONE_WILL_TAKE,
    MSG_CANT_RELEASE_EGG,
    MSG_CONTINUE_BOX,
    MSG_CAME_BACK,
    MSG_WORRIED,
    MSG_SURPRISE,
    MSG_PLEASE_REMOVE_MAIL
};

// IDs for how to resolve variables in the above messages
enum {
    MSG_VAR_NONE,
    MSG_VAR_MON_NAME_1,
    MSG_VAR_MON_NAME_2, // Unused
    MSG_VAR_MON_NAME_3, // Unused
    MSG_VAR_RELEASE_MON_1,
    MSG_VAR_RELEASE_MON_2, // Unused
    MSG_VAR_RELEASE_MON_3
};

struct StorageMessage {
    const u8 *text;
    u8 format;
};

enum {
    SCREEN_CHANGE_SUMMARY_SCREEN,
    SCREEN_CHANGE_NAME_BOX,
};

// Static RAM declarations

static EWRAM_DATA bool8 sInPartyMenu = FALSE;
static EWRAM_DATA u8 sCurrentBoxOption = OPTION_WITHDRAW;
static EWRAM_DATA u8 sDepositBoxId = 0;
static EWRAM_DATA u8 sWhichToReshow = SCREEN_CHANGE_SUMMARY_SCREEN;

// .rodata

static const u16 sScrollingBg_Pal[]          = INCGFX_U16("graphics/pokemon_storage/scrolling_bg.pal", ".gbapal");
static const u16 sScrollingBg_Gfx[]          = INCGFX_U16("graphics/pokemon_storage/scrolling_bg.png", ".4bpp");
static const u8 sScrollingBg_Tilemap[]       = INCGFX_U8("graphics/pokemon_storage/scrolling_bg.bin", ".lz");

const u16 sUnknownTilemap[] = {
    0x1281,
    0x1282,
    0x1283,
    0x1284,
    0x1285,
    0x1286,
    0x1287,
    0x1288,
    0x128C,
    0x128D,
    0x128E,
    0x128F,
    0x1290,
    0x1291,
    0x1292,
    0x1293,
    0x0281,
    0x0282,
    0x0283,
    0x0284,
    0x0285,
    0x0286,
    0x0287,
    0x0288,
    0x028C,
    0x028D,
    0x028E,
    0x028F,
    0x0290,
    0x0291,
    0x0292,
    0x0293,
    0x12AD,
    0x12AE,
    0x12A8,
    0x12A8
};

static const u16 sWaveform_Pal[]             = INCGFX_U16("graphics/pokemon_storage/waveform.png", ".gbapal");
static const u8 sWaveform_Gfx[]              = INCGFX_U8("graphics/pokemon_storage/waveform.png", ".4bpp");

// Ruby and Sapphire load the two halves of Emerald's unused.pal separately.
static const u16 sExtraBgBlue_Pal[]          = INCGFX_U16("graphics/pokemon_storage/extra_bg_blue.pal", ".gbapal");
static const u16 sExtraBgRed_Pal[]           = INCGFX_U16("graphics/pokemon_storage/extra_bg_red.pal", ".gbapal");

struct PokemonStorageSystemData *const gPokemonStorageSystemPtr = &ePokemonStorageSystem;

u8 *const gPokeStorageTextTileBuffer = gTileBuffer;

static const struct SpritePalette sWaveformSpritePalette =
{
    sWaveform_Pal, PALTAG_MISC_2
};

static const struct SpriteSheet sSpriteSheet_Waveform =
{
    sWaveform_Gfx, sizeof(sWaveform_Gfx), GFXTAG_WAVEFORM
};

// .text

static void EnterPokeStorage(u8 boxOption)
{
    sCurrentBoxOption = boxOption;
    gPokemonStorageSystemPtr->boxOption = boxOption;
    SetMainCallback2(CB2_InitPokeStorage);
}

static void ResetAllBgCoords(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
}

static void ResetForPokeStorage(void)
{
    ResetPaletteFade();
    ResetSpriteData();
    FreeSpriteTileRanges();
    FreeAllSpritePalettes();
    ResetTasks();
    gReservedSpriteTileCount = MAX_MON_ICONS * 16;
    TilemapRectQueue_Init(&gPokemonStorageSystemPtr->tilemapRectQueue, gPokemonStorageSystemPtr->tilemapRectOps, ARRAY_COUNT(gPokemonStorageSystemPtr->tilemapRectOps));
    gKeyRepeatStartDelay = 20;
}

static void InitStartingPosData(void)
{
    ClearSavedCursorPos();
    sInPartyMenu = (gPokemonStorageSystemPtr->boxOption == OPTION_DEPOSIT ? TRUE : FALSE);
    sDepositBoxId = 0;
}

void EnablePokeStorageDisplay(void)
{
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
}

void CB2_InitPokeStorage(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = 0;
        ResetForPokeStorage();
#if DEBUG
        gDebugStorageMonSelectionActive = FALSE;
#endif
        gMain.state++;
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokemonStorageWindowTemplate);
        gMain.state++;
        break;
    case 2:
        InitMenuWindow(&gPokemonStorageWindowTemplate);
        Menu_EraseScreen();
        gMain.state++;
        break;
    case 3:
        ResetAllBgCoords();
        InitStartingPosData();
        gMain.state++;
        break;
    case 4:
        InitMonIconFields();
        InitCursor();
        gMain.state++;
        break;
    case 5:
        SetScrollingBackground();
        gMain.state++;
        break;
    case 6:
        InitPalettesAndSprites();
        gMain.state++;
        break;
    case 7:
        InitSupplementalTilemaps();
        gMain.state++;
        break;
    case 8:
        InitBox(gPokemonStorage.currentBox);
        gPokemonStorageSystemPtr->markMenu.baseTileTag = GFXTAG_MARKING_MENU;
        gPokemonStorageSystemPtr->markMenu.basePaletteTag = PALTAG_MARKING_MENU;
        InitMonMarkingsMenu(&gPokemonStorageSystemPtr->markMenu);
        BufferMonMarkingsMenuTiles();
        gMain.state++;
        break;
    case 9:
        EnablePokeStorageDisplay();
        SetPSSCallback(PokeStorageCB_Show);
        SetMainCallback2(CB2_PokeStorage);
        SetVBlankCallback(VBlankCB_PokeStorage);
        gMain.state++;
        break;
    }
}

static void CB2_ReturnToPokeStorage(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = 0;
        gPokemonStorageSystemPtr->boxOption = sCurrentBoxOption;
        ResetForPokeStorage();
        if (sWhichToReshow == SCREEN_CHANGE_NAME_BOX)
            LoadSavedMovingMon();
        if (sWhichToReshow == SCREEN_CHANGE_SUMMARY_SCREEN)
            SetSelectionAfterSummaryScreen();
        gMain.state++;
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokemonStorageWindowTemplate);
        gMain.state++;
        break;
    case 2:
        InitMenuWindow(&gPokemonStorageWindowTemplate);
        Menu_EraseScreen();
        gMain.state++;
        break;
    case 3:
        ResetAllBgCoords();
        gMain.state++;
        break;
    case 4:
        InitMonIconFields();
        InitCursorOnReopen();
        gMain.state++;
        break;
    case 5:
        SetScrollingBackground();
        gMain.state++;
        break;
    case 6:
        InitPalettesAndSprites();
        gMain.state++;
        break;
    case 7:
        InitSupplementalTilemaps();
        gMain.state++;
        break;
    case 8:
        InitBox(gPokemonStorage.currentBox);
        gPokemonStorageSystemPtr->markMenu.baseTileTag = GFXTAG_MARKING_MENU;
        gPokemonStorageSystemPtr->markMenu.basePaletteTag = PALTAG_MARKING_MENU;
        InitMonMarkingsMenu(&gPokemonStorageSystemPtr->markMenu);
        BufferMonMarkingsMenuTiles();
        gMain.state++;
        break;
    case 9:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
        SetVBlankCallback(VBlankCB_PokeStorage);
        gMain.state++;
        break;
    case 10:
        EnablePokeStorageDisplay();
        SetPSSCallback(PokeStorageCB_Reshow);
        SetMainCallback2(CB2_PokeStorage);
        gMain.state++;
        break;
    }
}

#if DEBUG

void Debug_InitPokeStorage(void)
{
    sCurrentBoxOption = OPTION_WITHDRAW;
    gPokemonStorageSystemPtr->boxOption = OPTION_WITHDRAW;
    CB2_InitPokeStorage();
    if (gMain.callback2 == CB2_PokeStorage)
        gDebugStorageMonSelectionActive = TRUE;
}

void Debug_OpenPokeStorageForMon(struct Pokemon *mon, void (*returnCallback)(void))
{
    gDebugStorageMonSelectionCallback = returnCallback;
    gDebugStorageMonSelectionDest = mon;
    SetMainCallback2(Debug_InitPokeStorage);
}

void Debug_ReturnFromPokeStorage(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        CopyStorageMonBoxDataAtCursor(gDebugStorageMonSelectionDest);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
            gDebugStorageMonSelectionCallback();
        break;
    }
}

#endif

static void VBlankCB_PokeStorage(void)
{
    REG_BG2HOFS = gPokemonStorageSystemPtr->bg2_X;
    REG_BG3HOFS = gPokemonStorageSystemPtr->bg3_X;
    REG_BG3VOFS = gPokemonStorageSystemPtr->bg3_Y;
    LoadOam();
    ProcessSpriteCopyRequests();
    TilemapRectQueue_Run();
    TransferPlttBuffer();
}

static void CB2_PokeStorage(void)
{
    gPokemonStorageSystemPtr->callback();
    ScrollBackground();
    UpdateCloseBoxButtonFlash();
    AnimateSprites();
    BuildOamBuffer();
}

void CB2_ChangePokeStorageScreen(void)
{
    switch (gPokemonStorageSystemPtr->screenChangeType)
    {
    case SCREEN_CHANGE_SUMMARY_SCREEN:
        ShowPokemonSummaryScreen(gPokemonStorageSystemPtr->summaryMon.mon, gPokemonStorageSystemPtr->summaryStartPos, gPokemonStorageSystemPtr->summaryMaxPos, CB2_ReturnToPokeStorage, gPokemonStorageSystemPtr->summaryScreenMode);
        break;
    case SCREEN_CHANGE_NAME_BOX:
        DoNamingScreen(NAMING_SCREEN_BOX, gPokemonStorage.boxNames[gPokemonStorage.currentBox], 0, 0, 0, CB2_ReturnToPokeStorage);
        break;
    }
}

void SetPSSCallback(void (*newFunc)(void))
{
    gPokemonStorageSystemPtr->callback = newFunc;
    gPokemonStorageSystemPtr->state = 0;
}

void PokeStorageCB_Show(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        PlaySE(SE_PC_LOGIN);
        gPokemonStorageSystemPtr->pcScreenEffect.tileTag = GFXTAG_PC_SCREEN_EFFECT;
        gPokemonStorageSystemPtr->pcScreenEffect.paletteTag = PALTAG_PC_SCREEN_EFFECT;
        gPokemonStorageSystemPtr->pcScreenEffect.horzIncrement = 0;
        gPokemonStorageSystemPtr->pcScreenEffect.vertIncrement = 0;
        ComputerScreenOpenEffect(&gPokemonStorageSystemPtr->pcScreenEffect);
        BlendPalettes(PALETTES_ALL, 0, RGB_BLACK);
        gPokemonStorageSystemPtr->state++;
        break;
    case 2:
        if (UpdateComputerScreenOpenEffect())
            SetPSSCallback(PokeStorageCB_Main);
        break;
    }
}

void PokeStorageCB_Reshow(void)
{
    if (!UpdatePaletteFade())
        SetPSSCallback(PokeStorageCB_Main);
}

enum {
    MSTATE_HANDLE_INPUT,
    MSTATE_MOVE_CURSOR,
    MSTATE_SCROLL_BOX,
    MSTATE_WAIT_MSG,
    MSTATE_ERROR_LAST_PARTY_MON,
    MSTATE_ERROR_HAS_MAIL,
    MSTATE_WAIT_ERROR_MSG,
};

void PokeStorageCB_Main(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case MSTATE_HANDLE_INPUT:
        switch (HandleInput())
        {
        case INPUT_MOVE_CURSOR:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->state = MSTATE_MOVE_CURSOR;
            break;
        case INPUT_SHOW_PARTY:
            if (gPokemonStorageSystemPtr->boxOption != OPTION_MOVE_MONS)
            {
                PrintMessage(MSG_WHICH_ONE_WILL_TAKE);
                gPokemonStorageSystemPtr->state = MSTATE_WAIT_MSG;
            }
            else
            {
                ClearSavedCursorPos();
                SetPSSCallback(PokeStorageCB_ShowPartyPokemon);
            }
            break;
        case INPUT_HIDE_PARTY:
            if (gPokemonStorageSystemPtr->boxOption == OPTION_MOVE_MONS)
            {
                if (IsMonBeingMoved() && ItemIsMail(gPokemonStorageSystemPtr->displayMonItemId))
                    gPokemonStorageSystemPtr->state = MSTATE_ERROR_HAS_MAIL;
                else
                    SetPSSCallback(PokeStorageCB_HidePartyPokemon);
            }
            break;
        case INPUT_CLOSE_BOX:
#if DEBUG
            if (gDebugStorageMonSelectionActive)
                break;
#endif
            SetPSSCallback(PokeStorageCB_OnCloseBoxPressed);
            break;
        case INPUT_PRESSED_B:
#if DEBUG
            if (gDebugStorageMonSelectionActive)
                break;
#endif
            SetPSSCallback(PokeStorageCB_OnBPressed);
            break;
        case INPUT_BOX_OPTIONS:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_HandleBoxOptions);
            break;
        case INPUT_IN_MENU:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_OnSelectedMon);
            break;
        case INPUT_SCROLL_RIGHT:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->newCurrBoxId = gPokemonStorage.currentBox + 1;
            if (gPokemonStorageSystemPtr->newCurrBoxId > (TOTAL_BOXES_COUNT - 1))
                gPokemonStorageSystemPtr->newCurrBoxId = 0;
            SetUpScrollToBox(gPokemonStorageSystemPtr->newCurrBoxId);
            gPokemonStorageSystemPtr->state = MSTATE_SCROLL_BOX;
            break;
        case INPUT_SCROLL_LEFT:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->newCurrBoxId = gPokemonStorage.currentBox - 1;
            if (gPokemonStorageSystemPtr->newCurrBoxId < 0)
                gPokemonStorageSystemPtr->newCurrBoxId = TOTAL_BOXES_COUNT - 1;
            SetUpScrollToBox(gPokemonStorageSystemPtr->newCurrBoxId);
            gPokemonStorageSystemPtr->state = MSTATE_SCROLL_BOX;
            break;
        case INPUT_DEPOSIT:
            if (!IsRemovingLastPartyMon())
            {
                if (ItemIsMail(gPokemonStorageSystemPtr->displayMonItemId))
                {
                    gPokemonStorageSystemPtr->state = MSTATE_ERROR_HAS_MAIL;
                }
                else
                {
                    PlaySE(SE_SELECT);
                    SetPSSCallback(PokeStorageCB_DepositMenu);
                }
            }
            else
            {
                gPokemonStorageSystemPtr->state = MSTATE_ERROR_LAST_PARTY_MON;
            }
            break;
        case INPUT_MOVE_MON:
            if (IsRemovingLastPartyMon())
            {
                gPokemonStorageSystemPtr->state = MSTATE_ERROR_LAST_PARTY_MON;
            }
            else
            {
                PlaySE(SE_SELECT);
                SetPSSCallback(PokeStorageCB_MoveMon);
            }
            break;
        case INPUT_SHIFT_MON:
            if (!CanShiftMon())
            {
                gPokemonStorageSystemPtr->state = MSTATE_ERROR_LAST_PARTY_MON;
            }
            else
            {
                PlaySE(SE_SELECT);
                SetPSSCallback(PokeStorageCB_ShiftMon);
            }
            break;
        case INPUT_WITHDRAW:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_WithdrawMon);
            break;
        case INPUT_PLACE_MON:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_PlaceMon);
            break;
        }
        break;
    case MSTATE_MOVE_CURSOR:
        if (!UpdateCursorPos())
        {
            if (IsCursorOnCloseBox())
                StartFlashingCloseBoxButton();
            else
                StopFlashingCloseBoxButton();
            if (gPokemonStorageSystemPtr->setMosaic)
                StartDisplayMonMosaicEffect();
            gPokemonStorageSystemPtr->state = MSTATE_HANDLE_INPUT;
        }
        break;
    case MSTATE_SCROLL_BOX:
        if (!ScrollToBox())
        {
            gPokemonStorage.currentBox = gPokemonStorageSystemPtr->newCurrBoxId;
            if (!sInPartyMenu && !IsMonBeingMoved())
            {
                RefreshDisplayMon();
                StartDisplayMonMosaicEffect();
            }
            gPokemonStorageSystemPtr->state = MSTATE_HANDLE_INPUT;
        }
        break;
    case MSTATE_WAIT_MSG:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            ClearBottomWindow();
            gPokemonStorageSystemPtr->state = MSTATE_HANDLE_INPUT;
        }
        break;
    case MSTATE_ERROR_LAST_PARTY_MON:
        PlaySE(SE_FAILURE);
        PrintMessage(MSG_LAST_POKE);
        gPokemonStorageSystemPtr->state = MSTATE_WAIT_ERROR_MSG;
        break;
    case MSTATE_ERROR_HAS_MAIL:
        PlaySE(SE_FAILURE);
        PrintMessage(MSG_PLEASE_REMOVE_MAIL);
        gPokemonStorageSystemPtr->state = MSTATE_WAIT_ERROR_MSG;
        break;
    case MSTATE_WAIT_ERROR_MSG:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_ShowPartyPokemon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        SetUpDoShowPartyMenu();
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!DoShowPartyMenu())
            SetPSSCallback(PokeStorageCB_Main);
        break;
    }
}

void PokeStorageCB_HidePartyPokemon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PlaySE(SE_SELECT);
        SetUpHidePartyMenu();
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!HidePartyMenu())
        {
            SetCursorBoxPosition(GetSavedCursorPos());
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 2:
        if (!UpdateCursorPos())
        {
            if (gPokemonStorageSystemPtr->setMosaic)
                StartDisplayMonMosaicEffect();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_OnSelectedMon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PrintMessage(MSG_IS_SELECTED);
        AddMenu();
        gPokemonStorageSystemPtr->state = 1;
        break;
    case 1:
        switch (HandleMenuInput())
        {
        case MENU_B_PRESSED:
        case MENU_CANCEL:
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
            break;
        case MENU_MOVE:
            if (IsRemovingLastPartyMon())
            {
                gPokemonStorageSystemPtr->state = 2;
            }
            else
            {
                PlaySE(SE_SELECT);
                ClearBottomWindow();
                SetPSSCallback(PokeStorageCB_MoveMon);
            }
            break;
        case MENU_PLACE:
            PlaySE(SE_SELECT);
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_PlaceMon);
            break;
        case MENU_SHIFT:
            if (!CanShiftMon())
            {
                gPokemonStorageSystemPtr->state = 2;
            }
            else
            {
                PlaySE(SE_SELECT);
                ClearBottomWindow();
                SetPSSCallback(PokeStorageCB_ShiftMon);
            }
            break;
        case MENU_WITHDRAW:
            PlaySE(SE_SELECT);
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_WithdrawMon);
            break;
        case MENU_STORE:
            if (IsRemovingLastPartyMon())
            {
                gPokemonStorageSystemPtr->state = 2;
            }
            else if (ItemIsMail(gPokemonStorageSystemPtr->displayMonItemId))
            {
                gPokemonStorageSystemPtr->state = 3;
            }
            else
            {
                PlaySE(SE_SELECT);
                ClearBottomWindow();
                SetPSSCallback(PokeStorageCB_DepositMenu);
            }
            break;
        case MENU_RELEASE:
            if (IsRemovingLastPartyMon())
            {
                gPokemonStorageSystemPtr->state = 2;
            }
            else if (gPokemonStorageSystemPtr->displayMonIsEgg)
            {
                gPokemonStorageSystemPtr->state = 4; // Cannot release an Egg.
            }
            else if (ItemIsMail(gPokemonStorageSystemPtr->displayMonItemId))
            {
                gPokemonStorageSystemPtr->state = 3;
            }
            else
            {
                PlaySE(SE_SELECT);
                SetPSSCallback(PokeStorageCB_ReleaseMon);
            }
            break;
        case MENU_SUMMARY:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_ShowMonSummary);
            break;
        case MENU_MARK:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_ShowMarkMenu);
            break;
#if DEBUG
        case MENU_DEBUG_SET:
            PlaySE(SE_SELECT);
            ClearBottomWindow();
            SetPSSCallback(Debug_ReturnFromPokeStorage);
            break;
#endif
        }
        break;
    case 2:
        PlaySE(SE_FAILURE);
        PrintMessage(MSG_LAST_POKE);
        gPokemonStorageSystemPtr->state = 5;
        break;
    case 4:
        PlaySE(SE_FAILURE);
        PrintMessage(MSG_CANT_RELEASE_EGG);
        gPokemonStorageSystemPtr->state = 5;
        break;
    case 3:
        PlaySE(SE_FAILURE);
        PrintMessage(MSG_PLEASE_REMOVE_MAIL);
        gPokemonStorageSystemPtr->state = 5;
        break;
    case 5:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_MoveMon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        InitMonPlaceChange(CHANGE_GRAB);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!DoMonPlaceChange())
        {
            if (sInPartyMenu)
                SetPSSCallback(PokeStorageCB_HandleMovingMonFromParty);
            else
                SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_PlaceMon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        InitMonPlaceChange(CHANGE_PLACE);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!DoMonPlaceChange())
        {
            if (sInPartyMenu)
                SetPSSCallback(PokeStorageCB_HandleMovingMonFromParty);
            else
                SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_ShiftMon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        InitMonPlaceChange(CHANGE_SHIFT);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!DoMonPlaceChange())
        {
            StartDisplayMonMosaicEffect();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_WithdrawMon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        if (CalculatePlayerPartyCount() == PARTY_SIZE)
        {
            PrintMessage(MSG_PARTY_FULL);
            gPokemonStorageSystemPtr->state = 1;
        }
        else
        {
            SaveCursorPos();
            InitMonPlaceChange(CHANGE_GRAB);
            gPokemonStorageSystemPtr->state = 2;
        }
        break;
    case 1:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    case 2:
        if (!DoMonPlaceChange())
        {
            SetUpDoShowPartyMenu();
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 3:
        if (!DoShowPartyMenu())
        {
            InitMonPlaceChange(CHANGE_PLACE);
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 4:
        if (!DoMonPlaceChange())
        {
            UpdatePartySlotColors();
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 5:
        SetPSSCallback(PokeStorageCB_HidePartyPokemon);
        break;
    }
}

void PokeStorageCB_DepositMenu(void)
{
    u8 boxId;

    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PrintMessage(MSG_DEPOSIT_IN_WHICH_BOX);
        LoadChooseBoxMenuGfx(&gPokemonStorageSystemPtr->chooseBoxMenu, GFXTAG_CHOOSE_BOX_MENU, PALTAG_MISC_1, 3);
        CreateChooseBoxMenuSprites(sDepositBoxId);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        boxId = HandleChooseBoxMenuInput();
        if (boxId == BOXID_NONE_CHOSEN);
        else if (boxId == BOXID_CANCELED)
        {
            ClearBottomWindow();
            DestroyChooseBoxMenuSprites();
            FreeChooseBoxMenu();
            SetPSSCallback(PokeStorageCB_Main);
        }
        else
        {
            if (TryStorePartyMonInBox(boxId))
            {
                ClearBottomWindow();
                DestroyChooseBoxMenuSprites();
                FreeChooseBoxMenu();
                gPokemonStorageSystemPtr->state = 2;
            }
            else
            {
                PrintMessage(MSG_BOX_IS_FULL);
                gPokemonStorageSystemPtr->state = 4;
            }
            sDepositBoxId = boxId;
        }
        break;
    case 2:
        CompactPartySlots();
        CompactPartySprites();
        gPokemonStorageSystemPtr->state++;
        break;
    case 3:
        if (GetNumPartySpritesCompacting() == 0)
        {
            ResetSelectionAfterDeposit();
            StartDisplayMonMosaicEffect();
            UpdatePartySlotColors();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    case 4:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintMessage(MSG_DEPOSIT_IN_WHICH_BOX);
            gPokemonStorageSystemPtr->state = 1;
        }
        break;
    }
}

void PokeStorageCB_ReleaseMon(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PrintMessage(MSG_RELEASE_POKE);
        ShowYesNoWindow(1);
        gPokemonStorageSystemPtr->state++;
        // fallthrough
    case 1:
        switch (Menu_ProcessInputNoWrap())
        {
        case MENU_B_PRESSED:
        case  1: // No
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
            break;
        case  0: // Yes
            ClearBottomWindow();
            InitCanReleaseMonVars();
            InitReleaseMon();
            gPokemonStorageSystemPtr->state++;
            break;
        }
        break;
    case 2:
        RunCanReleaseMon();
        if (!TryHideReleaseMon())
        {
            while (1)
            {
                s8 canRelease = RunCanReleaseMon();
                if (canRelease == TRUE)
                {
                    gPokemonStorageSystemPtr->state++;
                    break;
                }
                if (canRelease == FALSE)
                {
                    gPokemonStorageSystemPtr->state = 8;
                    break;
                }
            }
        }
        break;
    case 3:
        ReleaseMon();
        RefreshDisplayMonData();
        PrintMessage(MSG_WAS_RELEASED);
        gPokemonStorageSystemPtr->state++;
        break;
    case 4:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintMessage(MSG_BYE_BYE);
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 5:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            ClearBottomWindow();
            if (sInPartyMenu)
            {
                CompactPartySlots();
                CompactPartySprites();
                gPokemonStorageSystemPtr->state++;
            }
            else
            {
                gPokemonStorageSystemPtr->state = 7;
            }
        }
        break;
    case 6:
        if (GetNumPartySpritesCompacting() == 0)
        {
            RefreshDisplayMon();
            StartDisplayMonMosaicEffect();
            UpdatePartySlotColors();
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 7:
        SetPSSCallback(PokeStorageCB_Main);
        break;
    case 8:
        // Start the sequence for a Pokémon that cannot be released.
        PrintMessage(MSG_WAS_RELEASED);
        gPokemonStorageSystemPtr->state++;
        break;
    case 9:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintMessage(MSG_SURPRISE);
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 10:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            ClearBottomWindow();
            ReshowReleaseMon();
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 11:
        if (!ResetReleaseMonSpritePtr())
        {
            TrySetCursorFistAnim();
            PrintMessage(MSG_CAME_BACK);
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 12:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            PrintMessage(MSG_WORRIED);
            gPokemonStorageSystemPtr->state++;
        }
        break;
    case 13:
        if (JOY_NEW(A_BUTTON | B_BUTTON))
        {
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_ShowMonSummary(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        InitSummaryScreenData();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            sWhichToReshow = SCREEN_CHANGE_SUMMARY_SCREEN;
            gPokemonStorageSystemPtr->screenChangeType = SCREEN_CHANGE_SUMMARY_SCREEN;
            SetMainCallback2(CB2_ChangePokeStorageScreen);
        }
        break;
    }
}

void PokeStorageCB_ShowMarkMenu(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PrintMessage(MSG_MARK_POKE);
        gPokemonStorageSystemPtr->markMenu.markings = gPokemonStorageSystemPtr->displayMonMarkings;
        OpenMonMarkingsMenu(gPokemonStorageSystemPtr->displayMonMarkings, 0xb0, 0x10);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!HandleMonMarkingsMenuInput())
        {
            FreeMonMarkingsMenu();
            ClearBottomWindow();
            SetPokeStorageMonMarkings(gPokemonStorageSystemPtr->markMenu.markings);
            RefreshDisplayMonData();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_HandleMovingMonFromParty(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        CompactPartySlots();
        CompactPartySprites();
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (GetNumPartySpritesCompacting() == 0)
        {
            UpdatePartySlotColors();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

// Handle options menu that shows when the box title bar is selected
void PokeStorageCB_HandleBoxOptions(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PrintMessage(MSG_WHAT_YOU_DO);
        AddMenu();
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        switch (HandleMenuInput())
        {
        case MENU_B_PRESSED:
        case MENU_CANCEL:
            AnimateBoxScrollArrows(TRUE);
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
            break;
        case MENU_NAME:
            PlaySE(SE_SELECT);
            SetPSSCallback(PokeStorageCB_NameBox);
            break;
        case MENU_WALLPAPER:
            PlaySE(SE_SELECT);
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_HandleWallpapers);
            break;
        case MENU_JUMP:
            PlaySE(SE_SELECT);
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_JumpBox);
            break;
        }
        break;
    }
}

void PokeStorageCB_HandleWallpapers(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        AddWallpaperSetsMenu();
        PrintMessage(MSG_PICK_A_THEME);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        gPokemonStorageSystemPtr->wallpaperSetId = HandleMenuInput();
        switch (gPokemonStorageSystemPtr->wallpaperSetId)
        {
        case MENU_B_PRESSED:
            AnimateBoxScrollArrows(TRUE);
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
            break;
        case MENU_SCENERY_1 ... MENU_ETCETERA:
            PlaySE(SE_SELECT);
            gPokemonStorageSystemPtr->wallpaperSetId -= MENU_WALLPAPER_SETS_START;
            AddWallpapersMenu(gPokemonStorageSystemPtr->wallpaperSetId);
            PrintMessage(MSG_PICK_A_WALLPAPER);
            gPokemonStorageSystemPtr->state++;
            break;
        }
        break;
    case 2:
        gPokemonStorageSystemPtr->wallpaperId = HandleMenuInput();
        switch (gPokemonStorageSystemPtr->wallpaperId)
        {
        case MENU_B_PRESSED:
            ClearBottomWindow();
            gPokemonStorageSystemPtr->state = 0;
            break;
        case MENU_NOTHING_CHOSEN:
            break;
        default:
            PlaySE(SE_SELECT);
            ClearBottomWindow();
            gPokemonStorageSystemPtr->wallpaperId -= MENU_WALLPAPERS_START;
            SetWallpaperForCurrentBox(gPokemonStorageSystemPtr->wallpaperId);
            gPokemonStorageSystemPtr->state++;
            break;
        }
        break;
    case 3:
        if (!DoWallpaperGfxChange())
        {
            AnimateBoxScrollArrows(TRUE);
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_JumpBox(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        PrintMessage(MSG_JUMP_TO_WHICH_BOX);
        LoadChooseBoxMenuGfx(&gPokemonStorageSystemPtr->chooseBoxMenu, GFXTAG_CHOOSE_BOX_MENU, PALTAG_MISC_1, 3);
        CreateChooseBoxMenuSprites(gPokemonStorage.currentBox);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        gPokemonStorageSystemPtr->newCurrBoxId = HandleChooseBoxMenuInput();
        switch (gPokemonStorageSystemPtr->newCurrBoxId)
        {
        case BOXID_NONE_CHOSEN:
            break;
        default:
            ClearBottomWindow();
            DestroyChooseBoxMenuSprites();
            FreeChooseBoxMenu();
            if (gPokemonStorageSystemPtr->newCurrBoxId == BOXID_CANCELED || gPokemonStorageSystemPtr->newCurrBoxId == gPokemonStorage.currentBox)
            {
                AnimateBoxScrollArrows(TRUE);
                SetPSSCallback(PokeStorageCB_Main);
            }
            else
            {
                gPokemonStorageSystemPtr->state++;
            }
            break;
        }
        break;
    case 2:
        SetUpScrollToBox(gPokemonStorageSystemPtr->newCurrBoxId);
        gPokemonStorageSystemPtr->state++;
        break;
    case 3:
        if (!ScrollToBox())
        {
            gPokemonStorage.currentBox = gPokemonStorageSystemPtr->newCurrBoxId;
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    }
}

void PokeStorageCB_NameBox(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        SaveMovingMon();
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gPokemonStorageSystemPtr->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            sWhichToReshow = SCREEN_CHANGE_NAME_BOX;
            gPokemonStorageSystemPtr->screenChangeType = SCREEN_CHANGE_NAME_BOX;
            SetMainCallback2(CB2_ChangePokeStorageScreen);
        }
        break;
    }
}

void PokeStorageCB_OnCloseBoxPressed(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        if (IsMonBeingMoved())
        {
            PlaySE(SE_FAILURE);
            PrintMessage(MSG_HOLDING_POKE);
            gPokemonStorageSystemPtr->state = 1;
        }
        else
        {
            PlaySE(SE_SELECT);
            PrintMessage(MSG_EXIT_BOX);
            ShowYesNoWindow(0);
            gPokemonStorageSystemPtr->state = 2;
        }
        break;
    case 1:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrap())
        {
        case 1:
        case MENU_B_PRESSED:
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
            break;
        case 0:
            PlaySE(SE_PC_OFF);
            ClearBottomWindow();
            gPokemonStorageSystemPtr->state++;
            break;
        }
        break;
    case 3:
        gPokemonStorageSystemPtr->pcScreenEffect.tileTag = GFXTAG_PC_SCREEN_EFFECT;
        gPokemonStorageSystemPtr->pcScreenEffect.paletteTag = PALTAG_PC_SCREEN_EFFECT;
        gPokemonStorageSystemPtr->pcScreenEffect.horzIncrement = 20;
        gPokemonStorageSystemPtr->pcScreenEffect.vertIncrement = 0;
        ComputerScreenCloseEffect(&gPokemonStorageSystemPtr->pcScreenEffect);
        gPokemonStorageSystemPtr->state++;
        break;
    case 4:
        if (UpdateComputerScreenCloseEffect())
        {
            gPlayerPartyCount = CalculatePlayerPartyCount();
            SetMainCallback2(CB2_ExitPokeStorage);
        }
        break;
    }
}

void PokeStorageCB_OnBPressed(void)
{
    switch (gPokemonStorageSystemPtr->state)
    {
    case 0:
        if (IsMonBeingMoved())
        {
            PlaySE(SE_FAILURE);
            PrintMessage(MSG_HOLDING_POKE);
            gPokemonStorageSystemPtr->state = 1;
        }
        else
        {
            PlaySE(SE_SELECT);
            PrintMessage(MSG_CONTINUE_BOX);
            ShowYesNoWindow(0);
            gPokemonStorageSystemPtr->state = 2;
        }
        break;
    case 1:
        if (JOY_NEW(A_BUTTON | B_BUTTON | DPAD_ANY))
        {
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
        }
        break;
    case 2:
        switch (Menu_ProcessInputNoWrap())
        {
        case 0:
            ClearBottomWindow();
            SetPSSCallback(PokeStorageCB_Main);
            break;
        case MENU_B_PRESSED:
        case 1:
            PlaySE(SE_PC_OFF);
            ClearBottomWindow();
            gPokemonStorageSystemPtr->state++;
            break;
        }
        break;
    case 3:
        gPokemonStorageSystemPtr->pcScreenEffect.tileTag = GFXTAG_PC_SCREEN_EFFECT;
        gPokemonStorageSystemPtr->pcScreenEffect.paletteTag = PALTAG_PC_SCREEN_EFFECT;
        gPokemonStorageSystemPtr->pcScreenEffect.horzIncrement = 20;
        gPokemonStorageSystemPtr->pcScreenEffect.vertIncrement = 0;
        ComputerScreenCloseEffect(&gPokemonStorageSystemPtr->pcScreenEffect);
        gPokemonStorageSystemPtr->state++;
        break;
    case 4:
        if (UpdateComputerScreenCloseEffect())
        {
            gPlayerPartyCount = CalculatePlayerPartyCount();
            SetMainCallback2(CB2_ExitPokeStorage);
        }
        break;
    }
}

static void SetScrollingBackground(void)
{
    gPokemonStorageSystemPtr->scrollBackgroundTimer = 0;
    gPokemonStorageSystemPtr->bg3_Y = 0;
    gPokemonStorageSystemPtr->bg3_X = 0;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(3) | BGCNT_SCREENBASE(30);
    DmaCopy16Defvars(3, sScrollingBg_Gfx, BG_SCREEN_ADDR(28), sizeof sScrollingBg_Gfx);
    LZ77UnCompVram(sScrollingBg_Tilemap, BG_SCREEN_ADDR(30));
    LoadPalette(sScrollingBg_Pal, BG_PLTT_ID(13), PLTT_SIZEOF(8));
}

static void ScrollBackground(void)
{
    if (++gPokemonStorageSystemPtr->scrollBackgroundTimer >= 2)
    {
        gPokemonStorageSystemPtr->scrollBackgroundTimer = 0;
        gPokemonStorageSystemPtr->bg3_Y--;
        gPokemonStorageSystemPtr->bg3_X++;
    }
}

static void InitPalettesAndSprites(void)
{
    LZ77UnCompVram(gStorageSystemDisplayMenu_Gfx, BG_SCREEN_ADDR(10));
    LZ77UnCompWram(gStorageSystemDisplayMenu_Tilemap, gStorageSystemDisplayMenuTilemapBuffer);
    TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 0, 0, gStorageSystemDisplayMenuTilemapBuffer, 0, 0, 10, 20);
    LoadPalette(gStorageSystemDisplayMenu_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
    LoadPalette(gStorageSystemPkmnDataGray_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sExtraBgBlue_Pal, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
    LoadPalette(sExtraBgRed_Pal, BG_PLTT_ID(12), PLTT_SIZE_4BPP);
    LoadPalette(gSharedMenuPalette +  1, (BG_PLTT_ID(15) + 1), PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette +  1, (BG_PLTT_ID(15) + 2), PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette +  5, (BG_PLTT_ID(15) + 3), PLTT_SIZEOF(1));
    LoadPalette(gSharedMenuPalette + 12, (BG_PLTT_ID(15) + 4), PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette + 10, (BG_PLTT_ID(15) + 6), PLTT_SIZEOF(2));
    LoadPalette(gSharedMenuPalette +  2, (BG_PLTT_ID(15) + 15), PLTT_SIZEOF(1));
    LoadSpritePalette(&sWaveformSpritePalette);
    CreateDisplayMonSprite();
    CreateMarkingComboSprite();
    CreateWaveformSprites();
    RefreshDisplayMonData();
}

static void CreateMarkingComboSprite(void)
{
    gPokemonStorageSystemPtr->markingComboSprite = CreateMonMarkingComboSprite(GFXTAG_MARKING_COMBO, PALTAG_MARKING_COMBO, NULL);
    gPokemonStorageSystemPtr->markingComboSprite->oam.priority = 0;
    gPokemonStorageSystemPtr->markingComboSprite->subpriority = 1;
    gPokemonStorageSystemPtr->markingComboSprite->x = 0x28;
    gPokemonStorageSystemPtr->markingComboSprite->y = 0x95;
    gPokemonStorageSystemPtr->markingComboTilesPtr = OBJ_VRAM0 + TILE_SIZE_4BPP * GetSpriteTileStartByTag(GFXTAG_MARKING_COMBO);
}

static const struct SpriteTemplate sSpriteTemplate_Waveform;

static void CreateWaveformSprites(void)
{
    u16 i;
    struct SpriteSheet sheet = sSpriteSheet_Waveform;

    LoadSpriteSheet(&sheet);
    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->waveformSprites); i++)
    {
        u8 spriteId = CreateSprite(&sSpriteTemplate_Waveform, i * 63 + 8, 9, 2);
        gPokemonStorageSystemPtr->waveformSprites[i] = gSprites + spriteId;
    }
}

static void RefreshDisplayMonData(void)
{
    LoadDisplayMonGfx(gPokemonStorageSystemPtr->displayMonSpecies, gPokemonStorageSystemPtr->displayMonPersonality);
    PrintDisplayMonInfo();
    UpdateWaveformAnimation();
}

static void StartDisplayMonMosaicEffect(void)
{
    RefreshDisplayMonData();
    if (gPokemonStorageSystemPtr->displayMonSprite)
    {
        gPokemonStorageSystemPtr->displayMonSprite->oam.mosaic = TRUE;
        gPokemonStorageSystemPtr->displayMonSprite->data[0] = 10;
        gPokemonStorageSystemPtr->displayMonSprite->data[1] = 1;
        gPokemonStorageSystemPtr->displayMonSprite->callback = SpriteCB_DisplayMonMosaic;
        REG_MOSAIC = (gPokemonStorageSystemPtr->displayMonSprite->data[0] << 12) | (gPokemonStorageSystemPtr->displayMonSprite->data[0] << 8);
    }
}

static void SpriteCB_DisplayMonMosaic(struct Sprite *sprite)
{
    sprite->data[0] -= sprite->data[1];
    if (sprite->data[0] < 0)
        sprite->data[0] = 0;
    REG_MOSAIC = (sprite->data[0] << 12) | (sprite->data[0] << 8);
    if (sprite->data[0] == 0)
    {
        sprite->oam.mosaic = FALSE;
        sprite->callback = SpriteCallbackDummy;
    }
}

static const struct SpriteTemplate sSpriteTemplate_DisplayMon;

static void CreateDisplayMonSprite(void)
{
    u16 i;
    u16 tileStart;
    u8 palSlot;
    u8 spriteId;

    struct SpriteSheet sheet = {
        .data = gPokemonStorageSystemPtr->tileBuffer,
        .size = MON_PIC_SIZE,
        .tag = GFXTAG_DISPLAY_MON
    };
    struct SpritePalette palette = {
        .data = gPokemonStorageSystemPtr->displayMonPalBuffer,
        .tag = PALTAG_DISPLAY_MON
    };
    struct SpriteTemplate template = sSpriteTemplate_DisplayMon;

    for (i = 0; i < MON_PIC_SIZE; i++)
    {
        gPokemonStorageSystemPtr->tileBuffer[i] = 0;
    }
    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->displayMonPalBuffer); i++)
    {
        gPokemonStorageSystemPtr->displayMonPalBuffer[i] = 0;
    }
    gPokemonStorageSystemPtr->displayMonSprite = NULL;
    do
    {
        tileStart = LoadSpriteSheet(&sheet);
        if (tileStart == 0)
            break;

        palSlot = LoadSpritePalette(&palette);
        if (palSlot == 0xFF)
            break;

        spriteId = CreateSprite(&template, 40, 48, 0);
        if (spriteId == MAX_SPRITES)
            break;

        gPokemonStorageSystemPtr->displayMonSprite = &gSprites[spriteId];
        gPokemonStorageSystemPtr->displayMonPalOffset = OBJ_PLTT_ID(palSlot);
        gPokemonStorageSystemPtr->displayMonTilePtr = (void *)(OBJ_VRAM0 + TILE_SIZE_4BPP * tileStart);
    } while (0);
    if (gPokemonStorageSystemPtr->displayMonSprite == NULL)
    {
        FreeSpriteTilesByTag(GFXTAG_DISPLAY_MON);
        FreeSpritePaletteByTag(PALTAG_DISPLAY_MON);
    }
}

static void LoadDisplayMonGfx(u16 species, u32 pid)
{
    if (gPokemonStorageSystemPtr->displayMonSprite)
    {
        if (species != SPECIES_NONE)
        {
            HandleLoadSpecialPokePic(gMonFrontPicTable + species, gMonFrontPicCoords[species].size, 1, gPokemonStorageSystemPtr->unusedBuffer, gPokemonStorageSystemPtr->tileBuffer, species, pid);
            LZ77UnCompWram(gPokemonStorageSystemPtr->displayMonPalette, gPokemonStorageSystemPtr->displayMonPalBuffer);
            CpuCopy32(gPokemonStorageSystemPtr->tileBuffer, gPokemonStorageSystemPtr->displayMonTilePtr, MON_PIC_SIZE);
            LoadPalette(gPokemonStorageSystemPtr->displayMonPalBuffer, gPokemonStorageSystemPtr->displayMonPalOffset, PLTT_SIZE_4BPP);
            gPokemonStorageSystemPtr->displayMonSprite->invisible = FALSE;
        }
        else
        {
            gPokemonStorageSystemPtr->displayMonSprite->invisible = TRUE;
        }
    }
}

static void PrintDisplayMonInfo(void)
{
    if (gPokemonStorageSystemPtr->displayMonSpecies)
    {
        UpdateMonMarkingTiles(gPokemonStorageSystemPtr->displayMonMarkings, gPokemonStorageSystemPtr->markingComboTilesPtr);
        gPokemonStorageSystemPtr->markingComboSprite->invisible = FALSE;
    }
    else
    {
        gPokemonStorageSystemPtr->markingComboSprite->invisible = TRUE;
    }
    Menu_EraseWindowRect(0, 11, 9, 17);
    Menu_PrintText(gPokemonStorageSystemPtr->displayMonItemName, 1, 16);
    Menu_PrintText(gPokemonStorageSystemPtr->displayMonNameText, 1, 11);
    Menu_PrintText(gPokemonStorageSystemPtr->displayMonSpeciesName, 0, 13);
    Menu_PrintText(gPokemonStorageSystemPtr->displayMonGenderLvlText, 1, 15);
}

// Turn the wave animation on the sides of the data panel on/off
static void UpdateWaveformAnimation(void)
{
    u16 i;

    if (gPokemonStorageSystemPtr->displayMonSpecies != SPECIES_NONE)
    {
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 1, 0, gStorageSystemDisplayMenuTilemapBuffer, 1, 0, 8, 2);
        for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->waveformSprites); i++)
            StartSpriteAnimIfDifferent(gPokemonStorageSystemPtr->waveformSprites[i], i * 2 + 1);
    }
    else
    {
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 1, 0, gStorageSystemDisplayMenuTilemapBuffer, 10, 0, 8, 2);
        for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->waveformSprites); i++)
            StartSpriteAnim(gPokemonStorageSystemPtr->waveformSprites[i], i * 2);
    }
}

static void InitSupplementalTilemaps(void)
{
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_SCREENBASE(15);
    LZ77UnCompVram(gStorageSystemPartyMenu_Gfx, BG_SCREEN_ADDR(13));
    LZ77UnCompWram(gStorageSystemPartyMenu_Tilemap, gPokemonStorageSystemPtr->partyMenuTilemapBuffer);
    LoadPalette(gStorageSystemPartyMenu_Pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
    LoadPalette(gStorageSystemCloseBoxButton_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
    DmaClear16(3, BG_SCREEN_ADDR(15), BG_SCREEN_SIZE);
    SetPartySlotTilemaps();
    if (sInPartyMenu)
    {
        UpdateCloseBoxButtonTilemap(TRUE);
        CreatePartyMonsSprites(TRUE);
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 10, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 0, 0, 12, 22);
    }
    else
    {
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 10, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 0, 20, 12, 2);
        UpdateCloseBoxButtonTilemap(TRUE);
    }
    gPokemonStorageSystemPtr->closeBoxFlashing = FALSE;
}

static void SetUpShowPartyMenu(void)
{
    gPokemonStorageSystemPtr->partyMenuTilemapSourceY = 20;
    gPokemonStorageSystemPtr->partyMenuY = 2;
    gPokemonStorageSystemPtr->partyMenuMoveTimer = 0;
    CreatePartyMonsSprites(FALSE);
}

static bool8 ShowPartyMenu(void)
{
    if (gPokemonStorageSystemPtr->partyMenuMoveTimer == 20)
        return FALSE;
    gPokemonStorageSystemPtr->partyMenuTilemapSourceY--;
    gPokemonStorageSystemPtr->partyMenuY++;
    TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 10, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 0, gPokemonStorageSystemPtr->partyMenuTilemapSourceY, 12, gPokemonStorageSystemPtr->partyMenuY);
    MovePartySprites(TILE_HEIGHT);
    if (++gPokemonStorageSystemPtr->partyMenuMoveTimer == 20)
    {
        sInPartyMenu = TRUE;
        return FALSE;
    }
    return TRUE;
}

static void SetUpHidePartyMenu(void)
{
    gPokemonStorageSystemPtr->partyMenuTilemapSourceY = 0;
    gPokemonStorageSystemPtr->partyMenuY = 22;
    gPokemonStorageSystemPtr->partyMenuMoveTimer = 0;
}

static bool8 HidePartyMenu(void)
{
    if (gPokemonStorageSystemPtr->partyMenuMoveTimer == 20)
        return FALSE;
    gPokemonStorageSystemPtr->partyMenuTilemapSourceY++;
    gPokemonStorageSystemPtr->partyMenuY--;
    TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 10, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 0, gPokemonStorageSystemPtr->partyMenuTilemapSourceY, 12, gPokemonStorageSystemPtr->partyMenuY);
    TilemapRectQueue_AddClear(BG_SCREEN_ADDR(15), 10, gPokemonStorageSystemPtr->partyMenuY, 12, 1);
    MovePartySprites(-TILE_HEIGHT);
    if (++gPokemonStorageSystemPtr->partyMenuMoveTimer == 20)
    {
        sInPartyMenu = FALSE;
        DestroyAllPartyMonIcons();
        CompactPartySlots();
        // The close box button gets partially covered by
        // the party menu, restore it
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 21, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 12, 0, 1, 2);
        return FALSE;
    }
    return TRUE;
}

static void UpdateCloseBoxButtonTilemap(bool8 normal)
{
    if (normal)
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 21, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 12, 0, 9, 2);
    else
        TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 21, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 12, 2, 9, 2);
}

static void StartFlashingCloseBoxButton(void)
{
    gPokemonStorageSystemPtr->closeBoxFlashing = TRUE;
    gPokemonStorageSystemPtr->closeBoxFlashTimer = 30;
    gPokemonStorageSystemPtr->closeBoxFlashState = TRUE;
}

static void StopFlashingCloseBoxButton(void)
{
    if (gPokemonStorageSystemPtr->closeBoxFlashing)
    {
        gPokemonStorageSystemPtr->closeBoxFlashing = FALSE;
        UpdateCloseBoxButtonTilemap(TRUE);
    }
}

static void UpdateCloseBoxButtonFlash(void)
{
    if (gPokemonStorageSystemPtr->closeBoxFlashing && ++gPokemonStorageSystemPtr->closeBoxFlashTimer > 30)
    {
        gPokemonStorageSystemPtr->closeBoxFlashTimer = 0;
        gPokemonStorageSystemPtr->closeBoxFlashState = gPokemonStorageSystemPtr->closeBoxFlashState ? FALSE : TRUE;
        UpdateCloseBoxButtonTilemap(gPokemonStorageSystemPtr->closeBoxFlashState);
    }
}

static void SetPartySlotTilemaps(void)
{
    int i;

    // Skips first party slot, it should always be drawn
    // as if it has a Pokémon in it
    for (i = 1; i < PARTY_SIZE; i++)
    {
        u16 tilemapSourceX;
        bool32 hasMon = GetMonData(gPlayerParty + i, MON_DATA_SPECIES);
        if (hasMon)
            hasMon = TRUE;
        tilemapSourceX = hasMon ? 12 : 16;
        CopyTilemapRectFixedWidth(gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 7, (i - 1) * 3 + 1, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, tilemapSourceX, 4, 4, 3);
    }
}

static void UpdatePartySlotColors(void)
{
    SetPartySlotTilemaps();
    TilemapRectQueue_AddCopy(BG_SCREEN_ADDR(15), 10, 0, gPokemonStorageSystemPtr->partyMenuTilemapBuffer, 0, 0, 12, 22);
}

static void SetUpDoShowPartyMenu(void)
{
    gPokemonStorageSystemPtr->showPartyMenuState = 0;
    PlaySE(SE_WIN_OPEN);
    SetUpShowPartyMenu();
}

static bool8 DoShowPartyMenu(void)
{
    switch (gPokemonStorageSystemPtr->showPartyMenuState)
    {
    case 0:
        if (!ShowPartyMenu())
        {
            SetCursorInParty();
            gPokemonStorageSystemPtr->showPartyMenuState++;
        }
        break;
    case 1:
        if (!UpdateCursorPos())
        {
            if (gPokemonStorageSystemPtr->setMosaic)
                StartDisplayMonMosaicEffect();
            gPokemonStorageSystemPtr->showPartyMenuState++;
        }
        break;
    case 2:
        return FALSE;
    }
    return TRUE;
}

static const struct OamData sOamData_DisplayMon;
static const struct SpriteTemplate sSpriteTemplate_DisplayMon =
{
    .tileTag = GFXTAG_DISPLAY_MON,
    .paletteTag = PALTAG_DISPLAY_MON,
    .oam = &sOamData_DisplayMon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct StorageMessage sMessages[] =
{
    [MSG_EXIT_BOX]             = {.text = gText_ExitFromBox,             .format = MSG_VAR_NONE},
    [MSG_WHAT_YOU_DO]          = {.text = gText_WhatDoYouWantToDo,       .format = MSG_VAR_NONE},
    [MSG_PICK_A_THEME]         = {.text = gText_PleasePickATheme,        .format = MSG_VAR_NONE},
    [MSG_PICK_A_WALLPAPER]     = {.text = gText_PickTheWallpaper,        .format = MSG_VAR_NONE},
    [MSG_IS_SELECTED]          = {.text = gText_PkmnIsSelected,          .format = MSG_VAR_MON_NAME_1},
    [MSG_JUMP_TO_WHICH_BOX]    = {.text = gText_JumpToWhichBox,          .format = MSG_VAR_NONE},
    [MSG_DEPOSIT_IN_WHICH_BOX] = {.text = gText_DepositInWhichBox,       .format = MSG_VAR_NONE},
    [MSG_WAS_DEPOSITED]        = {.text = gText_PkmnWasDeposited,        .format = MSG_VAR_MON_NAME_1},
    [MSG_BOX_IS_FULL]          = {.text = gText_BoxIsFull2,              .format = MSG_VAR_NONE},
    [MSG_RELEASE_POKE]         = {.text = gText_ReleaseThisPokemon,      .format = MSG_VAR_NONE},
    [MSG_WAS_RELEASED]         = {.text = gText_PkmnWasReleased,         .format = MSG_VAR_RELEASE_MON_1},
    [MSG_BYE_BYE]              = {.text = gText_ByeByePkmn,              .format = MSG_VAR_RELEASE_MON_3},
    [MSG_MARK_POKE]            = {.text = gText_MarkYourPkmn,            .format = MSG_VAR_NONE},
    [MSG_LAST_POKE]            = {.text = gText_ThatsYourLastPkmn,       .format = MSG_VAR_NONE},
    [MSG_PARTY_FULL]           = {.text = gText_YourPartysFull,          .format = MSG_VAR_NONE},
    [MSG_HOLDING_POKE]         = {.text = gText_YoureHoldingAPkmn,       .format = MSG_VAR_NONE},
    [MSG_WHICH_ONE_WILL_TAKE]  = {.text = gText_WhichOneWillYouTake,     .format = MSG_VAR_NONE},
    [MSG_CANT_RELEASE_EGG]     = {.text = gText_YouCantReleaseAnEgg,     .format = MSG_VAR_NONE},
    [MSG_CONTINUE_BOX]         = {.text = gText_ContinueBoxOperations,   .format = MSG_VAR_NONE},
    [MSG_CAME_BACK]            = {.text = gText_PkmnCameBack,            .format = MSG_VAR_MON_NAME_1},
    [MSG_WORRIED]              = {.text = gText_WasItWorriedAboutYou,    .format = MSG_VAR_NONE},
    [MSG_SURPRISE]             = {.text = gText_FourEllipsesExclamation, .format = MSG_VAR_NONE},
    [MSG_PLEASE_REMOVE_MAIL]   = {.text = gText_PleaseRemoveTheMail,     .format = MSG_VAR_NONE}
};

static void PrintMessage(u8 id)
{
    u8 *txtPtr;

    Menu_DrawStdWindowFrame(10, 16, 29, 19);

    switch (sMessages[id].format)
    {
    case MSG_VAR_MON_NAME_2:
        txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, sMessages[id].text);
        txtPtr = StringCopy(txtPtr, gPokemonStorageSystemPtr->displayMonName);
        break;
    case MSG_VAR_RELEASE_MON_2:
        txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, sMessages[id].text);
        txtPtr = StringCopy(txtPtr, gPokemonStorageSystemPtr->releaseMonName);
        break;
    case MSG_VAR_MON_NAME_1:
        // Selection, deposit and return messages follow the displayed name.
        txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, gPokemonStorageSystemPtr->displayMonName);
        txtPtr = StringCopy(txtPtr, sMessages[id].text);
        break;
    case MSG_VAR_RELEASE_MON_1:
        // English appends a suffix. The other languages place the name with {STR_VAR_1}.
        txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, gPokemonStorageSystemPtr->releaseMonName);
#if ENGLISH
        txtPtr = StringCopy(txtPtr, sMessages[id].text);
#else
        txtPtr = LocalizedStringFormatName(gPokemonStorageSystemPtr->messageText, sMessages[id].text);
#endif
        break;
    case MSG_VAR_MON_NAME_3:
        {
            const u8 *suffix;
            const u8 *text;

            text = sMessages[id].text;
            suffix = &text[StringLength(text)] + 1;

            txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, sMessages[id].text);
            txtPtr = StringCopy(txtPtr, gPokemonStorageSystemPtr->displayMonName);
            txtPtr = StringCopy(txtPtr, suffix);
        }
        break;
    case MSG_VAR_RELEASE_MON_3:
        {
            const u8 *suffix;
            const u8 *text;

            text = sMessages[id].text;
            suffix = &text[StringLength(text)] - 1;

            txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, sMessages[id].text);
            txtPtr = StringCopy(txtPtr - 1, gPokemonStorageSystemPtr->releaseMonName);
            txtPtr = StringCopy(txtPtr, suffix);
        }
        break;
    case MSG_VAR_NONE:
    default:
        txtPtr = StringCopy(gPokemonStorageSystemPtr->messageText, sMessages[id].text);
        break;
    }

    while (txtPtr < gPokemonStorageSystemPtr->messageTextBoundary)
    {
        txtPtr[0] = CHAR_SPACE;
        txtPtr++;
    }

    txtPtr[0] = EOS;
    Menu_PrintText(gPokemonStorageSystemPtr->messageText, 11, 17);
}

static const struct OamData sOamData_DisplayMon =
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
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0
};

static const struct OamData sOamData_Waveform =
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
    .affineParam = 0
};

static const union AnimCmd sAnim_Waveform_LeftOff[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Waveform_LeftOn[] =
{
    ANIMCMD_FRAME(2, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(6, 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd sAnim_Waveform_RightOff[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Waveform_RightOn[] =
{
    ANIMCMD_FRAME(10, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(12, 8),
    ANIMCMD_JUMP(0)
};

static const union AnimCmd *const sAnims_Waveform[] =
{
    sAnim_Waveform_LeftOff,
    sAnim_Waveform_LeftOn,
    sAnim_Waveform_RightOff,
    sAnim_Waveform_RightOn
};

static const struct SpriteTemplate sSpriteTemplate_Waveform =
{
    .tileTag = GFXTAG_WAVEFORM,
    .paletteTag = PALTAG_MISC_2,
    .oam = &sOamData_Waveform,
    .anims = sAnims_Waveform,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static void ShowYesNoWindow(s8 cursorPos)
{
    DisplayYesNoMenu(23, 10, 0);
    Menu_MoveCursor(cursorPos);
}

static void ClearBottomWindow(void)
{
    Menu_DestroyCursor();
    Menu_EraseWindowRect(10, 16, 29, 19);
    Menu_EraseWindowRect(23, 10, 29, 15);
}

static void AddWallpaperSetsMenu(void)
{
    InitPokeStorageMenu();
    SetMenuText(MENU_SCENERY_1);
    SetMenuText(MENU_SCENERY_2);
    SetMenuText(MENU_SCENERY_3);
    SetMenuText(MENU_ETCETERA);
    AddMenu();
}

static void AddWallpapersMenu(u8 wallpaperSet)
{
    InitPokeStorageMenu();
    switch (wallpaperSet)
    {
    case (MENU_SCENERY_1 - MENU_WALLPAPER_SETS_START):
        SetMenuText(MENU_FOREST);
        SetMenuText(MENU_CITY);
        SetMenuText(MENU_DESERT);
        SetMenuText(MENU_SAVANNA);
        break;
    case (MENU_SCENERY_2 - MENU_WALLPAPER_SETS_START):
        SetMenuText(MENU_CRAG);
        SetMenuText(MENU_VOLCANO);
        SetMenuText(MENU_SNOW);
        SetMenuText(MENU_CAVE);
        break;
    case (MENU_SCENERY_3 - MENU_WALLPAPER_SETS_START):
        SetMenuText(MENU_BEACH);
        SetMenuText(MENU_SEAFLOOR);
        SetMenuText(MENU_RIVER);
        SetMenuText(MENU_SKY);
        break;
    case (MENU_ETCETERA - MENU_WALLPAPER_SETS_START):
        SetMenuText(MENU_POLKADOT);
        SetMenuText(MENU_POKECENTER);
        SetMenuText(MENU_MACHINE);
        SetMenuText(MENU_SIMPLE);
        break;
    }
    AddMenu();
}
