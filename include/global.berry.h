#ifndef GUARD_GLOBAL_BERRY_H
#define GUARD_GLOBAL_BERRY_H

#define BERRY_NAME_LENGTH 6
#define BERRY_ITEM_EFFECT_COUNT 18
#define ENIGMA_BERRY_PIC_SIZE ((6 * 6) * TILE_SIZE_4BPP)
#define ENIGMA_BERRY_PALETTE_COLOR_COUNT 16

struct Berry
{
    u8 name[BERRY_NAME_LENGTH + 1];
    u8 firmness;
    u16 size;
    u8 maxYield;
    u8 minYield;
    const u8 *description1;
    const u8 *description2;
    u8 stageDuration;
    u8 spicy;
    u8 dry;
    u8 sweet;
    u8 bitter;
    u8 sour;
    u8 smoothness;
};

struct EnigmaBerry
{
    /*0x000*/ struct Berry berry;
    /*0x01C*/ u8 pic[ENIGMA_BERRY_PIC_SIZE];
    /*0x49C*/ u16 palette[ENIGMA_BERRY_PALETTE_COLOR_COUNT];
    /*0x4BC*/ u8 description1[45];
    /*0x4E9*/ u8 description2[45];
    /*0x516*/ u8 itemEffect[BERRY_ITEM_EFFECT_COUNT];
    /*0x528*/ u8 holdEffect;
    /*0x529*/ u8 holdEffectParam;
    /*0x52C*/ u32 checksum;
};

struct BattleEnigmaBerry
{
    /*0x00*/ u8 name[BERRY_NAME_LENGTH + 1];
    /*0x07*/ u8 holdEffect;
    /*0x08*/ u8 itemEffect[BERRY_ITEM_EFFECT_COUNT];
    /*0x1A*/ u8 holdEffectParam;
};

struct BerryTree
{
    u8 berry;
    u8 stage:7;
    bool8 stopGrowth:1;
    u16 minutesUntilNextStage;
    u8 berryYield;
    u8 regrowthCount:4;
    u8 watered1:1;
    u8 watered2:1;
    u8 watered3:1;
    u8 watered4:1;
};

#endif // GUARD_GLOBAL_BERRY_H
