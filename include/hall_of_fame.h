#ifndef GUARD_HALL_OF_FAME_H
#define GUARD_HALL_OF_FAME_H

void CB2_DoHallOfFameScreen(void);
void CB2_DoHallOfFameScreenDontSaveData(void);
void PrepareHallOfFameMonPicSpriteTemplate(u16 paletteTag, u8 spriteSlot);
void CB2_DoHallOfFamePC(void);
void PrepareHallOfFameTrainerPicSpriteTemplate(u16 paletteTag, u8 spriteSlot);

// hof_pc.c
void ReturnFromHallOfFamePC(void);

#endif // GUARD_HALL_OF_FAME_H
