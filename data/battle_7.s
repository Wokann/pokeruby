#include "constants/pokemon.h"

	.include "asm/macros.inc"
	.include "constants/constants.inc"

#define PALTAG_SHADOW 55039
#define GFXTAG_SHADOW 55129

#define BATTLER_OFFSET(i) (gSharedMem + 0x8000 + MON_PIC_SIZE * (i))

	.section .rodata

	.align 2
gSpriteSheet_EnemyShadow:: @ 81FAF24
	obj_tiles gEnemyMonShadow_Gfx, 128, GFXTAG_SHADOW

	.align 2
sOamData_EnemyShadow: @ 81FAF2C
	.2byte OAM_AFFINE_NONE | OAM_OBJ_NORMAL | OAM_MOSAIC_OFF | OAM_4BPP | OAM_H_RECTANGLE
	.2byte (OAM_SIZE_32x8 >> 16)
	.2byte 0x0C00

	.align 2
gSpriteTemplate_EnemyShadow:: @ 81FAF34
	spr_template GFXTAG_SHADOW, PALTAG_SHADOW, sOamData_EnemyShadow, gDummySpriteAnimTable, NULL, gDummySpriteAffineAnimTable, SpriteCB_SetInvisible

	.align 2
gMonSpriteGfx_Sprite_ptr:: @ 81FAF4C
	.4byte BATTLER_OFFSET(0 * MAX_MON_PIC_FRAMES)
	.4byte BATTLER_OFFSET(1 * MAX_MON_PIC_FRAMES)
	.4byte BATTLER_OFFSET(2 * MAX_MON_PIC_FRAMES)
	.4byte BATTLER_OFFSET(3 * MAX_MON_PIC_FRAMES)
