#include "global.h"
#include "fieldmap.h"
#include "main.h"
#include "menu.h"
#include "palette.h"
#include "region_map.h"
#include "sprite.h"
#include "strings.h"
#include "text.h"
#include "ewram.h"
#include "constants/rgb.h"

/*
 *  This is the type of map shown when interacting with the metatiles for
 *  a wall-mounted Region Map (on the wall of the Pokemon Centers near the PC)
 *  It does not zoom, and pressing A or B closes the map
 *
 *  For the region map in the pokenav, see pokenav.c
 *  For the region map in the pokedex, see pokedex_area_screen.c
 *  For the fly map, and utility functions all of the maps use, see region_map.c
 */

enum {
    TAG_PLAYER_ICON,
    TAG_CURSOR,
};

static void MCB2_InitRegionMapRegisters(void);
static void VBCB_FieldUpdateRegionMap(void);
static void MCB2_FieldUpdateRegionMap(void);
static void FieldUpdateRegionMap(void);
static void PrintRegionMapSecName(void);

void FieldInitRegionMap(MainCallback callback)
{
    SetVBlankCallback(NULL);
    eRegionMapState.shared.fieldMapState = 0;
    eRegionMapState.callback = callback;
    SetMainCallback2(MCB2_InitRegionMapRegisters);
}

static void MCB2_InitRegionMapRegisters(void)
{
    REG_DISPCNT = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    ResetSpriteData();
    FreeAllSpritePalettes();
    InitRegionMap(&eRegionMapState.regionMap, FALSE);
    CreateRegionMapPlayerIcon(TAG_PLAYER_ICON, TAG_PLAYER_ICON);
    CreateRegionMapCursor(TAG_CURSOR, TAG_CURSOR);
    Text_LoadWindowTemplate(&gMenuWindowTemplateBg0);
    InitMenuWindow(&gMenuWindowTemplateBg0);
    Menu_EraseScreen();
    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_16COLOR | BGCNT_TXT256x256;
    Menu_DrawStdWindowFrame(21, 0, 29, 3);
    MenuPrint_Centered(gText_Hoenn, 0x16, 1, 0x38);
    Menu_DrawStdWindowFrame(16, 16, 29, 19);
    PrintRegionMapSecName();
    SetMainCallback2(MCB2_FieldUpdateRegionMap);
    SetVBlankCallback(VBCB_FieldUpdateRegionMap);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
}

static void VBCB_FieldUpdateRegionMap(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MCB2_FieldUpdateRegionMap(void)
{
    FieldUpdateRegionMap();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void FieldUpdateRegionMap(void)
{
    switch (eRegionMapState.shared.fieldMapState)
    {
        case 0:
            REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
            eRegionMapState.shared.fieldMapState++;
            break;
        case 1:
            if (!gPaletteFade.active)
                eRegionMapState.shared.fieldMapState++;
            break;
        case 2:
            switch (DoRegionMapInputCallback())
            {
                case MAP_INPUT_MOVE_END:
                    PrintRegionMapSecName();
                    break;
                case MAP_INPUT_A_BUTTON:
                case MAP_INPUT_B_BUTTON:
                    eRegionMapState.shared.fieldMapState++;
            }
            break;
        case 3:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            eRegionMapState.shared.fieldMapState++;
            break;
        case 4:
            if (!gPaletteFade.active)
            {
                FreeRegionMapIconResources();
                SetMainCallback2(eRegionMapState.callback);
            }
            break;
    }
}

static void PrintRegionMapSecName(void)
{
    Menu_BlankWindowRect(17, 17, 28, 18);
    if (eRegionMapState.regionMap.mapSecType != MAPSECTYPE_NONE)
        Menu_PrintText(eRegionMapState.regionMap.mapSecName, 17, 17);
}
