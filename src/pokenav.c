#include "global.h"
#include "task.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "pokemon_storage_system.h"
#include "pokenav.h"
#include "load_save.h"
#include "ewram.h"
#include "decompress.h"
#include "trig.h"
#include "data.h"
#include "scanline_effect.h"
#include "text.h"
#include "menu.h"
#include "landmark.h"
#include "strings.h"
#include "string_util.h"
#include "event_data.h"
#include "pokeblock.h"
#include "pokemon_summary_screen.h"
#include "link.h"
#include "sound.h"
#include "battle_setup.h"
#include "constants/songs.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "graphics.h"
#include "constants/rgb.h"

static u8 *CopyConditionMonNameGender(u8 *str, u16 listId, u8 displayMode);
static void CreateMovingBgDotsTask(void);
static void InitConditionSparkles(u8 count, bool8 allowFirstShowAll);
static void InitListItems(void);
static void InitMenuOptionGlow(void);
static bool8 LoadNewSelection_CancelToMon(void);
static bool8 LoadNewSelection_MonToCancel(void);
static bool8 LoadNewSelection_MonToMon(void);
static void LoadPokenavOptionPalettes(u8 menuType);
static void MoveListWindow(s16 delta);
static void PrintListItems(u16 topIndex, u16 printStart, u16 numItems);
static void ResetBldCnt(void);
static void ShowAllConditionSparkles(void);
static void SpriteCB_OptionSlide(struct Sprite *sprite);
static void UpdateConditionGraphMenuWindows(u16 bufferIndex);

// Static type declarations

#define RIBBONS_PER_ROW 9
#define GIFT_RIBBON_ROW (1 + (FIRST_GIFT_RIBBON / RIBBONS_PER_ROW)) // Gift ribbons start on a new row after the normal ribbons.

#define SHIFT_RIGHT_ADJUSTED(n, s) (((n) >> (s)) + (((n) >> ((s) - 1)) & 1))

// Static RAM declarations

static EWRAM_DATA u8 sRegionMapLinkLandmarkPrintState[4] = {};
static EWRAM_DATA u16 sPokenavRibbonDescriptionId = 0;

extern const u8 gTrainerEyesList_Pal[];
extern const u16 gMonRibbonListFramePal[];
extern const u8 gTrainerEyesPokeball_Gfx[];
extern const u16 gConditionSearchResultFramePal[];
extern const u8 gTrainerEyesPokeball_Pal[];
extern const u16 gPokenavListBackground_Pal[];
extern const u16 gConditionGraphData_Pal[];
extern const u32 *const gPokenavCityMaps[][2];
extern const u16 gPokenavBgDotsPal[];
extern const u8 *const gPokenavMainMenuDescriptions[];
extern const u8 *const gPokenavConditionMenuDescriptions[];
extern const u8 *const gPokenavConditionSearchDescriptions[];
extern u8 *const gPokenavTileBuffer;
extern const u8 gPokenavBgDotsTiles[];
extern const u8 gPokenavBgDotsTilemap[];
extern const u8 gPokenavDeviceBgTilemap[];
extern const u8 gPokenavDeviceBgTiles[];
extern const u16 gPokenavDeviceBgPal[];
extern void (*const gPokenavListRowPrinters[])(u16, u16);
extern const u16 gTrainerEyesRematchIcon_Tilemap[];
extern const u16 gTrainerEyesBlankRematchIcon_Tilemap[];
extern const u8 *const gTrainerEyeDescriptions[TRAINER_EYES_COUNT];
extern const u8 gRibbonIconsSmall_Gfx[];
extern const u16 gPokenavRibbonsSummary_Pal[];
extern const u16 gRibbonIconPalettes[][16];
extern const u16 gRibbonGfxData[][2];
extern const u8 *const gRibbonDescriptionPointers[][2];
extern const u8 *const gGiftRibbonDescriptionPointers[MAX_GIFT_RIBBON][2];
extern const u16 gMonFrame_Pal[];
extern const u16 gPokenavRibbonsMonFrame_Pal[];
extern const struct SpriteTemplate gMenuOptionSpriteTemplate;
extern const union AffineAnimCmd *const gAffineAnims_MenuOptionZoom[];
extern const u16 gPokenavMenuOptionBlendAlphas[];
extern const struct SpriteSheet gSpriteSheet_PokenavBlueLight;
extern const struct SpritePalette gSpritePalette_PokenavBlueLight;
extern const struct SpriteTemplate gRematchBlueLightSpriteTemplate;
extern const struct SpritePalette gLeftHeaderSpritePalettes[];
extern const struct SpriteTemplate gSubmenuLeftHeaderSpriteTemplate;
extern const struct SpriteTemplate gSubmenuLeftHeaderAltPaletteSpriteTemplate;
extern const struct SpriteTemplate gLeftHeaderSpriteTemplate;
extern const struct SpriteTemplate gTrainerEyesLeftHeaderSpriteTemplate;
extern const struct SpriteSheet gSpriteSheet_ConditionMonPic;
extern const struct SpriteTemplate gSpriteTemplate_ConditionMonPic;
extern const struct SpritePalette gSpritePalette_ConditionMonPic;
extern const struct SpriteSheet gListArrowSpriteSheets[3];
extern const struct SpritePalette gListArrowSpritePalette;
extern const struct SpriteTemplate gSpriteTemplate_RightArrow;
extern const struct SpriteTemplate gSpriteTemplate_UpDownArrow;
extern const struct SpriteSheet gSpriteSheets_ConditionSelectionIcon[4];
extern const struct SpritePalette gSpritePalettes_ConditionSelectionIcon[3];
extern const struct SpriteTemplate gSpriteTemplate_ConditionSelectionIcon;
extern const u16 gMonMarkings_Pal[];
extern const u8 gRibbonIconsBig_Gfx[];
extern const struct SpriteTemplate gSpriteTemplate_RibbonIconBig;
extern const struct SpriteSheet gSpriteSheet_ConditionSparkle;
extern const struct SpritePalette gSpritePalette_ConditionSparkle;
extern const struct SpriteTemplate gSpriteTemplate_ConditionSparkle;
extern const s16 gConditionSparkleCoords[MAX_CONDITION_SPARKLES][2];
extern const u8 gSpinningPokenav_Gfx[];
extern const struct SpritePalette gSpinningPokenavSpritePalette;
extern const struct SpriteTemplate gSpinningPokenavSpriteTemplate;
extern const struct SpritePalette gSpritePalette_TrainerEyesName;
extern const struct SpriteTemplate gSpriteTemplate_TrainerEyesName;

// .rodata

extern const u8 gConditionToLineLength[];

// .text

void ResetPokenavBgOffsets(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
}

void ResetPokenavSetupStep(void)
{
    gPokenavState->setupStep = 0;
}

void InitPokenavBackground(void)
{
    gPokenavState->setupStep = 0;
    if (!gPokenavState->isLinkActive)
    {
        while (LoadPokenavBackgroundStep())
            ;
    }
}

bool8 LoadPokenavBackgroundStep(void)
{
    switch (gPokenavState->setupStep)
    {
    case 0:
        LZ77UnCompVram(gPokenavHeader_Gfx, BG_CHAR_ADDR(3));
        break;
    case 1:
        LZ77UnCompVram(gPokenavHeader_Tilemap, BG_SCREEN_ADDR(27));
        break;
    case 2:
        LoadPalette(gPokenavHeader_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        break;
    case 3:
        InitPokenavPaletteGradient(0);
        InitPokenavPaletteGradient(1);
        InitPokenavPaletteGradient(2);
        break;
    case 4:
        gPokenavState->menuHeaderYOffset = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BG1CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(27) | BGCNT_TXT256x256;
        gPokenavState->setupStep++;
    default:
        return FALSE;
    }
    gPokenavState->setupStep++;
    return TRUE;
}

bool8 SlideMenuHeaderUp(void)
{
    bool8 retVal = TRUE;

    if (gPokenavState->menuHeaderYOffset == 32)
        return FALSE;

    gPokenavState->menuHeaderYOffset += 2;
    if (gPokenavState->menuHeaderYOffset > 31)
    {
        gPokenavState->menuHeaderYOffset = 32;
        retVal = FALSE;
    }

    REG_BG1VOFS = gPokenavState->menuHeaderYOffset;
    return retVal;
}

bool8 SlideMenuHeaderDown(void)
{
    bool8 retVal = TRUE;

    if (gPokenavState->menuHeaderYOffset == 0)
        return FALSE;

    gPokenavState->menuHeaderYOffset -= 2;
    if (gPokenavState->menuHeaderYOffset <= 0)
    {
        gPokenavState->menuHeaderYOffset = 0;
        retVal = FALSE;
    }

    REG_BG1VOFS = gPokenavState->menuHeaderYOffset;
    return retVal;
}

void PrintHelpBarText(u8 textId)
{
    u8 linkActive;

    CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 0, 0, 17, 2);

    switch (textId)
    {
    case HELPBAR_CONDITION_MON_LIST:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 17, 0, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_RIBBONS_CHECK:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_CONDITION_MON_STATUS:
        linkActive = gPokenavState->isLinkActive;
        if (!linkActive)
        {
            CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 10, 2, 10, 2);
            CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gPokenavBottomToolbar_Tilemap, linkActive, 6, 7, 2);
        }
        else
        {
            CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        }
        break;
    case HELPBAR_CONDITION_MARKINGS:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 0, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_RIBBONS_MON_LIST:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 20, 2, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_MAP_ZOOMED_IN:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 10, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 7, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_MAP_ZOOMED_OUT:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 20, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 7, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_RIBBONS_LIST:
    case HELPBAR_TRAINER_EYES_LIST:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gPokenavBottomToolbar_Tilemap, 0, 2, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    case HELPBAR_TRAINER_EYES_CHECK_PAGE:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gPokenavBottomToolbar_Tilemap, 0, 6, 7, 2);
        break;
    }
}

void InitPokenavMenuGfx(u8 menuType)
{
    gPokenavState->setupStep = 0;

    if (!gPokenavState->isLinkActive)
    {
        while (LoadPokenavMenuGfxStep(menuType))
            ;
    }
}

bool8 LoadPokenavMenuGfxStep(u8 menuType)
{
    switch (gPokenavState->setupStep)
    {
    case 0:
        ResetPokenavBgOffsets();
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokenavAndRegionMapWindowTemplate);
        break;
    case 2:
        MultistepInitMenuWindowBegin(&gPokenavAndRegionMapWindowTemplate);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
    DmaCopy16Defvars(3, gPokenavMessageBox_Gfx, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128), 0xA0);
        break;
    case 5:
        LZ77UnCompVram(gPokenavMessageBox_Tilemap, BG_SCREEN_ADDR(31));
        break;
    case 6:
    DmaCopy16Defvars(3, gPokenavBgDotsTiles, BG_CHAR_ADDR(2), TILE_SIZE_4BPP);
        break;
    case 7:
        LZ77UnCompVram(gPokenavBgDotsTilemap, BG_SCREEN_ADDR(28));
        break;
    case 8:
        LZ77UnCompVram(gPokenavDeviceBgTilemap, BG_SCREEN_ADDR(29));
        break;
    case 9:
        LZ77UnCompVram(gPokenavDeviceBgTiles, BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP(1));
        break;
    case 10:
        SetPokenavMenuPalette(menuType);
        LoadPalette(gPokenavMessageBox_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavDeviceBgPal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);
        CreateMovingBgDotsTask();
        break;
    case 11:
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x256;
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(28) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_EFFECT_NONE;

        gPokenavState->setupStep++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->setupStep++;
    return TRUE;
}

void PrintCurrentOptionDescription(u8 menuType, u8 cursorPos)
{
    u8 *tileBuffer;
    const u8 *pcText = NULL;

    switch (menuType)
    {
    case POKENAV_MENU_TYPE_MAIN:
        pcText = gPokenavMainMenuDescriptions[cursorPos];
        break;
    case POKENAV_MENU_TYPE_CONDITION:
        pcText = gPokenavConditionMenuDescriptions[cursorPos];
        break;
    case POKENAV_MENU_TYPE_CONDITION_SEARCH:
        pcText = gPokenavConditionSearchDescriptions[cursorPos];
        break;
    }

    tileBuffer = gPokenavTileBuffer;
    AlignStringInMenuWindow(&tileBuffer[0x800], pcText, 0xC0, 2);
    Menu_PrintText(&tileBuffer[0x800], 3, 17);
}

void StartPokenavPaletteTransition(u8 menuType)
{
    u16 currentIndex, targetIndex;

    if (menuType == POKENAV_MENU_TYPE_CONDITION_SEARCH)
        menuType = POKENAV_MENU_TYPE_CONDITION;

    gPokenavState->paletteGradientTarget = menuType * 30;
    currentIndex = gPokenavState->paletteGradientIndex;
    targetIndex = menuType * 30;
    if (currentIndex < targetIndex)
        gPokenavState->paletteGradientDelta = 2;
    else if (currentIndex > targetIndex)
        gPokenavState->paletteGradientDelta = -2;
    else
        gPokenavState->paletteGradientDelta = 0;
}

bool8 UpdatePokenavPaletteTransition(void)
{
    u16 *palettes;

    if (gPokenavState->paletteGradientIndex == gPokenavState->paletteGradientTarget)
    {
        return FALSE;
    }
    else
    {
        gPokenavState->paletteGradientIndex = gPokenavState->paletteGradientDelta + gPokenavState->paletteGradientIndex;

        palettes = gPokenavState->menuPaletteGradient1;
        LoadPalette(&palettes[gPokenavState->paletteGradientIndex], BG_PLTT_ID(3) + 1, PLTT_SIZEOF(2));
        return TRUE;
    }

}

void SetPokenavMenuPalette(u8 menuType)
{
    if (menuType == POKENAV_MENU_TYPE_CONDITION_SEARCH)
        menuType = POKENAV_MENU_TYPE_CONDITION;

    gPokenavState->paletteGradientIndex = menuType * 30;
    LoadPalette(&gPokenavState->menuPaletteGradient1[gPokenavState->paletteGradientIndex], BG_PLTT_ID(3) + 1, PLTT_SIZEOF(2));
}

void InitPokenavPaletteGradient(u8 stage)
{
    u16 i;
    u16 * gradient;
    const u16 *colors;

    switch (stage)
    {
    case 0:
        for (i = 0; i < 62; i++)
            gPokenavState->menuPaletteGradient1[i] = 0;
        break;
    case 1:
        gradient = gPokenavState->menuPaletteGradient1;
        colors = gPokenavBgDotsPal;
        BuildPokenavPaletteGradient(&colors[1], &colors[3], 16, 2, gradient);
        break;
    case 2:
        gradient = gPokenavState->menuPaletteGradient2;
        colors = gPokenavBgDotsPal;
        BuildPokenavPaletteGradient(&colors[3], &colors[7], 16, 2, gradient);
        break;
    }
}

void BuildPokenavPaletteGradient(const u16 *startColors, const u16 *endColors, u8 stepCount, u8 colorCount, u16 *gradient)
{
    u16 i;
    u16 j;
    u16 *output;

    for (i = 0; i < colorCount; i++)
    {
        s32 startRed = Q_24_8(GET_R(*startColors));
        s32 startGreen = Q_24_8(GET_G(*startColors));
        s32 startBlue = Q_24_8(GET_B(*startColors));
        s32 endRed = Q_24_8(GET_R(*endColors));
        s32 endGreen = Q_24_8(GET_G(*endColors));
        s32 endBlue = Q_24_8(GET_B(*endColors));
        s32 redIncrement = (endRed - startRed) / stepCount;
        s32 greenIncrement = (endGreen - startGreen) / stepCount;
        s32 blueIncrement = (endBlue - startBlue) / stepCount;
        u16 red, green, blue;

        output = gradient;
        for (j = 0; j < stepCount - 1; j++)
        {
            red = Q_24_8_TO_INT(startRed);
            green = Q_24_8_TO_INT(startGreen);
            blue = Q_24_8_TO_INT(startBlue);
            *output = RGB2(red, green, blue);
            output += colorCount;
            startRed += redIncrement;
            startGreen += greenIncrement;
            startBlue += blueIncrement;
        }
        red = Q_24_8_TO_INT(endRed);
        green = Q_24_8_TO_INT(endGreen);
        blue = Q_24_8_TO_INT(endBlue);
        *output = RGB2(red, green, blue);
        startColors++;
        endColors++;
        gradient++;
    }
}

void UpdatePokenavBg3Scroll(void)
{
    gPokenavState->bg3ScrollFrameCounter = (gPokenavState->bg3ScrollFrameCounter + 1) & 1;
    if (gPokenavState->bg3ScrollFrameCounter)
        gPokenavState->bg3ScrollOffset++;

    REG_BG3HOFS = gPokenavState->bg3ScrollOffset;
}

static void Task_MoveBgDots(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0 || (gPokenavState->bg3ScrollOffset & 0x7) != 0)
    {
        UpdatePokenavBg3Scroll();
    }
    else
    {
        u16 scrollRemainder = gPokenavState->bg3ScrollOffset & 0x7;
        gPokenavState->bg3ScrollOffset = scrollRemainder;
        gPokenavState->bg3ScrollFrameCounter = scrollRemainder;
        REG_BG3HOFS = scrollRemainder;
    }
}

static void CreateMovingBgDotsTask(void)
{
    gPokenavState->bg3ScrollOffset = 0;
    gPokenavState->bg3ScrollFrameCounter = 0;
    gPokenavState->bg3ScrollTaskId = CreateTask(Task_MoveBgDots, 80);
}

void DestroyMovingDotsBgTask(void)
{
    if (FuncIsActiveTask(Task_MoveBgDots))
        DestroyTask(gPokenavState->bg3ScrollTaskId);
}

void InitPokenavRegionMapGfx(void)
{
    gPokenavState->setupStep = 0;

    if (gPokenavState->isLinkActive == 0)
    {
        while (LoadPokenavRegionMapGfxStep() != 0)
            ;
    }
}

bool8 LoadPokenavRegionMapGfxStep(void)
{
    switch (gPokenavState->setupStep)
    {
    case 0:
        ResetPokenavBgOffsets();
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokenavAndRegionMapWindowTemplate);
        break;
    case 2:
        MultistepInitMenuWindowBegin(&gPokenavAndRegionMapWindowTemplate);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        InitRegionMapData(&gPokenavState->regionMap, gSaveBlock2.regionMapZoom ? TRUE : FALSE);
        break;
    case 6:
        if (LoadRegionMapGfx())
            return TRUE;
        break;
    case 7:
        LZ77UnCompVram(gRegionMapCityZoomTiles_Gfx, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128));
        break;
    case 8:
        LoadPalette(gRegionMapCityZoomTiles_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
        InitCityMapDecompression();
        break;
    case 9:
        if (DecompressCityMapsStep())
            return TRUE;
        break;
    case 10:
        Menu_DrawStdWindowFrame(13, 3, 29, 17);
        UpdateMapSecInfoWindow();
        break;
    case 11:
        if (!gPokenavState->regionMap.zoomed)
        {
            gPokenavState->regionMapBgY = 160;
            REG_BG0VOFS = 160;
        }
        else
        {
            gPokenavState->regionMapBgY = 256;
            REG_BG0VOFS = 0;
        }

        REG_BG0CNT = REG_BG0CNT;
        REG_BG0CNT |= BGCNT_PRIORITY(1);
        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        break;
    default:
        return FALSE;
    }

    gPokenavState->setupStep++;
    return TRUE;
}

void UpdateMapSecInfoWindow(void)
{
    bool8 someBool = FALSE;
    u16 top = 4;
    mapsec_u16_t mapSectionId;
    u8 pos;

    switch (gPokenavState->regionMap.mapSecType)
    {
    case MAPSECTYPE_NONE:
        break;
    case MAPSECTYPE_ROUTE:
    case MAPSECTYPE_BATTLE_TOWER:
        Menu_PrintTextWithLineClearing(gPokenavState->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
        top += 2;
        if (gLinkOpen == TRUE)
        {
            StartRegionMapLinkLandmarks();
            someBool = TRUE;
        }
        else
        {
            u16 i;

            for (i = 0; i < 4; i++)
            {
                const u8 *landmarkName = GetLandmarkName(
                    gPokenavState->regionMap.mapSecId,
                    gPokenavState->regionMap.posWithinMapSec,
                    i);

                if (landmarkName == NULL)
                    break;
                Menu_PrintTextWithLineClearing(landmarkName, 0x70, top * 8, 0x78, 1);
                top += 2;
            }
        }
        break;
    case MAPSECTYPE_CITY_CANFLY:
        Menu_PrintTextWithLineClearing(gPokenavState->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
        top += 2;
        mapSectionId = gPokenavState->regionMap.mapSecId;
        pos = gPokenavState->regionMap.posWithinMapSec;
        if (gPokenavState->cityMapTilemapPtrs[mapSectionId][pos] != NULL)
        {
            Menu_BlankWindowRect(14, top, 15, 15);
            Menu_BlankWindowRect(26, top, 28, 15);
            WriteRectCpu(BG_SCREEN_ADDR(31), 16, 6, (const u16 *)gPokenavState->cityMapTilemapPtrs[mapSectionId][pos], 0, 0, 10, 10, 10);
            top += 11;
        }
        break;
    case MAPSECTYPE_CITY_CANTFLY:
        Menu_PrintTextWithLineClearing(gPokenavState->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
        top += 2;
        break;
    }

    // Epic fail by the compiler at optimizing this.
    if (!someBool && top < 16)
        Menu_BlankWindowRect(14, top, 28, 15);

    if (gPokenavState->regionMap.mapSecType == MAPSECTYPE_CITY_CANFLY)
        ShowRegionMapCityBanner();
    else
        HideRegionMapCityBanner();
}

void UpdateRegionMapHelpBar(void)
{
    if (!gPokenavState->regionMap.zoomed)
        PrintHelpBarText(HELPBAR_MAP_ZOOMED_OUT);
    else
        PrintHelpBarText(HELPBAR_MAP_ZOOMED_IN);
}

bool8 UpdateRegionMapBgYForZoom(bool8 zoomOut)
{
    bool8 retVal = TRUE;
    u16 bgY = gPokenavState->regionMapBgY;

    if (zoomOut)
    {
        if (bgY > 168)
        {
            bgY = bgY - 8;
        }
        else
        {
            bgY = 160;
            retVal = FALSE;
        }
    }
    else
    {
        if (bgY < 248)
        {
            bgY = bgY + 8;
        }
        else
        {
            bgY = 256;
            retVal = FALSE;
        }
    }

    gPokenavState->regionMapBgY = bgY;
    REG_BG0VOFS = bgY & 0xFF;

    return retVal;
}

void InitCityMapDecompression(void)
{
    gPokenavState->cityMapSectionIndex = 0;
    gPokenavState->cityMapBufferIndex = 0;
    InitRegionMapCityBanner();
}

bool8 DecompressCityMapsStep(void)
{
    u16 i;
    u8 sectionIndex;
    u16 bufferIndex;

    if (gPokenavState->cityMapSectionIndex >= ARRAY_COUNT(gPokenavState->cityMapTilemapPtrs))
        return FALSE;

    sectionIndex = gPokenavState->cityMapSectionIndex;
    bufferIndex = gPokenavState->cityMapBufferIndex;
    for (i = 0; i < ARRAY_COUNT(gPokenavState->cityMapTilemapPtrs[0]); i++)
    {
        if (gPokenavCityMaps[sectionIndex][i] != 0)
        {
            LZ77UnCompVram(gPokenavCityMaps[sectionIndex][i], gPokenavState->cityZoomPics[bufferIndex]);
            gPokenavState->cityMapTilemapPtrs[sectionIndex][i] = gPokenavState->cityZoomPics[bufferIndex];
            bufferIndex++;
        }
        else
        {
            gPokenavState->cityMapTilemapPtrs[sectionIndex][i] = NULL;
        }
    }

    if (++gPokenavState->cityMapSectionIndex >= ARRAY_COUNT(gPokenavState->cityMapTilemapPtrs))
        return FALSE;

    gPokenavState->cityMapBufferIndex = bufferIndex;
    return TRUE;
}

void InitRegionMapCityBanner(void)
{
    gPokenavState->cityBannerVisible = 0;
    gPokenavState->cityBannerTileOffset = 47;
    gPokenavState->cityBannerState = 0;
    gPokenavState->cityBannerDelay = 0;
}

void ShowRegionMapCityBanner(void)
{
    gPokenavState->cityBannerVisible = 1;
    if (gPokenavState->cityBannerState == 1)
        gPokenavState->cityBannerState = 2;
}

void HideRegionMapCityBanner(void)
{
    WriteRectCpu(BG_SCREEN_ADDR(31), 14, 16, gPokenavRegionMapCityBannerBlank_Tilemap, 0, 0, 15, 1, 15);
    gPokenavState->cityBannerVisible = 0;
}

void DrawRegionMapCityBannerFrame(u8 unused)
{
    u16 visibleWidth = 60 - gPokenavState->cityBannerTileOffset;

    if (visibleWidth > 15)
        visibleWidth = 15;

    if (gPokenavState->cityBannerVisible != 0)
    {
        WriteRectCpu(BG_SCREEN_ADDR(31), 14, 16, gPokenavRegionMapCityBannerFrames_Tilemap, gPokenavState->cityBannerTileOffset, 0, visibleWidth, 1, 60);

        if (visibleWidth < 15)
        {
            u16 wrappedFrameX = visibleWidth + 14;

            WriteRectCpu(BG_SCREEN_ADDR(31), wrappedFrameX, 16, gPokenavRegionMapCityBannerFrames_Tilemap, 0, 0, (u16)(15 - visibleWidth), 1, 60);
        }
    }
}

void UpdateRegionMapCityBanner(void)
{
    u16 counter;
    u8 state = gPokenavState->cityBannerState;

    switch (state)
    {
    case 0:
        counter = ++gPokenavState->cityBannerTileOffset;

        if (counter > 59)
            gPokenavState->cityBannerTileOffset = state;

        DrawRegionMapCityBannerFrame(gPokenavState->cityBannerVisible);

        switch (gPokenavState->cityBannerTileOffset)
        {
        case 0:
        case 15:
        case 30:
        case 45:
            gPokenavState->cityBannerState = 1;
            gPokenavState->cityBannerDelay = 0;
            break;
        }
        break;
    case 1:
        counter = ++gPokenavState->cityBannerDelay;
        if (counter > 120)
        {
            gPokenavState->cityBannerDelay = 0;
            gPokenavState->cityBannerState = 0;
        }
        break;
    case 2:
        DrawRegionMapCityBannerFrame(1);
        gPokenavState->cityBannerState = 1;
        break;
    }
}

void InitConditionGraphScreen(void)
{
    gPokenavState->setupStep = 0;

    if (gPokenavState->isLinkActive == 0)
    {
        while (LoadConditionGraphScreenStep())
            ;
    }
}

bool8 LoadConditionGraphScreenStep(void)
{
    switch (gPokenavState->setupStep)
    {
    case 0:
        ResetPokenavBgOffsets();
        gPokenavState->unkD162 = 11;
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokenavConditionWindowTemplate);
        break;
    case 2:
        MultistepInitMenuWindowBegin(&gPokenavConditionWindowTemplate);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        InitPokenavMonInfoHeaderGfx();
        break;
    case 6:
        if (LoadPokenavMonInfoHeaderGfxStep(0))
            return TRUE;
        break;
    case 7:
        LZ77UnCompVram(gPokenavCondition_Gfx, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128));
        break;
    case 8:
        LZ77UnCompVram(gPokenavCondition_Tilemap, BG_SCREEN_ADDR(30));
        LoadPalette(gPokenavCondition_Pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
        break;
    case 9:
        if (gPokenavState->inSearchMode == 1)
            WriteRectCpu(BG_SCREEN_ADDR(30), 0, 5, gPokenavOptions_Tilemap, 0, 0, 9, 4, 9);
        break;
    case 10:
        LZ77UnCompVram(gGraphData_Tilemap, BG_SCREEN_ADDR(23));
        break;
    case 11:
        LoadPalette(gConditionGraphData_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
        LoadPalette(gSharedMenuPalette, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(&gPokenavCondition_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
        LoadPalette(&gPokenavCondition_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
        LoadPalette(&gPokenavCondition_Pal[15], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        ConditionGraph_InitWindow();
        break;
    case 12:
        UpdateConditionGraphMenuWindows(gPokenavState->loadId);
        break;
    case 13:
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(23) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG3;
        REG_BLDALPHA = BLDALPHA_BLEND(11, 4);
        break;
    default:
        return FALSE;
    }

    gPokenavState->setupStep++;
    return TRUE;
}

void ToggleGraphData(bool8 bg2on)
{
    if (bg2on)
        REG_DISPCNT |= DISPCNT_BG2_ON;
    else
        REG_DISPCNT &= ~DISPCNT_BG2_ON;
}

void ConditionGraph_InitWindow(void)
{
    REG_WIN0H = WIN_RANGE(0, DISPLAY_WIDTH);
    REG_WIN1H = WIN_RANGE(0, CONDITION_GRAPH_CENTER_X);
    REG_WIN0V = WIN_RANGE(CONDITION_GRAPH_TOP_Y, CONDITION_GRAPH_BOTTOM_Y);
    REG_WIN1V = WIN_RANGE(CONDITION_GRAPH_TOP_Y, CONDITION_GRAPH_BOTTOM_Y);
    REG_WININ = WININ_WIN0_ALL | WININ_WIN1_ALL;
    REG_WINOUT = (WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ) & ~WINOUT_WIN01_BG2;
}

static void UpdateConditionGraphMenuWindows(u16 bufferIndex)
{
    Menu_PrintText(gPokenavState->nameText[bufferIndex], 13, 1);

    if (gPokenavState->inSearchMode == 1)
    {
        Menu_PrintText(gPokenavState->locationText[bufferIndex], 13, 3);
        BufferConditionSearchRankText(gPokenavState->pokenavTextBuffer, gPokenavState->monData[gPokenavState->currIndex].rank);
        Menu_PrintText(gPokenavState->pokenavTextBuffer, 1, 6);
    }
}

void InitPokenavListScreen(u8 listMode)
{
    gPokenavState->loadState = 0;
    gPokenavState->listMode = listMode;

    if (gPokenavState->isLinkActive == 0)
    {
        while (LoadPokenavListScreenStep())
            ;
    }
}

bool8 LoadPokenavListScreenStep(void)
{
    const u16 *pointer;

    switch (gPokenavState->loadState)
    {
    case 0:
        ResetPokenavBgOffsets();

        gPokenavState->isRibbonsList = gPokenavState->listMode == POKENAV_LIST_RIBBONS;
        gPokenavState->unkD162 = 11;
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokenavListWindowTemplate);
        break;
    case 2:
        MultistepInitMenuWindowBegin(&gPokenavListWindowTemplate);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
        {
            return TRUE;
        }
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        LZ77UnCompVram(gPokenavListBackground_Tilemap, BG_SCREEN_ADDR(29));
        break;
    case 6:
        LZ77UnCompVram(gConditionSearchResultTiles, BG_CHAR_ADDR(2));
        break;
    case 7:
        LoadPalette(gPokenavListBackground_Pal, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavListBackground_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gTrainerEyesPokeball_Pal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);

        if (gPokenavState->listMode == POKENAV_LIST_CONDITION_SEARCH)
        {
            LoadPalette(gConditionSearchResultFramePal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = gConditionSearchResultFramePal[5];
            LoadPalette(gSharedMenuPalette, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
            LoadPalette(&gPokenavListBackground_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gPokenavListBackground_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(&gConditionSearchResultFramePal[5], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        }
        else if (gPokenavState->listMode == POKENAV_LIST_RIBBONS)
        {
            LoadPalette(gMonRibbonListFramePal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = gMonRibbonListFramePal[5];
            LoadPalette(gSharedMenuPalette, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
            LoadPalette(&gPokenavListBackground_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gPokenavListBackground_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(&gMonRibbonListFramePal[5], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        }
        else
        {
            LoadPalette(gPokenavTrainerEyesListBg_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = *(pointer = &gPokenavTrainerEyesListBg_Pal[5]);
            LoadPalette(gTrainerEyesList_Pal, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
            LoadPalette(&gPokenavListBackground_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gPokenavListBackground_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(pointer, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
            LoadPalette(pointer, BG_PLTT_ID(5) + 15, PLTT_SIZEOF(1));
        }
        break;
    case 8:
        if (gPokenavState->listMode != POKENAV_LIST_TRAINER_EYES)
        {
            WriteRectCpu(BG_SCREEN_ADDR(29), 0, 5, gPokenavListInfo_Tilemap, 0, 0, 9, 4, 9);
        }
        else
        {
            // BUG: The top tilemap has only 4 rows. The second copy overwrites the 6 extra rows read here.
            WriteRectCpu(BG_SCREEN_ADDR(29), 0, 4, gPokenavTrainerEyesListTop_Tilemap, 0, 0, 12, 10, 12);
            WriteRectCpu(BG_SCREEN_ADDR(29), 0, 8, gPokenavTrainerEyesListBottom_Tilemap, 0, 0, 12, 10, 12);
        }
        break;
    case 9:
        LZ77UnCompVram(gTrainerEyesPokeball_Gfx, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128));
        break;
    case 10:
    DmaClear16(3, BG_SCREEN_ADDR(31), BG_SCREEN_SIZE);
        break;
    case 11:
        InitListItems();
        break;
    case 12:
        if (LoadPokenavListRowsStep())
        {
            return TRUE;
        }
        break;
    case 13:
        if (gPokenavState->listMode != POKENAV_LIST_TRAINER_EYES)
        {
            PrintPokenavListIndexOrRank();
        }
        else
        {
            PrintTrainerEyesListStats(0);
            PrintTrainerEyesLocation((u8)gPokenavState->listSelectedIndex);
        }
        break;
    case 14:
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x256;
        REG_BG3VOFS = 0xF8;

        gPokenavState->listBg3YOffset = 0xF8;
        gPokenavState->listTilemapRow = 0;

        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        gPokenavState->setupStep++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

static void MoveListWindow(s16 delta)
{
    s16 tilemapRow;
    s16 listIndex;
    s16 wrappedTilemapRow;

    gPokenavState->listScrollPixelsRemaining = delta * 16;
    gPokenavState->listScrollStep = (delta == 1 || delta == -1) ? 4 : 8;
    if (delta < 0)
    {
        gPokenavState->listScrollStep *= -1;
        tilemapRow = delta * 2 + gPokenavState->listTilemapRow;
        listIndex = delta + gPokenavState->windowTopIndex;
        if (listIndex < 0)
            listIndex += gPokenavState->lastListIndex + 1;

        delta *= -1;
    }
    else
    {
        tilemapRow = gPokenavState->listTilemapRow + 16;
        listIndex = gPokenavState->lastVisibleListIndex + 1;
    }

    if (listIndex > gPokenavState->lastListIndex)
        listIndex = 0;

    wrappedTilemapRow = tilemapRow & 0x1F;
    PrintListItems(listIndex, wrappedTilemapRow, delta);
}

bool8 UpdatePokenavListScroll(void)
{
    if (!PrintPokenavListRowStep())
    {
        if (gPokenavState->listScrollPixelsRemaining == 0)
            return FALSE;

        gPokenavState->listScrollPixelsRemaining -= gPokenavState->listScrollStep;
        gPokenavState->listBg3YOffset += gPokenavState->listScrollStep;
        gPokenavState->listBg3YOffset &= 0xFF;
        REG_BG3VOFS = gPokenavState->listBg3YOffset;
        if (gPokenavState->listScrollPixelsRemaining == 0)
        {
            gPokenavState->listTilemapRow = ((8 + gPokenavState->listBg3YOffset) & 0xFF) / 8;
            return FALSE;
        }
    }

    return TRUE;
}

void PrintPokenavListIndexOrRank(void)
{
    switch (gPokenavState->listMode)
    {
    case POKENAV_LIST_CONDITION_SEARCH:
        BufferConditionSearchRankText(gPokenavState->pokenavTextBuffer, gPokenavState->monData[gPokenavState->listSelectedIndex].rank);
        break;
    case POKENAV_LIST_RIBBONS:
        BufferRibbonsMonListIndexText(gPokenavState->pokenavTextBuffer, gPokenavState->listSelectedIndex + 1);
        break;
    default:
        return;
    }

    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    Menu_PrintText(gPokenavState->pokenavTextBuffer, 1, 6);
}

void PrintTrainerEyesListStats(u8 drawStep)
{
    u32 numTrainerBattles;

    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    switch (drawStep)
    {
    case 0:
    case 1:
        MenuPrint_RightAligned(gText_NumberRegistered, 10, 9);
        if (drawStep != 0)
            break;
        // fall through
    case 2:
        ConvertIntToDecimalStringN(
            gPokenavState->pokenavTextBuffer,
            gPokenavState->lastListIndex + 1,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        MenuPrint_RightAligned(gPokenavState->pokenavTextBuffer, 10, 11);
        if (drawStep != 0)
            break;
        // fall through
    case 3:
        MenuPrint_RightAligned(gText_NumberOfBattles, 10, 13);
        if (drawStep != 0)
            break;
        // fall through
    case 4:
        numTrainerBattles = GetGameStat(GAME_STAT_TRAINER_BATTLES);
        if (numTrainerBattles > 99999)
            numTrainerBattles = 99999;

        ConvertIntToDecimalStringN(
            gPokenavState->pokenavTextBuffer,
            numTrainerBattles,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        MenuPrint_RightAligned(gPokenavState->pokenavTextBuffer, 10, 15);
        break;
    }
}

void ClearTrainerEyesListStats(void)
{
    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    Menu_EraseWindowRect(0, 9, 11, 16);
}

static void InitListItems(void)
{
    s16 visibleRowCount = (gPokenavState->lastVisibleListIndex - gPokenavState->windowTopIndex) + 1;
    if (visibleRowCount < POKENAV_LIST_ROWS)
        Menu_EraseWindowRect(12, 1, 31, 15);

    PrintListItems(gPokenavState->windowTopIndex, 0, visibleRowCount);
}

bool8 LoadPokenavListRowsStep(void)
{
    return PrintPokenavListRowStep();
}

static void PrintListItems(u16 topIndex, u16 printStart, u16 numItems)
{
    gPokenavState->printIndex = topIndex;
    gPokenavState->listTilemapRowToDraw = printStart;
    gPokenavState->listRowsToDraw = numItems;
    gPokenavState->unk8786 = 0;
}

bool8 PrintPokenavListRowStep(void)
{
    s32 wrappedListIndex;
    if (gPokenavState->listRowsToDraw == 0)
        return FALSE;
    wrappedListIndex = 0;
    while (1)
    {
        gPokenavListRowPrinters[gPokenavState->listMode](gPokenavState->printIndex, gPokenavState->listTilemapRowToDraw);
        if (--gPokenavState->listRowsToDraw == 0)
            return FALSE;
        if (++gPokenavState->printIndex > gPokenavState->lastListIndex)
            gPokenavState->printIndex = wrappedListIndex;
        gPokenavState->listTilemapRowToDraw += 2;
        gPokenavState->listTilemapRowToDraw &= 0x1F;
        break;
    }
    return TRUE;
}

void PrintPokenavMonListRow(u16 listId, u16 row)
{
    u8 displayMode = gPokenavState->isRibbonsList == 0 ? 2 : 1;
    BufferPokenavMonListRowText(gPokenavState->pokenavTextBuffer, listId, displayMode);
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    Menu_PrintText(gPokenavState->pokenavTextBuffer, 13, row);
}

void PrintTrainerEyesListRow(u16 listIndex, u16 tilemapRow)
{
    BufferTrainerEyesListRowText(gPokenavState->pokenavTextBuffer, listIndex);
    tilemapRow &= 0x1F;
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    Menu_PrintTextPixelCoords(gPokenavState->pokenavTextBuffer, 97, tilemapRow * 8, 0);
    if (listIndex < gPokenavState->numRegistered && gPokenavState->trainerEyesEntries[listIndex].rematchNo != 0)
        WriteRectCpu(BG_SCREEN_ADDR(30), 29, tilemapRow, gTrainerEyesRematchIcon_Tilemap, 0, 0, 1, 2, 1);
    else
        WriteRectCpu(BG_SCREEN_ADDR(30), 29, tilemapRow, gTrainerEyesBlankRematchIcon_Tilemap, 0, 0, 1, 2, 1);
}

void InitTrainerEyesListErase(void)
{
    gPokenavState->trainerEyesRowStep = 0;
    gPokenavState->loadState = 0;
}

bool8 EraseTrainerEyesListStep(void)
{
    int top;
    if (gPokenavState->trainerEyesRowStep > POKENAV_LIST_ROWS)
    {
        return FALSE;
    }

    if (++gPokenavState->loadState > 1)
    {
        gPokenavState->loadState = 0;
        if (gPokenavState->trainerEyesRowStep < POKENAV_LIST_ROWS)
        {
            top = (gPokenavState->listTilemapRow + (gPokenavState->trainerEyesRowStep * 2)) & 0x1F;
            if (gPokenavState->trainerEyesRowStep != gPokenavState->selectedIndexOffset)
            {
                BasicInitMenuWindow(&gPokenavListWindowTemplate);
                Menu_EraseWindowRect(12, top, 31, top + 1);
            }

            if (!gPokenavState->trainerEyesRowStep)
                ClearTrainerEyesListStats();

            gPokenavState->trainerEyesRowStep++;
            return TRUE;
        }
        else
        {
            u16 i;
            BasicInitMenuWindow(&gPokenavListWindowTemplate);
            top = (gPokenavState->listTilemapRow + 16) & 0x1F;
            for (i = 0; i < 8; i++)
            {
                Menu_EraseWindowRect(12, top, 31, top + 1);
                top = (top + 2) & 0x1F;
            }

            gPokenavState->trainerEyesRowStep++;
            return FALSE;
        }
    }
    else
    {
        return TRUE;
    }
}

void InitTrainerEyesListRestore(void)
{
    gPokenavState->trainerEyesRowStep = 0;
    gPokenavState->loadState = 0;
}

bool8 RestoreTrainerEyesListStep(void)
{
    if (gPokenavState->trainerEyesRowStep >= POKENAV_LIST_ROWS)
        return FALSE;

    if (++gPokenavState->loadState > 1)
    {
        gPokenavState->loadState = 0;
        BasicInitMenuWindow(&gPokenavListWindowTemplate);
        PrintTrainerEyesListRow(gPokenavState->windowTopIndex + gPokenavState->trainerEyesRowStep,
                    gPokenavState->listTilemapRow + gPokenavState->trainerEyesRowStep * 2);

        if ((++gPokenavState->trainerEyesRowStep) >= POKENAV_LIST_ROWS)
        {
            PrintTrainerEyesListStats(0);
            return FALSE;
        }
    }

    return TRUE;
}

void LoadTrainerEyesDescriptionLines(void)
{
    u16 i;
    int trainerEyesId;
    const u8 *curChar;

    gPokenavState->loadState = 0;
    gPokenavState->trainerEyesRowStep = 0;
    trainerEyesId = gPokenavState->trainerEyesEntries[gPokenavState->listSelectedIndex].rematchTableIdx;
    gPokenavState->trainerEyeDescriptionLines[CHECK_PAGE_STRATEGY] = gTrainerEyeDescriptions[trainerEyesId];

    // Find the start of the 3 other lines in the Trainer's Eyes description.
    curChar = gPokenavState->trainerEyeDescriptionLines[CHECK_PAGE_STRATEGY];
    for (i = 0; i < CHECK_PAGE_ENTRY_COUNT - 1; i++)
    {
        while (*curChar != EOS)
            curChar++;
        gPokenavState->trainerEyeDescriptionLines[i + 1] = ++curChar;
    }
}

enum {
    CHECK_PAGE_ROW_STRATEGY_TITLE,
    CHECK_PAGE_ROW_STRATEGY,
    CHECK_PAGE_ROW_POKEMON_TITLE,
    CHECK_PAGE_ROW_POKEMON,
    CHECK_PAGE_ROW_INTRO_TITLE,
    CHECK_PAGE_ROW_INTRO_1,
    CHECK_PAGE_ROW_INTRO_2,
    CHECK_PAGE_ROW_COUNT,
};

bool8 PrintTrainerEyesDescriptionStep(void)
{
    u32 tilemapRow;

    if (gPokenavState->trainerEyesRowStep == CHECK_PAGE_ROW_COUNT)
        return FALSE;
    if (++gPokenavState->loadState < 2)
        return TRUE;
    gPokenavState->loadState = 0;
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    tilemapRow = (gPokenavState->listTilemapRow + 2 + gPokenavState->trainerEyesRowStep * 2) & 0x1F;
    do
    {
        switch (gPokenavState->trainerEyesRowStep)
        {
        default:
            return FALSE;
        case CHECK_PAGE_ROW_STRATEGY_TITLE:
            Menu_PrintTextPixelCoords(gText_PokenavTrainersEyes_Strategy, 0x61, tilemapRow * 8, 0);
            break;
        case CHECK_PAGE_ROW_STRATEGY:
            AlignStringInMenuWindow(gPokenavState->pokenavTextBuffer, gPokenavState->trainerEyeDescriptionLines[CHECK_PAGE_STRATEGY], 0x88, 0);
            Menu_PrintTextPixelCoords(gPokenavState->pokenavTextBuffer, 0x61, tilemapRow * 8, 0);
            break;
        case CHECK_PAGE_ROW_POKEMON_TITLE:
            Menu_PrintTextPixelCoords(gText_PokenavTrainersEyes_TrainerPokemon, 0x61, tilemapRow * 8, 0);
            break;
        case CHECK_PAGE_ROW_POKEMON:
            AlignStringInMenuWindow(gPokenavState->pokenavTextBuffer, gPokenavState->trainerEyeDescriptionLines[CHECK_PAGE_POKEMON], 0x88, 0);
            Menu_PrintTextPixelCoords(gPokenavState->pokenavTextBuffer, 0x61, tilemapRow * 8, 0);
            break;
        case CHECK_PAGE_ROW_INTRO_TITLE:
            Menu_PrintTextPixelCoords(gText_PokenavTrainersEyes_SelfIntroduction, 0x61, tilemapRow * 8, 0);
            break;
        case CHECK_PAGE_ROW_INTRO_1:
            AlignStringInMenuWindow(gPokenavState->pokenavTextBuffer, gPokenavState->trainerEyeDescriptionLines[CHECK_PAGE_INTRO_1], 0x88, 0);
            Menu_PrintTextPixelCoords(gPokenavState->pokenavTextBuffer, 0x61, tilemapRow * 8, 0);
            break;
        case CHECK_PAGE_ROW_INTRO_2:
            AlignStringInMenuWindow(gPokenavState->pokenavTextBuffer, gPokenavState->trainerEyeDescriptionLines[CHECK_PAGE_INTRO_2], 0x88, 0);
            Menu_PrintTextPixelCoords(gPokenavState->pokenavTextBuffer, 0x61, tilemapRow * 8, 0);
            return FALSE;
        }
    } while (0);
    gPokenavState->trainerEyesRowStep++;
    return TRUE;
}

void InitTrainerEyesDescriptionErase(void)
{
    gPokenavState->loadState = 0;
    gPokenavState->trainerEyesRowStep = 0;
    StringFill(gPokenavState->pokenavTextBuffer, CHAR_SPACE, 16);
}

bool8 EraseTrainerEyesDescriptionStep(void)
{
    int top;
    if (gPokenavState->trainerEyesRowStep >= CHECK_PAGE_ROW_COUNT)
        return FALSE;

    if (++gPokenavState->loadState > 1)
    {
        gPokenavState->loadState = 0;
        top = (gPokenavState->listTilemapRow + 2 + gPokenavState->trainerEyesRowStep * 2) & 0x1F;
        BasicInitMenuWindow(&gPokenavListWindowTemplate);
        Menu_EraseWindowRect(12, top, 31, top + 1);
        gPokenavState->trainerEyesRowStep++;
    }

    return TRUE;
}

void BeginTrainerEyesDetailEnterScroll(void)
{
    s16 rowsToScroll = gPokenavState->selectedIndexOffset;
    gPokenavState->listScrollPixelsRemaining = rowsToScroll * 16;
    gPokenavState->listScrollStep = rowsToScroll == 1 ? 4 : 8;
}

void BeginTrainerEyesDetailExitScroll(void)
{
    s16 rowsToScroll = gPokenavState->selectedIndexOffset * -1;
    gPokenavState->listScrollPixelsRemaining = rowsToScroll * 16;
    gPokenavState->listScrollStep = rowsToScroll == -1 ? -4 : -8;
}

bool8 UpdateTrainerEyesDetailScroll(void)
{
    return UpdatePokenavListScroll();
}

void PrintTrainerEyesLocation(u8 listIndex)
{
    GetMapName(gPokenavState->pokenavTextBuffer, gPokenavState->trainerEyesEntries[listIndex].regionMapSectionId, 0);
    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    TruncateTrainerEyesLocationAtControlCode(gPokenavState->pokenavTextBuffer);
    AlignStringInMenuWindow(gPokenavState->trainerEyesLocationTextBuffer, gPokenavState->pokenavTextBuffer, 88, 2);
    Menu_PrintText(gPokenavState->trainerEyesLocationTextBuffer, 0, 5);
}

void RedrawSelectedTrainerEyesListRow(void)
{
    PrintTrainerEyesListRow(gPokenavState->listSelectedIndex, gPokenavState->listTilemapRow);
}

bool8 LoadRibbonsSummaryScreenStep(void)
{
    switch (gPokenavState->setupStep)
    {
    case 0:
        ResetPokenavBgOffsets();
        gPokenavState->unkD162 = 11;
        break;
    case 1:
        Text_LoadWindowTemplate(&gPokenavRibbonsSummaryWindowTemplate);
        break;
    case 2:
        MultistepInitMenuWindowBegin(&gPokenavRibbonsSummaryWindowTemplate);
        break;
    case 3:
        if (!MultistepInitMenuWindowContinue())
            return TRUE;
        break;
    case 4:
        Menu_EraseScreen();
        break;
    case 5:
        InitPokenavMonInfoHeaderGfx();
        break;
    case 6:
        if (LoadPokenavMonInfoHeaderGfxStep(1))
            return TRUE;
        break;
    case 7:
        LZ77UnCompWram(gPokenavRibbonsSummaryBg_Tilemap, gPokenavState->ribbonsSummaryTilemap);
        break;
    case 8:
        DrawMonRibbonIcons();
        break;
    case 9:
        CopyRibbonsSummaryTilemapToVram();
        break;
    case 10:
        LZ77UnCompVram(gPokenavRibbonsSummaryBg_Gfx, BG_CHAR_ADDR(2));
        break;
    case 11:
        LZ77UnCompVram(gRibbonIconsSmall_Gfx, BG_CHAR_ADDR(2) + TILE_OFFSET_4BPP(16));
        break;
    case 12:
        LoadPalette(gPokenavRibbonsSummaryBg_Pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavRibbonsSummary_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gRibbonIconPalettes[0], BG_PLTT_ID(3), 5 * PLTT_SIZE_4BPP);
        LoadPalette(gSharedMenuPalette, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavRibbonsSummary_Pal + 0xF, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        break;
    case 13:
        PrintRibbonsSummaryMonInfo();
        break;
    case 14:
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(23) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        gPokenavState->setupStep++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->setupStep++;
    return TRUE;
}

void DrawMonRibbonIcons(void)
{
    u16 i;
    u16 offset;
    u8 ribbonId, palNum, tileNum;
    u8 numNormalRibbons;

    offset = 0x8B;
    numNormalRibbons = gPokenavState->ribbonCount - gPokenavState->numGiftRibbons;

    for (i = 0; i < 8; i++)
    CpuFill16(0x2000, &gPokenavState->ribbonsSummaryTilemap[offset + i * 32], 0x24);

    for (i = 0; i < numNormalRibbons; i++)
    {
        ribbonId = gPokenavState->ribbonIds[i];
        palNum = gRibbonGfxData[ribbonId][RIBBON_PAL_NUM_OFFSET] + 3;
        tileNum = gRibbonGfxData[ribbonId][RIBBON_TILE_NUM_OFFSET] * 2 + 0x10;
        gPokenavState->ribbonsSummaryTilemap[offset] = (palNum << 12) | tileNum;
        gPokenavState->ribbonsSummaryTilemap[offset + 1] = ((palNum << 12) | 0x400) | tileNum;
        gPokenavState->ribbonsSummaryTilemap[offset + 0x20] = (palNum << 12) | (tileNum + 1);
        gPokenavState->ribbonsSummaryTilemap[offset + 0x21] = (palNum << 12) | 0x400 | (tileNum + 1);

        if ((i + 1) % RIBBONS_PER_ROW == 0)
            offset += 0x30;
        else
            offset += 2;
    }

    offset = 0x14B;
    for (i = 0; i < gPokenavState->numGiftRibbons; i++)
    {
        ribbonId = gPokenavState->ribbonIds[numNormalRibbons + i];
        palNum = gRibbonGfxData[ribbonId][RIBBON_PAL_NUM_OFFSET] + 3;
        tileNum = gRibbonGfxData[ribbonId][RIBBON_TILE_NUM_OFFSET] * 2 + 0x10;
        gPokenavState->ribbonsSummaryTilemap[offset] = (palNum << 12) | tileNum;
        gPokenavState->ribbonsSummaryTilemap[offset + 1] = ((palNum << 12) | 0x400) | tileNum;
        gPokenavState->ribbonsSummaryTilemap[offset + 0x20] = (palNum << 12) | (tileNum + 1);
        gPokenavState->ribbonsSummaryTilemap[offset + 0x21] = (palNum << 12) | 0x400 | (tileNum + 1);

        offset += 2;
    }
}

void CopyRibbonsSummaryTilemapToVram(void)
{
    u16 *src = gPokenavState->ribbonsSummaryTilemap;
    u16 *dest = (u16 *)BG_SCREEN_ADDR(23);
    DmaCopy32(3, src, dest, 0x500);
    gPlttBufferUnfaded[0] = *(gPokenavRibbonsSummaryBg_Pal + 14);
}

void PrintRibbonsSummaryMonInfo(void)
{
    Menu_PrintText(gPokenavState->nameText[0], 13, 1);
    BufferRibbonsMonListIndexText(gPokenavState->pokenavTextBuffer, gPokenavState->listSelectedIndex + 1);
    Menu_PrintText(gPokenavState->pokenavTextBuffer, 1, 5);
}

void ClearRibbonsSummaryDescription(void)
{
    Menu_EraseWindowRect(12, 13, 27, 16);
}

void PrintRibbonNameAndDescription(void)
{
    u8 *tileBuffer1 = &gPokenavTileBuffer[0x800];
    u8 *tileBuffer2 = &gPokenavTileBuffer[0xA98];

    if (gPokenavState->ribbonCursorRow < GIFT_RIBBON_ROW)
    {
        sPokenavRibbonDescriptionId = gPokenavState->ribbonCursorRow * RIBBONS_PER_ROW + gPokenavState->ribbonCursorCol;
        sPokenavRibbonDescriptionId = gPokenavState->ribbonIds[sPokenavRibbonDescriptionId];
        AlignStringInMenuWindow(tileBuffer1, gRibbonDescriptionPointers[sPokenavRibbonDescriptionId][0], 128, 0);
        AlignStringInMenuWindow(tileBuffer2, gRibbonDescriptionPointers[sPokenavRibbonDescriptionId][1], 128, 0);
    }
    else
    {
        sPokenavRibbonDescriptionId = gPokenavState->ribbonCount - gPokenavState->numGiftRibbons;
        sPokenavRibbonDescriptionId = gPokenavState->ribbonIds[sPokenavRibbonDescriptionId + gPokenavState->ribbonCursorCol];

        sPokenavRibbonDescriptionId = gSaveBlock1.giftRibbons[sPokenavRibbonDescriptionId - FIRST_GIFT_RIBBON];
        if (sPokenavRibbonDescriptionId)
        {
            sPokenavRibbonDescriptionId--;
            AlignStringInMenuWindow(tileBuffer1, gGiftRibbonDescriptionPointers[sPokenavRibbonDescriptionId][0], 128, 0);
            AlignStringInMenuWindow(tileBuffer2, gGiftRibbonDescriptionPointers[sPokenavRibbonDescriptionId][1], 128, 0);
        }
        else
        {
            AlignStringInMenuWindow(tileBuffer1, gText_EmptyString, 128, 0);
            AlignStringInMenuWindow(tileBuffer2, gText_EmptyString, 128, 0);
        }
    }

    Menu_PrintText(tileBuffer1, 12, 13);
    Menu_PrintText(tileBuffer2, 12, 15);
}

void PrintCurrentMonRibbonCount(void)
{
    u8 *buffer;
    Menu_EraseWindowRect(12, 13, 27, 16);
    buffer = StringCopy(gPokenavState->pokenavTextBuffer, gText_Ribbons);
    buffer[0] = CHAR_SPACE;
    buffer++;
    buffer = ConvertIntToDecimalStringN(
        buffer,
        gPokenavState->monData[gPokenavState->currIndex].data,
        STR_CONV_MODE_LEFT_ALIGN,
        2);
    buffer[0] = EOS;
    Menu_PrintText(gPokenavState->pokenavTextBuffer, 12, 13);
}

void InitPokenavMonInfoHeaderGfx(void)
{
    gPokenavState->monInfoHeaderGfxStep = 0;
}

bool8 LoadPokenavMonInfoHeaderGfxStep(u8 forRibbons)
{
    switch (gPokenavState->monInfoHeaderGfxStep)
    {
    case 0:
        break;
    case 1:
        LZ77UnCompVram(gMonFrame_Tilemap, BG_SCREEN_ADDR(29));
        break;
    case 2:
        DmaCopy16Defvars(3, gMonFrame_Gfx, BG_CHAR_ADDR(3) + TILE_OFFSET_4BPP(256), 0xE0);
        break;
    case 3:
        if (!forRibbons)
            LoadPalette(gMonFrame_Pal, BG_PLTT_ID(13), PLTT_SIZE_4BPP);
        else
            LoadPalette(gPokenavRibbonsMonFrame_Pal, BG_PLTT_ID(13), PLTT_SIZE_4BPP);

        gPokenavState->monTransitionX = -80;
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        gPokenavState->monInfoHeaderGfxStep++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->monInfoHeaderGfxStep++;
    return TRUE;
}

bool8 MoveConditionMonOnscreen(void)
{
    gPokenavState->monTransitionX += 0x10;
    if (gPokenavState->monTransitionX > 0)
        gPokenavState->monTransitionX = 0;

    return gPokenavState->monTransitionX != 0;
}

bool8 MoveConditionMonOffscreen(void)
{
    gPokenavState->monTransitionX -= 0x10;
    if (gPokenavState->monTransitionX < -0x50)
        gPokenavState->monTransitionX = -0x50;

    return gPokenavState->monTransitionX != -0x50;
}

bool8 LoadUsePokeblockMenuGfx(void)
{
    switch (gPokenavState->setupStep)
    {
    case 0:
        ResetPokenavBgOffsets();
        gPokenavState->unkD162 = 2;
        break;
    case 1:
        InitPokenavMonInfoHeaderGfx();
        break;
    case 2:
        if (LoadPokenavMonInfoHeaderGfxStep(0))
            return TRUE;
        break;
    case 3:
        LZ77UnCompVram(gPokenavCondition_Gfx, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128));
        break;
    case 4:
        LZ77UnCompVram(gPokenavCondition_Tilemap, BG_SCREEN_ADDR(30));
        LoadPalette(gPokenavCondition_Pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
        break;
    case 5:
        WriteRectCpu(BG_SCREEN_ADDR(30), 0, 13, gUsePokeblockNatureWin_Tilemap, 0, 0, 12, 4, 12);
        break;
    case 6:
        LZ77UnCompVram(gGraphData_Tilemap, BG_SCREEN_ADDR(23));
        break;
    case 7:
        LoadPalette(gConditionGraphData_Pal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
        LoadPalette(gSharedMenuPalette, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(&gPokenavCondition_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
        LoadPalette(&gPokenavCondition_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
        LoadPalette(&gPokenavCondition_Pal[15], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        ConditionGraph_InitWindow();
        break;
    case 8:
        UpdateConditionGraphMenuWindows(gPokenavState->loadId);
        break;
    case 9:
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(23) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_BG3;
        REG_BLDALPHA = BLDALPHA_BLEND(11, 4);
        break;
    default:
        return FALSE;
    }

    gPokenavState->setupStep++;
    return TRUE;
}

void PrintPokeblockMonNature(void)
{
    u8 *buffer = gPokenavState->pokenavTextBuffer;
    if (gPokenavState->monData[gPokenavState->currIndex].hasMon)
    {
        u8 nature = GetNature(&gPlayerParty[GetPartyIdFromSelectionId_(gPokenavState->currIndex)]);
        buffer = StringCopy(buffer, gText_NatureSlash);
        AlignStringInMenuWindow(buffer, gNatureNamePointers[nature], 87, 0);
    }
    else
    {
        AlignStringInMenuWindow(buffer, gText_EmptyString, 87, 0);
    }

    Menu_PrintTextPixelCoords(gPokenavState->pokenavTextBuffer, 1, 112, 1);
}

void TruncateTrainerEyesLocationAtControlCode(u8 *text)
{
#if SPANISH
    u8 *start = text;
#endif
    while (text[0] != EOS)
    {
        if (text[0] == EXT_CTRL_CODE_BEGIN && text[1] == CHAR_SPACE)
        {
#if SPANISH
            u8 *src = text + 2;
            text = start;
            while (*src != EOS)
                *text++ = *src++;
#endif
            text[0] = EOS;
            break;
        }

        text++;
    }
}

void PrintLandmarkNames(void)
{
    u8 *printState = sRegionMapLinkLandmarkPrintState;
    if (printState[0] == 1)
    {
        const u8 *landmarkName = GetLandmarkName(
            gPokenavState->regionMap.mapSecId,
            gPokenavState->regionMap.posWithinMapSec,
            printState[1]);

        if (landmarkName)
        {
            do
            {
                Menu_PrintTextWithLineClearing(landmarkName, 0x70, 4 * (printState[1] * 4 + 12), 0x78, 1);
            } while (0);
            if (++printState[1] != 4)
                return;
        }

        Menu_BlankWindowRect(14, printState[1] * 2 + 6, 28, 15);
        printState[0] = 0;
    }
}

void StopRegionMapLinkLandmarks(void)
{
    sRegionMapLinkLandmarkPrintState[0] = 0;
}

void StartRegionMapLinkLandmarks(void)
{
    sRegionMapLinkLandmarkPrintState[0] = 1;
    sRegionMapLinkLandmarkPrintState[1] = 0;
}

void InitPokenavMenuOptionGfx(void)
{
    gPokenavState->loadState = 0;
    if (gPokenavState->isLinkActive == 0)
        while (LoadPokenavMenuOptionGfxStep());
}

bool8 LoadPokenavMenuOptionGfxStep(void)
{
    u16 i, j;

    switch (gPokenavState->loadState)
    {
    case 0:
        for (i = 0; i < ARRAY_COUNT(gPokenavState->iconSprites); i++)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[i]); j++)
                gPokenavState->iconSprites[i][j] = NULL;
        }

        gPokenavState->menuOptionBlendMode = 0;
        break;
    case 1:
        LZ77UnCompWram(gPokenavOptions_Gfx, gPokenavState->menuOptionsGfx);
        break;
    case 2:
        LZ77UnCompWram(gPokenavConditionMenu_Gfx, gPokenavState->conditionMenuGfx);
        break;
    case 3:
        LZ77UnCompWram(gPokenavConditionSearch_Gfx, gPokenavState->conditionSearchGfx);
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

void InitPokenavMenuOptionSprites(u8 menuType)
{
    gPokenavState->loadState = 0;
    if (gPokenavState->isLinkActive == 0)
        while (CreateMenuOptionSprites(menuType));
}

#define sOptionId         data[0]
#define sSubspriteId      data[1]
#define sSlideEndX        data[2]
#define sExitEndX         data[3]
#define sZoomSpeed        data[4]
#define sZoomDistanceLeft data[5]

bool8 CreateMenuOptionSprites(u8 menuType)
{
    u16 animNum;
    u16 topOffset;
    u16 deltaY;
    u16 middle;
    u8 spriteId;

    switch (gPokenavState->loadState)
    {
    case 0:
    {
        LoadMenuOptionSpriteSheet(menuType);
        break;
    }
    case 1:
    {
        LoadPokenavOptionPalettes(menuType);
        break;
    }
    case 2:
    {
        u16 i, j;

        switch (menuType)
        {
        case POKENAV_MENU_TYPE_MAIN:
            topOffset = 42;
            deltaY = 20;
            gPokenavState->menuOptionRowCount = POKENAV_MENUITEM_MAIN_COUNT;
            break;
        case POKENAV_MENU_TYPE_CONDITION:
            topOffset = 56;
            deltaY = 20;
            gPokenavState->menuOptionRowCount = POKENAV_MENUITEM_CONDITION_COUNT;
            break;
        case POKENAV_MENU_TYPE_CONDITION_SEARCH:
            topOffset = 40;
            deltaY = 16;
            gPokenavState->menuOptionRowCount = POKENAV_MENUITEM_CONDITION_SEARCH_COUNT;
            break;
        default:
            return FALSE;
        }

        animNum = 0;
        for (i = 0; i < gPokenavState->menuOptionRowCount; i++)
        {
            middle = (deltaY * i) + topOffset - 8;
            gPokenavState->menuOptionWin0V[i] = WIN_RANGE(middle, middle + 0x11);
            if (menuType == POKENAV_MENU_TYPE_MAIN)
            {
                if (gPokenavState->mainMenuItemIds[i] == 0)
                {
                    for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
                        gPokenavState->iconSprites[i][j] = NULL;
                    continue;
                }
                else
                {
                    animNum = (gPokenavState->mainMenuItemIds[i] - 1) * 4;
                }
            }

            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
            {
                spriteId = CreateSprite(&gMenuOptionSpriteTemplate, j * 32 + 256, (deltaY * i) + topOffset, 0);
                if (spriteId == MAX_SPRITES)
                    return FALSE;
                gPokenavState->iconSprites[i][j] = &gSprites[spriteId];
                gPokenavState->iconSprites[i][j]->sOptionId = i;
                gPokenavState->iconSprites[i][j]->sSubspriteId = j;
                gPokenavState->iconSprites[i][j]->sSlideEndX = j * 32 + 152;
                gPokenavState->iconSprites[i][j]->sExitEndX = j * 32 + 256;
                StartSpriteAnim(gPokenavState->iconSprites[i][j], animNum++);

                if ((menuType == POKENAV_MENU_TYPE_CONDITION_SEARCH || menuType == POKENAV_MENU_TYPE_MAIN) && i > 2)
                {
                    gPokenavState->iconSprites[i][j]->oam.paletteNum = IndexOfSpritePaletteTag(PALTAG_OPTIONS_ALT);
                }
            }
        }
    }
        break;
    default:
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

void StartOptionAnimations_Enter(void)
{
    u16 i, j;
    for (i = 0; i < gPokenavState->menuOptionRowCount; i++)
    {
        for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
        {
            if (gPokenavState->iconSprites[i][j])
                gPokenavState->iconSprites[i][j]->callback = SpriteCB_OptionSlide;
        }
    }

    PlaySE(SE_WIN_OPEN);
}

bool8 UpdateMenuOptionEntryHighlight(void)
{
    if (AreMenuOptionSpriteOffsetsAtRest())
    {
        InitMenuOptionGlow();
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

bool8 AreMenuOptionSpritesMoving(void)
{
    return !AreMenuOptionSpriteOffsetsAtRest();
}

void StartOptionAnimations_Exit(void)
{
    u16 i, j;

    gPokenavState->menuOptionExitStep = 0;
    StopMenuOptionHighlight();
    for (i = 0; i < gPokenavState->menuOptionRowCount; i++)
    {
        if (i != gPokenavState->cursorPos)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
            {
                if (gPokenavState->iconSprites[i][j])
                    gPokenavState->iconSprites[i][j]->callback = SpriteCB_MenuOptionExit;
            }
        }
    }
}

bool8 UpdateMenuOptionSpritesSlideOut(void)
{
    u16 j;

    switch (gPokenavState->menuOptionExitStep)
    {
    case 0:
        if (AreOtherMenuOptionSpritesGone())
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
            {
                struct Sprite *sprite = gPokenavState->iconSprites[gPokenavState->cursorPos][j];
                sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                sprite->affineAnims = gAffineAnims_MenuOptionZoom;
                InitSpriteAffineAnim(sprite);
                sprite->sZoomSpeed = j * 4 - 6;
                sprite->sZoomSpeed /= 2;
                sprite->sZoomDistanceLeft = sprite->sZoomSpeed * 8;
                sprite->callback = SpriteCB_MenuOptionExit;
            }

            StartSelectedMenuOptionFadeOut();
            gPokenavState->menuOptionExitStep++;
        }
        break;
    case 1:
        if (AreSelectedMenuOptionSpritesGone())
        {
            ResetBldCnt();
            FreeSpriteTilesByTag(GFXTAG_OPTIONS);
            FreeSpritePaletteByTag(PALTAG_OPTIONS_DEFAULT);
            FreeSpritePaletteByTag(PALTAG_OPTIONS_ALT);
            return FALSE;
        }
        break;
    }

    return TRUE;
}

void UpdateMenuOptionBlendRegisters(void)
{
    if (gPokenavState->menuOptionBlendMode == 1)
    {
        REG_WIN0V = gPokenavState->menuOptionWin0V[gPokenavState->cursorPos];
        REG_BLDY = gSineTable[gPokenavState->menuOptionBlendFrame] >> 5;
        gPokenavState->menuOptionBlendFrame += 3;
        gPokenavState->menuOptionBlendFrame &= 0x7F;
    }
    else if (gPokenavState->menuOptionBlendMode == 2)
    {
        REG_BLDALPHA = gPokenavMenuOptionBlendAlphas[gPokenavState->menuOptionBlendFrame];
        if (gPokenavState->menuOptionBlendFrame < 15)
            gPokenavState->menuOptionBlendFrame++;
    }
}

void ResetMenuOptionBlendOnPokenavExit(void)
{
    StopMenuOptionHighlight();
}

void EnableMenuOptionHighlightWindow(void)
{
    REG_WIN0H = WIN_RANGE(119, DISPLAY_WIDTH);
    REG_WIN0V = gPokenavState->menuOptionWin0V[gPokenavState->cursorPos];
    REG_WININ = WININ_WIN0_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
    REG_DISPCNT |= DISPCNT_WIN0_ON;
}

void DisableMenuOptionHighlightWindow(void)
{
    REG_DISPCNT &= ~DISPCNT_WIN0_ON;
}

static void InitMenuOptionGlow(void)
{
    if (!gPokenavState->menuOptionBlendMode)
    {
        gPokenavState->menuOptionBlendMode = 1;
        gPokenavState->menuOptionBlendFrame = 0;
        REG_BLDCNT = BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_LIGHTEN;
        REG_BLDY = 0;
        EnableMenuOptionHighlightWindow();
    }
}

void StopMenuOptionHighlight(void)
{
    gPokenavState->menuOptionBlendMode = 0;
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
    DisableMenuOptionHighlightWindow();
}

void StartSelectedMenuOptionFadeOut(void)
{
    u16 j;

    if (!gPokenavState->menuOptionBlendMode)
    {
        DisableMenuOptionHighlightWindow();
        for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
        {
            struct Sprite *sprite = gPokenavState->iconSprites[gPokenavState->cursorPos][j];
            sprite->oam.objMode = ST_OAM_OBJ_BLEND;
        }

        gPokenavState->menuOptionBlendMode = 2;
        gPokenavState->menuOptionBlendFrame = 0;
        REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        REG_BLDALPHA = BLDALPHA_BLEND(16, 0);
    }
}

static void ResetBldCnt(void)
{
    gPokenavState->menuOptionBlendMode = 0;
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
}

static void SpriteCB_OptionSlide(struct Sprite *sprite)
{
    sprite->x -= 8;
    if (sprite->x <= sprite->sSlideEndX)
    {
        sprite->x = sprite->sSlideEndX;
        sprite->callback = SpriteCB_UpdateMenuOptionSelectionOffset;
    }
}

void SpriteCB_MenuOptionExit(struct Sprite *sprite)
{
    if (sprite->sOptionId == gPokenavState->cursorPos)
    {
        if (sprite->sZoomDistanceLeft)
        {
            sprite->x += sprite->sZoomSpeed;
            sprite->sZoomDistanceLeft -= sprite->sZoomSpeed;
        }

        if (sprite->affineAnimEnded)
            DestroyMenuOptionSprite(sprite);
    }
    else
    {
        sprite->x += 8;
        if (sprite->x >= sprite->sExitEndX)
            DestroyMenuOptionSprite(sprite);
    }
}

void SpriteCB_UpdateMenuOptionSelectionOffset(struct Sprite *sprite)
{
    if (sprite->sOptionId == gPokenavState->cursorPos)
    {
        if (sprite->x2 > -16)
            sprite->x2 -= 4;
    }
    else
    {
        if (sprite->x2 < 0)
            sprite->x2 += 4;
    }
}

bool8 AreMenuOptionSpriteOffsetsAtRest(void)
{
    u16 i, j;

    for (i = 0; i < gPokenavState->menuItemCount; i++)
    {
        for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
        {
            struct Sprite *sprite = gPokenavState->iconSprites[i][j];
            if (!sprite)
                return TRUE;

            if (sprite->x2 != 0 && sprite->x2 != -16)
                return FALSE;
        }
    }

    return TRUE;
}

bool8 AreOtherMenuOptionSpritesGone(void)
{
    u16 i, j;

    for (i = 0; i < gPokenavState->menuOptionRowCount; i++)
    {
        if (i != gPokenavState->cursorPos)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
            {
                struct Sprite *sprite = gPokenavState->iconSprites[i][j];
                if (sprite)
                    return FALSE;
            }
        }
    }

    return TRUE;
}

bool8 AreSelectedMenuOptionSpritesGone(void)
{
    u16 j;

    for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
    {
        struct Sprite *sprite = gPokenavState->iconSprites[gPokenavState->cursorPos][j];
        if (sprite)
            return FALSE;
    }

    return TRUE;
}

void DestroyMenuOptionSprite(struct Sprite *sprite)
{
    gPokenavState->iconSprites[sprite->sOptionId][sprite->sSubspriteId] = NULL;
    if (sprite->affineAnimEnded)
        FreeOamMatrix(sprite->oam.matrixNum);

    DestroySprite(sprite);
}

#undef sOptionId
#undef sSubspriteId
#undef sSlideEndX
#undef sExitEndX
#undef sZoomSpeed
#undef sZoomDistanceLeft

void LoadMenuOptionSpriteSheet(u8 menuType)
{
    switch (menuType)
    {
    case POKENAV_MENU_TYPE_MAIN:
        gPokenavState->menuOptionSpriteSheet.data = gPokenavState->menuOptionsGfx;
        gPokenavState->menuOptionSpriteSheet.size = sizeof(gPokenavState->menuOptionsGfx);
        gPokenavState->menuOptionSpriteSheet.tag = GFXTAG_OPTIONS;
        break;
    case POKENAV_MENU_TYPE_CONDITION:
        gPokenavState->menuOptionSpriteSheet.data = gPokenavState->conditionMenuGfx;
        gPokenavState->menuOptionSpriteSheet.size = sizeof(gPokenavState->conditionMenuGfx);
        gPokenavState->menuOptionSpriteSheet.tag = GFXTAG_OPTIONS;
        break;
    case POKENAV_MENU_TYPE_CONDITION_SEARCH:
        gPokenavState->menuOptionSpriteSheet.data = gPokenavState->conditionSearchGfx;
        gPokenavState->menuOptionSpriteSheet.size = sizeof(gPokenavState->conditionSearchGfx);
        gPokenavState->menuOptionSpriteSheet.tag = GFXTAG_OPTIONS;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&gPokenavState->menuOptionSpriteSheet);
}

static void LoadPokenavOptionPalettes(u8 menuType)
{
    struct SpritePalette spritePalette;

    switch (menuType)
    {
    case POKENAV_MENU_TYPE_MAIN:
        spritePalette.data = gPokenavOptions_Pal;
        spritePalette.tag = PALTAG_OPTIONS_DEFAULT;
        LoadSpritePalette(&spritePalette);
        spritePalette.data = gPokenavOptionsAlt_Pal;
        spritePalette.tag = PALTAG_OPTIONS_ALT;
        break;
    case POKENAV_MENU_TYPE_CONDITION:
        spritePalette.data = gPokenavConditionMenu_Pal;
        spritePalette.tag = PALTAG_OPTIONS_DEFAULT;
        break;
    case POKENAV_MENU_TYPE_CONDITION_SEARCH:
        spritePalette.data = gPokenavConditionSearch_Pal;
        spritePalette.tag = PALTAG_OPTIONS_DEFAULT;
        LoadSpritePalette(&spritePalette);
        spritePalette.data = gPokenavConditionSearchAlt_Pal;
        spritePalette.tag = PALTAG_OPTIONS_ALT;
        break;
    default:
        return;
    }

    LoadSpritePalette(&spritePalette);
}

void CreateRematchBlueLightSprite(void)
{
    u8 spriteId;

    gPokenavState->blueLightSprite = NULL;
    if (DoesSomeoneWantRematchIn(gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum) == TRUE)
    {
        LoadSpriteSheet(&gSpriteSheet_PokenavBlueLight);
        LoadSpritePalette(&gSpritePalette_PokenavBlueLight);
        spriteId = CreateSprite(&gRematchBlueLightSpriteTemplate, 12, 96, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->blueLightSprite = &gSprites[spriteId];
        }
        else
        {
            FreeSpriteTilesByTag(GFXTAG_BLUE_LIGHT);
            FreeSpritePaletteByTag(PALTAG_BLUE_LIGHT);
        }
    }
}

void DestroyRematchBlueLightSprite(void)
{
    if (gPokenavState->blueLightSprite)
    {
        DestroySprite(gPokenavState->blueLightSprite);
        FreeSpriteTilesByTag(GFXTAG_BLUE_LIGHT);
        FreeSpritePaletteByTag(PALTAG_BLUE_LIGHT);
        gPokenavState->blueLightSprite = NULL;
    }
}

#define sTimer data[0]

void SpriteCB_BlinkingBlueLight(struct Sprite *sprite)
{
    sprite->sTimer++;
    if (sprite->sTimer > 6)
    {
        sprite->sTimer = 0;
        sprite->invisible = !sprite->invisible;
    }
}

#undef sTimer

void InitPokenavMenuHeaderGfx(void)
{
    gPokenavState->loadState = 0;
    if (!gPokenavState->isLinkActive)
        while(LoadPokenavMenuHeaderGfxStep());
}

bool8 LoadPokenavMenuHeaderGfxStep(void)
{
    switch (gPokenavState->loadState)
    {
    case 0:
        LZ77UnCompWram(gPokenavLeftHeaderMainMenu_Gfx, gPokenavState->mainMenuHeaderGfx);
        break;
    case 1:
        LZ77UnCompWram(gPokenavLeftHeaderCondition_Gfx, gPokenavState->conditionMenuHeaderGfx);
        break;
    case 2:
        LZ77UnCompWram(gPokenavLeftHeaderRibbons_Gfx, gPokenavState->ribbonsHeaderGfx);
        break;
    case 3:
        LZ77UnCompWram(gPokenavLeftHeaderHoennMap_Gfx, gPokenavState->hoennMapHeaderGfx);
        break;
    case 4:
        LZ77UnCompWram(gPokenavLeftHeadersSearchToCute_Gfx, gPokenavState->searchHeaderGfx);
        break;
    case 5:
        LZ77UnCompWram(gPokenavLeftHeadersSmartToCool_Gfx, gPokenavState->smartHeaderGfx);
        break;
    case 6:
        LZ77UnCompWram(gPokenavLeftHeaderTrainersEyes_Gfx, gPokenavState->trainerEyesHeaderGfx);
        break;
    case 7:
        LoadSpritePalettes(gLeftHeaderSpritePalettes);
        break;
    default:
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

void LoadLeftHeaderGfxForIndex(u8 menuGfxId)
{
    struct SpriteSheet spriteSheet;

    switch (menuGfxId)
    {
    case POKENAV_GFX_MAIN_MENU:
        spriteSheet.data = gPokenavState->mainMenuHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->mainMenuHeaderGfx);
        spriteSheet.tag = GFXTAG_LEFT_HEADER;
        break;
    case POKENAV_GFX_CONDITION_MENU:
        spriteSheet.data = gPokenavState->conditionMenuHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->conditionMenuHeaderGfx);
        spriteSheet.tag = GFXTAG_LEFT_HEADER;
        break;
    case POKENAV_GFX_TRAINER_EYES_MENU:
        spriteSheet.data = gPokenavState->trainerEyesHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->trainerEyesHeaderGfx);
        spriteSheet.tag = GFXTAG_LEFT_HEADER;
        break;
    case POKENAV_GFX_RIBBONS_MENU:
        spriteSheet.data = gPokenavState->ribbonsHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->ribbonsHeaderGfx);
        spriteSheet.tag = GFXTAG_LEFT_HEADER;
        break;
    case POKENAV_GFX_MAP_MENU:
        spriteSheet.data = gPokenavState->hoennMapHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->hoennMapHeaderGfx);
        spriteSheet.tag = GFXTAG_LEFT_HEADER;
        break;
    case POKENAV_GFX_SEARCH_MENU:
        spriteSheet.data = gPokenavState->searchHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->searchHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    case POKENAV_GFX_PARTY_MENU:
        spriteSheet.data = gPokenavState->partyHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->partyHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    case POKENAV_GFX_BEAUTY_MENU:
        spriteSheet.data = gPokenavState->beautyHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->beautyHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    case POKENAV_GFX_CUTE_MENU:
        spriteSheet.data = gPokenavState->cuteHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->cuteHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    case POKENAV_GFX_TOUGH_MENU:
        spriteSheet.data = gPokenavState->toughHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->toughHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    case POKENAV_GFX_SMART_MENU:
        spriteSheet.data = gPokenavState->smartHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->smartHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    case POKENAV_GFX_COOL_MENU:
        spriteSheet.data = gPokenavState->coolHeaderGfx;
        spriteSheet.size = sizeof(gPokenavState->coolHeaderGfx);
        spriteSheet.tag = GFXTAG_SUBMENU_LEFT_HEADER;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&spriteSheet);
}

#define sDeltaX     data[0]
#define sEndX       data[1]
#define sHeaderPart data[2]
#define sMenuGfxId  data[3]

void ShowLeftHeaderGfx(u8 menuGfxId)
{
    u16 i;
    s16 deltaX, endX, initialX;
    u16 y;
    s16 width;
    struct Sprite **sprites;
    const struct SpriteTemplate *spriteTemplate;
    u8 spriteId;

    spriteTemplate = NULL;
    switch (menuGfxId)
    {
    case POKENAV_GFX_MAIN_MENU:
    case POKENAV_GFX_CONDITION_MENU:
    case POKENAV_GFX_RIBBONS_MENU:
    case POKENAV_GFX_TRAINER_EYES_MENU:
        initialX = -96;
        y = 49 - gPokenavState->menuHeaderYOffset;
        deltaX = 8;
        endX = 32;
        width = 64;
        sprites = gPokenavState->leftHeaderSprites;
        spriteTemplate = menuGfxId != POKENAV_GFX_TRAINER_EYES_MENU ? &gLeftHeaderSpriteTemplate : &gTrainerEyesLeftHeaderSpriteTemplate;
        break;
    case POKENAV_GFX_MAP_MENU:
        initialX = 272;
        y = 49 - gPokenavState->menuHeaderYOffset;
        deltaX = -8;
        endX = LANG_VAL(152, 144, 152, 152, 152);
        width = 64;
        spriteTemplate = &gLeftHeaderSpriteTemplate;
        sprites = gPokenavState->leftHeaderSprites;
        break;
    case POKENAV_GFX_SEARCH_MENU:
    case POKENAV_GFX_PARTY_MENU:
    case POKENAV_GFX_BEAUTY_MENU:
    case POKENAV_GFX_CUTE_MENU:
        spriteTemplate = &gSubmenuLeftHeaderSpriteTemplate;
        // fall through
    case POKENAV_GFX_COOL_MENU:
    case POKENAV_GFX_SMART_MENU:
    case POKENAV_GFX_TOUGH_MENU:
        if (spriteTemplate == NULL)
            spriteTemplate = &gSubmenuLeftHeaderAltPaletteSpriteTemplate;

        initialX = -96;
        y = 68 - gPokenavState->menuHeaderYOffset;
        deltaX = 8;
        endX = 16;
        width = 32;
        sprites = gPokenavState->submenuLeftHeaderSprites;
        break;
    default:
        return;
    }

    for (i = 0; i < 2; i++)
    {
        spriteId = CreateSprite(spriteTemplate, i * width + initialX, y, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].sDeltaX = deltaX;
            gSprites[spriteId].sEndX = endX + i * width;
            gSprites[spriteId].sHeaderPart = i;
            gSprites[spriteId].sMenuGfxId = menuGfxId;
            if (menuGfxId == POKENAV_GFX_MAP_MENU && i == 1)
            {
                int anim = !gPokenavState->regionMap.zoomed ? 1 : 2;
                StartSpriteAnim(&gSprites[spriteId], anim);
            }
            else
            {
                StartSpriteAnim(&gSprites[spriteId], i);
            }

            if (menuGfxId < POKENAV_GFX_MAP_MENU && i == 1)
            {
                gSprites[spriteId].oam.shape = ST_OAM_SQUARE;
                gSprites[spriteId].oam.size = SPRITE_SIZE(32x32);
            }

            sprites[i] = &gSprites[spriteId];
        }
    }
}

void SpriteCB_MoveLeftHeader(struct Sprite *sprite)
{
    s16 x = sprite->x;
    sprite->x += sprite->sDeltaX;
    if ((x <= sprite->sEndX && sprite->x >= sprite->sEndX) || (x >= sprite->sEndX && sprite->x <= sprite->sEndX))
    {
        sprite->x = sprite->sEndX;
        if (sprite->sMenuGfxId == POKENAV_GFX_MAP_MENU && sprite->sHeaderPart == 1)
            sprite->callback = SpriteCB_UpdateRegionMapHeaderZoom;
        else
            sprite->callback = SpriteCallbackDummy;
    }
}

void SpriteCB_SlideLeftHeaderOut(struct Sprite *sprite)
{
    u16 right;

    sprite->x -= sprite->sDeltaX;
    right = sprite->x + 32;
    if (right > 304)
    {
        if (sprite->sHeaderPart == 1)
        {
            if (sprite->sMenuGfxId < POKENAV_GFX_SUBMENUS_START)
                FreeSpriteTilesByTag(GFXTAG_LEFT_HEADER);
            else
                FreeSpriteTilesByTag(GFXTAG_SUBMENU_LEFT_HEADER);
        }

        DestroySprite(sprite);
    }
}

#undef sDeltaX
#undef sEndX
#undef sHeaderPart
#undef sMenuGfxId

void SpriteCB_UpdateRegionMapHeaderZoom(struct Sprite *sprite)
{
    int anim = !gPokenavState->regionMap.zoomed ? 1 : 2;
    StartSpriteAnim(sprite, anim);
}

void BeginPokenavLeftHeaderLoad(u8 menuGfxId)
{
    gPokenavState->loadState = 0;
    if (!gPokenavState->isLinkActive)
        while (LoadPokenavLeftHeaderStep(menuGfxId));
}

bool8 LoadPokenavLeftHeaderStep(u8 menuGfxId)
{
    switch (gPokenavState->loadState)
    {
    case 0:
        LoadLeftHeaderGfxForIndex(menuGfxId);
        gPokenavState->loadState++;
        return TRUE;
    case 1:
        ShowLeftHeaderGfx(menuGfxId);
        gPokenavState->loadState++;
        return FALSE;
    default:
        return FALSE;
    }
}

void HideMainOrSubMenuLeftHeader(u8 menuGfxId)
{
    u16 i;

    if (menuGfxId < POKENAV_GFX_SUBMENUS_START)
    {
        for (i = 0; i < ARRAY_COUNT(gPokenavState->leftHeaderSprites); i++)
            gPokenavState->leftHeaderSprites[i]->callback = SpriteCB_SlideLeftHeaderOut;
    }
    else
    {
        for (i = 0; i < ARRAY_COUNT(gPokenavState->submenuLeftHeaderSprites); i++)
            gPokenavState->submenuLeftHeaderSprites[i]->callback = SpriteCB_SlideLeftHeaderOut;
    }
}

void DestroyPokenavLeftHeaderSprites(u8 menuGfxId)
{
    u16 i;

    if (menuGfxId < POKENAV_GFX_SUBMENUS_START)
    {
        FreeSpriteTilesByTag(GFXTAG_LEFT_HEADER);
        for (i = 0; i < ARRAY_COUNT(gPokenavState->leftHeaderSprites); i++)
            DestroySprite(gPokenavState->leftHeaderSprites[i]);
    }
    else
    {
        FreeSpriteTilesByTag(GFXTAG_SUBMENU_LEFT_HEADER);
        for (i = 0; i < ARRAY_COUNT(gPokenavState->submenuLeftHeaderSprites); i++)
            DestroySprite(gPokenavState->submenuLeftHeaderSprites[i]);
    }
}

void CreatePokenavRegionMapIcons(void)
{
    CreateRegionMapCursor(7, 7);
    CreateRegionMapPlayerIcon(8, 8);
    TrySetPlayerIconBlink();
}

void FreePokenavRegionMapIcons(void)
{
    FreeRegionMapIconResources();
}

void MonPicGfxSpriteCallback(struct Sprite *sprite)
{
    sprite->x = gPokenavState->monTransitionX + 38;
}

void CreateOrUpdatePokenavPortraitSprite(u8 portraitSlot)
{
    u8 spriteId;
    struct SpriteTemplate spriteTemplate;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheet;

    if (!gPokenavState->portraitSprite)
    {
        spriteSheet = gSpriteSheet_ConditionMonPic;
        spriteTemplate = gSpriteTemplate_ConditionMonPic;
        spritePalette = gSpritePalette_ConditionMonPic;

        spriteSheet.data = gPokenavState->spriteGfxBuffers[portraitSlot];
        spritePalette.data = gPokenavState->portraitPaletteBuffers[portraitSlot];
        gPokenavState->portraitPaletteOffset = LoadSpritePalette(&spritePalette);
        gPokenavState->portraitTileStart = LoadSpriteSheet(&spriteSheet);

        spriteId = CreateSprite(&spriteTemplate, 38, 104, 0);
        if (spriteId == MAX_SPRITES)
        {
            FreeSpriteTilesByTag(GFXTAG_CONDITION_MON);
            FreeSpritePaletteByTag(PALTAG_CONDITION_MON);
            gPokenavState->portraitSprite = NULL;
        }
        else
        {
            gPokenavState->portraitSprite = &gSprites[spriteId];
            gPokenavState->portraitVramDest = OBJ_VRAM0 + TILE_OFFSET_4BPP(gPokenavState->portraitTileStart);
            gPokenavState->portraitPaletteOffset = OBJ_PLTT_ID(gPokenavState->portraitPaletteOffset);
        }
    }
    else
    {
        DmaCopy16Defvars(3, gPokenavState->spriteGfxBuffers[portraitSlot], gPokenavState->portraitVramDest, MON_PIC_SIZE);
        LoadPalette(gPokenavState->portraitPaletteBuffers[portraitSlot], gPokenavState->portraitPaletteOffset, PLTT_SIZE_4BPP);
    }
}

void DestroyPokenavPortraitSprite(void)
{
    if (gPokenavState->portraitSprite)
    {
        DestroySprite(gPokenavState->portraitSprite);
        FreeSpriteTilesByTag(GFXTAG_CONDITION_MON);
        FreeSpritePaletteByTag(PALTAG_CONDITION_MON);
        gPokenavState->portraitSprite = NULL;
    }
}

void CreateOrUpdateTrainerEyesPortrait(u8 portraitSlot)
{
    CreateOrUpdatePokenavPortraitSprite(portraitSlot);
    gPokenavState->trainerEyesPortraitSprite = gPokenavState->portraitSprite;
    gPokenavState->trainerEyesPortraitSprite->callback = SpriteCB_UpdateTrainerEyesPortraitPosition;
}

void DestroyTrainerEyesPortrait(void)
{
    if (gPokenavState->trainerEyesPortraitSprite)
    {
        DestroySprite(gPokenavState->trainerEyesPortraitSprite);
        FreeSpriteTilesByTag(GFXTAG_CONDITION_MON);
        FreeSpritePaletteByTag(PALTAG_CONDITION_MON);
        gPokenavState->trainerEyesPortraitSprite = NULL;
        gPokenavState->portraitSprite = NULL;
    }
}

void SpriteCB_UpdateTrainerEyesPortraitPosition(struct Sprite *sprite)
{
    sprite->x = gPokenavState->trainerEyesPortraitXOffset + 40;
    sprite->y = 104;
}

#define sTimer            data[0]
#define sOffset           data[1]
#define sDirection        data[2]
#define sArrowId          data[3]
#define sUpdateVisibility data[4]

void CreateListArrowSprites(u8 listMode)
{
    u16 i;
    u8 spriteId;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheets[3];

    memcpy(spriteSheets, gListArrowSpriteSheets, sizeof(gListArrowSpriteSheets));
    spritePalette = gListArrowSpritePalette;
    switch (listMode)
    {
    case POKENAV_LIST_RIBBONS:
    case POKENAV_LIST_TRAINER_EYES:
        spritePalette.data = gPokenavListArrowsAlt_Pal;
        break;
    }

    LoadSpriteSheets(spriteSheets);
    LoadSpritePalette(&spritePalette);
    spriteId = CreateSprite(&gSpriteTemplate_RightArrow, 95, 0, 0);
    if (spriteId == MAX_SPRITES)
    {
        gPokenavState->rightArrow = NULL;
    }
    else
    {
        gPokenavState->rightArrow = &gSprites[spriteId];
        for (i = 0; i < ARRAY_COUNT(gPokenavState->listUpDownArrowSprites); i++)
        {
            spriteId = CreateSprite(&gSpriteTemplate_UpDownArrow, 168, i * 128 + 8, 0);
            if (spriteId != MAX_SPRITES)
            {
                gPokenavState->listUpDownArrowSprites[i] = &gSprites[spriteId];
                gSprites[spriteId].invisible = TRUE;
                gSprites[spriteId].sTimer = 0;
                gSprites[spriteId].sOffset = 0;
                gSprites[spriteId].sDirection = i == 0 ? -1 : 1;
                gSprites[spriteId].sArrowId = i;
                gSprites[spriteId].sUpdateVisibility = TRUE;
                StartSpriteAnim(&gSprites[spriteId], i);
            }
            else
            {
                gPokenavState->listUpDownArrowSprites[i] = NULL;
            }
        }
    }
}

void DestroyListArrows(void)
{
    u16 i;

    if (gPokenavState->rightArrow)
    {
        DestroySprite(gPokenavState->rightArrow);
        FreeSpriteTilesByTag(GFXTAG_RIGHT_ARROW);
        FreeSpritePaletteByTag(PALTAG_LIST_ARROW);
        gPokenavState->rightArrow = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(gPokenavState->listUpDownArrowSprites); i++)
    {
        if (gPokenavState->listUpDownArrowSprites[i])
        {
            DestroySprite(gPokenavState->listUpDownArrowSprites[i]);
            gPokenavState->listUpDownArrowSprites[i] = NULL;
        }
    }

    FreeSpriteTilesByTag(GFXTAG_LIST_ARROW);
}

void SpriteCB_RightArrow(struct Sprite *sprite)
{
    sprite->y = gPokenavState->selectedIndexOffset * 16 + 16;
}

void SpriteCB_UpdatePokenavListUpDownArrow(struct Sprite *sprite)
{
    if (gPokenavState->hasListScrollArrows)
    {
        if (sprite->sUpdateVisibility)
        {
            if (!sprite->sArrowId)
                sprite->invisible = gPokenavState->windowTopIndex == 0;
            else
                sprite->invisible = gPokenavState->lastVisibleListIndex == gPokenavState->lastListIndex;

            sprite->sUpdateVisibility = FALSE;
        }

        if (++sprite->sTimer > 4)
        {
            sprite->sTimer = 0;
            if (++sprite->sOffset < 5)
            {
                sprite->y2 += sprite->sDirection;
            }
            else
            {
                sprite->sOffset = 0;
                sprite->y2 = 0;
            }
        }
    }
}

void RefreshPokenavListArrowVisibility(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavState->listUpDownArrowSprites); i++)
    {
        if (gPokenavState->listUpDownArrowSprites[i])
            gPokenavState->listUpDownArrowSprites[i]->sUpdateVisibility = TRUE;
    }
}

void ToggleListArrows(u8 invisible)
{
    gPokenavState->rightArrow->invisible = invisible;
    if (gPokenavState->hasListScrollArrows)
    {
        if (invisible == 1)
        {
            gPokenavState->listUpDownArrowSprites[0]->invisible = invisible;
            gPokenavState->listUpDownArrowSprites[1]->invisible = invisible;
        }
        else
        {
            gPokenavState->listUpDownArrowSprites[0]->sUpdateVisibility = TRUE;
            gPokenavState->listUpDownArrowSprites[1]->sUpdateVisibility = TRUE;
        }
    }
}

#undef sTimer
#undef sOffset
#undef sDirection
#undef sArrowId
#undef sUpdateVisibility

#define sPartyIndex data[0]

void SpriteCB_PartyPokeball(struct Sprite *sprite)
{
    if (sprite->sPartyIndex == gPokenavState->currIndex)
        StartSpriteAnim(sprite, CONDITION_ICON_SELECTED);
    else
        StartSpriteAnim(sprite, CONDITION_ICON_UNSELECTED);
}

void HighlightCurrentPartyIndexPokeball(struct Sprite *sprite)
{
    if (gPokenavState->currIndex == gPokenavState->conditionListCount - 1)
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(PALTAG_CONDITION_BALL);
    else
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(PALTAG_CONDITION_CANCEL);
}

void CreateConditionPartyPokeballIndicators(void)
{
    u16 i;
    u8 spriteId;
    struct SpriteSheet spriteSheets[4];
    struct SpritePalette spritePalettes[3];
    struct SpriteTemplate spriteTemplate;

    memcpy(spriteSheets, gSpriteSheets_ConditionSelectionIcon, sizeof(gSpriteSheets_ConditionSelectionIcon));
    memcpy(spritePalettes, gSpritePalettes_ConditionSelectionIcon, sizeof(gSpritePalettes_ConditionSelectionIcon));
    spriteTemplate = gSpriteTemplate_ConditionSelectionIcon;
    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);

    for (i = 0; i < gPokenavState->conditionListCount - 1; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 226, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->partyPokeballSprites[i] = &gSprites[spriteId];
            gPokenavState->partyPokeballSprites[i]->sPartyIndex = i;
        }
        else
        {
            gPokenavState->partyPokeballSprites[i] = NULL;
        }
    }

    spriteTemplate.tileTag = GFXTAG_CONDITION_BALL_PLACEHOLDER;
    spriteTemplate.callback = SpriteCallbackDummy;
    for (; i < PARTY_SIZE; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 230, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->partyPokeballSprites[i] = &gSprites[spriteId];
            gPokenavState->partyPokeballSprites[i]->oam.size = SPRITE_SIZE(8x8);
        }
        else
        {
            gPokenavState->partyPokeballSprites[i] = NULL;
        }
    }

    spriteTemplate.tileTag = GFXTAG_CONDITION_CANCEL;
    spriteTemplate.callback = HighlightCurrentPartyIndexPokeball;
    spriteId = CreateSprite(&spriteTemplate, 222, i * 20 + 8, 0);
    if (spriteId != MAX_SPRITES)
    {
        gPokenavState->partyPokeballSprites[i] = &gSprites[spriteId];
        gPokenavState->partyPokeballSprites[i]->oam.shape = SPRITE_SHAPE(32x16);
        gPokenavState->partyPokeballSprites[i]->oam.size = SPRITE_SIZE(32x16);
    }
    else
    {
        gPokenavState->partyPokeballSprites[i] = NULL;
    }
}

void DestroyConditionPartyPokeballIndicators(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavState->partyPokeballSprites); i++)
    {
        if (gPokenavState->partyPokeballSprites[i])
        {
            DestroySprite(gPokenavState->partyPokeballSprites[i]);
            gPokenavState->partyPokeballSprites[i] = NULL;
        }
    }
}

#undef sPartyIndex

void CreateConditionMonMarkingsSprite(void)
{
    struct Sprite *sprite;

    gPokenavState->marksMenu.baseTileTag = GFXTAG_CONDITION_MARKINGS_MENU;
    gPokenavState->marksMenu.basePaletteTag = PALTAG_CONDITION_MARKINGS_MENU;
    InitMonMarkingsMenu(&gPokenavState->marksMenu);
    BufferMonMarkingsMenuTiles();
    sprite = CreateMonMarkingAllCombosSprite(GFXTAG_CONDITION_MON_MARKINGS, PALTAG_CONDITION_MON_MARKINGS, gMonMarkings_Pal);
    sprite->oam.priority = 3;
    sprite->x = 192;
    sprite->y = 32;
    sprite->callback = MonMarkingsCallback;
    gPokenavState->monMarksSprite = sprite;
}

void DestroyConditionMonMarkingsSprite(void)
{
    DestroySprite(gPokenavState->monMarksSprite);
    FreeSpriteTilesByTag(GFXTAG_CONDITION_MON_MARKINGS);
    FreeSpritePaletteByTag(PALTAG_CONDITION_MON_MARKINGS);
}

void MonMarkingsCallback(struct Sprite *sprite)
{
    StartSpriteAnim(sprite, gPokenavState->monMarks[gPokenavState->loadId]);
}

void OpenConditionMonMarkingsMenu(void)
{
    OpenMonMarkingsMenu(gPokenavState->monMarks[gPokenavState->loadId], 176, 32);
}

void SaveAndCloseConditionMonMarkingsMenu(void)
{
    struct PokenavMonListItem *selectedMon = &gPokenavState->monData[gPokenavState->currIndex];
    gPokenavState->monMarks[gPokenavState->loadId] = gPokenavState->marksMenu.markings;
    SetMonMarkings(selectedMon->boxId, selectedMon->monId, gPokenavState->marksMenu.markings);
    FreeMonMarkingsMenu();
}

void InitRibbonIconGfx(void)
{
    gPokenavState->loadState = 0;
    if (!gPokenavState->isLinkActive)
        while (LoadRibbonIconGfxStep());
}

bool8 LoadRibbonIconGfxStep(void)
{
    switch (gPokenavState->loadState)
    {
    case 0:
        LZ77UnCompWram(gRibbonIconsBig_Gfx, gPokenavState->ribbonIconHalfGfx);
        break;
    case 1:
        InitRibbonIconExpansion();
        gPokenavState->loadState++;
        // fall through
    case 2:
        if (ExpandRibbonIconGfxStep())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

void InitRibbonIconExpansion(void)
{
    gPokenavState->ribbonIconLoadIndex = 0;
    if (!gPokenavState->isLinkActive)
        while (ExpandRibbonIconGfxStep());
}

bool8 ExpandRibbonIconGfxStep(void)
{
    u16 i;
    u8 j, k, l, m;

    if (gPokenavState->ribbonIconLoadIndex >= ARRAY_COUNT(gPokenavState->ribbonIconHalfGfx))
        return FALSE;

    for (i = 0; i < 2; i++)
    {
        u8 *src = &gPokenavState->ribbonIconHalfGfx[gPokenavState->ribbonIconLoadIndex][0];
        u8 *dst = &gPokenavState->ribbonIconBigGfx[gPokenavState->ribbonIconLoadIndex][0];
        for (j = 0; j < 4; j++)
        {
            CpuFastSet(src, dst, 0x10);
            dst += 0x40;
            src += 0x20;
            for (k = 0; k < 2; k++)
            {
                for (l = 0; l < 8; l++)
                {
                    src += 4;
                    for (m = 0; m < 4; m++)
                    {
                        src -= 1;
                        *dst = (*src << 4) | ((*src >> 4) & 0xF);
                        dst++;
                    }

                    src += 4;
                }

                src -= 0x40;
            }

            src += 0x60;
        }

        if (++gPokenavState->ribbonIconLoadIndex >= ARRAY_COUNT(gPokenavState->ribbonIconHalfGfx))
            return FALSE;
    }

    if (gPokenavState->ribbonIconLoadIndex >= ARRAY_COUNT(gPokenavState->ribbonIconHalfGfx))
        return FALSE;

    return TRUE;
}

void InitRibbonsSummarySpriteGfx(void)
{
    gPokenavState->loadState = 0;
    if (!gPokenavState->isLinkActive)
        while (LoadRibbonsSummarySpriteGfxStep());
}

bool8 LoadRibbonsSummarySpriteGfxStep(void)
{
    switch (gPokenavState->loadState)
    {
    case 0:
        gPokenavState->bigRibbonSprite = NULL;
        gPokenavState->isBigRibbonAnimating = 0;
        break;
    case 1:
        CreateOrUpdatePokenavPortraitSprite(0);
        break;
    case 2:
        InitRibbonIconSpriteSheets();
        gPokenavState->loadState++;
        // fall through
    case 3:
        if (LoadRibbonIconSpriteSheetStep())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

void InitRibbonIconSpriteSheets(void)
{
    gPokenavState->ribbonIconLoadIndex = 0;
    if (!gPokenavState->isLinkActive)
        while (LoadRibbonIconSpriteSheetStep());
}

bool8 LoadRibbonIconSpriteSheetStep(void)
{
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;
    if (gPokenavState->ribbonIconLoadIndex >= ARRAY_COUNT(gPokenavState->ribbonIconBigGfx))
        return FALSE;

    spriteSheet.data = &gPokenavState->ribbonIconBigGfx[gPokenavState->ribbonIconLoadIndex][0];
    spriteSheet.size = sizeof(gPokenavState->ribbonIconBigGfx[0]);
    spriteSheet.tag = gPokenavState->ribbonIconLoadIndex + GFXTAG_RIBBON_ICONS_BIG;
    LoadSpriteSheet(&spriteSheet);
    if (gPokenavState->ribbonIconLoadIndex < 5)
    {
        spritePalette.data = gRibbonIconPalettes[gPokenavState->ribbonIconLoadIndex];
        spritePalette.tag = gPokenavState->ribbonIconLoadIndex + PALTAG_RIBBON_ICONS_1;
        LoadSpritePalette(&spritePalette);
    }

    if (++gPokenavState->ribbonIconLoadIndex >= ARRAY_COUNT(gPokenavState->ribbonIconBigGfx))
        return FALSE;

    return TRUE;
}

static struct Sprite *CreateBigRibbonSprite(u16 col, u16 row)
{
    struct SpriteTemplate spriteTemplate;
    u16 ribbonIndex;
    u8 ribbonId;
    u8 spriteId;

    if (row < GIFT_RIBBON_ROW)
        ribbonIndex = col + row * RIBBONS_PER_ROW;
    else
        ribbonIndex = col + (gPokenavState->ribbonCount - gPokenavState->numGiftRibbons);

    ribbonId = gPokenavState->ribbonIds[ribbonIndex];
    spriteTemplate = gSpriteTemplate_RibbonIconBig;
    spriteTemplate.tileTag = gRibbonGfxData[ribbonId][RIBBON_TILE_NUM_OFFSET] + GFXTAG_RIBBON_ICONS_BIG;
    spriteTemplate.paletteTag = gRibbonGfxData[ribbonId][RIBBON_PAL_NUM_OFFSET] + PALTAG_RIBBON_ICONS_1;
    spriteId = CreateSprite(&spriteTemplate, col * 16 + 96, row * 16 + 40, 2);
    if (spriteId != MAX_SPRITES)
        return &gSprites[spriteId];
    else
        return NULL;
}

void UpdateAndZoomInSelectedRibbon(void)
{
    gPokenavState->bigRibbonSprite = CreateBigRibbonSprite(gPokenavState->ribbonCursorCol, gPokenavState->ribbonCursorRow);
    if (gPokenavState->bigRibbonSprite)
    {
        StartSpriteAffineAnim(gPokenavState->bigRibbonSprite, RIBBONANIM_ZOOM_IN);
        gPokenavState->isBigRibbonAnimating = 1;
    }
    else
    {
        gPokenavState->isBigRibbonAnimating = 0;
    }
}

bool8 IsRibbonAnimating(void)
{
    if (gPokenavState->isBigRibbonAnimating)
    {
        gPokenavState->isBigRibbonAnimating = !gPokenavState->bigRibbonSprite->affineAnimEnded;
        return gPokenavState->isBigRibbonAnimating;
    }
    else
    {
        return FALSE;
    }
}

void ZoomOutSelectedRibbon(void)
{
    if (gPokenavState->bigRibbonSprite)
    {
        StartSpriteAffineAnim(gPokenavState->bigRibbonSprite, RIBBONANIM_ZOOM_OUT);
        gPokenavState->isBigRibbonAnimating = 1;
    }
    else
    {
        gPokenavState->isBigRibbonAnimating = 0;
    }
}

bool8 UpdateRibbonZoomOutAndDestroySprite(void)
{
    if (gPokenavState->isBigRibbonAnimating)
    {
        gPokenavState->isBigRibbonAnimating = !gPokenavState->bigRibbonSprite->affineAnimEnded;
        if (!gPokenavState->isBigRibbonAnimating)
        {
            FreeOamMatrix(gPokenavState->bigRibbonSprite->oam.matrixNum);
            DestroySprite(gPokenavState->bigRibbonSprite);
            gPokenavState->bigRibbonSprite = NULL;
        }

        return gPokenavState->isBigRibbonAnimating;
    }
    else
    {
        return FALSE;
    }
}

void FreeRibbonsSummarySprites(void)
{
    u16 i;

    if (gPokenavState->bigRibbonSprite)
    {
        FreeOamMatrix(gPokenavState->bigRibbonSprite->oam.matrixNum);
        DestroySprite(gPokenavState->bigRibbonSprite);
        gPokenavState->bigRibbonSprite = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(gPokenavState->ribbonIconBigGfx); i++)
        FreeSpriteTilesByTag(i + GFXTAG_RIBBON_ICONS_BIG);

    for (i = 0; i < 5; i++)
        FreeSpritePaletteByTag(i + PALTAG_RIBBON_ICONS_1);

    DestroyPokenavPortraitSprite();
}

#define sSparkleId           data[0]
#define sDelayTimer          data[1]
#define sNumExtraSparkles    data[2]
#define sCurSparkleId        data[3]

void LoadConditionSparkles(void)
{
    u16 i;
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;

    spriteSheet = gSpriteSheet_ConditionSparkle;
    spritePalette = gSpritePalette_ConditionSparkle;
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&spritePalette);
    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
        gPokenavState->conditionSparkleSprites[i] = NULL;
}

void FreeConditionSparkles(void)
{
    DestroyConditionSparkleSprites();
    FreeSpriteTilesByTag(GFXTAG_CONDITION_SPARKLE);
    FreeSpritePaletteByTag(PALTAG_CONDITION_SPARKLE);
}

void CreateConditionSparkleSprites(void)
{
    u8 spriteId;
    u16 i;
    u8 count;
    struct PokenavMonListItem *mon = &gPokenavState->monData[gPokenavState->currIndex];

    if (!mon->hasMon)
        return;

    count = gPokenavState->numSparkles[gPokenavState->loadId];
    for (i = 0; i < count + 1; i++)
    {
        spriteId = CreateSprite(&gSpriteTemplate_ConditionSparkle, 0, 0, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->conditionSparkleSprites[i] = &gSprites[spriteId];
            gPokenavState->conditionSparkleSprites[i]->invisible = TRUE;
        }
        else
        {
            break;
        }
    }

    InitConditionSparkles(count, TRUE);
}

void DestroyConditionSparkleSprites(void)
{
    u16 i;

    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
    {
        if (!gPokenavState->conditionSparkleSprites[i])
            return;

        DestroySprite(gPokenavState->conditionSparkleSprites[i]);
        gPokenavState->conditionSparkleSprites[i] = NULL;
    }
}

static void SpriteCB_ConditionSparkle_DoNextAfterDelay(struct Sprite *sprite)
{
    if (++sprite->sDelayTimer > 60)
    {
        sprite->sDelayTimer = 0;
        InitConditionSparkles(sprite->sNumExtraSparkles, FALSE);
    }
}

static void SpriteCB_ConditionSparkle_WaitForAllAnim(struct Sprite *sprite)
{
    if (sprite->animEnded)
    {
        sprite->sDelayTimer = 0;
        sprite->callback = SpriteCB_ConditionSparkle_DoNextAfterDelay;
    }
}

static void SetConditionSparklePosition(struct Sprite *sprite)
{
    if (gPokenavState->portraitSprite)
    {
        sprite->x = gPokenavState->portraitSprite->x
                         + gPokenavState->portraitSprite->x2
                         + gConditionSparkleCoords[sprite->sSparkleId][0];
        sprite->y = gPokenavState->portraitSprite->y
                         + gPokenavState->portraitSprite->y2
                         + gConditionSparkleCoords[sprite->sSparkleId][1];
    }
    else
    {
        sprite->x = gConditionSparkleCoords[sprite->sSparkleId][0] + 40;
        sprite->y = gConditionSparkleCoords[sprite->sSparkleId][1] + 104;
    }
}

void SpriteCB_ConditionSparkle(struct Sprite *sprite)
{
    // Delay, then do sparkle anim
    if (sprite->sDelayTimer != 0)
    {
        if (--sprite->sDelayTimer != 0)
            return;

        SeekSpriteAnim(sprite, 0);
        sprite->invisible = FALSE;
    }

    SetConditionSparklePosition(sprite);

    // Set up next sparkle
    if (sprite->animEnded)
    {
        sprite->invisible = TRUE;
        if (sprite->sCurSparkleId == sprite->sNumExtraSparkles)
        {
            if (sprite->sCurSparkleId == MAX_CONDITION_SPARKLES - 1)
            {
                ShowAllConditionSparkles();
                sprite->callback = SpriteCB_ConditionSparkle_WaitForAllAnim;
            }
            else
            {
                sprite->callback = SpriteCB_ConditionSparkle_DoNextAfterDelay;
            }
        }
        else
        {
            sprite->callback = SpriteCallbackDummy;
        }
    }
}

static void InitConditionSparkles(u8 count, bool8 allowFirstShowAll)
{
    u16 i;

    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
    {
        if (gPokenavState->conditionSparkleSprites[i] != NULL)
        {
            gPokenavState->conditionSparkleSprites[i]->sSparkleId = i;
            gPokenavState->conditionSparkleSprites[i]->sDelayTimer = (i * 16) + 1;
            gPokenavState->conditionSparkleSprites[i]->sNumExtraSparkles = count;
            gPokenavState->conditionSparkleSprites[i]->sCurSparkleId = i;

            if (!allowFirstShowAll || count != MAX_CONDITION_SPARKLES - 1)
            {
                gPokenavState->conditionSparkleSprites[i]->callback = SpriteCB_ConditionSparkle;
            }
            else
            {
                SetConditionSparklePosition(gPokenavState->conditionSparkleSprites[i]);
                ShowAllConditionSparkles();
                gPokenavState->conditionSparkleSprites[i]->callback = SpriteCB_ConditionSparkle_WaitForAllAnim;
                gPokenavState->conditionSparkleSprites[i]->invisible = FALSE;
            }
        }
    }
}

static void ShowAllConditionSparkles(void)
{
    u16 i;

    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
    {
        if (gPokenavState->conditionSparkleSprites[i] != NULL)
        {
            SeekSpriteAnim(gPokenavState->conditionSparkleSprites[i], 0);
            gPokenavState->conditionSparkleSprites[i]->invisible = FALSE;
        }
    }
}

#undef sSparkleId
#undef sDelayTimer
#undef sNumExtraSparkles
#undef sCurSparkleId

void InitPokenavSpinningIconSprite(void)
{
    gPokenavState->loadState = 0;
    if (!gPokenavState->isLinkActive)
        while (InitPokenavMainMenuResources());
}

#define sInvisible data[0]

bool8 InitPokenavMainMenuResources(void)
{
    u8 paletteIndex;
    u8 spriteId;
    struct SpritePalette spritePalette;

    switch (gPokenavState->loadState)
    {
    case 0:
        LZ77UnCompWram(gSpinningPokenav_Gfx, gPokenavState->spriteGfxScratchBuffer);
        break;
    case 1:
    {
        struct SpriteSheet spriteSheet = {
            .data = gPokenavState->spriteGfxScratchBuffer,
            .size = sizeof(gPokenavState->spriteGfxScratchBuffer),
            .tag = GFXTAG_SPINNING_POKENAV,
        };
        LoadSpriteSheet(&spriteSheet);
        break;
    }
    case 2:
        spritePalette = gSpinningPokenavSpritePalette;
        LoadSpritePalette(&spritePalette);
        paletteIndex = IndexOfSpritePaletteTag(PALTAG_SPINNING_POKENAV);
        gPokenavState->palettes = -3 & ~(1 << (paletteIndex + 0x10));
        break;
    case 3:
        spriteId = CreateSprite(&gSpinningPokenavSpriteTemplate, 218, 14, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->spinningPokenav = &gSprites[spriteId];
            gPokenavState->spinningPokenav->sInvisible = FALSE;
        }
        else
        {
            gPokenavState->spinningPokenav = NULL;
        }

        gPokenavState->loadState++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->loadState++;
    return TRUE;
}

void SpriteCB_SpinningPokenav(struct Sprite *sprite)
{
    sprite->y2 = -gPokenavState->menuHeaderYOffset;
    if (sprite->y2 <= -32)
    {
        if (sprite->sInvisible == FALSE)
        {
            sprite->invisible = TRUE;
            sprite->sInvisible = TRUE;
        }
    }
    else
    {
        if (sprite->sInvisible == TRUE)
        {
            sprite->invisible = FALSE;
            sprite->sInvisible = FALSE;
        }
    }
}

#undef sInvisible

void BuildTrainerEyesNameSpriteGfx(u8 *dst, u8 *text)
{
    u8 i;
    u8 *tileBuffer;
    u32 *tileWords;

    tileBuffer = gPokenavTileBuffer;
    DmaFill16(3, 0x1111, tileBuffer, 0x280);
    DmaFill16Defvars(3, 0x1111, 0x400 + tileBuffer, 0x280);
    Text_RenderToTileBuffer(&gPokenavTrainerEyesNameWindowTemplate, tileBuffer, text);

    DmaClear16(3, tileBuffer + 0x220, 0x60);
    DmaClear16(3, tileBuffer + 0x620, 0x60);

    tileWords = (int *)tileBuffer + 0x80;
    tileWords[0] &= 0x0FFFFFFF;
    tileWords[1] &= 0x0FFFFFFF;
    tileWords[2] &= 0x0FFFFFFF;
    tileWords[3] &= 0x0FFFFFFF;
    tileWords[4] &= 0x0FFFFFFF;
    tileWords[5] &= 0x0FFFFFFF;
    tileWords[6] &= 0x0FFFFFFF;
    tileWords[7] &= 0x0FFFFFFF;

    tileWords = (int *)tileBuffer + 0x180;
    tileWords[0] &= 0x0FFFFFFF;
    tileWords[1] &= 0x0FFFFFFF;
    tileWords[2] &= 0x0FFFFFFF;
    tileWords[3] &= 0x0FFFFFFF;
    tileWords[4] &= 0x0FFFFFFF;
    tileWords[5] &= 0x0FFFFFFF;
    tileWords[6] &= 0x0FFFFFFF;
    tileWords[7] &= 0x0FFFFFFF;

    for (i = 0; i < 5; i++)
    {
        DmaCopy16(3, &tileBuffer[128 * i], &dst[i * 256], 128);
        DmaCopy16(3, &tileBuffer[(i * 4 + 32) * TILE_SIZE_4BPP], &dst[TILE_SIZE_4BPP * ((i * 8) + 4)], 128);
    }
}

void CreateTrainerEyesNameSprites(u8 *text)
{
    u16 i, tileOffset;
    u8 spriteId;
    struct SpriteSheet spriteSheet = {
        .data = gPokenavState->spriteGfxBuffers[0],
        .size = 0x500,
        .tag = GFXTAG_TRAINER_EYES_NAME,
    };

    BuildTrainerEyesNameSpriteGfx(gPokenavState->spriteGfxBuffers[0], text);
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&gSpritePalette_TrainerEyesName);

    tileOffset = 0;
    for (i = 0; i < ARRAY_COUNT(gPokenavState->trainerEyesNameSprites); i++)
    {
        spriteId = CreateSprite(&gSpriteTemplate_TrainerEyesName, i * 32 + 113, 16, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.tileNum += tileOffset;
            gPokenavState->trainerEyesNameSprites[i] = &gSprites[spriteId];
        }
        else
        {
            gPokenavState->trainerEyesNameSprites[i] = NULL;
        }

        tileOffset += 8;
    }
}

void DestroyTrainerEyesNameSprites(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavState->trainerEyesNameSprites); i++)
    {
        if (gPokenavState->trainerEyesNameSprites[i])
            DestroySprite(gPokenavState->trainerEyesNameSprites[i]);
    }

    FreeSpriteTilesByTag(GFXTAG_TRAINER_EYES_NAME);
    FreeSpritePaletteByTag(PALTAG_TRAINER_EYES_NAME);
}

void UpdateTrainerEyesNameSprites(u8 *text)
{
    u16 tile;

    BuildTrainerEyesNameSpriteGfx(gPokenavState->spriteGfxBuffers[0], text);
    tile = GetSpriteTileStartByTag(GFXTAG_TRAINER_EYES_NAME);
    if (tile != 0xFFFF)
    DmaCopy32Defvars(3, gPokenavState->spriteGfxBuffers[0], (void *)(OBJ_VRAM0 + TILE_OFFSET_4BPP(tile)), 0x500);
}

u8 *BufferPokenavMonListRowText(u8 *str, u16 listId, u8 displayMode)
{
    return CopyConditionMonNameGender(str, listId, displayMode);
}

u8 *BufferConditionSearchRankText(u8 *dst, u16 num)
{
    return AlignInt1InMenuWindow(StringCopy(dst, gText_Number2), num, 56, 1);
}

u8 *BufferRibbonsMonListIndexText(u8 *dst, u16 index)
{
    u8 *buffer = AlignInt1InMenuWindow(dst, index, 23, 1);
    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR;
    buffer[2] = 1;
    buffer += 3;
    buffer[0] = CHAR_SLASH;
    buffer += 1;
    buffer[0] = EXT_CTRL_CODE_BEGIN;
    buffer[1] = EXT_CTRL_CODE_CLEAR;
    buffer[2] = 1;
    buffer += 3;
    buffer = AlignInt1InMenuWindow(buffer, gPokenavState->lastListIndex + 1, 50, 1);
    return buffer;
}

u32 GetBoxOrPartyMonData(u16 boxId, u16 monId, s32 request, u8 *dst)
{
    if (boxId == TOTAL_BOXES_COUNT) // Party mon.
    {
        if (request == MON_DATA_NICKNAME || request == MON_DATA_OT_NAME)
            return GetMonData(&gPlayerParty[monId], request, dst);
        else
            return GetMonData(&gPlayerParty[monId], request);
    }
    else
    {
        if (request == MON_DATA_NICKNAME || request == MON_DATA_OT_NAME)
            return GetBoxMonData(&gPokemonStorage.boxes[boxId][monId], request, dst);
        else
            return GetBoxMonData(&gPokemonStorage.boxes[boxId][monId], request);
    }
}

void SetMonMarkings(u16 box, u16 monIndex, u8 markings)
{
    if (box == TOTAL_BOXES_COUNT)
        SetMonData(&gPlayerParty[monIndex], MON_DATA_MARKINGS, &markings);
    else
        SetBoxMonData(&gPokemonStorage.boxes[box][monIndex], MON_DATA_MARKINGS, &markings);
}

static void CopyMonNameGenderLocation(s16 listId, u8 loadId)
{
    u8 boxId;
    u8 hasMon = gPokenavState->monData[listId].hasMon;
    if (hasMon)
    {
        BufferPokenavMonListRowText(gPokenavState->nameText[loadId], listId, 0);
        boxId = gPokenavState->monData[listId].boxId;
        if (boxId == TOTAL_BOXES_COUNT)
            AlignStringInMenuWindow(gPokenavState->locationText[loadId], gText_InParty, 64, 0);
        else
            AlignStringInMenuWindow(gPokenavState->locationText[loadId], gPokemonStorage.boxNames[boxId], 64, 0);

        gPokenavState->conditionMonIsValid[loadId] = 1;
    }
    else
    {
        AlignStringInMenuWindow(gPokenavState->nameText[loadId], gText_EmptyString, 104, 0);
        AlignStringInMenuWindow(gPokenavState->locationText[loadId], gText_EmptyString, 64, 0);
        gPokenavState->conditionMonIsValid[loadId] = hasMon;
    }
}

static void GetMonConditionGraphData(s16 listId, u8 loadId)
{
    u16 i;
    u16 boxId;
    u16 monId;

    if (gPokenavState->monData[listId].hasMon)
    {
        boxId = gPokenavState->monData[listId].boxId;
        monId = gPokenavState->monData[listId].monId;
        gPokenavState->graph.conditions[loadId][CONDITION_COOL] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_COOL, NULL);
        gPokenavState->graph.conditions[loadId][CONDITION_TOUGH] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_TOUGH, NULL);
        gPokenavState->graph.conditions[loadId][CONDITION_SMART] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SMART, NULL);
        gPokenavState->graph.conditions[loadId][CONDITION_CUTE] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_CUTE, NULL);
        gPokenavState->graph.conditions[loadId][CONDITION_BEAUTY] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_BEAUTY, NULL);

        gPokenavState->numSparkles[loadId] = GET_NUM_CONDITION_SPARKLES(GetBoxOrPartyMonData(boxId, monId, MON_DATA_SHEEN, NULL));

        gPokenavState->monMarks[loadId] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_MARKINGS, NULL);
        ConditionGraph_CalcPositions(gPokenavState->graph.conditions[loadId], gPokenavState->graph.savedPositions[loadId]);
    }
    else
    {
        for (i = 0; i < CONDITION_COUNT; i++)
        {
            gPokenavState->graph.conditions[loadId][i] = 0;
            gPokenavState->graph.savedPositions[loadId][i].x = CONDITION_GRAPH_CENTER_X;
            gPokenavState->graph.savedPositions[loadId][i].y = CONDITION_GRAPH_CENTER_Y;
        }
    }
}

static void ConditionGraphDrawMonPic(s16 listId, u8 loadId)
{
    u16 species;
    u32 otId;
    u32 personality;
    u16 boxId;
    u16 monId;

    if (gPokenavState->monData[listId].hasMon)
    {
        boxId = gPokenavState->monData[listId].boxId;
        monId = gPokenavState->monData[listId].monId;
        species = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SPECIES_OR_EGG, NULL);
        otId = GetBoxOrPartyMonData(boxId, monId, MON_DATA_OT_ID, NULL);
        personality = GetBoxOrPartyMonData(boxId, monId, MON_DATA_PERSONALITY, NULL);

        HandleLoadSpecialPokePic(
            &gMonFrontPicTable[species],
            gMonFrontPicCoords[species].size,
            1,
            gPokenavState->spriteGfxScratchBuffer,
            gPokenavState->spriteGfxBuffers[loadId],
            species,
            personality);

        LZ77UnCompWram(GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality), gPokenavState->portraitPaletteBuffers[loadId]);
        gPokenavState->conditionMonSpecies[loadId] = species;
    }
}

static void LoadMonInfo(s16 listId, u8 loadId)
{
    CopyMonNameGenderLocation(listId, loadId);
    GetMonConditionGraphData(listId, loadId);
    ConditionGraphDrawMonPic(listId, loadId);
}

void ResetPokenavMonList(void)
{
    gPokenavState->listCount = 0;
}

static void InsertMonListItem(struct PokenavMonListItem *item)
{
    u16 left, right, insertionIdx;

    left = 0;
    right = gPokenavState->listCount;
    insertionIdx = left + (right - left) / 2;
    while (right != insertionIdx)
    {
        if (item->data > gPokenavState->monData[insertionIdx].data)
            right = insertionIdx;
        else
            left = insertionIdx + 1;
        insertionIdx = left + (right - left) / 2;
    }

    for (right = gPokenavState->listCount; right > insertionIdx; right--)
    {
        gPokenavState->monData[right] = gPokenavState->monData[right - 1];
    }

    gPokenavState->monData[insertionIdx] = *item;
    gPokenavState->listCount++;
}

void FinalizePokenavMonListRanks(void)
{
    u16 i;

    gPokenavState->monData[0].rank = 1;
    for (i = 1; i < gPokenavState->listCount; i++)
    {
        if (gPokenavState->monData[i].data == gPokenavState->monData[i - 1].data)
            gPokenavState->monData[i].rank = gPokenavState->monData[i - 1].rank;
        else
            gPokenavState->monData[i].rank = i + 1;
    }

    gPokenavState->selectedIndexOffset = 0;
    gPokenavState->windowTopIndex = 0;
    gPokenavState->listSelectedIndex = 0;
    gPokenavState->lastVisibleListIndex = gPokenavState->listCount <= POKENAV_LIST_ROWS ? (gPokenavState->listCount - 1) : POKENAV_LIST_ROWS - 1;
    gPokenavState->lastListIndex = gPokenavState->listCount - 1;
    gPokenavState->hasListScrollArrows = gPokenavState->lastListIndex >= POKENAV_LIST_ROWS;
}

static void LoadInitialMonInfo(void)
{
    s16 nextSelection;
    s16 prevSelection;

    LoadMonInfo(gPokenavState->currIndex, 0);
    CreateOrUpdatePokenavPortraitSprite(0);
    if (gPokenavState->conditionListCount == 1)
    {
        gPokenavState->loadId = 0;
        gPokenavState->nextLoadIdDown = 0;
        gPokenavState->nextLoadIdUp = 0;
    }
    else
    {
        gPokenavState->loadId = 0;
        gPokenavState->nextLoadIdDown = 1;
        gPokenavState->nextLoadIdUp = 2;

        nextSelection = gPokenavState->currIndex + 1;
        if (nextSelection >= gPokenavState->conditionListCount)
            nextSelection = 0;

        prevSelection = gPokenavState->currIndex - 1;
        if (prevSelection < 0)
            prevSelection = gPokenavState->conditionListCount - 1;

        LoadMonInfo(nextSelection, 1);
        LoadMonInfo(prevSelection, 2);
    }
}

void InitPartyConditionListParameters(void)
{
    u16 i, numMons;

    for (i = 0, numMons = 0; i < gPokenavState->playerPartyCount; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            gPokenavState->monData[numMons].boxId = TOTAL_BOXES_COUNT;
            gPokenavState->monData[numMons].monId = i;
            gPokenavState->monData[numMons].rank = numMons + 1;
            gPokenavState->monData[numMons].hasMon = 1;
            numMons++;
        }
    }

    gPokenavState->monData[numMons].boxId = 0;
    gPokenavState->monData[numMons].monId = 0;
    gPokenavState->monData[numMons].rank = 0;
    gPokenavState->monData[numMons].hasMon = 0;
    gPokenavState->currIndex = 0;
    gPokenavState->conditionListCount = numMons + 1;
    LoadInitialMonInfo();
    gPokenavState->canScrollConditionGraph = 1;
}

void InitSearchResultsConditionList(void)
{
    gPokenavState->currIndex = gPokenavState->listSelectedIndex;
    LoadInitialMonInfo();

    if (gPokenavState->lastListIndex == 0)
        gPokenavState->canScrollConditionGraph = 0;
    else
        gPokenavState->canScrollConditionGraph = 1;
}

void InitConditionSearchResults(void)
{
    gPokenavState->boxId = 0;
    gPokenavState->monId = 0;
    ResetPokenavMonList();

    if (!gPokenavState->isLinkActive)
        while (BuildConditionSearchResultsStep());
}

bool8 BuildConditionSearchResultsStep(void)
{
    u16 i;
    int mask;
    int firstSlot;
    int nextValue;
    struct PokenavMonListItem item;

    switch (gPokenavState->boxId)
    {
    default:
        item.hasMon = 1;
        for (i = 0; i < 15; i++)
        {

            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavState->boxId][gPokenavState->monId], MON_DATA_SPECIES)
                && !GetBoxMonData(&gPokemonStorage.boxes[gPokenavState->boxId][gPokenavState->monId], MON_DATA_IS_EGG))
            {
                item.boxId = gPokenavState->boxId;
                item.monId = gPokenavState->monId;
                item.data = GetBoxMonData(
                    &gPokemonStorage.boxes[gPokenavState->boxId][gPokenavState->monId],
                    gPokenavState->conditionDataId);
                InsertMonListItem(&item);
            }

            nextValue = gPokenavState->monId + 1;
            firstSlot = 0;
            do
            {
                gPokenavState->monId = nextValue;
                mask = 0xFF;
            } while (0);
            if (gPokenavState->monId == IN_BOX_COUNT)
            {
                gPokenavState->monId = firstSlot;
                do
                {
                    nextValue = gPokenavState->boxId + 1;
                    gPokenavState->boxId = nextValue;
                    nextValue &= mask;
                } while (0);
                if (nextValue == TOTAL_BOXES_COUNT)
                    break;
            }
        }
        break;
    case TOTAL_BOXES_COUNT:
        item.hasMon = 1;
        item.boxId = TOTAL_BOXES_COUNT;
        for (i = 0; i < gPokenavState->playerPartyCount; i++)
        {
            if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            {
                item.monId = i;
                item.data = GetMonData(&gPlayerParty[i], gPokenavState->conditionDataId);
                InsertMonListItem(&item);
            }
        }

        FinalizePokenavMonListRanks();
        gPokenavState->conditionListCount = gPokenavState->listCount;
        gPokenavState->boxId++;
        break;
    case 15:
        return FALSE;
    }

    return TRUE;
}

void DoConditionGraphEnterTransition(void)
{
    ConditionGraph_SetNewPositions(gPokenavState->graph.savedPositions[CONDITION_GRAPH_LOAD_MAX - 1], gPokenavState->graph.savedPositions[gPokenavState->loadId]);
    ConditionGraph_TryUpdate();
}

bool8 ConditionMenu_UpdateMonEnter(void)
{
    bool8 graphUpdating = ConditionGraph_TryUpdate();
    bool8 monUpdating = MoveConditionMonOnscreen();

    return (graphUpdating || monUpdating);
}

void DoConditionGraphExitTransition(void)
{
    if (gPokenavState->inSearchMode || gPokenavState->currIndex != gPokenavState->playerPartyCount)
        ConditionGraph_SetNewPositions(gPokenavState->graph.savedPositions[gPokenavState->loadId], gPokenavState->graph.savedPositions[CONDITION_GRAPH_LOAD_MAX - 1]);
}

bool8 ConditionMenu_UpdateMonExit(void)
{
    bool8 graphUpdating = ConditionGraph_TryUpdate();
    bool8 monUpdating = MoveConditionMonOffscreen();

    return (graphUpdating || monUpdating);
}

void UpdateSelection(bool8 moveUp)
{
    u16 newLoadId;
    bool8 startedOnMon;
    bool8 endedOnMon;

    if (moveUp)
        newLoadId = gPokenavState->nextLoadIdUp;
    else
        newLoadId = gPokenavState->nextLoadIdDown;

    ConditionGraph_SetNewPositions(gPokenavState->graph.savedPositions[gPokenavState->loadId], gPokenavState->graph.savedPositions[newLoadId]);
    startedOnMon = gPokenavState->monData[gPokenavState->currIndex].hasMon;
    if (moveUp)
    {
        gPokenavState->nextLoadIdUp = gPokenavState->nextLoadIdDown;
        gPokenavState->nextLoadIdDown = gPokenavState->loadId;
        gPokenavState->loadId = newLoadId;
        gPokenavState->toLoadId = gPokenavState->nextLoadIdUp;

        gPokenavState->currIndex = gPokenavState->currIndex
                                     ? gPokenavState->currIndex - 1
                                     : gPokenavState->conditionListCount - 1;
        gPokenavState->toLoadListIndex = gPokenavState->currIndex
                                     ? gPokenavState->currIndex - 1
                                     : gPokenavState->conditionListCount - 1;
    }
    else
    {
        gPokenavState->nextLoadIdDown = gPokenavState->nextLoadIdUp;
        gPokenavState->nextLoadIdUp = gPokenavState->loadId;
        gPokenavState->loadId = newLoadId;
        gPokenavState->toLoadId = gPokenavState->nextLoadIdDown;

        gPokenavState->currIndex = (gPokenavState->currIndex < gPokenavState->conditionListCount - 1)
                                     ? gPokenavState->currIndex + 1
                                     : 0;
        gPokenavState->toLoadListIndex = (gPokenavState->currIndex < gPokenavState->conditionListCount - 1)
                                     ? gPokenavState->currIndex + 1
                                     : 0;
    }

    endedOnMon = gPokenavState->monData[gPokenavState->currIndex].hasMon;
    if (!startedOnMon)
        gPokenavState->loadNewSelection = LoadNewSelection_CancelToMon;
    else if (!endedOnMon)
        gPokenavState->loadNewSelection = LoadNewSelection_MonToCancel;
    else
        gPokenavState->loadNewSelection = LoadNewSelection_MonToMon;

    gPokenavState->helperState = 0;
}

bool8 UpdateConditionGraphMonScroll(void)
{
    return gPokenavState->loadNewSelection();
}

static bool8 LoadNewSelection_CancelToMon(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        CreateOrUpdatePokenavPortraitSprite(gPokenavState->loadId);
        UpdateConditionGraphMenuWindows(gPokenavState->loadId);
        gPokenavState->helperState++;
        // fall through
    case 1:
        if (!ConditionMenu_UpdateMonEnter())
        {
            LoadMonInfo(gPokenavState->toLoadListIndex, gPokenavState->toLoadId);
            gPokenavState->helperState++;
        }
        break;
    case 2:
        return FALSE;
    }

    return TRUE;
}

static bool8 LoadNewSelection_MonToCancel(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        if (!ConditionMenu_UpdateMonExit())
        {
            UpdateConditionGraphMenuWindows(gPokenavState->loadId);
            LoadMonInfo(gPokenavState->toLoadListIndex, gPokenavState->toLoadId);
            gPokenavState->helperState++;
        }
        break;
    case 1:
        return FALSE;
    }

    return TRUE;
}

static bool8 LoadNewSelection_MonToMon(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        ConditionGraph_TryUpdate();
        if (!MoveConditionMonOffscreen())
        {
            CreateOrUpdatePokenavPortraitSprite(gPokenavState->loadId);
            UpdateConditionGraphMenuWindows(gPokenavState->loadId);
            gPokenavState->helperState++;
        }
        break;
    case 1:
        if (!ConditionMenu_UpdateMonEnter())
            gPokenavState->helperState++;
        break;
    case 2:
        LoadMonInfo(gPokenavState->toLoadListIndex, gPokenavState->toLoadId);
        return FALSE;
    }

    return TRUE;
}

void ConditionGraph_SetNewPositions(struct UCoords16 *old, struct UCoords16 *new)
{
    u16 i, j;
    s32 coord, increment;

    for (i = 0; i < CONDITION_COUNT; i++)
    {
        coord = old[i].x << 8;
        increment = ((new[i].x - old[i].x) << 8) / CONDITION_GRAPH_UPDATE_STEPS;
        for (j = 0; j < CONDITION_GRAPH_UPDATE_STEPS - 1; j++)
        {
            gPokenavState->graph.newPositions[j][i].x = SHIFT_RIGHT_ADJUSTED(coord, 8);
            coord += increment;
        }
        gPokenavState->graph.newPositions[j][i].x = new[i].x;

        coord = old[i].y << 8;
        increment = ((new[i].y - old[i].y) << 8) / CONDITION_GRAPH_UPDATE_STEPS;
        for (j = 0; j < CONDITION_GRAPH_UPDATE_STEPS - 1; j++)
        {
            gPokenavState->graph.newPositions[j][i].y = SHIFT_RIGHT_ADJUSTED(coord, 8);
            coord += increment;
        }
        gPokenavState->graph.newPositions[j][i].y = new[i].y;
    }

    gPokenavState->graph.updateCounter = 0;
}

bool8 ConditionGraph_TryUpdate(void)
{
    if (gPokenavState->graph.updateCounter < CONDITION_GRAPH_UPDATE_STEPS)
    {
        ConditionGraph_Update(gPokenavState->graph.newPositions[gPokenavState->graph.updateCounter++]);
        return gPokenavState->graph.updateCounter != CONDITION_GRAPH_UPDATE_STEPS;
    }
    else
    {
        return FALSE;
    }
}

void StartPokeblockConditionGraphReset(struct UCoords16 *old, struct UCoords16 *new)
{
    ConditionGraph_SetNewPositions(old, new);
}

bool8 UpdatePokeblockConditionGraphReset(void)
{
    return ConditionGraph_TryUpdate();
}

void ConditionGraph_Update(struct UCoords16 *positions)
{
    u16 i;

    for (i = 0; i < CONDITION_COUNT; i++)
        gPokenavState->graph.curPositions[i] = positions[i];

    gPokenavState->graph.needsDraw = TRUE;
}

void ConditionGraph_CalcPositions(u8 *conditions, struct UCoords16 *positions)
{
    u8 lineLength, sinIdx;
    s8 posIdx;
    u16 i;

    // Cool is straight up-and-down (not angled), so no need for Sin
    lineLength = gConditionToLineLength[*(conditions++)];
    positions[GRAPH_COOL].x = CONDITION_GRAPH_CENTER_X;
    positions[GRAPH_COOL].y = CONDITION_GRAPH_CENTER_Y - lineLength;

    sinIdx = 64;
    posIdx = GRAPH_COOL;
    for (i = 1; i < CONDITION_COUNT; i++)
    {
        sinIdx += 51;
        if (--posIdx < 0)
            posIdx = CONDITION_COUNT - 1;

        if (posIdx == GRAPH_CUTE)
            sinIdx++;

        lineLength = gConditionToLineLength[*(conditions++)];
        positions[posIdx].x = CONDITION_GRAPH_CENTER_X + ((lineLength * gSineTable[64 + sinIdx]) >> 8);
        positions[posIdx].y = CONDITION_GRAPH_CENTER_Y - ((lineLength * gSineTable[sinIdx]) >> 8);

        if (posIdx <= GRAPH_CUTE && (lineLength != 32 || posIdx != GRAPH_CUTE))
            positions[posIdx].x++;
    }
}

void CalcPokeblockConditionGraphPositions(u8 *conditions, struct UCoords16 positions[])
{
    ConditionGraph_CalcPositions(conditions, positions);
}

static void ConditionGraph_CalcLine(u16 *scanline, struct UCoords16 *pos1, struct UCoords16 *pos2, bool8 dir, u16 *overflowScanline)
{
    u16 i, height, top, bottom, x2;
    u16 *ptr;
    s32 x, xIncrement = 0;

    if (pos1->y < pos2->y)
    {
        top = pos1->y;
        bottom = pos2->y;
        x = pos1->x << 10;
        x2 = pos2->x;
        height = bottom - top;
        if (height != 0)
            xIncrement = ((x2 - pos1->x) << 10) / height;
    }
    else
    {
        bottom = pos1->y;
        top = pos2->y;
        x = pos2->x << 10;
        x2 = pos1->x;
        height = bottom - top;
        if (height != 0)
            xIncrement = ((x2 - pos2->x) << 10) / height;
    }

    height++;
    if (overflowScanline == NULL)
    {
        scanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        for (i = 0; i < height; i++)
        {
            scanline[dir] = SHIFT_RIGHT_ADJUSTED(x, 10) + dir;
            x += xIncrement;
            scanline += 2;
        }

        ptr = scanline - 2;
    }
    else if (xIncrement > 0)
    {
        overflowScanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        // Less readable than the other loops, but it has to be written this way to match.
        for (i = 0; i < height; overflowScanline[dir] = SHIFT_RIGHT_ADJUSTED(x, 10) + dir, x += xIncrement, overflowScanline += 2, i++)
        {
            if (x >= (CONDITION_GRAPH_CENTER_X << 10))
                break;
        }

        gPokenavState->graph.bottom = top + i;
        scanline += (gPokenavState->graph.bottom - CONDITION_GRAPH_TOP_Y) * 2;
        for (; i < height; i++)
        {
            scanline[dir] = SHIFT_RIGHT_ADJUSTED(x, 10) + dir;
            x += xIncrement;
            scanline += 2;
        }

        ptr = scanline - 2;
    }
    else if (xIncrement < 0)
    {
        scanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        for (i = 0; i < height; i++)
        {
            scanline[dir] = SHIFT_RIGHT_ADJUSTED(x, 10) + dir;
            if (x < (CONDITION_GRAPH_CENTER_X << 10))
            {
                scanline[dir] = CONDITION_GRAPH_CENTER_X;
                break;
            }
            x += xIncrement;
            scanline += 2;
        }

        gPokenavState->graph.bottom = top + i;
        overflowScanline += (gPokenavState->graph.bottom - CONDITION_GRAPH_TOP_Y) * 2;
        for (; i < height; i++)
        {
            overflowScanline[dir] = SHIFT_RIGHT_ADJUSTED(x, 10) + dir;
            x += xIncrement;
            overflowScanline += 2;
        }

        ptr = overflowScanline - 2;
    }
    else
    {
        gPokenavState->graph.bottom = top;
        scanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        overflowScanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        scanline[1] = pos1->x + 1;
        overflowScanline[0] = pos2->x;
        overflowScanline[1] = CONDITION_GRAPH_CENTER_X;
        return;
    }

    ptr[dir] = dir + x2;
}

static void ConditionGraph_CalcRightHalf(struct UCoords16 *curPositions)
{
    u16 i, y, bottom;

    // Calculate Cool -> Beauty line
    if (curPositions[GRAPH_COOL].y < curPositions[GRAPH_BEAUTY].y)
    {
        y = curPositions[GRAPH_COOL].y;
        ConditionGraph_CalcLine(gPokenavState->graph.scanlineRight[0], &curPositions[GRAPH_COOL], &curPositions[GRAPH_BEAUTY], TRUE, NULL);
    }
    else
    {
        y = curPositions[GRAPH_BEAUTY].y;
        ConditionGraph_CalcLine(gPokenavState->graph.scanlineRight[0], &curPositions[GRAPH_BEAUTY], &curPositions[GRAPH_COOL], FALSE, NULL);
    }

    // Calculate Beauty -> Cute line
    ConditionGraph_CalcLine(gPokenavState->graph.scanlineRight[0], &curPositions[GRAPH_BEAUTY], &curPositions[GRAPH_CUTE], TRUE, NULL);

    // Calculate Cute -> Smart line (includes left scanline because this crosses the halfway point)
    i = (curPositions[GRAPH_CUTE].y <= curPositions[GRAPH_SMART].y);
    ConditionGraph_CalcLine(gPokenavState->graph.scanlineRight[0], &curPositions[GRAPH_CUTE], &curPositions[GRAPH_SMART], i, gPokenavState->graph.scanlineLeft[0]);

    // Clear down to new top
    for (i = CONDITION_GRAPH_TOP_Y; i < y; i++)
    {
        gPokenavState->graph.scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->graph.scanlineRight[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

    for (i = curPositions[GRAPH_COOL].y; i <= gPokenavState->graph.bottom; i++)
        gPokenavState->graph.scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = CONDITION_GRAPH_CENTER_X;

    // Clear after new bottom
    bottom = max(gPokenavState->graph.bottom, curPositions[GRAPH_CUTE].y);
    for (i = bottom + 1; i <= CONDITION_GRAPH_BOTTOM_Y; i++)
    {
        gPokenavState->graph.scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->graph.scanlineRight[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

//    for (i = 56; i < 122; i++)
//    {
//        if (gPokenavState->graph.scanlineRight[i - 56][0] == 0 && gPokenavState->graph.scanlineRight[i - 56][1] != 0)
//            gPokenavState->graph.scanlineRight[i - 56][0] = 155;
//    }
}

static void ConditionGraph_CalcLeftHalf(struct UCoords16 *curPositions)
{
    u16 i, y, bottom;

    // Calculate Cool -> Tough line
    if (curPositions[GRAPH_COOL].y < curPositions[GRAPH_TOUGH].y)
    {
        y = curPositions[GRAPH_COOL].y;
        ConditionGraph_CalcLine(gPokenavState->graph.scanlineLeft[0], &curPositions[GRAPH_COOL], &curPositions[GRAPH_TOUGH], FALSE, NULL);
    }
    else
    {
        y = curPositions[GRAPH_TOUGH].y;
        ConditionGraph_CalcLine(gPokenavState->graph.scanlineLeft[0], &curPositions[GRAPH_TOUGH], &curPositions[GRAPH_COOL], TRUE, NULL);
    }

    // Calculate Tough -> Smart line
    ConditionGraph_CalcLine(gPokenavState->graph.scanlineLeft[0], &curPositions[GRAPH_TOUGH], &curPositions[GRAPH_SMART], FALSE, NULL);

    // Clear down to new top
    for (i = CONDITION_GRAPH_TOP_Y; i < y; i++)
    {
        gPokenavState->graph.scanlineLeft[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->graph.scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

    for (i = curPositions[GRAPH_COOL].y; i <= gPokenavState->graph.bottom; i++)
        gPokenavState->graph.scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = CONDITION_GRAPH_CENTER_X;

    // Clear after new bottom
    bottom = max(gPokenavState->graph.bottom, curPositions[GRAPH_SMART].y + 1);
    for (i = bottom; i <= CONDITION_GRAPH_BOTTOM_Y; i++)
    {
        gPokenavState->graph.scanlineLeft[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->graph.scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

//    for (i = 0; i < 66; i++)
//    {
//        if (gPokenavState->graph.scanlineLeft[i][0] >= gPokenavState->graph.scanlineLeft[i][1])
//        {
//            gPokenavState->graph.scanlineLeft[i][1] = 0;
//            gPokenavState->graph.scanlineLeft[i][0] = 0;
//        }
//    }
}

void ConditionGraph_InitResetScanline(void)
{
    gPokenavState->graph.scanlineResetState = 0;
}

extern const struct ScanlineEffectParams gConditionGraphScanline;

bool8 ConditionGraph_ResetScanline(void)
{
    s32 i;
    struct ScanlineEffectParams params;

    switch (gPokenavState->graph.scanlineResetState)
    {
    case 0:
        ScanlineEffect_Clear();
        for (i = 0; i < 16; i++)
        {
            gScanlineEffectRegBuffers[0][16 + 2 * i] = WIN_RANGE(0, DISPLAY_WIDTH - 1);
            gScanlineEffectRegBuffers[0][17 + 2 * i] = WIN_RANGE(0, DISPLAY_WIDTH - 1);
            gScanlineEffectRegBuffers[1][16 + 2 * i] = WIN_RANGE(0, DISPLAY_WIDTH - 1);
            gScanlineEffectRegBuffers[1][17 + 2 * i] = WIN_RANGE(0, DISPLAY_WIDTH - 1);
        }
        gPokenavState->graph.scanlineResetState++;
        return TRUE;
    case 1:
        params = gConditionGraphScanline;
        ScanlineEffect_SetParams(params);
        gPokenavState->graph.scanlineResetState++;
        break;
    }
    return FALSE;
}

void StopConditionGraphScanlineEffect(void)
{
    gScanlineEffect.state = 3;
    ScanlineEffect_InitHBlankDmaTransfer();
}

void ConditionGraph_Draw(void)
{
    u16 i;

    if (!gPokenavState->graph.needsDraw)
        return;

    ConditionGraph_CalcRightHalf(gPokenavState->graph.curPositions);
    ConditionGraph_CalcLeftHalf(gPokenavState->graph.curPositions);

    for (i = 0; i < CONDITION_GRAPH_HEIGHT; i++)
    {
        // Draw right half
        gScanlineEffectRegBuffers[1][(i + CONDITION_GRAPH_TOP_Y - 1) * 2 + 0] = // double assignment
        gScanlineEffectRegBuffers[0][(i + CONDITION_GRAPH_TOP_Y - 1) * 2 + 0] = (gPokenavState->graph.scanlineRight[i][0] << 8) | (gPokenavState->graph.scanlineRight[i][1]);
        // Draw left half
        gScanlineEffectRegBuffers[1][(i + CONDITION_GRAPH_TOP_Y - 1) * 2 + 1] = // double assignment
        gScanlineEffectRegBuffers[0][(i + CONDITION_GRAPH_TOP_Y - 1) * 2 + 1] = (gPokenavState->graph.scanlineLeft[i][0] << 8) | (gPokenavState->graph.scanlineLeft[i][1]);
    }

    gPokenavState->graph.needsDraw = FALSE;
}

void ConditionGraph_DrawAtYOffset(u8 yOffset)
{
    u16 i, scanlineOffset;

    if (!gPokenavState->graph.needsDraw)
        return;

    ConditionGraph_CalcRightHalf(gPokenavState->graph.curPositions);
    ConditionGraph_CalcLeftHalf(gPokenavState->graph.curPositions);

    scanlineOffset = 2 * ((CONDITION_GRAPH_TOP_Y - 1) - yOffset);
    for (i = 0; i < CONDITION_GRAPH_HEIGHT; i++)
    {
        // Draw right half
        gScanlineEffectRegBuffers[1][scanlineOffset + 0] = // double assignment
        gScanlineEffectRegBuffers[0][scanlineOffset + 0] = (gPokenavState->graph.scanlineRight[i][0] << 8) | (gPokenavState->graph.scanlineRight[i][1]);
        // Draw left half
        gScanlineEffectRegBuffers[1][scanlineOffset + 1] = // double assignment
        gScanlineEffectRegBuffers[0][scanlineOffset + 1] = (gPokenavState->graph.scanlineLeft[i][0] << 8) | (gPokenavState->graph.scanlineLeft[i][1]);
        scanlineOffset += 2;
    }

    gPokenavState->graph.needsDraw = FALSE;
}

u8 HandlePokenavListDpadInput(void)
{
    if (JOY_REPEAT(DPAD_UP))
    {
        return PokenavList_MoveCursorUp();
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        return PokenavList_MoveCursorDown();
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        return PokenavList_PageUp();
    }
    else if (JOY_REPEAT(DPAD_RIGHT))
    {
        return PokenavList_PageDown();
    }
    else
    {
        return 0;
    }
}

u8 PokenavList_MoveCursorUp(void)
{
    if (gPokenavState->listSelectedIndex == 0)
    {
        return 0;
    }
    if (gPokenavState->hasListScrollArrows != 0 && gPokenavState->selectedIndexOffset == 0)
    {
        MoveListWindow(-1);
        UpdatePokenavListIndicesAfterScroll(-1);
        return 2;
    }
    gPokenavState->selectedIndexOffset--;
    if (gPokenavState->hasListScrollArrows == 0 && gPokenavState->selectedIndexOffset < 0)
    {
        gPokenavState->selectedIndexOffset = gPokenavState->lastVisibleListIndex;
    }
    gPokenavState->listSelectedIndex = gPokenavState->windowTopIndex + gPokenavState->selectedIndexOffset;
    if (gPokenavState->listSelectedIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->listSelectedIndex -= gPokenavState->lastListIndex + 1;
    }
    return 1;
}

u8 PokenavList_MoveCursorDown(void)
{
    if (gPokenavState->listSelectedIndex == gPokenavState->lastListIndex)
    {
        return 0;
    }
    if (gPokenavState->hasListScrollArrows != 0 && gPokenavState->selectedIndexOffset == POKENAV_LIST_ROWS - 1)
    {
        MoveListWindow(1);
        UpdatePokenavListIndicesAfterScroll(1);
        return 2;
    }
    gPokenavState->selectedIndexOffset++;
    if (gPokenavState->hasListScrollArrows == 0 && gPokenavState->selectedIndexOffset > gPokenavState->lastVisibleListIndex)
    {
        gPokenavState->selectedIndexOffset = 0;
    }
    gPokenavState->listSelectedIndex = gPokenavState->windowTopIndex + gPokenavState->selectedIndexOffset;
    if (gPokenavState->listSelectedIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->listSelectedIndex -= gPokenavState->lastListIndex + 1;
    }
    return 1;
}

u8 PokenavList_PageUp(void)
{
    s16 scroll;
    if (gPokenavState->windowTopIndex == 0 || gPokenavState->hasListScrollArrows == 0)
    {
        return 0;
    }
    if (gPokenavState->windowTopIndex < POKENAV_LIST_ROWS)
    {
        scroll = -gPokenavState->windowTopIndex;
    }
    else
    {
        scroll = -POKENAV_LIST_ROWS;
    }
    MoveListWindow(scroll);
    UpdatePokenavListIndicesAfterScroll(scroll);
    return 2;
}

u8 PokenavList_PageDown(void)
{
    s16 scroll;
    if (gPokenavState->lastVisibleListIndex == gPokenavState->lastListIndex || gPokenavState->hasListScrollArrows == 0)
    {
        return 0;
    }
    scroll = gPokenavState->lastListIndex - gPokenavState->lastVisibleListIndex;
    if (scroll > POKENAV_LIST_ROWS)
    {
        scroll = POKENAV_LIST_ROWS;
    }
    MoveListWindow(scroll);
    UpdatePokenavListIndicesAfterScroll(scroll);
    return 2;
}

void UpdatePokenavListIndicesAfterScroll(s16 delta)
{
    gPokenavState->windowTopIndex += delta;
    if (gPokenavState->windowTopIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->windowTopIndex -= gPokenavState->lastListIndex + 1;
    }
    if (gPokenavState->windowTopIndex < 0)
    {
        gPokenavState->windowTopIndex += gPokenavState->lastListIndex + 1;
    }
    gPokenavState->lastVisibleListIndex += delta;
    if (gPokenavState->lastVisibleListIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->lastVisibleListIndex -= gPokenavState->lastListIndex + 1;
    }
    if (gPokenavState->lastVisibleListIndex < 0)
    {
        gPokenavState->lastVisibleListIndex += gPokenavState->lastListIndex + 1;
    }
    gPokenavState->listSelectedIndex += delta;
    if (gPokenavState->listSelectedIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->listSelectedIndex -= gPokenavState->lastListIndex + 1;
    }
    if (gPokenavState->listSelectedIndex < 0)
    {
        gPokenavState->listSelectedIndex += gPokenavState->lastListIndex + 1;
    }
}

void RestorePokenavListSelection(void)
{
    if (gPokenavState->hasListScrollArrows != 0)
    {
        if (gPokenavState->currIndex < gPokenavState->lastListIndex - (POKENAV_LIST_ROWS - 1))
        {
            gPokenavState->selectedIndexOffset = 0;
            gPokenavState->windowTopIndex = gPokenavState->currIndex;
            gPokenavState->listSelectedIndex = gPokenavState->currIndex;
            gPokenavState->lastVisibleListIndex = gPokenavState->windowTopIndex + (POKENAV_LIST_ROWS - 1);
            if (gPokenavState->lastVisibleListIndex > gPokenavState->lastListIndex)
            {
                gPokenavState->lastVisibleListIndex -= gPokenavState->lastListIndex + 1;
            }
        }
        else
        {
            gPokenavState->windowTopIndex = gPokenavState->lastListIndex - (POKENAV_LIST_ROWS - 1);
            gPokenavState->lastVisibleListIndex = gPokenavState->lastListIndex;
            gPokenavState->listSelectedIndex = gPokenavState->currIndex;
            gPokenavState->selectedIndexOffset = POKENAV_LIST_ROWS - 1 - (gPokenavState->lastListIndex -  gPokenavState->listSelectedIndex);
        }
    }
    else
    {
        gPokenavState->selectedIndexOffset = gPokenavState->currIndex;
        gPokenavState->listSelectedIndex = gPokenavState->currIndex;
    }
}

void InitAnyMonHasRibbonScan(void)
{
    gPokenavState->boxId = 0;
    gPokenavState->monId = 0;
    gPokenavState->hasAnyRibbons = 0xFF;
    if (gPokenavState->isLinkActive == 0)
    {
        while (AnyMonHasRibbonScanStep())
            ;
    }
}

bool8 AnyMonHasRibbonScanStep(void)
{
    u16 i;

    if (gPokenavState->hasAnyRibbons != -1)
        return FALSE;

    switch (gPokenavState->boxId)
    {
    default:
        for (i = 0; i < 10; i++)
        {
            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavState->boxId + 0][gPokenavState->monId], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavState->hasAnyRibbons = 1;
                return FALSE;
            }
            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavState->boxId + 7][gPokenavState->monId], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavState->hasAnyRibbons = 1;
                return FALSE;
            }
            if (++gPokenavState->monId >= IN_BOX_COUNT)
            {
                gPokenavState->monId = 0;
                if (++gPokenavState->boxId >= 7)
                {
                    break;
                }
            }
        }
        break;
    case 8:
        return FALSE;
    case 7:
        gPokenavState->hasAnyRibbons = 0;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavState->hasAnyRibbons = 1;
                break;
            }
        }
        gPokenavState->boxId++;
        return FALSE;
    }
    return TRUE;
}

void InitRibbonsMonList(void)
{
    gPokenavState->boxId = 0;
    gPokenavState->monId = 0;
    ResetPokenavMonList();
    if (gPokenavState->isLinkActive == 0)
    {
        while (BuildRibbonsMonListStep())
            ;
    }
}

bool8 BuildRibbonsMonListStep(void)
{
    struct PokenavMonListItem item;
    u8 ribbonCount;
    u16 i;

    switch (gPokenavState->boxId)
    {
    default:
        item.hasMon = 1;
        for (i = 0; i < 15; i++)
        {
            ribbonCount = GetBoxMonData(&gPokemonStorage.boxes[gPokenavState->boxId][gPokenavState->monId + 0], MON_DATA_RIBBON_COUNT);
            if (ribbonCount != 0)
            {
                item.boxId = gPokenavState->boxId;
                item.monId = gPokenavState->monId;
                item.data = ribbonCount;
                InsertMonListItem(&item);
            }
            if (++gPokenavState->monId == IN_BOX_COUNT)
            {
                gPokenavState->monId = 0;
                if (++gPokenavState->boxId == TOTAL_BOXES_COUNT)
                    break;
            }
        }
        break;
    case 15:
        return FALSE;
    case TOTAL_BOXES_COUNT:
        item.hasMon = 1;
        item.boxId = TOTAL_BOXES_COUNT;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            ribbonCount = GetMonData(&gPlayerParty[i], MON_DATA_RIBBON_COUNT);
            if (ribbonCount != 0)
            {
                item.monId = i;
                item.data = ribbonCount;
                InsertMonListItem(&item);
            }
        }
        FinalizePokenavMonListRanks();
        gPokenavState->boxId++;
        return FALSE;
    }
    return TRUE;
}

static u8 *CopyConditionMonNameGender(u8 *str, u16 listId, u8 displayMode)
{
    u8 *dest = str;
    u8 boxId = gPokenavState->monData[listId].boxId;
    u8 monId = gPokenavState->monData[listId].monId;
    u16 species;
    u16 level;
    u8 gender;

    if (!GetBoxOrPartyMonData(boxId, monId, MON_DATA_IS_EGG, NULL))
    {
        GetBoxOrPartyMonData(boxId, monId, MON_DATA_NICKNAME, dest);
        StringGet_Nickname(dest);
        species = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SPECIES, NULL);
        if (boxId == TOTAL_BOXES_COUNT)
        {
            level = GetMonData(&gPlayerParty[monId], MON_DATA_LEVEL);
            gender = GetMonGender(&gPlayerParty[monId]);
        }
        else
        {
            level = GetLevelFromBoxMonExp(&gPokemonStorage.boxes[boxId][monId]);
            gender = GetGenderFromSpeciesAndPersonality(species, GetBoxOrPartyMonData(boxId, monId, MON_DATA_PERSONALITY, NULL));
        }
        if (ShouldHideGenderIcon(species, str))
        {
            gender = MON_GENDERLESS;
        }
        dest += StringLength(dest);

        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_CLEAR_TO; // CLEAR_TO
        dest[2] = 63;
        dest += 3;

        switch (gender)
        {
        case MON_MALE:
            dest[0] = EXT_CTRL_CODE_BEGIN;
            dest[1] = EXT_CTRL_CODE_COLOR; // COLOR
            dest[2] = TEXT_COLOR_WHITE;
            dest[3] = EXT_CTRL_CODE_BEGIN;
            dest[4] = EXT_CTRL_CODE_SHADOW; // SHADOW
            dest[5] = TEXT_COLOR_SKY_BLUE;
            dest[6] = CHAR_MALE;
            dest += 7;
            break;
        case MON_FEMALE:
            dest[0] = EXT_CTRL_CODE_BEGIN;
            dest[1] = EXT_CTRL_CODE_COLOR; // COLOR
            dest[2] = TEXT_COLOR_BLACK2;
            dest[3] = EXT_CTRL_CODE_BEGIN;
            dest[4] = EXT_CTRL_CODE_SHADOW; // SHADOW
            dest[5] = TEXT_COLOR_SILVER;
            dest[6] = CHAR_FEMALE;
            dest += 7;
            break;
        }
        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_COLOR; // COLOR
        dest[2] = TEXT_COLOR_DARK_GRAY;
        dest[3] = EXT_CTRL_CODE_BEGIN;
        dest[4] = EXT_CTRL_CODE_SHADOW; // SHADOW
        dest[5] = TEXT_COLOR_YELLOW;
        dest += 6;

        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_CLEAR_TO; // CLEAR_TO
        dest[2] = 70;
        dest += 3;

        dest[0] = CHAR_SLASH;
        dest[1] = EXT_CTRL_CODE_BEGIN;
        dest[2] = EXT_CTRL_CODE_CLEAR;
        dest[3] = 1;
        dest[4] = CHAR_LV;
        dest += 5;
#if SPANISH
        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_CLEAR;
        dest[2] = 1;
        dest += 3;
#endif

        dest = ConvertIntToDecimalStringSimple(dest, level);
        if (displayMode == 1)
        {
            dest = AlignInt1InMenuWindow(dest, gPokenavState->monData[listId].data, 0x80, 0x01);
        }
        else
        {
            dest[0] = EXT_CTRL_CODE_BEGIN;
            dest[1] = EXT_CTRL_CODE_CLEAR_TO; // CLEAR_TO
            dest[2] = 103;
            dest += 3;
            *dest = EOS;
        }
    }
    else
    {
        *dest = EOS;
    }
    return dest;
}

extern const u16 gRibbonSummaryMonDataFields[];

void GetMonRibbons(void)
{
    u8 ribbonId;
    u32 ribbonFlags;
    u16 i, j;
    u8 numRibbons;
    u8 numVariants;

    CopyConditionMonNameGender(gPokenavState->nameText[0], gPokenavState->listSelectedIndex, 0);
    ConditionGraphDrawMonPic(gPokenavState->listSelectedIndex, 0);
    gPokenavState->currIndex = gPokenavState->listSelectedIndex;
    gPokenavState->ribbonCount = 0;
    ribbonId = 0;
    ribbonFlags = GetBoxOrPartyMonData(gPokenavState->monData[gPokenavState->listSelectedIndex].boxId, gPokenavState->monData[gPokenavState->listSelectedIndex].monId, MON_DATA_RIBBONS, NULL);
    gPokenavState->numGiftRibbons = 0;
    for (i = 0; i < 17; i++)
    {
        switch (gRibbonSummaryMonDataFields[i])
        {
        case MON_DATA_COOL_RIBBON:
        case MON_DATA_BEAUTY_RIBBON:
        case MON_DATA_CUTE_RIBBON:
        case MON_DATA_SMART_RIBBON:
        case MON_DATA_TOUGH_RIBBON:
            numRibbons = ribbonFlags & ((1 << CONTEST_RIBBON_BITS) - 1);
            ribbonFlags >>= CONTEST_RIBBON_BITS;
            numVariants = 4;
            break;
        default:
            numRibbons = ribbonFlags & 1;
            ribbonFlags >>= 1;
            numVariants = 1;
            break;
        };
        for (j = 0; j < numRibbons; j++)
            gPokenavState->ribbonIds[gPokenavState->ribbonCount++] = ribbonId + j;
        if (numRibbons && ribbonId > EFFORT_RIBBON)
            gPokenavState->numGiftRibbons++;
        ribbonId += numVariants;
    }
    if (gPokenavState->ribbonCount != gPokenavState->numGiftRibbons)
    {
        gPokenavState->ribbonCursorCol = 0;
        gPokenavState->ribbonCursorRow = 0;
    }
    else
    {
        gPokenavState->ribbonCursorCol = 0;
        gPokenavState->ribbonCursorRow = GIFT_RIBBON_ROW;
    }
    numRibbons = gPokenavState->ribbonCount - gPokenavState->numGiftRibbons;
    for (i = 0; i < GIFT_RIBBON_ROW; i++)
    {
        if (numRibbons > RIBBONS_PER_ROW - 1)
        {
            gPokenavState->ribbonRowCounts[i] = RIBBONS_PER_ROW;
            numRibbons -= RIBBONS_PER_ROW;
        }
        else
        {
            gPokenavState->ribbonRowCounts[i] = numRibbons;
            numRibbons = 0;
        }
    }
    gPokenavState->ribbonRowCounts[i] = gPokenavState->numGiftRibbons;
}

u8 HandleRibbonsSummaryCursorInput(void)
{
    s8 col = gPokenavState->ribbonCursorCol;
    s8 row = gPokenavState->ribbonCursorRow;
    s8 moved = 1;
    do
    {
        if (JOY_REPEAT(DPAD_UP) && row > 0)
        {
            while (row > 0)
            {
                row--;
                if (gPokenavState->ribbonRowCounts[row] != 0)
                    break;
            }
            if (gPokenavState->ribbonRowCounts[row] != 0)
            {
                if (col >= gPokenavState->ribbonRowCounts[row])
                    col = gPokenavState->ribbonRowCounts[row] - 1;
                break;
            }
            row = gPokenavState->ribbonCursorRow;
        }
        if (JOY_REPEAT(DPAD_DOWN) && row < GIFT_RIBBON_ROW)
        {
            while (row < GIFT_RIBBON_ROW)
            {
                row++;
                if (gPokenavState->ribbonRowCounts[row] != 0)
                    break;
            }
            if (gPokenavState->ribbonRowCounts[row] != 0)
            {
                if (col >= gPokenavState->ribbonRowCounts[row])
                    col = gPokenavState->ribbonRowCounts[row] - 1;
                break;
            }
            row = gPokenavState->ribbonCursorRow;
        }
        if (JOY_REPEAT(DPAD_LEFT))
        {
            if (col > 0)
            {
                col--;
                break;
            }
        }
        if (JOY_REPEAT(DPAD_RIGHT))
        {
            if (col < gPokenavState->ribbonRowCounts[row] - 1)
            {
                col++;
                break;
            }
        }
        moved = 0;
    } while (0);
    if (moved)
    {
        if (col != gPokenavState->ribbonCursorCol || row != gPokenavState->ribbonCursorRow)
        {
            gPokenavState->ribbonCursorCol = col;
            gPokenavState->ribbonCursorRow = row;
        }
        else
            moved = 0;
    }
    return moved;
}

void BeginRibbonsSummaryMonSwitch(s8 direction)
{
    gPokenavState->listSelectedIndex += direction;
    if (gPokenavState->listSelectedIndex < 0)
    {
        gPokenavState->listSelectedIndex = gPokenavState->lastListIndex;
    }
    if (gPokenavState->listSelectedIndex > gPokenavState->lastListIndex)
    {
        gPokenavState->listSelectedIndex = 0;
    }
    gPokenavState->detailSelectionDelta = direction;
    gPokenavState->currIndex = gPokenavState->listSelectedIndex;
    REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ | WININ_WIN0_CLR | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_ALL | WINOUT_WINOBJ_ALL;
    REG_WIN0H = WIN_RANGE(88, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(32, 96);
    gPokenavState->helperState = 0;
}

bool8 UpdateRibbonsSummaryMonSwitch(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        if (!MoveConditionMonOffscreen())
        {
            gPokenavState->helperState++;
        }
        break;
    case 1:
        REG_DISPCNT |= DISPCNT_WIN0_ON;
        ClearRibbonsSummaryDescription();
        GetMonRibbons();
        gPokenavState->helperState++;
        break;
    case 2:
        DrawMonRibbonIcons();
        gPokenavState->helperState++;
        break;
    case 3:
        CopyRibbonsSummaryTilemapToVram();
        gPokenavState->helperState++;
        break;
    case 4:
        ConditionGraphDrawMonPic(gPokenavState->listSelectedIndex, 0);
        gPokenavState->helperState++;
        break;
    case 5:
        CreateOrUpdatePokenavPortraitSprite(0);
        gPokenavState->helperState++;
        break;
    case 6:
        if (!MoveConditionMonOnscreen())
        {
            PrintRibbonsSummaryMonInfo();
            REG_DISPCNT &= ~DISPCNT_WIN0_ON;
            gPokenavState->helperState++;
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    return TRUE;
}
