#include "global.h"
#include "constants/rgb.h"
#include "constants/battle.h"
#include "constants/characters.h"
#include "contest.h"
#include "contest_painting.h"
#include "data.h"
#include "decompress.h"
#include "ewram.h"
#include "image_processing_effects.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
static u8 sHoldState;
static u16 sMosaicVal;
static u16 sFadeCounter;
static bool8 sVarsInitialized;

u16 (*gContestMonPixels)[][32];
struct ImageProcessingContext gImageProcessingContext;
u8 sCaptionBuffer[76];
struct ContestWinner *gContestPaintingWinner;
u16 *gContestPaintingMonPalette;

static const u16 sPictureFramePalettes[][16] =
{
    INCBIN_U16("graphics/picture_frame/bg0.gbapal"),
    INCBIN_U16("graphics/picture_frame/bg1.gbapal"),
    INCBIN_U16("graphics/picture_frame/bg2.gbapal"),
    INCBIN_U16("graphics/picture_frame/bg3.gbapal"),
    INCBIN_U16("graphics/picture_frame/bg4.gbapal"),
    INCBIN_U16("graphics/picture_frame/bg5.gbapal"),
    {0},
    {0},
};
const u8 emptySpace[8 * 32] = {0};
static const u8 sPictureFrameTiles_Cool[] = INCBIN_U8("graphics/picture_frame/cool.4bpp.rl");
static const u8 sPictureFrameTiles_Beauty[] = INCBIN_U8("graphics/picture_frame/beauty.4bpp.rl");
static const u8 sPictureFrameTiles_Cute[] = INCBIN_U8("graphics/picture_frame/cute.4bpp.rl");
static const u8 sPictureFrameTiles_Smart[] = INCBIN_U8("graphics/picture_frame/smart.4bpp.rl");
static const u8 sPictureFrameTiles_Tough[] = INCBIN_U8("graphics/picture_frame/tough.4bpp.rl");
static const u8 sPictureFrameTiles_HallLobby[] = INCBIN_U8("graphics/picture_frame/lobby.4bpp.rl");
static const u8 sPictureFrameTilemap_Cool[] = INCBIN_U8("graphics/picture_frame/cool_map.bin.rl");
static const u8 sPictureFrameTilemap_Beauty[] = INCBIN_U8("graphics/picture_frame/beauty_map.bin.rl");
static const u8 sPictureFrameTilemap_Cute[] = INCBIN_U8("graphics/picture_frame/cute_map.bin.rl");
static const u8 sPictureFrameTilemap_Smart[] = INCBIN_U8("graphics/picture_frame/smart_map.bin.rl");
static const u8 sPictureFrameTilemap_Tough[] = INCBIN_U8("graphics/picture_frame/tough_map.bin.rl");
static const u8 sPictureFrameTilemap_HallLobby[] = INCBIN_U8("graphics/picture_frame/lobby_map.bin.rl");

static const u8 *const sContestCategoryNames[] =
{
    [CONTEST_CATEGORY_COOL]   = gContestCoolness,
    [CONTEST_CATEGORY_BEAUTY] = gContestBeauty,
    [CONTEST_CATEGORY_CUTE]   = gContestCuteness,
    [CONTEST_CATEGORY_SMART]  = gContestSmartness,
    [CONTEST_CATEGORY_TOUGH]  = gContestToughness,
};

static const struct LabelPair sMuseumCaptions[NUM_PAINTING_CAPTIONS * CONTEST_CATEGORIES_COUNT] =
{
    [0 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_COOL]   = {OtherText_NonstopSuperCool, OtherText_Terminator6},
    [1 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_COOL]   = {OtherText_GoodLookingPoke, OtherText_Terminator7},
    [2 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_COOL]   = {OtherText_MarvelousGreat, OtherText_Terminator8},
    [0 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_BEAUTY] = {OtherText_CenturyLastVenus, OtherText_Terminator9},
    [1 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_BEAUTY] = {OtherText_Terminator10, OtherText_DazzlingSmile},
    [2 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_BEAUTY] = {OtherText_PokeCenterIdol, OtherText_Terminator11},
    [0 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_CUTE]   = {OtherText_LovelyAndSweet, OtherText_Terminator12},
    [1 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_CUTE]   = {OtherText_ThePretty, OtherText_WinningPortrait},
    [2 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_CUTE]   = {OtherText_GiveUsWink, OtherText_Terminator13},
    [0 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_SMART]  = {OtherText_SmartnessMaestro, OtherText_Terminator15},
    [1 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_SMART]  = {OtherText_ChosenPokeAmong, OtherText_Terminator15},
    [2 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_SMART]  = {OtherText_TheExcellent, OtherText_ItsMomentOfElegance},
    [0 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_TOUGH]  = {OtherText_PowerfullyMuscular, OtherText_Terminator16},
    [1 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_TOUGH]  = {OtherText_StrongErEst, OtherText_Terminator17},
    [2 + NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_TOUGH]  = {OtherText_MightyTough, OtherText_Exclamation},
};

static const struct OamData sContestPaintingMonOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = TRUE,
    .bpp = ST_OAM_8BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const u16 sBgPalette[] = {RGB_BLACK, RGB_BLACK};

static void ShowContestPainting(void);
static void CB2_HoldContestPainting(void);
static void HoldContestPainting(void);
static void InitContestPaintingWindow(bool8 isForArtist);
static void PrintContestPaintingCaption(u8 contestType, bool8 isForArtist);
static void InitContestPaintingBg(void);
static void InitContestPaintingVars(bool8 reset);
static void VBlankCB_ContestPainting(void);
static void _InitContestMonPixels(u8 *spriteGfx, u16 *palette, u16 *destPixels);
static void CreateContestPaintingPicture(u8 contestWinnerId, bool8 isForArtist);

void SetContestWinnerForPainting(u32 contestWinnerId)
{
    // probably fakematching
    struct ContestWinner *curWinner = &gCurContestWinner;
    u8 *saveIdx = (u8*)&gCurContestWinnerSaveIdx;
    u8 *isForArtist = (u8*)&gCurContestWinnerIsForArtist;
    *curWinner = gSaveBlock1.contestWinners[contestWinnerId - 1];
	*saveIdx = contestWinnerId - 1;
	*isForArtist = FALSE;
}

void CB2_ContestPainting(void)
{
    ShowContestPainting();
}

static void ShowContestPainting(void)
{
    switch (gMain.state)
    {
    case 0:
        ScanlineEffect_Stop();
        SetVBlankCallback(NULL);
        gContestPaintingWinner = &gCurContestWinner;
        InitContestPaintingVars(TRUE);
        InitContestPaintingBg();
        gMain.state++;
        break;
    case 1:
    {
        ResetPaletteFade();
        DmaFill32Large(3, 0, (void *)(VRAM + 0x0), VRAM_SIZE, 0x1000);
        ResetSpriteData();
        gMain.state++;
        break;
    }
    case 2:
        SeedRng(gMain.vblankCounter1);
        InitKeys();
        InitContestPaintingWindow(gCurContestWinnerIsForArtist);
        gMain.state++;
        break;
    case 3:
        CreateContestPaintingPicture(gCurContestWinnerSaveIdx, gCurContestWinnerIsForArtist);
        gMain.state++;
        break;
    case 4:
        PrintContestPaintingCaption(gCurContestWinnerSaveIdx, gCurContestWinnerIsForArtist);
        LoadPalette(sBgPalette, BG_PLTT_ID(0), PLTT_SIZEOF(1));
        DmaClear32(3, PLTT, PLTT_SIZE);
        BeginFastPaletteFade(FAST_FADE_IN_FROM_BLACK);
        SetVBlankCallback(VBlankCB_ContestPainting);
        sHoldState = 0;
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_OBJ_ON;
        SetMainCallback2(CB2_HoldContestPainting);
        break;
    }
}

static void CB2_HoldContestPainting(void)
{
    HoldContestPainting();
    UpdatePaletteFade();
}

static void CB2_QuitContestPainting(void)
{
    SetMainCallback2(gMain.savedCallback);
}

static void HoldContestPainting(void)
{
    switch (sHoldState)
    {
    case 0:
        if (!gPaletteFade.active)
            sHoldState = 1;
        if (sVarsInitialized&& sFadeCounter != 0)
            sFadeCounter--;
        break;
    case 1:
        if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
        {
            sHoldState++;
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        }
        if (sVarsInitialized != 0)
            sFadeCounter = 0;
        break;
    case 2:
        if (!gPaletteFade.active)
            SetMainCallback2(CB2_QuitContestPainting);
        if (sVarsInitialized && sFadeCounter < 30)
            sFadeCounter++;
        break;
    }
}

static void InitContestPaintingWindow(bool8 isForArtist)
{
    InitMenuWindow(&gWindowTemplate_ContestPainting);
    Text_LoadWindowTemplate(&gWindowTemplate_ContestPainting);
}

static void PrintContestPaintingCaption(u8 contestType, bool8 isForArtist)
{
    u8 xPos, yPos;
    u8 *ptr;
    u8 category;

    if (isForArtist == TRUE)
        return;
    ptr = sCaptionBuffer;
    category = gContestPaintingWinner->contestCategory;
    if (contestType < MUSEUM_CONTEST_WINNERS_START)
    {
        ptr = StringCopy(ptr, sContestCategoryNames[category]);
        ptr = StringCopy(ptr, gContestText_ContestWinner);
#if ENGLISH
        ptr = StringCopy(ptr, gContestPaintingWinner->trainerName);
#elif GERMAN
        ptr = StringCopy_Nickname(ptr, gContestPaintingWinner->monName);
#endif

        // {LATIN}
        ptr[0] = EXT_CTRL_CODE_BEGIN;
        ptr[1] = EXT_CTRL_CODE_ENG;
        ptr += 2;

        ptr = StringCopy(ptr, gOtherText_Unknown1);
#if ENGLISH
        ptr = StringCopy_Nickname(ptr, gContestPaintingWinner->monName);
#elif GERMAN
        ptr = StringCopy(ptr, gContestPaintingWinner->trainerName);
#endif

        xPos = 6;
        yPos = 14;
    }
    else
    {
        ptr = StringCopy(ptr, sMuseumCaptions[category].prefix);
        ptr = StringCopy_Nickname(ptr, gContestPaintingWinner->monName);
        ptr = StringCopy(ptr, sMuseumCaptions[category].suffix);

        xPos = 3;
        yPos = 14;
    }
    Menu_PrintTextPixelCoords(sCaptionBuffer, xPos * 8 + 1, yPos * 8, 1);
}

static void InitContestPaintingBg(void)
{
    REG_DISPCNT = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_BG0CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(12) | BGCNT_MOSAIC | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(10) | BGCNT_MOSAIC | BGCNT_16COLOR | BGCNT_TXT256x256;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
}

static void InitContestPaintingVars(bool8 reset)
{
    if (reset == FALSE)
    {
        sVarsInitialized = FALSE;
        sMosaicVal = 0;
        sFadeCounter = 0;
    }
    else
    {
        sVarsInitialized = TRUE;
        sMosaicVal = 15;
        sFadeCounter = 30;
    }
}

static void ContestPaintingMosaic(void)
{
    if (sVarsInitialized == FALSE)
    {
        REG_MOSAIC = 0;
        return;
    }

    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(1) | BGCNT_SCREENBASE(10) | BGCNT_MOSAIC | BGCNT_16COLOR | BGCNT_TXT256x256;
    sMosaicVal = sFadeCounter / 2;

    REG_MOSAIC = (sMosaicVal << 12) | (sMosaicVal << 8) | (sMosaicVal << 4) | (sMosaicVal << 0);
}

static void VBlankCB_ContestPainting(void)
{
    ContestPaintingMosaic();
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void InitContestMonPixels(u16 species, bool8 backPic)
{
    const void *pal;

    pal = GetMonSpritePalFromSpeciesAndPersonality(species, gContestPaintingWinner->trainerId, gContestPaintingWinner->personality);
    LZDecompressVram(pal, gContestPaintingMonPalette);

    if (backPic == FALSE)
    {
        HandleLoadSpecialPokePic(
            &gMonFrontPicTable[species],
            gMonFrontPicCoords[species].size,
            gMonFrontPicCoords[species].y_offset,
            (void *)EWRAM,
            gMonSpriteGfx_Sprite_ptr[B_POSITION_OPPONENT_LEFT],
            species,
            (u32)gContestPaintingWinner->personality
        );
        _InitContestMonPixels((u8*)gMonSpriteGfx_Sprite_ptr[B_POSITION_OPPONENT_LEFT], (u16*)gContestPaintingMonPalette, (u16*)gContestMonPixels);
    }
    else
    {
        HandleLoadSpecialPokePic(
            &gMonBackPicTable[species],
            gMonBackPicCoords[species].size,
            gMonBackPicCoords[species].y_offset,
            (void *)EWRAM,
            gMonSpriteGfx_Sprite_ptr[B_POSITION_PLAYER_LEFT],
            species,
            (u32)gContestPaintingWinner->personality
        );
        _InitContestMonPixels((u8*)gMonSpriteGfx_Sprite_ptr[B_POSITION_PLAYER_LEFT], (u16*)gContestPaintingMonPalette, (u16*)gContestMonPixels);
    }
}

static void _InitContestMonPixels(u8 *spriteGfx, u16 *palette, u16 *destPixels)
{
    u16 tileY, tileX, pixelY, pixelX;

    /*
        Raw arithmetics are required to match this function.
        At least it's the first known way to match it. The extreme
        sensitivity of this match and Game Freak proving to not have
        been a fan of C's advanced array features, preferring to
        calculate dimensions manually (as seen in other functions),
        tell that it may have been this way in the original code.
    */
    for (tileY = 0; tileY < MON_PIC_HEIGHT / TILE_HEIGHT; tileY++)
    {
        for (tileX = 0; tileX < MON_PIC_WIDTH / TILE_WIDTH; tileX++)
        {
            for (pixelY = 0; pixelY < TILE_HEIGHT; pixelY++)
            {
                for (pixelX = 0; pixelX < TILE_WIDTH; pixelX++)
                {
                    u8 colorIndex = spriteGfx[(((tileY * (MON_PIC_WIDTH / TILE_WIDTH)) + tileX) * TILE_SIZE_4BPP) + (pixelY << 2) + (pixelX >> 1)];
                    /*
                        The shifts have to be there to match r0 and r2's order in one instruction:
                                add     r5, r2, r0
                        This also makes agbcc's expression order parsing even more super sensitive
                        and obscene when it comes to parentheses affecting regalloc regardless if
                        unnecessary, requiring tileX must be placed in the front to match, or else
                        regalloc breaks again and does this a few instructions above:
                                add     r0, r3, r7 <- regswap
                    */

                    if (pixelX & 1)
                        colorIndex /= 16;
                    else
                        colorIndex %= 16;

                    // Same order as above needs to be written here, or else this happens:
                    //         add     r0, r7, r1 <- regswap
                    if (colorIndex == 0)
                        *(u16 *)(destPixels + (((tileY * TILE_HEIGHT) + pixelY) << 6) + ((tileX * TILE_WIDTH) + pixelX)) = RGB_ALPHA;
                    else
                        *(u16 *)(destPixels + (((tileY * TILE_HEIGHT) + pixelY) << 6) + ((tileX * TILE_WIDTH) + pixelX)) =
                            palette[colorIndex];
                }
            }
        }
    }
}

static void LoadContestPaintingFrame(u8 contestWinnerId, bool8 isForArtist)
{
    u8 x, y;

    LoadPalette(sPictureFramePalettes, BG_PLTT_ID(0), sizeof(sPictureFramePalettes));
    if (isForArtist == TRUE)
    {
        switch (gContestPaintingWinner->contestCategory / NUM_PAINTING_CAPTIONS)
        {
        case CONTEST_CATEGORY_COOL:
            RLUnCompVram(sPictureFrameTiles_Cool, (void *)VRAM);
            RLUnCompWram(sPictureFrameTilemap_Cool, gContestMonPixels);
            break;
        case CONTEST_CATEGORY_BEAUTY:
            RLUnCompVram(sPictureFrameTiles_Beauty, (void *)VRAM);
            RLUnCompWram(sPictureFrameTilemap_Beauty, gContestMonPixels);
            break;
        case CONTEST_CATEGORY_CUTE:
            RLUnCompVram(sPictureFrameTiles_Cute, (void *)VRAM);
            RLUnCompWram(sPictureFrameTilemap_Cute, gContestMonPixels);
            break;
        case CONTEST_CATEGORY_SMART:
            RLUnCompVram(sPictureFrameTiles_Smart, (void *)VRAM);
            RLUnCompWram(sPictureFrameTilemap_Smart, gContestMonPixels);
            break;
        case CONTEST_CATEGORY_TOUGH:
            RLUnCompVram(sPictureFrameTiles_Tough, (void *)VRAM);
            RLUnCompWram(sPictureFrameTilemap_Tough, gContestMonPixels);
            break;
        }

#define VRAM_PICTURE_DATA(x, y) (((u16 *)(BG_SCREEN_ADDR(12)))[(y) * 32 + (x)])

        // Set the background
        for (y = 0; y < 20; y++)
        {
            for (x = 0; x < 32; x++)
                VRAM_PICTURE_DATA(x, y) = 0x1015;
        }

        // Copy the image frame
        for (y = 0; y < 10; y++)
        {
            for (x = 0; x < 18; x++)
                VRAM_PICTURE_DATA(x + 6, y + 2) = (*gContestMonPixels)[y + 2][x + 6];
        }

        // Re-set the entire top row to the first top frame part
        for (x = 0; x < 16; x++)
            VRAM_PICTURE_DATA(x + 7, 2) = (*gContestMonPixels)[2][7];

#undef VRAM_PICTURE_DATA
    }
    else if (contestWinnerId < MUSEUM_CONTEST_WINNERS_START)
    {
        RLUnCompVram(sPictureFrameTiles_HallLobby, (void *)VRAM);
        RLUnCompVram(sPictureFrameTilemap_HallLobby, (void *)(BG_SCREEN_ADDR(12)));
    }
    else
    {
        switch (gContestPaintingWinner->contestCategory / NUM_PAINTING_CAPTIONS)
        {
        case CONTEST_CATEGORY_COOL:
            RLUnCompVram(sPictureFrameTiles_Cool, (void *)VRAM);
            RLUnCompVram(sPictureFrameTilemap_Cool, (void *)(BG_SCREEN_ADDR(12)));
            break;
        case CONTEST_CATEGORY_BEAUTY:
            RLUnCompVram(sPictureFrameTiles_Beauty, (void *)VRAM);
            RLUnCompVram(sPictureFrameTilemap_Beauty, (void *)(BG_SCREEN_ADDR(12)));
            break;
        case CONTEST_CATEGORY_CUTE:
            RLUnCompVram(sPictureFrameTiles_Cute, (void *)VRAM);
            RLUnCompVram(sPictureFrameTilemap_Cute, (void *)(BG_SCREEN_ADDR(12)));
            break;
        case CONTEST_CATEGORY_SMART:
            RLUnCompVram(sPictureFrameTiles_Smart, (void *)VRAM);
            RLUnCompVram(sPictureFrameTilemap_Smart, (void *)(BG_SCREEN_ADDR(12)));
            break;
        case CONTEST_CATEGORY_TOUGH:
            RLUnCompVram(sPictureFrameTiles_Tough, (void *)VRAM);
            RLUnCompVram(sPictureFrameTilemap_Tough, (void *)(BG_SCREEN_ADDR(12)));
            break;
        }
    }
}

static void InitPaintingMonOamData(u8 contestWinnerId)
{
    gMain.oamBuffer[0] = sContestPaintingMonOamData;
    gMain.oamBuffer[0].tileNum = 0;

    if (contestWinnerId > 1)
    {
        gMain.oamBuffer[0].x = 88;
        gMain.oamBuffer[0].y = 24;
    }
    else // duplicated code branch
    {
        gMain.oamBuffer[0].x = 88;
        gMain.oamBuffer[0].y = 24;
    }
}

static u8 GetImageEffectForContestWinner(u8 contestWinnerId)
{
    u8 contestCategory;

    if (contestWinnerId < MUSEUM_CONTEST_WINNERS_START)
        contestCategory = gContestPaintingWinner->contestCategory;
    else
        contestCategory = gContestPaintingWinner->contestCategory / NUM_PAINTING_CAPTIONS;

    switch (contestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        return IMAGE_EFFECT_OUTLINE_COLORED;
    case CONTEST_CATEGORY_BEAUTY:
        return IMAGE_EFFECT_SHIMMER;
    case CONTEST_CATEGORY_CUTE:
        return IMAGE_EFFECT_POINTILLISM;
    case CONTEST_CATEGORY_SMART:
        return IMAGE_EFFECT_CHARCOAL;
    case CONTEST_CATEGORY_TOUGH:
        return IMAGE_EFFECT_GRAYSCALE_LIGHT;
    }

    return contestCategory;
}

static void AllocPaintingResources(void)
{
    gContestPaintingMonPalette = eContestPaintingBuffers.palette;
    gContestMonPixels = (void *)eContestPaintingBuffers.pixels;
}

static void DoContestPaintingImageProcessing(u8 imageEffect)
{
    gImageProcessingContext.canvasPixels = gContestMonPixels;
    gImageProcessingContext.canvasPalette = gContestPaintingMonPalette;
    gImageProcessingContext.paletteStart = 0;
    gImageProcessingContext.personality = gContestPaintingWinner->personality % 256;
    gImageProcessingContext.columnStart = 0;
    gImageProcessingContext.rowStart = 0;
    gImageProcessingContext.columnEnd = MON_PIC_WIDTH;
    gImageProcessingContext.rowEnd = MON_PIC_HEIGHT;
    gImageProcessingContext.canvasWidth = MON_PIC_WIDTH;
    gImageProcessingContext.canvasHeight = MON_PIC_HEIGHT;

    switch (imageEffect)
    {
    case IMAGE_EFFECT_CHARCOAL:
    case IMAGE_EFFECT_GRAYSCALE_LIGHT:
        gImageProcessingContext.quantizeEffect = QUANTIZE_EFFECT_GRAYSCALE;
        break;
    case IMAGE_EFFECT_OUTLINE_COLORED:
    case IMAGE_EFFECT_SHIMMER:
    case IMAGE_EFFECT_POINTILLISM:
    default:
        gImageProcessingContext.quantizeEffect = QUANTIZE_EFFECT_STANDARD_LIMITED_COLORS;
        break;
    }

    gImageProcessingContext.bgType = 2;
    gImageProcessingContext.effect = imageEffect;
    gImageProcessingContext.dest = OBJ_VRAM0;

    ApplyImageProcessingEffects(&gImageProcessingContext);
    ApplyImageProcessingQuantization(&gImageProcessingContext);
    ConvertImageProcessingToGBA(&gImageProcessingContext);

    LoadPalette(gContestPaintingMonPalette, OBJ_PLTT_ID(0), PLTT_SIZE_8BPP);
}

static void CreateContestPaintingPicture(u8 contestWinnerId, bool8 isForArtist)
{
    AllocPaintingResources();
    InitContestMonPixels(gContestPaintingWinner->species, FALSE);
    DoContestPaintingImageProcessing(GetImageEffectForContestWinner(contestWinnerId));
    InitPaintingMonOamData(contestWinnerId);
    LoadContestPaintingFrame(contestWinnerId, isForArtist);
}
