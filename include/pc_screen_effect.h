#ifndef GUARD_PC_SCREEN_EFFECT_H
#define GUARD_PC_SCREEN_EFFECT_H

struct PCScreenEffectStruct
{
    /*0x00*/ u16 tileTag;
    /*0x02*/ u16 paletteTag;
    /*0x04*/ u16 horzIncrement;
    /*0x06*/ u16 vertIncrement;
    /*0x08*/ u16 state;
    /*0x0A*/ u16 spritesFinished;
    /*0x0C*/ s16 revealHalfHeight;
    /*0x10*/ u32 selectedPalettes;
};

#endif //GUARD_PC_SCREEN_EFFECT_H
