#ifndef GUARD_DATA_REGION_MAP_REGION_MAP_ENTRIES_H
#define GUARD_DATA_REGION_MAP_REGION_MAP_ENTRIES_H

static const u8 sMapName_LittlerootTown[] = _("WURZELHEIM");
static const u8 sMapName_OldaleTown[] = _("ROSALTSTADT");
static const u8 sMapName_DewfordTown[] = _("FAUSTAUHAVEN");
static const u8 sMapName_LavaridgeTown[] = _("BAD LAVASTADT");
static const u8 sMapName_FallarborTown[] = _("LAUBWECHSEL{NAME_END}FELD");
static const u8 sMapName_VerdanturfTown[] = _("WIESENFLUR");
static const u8 sMapName_PacifidlogTown[] = _("FLOSSBRUNN");
static const u8 sMapName_PetalburgCity[] = _("BLÜTENBURG{NAME_END} CITY");
static const u8 sMapName_SlateportCity[] = _("GRAPHITPORT{NAME_END} CITY");
static const u8 sMapName_MauvilleCity[] = _("MALVENFROH{NAME_END} CITY");
static const u8 sMapName_RustboroCity[] = _("METAROST{NAME_END} CITY");
static const u8 sMapName_FortreeCity[] = _("BAUMHAUSEN{NAME_END} CITY");
static const u8 sMapName_LilycoveCity[] = _("SEEGRASULB{NAME_END} CITY");
static const u8 sMapName_MossdeepCity[] = _("MOOSBACH{NAME_END} CITY");
static const u8 sMapName_SootopolisCity[] = _("XENEROVILLE");
static const u8 sMapName_EverGrandeCity[] = _("PRACHTPOLIS{NAME_END} CITY");
static const u8 sMapName_Route101[] = _("ROUTE 101");
static const u8 sMapName_Route102[] = _("ROUTE 102");
static const u8 sMapName_Route103[] = _("ROUTE 103");
static const u8 sMapName_Route104[] = _("ROUTE 104");
static const u8 sMapName_Route105[] = _("ROUTE 105");
static const u8 sMapName_Route106[] = _("ROUTE 106");
static const u8 sMapName_Route107[] = _("ROUTE 107");
static const u8 sMapName_Route108[] = _("ROUTE 108");
static const u8 sMapName_Route109[] = _("ROUTE 109");
static const u8 sMapName_Route110[] = _("ROUTE 110");
static const u8 sMapName_Route111[] = _("ROUTE 111");
static const u8 sMapName_Route112[] = _("ROUTE 112");
static const u8 sMapName_Route113[] = _("ROUTE 113");
static const u8 sMapName_Route114[] = _("ROUTE 114");
static const u8 sMapName_Route115[] = _("ROUTE 115");
static const u8 sMapName_Route116[] = _("ROUTE 116");
static const u8 sMapName_Route117[] = _("ROUTE 117");
static const u8 sMapName_Route118[] = _("ROUTE 118");
static const u8 sMapName_Route119[] = _("ROUTE 119");
static const u8 sMapName_Route120[] = _("ROUTE 120");
static const u8 sMapName_Route121[] = _("ROUTE 121");
static const u8 sMapName_Route122[] = _("ROUTE 122");
static const u8 sMapName_Route123[] = _("ROUTE 123");
static const u8 sMapName_Route124[] = _("ROUTE 124");
static const u8 sMapName_Route125[] = _("ROUTE 125");
static const u8 sMapName_Route126[] = _("ROUTE 126");
static const u8 sMapName_Route127[] = _("ROUTE 127");
static const u8 sMapName_Route128[] = _("ROUTE 128");
static const u8 sMapName_Route129[] = _("ROUTE 129");
static const u8 sMapName_Route130[] = _("ROUTE 130");
static const u8 sMapName_Route131[] = _("ROUTE 131");
static const u8 sMapName_Route132[] = _("ROUTE 132");
static const u8 sMapName_Route133[] = _("ROUTE 133");
static const u8 sMapName_Route134[] = _("ROUTE 134");
static const u8 sMapName_Underwater[] = _("UNTERWASSER");
static const u8 sMapName_GraniteCave[] = _("GRANITHÖHLE");
static const u8 sMapName_MtChimney[] = _("SCHLOTBERG");
static const u8 sMapName_SafariZone[] = _("SAFARI-ZONE");
static const u8 sMapName_BattleTower[] = _("DUELLTURM");
static const u8 sMapName_PetalburgWoods[] = _("BLÜTENBURGWALD");
static const u8 sMapName_RusturfTunnel[] = _("METAFLURTUNNEL");
static const u8 sMapName_AbandonedShip[] = _("SCHIFFSWRACK");
static const u8 sMapName_NewMauville[] = _("NEU MALVENFROH");
static const u8 sMapName_MeteorFalls[] = _("METEORFÄLLE");
static const u8 sMapName_MtPyre[] = _("PYROBERG");
static const u8 sMapName_EvilTeamHideout[] = _("{EVIL_TEAM}s VERSTECK");
static const u8 sMapName_ShoalCave[] = _("KÜSTENHÖHLE");
static const u8 sMapName_SeafloorCavern[] = _("TIEFSEEHÖHLE");
static const u8 sMapName_VictoryRoad[] = _("SIEGESSTRASSE");
static const u8 sMapName_MirageIsland[] = _("WUNDEREILAND");
static const u8 sMapName_CaveOfOrigin[] = _("URZEITHÖHLE");
static const u8 sMapName_SouthernIsland[] = _("INSEL IM SÜDEN");
static const u8 sMapName_FieryPath[] = _("FEURIGER PFAD");
static const u8 sMapName_JaggedPass[] = _("STEILPASS");
static const u8 sMapName_SealedChamber[] = _("SIEGELKAMMER");
static const u8 sMapName_ScorchedSlab[] = _("SONNENGROTTE");
static const u8 sMapName_IslandCave[] = _("INSELHÖHLE");
static const u8 sMapName_DesertRuins[] = _("WÜSTENRUINE");
static const u8 sMapName_AncientTomb[] = _("GRABMAL");
static const u8 sMapName_InsideOfTruck[] = _("IM MÖBELWAGEN");
static const u8 sMapName_SkyPillar[] = _("HIMMELTURM");
static const u8 sMapName_SecretBase[] = _("GEHEIMBASIS");
static const u8 sMapName_None[] = _("");

const struct RegionMapLocation gRegionMapEntries[] = {
    [MAPSEC_LITTLEROOT_TOWN] = {
        .x = 4,
        .y = 11,
        .width = 1,
        .height = 1,
        .name = sMapName_LittlerootTown,
    },
    [MAPSEC_OLDALE_TOWN] = {
        .x = 4,
        .y = 9,
        .width = 1,
        .height = 1,
        .name = sMapName_OldaleTown,
    },
    [MAPSEC_DEWFORD_TOWN] = {
        .x = 2,
        .y = 14,
        .width = 1,
        .height = 1,
        .name = sMapName_DewfordTown,
    },
    [MAPSEC_LAVARIDGE_TOWN] = {
        .x = 5,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_LavaridgeTown,
    },
    [MAPSEC_FALLARBOR_TOWN] = {
        .x = 3,
        .y = 0,
        .width = 1,
        .height = 1,
        .name = sMapName_FallarborTown,
    },
    [MAPSEC_VERDANTURF_TOWN] = {
        .x = 4,
        .y = 6,
        .width = 1,
        .height = 1,
        .name = sMapName_VerdanturfTown,
    },
    [MAPSEC_PACIFIDLOG_TOWN] = {
        .x = 17,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_PacifidlogTown,
    },
    [MAPSEC_PETALBURG_CITY] = {
        .x = 1,
        .y = 9,
        .width = 1,
        .height = 1,
        .name = sMapName_PetalburgCity,
    },
    [MAPSEC_SLATEPORT_CITY] = {
        .x = 8,
        .y = 10,
        .width = 1,
        .height = 2,
        .name = sMapName_SlateportCity,
    },
    [MAPSEC_MAUVILLE_CITY] = {
        .x = 8,
        .y = 6,
        .width = 2,
        .height = 1,
        .name = sMapName_MauvilleCity,
    },
    [MAPSEC_RUSTBORO_CITY] = {
        .x = 0,
        .y = 5,
        .width = 1,
        .height = 2,
        .name = sMapName_RustboroCity,
    },
    [MAPSEC_FORTREE_CITY] = {
        .x = 12,
        .y = 0,
        .width = 1,
        .height = 1,
        .name = sMapName_FortreeCity,
    },
    [MAPSEC_LILYCOVE_CITY] = {
        .x = 18,
        .y = 3,
        .width = 2,
        .height = 1,
        .name = sMapName_LilycoveCity,
    },
    [MAPSEC_MOSSDEEP_CITY] = {
        .x = 24,
        .y = 5,
        .width = 2,
        .height = 1,
        .name = sMapName_MossdeepCity,
    },
    [MAPSEC_SOOTOPOLIS_CITY] = {
        .x = 21,
        .y = 7,
        .width = 1,
        .height = 1,
        .name = sMapName_SootopolisCity,
    },
    [MAPSEC_EVER_GRANDE_CITY] = {
        .x = 27,
        .y = 8,
        .width = 1,
        .height = 2,
        .name = sMapName_EverGrandeCity,
    },
    [MAPSEC_ROUTE_101] = {
        .x = 4,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_Route101,
    },
    [MAPSEC_ROUTE_102] = {
        .x = 2,
        .y = 9,
        .width = 2,
        .height = 1,
        .name = sMapName_Route102,
    },
    [MAPSEC_ROUTE_103] = {
        .x = 4,
        .y = 8,
        .width = 4,
        .height = 1,
        .name = sMapName_Route103,
    },
    [MAPSEC_ROUTE_104] = {
        .x = 0,
        .y = 7,
        .width = 1,
        .height = 3,
        .name = sMapName_Route104,
    },
    [MAPSEC_ROUTE_105] = {
        .x = 0,
        .y = 10,
        .width = 1,
        .height = 3,
        .name = sMapName_Route105,
    },
    [MAPSEC_ROUTE_106] = {
        .x = 0,
        .y = 13,
        .width = 2,
        .height = 1,
        .name = sMapName_Route106,
    },
    [MAPSEC_ROUTE_107] = {
        .x = 3,
        .y = 14,
        .width = 3,
        .height = 1,
        .name = sMapName_Route107,
    },
    [MAPSEC_ROUTE_108] = {
        .x = 6,
        .y = 14,
        .width = 2,
        .height = 1,
        .name = sMapName_Route108,
    },
    [MAPSEC_ROUTE_109] = {
        .x = 8,
        .y = 12,
        .width = 1,
        .height = 3,
        .name = sMapName_Route109,
    },
    [MAPSEC_ROUTE_110] = {
        .x = 8,
        .y = 7,
        .width = 1,
        .height = 3,
        .name = sMapName_Route110,
    },
    [MAPSEC_ROUTE_111] = {
        .x = 8,
        .y = 0,
        .width = 1,
        .height = 6,
        .name = sMapName_Route111,
    },
    [MAPSEC_ROUTE_112] = {
        .x = 6,
        .y = 3,
        .width = 2,
        .height = 1,
        .name = sMapName_Route112,
    },
    [MAPSEC_ROUTE_113] = {
        .x = 4,
        .y = 0,
        .width = 4,
        .height = 1,
        .name = sMapName_Route113,
    },
    [MAPSEC_ROUTE_114] = {
        .x = 1,
        .y = 0,
        .width = 2,
        .height = 3,
        .name = sMapName_Route114,
    },
    [MAPSEC_ROUTE_115] = {
        .x = 0,
        .y = 2,
        .width = 1,
        .height = 3,
        .name = sMapName_Route115,
    },
    [MAPSEC_ROUTE_116] = {
        .x = 1,
        .y = 5,
        .width = 4,
        .height = 1,
        .name = sMapName_Route116,
    },
    [MAPSEC_ROUTE_117] = {
        .x = 5,
        .y = 6,
        .width = 3,
        .height = 1,
        .name = sMapName_Route117,
    },
    [MAPSEC_ROUTE_118] = {
        .x = 10,
        .y = 6,
        .width = 2,
        .height = 1,
        .name = sMapName_Route118,
    },
    [MAPSEC_ROUTE_119] = {
        .x = 11,
        .y = 0,
        .width = 1,
        .height = 6,
        .name = sMapName_Route119,
    },
    [MAPSEC_ROUTE_120] = {
        .x = 13,
        .y = 0,
        .width = 1,
        .height = 4,
        .name = sMapName_Route120,
    },
    [MAPSEC_ROUTE_121] = {
        .x = 14,
        .y = 3,
        .width = 4,
        .height = 1,
        .name = sMapName_Route121,
    },
    [MAPSEC_ROUTE_122] = {
        .x = 16,
        .y = 4,
        .width = 1,
        .height = 2,
        .name = sMapName_Route122,
    },
    [MAPSEC_ROUTE_123] = {
        .x = 12,
        .y = 6,
        .width = 5,
        .height = 1,
        .name = sMapName_Route123,
    },
    [MAPSEC_ROUTE_124] = {
        .x = 20,
        .y = 3,
        .width = 4,
        .height = 3,
        .name = sMapName_Route124,
    },
    [MAPSEC_ROUTE_125] = {
        .x = 24,
        .y = 3,
        .width = 2,
        .height = 2,
        .name = sMapName_Route125,
    },
    [MAPSEC_ROUTE_126] = {
        .x = 20,
        .y = 6,
        .width = 3,
        .height = 3,
        .name = sMapName_Route126,
    },
    [MAPSEC_ROUTE_127] = {
        .x = 23,
        .y = 6,
        .width = 3,
        .height = 3,
        .name = sMapName_Route127,
    },
    [MAPSEC_ROUTE_128] = {
        .x = 23,
        .y = 9,
        .width = 4,
        .height = 1,
        .name = sMapName_Route128,
    },
    [MAPSEC_ROUTE_129] = {
        .x = 24,
        .y = 10,
        .width = 2,
        .height = 1,
        .name = sMapName_Route129,
    },
    [MAPSEC_ROUTE_130] = {
        .x = 21,
        .y = 10,
        .width = 3,
        .height = 1,
        .name = sMapName_Route130,
    },
    [MAPSEC_ROUTE_131] = {
        .x = 18,
        .y = 10,
        .width = 3,
        .height = 1,
        .name = sMapName_Route131,
    },
    [MAPSEC_ROUTE_132] = {
        .x = 15,
        .y = 10,
        .width = 2,
        .height = 1,
        .name = sMapName_Route132,
    },
    [MAPSEC_ROUTE_133] = {
        .x = 12,
        .y = 10,
        .width = 3,
        .height = 1,
        .name = sMapName_Route133,
    },
    [MAPSEC_ROUTE_134] = {
        .x = 9,
        .y = 10,
        .width = 3,
        .height = 1,
        .name = sMapName_Route134,
    },
    [MAPSEC_UNDERWATER_124] = {
        .x = 20,
        .y = 3,
        .width = 4,
        .height = 3,
        .name = sMapName_Underwater,
    },
    [MAPSEC_UNDERWATER_126] = {
        .x = 20,
        .y = 6,
        .width = 3,
        .height = 3,
        .name = sMapName_Underwater,
    },
    [MAPSEC_UNDERWATER_127] = {
        .x = 23,
        .y = 6,
        .width = 3,
        .height = 3,
        .name = sMapName_Underwater,
    },
    [MAPSEC_UNDERWATER_128] = {
        .x = 23,
        .y = 9,
        .width = 4,
        .height = 1,
        .name = sMapName_Underwater,
    },
    [MAPSEC_UNDERWATER_SOOTOPOLIS] = {
        .x = 21,
        .y = 7,
        .width = 1,
        .height = 1,
        .name = sMapName_Underwater,
    },
    [MAPSEC_GRANITE_CAVE] = {
        .x = 1,
        .y = 13,
        .width = 1,
        .height = 1,
        .name = sMapName_GraniteCave,
    },
    [MAPSEC_MT_CHIMNEY] = {
        .x = 6,
        .y = 2,
        .width = 1,
        .height = 1,
        .name = sMapName_MtChimney,
    },
    [MAPSEC_SAFARI_ZONE] = {
        .x = 16,
        .y = 2,
        .width = 1,
        .height = 1,
        .name = sMapName_SafariZone,
    },
    [MAPSEC_BATTLE_TOWER] = {
        .x = 22,
        .y = 12,
        .width = 1,
        .height = 1,
        .name = sMapName_BattleTower,
    },
    [MAPSEC_PETALBURG_WOODS] = {
        .x = 0,
        .y = 8,
        .width = 1,
        .height = 1,
        .name = sMapName_PetalburgWoods,
    },
    [MAPSEC_RUSTURF_TUNNEL] = {
        .x = 2,
        .y = 5,
        .width = 1,
        .height = 1,
        .name = sMapName_RusturfTunnel,
    },
    [MAPSEC_ABANDONED_SHIP] = {
        .x = 6,
        .y = 14,
        .width = 1,
        .height = 1,
        .name = sMapName_AbandonedShip,
    },
    [MAPSEC_NEW_MAUVILLE] = {
        .x = 8,
        .y = 7,
        .width = 1,
        .height = 1,
        .name = sMapName_NewMauville,
    },
    [MAPSEC_METEOR_FALLS] = {
        .x = 0,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_MeteorFalls,
    },
    [MAPSEC_METEOR_FALLS_2] = {
        .x = 1,
        .y = 2,
        .width = 1,
        .height = 1,
        .name = sMapName_MeteorFalls,
    },
    [MAPSEC_MT_PYRE] = {
        .x = 16,
        .y = 4,
        .width = 1,
        .height = 1,
        .name = sMapName_MtPyre,
    },
    [MAPSEC_EVIL_TEAM_HIDEOUT] = {
        .x = 19,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_EvilTeamHideout,
    },
    [MAPSEC_SHOAL_CAVE] = {
        .x = 24,
        .y = 4,
        .width = 1,
        .height = 1,
        .name = sMapName_ShoalCave,
    },
    [MAPSEC_SEAFLOOR_CAVERN] = {
        .x = 24,
        .y = 9,
        .width = 1,
        .height = 1,
        .name = sMapName_SeafloorCavern,
    },
    [MAPSEC_UNDERWATER_SEAFLOOR_CAVERN] = {
        .x = 24,
        .y = 9,
        .width = 1,
        .height = 1,
        .name = sMapName_Underwater,
    },
    [MAPSEC_VICTORY_ROAD] = {
        .x = 27,
        .y = 9,
        .width = 1,
        .height = 1,
        .name = sMapName_VictoryRoad,
    },
    [MAPSEC_MIRAGE_ISLAND] = {
        .x = 17,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_MirageIsland,
    },
    [MAPSEC_CAVE_OF_ORIGIN] = {
        .x = 21,
        .y = 7,
        .width = 1,
        .height = 1,
        .name = sMapName_CaveOfOrigin,
    },
    [MAPSEC_SOUTHERN_ISLAND] = {
        .x = 12,
        .y = 14,
        .width = 1,
        .height = 1,
        .name = sMapName_SouthernIsland,
    },
    [MAPSEC_FIERY_PATH] = {
        .x = 6,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_FieryPath,
    },
    [MAPSEC_FIERY_PATH_2] = {
        .x = 7,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_FieryPath,
    },
    [MAPSEC_JAGGED_PASS] = {
        .x = 6,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_JaggedPass,
    },
    [MAPSEC_JAGGED_PASS_2] = {
        .x = 7,
        .y = 2,
        .width = 1,
        .height = 1,
        .name = sMapName_JaggedPass,
    },
    [MAPSEC_SEALED_CHAMBER] = {
        .x = 11,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_SealedChamber,
    },
    [MAPSEC_UNDERWATER_SEALED_CHAMBER] = {
        .x = 11,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_Underwater,
    },
    [MAPSEC_SCORCHED_SLAB] = {
        .x = 13,
        .y = 0,
        .width = 1,
        .height = 1,
        .name = sMapName_ScorchedSlab,
    },
    [MAPSEC_ISLAND_CAVE] = {
        .x = 0,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_IslandCave,
    },
    [MAPSEC_DESERT_RUINS] = {
        .x = 8,
        .y = 3,
        .width = 1,
        .height = 1,
        .name = sMapName_DesertRuins,
    },
    [MAPSEC_ANCIENT_TOMB] = {
        .x = 13,
        .y = 2,
        .width = 1,
        .height = 1,
        .name = sMapName_AncientTomb,
    },
    [MAPSEC_INSIDE_OF_TRUCK] = {
        .x = 0,
        .y = 0,
        .width = 1,
        .height = 1,
        .name = sMapName_InsideOfTruck,
    },
    [MAPSEC_SKY_PILLAR] = {
        .x = 19,
        .y = 10,
        .width = 1,
        .height = 1,
        .name = sMapName_SkyPillar,
    },
    [MAPSEC_SECRET_BASE] = {
        .x = 0,
        .y = 0,
        .width = 1,
        .height = 1,
        .name = sMapName_SecretBase,
    },
    [MAPSEC_DYNAMIC] = {
        .x = 0,
        .y = 0,
        .width = 1,
        .height = 1,
        .name = sMapName_None,
    },
};

#endif // GUARD_DATA_REGION_MAP_REGION_MAP_ENTRIES_H
