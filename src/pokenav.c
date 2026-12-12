
// Includes
#include "global.h"
#include "load_save.h"
#include "ewram.h"
#include "main.h"
#include "palette.h"
#include "decompress.h"
#include "trig.h"
#include "data.h"
#include "scanline_effect.h"
#include "pokemon_storage_system.h"
#include "text.h"
#include "menu.h"
#include "landmark.h"
#include "strings.h"
#include "string_util.h"
#include "event_data.h"
#include "pokeblock.h"
#include "overworld.h"
#include "pokemon_summary_screen.h"
#include "link.h"
#include "sound.h"
#include "battle_setup.h"
#include "constants/songs.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "pokenav.h"
#include "graphics.h"
#include "constants/rgb.h"

// Static type declarations

#define RIBBONS_PER_ROW 9
#define GIFT_RIBBON_ROW (1 + (FIRST_GIFT_RIBBON / RIBBONS_PER_ROW)) // Gift ribbons start on a new row after the normal ribbons.

enum {
    RIBBONANIM_NORMAL,
    RIBBONANIM_ZOOM_IN,
    RIBBONANIM_ZOOM_OUT,
};

#define SHIFT_RIGHT_ADJUSTED(n, s) (((n) >> (s)) + (((n) >> ((s) - 1)) & 1))

// Static RAM declarations

EWRAM_DATA u8 gUnknown_020388B0[4] = {};
EWRAM_DATA u16 gUnknown_020388B4 = 0;

extern const u8 gTrainerEyesList_Pal[];
extern const u16 gUnknown_08E9F9E8[];
extern const u16 gMonRibbonListFramePal[];
extern const u8 gUnknown_08E9FC64[];
extern const u8 gTrainerEyesMisc_Gfx[];
extern const u8 gUnknown_08E9FD64[];
extern const u8 gUnknown_08E9FE54[];
extern const u8 gUnknown_08E9FD1C[];
extern const u16 gConditionSearchResultFramePal[];
extern const u8 gTrainerEyesMisc_Pal[];
extern const u16 gPokenavListBackground_Pal[];
extern const u8 gPokenavConditionSearch2_Gfx[];
extern const u16 gConditionGraphData_Pal[];
extern const u8 gGraphData_Tilemap[];
extern const u8 *const gPokenavCityMaps[][2];
extern const u16 gRegionMapCityZoomTiles_Pal[];
extern const u8 gRegionMapCityZoomTiles_Gfx[];
extern const u16 gPokenavBgDotsPal[];
extern const u8 *const gPokenavMainMenuDescriptions[];
extern const u8 *const gPokenavConditionMenuDescriptions[];
extern const u8 *const gPokenavConditionSearchDescriptions[];
extern u8 *gPokenavTileBuffer;
extern const u8 gPokenavMessageBox_Gfx[];
extern const u8 gPokenavBgDotsTiles[];
extern const u8 gPokenavBgDotsTilemap[];
extern const u8 gPokenavDeviceBgTilemap[];
extern const u8 gPokenavDeviceBgTiles[];
extern const u16 gPokenavDeviceBgPal[];
extern const u16 gPokenavMessageBox_Pal[];
extern const u8 gPokenavMessageBox_Tilemap[];
extern const u8 gPokenavHoennMapMisc_Gfx[];
extern const u16 gPokenavHoennMap1_Pal[];
extern void (*const gPokenavListRowPrinters[])(u16, u16);
extern const u8 gTrainerEyesRematchIcon_Tilemap[];
extern const u8 gTrainerEyesBlankRematchIcon_Tilemap[];
extern const u8 *const gTrainerEyeDescriptions[];
extern const u8 gRibbonIconsSmall_Gfx[];
extern const u16 gPokenavRibbonsSummaryBg_Pal[];
extern const u16 gPokenavRibbonsSummary_Pal[];
extern const u16 gRibbonIconPalettes[][16];
extern const u16 gRibbonGfxData[][2];
extern const u8 *const gRibbonDescriptionPointers[][2];
extern const u8 *const gGiftRibbonDescriptionPointers[][2];
extern const u8 gUnknown_08E9FF58[];
extern const u8 gPokenavRibbonPokeView_Gfx[];
extern const u16 gMonFrame_Pal[];
extern const u16 gPokenavRibbonsMonFrame_Pal[];
extern const u8 gPokenavMenuOptions_Gfx[];
extern const u8 gPokenavConditionMenu_Gfx[];
extern const u8 gPokenavConditionSearch_Gfx[];
extern const struct SpriteTemplate gMenuOptionSpriteTemplate;
extern const union AffineAnimCmd *const gAffineAnims_MenuOptionZoom[];
extern const u16 gPokenavMenuOptionBlendAlphas[];
extern const u16 gPokenavMenuOptions1_Pal[];
extern const u16 gPokenavMenuOptions2_Pal[];
extern const u16 gPokenavConditionMenu_Pal[];
extern const u16 gPokenavCondition6_Pal[];
extern const u16 gPokenavCondition7_Pal[];
extern const struct SpriteSheet gSpriteSheet_PokenavBlueLight;
extern const struct SpritePalette gSpritePalette_PokenavBlueLight;
extern const struct SpriteTemplate gRematchBlueLightSpriteTemplate;
extern const u8 gPokenavConditionMenuOptions_Gfx[];
extern const u8 gPokenavConditionMenuOptions2_Gfx[];
extern const u8 gPokenavTrainersEyesHeader_Gfx[];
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
extern const u16 gUnknown_08E9F988[];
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
extern const s16 gConditionSparkleCoords[][2];
extern const u8 gSpinningPokenav_Gfx[];
extern const struct SpritePalette gSpinningPokenavSpritePalette;
extern const struct SpriteTemplate gSpinningPokenavSpriteTemplate;
extern const struct SpritePalette gSpritePalette_TrainerEyesName;
extern const struct SpriteTemplate gSpriteTemplate_TrainerEyesName;

// Static ROM declarations

u8 PokenavList_PageUp(void);
u8 PokenavList_PageDown(void);

// .rodata

extern const u8 gConditionToLineLength[];

// .text

void sub_80EEDE8(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
}

void sub_80EEE08(void)
{
    gPokenavState->unkD160 = 0;
}

void sub_80EEE20(void)
{
    gPokenavState->unkD160 = 0;
    if (!gPokenavState->isLinkActive)
    {
        while (sub_80EEE54())
            ;
    }
}

bool8 sub_80EEE54(void)
{
    switch (gPokenavState->unkD160)
    {
    case 0:
        LZ77UnCompVram(gPokenavHoennMapMisc_Gfx, BG_CHAR_ADDR(3));
        break;
    case 1:
        LZ77UnCompVram(gUnknown_08E99FB0, BG_SCREEN_ADDR(27));
        break;
    case 2:
        LoadPalette(gPokenavHoennMap1_Pal, BG_PLTT_ID(1), PLTT_SIZE_4BPP);
        break;
    case 3:
        sub_80EF58C(0);
        sub_80EF58C(1);
        sub_80EF58C(2);
        break;
    case 4:
        gPokenavState->menuHeaderYOffset = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BG1CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(27) | BGCNT_TXT256x256;
        gPokenavState->unkD160++;
    default:
        return FALSE;
    }
    gPokenavState->unkD160++;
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
    u8 var1;

    CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 0, 0, 17, 2);

    switch (textId)
    {
    case HELPBAR_CONDITION_MON_LIST:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 17, 0, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_RIBBONS_CHECK:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_CONDITION_MON_STATUS:
        var1 = gPokenavState->isLinkActive;
        if (!var1)
        {
            CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 10, 2, 10, 2);
            CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, var1, 6, 7, 2);
        }
        else
        {
            CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        }
        break;
    case HELPBAR_CONDITION_MARKINGS:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 0, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_RIBBONS_MON_LIST:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 20, 2, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_MAP_ZOOMED_IN:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 10, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 7, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_MAP_ZOOMED_OUT:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 20, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 7, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_RIBBONS_LIST:
    case HELPBAR_TRAINER_EYES_LIST:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 0, 2, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case HELPBAR_TRAINER_EYES_CHECK_PAGE:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    }
}

void sub_80EF248(u8 menuType)
{
    gPokenavState->unkD160 = 0;

    if (!gPokenavState->isLinkActive)
    {
        while (sub_80EF284(menuType))
            ;
    }
}

bool8 sub_80EF284(u8 menuType)
{
    switch (gPokenavState->unkD160)
    {
    case 0:
        sub_80EEDE8();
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
        sub_80EF54C(menuType);
        LoadPalette(gPokenavMessageBox_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavDeviceBgPal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);
        CreateMovingBgDotsTask();
        break;
    case 11:
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x256;
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(28) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_EFFECT_NONE;

        gPokenavState->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->unkD160++;
    return TRUE;
}

void PrintCurrentOptionDescription(u8 menuType, u8 cursorPos)
{
    u8 *tileBuffer;
    const u8 *pcText = NULL;

    switch (menuType)
    {
    case 0:
        pcText = gPokenavMainMenuDescriptions[cursorPos];
        break;
    case 1:
        pcText = gPokenavConditionMenuDescriptions[cursorPos];
        break;
    case 2:
        pcText = gPokenavConditionSearchDescriptions[cursorPos];
        break;
    }

    tileBuffer = gPokenavTileBuffer;
    AlignStringInMenuWindow(&tileBuffer[0x800], pcText, 0xC0, 2);
    Menu_PrintText(&tileBuffer[0x800], 3, 17);
}

void sub_80EF490(u8 menuType)
{
    u16 var1, var2;

    if (menuType == 2)
        menuType = 1;

    gPokenavState->unkCE4E = menuType * 30;
    var1 = gPokenavState->unkCE4C;
    var2 = menuType * 30;
    if (var1 < var2)
        gPokenavState->unkCE50 = 2;
    else if (var1 > var2)
        gPokenavState->unkCE50 = -2;
    else
        gPokenavState->unkCE50 = 0;
}

bool8 sub_80EF4F8(void)
{
    u16 *palettes;

    if (gPokenavState->unkCE4C == gPokenavState->unkCE4E)
    {
        return FALSE;
    }
    else
    {
        gPokenavState->unkCE4C = gPokenavState->unkCE50 + gPokenavState->unkCE4C;

        palettes = gPokenavState->palettesCE52;
        LoadPalette(&palettes[gPokenavState->unkCE4C], BG_PLTT_ID(3) + 1, PLTT_SIZEOF(2));
        return TRUE;
    }

}

void sub_80EF54C(u8 menuType)
{
    if (menuType == 2)
        menuType = 1;

    gPokenavState->unkCE4C = menuType * 30;
    LoadPalette(&gPokenavState->palettesCE52[gPokenavState->unkCE4C], BG_PLTT_ID(3) + 1, PLTT_SIZEOF(2));
}

void sub_80EF58C(u8 a)
{
    u16 i;
    u16 * palettes;
    const u16 *var1;

    switch (a)
    {
    case 0:
        for (i = 0; i < 62; i++)
            gPokenavState->palettesCE52[i] = 0;
        break;
    case 1:
        palettes = gPokenavState->palettesCE52;
        var1 = gPokenavBgDotsPal;
        sub_80EF624(&var1[1], &var1[3], 16, 2, palettes);
        break;
    case 2:
        palettes = gPokenavState->palettesCE8E;
        var1 = gPokenavBgDotsPal;
        sub_80EF624(&var1[3], &var1[7], 16, 2, palettes);
        break;
    }
}

void sub_80EF624(const u16 *src, const u16 *dest, u8 c, u8 size, u16 *palettes)
{
    u16 i;
    u16 j;
    u16 *palette;

    for (i = 0; i < size; i++)
    {
        s32 r1 = Q_24_8(GET_R(*src));
        s32 g1 = Q_24_8(GET_G(*src));
        s32 b1 = Q_24_8(GET_B(*src));
        s32 r2 = Q_24_8(GET_R(*dest));
        s32 g2 = Q_24_8(GET_G(*dest));
        s32 b2 = Q_24_8(GET_B(*dest));
        s32 dr = (r2 - r1) / c;
        s32 dg = (g2 - g1) / c;
        s32 db = (b2 - b1) / c;
        u16 rf, gf, bf;

        palette = palettes;
        for (j = 0; j < c - 1; j++)
        {
            rf = Q_24_8_TO_INT(r1);
            gf = Q_24_8_TO_INT(g1);
            bf = Q_24_8_TO_INT(b1);
            *palette = RGB2(rf, gf, bf);
            palette += size;
            r1 += dr;
            g1 += dg;
            b1 += db;
        }
        rf = Q_24_8_TO_INT(r2);
        gf = Q_24_8_TO_INT(g2);
        bf = Q_24_8_TO_INT(b2);
        *palette = RGB2(rf, gf, bf);
        src++;
        dest++;
        palettes++;
    }
}

void sub_80EF740(void)
{
    gPokenavState->unk6DA0 = (gPokenavState->unk6DA0 + 1) & 1;
    if (gPokenavState->unk6DA0)
        gPokenavState->unk6DA2++;

    REG_BG3HOFS = gPokenavState->unk6DA2;
}

void Task_MoveBgDots(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0 || (gPokenavState->unk6DA2 & 0x7) != 0)
    {
        sub_80EF740();
    }
    else
    {
        u16 value = gPokenavState->unk6DA2 & 0x7;
        gPokenavState->unk6DA2 = value;
        gPokenavState->unk6DA0 = value;
        REG_BG3HOFS = value;
    }
}

void CreateMovingBgDotsTask(void)
{
    gPokenavState->unk6DA2 = 0;
    gPokenavState->unk6DA0 = 0;
    gPokenavState->bg3ScrollTaskId = CreateTask(Task_MoveBgDots, 80);
}

void DestroyMovingDotsBgTask(void)
{
    if (FuncIsActiveTask(Task_MoveBgDots))
        DestroyTask(gPokenavState->bg3ScrollTaskId);
}

void sub_80EF840(void)
{
    gPokenavState->unkD160 = 0;

    if (gPokenavState->isLinkActive == 0)
    {
        while (sub_80EF874() != 0)
            ;
    }
}

bool8 sub_80EF874(void)
{
    switch (gPokenavState->unkD160)
    {
    case 0:
        sub_80EEDE8();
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

    gPokenavState->unkD160++;
    return TRUE;
}

asm(".include \"constants/gba_constants.inc\"\n");

void UpdateMapSecInfoWindow(void)
{
    bool8 someBool = FALSE;
    u16 top = 4;
    u16 mapSectionId;
    u8 pos;

    switch (gPokenavState->regionMap.mapSecType)
    {
    case MAPSECTYPE_NONE:
        break;
    case MAPSECTYPE_ROUTE:
    case 4:
        Menu_PrintTextWithLineClearing(gPokenavState->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
        top += 2;
        if (gLinkOpen == TRUE)
        {
            sub_80F1A80();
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
        if (gPokenavState->unkCDCC[mapSectionId][pos] != NULL)
        {
            Menu_BlankWindowRect(14, top, 15, 15);
            Menu_BlankWindowRect(26, top, 28, 15);
            WriteRectCpu(BG_SCREEN_ADDR(31), 16, 6, gPokenavState->unkCDCC[mapSectionId][pos], 0, 0, 10, 10, 10);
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
        sub_80EFD74();
    else
        sub_80EFDA0();
}

void sub_80EFBB0(void)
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
    gPokenavState->unkBC9A = 0;
    gPokenavState->unkBC9B = 0;
    sub_80EFD3C();
}

bool8 DecompressCityMapsStep(void)
{
    u16 i;
    u8 var1;
    u16 var2;

    if (gPokenavState->unkBC9A >= ARRAY_COUNT(gPokenavState->unkCDCC))
        return FALSE;

    var1 = gPokenavState->unkBC9A;
    var2 = gPokenavState->unkBC9B;
    for (i = 0; i < ARRAY_COUNT(gPokenavState->unkCDCC[0]); i++)
    {
        if (gPokenavCityMaps[var1][i] != 0)
        {
            LZ77UnCompVram(gPokenavCityMaps[var1][i], gPokenavState->cityZoomPics[var2]);
            gPokenavState->unkCDCC[var1][i] = gPokenavState->cityZoomPics[var2];
            var2++;
        }
        else
        {
            gPokenavState->unkCDCC[var1][i] = NULL;
        }
    }

    if (++gPokenavState->unkBC9A >= ARRAY_COUNT(gPokenavState->unkCDCC))
        return FALSE;

    gPokenavState->unkBC9B = var2;
    return TRUE;
}

void sub_80EFD3C(void)
{
    gPokenavState->unk769E = 0;
    gPokenavState->unk769C = 47;
    gPokenavState->unk769D = 0;
    gPokenavState->unk769A = 0;
}

void sub_80EFD74(void)
{
    gPokenavState->unk769E = 1;
    if (gPokenavState->unk769D == 1)
        gPokenavState->unk769D = 2;
}

void sub_80EFDA0(void)
{
    WriteRectCpu(BG_SCREEN_ADDR(31), 14, 16, gUnknown_08E9AC2C, 0, 0, 15, 1, 15);
    gPokenavState->unk769E = 0;
}

void sub_80EFDE4(u8 param0)
{
    u16 var1 = 60 - gPokenavState->unk769C;

    if (var1 > 15)
        var1 = 15;

    if (gPokenavState->unk769E != 0)
    {
        WriteRectCpu(BG_SCREEN_ADDR(31), 14, 16, gUnknown_08E9ABB4, gPokenavState->unk769C, 0, var1, 1, 60);

        if (var1 < 15)
        {
            u16 var2 = var1 + 14;

            WriteRectCpu(BG_SCREEN_ADDR(31), var2, 16, gUnknown_08E9ABB4, 0, 0, (u16)(15 - var1), 1, 60);
        }
    }
}

void sub_80EFE7C(void)
{
    u16 var1;
    u8 var2 = gPokenavState->unk769D;

    switch (var2)
    {
    case 0:
        var1 = ++gPokenavState->unk769C;

        if (var1 > 59)
            gPokenavState->unk769C = var2;

        sub_80EFDE4(gPokenavState->unk769E);

        switch (gPokenavState->unk769C)
        {
        case 0:
        case 15:
        case 30:
        case 45:
            gPokenavState->unk769D = 1;
            gPokenavState->unk769A = 0;
            break;
        }
        break;
    case 1:
        var1 = ++gPokenavState->unk769A;
        if (var1 > 120)
        {
            gPokenavState->unk769A = 0;
            gPokenavState->unk769D = 0;
        }
        break;
    case 2:
        sub_80EFDE4(1);
        gPokenavState->unk769D = 1;
        break;
    }
}

void sub_80EFF34(void)
{
    gPokenavState->unkD160 = 0;

    if (gPokenavState->isLinkActive == 0)
    {
        while (sub_80EFF68())
            ;
    }
}

bool8 sub_80EFF68(void)
{
    switch (gPokenavState->unkD160)
    {
    case 0:
        sub_80EEDE8();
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
        sub_80F1614();
        break;
    case 6:
        if (sub_80F162C(0))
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
        LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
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

    gPokenavState->unkD160++;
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

void UpdateConditionGraphMenuWindows(u16 bufferIndex)
{
    Menu_PrintText(gPokenavState->nameText[bufferIndex], 13, 1);

    if (gPokenavState->inSearchMode == 1)
    {
        Menu_PrintText(gPokenavState->locationText[bufferIndex], 13, 3);
        sub_80F443C(gPokenavState->unk8788, gPokenavState->monData[gPokenavState->currIndex].unk2_5);
        Menu_PrintText(gPokenavState->unk8788, 1, 6);
    }
}

void sub_80F0264(u8 a)
{
    gPokenavState->unk306 = 0;
    gPokenavState->unk87CA = a;

    if (gPokenavState->isLinkActive == 0)
    {
        while (sub_80F02A0())
            ;
    }
}

bool8 sub_80F02A0(void)
{
    const u16 *pointer;

    switch (gPokenavState->unk306)
    {
    case 0:
        sub_80EEDE8();

        gPokenavState->unk87C8 = gPokenavState->unk87CA == 1;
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
        LZ77UnCompVram(gUnknown_08E9FC64, BG_SCREEN_ADDR(29));
        break;
    case 6:
        LZ77UnCompVram(gPokenavConditionSearch2_Gfx, BG_CHAR_ADDR(2));
        break;
    case 7:
        LoadPalette(gPokenavListBackground_Pal, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavListBackground_Pal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gTrainerEyesMisc_Pal, BG_PLTT_ID(4), PLTT_SIZE_4BPP);

        if (gPokenavState->unk87CA == 0)
        {
            LoadPalette(gConditionSearchResultFramePal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = gConditionSearchResultFramePal[5];
            LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
            LoadPalette(&gPokenavListBackground_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gPokenavListBackground_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(&gConditionSearchResultFramePal[5], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        }
        else if (gPokenavState->unk87CA == 1)
        {
            LoadPalette(gMonRibbonListFramePal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = gMonRibbonListFramePal[5];
            LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
            LoadPalette(&gPokenavListBackground_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gPokenavListBackground_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(&gMonRibbonListFramePal[5], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        }
        else
        {
            LoadPalette(gUnknown_08E9F9E8, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = *(pointer = &gUnknown_08E9F9E8[5]);
            LoadPalette(gTrainerEyesList_Pal, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
            LoadPalette(&gPokenavListBackground_Pal[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gPokenavListBackground_Pal[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(pointer, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
            LoadPalette(pointer, BG_PLTT_ID(5) + 15, PLTT_SIZEOF(1));
        }
        break;
    case 8:
        if (gPokenavState->unk87CA != 2)
        {
            WriteRectCpu(BG_SCREEN_ADDR(29), 0, 5, gUnknown_08E9FD1C, 0, 0, 9, 4, 9);
        }
        else
        {
            WriteRectCpu(BG_SCREEN_ADDR(29), 0, 4, gUnknown_08E9FE54, 0, 0, 12, 10, 12);
            WriteRectCpu(BG_SCREEN_ADDR(29), 0, 8, gUnknown_08E9FD64, 0, 0, 12, 10, 12);
        }
        break;
    case 9:
        LZ77UnCompVram(gTrainerEyesMisc_Gfx, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128));
        break;
    case 10:
    DmaClear16(3, BG_SCREEN_ADDR(31), BG_SCREEN_SIZE);
        break;
    case 11:
        InitListItems();
        break;
    case 12:
        if (sub_80F0944())
        {
            return TRUE;
        }
        break;
    case 13:
        if (gPokenavState->unk87CA != 2)
        {
            ShowMapNamePopUpWindow();
        }
        else
        {
            sub_80F081C(0);
            sub_80F0FFC((u8)gPokenavState->unk876E);
        }
        break;
    case 14:
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x256;
        REG_BG3VOFS = 0xF8;

        gPokenavState->unk8776 = 0xF8;
        gPokenavState->unk8778 = 0;

        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        gPokenavState->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void MoveListWindow(s16 delta)
{
    s16 var0;
    s16 var1;
    s16 var2;

    gPokenavState->unk877C = delta * 16;
    gPokenavState->unk877A = (delta == 1 || delta == -1) ? 4 : 8;
    if (delta < 0)
    {
        gPokenavState->unk877A *= -1;
        var0 = delta * 2 + gPokenavState->unk8778;
        var1 = delta + gPokenavState->windowTopIndex;
        if (var1 < 0)
            var1 += gPokenavState->unk8774 + 1;

        delta *= -1;
    }
    else
    {
        var0 = gPokenavState->unk8778 + 16;
        var1 = gPokenavState->unk8772 + 1;
    }

    if (var1 > gPokenavState->unk8774)
        var1 = 0;

    var2 = var0 & 0x1F;
    PrintListItems(var1, var2, delta);
}

bool8 sub_80F0718(void)
{
    if (!sub_80F098C())
    {
        if (gPokenavState->unk877C == 0)
            return FALSE;

        gPokenavState->unk877C -= gPokenavState->unk877A;
        gPokenavState->unk8776 += gPokenavState->unk877A;
        gPokenavState->unk8776 &= 0xFF;
        REG_BG3VOFS = gPokenavState->unk8776;
        if (gPokenavState->unk877C == 0)
        {
            gPokenavState->unk8778 = ((8 + gPokenavState->unk8776) & 0xFF) / 8;
            return FALSE;
        }
    }

    return TRUE;
}

void ShowMapNamePopUpWindow(void)
{
    switch (gPokenavState->unk87CA)
    {
    case 0:
        sub_80F443C(gPokenavState->unk8788, gPokenavState->monData[gPokenavState->unk876E].unk2_5);
        break;
    case 1:
        sub_80F445C(gPokenavState->unk8788, gPokenavState->unk876E + 1);
        break;
    default:
        return;
    }

    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    Menu_PrintText(gPokenavState->unk8788, 1, 6);
}

void sub_80F081C(u8 arg0)
{
    u32 numTrainerBattles;

    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    switch (arg0)
    {
    case 0:
    case 1:
        MenuPrint_RightAligned(gText_NumberRegistered, 10, 9);
        if (arg0 != 0)
            break;
        // fall through
    case 2:
        ConvertIntToDecimalStringN(
            gPokenavState->unk8788,
            gPokenavState->unk8774 + 1,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        MenuPrint_RightAligned(gPokenavState->unk8788, 10, 11);
        if (arg0 != 0)
            break;
        // fall through
    case 3:
        MenuPrint_RightAligned(gText_NumberOfBattles, 10, 13);
        if (arg0 != 0)
            break;
        // fall through
    case 4:
        numTrainerBattles = GetGameStat(GAME_STAT_TRAINER_BATTLES);
        if (numTrainerBattles > 99999)
            numTrainerBattles = 99999;

        ConvertIntToDecimalStringN(
            gPokenavState->unk8788,
            numTrainerBattles,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        MenuPrint_RightAligned(gPokenavState->unk8788, 10, 15);
        break;
    }
}

void sub_80F08E4(void)
{
    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    Menu_EraseWindowRect(0, 9, 11, 16);
}

void InitListItems(void)
{
    s16 var0 = (gPokenavState->unk8772 - gPokenavState->windowTopIndex) + 1;
    if (var0 < 8)
        Menu_EraseWindowRect(12, 1, 31, 15);

    PrintListItems(gPokenavState->windowTopIndex, 0, var0);
}

bool8 sub_80F0944(void)
{
    return sub_80F098C();
}

void PrintListItems(u16 topIndex, u16 printStart, u16 numItems)
{
    gPokenavState->printIndex = topIndex;
    gPokenavState->unk8780 = printStart;
    gPokenavState->unk8784 = numItems;
    gPokenavState->unk8786 = 0;
}

bool8 sub_80F098C(void)
{
    s32 r8;
    if (gPokenavState->unk8784 == 0)
        return FALSE;
    r8 = 0;
    while (1)
    {
        gPokenavListRowPrinters[gPokenavState->unk87CA](gPokenavState->printIndex, gPokenavState->unk8780);
        if (--gPokenavState->unk8784 == 0)
            return FALSE;
        if (++gPokenavState->printIndex > gPokenavState->unk8774)
            gPokenavState->printIndex = r8;
        gPokenavState->unk8780 += 2;
        gPokenavState->unk8780 &= 0x1F;
        break;
    }
    return TRUE;
}

void sub_80F0A24(u16 listId, u16 row)
{
    u8 var0 = gPokenavState->unk87C8 == 0 ? 2 : 1;
    sub_80F4428(gPokenavState->unk8788, listId, var0);
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    Menu_PrintText(gPokenavState->unk8788, 13, row);
}

void sub_80F0A74(u16 arg0, u16 arg1)
{
    sub_80F700C(gPokenavState->unk8788, arg0);
    arg1 &= 0x1F;
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    Menu_PrintTextPixelCoords(gPokenavState->unk8788, 97, arg1 * 8, 0);
    if (arg0 < gPokenavState->numRegistered && gPokenavState->trainersEye[arg0].rematchNo != 0)
        WriteRectCpu(BG_SCREEN_ADDR(30), 29, arg1, gTrainerEyesRematchIcon_Tilemap, 0, 0, 1, 2, 1);
    else
        WriteRectCpu(BG_SCREEN_ADDR(30), 29, arg1, gTrainerEyesBlankRematchIcon_Tilemap, 0, 0, 1, 2, 1);
}

void sub_80F0B24(void)
{
    gPokenavState->unkD15C = 0;
    gPokenavState->unk306 = 0;
}

bool8 sub_80F0B44(void)
{
    int top;
    if (gPokenavState->unkD15C > 8)
    {
        return FALSE;
    }

    if (++gPokenavState->unk306 > 1)
    {
        gPokenavState->unk306 = 0;
        if (gPokenavState->unkD15C < 8)
        {
            top = (gPokenavState->unk8778 + (gPokenavState->unkD15C * 2)) & 0x1F;
            if (gPokenavState->unkD15C != gPokenavState->selectedIndexOffset)
            {
                BasicInitMenuWindow(&gPokenavListWindowTemplate);
                Menu_EraseWindowRect(12, top, 31, top + 1);
            }

            if (!gPokenavState->unkD15C)
                sub_80F08E4();

            gPokenavState->unkD15C++;
            return TRUE;
        }
        else
        {
            u16 i;
            BasicInitMenuWindow(&gPokenavListWindowTemplate);
            top = (gPokenavState->unk8778 + 16) & 0x1F;
            for (i = 0; i < 8; i++)
            {
                Menu_EraseWindowRect(12, top, 31, top + 1);
                top = (top + 2) & 0x1F;
            }

            gPokenavState->unkD15C++;
            return FALSE;
        }
    }
    else
    {
        return TRUE;
    }
}

void sub_80F0C28(void)
{
    gPokenavState->unkD15C = 0;
    gPokenavState->unk306 = 0;
}

bool8 sub_80F0C48(void)
{
    if (gPokenavState->unkD15C > 7)
        return FALSE;

    if (++gPokenavState->unk306 > 1)
    {
        gPokenavState->unk306 = 0;
        BasicInitMenuWindow(&gPokenavListWindowTemplate);
        sub_80F0A74(gPokenavState->windowTopIndex + gPokenavState->unkD15C,
                    gPokenavState->unk8778 + gPokenavState->unkD15C * 2);

        if ((++gPokenavState->unkD15C) > 7)
        {
            sub_80F081C(0);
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

    gPokenavState->unk306 = 0;
    gPokenavState->unkD15C = 0;
    trainerEyesId = gPokenavState->trainersEye[gPokenavState->unk876E].rematchTableIdx;
    gPokenavState->trainerEyeDescriptionLines[0] = gTrainerEyeDescriptions[trainerEyesId];

    // Find the start of the 3 other lines in the Trainer's Eyes description.
    curChar = gPokenavState->trainerEyeDescriptionLines[0];
    for (i = 0; i < 3; i++)
    {
        while (*curChar != EOS)
            curChar++;
        gPokenavState->trainerEyeDescriptionLines[i + 1] = ++curChar;
    }
}

bool8 sub_80F0D5C(void)
{
    u32 r5;

    if (gPokenavState->unkD15C == 7)
        return FALSE;
    if (++gPokenavState->unk306 < 2)
        return TRUE;
    gPokenavState->unk306 = 0;
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    r5 = (gPokenavState->unk8778 + 2 + gPokenavState->unkD15C * 2) & 0x1F;
#ifndef NONMATCHING
    asm("":::"r2"); // fakematch
#endif //NONMATCHING
    switch (gPokenavState->unkD15C)
    {
    default:
        return FALSE;
    case 0:
        Menu_PrintTextPixelCoords(gOtherText_Strategy, 0x61, r5 * 8, 0);
        break;
    case 1:
        AlignStringInMenuWindow(gPokenavState->unk8788, gPokenavState->trainerEyeDescriptionLines[0], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavState->unk8788, 0x61, r5 * 8, 0);
        break;
    case 2:
        Menu_PrintTextPixelCoords(gOtherText_TrainersPokemon, 0x61, r5 * 8, 0);
        break;
    case 3:
        AlignStringInMenuWindow(gPokenavState->unk8788, gPokenavState->trainerEyeDescriptionLines[1], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavState->unk8788, 0x61, r5 * 8, 0);
        break;
    case 4:
        Menu_PrintTextPixelCoords(gOtherText_SelfIntroduction, 0x61, r5 * 8, 0);
        break;
    case 5:
        AlignStringInMenuWindow(gPokenavState->unk8788, gPokenavState->trainerEyeDescriptionLines[2], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavState->unk8788, 0x61, r5 * 8, 0);
        break;
    case 6:
        AlignStringInMenuWindow(gPokenavState->unk8788, gPokenavState->trainerEyeDescriptionLines[3], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavState->unk8788, 0x61, r5 * 8, 0);
        return FALSE;
    }
    gPokenavState->unkD15C++;
    return TRUE;
}

void sub_80F0EC0(void)
{
    gPokenavState->unk306 = 0;
    gPokenavState->unkD15C = 0;
    StringFill(gPokenavState->unk8788, CHAR_SPACE, 16);
}

bool8 sub_80F0EF4(void)
{
    int top;
    if (gPokenavState->unkD15C > 6)
        return FALSE;

    if (++gPokenavState->unk306 > 1)
    {
        gPokenavState->unk306 = 0;
        top = (gPokenavState->unk8778 + 2 + gPokenavState->unkD15C * 2) & 0x1F;
        BasicInitMenuWindow(&gPokenavListWindowTemplate);
        Menu_EraseWindowRect(12, top, 31, top + 1);
        gPokenavState->unkD15C++;
    }

    return TRUE;
}

void sub_80F0F64(void)
{
    s16 var0 = gPokenavState->selectedIndexOffset;
    gPokenavState->unk877C = var0 * 16;
    gPokenavState->unk877A = var0 == 1 ? 4 : 8;
}

void sub_80F0FA0(void)
{
    s16 var0 = gPokenavState->selectedIndexOffset * -1;
    gPokenavState->unk877C = var0 * 16;
    gPokenavState->unk877A = var0 == -1 ? -4 : -8;
}

bool8 sub_80F0FEC(void)
{
    return sub_80F0718();
}

void sub_80F0FFC(u8 arg0)
{
    GetMapName(gPokenavState->unk8788, gPokenavState->trainersEye[arg0].regionMapSectionId, 0);
    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    sub_80F19DC(gPokenavState->unk8788);
    AlignStringInMenuWindow(gPokenavState->unkD138, gPokenavState->unk8788, 88, 2);
    Menu_PrintText(gPokenavState->unkD138, 0, 5);
}

void sub_80F105C(void)
{
    sub_80F0A74(gPokenavState->unk876E, gPokenavState->unk8778);
}

bool8 sub_80F1080(void)
{
    switch (gPokenavState->unkD160)
    {
    case 0:
        sub_80EEDE8();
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
        sub_80F1614();
        break;
    case 6:
        if (sub_80F162C(1))
            return TRUE;
        break;
    case 7:
        LZ77UnCompWram(gPokenavRibbonsSummaryBg_Tilemap, gPokenavState->unk934C);
        break;
    case 8:
        DrawMonRibbonIcons();
        break;
    case 9:
        sub_80F13FC();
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
        LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(gPokenavRibbonsSummary_Pal + 0xF, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        break;
    case 13:
        sub_80F1438();
        break;
    case 14:
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(23) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        gPokenavState->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->unkD160++;
    return TRUE;
}

void DrawMonRibbonIcons(void)
{
    u16 i;
    u16 offset;
    u8 ribbonId, palNum, tileNum;
    u8 numNormalRibbons;

    offset = 0x8B;
    numNormalRibbons = gPokenavState->unkBC8E - gPokenavState->numGiftRibbons;

    for (i = 0; i < 8; i++)
    CpuFill16(0x2000, &gPokenavState->unk934C[offset + i * 32], 0x24);

    for (i = 0; i < numNormalRibbons; i++)
    {
        ribbonId = gPokenavState->unkBC4C[i];
        palNum = gRibbonGfxData[ribbonId][1] + 3;
        tileNum = gRibbonGfxData[ribbonId][0] * 2 + 0x10;
        gPokenavState->unk934C[offset] = (palNum << 12) | tileNum;
        gPokenavState->unk934C[offset + 1] = ((palNum << 12) | 0x400) | tileNum;
        gPokenavState->unk934C[offset + 0x20] = (palNum << 12) | (tileNum + 1);
        gPokenavState->unk934C[offset + 0x21] = (palNum << 12) | 0x400 | (tileNum + 1);

        if ((i + 1) % RIBBONS_PER_ROW == 0)
            offset += 0x30;
        else
            offset += 2;
    }

    offset = 0x14B;
    for (i = 0; i < gPokenavState->numGiftRibbons; i++)
    {
        ribbonId = gPokenavState->unkBC4C[numNormalRibbons + i];
        palNum = gRibbonGfxData[ribbonId][1] + 3;
        tileNum = gRibbonGfxData[ribbonId][0] * 2 + 0x10;
        gPokenavState->unk934C[offset] = (palNum << 12) | tileNum;
        gPokenavState->unk934C[offset + 1] = ((palNum << 12) | 0x400) | tileNum;
        gPokenavState->unk934C[offset + 0x20] = (palNum << 12) | (tileNum + 1);
        gPokenavState->unk934C[offset + 0x21] = (palNum << 12) | 0x400 | (tileNum + 1);

        offset += 2;
    }
}

void sub_80F13FC(void)
{
    u16 *src = gPokenavState->unk934C;
    u16 *dest = (u16 *)BG_SCREEN_ADDR(23);
    DmaCopy32(3, src, dest, 0x500);
    gPlttBufferUnfaded[0] = *(gPokenavRibbonsSummaryBg_Pal + 14);
}

void sub_80F1438(void)
{
    Menu_PrintText(gPokenavState->nameText[0], 13, 1);
    sub_80F445C(gPokenavState->unk8788, gPokenavState->unk876E + 1);
    Menu_PrintText(gPokenavState->unk8788, 1, 5);
}

void sub_80F1480(void)
{
    Menu_EraseWindowRect(12, 13, 27, 16);
}

// This is a fakematching function, due to a hardcoded access of gSaveBlock1.
// Due to this hardcoded address access, gift ribbons do not properly display
// their descriptions, since the hardcoded access is inside of the LinkBattleRecords
// save data, rather than the giftRibbons array, which is almost certainly what the
// intended access is.
void PrintRibbonNameAndDescription(void)
{
    u8 *arr;
    u8 *tileBuffer1 = &gPokenavTileBuffer[0x800];
    u8 *tileBuffer2 = &gPokenavTileBuffer[0xA98];

    if (gPokenavState->unkBC91 < 3)
    {
        gUnknown_020388B4 = gPokenavState->unkBC91 * 9 + gPokenavState->unkBC90;
        gUnknown_020388B4 = gPokenavState->unkBC4C[gUnknown_020388B4];
        AlignStringInMenuWindow(tileBuffer1, gRibbonDescriptionPointers[gUnknown_020388B4][0], 128, 0);
        AlignStringInMenuWindow(tileBuffer2, gRibbonDescriptionPointers[gUnknown_020388B4][1], 128, 0);
    }
    else
    {
        gUnknown_020388B4 = gPokenavState->unkBC8E - gPokenavState->numGiftRibbons;
        gUnknown_020388B4 = gPokenavState->unkBC4C[gUnknown_020388B4 + gPokenavState->unkBC90];

        // FIXME!
        arr = ((u8*)&gSaveBlock1);
        asm("ldrh r1, [r5]\n\
            add r0, r0, r1");
        gUnknown_020388B4 = arr[0x30F7];
        // The bug fix for this code is the following:
        // gUnknown_020388B4 = gSaveBlock1.giftRibbons[gUnknown_020388B4];
        if (gUnknown_020388B4)
        {
            gUnknown_020388B4--;
            AlignStringInMenuWindow(tileBuffer1, gGiftRibbonDescriptionPointers[gUnknown_020388B4][0], 128, 0);
            AlignStringInMenuWindow(tileBuffer2, gGiftRibbonDescriptionPointers[gUnknown_020388B4][1], 128, 0);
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
    buffer = StringCopy(gPokenavState->unk8788, gText_Ribbons);
    buffer[0] = CHAR_SPACE;
    buffer++;
    buffer = ConvertIntToDecimalStringN(
        buffer,
        gPokenavState->monData[gPokenavState->currIndex].data,
        STR_CONV_MODE_LEFT_ALIGN,
        2);
    buffer[0] = EOS;
    Menu_PrintText(gPokenavState->unk8788, 12, 13);
}

void sub_80F1614(void)
{
    gPokenavState->unk8764 = 0;
}

bool8 sub_80F162C(u8 arg0)
{
    switch (gPokenavState->unk8764)
    {
    case 0:
        break;
    case 1:
        LZ77UnCompVram(gUnknown_08E9FF58, BG_SCREEN_ADDR(29));
        break;
    case 2:
    DmaCopy16Defvars(3, gPokenavRibbonPokeView_Gfx, BG_CHAR_ADDR(3) + TILE_OFFSET_4BPP(256), 0xE0);
        break;
    case 3:
        if (!arg0)
            LoadPalette(gMonFrame_Pal, BG_PLTT_ID(13), PLTT_SIZE_4BPP);
        else
            LoadPalette(gPokenavRibbonsMonFrame_Pal, BG_PLTT_ID(13), PLTT_SIZE_4BPP);

        gPokenavState->monTransitionX = -80;
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        gPokenavState->unk8764++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->unk8764++;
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
    switch (gPokenavState->unkD160)
    {
    case 0:
        sub_80EEDE8();
        gPokenavState->unkD162 = 2;
        break;
    case 1:
        sub_80F1614();
        break;
    case 2:
        if (sub_80F162C(0))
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
        LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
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

    gPokenavState->unkD160++;
    return TRUE;
}

void sub_80F1934(void)
{
    u8 *buffer = gPokenavState->unk8788;
    if (gPokenavState->monData[gPokenavState->currIndex].unk3_14)
    {
        u8 nature = GetNature(&gPlayerParty[GetPartyIdFromSelectionId_(gPokenavState->currIndex)]);
        buffer = StringCopy(buffer, gText_NatureSlash);
        AlignStringInMenuWindow(buffer, gNatureNamePointers[nature], 87, 0);
    }
    else
    {
        AlignStringInMenuWindow(buffer, gText_EmptyString, 87, 0);
    }

    Menu_PrintTextPixelCoords(gPokenavState->unk8788, 1, 112, 1);
}

void sub_80F19DC(u8 *text)
{
    while (text[0] != EOS)
    {
        if (text[0] == EXT_CTRL_CODE_BEGIN && text[1] == CHAR_SPACE)
        {
            text[0] = EOS;
            break;
        }

        text++;
    }
}

void PrintLandmarkNames(void)
{
    // FIXME r4/r5 swapped
    register u8 *ptr asm("r5") = gUnknown_020388B0;
    if (ptr[0] == 1)
    {
        const u8 *landmarkName = GetLandmarkName(
            gPokenavState->regionMap.mapSecId,
            gPokenavState->regionMap.posWithinMapSec,
            ptr[1]);

        if (landmarkName)
        {
            Menu_PrintTextWithLineClearing(landmarkName, 0x70, 4 * (ptr[1] * 4 + 12), 0x78, 1);
            if (++ptr[1] != 4)
                return;
        }

        Menu_BlankWindowRect(14, ptr[1] * 2 + 6, 28, 15);
        ptr[0] = 0;
    }
}

void sub_80F1A74(void)
{
    gUnknown_020388B0[0] = 0;
}

void sub_80F1A80(void)
{
    gUnknown_020388B0[0] = 1;
    gUnknown_020388B0[1] = 0;
}

void sub_80F1A90(void)
{
    gPokenavState->unk306 = 0;
    if (gPokenavState->isLinkActive == 0)
        while (sub_80F1AC4());
}

bool8 sub_80F1AC4(void)
{
    u16 i, j;

    switch (gPokenavState->unk306)
    {
    case 0:
        for (i = 0; i < ARRAY_COUNT(gPokenavState->iconSprites); i++)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[i]); j++)
                gPokenavState->iconSprites[i][j] = NULL;
        }

        gPokenavState->unk311 = 0;
        break;
    case 1:
        LZ77UnCompWram(gPokenavMenuOptions_Gfx, gPokenavState->unk388);
        break;
    case 2:
        LZ77UnCompWram(gPokenavConditionMenu_Gfx, gPokenavState->unk1788);
        break;
    case 3:
        LZ77UnCompWram(gPokenavConditionSearch_Gfx, gPokenavState->unk2388);
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void sub_80F1B8C(u8 menuType)
{
    gPokenavState->unk306 = 0;
    if (gPokenavState->isLinkActive == 0)
        while (CreateMenuOptionSprites(menuType));
}

bool8 CreateMenuOptionSprites(u8 menuType)
{
    u16 animNum;
    u16 topOffset;
    u16 deltaY;
    u16 middle;
    u8 spriteId;

    switch (gPokenavState->unk306)
    {
    case 0:
    {
        sub_80F2458(menuType);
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
        case 0:
            topOffset = 42;
            deltaY = 20;
            gPokenavState->unk30E = 5;
            break;
        case 1:
            topOffset = 56;
            deltaY = 20;
            gPokenavState->unk30E = 3;
            break;
        case 2:
            topOffset = 40;
            deltaY = 16;
            gPokenavState->unk30E = 6;
            break;
        default:
            return FALSE;
        }

        animNum = 0;
        for (i = 0; i < gPokenavState->unk30E; i++)
        {
            middle = (deltaY * i) + topOffset - 8;
            gPokenavState->unk314[i] = WIN_RANGE(middle, middle + 0x11);
            if (!menuType)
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
                gPokenavState->iconSprites[i][j]->data[0] = i;
                gPokenavState->iconSprites[i][j]->data[1] = j;
                gPokenavState->iconSprites[i][j]->data[2] = j * 32 + 152;
                gPokenavState->iconSprites[i][j]->data[3] = j * 32 + 256;
                StartSpriteAnim(gPokenavState->iconSprites[i][j], animNum++);

                if ((menuType == 2 || menuType == 0) && i > 2)
                {
                    gPokenavState->iconSprites[i][j]->oam.paletteNum = IndexOfSpritePaletteTag(0x1);
                }
            }
        }
    }
        break;
    default:
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void StartOptionAnimations_Enter(void)
{
    u16 i, j;
    for (i = 0; i < gPokenavState->unk30E; i++)
    {
        for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
        {
            if (gPokenavState->iconSprites[i][j])
                gPokenavState->iconSprites[i][j]->callback = SpriteCB_OptionSlide;
        }
    }

    PlaySE(SE_WIN_OPEN);
}

bool8 sub_80F1E50(void)
{
    if (sub_80F22F8())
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
    return !sub_80F22F8();
}

void StartOptionAnimations_Exit(void)
{
    u16 i, j;

    gPokenavState->unk30F = 0;
    sub_80F2148();
    for (i = 0; i < gPokenavState->unk30E; i++)
    {
        if (i != gPokenavState->cursorPos)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
            {
                if (gPokenavState->iconSprites[i][j])
                    gPokenavState->iconSprites[i][j]->callback = sub_80F2240;
            }
        }
    }
}

bool8 sub_80F1F10(void)
{
    u16 j;

    switch (gPokenavState->unk30F)
    {
    case 0:
        if (sub_80F2360())
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
            {
                struct Sprite *sprite = gPokenavState->iconSprites[gPokenavState->cursorPos][j];
                sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                sprite->affineAnims = gAffineAnims_MenuOptionZoom;
                InitSpriteAffineAnim(sprite);
                sprite->data[4] = j * 4 - 6;
                sprite->data[4] /= 2;
                sprite->data[5] = sprite->data[4] * 8;
                sprite->callback = sub_80F2240;
            }

            sub_80F2170();
            gPokenavState->unk30F++;
        }
        break;
    case 1:
        if (sub_80F23C8())
        {
            ResetBldCnt();
            FreeSpriteTilesByTag(0x0);
            FreeSpritePaletteByTag(0x0);
            FreeSpritePaletteByTag(0x1);
            return FALSE;
        }
        break;
    }

    return TRUE;
}

void sub_80F1FF0(void)
{
    if (gPokenavState->unk311 == 1)
    {
        REG_WIN0V = gPokenavState->unk314[gPokenavState->cursorPos];
        REG_BLDY = gSineTable[gPokenavState->unk312] >> 5;
        gPokenavState->unk312 += 3;
        gPokenavState->unk312 &= 0x7F;
    }
    else if (gPokenavState->unk311 == 2)
    {
        REG_BLDALPHA = gPokenavMenuOptionBlendAlphas[gPokenavState->unk312];
        if (gPokenavState->unk312 < 15)
            gPokenavState->unk312++;
    }
}

void sub_80F208C(void)
{
    sub_80F2148();
}

void sub_80F2098(void)
{
    REG_WIN0H = WIN_RANGE(119, DISPLAY_WIDTH);
    REG_WIN0V = gPokenavState->unk314[gPokenavState->cursorPos];
    REG_WININ = WININ_WIN0_ALL;
    REG_WINOUT = WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
    REG_DISPCNT |= DISPCNT_WIN0_ON;
}

void sub_80F20F4(void)
{
    REG_DISPCNT &= ~DISPCNT_WIN0_ON;
}

void InitMenuOptionGlow(void)
{
    if (!gPokenavState->unk311)
    {
        gPokenavState->unk311 = 1;
        gPokenavState->unk312 = 0;
        REG_BLDCNT = BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_LIGHTEN;
        REG_BLDY = 0;
        sub_80F2098();
    }
}

void sub_80F2148(void)
{
    gPokenavState->unk311 = 0;
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
    sub_80F20F4();
}

void sub_80F2170(void)
{
    u16 j;

    if (!gPokenavState->unk311)
    {
        sub_80F20F4();
        for (j = 0; j < ARRAY_COUNT(gPokenavState->iconSprites[0]); j++)
        {
            struct Sprite *sprite = gPokenavState->iconSprites[gPokenavState->cursorPos][j];
            sprite->oam.objMode = ST_OAM_OBJ_BLEND;
        }

        gPokenavState->unk311 = 2;
        gPokenavState->unk312 = 0;
        REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        REG_BLDALPHA = BLDALPHA_BLEND(16, 0);
    }
}

void ResetBldCnt()
{
    gPokenavState->unk311 = 0;
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
}

void SpriteCB_OptionSlide(struct Sprite *sprite)
{
    sprite->x -= 8;
    if (sprite->x <= sprite->data[2])
    {
        sprite->x = sprite->data[2];
        sprite->callback = sub_80F22B0;
    }
}

void sub_80F2240(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavState->cursorPos)
    {
        if (sprite->data[5])
        {
            sprite->x += sprite->data[4];
            sprite->data[5] -= sprite->data[4];
        }

        if (sprite->affineAnimEnded)
            sub_80F240C(sprite);
    }
    else
    {
        sprite->x += 8;
        if (sprite->x >= sprite->data[3])
            sub_80F240C(sprite);
    }
}

void sub_80F22B0(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavState->cursorPos)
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

bool8 sub_80F22F8(void)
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

bool8 sub_80F2360(void)
{
    u16 i, j;

    for (i = 0; i < gPokenavState->unk30E; i++)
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

bool8 sub_80F23C8(void)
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

void sub_80F240C(struct Sprite *sprite)
{
    gPokenavState->iconSprites[sprite->data[0]][sprite->data[1]] = NULL;
    if (sprite->affineAnimEnded)
        FreeOamMatrix(sprite->oam.matrixNum);

    DestroySprite(sprite);
}

void sub_80F2458(u8 menuType)
{
    switch (menuType)
    {
    case 0:
        gPokenavState->unk380.data = gPokenavState->unk388;
        gPokenavState->unk380.size = sizeof(gPokenavState->unk388);
        gPokenavState->unk380.tag = 0x0;
        break;
    case 1:
        gPokenavState->unk380.data = gPokenavState->unk1788;
        gPokenavState->unk380.size = sizeof(gPokenavState->unk1788);
        gPokenavState->unk380.tag = 0x0;
        break;
    case 2:
        gPokenavState->unk380.data = gPokenavState->unk2388;
        gPokenavState->unk380.size = sizeof(gPokenavState->unk2388);
        gPokenavState->unk380.tag = 0x0;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&gPokenavState->unk380);
}

void LoadPokenavOptionPalettes(u8 menuType)
{
    struct SpritePalette spritePalette;

    switch (menuType)
    {
    case 0:
        spritePalette.data = gPokenavMenuOptions1_Pal;
        spritePalette.tag = 0;
        LoadSpritePalette(&spritePalette);
        spritePalette.data = gPokenavMenuOptions2_Pal;
        spritePalette.tag = 0x1;
        break;
    case 1:
        spritePalette.data = gPokenavConditionMenu_Pal;
        spritePalette.tag = 0x0;
        break;
    case 2:
        spritePalette.data = gPokenavCondition6_Pal;
        spritePalette.tag = 0;
        LoadSpritePalette(&spritePalette);
        spritePalette.data = gPokenavCondition7_Pal;
        spritePalette.tag = 0x1;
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
            FreeSpriteTilesByTag(0x19);
            FreeSpritePaletteByTag(0x11);
        }
    }
}

void DestroyRematchBlueLightSprite(void)
{
    if (gPokenavState->blueLightSprite)
    {
        DestroySprite(gPokenavState->blueLightSprite);
        FreeSpriteTilesByTag(0x19);
        FreeSpritePaletteByTag(0x11);
        gPokenavState->blueLightSprite = NULL;
    }
}

void SpriteCB_BlinkingBlueLight(struct Sprite *sprite)
{
    if (++sprite->data[0] > 6)
    {
        sprite->data[0] = 0;
        sprite->invisible = !sprite->invisible;
    }
}

void sub_80F2688(void)
{
    gPokenavState->unk306 = 0;
    if (!gPokenavState->isLinkActive)
        while(sub_80F26BC());
}

bool8 sub_80F26BC(void)
{
    switch (gPokenavState->unk306)
    {
    case 0:
        LZ77UnCompWram(gPokenavLeftHeaderMainMenu_Gfx, gPokenavState->unk3B98);
        break;
    case 1:
        LZ77UnCompWram(gPokenavLeftHeaderCondition_Gfx, gPokenavState->unk4198);
        break;
    case 2:
        LZ77UnCompWram(gPokenavLeftHeaderRibbons_Gfx, gPokenavState->unk4D98);
        break;
    case 3:
        LZ77UnCompWram(gPokenavLeftHeaderHoennMap_Gfx, gPokenavState->unk5398);
        break;
    case 4:
        LZ77UnCompWram(gPokenavConditionMenuOptions_Gfx, gPokenavState->unk5F98);
        break;
    case 5:
        LZ77UnCompWram(gPokenavConditionMenuOptions2_Gfx, gPokenavState->unk6798);
        break;
    case 6:
        LZ77UnCompWram(gPokenavTrainersEyesHeader_Gfx, gPokenavState->unk4798);
        break;
    case 7:
        LoadSpritePalettes(gLeftHeaderSpritePalettes);
        break;
    default:
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void LoadLeftHeaderGfxForIndex(u8 menuGfxId)
{
    struct SpriteSheet spriteSheet;

    switch (menuGfxId)
    {
    case POKENAV_GFX_MAIN_MENU:
        spriteSheet.data = gPokenavState->unk3B98;
        spriteSheet.size = sizeof(gPokenavState->unk3B98);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_CONDITION_MENU:
        spriteSheet.data = gPokenavState->unk4198;
        spriteSheet.size = sizeof(gPokenavState->unk4198);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_TRAINER_EYES_MENU:
        spriteSheet.data = gPokenavState->unk4798;
        spriteSheet.size = sizeof(gPokenavState->unk4798);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_RIBBONS_MENU:
        spriteSheet.data = gPokenavState->unk4D98;
        spriteSheet.size = sizeof(gPokenavState->unk4D98);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_MAP_MENU:
        spriteSheet.data = gPokenavState->unk5398;
        spriteSheet.size = sizeof(gPokenavState->unk5398);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_SEARCH_MENU:
        spriteSheet.data = gPokenavState->unk5F98;
        spriteSheet.size = sizeof(gPokenavState->unk5F98);
        spriteSheet.tag = 0x2;
        break;
    case POKENAV_GFX_PARTY_MENU:
        spriteSheet.data = gPokenavState->unk6198;
        spriteSheet.size = sizeof(gPokenavState->unk6198);
        spriteSheet.tag = 0x2;
        break;
    case POKENAV_GFX_BEAUTY_MENU:
        spriteSheet.data = gPokenavState->unk6398;
        spriteSheet.size = sizeof(gPokenavState->unk6398);
        spriteSheet.tag = 0x2;
        break;
    case POKENAV_GFX_CUTE_MENU:
        spriteSheet.data = gPokenavState->unk6598;
        spriteSheet.size = sizeof(gPokenavState->unk6598);
        spriteSheet.tag = 0x2;
        break;
    case POKENAV_GFX_TOUGH_MENU:
        spriteSheet.data = gPokenavState->unk6998;
        spriteSheet.size = sizeof(gPokenavState->unk6998);
        spriteSheet.tag = 0x2;
        break;
    case POKENAV_GFX_SMART_MENU:
        spriteSheet.data = gPokenavState->unk6798;
        spriteSheet.size = sizeof(gPokenavState->unk6798);
        spriteSheet.tag = 0x2;
        break;
    case POKENAV_GFX_COOL_MENU:
        spriteSheet.data = gPokenavState->unk6B98;
        spriteSheet.size = sizeof(gPokenavState->unk6B98);
        spriteSheet.tag = 0x2;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&spriteSheet);
}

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
        endX = 152;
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
            gSprites[spriteId].data[0] = deltaX;
            gSprites[spriteId].data[1] =  endX + i * width;
            gSprites[spriteId].data[2] = i;
            gSprites[spriteId].data[3] = menuGfxId;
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

#define sEndX sprite->data[1]
void SpriteCB_MoveLeftHeader(struct Sprite *sprite)
{
    s16 x = sprite->x;
    sprite->x += sprite->data[0];
    if ((x <= sEndX && sprite->x >= sEndX) || (x >= sEndX && sprite->x <= sEndX))
    {
        sprite->x = sEndX;
        if (sprite->data[3] == POKENAV_GFX_MAP_MENU && sprite->data[2] == 1)
            sprite->callback = sub_80F2C58;
        else
            sprite->callback = SpriteCallbackDummy;
    }
}
#undef sEndX

void sub_80F2C14(struct Sprite *sprite)
{
    u16 right;

    sprite->x -= sprite->data[0];
    right = sprite->x + 32;
    if (right > 304)
    {
        if (sprite->data[2] == 1)
        {
            if (sprite->data[3] < POKENAV_GFX_SUBMENUS_START)
                FreeSpriteTilesByTag(0x1);
            else
                FreeSpriteTilesByTag(0x2);
        }

        DestroySprite(sprite);
    }
}

void sub_80F2C58(struct Sprite *sprite)
{
    int anim = !gPokenavState->regionMap.zoomed ? 1 : 2;
    StartSpriteAnim(sprite, anim);
}

void sub_80F2C80(u8 menuGfxId)
{
    gPokenavState->unk306 = 0;
    if (!gPokenavState->isLinkActive)
        while (sub_80F2CBC(menuGfxId));
}

bool8 sub_80F2CBC(u8 menuGfxId)
{
    switch (gPokenavState->unk306)
    {
    case 0:
        LoadLeftHeaderGfxForIndex(menuGfxId);
        gPokenavState->unk306++;
        return TRUE;
    case 1:
        ShowLeftHeaderGfx(menuGfxId);
        gPokenavState->unk306++;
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
            gPokenavState->leftHeaderSprites[i]->callback = sub_80F2C14;
    }
    else
    {
        for (i = 0; i < ARRAY_COUNT(gPokenavState->submenuLeftHeaderSprites); i++)
            gPokenavState->submenuLeftHeaderSprites[i]->callback = sub_80F2C14;
    }
}

void sub_80F2D6C(u8 menuGfxId)
{
    u16 i;

    if (menuGfxId < POKENAV_GFX_SUBMENUS_START)
    {
        FreeSpriteTilesByTag(0x1);
        for (i = 0; i < ARRAY_COUNT(gPokenavState->leftHeaderSprites); i++)
            DestroySprite(gPokenavState->leftHeaderSprites[i]);
    }
    else
    {
        FreeSpriteTilesByTag(0x2);
        for (i = 0; i < ARRAY_COUNT(gPokenavState->submenuLeftHeaderSprites); i++)
            DestroySprite(gPokenavState->submenuLeftHeaderSprites[i]);
    }
}

void sub_80F2DD8(void)
{
    CreateRegionMapCursor(7, 7);
    CreateRegionMapPlayerIcon(8, 8);
    TrySetPlayerIconBlink();
}

void sub_80F2DF4(void)
{
    FreeRegionMapIconResources();
}

void MonPicGfxSpriteCallback(struct Sprite *sprite)
{
    sprite->x = gPokenavState->monTransitionX + 38;
}

void sub_80F2E18(u8 arg0)
{
    u8 spriteId;
    struct SpriteTemplate spriteTemplate;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheet;

    if (!gPokenavState->unk8768)
    {
        spriteSheet = gSpriteSheet_ConditionMonPic;
        spriteTemplate = gSpriteTemplate_ConditionMonPic;
        spritePalette = gSpritePalette_ConditionMonPic;

        spriteSheet.data = gPokenavState->unkD1E4[arg0];
        spritePalette.data = gPokenavState->unk0[arg0];
        gPokenavState->unkD1DC = LoadSpritePalette(&spritePalette);
        gPokenavState->unkD1DE = LoadSpriteSheet(&spriteSheet);

        spriteId = CreateSprite(&spriteTemplate, 38, 104, 0);
        if (spriteId == MAX_SPRITES)
        {
            FreeSpriteTilesByTag(0x6);
            FreeSpritePaletteByTag(0x6);
            gPokenavState->unk8768 = NULL;
        }
        else
        {
            gPokenavState->unk8768 = &gSprites[spriteId];
            gPokenavState->unkD1E0 = OBJ_VRAM0 + TILE_OFFSET_4BPP(gPokenavState->unkD1DE);
            gPokenavState->unkD1DC = OBJ_PLTT_ID(gPokenavState->unkD1DC);
        }
    }
    else
    {
        DmaCopy16Defvars(3, gPokenavState->unkD1E4[arg0], gPokenavState->unkD1E0, MON_PIC_SIZE);
        LoadPalette(gPokenavState->unk0[arg0], gPokenavState->unkD1DC, PLTT_SIZE_4BPP);
    }
}

void sub_80F2F48(void)
{
    if (gPokenavState->unk8768)
    {
        DestroySprite(gPokenavState->unk8768);
        FreeSpriteTilesByTag(0x6);
        FreeSpritePaletteByTag(0x6);
        gPokenavState->unk8768 = NULL;
    }
}

void sub_80F2F7C(u8 arg0)
{
    sub_80F2E18(arg0);
    gPokenavState->unkCED0 = gPokenavState->unk8768;
    gPokenavState->unkCED0->callback = sub_80F2FEC;
}

void sub_80F2FB0(void)
{
    if (gPokenavState->unkCED0)
    {
        DestroySprite(gPokenavState->unkCED0);
        FreeSpriteTilesByTag(0x6);
        FreeSpritePaletteByTag(0x6);
        gPokenavState->unkCED0 = NULL;
        gPokenavState->unk8768 = NULL;
    }
}

void sub_80F2FEC(struct Sprite *sprite)
{
    sprite->x = gPokenavState->unkD15A + 40;
    sprite->y = 104;
}

void CreateListArrowSprites(u8 arg0)
{
    u16 i;
    u8 spriteId;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheets[3];

    memcpy(spriteSheets, gListArrowSpriteSheets, sizeof(gListArrowSpriteSheets));
    spritePalette = gListArrowSpritePalette;
    switch (arg0)
    {
    case 1:
    case 2:
        spritePalette.data = gUnknown_08E9F988;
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
        for (i = 0; i < ARRAY_COUNT(gPokenavState->unk87D0); i++)
        {
            spriteId = CreateSprite(&gSpriteTemplate_UpDownArrow, 168, i * 128 + 8, 0);
            if (spriteId != MAX_SPRITES)
            {
                gPokenavState->unk87D0[i] = &gSprites[spriteId];
                gSprites[spriteId].invisible = TRUE;
                gSprites[spriteId].data[0] = 0;
                gSprites[spriteId].data[1] = 0;
                gSprites[spriteId].data[2] = i == 0 ? -1 : 1;
                gSprites[spriteId].data[3] = i;
                gSprites[spriteId].data[4] = 1;
                StartSpriteAnim(&gSprites[spriteId], i);
            }
            else
            {
                gPokenavState->unk87D0[i] = NULL;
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
        FreeSpriteTilesByTag(0x9);
        FreeSpritePaletteByTag(0x9);
        gPokenavState->rightArrow = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(gPokenavState->unk87D0); i++)
    {
        if (gPokenavState->unk87D0[i])
        {
            DestroySprite(gPokenavState->unk87D0[i]);
            gPokenavState->unk87D0[i] = NULL;
        }
    }

    FreeSpriteTilesByTag(0xA);
}

void SpriteCB_RightArrow(struct Sprite *sprite)
{
    sprite->y = gPokenavState->selectedIndexOffset * 16 + 16;
}

void sub_80F31AC(struct Sprite *sprite)
{
    if (gPokenavState->unk87C9)
    {
        if (sprite->data[4])
        {
            if (!sprite->data[3])
                sprite->invisible = gPokenavState->windowTopIndex == 0;
            else
                sprite->invisible = gPokenavState->unk8772 == gPokenavState->unk8774;

            sprite->data[4] = 0;
        }

        if (++sprite->data[0] > 4)
        {
            sprite->data[0] = 0;
            if (++sprite->data[1] < 5)
            {
                sprite->y2 += sprite->data[2];
            }
            else
            {
                sprite->data[1] = 0;
                sprite->y2 = 0;
            }
        }
    }
}

void sub_80F3264(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavState->unk87D0); i++)
    {
        if (gPokenavState->unk87D0[i])
            gPokenavState->unk87D0[i]->data[4] = 1;
    }
}

void ToggleListArrows(u8 invisible)
{
    gPokenavState->rightArrow->invisible = invisible;
    if (gPokenavState->unk87C9)
    {
        if (invisible == 1)
        {
            gPokenavState->unk87D0[0]->invisible = invisible;
            gPokenavState->unk87D0[1]->invisible = invisible;
        }
        else
        {
            gPokenavState->unk87D0[0]->data[4] = 1;
            gPokenavState->unk87D0[1]->data[4] = 1;
        }
    }
}

void SpriteCB_PartyPokeball(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavState->currIndex)
        StartSpriteAnim(sprite, CONDITION_ICON_SELECTED);
    else
        StartSpriteAnim(sprite, CONDITION_ICON_UNSELECTED);
}

void HighlightCurrentPartyIndexPokeball(struct Sprite *sprite)
{
    if (gPokenavState->currIndex == gPokenavState->unk87DA - 1)
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(0x4);
    else
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(0x5);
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

    for (i = 0; i < gPokenavState->unk87DA - 1; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 226, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->partyPokeballSprites[i] = &gSprites[spriteId];
            gPokenavState->partyPokeballSprites[i]->data[0] = i;
        }
        else
        {
            gPokenavState->partyPokeballSprites[i] = NULL;
        }
    }

    spriteTemplate.tileTag = 0x4;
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

    spriteTemplate.tileTag = 0x5;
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

void CreateConditionMonMarkingsSprite(void)
{
    struct Sprite *sprite;

    gPokenavState->marksMenu.baseTileTag = 0x1C;
    gPokenavState->marksMenu.basePaletteTag = 0x13;
    InitMonMarkingsMenu(&gPokenavState->marksMenu);
    BufferMonMarkingsMenuTiles();
    sprite = CreateMonMarkingAllCombosSprite(27, 21, gMonMarkings_Pal);
    sprite->oam.priority = 3;
    sprite->x = 192;
    sprite->y = 32;
    sprite->callback = MonMarkingsCallback;
    gPokenavState->monMarksSprite = sprite;
}

void DestroyConditionMonMarkingsSprite(void)
{
    DestroySprite(gPokenavState->monMarksSprite);
    FreeSpriteTilesByTag(0x1B);
    FreeSpritePaletteByTag(0x15);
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
    struct PokenavMonListItem *var0 = &gPokenavState->monData[gPokenavState->currIndex];
    gPokenavState->monMarks[gPokenavState->loadId] = gPokenavState->marksMenu.markings;
    SetMonMarkings(var0->boxId, var0->monId, gPokenavState->marksMenu.markings);
    FreeMonMarkingsMenu();
}

void sub_80F36F0(void)
{
    gPokenavState->unk306 = 0;
    if (!gPokenavState->isLinkActive)
        while (sub_80F3724());
}

bool8 sub_80F3724(void)
{
    switch (gPokenavState->unk306)
    {
    case 0:
        LZ77UnCompWram(gRibbonIconsBig_Gfx, gPokenavState->unk984C);
        break;
    case 1:
        sub_80F379C();
        gPokenavState->unk306++;
        // fall through
    case 2:
        if (sub_80F37D0())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void sub_80F379C(void)
{
    gPokenavState->unkBC93 = 0;
    if (!gPokenavState->isLinkActive)
        while (sub_80F37D0());
}

bool8 sub_80F37D0(void)
{
    u16 i;
    u8 j, k, l, m;

    if (gPokenavState->unkBC93 >= ARRAY_COUNT(gPokenavState->unk984C))
        return FALSE;

    for (i = 0; i < 2; i++)
    {
        u8 *r4 = &gPokenavState->unk984C[gPokenavState->unkBC93][0];
        u8 *r5 = &gPokenavState->unkA44C[gPokenavState->unkBC93][0];
        for (j = 0; j < 4; j++)
        {
            CpuFastSet(r4, r5, 0x10);
            r5 += 0x40;
            r4 += 0x20;
            for (k = 0; k < 2; k++)
            {
                for (l = 0; l < 8; l++)
                {
                    r4 += 4;
                    for (m = 0; m < 4; m++)
                    {
                        r4 -= 1;
                        *r5 = (*r4 << 4) | ((*r4 >> 4) & 0xF);
                        r5++;
                    }

                    r4 += 4;
                }

                r4 -= 0x40;
            }

            r4 += 0x60;
        }

        if (++gPokenavState->unkBC93 >= ARRAY_COUNT(gPokenavState->unk984C))
            return FALSE;
    }

    if (gPokenavState->unkBC93 >= ARRAY_COUNT(gPokenavState->unk984C))
        return FALSE;

    return TRUE;
}

void sub_80F38B8(void)
{
    gPokenavState->unk306 = 0;
    if (!gPokenavState->isLinkActive)
        while (sub_80F38EC());
}

bool8 sub_80F38EC(void)
{
    switch (gPokenavState->unk306)
    {
    case 0:
        gPokenavState->bigRibbonSprite = NULL;
        gPokenavState->unkBC92 = 0;
        break;
    case 1:
        sub_80F2E18(0);
        break;
    case 2:
        sub_80F3970();
        gPokenavState->unk306++;
        // fall through
    case 3:
        if (sub_80F39A4())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void sub_80F3970(void)
{
    gPokenavState->unkBC93 = 0;
    if (!gPokenavState->isLinkActive)
        while (sub_80F39A4());
}

bool8 sub_80F39A4(void)
{
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;
    if (gPokenavState->unkBC93 >= ARRAY_COUNT(gPokenavState->unkA44C))
        return FALSE;

    spriteSheet.data = &gPokenavState->unkA44C[gPokenavState->unkBC93][0];
    spriteSheet.size = sizeof(gPokenavState->unkA44C[0]);
    spriteSheet.tag = gPokenavState->unkBC93 + 11;
    LoadSpriteSheet(&spriteSheet);
    if (gPokenavState->unkBC93 < 5)
    {
        spritePalette.data = gRibbonIconPalettes[gPokenavState->unkBC93];
        spritePalette.tag = gPokenavState->unkBC93 + 10;
        LoadSpritePalette(&spritePalette);
    }

    if (++gPokenavState->unkBC93 >= ARRAY_COUNT(gPokenavState->unkA44C))
        return FALSE;

    return TRUE;
}

struct Sprite *CreateBigRibbonSprite(u16 arg0, u16 arg1)
{
    struct SpriteTemplate spriteTemplate;
    u16 var0;
    u8 ribbonId;
    u8 spriteId;

    if (arg1 < GIFT_RIBBON_ROW)
        var0 = arg0 + arg1 * RIBBONS_PER_ROW;
    else
        var0 = arg0 + (gPokenavState->unkBC8E - gPokenavState->numGiftRibbons);

    ribbonId = gPokenavState->unkBC4C[var0];
    spriteTemplate = gSpriteTemplate_RibbonIconBig;
    spriteTemplate.tileTag = gRibbonGfxData[ribbonId][0] + 11;
    spriteTemplate.paletteTag = gRibbonGfxData[ribbonId][1] + 10;
    spriteId = CreateSprite(&spriteTemplate, arg0 * 16 + 96, arg1 * 16 + 40, 2);
    if (spriteId != MAX_SPRITES)
        return &gSprites[spriteId];
    else
        return NULL;
}

void UpdateAndZoomInSelectedRibbon(void)
{
    gPokenavState->bigRibbonSprite = CreateBigRibbonSprite(gPokenavState->unkBC90, gPokenavState->unkBC91);
    if (gPokenavState->bigRibbonSprite)
    {
        StartSpriteAffineAnim(gPokenavState->bigRibbonSprite, RIBBONANIM_ZOOM_IN);
        gPokenavState->unkBC92 = 1;
    }
    else
    {
        gPokenavState->unkBC92 = 0;
    }
}

bool8 IsRibbonAnimating(void)
{
    if (gPokenavState->unkBC92)
    {
        gPokenavState->unkBC92 = !gPokenavState->bigRibbonSprite->affineAnimEnded;
        return gPokenavState->unkBC92;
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
        gPokenavState->unkBC92 = 1;
    }
    else
    {
        gPokenavState->unkBC92 = 0;
    }
}

bool8 sub_80F3BD4(void)
{
    if (gPokenavState->unkBC92)
    {
        gPokenavState->unkBC92 = !gPokenavState->bigRibbonSprite->affineAnimEnded;
        if (!gPokenavState->unkBC92)
        {
            FreeOamMatrix(gPokenavState->bigRibbonSprite->oam.matrixNum);
            DestroySprite(gPokenavState->bigRibbonSprite);
            gPokenavState->bigRibbonSprite = NULL;
        }

        return gPokenavState->unkBC92;
    }
    else
    {
        return FALSE;
    }
}

void sub_80F3C2C(void)
{
    u16 i;

    if (gPokenavState->bigRibbonSprite)
    {
        FreeOamMatrix(gPokenavState->bigRibbonSprite->oam.matrixNum);
        DestroySprite(gPokenavState->bigRibbonSprite);
        gPokenavState->bigRibbonSprite = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(gPokenavState->unkA44C); i++)
        FreeSpriteTilesByTag(i + 0xB);

    for (i = 0; i < 5; i++)
        FreeSpritePaletteByTag(i + 0xA);

    sub_80F2F48();
}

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
    FreeSpriteTilesByTag(0x17);
    FreeSpritePaletteByTag(0xF);
}

void CreateConditionSparkleSprites(void)
{
    u8 spriteId;
    u16 i;
    u8 count;
    struct PokenavMonListItem *var0 = &gPokenavState->monData[gPokenavState->currIndex];

    if (!var0->unk3_14)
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

    InitConditionSparkles(count, 1);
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

void SpriteCB_ConditionSparkle_DoNextAfterDelay(struct Sprite *sprite)
{
    if (++sprite->data[1] > 60)
    {
        sprite->data[1] = 0;
        InitConditionSparkles(sprite->data[2], 0);
    }
}

void SpriteCB_ConditionSparkle_WaitForAllAnim(struct Sprite *sprite)
{
    if (sprite->animEnded)
    {
        sprite->data[1] = 0;
        sprite->callback = SpriteCB_ConditionSparkle_DoNextAfterDelay;
    }
}

void SetConditionSparklePosition(struct Sprite *sprite)
{
    if (gPokenavState->unk8768)
    {
        sprite->x = gPokenavState->unk8768->x
                         + gPokenavState->unk8768->x2
                         + gConditionSparkleCoords[sprite->data[0]][0];
        sprite->y = gPokenavState->unk8768->y
                         + gPokenavState->unk8768->y2
                         + gConditionSparkleCoords[sprite->data[0]][1];
    }
    else
    {
        sprite->x = gConditionSparkleCoords[sprite->data[0]][0] + 40;
        sprite->y = gConditionSparkleCoords[sprite->data[0]][1] + 104;
    }
}

void SpriteCB_ConditionSparkle(struct Sprite *sprite)
{
    if (sprite->data[1])
    {
        if (--sprite->data[1])
            return;

        SeekSpriteAnim(sprite, 0);
        sprite->invisible = FALSE;
    }

    SetConditionSparklePosition(sprite);
    if (sprite->animEnded)
    {
        sprite->invisible = TRUE;
        if (sprite->data[3] == sprite->data[2])
        {
            if (sprite->data[3] == MAX_CONDITION_SPARKLES - 1)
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

void InitConditionSparkles(u8 count, bool8 allowFirstShowAll)
{
    u16 i;

    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
    {
        if (gPokenavState->conditionSparkleSprites[i])
        {
            gPokenavState->conditionSparkleSprites[i]->data[0] = i;
            gPokenavState->conditionSparkleSprites[i]->data[1] = i * 16 + 1;
            gPokenavState->conditionSparkleSprites[i]->data[2] = count;
            gPokenavState->conditionSparkleSprites[i]->data[3] = i;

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

void ShowAllConditionSparkles(void)
{
    u16 i;

    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
    {
        if (gPokenavState->conditionSparkleSprites[i])
        {
            SeekSpriteAnim(gPokenavState->conditionSparkleSprites[i], 0);
            gPokenavState->conditionSparkleSprites[i]->invisible = FALSE;
        }
    }
}

void sub_80F3FF0(void)
{
    gPokenavState->unk306 = 0;
    if (!gPokenavState->isLinkActive)
        while (InitPokenavMainMenuResources());
}

bool8 InitPokenavMainMenuResources(void)
{
    u8 paletteIndex;
    u8 spriteId;
    struct SpritePalette spritePalette;

    switch (gPokenavState->unk306)
    {
    case 0:
        LZ77UnCompWram(gSpinningPokenav_Gfx, gPokenavState->unk131E4);
        break;
    case 1:
    {
        struct SpriteSheet spriteSheet = {
            .data = gPokenavState->unk131E4,
            .size = sizeof(gPokenavState->unk131E4),
            .tag = 0x18,
        };
        LoadSpriteSheet(&spriteSheet);
        break;
    }
    case 2:
        spritePalette = gSpinningPokenavSpritePalette;
        LoadSpritePalette(&spritePalette);
        paletteIndex = IndexOfSpritePaletteTag(0x10);
        gPokenavState->palettes = -3 & ~(1 << (paletteIndex + 0x10));
        break;
    case 3:
        spriteId = CreateSprite(&gSpinningPokenavSpriteTemplate, 218, 14, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavState->spinningPokenav = &gSprites[spriteId];
            gPokenavState->spinningPokenav->data[0] = 0;
        }
        else
        {
            gPokenavState->spinningPokenav = NULL;
        }

        gPokenavState->unk306++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavState->unk306++;
    return TRUE;
}

void SpriteCB_SpinningPokenav(struct Sprite *sprite)
{
    sprite->y2 = -gPokenavState->menuHeaderYOffset;
    if (sprite->y2 <= -32)
    {
        if (sprite->data[0] == 0)
        {
            sprite->invisible = TRUE;
            sprite->data[0] = 1;
        }
    }
    else
    {
        if (sprite->data[0] == 1)
        {
            sprite->invisible = FALSE;
            sprite->data[0] = 0;
        }
    }
}

void sub_80F4194(u8 *arg0, u8 *text)
{
    u8 i;
    u8 *tileBuffer;
    u32 *tileBuf2;

    tileBuffer = gPokenavTileBuffer;
    DmaFill16(3, 0x1111, tileBuffer, 0x280);
    DmaFill16Defvars(3, 0x1111, 0x400 + tileBuffer, 0x280);
    Text_RenderToTileBuffer(&gPokenavTrainerEyesNameWindowTemplate, tileBuffer, text);

    DmaClear16(3, tileBuffer + 0x220, 0x60);
    DmaClear16(3, tileBuffer + 0x620, 0x60);

    tileBuf2 = (int *)tileBuffer + 0x80;
    tileBuf2[0] &= 0x0FFFFFFF;
    tileBuf2[1] &= 0x0FFFFFFF;
    tileBuf2[2] &= 0x0FFFFFFF;
    tileBuf2[3] &= 0x0FFFFFFF;
    tileBuf2[4] &= 0x0FFFFFFF;
    tileBuf2[5] &= 0x0FFFFFFF;
    tileBuf2[6] &= 0x0FFFFFFF;
    tileBuf2[7] &= 0x0FFFFFFF;

    tileBuf2 = (int *)tileBuffer + 0x180;
    tileBuf2[0] &= 0x0FFFFFFF;
    tileBuf2[1] &= 0x0FFFFFFF;
    tileBuf2[2] &= 0x0FFFFFFF;
    tileBuf2[3] &= 0x0FFFFFFF;
    tileBuf2[4] &= 0x0FFFFFFF;
    tileBuf2[5] &= 0x0FFFFFFF;
    tileBuf2[6] &= 0x0FFFFFFF;
    tileBuf2[7] &= 0x0FFFFFFF;

    for (i = 0; i < 5; i++)
    {
        DmaCopy16(3, &tileBuffer[128 * i], &arg0[i * 256], 128);
        i++;i--; // fakematch
        DmaCopy16(3, &tileBuffer[128 * i + 0x400], &arg0[32 * ((i * 8) + 4)], 128);
    }
}

void sub_80F42C4(u8 *arg0)
{
    u16 i, tileOffset;
    u8 spriteId;
    struct SpriteSheet spriteSheet = {
        .data = gPokenavState->unkD1E4[0],
        .size = 0x500,
        .tag = 0x1A,
    };

    sub_80F4194(gPokenavState->unkD1E4[0], arg0);
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&gSpritePalette_TrainerEyesName);

    tileOffset = 0;
    for (i = 0; i < ARRAY_COUNT(gPokenavState->unkCED4); i++)
    {
        spriteId = CreateSprite(&gSpriteTemplate_TrainerEyesName, i * 32 + 113, 16, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.tileNum += tileOffset;
            gPokenavState->unkCED4[i] = &gSprites[spriteId];
        }
        else
        {
            gPokenavState->unkCED4[i] = NULL;
        }

        tileOffset += 8;
    }
}

void sub_80F4394(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavState->unkCED4); i++)
    {
        if (gPokenavState->unkCED4[i])
            DestroySprite(gPokenavState->unkCED4[i]);
    }

    FreeSpriteTilesByTag(0x1A);
    FreeSpritePaletteByTag(0x12);
}

void sub_80F43D4(u8 *arg0)
{
    u16 tile;

    sub_80F4194(gPokenavState->unkD1E4[0], arg0);
    tile = GetSpriteTileStartByTag(0x1A);
    if (tile != 0xFFFF)
    DmaCopy32Defvars(3, gPokenavState->unkD1E4[0], OBJ_VRAM0 + TILE_OFFSET_4BPP(tile), 0x500);
}

u8 *sub_80F4428(u8 *str, u16 listId, u8 arg2)
{
    return CopyConditionMonNameGender(str, listId, arg2);
}

u8 *sub_80F443C(u8 *dst, u16 num)
{
    return AlignInt1InMenuWindow(StringCopy(dst, gText_Number2), num, 56, 1);
}

u8 *sub_80F445C(u8 *arg0, u16 arg1)
{
    u8 *buffer = AlignInt1InMenuWindow(arg0, arg1, 23, 1);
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
    buffer = AlignInt1InMenuWindow(buffer, gPokenavState->unk8774 + 1, 50, 1);
    return buffer;
}

u32 GetBoxOrPartyMonData(u16 boxId, u16 monId, int request, u8 *dst)
{
    if (boxId == TOTAL_BOXES_COUNT)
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

void CopyMonNameGenderLocation(s16 listId, u8 loadId)
{
    u8 boxId;
    u8 var0 = gPokenavState->monData[listId].unk3_14;
    if (var0)
    {
        sub_80F4428(gPokenavState->nameText[loadId], listId, 0);
        boxId = gPokenavState->monData[listId].boxId;
        if (boxId == TOTAL_BOXES_COUNT)
            AlignStringInMenuWindow(gPokenavState->locationText[loadId], gText_InParty, 64, 0);
        else
            AlignStringInMenuWindow(gPokenavState->locationText[loadId], gPokemonStorage.boxNames[boxId], 64, 0);

        gPokenavState->unk8937[loadId] = 1;
    }
    else
    {
        AlignStringInMenuWindow(gPokenavState->nameText[loadId], gText_EmptyString, 104, 0);
        AlignStringInMenuWindow(gPokenavState->locationText[loadId], gText_EmptyString, 64, 0);
        gPokenavState->unk8937[loadId] = var0;
    }
}

void GetMonConditionGraphData(s16 listId, u8 loadId)
{
    u16 i;
    u16 boxId;
    u16 monId;

    if (gPokenavState->monData[listId].unk3_14)
    {
        boxId = gPokenavState->monData[listId].boxId;
        monId = gPokenavState->monData[listId].monId;
        gPokenavState->conditions[loadId][CONDITION_COOL] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_COOL, NULL);
        gPokenavState->conditions[loadId][CONDITION_TOUGH] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_TOUGH, NULL);
        gPokenavState->conditions[loadId][CONDITION_SMART] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SMART, NULL);
        gPokenavState->conditions[loadId][CONDITION_CUTE] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_CUTE, NULL);
        gPokenavState->conditions[loadId][CONDITION_BEAUTY] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_BEAUTY, NULL);

        gPokenavState->numSparkles[loadId] = GET_NUM_CONDITION_SPARKLES(GetBoxOrPartyMonData(boxId, monId, MON_DATA_SHEEN, NULL));

        gPokenavState->monMarks[loadId] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_MARKINGS, NULL);
        ConditionGraph_CalcPositions(gPokenavState->conditions[loadId], gPokenavState->savedPositions[loadId]);
    }
    else
    {
        for (i = 0; i < CONDITION_COUNT; i++)
        {
            gPokenavState->conditions[loadId][i] = 0;
            gPokenavState->savedPositions[loadId][i].x = CONDITION_GRAPH_CENTER_X;
            gPokenavState->savedPositions[loadId][i].y = CONDITION_GRAPH_CENTER_Y;
        }
    }
}

void ConditionGraphDrawMonPic(s16 listId, u8 loadId)
{
    u16 species;
    u32 otId;
    u32 personality;
    u16 boxId;
    u16 monId;

    if (gPokenavState->monData[listId].unk3_14)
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
            gPokenavState->unk131E4,
            gPokenavState->unkD1E4[loadId],
            species,
            personality);

        LZ77UnCompWram(GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality), gPokenavState->unk0[loadId]);
        gPokenavState->unkD1D6[loadId] = species;
    }
}

void LoadMonInfo(s16 listId, u8 loadId)
{
    CopyMonNameGenderLocation(listId, loadId);
    GetMonConditionGraphData(listId, loadId);
    ConditionGraphDrawMonPic(listId, loadId);
}

void sub_80F492C(void)
{
    gPokenavState->listCount = 0;
}

void InsertMonListItem(struct PokenavMonListItem *item)
{
    u16 left, right, insertionIdx;

    left = 0;
    right = gPokenavState->listCount;
    insertionIdx = left + (right - left)/ 2;
    while (right != insertionIdx)
    {
        if (item->data > gPokenavState->monData[insertionIdx].data)
            right = insertionIdx;
        else
            left = insertionIdx + 1;

        insertionIdx = left + (right - left) / 2;
    }

    for ( right = gPokenavState->listCount; right > insertionIdx; right--)
    {
        gPokenavState->monData[right] = gPokenavState->monData[right - 1];
    }

    gPokenavState->monData[insertionIdx] = *item;
    gPokenavState->listCount++;
}

void sub_80F49F4(void)
{
    u16 i;

    gPokenavState->monData[0].unk2_5 = 1;
    for (i = 1; i < gPokenavState->listCount; i++)
    {
        if (gPokenavState->monData[i].data == gPokenavState->monData[i - 1].data)
            gPokenavState->monData[i].unk2_5 = gPokenavState->monData[i - 1].unk2_5;
        else
            gPokenavState->monData[i].unk2_5 = i + 1;
    }

    gPokenavState->selectedIndexOffset = 0;
    gPokenavState->windowTopIndex = 0;
    gPokenavState->unk876E = 0;
    gPokenavState->unk8772 = gPokenavState->listCount < 9 ? (gPokenavState->listCount - 1) : 7;
    gPokenavState->unk8774 = gPokenavState->listCount - 1;
    gPokenavState->unk87C9 = gPokenavState->unk8774 > 7;
}

void LoadInitialMonInfo(void)
{
    s16 nextSelection;
    s16 prevSelection;

    LoadMonInfo(gPokenavState->currIndex, 0);
    sub_80F2E18(0);
    if (gPokenavState->unk87DA == 1)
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
        if (nextSelection >= gPokenavState->unk87DA)
            nextSelection = 0;

        prevSelection = gPokenavState->currIndex - 1;
        if (prevSelection < 0)
            prevSelection = gPokenavState->unk87DA - 1;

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
            gPokenavState->monData[numMons].unk2_5 = numMons + 1;
            gPokenavState->monData[numMons].unk3_14 = 1;
            numMons++;
        }
    }

    gPokenavState->monData[numMons].boxId = 0;
    gPokenavState->monData[numMons].monId = 0;
    gPokenavState->monData[numMons].unk2_5 = 0;
    gPokenavState->monData[numMons].unk3_14 = 0;
    gPokenavState->currIndex = 0;
    gPokenavState->unk87DA = numMons + 1;
    LoadInitialMonInfo();
    gPokenavState->unk87CB = 1;
}

void InitSearchResultsConditionList(void)
{
    gPokenavState->currIndex = gPokenavState->unk876E;
    LoadInitialMonInfo();

    if (gPokenavState->unk8774 == 0)
        gPokenavState->unk87CB = 0;
    else
        gPokenavState->unk87CB = 1;
}

void sub_80F4D44(void)
{
    gPokenavState->boxId = 0;
    gPokenavState->monId = 0;
    sub_80F492C();

    if (!gPokenavState->isLinkActive)
        while (sub_80F4D88());
}

bool8 sub_80F4D88(void)
{
    u16 i;
    register int mask asm("r3"); // FIXME
    int nextValue;
    struct PokenavMonListItem item;

    switch (gPokenavState->boxId)
    {
    default:
        item.unk3_14 = 1;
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

            gPokenavState->monId++;
            mask = 0xFF;
            if (gPokenavState->monId == IN_BOX_COUNT)
            {
                gPokenavState->monId = 0;
                nextValue = gPokenavState->boxId + 1;
                gPokenavState->boxId = nextValue;
                if ((nextValue & mask) == TOTAL_BOXES_COUNT)
                    break;
            }
        }
        break;
    case TOTAL_BOXES_COUNT:
        item.unk3_14 = 1;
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

        sub_80F49F4();
        gPokenavState->unk87DA = gPokenavState->listCount;
        gPokenavState->boxId++;
        break;
    case 15:
        return FALSE;
    }

    return TRUE;
}

void DoConditionGraphEnterTransition(void)
{
    ConditionGraph_SetNewPositions(gPokenavState->savedPositions[CONDITION_GRAPH_LOAD_MAX - 1], gPokenavState->savedPositions[gPokenavState->loadId]);
    ConditionGraph_TryUpdate();
}

bool8 ConditionMenu_UpdateMonEnter(void)
{
    bool8 graphUpdating = ConditionGraph_TryUpdate();
    bool8 monUpdating = MoveConditionMonOnscreen();
    return graphUpdating || monUpdating;
}

void DoConditionGraphExitTransition(void)
{
    if (gPokenavState->inSearchMode || gPokenavState->currIndex != gPokenavState->playerPartyCount)
        ConditionGraph_SetNewPositions(gPokenavState->savedPositions[gPokenavState->loadId], gPokenavState->savedPositions[CONDITION_GRAPH_LOAD_MAX - 1]);
}

bool8 ConditionMenu_UpdateMonExit(void)
{
    bool8 graphUpdating = ConditionGraph_TryUpdate();
    bool8 monUpdating = MoveConditionMonOffscreen();
    return graphUpdating || monUpdating;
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

    ConditionGraph_SetNewPositions(gPokenavState->savedPositions[gPokenavState->loadId], gPokenavState->savedPositions[newLoadId]);
    startedOnMon = gPokenavState->monData[gPokenavState->currIndex].unk3_14;
    if (moveUp)
    {
        gPokenavState->nextLoadIdUp = gPokenavState->nextLoadIdDown;
        gPokenavState->nextLoadIdDown = gPokenavState->loadId;
        gPokenavState->loadId = newLoadId;
        gPokenavState->toLoadId = gPokenavState->nextLoadIdUp;

        gPokenavState->currIndex = gPokenavState->currIndex
                                     ? gPokenavState->currIndex - 1
                                     : gPokenavState->unk87DA - 1;
        gPokenavState->toLoadListIndex = gPokenavState->currIndex
                                     ? gPokenavState->currIndex - 1
                                     : gPokenavState->unk87DA - 1;
    }
    else
    {
        gPokenavState->nextLoadIdDown = gPokenavState->nextLoadIdUp;
        gPokenavState->nextLoadIdUp = gPokenavState->loadId;
        gPokenavState->loadId = newLoadId;
        gPokenavState->toLoadId = gPokenavState->nextLoadIdDown;

        gPokenavState->currIndex = (gPokenavState->currIndex < gPokenavState->unk87DA - 1)
                                     ? gPokenavState->currIndex + 1
                                     : 0;
        gPokenavState->toLoadListIndex = (gPokenavState->currIndex < gPokenavState->unk87DA - 1)
                                     ? gPokenavState->currIndex + 1
                                     : 0;
    }

    endedOnMon = gPokenavState->monData[gPokenavState->currIndex].unk3_14;
    if (!startedOnMon)
        gPokenavState->loadNewSelection = LoadNewSelection_CancelToMon;
    else if (!endedOnMon)
        gPokenavState->loadNewSelection = LoadNewSelection_MonToCancel;
    else
        gPokenavState->loadNewSelection = LoadNewSelection_MonToMon;

    gPokenavState->helperState = 0;
}

bool8 gpu_sync_bg_show(void)
{
    return gPokenavState->loadNewSelection();
}

bool8 LoadNewSelection_CancelToMon(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        sub_80F2E18(gPokenavState->loadId);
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

bool8 LoadNewSelection_MonToCancel(void)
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

bool8 LoadNewSelection_MonToMon(void)
{
    switch (gPokenavState->helperState)
    {
    case 0:
        ConditionGraph_TryUpdate();
        if (!MoveConditionMonOffscreen())
        {
            sub_80F2E18(gPokenavState->loadId);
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
    int coord;
    int increment;

    for (i = 0; i < CONDITION_COUNT; i++)
    {
        coord = old[i].x << 8;
        increment = ((new[i].x - old[i].x) << 8) / CONDITION_GRAPH_UPDATE_STEPS;
        for (j = 0; j < CONDITION_GRAPH_UPDATE_STEPS - 1; j++)
        {
            gPokenavState->newPositions[j][i].x = SHIFT_RIGHT_ADJUSTED(coord, 8);
            coord += increment;
        }

        gPokenavState->newPositions[j][i].x = new[i].x;
        coord = old[i].y << 8;
        increment = ((new[i].y - old[i].y) << 8) / CONDITION_GRAPH_UPDATE_STEPS;
        for (j = 0; j < CONDITION_GRAPH_UPDATE_STEPS - 1; j++)
        {
            gPokenavState->newPositions[j][i].y = SHIFT_RIGHT_ADJUSTED(coord, 8);
            coord += increment;
        }

        gPokenavState->newPositions[j][i].y = new[i].y;
    }

    gPokenavState->updateCounter = 0;
}

bool8 ConditionGraph_TryUpdate(void)
{
    if (gPokenavState->updateCounter < CONDITION_GRAPH_UPDATE_STEPS)
    {
        ConditionGraph_Update(gPokenavState->newPositions[gPokenavState->updateCounter++]);
        return gPokenavState->updateCounter != CONDITION_GRAPH_UPDATE_STEPS;
    }
    else
    {
        return FALSE;
    }
}

void sub_80F5550(struct UCoords16 *old, struct UCoords16 *new)
{
    ConditionGraph_SetNewPositions(old, new);
}

bool8 sub_80F555C(void)
{
    return ConditionGraph_TryUpdate();
}

void ConditionGraph_Update(struct UCoords16 *positions)
{
    u16 i;

    for (i = 0; i < CONDITION_COUNT; i++)
        gPokenavState->curPositions[i] = positions[i];

    gPokenavState->needsDraw = 1;
}

void ConditionGraph_CalcPositions(u8 *conditions, struct UCoords16 positions[])
{
    u16 i;
    u8 lineLength = gConditionToLineLength[*conditions++];
    u8 sinIdx;
    s8 posIdx;

    positions[GRAPH_COOL].x = CONDITION_GRAPH_CENTER_X;
    positions[GRAPH_COOL].y = CONDITION_GRAPH_CENTER_Y - lineLength;

    sinIdx = 0x40;
    posIdx = GRAPH_COOL;
    for (i = 1; i < CONDITION_COUNT; i++)
    {
        sinIdx += 0x33;
        posIdx--;
        if (posIdx < 0)
            posIdx = CONDITION_COUNT - 1;
        if (posIdx == GRAPH_CUTE)
            sinIdx++;
        lineLength = gConditionToLineLength[*conditions++];
        positions[posIdx].x = ((lineLength * gSineTable[sinIdx + 0x40]) >> 8) + CONDITION_GRAPH_CENTER_X;
        positions[posIdx].y = CONDITION_GRAPH_CENTER_Y - ((lineLength * gSineTable[sinIdx]) >> 8);

        if (posIdx <= GRAPH_CUTE && (lineLength != 0x20 || posIdx != GRAPH_CUTE))
            positions[posIdx].x = ((lineLength * gSineTable[sinIdx + 0x40]) >> 8) + (CONDITION_GRAPH_CENTER_X + 1);
    }
}

void sub_80F567C(u8 *conditions, struct UCoords16 positions[])
{
    ConditionGraph_CalcPositions(conditions, positions);
}

static void ConditionGraph_CalcLine(u16 * scanline, struct UCoords16 * pos1, struct UCoords16 * pos2, bool8 dir, u16 * overflowScanline)
{
    u16 i, height, top, bottom, x2;
    u16 *ptr;
    s32 x, xIncrement;

    xIncrement = 0;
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

        gPokenavState->bottom = top + i;
        scanline += (gPokenavState->bottom - CONDITION_GRAPH_TOP_Y) * 2;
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

        gPokenavState->bottom = top + i;
        overflowScanline += (gPokenavState->bottom - CONDITION_GRAPH_TOP_Y) * 2;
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
        gPokenavState->bottom = top;
        scanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        overflowScanline += (top - CONDITION_GRAPH_TOP_Y) * 2;
        scanline[1] = pos1->x + 1;
        overflowScanline[0] = pos2->x;
        overflowScanline[1] = CONDITION_GRAPH_CENTER_X;
        return;
    }

    ptr[dir] = dir + x2;
}

void ConditionGraph_CalcRightHalf(struct UCoords16 * curPositions)
{
    u16 i, y, bottom;

    if (curPositions[GRAPH_COOL].y < curPositions[GRAPH_BEAUTY].y)
    {
        y = curPositions[GRAPH_COOL].y;
        ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineRight, &curPositions[GRAPH_COOL], &curPositions[GRAPH_BEAUTY], 1, NULL);
    }
    else
    {
        y = curPositions[GRAPH_BEAUTY].y;
        ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineRight, &curPositions[GRAPH_BEAUTY], &curPositions[GRAPH_COOL], 0, NULL);
    }
    ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineRight, &curPositions[GRAPH_BEAUTY], &curPositions[GRAPH_CUTE], 1, NULL);

    i = curPositions[GRAPH_CUTE].y <= curPositions[GRAPH_SMART].y;
    ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineRight, &curPositions[GRAPH_CUTE], &curPositions[GRAPH_SMART], i, (u16 *)gPokenavState->scanlineLeft);
    for (i = CONDITION_GRAPH_TOP_Y; i < y; i++)
    {
        gPokenavState->scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->scanlineRight[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

    for (i = curPositions[GRAPH_COOL].y; i <= gPokenavState->bottom; i++)
        gPokenavState->scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = CONDITION_GRAPH_CENTER_X;

    bottom = max(gPokenavState->bottom, curPositions[GRAPH_CUTE].y);
    for (i = bottom + 1; i < (CONDITION_GRAPH_BOTTOM_Y + 1); i++)
    {
        gPokenavState->scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->scanlineRight[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

//    for (i = 56; i < 122; i++)
//    {
//        if (gPokenavState->scanlineRight[i - 56][0] == 0 && gPokenavState->scanlineRight[i - 56][1] != 0)
//            gPokenavState->scanlineRight[i - 56][0] = 155;
//    }
}

void ConditionGraph_CalcLeftHalf(struct UCoords16 *curPositions)
{
    u16 i, y, bottom;

    if (curPositions[GRAPH_COOL].y < curPositions[GRAPH_TOUGH].y)
    {
        y = curPositions[GRAPH_COOL].y;
        ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineLeft, &curPositions[GRAPH_COOL], &curPositions[GRAPH_TOUGH], 0, NULL);
    }
    else
    {
        y = curPositions[GRAPH_TOUGH].y;
        ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineLeft, &curPositions[GRAPH_TOUGH], &curPositions[GRAPH_COOL], 1, NULL);
    }

    ConditionGraph_CalcLine((u16 *)gPokenavState->scanlineLeft, &curPositions[GRAPH_TOUGH], &curPositions[GRAPH_SMART], 0, NULL);

    for (i = CONDITION_GRAPH_TOP_Y; i < y; i++)
    {
        gPokenavState->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

    for (i = curPositions[GRAPH_COOL].y; i <= gPokenavState->bottom; i++)
        gPokenavState->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = CONDITION_GRAPH_CENTER_X;

    bottom = max(gPokenavState->bottom, curPositions[GRAPH_SMART].y + 1);
    for (i = bottom; i < (CONDITION_GRAPH_BOTTOM_Y + 1); i++)
    {
        gPokenavState->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavState->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

//    for (i = 0; i < 66; i++)
//    {
//        if (gPokenavState->scanlineLeft[i][0] >= gPokenavState->scanlineLeft[i][1])
//        {
//            gPokenavState->scanlineLeft[i][1] = 0;
//            gPokenavState->scanlineLeft[i][0] = 0;
//        }
//    }
}

void ConditionGraph_InitResetScanline(void)
{
    gPokenavState->scanlineResetState = 0;
}

extern const struct ScanlineEffectParams gConditionGraphScanline;

bool8 ConditionGraph_ResetScanline(void)
{
    s32 i;
    struct ScanlineEffectParams params;

    switch (gPokenavState->scanlineResetState)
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
        gPokenavState->scanlineResetState++;
        return TRUE;
    case 1:
        params = gConditionGraphScanline;
        ScanlineEffect_SetParams(params);
        gPokenavState->scanlineResetState++;
        break;
    }
    return FALSE;
}

void sub_80F5BDC(void)
{
    gScanlineEffect.state = 3;
    ScanlineEffect_InitHBlankDmaTransfer();
}

void ConditionGraph_Draw(void)
{
    u16 i;

    if (gPokenavState->needsDraw)
    {
        ConditionGraph_CalcRightHalf(gPokenavState->curPositions);
        ConditionGraph_CalcLeftHalf(gPokenavState->curPositions);
        for (i = 0; i < CONDITION_GRAPH_HEIGHT; i++)
        {
            gScanlineEffectRegBuffers[1][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 0] = gScanlineEffectRegBuffers[0][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 0] = (gPokenavState->scanlineRight[i][0] << 8) | (gPokenavState->scanlineRight[i][1]);
            gScanlineEffectRegBuffers[1][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 1] = gScanlineEffectRegBuffers[0][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 1] = (gPokenavState->scanlineLeft[i][0] << 8) | (gPokenavState->scanlineLeft[i][1]);
        }
        gPokenavState->needsDraw = 0;
    }
}

void sub_80F5CDC(u8 a0)
{
    u16 i, r5;

    if (gPokenavState->needsDraw)
    {
        ConditionGraph_CalcRightHalf(gPokenavState->curPositions);
        ConditionGraph_CalcLeftHalf(gPokenavState->curPositions);
        r5 = 2 * ((CONDITION_GRAPH_TOP_Y - 1) - a0);
        for (i = 0; i < CONDITION_GRAPH_HEIGHT; i ++)
        {
            gScanlineEffectRegBuffers[1][r5 + 0] = gScanlineEffectRegBuffers[0][r5 + 0] = (gPokenavState->scanlineRight[i][0] << 8) | (gPokenavState->scanlineRight[i][1]);
            gScanlineEffectRegBuffers[1][r5 + 1] = gScanlineEffectRegBuffers[0][r5 + 1] = (gPokenavState->scanlineLeft[i][0] << 8) | (gPokenavState->scanlineLeft[i][1]);
            r5 += 2;
        }
        gPokenavState->needsDraw = 0;
    }
}

u8 sub_80F5DD4(void)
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
    if (gPokenavState->unk876E == 0)
    {
        return 0;
    }
    if (gPokenavState->unk87C9 != 0 && gPokenavState->selectedIndexOffset == 0)
    {
        MoveListWindow(-1);
        sub_80F6074(-1);
        return 2;
    }
    gPokenavState->selectedIndexOffset--;
    if (gPokenavState->unk87C9 == 0 && gPokenavState->selectedIndexOffset < 0)
    {
        gPokenavState->selectedIndexOffset = gPokenavState->unk8772;
    }
    gPokenavState->unk876E = gPokenavState->windowTopIndex + gPokenavState->selectedIndexOffset;
    if (gPokenavState->unk876E > gPokenavState->unk8774)
    {
        gPokenavState->unk876E -= gPokenavState->unk8774 + 1;
    }
    return 1;
}

u8 PokenavList_MoveCursorDown(void)
{
    if (gPokenavState->unk876E == gPokenavState->unk8774)
    {
        return 0;
    }
    if (gPokenavState->unk87C9 != 0 && gPokenavState->selectedIndexOffset == 7)
    {
        MoveListWindow(1);
        sub_80F6074(1);
        return 2;
    }
    gPokenavState->selectedIndexOffset++;
    if (gPokenavState->unk87C9 == 0 && gPokenavState->selectedIndexOffset > gPokenavState->unk8772)
    {
        gPokenavState->selectedIndexOffset = 0;
    }
    gPokenavState->unk876E = gPokenavState->windowTopIndex + gPokenavState->selectedIndexOffset;
    if (gPokenavState->unk876E > gPokenavState->unk8774)
    {
        gPokenavState->unk876E -= gPokenavState->unk8774 + 1;
    }
    return 1;
}

u8 PokenavList_PageUp(void)
{
    s16 scroll;
    if (gPokenavState->windowTopIndex == 0 || gPokenavState->unk87C9 == 0)
    {
        return 0;
    }
    if (gPokenavState->windowTopIndex < 8)
    {
        scroll = -gPokenavState->windowTopIndex;
    }
    else
    {
        scroll = -8;
    }
    MoveListWindow(scroll);
    sub_80F6074(scroll);
    return 2;
}

u8 PokenavList_PageDown(void)
{
    s16 scroll;
    if (gPokenavState->unk8772 == gPokenavState->unk8774 || gPokenavState->unk87C9 == 0)
    {
        return 0;
    }
    scroll = gPokenavState->unk8774 - gPokenavState->unk8772;
    if (scroll > 8)
    {
        scroll = 8;
    }
    MoveListWindow(scroll);
    sub_80F6074(scroll);
    return 2;
}

void sub_80F6074(s16 delta)
{
    gPokenavState->windowTopIndex += delta;
    if (gPokenavState->windowTopIndex > gPokenavState->unk8774)
    {
        gPokenavState->windowTopIndex -= gPokenavState->unk8774 + 1;
    }
    if (gPokenavState->windowTopIndex < 0)
    {
        gPokenavState->windowTopIndex += gPokenavState->unk8774 + 1;
    }
    gPokenavState->unk8772 += delta;
    if (gPokenavState->unk8772 > gPokenavState->unk8774)
    {
        gPokenavState->unk8772 -= gPokenavState->unk8774 + 1;
    }
    if (gPokenavState->unk8772 < 0)
    {
        gPokenavState->unk8772 += gPokenavState->unk8774 + 1;
    }
    gPokenavState->unk876E += delta;
    if (gPokenavState->unk876E > gPokenavState->unk8774)
    {
        gPokenavState->unk876E -= gPokenavState->unk8774 + 1;
    }
    if (gPokenavState->unk876E < 0)
    {
        gPokenavState->unk876E += gPokenavState->unk8774 + 1;
    }
}

void sub_80F6134(void)
{
    if (gPokenavState->unk87C9 != 0)
    {
        if (gPokenavState->currIndex < gPokenavState->unk8774 - 7)
        {
            gPokenavState->selectedIndexOffset = 0;
            gPokenavState->windowTopIndex = gPokenavState->currIndex;
            gPokenavState->unk876E = gPokenavState->currIndex;
            gPokenavState->unk8772 = gPokenavState->windowTopIndex + 7;
            if (gPokenavState->unk8772 > gPokenavState->unk8774)
            {
                gPokenavState->unk8772 -= gPokenavState->unk8774 + 1;
            }
        }
        else
        {
            gPokenavState->windowTopIndex = gPokenavState->unk8774 - 7;
            gPokenavState->unk8772 = gPokenavState->unk8774;
            gPokenavState->unk876E = gPokenavState->currIndex;
            gPokenavState->selectedIndexOffset = 7 - (gPokenavState->unk8774 -  gPokenavState->unk876E);
        }
    }
    else
    {
        gPokenavState->selectedIndexOffset = gPokenavState->currIndex;
        gPokenavState->unk876E = gPokenavState->currIndex;
    }
}

void sub_80F6208(void)
{
    gPokenavState->boxId = 0;
    gPokenavState->monId = 0;
    gPokenavState->hasAnyRibbons = 0xFF;
    if (gPokenavState->isLinkActive == 0)
    {
        while (sub_80F6250())
            ;
    }
}

bool8 sub_80F6250(void)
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

void sub_80F638C(void)
{
    gPokenavState->boxId = 0;
    gPokenavState->monId = 0;
    sub_80F492C();
    if (gPokenavState->isLinkActive == 0)
    {
        while (sub_80F63D0())
            ;
    }
}

bool8 sub_80F63D0(void)
{
    struct PokenavMonListItem item;
    u8 ribbonCount;
    u16 i;

    switch (gPokenavState->boxId)
    {
    default:
        item.unk3_14 = 1;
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
        item.unk3_14 = 1;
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
        sub_80F49F4();
        gPokenavState->boxId++;
        return FALSE;
    }
    return TRUE;
}

u8 * CopyConditionMonNameGender(u8 * str, u16 listId, u8 sp4)
{
    u8 * dest = str;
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

        dest = ConvertIntToDecimalStringSimple(dest, level);
        if (sp4 == 1)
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
    u8 r0;

    CopyConditionMonNameGender(gPokenavState->nameText[0], gPokenavState->unk876E, 0);
    ConditionGraphDrawMonPic(gPokenavState->unk876E, 0);
    gPokenavState->currIndex = gPokenavState->unk876E;
    gPokenavState->unkBC8E = 0;
    ribbonId = 0;
    ribbonFlags = GetBoxOrPartyMonData(gPokenavState->monData[gPokenavState->unk876E].boxId, gPokenavState->monData[gPokenavState->unk876E].monId, MON_DATA_RIBBONS, NULL);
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
            r0 = 4;
            break;
        default:
            numRibbons = ribbonFlags & 1;
            ribbonFlags >>= 1;
            r0 = 1;
            break;
        };
        for (j = 0; j < numRibbons; j++)
            gPokenavState->unkBC4C[gPokenavState->unkBC8E++] = ribbonId + j;
        if (numRibbons && ribbonId > EFFORT_RIBBON)
            gPokenavState->numGiftRibbons++;
        ribbonId += r0;
    }
    if (gPokenavState->unkBC8E != gPokenavState->numGiftRibbons)
    {
        gPokenavState->unkBC90 = 0;
        gPokenavState->unkBC91 = 0;
    }
    else
    {
        gPokenavState->unkBC90 = 0;
        gPokenavState->unkBC91 = GIFT_RIBBON_ROW;
    }
    numRibbons = gPokenavState->unkBC8E - gPokenavState->numGiftRibbons;
    for (i = 0; i < GIFT_RIBBON_ROW; i++)
    {
        if (numRibbons > RIBBONS_PER_ROW - 1)
        {
            gPokenavState->unkBC96[i] = RIBBONS_PER_ROW;
            numRibbons -= RIBBONS_PER_ROW;
        }
        else
        {
            gPokenavState->unkBC96[i] = numRibbons;
            numRibbons = 0;
        }
    }
    gPokenavState->unkBC96[i] = gPokenavState->numGiftRibbons;
}

u8 sub_80F68E8(void)
{
    s8 r5 = gPokenavState->unkBC90;
    s8 r4 = gPokenavState->unkBC91;
    s8 r12 = 1;
    do
    {
        if (JOY_REPEAT(DPAD_UP) && r4 > 0)
        {
            while (r4 > 0)
            {
                r4--;
                if (gPokenavState->unkBC96[r4] != 0)
                    break;
            }
            if (gPokenavState->unkBC96[r4] != 0)
            {
                if (r5 >= gPokenavState->unkBC96[r4])
                    r5 = gPokenavState->unkBC96[r4] - 1;
                break;
            }
            r4 = gPokenavState->unkBC91;
        }
        if (JOY_REPEAT(DPAD_DOWN) && r4 < GIFT_RIBBON_ROW)
        {
            while (r4 < GIFT_RIBBON_ROW)
            {
                r4++;
                if (gPokenavState->unkBC96[r4] != 0)
                    break;
            }
            if (gPokenavState->unkBC96[r4] != 0)
            {
                if (r5 >= gPokenavState->unkBC96[r4])
                    r5 = gPokenavState->unkBC96[r4] - 1;
                break;
            }
            r4 = gPokenavState->unkBC91;
        }
        if (JOY_REPEAT(DPAD_LEFT))
        {
            if (r5 > 0)
            {
                r5--;
                break;
            }
        }
        if (JOY_REPEAT(DPAD_RIGHT))
        {
            if (r5 < gPokenavState->unkBC96[r4] - 1)
            {
                r5++;
                break;
            }
        }
        r12 = 0;
    } while (0);
    if (r12)
    {
        if (r5 != gPokenavState->unkBC90 || r4 != gPokenavState->unkBC91)
        {
            gPokenavState->unkBC90 = r5;
            gPokenavState->unkBC91 = r4;
        }
        else
            r12 = 0;
    }
    return r12;
}

void sub_80F6A4C(s8 a0)
{
    gPokenavState->unk876E += a0;
    if (gPokenavState->unk876E < 0)
    {
        gPokenavState->unk876E = gPokenavState->unk8774;
    }
    if (gPokenavState->unk876E > gPokenavState->unk8774)
    {
        gPokenavState->unk876E = 0;
    }
    gPokenavState->unkBC94 = a0;
    gPokenavState->currIndex = gPokenavState->unk876E;
    REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ | WININ_WIN0_CLR | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_ALL | WINOUT_WINOBJ_ALL;
    REG_WIN0H = WIN_RANGE(88, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(32, 96);
    gPokenavState->helperState = 0;
}

bool8 sub_80F6AF0(void)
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
        sub_80F1480();
        GetMonRibbons();
        gPokenavState->helperState++;
        break;
    case 2:
        DrawMonRibbonIcons();
        gPokenavState->helperState++;
        break;
    case 3:
        sub_80F13FC();
        gPokenavState->helperState++;
        break;
    case 4:
        ConditionGraphDrawMonPic(gPokenavState->unk876E, 0);
        gPokenavState->helperState++;
        break;
    case 5:
        sub_80F2E18(0);
        gPokenavState->helperState++;
        break;
    case 6:
        if (!MoveConditionMonOnscreen())
        {
            sub_80F1438();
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
