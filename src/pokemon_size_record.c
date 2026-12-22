#include "global.h"
#include "data.h"
#include "event_data.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_size_record.h"
#include "string_util.h"
#include "text.h"
#include "constants/party_menu.h"
#include "constants/pokemon_size_record.h"
#include "constants/species.h"

#define DEFAULT_MAX_SIZE 0x8100

const u16 gContestResultsPaletteBank10_Duplicate[] = INCGFX_U16("graphics/contest/results_screen/palette_bank10_duplicate.pal", ".gbapal");

struct MonSizeRange
{
    u16 baseScale;
    u8 divisor;
    u16 minHash;
};

static const struct MonSizeRange sBigMonSizeTable[] =
{
    {  290,   1,      0 },
    {  300,   1,     10 },
    {  400,   2,    110 },
    {  500,   4,    310 },
    {  600,  20,    710 },
    {  700,  50,   2710 },
    {  800, 100,   7710 },
    {  900, 150,  17710 },
    { 1000, 150,  32710 },
    { 1100, 100,  47710 },
    { 1200,  50,  57710 },
    { 1300,  20,  62710 },
    { 1400,   5,  64710 },
    { 1500,   2,  65210 },
    { 1600,   1,  65410 },
    { 1700,   1,  65510 },
};

extern const u8 gText_Marco[];

#define CM_PER_INCH 2.54

// These two-argument GetMonData calls read scalar fields. Without UBFIX,
// GetMonData2 aliases a function with an incompatible signature (UB).
static u32 GetMonSizeHash(struct Pokemon *pkmn)
{
    u16 personality = GetMonData(pkmn, MON_DATA_PERSONALITY);
    u16 hpIV = GetMonData(pkmn, MON_DATA_HP_IV) & 0xF;
    u16 attackIV = GetMonData(pkmn, MON_DATA_ATK_IV) & 0xF;
    u16 defenseIV = GetMonData(pkmn, MON_DATA_DEF_IV) & 0xF;
    u16 speedIV = GetMonData(pkmn, MON_DATA_SPEED_IV) & 0xF;
    u16 spAtkIV = GetMonData(pkmn, MON_DATA_SPATK_IV) & 0xF;
    u16 spDefIV = GetMonData(pkmn, MON_DATA_SPDEF_IV) & 0xF;
    u32 hibyte = ((attackIV ^ defenseIV) * hpIV) ^ (personality & 0xFF);
    u32 lobyte = ((spAtkIV ^ spDefIV) * speedIV) ^ (personality >> 8);

    return (hibyte << 8) + lobyte;
}

static u8 TranslateBigMonSizeTableIndex(u16 sizeHash)
{
    u8 i;

    for (i = 1; i < (int)ARRAY_COUNT(sBigMonSizeTable) - 1; i++)
    {
        if (sizeHash < sBigMonSizeTable[i].minHash)
            return i - 1;
    }
    return i;
}

static u32 GetMonSize(u16 species, u16 sizeHash)
{
    u64 divisor;
    u64 minHash;
    u64 scale;
    u32 height;
    u32 rangeIndex;

    height = GetPokedexHeightWeight(SpeciesToNationalPokedexNum(species), 0);
    rangeIndex = TranslateBigMonSizeTableIndex(sizeHash);
    scale = sBigMonSizeTable[rangeIndex].baseScale;
    divisor = sBigMonSizeTable[rangeIndex].divisor;
    minHash = sBigMonSizeTable[rangeIndex].minHash;
    scale += (sizeHash - minHash) / divisor;
    return height * scale / 10;
}

static void FormatMonSizeRecord(u8 *string, u32 size)
{
    u8 decimalPoint[] = LANGUAGE_STRING(".", ",", ",", ",", ",");

#ifdef UNITS_IMPERIAL
    //Convert size from centimeters to inches
    size = (f64)(size * 10) / (CM_PER_INCH * 10);
#endif

    string = ConvertIntToDecimalStringN(string, size / 10, STR_CONV_MODE_LEFT_ALIGN, 8);
    string = StringAppend(string, decimalPoint);
    ConvertIntToDecimalStringN(string, size % 10, STR_CONV_MODE_LEFT_ALIGN, 1);
}

static u8 CompareMonSize(u16 species, u16 *sizeRecord)
{
    if (gSpecialVar_Result == PARTY_NOTHING_CHOSEN)
    {
        return COMPARE_SIZE_NONE;
    }
    else
    {
        struct Pokemon *pkmn = &gPlayerParty[gSpecialVar_Result];

        if (GetMonData(pkmn, MON_DATA_IS_EGG) == TRUE || GetMonData(pkmn, MON_DATA_SPECIES) != species)
        {
            return COMPARE_SIZE_INCORRECT_SPECIES;
        }
        else
        {
            u32 oldSize;
            u32 newSize;
            u16 sizeParams;

            *(&sizeParams) = GetMonSizeHash(pkmn);
            newSize = GetMonSize(species, sizeParams);
            oldSize = GetMonSize(species, *sizeRecord);
            FormatMonSizeRecord(gStringVar2, newSize);
            if (newSize <= oldSize)
            {
                return COMPARE_SIZE_SMALLER;
            }
            else
            {
                *sizeRecord = sizeParams;
                return COMPARE_SIZE_LARGER;
            }
        }
    }
}

// Stores species name in gStringVar1, trainer's name in gStringVar2, and size in gStringVar3
static void GetMonSizeRecordInfo(u16 species, u16 *sizeRecord)
{
    u32 size = GetMonSize(species, *sizeRecord);

    FormatMonSizeRecord(gStringVar3, size);
    StringCopy(gStringVar1, gSpeciesNames[species]);
    if (*sizeRecord == DEFAULT_MAX_SIZE)
        StringCopy(gStringVar2, gText_Marco);
    else
        StringCopy(gStringVar2, gSaveBlock2.playerName);
}

void InitShroomishSizeRecord(void)
{
    VarSet(VAR_SHROOMISH_SIZE_RECORD, DEFAULT_MAX_SIZE);
}

void GetShroomishSizeRecordInfo(void)
{
    u16 *sizeRecord = GetVarPointer(VAR_SHROOMISH_SIZE_RECORD);

    GetMonSizeRecordInfo(SPECIES_SHROOMISH, sizeRecord);
}

void CompareShroomishSize(void)
{
    u16 *sizeRecord = GetVarPointer(VAR_SHROOMISH_SIZE_RECORD);

    gSpecialVar_Result = CompareMonSize(SPECIES_SHROOMISH, sizeRecord);
}

void InitBarboachSizeRecord(void)
{
    VarSet(VAR_BARBOACH_SIZE_RECORD, DEFAULT_MAX_SIZE);
}

void GetBarboachSizeRecordInfo(void)
{
    u16 *sizeRecord = GetVarPointer(VAR_BARBOACH_SIZE_RECORD);

    GetMonSizeRecordInfo(SPECIES_BARBOACH, sizeRecord);
}

void CompareBarboachSize(void)
{
    u16 *sizeRecord = GetVarPointer(VAR_BARBOACH_SIZE_RECORD);

    gSpecialVar_Result = CompareMonSize(SPECIES_BARBOACH, sizeRecord);
}
