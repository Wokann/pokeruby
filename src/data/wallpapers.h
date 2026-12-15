enum {
    WALLPAPER_FOREST,
    WALLPAPER_CITY,
    WALLPAPER_DESERT,
    WALLPAPER_SAVANNA,
    WALLPAPER_CRAG,
    WALLPAPER_VOLCANO,
    WALLPAPER_SNOW,
    WALLPAPER_CAVE,
    WALLPAPER_BEACH,
    WALLPAPER_SEAFLOOR,
    WALLPAPER_RIVER,
    WALLPAPER_SKY,
    WALLPAPER_POLKADOT,
    WALLPAPER_POKECENTER,
    WALLPAPER_MACHINE,
    WALLPAPER_PLAIN,
    WALLPAPER_COUNT,
};

const u16 gWallpaperPalettes_Forest[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Forest_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/forest/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Forest_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/forest/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Forest[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/forest/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Forest[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/forest/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_City[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_City_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/city/frame.png", ".gbapal");
const u16 gWallpaperPalettes_City_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/city/bg.png", ".gbapal");

static const u8 sWallpaperTiles_City[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/city/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_City[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/city/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Desert[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Desert_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/desert/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Desert_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/desert/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Desert[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/desert/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Desert[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/desert/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Savanna[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Savanna_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/savanna/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Savanna_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/savanna/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Savanna[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/savanna/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Savanna[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/savanna/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Crag[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Crag_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/crag/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Crag_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/crag/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Crag[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/crag/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Crag[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/crag/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Volcano[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Volcano_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/volcano/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Volcano_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/volcano/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Volcano[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/volcano/tiles.4bpp", ".lz");
const u32 filler_83b871c = 0; // needed to match but otherwise garbage

static const u8 sWallpaperTilemap_Volcano[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/volcano/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Snow[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Snow_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/snow/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Snow_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/snow/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Snow[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/snow/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Snow[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/snow/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Cave[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Cave_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/cave/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Cave_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/cave/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Cave[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/cave/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Cave[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/cave/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Beach[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Beach_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/beach/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Beach_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/beach/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Beach[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/beach/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Beach[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/beach/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Seafloor[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Seafloor_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/seafloor/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Seafloor_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/seafloor/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Seafloor[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/seafloor/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Seafloor[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/seafloor/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_River[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_River_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/river/frame.png", ".gbapal");
const u16 gWallpaperPalettes_River_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/river/bg.png", ".gbapal");

static const u8 sWallpaperTiles_River[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/river/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_River[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/river/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Sky[] = INCBIN_U16("graphics/pokemon_storage/box_bg1.gbapal");
const u16 gWallpaperPalettes_Sky_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/sky/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Sky_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/sky/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Sky[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/sky/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Sky[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/sky/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_PolkaDot[] = INCBIN_U16("graphics/pokemon_storage/box_bg2.gbapal");
const u16 gWallpaperPalettes_PolkaDot_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/polkadot/frame.png", ".gbapal");
const u16 gWallpaperPalettes_PolkaDot_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/polkadot/bg.png", ".gbapal");

static const u8 sWallpaperTiles_PolkaDot[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/polkadot/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_PolkaDot[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/polkadot/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Pokecenter[] = INCBIN_U16("graphics/pokemon_storage/box_bg2.gbapal");
const u16 gWallpaperPalettes_Pokecenter_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/pokecenter/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Pokecenter_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/pokecenter/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Pokecenter[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/pokecenter/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Pokecenter[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/pokecenter/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Machine[] = INCBIN_U16("graphics/pokemon_storage/box_bg3.gbapal");
const u16 gWallpaperPalettes_Machine_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/machine/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Machine_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/machine/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Machine[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/machine/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Machine[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/machine/tilemap.bin", ".lz");

const u16 gWallpaperPalettes_Plain[] = INCBIN_U16("graphics/pokemon_storage/box_bg4.gbapal");
const u16 gWallpaperPalettes_Plain_Frame[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/plain/frame.png", ".gbapal");
const u16 gWallpaperPalettes_Plain_Background[] = INCGFX_U16("graphics/pokemon_storage/wallpapers/plain/bg.png", ".gbapal");

static const u8 sWallpaperTiles_Plain[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/plain/tiles.4bpp", ".lz");

static const u8 sWallpaperTilemap_Plain[] = INCGFX_U8("graphics/pokemon_storage/wallpapers/plain/tilemap.bin", ".lz");

static const u16 sWallpaperTilemap_Unused[] = INCBIN_U16("graphics/pokemon_storage/wallpapers/unused.bin");

static const u16 sBoxTitleColors[WALLPAPER_COUNT][2] = {
    [WALLPAPER_FOREST] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_CITY] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_DESERT] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_SAVANNA] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_CRAG] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_VOLCANO] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_SNOW] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_CAVE] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_BEACH] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_SEAFLOOR] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_RIVER] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_SKY] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_POLKADOT] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_POKECENTER] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_MACHINE] = {RGB(7, 7, 7), RGB_WHITE},
    [WALLPAPER_PLAIN] = {RGB(7, 7, 7), RGB_WHITE}
};

#define WALLPAPER_ENTRY(name) {sWallpaperTiles_##name, sizeof(sWallpaperTiles_##name), sWallpaperTilemap_##name, gWallpaperPalettes_##name}

static const struct Wallpaper sWallpapers[WALLPAPER_COUNT] = {
    [WALLPAPER_FOREST] = WALLPAPER_ENTRY(Forest), // Forest
    [WALLPAPER_CITY] = WALLPAPER_ENTRY(City), // City
    [WALLPAPER_DESERT] = WALLPAPER_ENTRY(Desert), // Desert
    [WALLPAPER_SAVANNA] = WALLPAPER_ENTRY(Savanna), // Savanna
    [WALLPAPER_CRAG] = WALLPAPER_ENTRY(Crag), // Crag
    // Ruby records the compressed tiles together with their following four-byte filler.
    [WALLPAPER_VOLCANO] = {sWallpaperTiles_Volcano, sizeof(sWallpaperTiles_Volcano) + sizeof(filler_83b871c), sWallpaperTilemap_Volcano, gWallpaperPalettes_Volcano}, // Volcano
    [WALLPAPER_SNOW] = WALLPAPER_ENTRY(Snow), // Snow
    [WALLPAPER_CAVE] = WALLPAPER_ENTRY(Cave), // Cave
    [WALLPAPER_BEACH] = WALLPAPER_ENTRY(Beach), // Beach
    [WALLPAPER_SEAFLOOR] = WALLPAPER_ENTRY(Seafloor), // Seafloor
    [WALLPAPER_RIVER] = WALLPAPER_ENTRY(River), // River
    [WALLPAPER_SKY] = WALLPAPER_ENTRY(Sky), // Sky
    [WALLPAPER_POLKADOT] = WALLPAPER_ENTRY(PolkaDot), // Polkadot
    [WALLPAPER_POKECENTER] = WALLPAPER_ENTRY(Pokecenter), // Pokecenter
    [WALLPAPER_MACHINE] = WALLPAPER_ENTRY(Machine), // Machine
    [WALLPAPER_PLAIN] = WALLPAPER_ENTRY(Plain) // Plain
};

static const u16 sArrow_Pal[] = INCBIN_U16("graphics/pokemon_storage/arrow.gbapal");
static const u8 sArrow_Gfx[] = INCGFX_U8("graphics/pokemon_storage/arrow.png", ".4bpp");
