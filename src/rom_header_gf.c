#include "global.h"

#ifndef ENGLISH
#include "data.h"
#include "pokemon_icon.h"
#include "decoration.h"
#include "battle_main.h"
#include "item.h"
#include "pokeball.h"
#include "constants/flags.h"

// The purpose of this struct is for outside applications to be
// able to access parts of the ROM or its save file, like a public API.
// Its field order must match the original header.
struct GFRomHeader
{
    u32 version;
    u32 language;
    u8 gameName[32];
    const struct CompressedSpriteSheet *monFrontPics;
    const struct CompressedSpriteSheet *monBackPics;
    const struct CompressedSpritePalette *monNormalPalettes;
    const struct CompressedSpritePalette *monShinyPalettes;
    const u8 *const *monIcons;
    const u8 *monIconPaletteIds;
    const struct SpritePalette *monIconPalettes;
    const u8 (*monSpeciesNames)[];
    const u8 (*moveNames)[];
    const struct Decoration *decorations;
    u32 flagsOffset;
    u32 varsOffset;
    u32 pokedexOffset;
    u32 seen1Offset;
    u32 seen2Offset;
    u32 pokedexVar;
    u32 pokedexFlag;
    u32 mysteryEventFlag;
    u32 pokedexCount;
    u8 playerNameLength;
    u8 trainerNameLength;
    u8 pokemonNameLength1;
    u8 pokemonNameLength2;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u32 saveBlock2Size;
    u32 saveBlock1Size;
    u32 partyCountOffset;
    u32 partyOffset;
    u32 warpFlagsOffset;
    u32 trainerIdOffset;
    u32 playerNameOffset;
    u32 playerGenderOffset;
    u32 battleTowerStatusOffset;
    u32 battleTowerStatusOffset2;
    u32 externalEventFlagsOffset;
    u32 externalEventDataOffset;
    u32 unk18;
    const struct SpeciesInfo *speciesInfo;
    const u8 (*abilityNames)[];
    const u8 *const *abilityDescriptions;
    const struct Item *items;
    const struct BattleMove *moves;
    const struct CompressedSpriteSheet *ballGfx;
    const struct CompressedSpritePalette *ballPalettes;
    u32 gcnLinkFlagsOffset;
    u32 gameClearFlag;
    u32 ribbonFlag;
    u8 bagCountItems;
    u8 bagCountKeyItems;
    u8 bagCountPokeballs;
    u8 bagCountTMHMs;
    u8 bagCountBerries;
    u8 pcItemsCount;
    u32 pcItemsOffset;
    u32 giftRibbonsOffset;
    u32 enigmaBerryOffset;
    u32 enigmaBerrySize;
    const u8 *moveDescriptions;
    u32 unk20;
};

// Keep this metadata between the ROM header and CPU startup code.
__attribute__((section(".text.consts")))
static const struct GFRomHeader sGFRomHeader = {
    .version = GAME_VERSION,
    .language = GAME_LANGUAGE,
#ifdef SAPPHIRE
    .gameName = "pokemon sapphire version",
#else
    .gameName = "pokemon ruby version",
#endif
    .monFrontPics = gMonFrontPicTable,
    .monBackPics = gMonBackPicTable,
    .monNormalPalettes = gMonPaletteTable,
    .monShinyPalettes = gMonShinyPaletteTable,
    .monIcons = gMonIconTable,
    .monIconPaletteIds = gMonIconPaletteIndices,
    .monIconPalettes = gMonIconPaletteTable,
    .monSpeciesNames = gSpeciesNames,
    .moveNames = gMoveNames,
    .decorations = gDecorations,
    .flagsOffset = offsetof(struct SaveBlock1, flags),
    .varsOffset = offsetof(struct SaveBlock1, vars),
    .pokedexOffset = offsetof(struct SaveBlock2, pokedex),
    .seen1Offset = offsetof(struct SaveBlock1, seen1),
    .seen2Offset = offsetof(struct SaveBlock1, seen2),
    .pokedexVar = VAR_NATIONAL_DEX - VARS_START,
    .pokedexFlag = FLAG_SYS_NATIONAL_DEX,
    .mysteryEventFlag = FLAG_SYS_MYSTERY_EVENT_ENABLE,
    .pokedexCount = NATIONAL_DEX_COUNT,
    .playerNameLength = PLAYER_NAME_LENGTH,
    .trainerNameLength = TRAINER_NAME_LENGTH,
    .pokemonNameLength1 = POKEMON_NAME_LENGTH,
    .pokemonNameLength2 = POKEMON_NAME_LENGTH,
    // Two of the below 12s are likely move/ability name length, given their presence in this header
    .unk5 = 12,
    .unk6 = 12,
    .unk7 = 6,
    .unk8 = 12,
    .unk9 = 6,
    .unk10 = 16,
    .unk11 = 18,
    .unk12 = 12,
    .unk13 = 15,
    .unk14 = 11,
    .unk15 = 1,
    .unk16 = 8,
    .unk17 = 12,
    .saveBlock2Size = sizeof(struct SaveBlock2),
    .saveBlock1Size = sizeof(struct SaveBlock1),
    .partyCountOffset = offsetof(struct SaveBlock1, playerPartyCount),
    .partyOffset = offsetof(struct SaveBlock1, playerParty),
    .warpFlagsOffset = offsetof(struct SaveBlock2, specialSaveWarp),
    .trainerIdOffset = offsetof(struct SaveBlock2, playerTrainerId),
    .playerNameOffset = offsetof(struct SaveBlock2, playerName),
    .playerGenderOffset = offsetof(struct SaveBlock2, playerGender),
    .battleTowerStatusOffset = offsetof(struct SaveBlock2, battleTower.challengeStatus[BATTLE_TOWER_LVL_50]),
    .battleTowerStatusOffset2 = offsetof(struct SaveBlock2, battleTower.challengeStatus[BATTLE_TOWER_LVL_100]),
    .externalEventFlagsOffset = offsetof(struct SaveBlock1, externalEventFlags),
    .externalEventDataOffset = offsetof(struct SaveBlock1, externalEventData),
    .unk18 = 0x00000000,
    .speciesInfo = NULL,
    .abilityNames = NULL,
    .abilityDescriptions = NULL,
    .items = NULL,
    .moves = NULL,
    .ballGfx = NULL,
    .ballPalettes = NULL,
    .gcnLinkFlagsOffset = 0,
    .gameClearFlag = 0,
    .ribbonFlag = 0,
    .bagCountItems = 0,
    .bagCountKeyItems = 0,
    .bagCountPokeballs = 0,
    .bagCountTMHMs = 0,
    .bagCountBerries = 0,
    .pcItemsCount = 0,
    .pcItemsOffset = 0,
    .giftRibbonsOffset = 0,
    .enigmaBerryOffset = 0,
    .enigmaBerrySize = 0,
    .moveDescriptions = NULL,
    .unk20 = 0xFFFFFFFF,
};
#endif // !ENGLISH
