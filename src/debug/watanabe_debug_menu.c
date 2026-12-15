#if DEBUG
#include "global.h"
#include "constants/trainers.h"
#include "constants/rgb.h"
#include "constants/characters.h"
#include "constants/pokedex.h"
#include "constants/pokemon.h"
#include "decompress.h"
#include "ewram.h"
#include "random.h"
#include "gba/flash_internal.h"
#include "constants/items.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "debug.h"
#include "palette.h"
#include "scanline_effect.h"
#include "main.h"
#include "task.h"
#include "sprite.h"
#include "text.h"
#include "menu.h"
#include "script.h"
#include "overworld.h"
#include "data.h"
#include "battle_main.h"
#include "fieldmap.h"
#include "save.h"
#include "sound.h"
#include "pokedex.h"
#include "load_save.h"
#include "pokemon_storage_system.h"
#include "battle.h"
#include "battle_bg.h"
#include "item.h"
#include "pokemon_summary_screen.h"
#include "pokemon_icon.h"
#include "field_effect.h"
struct WatanabeDebugPokemonEditorField {
    u32 minValue;
    u32 maxValue;
    u8 disableValueAdjustment;
    u8 digitCount;
};
struct WatanabeDebugMenuItem {
    const u8 * text;
    union {
        u8 battleModeValues[2];
        u32 trainerAiMask;
        u8 byteValue;
        const struct WatanabeDebugPokemonEditorField *editorField;
    } data;
};

enum
{
    WATANABE_FIELD_NATIONAL_DEX_NUM,
    WATANABE_FIELD_LEVEL,
    WATANABE_FIELD_EXP,
    WATANABE_FIELD_OT_ID,
    WATANABE_FIELD_PERSONALITY,
    WATANABE_FIELD_GENDER,
    WATANABE_FIELD_NATURE,
    WATANABE_FIELD_MOVE1,
    WATANABE_FIELD_MOVE2,
    WATANABE_FIELD_MOVE3,
    WATANABE_FIELD_MOVE4,
    WATANABE_FIELD_HELD_ITEM,
    WATANABE_FIELD_ABILITY_NUM,
    WATANABE_FIELD_HP_IV,
    WATANABE_FIELD_HP_EV,
    WATANABE_FIELD_ATK_IV,
    WATANABE_FIELD_ATK_EV,
    WATANABE_FIELD_DEF_IV,
    WATANABE_FIELD_DEF_EV,
    WATANABE_FIELD_SPEED_IV,
    WATANABE_FIELD_SPEED_EV,
    WATANABE_FIELD_SPATK_IV,
    WATANABE_FIELD_SPATK_EV,
    WATANABE_FIELD_SPDEF_IV,
    WATANABE_FIELD_SPDEF_EV,
    WATANABE_FIELD_COOL,
    WATANABE_FIELD_BEAUTY,
    WATANABE_FIELD_CUTE,
    WATANABE_FIELD_SMART,
    WATANABE_FIELD_TOUGH,
    WATANABE_FIELD_SHEEN,
    WATANABE_FIELD_FRIENDSHIP,
    WATANABE_FIELD_POKERUS,
    WATANABE_FIELD_IS_EGG,
    WATANABE_FIELD_STATUS,
    // Calculated stats
    WATANABE_FIELD_MAX_HP,
    WATANABE_FIELD_ATK,
    WATANABE_FIELD_DEF,
    WATANABE_FIELD_SPEED,
    WATANABE_FIELD_SPATK,
    WATANABE_FIELD_SPDEF,
    // Display rows for three stats each
    WATANABE_FIELD_SPEED_SPATK_SPDEF = 0xFD,
    WATANABE_FIELD_HP_ATK_DEF = 0xFE,
};

struct WatanabePokemonCreatorState {
    struct Pokemon pokemon;
    u32 values[0x40];
    u32 previousValue;
    u8 categoryIndex;
    u8 categoryFieldIndex;
    u8 digitIndex;
    u8 textBuffer[259];
};

struct WatanabeGraphicsBrowserState {
    u16 graphicsId;
    u8 primarySpriteId;
    u8 backSpriteId;
    u8 iconSpriteId;
    u8 isColorPickerActive;
    u8 spritePaletteNum;
    u8 editableColorIndex;
    u8 palettePulsePhase;
    u8 useShinyPalette;
    u8 selectedRgbComponent;
    struct PlttData selectedColor;
    u16 savedPalette[PLTT_SIZE_4BPP / sizeof(u16)];
};

#define eWatanabePokemonCreatorState (*(struct WatanabePokemonCreatorState *)(gSharedMem + 0x18000))
#define eWatanabeGraphicsBrowserState (*(struct WatanabeGraphicsBrowserState *)(gSharedMem + 0x18000))

EWRAM_DATA u8 gWatanabeSizeComparisonPalette[PLTT_SIZE_4BPP] = { 0 };
EWRAM_DATA u8 gWatanabeBattleDebugState[0x10] = { 0 };
EWRAM_DATA struct WatanabePokemonCreatorState * gWatanabePokemonCreatorState = NULL;
EWRAM_DATA struct WatanabeGraphicsBrowserState * gWatanabeGraphicsBrowserState = NULL;

u32 gWatanabeDebugTrainerAISelectionFlags;

void Task_WatanabeDebugInitSizeComparison(u8 taskId);
void Task_WatanabeDebugHandleSizeComparisonInput(u8 taskId);
void WatanabeDebug_InitBattleSetupScreen(u8);
void Task_WatanabeDebugInitPartySelection(u8 taskId);
void Task_WatanabeDebugShowPlayerPartyCursor(u8 taskId);
void Task_WatanabeDebugHandlePlayerPartyInput(u8 taskId);
void Task_WatanabeDebugShowEnemyPartyCursor(u8 taskId);
void Task_WatanabeDebugHandleEnemyPartyInput(u8 taskId);
void WatanabeDebug_DrawPlayerParty(void);
void WatanabeDebug_DrawEnemyParty(void);
bool8 WatanabeDebug_HasEnoughBattleMons(void);
void Task_WatanabeDebugInitBattleModeMenu(u8 taskId);
void Task_WatanabeDebugShowBattleModeCursor(u8 taskId);
void Task_WatanabeDebugHandleBattleModeInput(u8 taskId);
void Task_WatanabeDebugShowTrainerAICursor(u8 taskId);
void Task_WatanabeDebugHandleTrainerAIInput(u8 taskId);
void WatanabeDebug_DrawTrainerAIOptions(u8);
void Task_WatanabeDebugInitBattleEnvironmentMenu(u8 taskId);
void Task_WatanabeDebugShowBattleEnvironmentCursor(u8 taskId);
void Task_WatanabeDebugHandleBattleEnvironmentInput(u8 taskId);
void WatanabeDebug_DrawBattleEnvironmentOptions(u8);
void Task_WatanabeDebugInitGenderMenu(u8 taskId);
void Task_WatanabeDebugShowGenderCursor(u8 taskId);
void Task_WatanabeDebugHandleGenderInput(u8 taskId);
void Task_WatanabeDebugStartBattle(u8 taskId);
void Task_WatanabeDebugStartBattleStage2(u8 taskId);
void Task_WatanabeDebugStartBattleStage3(u8 taskId);
void Task_WatanabeDebugStartBattleStage4(u8 taskId);
void Task_WatanabeDebugStartBattleStage5(u8 taskId);
void Task_WatanabeDebugLaunchBattle(u8 taskId);
void Task_WatanabeDebugInitPokemonCreator(u8 taskId);
void Task_WatanabeDebugDrawPokemonCreator(u8 taskId);
void Task_WatanabeDebugHandlePokemonCreatorInput(u8 taskId);
void Task_WatanabeDebugHandlePokemonFieldInput(u8 taskId);
void Task_WatanabeDebugWaitForCreationResultDismissal(u8 taskId);
void WatanabeDebug_RecreatePokemon(void);
void WatanabeDebug_RecalculatePokemonForExperience(void);
void WatanabeDebug_RecalculatePokemonStats(void);
void WatanabeDebug_CreatePokemon(void);
void WatanabeDebug_MovePokemonCreatorCursor(u8);
void WatanabeDebug_DrawPokemonCreatorFields(void);
void WatanabeDebug_RedrawPokemonCreatorFields(void);
void WatanabeDebug_AdjustPokemonCreatorValue(u8);
void WatanabeDebug_CopyTextPrefix(u8 *, const u8 *, u8);
void WatanabeDebug_AppendColoredNumber(u8 *, u32, u8, u8);
void WatanabeDebug_PrintHexValue(u16, u8, u8, u8);
void Task_WatanabeDebugInitPokemonGraphicsBrowser(u8 taskId);
void Task_WatanabeDebugLoadPokemonGraphics(u8 taskId);
void Task_WatanabeDebugRefreshPokemonPalette(u8 taskId);
void Task_WatanabeDebugHandlePokemonGraphicsInput(u8 taskId);
void Task_WatanabeDebugReloadPokemonGraphics(u8 taskId);
void Task_WatanabeDebugHandlePokemonColorInput(u8 taskId);
void Task_WatanabeDebugApplyPokemonPaletteColor(u8 taskId);
void SpriteCB_WatanabeDebugColorPicker(struct Sprite *);
void Task_WatanabeDebugInitTrainerGraphicsBrowser(u8 taskId);
void Task_WatanabeDebugLoadTrainerGraphics(u8 taskId);
void Task_WatanabeDebugRefreshTrainerPalette(u8 taskId);
void Task_WatanabeDebugHandleTrainerGraphicsInput(u8 taskId);
void Task_WatanabeDebugReloadTrainerGraphics(u8 taskId);
void Task_WatanabeDebugHandleTrainerColorInput(u8 taskId);
void Task_WatanabeDebugApplyTrainerPaletteColor(u8 taskId);

#define SPRITETAG_WATANABE 0x1000

u8 gWatanabeGraphicsBrowserTiles[];
u16 gWatanabeGraphicsBrowserPalette[];

struct SpriteSheet gSpriteSheets_WatanabeGraphicsBrowser[] = {
    {gWatanabeGraphicsBrowserTiles, 64 * TILE_SIZE_4BPP, SPRITETAG_WATANABE},
    {}
};
struct SpritePalette gSpritePalettes_WatanabeGraphicsBrowser[] = {
    {gWatanabeGraphicsBrowserPalette, SPRITETAG_WATANABE},
    {}
};

void SpriteCB_WatanabeDebugDummy(struct Sprite *sprite)
{

}

void WatanabeDebug_InitScreen(void)
{
    SetVBlankCallback(NULL);
    REG_DISPCNT = 0;
    REG_BG3CNT = 0;
    REG_BG2CNT = 0;
    REG_BG1CNT = 0;
    REG_BG0CNT = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    DmaFill16Large(3, 0, VRAM, VRAM_SIZE, 0x1000);
    DmaFill32Defvars(3, 0, OAM, OAM_SIZE);
    DmaFill16Defvars(3, 0, PLTT, PLTT_SIZE);
    ResetPaletteFade();
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade(); // I really don't want palette fade here
    FreeAllSpritePalettes();
    LoadSpriteSheet(gSpriteSheets_WatanabeGraphicsBrowser);
    LoadSpritePalette(gSpritePalettes_WatanabeGraphicsBrowser);
    Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
    InitMenuWindow(&gMenuTextWindowTemplate);
}

void CB2_WatanabeDebugRun(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

void CB2_WatanabeDebugWaitForFade(void)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(CB2_WatanabeDebugRun);
    }

    else
    {
        AnimateSprites();
        BuildOamBuffer();
        UpdatePaletteFade();
    }
}

void Task_WatanabeDebugExitToField(u8 taskId)
{
    DestroyTask(taskId);
    UnlockPlayerFieldControls();
    SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
}

void VBlankCB_WatanabeDebug(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void WatanabeDebug_PrintDecimal3(u16 value, u8 x, u8 y)
{
    u8 i;
    u8 digit;
    u8 text[4];
    bool8 hasHundredsDigit;

    for (i = 0; i < 3; i++)
        text[i] = CHAR_SPACE;
    text[3] = EOS;

    hasHundredsDigit = FALSE;
    digit = value / 100;
    if (digit)
    {
        text[0] = CHAR_0 + digit;
        hasHundredsDigit = TRUE;
    }

    digit = (value % 100) / 10;
    if (digit || hasHundredsDigit)
    {
        text[1] = CHAR_0 + digit;
    }

    text[2] = CHAR_0 + ((value % 100) % 10);

    Menu_PrintText(text, x, y);
}

void WatanabeDebug_PrintSpeciesName(u16 species, u8 x, u8 y)
{
    u8 speciesName[POKEMON_NAME_LENGTH + 1];
    u8 i;

    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        speciesName[i] = CHAR_SPACE;
    speciesName[i] = EOS;

    for (i = 0; gSpeciesNames[species][i] != EOS && i < POKEMON_NAME_LENGTH; i++)
        speciesName[i] = gSpeciesNames[species][i];

    Menu_PrintText(speciesName, x, y);
}

u16 WatanabeDebug_AdvanceSpeciesId(u8 direction, u16 species)
{
    switch (direction)
    {
        default:
        case 0:
            if (species > SPECIES_BULBASAUR)
                species--;
            else
                species = NUM_SPECIES - 1;
            break;
        case 1:
            if (species < NUM_SPECIES - 1)
                species++;
            else
                species = SPECIES_BULBASAUR;
            break;
    }
    return species;
}

u16 WatanabeDebug_AdvanceTrainerGraphicsId(u8 direction, u16 graphicsId)
{
    switch (direction)
    {
        default:
        case 0:
            if (graphicsId)
                graphicsId--;
            else
                graphicsId = 0x52;
            break;
        case 1:
            if (graphicsId < 0x52)
                graphicsId++;
            else
                graphicsId = 0;
            break;
    }
    return graphicsId;
}

void WatanabeDebug_DrawCursor(u8 cursorY, u8 left, u8 top, u8 bottom, u8 showCursor)
{
    u8 cursor[] = _("▶");
    Menu_BlankWindowRect(left, top, left, bottom);
    if (showCursor)
        Menu_PrintText(cursor, left, cursorY);
}

const u8 gWatanabeDebugFlashDataPrefix[] = {0x25, 0x20, 0x01, 0x08};

void WatanabeDebug_ProgramFlashSector30(void)
{
    ProgramFlashSectorAndVerify(30, (void *)gWatanabeDebugFlashDataPrefix);
}

void CB2_WatanabeDebugSaveGame(void)
{
    switch (gMain.state)
    {
        default:
        case 0:
            SaveMapView();
            WriteSaveBlock2();
            gMain.state = 1;
            break;
        case 1:
            if (WriteSaveBlock1Sector())
                gMain.state++;
            break;
        case 2:
            PlaySE(SE_SAVE);
            gMain.state++;
            break;
        case 3:
            if (!IsSEPlaying())
            {
                UnlockPlayerFieldControls();
                SetMainCallback2(CB2_ReturnToFieldFadeFromBlack);
            }
            break;
    }
}

#define tSizeComparisonNationalDexNum data[0]
#define tSizeComparisonPokemonSpriteId data[2]
#define tSizeComparisonTrainerSpriteId data[3]
#define tSizeComparisonTrainerYOffset data[4]
#define tSizeComparisonPokemonYOffset data[5]
#define tSizeComparisonTrainerScale data[6]
#define tSizeComparisonPokemonScale data[7]
#define tSizeComparisonIsTrainerSelected data[8]
void InitSizeComparison(void)
{
    u8 taskId;
    u16 savedIme;
    WatanabeDebug_InitScreen();
    gReservedSpritePaletteCount = 1;
    LoadPalette(gWatanabeSizeComparisonPalette, OBJ_PLTT_ID(0), PLTT_SIZE_4BPP);

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    SetVBlankCallback(VBlankCB_WatanabeDebug);
    SetMainCallback2(CB2_WatanabeDebugWaitForFade);
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON;
    taskId = CreateTask(Task_WatanabeDebugInitSizeComparison, 0);
    gTasks[taskId].tSizeComparisonNationalDexNum = NATIONAL_DEX_TREECKO;
}

const u8 gText_WatanabeSizeComparisonScale[] = DTR("ひりつ", "SCALE");
const u8 gText_WatanabeSizeComparisonHeight[] = DTR("たかさ", "HEIGHT");
const u8 gText_WatanabeSizeComparisonShrink[] = DTR("Lキー▶しゅくしょう", "{LEFT_ARROW}: SHRINK");
const u8 gText_WatanabeSizeComparisonEnlarge[] = DTR("Rキー▶かくだい", "{RIGHT_ARROW}: ENLARGE");
const u8 gText_WatanabeSizeComparisonMoveUp[] = DTR("Uキー▶うえ　いどう", "{UP_ARROW}: MOVE UP");
const u8 gText_WatanabeSizeComparisonMoveDown[] = DTR("Dキー▶した　いどう", "{DOWN_ARROW}: MOVE DOWN");
const u8 gText_WatanabeSizeComparisonSwitchControl[] = DTR("Aボタン▶そうさきりかえ", "A: SWITCH CONTROL");
const u8 gText_WatanabeSizeComparisonQuit[] = DTR("Bボタン▶やめる", "B: QUIT");
const u8 gText_WatanabeSizeComparisonStart[] = DTR("スタート:", "START:");
const u8 gText_WatanabeSizeComparisonSelect[] = DTR(":セレクト", ":SELECT");

#ifdef NONMATCHING
void Task_WatanabeDebugInitSizeComparison(u8 taskId)
{
    u16 natDexNum = gTasks[taskId].tSizeComparisonNationalDexNum;
    u16 species = NationalPokedexNumToSpecies(natDexNum);
    u16 trainerSpriteId;
    u16 pokemonSpriteId;
    struct SaveBlock2 *saveBlock2 = &gSaveBlock2;

    Menu_DrawStdWindowFrame(6, 0, 23, 9);

    Menu_DrawStdWindowFrame(0, 0, 5, 9);
    Menu_PrintText(gText_WatanabeSizeComparisonScale, 1, 1);
    Menu_PrintText(gText_WatanabeSizeComparisonHeight, 1, 5);

    Menu_DrawStdWindowFrame(24, 0, 29, 9);
    Menu_PrintText(gText_WatanabeSizeComparisonScale, 25, 1);
    Menu_PrintText(gText_WatanabeSizeComparisonHeight, 25, 5);

    Menu_DrawStdWindowFrame(0, 10, 11, 19);
    Menu_PrintText(gText_WatanabeSizeComparisonShrink, 1, 11);
    Menu_PrintText(gText_WatanabeSizeComparisonEnlarge, 1, 13);
    Menu_PrintText(gText_WatanabeSizeComparisonMoveUp, 1, 15);
    Menu_PrintText(gText_WatanabeSizeComparisonMoveDown, 1, 17);

    Menu_DrawStdWindowFrame(12, 10, 29, 15);
    Menu_PrintText(gText_WatanabeSizeComparisonSwitchControl, 13, 11);
    Menu_PrintText(gText_WatanabeSizeComparisonQuit, 13, 13);

    Menu_DrawStdWindowFrame(12, 16, 29, 19);
    Menu_PrintText(gText_WatanabeSizeComparisonStart, 13, 17);
    Menu_PrintText(gText_WatanabeSizeComparisonSelect, 24, 17);

    WatanabeDebug_PrintSpeciesName(species, 18, 17);

    trainerSpriteId = CreateSizeScreenTrainerPic(saveBlock2->playerGender, 0x98, 0x28, 0);
    gSprites[trainerSpriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
    gSprites[trainerSpriteId].oam.matrixNum = 2;
    gSprites[trainerSpriteId].oam.priority = 0;
    gSprites[trainerSpriteId].oam.paletteNum = 0;
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(0));
    gSprites[trainerSpriteId].y2 = gPokedexEntries[natDexNum].trainerOffset;
    SetOamMatrix(2, gPokedexEntries[natDexNum].trainerScale, 0, 0, gPokedexEntries[natDexNum].trainerScale);
    gTasks[taskId].tSizeComparisonTrainerSpriteId = trainerSpriteId;
    gTasks[taskId].tSizeComparisonTrainerYOffset = gPokedexEntries[natDexNum].trainerOffset;
    gTasks[taskId].tSizeComparisonTrainerScale = gPokedexEntries[natDexNum].trainerScale;

    pokemonSpriteId = CreateMonSpriteFromNationalDexNumber(natDexNum, 0x58, 0x28, 1);
    gSprites[pokemonSpriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
    gSprites[pokemonSpriteId].oam.matrixNum = 1;
    gSprites[pokemonSpriteId].oam.priority = 0;
    gSprites[pokemonSpriteId].oam.paletteNum = 0;
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(0));
    gSprites[pokemonSpriteId].y2 = gPokedexEntries[natDexNum].pokemonOffset;
    SetOamMatrix(1, gPokedexEntries[natDexNum].pokemonScale, 0, 0, gPokedexEntries[natDexNum].pokemonScale);
    gTasks[taskId].tSizeComparisonPokemonSpriteId = pokemonSpriteId;
    gTasks[taskId].tSizeComparisonPokemonYOffset = gPokedexEntries[natDexNum].pokemonOffset;
    gTasks[taskId].tSizeComparisonPokemonScale = gPokedexEntries[natDexNum].pokemonScale;
    gTasks[taskId].tSizeComparisonIsTrainerSelected = 0;
    gTasks[taskId].data[9] = 0;

    REG_WININ = 0x3F1F;
    REG_WINOUT = 0x001F;
    REG_WIN0H = ((gTasks[taskId].tSizeComparisonIsTrainerSelected * 64 + 0x38) << 8) + (gTasks[taskId].tSizeComparisonIsTrainerSelected * 64 + 0x78);
    REG_WIN0V = 0x0848;
    REG_WIN1H = 0x31BF;
    REG_WIN1V = 0x014F;
    REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
    REG_BLDALPHA = 0;
    REG_BLDY = 7;
    REG_DISPCNT |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
    gTasks[taskId].func = Task_WatanabeDebugHandleSizeComparisonInput;
}
#else
NAKED void Task_WatanabeDebugInitSizeComparison(u8 taskId)
{
    asm("\tpush\t{r4, r5, r6, r7, lr}\n"
        "\tmov\tr7, sl\n"
        "\tmov\tr6, r9\n"
        "\tmov\tr5, r8\n"
        "\tpush\t{r5, r6, r7}\n"
        "\tadd\tsp, sp, #0xffffffd8\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr0, r0, #0x18\n"
        "\tldr\tr1, ._56        @ gTasks\n"
        "\tlsl\tr2, r0, #0x2\n"
        "\tadd\tr0, r2, r0\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr7, r0, r1\n"
        "\tldrh\tr0, [r7, #0x8]\n"
        "\tstr\tr0, [sp, #0x4]\n"
        "\tbl\tNationalPokedexNumToSpecies\n"
        "\tmov\tr1, sp\n"
        "\tstrh\tr0, [r1, #0x8]\n"
        "\tadd\tr2, r0, #0\n"
        "\tlsl\tr2, r2, #0x10\n"
        "\tstr\tr2, [sp, #0xc]\n"
        "\tlsr\tr2, r2, #0x10\n"
        "\tmov\tr9, r2\n"
        "\tldr\tr3, ._56 + 4    @ gSaveBlock2\n"
        "\tmov\tr8, r3\n"
        "\tmov\tr0, #0x6\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x17\n"
        "\tmov\tr3, #0x9\n"
        "\tbl\tMenu_DrawStdWindowFrame\n"
        "\tmov\tr0, #0x0\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x5\n"
        "\tmov\tr3, #0x9\n"
        "\tbl\tMenu_DrawStdWindowFrame\n"
        "\tldr\tr5, ._56 + 8    @ gWatanabeDebugFlashDataPrefix\n"
        "\tadd\tr0, r5, #0\n"
        "\tmov\tr1, #0x1\n"
        "\tmov\tr2, #0x1\n"
        "\tbl\tMenu_PrintText\n"
        "\tldr\tr4, ._56 + 12   @ gText_WatanabeSizeComparisonHeight\n"
        "\tadd\tr0, r4, #0\n"
        "\tmov\tr1, #0x1\n"
        "\tmov\tr2, #0x5\n"
        "\tbl\tMenu_PrintText\n"
        "\tmov\tr0, #0x18\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x1d\n"
        "\tmov\tr3, #0x9\n"
        "\tbl\tMenu_DrawStdWindowFrame\n"
        "\tadd\tr0, r5, #0\n"
        "\tmov\tr1, #0x19\n"
        "\tmov\tr2, #0x1\n"
        "\tbl\tMenu_PrintText\n"
        "\tadd\tr0, r4, #0\n"
        "\tmov\tr1, #0x19\n"
        "\tmov\tr2, #0x5\n"
        "\tbl\tMenu_PrintText\n"
        "\tmov\tr0, #0x0\n"
        "\tmov\tr1, #0xa\n"
        "\tmov\tr2, #0xb\n"
        "\tmov\tr3, #0x13\n"
        "\tbl\tMenu_DrawStdWindowFrame\n"
        "\tldr\tr0, ._56 + 16   @ gText_WatanabeSizeComparisonShrink\n"
        "\tmov\tr1, #0x1\n"
        "\tmov\tr2, #0xb\n"
        "\tbl\tMenu_PrintText\n"
        "\tldr\tr0, ._56 + 20   @ gText_WatanabeSizeComparisonEnlarge\n"
        "\tmov\tr1, #0x1\n"
        "\tmov\tr2, #0xd\n"
        "\tbl\tMenu_PrintText\n"
        "\tldr\tr0, ._56 + 24   @ gText_WatanabeSizeComparisonMoveUp\n"
        "\tmov\tr1, #0x1\n"
        "\tmov\tr2, #0xf\n"
        "\tbl\tMenu_PrintText\n"
        "\tldr\tr0, ._56 + 28   @ gText_WatanabeSizeComparisonMoveDown\n"
        "\tmov\tr1, #0x1\n"
        "\tmov\tr2, #0x11\n"
        "\tbl\tMenu_PrintText\n"
        "\tmov\tr0, #0xc\n"
        "\tmov\tr1, #0xa\n"
        "\tmov\tr2, #0x1d\n"
        "\tmov\tr3, #0xf\n"
        "\tbl\tMenu_DrawStdWindowFrame\n"
        "\tldr\tr0, ._56 + 32   @ gText_WatanabeSizeComparisonSwitchControl\n"
        "\tmov\tr1, #0xd\n"
        "\tmov\tr2, #0xb\n"
        "\tbl\tMenu_PrintText\n"
        "\tldr\tr0, ._56 + 36   @ gText_WatanabeSizeComparisonQuit\n"
        "\tmov\tr1, #0xd\n"
        "\tmov\tr2, #0xd\n"
        "\tbl\tMenu_PrintText\n"
        "\tmov\tr0, #0xc\n"
        "\tmov\tr1, #0x10\n"
        "\tmov\tr2, #0x1d\n"
        "\tmov\tr3, #0x13\n"
        "\tbl\tMenu_DrawStdWindowFrame\n"
        "\tldr\tr0, ._56 + 40   @ gText_WatanabeSizeComparisonStart\n"
        "\tmov\tr1, #0xd\n"
        "\tmov\tr2, #0x11\n"
        "\tbl\tMenu_PrintText\n"
        "\tldr\tr0, ._56 + 44   @ gText_WatanabeSizeComparisonSelect\n"
        "\tmov\tr1, #0x18\n"
        "\tmov\tr2, #0x11\n"
        "\tbl\tMenu_PrintText\n"
        "\tmov\tr0, r9\n"
        "\tmov\tr1, #0x12\n"
        "\tmov\tr2, #0x11\n"
        "\tbl\tWatanabeDebug_PrintSpeciesName\n"
        "\tmov\tr1, r8\n"
        "\tldrb\tr0, [r1, #0x8]\n"
        "\tmov\tr1, #0x98\n"
        "\tmov\tr2, #0x28\n"
        "\tmov\tr3, #0x0\n"
        "\tbl\tCreateSizeScreenTrainerPic\n"
        "\tmov\tr2, sp\n"
        "\tstrh\tr0, [r2, #0x10]\n"
        "\tadd\tr3, r0, #0\n"
        "\tlsl\tr3, r3, #0x10\n"
        "\tstr\tr3, [sp, #0x18]\n"
        "\tlsr\tr0, r3, #0x10\n"
        "\tstr\tr0, [sp, #0x14]\n"
        "\tlsl\tr4, r0, #0x4\n"
        "\tadd\tr4, r4, r0\n"
        "\tlsl\tr4, r4, #0x2\n"
        "\tldr\tr1, ._56 + 48   @ gSprites\n"
        "\tadd\tr4, r4, r1\n"
        "\tldrb\tr1, [r4, #0x1]\n"
        "\tmov\tr2, #0x4\n"
        "\tneg\tr2, r2\n"
        "\tmov\tsl, r2\n"
        "\tmov\tr0, sl\n"
        "\tand\tr0, r0, r1\n"
        "\tmov\tr3, #0x1\n"
        "\torr\tr0, r0, r3\n"
        "\tstrb\tr0, [r4, #0x1]\n"
        "\tldrb\tr1, [r4, #0x3]\n"
        "\tmov\tr0, #0x3f\n"
        "\tneg\tr0, r0\n"
        "\tmov\tr9, r0\n"
        "\tand\tr0, r0, r1\n"
        "\tmov\tr1, #0x4\n"
        "\torr\tr0, r0, r1\n"
        "\tstrb\tr0, [r4, #0x3]\n"
        "\tldrb\tr1, [r4, #0x5]\n"
        "\tsub\tr2, r2, #0x9\n"
        "\tmov\tr8, r2\n"
        "\tmov\tr0, r8\n"
        "\tand\tr0, r0, r1\n"
        "\tmov\tr3, #0xf\n"
        "\tand\tr0, r0, r3\n"
        "\tstrb\tr0, [r4, #0x5]\n"
        "\tmov\tr0, #0x0\n"
        "\tbl\tGetSpritePaletteTagByPaletteNum\n"
        "\tlsl\tr0, r0, #0x10\n"
        "\tlsr\tr0, r0, #0x10\n"
        "\tbl\tFreeSpritePaletteByTag\n"
        "\tldr\tr0, ._56 + 52   @ gPokedexEntries\n"
        "\tldr\tr1, [sp, #0x4]\n"
        "\tlsl\tr5, r1, #0x3\n"
        "\tadd\tr5, r5, r1\n"
        "\tlsl\tr5, r5, #0x2\n"
        "\tadd\tr5, r5, r0\n"
        "\tldrh\tr6, [r5, #0x20]\n"
        "\tstrh\tr6, [r4, #0x26]\n"
        "\tldrh\tr4, [r5, #0x1e]\n"
        "\tstr\tr4, [sp]\n"
        "\tmov\tr0, #0x2\n"
        "\tadd\tr1, r4, #0\n"
        "\tmov\tr2, #0x0\n"
        "\tmov\tr3, #0x0\n"
        "\tbl\tSetOamMatrix\n"
        "\tmov\tr2, sp\n"
        "\tldrh\tr2, [r2, #0x14]\n"
        "\tstrh\tr2, [r7, #0xe]\n"
        "\tstrh\tr6, [r7, #0x10]\n"
        "\tstrh\tr4, [r7, #0x14]\n"
        "\tldr\tr0, [sp, #0x4]\n"
        "\tmov\tr1, #0x58\n"
        "\tmov\tr2, #0x28\n"
        "\tmov\tr3, #0x1\n"
        "\tbl\tCreateMonSpriteFromNationalDexNumber\n"
        "\tmov\tr3, sp\n"
        "\tstrh\tr0, [r3, #0x1c]\n"
        "\tlsl\tr0, r0, #0x10\n"
        "\tstr\tr0, [sp, #0x24]\n"
        "\tlsr\tr1, r0, #0x10\n"
        "\tstr\tr1, [sp, #0x20]\n"
        "\tlsl\tr4, r1, #0x4\n"
        "\tadd\tr4, r4, r1\n"
        "\tlsl\tr4, r4, #0x2\n"
        "\tldr\tr2, ._56 + 48   @ gSprites\n"
        "\tadd\tr4, r4, r2\n"
        "\tldrb\tr0, [r4, #0x1]\n"
        "\tmov\tr3, sl\n"
        "\tand\tr3, r3, r0\n"
        "\tmov\tr0, #0x1\n"
        "\torr\tr3, r3, r0\n"
        "\tstrb\tr3, [r4, #0x1]\n"
        "\tldrb\tr0, [r4, #0x3]\n"
        "\tmov\tr1, r9\n"
        "\tand\tr1, r1, r0\n"
        "\tmov\tr0, #0x2\n"
        "\torr\tr1, r1, r0\n"
        "\tstrb\tr1, [r4, #0x3]\n"
        "\tldrb\tr0, [r4, #0x5]\n"
        "\tmov\tr2, r8\n"
        "\tand\tr2, r2, r0\n"
        "\tmov\tr3, #0xf\n"
        "\tand\tr2, r2, r3\n"
        "\tstrb\tr2, [r4, #0x5]\n"
        "\tmov\tr0, #0x0\n"
        "\tbl\tGetSpritePaletteTagByPaletteNum\n"
        "\tlsl\tr0, r0, #0x10\n"
        "\tlsr\tr0, r0, #0x10\n"
        "\tbl\tFreeSpritePaletteByTag\n"
        "\tldrh\tr0, [r5, #0x1c]\n"
        "\tmov\tr8, r0\n"
        "\tstrh\tr0, [r4, #0x26]\n"
        "\tldrh\tr4, [r5, #0x1a]\n"
        "\tstr\tr4, [sp]\n"
        "\tmov\tr0, #0x1\n"
        "\tadd\tr1, r4, #0\n"
        "\tmov\tr2, #0x0\n"
        "\tmov\tr3, #0x0\n"
        "\tbl\tSetOamMatrix\n"
        "\tmov\tr1, sp\n"
        "\tldrh\tr1, [r1, #0x20]\n"
        "\tstrh\tr1, [r7, #0xc]\n"
        "\tmov\tr2, r8\n"
        "\tstrh\tr2, [r7, #0x12]\n"
        "\tstrh\tr4, [r7, #0x16]\n"
        "\tmov\tr3, #0x0\n"
        "\tstrh\tr3, [r7, #0x18]\n"
        "\tstrh\tr3, [r7, #0x1a]\n"
        "\tldr\tr1, ._56 + 56   @ 0x4000048\n"
        "\tldr\tr2, ._56 + 60   @ 0x3f1f\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tadd\tr1, r1, #0x2\n"
        "\tmov\tr0, #0x1f\n"
        "\tstrh\tr0, [r1]\n"
        "\tldr\tr2, ._56 + 64   @ 0x4000040\n"
        "\tmov\tr3, #0x18\n"
        "\tldsh\tr1, [r7, r3]\n"
        "\tlsl\tr1, r1, #0x6\n"
        "\tadd\tr0, r1, #0\n"
        "\tadd\tr0, r0, #0x38\n"
        "\tlsl\tr0, r0, #0x8\n"
        "\tadd\tr1, r1, #0x78\n"
        "\tadd\tr0, r0, r1\n"
        "\tstrh\tr0, [r2]\n"
        "\tldr\tr1, ._56 + 68   @ 0x4000044\n"
        "\tldr\tr2, ._56 + 72   @ 0x848\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tsub\tr1, r1, #0x2\n"
        "\tldr\tr3, ._56 + 76   @ 0x31bf\n"
        "\tadd\tr0, r3, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tadd\tr1, r1, #0x4\n"
        "\tldr\tr2, ._56 + 80   @ 0x14f\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tadd\tr1, r1, #0xa\n"
        "\tmov\tr0, #0xe1\n"
        "\tstrh\tr0, [r1]\n"
        "\tldr\tr0, ._56 + 84   @ 0x4000052\n"
        "\tmov\tr3, #0x0\n"
        "\tstrh\tr3, [r0]\n"
        "\tadd\tr1, r1, #0x4\n"
        "\tmov\tr0, #0x7\n"
        "\tstrh\tr0, [r1]\n"
        "\tmov\tr2, #0x80\n"
        "\tlsl\tr2, r2, #0x13\n"
        "\tldrh\tr0, [r2]\n"
        "\tmov\tr3, #0xc0\n"
        "\tlsl\tr3, r3, #0x7\n"
        "\tadd\tr1, r3, #0\n"
        "\torr\tr0, r0, r1\n"
        "\tstrh\tr0, [r2]\n"
        "\tldr\tr0, ._56 + 88   @ Task_WatanabeDebugHandleSizeComparisonInput\n"
        "\tstr\tr0, [r7]\n"
        "\tadd\tsp, sp, #0x28\n"
        "\tpop\t{r3, r4, r5}\n"
        "\tmov\tr8, r3\n"
        "\tmov\tr9, r4\n"
        "\tmov\tsl, r5\n"
        "\tpop\t{r4, r5, r6, r7}\n"
        "\tpop\t{r0}\n"
        "\tbx\tr0\n"
        "._57:\n"
        "\t.align\t2, 0\n"
        "._56:\n"
        "\t.word\tgTasks\n"
        "\t.word\tgSaveBlock2\n"
        "\t.word\tgWatanabeDebugFlashDataPrefix+0x4\n"
        "\t.word\tgText_WatanabeSizeComparisonHeight\n"
        "\t.word\tgText_WatanabeSizeComparisonShrink\n"
        "\t.word\tgText_WatanabeSizeComparisonEnlarge\n"
        "\t.word\tgText_WatanabeSizeComparisonMoveUp\n"
        "\t.word\tgText_WatanabeSizeComparisonMoveDown\n"
        "\t.word\tgText_WatanabeSizeComparisonSwitchControl\n"
        "\t.word\tgText_WatanabeSizeComparisonQuit\n"
        "\t.word\tgText_WatanabeSizeComparisonStart\n"
        "\t.word\tgText_WatanabeSizeComparisonSelect\n"
        "\t.word\tgSprites\n"
        "\t.word\tgPokedexEntries\n"
        "\t.word\t0x4000048\n"
        "\t.word\t0x3f1f\n"
        "\t.word\t0x4000040\n"
        "\t.word\t0x4000044\n"
        "\t.word\t0x848\n"
        "\t.word\t0x31bf\n"
        "\t.word\t0x14f\n"
        "\t.word\t0x4000052\n"
        "\t.word\tTask_WatanabeDebugHandleSizeComparisonInput+1");
}
#endif // NONMATCHING

void Task_WatanabeDebugHandleSizeComparisonInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_WatanabeDebugWaitForFade);
        gTasks[taskId].func = Task_WatanabeDebugExitToField;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gTasks[taskId].tSizeComparisonIsTrainerSelected ^= 1;
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        if (gTasks[taskId].tSizeComparisonIsTrainerSelected)
        {
            if (JOY_HELD(R_BUTTON))
                gTasks[taskId].tSizeComparisonTrainerScale += 16;
            else
                gTasks[taskId].tSizeComparisonTrainerScale += 1;
            if ((u16)gTasks[taskId].tSizeComparisonTrainerScale > 0x8000)
                gTasks[taskId].tSizeComparisonTrainerScale = 0x8000;
        }
        else
        {
            if (JOY_HELD(R_BUTTON))
                gTasks[taskId].tSizeComparisonPokemonScale += 16;
            else
                gTasks[taskId].tSizeComparisonPokemonScale += 1;
            if ((u16)gTasks[taskId].tSizeComparisonPokemonScale > 0x8000)
                gTasks[taskId].tSizeComparisonPokemonScale = 0x8000;
        }
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        if (gTasks[taskId].tSizeComparisonIsTrainerSelected)
        {
            if (JOY_HELD(R_BUTTON))
                gTasks[taskId].tSizeComparisonTrainerScale -= 16;
            else
                gTasks[taskId].tSizeComparisonTrainerScale -= 1;
            if (gTasks[taskId].tSizeComparisonTrainerScale < Q_8_8(1.0))
                gTasks[taskId].tSizeComparisonTrainerScale = Q_8_8(1.0);
        }
        else
        {
            if (JOY_HELD(R_BUTTON))
                gTasks[taskId].tSizeComparisonPokemonScale -= 16;
            else
                gTasks[taskId].tSizeComparisonPokemonScale -= 1;
            if (gTasks[taskId].tSizeComparisonPokemonScale < Q_8_8(1.0))
                gTasks[taskId].tSizeComparisonPokemonScale = Q_8_8(1.0);
        }
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (gTasks[taskId].tSizeComparisonIsTrainerSelected)
        {
            gTasks[taskId].tSizeComparisonTrainerYOffset--;
        }
        else
        {
            gTasks[taskId].tSizeComparisonPokemonYOffset--;
        }
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (gTasks[taskId].tSizeComparisonIsTrainerSelected)
        {
            gTasks[taskId].tSizeComparisonTrainerYOffset++;
        }
        else
        {
            gTasks[taskId].tSizeComparisonPokemonYOffset++;
        }
    }
    else if (JOY_REPEAT(START_BUTTON))
    {
        if (gTasks[taskId].tSizeComparisonNationalDexNum < NATIONAL_DEX_COUNT)
            gTasks[taskId].tSizeComparisonNationalDexNum++;
        else
            gTasks[taskId].tSizeComparisonNationalDexNum = NATIONAL_DEX_BULBASAUR;
        DestroySprite(gSprites + gTasks[taskId].tSizeComparisonPokemonSpriteId);
        DestroySprite(gSprites + gTasks[taskId].tSizeComparisonTrainerSpriteId);
        gTasks[taskId].func = Task_WatanabeDebugInitSizeComparison;
    }
    else if (JOY_REPEAT(SELECT_BUTTON))
    {
        if (gTasks[taskId].tSizeComparisonNationalDexNum > NATIONAL_DEX_BULBASAUR)
            gTasks[taskId].tSizeComparisonNationalDexNum--;
        else
            gTasks[taskId].tSizeComparisonNationalDexNum = NATIONAL_DEX_COUNT;
        DestroySprite(gSprites + gTasks[taskId].tSizeComparisonPokemonSpriteId);
        DestroySprite(gSprites + gTasks[taskId].tSizeComparisonTrainerSpriteId);
        gTasks[taskId].func = Task_WatanabeDebugInitSizeComparison;
    }
    else
    {
        u16 scale = gTasks[taskId].tSizeComparisonPokemonScale;
        u16 offset = gTasks[taskId].tSizeComparisonPokemonYOffset;
        SetOamMatrix(1, scale, 0, 0, scale);
        WatanabeDebug_PrintHexValue(scale, 1, 3, 4);
        WatanabeDebug_PrintHexValue(offset, 1, 7, 4);
        gSprites[gTasks[taskId].tSizeComparisonPokemonSpriteId].y2 = offset;

        scale = gTasks[taskId].tSizeComparisonTrainerScale;
        offset = gTasks[taskId].tSizeComparisonTrainerYOffset;
        SetOamMatrix(2, scale, 0, 0, scale);
        WatanabeDebug_PrintHexValue(scale, 25, 3, 4);
        WatanabeDebug_PrintHexValue(offset, 25, 7, 4);
        gSprites[gTasks[taskId].tSizeComparisonTrainerSpriteId].y2 = offset;

        REG_WIN0H = ((gTasks[taskId].tSizeComparisonIsTrainerSelected * 64 + 0x38) << 8) + (gTasks[taskId].tSizeComparisonIsTrainerSelected * 64 + 0x78);
    }
}
#undef tSizeComparisonNationalDexNum
#undef tSizeComparisonPokemonSpriteId
#undef tSizeComparisonTrainerSpriteId
#undef tSizeComparisonTrainerYOffset
#undef tSizeComparisonPokemonYOffset
#undef tSizeComparisonTrainerScale
#undef tSizeComparisonPokemonScale
#undef tSizeComparisonIsTrainerSelected

void WatanabeDebug_FormatSpeciesName(u8 * dest, u16 species)
{
    u8 i;

    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        dest[i] = CHAR_SPACE;
    dest[i] = EOS;

    dest[0] = CHAR_HYPHEN;

    if (species != SPECIES_NONE)
    {
        for (i = 0; gSpeciesNames[species][i] != EOS && i < POKEMON_NAME_LENGTH; i++)
            dest[i] = gSpeciesNames[species][i];
    }
}

void WatanabeDebug_RecalculateAndHealParty(bool8 isEnemyParty)
{
    u8 i;
    u16 maxHp;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (isEnemyParty)
        {
            struct Pokemon *pokemon = gEnemyParty + i;
            if (GetMonData(pokemon, MON_DATA_SPECIES) != SPECIES_NONE)
            {
                CalculateMonStats(pokemon);
                maxHp = GetMonData(pokemon, MON_DATA_MAX_HP);
                SetMonData(pokemon, MON_DATA_HP, &maxHp);
            }
        }
        else
        {
            struct Pokemon *pokemon = gPlayerParty + i;
            if (GetMonData(pokemon, MON_DATA_SPECIES) != SPECIES_NONE)
            {
                CalculateMonStats(pokemon);
                maxHp = GetMonData(pokemon, MON_DATA_MAX_HP);
                SetMonData(pokemon, MON_DATA_HP, &maxHp);
            }
        }
    }
}

#define WATANABE_BATTLE_START_ON_ENEMY_PARTY 0
#define WATANABE_BATTLE_PLAYER_PARTY_SELECTION 1
#define WATANABE_BATTLE_ENEMY_PARTY_SELECTION 2
#define WATANABE_BATTLE_MODE_SELECTION 3
#define WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET 4
#define WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR 5
#define WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET 6
#define WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR 7
#define WATANABE_BATTLE_PLAYER_GENDER_SELECTION 8
#define WATANABE_BATTLE_REQUIRED_MONS_PER_SIDE 12
#define WATANABE_BATTLE_SAVED_PLAYER_GENDER 13
void InitBattleForDebug(void)
{
    SavePlayerParty();
    gWatanabeBattleDebugState[WATANABE_BATTLE_SAVED_PLAYER_GENDER] = gSaveBlock2.playerGender;
    gWatanabeBattleDebugState[WATANABE_BATTLE_START_ON_ENEMY_PARTY] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION] = MALE;
    gWatanabeBattleDebugState[WATANABE_BATTLE_REQUIRED_MONS_PER_SIDE] = 0;
    gWatanabeDebugTrainerAISelectionFlags = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    WatanabeDebug_InitBattleSetupScreen(0);
    CreateTask(Task_WatanabeDebugInitBattleModeMenu, 0);
}

void WatanabeDebug_RestartBattleSetup(void)
{
    gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION] = 0;
    gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION] = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    WatanabeDebug_InitBattleSetupScreen(0);
    CreateTask(Task_WatanabeDebugInitBattleModeMenu, 0);
}

const u8 gText_WatanabeBattleModeWild[] = DTR("やせいたいせん", "Wild BATTLE");
const u8 gText_WatanabeBattleModeSingle[] = DTR("1VS1たいせん", "1v1 BATTLE");
const u8 gText_WatanabeBattleModeDouble[] = DTR("2VS2たいせん", "2v2 BATTLE");
const u8 gText_WatanabeBattleModeLinkSingle[] = DTR("{COLOR BLUE}1VS1つうしんたいせん",
                                         "{COLOR BLUE}LINK 1v1 BATTLE");
const u8 gText_WatanabeBattleModeLinkDouble[] = DTR("{COLOR BLUE}2VS2つうしんたいせん",
                                         "{COLOR BLUE}LINK 2v2 BATTLE");

const struct WatanabeDebugMenuItem gWatanabeBattleModeItems[] = {
	{gText_WatanabeBattleModeWild, {.battleModeValues = {0x00, 0x01}}},
	{gText_WatanabeBattleModeSingle, {.battleModeValues = {BATTLE_TYPE_TRAINER, 0x01}}},
	{gText_WatanabeBattleModeDouble, {.battleModeValues = {BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE, 0x02}}},
	{gText_WatanabeBattleModeLinkSingle, {.battleModeValues = {BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK, 0x01}}},
	{gText_WatanabeBattleModeLinkDouble, {.battleModeValues = {BATTLE_TYPE_TRAINER | BATTLE_TYPE_LINK | BATTLE_TYPE_DOUBLE, 0x02}}}
};

const u8 gText_WatanabeTrainerAIBaseType[] = DTR("きほんタイプ", "Base type");
const u8 gText_WatanabeTrainerAIType2[] = DTR("AIタイプ2", "AI type 2");
const u8 gText_WatanabeTrainerAIType3[] = DTR("AIタイプ3", "AI type 3");
const u8 gText_WatanabeTrainerAIType4[] = DTR("AIタイプ4", "AI type 4");
const u8 gText_WatanabeTrainerAIType5[] = DTR("AIタイプ5", "AI type 5");
const u8 gText_WatanabeTrainerAIType6[] = DTR("AIタイプ6", "AI type 6");
const u8 gText_WatanabeTrainerAIType7[] = DTR("AIタイプ7", "AI type 7");
const u8 gText_WatanabeTrainerAIType8[] = DTR("AIタイプ8", "AI type 8");
const u8 gText_WatanabeTrainerAIType9[] = DTR("AIタイプ9", "AI type 9");
const u8 gText_WatanabeTrainerAIType10[] = DTR("AIタイプ10", "AI type 10");

const struct WatanabeDebugMenuItem gWatanabeTrainerAIModeItems[] = {
	{gText_WatanabeTrainerAIBaseType, {.trainerAiMask = 0x1}},
	{gText_WatanabeTrainerAIType2, {.trainerAiMask = 0x2}},
	{gText_WatanabeTrainerAIType3, {.trainerAiMask = 0x4}},
	{gText_WatanabeTrainerAIType4, {.trainerAiMask = 0x8}},
	{gText_WatanabeTrainerAIType5, {.trainerAiMask = 0x10}},
	{gText_WatanabeTrainerAIType6, {.trainerAiMask = 0x20}},
	{gText_WatanabeTrainerAIType7, {.trainerAiMask = 0x40}},
	{gText_WatanabeTrainerAIType8, {.trainerAiMask = 0x80}},
	{gText_WatanabeTrainerAIType9, {.trainerAiMask = 0x100}},
	{gText_WatanabeTrainerAIType10, {.trainerAiMask = 0x200}}
};

const u8 gText_WatanabeBattleEnvironmentGrass[] = DTR("くさ", "GRASS");
const u8 gText_WatanabeBattleEnvironmentTallGrass[] = DTR("ながい　くさ", "TALL GRASS");
const u8 gText_WatanabeBattleEnvironmentSand[] = DTR("すな", "SAND");
const u8 gText_WatanabeBattleEnvironmentWater[] = DTR("みず", "WATER");
const u8 gText_WatanabeBattleEnvironmentSea[] = DTR("うみ", "SEA");
const u8 gText_WatanabeBattleEnvironmentPond[] = DTR("いけ", "POND");
const u8 gText_WatanabeBattleEnvironmentRocky[] = DTR("いわ", "ROCKY");
const u8 gText_WatanabeBattleEnvironmentCave[] = DTR("どうくつ", "CAVE");
const u8 gText_WatanabeBattleEnvironmentOther[] = DTR("そのた", "OTHER");

const struct WatanabeDebugMenuItem gWatanabeBattleEnvironmentItems[] = {
	{gText_WatanabeBattleEnvironmentGrass, {.byteValue = BATTLE_ENVIRONMENT_GRASS}},
	{gText_WatanabeBattleEnvironmentTallGrass, {.byteValue = BATTLE_ENVIRONMENT_LONG_GRASS}},
	{gText_WatanabeBattleEnvironmentSand, {.byteValue = BATTLE_ENVIRONMENT_SAND}},
	{gText_WatanabeBattleEnvironmentWater, {.byteValue = BATTLE_ENVIRONMENT_UNDERWATER}},
	{gText_WatanabeBattleEnvironmentSea, {.byteValue = BATTLE_ENVIRONMENT_WATER}},
	{gText_WatanabeBattleEnvironmentPond, {.byteValue = BATTLE_ENVIRONMENT_POND}},
	{gText_WatanabeBattleEnvironmentRocky, {.byteValue = BATTLE_ENVIRONMENT_MOUNTAIN}},
	{gText_WatanabeBattleEnvironmentCave, {.byteValue = BATTLE_ENVIRONMENT_CAVE}},
	{gText_WatanabeBattleEnvironmentOther, {.byteValue = BATTLE_ENVIRONMENT_BUILDING}}
};

void WatanabeDebug_ReturnFromPlayerPartyEditor(void)
{
    WatanabeDebug_RecalculateAndHealParty(0);
    WatanabeDebug_InitBattleSetupScreen(0);
    CreateTask(Task_WatanabeDebugInitPartySelection, 0);
}

void WatanabeDebug_ReturnFromEnemyPartyEditor(void)
{
    WatanabeDebug_RecalculateAndHealParty(1);
    WatanabeDebug_InitBattleSetupScreen(1);
    CreateTask(Task_WatanabeDebugInitPartySelection, 0);
}

void WatanabeDebug_InitBattleSetupScreen(UNUSED u8 isEnemyParty)
{
    u16 savedIme;
    WatanabeDebug_InitScreen();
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

    SetVBlankCallback(VBlankCB_WatanabeDebug);
    SetMainCallback2(CB2_WatanabeDebugWaitForFade);
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
    REG_WIN0H = WIN_RANGE(1, 239);
    REG_WIN0V = WIN_RANGE(129, 159);
}

void Task_WatanabeDebugInitPartySelection(u8 taskId)
{
     u8 instructions[] = DTR("ポケモンを　えらんでね", "Choose POKéMON");
     u8 nextText[] = DTR("{COLOR RED}START:つぎへ", "{COLOR RED}START: NEXT");

    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(instructions, 1, 17);
    Menu_PrintText(nextText, 20, 17);

    WatanabeDebug_DrawPlayerParty();
    WatanabeDebug_DrawEnemyParty();

    if (gWatanabeBattleDebugState[WATANABE_BATTLE_START_ON_ENEMY_PARTY])
        gTasks[taskId].func = Task_WatanabeDebugShowEnemyPartyCursor;
    else
        gTasks[taskId].func = Task_WatanabeDebugShowPlayerPartyCursor;
}

void Task_WatanabeDebugShowPlayerPartyCursor(u8 taskId)
{
    WatanabeDebug_DrawCursor(gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION] * 2 + 3, 1, 1, 14, 1);
    REG_WIN1H = WIN_RANGE(1, 119);
    REG_WIN1V = WIN_RANGE(1, 127);
    gTasks[taskId].func = Task_WatanabeDebugHandlePlayerPartyInput;
}

void Task_WatanabeDebugHandlePlayerPartyInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Debug_OpenPokeStorageForMon(gPlayerParty + gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION], WatanabeDebug_ReturnFromPlayerPartyEditor);
        DestroyTask(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_WatanabeDebugInitGenderMenu;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        if (WatanabeDebug_HasEnoughBattleMons())
        {
            PlaySE(SE_SELECT);
            CalculatePlayerPartyCount();
            CalculateEnemyPartyCount();
            gTasks[taskId].func = Task_WatanabeDebugInitBattleEnvironmentMenu;
        }
    }
    else if (JOY_NEW(R_BUTTON | DPAD_RIGHT))
    {
        WatanabeDebug_DrawCursor(0, 1, 1, 14, 0);
        gTasks[taskId].func = Task_WatanabeDebugShowEnemyPartyCursor;
    }
    else if (JOY_REPEAT(DPAD_UP) && gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION] != 0)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION]--;
        gTasks[taskId].func = Task_WatanabeDebugShowPlayerPartyCursor;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION] < PARTY_SIZE - 1 && GetMonData(gPlayerParty + gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_PARTY_SELECTION]++;
        gTasks[taskId].func = Task_WatanabeDebugShowPlayerPartyCursor;
    }
}

void Task_WatanabeDebugShowEnemyPartyCursor(u8 taskId)
{
    WatanabeDebug_DrawCursor(gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION] * 2 + 3, 16, 1, 14, 1);
    REG_WIN1H = WIN_RANGE(121, 239);
    REG_WIN1V = WIN_RANGE(1, 127);
    gTasks[taskId].func = Task_WatanabeDebugHandleEnemyPartyInput;
}

void Task_WatanabeDebugHandleEnemyPartyInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        Debug_OpenPokeStorageForMon(gEnemyParty + gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION], WatanabeDebug_ReturnFromEnemyPartyEditor);
        DestroyTask(taskId);
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_WatanabeDebugInitGenderMenu;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        if (WatanabeDebug_HasEnoughBattleMons())
        {
            PlaySE(SE_SELECT);
            CalculatePlayerPartyCount();
            CalculateEnemyPartyCount();
            gTasks[taskId].func = Task_WatanabeDebugInitBattleEnvironmentMenu;
        }
    }
    else if (JOY_NEW(L_BUTTON | DPAD_LEFT))
    {
        WatanabeDebug_DrawCursor(0, 16, 1, 14, 0);
        gTasks[taskId].func = Task_WatanabeDebugShowPlayerPartyCursor;
    }
    else if (JOY_REPEAT(DPAD_UP) && gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION] != 0)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION]--;
        gTasks[taskId].func = Task_WatanabeDebugShowEnemyPartyCursor;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION] < PARTY_SIZE - 1 && GetMonData(gEnemyParty + gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_ENEMY_PARTY_SELECTION]++;
        gTasks[taskId].func = Task_WatanabeDebugShowEnemyPartyCursor;
    }
}

void WatanabeDebug_DrawPlayerParty(void)
{
    u8 i;
    u8 partyTitle[] = DTR("{COLOR RED}じぶんの　ポケモン", "{COLOR RED}Enemy's POKéMON");
    u8 speciesName[POKEMON_NAME_LENGTH + 1];

    Menu_DrawStdWindowFrame(0, 0, 14, 15);
    Menu_PrintText(partyTitle, 2, 1);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        WatanabeDebug_FormatSpeciesName(speciesName, GetMonData(gPlayerParty + i, MON_DATA_SPECIES));
        Menu_PrintText(speciesName, 2, 2 * i + 3);
    }
}

void WatanabeDebug_DrawEnemyParty(void)
{
    u8 i;
    u8 partyTitle[] = DTR("{COLOR RED}あいての　ポケモン", "{COLOR RED}Your POKéMON");
    u8 speciesName[POKEMON_NAME_LENGTH + 1];

    Menu_DrawStdWindowFrame(15, 0, 29, 15);
    Menu_PrintText(partyTitle, 17, 1);
    for (i = 0; i < PARTY_SIZE; i++)
    {
        WatanabeDebug_FormatSpeciesName(speciesName, GetMonData(gEnemyParty + i, MON_DATA_SPECIES));
        Menu_PrintText(speciesName, 17, 2 * i + 3);
    }
}

bool8 WatanabeDebug_HasEnoughBattleMons(void)
{
    u8 partyIndex = gWatanabeBattleDebugState[WATANABE_BATTLE_REQUIRED_MONS_PER_SIDE] - 1;
    if (GetMonData(gPlayerParty + partyIndex, MON_DATA_SPECIES) != SPECIES_NONE && GetMonData(gEnemyParty + partyIndex, MON_DATA_SPECIES) != SPECIES_NONE)
        return TRUE;
    return FALSE;
}

void Task_WatanabeDebugInitBattleModeMenu(u8 taskId)
{
    u8 i;
    u8 instructions[] = DTR("たいせんモードを　えらんでね", "Choose a battle mode");
    u8 nextText[] = DTR("{COLOR RED}START:つぎへ", "{COLOR RED}START: NEXT");
    u8 battleModeLabel[] = DTR("{COLOR RED}バトルモード　せんたく", "{COLOR RED}Battle mode:");
    u8 trainerAiLabel[] = DTR("{COLOR RED}トレーナーAI　せんたく", "{COLOR RED}TRAINER AI mode:");

    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(instructions, 1, 17);
    Menu_PrintText(nextText, 20, 17);

    Menu_DrawStdWindowFrame(0, 0, 14, 15);
    Menu_PrintText(battleModeLabel, 2, 1);

    for (i = 0; i < ARRAY_COUNT(gWatanabeBattleModeItems); i++)
        Menu_PrintText(gWatanabeBattleModeItems[i].text, 2, 2 * i + 3);

    Menu_DrawStdWindowFrame(15, 0, 29, 15);
    Menu_PrintText(trainerAiLabel, 17, 1);

    WatanabeDebug_DrawTrainerAIOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET]);

    gTasks[taskId].func = Task_WatanabeDebugShowBattleModeCursor;
}

void Task_WatanabeDebugShowBattleModeCursor(u8 taskId)
{
    WatanabeDebug_DrawCursor(2 * gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION] + 3, 1, 1, 14, 1);
    REG_WIN1H = WIN_RANGE(1, 119);
    REG_WIN1V = WIN_RANGE(1, 127);
    gTasks[taskId].func = Task_WatanabeDebugHandleBattleModeInput;
}

void Task_WatanabeDebugHandleBattleModeInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_WatanabeDebugWaitForFade);
        LoadPlayerParty();
        gSaveBlock2.playerGender = gWatanabeBattleDebugState[WATANABE_BATTLE_SAVED_PLAYER_GENDER];
        gBattleTypeFlags = 0;
        gDebugBattleFlags = 0;
        gTasks[taskId].func = Task_WatanabeDebugExitToField;
    }
    else if (JOY_NEW(START_BUTTON) || JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gBattleTypeFlags = gWatanabeBattleModeItems[gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION]].data.battleModeValues[0];
        gDebugBattleFlags = BATTLE_DEBUG_USE_EDITOR_SETUP;
        gWatanabeBattleDebugState[WATANABE_BATTLE_REQUIRED_MONS_PER_SIDE] = gWatanabeBattleModeItems[gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION]].data.battleModeValues[1];
        if (gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION] == 1 || gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION] == 2)
        {
            WatanabeDebug_DrawCursor(0, 1, 1, 14, 0);
            gTasks[taskId].func = Task_WatanabeDebugShowTrainerAICursor;
        }
        else
        {
            gTasks[taskId].func = Task_WatanabeDebugInitGenderMenu;
        }
    }
    else if (JOY_REPEAT(DPAD_UP) && gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION] > 0)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION]--;
        gTasks[taskId].func = Task_WatanabeDebugShowBattleModeCursor;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION] < 2)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_MODE_SELECTION]++;
        gTasks[taskId].func = Task_WatanabeDebugShowBattleModeCursor;
    }
}

void Task_WatanabeDebugShowTrainerAICursor(u8 taskId)
{
    WatanabeDebug_DrawCursor(gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR] * 2 + 3, 16, 1, 14, 1);
    REG_WIN1H = WIN_RANGE(121, 239);
    REG_WIN1V = WIN_RANGE(1, 127);
    gTasks[taskId].func = Task_WatanabeDebugHandleTrainerAIInput;
}

void Task_WatanabeDebugHandleTrainerAIInput(u8 taskId)
{
    u8 optionIndex = gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET] + gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR];
    
    if (JOY_NEW(A_BUTTON))
    {
        u32 mask = gWatanabeTrainerAIModeItems[optionIndex].data.trainerAiMask;
        if (gWatanabeDebugTrainerAISelectionFlags & mask)
            gWatanabeDebugTrainerAISelectionFlags &= (mask ^ 0xFFFF);
        else
            gWatanabeDebugTrainerAISelectionFlags |= mask;
        WatanabeDebug_DrawTrainerAIOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET]);
        gTasks[taskId].func = Task_WatanabeDebugShowTrainerAICursor;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        WatanabeDebug_DrawCursor(0, 16, 1, 14, 0);
        gTasks[taskId].func = Task_WatanabeDebugShowBattleModeCursor;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        PlaySE(SE_SELECT);
        gTrainerBattleOpponent_A = TRAINER_SECRET_BASE;
        eSecretBaseRecord->gender = MALE;
        eSecretBaseRecord->trainerName[0] = CHAR_QUESTION_MARK;
        eSecretBaseRecord->trainerName[1] = EOS;
        eSecretBaseRecord->trainerId[0] = 0;
        eSecretBaseRecord->trainerId[1] = 0;
        eSecretBaseRecord->trainerId[2] = 0;
        eSecretBaseRecord->trainerId[3] = 0;
        gTasks[taskId].func = Task_WatanabeDebugInitGenderMenu;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR] > 0)
            gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR]--;
        else if (gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET] > 0)
        {
            gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET]--;
            WatanabeDebug_DrawTrainerAIOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET]);
        }
        gTasks[taskId].func = Task_WatanabeDebugShowTrainerAICursor;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR] < (s32)ARRAY_COUNT(gWatanabeTrainerAIModeItems) - 1)
    {
        if (gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR] < 5)
            gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR]++;
        else if (gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET] < 4)
        {
            gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET]++;
            WatanabeDebug_DrawTrainerAIOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET]);
        }
        gTasks[taskId].func = Task_WatanabeDebugShowTrainerAICursor;
    }
}

void WatanabeDebug_DrawTrainerAIOptions(u8 menuOffset)
{
    u8 i;
    u8 j;
    u8 optionText[15];

    for (i = 0; i < 6; i++)
    {
        if (i + menuOffset < (s32)ARRAY_COUNT(gWatanabeTrainerAIModeItems))
        {
            for (j = 0; gWatanabeTrainerAIModeItems[i + menuOffset].text[j] != EOS && j < 12; j++)
            {
                optionText[j + 3] = gWatanabeTrainerAIModeItems[i + menuOffset].text[j];
            }
            for (; j < 12; j++)
            {
                optionText[j + 3] = CHAR_SPACE;
            }
            optionText[14] = EOS;
            optionText[0] = EXT_CTRL_CODE_BEGIN;
            optionText[1] = EXT_CTRL_CODE_COLOR;
            if (gWatanabeDebugTrainerAISelectionFlags & (1 << (i + menuOffset)))
                optionText[2] = 0x03;
            else
                optionText[2] = 0x01;
            Menu_PrintText(optionText, 17, 2 * i + 3);
        }
    }
}

void Task_WatanabeDebugInitBattleEnvironmentMenu(u8 taskId)
{
    u8 instructions[] = DTR("たいせんモードを　えらんでね", "Choose a battle mode");
    u8 beginText[] = DTR("{COLOR RED}START:かいし", "{COLOR RED}START: BEGIN");
    u8 battleEnvironmentLabel[] = DTR("{COLOR RED}バトルちけい　せんたく", "{COLOR RED}Battle terrain:");

    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(instructions, 1, 17);
    Menu_PrintText(beginText, 20, 17);

    Menu_DrawStdWindowFrame(0, 0, 14, 15);
    Menu_PrintText(battleEnvironmentLabel, 2, 1);
    WatanabeDebug_DrawBattleEnvironmentOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET]);

    Menu_DrawStdWindowFrame(15, 0, 29,15);
    gTasks[taskId].func = Task_WatanabeDebugShowBattleEnvironmentCursor;
}

void Task_WatanabeDebugShowBattleEnvironmentCursor(u8 taskId)
{
    WatanabeDebug_DrawCursor(2 * gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR] + 3, 1, 1, 14, 1);
    REG_WIN1H = WIN_RANGE(1, 119);
    REG_WIN1V = WIN_RANGE(1, 127);
    gTasks[taskId].func = Task_WatanabeDebugHandleBattleEnvironmentInput;
}

void Task_WatanabeDebugHandleBattleEnvironmentInput(u8 taskId)
{
    u8 optionIndex = gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET] + gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR];
    if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_WatanabeDebugInitPartySelection;
    }
    else if (JOY_NEW(START_BUTTON) || JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gBattleEnvironment = gWatanabeBattleEnvironmentItems[optionIndex].data.byteValue;
        gTasks[taskId].func = Task_WatanabeDebugStartBattle;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR] > 0)
            gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR]--;
        else if (gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET] > 0)
        {
            gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET]--;
            WatanabeDebug_DrawBattleEnvironmentOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET]);
        }
        gTasks[taskId].func = Task_WatanabeDebugShowBattleEnvironmentCursor;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR] < (s32)ARRAY_COUNT(gWatanabeBattleEnvironmentItems) - 1)
    {
        if (gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR] < 5)
            gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR]++;
        else if (gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET] < 3)
        {
            gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET]++;
            WatanabeDebug_DrawBattleEnvironmentOptions(gWatanabeBattleDebugState[WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET]);
        }
        gTasks[taskId].func = Task_WatanabeDebugShowBattleEnvironmentCursor;
    }
}

void WatanabeDebug_DrawBattleEnvironmentOptions(u8 menuOffset)
{
    u8 i;
    Menu_BlankWindowRect(1, 3, 13, 14);

    for (i = 0; i < 6; i++)
    {
        if (i < (s32)ARRAY_COUNT(gWatanabeBattleEnvironmentItems))
            Menu_PrintText(gWatanabeBattleEnvironmentItems[i + menuOffset].text, 2, 2 * i + 3);
    }
}

void Task_WatanabeDebugInitGenderMenu(u8 taskId)
{
    u8 instructions[] = DTR("じぶんの　せいべつを　えらんでね", "Choose a gender");
    u8 nextText[] = DTR("{COLOR RED}START:つぎへ", "{COLOR RED}START: NEXT");
    u8 genderLabel[] = DTR("{COLOR RED}せいべつ　せんたく", "{COLOR RED}Gender:");
    u8 maleText[] = DTR("おとこ", "BOY");
    u8 femaleText[] = DTR("おんな", "GIRL");

    Menu_DrawStdWindowFrame(0, 16, 29, 19);
    Menu_PrintText(instructions, 1, 17);
    Menu_PrintText(nextText, 20, 17);

    Menu_DrawStdWindowFrame(0, 0, 14, 15);
    Menu_PrintText(genderLabel, 2, 1);

    Menu_BlankWindowRect(1, 3, 13, 14);
    Menu_PrintText(genderLabel, 2, 1);
    Menu_PrintText(maleText, 2, 3);
    Menu_PrintText(femaleText, 2, 5);

    Menu_DrawStdWindowFrame(15, 0, 29, 15);
    gTasks[taskId].func = Task_WatanabeDebugShowGenderCursor;
}

void Task_WatanabeDebugShowGenderCursor(u8 taskId)
{
    WatanabeDebug_DrawCursor(gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION] * 2 + 3, 1, 1, 14, 1);
    REG_WIN1H = WIN_RANGE(1, 119);
    REG_WIN1V = WIN_RANGE(1, 127);
    gTasks[taskId].func = Task_WatanabeDebugHandleGenderInput;
}

void Task_WatanabeDebugHandleGenderInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        gTasks[taskId].func = Task_WatanabeDebugInitBattleModeMenu;
    }
    else if (JOY_NEW(START_BUTTON) || JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSaveBlock2.playerGender = gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION];
        gTasks[taskId].func = Task_WatanabeDebugInitPartySelection;
    }
    else if (JOY_REPEAT(DPAD_UP) && gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION] > MALE)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION]--;
        gTasks[taskId].func = Task_WatanabeDebugShowGenderCursor;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION] < FEMALE)
    {
        gWatanabeBattleDebugState[WATANABE_BATTLE_PLAYER_GENDER_SELECTION]++;
        gTasks[taskId].func = Task_WatanabeDebugShowGenderCursor;
    }
}

void Task_WatanabeDebugStartBattle(u8 taskId)
{
    gTasks[taskId].func = Task_WatanabeDebugStartBattleStage2;
}

void Task_WatanabeDebugStartBattleStage2(u8 taskId)
{
    gTasks[taskId].func = Task_WatanabeDebugStartBattleStage3;
}

void Task_WatanabeDebugStartBattleStage3(u8 taskId)
{
    gTasks[taskId].func = Task_WatanabeDebugStartBattleStage4;
}

void Task_WatanabeDebugStartBattleStage4(u8 taskId)
{
    gTasks[taskId].func = Task_WatanabeDebugStartBattleStage5;
}

void Task_WatanabeDebugStartBattleStage5(u8 taskId)
{
    gTasks[taskId].func = Task_WatanabeDebugLaunchBattle;
}

void Task_WatanabeDebugLaunchBattle(u8 taskId)
{
    PlayBattleBGM();
    gMain.savedCallback = WatanabeDebug_RestartBattleSetup;
    SetMainCallback2(CB2_InitDebugBattleTransition);
}
#undef WATANABE_BATTLE_START_ON_ENEMY_PARTY
#undef WATANABE_BATTLE_PLAYER_PARTY_SELECTION
#undef WATANABE_BATTLE_ENEMY_PARTY_SELECTION
#undef WATANABE_BATTLE_MODE_SELECTION
#undef WATANABE_BATTLE_TRAINER_AI_MENU_OFFSET
#undef WATANABE_BATTLE_TRAINER_AI_MENU_CURSOR
#undef WATANABE_BATTLE_ENVIRONMENT_MENU_OFFSET
#undef WATANABE_BATTLE_ENVIRONMENT_MENU_CURSOR
#undef WATANABE_BATTLE_PLAYER_GENDER_SELECTION
#undef WATANABE_BATTLE_REQUIRED_MONS_PER_SIDE
#undef WATANABE_BATTLE_SAVED_PLAYER_GENDER

void WatanabeDebug_InitPokemonCreatorState(void)
{
    u16 i;

    gWatanabePokemonCreatorState = &eWatanabePokemonCreatorState;

    for (i = 0; i < (s32)ARRAY_COUNT(gWatanabePokemonCreatorState->values); i++)
    {
        gWatanabePokemonCreatorState->values[i] = 0;
    }

    gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATIONAL_DEX_NUM] = NATIONAL_DEX_TREECKO;
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_OT_ID] = gSaveBlock2.playerTrainerId[0] | (gSaveBlock2.playerTrainerId[1] << 8) | (gSaveBlock2.playerTrainerId[2] << 16) | (gSaveBlock2.playerTrainerId[3] << 24);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_PERSONALITY] = (Random() << 16) | Random();
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_LEVEL] = 1;
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_EXP] = 1;
    WatanabeDebug_RecreatePokemon();
}

bool8 WatanabeDebug_AddCreatedPokemonToPartyOrPc(struct Pokemon *pokemon)
{
    u8 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(gPlayerParty + i, MON_DATA_SPECIES, NULL) == SPECIES_NONE)
        {
            gPlayerParty[i] = *pokemon;
            gPlayerPartyCount = i + 1;
            return FALSE;
        }
    }
    CopyMonToPC(&gWatanabePokemonCreatorState->pokemon);
    return TRUE;
}

const u8 gText_WatanabePokemonEditorSpecies[] = _("Kind");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpecies = {NATIONAL_DEX_BULBASAUR, NATIONAL_DEX_COUNT, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorLevel[] = _("Level");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldLevel = {MIN_LEVEL, MAX_LEVEL, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorExperience[] = _("EXP Points");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldExperience = {1, 0x001E8480, 0x00, 0x07};

const u8 gText_WatanabePokemonEditorOtId[] = _("ID");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldOtId = {0, 0xFFFFFFFF, 0x00, 0x0A};

const u8 gText_WatanabePokemonEditorPersonality[] = _("Rnd Numbers");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldPersonality = {0, 0xFFFFFFFF, 0x00, 0x0A};

const u8 gText_WatanabePokemonEditorGender[] = _("Sex");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldGender = {0, 0x00000002, 0x00, 0xFF};

const u8 gText_WatanabePokemonEditorNature[] = _("Character");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldNature = {NATURE_HARDY, NUM_NATURES - 1, 0x00, 0xFF};

const u8 gText_WatanabePokemonEditorMove1[] = _("Move1");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldMove1 = {MOVE_NONE, MOVES_COUNT - 1, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorMove2[] = _("Move2");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldMove2 = {MOVE_NONE, MOVES_COUNT - 1, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorMove3[] = _("Move3");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldMove3 = {MOVE_NONE, MOVES_COUNT - 1, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorMove4[] = _("Move4");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldMove4 = {MOVE_NONE, MOVES_COUNT - 1, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorHeldItem[] = _("Hold");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldHeldItem = {0, 0x000000FF, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorAbilitySlot[] = _("SP. Ability");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldAbilitySlot = {0, 0x00000001, 0x00, 0xFF};

const u8 gText_WatanabePokemonEditorHpIv[] = _("HPrnd");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldHpIv = {0, MAX_PER_STAT_IVS, 0x00, 0x02};

const u8 gText_WatanabePokemonEditorHpEv[] = _("HPexp");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldHpEv = {0, MAX_PER_STAT_EVS, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorAttackIv[] = _("ATKrnd");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldAttackIv = {0, MAX_PER_STAT_IVS, 0x00, 0x02};

const u8 gText_WatanabePokemonEditorAttackEv[] = _("ATKexp");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldAttackEv = {0, MAX_PER_STAT_EVS, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorDefenseIv[] = _("DEFrnd");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldDefenseIv = {0, MAX_PER_STAT_IVS, 0x00, 0x02};

const u8 gText_WatanabePokemonEditorDefenseEv[] = _("DEFexp");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldDefenseEv = {0, MAX_PER_STAT_EVS, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorSpeedIv[] = _("SPDrnd");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpeedIv = {0, MAX_PER_STAT_IVS, 0x00, 0x02};

const u8 gText_WatanabePokemonEditorSpeedEv[] = _("SPDexp");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpeedEv = {0, MAX_PER_STAT_EVS, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorSpAttackIv[] = _("SP. ATK$rnd");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpAttackIv = {0, MAX_PER_STAT_IVS, 0x00, 0x02};

const u8 gText_WatanabePokemonEditorSpAttackEv[] = _("SP. ATK$exp");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpAttackEv = {0, MAX_PER_STAT_EVS, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorSpDefenseIv[] = _("SP. DEF$rnd");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpDefenseIv = {0, MAX_PER_STAT_IVS, 0x00, 0x02};

const u8 gText_WatanabePokemonEditorSpDefenseEv[] = _("SP. DEF$exp");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSpDefenseEv = {0, MAX_PER_STAT_EVS, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorCool[] = _("Cool");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldCool = {0, MAX_CONDITION, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorBeauty[] = _("Beauty");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldBeauty = {0, MAX_CONDITION, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorCute[] = _("Cute");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldCute = {0, MAX_CONDITION, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorSmart[] = _("Smart");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSmart = {0, MAX_CONDITION, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorTough[] = _("Tough");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldTough = {0, MAX_CONDITION, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorSheen[] = _("Sheen");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldSheen = {0, MAX_SHEEN, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorFriendship[] = _("Tameness");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldFriendship = {0, MAX_FRIENDSHIP, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorPokerus[] = _("{PK}RUS");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldPokerus = {0, 0x000000FF, 0x00, 0x03};

const u8 gText_WatanabePokemonEditorIsEgg[] = _("EGG$");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldIsEgg = {FALSE, TRUE, 0x00, 0xFF};

const u8 gText_WatanabePokemonEditorStatus[] = _("Status");
const struct WatanabeDebugPokemonEditorField gWatanabePokemonEditorFieldStatus = {0, 0x00000006, 0x00, 0xFF};

const u8 gText_WatanabePokemonEditorHp[] = _("{COLOR RED}HP　　");
const u8 gText_WatanabePokemonEditorAttack[] = _("{COLOR RED}ATK　");
const u8 gText_WatanabePokemonEditorDefense[] = _("{COLOR RED}DEF　");
const u8 gText_WatanabePokemonEditorSpeed[] = _("{COLOR RED}SPEED");
const u8 gText_WatanabePokemonEditorSpAttack[] = _("{COLOR RED}SP。ATK");
const u8 gText_WatanabePokemonEditorSpDefense[] = _("{COLOR RED}SP。DEF");
const u8 gText_WatanabePokemonEditorNone[] = DTR("なし", "without");
const u8 gText_WatanabePokemonEditorMale[] = _("♂");
const u8 gText_WatanabePokemonEditorFemale[] = _("♀");
const u8 gText_WatanabePokemonEditorDash[] = _("ー");
const u8 gText_WatanabePokemonEditorOn[] = _("ON");
const u8 gText_WatanabePokemonEditorOff[] = _("OFF");

const struct WatanabeDebugMenuItem gWatanabePokemonEditorFieldItems[] = {
    [WATANABE_FIELD_NATIONAL_DEX_NUM] = {gText_WatanabePokemonEditorSpecies, {.editorField = &gWatanabePokemonEditorFieldSpecies}},
    [WATANABE_FIELD_LEVEL] = {gText_WatanabePokemonEditorLevel, {.editorField = &gWatanabePokemonEditorFieldLevel}},
    [WATANABE_FIELD_EXP] = {gText_WatanabePokemonEditorExperience, {.editorField = &gWatanabePokemonEditorFieldExperience}},
    [WATANABE_FIELD_OT_ID] = {gText_WatanabePokemonEditorOtId, {.editorField = &gWatanabePokemonEditorFieldOtId}},
    [WATANABE_FIELD_PERSONALITY] = {gText_WatanabePokemonEditorPersonality, {.editorField = &gWatanabePokemonEditorFieldPersonality}},
    [WATANABE_FIELD_GENDER] = {gText_WatanabePokemonEditorGender, {.editorField = &gWatanabePokemonEditorFieldGender}},
    [WATANABE_FIELD_NATURE] = {gText_WatanabePokemonEditorNature, {.editorField = &gWatanabePokemonEditorFieldNature}},
    [WATANABE_FIELD_MOVE1] = {gText_WatanabePokemonEditorMove1, {.editorField = &gWatanabePokemonEditorFieldMove1}},
    [WATANABE_FIELD_MOVE2] = {gText_WatanabePokemonEditorMove2, {.editorField = &gWatanabePokemonEditorFieldMove2}},
    [WATANABE_FIELD_MOVE3] = {gText_WatanabePokemonEditorMove3, {.editorField = &gWatanabePokemonEditorFieldMove3}},
    [WATANABE_FIELD_MOVE4] = {gText_WatanabePokemonEditorMove4, {.editorField = &gWatanabePokemonEditorFieldMove4}},
    [WATANABE_FIELD_HELD_ITEM] = {gText_WatanabePokemonEditorHeldItem, {.editorField = &gWatanabePokemonEditorFieldHeldItem}},
    [WATANABE_FIELD_ABILITY_NUM] = {gText_WatanabePokemonEditorAbilitySlot, {.editorField = &gWatanabePokemonEditorFieldAbilitySlot}},
    [WATANABE_FIELD_HP_IV] = {gText_WatanabePokemonEditorHpIv, {.editorField = &gWatanabePokemonEditorFieldHpIv}},
    [WATANABE_FIELD_HP_EV] = {gText_WatanabePokemonEditorHpEv, {.editorField = &gWatanabePokemonEditorFieldHpEv}},
    [WATANABE_FIELD_ATK_IV] = {gText_WatanabePokemonEditorAttackIv, {.editorField = &gWatanabePokemonEditorFieldAttackIv}},
    [WATANABE_FIELD_ATK_EV] = {gText_WatanabePokemonEditorAttackEv, {.editorField = &gWatanabePokemonEditorFieldAttackEv}},
    [WATANABE_FIELD_DEF_IV] = {gText_WatanabePokemonEditorDefenseIv, {.editorField = &gWatanabePokemonEditorFieldDefenseIv}},
    [WATANABE_FIELD_DEF_EV] = {gText_WatanabePokemonEditorDefenseEv, {.editorField = &gWatanabePokemonEditorFieldDefenseEv}},
    [WATANABE_FIELD_SPEED_IV] = {gText_WatanabePokemonEditorSpeedIv, {.editorField = &gWatanabePokemonEditorFieldSpeedIv}},
    [WATANABE_FIELD_SPEED_EV] = {gText_WatanabePokemonEditorSpeedEv, {.editorField = &gWatanabePokemonEditorFieldSpeedEv}},
    [WATANABE_FIELD_SPATK_IV] = {gText_WatanabePokemonEditorSpAttackIv, {.editorField = &gWatanabePokemonEditorFieldSpAttackIv}},
    [WATANABE_FIELD_SPATK_EV] = {gText_WatanabePokemonEditorSpAttackEv, {.editorField = &gWatanabePokemonEditorFieldSpAttackEv}},
    [WATANABE_FIELD_SPDEF_IV] = {gText_WatanabePokemonEditorSpDefenseIv, {.editorField = &gWatanabePokemonEditorFieldSpDefenseIv}},
    [WATANABE_FIELD_SPDEF_EV] = {gText_WatanabePokemonEditorSpDefenseEv, {.editorField = &gWatanabePokemonEditorFieldSpDefenseEv}},
    [WATANABE_FIELD_COOL] = {gText_WatanabePokemonEditorCool, {.editorField = &gWatanabePokemonEditorFieldCool}},
    [WATANABE_FIELD_BEAUTY] = {gText_WatanabePokemonEditorBeauty, {.editorField = &gWatanabePokemonEditorFieldBeauty}},
    [WATANABE_FIELD_CUTE] = {gText_WatanabePokemonEditorCute, {.editorField = &gWatanabePokemonEditorFieldCute}},
    [WATANABE_FIELD_SMART] = {gText_WatanabePokemonEditorSmart, {.editorField = &gWatanabePokemonEditorFieldSmart}},
    [WATANABE_FIELD_TOUGH] = {gText_WatanabePokemonEditorTough, {.editorField = &gWatanabePokemonEditorFieldTough}},
    [WATANABE_FIELD_SHEEN] = {gText_WatanabePokemonEditorSheen, {.editorField = &gWatanabePokemonEditorFieldSheen}},
    [WATANABE_FIELD_FRIENDSHIP] = {gText_WatanabePokemonEditorFriendship, {.editorField = &gWatanabePokemonEditorFieldFriendship}},
    [WATANABE_FIELD_POKERUS] = {gText_WatanabePokemonEditorPokerus, {.editorField = &gWatanabePokemonEditorFieldPokerus}},
    [WATANABE_FIELD_IS_EGG] = {gText_WatanabePokemonEditorIsEgg, {.editorField = &gWatanabePokemonEditorFieldIsEgg}},
    [WATANABE_FIELD_STATUS] = {gText_WatanabePokemonEditorStatus, {.editorField = &gWatanabePokemonEditorFieldStatus}}
};

const u8 gWatanabePokemonEditorGeneralFields[] = {
    WATANABE_FIELD_NATIONAL_DEX_NUM,
    WATANABE_FIELD_LEVEL,
    WATANABE_FIELD_EXP,
    WATANABE_FIELD_OT_ID,
    WATANABE_FIELD_PERSONALITY,
    WATANABE_FIELD_GENDER,
    WATANABE_FIELD_NATURE,
    EOS
};

const u8 gWatanabePokemonEditorMiscFields[] = {
    WATANABE_FIELD_STATUS,
    WATANABE_FIELD_FRIENDSHIP,
    WATANABE_FIELD_POKERUS,
    EOS
};

const u8 gWatanabePokemonEditorMovesFields[] = {
    WATANABE_FIELD_MOVE1,
    WATANABE_FIELD_MOVE2,
    WATANABE_FIELD_MOVE3,
    WATANABE_FIELD_MOVE4,
    WATANABE_FIELD_HELD_ITEM,
    WATANABE_FIELD_ABILITY_NUM,
    EOS
};

const u8 gWatanabePokemonEditorPhysicalStatsFields[] = {
    WATANABE_FIELD_HP_IV,
    WATANABE_FIELD_HP_EV,
    WATANABE_FIELD_ATK_IV,
    WATANABE_FIELD_ATK_EV,
    WATANABE_FIELD_DEF_IV,
    WATANABE_FIELD_DEF_EV,
    WATANABE_FIELD_HP_ATK_DEF,
    EOS
};

const u8 gWatanabePokemonEditorSpecialStatsFields[] = {
    WATANABE_FIELD_SPEED_IV,
    WATANABE_FIELD_SPEED_EV,
    WATANABE_FIELD_SPATK_IV,
    WATANABE_FIELD_SPATK_EV,
    WATANABE_FIELD_SPDEF_IV,
    WATANABE_FIELD_SPDEF_EV,
    WATANABE_FIELD_SPEED_SPATK_SPDEF,
    EOS
};

const u8 gWatanabePokemonEditorContestStatsFields[] = {
    WATANABE_FIELD_COOL,
    WATANABE_FIELD_BEAUTY,
    WATANABE_FIELD_CUTE,
    WATANABE_FIELD_SMART,
    WATANABE_FIELD_TOUGH,
    WATANABE_FIELD_SHEEN,
    EOS
};

const struct WatanabeDebugMenuItem gWatanabePokemonEditorCategories[] = {
    {gWatanabePokemonEditorGeneralFields, {.byteValue = 0x5}},
    {gWatanabePokemonEditorMiscFields, {.byteValue = 0x3}},
    {gWatanabePokemonEditorMovesFields, {.byteValue = 0x6}},
    {gWatanabePokemonEditorPhysicalStatsFields, {.byteValue = 0x6}},
    {gWatanabePokemonEditorSpecialStatsFields, {.byteValue = 0x6}},
    {gWatanabePokemonEditorContestStatsFields, {.byteValue = 0x6}}
};

#if (ENGLISH && REVISION == 0)
const u8 gText_WatanabePokemonEditorStatusHealthy[] = _("ふつう");
const u8 gText_WatanabePokemonEditorStatusSleep[] = _("ねむり");
const u8 gText_WatanabePokemonEditorStatusPoison[] = _("どく");
const u8 gText_WatanabePokemonEditorStatusBurn[] = _("やけど");
const u8 gText_WatanabePokemonEditorStatusFreeze[] = _("こおり");
const u8 gText_WatanabePokemonEditorStatusParalysis[] = _("まひ");
const u8 gText_WatanabePokemonEditorStatusToxic[] = _("どくどく");
#else
const u8 gText_WatanabePokemonEditorStatusHealthy[] = _("ーーー");
const u8 gText_WatanabePokemonEditorStatusSleep[] = _("SLP");
const u8 gText_WatanabePokemonEditorStatusPoison[] = _("PSN");
const u8 gText_WatanabePokemonEditorStatusBurn[] = _("BRN");
const u8 gText_WatanabePokemonEditorStatusFreeze[] = _("FRZ");
const u8 gText_WatanabePokemonEditorStatusParalysis[] = _("PAR");
const u8 gText_WatanabePokemonEditorStatusToxic[] = _("PSN2");
#endif

const struct WatanabeDebugMenuItem gWatanabePokemonEditorStatusItems[] = {
    {gText_WatanabePokemonEditorStatusHealthy, {.byteValue = STATUS1_NONE}},
    {gText_WatanabePokemonEditorStatusSleep, {.byteValue = STATUS1_SLEEP_TURN(1)}},
    {gText_WatanabePokemonEditorStatusPoison, {.byteValue = STATUS1_POISON}},
    {gText_WatanabePokemonEditorStatusBurn, {.byteValue = STATUS1_BURN}},
    {gText_WatanabePokemonEditorStatusFreeze, {.byteValue = STATUS1_FREEZE}},
    {gText_WatanabePokemonEditorStatusParalysis, {.byteValue = STATUS1_PARALYSIS}},
    {gText_WatanabePokemonEditorStatusToxic, {.byteValue = STATUS1_TOXIC_POISON}}
};

#if (ENGLISH && REVISION == 0)
const u8 gText_WatanabePokemonAddedToParty[] = _("ポケモンを てもちに くわえました");
const u8 gText_WatanabePokemonAddedToPc[] = _("ポケモンを ボックスに くわえました");
#else
const u8 gText_WatanabePokemonAddedToParty[] = _("PKMN{RIGHT_ARROW}LIST");
const u8 gText_WatanabePokemonAddedToPc[] = _("PKMN{RIGHT_ARROW}BOX");
#endif
void InitCreatePokemon(void)
{
    u8 headerText[] = _("Create POKéMON   LR:Shift  START:Add");

    WatanabeDebug_InitScreen();
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    REG_BLDCNT = 0x0000;
    REG_BLDALPHA = 0x0000;
    REG_BLDY = 0x0000;

    {
        u16 savedIme = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
    }

    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;

    SetVBlankCallback(VBlankCB_WatanabeDebug);
    SetMainCallback2(CB2_WatanabeDebugWaitForFade);

    Menu_DrawStdWindowFrame(0, 0, 29, 3);
    Menu_PrintText(headerText, 1, 1);
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_OBJ_ON;
    CreateTask(Task_WatanabeDebugInitPokemonCreator, 0);
    WatanabeDebug_InitPokemonCreatorState();
    gWatanabePokemonCreatorState->categoryIndex = 0;
    gWatanabePokemonCreatorState->categoryFieldIndex = 0;
}

void Task_WatanabeDebugInitPokemonCreator(u8 taskId)
{
    gTasks[taskId].func = Task_WatanabeDebugDrawPokemonCreator;
}

void Task_WatanabeDebugDrawPokemonCreator(u8 taskId)
{
    WatanabeDebug_DrawPokemonCreatorFields();
    WatanabeDebug_MovePokemonCreatorCursor(0);
    gTasks[taskId].func = Task_WatanabeDebugHandlePokemonCreatorInput;
}

void Task_WatanabeDebugHandlePokemonCreatorInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        gWatanabePokemonCreatorState->previousValue = gWatanabePokemonCreatorState->values[gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex]];
        gWatanabePokemonCreatorState->digitIndex = 0;
        WatanabeDebug_RedrawPokemonCreatorFields();
        gTasks[taskId].func = Task_WatanabeDebugHandlePokemonFieldInput;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        SetMainCallback2(CB2_WatanabeDebugWaitForFade);
        gTasks[taskId].func = Task_WatanabeDebugExitToField;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        bool8 sentToPc;
        PlaySE(SE_SELECT);
        WatanabeDebug_CreatePokemon();
        sentToPc = WatanabeDebug_AddCreatedPokemonToPartyOrPc(&gWatanabePokemonCreatorState->pokemon);
        Menu_DrawStdWindowFrame(3, 8, 26, 11);
        if (sentToPc)
            Menu_PrintText(gText_WatanabePokemonAddedToPc, 4, 9);
        else
            Menu_PrintText(gText_WatanabePokemonAddedToParty, 4, 9);
        gTasks[taskId].func = Task_WatanabeDebugWaitForCreationResultDismissal;
    }
    else if (JOY_NEW(SELECT_BUTTON))
    {
        u32 nationalDexNum = gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATIONAL_DEX_NUM];
        GetSetPokedexFlag(nationalDexNum, FLAG_SET_SEEN);
        GetSetPokedexFlag(nationalDexNum, FLAG_SET_CAUGHT);
        PlaySE(SE_SELECT);
    }
    else if (JOY_NEW(DPAD_UP))
    {
        WatanabeDebug_MovePokemonCreatorCursor(2);
    }
    else if (JOY_NEW(DPAD_DOWN))
    {
        WatanabeDebug_MovePokemonCreatorCursor(1);
    }
    else if (JOY_NEW(L_BUTTON) && gWatanabePokemonCreatorState->categoryIndex > 0)
    {
        gWatanabePokemonCreatorState->categoryIndex--;
        gWatanabePokemonCreatorState->categoryFieldIndex = 0;
        gTasks[taskId].func = Task_WatanabeDebugDrawPokemonCreator;
    }
    else if (JOY_NEW(R_BUTTON) && gWatanabePokemonCreatorState->categoryIndex < (s32)ARRAY_COUNT(gWatanabePokemonEditorCategories) - 1)
    {
        gWatanabePokemonCreatorState->categoryIndex++;
        gWatanabePokemonCreatorState->categoryFieldIndex = 0;
        gTasks[taskId].func = Task_WatanabeDebugDrawPokemonCreator;
    }
}

void Task_WatanabeDebugHandlePokemonFieldInput(u8 taskId)
{
    u8 fieldId = gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex];
    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].func = Task_WatanabeDebugDrawPokemonCreator;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gWatanabePokemonCreatorState->values[fieldId] = gWatanabePokemonCreatorState->previousValue;
        gTasks[taskId].func = Task_WatanabeDebugDrawPokemonCreator;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        WatanabeDebug_AdjustPokemonCreatorValue(1);
        WatanabeDebug_RedrawPokemonCreatorFields();
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        WatanabeDebug_AdjustPokemonCreatorValue(2);
        WatanabeDebug_RedrawPokemonCreatorFields();
    }
    else if (gWatanabePokemonEditorFieldItems[fieldId].data.editorField->digitCount != 0xFF)
    {
        if (JOY_NEW(DPAD_LEFT) && gWatanabePokemonCreatorState->digitIndex < gWatanabePokemonEditorFieldItems[fieldId].data.editorField->digitCount - 1)
        {
            gWatanabePokemonCreatorState->digitIndex++;
            WatanabeDebug_RedrawPokemonCreatorFields();
        }
        else if (JOY_NEW(DPAD_RIGHT) && gWatanabePokemonCreatorState->digitIndex > 0)
        {
            gWatanabePokemonCreatorState->digitIndex--;
            WatanabeDebug_RedrawPokemonCreatorFields();
        }
    }
}

void Task_WatanabeDebugWaitForCreationResultDismissal(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        gTasks[taskId].func = Task_WatanabeDebugDrawPokemonCreator;
    }
}

u8 WatanabeDebug_FormatPokemonField(u8 * text, u8 fieldId, u8 colorMode)
{
    u16 i;
    u8 numberTextLength;
    u8 digitCount;

    if (fieldId == WATANABE_FIELD_HP_ATK_DEF)
    {
        WatanabeDebug_CopyTextPrefix(text, gText_WatanabePokemonEditorHp, 7);
        WatanabeDebug_AppendColoredNumber(text + 7, gWatanabePokemonCreatorState->values[WATANABE_FIELD_MAX_HP], 3, 1);
        text[19] = CHAR_SPACE;
        text[20] = CHAR_SPACE;
        WatanabeDebug_CopyTextPrefix(text + 21, gText_WatanabePokemonEditorAttack, 7);
        WatanabeDebug_AppendColoredNumber(text + 28, gWatanabePokemonCreatorState->values[WATANABE_FIELD_ATK], 3, 1);
        text[40] = CHAR_SPACE;
        text[41] = CHAR_SPACE;
        WatanabeDebug_CopyTextPrefix(text + 42, gText_WatanabePokemonEditorDefense, 9);
        WatanabeDebug_AppendColoredNumber(text + 49, gWatanabePokemonCreatorState->values[WATANABE_FIELD_DEF], 3, 1);
        return 0;
    }
    if (fieldId == WATANABE_FIELD_SPEED_SPATK_SPDEF)
    {
        WatanabeDebug_CopyTextPrefix(text, gText_WatanabePokemonEditorSpeed, 9);
        WatanabeDebug_AppendColoredNumber(text + 9, gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPEED], 3, 1);
        text[21] = CHAR_SPACE;
        text[22] = CHAR_SPACE;
        WatanabeDebug_CopyTextPrefix(text + 23, gText_WatanabePokemonEditorSpAttack, 9);
        WatanabeDebug_AppendColoredNumber(text + 32, gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPATK], 3, 1);
        text[44] = CHAR_SPACE;
        text[45] = CHAR_SPACE;
        WatanabeDebug_CopyTextPrefix(text + 46, gText_WatanabePokemonEditorSpDefense, 9);
        WatanabeDebug_AppendColoredNumber(text + 55, gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPDEF], 3, 1);
        return 0;
    }
    for (i = 0; i < 12; i++)
        text[i] = CHAR_SPACE;
    WatanabeDebug_CopyTextPrefix(text, gWatanabePokemonEditorFieldItems[fieldId].text, 11);
    for (i = 12; i < 256; i++)
        text[i] = EOS;
    digitCount = gWatanabePokemonEditorFieldItems[fieldId].data.editorField->digitCount;
    numberTextLength = digitCount * 4;
    switch (fieldId)
    {
        default:
            text[0] = EOS;
            break;
        case WATANABE_FIELD_NATIONAL_DEX_NUM:
            WatanabeDebug_AppendColoredNumber(text + 10, gWatanabePokemonCreatorState->values[fieldId], digitCount, colorMode);
            text[10 + numberTextLength] = CHAR_SPACE;
            text[11 + numberTextLength] = EXT_CTRL_CODE_BEGIN;
            text[12 + numberTextLength] = EXT_CTRL_CODE_COLOR;
            text[13 + numberTextLength] = colorMode;
            WatanabeDebug_CopyTextPrefix(text + 14 + numberTextLength, gSpeciesNames[NationalPokedexNumToSpecies(gWatanabePokemonCreatorState->values[fieldId])], POKEMON_NAME_LENGTH);
            break;
        case WATANABE_FIELD_GENDER:
            switch (gWatanabePokemonCreatorState->values[fieldId])
            {
                case 0:
                    WatanabeDebug_CopyTextPrefix(text + 10, gText_WatanabePokemonEditorFemale, 2);
                    break;
                case 1:
                    WatanabeDebug_CopyTextPrefix(text + 10, gText_WatanabePokemonEditorNone, 2);
                    break;
                case 2:
                    WatanabeDebug_CopyTextPrefix(text + 10, gText_WatanabePokemonEditorMale, 2);
                    break;
            }
            break;
        case WATANABE_FIELD_MOVE1 ... WATANABE_FIELD_MOVE4:
            WatanabeDebug_AppendColoredNumber(text + 10, gWatanabePokemonCreatorState->values[fieldId], digitCount, colorMode);
            text[10 + numberTextLength] = CHAR_SPACE;
            text[11 + numberTextLength] = EXT_CTRL_CODE_BEGIN;
            text[12 + numberTextLength] = EXT_CTRL_CODE_COLOR;
            text[13 + numberTextLength] = colorMode;
            WatanabeDebug_CopyTextPrefix(text + 14 + numberTextLength, gMoveNames[gWatanabePokemonCreatorState->values[fieldId]], MOVE_NAME_LENGTH);
            break;
        case WATANABE_FIELD_HELD_ITEM:
            WatanabeDebug_AppendColoredNumber(text + 10, gWatanabePokemonCreatorState->values[fieldId], digitCount, colorMode);
            text[10 + numberTextLength] = CHAR_SPACE;
            text[11 + numberTextLength] = EXT_CTRL_CODE_BEGIN;
            text[12 + numberTextLength] = EXT_CTRL_CODE_COLOR;
            text[13 + numberTextLength] = colorMode;
            if (gWatanabePokemonCreatorState->values[fieldId] != ITEM_NONE)
                WatanabeDebug_CopyTextPrefix(text + 14 + numberTextLength, GetItemName(gWatanabePokemonCreatorState->values[fieldId]), 9);
            else
                WatanabeDebug_CopyTextPrefix(text + 14 + numberTextLength, gText_WatanabePokemonEditorNone, 9);
            break;
        case WATANABE_FIELD_ABILITY_NUM:
            text += 12;
            WatanabeDebug_CopyTextPrefix(text, gAbilityNames[GetAbilityBySpecies(NationalPokedexNumToSpecies(gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATIONAL_DEX_NUM]), gWatanabePokemonCreatorState->values[fieldId])], ABILITY_NAME_LENGTH);
            break;
        case WATANABE_FIELD_STATUS:
            WatanabeDebug_CopyTextPrefix(text + 10, gWatanabePokemonEditorStatusItems[gWatanabePokemonCreatorState->values[fieldId]].text, 4);
            break;
        case WATANABE_FIELD_LEVEL ... WATANABE_FIELD_PERSONALITY:
        case WATANABE_FIELD_HP_IV ... WATANABE_FIELD_POKERUS:
            WatanabeDebug_AppendColoredNumber(text + 12, gWatanabePokemonCreatorState->values[fieldId], digitCount, colorMode);
            break;
        case WATANABE_FIELD_IS_EGG:
            if (gWatanabePokemonCreatorState->values[fieldId])
                WatanabeDebug_CopyTextPrefix(text + 10, gText_WatanabePokemonEditorOn, 4);
            else
                WatanabeDebug_CopyTextPrefix(text + 10, gText_WatanabePokemonEditorOff, 4);
            break;
        case WATANABE_FIELD_NATURE:
            WatanabeDebug_CopyTextPrefix(text + 10, gNatureNamePointers[gWatanabePokemonCreatorState->values[fieldId]], 5);
            break;
    }
    return 0;
}

u32 WatanabeDebug_GetPokemonCreatorValue(u8 fieldId)
{
    return gWatanabePokemonCreatorState->values[fieldId];
}

void WatanabeDebug_SetPokemonCreatorValue(u32 value, u8 fieldId)
{
    switch (fieldId)
    {
        default:
            gWatanabePokemonCreatorState->values[fieldId] = value;
            break;
        case WATANABE_FIELD_NATIONAL_DEX_NUM:
        case WATANABE_FIELD_OT_ID:
        case WATANABE_FIELD_PERSONALITY:
            gWatanabePokemonCreatorState->values[fieldId] = value;
            WatanabeDebug_RecreatePokemon();
            break;
        case WATANABE_FIELD_LEVEL:
            gWatanabePokemonCreatorState->values[fieldId] = value;
            gWatanabePokemonCreatorState->values[WATANABE_FIELD_EXP] = gExperienceTables[gSpeciesInfo[NationalPokedexNumToSpecies(gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATIONAL_DEX_NUM])].growthRate][value];
            WatanabeDebug_RecreatePokemon();
            break;
        case WATANABE_FIELD_EXP:
            gWatanabePokemonCreatorState->values[fieldId] = value;
            WatanabeDebug_RecalculatePokemonForExperience();
            break;
        case WATANABE_FIELD_HP_IV ... WATANABE_FIELD_SPDEF_EV:
            gWatanabePokemonCreatorState->values[fieldId] = value;
            WatanabeDebug_RecalculatePokemonStats();
            break;
    }
}

void WatanabeDebug_RecreatePokemon(void)
{
    u32 ivs = gWatanabePokemonCreatorState->values[WATANABE_FIELD_HP_IV] & MAX_IV_MASK;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_ATK_IV] & MAX_IV_MASK) << 5;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_DEF_IV] & MAX_IV_MASK) << 10;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPEED_IV] & MAX_IV_MASK) << 15;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPATK_IV] & MAX_IV_MASK) << 20;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPDEF_IV] & MAX_IV_MASK) << 25;
    CreateMon(&gWatanabePokemonCreatorState->pokemon, NationalPokedexNumToSpecies(gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATIONAL_DEX_NUM]), gWatanabePokemonCreatorState->values[WATANABE_FIELD_LEVEL], ivs, TRUE, gWatanabePokemonCreatorState->values[WATANABE_FIELD_PERSONALITY], OT_ID_PRESET, gWatanabePokemonCreatorState->values[WATANABE_FIELD_OT_ID]);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_GENDER] = (u8)(GetMonGender(&gWatanabePokemonCreatorState->pokemon) + 2);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATURE] = GetNature(&gWatanabePokemonCreatorState->pokemon);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE1] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE1);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE2] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE2);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE3] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE3);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE4] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE4);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_EXP] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_EXP);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MAX_HP] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MAX_HP);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_ATK] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_DEF] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPEED] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPATK] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPDEF] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF);
}

void WatanabeDebug_RecalculatePokemonForExperience(void)
{
    u32 zero = 0;
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_EXP, gWatanabePokemonCreatorState->values + WATANABE_FIELD_EXP);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE1, &zero);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE2, &zero);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE3, &zero);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE4, &zero);
    CalculateMonStats(&gWatanabePokemonCreatorState->pokemon);
    GiveMonInitialMoveset(&gWatanabePokemonCreatorState->pokemon);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_LEVEL] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_LEVEL);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE1] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE1);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE2] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE2);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE3] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE3);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE4] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MOVE4);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MAX_HP] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MAX_HP);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_ATK] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_DEF] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPEED] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPATK] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPDEF] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF);
}

void WatanabeDebug_RecalculatePokemonStats(void)
{
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_HP_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_HP_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_HP_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_HP_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_ATK_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_ATK_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_DEF_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_DEF_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPEED_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPEED_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPATK_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPATK_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPDEF_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPDEF_EV);
    CalculateMonStats(&gWatanabePokemonCreatorState->pokemon);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_MAX_HP] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MAX_HP);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_ATK] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_DEF] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPEED] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPATK] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK);
    gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPDEF] = GetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF);
}

void WatanabeDebug_CreatePokemon(void)
{
    u32 ivs;
    u8 eggName[] = DTR("たまご", "EGG");
#if (ENGLISH && REVISION == 0)
    u8 otName[] = _("デバッグポケ1");
#else
    u8 otName[] = _("DebugーG");
#endif
    u8 language;
    u16 metLocation;

    ivs = gWatanabePokemonCreatorState->values[WATANABE_FIELD_HP_IV] & MAX_IV_MASK;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_ATK_IV] & MAX_IV_MASK) << 5;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_DEF_IV] & MAX_IV_MASK) << 10;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPEED_IV] & MAX_IV_MASK) << 15;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPATK_IV] & MAX_IV_MASK) << 20;
    ivs |= (gWatanabePokemonCreatorState->values[WATANABE_FIELD_SPDEF_IV] & MAX_IV_MASK) << 25;

    CreateMon(&gWatanabePokemonCreatorState->pokemon, NationalPokedexNumToSpecies(gWatanabePokemonCreatorState->values[WATANABE_FIELD_NATIONAL_DEX_NUM]), gWatanabePokemonCreatorState->values[WATANABE_FIELD_LEVEL], ivs, TRUE, gWatanabePokemonCreatorState->values[WATANABE_FIELD_PERSONALITY], OT_ID_PRESET, gWatanabePokemonCreatorState->values[WATANABE_FIELD_OT_ID]);

    if (gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE1] != MOVE_NONE)
        SetMonMoveSlot(&gWatanabePokemonCreatorState->pokemon, gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE1], 0);
    if (gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE2] != MOVE_NONE)
        SetMonMoveSlot(&gWatanabePokemonCreatorState->pokemon, gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE2], 1);
    if (gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE3] != MOVE_NONE)
        SetMonMoveSlot(&gWatanabePokemonCreatorState->pokemon, gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE3], 2);
    if (gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE4] != MOVE_NONE)
        SetMonMoveSlot(&gWatanabePokemonCreatorState->pokemon, gWatanabePokemonCreatorState->values[WATANABE_FIELD_MOVE4], 3);

    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_EXP, gWatanabePokemonCreatorState->values + WATANABE_FIELD_EXP);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_HP_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_HP_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_HP_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_HP_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_ATK_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ATK_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_ATK_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_DEF_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_DEF_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_DEF_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPEED_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPEED_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPEED_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPATK_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPATK_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPATK_EV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF_IV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPDEF_IV);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SPDEF_EV, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SPDEF_EV);

    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_COOL, gWatanabePokemonCreatorState->values + WATANABE_FIELD_COOL);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_BEAUTY, gWatanabePokemonCreatorState->values + WATANABE_FIELD_BEAUTY);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_CUTE, gWatanabePokemonCreatorState->values + WATANABE_FIELD_CUTE);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SMART, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SMART);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_TOUGH, gWatanabePokemonCreatorState->values + WATANABE_FIELD_TOUGH);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_SHEEN, gWatanabePokemonCreatorState->values + WATANABE_FIELD_SHEEN);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_FRIENDSHIP, gWatanabePokemonCreatorState->values + WATANABE_FIELD_FRIENDSHIP);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_POKERUS, gWatanabePokemonCreatorState->values + WATANABE_FIELD_POKERUS);

    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_HELD_ITEM, gWatanabePokemonCreatorState->values + WATANABE_FIELD_HELD_ITEM);
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_ABILITY_NUM, gWatanabePokemonCreatorState->values + WATANABE_FIELD_ABILITY_NUM);

    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_STATUS, &gWatanabePokemonEditorStatusItems[gWatanabePokemonCreatorState->values[WATANABE_FIELD_STATUS]].data.byteValue);

    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_IS_EGG, gWatanabePokemonCreatorState->values + WATANABE_FIELD_IS_EGG);
    if (gWatanabePokemonCreatorState->values[WATANABE_FIELD_IS_EGG])
    {
        SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_NICKNAME, eggName);
        language = LANGUAGE_JAPANESE;
        SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_LANGUAGE, &language);
    }

    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_OT_NAME, otName);
    metLocation = 0xff;
    SetMonData(&gWatanabePokemonCreatorState->pokemon, MON_DATA_MET_LOCATION, &metLocation);
    CalculateMonStats(&gWatanabePokemonCreatorState->pokemon);
}

void WatanabeDebug_MovePokemonCreatorCursor(u8 direction)
{
    u8 cursor[] = _("▶");
    u8 blank[] = _(" ");

    switch (direction)
    {
        case 0:
            Menu_PrintText(cursor, 1, 2 * gWatanabePokemonCreatorState->categoryFieldIndex + 5);
            break;
        case 1:
            if (gWatanabePokemonCreatorState->categoryFieldIndex < gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].data.byteValue - 1)
            {
                Menu_PrintText(blank, 1, 2 * gWatanabePokemonCreatorState->categoryFieldIndex + 5);
                gWatanabePokemonCreatorState->categoryFieldIndex++;
                Menu_PrintText(cursor, 1, 2 * gWatanabePokemonCreatorState->categoryFieldIndex + 5);
            }
            break;
        case 2:
            if (gWatanabePokemonCreatorState->categoryFieldIndex > 0)
            {
                Menu_PrintText(blank, 1, 2 * gWatanabePokemonCreatorState->categoryFieldIndex + 5);
                gWatanabePokemonCreatorState->categoryFieldIndex--;
                Menu_PrintText(cursor, 1, 2 * gWatanabePokemonCreatorState->categoryFieldIndex + 5);
            }
            break;
    }
}

void WatanabeDebug_DrawPokemonCreatorFields(void)
{
    u16 i;

    Menu_DrawStdWindowFrame(0, 4, 29, 19);
    for (i = 0; gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[i] != EOS; i++)
    {
        gWatanabePokemonCreatorState->textBuffer[0] = EXT_CTRL_CODE_BEGIN;
        gWatanabePokemonCreatorState->textBuffer[1] = EXT_CTRL_CODE_COLOR;
        gWatanabePokemonCreatorState->textBuffer[2] = 0x01;
        WatanabeDebug_FormatPokemonField(gWatanabePokemonCreatorState->textBuffer + 3, gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[i], 1);
        Menu_PrintText(gWatanabePokemonCreatorState->textBuffer, 2, 2 * i + 5);
    }
}

void WatanabeDebug_RedrawPokemonCreatorFields(void)
{
    u16 i;

    Menu_BlankWindowRect(2, 5, 28, 18);
    for (i = 0; gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[i] != EOS; i++)
    {
        gWatanabePokemonCreatorState->textBuffer[0] = EXT_CTRL_CODE_BEGIN;
        gWatanabePokemonCreatorState->textBuffer[1] = EXT_CTRL_CODE_COLOR;
        if (i == gWatanabePokemonCreatorState->categoryFieldIndex)
        {
            gWatanabePokemonCreatorState->textBuffer[2] = 0x02;
            WatanabeDebug_FormatPokemonField(gWatanabePokemonCreatorState->textBuffer + 3, gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[i], 2);
        }
        else
        {
            gWatanabePokemonCreatorState->textBuffer[2] = 0x01;
            WatanabeDebug_FormatPokemonField(gWatanabePokemonCreatorState->textBuffer + 3, gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[i], 1);
        }
        Menu_PrintText(gWatanabePokemonCreatorState->textBuffer, 2, 2 * i + 5);
    }
}

const u32 gWatanabePowersOfTen[] = {
    1,
    10,
    100,
    1000,
    10000,
    100000,
    1000000,
    10000000,
    100000000,
    1000000000
};

void WatanabeDebug_AdjustPokemonCreatorValue(u8 direction)
{
    u32 value = WatanabeDebug_GetPokemonCreatorValue(gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex]);
    u32 minValue = gWatanabePokemonEditorFieldItems[gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex]].data.editorField->minValue;
    u32 maxValue = gWatanabePokemonEditorFieldItems[gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex]].data.editorField->maxValue;
    u32 adjustment = gWatanabePowersOfTen[gWatanabePokemonCreatorState->digitIndex];

    if (gWatanabePokemonEditorFieldItems[gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex]].data.editorField->disableValueAdjustment == 0)
    {
        switch (direction)
        {
            case 1:
                if (value < maxValue - adjustment)
                    value += adjustment;
                else if (value < maxValue)
                    value = maxValue;
                else
                    value = minValue;
                break;
            case 2:
                if (value > minValue + adjustment)
                    value -= adjustment;
                else if (value > minValue)
                    value = minValue;
                else
                    value = maxValue;
                break;
        }
    }
    WatanabeDebug_SetPokemonCreatorValue(value, gWatanabePokemonEditorCategories[gWatanabePokemonCreatorState->categoryIndex].text[gWatanabePokemonCreatorState->categoryFieldIndex]);
}

void WatanabeDebug_AppendColoredDigit(u8 * text, u8 digit, u8 colorMode, u8 digitIndex)
{
    *text++ = EXT_CTRL_CODE_BEGIN;
    *text++ = EXT_CTRL_CODE_COLOR;
    if (colorMode == 2)
    {
        if (digitIndex != gWatanabePokemonCreatorState->digitIndex)
            *text = 0x02;
        else
            *text = 0x04;
    }
    else
        *text = 0x01;
    text[1] = digit + CHAR_0;
}

void WatanabeDebug_AppendColoredNumber(u8 * text, u32 value, u8 digitCount, u8 colorMode)
{
    u8 textOffset = 0;

    switch (digitCount)
    {
        default:
        case 10:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 1000000000, colorMode, 9);
            value %= 1000000000;
            textOffset += 4;
        case  9:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 100000000, colorMode, 8);
            value %= 100000000;
            textOffset += 4;
        case  8:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 10000000, colorMode, 7);
            value %= 10000000;
            textOffset += 4;
        case  7:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 1000000, colorMode, 6);
            value %= 1000000;
            textOffset += 4;
        case  6:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 100000, colorMode, 5);
            value %= 100000;
            textOffset += 4;
        case  5:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 10000, colorMode, 4);
            value %= 10000;
            textOffset += 4;
        case  4:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 1000, colorMode, 3);
            value %= 1000;
            textOffset += 4;
        case  3:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 100, colorMode, 2);
            value %= 100;
            textOffset += 4;
        case  2:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value / 10, colorMode, 1);
            value %= 10;
            textOffset += 4;
        case  1:
            WatanabeDebug_AppendColoredDigit(text + textOffset, value, colorMode, 0);
            break;
    }
}

void WatanabeDebug_CopyTextPrefix(u8 * dest, const u8 * src, u8 maxLength)
{
    u8 i;

    for (i = 0; src[i] != EOS && i < maxLength; i++)
        dest[i] = src[i];
}

void WatanabeDebug_PrintHexValue(u16 value, u8 x, u8 y, u8 digitCount)
{
    u8 hexText[5];
    u8 i;

    for (i = 0; i < 4; i++)
        hexText[i] = 0;
    hexText[4] = EOS;

    switch (digitCount)
    {
        default:
            hexText[0] = value >> 12;
        case 3:
            hexText[1] = (value & 0x0F00) >> 8;
        case 2:
            hexText[2] = (value & 0x00F0) >> 4;
        case 1:
            hexText[3] = (value & 0x000F);
            break;
    }

    for (i = 0; i < 4; i++)
    {
        if (hexText[i] < 10)
            hexText[i] += CHAR_0;
        else
            hexText[i] += CHAR_A - 10;
    }

    Menu_PrintText(hexText + (u8)(4 - digitCount), x, y);
}

struct OamData gOam_WatanabeDebugColorPicker = {
    .y = DISPLAY_HEIGHT
};

union AnimCmd gAnim_WatanabeDebugColorPicker0[] = {
    ANIMCMD_FRAME(38, 30),
    ANIMCMD_END
};

union AnimCmd gAnim_WatanabeDebugColorPicker1[] = {
    ANIMCMD_FRAME(39, 30),
    ANIMCMD_END
};

union AnimCmd gAnim_WatanabeDebugColorPicker2[] = {
    ANIMCMD_FRAME(40, 30),
    ANIMCMD_END
};

const union AnimCmd *gAnims_WatanabeDebugColorPicker[] = {
    gAnim_WatanabeDebugColorPicker0,
    gAnim_WatanabeDebugColorPicker1,
    gAnim_WatanabeDebugColorPicker2
};

struct SpriteTemplate gSpriteTemplate_WatanabeDebugColorPicker = {
    SPRITETAG_WATANABE,
    SPRITETAG_WATANABE,
    &gOam_WatanabeDebugColorPicker,
    gAnims_WatanabeDebugColorPicker,
    NULL,
    gDummySpriteAffineAnimTable,
    SpriteCB_WatanabeDebugColorPicker
};

u16 gWatanabeGraphicsBrowserPalette[] = INCBIN_U16("graphics/debug/sprite_browser.gbapal");
u8 gWatanabeGraphicsBrowserTiles[] = INCBIN_U8("graphics/debug/sprite_browser.4bpp");

#define sColorPickerChannel data[0]
#define sColorPickerBlinkFrame data[1]
void InitSeePokemonGraphics(void)
{
    u16 backdropColor;
    u8 spriteId;
    WatanabeDebug_InitScreen();
    DmaCopy16Defvars(3, gWatanabeGraphicsBrowserTiles, BG_SCREEN_ADDR(28), sizeof(gWatanabeGraphicsBrowserTiles));
    LoadPalette(gWatanabeGraphicsBrowserPalette, BG_PLTT_ID(8), sizeof(gWatanabeGraphicsBrowserPalette));
    backdropColor = RGB_WHITE;
    LoadPalette(&backdropColor, 0, sizeof(backdropColor));
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WIN1H = 0;
    REG_WIN1V = 0;
    REG_WININ = WININ_WIN0_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
    REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
    REG_BLDALPHA = 0;
    REG_BLDY = 0x07;
    {
        u16 savedIme = REG_IME;
        REG_IME = 0;
        REG_IE |= INTR_FLAG_VBLANK;
        REG_IME = savedIme;
    }
    SetVBlankCallback(VBlankCB_WatanabeDebug);
    SetMainCallback2(CB2_WatanabeDebugWaitForFade);
    LoadMonIconPalettes();
    REG_BG0CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31);
    REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(30);
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
    CreateTask(Task_WatanabeDebugInitPokemonGraphicsBrowser, 0);
    gWatanabeGraphicsBrowserState = &eWatanabeGraphicsBrowserState;
    gWatanabeGraphicsBrowserState->graphicsId = SPECIES_TREECKO;
    gWatanabeGraphicsBrowserState->primarySpriteId = 0;
    gWatanabeGraphicsBrowserState->backSpriteId = 0;
    gWatanabeGraphicsBrowserState->isColorPickerActive = 0;
    gWatanabeGraphicsBrowserState->editableColorIndex = 0;
    gWatanabeGraphicsBrowserState->selectedRgbComponent = 0;
    gWatanabeGraphicsBrowserState->palettePulsePhase = 0;
    spriteId = CreateSprite(&gSpriteTemplate_WatanabeDebugColorPicker, 0x6C, 0x74, 0);
    gSprites[spriteId].sColorPickerChannel = 0;
    StartSpriteAnim(gSprites + spriteId, 0);
    spriteId = CreateSprite(&gSpriteTemplate_WatanabeDebugColorPicker, 0x6C, 0x74, 0);
    gSprites[spriteId].sColorPickerChannel = 1;
    StartSpriteAnim(gSprites + spriteId, 1);
    spriteId = CreateSprite(&gSpriteTemplate_WatanabeDebugColorPicker, 0x6C, 0x74, 0);
    gSprites[spriteId].sColorPickerChannel = 2;
    StartSpriteAnim(gSprites + spriteId, 2);
}

const u16 gWatanabePalettePulseValues[] = {
    0x0000,
    0x0002,
    0x0004,
    0x0006,
    0x0008,
    0x000a,
    0x000c,
    0x000e,
    0x0010,
    0x0012,
    0x0014,
    0x0016,
    0x0018,
    0x001a,
    0x001c,
    0x001e,
    0x001f,
    0x001e,
    0x001c,
    0x001a,
    0x0018,
    0x0016,
    0x0014,
    0x0012,
    0x0010,
    0x000e,
    0x000c,
    0x000a,
    0x0008,
    0x0006,
    0x0004,
    0x0002
};

const u8 gText_WatanabeGraphicsBrowserPrevious[] = _("{COLOR RED}L{ESCAPE}{LEFT_ARROW}");
const u8 gText_WatanabeGraphicsBrowserNext[] = _("{COLOR RED}{ESCAPE}{RIGHT_ARROW}R");
const u8 gText_WatanabeGraphicsBrowserDevelopmentNumber[] = DTR("かいはつナンバー", "Devel No.");
const u8 gText_WatanabeGraphicsBrowserGraphicsNumber[] = DTR("グラフィックナンバー", "Graphic No.");
const u8 gText_WatanabeGraphicsBrowserSetColor[] = DTR("{COLOR RED}A:カラーせってい", "{COLOR RED}A: SET COLOR");
const u8 gText_WatanabeGraphicsBrowserConfirmCancel[] = DTR("{COLOR RED}A:けってい　B:キャンセル", "{COLOR RED}A: CONFIRM  B: CANCEL");
const u8 gText_WatanabeGraphicsBrowserColon[] = _(":");
void Task_WatanabeDebugInitPokemonGraphicsBrowser(u8 taskId)
{
    u8 colorPickerTileIds[] = {0x00, 0x10, 0x20, 0x20, 0x20, 0x21, 0x20, 0x20, 0x20, 0x21, 0x20, 0x20, 0x20, 0x21, 0x20, 0x20, 0x20, 0x21};
    u8 i;

    Menu_DrawStdWindowFrame(10, 0, 15, 7);
    Menu_DrawStdWindowFrame(0, 0, 9, 9);
    Menu_DrawStdWindowFrame(0, 10, 9, 19);
    Menu_DrawStdWindowFrame(16, 0, 29, 7);
    Menu_PrintText(gText_WatanabeGraphicsBrowserPrevious, 17, 1);
    Menu_PrintText(gText_WatanabeGraphicsBrowserNext, 27, 1);
    Menu_PrintText(gText_WatanabeGraphicsBrowserDevelopmentNumber, 17, 5);

    Menu_DrawStdWindowFrame(10, 8, 29, 12);
    for (i = 0; i < (s32)(PLTT_SIZE_4BPP / sizeof(u16)) - 1; i++)
        ((u16 *)(VRAM + 0xFA56))[i] = 0xA311 + i;
    for (i = 0; i < (s32)(PLTT_SIZE_4BPP / sizeof(u16)) - 1; i++)
        ((u16 *)(VRAM + 0xF256))[i] = 0x8301 + i;

    Menu_PrintText(gText_WatanabeGraphicsBrowserSetColor, 20, 10);
    Menu_DrawStdWindowFrame(10, 13, 29, 19);

    colorPickerTileIds[0] = 0x23;
    for (i = 0; i < (s32)ARRAY_COUNT(colorPickerTileIds); i++)
        ((u16 *)(VRAM + 0xF396))[i] = 0x9300 + colorPickerTileIds[i];
    colorPickerTileIds[0] = 0x24;
    for (i = 0; i < (s32)ARRAY_COUNT(colorPickerTileIds); i++)
        ((u16 *)(VRAM + 0xF3D6))[i] = 0x9300 + colorPickerTileIds[i];
    colorPickerTileIds[0] = 0x25;
    for (i = 0; i < (s32)ARRAY_COUNT(colorPickerTileIds); i++)
        ((u16 *)(VRAM + 0xF416))[i] = 0x9300 + colorPickerTileIds[i];

    Menu_PrintText(gText_WatanabeGraphicsBrowserConfirmCancel, 15, 17);

    REG_WIN0H = WIN_RANGE(81, 239);
    REG_WIN0V = WIN_RANGE(105, 159);

    gTasks[taskId].func = Task_WatanabeDebugLoadPokemonGraphics;
}

void Task_WatanabeDebugLoadPokemonGraphics(u8 taskId)
{
    DecompressPicFromTable_2(gMonFrontPicTable + gWatanabeGraphicsBrowserState->graphicsId, gMonFrontPicCoords[gWatanabeGraphicsBrowserState->graphicsId].size, gMonFrontPicCoords[gWatanabeGraphicsBrowserState->graphicsId].y_offset, gMonSpriteGfxPtrs[0], gMonSpriteGfxPtrs[1], gWatanabeGraphicsBrowserState->graphicsId);
    LoadCompressedSpritePalette(gMonPaletteTable + gWatanabeGraphicsBrowserState->graphicsId);
    SetMultiuseSpriteTemplateToPokemon(gWatanabeGraphicsBrowserState->graphicsId, B_POSITION_OPPONENT_LEFT);
    gWatanabeGraphicsBrowserState->primarySpriteId = CreateSprite(&gMultiuseSpriteTemplate, 0x28, 0x28, 0);
    gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].callback = SpriteCB_WatanabeDebugDummy;
    gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].oam.priority = 0;

    DecompressPicFromTable_2(gMonBackPicTable + gWatanabeGraphicsBrowserState->graphicsId, gMonBackPicCoords[gWatanabeGraphicsBrowserState->graphicsId].size, gMonBackPicCoords[gWatanabeGraphicsBrowserState->graphicsId].y_offset, gMonSpriteGfxPtrs[0], gMonSpriteGfxPtrs[2], gWatanabeGraphicsBrowserState->graphicsId);
    LoadCompressedSpritePalette(gMonPaletteTable + gWatanabeGraphicsBrowserState->graphicsId);
    SetMultiuseSpriteTemplateToPokemon(gWatanabeGraphicsBrowserState->graphicsId, B_POSITION_PLAYER_RIGHT);
    gWatanabeGraphicsBrowserState->backSpriteId = CreateSprite(&gMultiuseSpriteTemplate, 0x28, 0x78, 0);
    gSprites[gWatanabeGraphicsBrowserState->backSpriteId].callback = SpriteCB_WatanabeDebugDummy;
    gSprites[gWatanabeGraphicsBrowserState->backSpriteId].oam.priority = 0;

    gWatanabeGraphicsBrowserState->iconSpriteId = CreateMonIcon(gWatanabeGraphicsBrowserState->graphicsId, SpriteCB_MonIcon, 0x68, 0x2C, 0, 0);

    DrawFootprint(SpeciesToNationalPokedexNum(gWatanabeGraphicsBrowserState->graphicsId), 2, 0x3fc);

    ((u16 *)(VRAM + 0xF858))[0] = 0xF3FC;
    ((u16 *)(VRAM + 0xF858))[1] = 0xF3FD;
    ((u16 *)(VRAM + 0xF858))[32] = 0xF3FE;
    ((u16 *)(VRAM + 0xF858))[33] = 0xF3FF;

    WatanabeDebug_PrintSpeciesName(gWatanabeGraphicsBrowserState->graphicsId, 17, 3);
    WatanabeDebug_PrintDecimal3(gWatanabeGraphicsBrowserState->graphicsId, 26, 5);

    gWatanabeGraphicsBrowserState->spritePaletteNum = gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].oam.paletteNum;
    CpuCopy16(gPlttBufferUnfaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), gPlttBufferUnfaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
    CpuCopy16(gPlttBufferUnfaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), gPlttBufferFaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);

    gTasks[taskId].func = Task_WatanabeDebugRefreshPokemonPalette;

    gWatanabeGraphicsBrowserState->useShinyPalette = 0;
    StopCryAndClearCrySongs();
    PlayCry_Normal(gWatanabeGraphicsBrowserState->graphicsId, 0);
}

void Task_WatanabeDebugRefreshPokemonPalette(u8 taskId)
{
    u16 paletteColor;
    CpuCopy16(gPlttBufferUnfaded + BG_PLTT_ID(8), gWatanabeGraphicsBrowserState->savedPalette, PLTT_SIZE_4BPP);
    paletteColor = gPlttBufferUnfaded[gWatanabeGraphicsBrowserState->editableColorIndex + (BG_PLTT_ID(8) + 1)];
    gWatanabeGraphicsBrowserState->selectedColor.r = paletteColor & RGB_RED;
    gWatanabeGraphicsBrowserState->selectedColor.g = (paletteColor & RGB_GREEN) >> 5;
    gWatanabeGraphicsBrowserState->selectedColor.b = (paletteColor & RGB_BLUE) >> 10;
    gWatanabeGraphicsBrowserState->selectedColor.unused_15 = 0;
    WatanabeDebug_PrintHexValue(gWatanabeGraphicsBrowserState->editableColorIndex + 1, 11, 10, 2);
    Menu_PrintText(gText_WatanabeGraphicsBrowserColon, 13, 10);
    WatanabeDebug_PrintHexValue(paletteColor, 14, 10, 4);
    gTasks[taskId].func = Task_WatanabeDebugHandlePokemonGraphicsInput;
}

#ifdef NONMATCHING
void Task_WatanabeDebugHandlePokemonGraphicsInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        SetMainCallback2(CB2_WatanabeDebugWaitForFade);
        gTasks[taskId].func = Task_WatanabeDebugExitToField;
    }
    else if (JOY_REPEAT(R_BUTTON))
    {
        gWatanabeGraphicsBrowserState->graphicsId = WatanabeDebug_AdvanceSpeciesId(0, gWatanabeGraphicsBrowserState->graphicsId);
        gTasks[taskId].func = Task_WatanabeDebugReloadPokemonGraphics;
    }
    else if (JOY_REPEAT(L_BUTTON))
    {
        gWatanabeGraphicsBrowserState->graphicsId = WatanabeDebug_AdvanceSpeciesId(1, gWatanabeGraphicsBrowserState->graphicsId);
        gTasks[taskId].func = Task_WatanabeDebugReloadPokemonGraphics;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        gWatanabeGraphicsBrowserState->isColorPickerActive = 1;
        REG_WIN0H = 0x51EF;
        REG_WIN0V = 0x4167;
        gTasks[taskId].func = Task_WatanabeDebugHandlePokemonColorInput;
    }
    else if (JOY_REPEAT(DPAD_RIGHT) && gWatanabeGraphicsBrowserState->editableColorIndex < 14)
    {
        ((u16 *)PLTT)[0x81 + gWatanabeGraphicsBrowserState->editableColorIndex] = 0;
        do; while(0);
        gWatanabeGraphicsBrowserState->editableColorIndex++;
        gTasks[taskId].func = Task_WatanabeDebugRefreshPokemonPalette;
    }
    else if (JOY_REPEAT(DPAD_LEFT) && gWatanabeGraphicsBrowserState->editableColorIndex > 0)
    {
        ((u16 *)PLTT)[0x81 + gWatanabeGraphicsBrowserState->editableColorIndex] = 0;
        do; while(0);
        gWatanabeGraphicsBrowserState->editableColorIndex--;
        gTasks[taskId].func = Task_WatanabeDebugRefreshPokemonPalette;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        gWatanabeGraphicsBrowserState->useShinyPalette ^= 1;
        if (gWatanabeGraphicsBrowserState->useShinyPalette)
            LoadCompressedPalette(GetMonSpritePalFromSpeciesAndPersonality(gWatanabeGraphicsBrowserState->graphicsId, 0, 0), gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, 0x20);
        else
            LoadCompressedPalette(GetMonSpritePalFromSpeciesAndPersonality(gWatanabeGraphicsBrowserState->graphicsId, 0, 9), gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, 0x20);
        CpuCopy16(gPlttBufferUnfaded + gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, gPlttBufferUnfaded + 0x80, 32);
        CpuCopy16(gPlttBufferUnfaded + gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, gPlttBufferFaded + 0x80, 32);
        gTasks[taskId].func = Task_WatanabeDebugRefreshPokemonPalette;
    }
    else
    {
        if (JOY_NEW(SELECT_BUTTON))
        {
            StopCryAndClearCrySongs();
            PlayCry_Normal(gWatanabeGraphicsBrowserState->graphicsId, 0);
        }
        gWatanabeGraphicsBrowserState->palettePulsePhase += 4;
        gWatanabeGraphicsBrowserState->palettePulsePhase &= 0x1f;
        ((u16 *)PLTT)[0xa1 + gWatanabeGraphicsBrowserState->editableColorIndex] = gWatanabePalettePulseValues[gWatanabeGraphicsBrowserState->palettePulsePhase];
    }
}
#else
NAKED void Task_WatanabeDebugHandlePokemonGraphicsInput(u8 taskId)
{
    asm(".equiv PLTT, 0x05000000\n"
        "\tpush\t{r4, r5, r6, lr}\n"
        "\tadd\tsp, sp, #0xfffffffc\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr6, r0, #0x18\n"
        "\tldr\tr1, ._674       @ gMain\n"
        "\tldrh\tr2, [r1, #0x2e]\n"
        "\tmov\tr0, #0x2\n"
        "\tand\tr0, r0, r2\n"
        "\tadd\tr4, r1, #0\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._672\t@cond_branch\n"
        "\tmov\tr0, #0x5\n"
        "\tbl\tPlaySE\n"
        "\tmov\tr0, #0x1\n"
        "\tneg\tr0, r0\n"
        "\tmov\tr1, #0x0\n"
        "\tstr\tr1, [sp]\n"
        "\tmov\tr2, #0x0\n"
        "\tmov\tr3, #0x10\n"
        "\tbl\tBeginNormalPaletteFade\n"
        "\tldr\tr0, ._674 + 4   @ CB2_WatanabeDebugWaitForFade\n"
        "\tbl\tSetMainCallback2\n"
        "\tldr\tr1, ._674 + 8   @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._674 + 12  @ Task_WatanabeDebugExitToField\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._703\n"
        "._675:\n"
        "\t.align\t2, 0\n"
        "._674:\n"
        "\t.word\tgMain\n"
        "\t.word\tCB2_WatanabeDebugWaitForFade+1\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugExitToField+1\n"
        "._672:\n"
        "\tldrh\tr1, [r4, #0x30]\n"
        "\tmov\tr0, #0x80\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._676\t@cond_branch\n"
        "\tldr\tr4, ._678       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r4]\n"
        "\tldrh\tr1, [r0]\n"
        "\tmov\tr0, #0x0\n"
        "\tb\t._677\n"
        "._679:\n"
        "\t.align\t2, 0\n"
        "._678:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "._676:\n"
        "\tmov\tr0, #0x80\n"
        "\tlsl\tr0, r0, #0x2\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._680\t@cond_branch\n"
        "\tldr\tr4, ._682       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r4]\n"
        "\tldrh\tr1, [r0]\n"
        "\tmov\tr0, #0x1\n"
        "._677:\n"
        "\tbl\tWatanabeDebug_AdvanceSpeciesId\n"
        "\tldr\tr1, [r4]\n"
        "\tstrh\tr0, [r1]\n"
        "\tldr\tr1, ._682 + 4   @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._682 + 8   @ Task_WatanabeDebugReloadPokemonGraphics\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._703\n"
        "._683:\n"
        "\t.align\t2, 0\n"
        "._682:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugReloadPokemonGraphics+1\n"
        "._680:\n"
        "\tmov\tr3, #0x1\n"
        "\tand\tr3, r3, r2\n"
        "\tcmp\tr3, #0\n"
        "\tbeq\t._684\t@cond_branch\n"
        "\tldr\tr0, ._686       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr1, [r0]\n"
        "\tmov\tr0, #0x1\n"
        "\tstrb\tr0, [r1, #0x5]\n"
        "\tldr\tr1, ._686 + 4   @ 0x4000040\n"
        "\tldr\tr2, ._686 + 8   @ 0x51ef\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tadd\tr1, r1, #0x4\n"
        "\tldr\tr2, ._686 + 12  @ 0x4167\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tldr\tr1, ._686 + 16  @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._686 + 20  @ Task_WatanabeDebugHandlePokemonColorInput\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._703\n"
        "._687:\n"
        "\t.align\t2, 0\n"
        "._686:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\t0x4000040\n"
        "\t.word\t0x51ef\n"
        "\t.word\t0x4167\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugHandlePokemonColorInput+1\n"
        "._684:\n"
        "\tmov\tr0, #0x10\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._689\t@cond_branch\n"
        "\tldr\tr1, ._691       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr2, [r1]\n"
        "\tldrb\tr0, [r2, #0x7]\n"
        "\tcmp\tr0, #0xd\n"
        "\tbhi\t._689\t@cond_branch\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tldr\tr2, ._691 + 4   @ PLTT + 0x102\n"
        "\tadd\tr0, r0, r2\n"
        "\tstrh\tr3, [r0]\n"
        "\tldr\tr1, [r1]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tadd\tr0, r0, #0x1\n"
        "\tstrb\tr0, [r1, #0x7]\n"
        "\tb\t._695\n"
        "._692:\n"
        "\t.align\t2, 0\n"
        "._691:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tPLTT + 0x102\n"
        "._689:\n"
        "\tldrh\tr1, [r4, #0x30]\n"
        "\tmov\tr0, #0x20\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._694\t@cond_branch\n"
        "\tldr\tr2, ._696       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr1, [r2]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._694\t@cond_branch\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tldr\tr1, ._696 + 4   @ PLTT + 0x102\n"
        "\tadd\tr0, r0, r1\n"
        "\tmov\tr1, #0x0\n"
        "\tstrh\tr1, [r0]\n"
        "\tldr\tr1, [r2]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tsub\tr0, r0, #0x1\n"
        "\tstrb\tr0, [r1, #0x7]\n"
        "\tb\t._695\n"
        "._697:\n"
        "\t.align\t2, 0\n"
        "._696:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tPLTT + 0x102\n"
        "._694:\n"
        "\tldrh\tr1, [r4, #0x2e]\n"
        "\tmov\tr0, #0x8\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._698\t@cond_branch\n"
        "\tldr\tr4, ._701       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr2, [r4]\n"
        "\tldrb\tr0, [r2, #0x9]\n"
        "\tmov\tr1, #0x1\n"
        "\teor\tr0, r0, r1\n"
        "\tstrb\tr0, [r2, #0x9]\n"
        "\tldr\tr1, [r4]\n"
        "\tldrb\tr0, [r1, #0x9]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._699\t@cond_branch\n"
        "\tldrh\tr0, [r1]\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x0\n"
        "\tbl\tGetMonSpritePalFromSpeciesAndPersonality\n"
        "\tldr\tr1, [r4]\n"
        "\tldrb\tr1, [r1, #0x6]\n"
        "\tlsl\tr1, r1, #0x14\n"
        "\tmov\tr2, #0x80\n"
        "\tlsl\tr2, r2, #0x11\n"
        "\tadd\tr1, r1, r2\n"
        "\tlsr\tr1, r1, #0x10\n"
        "\tmov\tr2, #0x20\n"
        "\tbl\tLoadCompressedPalette\n"
        "\tb\t._700\n"
        "._702:\n"
        "\t.align\t2, 0\n"
        "._701:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "._699:\n"
        "\tldrh\tr0, [r1]\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x9\n"
        "\tbl\tGetMonSpritePalFromSpeciesAndPersonality\n"
        "\tldr\tr1, [r4]\n"
        "\tldrb\tr1, [r1, #0x6]\n"
        "\tlsl\tr1, r1, #0x14\n"
        "\tmov\tr2, #0x80\n"
        "\tlsl\tr2, r2, #0x11\n"
        "\tadd\tr1, r1, r2\n"
        "\tlsr\tr1, r1, #0x10\n"
        "\tmov\tr2, #0x20\n"
        "\tbl\tLoadCompressedPalette\n"
        "._700:\n"
        "\tldr\tr5, ._704       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r5]\n"
        "\tldrb\tr0, [r0, #0x6]\n"
        "\tlsl\tr0, r0, #0x5\n"
        "\tldr\tr4, ._704 + 4   @ gPlttBufferUnfaded\n"
        "\tadd\tr0, r0, r4\n"
        "\tldr\tr2, ._704 + 8   @ 0xffffff00\n"
        "\tadd\tr1, r4, r2\n"
        "\tmov\tr2, #0x10\n"
        "\tbl\tCpuSet\n"
        "\tldr\tr0, [r5]\n"
        "\tldrb\tr0, [r0, #0x6]\n"
        "\tlsl\tr0, r0, #0x5\n"
        "\tadd\tr0, r0, r4\n"
        "\tldr\tr1, ._704 + 12  @ gPlttBufferFaded\n"
        "\tmov\tr2, #0x10\n"
        "\tbl\tCpuSet\n"
        "._695:\n"
        "\tldr\tr1, ._704 + 16  @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._704 + 20  @ Task_WatanabeDebugRefreshPokemonPalette\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._703\n"
        "._705:\n"
        "\t.align\t2, 0\n"
        "._704:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tgPlttBufferUnfaded+0x200\n"
        "\t.word\t0xffffff00\n"
        "\t.word\tgPlttBufferFaded+0x100\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugRefreshPokemonPalette+1\n"
        "._698:\n"
        "\tmov\tr0, #0x4\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._706\t@cond_branch\n"
        "\tbl\tStopCryAndClearCrySongs\n"
        "\tldr\tr0, ._707       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r0]\n"
        "\tldrh\tr0, [r0]\n"
        "\tmov\tr1, #0x0\n"
        "\tbl\tPlayCry_Normal\n"
        "._706:\n"
        "\tldr\tr2, ._707       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr1, [r2]\n"
        "\tldrb\tr0, [r1, #0x8]\n"
        "\tadd\tr0, r0, #0x4\n"
        "\tstrb\tr0, [r1, #0x8]\n"
        "\tldr\tr3, [r2]\n"
        "\tldrb\tr1, [r3, #0x8]\n"
        "\tmov\tr0, #0x1f\n"
        "\tand\tr0, r0, r1\n"
        "\tstrb\tr0, [r3, #0x8]\n"
        "\tldr\tr0, [r2]\n"
        "\tldrb\tr1, [r0, #0x7]\n"
        "\tlsl\tr1, r1, #0x1\n"
        "\tldr\tr2, ._707 + 4   @ PLTT + 0x142\n"
        "\tadd\tr1, r1, r2\n"
        "\tldr\tr2, ._707 + 8   @ gWatanabePalettePulseValues\n"
        "\tldrb\tr0, [r0, #0x8]\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tadd\tr0, r0, r2\n"
        "\tldrh\tr0, [r0]\n"
        "\tstrh\tr0, [r1]\n"
        "._703:\n"
        "\tadd\tsp, sp, #0x4\n"
        "\tpop\t{r4, r5, r6}\n"
        "\tpop\t{r0}\n"
        "\tbx\tr0\n"
        "._708:\n"
        "\t.align\t2, 0\n"
        "._707:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tPLTT + 0x142\n"
        "\t.word\tgWatanabePalettePulseValues");
}
#endif // NONMATCHING

void Task_WatanabeDebugReloadPokemonGraphics(u8 taskId)
{
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].oam.paletteNum));
    DestroySprite(gSprites + gWatanabeGraphicsBrowserState->primarySpriteId);
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[gWatanabeGraphicsBrowserState->backSpriteId].oam.paletteNum));
    DestroySprite(gSprites + gWatanabeGraphicsBrowserState->backSpriteId);
    FreeAndDestroyMonIconSprite(gSprites + gWatanabeGraphicsBrowserState->iconSpriteId);
    gTasks[taskId].func = Task_WatanabeDebugLoadPokemonGraphics;
}

void Task_WatanabeDebugHandlePokemonColorInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        gWatanabeGraphicsBrowserState->isColorPickerActive = 0;
        REG_WIN0H = WIN_RANGE(81, 239);
        REG_WIN0V = WIN_RANGE(105, 159);
        gTasks[taskId].func = Task_WatanabeDebugRefreshPokemonPalette;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gWatanabeGraphicsBrowserState->isColorPickerActive = 0;
        REG_WIN0H = WIN_RANGE(81, 239);
        REG_WIN0V = WIN_RANGE(105, 159);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferUnfaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferFaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferUnfaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), PLTT_SIZE_4BPP);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferFaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), PLTT_SIZE_4BPP);
        gTasks[taskId].func = Task_WatanabeDebugRefreshPokemonPalette;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeGraphicsBrowserState->selectedRgbComponent < 2)
    {
        gWatanabeGraphicsBrowserState->selectedRgbComponent++;
    }
    else if (JOY_REPEAT(DPAD_UP) && gWatanabeGraphicsBrowserState->selectedRgbComponent > 0)
    {
        gWatanabeGraphicsBrowserState->selectedRgbComponent--;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        switch (gWatanabeGraphicsBrowserState->selectedRgbComponent)
        {
            case 0:
                if (gWatanabeGraphicsBrowserState->selectedColor.r < 31)
                    gWatanabeGraphicsBrowserState->selectedColor.r++;
                gTasks[taskId].func = Task_WatanabeDebugApplyPokemonPaletteColor;
                break;
            case 1:
                if (gWatanabeGraphicsBrowserState->selectedColor.g < 31)
                    gWatanabeGraphicsBrowserState->selectedColor.g++;
                gTasks[taskId].func = Task_WatanabeDebugApplyPokemonPaletteColor;
                break;
            case 2:
                if (gWatanabeGraphicsBrowserState->selectedColor.b < 31)
                    gWatanabeGraphicsBrowserState->selectedColor.b++;
                gTasks[taskId].func = Task_WatanabeDebugApplyPokemonPaletteColor;
                break;
        }
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        switch (gWatanabeGraphicsBrowserState->selectedRgbComponent)
        {
            case 0:
                if (gWatanabeGraphicsBrowserState->selectedColor.r > 0)
                    gWatanabeGraphicsBrowserState->selectedColor.r--;
                gTasks[taskId].func = Task_WatanabeDebugApplyPokemonPaletteColor;
                break;
            case 1:
                if (gWatanabeGraphicsBrowserState->selectedColor.g > 0)
                    gWatanabeGraphicsBrowserState->selectedColor.g--;
                gTasks[taskId].func = Task_WatanabeDebugApplyPokemonPaletteColor;
                break;
            case 2:
                if (gWatanabeGraphicsBrowserState->selectedColor.b > 0)
                    gWatanabeGraphicsBrowserState->selectedColor.b--;
                gTasks[taskId].func = Task_WatanabeDebugApplyPokemonPaletteColor;
                break;
        }
    }
}

void Task_WatanabeDebugApplyPokemonPaletteColor(u8 taskId)
{
    u16 paletteColor = (gWatanabeGraphicsBrowserState->selectedColor.r & RGB_RED) + ((gWatanabeGraphicsBrowserState->selectedColor.g << 5) & RGB_GREEN) + ((gWatanabeGraphicsBrowserState->selectedColor.b << 10) & RGB_BLUE);
    gPlttBufferUnfaded[gWatanabeGraphicsBrowserState->editableColorIndex + (BG_PLTT_ID(8) + 1)] = paletteColor;
    gPlttBufferFaded[gWatanabeGraphicsBrowserState->editableColorIndex + (BG_PLTT_ID(8) + 1)] = paletteColor;
    gPlttBufferUnfaded[OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum) + 1 + gWatanabeGraphicsBrowserState->editableColorIndex] = paletteColor;
    gPlttBufferFaded[OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum) + 1 + gWatanabeGraphicsBrowserState->editableColorIndex] = paletteColor;
    WatanabeDebug_PrintHexValue(paletteColor, 14, 10, 4);
    gTasks[taskId].func = Task_WatanabeDebugHandlePokemonColorInput;
}

void SpriteCB_WatanabeDebugColorPicker(struct Sprite *sprite)
{
    if (!gWatanabeGraphicsBrowserState->isColorPickerActive)
        sprite->invisible = TRUE;
    else
    {
        u8 shade;
        switch (sprite->sColorPickerChannel)
        {
            default:
            case 0:
                shade = gWatanabeGraphicsBrowserState->selectedColor.r;
                break;
            case 1:
                shade = gWatanabeGraphicsBrowserState->selectedColor.g;
                break;
            case 2:
                shade = gWatanabeGraphicsBrowserState->selectedColor.b;
                break;
        }
        sprite->x2 = 4 * shade;
        sprite->y2 = 8 * sprite->sColorPickerChannel;
        sprite->sColorPickerBlinkFrame++;
        if (sprite->sColorPickerChannel == gWatanabeGraphicsBrowserState->selectedRgbComponent && !(sprite->sColorPickerBlinkFrame & 0x08))
            sprite->invisible = TRUE;
        else
            sprite->invisible = FALSE;
    }
}

void InitSeeTrainers(void)
{
    u8 spriteId;
    u16 savedIme;
    WatanabeDebug_InitScreen();
    DmaCopy16Defvars(3, gWatanabeGraphicsBrowserTiles, BG_SCREEN_ADDR(28), sizeof(gWatanabeGraphicsBrowserTiles));
    LoadPalette(gWatanabeGraphicsBrowserPalette, BG_PLTT_ID(8), sizeof(gWatanabeGraphicsBrowserPalette));
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_WIN1H = 0;
    REG_WIN1V = 0;
    REG_WININ = WININ_WIN0_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
    REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
    REG_BLDALPHA = 0;
    REG_BLDY = 7;
    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    SetVBlankCallback(VBlankCB_WatanabeDebug);
    SetMainCallback2(CB2_WatanabeDebugWaitForFade);
    REG_BG0CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31);
    REG_BG1CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(30);
    REG_DISPCNT = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
    CreateTask(Task_WatanabeDebugInitTrainerGraphicsBrowser, 0);
    gWatanabeGraphicsBrowserState = &eWatanabeGraphicsBrowserState;
    gWatanabeGraphicsBrowserState->graphicsId = 0;
    gWatanabeGraphicsBrowserState->primarySpriteId = 0;
    gWatanabeGraphicsBrowserState->backSpriteId = 0;
    gWatanabeGraphicsBrowserState->isColorPickerActive = 0;
    gWatanabeGraphicsBrowserState->editableColorIndex = 0;
    gWatanabeGraphicsBrowserState->selectedRgbComponent = 0;
    gWatanabeGraphicsBrowserState->palettePulsePhase = 0;
    spriteId = CreateSprite(&gSpriteTemplate_WatanabeDebugColorPicker, 0x6c, 0x74, 0);
    gSprites[spriteId].sColorPickerChannel = 0;
    StartSpriteAnim(gSprites + spriteId, 0);
    spriteId = CreateSprite(&gSpriteTemplate_WatanabeDebugColorPicker, 0x6c, 0x74, 0);
    gSprites[spriteId].sColorPickerChannel = 1;
    StartSpriteAnim(gSprites + spriteId, 1);
    spriteId = CreateSprite(&gSpriteTemplate_WatanabeDebugColorPicker, 0x6c, 0x74, 0);
    gSprites[spriteId].sColorPickerChannel = 2;
    StartSpriteAnim(gSprites + spriteId, 2);
}
#undef sColorPickerChannel
#undef sColorPickerBlinkFrame

void Task_WatanabeDebugInitTrainerGraphicsBrowser(u8 taskId)
{
    u8 colorPickerTileIds[] = {0x00, 0x10, 0x20, 0x20, 0x20, 0x21, 0x20, 0x20, 0x20, 0x21, 0x20, 0x20, 0x20, 0x21, 0x20, 0x20, 0x20, 0x21};
    u8 i;

    Menu_DrawStdWindowFrame(9, 0, 14, 7);
    Menu_DrawStdWindowFrame(0, 0, 9, 9);
    Menu_DrawStdWindowFrame(0, 10, 9, 19);
    Menu_DrawStdWindowFrame(14, 0, 29, 7);
    Menu_PrintText(gText_WatanabeGraphicsBrowserPrevious, 15, 1);
    Menu_PrintText(gText_WatanabeGraphicsBrowserNext, 25, 1);
    Menu_PrintText(gText_WatanabeGraphicsBrowserDevelopmentNumber, 15, 5);

    Menu_DrawStdWindowFrame(10, 8, 29, 12);
    for (i = 0; i < (s32)(PLTT_SIZE_4BPP / sizeof(u16)) - 1; i++)
        ((u16 *)(VRAM + 0xFA56))[i] = 0xA311 + i;
    for (i = 0; i < (s32)(PLTT_SIZE_4BPP / sizeof(u16)) - 1; i++)
        ((u16 *)(VRAM + 0xF256))[i] = 0x8301 + i;

    Menu_PrintText(gText_WatanabeGraphicsBrowserSetColor, 20, 10);
    Menu_DrawStdWindowFrame(10, 13, 29, 19);

    colorPickerTileIds[0] = 0x23;
    for (i = 0; i < (s32)ARRAY_COUNT(colorPickerTileIds); i++)
        ((u16 *)(VRAM + 0xF396))[i] = 0x9300 + colorPickerTileIds[i];
    colorPickerTileIds[0] = 0x24;
    for (i = 0; i < (s32)ARRAY_COUNT(colorPickerTileIds); i++)
        ((u16 *)(VRAM + 0xF3D6))[i] = 0x9300 + colorPickerTileIds[i];
    colorPickerTileIds[0] = 0x25;
    for (i = 0; i < (s32)ARRAY_COUNT(colorPickerTileIds); i++)
        ((u16 *)(VRAM + 0xF416))[i] = 0x9300 + colorPickerTileIds[i];

    Menu_PrintText(gText_WatanabeGraphicsBrowserConfirmCancel, 15, 17);

    REG_WIN0H = WIN_RANGE(81, 239);
    REG_WIN0V = WIN_RANGE(105, 159);

    gTasks[taskId].func = Task_WatanabeDebugLoadTrainerGraphics;
}

void Task_WatanabeDebugLoadTrainerGraphics(u8 taskId)
{
    DecompressPicFromTable_2(gTrainerFrontPicTable + gWatanabeGraphicsBrowserState->graphicsId, gTrainerFrontPicCoords[gWatanabeGraphicsBrowserState->graphicsId].size, gTrainerFrontPicCoords[gWatanabeGraphicsBrowserState->graphicsId].y_offset, gMonSpriteGfxPtrs[0], gMonSpriteGfxPtrs[1], gWatanabeGraphicsBrowserState->graphicsId);
    LoadCompressedSpritePalette(gTrainerFrontPicPaletteTable + gWatanabeGraphicsBrowserState->graphicsId);
    SetMultiuseSpriteTemplateToTrainerBack(gWatanabeGraphicsBrowserState->graphicsId, B_POSITION_OPPONENT_LEFT);
    gWatanabeGraphicsBrowserState->primarySpriteId = CreateSprite(&gMultiuseSpriteTemplate, 0x28, 0x28, 0);
    gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].callback = SpriteCB_WatanabeDebugDummy;
    gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].oam.priority = 0;

    WatanabeDebug_PrintDecimal3(gWatanabeGraphicsBrowserState->graphicsId, 26, 5);

    gWatanabeGraphicsBrowserState->spritePaletteNum = gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].oam.paletteNum;
    CpuCopy16(gPlttBufferUnfaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), gPlttBufferUnfaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
    CpuCopy16(gPlttBufferUnfaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), gPlttBufferFaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);

    gTasks[taskId].func = Task_WatanabeDebugRefreshTrainerPalette;

    gWatanabeGraphicsBrowserState->useShinyPalette = 0;
}

void Task_WatanabeDebugRefreshTrainerPalette(u8 taskId)
{
    u16 paletteColor;
    CpuCopy16(gPlttBufferUnfaded + BG_PLTT_ID(8), gWatanabeGraphicsBrowserState->savedPalette, PLTT_SIZE_4BPP);
    paletteColor = gPlttBufferUnfaded[gWatanabeGraphicsBrowserState->editableColorIndex + (BG_PLTT_ID(8) + 1)];
    gWatanabeGraphicsBrowserState->selectedColor.r = paletteColor & RGB_RED;
    gWatanabeGraphicsBrowserState->selectedColor.g = (paletteColor & RGB_GREEN) >> 5;
    gWatanabeGraphicsBrowserState->selectedColor.b = (paletteColor & RGB_BLUE) >> 10;
    gWatanabeGraphicsBrowserState->selectedColor.unused_15 = 0;
    WatanabeDebug_PrintHexValue(gWatanabeGraphicsBrowserState->editableColorIndex + 1, 11, 10, 2);
    Menu_PrintText(gText_WatanabeGraphicsBrowserColon, 13, 10);
    WatanabeDebug_PrintHexValue(paletteColor, 14, 10, 4);
    gTasks[taskId].func = Task_WatanabeDebugHandleTrainerGraphicsInput;
}

#ifdef NONMATCHING
void Task_WatanabeDebugHandleTrainerGraphicsInput(u8 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(0xFFFFFFFF, 0, 0, 16, RGB(0, 0, 0));
        SetMainCallback2(CB2_WatanabeDebugWaitForFade);
        gTasks[taskId].func = Task_WatanabeDebugExitToField;
    }
    else if (JOY_REPEAT(R_BUTTON))
    {
        gWatanabeGraphicsBrowserState->graphicsId = WatanabeDebug_AdvanceTrainerGraphicsId(0, gWatanabeGraphicsBrowserState->graphicsId);
        gTasks[taskId].func = Task_WatanabeDebugReloadTrainerGraphics;
    }
    else if (JOY_REPEAT(L_BUTTON))
    {
        gWatanabeGraphicsBrowserState->graphicsId = WatanabeDebug_AdvanceTrainerGraphicsId(1, gWatanabeGraphicsBrowserState->graphicsId);
        gTasks[taskId].func = Task_WatanabeDebugReloadTrainerGraphics;
    }
    else if (JOY_NEW(A_BUTTON))
    {
        gWatanabeGraphicsBrowserState->isColorPickerActive = 1;
        REG_WIN0H = 0x51EF;
        REG_WIN0V = 0x4167;
        gTasks[taskId].func = Task_WatanabeDebugHandleTrainerColorInput;
    }
    else if (JOY_REPEAT(DPAD_RIGHT) && gWatanabeGraphicsBrowserState->editableColorIndex < 14)
    {
        ((u16 *)PLTT)[0x81 + gWatanabeGraphicsBrowserState->editableColorIndex] = 0;
        do; while (0); // this matches the asm here...
        gWatanabeGraphicsBrowserState->editableColorIndex++;
        gTasks[taskId].func = Task_WatanabeDebugRefreshTrainerPalette;
    }
    else if (JOY_REPEAT(DPAD_LEFT) && gWatanabeGraphicsBrowserState->editableColorIndex > 0)
    {
        ((u16 *)PLTT)[0x81 + gWatanabeGraphicsBrowserState->editableColorIndex] = 0;
        do; while (0); // ... but not here
        gWatanabeGraphicsBrowserState->editableColorIndex--;
        gTasks[taskId].func = Task_WatanabeDebugRefreshTrainerPalette;
    }
    else if (JOY_NEW(START_BUTTON))
    {
        gWatanabeGraphicsBrowserState->useShinyPalette ^= 1;
        if (gWatanabeGraphicsBrowserState->useShinyPalette)
        {
            LoadCompressedPalette(GetMonSpritePalFromSpeciesAndPersonality(gWatanabeGraphicsBrowserState->graphicsId, 0, 0), gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, 0x20);
        }
        else
        {
            LoadCompressedPalette(GetMonSpritePalFromSpeciesAndPersonality(gWatanabeGraphicsBrowserState->graphicsId, 0, 9), gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, 0x20);
        }
        CpuCopy16(gPlttBufferUnfaded + gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, gPlttBufferUnfaded + 0x80, 32);
        CpuCopy16(gPlttBufferUnfaded + gWatanabeGraphicsBrowserState->spritePaletteNum * 16 + 0x100, gPlttBufferFaded + 0x80, 32);
        gTasks[taskId].func = Task_WatanabeDebugRefreshTrainerPalette;
    }
    else
    {
        gWatanabeGraphicsBrowserState->palettePulsePhase += 4;
        gWatanabeGraphicsBrowserState->palettePulsePhase &= 0x1f;
        ((u16 *)PLTT)[0xa1 + gWatanabeGraphicsBrowserState->editableColorIndex] = gWatanabePalettePulseValues[gWatanabeGraphicsBrowserState->palettePulsePhase];
    }
}
#else
NAKED void Task_WatanabeDebugHandleTrainerGraphicsInput(u8 taskId)
{
    asm("\tpush\t{r4, r5, r6, lr}\n"
        "\tadd\tsp, sp, #0xfffffffc\n"
        "\tlsl\tr0, r0, #0x18\n"
        "\tlsr\tr6, r0, #0x18\n"
        "\tldr\tr1, ._792       @ gMain\n"
        "\tldrh\tr3, [r1, #0x2e]\n"
        "\tmov\tr0, #0x2\n"
        "\tand\tr0, r0, r3\n"
        "\tadd\tr4, r1, #0\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._790\t@cond_branch\n"
        "\tmov\tr0, #0x5\n"
        "\tbl\tPlaySE\n"
        "\tmov\tr0, #0x1\n"
        "\tneg\tr0, r0\n"
        "\tmov\tr1, #0x0\n"
        "\tstr\tr1, [sp]\n"
        "\tmov\tr2, #0x0\n"
        "\tmov\tr3, #0x10\n"
        "\tbl\tBeginNormalPaletteFade\n"
        "\tldr\tr0, ._792 + 4   @ CB2_WatanabeDebugWaitForFade\n"
        "\tbl\tSetMainCallback2\n"
        "\tldr\tr1, ._792 + 8   @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._792 + 12  @ Task_WatanabeDebugExitToField\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._821\n"
        "._793:\n"
        "\t.align\t2, 0\n"
        "._792:\n"
        "\t.word\tgMain\n"
        "\t.word\tCB2_WatanabeDebugWaitForFade+1\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugExitToField+1\n"
        "._790:\n"
        "\tldrh\tr1, [r4, #0x30]\n"
        "\tmov\tr0, #0x80\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._794\t@cond_branch\n"
        "\tldr\tr4, ._796       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r4]\n"
        "\tldrh\tr1, [r0]\n"
        "\tmov\tr0, #0x0\n"
        "\tb\t._795\n"
        "._797:\n"
        "\t.align\t2, 0\n"
        "._796:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "._794:\n"
        "\tmov\tr0, #0x80\n"
        "\tlsl\tr0, r0, #0x2\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._798\t@cond_branch\n"
        "\tldr\tr4, ._800       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r4]\n"
        "\tldrh\tr1, [r0]\n"
        "\tmov\tr0, #0x1\n"
        "._795:\n"
        "\tbl\tWatanabeDebug_AdvanceTrainerGraphicsId\n"
        "\tldr\tr1, [r4]\n"
        "\tstrh\tr0, [r1]\n"
        "\tldr\tr1, ._800 + 4   @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._800 + 8   @ Task_WatanabeDebugReloadTrainerGraphics\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._821\n"
        "._801:\n"
        "\t.align\t2, 0\n"
        "._800:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugReloadTrainerGraphics+1\n"
        "._798:\n"
        "\tmov\tr2, #0x1\n"
        "\tand\tr2, r2, r3\n"
        "\tcmp\tr2, #0\n"
        "\tbeq\t._802\t@cond_branch\n"
        "\tldr\tr0, ._804       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr1, [r0]\n"
        "\tmov\tr0, #0x1\n"
        "\tstrb\tr0, [r1, #0x5]\n"
        "\tldr\tr1, ._804 + 4   @ 0x4000040\n"
        "\tldr\tr2, ._804 + 8   @ 0x51ef\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tadd\tr1, r1, #0x4\n"
        "\tldr\tr2, ._804 + 12  @ 0x4167\n"
        "\tadd\tr0, r2, #0\n"
        "\tstrh\tr0, [r1]\n"
        "\tldr\tr1, ._804 + 16  @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._804 + 20  @ Task_WatanabeDebugHandleTrainerColorInput\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._821\n"
        "._805:\n"
        "\t.align\t2, 0\n"
        "._804:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\t0x4000040\n"
        "\t.word\t0x51ef\n"
        "\t.word\t0x4167\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugHandleTrainerColorInput+1\n"
        "._802:\n"
        "\tmov\tr0, #0x10\n"
        "\tand\tr0, r0, r1\n"
        "\tldr\tr3, ._809       @ gWatanabeGraphicsBrowserState\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._807\t@cond_branch\n"
        "\tldr\tr1, [r3]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tcmp\tr0, #0xd\n"
        "\tbhi\t._807\t@cond_branch\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tldr\tr1, ._809 + 4   @ 0x5000102\n"
        "\tadd\tr0, r0, r1\n"
        "\tstrh\tr2, [r0]\n"
        "\tldr\tr1, [r3]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tadd\tr0, r0, #0x1\n"
        "\tstrb\tr0, [r1, #0x7]\n"
        "\tb\t._813\n"
        "._810:\n"
        "\t.align\t2, 0\n"
        "._809:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\t0x5000102\n"
        "._807:\n"
        "\tldrh\tr1, [r4, #0x30]\n"
        "\tmov\tr0, #0x20\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._812\t@cond_branch\n"
        "\tldr\tr1, [r3]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._812\t@cond_branch\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tldr\tr2, ._814       @ 0x5000102\n"
        "\tadd\tr0, r0, r2\n"
        "\tmov\tr1, #0x0\n"
        "\tstrh\tr1, [r0]\n"
        "\tldr\tr1, [r3]\n"
        "\tldrb\tr0, [r1, #0x7]\n"
        "\tsub\tr0, r0, #0x1\n"
        "\tstrb\tr0, [r1, #0x7]\n"
        "\tb\t._813\n"
        "._815:\n"
        "\t.align\t2, 0\n"
        "._814:\n"
        "\t.word\t0x5000102\n"
        "._812:\n"
        "\tldrh\tr1, [r4, #0x2e]\n"
        "\tmov\tr0, #0x8\n"
        "\tand\tr0, r0, r1\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._816\t@cond_branch\n"
        "\tldr\tr4, ._819       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr2, [r4]\n"
        "\tldrb\tr0, [r2, #0x9]\n"
        "\tmov\tr1, #0x1\n"
        "\teor\tr0, r0, r1\n"
        "\tstrb\tr0, [r2, #0x9]\n"
        "\tldr\tr1, [r4]\n"
        "\tldrb\tr0, [r1, #0x9]\n"
        "\tcmp\tr0, #0\n"
        "\tbeq\t._817\t@cond_branch\n"
        "\tldrh\tr0, [r1]\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x0\n"
        "\tbl\tGetMonSpritePalFromSpeciesAndPersonality\n"
        "\tldr\tr1, [r4]\n"
        "\tldrb\tr1, [r1, #0x6]\n"
        "\tlsl\tr1, r1, #0x14\n"
        "\tmov\tr2, #0x80\n"
        "\tlsl\tr2, r2, #0x11\n"
        "\tadd\tr1, r1, r2\n"
        "\tlsr\tr1, r1, #0x10\n"
        "\tmov\tr2, #0x20\n"
        "\tbl\tLoadCompressedPalette\n"
        "\tb\t._818\n"
        "._820:\n"
        "\t.align\t2, 0\n"
        "._819:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "._817:\n"
        "\tldrh\tr0, [r1]\n"
        "\tmov\tr1, #0x0\n"
        "\tmov\tr2, #0x9\n"
        "\tbl\tGetMonSpritePalFromSpeciesAndPersonality\n"
        "\tldr\tr1, [r4]\n"
        "\tldrb\tr1, [r1, #0x6]\n"
        "\tlsl\tr1, r1, #0x14\n"
        "\tmov\tr2, #0x80\n"
        "\tlsl\tr2, r2, #0x11\n"
        "\tadd\tr1, r1, r2\n"
        "\tlsr\tr1, r1, #0x10\n"
        "\tmov\tr2, #0x20\n"
        "\tbl\tLoadCompressedPalette\n"
        "._818:\n"
        "\tldr\tr5, ._822       @ gWatanabeGraphicsBrowserState\n"
        "\tldr\tr0, [r5]\n"
        "\tldrb\tr0, [r0, #0x6]\n"
        "\tlsl\tr0, r0, #0x5\n"
        "\tldr\tr4, ._822 + 4   @ gPlttBufferUnfaded\n"
        "\tadd\tr0, r0, r4\n"
        "\tldr\tr2, ._822 + 8   @ 0xffffff00\n"
        "\tadd\tr1, r4, r2\n"
        "\tmov\tr2, #0x10\n"
        "\tbl\tCpuSet\n"
        "\tldr\tr0, [r5]\n"
        "\tldrb\tr0, [r0, #0x6]\n"
        "\tlsl\tr0, r0, #0x5\n"
        "\tadd\tr0, r0, r4\n"
        "\tldr\tr1, ._822 + 12  @ gPlttBufferFaded\n"
        "\tmov\tr2, #0x10\n"
        "\tbl\tCpuSet\n"
        "._813:\n"
        "\tldr\tr1, ._822 + 16  @ gTasks\n"
        "\tlsl\tr0, r6, #0x2\n"
        "\tadd\tr0, r0, r6\n"
        "\tlsl\tr0, r0, #0x3\n"
        "\tadd\tr0, r0, r1\n"
        "\tldr\tr1, ._822 + 20  @ Task_WatanabeDebugRefreshTrainerPalette\n"
        "\tstr\tr1, [r0]\n"
        "\tb\t._821\n"
        "._823:\n"
        "\t.align\t2, 0\n"
        "._822:\n"
        "\t.word\tgWatanabeGraphicsBrowserState\n"
        "\t.word\tgPlttBufferUnfaded+0x200\n"
        "\t.word\t0xffffff00\n"
        "\t.word\tgPlttBufferFaded+0x100\n"
        "\t.word\tgTasks\n"
        "\t.word\tTask_WatanabeDebugRefreshTrainerPalette+1\n"
        "._816:\n"
        "\tldr\tr1, [r3]\n"
        "\tldrb\tr0, [r1, #0x8]\n"
        "\tadd\tr0, r0, #0x4\n"
        "\tstrb\tr0, [r1, #0x8]\n"
        "\tldr\tr2, [r3]\n"
        "\tldrb\tr1, [r2, #0x8]\n"
        "\tmov\tr0, #0x1f\n"
        "\tand\tr0, r0, r1\n"
        "\tstrb\tr0, [r2, #0x8]\n"
        "\tldr\tr0, [r3]\n"
        "\tldrb\tr1, [r0, #0x7]\n"
        "\tlsl\tr1, r1, #0x1\n"
        "\tldr\tr2, ._824       @ 0x5000142\n"
        "\tadd\tr1, r1, r2\n"
        "\tldr\tr2, ._824 + 4   @ gWatanabePalettePulseValues\n"
        "\tldrb\tr0, [r0, #0x8]\n"
        "\tlsl\tr0, r0, #0x1\n"
        "\tadd\tr0, r0, r2\n"
        "\tldrh\tr0, [r0]\n"
        "\tstrh\tr0, [r1]\n"
        "._821:\n"
        "\tadd\tsp, sp, #0x4\n"
        "\tpop\t{r4, r5, r6}\n"
        "\tpop\t{r0}\n"
        "\tbx\tr0\n"
        "._825:\n"
        "\t.align\t2, 0\n"
        "._824:\n"
        "\t.word\t0x5000142\n"
        "\t.word\tgWatanabePalettePulseValues");
}
#endif // NONMATCHING

void Task_WatanabeDebugReloadTrainerGraphics(u8 taskId)
{
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[gWatanabeGraphicsBrowserState->primarySpriteId].oam.paletteNum));
    DestroySprite(gSprites + gWatanabeGraphicsBrowserState->primarySpriteId);
    FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[gWatanabeGraphicsBrowserState->backSpriteId].oam.paletteNum));
    DestroySprite(gSprites + gWatanabeGraphicsBrowserState->backSpriteId);
    FreeAndDestroyMonIconSprite(gSprites + gWatanabeGraphicsBrowserState->iconSpriteId);
    gTasks[taskId].func = Task_WatanabeDebugLoadTrainerGraphics;
}

void Task_WatanabeDebugHandleTrainerColorInput(u8 taskId)
{
    if (JOY_NEW(A_BUTTON))
    {
        gWatanabeGraphicsBrowserState->isColorPickerActive = 0;
        REG_WIN0H = WIN_RANGE(81, 239);
        REG_WIN0V = WIN_RANGE(105, 159);
        gTasks[taskId].func = Task_WatanabeDebugRefreshTrainerPalette;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        gWatanabeGraphicsBrowserState->isColorPickerActive = 0;
        REG_WIN0H = WIN_RANGE(81, 239);
        REG_WIN0V = WIN_RANGE(105, 159);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferUnfaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferFaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferUnfaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), PLTT_SIZE_4BPP);
        CpuCopy16(gWatanabeGraphicsBrowserState->savedPalette, gPlttBufferFaded + OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum), PLTT_SIZE_4BPP);
        gTasks[taskId].func = Task_WatanabeDebugRefreshTrainerPalette;
    }
    else if (JOY_REPEAT(DPAD_DOWN) && gWatanabeGraphicsBrowserState->selectedRgbComponent < 2)
    {
        gWatanabeGraphicsBrowserState->selectedRgbComponent++;
    }
    else if (JOY_REPEAT(DPAD_UP) && gWatanabeGraphicsBrowserState->selectedRgbComponent > 0)
    {
        gWatanabeGraphicsBrowserState->selectedRgbComponent--;
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        switch (gWatanabeGraphicsBrowserState->selectedRgbComponent)
        {
            case 0:
                if (gWatanabeGraphicsBrowserState->selectedColor.r < 31)
                    gWatanabeGraphicsBrowserState->selectedColor.r++;
                gTasks[taskId].func = Task_WatanabeDebugApplyTrainerPaletteColor;
                break;
            case 1:
                if (gWatanabeGraphicsBrowserState->selectedColor.g < 31)
                    gWatanabeGraphicsBrowserState->selectedColor.g++;
                gTasks[taskId].func = Task_WatanabeDebugApplyTrainerPaletteColor;
                break;
            case 2:
                if (gWatanabeGraphicsBrowserState->selectedColor.b < 31)
                    gWatanabeGraphicsBrowserState->selectedColor.b++;
                gTasks[taskId].func = Task_WatanabeDebugApplyTrainerPaletteColor;
                break;
        }
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        switch (gWatanabeGraphicsBrowserState->selectedRgbComponent)
        {
            case 0:
                if (gWatanabeGraphicsBrowserState->selectedColor.r > 0)
                    gWatanabeGraphicsBrowserState->selectedColor.r--;
                gTasks[taskId].func = Task_WatanabeDebugApplyTrainerPaletteColor;
                break;
            case 1:
                if (gWatanabeGraphicsBrowserState->selectedColor.g > 0)
                    gWatanabeGraphicsBrowserState->selectedColor.g--;
                gTasks[taskId].func = Task_WatanabeDebugApplyTrainerPaletteColor;
                break;
            case 2:
                if (gWatanabeGraphicsBrowserState->selectedColor.b > 0)
                    gWatanabeGraphicsBrowserState->selectedColor.b--;
                gTasks[taskId].func = Task_WatanabeDebugApplyTrainerPaletteColor;
                break;
        }
    }
}

void Task_WatanabeDebugApplyTrainerPaletteColor(u8 taskId)
{
    u16 paletteColor = (gWatanabeGraphicsBrowserState->selectedColor.r & RGB_RED) + ((gWatanabeGraphicsBrowserState->selectedColor.g << 5) & RGB_GREEN) + ((gWatanabeGraphicsBrowserState->selectedColor.b << 10) & RGB_BLUE);
    gPlttBufferUnfaded[gWatanabeGraphicsBrowserState->editableColorIndex + (BG_PLTT_ID(8) + 1)] = paletteColor;
    gPlttBufferFaded[gWatanabeGraphicsBrowserState->editableColorIndex + (BG_PLTT_ID(8) + 1)] = paletteColor;
    gPlttBufferUnfaded[OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum) + 1 + gWatanabeGraphicsBrowserState->editableColorIndex] = paletteColor;
    gPlttBufferFaded[OBJ_PLTT_ID(gWatanabeGraphicsBrowserState->spritePaletteNum) + 1 + gWatanabeGraphicsBrowserState->editableColorIndex] = paletteColor;
    WatanabeDebug_PrintHexValue(paletteColor, 14, 10, 4);
    gTasks[taskId].func = Task_WatanabeDebugHandleTrainerColorInput;
}

#endif // DEBUG
