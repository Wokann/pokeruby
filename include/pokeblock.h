#ifndef GUARD_POKEBLOCK_H
#define GUARD_POKEBLOCK_H

#define TAG_POKEBLOCK       14818

enum
{
    PBLOCK_CLR_NONE,
    PBLOCK_CLR_RED = 1,
    PBLOCK_CLR_BLUE,
    PBLOCK_CLR_PINK,
    PBLOCK_CLR_GREEN,
    PBLOCK_CLR_YELLOW,
    PBLOCK_CLR_PURPLE,
    PBLOCK_CLR_INDIGO,
    PBLOCK_CLR_BROWN,
    PBLOCK_CLR_LITE_BLUE,
    PBLOCK_CLR_OLIVE,
    PBLOCK_CLR_GRAY,
    PBLOCK_CLR_BLACK,
    PBLOCK_CLR_WHITE,
    PBLOCK_CLR_GOLD,
};

#ifndef __ASSEMBLER__
enum
{
    PBLOCK_COLOR,
    PBLOCK_SPICY,
    PBLOCK_DRY,
    PBLOCK_SWEET,
    PBLOCK_BITTER,
    PBLOCK_SOUR,
    PBLOCK_FEEL,
};

enum
{
    PBLOCK_CASE_BAG,
    PBLOCK_CASE_FIELD,
    PBLOCK_CASE_BATTLE,
    PBLOCK_CASE_FEEDER,
};

#include "main.h"

// use pokeblock
extern u8 gPokeblockMonId;
extern s16 gPokeblockGain;

void ChooseMonToGivePokeblock(struct Pokeblock *pokeblock, MainCallback callback);
u8 GetPartyIdFromSelectionId_(u8 selectionId);

// pokeblock feed
void PreparePokeblockFeedScene(void);

// pokeblock
extern const s8 gPokeblockFlavorCompatibilityTable[NUM_NATURES * FLAVOR_COUNT];
extern const u8 *const gPokeblockNames[];
extern const struct CompressedSpriteSheet gPokeblockCase_SpriteSheet;
extern const struct CompressedSpritePalette gPokeblockCase_SpritePal;

void CB2_InitPokeblockMenu(void);
void OpenPokeblockCaseInBattle(void);
void OpenPokeblockCaseOnFeeder(void);
u8 CreatePokeblockCaseSprite(s16 x, s16 y, u8 subpriority);
void ClearPokeblocks(void);
u8 GetHighestPokeblocksFlavorLevel(const struct Pokeblock *pokeblock);
u8 GetPokeblocksFeel(const struct Pokeblock *pokeblock);
void SetPokeblockCaseContext(u8 caseId);
s8 GetFirstFreePokeblockSlot(void);
bool8 AddPokeblock(const struct Pokeblock *pokeblock);
bool8 TryClearPokeblock(u8 pokeblockIdx);
s16 GetPokeblockData(const struct Pokeblock *pokeblock, u8 field);
s16 PokeblockGetGain(u8 nature, const struct Pokeblock *pokeblock);
void PokeblockCopyName(const struct Pokeblock *pokeblock, u8 *dest);
bool8 CopyMonFavoritePokeblockName(u8 nature, u8 *dest);

#if DEBUG
void Debug_FillPokeblockCase(void);
#endif

#endif // __ASSEMBLER__

#endif // GUARD_POKEBLOCK_H
