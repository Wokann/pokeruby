#ifndef GUARD_ITEM_MENU_ICONS_H
#define GUARD_ITEM_MENU_ICONS_H

extern const struct CompressedSpriteSheet gBagMaleSpriteSheet;
extern const struct CompressedSpriteSheet gBagFemaleSpriteSheet;
extern const struct CompressedSpritePalette gBagPaletteTable;
extern const struct CompressedSpriteSheet gBerryCheckCircleSpriteSheet;
extern const struct CompressedSpritePalette gBerryCheckCirclePaletteTable;
extern const u8 gDebugEnigmaBerry_Gfx[];
extern const u16 gDebugEnigmaBerry_Pal[];

void AddBagVisualSprite(void);
void AddSwitchPocketRotatingBallSprite(u8 rotationDirection);
void RemoveSwitchPocketRotatingBallSprite(void);
u8 CreateBerryTagSprite(u8 berryId, s16 x, s16 y);
void FreeBerryTagSpritePalette(void);
u8 CreateSpinningBerrySprite(u8 berryId, u8 x, u8 y, bool8 startAffine);
u8 CreateBerryFlavorCircleSprite(s16 x);

#endif // GUARD_ITEM_MENU_ICONS_H
