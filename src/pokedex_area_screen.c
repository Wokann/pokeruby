#include "global.h"
#include "event_data.h"
#include "ewram.h"
#include "gametypes.h"
#include "graphics.h"
#include "main.h"
#include "overworld.h"
#include "palette.h"
#include "pokedex_area_screen.h"
#include "region_map.h"
#include "roamer.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "trig.h"
#include "wild_encounter.h"
#include "constants/maps.h"
#include "constants/region_map_sections.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

// There are two types of indicators for the area screen to show where a Pokémon can occur:
// - Area glows, which highlight any of the maps in MAP_GROUP_TOWNS_AND_ROUTES that have the species.
//   These are a tilemap with colored rectangular areas that blends in and out. The positions of the
//   rectangles is determined by the positions of the matching MAPSEC values on the region map layout.
// - Area markers, which highlight any of the maps in MAP_GROUP_DUNGEONS or MAP_GROUP_SPECIAL_AREA that
//   have the species. These are circular sprites that flash twice. The positions of the sprites is
//   determined by the data for the corresponding MAPSEC in gRegionMapEntries.

// Only maps in the following map groups have their encounters considered for the area screen
#define MAP_GROUP_TOWNS_AND_ROUTES MAP_GROUP(MAP_PETALBURG_CITY)
#define MAP_GROUP_DUNGEONS MAP_GROUP(MAP_METEOR_FALLS_1F_1R)
#define MAP_GROUP_SPECIAL_AREA MAP_GROUP(MAP_SAFARI_ZONE_NORTHWEST)

#define AREA_SCREEN_WIDTH 32
#define AREA_SCREEN_HEIGHT 20

#define GLOW_FULL      0xFFFF
#define GLOW_EDGE_R    (1 << 0)
#define GLOW_EDGE_L    (1 << 1)
#define GLOW_EDGE_B    (1 << 2)
#define GLOW_EDGE_T    (1 << 3)
#define GLOW_CORNER_TL (1 << 4)
#define GLOW_CORNER_BL (1 << 5)
#define GLOW_CORNER_TR (1 << 6)
#define GLOW_CORNER_BR (1 << 7)

#define GLOW_PALETTE 0

#define TAG_AREA_MARKER 2
#define TAG_AREA_UNKNOWN 3

#define MAX_AREA_HIGHLIGHTS 64 // Maximum number of rectangular route highlights
#define MAX_AREA_MARKERS 32 // Maximum number of circular spot highlights

struct OverworldArea
{
    u8 mapGroup;
    u8 mapNum;
    mapsec_u16_t regionMapSectionId;
};

struct PokedexAreaScreenEwramStruct
{
    /*0x000*/ void (*callback)(void);
    /*0x004*/ MainCallback prev;
    /*0x008*/ MainCallback next;
    /*0x00C*/ u16 state;
    /*0x00E*/ u16 species;
    /*0x010*/ struct OverworldArea overworldAreasWithMons[MAX_AREA_HIGHLIGHTS];
    /*0x110*/ u16 numOverworldAreas;
    /*0x112*/ u16 numSpecialAreas;
    /*0x114*/ u16 drawAreaGlowState;
    /*0x116*/ u16 areaGlowTilemap[AREA_SCREEN_WIDTH * AREA_SCREEN_HEIGHT];
    /*0x616*/ u16 markerTimer;
    /*0x618*/ u16 glowTimer;
    /*0x61A*/ u16 areaShadeBldArgLo;
    /*0x61C*/ u16 areaShadeBldArgHi;
    /*0x61E*/ bool8 showingMarkers;
    /*0x61F*/ u8 markerFlashCounter;
    /*0x620*/ mapsec_u16_t specialAreaRegionMapSectionIds[MAX_AREA_MARKERS];
    /*0x660*/ struct Sprite *areaMarkerSprites[MAX_AREA_MARKERS];
    /*0x6E0*/ u16 numAreaMarkerSprites;
    /*0x6E4*/ u8 *screenSwitchState;
    /*0x6E8*/ struct RegionMap regionMap;
    /*0xF68*/ u8 charBuffer[64];
    /*0xFA8*/ struct Sprite *areaUnknownSprites[3];
    /*0xFB4*/ u8 areaUnknownGraphicsBuffer[0x600];
};

#define ePokedexAreaScreen (*(struct PokedexAreaScreenEwramStruct *)gSharedMem)

EWRAM_DATA u16 gPokedexAreaGlowIndex = 0;
EWRAM_DATA u16 gPokedexAreaGlowX = 0;
EWRAM_DATA u16 gPokedexAreaGlowY = 0;
EWRAM_DATA u16 gPokedexAreaGlowTilemapIndex = 0;
EWRAM_DATA u16 gPokedexAreaGlowEdgeFlags = 0;
EWRAM_DATA u16 gPokedexAreaGlowCornerFlags = 0;

static void CB2_InitPokedexAreaScreen(void);
static void VBlankCB_PokedexAreaScreen(void);
static void MainCB_PokedexAreaScreen(void);
static void SetPokedexAreaScreenCallback(void (*func)(void));
static void ResetDrawAreaGlowState(void);
static bool8 DrawAreaGlow(void);
static void FindMapsWithMon(u16 species);
static void BuildAreaGlowTilemap(void);
static void SetAreaHasMon(u16 mapGroup, u16 mapNum);
static void SetSpecialMapHasMon(u16 mapGroup, u16 mapNum);
static bool8 MapHasSpecies(const struct WildPokemonHeader *info, u16 species);
static bool8 MonListHasSpecies(const struct WildPokemonInfo *info, u16 species, u16 size);
static void StartAreaGlow(void);
static void DoAreaGlow(void);
static void PokedexAreaScreen_WaitFade(void);
static void PokedexAreaScreen_WaitButton(void);
static void PokedexAreaScreen_GoBack(void);
static void PokedexAreaScreen_GoNext(void);
static void Task_ShowPokedexAreaScreen(u8 taskId);
static void CreateAreaMarkerSprites(void);
static void LoadAreaUnknownGraphics(void);
static void CreateAreaUnknownSprites(void);
static void Task_HandlePokedexAreaScreenInput(u8 taskId);
static void DestroyAreaScreenSprites(void);

static const u16 sAreaGlow_Pal[] = INCGFX_U16("graphics/pokedex/area_glow.png", ".gbapal");
static const u32 sAreaGlow_Gfx[] = INCGFX_U32("graphics/pokedex/area_glow.png", ".4bpp.lz");

static const u16 sSpeciesHiddenFromAreaScreen[] = { SPECIES_WYNAUT };

static const u16 sFeebasData[][3] =
{
    {SPECIES_FEEBAS, MAP_GROUP(MAP_ROUTE119), MAP_NUM(MAP_ROUTE119)},
    {NUM_SPECIES}
};

static const mapsec_u16_t sLandmarkData[][2] =
{
    {MAPSEC_SKY_PILLAR,       FLAG_LANDMARK_SKY_PILLAR},
    {MAPSEC_SEAFLOOR_CAVERN,  FLAG_LANDMARK_SEAFLOOR_CAVERN},
    {MAPSEC_NONE}
};

static struct PokedexAreaScreenEwramStruct *const sPokedexAreaScreen = &ePokedexAreaScreen;

static const u8 sAreaMarkerTiles[];
static const struct SpriteSheet sAreaMarkerSpriteSheet =
{
    .data = sAreaMarkerTiles, .size = 0x80, .tag = TAG_AREA_MARKER
};

static const u16 sAreaMarkerPalette[];
static const struct SpritePalette sAreaMarkerSpritePalette =
{
    .data = sAreaMarkerPalette, .tag = TAG_AREA_MARKER
};

static const struct OamData sAreaMarkerOamData =
{
    .shape = SPRITE_SHAPE(16x16),
    .size = SPRITE_SIZE(16x16),
    .priority = 1
};

static const struct SpriteTemplate sAreaMarkerSpriteTemplate =
{
    .tileTag = TAG_AREA_MARKER,
    .paletteTag = TAG_AREA_MARKER,
    .oam = &sAreaMarkerOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const u16 sAreaMarkerPalette[] = INCGFX_U16("graphics/pokedex/area_marker.png", ".gbapal");
static const u8 sAreaMarkerTiles[] = INCGFX_U8("graphics/pokedex/area_marker.png", ".4bpp");

static const struct SpritePalette sAreaUnknownSpritePalette =
{
    .data = gPokedexAreaScreenAreaUnknown_Pal, .tag = TAG_AREA_UNKNOWN
};

void ShowPokedexAreaScreenWithCallbacks(u16 species, MainCallback prev, MainCallback next)
{
    sPokedexAreaScreen->prev = prev;
    sPokedexAreaScreen->next = next;
    sPokedexAreaScreen->species = species;
    SetMainCallback2(CB2_InitPokedexAreaScreen);
}

static void CB2_InitPokedexAreaScreen(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_BG1_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        ResetPaletteFade();
        ResetSpriteData();
        ResetTasks();
        FreeSpriteTileRanges();
        FreeAllSpritePalettes();
        REG_BG0HOFS = 0;
        REG_BG0VOFS = -8;
        REG_BG2VOFS = 0;
        REG_BG2HOFS = 0;
        REG_BG3HOFS = 0;
        REG_BG3VOFS = 0;
        break;
    case 1:
        InitRegionMap(&sPokedexAreaScreen->regionMap, FALSE);
        StringFill(sPokedexAreaScreen->charBuffer, CHAR_SPACE, 16);
        break;
    case 2:
        ResetDrawAreaGlowState();
        break;
    case 3:
        if (DrawAreaGlow())
            return;
        break;
    case 4:
        CreateRegionMapPlayerIcon(1, 1);
        PokedexAreaScreen_UpdateRegionMapVariablesAndVideoRegs(0, -8);
        SetVBlankCallback(VBlankCB_PokedexAreaScreen);
        break;
    case 5:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 16, 0, RGB_BLACK);
        break;
    case 6:
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        StartAreaGlow();
        REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        break;
    case 7:
        SetPokedexAreaScreenCallback(PokedexAreaScreen_WaitFade);
        SetMainCallback2(MainCB_PokedexAreaScreen);
        return;
    }
    gMain.state++;
}

static void VBlankCB_PokedexAreaScreen(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void MainCB_PokedexAreaScreen(void)
{
    sPokedexAreaScreen->callback();
    DoAreaGlow();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void SetPokedexAreaScreenCallback(void (*func)(void))
{
    sPokedexAreaScreen->callback = func;
    sPokedexAreaScreen->state = 0;
}

static void ResetDrawAreaGlowState(void)
{
    sPokedexAreaScreen->drawAreaGlowState = 0;
}

static bool8 DrawAreaGlow(void)
{
    switch (sPokedexAreaScreen->drawAreaGlowState)
    {
    case 0:
        FindMapsWithMon(sPokedexAreaScreen->species);
        break;
    case 1:
        BuildAreaGlowTilemap();
        break;
    case 2:
        LZ77UnCompVram(sAreaGlow_Gfx, BG_CHAR_ADDR(3));
        break;
    case 3:
        DmaCopy16(3, sPokedexAreaScreen->areaGlowTilemap, BG_SCREEN_ADDR(30), sizeof(sPokedexAreaScreen->areaGlowTilemap));
        break;
    case 4:
        LoadPalette(sAreaGlow_Pal, BG_PLTT_ID(GLOW_PALETTE), sizeof(sAreaGlow_Pal));
        break;
    case 5:
        REG_BG0CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(30) | BGCNT_TXT256x256;
        sPokedexAreaScreen->drawAreaGlowState++;
        return FALSE;
    default:
        return FALSE;
    }

    sPokedexAreaScreen->drawAreaGlowState++;
    return TRUE;
}

static void FindMapsWithMon(u16 species)
{
    u16 i;
    struct Roamer *roamer;

    if (species != ROAMER_SPECIES)
    {
        sPokedexAreaScreen->numOverworldAreas = 0;
        sPokedexAreaScreen->numSpecialAreas = 0;

        // Check if this species should be hidden from the area map.
        // This only applies to Wynaut, to hide the encounters on Mirage Island.
        for (i = 0; i < ARRAY_COUNT(sSpeciesHiddenFromAreaScreen); i++)
        {
            if (sSpeciesHiddenFromAreaScreen[i] == species)
                return;
        }

        // Add Pokémon with special encounter circumstances (i.e. not listed
        // in the regular wild encounter table) to the area map.
        // This only applies to Feebas on Route 119, but it was clearly set
        // up to allow handling others.
        for (i = 0; sFeebasData[i][0] != NUM_SPECIES; i++)
        {
            if (species == sFeebasData[i][0])
            {
                switch (sFeebasData[i][1])
                {
                case MAP_GROUP_TOWNS_AND_ROUTES:
                    SetAreaHasMon(sFeebasData[i][1], sFeebasData[i][2]);
                    break;
                case MAP_GROUP_DUNGEONS:
                case MAP_GROUP_SPECIAL_AREA:
                    SetSpecialMapHasMon(sFeebasData[i][1], sFeebasData[i][2]);
                    break;
                }
            }
        }

        // Add regular species to the area map
        for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
        {
            if (MapHasSpecies(&gWildMonHeaders[i], species))
            {
                switch (gWildMonHeaders[i].mapGroup)
                {
                case MAP_GROUP_TOWNS_AND_ROUTES:
                    SetAreaHasMon(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum);
                    break;
                case MAP_GROUP_DUNGEONS:
                case MAP_GROUP_SPECIAL_AREA:
                    SetSpecialMapHasMon(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum);
                    break;
                }
            }
        }
    }
    else
    {
        // This is the roamer's species, show where the roamer is currently
        sPokedexAreaScreen->numSpecialAreas = 0;
        roamer = &gSaveBlock1.roamer;
        if (roamer->active)
        {
            GetRoamerLocation(&sPokedexAreaScreen->overworldAreasWithMons[0].mapGroup, &sPokedexAreaScreen->overworldAreasWithMons[0].mapNum);
            sPokedexAreaScreen->overworldAreasWithMons[0].regionMapSectionId = Overworld_GetMapHeaderByGroupAndId(sPokedexAreaScreen->overworldAreasWithMons[0].mapGroup, sPokedexAreaScreen->overworldAreasWithMons[0].mapNum)->regionMapSectionId;
            sPokedexAreaScreen->numOverworldAreas = 1;
        }
        else
        {
            sPokedexAreaScreen->numOverworldAreas = 0;
        }
    }
}

static void SetAreaHasMon(u16 mapGroup, u16 mapNum)
{
    if (sPokedexAreaScreen->numOverworldAreas < MAX_AREA_HIGHLIGHTS)
    {
        sPokedexAreaScreen->overworldAreasWithMons[sPokedexAreaScreen->numOverworldAreas].mapGroup = mapGroup;
        sPokedexAreaScreen->overworldAreasWithMons[sPokedexAreaScreen->numOverworldAreas].mapNum = mapNum;
        sPokedexAreaScreen->overworldAreasWithMons[sPokedexAreaScreen->numOverworldAreas].regionMapSectionId = CorrectSpecialMapSecId(Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum)->regionMapSectionId);
        sPokedexAreaScreen->numOverworldAreas++;
    }
}

static void SetSpecialMapHasMon(u16 mapGroup, u16 mapNum)
{
    const struct MapHeader *mapHeader;
    u16 i;

    if (sPokedexAreaScreen->numSpecialAreas < MAX_AREA_MARKERS)
    {
        mapHeader = Overworld_GetMapHeaderByGroupAndId(mapGroup, mapNum);
        if (mapHeader->regionMapSectionId < MAPSEC_NONE)
        {
            // Don't highlight the area if it's an undiscovered landmark (e.g. Sky Pillar)
            for (i = 0; sLandmarkData[i][0] != MAPSEC_NONE; i++)
            {
                if (mapHeader->regionMapSectionId == sLandmarkData[i][0] && !FlagGet(sLandmarkData[i][1]))
                    return;
            }

            // Check if this special area is already being tracked
            for (i = 0; i < sPokedexAreaScreen->numSpecialAreas; i++)
            {
                if (sPokedexAreaScreen->specialAreaRegionMapSectionIds[i] == mapHeader->regionMapSectionId)
                    break;
            }

            if (i == sPokedexAreaScreen->numSpecialAreas)
            {
                // New special area
                sPokedexAreaScreen->specialAreaRegionMapSectionIds[i] = mapHeader->regionMapSectionId;
                sPokedexAreaScreen->numSpecialAreas++;
            }
        }
    }
}

static bool8 MapHasSpecies(const struct WildPokemonHeader *info, u16 species)
{
    if (MonListHasSpecies(info->landMonsInfo, species, NUM_LAND_MONS_ENCOUNTER_SLOTS))
        return TRUE;
    if (MonListHasSpecies(info->waterMonsInfo, species, NUM_WATER_MONS_ENCOUNTER_SLOTS))
        return TRUE;
// When searching the fishing encounters, this incorrectly uses the size of the land encounters.
// As a result it's reading out of bounds of the fishing encounters tables.
#ifdef BUGFIX
    if (MonListHasSpecies(info->fishingMonsInfo, species, NUM_FISHING_MONS_ENCOUNTER_SLOTS))
#else
    if (MonListHasSpecies(info->fishingMonsInfo, species, NUM_LAND_MONS_ENCOUNTER_SLOTS))
#endif
        return TRUE;
    if (MonListHasSpecies(info->rockSmashMonsInfo, species, NUM_ROCK_SMASH_MONS_ENCOUNTER_SLOTS))
        return TRUE;
    return FALSE;
}

static bool8 MonListHasSpecies(const struct WildPokemonInfo *info, u16 species, u16 size)
{
    u16 i;
    if (info != NULL)
    {
        for (i = 0; i < size; i++)
        {
            if (info->wildPokemon[i].species == species)
                return TRUE;
        }
    }
    return FALSE;
}

static void BuildAreaGlowTilemap(void)
{
    u32 cornerTileOffset;

    // Reset tilemap
    for (gPokedexAreaGlowIndex = 0; gPokedexAreaGlowIndex < ARRAY_COUNT(sPokedexAreaScreen->areaGlowTilemap); gPokedexAreaGlowIndex++)
        sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] = 0;

    // For each area with this species, scan the region map layout and find any locations that have a matching mapsec.
    // Add a "full glow" indicator for these matching spaces.
    for (gPokedexAreaGlowIndex = 0; gPokedexAreaGlowIndex < sPokedexAreaScreen->numOverworldAreas; gPokedexAreaGlowIndex++)
    {
        gPokedexAreaGlowTilemapIndex = 0;
        for (gPokedexAreaGlowY = 0; gPokedexAreaGlowY < AREA_SCREEN_HEIGHT; gPokedexAreaGlowY++)
        {
            for (gPokedexAreaGlowX = 0; gPokedexAreaGlowX < AREA_SCREEN_WIDTH; gPokedexAreaGlowX++)
            {
                if (GetRegionMapSecIdAt(gPokedexAreaGlowX, gPokedexAreaGlowY) == sPokedexAreaScreen->overworldAreasWithMons[gPokedexAreaGlowIndex].regionMapSectionId)
                {
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex] = GLOW_FULL;
                }
                gPokedexAreaGlowTilemapIndex++;
            }
        }
    }

    // Scan the tilemap. For every "full glow" indicator added above, fill in its edges and corners.
    gPokedexAreaGlowTilemapIndex = 0;
    for (gPokedexAreaGlowY = 0; gPokedexAreaGlowY < AREA_SCREEN_HEIGHT; gPokedexAreaGlowY++)
    {
        for (gPokedexAreaGlowX = 0; gPokedexAreaGlowX < AREA_SCREEN_WIDTH; gPokedexAreaGlowX++)
        {
            if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex] == GLOW_FULL)
            {
                // The "tile != GLOW_FULL" check is pointless in all of these conditionals,
                // since there's no harm in OR'ing 0xFFFF with anything else.

                // Edges
                if (gPokedexAreaGlowX != 0 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - 1] |= GLOW_EDGE_L;
                if (gPokedexAreaGlowX != AREA_SCREEN_WIDTH - 1 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + 1] |= GLOW_EDGE_R;
                if (gPokedexAreaGlowY != 0 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - AREA_SCREEN_WIDTH] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - AREA_SCREEN_WIDTH] |= GLOW_EDGE_T;
                if (gPokedexAreaGlowY != AREA_SCREEN_HEIGHT - 1 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + AREA_SCREEN_WIDTH] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + AREA_SCREEN_WIDTH] |= GLOW_EDGE_B;

                // Corners
                if (gPokedexAreaGlowX != 0 && gPokedexAreaGlowY != 0 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - AREA_SCREEN_WIDTH - 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - AREA_SCREEN_WIDTH - 1] |= GLOW_CORNER_TL;
                if (gPokedexAreaGlowX != AREA_SCREEN_WIDTH - 1 && gPokedexAreaGlowY != 0 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - AREA_SCREEN_WIDTH + 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex - AREA_SCREEN_WIDTH + 1] |= GLOW_CORNER_TR;
                if (gPokedexAreaGlowX != 0 && gPokedexAreaGlowY != AREA_SCREEN_HEIGHT - 1 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + AREA_SCREEN_WIDTH - 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + AREA_SCREEN_WIDTH - 1] |= GLOW_CORNER_BL;
                if (gPokedexAreaGlowX != AREA_SCREEN_WIDTH - 1 && gPokedexAreaGlowY != AREA_SCREEN_HEIGHT - 1 && sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + AREA_SCREEN_WIDTH + 1] != GLOW_FULL)
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowTilemapIndex + AREA_SCREEN_WIDTH + 1] |= GLOW_CORNER_BR;
            }
            gPokedexAreaGlowTilemapIndex++;
        }
    }

    // Scan the tilemap again. Replace the "full tile" indicators with the actual tile id,
    // and remove corner flags when they're overlapped by an edge.
    gPokedexAreaGlowIndex = 0;
    while (gPokedexAreaGlowIndex < ARRAY_COUNT(sPokedexAreaScreen->areaGlowTilemap))
    {
        u16 *tileIndex;

        if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] == GLOW_FULL)
            sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] = 0x10;
        else if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] != 0)
        {
            // Get rid of overlapping flags.
            if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] & GLOW_EDGE_L)
                sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] &= (u16)~(GLOW_CORNER_TL | GLOW_CORNER_BL);
            if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] & GLOW_EDGE_R)
                sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] &= (u16)~(GLOW_CORNER_TR | GLOW_CORNER_BR);
            if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] & GLOW_EDGE_T)
                sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] &= (u16)~(GLOW_CORNER_TR | GLOW_CORNER_TL);
            if (sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] & GLOW_EDGE_B)
                sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] &= (u16)~(GLOW_CORNER_BR | GLOW_CORNER_BL);

            // Assign tile id
            gPokedexAreaGlowEdgeFlags = sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] & (GLOW_EDGE_R | GLOW_EDGE_L | GLOW_EDGE_B | GLOW_EDGE_T);
            tileIndex = &gPokedexAreaGlowIndex;
            gPokedexAreaGlowCornerFlags = sPokedexAreaScreen->areaGlowTilemap[*tileIndex] & (GLOW_CORNER_TL | GLOW_CORNER_BL | GLOW_CORNER_TR | GLOW_CORNER_BR);
            if (gPokedexAreaGlowCornerFlags)
            {
                sPokedexAreaScreen->areaGlowTilemap[*tileIndex] &= (GLOW_EDGE_R | GLOW_EDGE_L | GLOW_EDGE_B | GLOW_EDGE_T);
                switch (gPokedexAreaGlowEdgeFlags)
                {
                case 0:
                    if (gPokedexAreaGlowCornerFlags != 0)
                        sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += (gPokedexAreaGlowCornerFlags >> 4) + 0x10;
                    break;
                case GLOW_EDGE_L:
                    if (gPokedexAreaGlowCornerFlags != 0)
                        sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += (gPokedexAreaGlowCornerFlags >> 4) + 0x1E;
                    break;
                case GLOW_EDGE_R:
                    if (gPokedexAreaGlowCornerFlags != 0)
                        sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += (gPokedexAreaGlowCornerFlags >> 6) + 0x20;
                    break;
                case GLOW_EDGE_T:
                    if (gPokedexAreaGlowCornerFlags != 0)
                    {
                        cornerTileOffset = 0;
                        if (gPokedexAreaGlowCornerFlags & GLOW_CORNER_BR)
                            cornerTileOffset |= 1;
                        if (gPokedexAreaGlowCornerFlags & GLOW_CORNER_BL)
                            cornerTileOffset |= 2;
                        sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += cornerTileOffset + 0x20;
                    }
                    break;
                case GLOW_EDGE_B:
                    if (gPokedexAreaGlowCornerFlags != 0)
                    {
                        cornerTileOffset = 0;
                        if (gPokedexAreaGlowCornerFlags & GLOW_CORNER_TR)
                            cornerTileOffset |= 1;
                        if (gPokedexAreaGlowCornerFlags & GLOW_CORNER_TL)
                            cornerTileOffset |= 2;
                        sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += cornerTileOffset + 0x21;
                    }
                    break;
                case GLOW_EDGE_R | GLOW_EDGE_B:
                case GLOW_EDGE_L | GLOW_EDGE_B:
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += 0x27;
                    break;
                case GLOW_EDGE_R | GLOW_EDGE_T:
                case GLOW_EDGE_L | GLOW_EDGE_T:
                    sPokedexAreaScreen->areaGlowTilemap[gPokedexAreaGlowIndex] += 0x25;
                    break;
                }
            }
        }

        do
        {
            tileIndex = &gPokedexAreaGlowIndex;
            (*tileIndex)++;
        } while (0);
    }
}

static void StartAreaGlow(void)
{
    if (sPokedexAreaScreen->numSpecialAreas && sPokedexAreaScreen->numOverworldAreas == 0)
        sPokedexAreaScreen->showingMarkers = TRUE;
    else
        sPokedexAreaScreen->showingMarkers = FALSE;

    sPokedexAreaScreen->markerTimer = 0;
    sPokedexAreaScreen->glowTimer = 0;
    sPokedexAreaScreen->areaShadeBldArgLo = 0;
    sPokedexAreaScreen->areaShadeBldArgHi = 64;
    sPokedexAreaScreen->markerFlashCounter = 1;
    REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BLDALPHA = BLDALPHA_BLEND(0, 16);
    DoAreaGlow();
}

static void DoAreaGlow(void)
{
    u16 x, y;
    u16 i;

    if (!sPokedexAreaScreen->showingMarkers)
    {
        // Showing area glow
        if (sPokedexAreaScreen->markerTimer == 0)
        {
            sPokedexAreaScreen->glowTimer++;
            if (sPokedexAreaScreen->glowTimer & 1)
                sPokedexAreaScreen->areaShadeBldArgLo = (sPokedexAreaScreen->areaShadeBldArgLo + 4) & 0x7f;
            else
                sPokedexAreaScreen->areaShadeBldArgHi = (sPokedexAreaScreen->areaShadeBldArgHi + 4) & 0x7f;

            x = gSineTable[sPokedexAreaScreen->areaShadeBldArgLo] >> 4;
            y = gSineTable[sPokedexAreaScreen->areaShadeBldArgHi] >> 4;
            REG_BLDALPHA = BLDALPHA_BLEND(x, y);
            sPokedexAreaScreen->markerTimer = 0;
            if (sPokedexAreaScreen->glowTimer == 64)
            {
                // Done glowing, reset and try to switch to the special area markers
                sPokedexAreaScreen->glowTimer = 0;
                if (sPokedexAreaScreen->numSpecialAreas != 0)
                    sPokedexAreaScreen->showingMarkers = TRUE;
            }
        }
        else
            sPokedexAreaScreen->markerTimer--;
    }
    else
    {
        // Showing special area markers
        sPokedexAreaScreen->markerTimer++;
        if (sPokedexAreaScreen->markerTimer > 12)
        {
            sPokedexAreaScreen->markerTimer = 0;

            // Flash the marker
            // With a max of 4, the marker will disappear twice
            sPokedexAreaScreen->markerFlashCounter++;
            for (i = 0; i < sPokedexAreaScreen->numSpecialAreas; i++)
                sPokedexAreaScreen->areaMarkerSprites[i]->invisible = sPokedexAreaScreen->markerFlashCounter & 1;

            if (sPokedexAreaScreen->markerFlashCounter > 4)
            {
                // Done flashing, reset and try to switch to the area glow
                sPokedexAreaScreen->markerFlashCounter = 1;
                if (sPokedexAreaScreen->numOverworldAreas != 0)
                    sPokedexAreaScreen->showingMarkers = FALSE;
            }
        }
    }
}

static void PokedexAreaScreen_WaitFade(void)
{
    switch (sPokedexAreaScreen->state)
    {
    case 0:
        sPokedexAreaScreen->state = 1;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            SetPokedexAreaScreenCallback(PokedexAreaScreen_WaitButton);
        }
        break;
    }
}

static void PokedexAreaScreen_WaitButton(void)
{
    switch (sPokedexAreaScreen->state)
    {
    case 0:
        if (JOY_NEW(B_BUTTON))
        {
            SetPokedexAreaScreenCallback(PokedexAreaScreen_GoBack);
        }
        else if (JOY_NEW(DPAD_RIGHT) || (JOY_NEW(R_BUTTON) && gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
        {
            SetPokedexAreaScreenCallback(PokedexAreaScreen_GoNext);
        }
        break;
    }
}

static void PokedexAreaScreen_GoBack(void)
{
    switch (sPokedexAreaScreen->state)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 16, RGB_BLACK);
        sPokedexAreaScreen->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            FreeRegionMapIconResources();
            SetMainCallback2(sPokedexAreaScreen->prev);
        }
        break;
    }
}

static void PokedexAreaScreen_GoNext(void)
{
    switch (sPokedexAreaScreen->state)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 16, RGB_BLACK);
        sPokedexAreaScreen->state++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            FreeRegionMapIconResources();
            SetMainCallback2(sPokedexAreaScreen->next);
        }
        break;
    }
}

#define tState data[0]

void ShowPokedexAreaScreen(u16 species, u8 *screenSwitchState)
{
    u8 taskId;
    sPokedexAreaScreen->species = species;
    sPokedexAreaScreen->screenSwitchState = screenSwitchState;
    screenSwitchState[0] = 0;
    taskId = CreateTask(Task_ShowPokedexAreaScreen, 0);
    gTasks[taskId].tState = 0;
}

static void Task_ShowPokedexAreaScreen(u8 taskId)
{
    switch (gTasks[taskId].tState)
    {
    case 0:
        REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_BG1_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        REG_BG0HOFS = 0;
        REG_BG0VOFS = -8;
        REG_BG2VOFS = 0;
        REG_BG2HOFS = 0;
        REG_BG3HOFS = 0;
        REG_BG3VOFS = 0;
        break;
    case 1:
        ResetPaletteFade();
        ResetSpriteData();
        FreeAllSpritePalettes();
        break;
    case 2:
        InitRegionMap(&sPokedexAreaScreen->regionMap, FALSE);
        StringFill(sPokedexAreaScreen->charBuffer, CHAR_SPACE, 16);
        break;
    case 3:
        ResetDrawAreaGlowState();
        break;
    case 4:
        if (DrawAreaGlow())
            return;
        break;
    case 5:
        CreateRegionMapPlayerIcon(1, 1);
        PokedexAreaScreen_UpdateRegionMapVariablesAndVideoRegs(0, -8);
        break;
    case 6:
        CreateAreaMarkerSprites();
        break;
    case 7:
        LoadAreaUnknownGraphics();
        break;
    case 8:
        CreateAreaUnknownSprites();
        break;
    case 9:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 16, 0, RGB_BLACK);
        break;
    case 10:
        REG_BLDCNT = BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
        StartAreaGlow();
        REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
        break;
    case 11:
        gTasks[taskId].func = Task_HandlePokedexAreaScreenInput;
        gTasks[taskId].tState = 0;
        return;
    }

    gTasks[taskId].tState++;
}

static void Task_HandlePokedexAreaScreenInput(u8 taskId)
{
    DoAreaGlow();
    switch (gTasks[taskId].tState)
    {
    default:
        gTasks[taskId].tState = 0;
        // fall through
    case 0:
        if (gPaletteFade.active)
            return;
        break;
    case 1:
        if (JOY_NEW(B_BUTTON))
        {
            gTasks[taskId].data[1] = 1;
            PlaySE(SE_PC_OFF);
        }
        else if (JOY_NEW(DPAD_RIGHT) || (JOY_NEW(R_BUTTON) && gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR))
        {
            gTasks[taskId].data[1] = 2;
            PlaySE(SE_DEX_PAGE);
        }
        else
            return;
        break;
    case 2:
        BeginNormalPaletteFade(PALETTES_ALL & ~(0x14), 0, 0, 16, RGB_BLACK);
        break;
    case 3:
        if (gPaletteFade.active)
            return;
        DestroyAreaScreenSprites();
        sPokedexAreaScreen->screenSwitchState[0] = gTasks[taskId].data[1];
        DestroyTask(taskId);
        return;
    }

    gTasks[taskId].tState++;
}

#undef tState

// Creates the circular sprites to highlight special areas (like caves) where a Pokémon can be found
static void CreateAreaMarkerSprites(void)
{
    s16 i;
    u8 spriteId;
    s16 x;
    s16 y;
    s16 numSprites;
    mapsec_s16_t mapSecId;

    LoadSpriteSheet(&sAreaMarkerSpriteSheet);
    LoadSpritePalette(&sAreaMarkerSpritePalette);
    numSprites = 0;
    for (i = 0; i < sPokedexAreaScreen->numSpecialAreas; i++)
    {
        mapSecId = sPokedexAreaScreen->specialAreaRegionMapSectionIds[i];
        x = 8 * (gRegionMapEntries[mapSecId].x + 1) + 4;
        y = 8 * (gRegionMapEntries[mapSecId].y) + 28;
        x += 4 * (gRegionMapEntries[mapSecId].width - 1);
        y += 4 * (gRegionMapEntries[mapSecId].height - 1);
        spriteId = CreateSprite(&sAreaMarkerSpriteTemplate, x, y, 0);
        if (spriteId != MAX_SPRITES)
        {
            gSprites[spriteId].invisible = TRUE;
            sPokedexAreaScreen->areaMarkerSprites[numSprites++] = &gSprites[spriteId];
        }
    }

    sPokedexAreaScreen->numAreaMarkerSprites = numSprites;
}

static void DestroyAreaScreenSprites(void)
{
    u16 i;

    // Destroy area marker sprites
    FreeSpriteTilesByTag(TAG_AREA_MARKER);
    FreeSpritePaletteByTag(TAG_AREA_MARKER);
    for (i = 0; i < sPokedexAreaScreen->numAreaMarkerSprites; i++)
        DestroySprite(sPokedexAreaScreen->areaMarkerSprites[i]);

    // Destroy "Area Unknown" sprites
    FreeSpriteTilesByTag(TAG_AREA_UNKNOWN);
    FreeSpritePaletteByTag(TAG_AREA_UNKNOWN);
    for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaUnknownSprites); i++)
    {
        if (sPokedexAreaScreen->areaUnknownSprites[i])
            DestroySprite(sPokedexAreaScreen->areaUnknownSprites[i]);
    }
}

static void LoadAreaUnknownGraphics(void)
{
    struct SpriteSheet spriteSheet = {
        .data = sPokedexAreaScreen->areaUnknownGraphicsBuffer,
        .size = sizeof(sPokedexAreaScreen->areaUnknownGraphicsBuffer),
        .tag = TAG_AREA_UNKNOWN,
    };
    LZ77UnCompWram(gPokedexAreaScreenAreaUnknown_Gfx, sPokedexAreaScreen->areaUnknownGraphicsBuffer);
    LoadSpriteSheet(&spriteSheet);
    LoadSpritePalette(&sAreaUnknownSpritePalette);
}

static const struct OamData sAreaUnknownOamData =
{
    .shape = SPRITE_SHAPE(32x32),
    .size = SPRITE_SIZE(32x32),
    .priority = 1
};

static const struct SpriteTemplate sAreaUnknownSpriteTemplate =
{
    .tileTag = TAG_AREA_UNKNOWN,
    .paletteTag = TAG_AREA_UNKNOWN,
    .oam = &sAreaUnknownOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static void CreateAreaUnknownSprites(void)
{
    u16 i;

    if (sPokedexAreaScreen->numOverworldAreas || sPokedexAreaScreen->numSpecialAreas)
    {
        // The current species is present on the map, don't create any "Area Unknown" sprites
        for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaUnknownSprites); i++)
            sPokedexAreaScreen->areaUnknownSprites[i] = NULL;
    }
    else
    {
        // The current species is absent on the map, try to create "Area Unknown" sprites
        for (i = 0; i < ARRAY_COUNT(sPokedexAreaScreen->areaUnknownSprites); i++)
        {
            u8 spriteId = CreateSprite(&sAreaUnknownSpriteTemplate, i * 32 + 160, 140, 0);
            if (spriteId != MAX_SPRITES)
            {
                gSprites[spriteId].oam.tileNum += i * 16;
                sPokedexAreaScreen->areaUnknownSprites[i] = &gSprites[spriteId];
            }
            else
            {
                // Failed to create sprite
                sPokedexAreaScreen->areaUnknownSprites[i] = NULL;
            }
        }
    }
}
