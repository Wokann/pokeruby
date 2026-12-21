#ifndef GUARD_DATA_MENU_CURSOR_H
#define GUARD_DATA_MENU_CURSOR_H

#if !ENGLISH
const u8 OutlineCursorTiles_00[] = INCGFX_U8("graphics/interface/german/outline_cursor_00.png", ".4bpp");
const u8 OutlineCursorTiles_01[] = INCGFX_U8("graphics/interface/german/outline_cursor_01.png", ".4bpp");
const u8 OutlineCursorTiles_02[] = INCGFX_U8("graphics/interface/german/outline_cursor_02.png", ".4bpp");
const u8 OutlineCursorTiles_03[] = INCGFX_U8("graphics/interface/german/outline_cursor_03.png", ".4bpp");
const u8 OutlineCursorTiles_04[] = INCGFX_U8("graphics/interface/german/outline_cursor_04.png", ".4bpp");
const u8 OutlineCursorTiles_05[] = INCGFX_U8("graphics/interface/german/outline_cursor_05.png", ".4bpp");
const u8 OutlineCursorTiles_06[] = INCGFX_U8("graphics/interface/german/outline_cursor_06.png", ".4bpp");
const u8 OutlineCursorTiles_07[] = INCGFX_U8("graphics/interface/german/outline_cursor_07.png", ".4bpp");
const u8 OutlineCursorTiles_08[] = INCGFX_U8("graphics/interface/german/outline_cursor_08.png", ".4bpp");
const u8 OutlineCursorTiles_09[] = INCGFX_U8("graphics/interface/german/outline_cursor_09.png", ".4bpp");
const u8 OutlineCursorTiles_10[] = INCGFX_U8("graphics/interface/german/outline_cursor_10.png", ".4bpp");
const u8 OutlineCursorTiles_11[] = INCGFX_U8("graphics/interface/german/outline_cursor_11.png", ".4bpp");
const u8 OutlineCursorTiles_12[] = INCGFX_U8("graphics/interface/german/outline_cursor_12.png", ".4bpp");
const u8 OutlineCursorTiles_13[] = INCGFX_U8("graphics/interface/german/outline_cursor_13.png", ".4bpp");
const u8 OutlineCursorTiles_14[] = INCGFX_U8("graphics/interface/german/outline_cursor_14.png", ".4bpp");
const u8 OutlineCursorTiles_15[] = INCGFX_U8("graphics/interface/german/outline_cursor_15.png", ".4bpp");
#else
const u8 OutlineCursorTiles_00[] = INCGFX_U8("graphics/interface/outline_cursor_00.png", ".4bpp");
const u8 OutlineCursorTiles_01[] = INCGFX_U8("graphics/interface/outline_cursor_01.png", ".4bpp");
const u8 OutlineCursorTiles_02[] = INCGFX_U8("graphics/interface/outline_cursor_02.png", ".4bpp");
const u8 OutlineCursorTiles_03[] = INCGFX_U8("graphics/interface/outline_cursor_03.png", ".4bpp");
const u8 OutlineCursorTiles_04[] = INCGFX_U8("graphics/interface/outline_cursor_04.png", ".4bpp");
const u8 OutlineCursorTiles_05[] = INCGFX_U8("graphics/interface/outline_cursor_05.png", ".4bpp");
const u8 OutlineCursorTiles_06[] = INCGFX_U8("graphics/interface/outline_cursor_06.png", ".4bpp");
const u8 OutlineCursorTiles_07[] = INCGFX_U8("graphics/interface/outline_cursor_07.png", ".4bpp");
const u8 OutlineCursorTiles_08[] = INCGFX_U8("graphics/interface/outline_cursor_08.png", ".4bpp");
const u8 OutlineCursorTiles_09[] = INCGFX_U8("graphics/interface/outline_cursor_09.png", ".4bpp");
const u8 OutlineCursorTiles_10[] = INCGFX_U8("graphics/interface/outline_cursor_10.png", ".4bpp");
const u8 OutlineCursorTiles_11[] = INCGFX_U8("graphics/interface/outline_cursor_11.png", ".4bpp");
const u8 OutlineCursorTiles_12[] = INCGFX_U8("graphics/interface/outline_cursor_12.png", ".4bpp");
const u8 OutlineCursorTiles_13[] = INCGFX_U8("graphics/interface/outline_cursor_13.png", ".4bpp");
const u8 OutlineCursorTiles_14[] = INCGFX_U8("graphics/interface/outline_cursor_14.png", ".4bpp");
const u8 OutlineCursorTiles_15[] = INCGFX_U8("graphics/interface/outline_cursor_15.png", ".4bpp");
#endif

const struct OamData gOamData_OutlineCursor = {
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(8x16)
};
const struct OamData gOamData_OutlineCursorWindow = {
    .objMode = ST_OAM_OBJ_WINDOW,
    .shape = SPRITE_SHAPE(8x16)
};
const struct OamData gOamData_BlendedOutlineCursor = {
    .objMode = ST_OAM_OBJ_NORMAL,
    .shape = SPRITE_SHAPE(8x16)
};

const union AnimCmd gSpriteAnim_OutlineCursor[] = {
    ANIMCMD_FRAME(0, 63),
    ANIMCMD_END
};

const union AnimCmd *const gSpriteAnimTable_OutlineCursor[] = {
    gSpriteAnim_OutlineCursor
};

const struct SpriteSheet gOutlineCursorSpriteSheets[] = {
    { OutlineCursorTiles_00, sizeof(OutlineCursorTiles_00), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_01, sizeof(OutlineCursorTiles_01), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_02, sizeof(OutlineCursorTiles_02), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_03, sizeof(OutlineCursorTiles_03), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_04, sizeof(OutlineCursorTiles_04), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_05, sizeof(OutlineCursorTiles_05), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_06, sizeof(OutlineCursorTiles_06), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_07, sizeof(OutlineCursorTiles_07), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_08, sizeof(OutlineCursorTiles_08), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_09, sizeof(OutlineCursorTiles_09), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_10, sizeof(OutlineCursorTiles_10), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_11, sizeof(OutlineCursorTiles_11), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_12, sizeof(OutlineCursorTiles_12), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_13, sizeof(OutlineCursorTiles_13), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_14, sizeof(OutlineCursorTiles_14), GFXTAG_OUTLINE_CURSOR },
    { OutlineCursorTiles_15, sizeof(OutlineCursorTiles_15), GFXTAG_OUTLINE_CURSOR }
};

const struct SpriteSheet gBlendedOutlineCursorSpriteSheets[] = {
    { OutlineCursorTiles_00, sizeof(OutlineCursorTiles_00), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_01, sizeof(OutlineCursorTiles_01), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_02, sizeof(OutlineCursorTiles_02), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_03, sizeof(OutlineCursorTiles_03), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_04, sizeof(OutlineCursorTiles_04), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_05, sizeof(OutlineCursorTiles_05), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_06, sizeof(OutlineCursorTiles_06), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_07, sizeof(OutlineCursorTiles_07), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_08, sizeof(OutlineCursorTiles_08), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_09, sizeof(OutlineCursorTiles_09), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_10, sizeof(OutlineCursorTiles_10), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_11, sizeof(OutlineCursorTiles_11), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_12, sizeof(OutlineCursorTiles_12), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_13, sizeof(OutlineCursorTiles_13), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_14, sizeof(OutlineCursorTiles_14), GFXTAG_BLENDED_OUTLINE_CURSOR },
    { OutlineCursorTiles_15, sizeof(OutlineCursorTiles_15), GFXTAG_BLENDED_OUTLINE_CURSOR }
};

const struct SpritePalette gOutlineCursorSpritePalette = {
    sMenuCursorPalette, PALTAG_OUTLINE_CURSOR
};
const struct SpritePalette gBlendedOutlineCursorSpritePalette = {
    sMenuCursorPalette, PALTAG_BLENDED_OUTLINE_CURSOR
};

const struct SpriteTemplate gOutlineCursorSpriteTemplates[] = {
    {
        GFXTAG_OUTLINE_CURSOR, PALTAG_OUTLINE_CURSOR, &gOamData_OutlineCursor, gSpriteAnimTable_OutlineCursor, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    }, {
        GFXTAG_OUTLINE_CURSOR, TAG_NONE, &gOamData_OutlineCursor, gSpriteAnimTable_OutlineCursor, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    }, {
        GFXTAG_OUTLINE_CURSOR, TAG_NONE, &gOamData_OutlineCursorWindow, gSpriteAnimTable_OutlineCursor, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    }
};
const struct SpriteTemplate gBlendedOutlineCursorSpriteTemplates[] = {
    {
        GFXTAG_BLENDED_OUTLINE_CURSOR, PALTAG_BLENDED_OUTLINE_CURSOR, &gOamData_BlendedOutlineCursor, gSpriteAnimTable_OutlineCursor, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    }, {
        GFXTAG_BLENDED_OUTLINE_CURSOR, TAG_NONE, &gOamData_BlendedOutlineCursor, gSpriteAnimTable_OutlineCursor, NULL, gDummySpriteAffineAnimTable, SpriteCallbackDummy
    }
};


#if !ENGLISH
const struct Subsprite gSubsprites_BlendedOutlineCursor_Width0Or1[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width2[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {   9, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width3[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {   9, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {  17, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width4[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  25, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width5[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width6[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {   9, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  41, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width7[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  17, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  49, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width8[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  25, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  57, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width9[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  65, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width10[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {   9, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  41, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  73, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width11[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  49, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  81, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width12[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  57, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  89, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width13[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  65, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  97, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width14[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {   9, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  41, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  73, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    { 105, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width15[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  65, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  81, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    { 113, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width16[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  65, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  89, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    { 121, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width17[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  33, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  65, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  97, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    { 129, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width18[] = {
    {  -1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 0, 0 },
    {   1, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 4, 0 },
    {   9, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  41, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  73, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    { 105, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    { 137, -1, SPRITE_SHAPE(8x32), SPRITE_SIZE(8x32), 8, 0 }
};

const struct Subsprite gSubsprites_OutlineCursorWindow[] = {
    {  -1, -1, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   7, -1, SPRITE_SHAPE(32x32), SPRITE_SIZE(32x32), 12, 0 },
    {  35, -1, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 8, 0 }
};

#else
const struct Subsprite gSubsprites_BlendedOutlineCursor_Width0Or1[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width2[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {   9, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width3[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {   9, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {  17, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width4[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  25, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width5[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width6[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {   9, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  41, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width7[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  17, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  49, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width8[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  25, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  57, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width9[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  65, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width10[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {   9, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  41, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  73, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width11[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  49, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  81, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width12[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  57, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  89, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width13[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  65, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  97, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width14[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {   9, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  41, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  73, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    { 105, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width15[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  65, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  81, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    { 113, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width16[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  65, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  89, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    { 121, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width17[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  33, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  65, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  97, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    { 129, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_BlendedOutlineCursor_Width18[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 2, 0 },
    {   9, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  41, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  73, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    { 105, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    { 137, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite gSubsprites_OutlineCursorWindow[] = {
    {  -1, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 0, 0 },
    {   7, 0, SPRITE_SHAPE(32x16), SPRITE_SIZE(32x16), 6, 0 },
    {  35, 0, SPRITE_SHAPE(8x16), SPRITE_SIZE(8x16), 4, 0 }
};

const struct Subsprite *const gBlendedOutlineCursorSubspritePointers[] = {
    gSubsprites_BlendedOutlineCursor_Width0Or1,
    gSubsprites_BlendedOutlineCursor_Width0Or1,
    gSubsprites_BlendedOutlineCursor_Width2,
    gSubsprites_BlendedOutlineCursor_Width3,
    gSubsprites_BlendedOutlineCursor_Width4,
    gSubsprites_BlendedOutlineCursor_Width5,
    gSubsprites_BlendedOutlineCursor_Width6,
    gSubsprites_BlendedOutlineCursor_Width7,
    gSubsprites_BlendedOutlineCursor_Width8,
    gSubsprites_BlendedOutlineCursor_Width9,
    gSubsprites_BlendedOutlineCursor_Width10,
    gSubsprites_BlendedOutlineCursor_Width11,
    gSubsprites_BlendedOutlineCursor_Width12,
    gSubsprites_BlendedOutlineCursor_Width13,
    gSubsprites_BlendedOutlineCursor_Width14,
    gSubsprites_BlendedOutlineCursor_Width15,
    gSubsprites_BlendedOutlineCursor_Width16,
    gSubsprites_BlendedOutlineCursor_Width17,
    gSubsprites_BlendedOutlineCursor_Width18
};

#endif
const struct Subsprite *const gOutlineCursorWindowSubspritePointers[] = {
    gSubsprites_OutlineCursorWindow
};

const struct SubspriteTable gDynamicOutlineCursorSubspriteTables[] = {
    {1, sMenuCursorSubsprites},
    {1, sMenuCursorSubsprites},
    {2, sMenuCursorSubsprites},
    {3, sMenuCursorSubsprites},
    {4, sMenuCursorSubsprites},
    {5, sMenuCursorSubsprites},
    {6, sMenuCursorSubsprites},
    {7, sMenuCursorSubsprites},
    {8, sMenuCursorSubsprites},
    {9, sMenuCursorSubsprites},
    {10, sMenuCursorSubsprites},
    {11, sMenuCursorSubsprites},
    {12, sMenuCursorSubsprites},
    {13, sMenuCursorSubsprites},
    {14, sMenuCursorSubsprites},
    {15, sMenuCursorSubsprites},
    {LANG_VAL(1, 16, 16, 16, 16), sMenuCursorSubsprites},
    {17, sMenuCursorSubsprites},
    {18, sMenuCursorSubsprites},
    {19, sMenuCursorSubsprites},
    {20, sMenuCursorSubsprites},
    {21, sMenuCursorSubsprites},
    {22, sMenuCursorSubsprites},
    {23, sMenuCursorSubsprites},
    {24, sMenuCursorSubsprites},
    {25, sMenuCursorSubsprites},
    {26, sMenuCursorSubsprites},
    {27, sMenuCursorSubsprites},
    {28, sMenuCursorSubsprites},
    {29, sMenuCursorSubsprites},
    {30, sMenuCursorSubsprites},
    {31, sMenuCursorSubsprites}
};

const struct SubspriteTable gBlendedOutlineCursorSubspriteTables[] = {
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width0Or1), gSubsprites_BlendedOutlineCursor_Width0Or1},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width0Or1), gSubsprites_BlendedOutlineCursor_Width0Or1},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width2), gSubsprites_BlendedOutlineCursor_Width2},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width3), gSubsprites_BlendedOutlineCursor_Width3},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width4), gSubsprites_BlendedOutlineCursor_Width4},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width5), gSubsprites_BlendedOutlineCursor_Width5},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width6), gSubsprites_BlendedOutlineCursor_Width6},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width7), gSubsprites_BlendedOutlineCursor_Width7},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width8), gSubsprites_BlendedOutlineCursor_Width8},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width9), gSubsprites_BlendedOutlineCursor_Width9},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width10), gSubsprites_BlendedOutlineCursor_Width10},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width11), gSubsprites_BlendedOutlineCursor_Width11},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width12), gSubsprites_BlendedOutlineCursor_Width12},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width13), gSubsprites_BlendedOutlineCursor_Width13},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width14), gSubsprites_BlendedOutlineCursor_Width14},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width15), gSubsprites_BlendedOutlineCursor_Width15},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width16), gSubsprites_BlendedOutlineCursor_Width16},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width17), gSubsprites_BlendedOutlineCursor_Width17},
    {ARRAY_COUNT(gSubsprites_BlendedOutlineCursor_Width18), gSubsprites_BlendedOutlineCursor_Width18}
};

const struct SubspriteTable gOutlineCursorWindowSubspriteTable[] = {
    {3, sMenuCursorSubsprites}
};

#if !ENGLISH
const struct Subsprite gOutlineCursorSubspriteTemplate_Left = {
    .y = -1, .shape = SPRITE_SHAPE(8x32), .size = SPRITE_SIZE(8x32)
};

const struct Subsprite gOutlineCursorSubspriteTemplate_Right = {
    .y = -1, .shape = SPRITE_SHAPE(8x32), .size = SPRITE_SIZE(8x32), .tileOffset = 8
};

const struct Subsprite gOutlineCursorSubspriteTemplate_BodyLarge = {
    .y = -1, .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .tileOffset = 12
};

const struct Subsprite gOutlineCursorSubspriteTemplate_BodySmall = {
    .y = -1, .shape = SPRITE_SHAPE(8x32), .size = SPRITE_SIZE(8x32), .tileOffset = 4
};

const struct Subsprite gOutlineCursorSubsprite_Left = {
    .y = -1, .shape = SPRITE_SHAPE(8x32), .size = SPRITE_SIZE(8x32)
};

const struct Subsprite gOutlineCursorSubsprite_BodyLarge = {
    .y = -1, .shape = SPRITE_SHAPE(32x32), .size = SPRITE_SIZE(32x32), .tileOffset = 12
};

const struct Subsprite gOutlineCursorSubsprite_BodySmall = {
    .y = -1, .shape = SPRITE_SHAPE(8x32), .size = SPRITE_SIZE(8x32), .tileOffset = 4
};

const struct Subsprite gOutlineCursorSubsprite_Right = {
    .y = -1, .shape = SPRITE_SHAPE(8x32), .size = SPRITE_SIZE(8x32), .tileOffset = 8
};
#else
const struct Subsprite gOutlineCursorSubspriteTemplate_Left = {
    .shape = SPRITE_SHAPE(8x16)
};

const struct Subsprite gOutlineCursorSubspriteTemplate_Right = {
    .shape = SPRITE_SHAPE(8x16), .tileOffset = 4
};

const struct Subsprite gOutlineCursorSubspriteTemplate_BodyLarge = {
    .shape = SPRITE_SHAPE(32x16), .size = SPRITE_SIZE(32x16), .tileOffset = 6
};

const struct Subsprite gOutlineCursorSubspriteTemplate_BodySmall = {
    .shape = SPRITE_SHAPE(8x16), .tileOffset = 2
};

const struct Subsprite gOutlineCursorSubsprite_BodyLarge = {
    .shape = SPRITE_SHAPE(32x16), .size = SPRITE_SIZE(32x16), .tileOffset = 6
};

const struct Subsprite gOutlineCursorSubsprite_BodySmall = {
    .shape = SPRITE_SHAPE(8x16), .tileOffset = 2
};

const struct Subsprite gOutlineCursorSubsprite_Right = {
    .shape = SPRITE_SHAPE(8x16), .tileOffset = 4
};
#endif

#endif //GUARD_DATA_MENU_CURSOR_H
