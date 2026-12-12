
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

extern const u8 gUnknown_083E0314[];
extern const u16 gUnknown_08E9F9E8[];
extern const u16 gMonRibbonListFramePal[];
extern const u8 gUnknown_08E9FC64[];
extern const u8 gUnknown_083E0354[];
extern const u8 gUnknown_08E9FD64[];
extern const u8 gUnknown_08E9FE54[];
extern const u8 gUnknown_08E9FD1C[];
extern const u16 gConditionSearchResultFramePal[];
extern const u8 gUnknown_083E0334[];
extern const u16 gUnknown_083E02B4[];
extern const u8 gPokenavConditionSearch2_Gfx[];
extern const u16 gConditionGraphData_Pal[];
extern const u8 gGraphData_Tilemap[];
extern const u8 *const gPokenavCityMaps[][2];
extern const u16 gRegionMapCityZoomTiles_Pal[];
extern const u8 gRegionMapCityZoomTiles_Gfx[];
extern const u16 gPokenavBgDotsPal[];
extern const u8 *const gUnknown_083E31B0[];
extern const u8 *const gUnknown_083E31CC[];
extern const u8 *const gUnknown_083E31D8[];
extern u8 *gUnknown_083DFEC8;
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
extern void (*const gUnknown_083E3270[])(u16, u16);
extern const u8 gUnknown_083E039C[];
extern const u8 gUnknown_083E03A0[];
extern const u8 *const gTrainerEyeDescriptions[];
extern const u8 gRibbonIconsSmall_Gfx[];
extern const u16 gPokenavRibbonsSummaryBg_Pal[];
extern const u16 gUnknown_083E03A8[];
extern const u16 gRibbonIconPalettes[][16];
extern const u16 gRibbonGfxData[][2];
extern const u8 *const gRibbonDescriptionPointers[][2];
extern const u8 *const gGiftRibbonDescriptionPointers[][2];
extern const u8 gUnknown_08E9FF58[];
extern const u8 gPokenavRibbonPokeView_Gfx[];
extern const u16 gMonFrame_Pal[];
extern const u16 gUnknown_083E0144[];
extern const u8 gPokenavMenuOptions_Gfx[];
extern const u8 gPokenavConditionMenu_Gfx[];
extern const u8 gPokenavConditionSearch_Gfx[];
extern const struct SpriteTemplate gMenuOptionSpriteTemplate;
extern const union AffineAnimCmd *const gAffineAnims_MenuOptionZoom[];
extern const u16 gUnknown_083E42F8[];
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
extern const struct SpritePalette gUnknown_083E449C[];
extern const struct SpriteTemplate gSubmenuLeftHeaderSpriteTemplate;
extern const struct SpriteTemplate gSpriteTemplate_83E4548;
extern const struct SpriteTemplate gLeftHeaderSpriteTemplate;
extern const struct SpriteTemplate gSpriteTemplate_83E44F8;
extern const struct SpriteSheet gUnknown_083E4568;
extern const struct SpriteTemplate gSpriteTemplate_83E4570;
extern const struct SpritePalette gUnknown_083E4588;
extern const struct SpriteSheet gListArrowSpriteSheets[3];
extern const struct SpritePalette gListArrowSpritePalette;
extern const u16 gUnknown_08E9F988[];
extern const struct SpriteTemplate gSpriteTemplate_RightArrow;
extern const struct SpriteTemplate gSpriteTemplate_UpDownArrow;
extern const struct SpriteSheet gUnknown_083E4628[4];
extern const struct SpritePalette gUnknown_083E4648[3];
extern const struct SpriteTemplate gSpriteTemplate_83E4660;
extern const u16 gMonMarkings_Pal[];
extern const u8 gRibbonIconsBig_Gfx[];
extern const struct SpriteTemplate gSpriteTemplate_RibbonIconBig;
extern const struct SpriteSheet gUnknown_083E4784;
extern const struct SpritePalette gUnknown_083E478C;
extern const struct SpriteTemplate gSpriteTemplate_ConditionSparkle;
extern const s16 gConditionSparkleCoords[][2];
extern const u8 gSpinningPokenav_Gfx[];
extern const struct SpritePalette gSpinningPokenavSpritePalette;
extern const struct SpriteTemplate gSpinningPokenavSpriteTemplate;
extern const struct SpritePalette gUnknown_083E4868;
extern const struct SpriteTemplate gSpriteTemplate_83E4878;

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
    gPokenavStructPtr->unkD160 = 0;
}

void sub_80EEE20(void)
{
    gPokenavStructPtr->unkD160 = 0;
    if (!gPokenavStructPtr->unk6DAC)
    {
        while (sub_80EEE54())
            ;
    }
}

bool8 sub_80EEE54(void)
{
    switch (gPokenavStructPtr->unkD160)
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
        gPokenavStructPtr->unk030C = 0;
        REG_BG1HOFS = 0;
        REG_BG1VOFS = 0;
        REG_BG1CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(27) | BGCNT_TXT256x256;
        gPokenavStructPtr->unkD160++;
    default:
        return FALSE;
    }
    gPokenavStructPtr->unkD160++;
    return TRUE;
}

bool8 sub_80EEF34(void)
{
    bool8 retVal = TRUE;

    if (gPokenavStructPtr->unk030C == 32)
        return FALSE;

    gPokenavStructPtr->unk030C += 2;
    if (gPokenavStructPtr->unk030C > 31)
    {
        gPokenavStructPtr->unk030C = 32;
        retVal = FALSE;
    }

    REG_BG1VOFS = gPokenavStructPtr->unk030C;
    return retVal;
}

bool8 sub_80EEF78(void)
{
    bool8 retVal = TRUE;

    if (gPokenavStructPtr->unk030C == 0)
        return FALSE;

    gPokenavStructPtr->unk030C -= 2;
    if (gPokenavStructPtr->unk030C <= 0)
    {
        gPokenavStructPtr->unk030C = 0;
        retVal = FALSE;
    }

    REG_BG1VOFS = gPokenavStructPtr->unk030C;
    return retVal;
}

void PrintHelpBarText(u8 textId)
{
    u8 var1;

    CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 0, 0, 17, 2);

    switch (textId)
    {
    case 0:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 17, 0, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 11:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 2:
        var1 = gPokenavStructPtr->unk6DAC;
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
    case 3:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 0, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 4:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 20, 2, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 10, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 7:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 10, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 7, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 8:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 20, 4, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 7, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 5:
    case 9:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 0, 22, gUnknown_08E9A100, 0, 2, 10, 2);
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    case 10:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(27), 8, 22, gUnknown_08E9A100, 0, 6, 7, 2);
        break;
    }
}

void sub_80EF248(u8 menuType)
{
    gPokenavStructPtr->unkD160 = 0;

    if (!gPokenavStructPtr->unk6DAC)
    {
        while (sub_80EF284(menuType))
            ;
    }
}

bool8 sub_80EF284(u8 menuType)
{
    switch (gPokenavStructPtr->unkD160)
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

        gPokenavStructPtr->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void PrintCurrentOptionDescription(u8 menuType, u8 cursorPos)
{
    u8 *tileBuffer;
    const u8 *pcText = NULL;

    switch (menuType)
    {
    case 0:
        pcText = gUnknown_083E31B0[cursorPos];
        break;
    case 1:
        pcText = gUnknown_083E31CC[cursorPos];
        break;
    case 2:
        pcText = gUnknown_083E31D8[cursorPos];
        break;
    }

    tileBuffer = gUnknown_083DFEC8;
    AlignStringInMenuWindow(&tileBuffer[0x800], pcText, 0xC0, 2);
    Menu_PrintText(&tileBuffer[0x800], 3, 17);
}

void sub_80EF490(u8 menuType)
{
    u16 var1, var2;

    if (menuType == 2)
        menuType = 1;

    gPokenavStructPtr->unkCE4E = menuType * 30;
    var1 = gPokenavStructPtr->unkCE4C;
    var2 = menuType * 30;
    if (var1 < var2)
        gPokenavStructPtr->unkCE50 = 2;
    else if (var1 > var2)
        gPokenavStructPtr->unkCE50 = -2;
    else
        gPokenavStructPtr->unkCE50 = 0;
}

bool8 sub_80EF4F8(void)
{
    u16 *palettes;

    if (gPokenavStructPtr->unkCE4C == gPokenavStructPtr->unkCE4E)
    {
        return FALSE;
    }
    else
    {
        gPokenavStructPtr->unkCE4C = gPokenavStructPtr->unkCE50 + gPokenavStructPtr->unkCE4C;

        palettes = gPokenavStructPtr->palettesCE52;
        LoadPalette(&palettes[gPokenavStructPtr->unkCE4C], BG_PLTT_ID(3) + 1, PLTT_SIZEOF(2));
        return TRUE;
    }

}

void sub_80EF54C(u8 menuType)
{
    if (menuType == 2)
        menuType = 1;

    gPokenavStructPtr->unkCE4C = menuType * 30;
    LoadPalette(&gPokenavStructPtr->palettesCE52[gPokenavStructPtr->unkCE4C], BG_PLTT_ID(3) + 1, PLTT_SIZEOF(2));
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
            gPokenavStructPtr->palettesCE52[i] = 0;
        break;
    case 1:
        palettes = gPokenavStructPtr->palettesCE52;
        var1 = gPokenavBgDotsPal;
        sub_80EF624(&var1[1], &var1[3], 16, 2, palettes);
        break;
    case 2:
        palettes = gPokenavStructPtr->palettesCE8E;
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
    gPokenavStructPtr->unk6DA0 = (gPokenavStructPtr->unk6DA0 + 1) & 1;
    if (gPokenavStructPtr->unk6DA0)
        gPokenavStructPtr->unk6DA2++;

    REG_BG3HOFS = gPokenavStructPtr->unk6DA2;
}

void Task_MoveBgDots(u8 taskId)
{
    if (gTasks[taskId].data[0] == 0 || (gPokenavStructPtr->unk6DA2 & 0x7) != 0)
    {
        sub_80EF740();
    }
    else
    {
        u16 value = gPokenavStructPtr->unk6DA2 & 0x7;
        gPokenavStructPtr->unk6DA2 = value;
        gPokenavStructPtr->unk6DA0 = value;
        REG_BG3HOFS = value;
    }
}

void CreateMovingBgDotsTask(void)
{
    gPokenavStructPtr->unk6DA2 = 0;
    gPokenavStructPtr->unk6DA0 = 0;
    gPokenavStructPtr->bg3ScrollTaskId = CreateTask(Task_MoveBgDots, 80);
}

void DestroyMovingDotsBgTask(void)
{
    if (FuncIsActiveTask(Task_MoveBgDots))
        DestroyTask(gPokenavStructPtr->bg3ScrollTaskId);
}

void sub_80EF840(void)
{
    gPokenavStructPtr->unkD160 = 0;

    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (sub_80EF874() != 0)
            ;
    }
}

bool8 sub_80EF874(void)
{
    switch (gPokenavStructPtr->unkD160)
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
        InitRegionMapData(&gPokenavStructPtr->regionMap, gSaveBlock2.regionMapZoom ? TRUE : FALSE);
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
        sub_80EFC3C();
        break;
    case 9:
        if (sub_80EFC64())
            return TRUE;
        break;
    case 10:
        Menu_DrawStdWindowFrame(13, 3, 29, 17);
        UpdateMapSecInfoWindow();
        break;
    case 11:
        if (!gPokenavStructPtr->regionMap.zoomed)
        {
            gPokenavStructPtr->unk7698 = 160;
            REG_BG0VOFS = 160;
        }
        else
        {
            gPokenavStructPtr->unk7698 = 256;
            REG_BG0VOFS = 0;
        }

        REG_BG0CNT = REG_BG0CNT;
        REG_BG0CNT |= BGCNT_PRIORITY(1);
        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

asm(".include \"constants/gba_constants.inc\"\n");

void UpdateMapSecInfoWindow(void)
{
    bool8 someBool = FALSE;
    u16 top = 4;
    u16 mapSectionId;
    u8 pos;

    switch (gPokenavStructPtr->regionMap.mapSecType)
    {
    case MAPSECTYPE_NONE:
        break;
    case MAPSECTYPE_ROUTE:
    case 4:
        Menu_PrintTextWithLineClearing(gPokenavStructPtr->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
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
                    gPokenavStructPtr->regionMap.mapSecId,
                    gPokenavStructPtr->regionMap.posWithinMapSec,
                    i);

                if (landmarkName == NULL)
                    break;
                Menu_PrintTextWithLineClearing(landmarkName, 0x70, top * 8, 0x78, 1);
                top += 2;
            }
        }
        break;
    case MAPSECTYPE_CITY_CANFLY:
        Menu_PrintTextWithLineClearing(gPokenavStructPtr->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
        top += 2;
        mapSectionId = gPokenavStructPtr->regionMap.mapSecId;
        pos = gPokenavStructPtr->regionMap.posWithinMapSec;
        if (gPokenavStructPtr->unkCDCC[mapSectionId][pos] != NULL)
        {
            Menu_BlankWindowRect(14, top, 15, 15);
            Menu_BlankWindowRect(26, top, 28, 15);
            WriteRectCpu(BG_SCREEN_ADDR(31), 16, 6, gPokenavStructPtr->unkCDCC[mapSectionId][pos], 0, 0, 10, 10, 10);
            top += 11;
        }
        break;
    case MAPSECTYPE_CITY_CANTFLY:
        Menu_PrintTextWithLineClearing(gPokenavStructPtr->regionMap.mapSecName, 0x70, top * 8, 0x78, 1);
        top += 2;
        break;
    }

    // Epic fail by the compiler at optimizing this.
    if (!someBool && top < 16)
        Menu_BlankWindowRect(14, top, 28, 15);

    if (gPokenavStructPtr->regionMap.mapSecType == MAPSECTYPE_CITY_CANFLY)
        sub_80EFD74();
    else
        sub_80EFDA0();
}

void sub_80EFBB0(void)
{
    if (!gPokenavStructPtr->regionMap.zoomed)
        PrintHelpBarText(8);
    else
        PrintHelpBarText(7);
}

bool8 sub_80EFBDC(bool8 a)
{
    bool8 retVal = TRUE;
    u16 var1 = gPokenavStructPtr->unk7698;

    if (a)
    {
        if (var1 > 168)
        {
            var1 = var1 - 8;
        }
        else
        {
            var1 = 160;
            retVal = FALSE;
        }
    }
    else
    {
        if (var1 < 248)
        {
            var1 = var1 + 8;
        }
        else
        {
            var1 = 256;
            retVal = FALSE;
        }
    }

    gPokenavStructPtr->unk7698 = var1;
    REG_BG0VOFS = var1 & 0xFF;

    return retVal;
}

void sub_80EFC3C(void)
{
    gPokenavStructPtr->unkBC9A = 0;
    gPokenavStructPtr->unkBC9B = 0;
    sub_80EFD3C();
}

bool8 sub_80EFC64(void)
{
    u16 i;
    u8 var1;
    u16 var2;

    if (gPokenavStructPtr->unkBC9A >= ARRAY_COUNT(gPokenavStructPtr->unkCDCC))
        return FALSE;

    var1 = gPokenavStructPtr->unkBC9A;
    var2 = gPokenavStructPtr->unkBC9B;
    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unkCDCC[0]); i++)
    {
        if (gPokenavCityMaps[var1][i] != 0)
        {
            LZ77UnCompVram(gPokenavCityMaps[var1][i], gPokenavStructPtr->cityZoomPics[var2]);
            gPokenavStructPtr->unkCDCC[var1][i] = gPokenavStructPtr->cityZoomPics[var2];
            var2++;
        }
        else
        {
            gPokenavStructPtr->unkCDCC[var1][i] = NULL;
        }
    }

    if (++gPokenavStructPtr->unkBC9A >= ARRAY_COUNT(gPokenavStructPtr->unkCDCC))
        return FALSE;

    gPokenavStructPtr->unkBC9B = var2;
    return TRUE;
}

void sub_80EFD3C(void)
{
    gPokenavStructPtr->unk769E = 0;
    gPokenavStructPtr->unk769C = 47;
    gPokenavStructPtr->unk769D = 0;
    gPokenavStructPtr->unk769A = 0;
}

void sub_80EFD74(void)
{
    gPokenavStructPtr->unk769E = 1;
    if (gPokenavStructPtr->unk769D == 1)
        gPokenavStructPtr->unk769D = 2;
}

void sub_80EFDA0(void)
{
    WriteRectCpu(BG_SCREEN_ADDR(31), 14, 16, gUnknown_08E9AC2C, 0, 0, 15, 1, 15);
    gPokenavStructPtr->unk769E = 0;
}

void sub_80EFDE4(u8 param0)
{
    u16 var1 = 60 - gPokenavStructPtr->unk769C;

    if (var1 > 15)
        var1 = 15;

    if (gPokenavStructPtr->unk769E != 0)
    {
        WriteRectCpu(BG_SCREEN_ADDR(31), 14, 16, gUnknown_08E9ABB4, gPokenavStructPtr->unk769C, 0, var1, 1, 60);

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
    u8 var2 = gPokenavStructPtr->unk769D;

    switch (var2)
    {
    case 0:
        var1 = ++gPokenavStructPtr->unk769C;

        if (var1 > 59)
            gPokenavStructPtr->unk769C = var2;

        sub_80EFDE4(gPokenavStructPtr->unk769E);

        switch (gPokenavStructPtr->unk769C)
        {
        case 0:
        case 15:
        case 30:
        case 45:
            gPokenavStructPtr->unk769D = 1;
            gPokenavStructPtr->unk769A = 0;
            break;
        }
        break;
    case 1:
        var1 = ++gPokenavStructPtr->unk769A;
        if (var1 > 120)
        {
            gPokenavStructPtr->unk769A = 0;
            gPokenavStructPtr->unk769D = 0;
        }
        break;
    case 2:
        sub_80EFDE4(1);
        gPokenavStructPtr->unk769D = 1;
        break;
    }
}

void sub_80EFF34(void)
{
    gPokenavStructPtr->unkD160 = 0;

    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (sub_80EFF68())
            ;
    }
}

bool8 sub_80EFF68(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        sub_80EEDE8();
        gPokenavStructPtr->unkD162 = 11;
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
        if (gPokenavStructPtr->inSearchMode == 1)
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
        UpdateConditionGraphMenuWindows(gPokenavStructPtr->loadId);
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

    gPokenavStructPtr->unkD160++;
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
    Menu_PrintText(gPokenavStructPtr->nameText[bufferIndex], 13, 1);

    if (gPokenavStructPtr->inSearchMode == 1)
    {
        Menu_PrintText(gPokenavStructPtr->locationText[bufferIndex], 13, 3);
        sub_80F443C(gPokenavStructPtr->unk8788, gPokenavStructPtr->monData[gPokenavStructPtr->currIndex].unk2_5);
        Menu_PrintText(gPokenavStructPtr->unk8788, 1, 6);
    }
}

void sub_80F0264(u8 a)
{
    gPokenavStructPtr->unk306 = 0;
    gPokenavStructPtr->unk87CA = a;

    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (sub_80F02A0())
            ;
    }
}

bool8 sub_80F02A0(void)
{
    const u16 *pointer;

    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        sub_80EEDE8();

        gPokenavStructPtr->unk87C8 = gPokenavStructPtr->unk87CA == 1;
        gPokenavStructPtr->unkD162 = 11;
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
        LoadPalette(gUnknown_083E02B4, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(gUnknown_083E02B4, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gUnknown_083E0334, BG_PLTT_ID(4), PLTT_SIZE_4BPP);

        if (gPokenavStructPtr->unk87CA == 0)
        {
            LoadPalette(gConditionSearchResultFramePal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = gConditionSearchResultFramePal[5];
            LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
            LoadPalette(&gUnknown_083E02B4[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gUnknown_083E02B4[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(&gConditionSearchResultFramePal[5], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        }
        else if (gPokenavStructPtr->unk87CA == 1)
        {
            LoadPalette(gMonRibbonListFramePal, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = gMonRibbonListFramePal[5];
            LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
            LoadPalette(&gUnknown_083E02B4[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gUnknown_083E02B4[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(&gMonRibbonListFramePal[5], BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        }
        else
        {
            LoadPalette(gUnknown_08E9F9E8, BG_PLTT_ID(3), PLTT_SIZE_4BPP);
            gPlttBufferUnfaded[0] = *(pointer = &gUnknown_08E9F9E8[5]);
            LoadPalette(gUnknown_083E0314, BG_PLTT_ID(5), PLTT_SIZE_4BPP);
            LoadPalette(&gUnknown_083E02B4[1], BG_PLTT_ID(11) + 1, PLTT_SIZEOF(1));
            LoadPalette(&gUnknown_083E02B4[8], BG_PLTT_ID(11) + 5, PLTT_SIZEOF(1));
            LoadPalette(pointer, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
            LoadPalette(pointer, BG_PLTT_ID(5) + 15, PLTT_SIZEOF(1));
        }
        break;
    case 8:
        if (gPokenavStructPtr->unk87CA != 2)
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
        LZ77UnCompVram(gUnknown_083E0354, BG_CHAR_ADDR(1) + TILE_OFFSET_4BPP(128));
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
        if (gPokenavStructPtr->unk87CA != 2)
        {
            ShowMapNamePopUpWindow();
        }
        else
        {
            sub_80F081C(0);
            sub_80F0FFC((u8)gPokenavStructPtr->unk876E);
        }
        break;
    case 14:
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(31) | BGCNT_TXT256x256;
        REG_BG3VOFS = 0xF8;

        gPokenavStructPtr->unk8776 = 0xF8;
        gPokenavStructPtr->unk8778 = 0;

        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        gPokenavStructPtr->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void MoveListWindow(s16 delta)
{
    s16 var0;
    s16 var1;
    s16 var2;

    gPokenavStructPtr->unk877C = delta * 16;
    gPokenavStructPtr->unk877A = (delta == 1 || delta == -1) ? 4 : 8;
    if (delta < 0)
    {
        gPokenavStructPtr->unk877A *= -1;
        var0 = delta * 2 + gPokenavStructPtr->unk8778;
        var1 = delta + gPokenavStructPtr->windowTopIndex;
        if (var1 < 0)
            var1 += gPokenavStructPtr->unk8774 + 1;

        delta *= -1;
    }
    else
    {
        var0 = gPokenavStructPtr->unk8778 + 16;
        var1 = gPokenavStructPtr->unk8772 + 1;
    }

    if (var1 > gPokenavStructPtr->unk8774)
        var1 = 0;

    var2 = var0 & 0x1F;
    PrintListItems(var1, var2, delta);
}

bool8 sub_80F0718(void)
{
    if (!sub_80F098C())
    {
        if (gPokenavStructPtr->unk877C == 0)
            return FALSE;

        gPokenavStructPtr->unk877C -= gPokenavStructPtr->unk877A;
        gPokenavStructPtr->unk8776 += gPokenavStructPtr->unk877A;
        gPokenavStructPtr->unk8776 &= 0xFF;
        REG_BG3VOFS = gPokenavStructPtr->unk8776;
        if (gPokenavStructPtr->unk877C == 0)
        {
            gPokenavStructPtr->unk8778 = ((8 + gPokenavStructPtr->unk8776) & 0xFF) / 8;
            return FALSE;
        }
    }

    return TRUE;
}

void ShowMapNamePopUpWindow(void)
{
    switch (gPokenavStructPtr->unk87CA)
    {
    case 0:
        sub_80F443C(gPokenavStructPtr->unk8788, gPokenavStructPtr->monData[gPokenavStructPtr->unk876E].unk2_5);
        break;
    case 1:
        sub_80F445C(gPokenavStructPtr->unk8788, gPokenavStructPtr->unk876E + 1);
        break;
    default:
        return;
    }

    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    Menu_PrintText(gPokenavStructPtr->unk8788, 1, 6);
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
            gPokenavStructPtr->unk8788,
            gPokenavStructPtr->unk8774 + 1,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        MenuPrint_RightAligned(gPokenavStructPtr->unk8788, 10, 11);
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
            gPokenavStructPtr->unk8788,
            numTrainerBattles,
            STR_CONV_MODE_RIGHT_ALIGN,
            5);
        MenuPrint_RightAligned(gPokenavStructPtr->unk8788, 10, 15);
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
    s16 var0 = (gPokenavStructPtr->unk8772 - gPokenavStructPtr->windowTopIndex) + 1;
    if (var0 < 8)
        Menu_EraseWindowRect(12, 1, 31, 15);

    PrintListItems(gPokenavStructPtr->windowTopIndex, 0, var0);
}

bool8 sub_80F0944(void)
{
    return sub_80F098C();
}

void PrintListItems(u16 topIndex, u16 printStart, u16 numItems)
{
    gPokenavStructPtr->printIndex = topIndex;
    gPokenavStructPtr->unk8780 = printStart;
    gPokenavStructPtr->unk8784 = numItems;
    gPokenavStructPtr->unk8786 = 0;
}

bool8 sub_80F098C(void)
{
    s32 r8;
    if (gPokenavStructPtr->unk8784 == 0)
        return FALSE;
    r8 = 0;
    while (1)
    {
        gUnknown_083E3270[gPokenavStructPtr->unk87CA](gPokenavStructPtr->printIndex, gPokenavStructPtr->unk8780);
        if (--gPokenavStructPtr->unk8784 == 0)
            return FALSE;
        if (++gPokenavStructPtr->printIndex > gPokenavStructPtr->unk8774)
            gPokenavStructPtr->printIndex = r8;
        gPokenavStructPtr->unk8780 += 2;
        gPokenavStructPtr->unk8780 &= 0x1F;
        break;
    }
    return TRUE;
}

void sub_80F0A24(u16 listId, u16 row)
{
    u8 var0 = gPokenavStructPtr->unk87C8 == 0 ? 2 : 1;
    sub_80F4428(gPokenavStructPtr->unk8788, listId, var0);
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    Menu_PrintText(gPokenavStructPtr->unk8788, 13, row);
}

void sub_80F0A74(u16 arg0, u16 arg1)
{
    sub_80F700C(gPokenavStructPtr->unk8788, arg0);
    arg1 &= 0x1F;
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    Menu_PrintTextPixelCoords(gPokenavStructPtr->unk8788, 97, arg1 * 8, 0);
    if (arg0 < gPokenavStructPtr->numRegistered && gPokenavStructPtr->trainersEye[arg0].rematchNo != 0)
        WriteRectCpu(BG_SCREEN_ADDR(30), 29, arg1, gUnknown_083E039C, 0, 0, 1, 2, 1);
    else
        WriteRectCpu(BG_SCREEN_ADDR(30), 29, arg1, gUnknown_083E03A0, 0, 0, 1, 2, 1);
}

void sub_80F0B24(void)
{
    gPokenavStructPtr->unkD15C = 0;
    gPokenavStructPtr->unk306 = 0;
}

bool8 sub_80F0B44(void)
{
    int top;
    if (gPokenavStructPtr->unkD15C > 8)
    {
        return FALSE;
    }

    if (++gPokenavStructPtr->unk306 > 1)
    {
        gPokenavStructPtr->unk306 = 0;
        if (gPokenavStructPtr->unkD15C < 8)
        {
            top = (gPokenavStructPtr->unk8778 + (gPokenavStructPtr->unkD15C * 2)) & 0x1F;
            if (gPokenavStructPtr->unkD15C != gPokenavStructPtr->selectedIndexOffset)
            {
                BasicInitMenuWindow(&gPokenavListWindowTemplate);
                Menu_EraseWindowRect(12, top, 31, top + 1);
            }

            if (!gPokenavStructPtr->unkD15C)
                sub_80F08E4();

            gPokenavStructPtr->unkD15C++;
            return TRUE;
        }
        else
        {
            u16 i;
            BasicInitMenuWindow(&gPokenavListWindowTemplate);
            top = (gPokenavStructPtr->unk8778 + 16) & 0x1F;
            for (i = 0; i < 8; i++)
            {
                Menu_EraseWindowRect(12, top, 31, top + 1);
                top = (top + 2) & 0x1F;
            }

            gPokenavStructPtr->unkD15C++;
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
    gPokenavStructPtr->unkD15C = 0;
    gPokenavStructPtr->unk306 = 0;
}

bool8 sub_80F0C48(void)
{
    if (gPokenavStructPtr->unkD15C > 7)
        return FALSE;

    if (++gPokenavStructPtr->unk306 > 1)
    {
        gPokenavStructPtr->unk306 = 0;
        BasicInitMenuWindow(&gPokenavListWindowTemplate);
        sub_80F0A74(gPokenavStructPtr->windowTopIndex + gPokenavStructPtr->unkD15C,
                    gPokenavStructPtr->unk8778 + gPokenavStructPtr->unkD15C * 2);

        if ((++gPokenavStructPtr->unkD15C) > 7)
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

    gPokenavStructPtr->unk306 = 0;
    gPokenavStructPtr->unkD15C = 0;
    trainerEyesId = gPokenavStructPtr->trainersEye[gPokenavStructPtr->unk876E].rematchTableIdx;
    gPokenavStructPtr->trainerEyeDescriptionLines[0] = gTrainerEyeDescriptions[trainerEyesId];

    // Find the start of the 3 other lines in the Trainer's Eyes description.
    curChar = gPokenavStructPtr->trainerEyeDescriptionLines[0];
    for (i = 0; i < 3; i++)
    {
        while (*curChar != EOS)
            curChar++;
        gPokenavStructPtr->trainerEyeDescriptionLines[i + 1] = ++curChar;
    }
}

bool8 sub_80F0D5C(void)
{
    u32 r5;

    if (gPokenavStructPtr->unkD15C == 7)
        return FALSE;
    if (++gPokenavStructPtr->unk306 < 2)
        return TRUE;
    gPokenavStructPtr->unk306 = 0;
    BasicInitMenuWindow(&gPokenavListWindowTemplate);
    r5 = (gPokenavStructPtr->unk8778 + 2 + gPokenavStructPtr->unkD15C * 2) & 0x1F;
#ifndef NONMATCHING
    asm("":::"r2"); // fakematch
#endif //NONMATCHING
    switch (gPokenavStructPtr->unkD15C)
    {
    default:
        return FALSE;
    case 0:
        Menu_PrintTextPixelCoords(gOtherText_Strategy, 0x61, r5 * 8, 0);
        break;
    case 1:
        AlignStringInMenuWindow(gPokenavStructPtr->unk8788, gPokenavStructPtr->trainerEyeDescriptionLines[0], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavStructPtr->unk8788, 0x61, r5 * 8, 0);
        break;
    case 2:
        Menu_PrintTextPixelCoords(gOtherText_TrainersPokemon, 0x61, r5 * 8, 0);
        break;
    case 3:
        AlignStringInMenuWindow(gPokenavStructPtr->unk8788, gPokenavStructPtr->trainerEyeDescriptionLines[1], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavStructPtr->unk8788, 0x61, r5 * 8, 0);
        break;
    case 4:
        Menu_PrintTextPixelCoords(gOtherText_SelfIntroduction, 0x61, r5 * 8, 0);
        break;
    case 5:
        AlignStringInMenuWindow(gPokenavStructPtr->unk8788, gPokenavStructPtr->trainerEyeDescriptionLines[2], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavStructPtr->unk8788, 0x61, r5 * 8, 0);
        break;
    case 6:
        AlignStringInMenuWindow(gPokenavStructPtr->unk8788, gPokenavStructPtr->trainerEyeDescriptionLines[3], 0x88, 0);
        Menu_PrintTextPixelCoords(gPokenavStructPtr->unk8788, 0x61, r5 * 8, 0);
        return FALSE;
    }
    gPokenavStructPtr->unkD15C++;
    return TRUE;
}

void sub_80F0EC0(void)
{
    gPokenavStructPtr->unk306 = 0;
    gPokenavStructPtr->unkD15C = 0;
    StringFill(gPokenavStructPtr->unk8788, CHAR_SPACE, 16);
}

bool8 sub_80F0EF4(void)
{
    int top;
    if (gPokenavStructPtr->unkD15C > 6)
        return FALSE;

    if (++gPokenavStructPtr->unk306 > 1)
    {
        gPokenavStructPtr->unk306 = 0;
        top = (gPokenavStructPtr->unk8778 + 2 + gPokenavStructPtr->unkD15C * 2) & 0x1F;
        BasicInitMenuWindow(&gPokenavListWindowTemplate);
        Menu_EraseWindowRect(12, top, 31, top + 1);
        gPokenavStructPtr->unkD15C++;
    }

    return TRUE;
}

void sub_80F0F64(void)
{
    s16 var0 = gPokenavStructPtr->selectedIndexOffset;
    gPokenavStructPtr->unk877C = var0 * 16;
    gPokenavStructPtr->unk877A = var0 == 1 ? 4 : 8;
}

void sub_80F0FA0(void)
{
    s16 var0 = gPokenavStructPtr->selectedIndexOffset * -1;
    gPokenavStructPtr->unk877C = var0 * 16;
    gPokenavStructPtr->unk877A = var0 == -1 ? -4 : -8;
}

bool8 sub_80F0FEC(void)
{
    return sub_80F0718();
}

void sub_80F0FFC(u8 arg0)
{
    GetMapName(gPokenavStructPtr->unk8788, gPokenavStructPtr->trainersEye[arg0].regionMapSectionId, 0);
    BasicInitMenuWindow(&gPokenavInfoWindowTemplate);
    sub_80F19DC(gPokenavStructPtr->unk8788);
    AlignStringInMenuWindow(gPokenavStructPtr->unkD138, gPokenavStructPtr->unk8788, 88, 2);
    Menu_PrintText(gPokenavStructPtr->unkD138, 0, 5);
}

void sub_80F105C(void)
{
    sub_80F0A74(gPokenavStructPtr->unk876E, gPokenavStructPtr->unk8778);
}

bool8 sub_80F1080(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        sub_80EEDE8();
        gPokenavStructPtr->unkD162 = 11;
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
        LZ77UnCompWram(gPokenavRibbonsSummaryBg_Tilemap, gPokenavStructPtr->unk934C);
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
        LoadPalette(gUnknown_083E03A8, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        LoadPalette(gRibbonIconPalettes[0], BG_PLTT_ID(3), 5 * PLTT_SIZE_4BPP);
        LoadPalette(gUnknownPalette_81E6692, BG_PLTT_ID(11), PLTT_SIZE_4BPP);
        LoadPalette(gUnknown_083E03A8 + 0xF, BG_PLTT_ID(11) + 15, PLTT_SIZEOF(1));
        break;
    case 13:
        sub_80F1438();
        break;
    case 14:
        REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(23) | BGCNT_TXT256x256;
        REG_BLDCNT = BLDCNT_EFFECT_NONE;
        gPokenavStructPtr->unkD160++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void DrawMonRibbonIcons(void)
{
    u16 i;
    u16 offset;
    u8 ribbonId, palNum, tileNum;
    u8 numNormalRibbons;

    offset = 0x8B;
    numNormalRibbons = gPokenavStructPtr->unkBC8E - gPokenavStructPtr->numGiftRibbons;

    for (i = 0; i < 8; i++)
    CpuFill16(0x2000, &gPokenavStructPtr->unk934C[offset + i * 32], 0x24);

    for (i = 0; i < numNormalRibbons; i++)
    {
        ribbonId = gPokenavStructPtr->unkBC4C[i];
        palNum = gRibbonGfxData[ribbonId][1] + 3;
        tileNum = gRibbonGfxData[ribbonId][0] * 2 + 0x10;
        gPokenavStructPtr->unk934C[offset] = (palNum << 12) | tileNum;
        gPokenavStructPtr->unk934C[offset + 1] = ((palNum << 12) | 0x400) | tileNum;
        gPokenavStructPtr->unk934C[offset + 0x20] = (palNum << 12) | (tileNum + 1);
        gPokenavStructPtr->unk934C[offset + 0x21] = (palNum << 12) | 0x400 | (tileNum + 1);

        if ((i + 1) % RIBBONS_PER_ROW == 0)
            offset += 0x30;
        else
            offset += 2;
    }

    offset = 0x14B;
    for (i = 0; i < gPokenavStructPtr->numGiftRibbons; i++)
    {
        ribbonId = gPokenavStructPtr->unkBC4C[numNormalRibbons + i];
        palNum = gRibbonGfxData[ribbonId][1] + 3;
        tileNum = gRibbonGfxData[ribbonId][0] * 2 + 0x10;
        gPokenavStructPtr->unk934C[offset] = (palNum << 12) | tileNum;
        gPokenavStructPtr->unk934C[offset + 1] = ((palNum << 12) | 0x400) | tileNum;
        gPokenavStructPtr->unk934C[offset + 0x20] = (palNum << 12) | (tileNum + 1);
        gPokenavStructPtr->unk934C[offset + 0x21] = (palNum << 12) | 0x400 | (tileNum + 1);

        offset += 2;
    }
}

void sub_80F13FC(void)
{
    u16 *src = gPokenavStructPtr->unk934C;
    u16 *dest = (u16 *)BG_SCREEN_ADDR(23);
    DmaCopy32(3, src, dest, 0x500);
    gPlttBufferUnfaded[0] = *(gPokenavRibbonsSummaryBg_Pal + 14);
}

void sub_80F1438(void)
{
    Menu_PrintText(gPokenavStructPtr->nameText[0], 13, 1);
    sub_80F445C(gPokenavStructPtr->unk8788, gPokenavStructPtr->unk876E + 1);
    Menu_PrintText(gPokenavStructPtr->unk8788, 1, 5);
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
    u8 *tileBuffer1 = &gUnknown_083DFEC8[0x800];
    u8 *tileBuffer2 = &gUnknown_083DFEC8[0xA98];

    if (gPokenavStructPtr->unkBC91 < 3)
    {
        gUnknown_020388B4 = gPokenavStructPtr->unkBC91 * 9 + gPokenavStructPtr->unkBC90;
        gUnknown_020388B4 = gPokenavStructPtr->unkBC4C[gUnknown_020388B4];
        AlignStringInMenuWindow(tileBuffer1, gRibbonDescriptionPointers[gUnknown_020388B4][0], 128, 0);
        AlignStringInMenuWindow(tileBuffer2, gRibbonDescriptionPointers[gUnknown_020388B4][1], 128, 0);
    }
    else
    {
        gUnknown_020388B4 = gPokenavStructPtr->unkBC8E - gPokenavStructPtr->numGiftRibbons;
        gUnknown_020388B4 = gPokenavStructPtr->unkBC4C[gUnknown_020388B4 + gPokenavStructPtr->unkBC90];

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
    buffer = StringCopy(gPokenavStructPtr->unk8788, gText_Ribbons);
    buffer[0] = CHAR_SPACE;
    buffer++;
    buffer = ConvertIntToDecimalStringN(
        buffer,
        gPokenavStructPtr->monData[gPokenavStructPtr->currIndex].unk0,
        STR_CONV_MODE_LEFT_ALIGN,
        2);
    buffer[0] = EOS;
    Menu_PrintText(gPokenavStructPtr->unk8788, 12, 13);
}

void sub_80F1614(void)
{
    gPokenavStructPtr->unk8764 = 0;
}

bool8 sub_80F162C(u8 arg0)
{
    switch (gPokenavStructPtr->unk8764)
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
            LoadPalette(gUnknown_083E0144, BG_PLTT_ID(13), PLTT_SIZE_4BPP);

        gPokenavStructPtr->monTransitionX = -80;
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(29) | BGCNT_TXT256x256;
        gPokenavStructPtr->unk8764++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk8764++;
    return TRUE;
}

bool8 MoveConditionMonOnscreen(void)
{
    gPokenavStructPtr->monTransitionX += 0x10;
    if (gPokenavStructPtr->monTransitionX > 0)
        gPokenavStructPtr->monTransitionX = 0;

    return gPokenavStructPtr->monTransitionX != 0;
}

bool8 MoveConditionMonOffscreen(void)
{
    gPokenavStructPtr->monTransitionX -= 0x10;
    if (gPokenavStructPtr->monTransitionX < -0x50)
        gPokenavStructPtr->monTransitionX = -0x50;

    return gPokenavStructPtr->monTransitionX != -0x50;
}

bool8 LoadUsePokeblockMenuGfx(void)
{
    switch (gPokenavStructPtr->unkD160)
    {
    case 0:
        sub_80EEDE8();
        gPokenavStructPtr->unkD162 = 2;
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
        UpdateConditionGraphMenuWindows(gPokenavStructPtr->loadId);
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

    gPokenavStructPtr->unkD160++;
    return TRUE;
}

void sub_80F1934(void)
{
    u8 *buffer = gPokenavStructPtr->unk8788;
    if (gPokenavStructPtr->monData[gPokenavStructPtr->currIndex].unk3_14)
    {
        u8 nature = GetNature(&gPlayerParty[GetPartyIdFromSelectionId_(gPokenavStructPtr->currIndex)]);
        buffer = StringCopy(buffer, gText_NatureSlash);
        AlignStringInMenuWindow(buffer, gNatureNamePointers[nature], 87, 0);
    }
    else
    {
        AlignStringInMenuWindow(buffer, gText_EmptyString, 87, 0);
    }

    Menu_PrintTextPixelCoords(gPokenavStructPtr->unk8788, 1, 112, 1);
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
            gPokenavStructPtr->regionMap.mapSecId,
            gPokenavStructPtr->regionMap.posWithinMapSec,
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
    gPokenavStructPtr->unk306 = 0;
    if (gPokenavStructPtr->unk6DAC == 0)
        while (sub_80F1AC4());
}

bool8 sub_80F1AC4(void)
{
    u16 i, j;

    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->iconSprites); i++)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[i]); j++)
                gPokenavStructPtr->iconSprites[i][j] = NULL;
        }

        gPokenavStructPtr->unk311 = 0;
        break;
    case 1:
        LZ77UnCompWram(gPokenavMenuOptions_Gfx, gPokenavStructPtr->unk388);
        break;
    case 2:
        LZ77UnCompWram(gPokenavConditionMenu_Gfx, gPokenavStructPtr->unk1788);
        break;
    case 3:
        LZ77UnCompWram(gPokenavConditionSearch_Gfx, gPokenavStructPtr->unk2388);
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void sub_80F1B8C(u8 menuType)
{
    gPokenavStructPtr->unk306 = 0;
    if (gPokenavStructPtr->unk6DAC == 0)
        while (CreateMenuOptionSprites(menuType));
}

bool8 CreateMenuOptionSprites(u8 menuType)
{
    u16 animNum;
    u16 topOffset;
    u16 deltaY;
    u16 middle;
    u8 spriteId;

    switch (gPokenavStructPtr->unk306)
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
            gPokenavStructPtr->unk30E = 5;
            break;
        case 1:
            topOffset = 56;
            deltaY = 20;
            gPokenavStructPtr->unk30E = 3;
            break;
        case 2:
            topOffset = 40;
            deltaY = 16;
            gPokenavStructPtr->unk30E = 6;
            break;
        default:
            return FALSE;
        }

        animNum = 0;
        for (i = 0; i < gPokenavStructPtr->unk30E; i++)
        {
            middle = (deltaY * i) + topOffset - 8;
            gPokenavStructPtr->unk314[i] = WIN_RANGE(middle, middle + 0x11);
            if (!menuType)
            {
                if (gPokenavStructPtr->unk6DB2[i] == 0)
                {
                    for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
                        gPokenavStructPtr->iconSprites[i][j] = NULL;
                    continue;
                }
                else
                {
                    animNum = (gPokenavStructPtr->unk6DB2[i] - 1) * 4;
                }
            }

            for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
            {
                spriteId = CreateSprite(&gMenuOptionSpriteTemplate, j * 32 + 256, (deltaY * i) + topOffset, 0);
                if (spriteId == MAX_SPRITES)
                    return FALSE;
                gPokenavStructPtr->iconSprites[i][j] = &gSprites[spriteId];
                gPokenavStructPtr->iconSprites[i][j]->data[0] = i;
                gPokenavStructPtr->iconSprites[i][j]->data[1] = j;
                gPokenavStructPtr->iconSprites[i][j]->data[2] = j * 32 + 152;
                gPokenavStructPtr->iconSprites[i][j]->data[3] = j * 32 + 256;
                StartSpriteAnim(gPokenavStructPtr->iconSprites[i][j], animNum++);

                if ((menuType == 2 || menuType == 0) && i > 2)
                {
                    gPokenavStructPtr->iconSprites[i][j]->oam.paletteNum = IndexOfSpritePaletteTag(0x1);
                }
            }
        }
    }
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void StartOptionAnimations_Enter(void)
{
    u16 i, j;
    for (i = 0; i < gPokenavStructPtr->unk30E; i++)
    {
        for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
        {
            if (gPokenavStructPtr->iconSprites[i][j])
                gPokenavStructPtr->iconSprites[i][j]->callback = SpriteCB_OptionSlide;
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

    gPokenavStructPtr->unk30F = 0;
    sub_80F2148();
    for (i = 0; i < gPokenavStructPtr->unk30E; i++)
    {
        if (i != gPokenavStructPtr->cursorPos)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
            {
                if (gPokenavStructPtr->iconSprites[i][j])
                    gPokenavStructPtr->iconSprites[i][j]->callback = sub_80F2240;
            }
        }
    }
}

bool8 sub_80F1F10(void)
{
    u16 j;

    switch (gPokenavStructPtr->unk30F)
    {
    case 0:
        if (sub_80F2360())
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
            {
                struct Sprite *sprite = gPokenavStructPtr->iconSprites[gPokenavStructPtr->cursorPos][j];
                sprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                sprite->affineAnims = gAffineAnims_MenuOptionZoom;
                InitSpriteAffineAnim(sprite);
                sprite->data[4] = j * 4 - 6;
                sprite->data[4] /= 2;
                sprite->data[5] = sprite->data[4] * 8;
                sprite->callback = sub_80F2240;
            }

            sub_80F2170();
            gPokenavStructPtr->unk30F++;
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
    if (gPokenavStructPtr->unk311 == 1)
    {
        REG_WIN0V = gPokenavStructPtr->unk314[gPokenavStructPtr->cursorPos];
        REG_BLDY = gSineTable[gPokenavStructPtr->unk312] >> 5;
        gPokenavStructPtr->unk312 += 3;
        gPokenavStructPtr->unk312 &= 0x7F;
    }
    else if (gPokenavStructPtr->unk311 == 2)
    {
        REG_BLDALPHA = gUnknown_083E42F8[gPokenavStructPtr->unk312];
        if (gPokenavStructPtr->unk312 < 15)
            gPokenavStructPtr->unk312++;
    }
}

void sub_80F208C(void)
{
    sub_80F2148();
}

void sub_80F2098(void)
{
    REG_WIN0H = WIN_RANGE(119, DISPLAY_WIDTH);
    REG_WIN0V = gPokenavStructPtr->unk314[gPokenavStructPtr->cursorPos];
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
    if (!gPokenavStructPtr->unk311)
    {
        gPokenavStructPtr->unk311 = 1;
        gPokenavStructPtr->unk312 = 0;
        REG_BLDCNT = BLDCNT_TGT1_OBJ | BLDCNT_EFFECT_LIGHTEN;
        REG_BLDY = 0;
        sub_80F2098();
    }
}

void sub_80F2148(void)
{
    gPokenavStructPtr->unk311 = 0;
    REG_BLDCNT = BLDCNT_EFFECT_NONE;
    sub_80F20F4();
}

void sub_80F2170(void)
{
    u16 j;

    if (!gPokenavStructPtr->unk311)
    {
        sub_80F20F4();
        for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
        {
            struct Sprite *sprite = gPokenavStructPtr->iconSprites[gPokenavStructPtr->cursorPos][j];
            sprite->oam.objMode = ST_OAM_OBJ_BLEND;
        }

        gPokenavStructPtr->unk311 = 2;
        gPokenavStructPtr->unk312 = 0;
        REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        REG_BLDALPHA = BLDALPHA_BLEND(16, 0);
    }
}

void ResetBldCnt()
{
    gPokenavStructPtr->unk311 = 0;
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
    if (sprite->data[0] == gPokenavStructPtr->cursorPos)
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
    if (sprite->data[0] == gPokenavStructPtr->cursorPos)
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

    for (i = 0; i < gPokenavStructPtr->unk6DAE; i++)
    {
        for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
        {
            struct Sprite *sprite = gPokenavStructPtr->iconSprites[i][j];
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

    for (i = 0; i < gPokenavStructPtr->unk30E; i++)
    {
        if (i != gPokenavStructPtr->cursorPos)
        {
            for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
            {
                struct Sprite *sprite = gPokenavStructPtr->iconSprites[i][j];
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

    for (j = 0; j < ARRAY_COUNT(gPokenavStructPtr->iconSprites[0]); j++)
    {
        struct Sprite *sprite = gPokenavStructPtr->iconSprites[gPokenavStructPtr->cursorPos][j];
        if (sprite)
            return FALSE;
    }

    return TRUE;
}

void sub_80F240C(struct Sprite *sprite)
{
    gPokenavStructPtr->iconSprites[sprite->data[0]][sprite->data[1]] = NULL;
    if (sprite->affineAnimEnded)
        FreeOamMatrix(sprite->oam.matrixNum);

    DestroySprite(sprite);
}

void sub_80F2458(u8 menuType)
{
    switch (menuType)
    {
    case 0:
        gPokenavStructPtr->unk380.data = gPokenavStructPtr->unk388;
        gPokenavStructPtr->unk380.size = sizeof(gPokenavStructPtr->unk388);
        gPokenavStructPtr->unk380.tag = 0x0;
        break;
    case 1:
        gPokenavStructPtr->unk380.data = gPokenavStructPtr->unk1788;
        gPokenavStructPtr->unk380.size = sizeof(gPokenavStructPtr->unk1788);
        gPokenavStructPtr->unk380.tag = 0x0;
        break;
    case 2:
        gPokenavStructPtr->unk380.data = gPokenavStructPtr->unk2388;
        gPokenavStructPtr->unk380.size = sizeof(gPokenavStructPtr->unk2388);
        gPokenavStructPtr->unk380.tag = 0x0;
        break;
    default:
        return;
    }

    LoadSpriteSheet(&gPokenavStructPtr->unk380);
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

void sub_80F2598(void)
{
    u8 spriteId;

    gPokenavStructPtr->blueLightSprite = NULL;
    if (DoesSomeoneWantRematchIn(gSaveBlock1.location.mapGroup, gSaveBlock1.location.mapNum) == TRUE)
    {
        LoadSpriteSheet(&gSpriteSheet_PokenavBlueLight);
        LoadSpritePalette(&gSpritePalette_PokenavBlueLight);
        spriteId = CreateSprite(&gRematchBlueLightSpriteTemplate, 12, 96, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->blueLightSprite = &gSprites[spriteId];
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
    if (gPokenavStructPtr->blueLightSprite)
    {
        DestroySprite(gPokenavStructPtr->blueLightSprite);
        FreeSpriteTilesByTag(0x19);
        FreeSpritePaletteByTag(0x11);
        gPokenavStructPtr->blueLightSprite = NULL;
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
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while(sub_80F26BC());
}

bool8 sub_80F26BC(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LZ77UnCompWram(gPokenavLeftHeaderMainMenu_Gfx, gPokenavStructPtr->unk3B98);
        break;
    case 1:
        LZ77UnCompWram(gPokenavLeftHeaderCondition_Gfx, gPokenavStructPtr->unk4198);
        break;
    case 2:
        LZ77UnCompWram(gPokenavLeftHeaderRibbons_Gfx, gPokenavStructPtr->unk4D98);
        break;
    case 3:
        LZ77UnCompWram(gPokenavLeftHeaderHoennMap_Gfx, gPokenavStructPtr->unk5398);
        break;
    case 4:
        LZ77UnCompWram(gPokenavConditionMenuOptions_Gfx, gPokenavStructPtr->unk5F98);
        break;
    case 5:
        LZ77UnCompWram(gPokenavConditionMenuOptions2_Gfx, gPokenavStructPtr->unk6798);
        break;
    case 6:
        LZ77UnCompWram(gPokenavTrainersEyesHeader_Gfx, gPokenavStructPtr->unk4798);
        break;
    case 7:
        LoadSpritePalettes(gUnknown_083E449C);
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void LoadLeftHeaderGfxForIndex(u8 menuGfxId)
{
    struct SpriteSheet spriteSheet;

    switch (menuGfxId)
    {
    case POKENAV_GFX_MAIN_MENU:
        spriteSheet.data = gPokenavStructPtr->unk3B98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk3B98);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_CONDITION_MENU:
        spriteSheet.data = gPokenavStructPtr->unk4198;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk4198);
        spriteSheet.tag = 0x1;
        break;
    case 3:
        spriteSheet.data = gPokenavStructPtr->unk4798;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk4798);
        spriteSheet.tag = 0x1;
        break;
    case POKENAV_GFX_RIBBONS_MENU:
        spriteSheet.data = gPokenavStructPtr->unk4D98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk4D98);
        spriteSheet.tag = 0x1;
        break;
    case 4:
        spriteSheet.data = gPokenavStructPtr->unk5398;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk5398);
        spriteSheet.tag = 0x1;
        break;
    case 5:
        spriteSheet.data = gPokenavStructPtr->unk5F98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk5F98);
        spriteSheet.tag = 0x2;
        break;
    case 6:
        spriteSheet.data = gPokenavStructPtr->unk6198;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6198);
        spriteSheet.tag = 0x2;
        break;
    case 8:
        spriteSheet.data = gPokenavStructPtr->unk6398;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6398);
        spriteSheet.tag = 0x2;
        break;
    case 9:
        spriteSheet.data = gPokenavStructPtr->unk6598;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6598);
        spriteSheet.tag = 0x2;
        break;
    case 11:
        spriteSheet.data = gPokenavStructPtr->unk6998;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6998);
        spriteSheet.tag = 0x2;
        break;
    case 10:
        spriteSheet.data = gPokenavStructPtr->unk6798;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6798);
        spriteSheet.tag = 0x2;
        break;
    case 7:
        spriteSheet.data = gPokenavStructPtr->unk6B98;
        spriteSheet.size = sizeof(gPokenavStructPtr->unk6B98);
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
    case 3:
        initialX = -96;
        y = 49 - gPokenavStructPtr->unk030C;
        deltaX = 8;
        endX = 32;
        width = 64;
        sprites = gPokenavStructPtr->leftHeaderSprites;
        spriteTemplate = menuGfxId != 3 ? &gLeftHeaderSpriteTemplate : &gSpriteTemplate_83E44F8;
        break;
    case 4:
        initialX = 272;
        y = 49 - gPokenavStructPtr->unk030C;
        deltaX = -8;
        endX = 152;
        width = 64;
        spriteTemplate = &gLeftHeaderSpriteTemplate;
        sprites = gPokenavStructPtr->leftHeaderSprites;
        break;
    case 5:
    case 6:
    case 8:
    case 9:
        spriteTemplate = &gSubmenuLeftHeaderSpriteTemplate;
        // fall through
    case 7:
    case 10:
    case 11:
        if (spriteTemplate == NULL)
            spriteTemplate = &gSpriteTemplate_83E4548;

        initialX = -96;
        y = 68 - gPokenavStructPtr->unk030C;
        deltaX = 8;
        endX = 16;
        width = 32;
        sprites = gPokenavStructPtr->submenuLeftHeaderSprites;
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
            if (menuGfxId == 4 && i == 1)
            {
                int anim = !gPokenavStructPtr->regionMap.zoomed ? 1 : 2;
                StartSpriteAnim(&gSprites[spriteId], anim);
            }
            else
            {
                StartSpriteAnim(&gSprites[spriteId], i);
            }

            if (menuGfxId < 4 && i == 1)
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
        if (sprite->data[3] == 4 && sprite->data[2] == 1)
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
            if (sprite->data[3] < 5)
                FreeSpriteTilesByTag(0x1);
            else
                FreeSpriteTilesByTag(0x2);
        }

        DestroySprite(sprite);
    }
}

void sub_80F2C58(struct Sprite *sprite)
{
    int anim = !gPokenavStructPtr->regionMap.zoomed ? 1 : 2;
    StartSpriteAnim(sprite, anim);
}

void sub_80F2C80(u8 menuGfxId)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (sub_80F2CBC(menuGfxId));
}

bool8 sub_80F2CBC(u8 menuGfxId)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LoadLeftHeaderGfxForIndex(menuGfxId);
        gPokenavStructPtr->unk306++;
        return TRUE;
    case 1:
        ShowLeftHeaderGfx(menuGfxId);
        gPokenavStructPtr->unk306++;
        return FALSE;
    default:
        return FALSE;
    }
}

void HideMainOrSubMenuLeftHeader(u8 menuGfxId)
{
    u16 i;

    if (menuGfxId < 5)
    {
        for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->leftHeaderSprites); i++)
            gPokenavStructPtr->leftHeaderSprites[i]->callback = sub_80F2C14;
    }
    else
    {
        for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->submenuLeftHeaderSprites); i++)
            gPokenavStructPtr->submenuLeftHeaderSprites[i]->callback = sub_80F2C14;
    }
}

void sub_80F2D6C(u8 menuGfxId)
{
    u16 i;

    if (menuGfxId < 5)
    {
        FreeSpriteTilesByTag(0x1);
        for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->leftHeaderSprites); i++)
            DestroySprite(gPokenavStructPtr->leftHeaderSprites[i]);
    }
    else
    {
        FreeSpriteTilesByTag(0x2);
        for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->submenuLeftHeaderSprites); i++)
            DestroySprite(gPokenavStructPtr->submenuLeftHeaderSprites[i]);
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
    sprite->x = gPokenavStructPtr->monTransitionX + 38;
}

void sub_80F2E18(u8 arg0)
{
    u8 spriteId;
    struct SpriteTemplate spriteTemplate;
    struct SpritePalette spritePalette;
    struct SpriteSheet spriteSheet;

    if (!gPokenavStructPtr->unk8768)
    {
        spriteSheet = gUnknown_083E4568;
        spriteTemplate = gSpriteTemplate_83E4570;
        spritePalette = gUnknown_083E4588;

        spriteSheet.data = gPokenavStructPtr->unkD1E4[arg0];
        spritePalette.data = gPokenavStructPtr->unk0[arg0];
        gPokenavStructPtr->unkD1DC = LoadSpritePalette(&spritePalette);
        gPokenavStructPtr->unkD1DE = LoadSpriteSheet(&spriteSheet);

        spriteId = CreateSprite(&spriteTemplate, 38, 104, 0);
        if (spriteId == MAX_SPRITES)
        {
            FreeSpriteTilesByTag(0x6);
            FreeSpritePaletteByTag(0x6);
            gPokenavStructPtr->unk8768 = NULL;
        }
        else
        {
            gPokenavStructPtr->unk8768 = &gSprites[spriteId];
            gPokenavStructPtr->unkD1E0 = OBJ_VRAM0 + TILE_OFFSET_4BPP(gPokenavStructPtr->unkD1DE);
            gPokenavStructPtr->unkD1DC = OBJ_PLTT_ID(gPokenavStructPtr->unkD1DC);
        }
    }
    else
    {
        DmaCopy16Defvars(3, gPokenavStructPtr->unkD1E4[arg0], gPokenavStructPtr->unkD1E0, MON_PIC_SIZE);
        LoadPalette(gPokenavStructPtr->unk0[arg0], gPokenavStructPtr->unkD1DC, PLTT_SIZE_4BPP);
    }
}

void sub_80F2F48(void)
{
    if (gPokenavStructPtr->unk8768)
    {
        DestroySprite(gPokenavStructPtr->unk8768);
        FreeSpriteTilesByTag(0x6);
        FreeSpritePaletteByTag(0x6);
        gPokenavStructPtr->unk8768 = NULL;
    }
}

void sub_80F2F7C(u8 arg0)
{
    sub_80F2E18(arg0);
    gPokenavStructPtr->unkCED0 = gPokenavStructPtr->unk8768;
    gPokenavStructPtr->unkCED0->callback = sub_80F2FEC;
}

void sub_80F2FB0(void)
{
    if (gPokenavStructPtr->unkCED0)
    {
        DestroySprite(gPokenavStructPtr->unkCED0);
        FreeSpriteTilesByTag(0x6);
        FreeSpritePaletteByTag(0x6);
        gPokenavStructPtr->unkCED0 = NULL;
        gPokenavStructPtr->unk8768 = NULL;
    }
}

void sub_80F2FEC(struct Sprite *sprite)
{
    sprite->x = gPokenavStructPtr->unkD15A + 40;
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
        gPokenavStructPtr->rightArrow = NULL;
    }
    else
    {
        gPokenavStructPtr->rightArrow = &gSprites[spriteId];
        for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unk87D0); i++)
        {
            spriteId = CreateSprite(&gSpriteTemplate_UpDownArrow, 168, i * 128 + 8, 0);
            if (spriteId != MAX_SPRITES)
            {
                gPokenavStructPtr->unk87D0[i] = &gSprites[spriteId];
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
                gPokenavStructPtr->unk87D0[i] = NULL;
            }
        }
    }
}

void DestroyListArrows(void)
{
    u16 i;

    if (gPokenavStructPtr->rightArrow)
    {
        DestroySprite(gPokenavStructPtr->rightArrow);
        FreeSpriteTilesByTag(0x9);
        FreeSpritePaletteByTag(0x9);
        gPokenavStructPtr->rightArrow = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unk87D0); i++)
    {
        if (gPokenavStructPtr->unk87D0[i])
        {
            DestroySprite(gPokenavStructPtr->unk87D0[i]);
            gPokenavStructPtr->unk87D0[i] = NULL;
        }
    }

    FreeSpriteTilesByTag(0xA);
}

void SpriteCB_RightArrow(struct Sprite *sprite)
{
    sprite->y = gPokenavStructPtr->selectedIndexOffset * 16 + 16;
}

void sub_80F31AC(struct Sprite *sprite)
{
    if (gPokenavStructPtr->unk87C9)
    {
        if (sprite->data[4])
        {
            if (!sprite->data[3])
                sprite->invisible = gPokenavStructPtr->windowTopIndex == 0;
            else
                sprite->invisible = gPokenavStructPtr->unk8772 == gPokenavStructPtr->unk8774;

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

    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unk87D0); i++)
    {
        if (gPokenavStructPtr->unk87D0[i])
            gPokenavStructPtr->unk87D0[i]->data[4] = 1;
    }
}

void ToggleListArrows(u8 invisible)
{
    gPokenavStructPtr->rightArrow->invisible = invisible;
    if (gPokenavStructPtr->unk87C9)
    {
        if (invisible == 1)
        {
            gPokenavStructPtr->unk87D0[0]->invisible = invisible;
            gPokenavStructPtr->unk87D0[1]->invisible = invisible;
        }
        else
        {
            gPokenavStructPtr->unk87D0[0]->data[4] = 1;
            gPokenavStructPtr->unk87D0[1]->data[4] = 1;
        }
    }
}

void SpriteCB_PartyPokeball(struct Sprite *sprite)
{
    if (sprite->data[0] == gPokenavStructPtr->currIndex)
        StartSpriteAnim(sprite, CONDITION_ICON_SELECTED);
    else
        StartSpriteAnim(sprite, CONDITION_ICON_UNSELECTED);
}

void HighlightCurrentPartyIndexPokeball(struct Sprite *sprite)
{
    if (gPokenavStructPtr->currIndex == gPokenavStructPtr->unk87DA - 1)
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(0x4);
    else
        sprite->oam.paletteNum = IndexOfSpritePaletteTag(0x5);
}

void sub_80F33A8(void)
{
    u16 i;
    u8 spriteId;
    struct SpriteSheet spriteSheets[4];
    struct SpritePalette spritePalettes[3];
    struct SpriteTemplate spriteTemplate;

    memcpy(spriteSheets, gUnknown_083E4628, sizeof(gUnknown_083E4628));
    memcpy(spritePalettes, gUnknown_083E4648, sizeof(gUnknown_083E4648));
    spriteTemplate = gSpriteTemplate_83E4660;
    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);

    for (i = 0; i < gPokenavStructPtr->unk87DA - 1; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 226, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->unk87E4[i] = &gSprites[spriteId];
            gPokenavStructPtr->unk87E4[i]->data[0] = i;
        }
        else
        {
            gPokenavStructPtr->unk87E4[i] = NULL;
        }
    }

    spriteTemplate.tileTag = 0x4;
    spriteTemplate.callback = SpriteCallbackDummy;
    for (; i < PARTY_SIZE; i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 230, i * 20 + 8, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->unk87E4[i] = &gSprites[spriteId];
            gPokenavStructPtr->unk87E4[i]->oam.size = SPRITE_SIZE(8x8);
        }
        else
        {
            gPokenavStructPtr->unk87E4[i] = NULL;
        }
    }

    spriteTemplate.tileTag = 0x5;
    spriteTemplate.callback = HighlightCurrentPartyIndexPokeball;
    spriteId = CreateSprite(&spriteTemplate, 222, i * 20 + 8, 0);
    if (spriteId != MAX_SPRITES)
    {
        gPokenavStructPtr->unk87E4[i] = &gSprites[spriteId];
        gPokenavStructPtr->unk87E4[i]->oam.shape = SPRITE_SHAPE(32x16);
        gPokenavStructPtr->unk87E4[i]->oam.size = SPRITE_SIZE(32x16);
    }
    else
    {
        gPokenavStructPtr->unk87E4[i] = NULL;
    }
}

void sub_80F357C(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unk87E4); i++)
    {
        if (gPokenavStructPtr->unk87E4[i])
        {
            DestroySprite(gPokenavStructPtr->unk87E4[i]);
            gPokenavStructPtr->unk87E4[i] = NULL;
        }
    }
}

void sub_80F35B4(void)
{
    struct Sprite *sprite;

    gPokenavStructPtr->marksMenu.baseTileTag = 0x1C;
    gPokenavStructPtr->marksMenu.basePaletteTag = 0x13;
    InitMonMarkingsMenu(&gPokenavStructPtr->marksMenu);
    BufferMonMarkingsMenuTiles();
    sprite = CreateMonMarkingAllCombosSprite(27, 21, gMonMarkings_Pal);
    sprite->oam.priority = 3;
    sprite->x = 192;
    sprite->y = 32;
    sprite->callback = MonMarkingsCallback;
    gPokenavStructPtr->monMarksSprite = sprite;
}

void sub_80F3614(void)
{
    DestroySprite(gPokenavStructPtr->monMarksSprite);
    FreeSpriteTilesByTag(0x1B);
    FreeSpritePaletteByTag(0x15);
}

void MonMarkingsCallback(struct Sprite *sprite)
{
    StartSpriteAnim(sprite, gPokenavStructPtr->monMarks[gPokenavStructPtr->loadId]);
}

void sub_80F3668(void)
{
    OpenMonMarkingsMenu(gPokenavStructPtr->monMarks[gPokenavStructPtr->loadId], 176, 32);
}

void sub_80F3698(void)
{
    struct UnkUsePokeblockSub *var0 = &gPokenavStructPtr->monData[gPokenavStructPtr->currIndex];
    gPokenavStructPtr->monMarks[gPokenavStructPtr->loadId] = gPokenavStructPtr->marksMenu.markings;
    SetMonMarkings(var0->boxId, var0->monId, gPokenavStructPtr->marksMenu.markings);
    FreeMonMarkingsMenu();
}

void sub_80F36F0(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (sub_80F3724());
}

bool8 sub_80F3724(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LZ77UnCompWram(gRibbonIconsBig_Gfx, gPokenavStructPtr->unk984C);
        break;
    case 1:
        sub_80F379C();
        gPokenavStructPtr->unk306++;
        // fall through
    case 2:
        if (sub_80F37D0())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void sub_80F379C(void)
{
    gPokenavStructPtr->unkBC93 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (sub_80F37D0());
}

bool8 sub_80F37D0(void)
{
    u16 i;
    u8 j, k, l, m;

    if (gPokenavStructPtr->unkBC93 >= ARRAY_COUNT(gPokenavStructPtr->unk984C))
        return FALSE;

    for (i = 0; i < 2; i++)
    {
        u8 *r4 = &gPokenavStructPtr->unk984C[gPokenavStructPtr->unkBC93][0];
        u8 *r5 = &gPokenavStructPtr->unkA44C[gPokenavStructPtr->unkBC93][0];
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

        if (++gPokenavStructPtr->unkBC93 >= ARRAY_COUNT(gPokenavStructPtr->unk984C))
            return FALSE;
    }

    if (gPokenavStructPtr->unkBC93 >= ARRAY_COUNT(gPokenavStructPtr->unk984C))
        return FALSE;

    return TRUE;
}

void sub_80F38B8(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (sub_80F38EC());
}

bool8 sub_80F38EC(void)
{
    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        gPokenavStructPtr->bigRibbonSprite = NULL;
        gPokenavStructPtr->unkBC92 = 0;
        break;
    case 1:
        sub_80F2E18(0);
        break;
    case 2:
        sub_80F3970();
        gPokenavStructPtr->unk306++;
        // fall through
    case 3:
        if (sub_80F39A4())
            return TRUE;
        break;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void sub_80F3970(void)
{
    gPokenavStructPtr->unkBC93 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (sub_80F39A4());
}

bool8 sub_80F39A4(void)
{
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;
    if (gPokenavStructPtr->unkBC93 >= ARRAY_COUNT(gPokenavStructPtr->unkA44C))
        return FALSE;

    spriteSheet.data = &gPokenavStructPtr->unkA44C[gPokenavStructPtr->unkBC93][0];
    spriteSheet.size = sizeof(gPokenavStructPtr->unkA44C[0]);
    spriteSheet.tag = gPokenavStructPtr->unkBC93 + 11;
    LoadSpriteSheet(&spriteSheet);
    if (gPokenavStructPtr->unkBC93 < 5)
    {
        spritePalette.data = gRibbonIconPalettes[gPokenavStructPtr->unkBC93];
        spritePalette.tag = gPokenavStructPtr->unkBC93 + 10;
        LoadSpritePalette(&spritePalette);
    }

    if (++gPokenavStructPtr->unkBC93 >= ARRAY_COUNT(gPokenavStructPtr->unkA44C))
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
        var0 = arg0 + (gPokenavStructPtr->unkBC8E - gPokenavStructPtr->numGiftRibbons);

    ribbonId = gPokenavStructPtr->unkBC4C[var0];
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
    gPokenavStructPtr->bigRibbonSprite = CreateBigRibbonSprite(gPokenavStructPtr->unkBC90, gPokenavStructPtr->unkBC91);
    if (gPokenavStructPtr->bigRibbonSprite)
    {
        StartSpriteAffineAnim(gPokenavStructPtr->bigRibbonSprite, RIBBONANIM_ZOOM_IN);
        gPokenavStructPtr->unkBC92 = 1;
    }
    else
    {
        gPokenavStructPtr->unkBC92 = 0;
    }
}

bool8 IsRibbonAnimating(void)
{
    if (gPokenavStructPtr->unkBC92)
    {
        gPokenavStructPtr->unkBC92 = !gPokenavStructPtr->bigRibbonSprite->affineAnimEnded;
        return gPokenavStructPtr->unkBC92;
    }
    else
    {
        return FALSE;
    }
}

void ZoomOutSelectedRibbon(void)
{
    if (gPokenavStructPtr->bigRibbonSprite)
    {
        StartSpriteAffineAnim(gPokenavStructPtr->bigRibbonSprite, RIBBONANIM_ZOOM_OUT);
        gPokenavStructPtr->unkBC92 = 1;
    }
    else
    {
        gPokenavStructPtr->unkBC92 = 0;
    }
}

bool8 sub_80F3BD4(void)
{
    if (gPokenavStructPtr->unkBC92)
    {
        gPokenavStructPtr->unkBC92 = !gPokenavStructPtr->bigRibbonSprite->affineAnimEnded;
        if (!gPokenavStructPtr->unkBC92)
        {
            FreeOamMatrix(gPokenavStructPtr->bigRibbonSprite->oam.matrixNum);
            DestroySprite(gPokenavStructPtr->bigRibbonSprite);
            gPokenavStructPtr->bigRibbonSprite = NULL;
        }

        return gPokenavStructPtr->unkBC92;
    }
    else
    {
        return FALSE;
    }
}

void sub_80F3C2C(void)
{
    u16 i;

    if (gPokenavStructPtr->bigRibbonSprite)
    {
        FreeOamMatrix(gPokenavStructPtr->bigRibbonSprite->oam.matrixNum);
        DestroySprite(gPokenavStructPtr->bigRibbonSprite);
        gPokenavStructPtr->bigRibbonSprite = NULL;
    }

    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unkA44C); i++)
        FreeSpriteTilesByTag(i + 0xB);

    for (i = 0; i < 5; i++)
        FreeSpritePaletteByTag(i + 0xA);

    sub_80F2F48();
}

void sub_80F3C94(void)
{
    u16 i;
    struct SpriteSheet spriteSheet;
    struct SpritePalette spritePalette;

    spriteSheet = gUnknown_083E4784;
    spritePalette = gUnknown_083E478C;
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&spritePalette);
    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
        gPokenavStructPtr->conditionSparkleSprites[i] = NULL;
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
    struct UnkUsePokeblockSub *var0 = &gPokenavStructPtr->monData[gPokenavStructPtr->currIndex];

    if (!var0->unk3_14)
        return;

    count = gPokenavStructPtr->numSparkles[gPokenavStructPtr->loadId];
    for (i = 0; i < count + 1; i++)
    {
        spriteId = CreateSprite(&gSpriteTemplate_ConditionSparkle, 0, 0, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->conditionSparkleSprites[i] = &gSprites[spriteId];
            gPokenavStructPtr->conditionSparkleSprites[i]->invisible = TRUE;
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
        if (!gPokenavStructPtr->conditionSparkleSprites[i])
            return;

        DestroySprite(gPokenavStructPtr->conditionSparkleSprites[i]);
        gPokenavStructPtr->conditionSparkleSprites[i] = NULL;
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
    if (gPokenavStructPtr->unk8768)
    {
        sprite->x = gPokenavStructPtr->unk8768->x
                         + gPokenavStructPtr->unk8768->x2
                         + gConditionSparkleCoords[sprite->data[0]][0];
        sprite->y = gPokenavStructPtr->unk8768->y
                         + gPokenavStructPtr->unk8768->y2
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
        if (gPokenavStructPtr->conditionSparkleSprites[i])
        {
            gPokenavStructPtr->conditionSparkleSprites[i]->data[0] = i;
            gPokenavStructPtr->conditionSparkleSprites[i]->data[1] = i * 16 + 1;
            gPokenavStructPtr->conditionSparkleSprites[i]->data[2] = count;
            gPokenavStructPtr->conditionSparkleSprites[i]->data[3] = i;

            if (!allowFirstShowAll || count != MAX_CONDITION_SPARKLES - 1)
            {
                gPokenavStructPtr->conditionSparkleSprites[i]->callback = SpriteCB_ConditionSparkle;
            }
            else
            {
                SetConditionSparklePosition(gPokenavStructPtr->conditionSparkleSprites[i]);
                ShowAllConditionSparkles();
                gPokenavStructPtr->conditionSparkleSprites[i]->callback = SpriteCB_ConditionSparkle_WaitForAllAnim;
                gPokenavStructPtr->conditionSparkleSprites[i]->invisible = FALSE;
            }
        }
    }
}

void ShowAllConditionSparkles(void)
{
    u16 i;

    for (i = 0; i < MAX_CONDITION_SPARKLES; i++)
    {
        if (gPokenavStructPtr->conditionSparkleSprites[i])
        {
            SeekSpriteAnim(gPokenavStructPtr->conditionSparkleSprites[i], 0);
            gPokenavStructPtr->conditionSparkleSprites[i]->invisible = FALSE;
        }
    }
}

void sub_80F3FF0(void)
{
    gPokenavStructPtr->unk306 = 0;
    if (!gPokenavStructPtr->unk6DAC)
        while (InitPokenavMainMenuResources());
}

bool8 InitPokenavMainMenuResources(void)
{
    u8 paletteIndex;
    u8 spriteId;
    struct SpritePalette spritePalette;

    switch (gPokenavStructPtr->unk306)
    {
    case 0:
        LZ77UnCompWram(gSpinningPokenav_Gfx, gPokenavStructPtr->unk131E4);
        break;
    case 1:
    {
        struct SpriteSheet spriteSheet = {
            .data = gPokenavStructPtr->unk131E4,
            .size = sizeof(gPokenavStructPtr->unk131E4),
            .tag = 0x18,
        };
        LoadSpriteSheet(&spriteSheet);
        break;
    }
    case 2:
        spritePalette = gSpinningPokenavSpritePalette;
        LoadSpritePalette(&spritePalette);
        paletteIndex = IndexOfSpritePaletteTag(0x10);
        gPokenavStructPtr->palettes = -3 & ~(1 << (paletteIndex + 0x10));
        break;
    case 3:
        spriteId = CreateSprite(&gSpinningPokenavSpriteTemplate, 218, 14, 0);
        if (spriteId != MAX_SPRITES)
        {
            gPokenavStructPtr->spinningPokenav = &gSprites[spriteId];
            gPokenavStructPtr->spinningPokenav->data[0] = 0;
        }
        else
        {
            gPokenavStructPtr->spinningPokenav = NULL;
        }

        gPokenavStructPtr->unk306++;
        return FALSE;
    default:
        return FALSE;
    }

    gPokenavStructPtr->unk306++;
    return TRUE;
}

void SpriteCB_SpinningPokenav(struct Sprite *sprite)
{
    sprite->y2 = -gPokenavStructPtr->unk030C;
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

    tileBuffer = gUnknown_083DFEC8;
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
        .data = gPokenavStructPtr->unkD1E4[0],
        .size = 0x500,
        .tag = 0x1A,
    };

    sub_80F4194(gPokenavStructPtr->unkD1E4[0], arg0);
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&gUnknown_083E4868);

    tileOffset = 0;
    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unkCED4); i++)
    {
        spriteId = CreateSprite(&gSpriteTemplate_83E4878, i * 32 + 113, 16, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].oam.tileNum += tileOffset;
            gPokenavStructPtr->unkCED4[i] = &gSprites[spriteId];
        }
        else
        {
            gPokenavStructPtr->unkCED4[i] = NULL;
        }

        tileOffset += 8;
    }
}

void sub_80F4394(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gPokenavStructPtr->unkCED4); i++)
    {
        if (gPokenavStructPtr->unkCED4[i])
            DestroySprite(gPokenavStructPtr->unkCED4[i]);
    }

    FreeSpriteTilesByTag(0x1A);
    FreeSpritePaletteByTag(0x12);
}

void sub_80F43D4(u8 *arg0)
{
    u16 tile;

    sub_80F4194(gPokenavStructPtr->unkD1E4[0], arg0);
    tile = GetSpriteTileStartByTag(0x1A);
    if (tile != 0xFFFF)
    DmaCopy32Defvars(3, gPokenavStructPtr->unkD1E4[0], OBJ_VRAM0 + TILE_OFFSET_4BPP(tile), 0x500);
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
    buffer = AlignInt1InMenuWindow(buffer, gPokenavStructPtr->unk8774 + 1, 50, 1);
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
    u8 var0 = gPokenavStructPtr->monData[listId].unk3_14;
    if (var0)
    {
        sub_80F4428(gPokenavStructPtr->nameText[loadId], listId, 0);
        boxId = gPokenavStructPtr->monData[listId].boxId;
        if (boxId == TOTAL_BOXES_COUNT)
            AlignStringInMenuWindow(gPokenavStructPtr->locationText[loadId], gText_InParty, 64, 0);
        else
            AlignStringInMenuWindow(gPokenavStructPtr->locationText[loadId], gPokemonStorage.boxNames[boxId], 64, 0);

        gPokenavStructPtr->unk8937[loadId] = 1;
    }
    else
    {
        AlignStringInMenuWindow(gPokenavStructPtr->nameText[loadId], gText_EmptyString, 104, 0);
        AlignStringInMenuWindow(gPokenavStructPtr->locationText[loadId], gText_EmptyString, 64, 0);
        gPokenavStructPtr->unk8937[loadId] = var0;
    }
}

void GetMonConditionGraphData(s16 listId, u8 loadId)
{
    u16 i;
    u16 boxId;
    u16 monId;

    if (gPokenavStructPtr->monData[listId].unk3_14)
    {
        boxId = gPokenavStructPtr->monData[listId].boxId;
        monId = gPokenavStructPtr->monData[listId].monId;
        gPokenavStructPtr->conditions[loadId][CONDITION_COOL] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_COOL, NULL);
        gPokenavStructPtr->conditions[loadId][CONDITION_TOUGH] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_TOUGH, NULL);
        gPokenavStructPtr->conditions[loadId][CONDITION_SMART] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SMART, NULL);
        gPokenavStructPtr->conditions[loadId][CONDITION_CUTE] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_CUTE, NULL);
        gPokenavStructPtr->conditions[loadId][CONDITION_BEAUTY] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_BEAUTY, NULL);

        gPokenavStructPtr->numSparkles[loadId] = GET_NUM_CONDITION_SPARKLES(GetBoxOrPartyMonData(boxId, monId, MON_DATA_SHEEN, NULL));

        gPokenavStructPtr->monMarks[loadId] = GetBoxOrPartyMonData(boxId, monId, MON_DATA_MARKINGS, NULL);
        ConditionGraph_CalcPositions(gPokenavStructPtr->conditions[loadId], gPokenavStructPtr->savedPositions[loadId]);
    }
    else
    {
        for (i = 0; i < CONDITION_COUNT; i++)
        {
            gPokenavStructPtr->conditions[loadId][i] = 0;
            gPokenavStructPtr->savedPositions[loadId][i].x = CONDITION_GRAPH_CENTER_X;
            gPokenavStructPtr->savedPositions[loadId][i].y = CONDITION_GRAPH_CENTER_Y;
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

    if (gPokenavStructPtr->monData[listId].unk3_14)
    {
        boxId = gPokenavStructPtr->monData[listId].boxId;
        monId = gPokenavStructPtr->monData[listId].monId;
        species = GetBoxOrPartyMonData(boxId, monId, MON_DATA_SPECIES_OR_EGG, NULL);
        otId = GetBoxOrPartyMonData(boxId, monId, MON_DATA_OT_ID, NULL);
        personality = GetBoxOrPartyMonData(boxId, monId, MON_DATA_PERSONALITY, NULL);

        HandleLoadSpecialPokePic(
            &gMonFrontPicTable[species],
            gMonFrontPicCoords[species].size,
            1,
            gPokenavStructPtr->unk131E4,
            gPokenavStructPtr->unkD1E4[loadId],
            species,
            personality);

        LZ77UnCompWram(GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality), gPokenavStructPtr->unk0[loadId]);
        gPokenavStructPtr->unkD1D6[loadId] = species;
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
    gPokenavStructPtr->listCount = 0;
}

void InsertMonListItem(struct UnkUsePokeblockSub *item)
{
    u16 left, right, insertionIdx;

    left = 0;
    right = gPokenavStructPtr->listCount;
    insertionIdx = left + (right - left)/ 2;
    while (right != insertionIdx)
    {
        if (item->unk0 > gPokenavStructPtr->monData[insertionIdx].unk0)
            right = insertionIdx;
        else
            left = insertionIdx + 1;

        insertionIdx = left + (right - left) / 2;
    }

    for ( right = gPokenavStructPtr->listCount; right > insertionIdx; right--)
    {
        gPokenavStructPtr->monData[right] = gPokenavStructPtr->monData[right - 1];
    }

    gPokenavStructPtr->monData[insertionIdx] = *item;
    gPokenavStructPtr->listCount++;
}

void sub_80F49F4(void)
{
    u16 i;

    gPokenavStructPtr->monData[0].unk2_5 = 1;
    for (i = 1; i < gPokenavStructPtr->listCount; i++)
    {
        if (gPokenavStructPtr->monData[i].unk0 == gPokenavStructPtr->monData[i - 1].unk0)
            gPokenavStructPtr->monData[i].unk2_5 = gPokenavStructPtr->monData[i - 1].unk2_5;
        else
            gPokenavStructPtr->monData[i].unk2_5 = i + 1;
    }

    gPokenavStructPtr->selectedIndexOffset = 0;
    gPokenavStructPtr->windowTopIndex = 0;
    gPokenavStructPtr->unk876E = 0;
    gPokenavStructPtr->unk8772 = gPokenavStructPtr->listCount < 9 ? (gPokenavStructPtr->listCount - 1) : 7;
    gPokenavStructPtr->unk8774 = gPokenavStructPtr->listCount - 1;
    gPokenavStructPtr->unk87C9 = gPokenavStructPtr->unk8774 > 7;
}

void LoadInitialMonInfo(void)
{
    s16 nextSelection;
    s16 prevSelection;

    LoadMonInfo(gPokenavStructPtr->currIndex, 0);
    sub_80F2E18(0);
    if (gPokenavStructPtr->unk87DA == 1)
    {
        gPokenavStructPtr->loadId = 0;
        gPokenavStructPtr->nextLoadIdDown = 0;
        gPokenavStructPtr->nextLoadIdUp = 0;
    }
    else
    {
        gPokenavStructPtr->loadId = 0;
        gPokenavStructPtr->nextLoadIdDown = 1;
        gPokenavStructPtr->nextLoadIdUp = 2;

        nextSelection = gPokenavStructPtr->currIndex + 1;
        if (nextSelection >= gPokenavStructPtr->unk87DA)
            nextSelection = 0;

        prevSelection = gPokenavStructPtr->currIndex - 1;
        if (prevSelection < 0)
            prevSelection = gPokenavStructPtr->unk87DA - 1;

        LoadMonInfo(nextSelection, 1);
        LoadMonInfo(prevSelection, 2);
    }
}

void InitPartyConditionListParameters(void)
{
    u16 i, numMons;

    for (i = 0, numMons = 0; i < gPokenavStructPtr->unk8828; i++)
    {
        if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
        {
            gPokenavStructPtr->monData[numMons].boxId = TOTAL_BOXES_COUNT;
            gPokenavStructPtr->monData[numMons].monId = i;
            gPokenavStructPtr->monData[numMons].unk2_5 = numMons + 1;
            gPokenavStructPtr->monData[numMons].unk3_14 = 1;
            numMons++;
        }
    }

    gPokenavStructPtr->monData[numMons].boxId = 0;
    gPokenavStructPtr->monData[numMons].monId = 0;
    gPokenavStructPtr->monData[numMons].unk2_5 = 0;
    gPokenavStructPtr->monData[numMons].unk3_14 = 0;
    gPokenavStructPtr->currIndex = 0;
    gPokenavStructPtr->unk87DA = numMons + 1;
    LoadInitialMonInfo();
    gPokenavStructPtr->unk87CB = 1;
}

void InitSearchResultsConditionList(void)
{
    gPokenavStructPtr->currIndex = gPokenavStructPtr->unk876E;
    LoadInitialMonInfo();

    if (gPokenavStructPtr->unk8774 == 0)
        gPokenavStructPtr->unk87CB = 0;
    else
        gPokenavStructPtr->unk87CB = 1;
}

void sub_80F4D44(void)
{
    gPokenavStructPtr->boxId = 0;
    gPokenavStructPtr->monId = 0;
    sub_80F492C();

    if (!gPokenavStructPtr->unk6DAC)
        while (sub_80F4D88());
}

bool8 sub_80F4D88(void)
{
    u16 i;
    register int mask asm("r3"); // FIXME
    int nextValue;
    struct UnkUsePokeblockSub item;

    switch (gPokenavStructPtr->boxId)
    {
    default:
        item.unk3_14 = 1;
        for (i = 0; i < 15; i++)
        {

            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavStructPtr->boxId][gPokenavStructPtr->monId], MON_DATA_SPECIES)
                && !GetBoxMonData(&gPokemonStorage.boxes[gPokenavStructPtr->boxId][gPokenavStructPtr->monId], MON_DATA_IS_EGG))
            {
                item.boxId = gPokenavStructPtr->boxId;
                item.monId = gPokenavStructPtr->monId;
                item.unk0 = GetBoxMonData(
                    &gPokemonStorage.boxes[gPokenavStructPtr->boxId][gPokenavStructPtr->monId],
                    gPokenavStructPtr->conditionDataId);
                InsertMonListItem(&item);
            }

            gPokenavStructPtr->monId++;
            mask = 0xFF;
            if (gPokenavStructPtr->monId == IN_BOX_COUNT)
            {
                gPokenavStructPtr->monId = 0;
                nextValue = gPokenavStructPtr->boxId + 1;
                gPokenavStructPtr->boxId = nextValue;
                if ((nextValue & mask) == TOTAL_BOXES_COUNT)
                    break;
            }
        }
        break;
    case TOTAL_BOXES_COUNT:
        item.unk3_14 = 1;
        item.boxId = TOTAL_BOXES_COUNT;
        for (i = 0; i < gPokenavStructPtr->unk8828; i++)
        {
            if (!GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG))
            {
                item.monId = i;
                item.unk0 = GetMonData(&gPlayerParty[i], gPokenavStructPtr->conditionDataId);
                InsertMonListItem(&item);
            }
        }

        sub_80F49F4();
        gPokenavStructPtr->unk87DA = gPokenavStructPtr->listCount;
        gPokenavStructPtr->boxId++;
        break;
    case 15:
        return FALSE;
    }

    return TRUE;
}

void DoConditionGraphEnterTransition(void)
{
    ConditionGraph_SetNewPositions(gPokenavStructPtr->savedPositions[CONDITION_GRAPH_LOAD_MAX - 1], gPokenavStructPtr->savedPositions[gPokenavStructPtr->loadId]);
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
    if (gPokenavStructPtr->inSearchMode || gPokenavStructPtr->currIndex != gPokenavStructPtr->unk8828)
        ConditionGraph_SetNewPositions(gPokenavStructPtr->savedPositions[gPokenavStructPtr->loadId], gPokenavStructPtr->savedPositions[CONDITION_GRAPH_LOAD_MAX - 1]);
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
        newLoadId = gPokenavStructPtr->nextLoadIdUp;
    else
        newLoadId = gPokenavStructPtr->nextLoadIdDown;

    ConditionGraph_SetNewPositions(gPokenavStructPtr->savedPositions[gPokenavStructPtr->loadId], gPokenavStructPtr->savedPositions[newLoadId]);
    startedOnMon = gPokenavStructPtr->monData[gPokenavStructPtr->currIndex].unk3_14;
    if (moveUp)
    {
        gPokenavStructPtr->nextLoadIdUp = gPokenavStructPtr->nextLoadIdDown;
        gPokenavStructPtr->nextLoadIdDown = gPokenavStructPtr->loadId;
        gPokenavStructPtr->loadId = newLoadId;
        gPokenavStructPtr->toLoadId = gPokenavStructPtr->nextLoadIdUp;

        gPokenavStructPtr->currIndex = gPokenavStructPtr->currIndex
                                     ? gPokenavStructPtr->currIndex - 1
                                     : gPokenavStructPtr->unk87DA - 1;
        gPokenavStructPtr->toLoadListIndex = gPokenavStructPtr->currIndex
                                     ? gPokenavStructPtr->currIndex - 1
                                     : gPokenavStructPtr->unk87DA - 1;
    }
    else
    {
        gPokenavStructPtr->nextLoadIdDown = gPokenavStructPtr->nextLoadIdUp;
        gPokenavStructPtr->nextLoadIdUp = gPokenavStructPtr->loadId;
        gPokenavStructPtr->loadId = newLoadId;
        gPokenavStructPtr->toLoadId = gPokenavStructPtr->nextLoadIdDown;

        gPokenavStructPtr->currIndex = (gPokenavStructPtr->currIndex < gPokenavStructPtr->unk87DA - 1)
                                     ? gPokenavStructPtr->currIndex + 1
                                     : 0;
        gPokenavStructPtr->toLoadListIndex = (gPokenavStructPtr->currIndex < gPokenavStructPtr->unk87DA - 1)
                                     ? gPokenavStructPtr->currIndex + 1
                                     : 0;
    }

    endedOnMon = gPokenavStructPtr->monData[gPokenavStructPtr->currIndex].unk3_14;
    if (!startedOnMon)
        gPokenavStructPtr->loadNewSelection = LoadNewSelection_CancelToMon;
    else if (!endedOnMon)
        gPokenavStructPtr->loadNewSelection = LoadNewSelection_MonToCancel;
    else
        gPokenavStructPtr->loadNewSelection = LoadNewSelection_MonToMon;

    gPokenavStructPtr->helperState = 0;
}

bool8 gpu_sync_bg_show(void)
{
    return gPokenavStructPtr->loadNewSelection();
}

bool8 LoadNewSelection_CancelToMon(void)
{
    switch (gPokenavStructPtr->helperState)
    {
    case 0:
        sub_80F2E18(gPokenavStructPtr->loadId);
        UpdateConditionGraphMenuWindows(gPokenavStructPtr->loadId);
        gPokenavStructPtr->helperState++;
        // fall through
    case 1:
        if (!ConditionMenu_UpdateMonEnter())
        {
            LoadMonInfo(gPokenavStructPtr->toLoadListIndex, gPokenavStructPtr->toLoadId);
            gPokenavStructPtr->helperState++;
        }
        break;
    case 2:
        return FALSE;
    }

    return TRUE;
}

bool8 LoadNewSelection_MonToCancel(void)
{
    switch (gPokenavStructPtr->helperState)
    {
    case 0:
        if (!ConditionMenu_UpdateMonExit())
        {
            UpdateConditionGraphMenuWindows(gPokenavStructPtr->loadId);
            LoadMonInfo(gPokenavStructPtr->toLoadListIndex, gPokenavStructPtr->toLoadId);
            gPokenavStructPtr->helperState++;
        }
        break;
    case 1:
        return FALSE;
    }

    return TRUE;
}

bool8 LoadNewSelection_MonToMon(void)
{
    switch (gPokenavStructPtr->helperState)
    {
    case 0:
        ConditionGraph_TryUpdate();
        if (!MoveConditionMonOffscreen())
        {
            sub_80F2E18(gPokenavStructPtr->loadId);
            UpdateConditionGraphMenuWindows(gPokenavStructPtr->loadId);
            gPokenavStructPtr->helperState++;
        }
        break;
    case 1:
        if (!ConditionMenu_UpdateMonEnter())
            gPokenavStructPtr->helperState++;
        break;
    case 2:
        LoadMonInfo(gPokenavStructPtr->toLoadListIndex, gPokenavStructPtr->toLoadId);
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
            gPokenavStructPtr->newPositions[j][i].x = SHIFT_RIGHT_ADJUSTED(coord, 8);
            coord += increment;
        }

        gPokenavStructPtr->newPositions[j][i].x = new[i].x;
        coord = old[i].y << 8;
        increment = ((new[i].y - old[i].y) << 8) / CONDITION_GRAPH_UPDATE_STEPS;
        for (j = 0; j < CONDITION_GRAPH_UPDATE_STEPS - 1; j++)
        {
            gPokenavStructPtr->newPositions[j][i].y = SHIFT_RIGHT_ADJUSTED(coord, 8);
            coord += increment;
        }

        gPokenavStructPtr->newPositions[j][i].y = new[i].y;
    }

    gPokenavStructPtr->updateCounter = 0;
}

bool8 ConditionGraph_TryUpdate(void)
{
    if (gPokenavStructPtr->updateCounter < CONDITION_GRAPH_UPDATE_STEPS)
    {
        ConditionGraph_Update(gPokenavStructPtr->newPositions[gPokenavStructPtr->updateCounter++]);
        return gPokenavStructPtr->updateCounter != CONDITION_GRAPH_UPDATE_STEPS;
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
        gPokenavStructPtr->curPositions[i] = positions[i];

    gPokenavStructPtr->needsDraw = 1;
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

        gPokenavStructPtr->bottom = top + i;
        scanline += (gPokenavStructPtr->bottom - CONDITION_GRAPH_TOP_Y) * 2;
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

        gPokenavStructPtr->bottom = top + i;
        overflowScanline += (gPokenavStructPtr->bottom - CONDITION_GRAPH_TOP_Y) * 2;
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
        gPokenavStructPtr->bottom = top;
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
        ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineRight, &curPositions[GRAPH_COOL], &curPositions[GRAPH_BEAUTY], 1, NULL);
    }
    else
    {
        y = curPositions[GRAPH_BEAUTY].y;
        ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineRight, &curPositions[GRAPH_BEAUTY], &curPositions[GRAPH_COOL], 0, NULL);
    }
    ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineRight, &curPositions[GRAPH_BEAUTY], &curPositions[GRAPH_CUTE], 1, NULL);

    i = curPositions[GRAPH_CUTE].y <= curPositions[GRAPH_SMART].y;
    ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineRight, &curPositions[GRAPH_CUTE], &curPositions[GRAPH_SMART], i, (u16 *)gPokenavStructPtr->scanlineLeft);
    for (i = CONDITION_GRAPH_TOP_Y; i < y; i++)
    {
        gPokenavStructPtr->scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavStructPtr->scanlineRight[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

    for (i = curPositions[GRAPH_COOL].y; i <= gPokenavStructPtr->bottom; i++)
        gPokenavStructPtr->scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = CONDITION_GRAPH_CENTER_X;

    bottom = max(gPokenavStructPtr->bottom, curPositions[GRAPH_CUTE].y);
    for (i = bottom + 1; i < (CONDITION_GRAPH_BOTTOM_Y + 1); i++)
    {
        gPokenavStructPtr->scanlineRight[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavStructPtr->scanlineRight[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

//    for (i = 56; i < 122; i++)
//    {
//        if (gPokenavStructPtr->scanlineRight[i - 56][0] == 0 && gPokenavStructPtr->scanlineRight[i - 56][1] != 0)
//            gPokenavStructPtr->scanlineRight[i - 56][0] = 155;
//    }
}

void ConditionGraph_CalcLeftHalf(struct UCoords16 *curPositions)
{
    u16 i, y, bottom;

    if (curPositions[GRAPH_COOL].y < curPositions[GRAPH_TOUGH].y)
    {
        y = curPositions[GRAPH_COOL].y;
        ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineLeft, &curPositions[GRAPH_COOL], &curPositions[GRAPH_TOUGH], 0, NULL);
    }
    else
    {
        y = curPositions[GRAPH_TOUGH].y;
        ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineLeft, &curPositions[GRAPH_TOUGH], &curPositions[GRAPH_COOL], 1, NULL);
    }

    ConditionGraph_CalcLine((u16 *)gPokenavStructPtr->scanlineLeft, &curPositions[GRAPH_TOUGH], &curPositions[GRAPH_SMART], 0, NULL);

    for (i = CONDITION_GRAPH_TOP_Y; i < y; i++)
    {
        gPokenavStructPtr->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavStructPtr->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

    for (i = curPositions[GRAPH_COOL].y; i <= gPokenavStructPtr->bottom; i++)
        gPokenavStructPtr->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = CONDITION_GRAPH_CENTER_X;

    bottom = max(gPokenavStructPtr->bottom, curPositions[GRAPH_SMART].y + 1);
    for (i = bottom; i < (CONDITION_GRAPH_BOTTOM_Y + 1); i++)
    {
        gPokenavStructPtr->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][0] = 0;
        gPokenavStructPtr->scanlineLeft[i - CONDITION_GRAPH_TOP_Y][1] = 0;
    }

//    for (i = 0; i < 66; i++)
//    {
//        if (gPokenavStructPtr->scanlineLeft[i][0] >= gPokenavStructPtr->scanlineLeft[i][1])
//        {
//            gPokenavStructPtr->scanlineLeft[i][1] = 0;
//            gPokenavStructPtr->scanlineLeft[i][0] = 0;
//        }
//    }
}

void ConditionGraph_InitResetScanline(void)
{
    gPokenavStructPtr->scanlineResetState = 0;
}

extern const struct ScanlineEffectParams gConditionGraphScanline;

bool8 ConditionGraph_ResetScanline(void)
{
    s32 i;
    struct ScanlineEffectParams params;

    switch (gPokenavStructPtr->scanlineResetState)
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
        gPokenavStructPtr->scanlineResetState++;
        return TRUE;
    case 1:
        params = gConditionGraphScanline;
        ScanlineEffect_SetParams(params);
        gPokenavStructPtr->scanlineResetState++;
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

    if (gPokenavStructPtr->needsDraw)
    {
        ConditionGraph_CalcRightHalf(gPokenavStructPtr->curPositions);
        ConditionGraph_CalcLeftHalf(gPokenavStructPtr->curPositions);
        for (i = 0; i < CONDITION_GRAPH_HEIGHT; i++)
        {
            gScanlineEffectRegBuffers[1][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 0] = gScanlineEffectRegBuffers[0][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 0] = (gPokenavStructPtr->scanlineRight[i][0] << 8) | (gPokenavStructPtr->scanlineRight[i][1]);
            gScanlineEffectRegBuffers[1][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 1] = gScanlineEffectRegBuffers[0][(i + (CONDITION_GRAPH_TOP_Y - 1)) * 2 + 1] = (gPokenavStructPtr->scanlineLeft[i][0] << 8) | (gPokenavStructPtr->scanlineLeft[i][1]);
        }
        gPokenavStructPtr->needsDraw = 0;
    }
}

void sub_80F5CDC(u8 a0)
{
    u16 i, r5;

    if (gPokenavStructPtr->needsDraw)
    {
        ConditionGraph_CalcRightHalf(gPokenavStructPtr->curPositions);
        ConditionGraph_CalcLeftHalf(gPokenavStructPtr->curPositions);
        r5 = 2 * ((CONDITION_GRAPH_TOP_Y - 1) - a0);
        for (i = 0; i < CONDITION_GRAPH_HEIGHT; i ++)
        {
            gScanlineEffectRegBuffers[1][r5 + 0] = gScanlineEffectRegBuffers[0][r5 + 0] = (gPokenavStructPtr->scanlineRight[i][0] << 8) | (gPokenavStructPtr->scanlineRight[i][1]);
            gScanlineEffectRegBuffers[1][r5 + 1] = gScanlineEffectRegBuffers[0][r5 + 1] = (gPokenavStructPtr->scanlineLeft[i][0] << 8) | (gPokenavStructPtr->scanlineLeft[i][1]);
            r5 += 2;
        }
        gPokenavStructPtr->needsDraw = 0;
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
    if (gPokenavStructPtr->unk876E == 0)
    {
        return 0;
    }
    if (gPokenavStructPtr->unk87C9 != 0 && gPokenavStructPtr->selectedIndexOffset == 0)
    {
        MoveListWindow(-1);
        sub_80F6074(-1);
        return 2;
    }
    gPokenavStructPtr->selectedIndexOffset--;
    if (gPokenavStructPtr->unk87C9 == 0 && gPokenavStructPtr->selectedIndexOffset < 0)
    {
        gPokenavStructPtr->selectedIndexOffset = gPokenavStructPtr->unk8772;
    }
    gPokenavStructPtr->unk876E = gPokenavStructPtr->windowTopIndex + gPokenavStructPtr->selectedIndexOffset;
    if (gPokenavStructPtr->unk876E > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->unk876E -= gPokenavStructPtr->unk8774 + 1;
    }
    return 1;
}

u8 PokenavList_MoveCursorDown(void)
{
    if (gPokenavStructPtr->unk876E == gPokenavStructPtr->unk8774)
    {
        return 0;
    }
    if (gPokenavStructPtr->unk87C9 != 0 && gPokenavStructPtr->selectedIndexOffset == 7)
    {
        MoveListWindow(1);
        sub_80F6074(1);
        return 2;
    }
    gPokenavStructPtr->selectedIndexOffset++;
    if (gPokenavStructPtr->unk87C9 == 0 && gPokenavStructPtr->selectedIndexOffset > gPokenavStructPtr->unk8772)
    {
        gPokenavStructPtr->selectedIndexOffset = 0;
    }
    gPokenavStructPtr->unk876E = gPokenavStructPtr->windowTopIndex + gPokenavStructPtr->selectedIndexOffset;
    if (gPokenavStructPtr->unk876E > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->unk876E -= gPokenavStructPtr->unk8774 + 1;
    }
    return 1;
}

u8 PokenavList_PageUp(void)
{
    s16 scroll;
    if (gPokenavStructPtr->windowTopIndex == 0 || gPokenavStructPtr->unk87C9 == 0)
    {
        return 0;
    }
    if (gPokenavStructPtr->windowTopIndex < 8)
    {
        scroll = -gPokenavStructPtr->windowTopIndex;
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
    if (gPokenavStructPtr->unk8772 == gPokenavStructPtr->unk8774 || gPokenavStructPtr->unk87C9 == 0)
    {
        return 0;
    }
    scroll = gPokenavStructPtr->unk8774 - gPokenavStructPtr->unk8772;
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
    gPokenavStructPtr->windowTopIndex += delta;
    if (gPokenavStructPtr->windowTopIndex > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->windowTopIndex -= gPokenavStructPtr->unk8774 + 1;
    }
    if (gPokenavStructPtr->windowTopIndex < 0)
    {
        gPokenavStructPtr->windowTopIndex += gPokenavStructPtr->unk8774 + 1;
    }
    gPokenavStructPtr->unk8772 += delta;
    if (gPokenavStructPtr->unk8772 > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->unk8772 -= gPokenavStructPtr->unk8774 + 1;
    }
    if (gPokenavStructPtr->unk8772 < 0)
    {
        gPokenavStructPtr->unk8772 += gPokenavStructPtr->unk8774 + 1;
    }
    gPokenavStructPtr->unk876E += delta;
    if (gPokenavStructPtr->unk876E > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->unk876E -= gPokenavStructPtr->unk8774 + 1;
    }
    if (gPokenavStructPtr->unk876E < 0)
    {
        gPokenavStructPtr->unk876E += gPokenavStructPtr->unk8774 + 1;
    }
}

void sub_80F6134(void)
{
    if (gPokenavStructPtr->unk87C9 != 0)
    {
        if (gPokenavStructPtr->currIndex < gPokenavStructPtr->unk8774 - 7)
        {
            gPokenavStructPtr->selectedIndexOffset = 0;
            gPokenavStructPtr->windowTopIndex = gPokenavStructPtr->currIndex;
            gPokenavStructPtr->unk876E = gPokenavStructPtr->currIndex;
            gPokenavStructPtr->unk8772 = gPokenavStructPtr->windowTopIndex + 7;
            if (gPokenavStructPtr->unk8772 > gPokenavStructPtr->unk8774)
            {
                gPokenavStructPtr->unk8772 -= gPokenavStructPtr->unk8774 + 1;
            }
        }
        else
        {
            gPokenavStructPtr->windowTopIndex = gPokenavStructPtr->unk8774 - 7;
            gPokenavStructPtr->unk8772 = gPokenavStructPtr->unk8774;
            gPokenavStructPtr->unk876E = gPokenavStructPtr->currIndex;
            gPokenavStructPtr->selectedIndexOffset = 7 - (gPokenavStructPtr->unk8774 -  gPokenavStructPtr->unk876E);
        }
    }
    else
    {
        gPokenavStructPtr->selectedIndexOffset = gPokenavStructPtr->currIndex;
        gPokenavStructPtr->unk876E = gPokenavStructPtr->currIndex;
    }
}

void sub_80F6208(void)
{
    gPokenavStructPtr->boxId = 0;
    gPokenavStructPtr->monId = 0;
    gPokenavStructPtr->hasAnyRibbons = 0xFF;
    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (sub_80F6250())
            ;
    }
}

bool8 sub_80F6250(void)
{
    u16 i;

    if (gPokenavStructPtr->hasAnyRibbons != -1)
        return FALSE;

    switch (gPokenavStructPtr->boxId)
    {
    default:
        for (i = 0; i < 10; i++)
        {
            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavStructPtr->boxId + 0][gPokenavStructPtr->monId], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavStructPtr->hasAnyRibbons = 1;
                return FALSE;
            }
            if (GetBoxMonData(&gPokemonStorage.boxes[gPokenavStructPtr->boxId + 7][gPokenavStructPtr->monId], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavStructPtr->hasAnyRibbons = 1;
                return FALSE;
            }
            if (++gPokenavStructPtr->monId >= IN_BOX_COUNT)
            {
                gPokenavStructPtr->monId = 0;
                if (++gPokenavStructPtr->boxId >= 7)
                {
                    break;
                }
            }
        }
        break;
    case 8:
        return FALSE;
    case 7:
        gPokenavStructPtr->hasAnyRibbons = 0;
        for (i = 0; i < PARTY_SIZE; i++)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_RIBBON_COUNT) != 0)
            {
                gPokenavStructPtr->hasAnyRibbons = 1;
                break;
            }
        }
        gPokenavStructPtr->boxId++;
        return FALSE;
    }
    return TRUE;
}

void sub_80F638C(void)
{
    gPokenavStructPtr->boxId = 0;
    gPokenavStructPtr->monId = 0;
    sub_80F492C();
    if (gPokenavStructPtr->unk6DAC == 0)
    {
        while (sub_80F63D0())
            ;
    }
}

bool8 sub_80F63D0(void)
{
    struct UnkUsePokeblockSub item;
    u8 ribbonCount;
    u16 i;

    switch (gPokenavStructPtr->boxId)
    {
    default:
        item.unk3_14 = 1;
        for (i = 0; i < 15; i++)
        {
            ribbonCount = GetBoxMonData(&gPokemonStorage.boxes[gPokenavStructPtr->boxId][gPokenavStructPtr->monId + 0], MON_DATA_RIBBON_COUNT);
            if (ribbonCount != 0)
            {
                item.boxId = gPokenavStructPtr->boxId;
                item.monId = gPokenavStructPtr->monId;
                item.unk0 = ribbonCount;
                InsertMonListItem(&item);
            }
            if (++gPokenavStructPtr->monId == IN_BOX_COUNT)
            {
                gPokenavStructPtr->monId = 0;
                if (++gPokenavStructPtr->boxId == TOTAL_BOXES_COUNT)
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
                item.unk0 = ribbonCount;
                InsertMonListItem(&item);
            }
        }
        sub_80F49F4();
        gPokenavStructPtr->boxId++;
        return FALSE;
    }
    return TRUE;
}

u8 * CopyConditionMonNameGender(u8 * str, u16 listId, u8 sp4)
{
    u8 * dest = str;
    u8 boxId = gPokenavStructPtr->monData[listId].boxId;
    u8 monId = gPokenavStructPtr->monData[listId].monId;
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
            dest = AlignInt1InMenuWindow(dest, gPokenavStructPtr->monData[listId].unk0, 0x80, 0x01);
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

extern const u16 gUnknown_083E499C[];

void GetMonRibbons(void)
{
    u8 ribbonId;
    u32 ribbonFlags;
    u16 i, j;
    u8 numRibbons;
    u8 r0;

    CopyConditionMonNameGender(gPokenavStructPtr->nameText[0], gPokenavStructPtr->unk876E, 0);
    ConditionGraphDrawMonPic(gPokenavStructPtr->unk876E, 0);
    gPokenavStructPtr->currIndex = gPokenavStructPtr->unk876E;
    gPokenavStructPtr->unkBC8E = 0;
    ribbonId = 0;
    ribbonFlags = GetBoxOrPartyMonData(gPokenavStructPtr->monData[gPokenavStructPtr->unk876E].boxId, gPokenavStructPtr->monData[gPokenavStructPtr->unk876E].monId, MON_DATA_RIBBONS, NULL);
    gPokenavStructPtr->numGiftRibbons = 0;
    for (i = 0; i < 17; i++)
    {
        switch (gUnknown_083E499C[i])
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
            gPokenavStructPtr->unkBC4C[gPokenavStructPtr->unkBC8E++] = ribbonId + j;
        if (numRibbons && ribbonId > EFFORT_RIBBON)
            gPokenavStructPtr->numGiftRibbons++;
        ribbonId += r0;
    }
    if (gPokenavStructPtr->unkBC8E != gPokenavStructPtr->numGiftRibbons)
    {
        gPokenavStructPtr->unkBC90 = 0;
        gPokenavStructPtr->unkBC91 = 0;
    }
    else
    {
        gPokenavStructPtr->unkBC90 = 0;
        gPokenavStructPtr->unkBC91 = GIFT_RIBBON_ROW;
    }
    numRibbons = gPokenavStructPtr->unkBC8E - gPokenavStructPtr->numGiftRibbons;
    for (i = 0; i < GIFT_RIBBON_ROW; i++)
    {
        if (numRibbons > RIBBONS_PER_ROW - 1)
        {
            gPokenavStructPtr->unkBC96[i] = RIBBONS_PER_ROW;
            numRibbons -= RIBBONS_PER_ROW;
        }
        else
        {
            gPokenavStructPtr->unkBC96[i] = numRibbons;
            numRibbons = 0;
        }
    }
    gPokenavStructPtr->unkBC96[i] = gPokenavStructPtr->numGiftRibbons;
}

u8 sub_80F68E8(void)
{
    s8 r5 = gPokenavStructPtr->unkBC90;
    s8 r4 = gPokenavStructPtr->unkBC91;
    s8 r12 = 1;
    do
    {
        if (JOY_REPEAT(DPAD_UP) && r4 > 0)
        {
            while (r4 > 0)
            {
                r4--;
                if (gPokenavStructPtr->unkBC96[r4] != 0)
                    break;
            }
            if (gPokenavStructPtr->unkBC96[r4] != 0)
            {
                if (r5 >= gPokenavStructPtr->unkBC96[r4])
                    r5 = gPokenavStructPtr->unkBC96[r4] - 1;
                break;
            }
            r4 = gPokenavStructPtr->unkBC91;
        }
        if (JOY_REPEAT(DPAD_DOWN) && r4 < GIFT_RIBBON_ROW)
        {
            while (r4 < GIFT_RIBBON_ROW)
            {
                r4++;
                if (gPokenavStructPtr->unkBC96[r4] != 0)
                    break;
            }
            if (gPokenavStructPtr->unkBC96[r4] != 0)
            {
                if (r5 >= gPokenavStructPtr->unkBC96[r4])
                    r5 = gPokenavStructPtr->unkBC96[r4] - 1;
                break;
            }
            r4 = gPokenavStructPtr->unkBC91;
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
            if (r5 < gPokenavStructPtr->unkBC96[r4] - 1)
            {
                r5++;
                break;
            }
        }
        r12 = 0;
    } while (0);
    if (r12)
    {
        if (r5 != gPokenavStructPtr->unkBC90 || r4 != gPokenavStructPtr->unkBC91)
        {
            gPokenavStructPtr->unkBC90 = r5;
            gPokenavStructPtr->unkBC91 = r4;
        }
        else
            r12 = 0;
    }
    return r12;
}

void sub_80F6A4C(s8 a0)
{
    gPokenavStructPtr->unk876E += a0;
    if (gPokenavStructPtr->unk876E < 0)
    {
        gPokenavStructPtr->unk876E = gPokenavStructPtr->unk8774;
    }
    if (gPokenavStructPtr->unk876E > gPokenavStructPtr->unk8774)
    {
        gPokenavStructPtr->unk876E = 0;
    }
    gPokenavStructPtr->unkBC94 = a0;
    gPokenavStructPtr->currIndex = gPokenavStructPtr->unk876E;
    REG_WININ = WININ_WIN0_BG0 | WININ_WIN0_BG1 | WININ_WIN0_BG2 | WININ_WIN0_OBJ | WININ_WIN0_CLR | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_ALL | WINOUT_WINOBJ_ALL;
    REG_WIN0H = WIN_RANGE(88, DISPLAY_WIDTH);
    REG_WIN0V = WIN_RANGE(32, 96);
    gPokenavStructPtr->helperState = 0;
}

bool8 sub_80F6AF0(void)
{
    switch (gPokenavStructPtr->helperState)
    {
    case 0:
        if (!MoveConditionMonOffscreen())
        {
            gPokenavStructPtr->helperState++;
        }
        break;
    case 1:
        REG_DISPCNT |= DISPCNT_WIN0_ON;
        sub_80F1480();
        GetMonRibbons();
        gPokenavStructPtr->helperState++;
        break;
    case 2:
        DrawMonRibbonIcons();
        gPokenavStructPtr->helperState++;
        break;
    case 3:
        sub_80F13FC();
        gPokenavStructPtr->helperState++;
        break;
    case 4:
        ConditionGraphDrawMonPic(gPokenavStructPtr->unk876E, 0);
        gPokenavStructPtr->helperState++;
        break;
    case 5:
        sub_80F2E18(0);
        gPokenavStructPtr->helperState++;
        break;
    case 6:
        if (!MoveConditionMonOnscreen())
        {
            sub_80F1438();
            REG_DISPCNT &= ~DISPCNT_WIN0_ON;
            gPokenavStructPtr->helperState++;
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    return TRUE;
}
