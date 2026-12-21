#include "global.h"
#include "constants/rgb.h"
#include "starter_choose.h"
#include "data.h"
#include "decompress.h"
#include "event_data.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "constants/songs.h"
#include "sound.h"
#include "constants/species.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "trig.h"
#include "scanline_effect.h"
#include "constants/battle.h"
#include "constants/characters.h"

#define STARTER_MON_COUNT   3
#define NO_PREVIOUS_STARTER_SELECTION 0xFF

#define TAG_POKEBALL_SELECT 0x1000
#define TAG_STARTER_CIRCLE  0x1001
//--------------------------------------------------
// Graphics Data
//--------------------------------------------------

const u16 gBirchBagGrass_Pal[32] = INCGFX_U16("graphics/starter_choose/tiles.png", ".gbapal");
static const u16 sPokeballSelection_Pal[] = INCGFX_U16("graphics/starter_choose/pokeball_selection.png", ".gbapal");
static const u16 sStarterCircle_Pal[] = INCGFX_U16("graphics/starter_choose/starter_circle.png", ".gbapal");
const u32 gBirchBagTilemap[] = INCGFX_U32("graphics/starter_choose/birch_bag.bin", ".lz");
const u32 gBirchGrassTilemap[] = INCGFX_U32("graphics/starter_choose/birch_grass.bin", ".lz");
const u32 gBirchBagGrass_Gfx[] = INCGFX_U32("graphics/starter_choose/tiles.png", ".4bpp.lz");
static const u32 sPokeballSelection_Gfx[] = INCGFX_U32("graphics/starter_choose/pokeball_selection.png", ".4bpp.lz");
static const u32 sStarterCircle_Gfx[] = INCGFX_U32("graphics/starter_choose/starter_circle.png", ".4bpp.lz");
static const u8 sPokeballCoords[STARTER_MON_COUNT][2] =
{
    {60, 64},
    {120, 88},
    {180, 64},
};
static const u8 sStarterLabelCoords[STARTER_MON_COUNT][2] =
{
    {0, 9},
    {16, 10},
    {8, 4},
};
static const u16 sStarterMon[STARTER_MON_COUNT] = {SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP};
static const struct OamData sOam_Hand =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const struct OamData sOam_Pokeball =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const struct OamData sOam_StarterCircle =
{
    .y = DISPLAY_HEIGHT,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};
static const u8 sCursorCoords[][2] =
{
    {60, 32},
    {120, 56},
    {180, 32},
    {0, 0},
};
static const union AnimCmd sAnim_Hand[] =
{
    ANIMCMD_FRAME(48, 30),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Pokeball_Still[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_END,
};
static const union AnimCmd sAnim_Pokeball_Moving[] =
{
    ANIMCMD_FRAME(16, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(16, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_FRAME(0, 32),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(16, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(32, 8),
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_JUMP(0),
};
static const union AnimCmd sAnim_StarterCircle[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_END,
};
static const union AnimCmd *const sAnims_Hand[] =
{
    sAnim_Hand,
};
static const union AnimCmd *const sAnims_Pokeball[] =
{
    sAnim_Pokeball_Still,
    sAnim_Pokeball_Moving,
};
static const union AnimCmd *const sAnims_StarterCircle[] =
{
    sAnim_StarterCircle,
};
static const union AffineAnimCmd sAffineAnim_StarterPokemon[] =
{
    AFFINEANIMCMD_FRAME(16, 16, 0, 0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 15),
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd sAffineAnim_StarterCircle[] =
{
    AFFINEANIMCMD_FRAME(20, 20, 0, 0),
    AFFINEANIMCMD_FRAME(20, 20, 0, 15),
    AFFINEANIMCMD_END,
};
static const union AffineAnimCmd *const sAffineAnims_StarterPokemon[] =
{
    sAffineAnim_StarterPokemon,
};
static const union AffineAnimCmd *const sAffineAnims_StarterCircle[] =
{
    sAffineAnim_StarterCircle,
};
static const struct CompressedSpriteSheet sSpriteSheet_PokeballSelect[] =
{
    {
        .data = sPokeballSelection_Gfx,
        .size = 0x0800,
        .tag = TAG_POKEBALL_SELECT
    },
    {NULL},
};
static const struct CompressedSpriteSheet sSpriteSheet_StarterCircle[] =
{
    {
        .data = sStarterCircle_Gfx,
        .size = 0x0800,
        .tag = TAG_STARTER_CIRCLE
    },
    {NULL},
};
static const struct SpritePalette sSpritePalettes_StarterChoose[] =
{
    {
        .data = sPokeballSelection_Pal,
        .tag = TAG_POKEBALL_SELECT
    },
    {
        .data = sStarterCircle_Pal,
        .tag = TAG_STARTER_CIRCLE
    },
    {NULL},
};
static void SpriteCB_SelectionHand(struct Sprite *sprite);
static const struct SpriteTemplate sSpriteTemplate_Hand =
{
    .tileTag = TAG_POKEBALL_SELECT,
    .paletteTag = TAG_POKEBALL_SELECT,
    .oam = &sOam_Hand,
    .anims = sAnims_Hand,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_SelectionHand,
};
static void SpriteCB_Pokeball(struct Sprite *sprite);
static const struct SpriteTemplate sSpriteTemplate_Pokeball =
{
    .tileTag = TAG_POKEBALL_SELECT,
    .paletteTag = TAG_POKEBALL_SELECT,
    .oam = &sOam_Pokeball,
    .anims = sAnims_Pokeball,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Pokeball,
};
static void SpriteCB_StarterPokemon(struct Sprite *sprite);
static const struct SpriteTemplate sSpriteTemplate_StarterCircle =
{
    .tileTag = TAG_STARTER_CIRCLE,
    .paletteTag = TAG_STARTER_CIRCLE,
    .oam = &sOam_StarterCircle,
    .anims = sAnims_StarterCircle,
    .images = NULL,
    .affineAnims = sAffineAnims_StarterCircle,
    .callback = SpriteCB_StarterPokemon,
};

static void CB2_StarterChoose(void);
static void Task_StarterChoose(u8 taskId);
static void Task_HandleStarterChooseInput(u8 taskId);
static void Task_WaitForStarterSprite(u8 taskId);
static void Task_AskConfirmStarter(u8 taskId);
static void Task_HandleConfirmStarterInput(u8 taskId);
static void Task_DeclineStarter(u8 taskId);

static void CreateStarterPokemonLabel(u8, u8 selection);
static u8 CreatePokemonFrontSprite(u16 species, u8 x, u8 y);

//Position of the sprite of the selected starter Pokemon
#define STARTER_PKMN_POS_X (DISPLAY_WIDTH / 2)
#define STARTER_PKMN_POS_Y 64

//Retrieves one of the available starter Pokemon
u16 GetStarterPokemon(u16 chosenStarterId)
{
    if (chosenStarterId > STARTER_MON_COUNT)
        chosenStarterId = 0;
    return sStarterMon[chosenStarterId];
}

static void VblankCB_StarterChoose(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

#define tStarterSelection data[0]
#define tPkmnSpriteId data[1]
#define tCircleSpriteId data[2]

#define sTaskId data[0]
#define sBallId data[1]

void CB2_ChooseStarter(void)
{
    u16 savedIme;
    u8 taskId;
    u8 spriteId;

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

    DmaFill16(3, 0, VRAM, VRAM_SIZE);
    DmaFill32(3, 0, OAM, OAM_SIZE);
    DmaFill16(3, 0, PLTT, PLTT_SIZE);

    LZ77UnCompVram(gBirchBagGrass_Gfx, (void *)VRAM);
    LZ77UnCompVram(gBirchBagTilemap, (void *)(BG_SCREEN_ADDR(6)));
    LZ77UnCompVram(gBirchGrassTilemap, (void *)(BG_SCREEN_ADDR(7)));
    ScanlineEffect_Stop();
    ResetTasks();
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    LoadPalette(gBirchBagGrass_Pal, BG_PLTT_ID(0), sizeof(gBirchBagGrass_Pal));
    LoadCompressedSpriteSheet(&sSpriteSheet_PokeballSelect[0]);
    LoadCompressedSpriteSheet(&sSpriteSheet_StarterCircle[0]);
    LoadSpritePalettes(sSpritePalettes_StarterChoose);
    Text_LoadWindowTemplate(&gDefaultMenuWindowTemplate);
    InitMenuWindow(&gMenuTextWindowTemplate);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);

    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT |= DISPSTAT_VBLANK_INTR;

    SetVBlankCallback(VblankCB_StarterChoose);
    SetMainCallback2(CB2_StarterChoose);

    REG_WININ = WININ_WIN0_BG_ALL | WININ_WIN0_OBJ | WININ_WIN0_CLR;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
    REG_WIN0H = 0;
    REG_WIN0V = 0;
    REG_BLDCNT = BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3 | BLDCNT_TGT1_OBJ | BLDCNT_TGT1_BD | BLDCNT_EFFECT_DARKEN;
    REG_BLDALPHA = 0;
    REG_BLDY = 0x7;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(7)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(6)  | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;

    taskId = CreateTask(Task_StarterChoose, 0);
    gTasks[taskId].tStarterSelection = 1;

    //Create hand sprite
    spriteId = CreateSprite(&sSpriteTemplate_Hand, 120, 56, 2);
    gSprites[spriteId].data[0] = taskId;

    //Create three Pokeball sprites
    spriteId = CreateSprite(
      &sSpriteTemplate_Pokeball,
      sPokeballCoords[0][0], sPokeballCoords[0][1], 2);
    gSprites[spriteId].sTaskId = taskId;
    gSprites[spriteId].sBallId = 0;
    spriteId = CreateSprite(
      &sSpriteTemplate_Pokeball,
      sPokeballCoords[1][0], sPokeballCoords[1][1], 2);
    gSprites[spriteId].sTaskId = taskId;
    gSprites[spriteId].sBallId = 1;
    spriteId = CreateSprite(
      &sSpriteTemplate_Pokeball,
      sPokeballCoords[2][0], sPokeballCoords[2][1], 2);
    gSprites[spriteId].sTaskId = taskId;
    gSprites[spriteId].sBallId = 2;
}

static void CB2_StarterChoose(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void Task_StarterChoose(u8 taskId)
{
    CreateStarterPokemonLabel(NO_PREVIOUS_STARTER_SELECTION, gTasks[taskId].tStarterSelection);
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    Menu_PrintText(gText_BirchInTrouble, 3, 15);
    gTasks[taskId].func = Task_HandleStarterChooseInput;
}

static void Task_HandleStarterChooseInput(u8 taskId)
{
    u8 selection = gTasks[taskId].tStarterSelection;

    if (JOY_NEW(A_BUTTON))
    {
        u8 spriteId;

        Menu_EraseWindowRect(
          sStarterLabelCoords[selection][0],
          sStarterLabelCoords[selection][1],
          sStarterLabelCoords[selection][0] + 13,
          sStarterLabelCoords[selection][1] + 3);

        REG_WIN0H = 0;
        REG_WIN0V = 0;

        //Create white circle background
        spriteId = CreateSprite(
          &sSpriteTemplate_StarterCircle,
          sPokeballCoords[selection][0],
          sPokeballCoords[selection][1],
          1);
        gTasks[taskId].tCircleSpriteId = spriteId;

        //Create Pokemon sprite
        spriteId = CreatePokemonFrontSprite(
          GetStarterPokemon(gTasks[taskId].tStarterSelection),
          sPokeballCoords[selection][0],
          sPokeballCoords[selection][1]);
        gSprites[spriteId].affineAnims = sAffineAnims_StarterPokemon;
        gSprites[spriteId].callback = SpriteCB_StarterPokemon;
        gTasks[taskId].tPkmnSpriteId = spriteId;

        gTasks[taskId].func = Task_WaitForStarterSprite;
    }
    else
    {
        if (JOY_NEW(DPAD_LEFT) && selection > 0)
        {
            gTasks[taskId].tStarterSelection--;
            CreateStarterPokemonLabel(selection, gTasks[taskId].tStarterSelection);
        }
        else if (JOY_NEW(DPAD_RIGHT) && selection < STARTER_MON_COUNT - 1)
        {
            gTasks[taskId].tStarterSelection++;
            CreateStarterPokemonLabel(selection, gTasks[taskId].tStarterSelection);
        }
    }
}

static void Task_WaitForStarterSprite(u8 taskId)
{
    if (gSprites[gTasks[taskId].tCircleSpriteId].affineAnimEnded &&
      gSprites[gTasks[taskId].tCircleSpriteId].x == STARTER_PKMN_POS_X &&
      gSprites[gTasks[taskId].tCircleSpriteId].y == STARTER_PKMN_POS_Y)
    {
        gTasks[taskId].func = Task_AskConfirmStarter;
    }
}

static void Task_AskConfirmStarter(u8 taskId)
{
    PlayCry_Normal(GetStarterPokemon(gTasks[taskId].tStarterSelection), 0);
    Menu_DrawStdWindowFrame(2, 14, 27, 19);
    //"Do you choose this POKEMON?"
    Menu_PrintText(gText_ConfirmStarterChoice, 3, 15);
    DisplayYesNoMenu(21, 7, 1);
    gTasks[taskId].func = Task_HandleConfirmStarterInput;
}

static void Task_HandleConfirmStarterInput(u8 taskId)
{
    u8 spriteId;

    switch (Menu_ProcessInputNoWrap_())
    {
    case 0:  // YES
        //Return the starter choice and exit.
        gSpecialVar_Result = gTasks[taskId].tStarterSelection;
        SetMainCallback2(gMain.savedCallback);
        break;
    case 1:  // NO
    case MENU_B_PRESSED: // B button
        PlaySE(SE_SELECT);
        Menu_EraseWindowRect(21, 7, 27, 12);

        spriteId = gTasks[taskId].tPkmnSpriteId;
        FreeSpritePaletteByTag(GetSpritePaletteTagByPaletteNum(gSprites[spriteId].oam.paletteNum));
        FreeOamMatrix(gSprites[spriteId].oam.matrixNum);
        DestroySprite(&gSprites[spriteId]);

        spriteId = gTasks[taskId].tCircleSpriteId;
        FreeOamMatrix(gSprites[spriteId].oam.matrixNum);
        DestroySprite(&gSprites[spriteId]);
        gTasks[taskId].func = Task_DeclineStarter;
        break;
    }
}

static void Task_DeclineStarter(u8 taskId)
{
    gTasks[taskId].func = Task_StarterChoose;
}

void AddTextColorCtrlCode(u8 *string, u8 bgColor, u8 textColor, u8 shadowColor)
{
    *(string++) = EXT_CTRL_CODE_BEGIN;
    *(string++) = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
    *(string++) = textColor;
    *(string++) = bgColor;
    *(string++) = shadowColor;
}

#define SET_CHAR(str, index, c) \
{                               \
    u8 *p = str + index;        \
    *p = c;                     \
}

static void CreateStarterPokemonLabel(u8 prevSelection, u8 selection)
{

    u8 labelText[72];
    const u8 *category;
    u8 srcIndex;
#if ITALIAN || FRENCH || SPANISH
    u8 *dst;
    const u8 categoryRow = 2;
#else
    u8 dstIndex;
    const u8 categoryRow = 0;
#endif
    u16 species;

    u8 labelLeft;
    u8 labelRight;
    u8 labelTop;
    u8 labelBottom;

    if (prevSelection != NO_PREVIOUS_STARTER_SELECTION)
    {
        //Remove the old Pokemon label
        Menu_EraseWindowRect(
            sStarterLabelCoords[prevSelection][0],
            sStarterLabelCoords[prevSelection][1],
            sStarterLabelCoords[prevSelection][0] + 13,
            sStarterLabelCoords[prevSelection][1] + 3);
        REG_WIN0H = 0;
        REG_WIN0V = 0;
    }

    species = GetStarterPokemon(selection);
    category = GetPokedexCategoryName(SpeciesToNationalPokedexNum(species));
    AddTextColorCtrlCode(labelText, TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE2, TEXT_COLOR_LIGHT_GRAY);
#if ITALIAN || FRENCH || SPANISH
    labelText[5] = EXT_CTRL_CODE_BEGIN;
    labelText[6] = EXT_CTRL_CODE_CLEAR;
    labelText[7] = 0;
    dst = StringCopy(labelText + 8, gText_Pokemon4);
    *dst++ = CHAR_SPACE;
    srcIndex = 0;
    while (category[srcIndex] != EOS && srcIndex <= 10)
        *dst++ = category[srcIndex++];
    *dst = EOS;
    labelText[7] = (112 - GetStringWidthInMenuWindow(labelText)) / 2;
#else
#if ENGLISH
    dstIndex = 5;
    SET_CHAR(labelText, 5, EXT_CTRL_CODE_BEGIN);
    SET_CHAR(labelText, 6, EXT_CTRL_CODE_CLEAR);
    SET_CHAR(labelText, 7, dstIndex);
#endif

    //Copy category string to label
    dstIndex = 8;
    srcIndex = 0;
    while (category[srcIndex] != EOS && srcIndex <= 10)
    {
        labelText[dstIndex] = category[srcIndex];
        srcIndex++;
        dstIndex++;
    }
#if ENGLISH
    labelText[dstIndex++] = CHAR_SPACE;

    //Copy POKEMON string to label
    StringCopy(labelText + dstIndex, gText_Pokemon4);
#elif GERMAN
    labelText[dstIndex] = EOS;
    labelText[5] = EXT_CTRL_CODE_BEGIN;
    labelText[6] = EXT_CTRL_CODE_CLEAR;
    labelText[7] = (0x70 - 6 * srcIndex) >> 1;
#endif
#endif
    Menu_PrintText(
        labelText,
        sStarterLabelCoords[selection][0],
        sStarterLabelCoords[selection][1] + categoryRow);
    AddTextColorCtrlCode(labelText, TEXT_COLOR_TRANSPARENT, TEXT_COLOR_WHITE2, TEXT_COLOR_LIGHT_GRAY);

    //Copy Pokemon name to label
    AlignStringInMenuWindow(labelText + 5, gSpeciesNames[species], LANG_VAL(0x6B, 0x70, 0x70, 0x70, 0x70), LANG_VAL(1, 2, 2, 2, 2));
    Menu_PrintText(
        labelText,
        sStarterLabelCoords[selection][0],
        sStarterLabelCoords[selection][1] + (2 - categoryRow));

    labelLeft = sStarterLabelCoords[selection][0] * TILE_WIDTH + 4;
    labelRight = (sStarterLabelCoords[selection][0] + 13) * TILE_WIDTH + 4;
    labelTop = sStarterLabelCoords[selection][1] * TILE_HEIGHT;
    labelBottom = (sStarterLabelCoords[selection][1] + 4) * TILE_HEIGHT;
    REG_WIN0H = WIN_RANGE(labelLeft, labelRight);
    REG_WIN0V = WIN_RANGE(labelTop, labelBottom);
}

static void SpriteCB_Dummy(struct Sprite *sprite)
{
}

static u8 CreatePokemonFrontSprite(u16 species, u8 x, u8 y)
{
    u8 spriteId;

    DecompressPicFromTable_2(
      &gMonFrontPicTable[species],
      gMonFrontPicCoords[species].size, gMonFrontPicCoords[species].y_offset,
      gMonSpriteGfxPtrs[0], gMonSpriteGfxPtrs[1],
      species);
    LoadCompressedSpritePalette(&gMonPaletteTable[species]);
    SetMultiuseSpriteTemplateToPokemon(species, B_POSITION_OPPONENT_LEFT);
    spriteId = CreateSprite(&gMultiuseSpriteTemplate, x, y, 0);
    gSprites[spriteId].callback = SpriteCB_Dummy;
    gSprites[spriteId].oam.priority = 0;
    return spriteId;
}

//Sprite callback
static void SpriteCB_SelectionHand(struct Sprite *sprite)
{
    sprite->x = sCursorCoords[gTasks[sprite->data[0]].tStarterSelection][0];
    sprite->y = sCursorCoords[gTasks[sprite->data[0]].tStarterSelection][1];
    sprite->y2 = Sin(sprite->data[1], 8);
    sprite->data[1] = (u8)sprite->data[1] + 4;
}

//Sprite callback
static void SpriteCB_Pokeball(struct Sprite *sprite)
{
    if (gTasks[sprite->sTaskId].tStarterSelection == sprite->sBallId)
        StartSpriteAnimIfDifferent(sprite, 1);
    else
        StartSpriteAnimIfDifferent(sprite, 0);
}

//Sprite callback
static void SpriteCB_StarterPokemon(struct Sprite *sprite)
{
    //Move sprite to upper center of screen
    if (sprite->x > STARTER_PKMN_POS_X)
        sprite->x -= 4;
    if (sprite->x < STARTER_PKMN_POS_X)
        sprite->x += 4;
    if (sprite->y > STARTER_PKMN_POS_Y)
        sprite->y -= 2;
    if (sprite->y < STARTER_PKMN_POS_Y)
        sprite->y += 2;
}
