#include "global.h"
#include "constants/rgb.h"
#include "constants/easy_chat.h"
#include "constants/event_objects.h"
#include "data.h"
#include "decompress.h"
#include "easy_chat.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_message_box.h"
#include "graphics.h"
#include "menu.h"
#include "palette.h"
#include "pokedex.h"
#include "random.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "trig.h"
#include "scanline_effect.h"
#include "data/text/easy_chat/group_words.h"
#include "data/easy_chat/easy_chat_words_by_letter.h"
#include "data/text/easy_chat/group_sizes.h"
#include "data/text/easy_chat/group_orders.h"
#include "data/text/easy_chat/group_name_table.h"

extern void WriteRectCpu();
extern void CopyTilemapRectFixedWidth(void *, u16, u16, const void *, u16, u16, u16, u16);

void CreateMainCursorSprite(void);
void SpriteCB_Cursor(struct Sprite *);
void sub_80E8534(void);
void sub_80E85F8(struct Sprite *);
void sub_80E872C(struct Sprite *);
void sub_80E8760(struct Sprite *);
void CreateWordSelectCursorSprite(void);
void SpriteCB_WordSelectCursor(struct Sprite *);
void sub_80E8A7C(void);
void sub_80E8B78(struct Sprite *);
void sub_80E8FA4(void);
void sub_80E9198(u8);
void PrintEasyChatStdMessage(u8);
void sub_80E948C(void);
void PrintCurrentPhrase(void);
void sub_80E9620(u16, u16);
void sub_80E97C0(u16, u16);
void ResetLowerWindowScroll(void);
void sub_80E9A60(const u8 *, u16, u16);
void sub_80E9A7C(u8 *, u16);
void ClearWordSelectWindow(void);
void EraseWordSelectRows(u16);
u8 sub_80EA1E0(void);
void sub_80EA24C(void);
void sub_80EA348(void);
void sub_80EA4A4(void);
void sub_80EA5A0(void);
void sub_80EA704(void);
void sub_80EA764(void);
void sub_80EA7F4(void);
void sub_80EA8BC(void);
void sub_80EA948(void);
void sub_80EAA44(void);
void sub_80EAAD4(void);
void sub_80EABD4(u16 *, u16, u16, u16, u16, u16, u16, u16, u16);
void sub_80EAC0C(u16 *);
void sub_80EAC30(struct UnknownEasyChatStruct1 *, u16, u16, u16, u16, void *);
void sub_80EAC48(struct UnknownEasyChatStruct1 *);
void sub_80EACBC(void *, u16 *, struct UnknownEasyChatStruct1 *);
u8 *CopyEasyChatGroupName(u8 *, u8, int);
u8 *CopyEasyChatWordPadded(u8 *, u16, u16);
static bool8 IsEasyChatWordInvalid(u16);
static bool8 IsTrendySayingUnlocked(u8);
static u8 GetNumTrendySayingsUnlocked(void);
static u16 GetRandomUnlockedTrendySaying(void);
static bool8 EasyChatIsNationalPokedexEnabled(void);
static u16 GetRandomUnlockedEasyChatPokemon(void);

#define NUM_ALPHABET_ROWS    4
#define NUM_GROUP_NAME_ROWS  4
#define NUM_WORD_SELECT_ROWS 4
#define NUM_ALPHABET_COLUMNS    7
#define NUM_GROUP_NAME_COLUMNS  2
#define NUM_WORD_SELECT_COLUMNS 2

enum {
    GFXTAG_TRIANGLE_CURSOR,
    GFXTAG_RECTANGLE_CURSOR,
    GFXTAG_SCROLL_INDICATOR,
    GFXTAG_START_SELECT_BUTTONS,
};

enum {
    PALTAG_TRIANGLE_CURSOR,
    PALTAG_RECTANGLE_CURSOR,
};

enum {
    RECTCURSOR_ANIM_ON_GROUP,
    RECTCURSOR_ANIM_ON_BUTTON,
    RECTCURSOR_ANIM_ON_OTHERS,
    RECTCURSOR_ANIM_ON_LETTER,
};

EWRAM_DATA u8 gUnknown_020388AC = RECTCURSOR_ANIM_ON_GROUP;

static u8 gUnknown_03000740;

static const u16 sTriangleCursor_Pal[] = INCBIN_U16("graphics/easy_chat/triangle_cursor.gbapal");
const u16 gEasyChatRectangleCursor_Pal[] = INCBIN_U16("graphics/easy_chat/rectangle_cursor.gbapal");
static const u8 sScrollIndicator_Gfx[] = INCBIN_U8("graphics/easy_chat/scroll_indicator.4bpp");
static const u8 sStartSelectButtons_Gfx[] = INCBIN_U8("graphics/easy_chat/start_select_buttons.4bpp");
static const u16 sRSInterviewFrame_Pal[] = INCBIN_U16("graphics/easy_chat/interview_frame.gbapal");
static const u32 sRSInterviewFrame_Gfx[] = INCBIN_U32("graphics/easy_chat/interview_frame.4bpp.lz");
static const u8 sTriangleCursor_Gfx[] = INCBIN_U8("graphics/easy_chat/triangle_cursor.4bpp");

void LoadEasyChatGfx(void)
{
    struct SpriteSheet interviewSpriteSheets[] =
    {
        {sTriangleCursor_Gfx, sizeof(sTriangleCursor_Gfx), GFXTAG_TRIANGLE_CURSOR},
        {gEasyChatRectangleCursor_Gfx, 0x700, GFXTAG_RECTANGLE_CURSOR},
        {sScrollIndicator_Gfx, sizeof(sScrollIndicator_Gfx), GFXTAG_SCROLL_INDICATOR},
        {sStartSelectButtons_Gfx, sizeof(sStartSelectButtons_Gfx), GFXTAG_START_SELECT_BUTTONS},
        {NULL, 0, 0},
    };
    struct SpritePalette interviewSpritePalettes[] =
    {
        {sTriangleCursor_Pal, PALTAG_TRIANGLE_CURSOR},
        {gEasyChatRectangleCursor_Pal, PALTAG_RECTANGLE_CURSOR},
        {NULL, 0},
    };

    LoadSpriteSheets(interviewSpriteSheets);
    LoadSpritePalettes(interviewSpritePalettes);
    CreateMainCursorSprite();
    CreateWordSelectCursorSprite();
    sub_80E8A7C();
}

static const struct OamData sOamData_TriangleCursor =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_TriangleCursor =
{
    .tileTag = GFXTAG_TRIANGLE_CURSOR,
    .paletteTag = PALTAG_TRIANGLE_CURSOR,
    .oam = &sOamData_TriangleCursor,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Cursor,
};

void CreateMainCursorSprite(void)
{
    u8 spriteId;

    spriteId = CreateSprite(&sSpriteTemplate_TriangleCursor, 0, 0, 0);
    gSprites[spriteId].y = gEasyChatScreen->phraseFrameTop * 8 + 8;
    gSprites[spriteId].x = gEasyChatScreen->phraseFrameLeft * 8 + 4;
    gSprites[spriteId].data[0] = 0;
    gSprites[spriteId].data[1] = 0;
    gEasyChatScreen->mainCursorSprite = &gSprites[spriteId];
}

void SpriteCB_Cursor(struct Sprite *sprite)
{
    if (sprite->data[1] == 0)
    {
        if (gEasyChatScreen->mainCursorMoved)
        {
            u16 r5 = gEasyChatScreen->mainCursorRow;
            u16 r4 = gEasyChatScreen->mainCursorColumn;
            u16 r7 = 0;
            u16 i;

            for (i = 0; i < r4; i++)
                r7 += gEasyChatScreen->phraseWordSpacing[r5][i];

            if (r5 == gEasyChatScreen->numRows)
            {
                sprite->y = 96;
                sprite->x = (r4 * 7  + 3) * 8 + 4;
            }
            else
            {
                sprite->y = (gEasyChatScreen->phraseFrameTop + r5 * 2) * 8 + 8;
                sprite->x = (gEasyChatScreen->phraseFrameLeft + r7 + r4 * 11) * 8 + 4;
            }

            sprite->x2 = -6;
            sprite->data[0] = 0;
        }
        else
        {
            if (++sprite->data[0] > 2)
            {
                sprite->data[0] = 0;
                if (++sprite->x2 > 0)
                    sprite->x2 = -6;
            }
        }
    }
}

void sub_80E8398(u8 a)
{
    switch (a)
    {
    case 0:
        gEasyChatScreen->mainCursorSprite->data[1] = a;
        gEasyChatScreen->mainCursorSprite->x2 = a;
        gEasyChatScreen->mainCursorSprite->invisible = FALSE;
        break;
    case 1:
        gEasyChatScreen->mainCursorSprite->data[1] = a;
        gEasyChatScreen->mainCursorSprite->x2 = 0;
        gEasyChatScreen->mainCursorSprite->invisible = FALSE;
        break;
    case 2:
        gEasyChatScreen->mainCursorSprite->data[1] = 1;
        gEasyChatScreen->mainCursorSprite->x2 = 0;
        gEasyChatScreen->mainCursorSprite->invisible = TRUE;
        break;
    }
}

const struct OamData gOamData_83DBC14 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_BLEND,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gSpriteAnim_83DBC1C[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC24[] =
{
#if ENGLISH
    ANIMCMD_FRAME(8, 5),
#else
    ANIMCMD_FRAME(0, 5),
#endif
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC2C[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC34[] =
{
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC3C[] =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC44[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC4C[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC54[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC5C[] =
{
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC64[] =
{
#if ENGLISH
    ANIMCMD_FRAME(40, 5),
#else
    ANIMCMD_FRAME(16, 5),
#endif
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC6C[] =
{
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBC74[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gSpriteAnimTable_83DBC7C[] =
{
    gSpriteAnim_83DBC1C,
    gSpriteAnim_83DBC24,
    gSpriteAnim_83DBC2C,
    gSpriteAnim_83DBC34,
};

const union AnimCmd *const gSpriteAnimTable_83DBC8C[] =
{
    gSpriteAnim_83DBC3C,
    gSpriteAnim_83DBC44,
    gSpriteAnim_83DBC4C,
    gSpriteAnim_83DBC54,
};

const union AnimCmd *const gSpriteAnimTable_83DBC9C[] =
{
    gSpriteAnim_83DBC5C,
    gSpriteAnim_83DBC64,
    gSpriteAnim_83DBC6C,
    gSpriteAnim_83DBC74,
};

void CreateRectangleCursorSprites(void)
{
    struct SpriteTemplate spriteTemplate_83DBCAC =
    {
        .tileTag = GFXTAG_RECTANGLE_CURSOR,
        .paletteTag = PALTAG_RECTANGLE_CURSOR,
        .oam = &gOamData_83DBC14,
        .anims = gSpriteAnimTable_83DBC7C,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = sub_80E85F8,
    };
    u8 spriteId;

    spriteId = CreateSprite(&spriteTemplate_83DBCAC, 0, 0, 3);
    gEasyChatScreen->unk9C = &gSprites[spriteId];

    spriteTemplate_83DBCAC.anims = gSpriteAnimTable_83DBC8C;
    spriteTemplate_83DBCAC.callback = sub_80E872C;
    spriteId = CreateSprite(&spriteTemplate_83DBCAC, 0, 0, 4);
    gEasyChatScreen->unkA0 = &gSprites[spriteId];

    spriteTemplate_83DBCAC.anims = gSpriteAnimTable_83DBC9C;
    spriteTemplate_83DBCAC.callback = sub_80E8760;
    spriteId = CreateSprite(&spriteTemplate_83DBCAC, 0, 0, 5);
    gEasyChatScreen->unkA4 = &gSprites[spriteId];

    gEasyChatScreen->unk9C->data[0] = 0;
    gEasyChatScreen->unkA0->data[0] = 0;
    gEasyChatScreen->unkA4->data[0] = 0;

    gEasyChatScreen->unk9C->data[3] = 0x0101 + IndexOfSpritePaletteTag(PALTAG_RECTANGLE_CURSOR) * 16;
    sub_80E8534();
    gEasyChatScreen->keyboardCursorMoved = 1;
    REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
}

void DestroyRectangleCursorSprites(void)
{
    DestroySprite(gEasyChatScreen->unk9C);
    DestroySprite(gEasyChatScreen->unkA0);
    DestroySprite(gEasyChatScreen->unkA4);
}

void sub_80E8534(void)
{
    if (gEasyChatScreen->inButtonWindow != 0)
        gUnknown_020388AC = RECTCURSOR_ANIM_ON_BUTTON;
    else if (gEasyChatScreen->inAlphabetMode == 0)
        gUnknown_020388AC = RECTCURSOR_ANIM_ON_GROUP;
    else if (gEasyChatScreen->keyboardRow == 0 && gEasyChatScreen->keyboardColumn == NUM_ALPHABET_COLUMNS - 1)
        gUnknown_020388AC = RECTCURSOR_ANIM_ON_OTHERS;
    else
        gUnknown_020388AC = RECTCURSOR_ANIM_ON_LETTER;

    gEasyChatScreen->unk9C->data[2] = gUnknown_020388AC;
    gEasyChatScreen->unkA0->data[2] = gUnknown_020388AC;
    gEasyChatScreen->unkA4->data[2] = gUnknown_020388AC;

    StartSpriteAnim(gEasyChatScreen->unk9C, gUnknown_020388AC);
    StartSpriteAnim(gEasyChatScreen->unkA0, gUnknown_020388AC);
    StartSpriteAnim(gEasyChatScreen->unkA4, gUnknown_020388AC);

    gEasyChatScreen->unk9C->data[5] = 8;
    gEasyChatScreen->unk9C->data[6] = 8;
    gEasyChatScreen->unk9C->data[1] = 0;
}

const s8 gUnknown_083DBCC4[][NUM_ALPHABET_COLUMNS] =
{
    {1,  3,  5,  8, 10, 12, 15},
    {1,  3,  5,  8, 10, 12,  0},
    {1,  3,  5,  8, 10, 12, 14},
    {1,  3,  5,  8, 10, 12, 14},
};

void sub_80E85F8(struct Sprite *sprite)
{
    sprite->data[0]++;
    if (sprite->data[0] & 1)
        sprite->data[5] = 8 + (gSineTable[sprite->data[1]] >> 5);
    else
        sprite->data[6] = 8 - (gSineTable[sprite->data[1]] >> 5);

    sprite->data[1] = (sprite->data[1] + 5) & 0xFF;

    REG_BLDALPHA = BLDALPHA_BLEND(sprite->data[5], sprite->data[6]);

    if (gEasyChatScreen->keyboardCursorMoved != 0)
    {
        sub_80E8534();

        gEasyChatScreen->unk9C->data[5] = 8;
        gEasyChatScreen->unk9C->data[6] = 8;
        gEasyChatScreen->unk9C->data[1] = 0;

        switch (sprite->data[2])
        {
        case RECTCURSOR_ANIM_ON_GROUP:
            sprite->x = gEasyChatScreen->keyboardColumn * 88 + 32;
            sprite->y = (gEasyChatScreen->keyboardRow - gEasyChatScreen->keyboardScrollOffset) * 16 + 96;
            break;
        case RECTCURSOR_ANIM_ON_BUTTON:
#if ENGLISH
            sprite->x = 216;
#else
            sprite->x = 214;
#endif
            sprite->y = gEasyChatScreen->keyboardRow * 16 + 96;
            break;
        case RECTCURSOR_ANIM_ON_OTHERS:
            sprite->x = 151;
            sprite->y = 96;
            break;
        case RECTCURSOR_ANIM_ON_LETTER:
            sprite->x = gUnknown_083DBCC4[gEasyChatScreen->keyboardRow][gEasyChatScreen->keyboardColumn] * 8 + 31;
            sprite->y = (gEasyChatScreen->keyboardRow - gEasyChatScreen->keyboardScrollOffset) * 16 + 96;
            break;
        }
    }
}


void sub_80E872C(struct Sprite *sprite)
{
    if (gEasyChatScreen->keyboardCursorMoved != 0 && sprite->data[2] == RECTCURSOR_ANIM_ON_GROUP)
    {
        sprite->x = gEasyChatScreen->unk9C->x + 32;
        sprite->y = gEasyChatScreen->unk9C->y;
    }
}

void sub_80E8760(struct Sprite *sprite)
{
    if (gEasyChatScreen->keyboardCursorMoved != 0)
    {
        switch (sprite->data[2])
        {
        case RECTCURSOR_ANIM_ON_GROUP:
            sprite->x = gEasyChatScreen->unk9C->x + 64;
            sprite->y = gEasyChatScreen->unk9C->y;
            break;
#if GERMAN
        case RECTCURSOR_ANIM_ON_BUTTON:
            sprite->x = gEasyChatScreen->unk9C->x + 28;
            sprite->y = gEasyChatScreen->unk9C->y;
            break;
#endif
        case RECTCURSOR_ANIM_ON_OTHERS:
            sprite->x = gEasyChatScreen->unk9C->x + 21;
            sprite->y = gEasyChatScreen->unk9C->y;
            break;
        }
    }
}

void sub_80E87A4(u8 a)
{
    gEasyChatScreen->wordSelectCursorSprite->data[1] = (a == 0);
    gEasyChatScreen->wordSelectCursorSprite->x2 = 0;
}

void sub_80E87CC(u8 a)
{
    gEasyChatScreen->wordSelectCursorSprite->invisible = (a == 0);
    sub_80E87A4(a);
    if (a != 0)
        gEasyChatScreen->wordSelectCursorMoved = 1;
}

void CreateWordSelectCursorSprite(void)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_TriangleCursor, 0, 0, 0);

    gSprites[spriteId].data[0] = 0;
    gSprites[spriteId].data[1] = 0;
    gEasyChatScreen->wordSelectCursorSprite = &gSprites[spriteId];
    gEasyChatScreen->wordSelectCursorSprite->callback = SpriteCB_WordSelectCursor;
    sub_80E87CC(0);
}

void SpriteCB_WordSelectCursor(struct Sprite *sprite)
{
    if (sprite->data[1] == 0)
    {
        if (gEasyChatScreen->wordSelectCursorMoved != 0)
        {
            sprite->x = gEasyChatScreen->wordSelectColumn * 88 + 44;
            sprite->y = (gEasyChatScreen->wordSelectRow - gEasyChatScreen->wordSelectScrollOffset) * 16 + 96;
            sprite->x2 = -6;
            sprite->data[0] = 0;
        }
        else
        {
            sprite->data[0]++;
            if (sprite->data[0] > 2)
            {
                sprite->data[0] = 0;
                sprite->x2++;
                if (sprite->x2 > 0)
                    sprite->x2 = -6;
            }
        }
    }
}

void sub_80E88F0(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->unkAC); i++)
    {
        gEasyChatScreen->unkAC[i]->invisible = TRUE;
        gEasyChatScreen->unkAC[i]->data[1] = 0;
        gEasyChatScreen->unkB4[i]->invisible = TRUE;
        gEasyChatScreen->unkB4[i]->data[1] = 0;
    }
    gEasyChatScreen->unk9C70 = 0;
}

void sub_80E8958(u8 animNum)
{
    s16 r9;
    u16 i;

    if (animNum == 0)
    {
        r9 = 100;
        gEasyChatScreen->unk9C6C = &gEasyChatScreen->keyboardScrollOffset;
        if (gEasyChatScreen->inAlphabetMode == 0)
            gEasyChatScreen->unk9C71 = gEasyChatScreen->keyboardLastRow - NUM_GROUP_NAME_ROWS;
        else
            gEasyChatScreen->unk9C71 = 0;
    }
    else
    {
        r9 = 120;
        gEasyChatScreen->unk9C6C = &gEasyChatScreen->wordSelectScrollOffset;
        gEasyChatScreen->unk9C71 = gEasyChatScreen->numWordSelectRows - NUM_WORD_SELECT_ROWS;
        for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->unkB4); i++)
        {
            gEasyChatScreen->unkB4[i]->invisible = FALSE;
            gEasyChatScreen->unkB4[i]->data[1] = 1;
        }
    }

    if (gEasyChatScreen->unk9C71 < 0)
        gEasyChatScreen->unk9C71 = 0;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->unkAC); i++)
    {
        gEasyChatScreen->unkAC[i]->x = r9;
        gEasyChatScreen->unkAC[i]->invisible = FALSE;
        gEasyChatScreen->unkAC[i]->data[1] = 1;
        StartSpriteAnim(gEasyChatScreen->unkAC[i], animNum);
    }

    gEasyChatScreen->unk9C70 = 1;
}

static const struct OamData sOamData_ScrollIndicator =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gSpriteAnim_83DBCE8[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBCF0[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gSpriteAnimTable_83DBCF8[] =
{
    gSpriteAnim_83DBCE8,
    gSpriteAnim_83DBCF0,
};

const union AnimCmd gSpriteAnim_83DBD00[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBD08[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

const union AnimCmd *const gSpriteAnimTable_83DBD10[] =
{
    gSpriteAnim_83DBD00,
    gSpriteAnim_83DBD08,
};

void sub_80E8A7C(void)
{
    struct SpriteTemplate spriteTemplate_83DBD18 =
    {
        .tileTag = GFXTAG_SCROLL_INDICATOR,
        .paletteTag = PALTAG_TRIANGLE_CURSOR,
        .oam = &sOamData_ScrollIndicator,
        .anims = gSpriteAnimTable_83DBCF8,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = sub_80E8B78,
    };
    u16 i;
    u8 spriteId;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->unkAC); i++)
    {
        spriteId = CreateSprite(&spriteTemplate_83DBD18, 0, 84 + i * 72 , 0);
        gEasyChatScreen->unkAC[i] = &gSprites[spriteId];
        gEasyChatScreen->unkAC[i]->data[0] = i;
        gEasyChatScreen->unkAC[i]->vFlip = i;
    }

    spriteTemplate_83DBD18.tileTag = GFXTAG_START_SELECT_BUTTONS;
    spriteTemplate_83DBD18.anims = gSpriteAnimTable_83DBD10;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->unkB4); i++)
    {
        spriteId = CreateSprite(&spriteTemplate_83DBD18, 142 + i * 40, 88, 0);
        gEasyChatScreen->unkB4[i] = &gSprites[spriteId];
        gEasyChatScreen->unkB4[i]->data[0] = i;
        gEasyChatScreen->unkB4[i]->oam.shape = SPRITE_SHAPE(32x8);
        gEasyChatScreen->unkB4[i]->oam.size = SPRITE_SIZE(32x8);
        StartSpriteAnim(gEasyChatScreen->unkB4[i], i);
    }

    sub_80E8958(0);
    sub_80E88F0();
}

void sub_80E8B78(struct Sprite *sprite)
{
    bool8 invisible;

    if (gEasyChatScreen->unk9C70 != 0 && sprite->data[1] != 0)
    {
        if (sprite->data[0] == 0)
        {
            invisible = FALSE;
            if (*gEasyChatScreen->unk9C6C == 0)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
        else
        {
            invisible = FALSE;
            if (*gEasyChatScreen->unk9C6C == gEasyChatScreen->unk9C71)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
    }
}

// defined below
extern const struct SpriteTemplate gSpriteTemplate_83DBD48;

void sub_80E8BF4(u8 displayedPersonType, u8 frameId)
{
    struct CompressedSpriteSheet gUnknown_083DBD30 = {sRSInterviewFrame_Gfx, 2048, 0x0006};
    struct SpritePalette gUnknown_083DBD38 = {sRSInterviewFrame_Pal, 0x0004};
    s16 x;
    s16 y;
    u16 gabbyTyGfxId;
    u8 spriteId;

    switch (frameId)
    {
    case 2:
    default:
        x = 64;
        y = 40;
        break;
    case 5:
        x = 36;
        y = 48;
        break;
    }

    switch (displayedPersonType)
    {
    case EASY_CHAT_PERSON_REPORTER_MALE:  // Male reporter
    default:
        gabbyTyGfxId = OBJ_EVENT_GFX_REPORTER_M;
        break;
    case EASY_CHAT_PERSON_REPORTER_FEMALE:  // Female reporter
        gabbyTyGfxId = OBJ_EVENT_GFX_REPORTER_F;
        break;
    }

    LoadCompressedSpriteSheet(&gUnknown_083DBD30);
    LoadSpritePalette(&gUnknown_083DBD38);
    CreateSprite(&gSpriteTemplate_83DBD48, x, y, 1);

    spriteId = CreateObjectGraphicsSprite(
      (gSaveBlock2.playerGender == MALE) ? OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL : OBJ_EVENT_GFX_RIVAL_MAY_NORMAL,
      SpriteCallbackDummy, x - 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 3);
    }

    spriteId = CreateObjectGraphicsSprite(gabbyTyGfxId, SpriteCallbackDummy, x + 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 2);
    }
}

const struct OamData gOamData_83DBD40 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const struct SpriteTemplate gSpriteTemplate_83DBD48 =
{
    .tileTag = 6,
    .paletteTag = 4,
    .oam = &gOamData_83DBD40,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

const struct CompressedSpriteSheet gUnknown_083DBD60 = {gEasyChatMode_Gfx, 4096, 0x0007};

const struct SpritePalette gUnknown_083DBD68 = {gEasyChatMode_Pal, 0x0005};

static const struct OamData sOamData_ModeWindow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

const union AnimCmd gSpriteAnim_83DBD78[] =
{
    ANIMCMD_FRAME(96, 3),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBD80[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(96, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBD94[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(96, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBDA8[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(32, 2),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBDB4[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_END,
};

const union AnimCmd gSpriteAnim_83DBDC0[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(96, 2),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_ModeWindow[] =
{
    gSpriteAnim_83DBD78,
    gSpriteAnim_83DBD80,
    gSpriteAnim_83DBD94,
    gSpriteAnim_83DBDA8,
    gSpriteAnim_83DBDB4,
    gSpriteAnim_83DBDC0,
};

static const struct SpriteTemplate sSpriteTemplate_ModeWindow =
{
    .tileTag = 7,
    .paletteTag = 5,
    .oam = &sOamData_ModeWindow,
    .anims = sAnims_ModeWindow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

void sub_80E8CEC(void)
{
    u8 spriteId;

    LoadCompressedSpriteSheet(&gUnknown_083DBD60);
    LoadSpritePalette(&gUnknown_083DBD68);

    spriteId = CreateSprite(&sSpriteTemplate_ModeWindow, 224, 88, 0);
    if (spriteId != MAX_SPRITES)
        gEasyChatScreen->modeWindowSprite = &gSprites[spriteId];
    else
        gEasyChatScreen->modeWindowSprite = NULL;
}

void UpdateModeWindowAnim(void)
{
    if (gEasyChatScreen->modeWindowSprite != NULL)
    {
        if (gEasyChatScreen->inAlphabetMode == 0)
            StartSpriteAnim(gEasyChatScreen->modeWindowSprite, 1);
        else
            StartSpriteAnim(gEasyChatScreen->modeWindowSprite, 2);
    }
}

void sub_80E8D8C(u8 a)
{
    if (gEasyChatScreen->modeWindowSprite != NULL)
    {
        if (a != 0)
        {
            if (gEasyChatScreen->inAlphabetMode == 0)
                StartSpriteAnim(gEasyChatScreen->modeWindowSprite, 3);
            else
                StartSpriteAnim(gEasyChatScreen->modeWindowSprite, 4);
        }
        else
        {
            StartSpriteAnim(gEasyChatScreen->modeWindowSprite, 5);
        }
    }
}

static const u16 sTitleText_Pal[] = INCBIN_U16("graphics/easy_chat/title_text.gbapal");

const u16 gUnknown_083DBE1C[] =
{
    0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300, 0x300,
    0x301, 0x301, 0x301, 0x301, 0x301, 0x300, 0x300, 0x300, 0x300,
};

static const u16 sText_Pal[] = INCBIN_U16("graphics/easy_chat/text.gbapal");

// unused tilemap?
const u16 gUnused_083DBE60[] =
{
    0x5036, 0x5037, 0x5038, 0x5039, 0x503A, 0x503B,
    0x5046, 0x5047, 0x5048, 0x5049, 0x504A, 0x504B,
    0x5056, 0x5057, 0x5058, 0x5059, 0x505A, 0x505B,
    0x5030, 0x5031, 0x5032, 0x5033, 0x5034, 0x5035,
    0x5040, 0x5041, 0x5042, 0x5043, 0x5044, 0x5045,
    0x5050, 0x5051, 0x5052, 0x5053, 0x5054, 0x5055,
};

const u8 gUnknown_083DBEA8[] = _("{CLEAR_TO 88}");

void InitEasyChatBgs(void)
{
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;

    REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(11) | BGCNT_TXT256x512;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_16COLOR | BGCNT_SCREENBASE(13) | BGCNT_TXT256x256;

    CpuCopy16(gUnknown_08E945D0, gEasyChatScreen->unk1C8, sizeof(gEasyChatScreen->unk1C8));
    LZ77UnCompWram(gUnknown_08E953D0, gEasyChatScreen->unk6C8);
    LZ77UnCompVram(gMenuWordGroupFrame_Gfx, BG_CHAR_ADDR(2));
    CpuCopy16(gEasyChatScreen->unk1C8, BG_SCREEN_ADDR(13), sizeof(gEasyChatScreen->unk1C8));
    LoadPalette(gMenuWordGroupFrame1_Pal, BG_PLTT_ID(4), 2 * PLTT_SIZE_4BPP);

    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(14) | BGCNT_TXT256x256;

    DmaClear16(3, BG_SCREEN_ADDR(14), BG_SCREEN_SIZE);
    DmaCopy16Defvars(3, gUnknown_08E9AB00, BG_SCREEN_ADDR(12), 64);
    LZ77UnCompVram(gUnknown_08E9AB60, BG_SCREEN_ADDR(14));
    LoadPalette(gUnknown_08E9AB40, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sTitleText_Pal, BG_PLTT_ID(1), sizeof(sTitleText_Pal));

    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(15) | BGCNT_TXT256x256;

    DmaClear32(3, BG_SCREEN_ADDR(15), BG_SCREEN_SIZE);
    LoadPalette(sText_Pal, BG_PLTT_ID(2), sizeof(sText_Pal));
    gPlttBufferUnfaded[BG_PLTT_ID(3) + 15] = RGB_WHITE;
    gPlttBufferUnfaded[BG_PLTT_ID(3) + 1] = RGB(27, 26, 27);
    gPlttBufferUnfaded[BG_PLTT_ID(3) + 8] = RGB(28, 28, 28);
    gPlttBufferFaded[BG_PLTT_ID(3) + 15] = RGB_WHITE;
    gPlttBufferFaded[BG_PLTT_ID(3) + 1] = RGB(27, 26, 27);
    gPlttBufferFaded[BG_PLTT_ID(3) + 8] = RGB(28, 28, 28);

    gEasyChatScreen->unkBC = 0;
    sub_80E8FA4();
    sub_80E948C();
    sub_80E9198(10);
    PrintEasyChatStdMessage(0);
    PrintCurrentPhrase();

    REG_BLDCNT = BLDCNT_EFFECT_NONE;
}

// The components are ORed in the reverse order from the normal RGB macro
#define RGB_(r, g, b) ((((b) & 0x1F) << 10) | (((g) & 0x1F) << 5) | ((r) & 0x1F))

#define R_VAL(color) ((color) & 0x1F)
#define G_VAL(color) (((color) >> 5) & 0x1F)
#define B_VAL(color) (((color) >> 10) & 0x1F)

void sub_80E8FA4(void)
{
    u16 i;
    u16 r3;
    u16 r4;
    s32 sp0[3];
    s32 spC[3];
    s32 sp18[3];

    for (i = 0; i < 3; i++)
    {
        sp0[0] = R_VAL(*(gMenuWordGroupFrame2_Pal + i + 1)) << 8;
        spC[0] = R_VAL(*(gMenuWordGroupFrame2_Pal + i + 4)) << 8;
        sp0[1] = G_VAL(*(gMenuWordGroupFrame2_Pal + i + 1)) << 8;
        spC[1] = G_VAL(*(gMenuWordGroupFrame2_Pal + i + 4)) << 8;
        sp0[2] = B_VAL(*(gMenuWordGroupFrame2_Pal + i + 1)) << 8;
        spC[2] = B_VAL(*(gMenuWordGroupFrame2_Pal + i + 4)) << 8;

        for (r3 = 0; r3 < 3; r3++)
            sp18[r3] = (spC[r3] - sp0[r3]) / 8;

        for (r4 = 0; r4 < 8; r4++)
        {
            gEasyChatScreen->unk9C34[i][r4] = RGB_(sp0[0] >> 8, sp0[1] >> 8, sp0[2] >> 8);
            for (r3 = 0; r3 < 3; r3++)
                sp0[r3] += sp18[r3];
        }
        gEasyChatScreen->unk9C34[i][r4] = RGB_(spC[0] >> 8, spC[1] >> 8, spC[2] >> 8);
    }
    gEasyChatScreen->unk9C32 = 0;
}

void sub_80E9108(s8 a)
{
    u16 i;

    gEasyChatScreen->unk9C32 += a;
    for (i = 0; i < 3; i++)
    {
        gPlttBufferUnfaded[BG_PLTT_ID(5) + 1 + i] = gEasyChatScreen->unk9C34[i][gEasyChatScreen->unk9C32];
        gPlttBufferFaded[BG_PLTT_ID(5) + 1 + i] = gEasyChatScreen->unk9C34[i][gEasyChatScreen->unk9C32];
    }
}

void sub_80E9178(void)
{
    gEasyChatScreen->unk9C32 = 0;
    sub_80E9108(0);
}

void sub_80E9198(u8 a)
{
    gUnknown_03000740 = a;
}

u8 sub_80E91A4(void)
{
    return gUnknown_03000740;
}

void PrintEasyChatText(const u8 *str, u8 x, u8 y, u8 d)
{
    Menu_PrintTextAndClearRemainingRows(str, x * 8, y * 8, 176, d * 8, 1);
}

void PrintEasyChatStdMessage(u8 msgId)
{
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);

    if (msgId == 10)
    {
        Menu_EraseWindowRect(3, 14, 26, 19);
        sub_80E9198(10);
        return;
    }

    if (sub_80E91A4() == 10)
        Menu_DrawStdWindowFrame(3, 14, 26, 19);

    sub_80E9198(msgId);
    switch (msgId)
    {
    case 0:
        PrintEasyChatText(gEasyChatScreen->instructionsText1, 4, 15, 2);
        PrintEasyChatText(gEasyChatScreen->instructionsText2, 4, 17, 2);
        break;
    case 1:
        PrintEasyChatText(gEasyChatScreen->confirmText1, 4, 15, 2);
        PrintEasyChatText(gEasyChatScreen->confirmText2, 4, 17, 2);
        break;
    case 2:
        PrintEasyChatText(gText_AllTextBeingEditedWill, 4, 15, 2);
        PrintEasyChatText(gText_BeDeletedThatOkay, 4, 17, 2);
        break;
    case 3:
        switch (gEasyChatScreen->type)
        {
        case EASY_CHAT_TYPE_TRENDY_PHRASE:
            PrintEasyChatText(gText_QuitGivingInfo, 4, 15, 4);
            break;
        case EASY_CHAT_TYPE_MAIL:
            PrintEasyChatText(gText_StopGivingPkmnMail, 4, 15, 4);
            break;
        default:
            PrintEasyChatText(gText_QuitEditing, 4, 15, 4);
            break;
        }
        break;
    case 4:
        PrintEasyChatText(gText_EditedTextWillNotBeSaved, 4, 15, 2);
        PrintEasyChatText(gText_IsThatOkay, 4, 17, 2);
        break;
    case 5:
        PrintEasyChatText(gText_PleaseEnterPhraseOrWord, 4, 15, 4);
        break;
    case 6:
        PrintEasyChatText(gText_EntireTextCantBeDeleted, 4, 15, 4);
        break;
    case 7:
        PrintEasyChatText(gText_OnlyOnePhrase, 4, 15, 2);
        PrintEasyChatText(gOtherText_OriginalSongRestored, 4, 17, 2);
        break;
    case 8:
        PrintEasyChatText(gText_ThatsTrendyAlready, 4, 15, 4);
        break;
    case 9:
        PrintEasyChatText(gText_CombineTwoWordsOrPhrases3, 4, 15, 4);
        break;
    }
}

void PrintTitle(u8 type)
{
    const u8 *titleText;

    switch (type)
    {
    case EASY_CHAT_TYPE_PROFILE:
        titleText = gText_Profile;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        titleText = gText_AtTheBattlesStart;
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        titleText = gText_UponWinningABattle;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        titleText = gText_UponLosingABattle;
        break;
    case EASY_CHAT_TYPE_BARD_SONG:
        titleText = gText_TheBardsSong;
        break;
    case EASY_CHAT_TYPE_TRENDY_PHRASE:
        titleText = gText_WhatsHipAndHappening;
        break;
    case EASY_CHAT_TYPE_INTERVIEW:
    case EASY_CHAT_TYPE_FAN_CLUB:
    case 8:
    case EASY_CHAT_TYPE_GABBY_AND_TY:
    case EASY_CHAT_TYPE_CONTEST_INTERVIEW:
    case EASY_CHAT_TYPE_BATTLE_TOWER_INTERVIEW:
        titleText = gText_Interview;
        break;
    case EASY_CHAT_TYPE_GOOD_SAYING:
        titleText = gText_GoodSaying;
        break;
    default:
        titleText = NULL;
        break;
    }

    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    gEasyChatScreen->unk9F8E[0] = EXT_CTRL_CODE_BEGIN;
    gEasyChatScreen->unk9F8E[1] = EXT_CTRL_CODE_PALETTE;
    gEasyChatScreen->unk9F8E[2] = 1;
    if (titleText != NULL)
    {
        AlignStringInMenuWindow(gEasyChatScreen->unk9F8E + 3, titleText, DISPLAY_WIDTH, 2);
        Menu_PrintText(gEasyChatScreen->unk9F8E, 0, 0);
    }
    else
    {
        u8 *str = gEasyChatScreen->unk9F8E + 3;

        str[0] = EXT_CTRL_CODE_BEGIN;
        str[1] = EXT_CTRL_CODE_CLEAR;
        str[2] = 0x10;
        str[3] = EOS;

        Menu_PrintText(gEasyChatScreen->unk9F8E, 0, 0);
        Menu_PrintText(gEasyChatScreen->unk9F8E, 28, 0);
    }
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void sub_80E948C(void)
{
    switch (gEasyChatScreen->frameId)
    {
    case 4:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 3, 3, gUnknown_08E94AD0, 0, 26, 24, 6);
        break;
    case 5:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 14, 2, gUnknown_08E94AD0, 0, 18, 13, 8);
        break;
    case 0:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 2, 2, gUnknown_08E94AD0, 0, 10, 26, 8);
        break;
    case 1:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 2, 0, gUnknown_08E94AD0, 0, 0, 26, 10);
        break;
    case 2:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 14, 3, gUnknown_08E94AD0, 13, 18, 13, 4);
        break;
    case 3:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 3, 2, gUnknown_08E94AD0, 0, 32, 24, 4);
        break;
    }
}

void PrintCurrentPhrase(void)
{
    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    switch (gEasyChatScreen->frameId)
    {
    case 4:
        sub_80E9620(4, 6);
        break;
    case 5:
        sub_80E9620(2, 17);
        break;
    case 0:
        sub_80E9620(3, 5);
        break;
    case 1:
        sub_80E9620(0, 5);
        break;
    case 2:
        sub_80E9620(4, 17);
        break;
    case 3:
        sub_80E9620(3, 6);
        break;
    }
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void sub_80E9620(u16 a, u16 b)
{
    u16 i;
    u16 j;
    u16 r10 = 0;
    u16 r7 = a;

    for (i = 0; i < gEasyChatScreen->numRows; i++)
    {
        u16 r6 = b;

        for (j = 0; j < gEasyChatScreen->numColumns; j++)
        {
            if (r10 >= gEasyChatScreen->maxWords)
            {
                Menu_PrintText(gUnknown_083DBEA8, r6, r7);
                break;
            }
            if (gEasyChatScreen->currentPhrase[r10] == EC_EMPTY_WORD)
            {
                WriteRectCpu(BG_SCREEN_ADDR(14), r6, r7, gUnknown_083DBE1C, 0, 0, 9, 2, 9);
                r6 += 11;
            }
            else
            {
                CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer, gEasyChatScreen->currentPhrase[r10], 11);
                Menu_PrintText(gEasyChatScreen->wordPrintBuffer, r6, r7);
                r6 += gEasyChatScreen->phraseWordSpacing[i][j] + 11;
            }
            r10++;
        }
        r7 += 2;
    }
}

void sub_80E9744(void)
{
    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    switch (gEasyChatScreen->frameId)
    {
    case 4:
        sub_80E97C0(4, 6);
        break;
    case 5:
        sub_80E97C0(2, 17);
        break;
    case 0:
        sub_80E97C0(3, 5);
        break;
    case 1:
        sub_80E97C0(0, 5);
        break;
    case 2:
        sub_80E97C0(4, 17);
        break;
    case 3:
        sub_80E97C0(3, 6);
        break;
    }
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void sub_80E97C0(u16 a, u16 b)
{
    u8 i;
    u8 r7 = 0;

    asm("":::"r9");

    for (i = 0; i < gEasyChatScreen->numRows; i++)
    {
        u8 r6;
        u8 *r2 = gEasyChatScreen->phrasePrintBuffer;
        u32 r1;

        for (r6 = 0; r6 < gEasyChatScreen->numColumns; r6++)
        {
            if (r7 >= gEasyChatScreen->maxWords)
                break;
            if (gEasyChatScreen->currentPhrase[r7] != EC_EMPTY_WORD)
            {
                r2 = CopyEasyChatWordPadded(r2, gEasyChatScreen->currentPhrase[r7], 0);
                *r2++ = CHAR_SPACE;
            }
            r7++;
        }

        r1 = gEasyChatScreen->numColumns * 11;
        r2[0] = EXT_CTRL_CODE_BEGIN;
        r2[1] = EXT_CTRL_CODE_CLEAR_TO;
        r2[2] = r1 * 8;
        r2[3] = EOS;

        Menu_PrintText(gEasyChatScreen->phrasePrintBuffer, b, a);

        a += 2;
    }
}

void sub_80E98C4(void)
{
    u8 r1;
    u8 r3;

    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    switch (gEasyChatScreen->frameId)
    {
    case 4:
        r1 = 4;
        r3 = 2;
        break;
    case 5:
        r1 = 3;
        r3 = 2;
        break;
    case 0:
        r1 = 3;
        r3 = 2;
        break;
    case 1:
        r1 = 1;
        r3 = 3;
        break;
    case 2:
        r1 = 4;
        r3 = 1;
        break;
    case 3:
        r1 = 3;
        r3 = 1;
        break;
    default:
        return;
    }
    Menu_BlankWindowRect(2, r1, 27, r3 * 2 + r1 - 1);
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void PrintKeyboardGroupNames(u8 *a, u8 b)
{
    u8 r4 = (b & 7);

    Menu_BlankWindowRect(2, r4 * 2, 31, r4 * 2 + 1);
    sub_80E9A7C(a, b);
    sub_80E9A60(a, 2, r4 * 2);
}

#if ENGLISH

static const u8 sEasyChatKeyboardAlphabet[NUM_ALPHABET_ROWS][32] =
{
	_("{MIN_LETTER_SPACING 8} A B C  D E F  {MIN_LETTER_SPACING 0}others"),
	_("{MIN_LETTER_SPACING 8} G H I  J K L      "),
	_("{MIN_LETTER_SPACING 8} M N O  P Q R S    "),
	_("{MIN_LETTER_SPACING 8} T U V  W X Y Z    "),
};

#else

const u8 unk_83E7EB0[] = _("{MIN_LETTER_SPACING 8} A B C  D E F  {MIN_LETTER_SPACING 0}mehr");
const u8 unk_83E7ECA[] = _("{MIN_LETTER_SPACING 8} G H I  J K L      ");
const u8 unk_83E7EE1[] = _("{MIN_LETTER_SPACING 8} M N O  P Q R S    ");
const u8 unk_83E7EF8[] = _("{MIN_LETTER_SPACING 8} T U V  W X Y Z    ");
static const u8 *const sEasyChatKeyboardAlphabet[] =
{
    unk_83E7EB0,
    unk_83E7ECA,
    unk_83E7EE1,
    unk_83E7EF8,
    unk_83E7EB0 + 21,  // pointer to "mehr". What is this for?
};

#endif

void PrintKeyboardText(void)
{
    BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        u16 i;

        for (i = gEasyChatScreen->keyboardScrollOffset; i < gEasyChatScreen->keyboardScrollOffset + NUM_GROUP_NAME_ROWS; i++)
            PrintKeyboardGroupNames(gEasyChatScreen->unk9DC9, i);
    }
    else
    {
        ClearWordSelectWindow();
        sub_80E9A60(sEasyChatKeyboardAlphabet[0], 2, 0);
        sub_80E9A60(sEasyChatKeyboardAlphabet[1], 2, 2);
        sub_80E9A60(sEasyChatKeyboardAlphabet[2], 2, 4);
        sub_80E9A60(sEasyChatKeyboardAlphabet[3], 2, 6);
    }
}

void sub_80E9A14(void)
{
    ResetLowerWindowScroll();
    if (gEasyChatScreen->inAlphabetMode == 0)
        gEasyChatScreen->scrollOffset += gEasyChatScreen->keyboardScrollOffset * 16;
}

void ResetLowerWindowScroll(void)
{
    gEasyChatScreen->scrollOffset = 0;
}

void sub_80E9A60(const u8 *a, u16 b, u16 c)
{
    c &= 0xF;
    Menu_PrintText(a, b, c);
}

void sub_80E9A7C(u8 *dest, u16 b)
{
    u16 i;
    u16 r5 = b * 2;

    for (i = 0; i < NUM_GROUP_NAME_COLUMNS; i++)
    {
        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_SKIP_TO;
        dest[2] = 88 * i;
        dest += 3;

        dest = CopyEasyChatGroupName(dest, gEasyChatScreen->unlockedGroupIds[b][i], 11);
        r5++;
        if (r5 >= gEasyChatScreen->numUnlockedGroups)
            break;
    }
}

void ClearWordSelectWindow(void)
{
    u16 i;

    BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
    for (i = 0; i < 16; i++)
        EraseWordSelectRows(i);
}

void PrintWordSelectText(u16 scrollOffset)
{
    u8 *r8;
    u16 i;

    EraseWordSelectRows(scrollOffset);

    r8 = gEasyChatScreen->wordPrintBuffer;
    r8[0] = EXT_CTRL_CODE_BEGIN;
    r8[1] = EXT_CTRL_CODE_CLEAR;
    r8[2] = 0x10;
    r8 += 3;

    if (gEasyChatScreen->restrictLongWords != 0)
    {
        for (i = 0; i < gEasyChatScreen->wordSelectRowLengths[scrollOffset]; i++)
        {
            if (GetEasyChatWordStringLength(gEasyChatScreen->selectedGroupWords[scrollOffset][i]) == 7)
                BasicInitMenuWindow(&gEasyChatWordSelectLongWordWindowTemplate);
            else
                BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
            CopyEasyChatWordPadded(r8, gEasyChatScreen->selectedGroupWords[scrollOffset][i], 9);
            sub_80E9A60(gEasyChatScreen->wordPrintBuffer, i * 11 + 4, scrollOffset * 2);
        }
    }
    else
    {
        BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
        for (i = 0; i < gEasyChatScreen->wordSelectRowLengths[scrollOffset]; i++)
        {
            CopyEasyChatWordPadded(r8, gEasyChatScreen->selectedGroupWords[scrollOffset][i], 9);
            sub_80E9A60(gEasyChatScreen->wordPrintBuffer, i * 11 + 4, scrollOffset * 2);
        }
    }
}

void EraseWordSelectRows(u16 scrollOffset)
{
    scrollOffset &= 7;
    Menu_BlankWindowRect(0, scrollOffset * 2, 29, scrollOffset * 2 + 1);
}

void PrintInitialWordSelectText(void)
{
    u16 r5 = min(gEasyChatScreen->numWordSelectRows, NUM_WORD_SELECT_ROWS);
    u16 i;

    for (i = 0; i < r5; i++)
        PrintWordSelectText(gEasyChatScreen->wordSelectScrollOffset + i);
    while (i < NUM_WORD_SELECT_ROWS)
        EraseWordSelectRows(i++);
}

void sub_80E9D00(void)
{
    u16 r4;
    u16 r5;

    if (gEasyChatScreen->scrollChange > 0)
    {
        r4 = gEasyChatScreen->scrollChange;
        r5 = gEasyChatScreen->wordSelectScrollOffset + NUM_WORD_SELECT_ROWS;
    }
    else
    {
        r4 = -gEasyChatScreen->scrollChange;
        r5 = gEasyChatScreen->wordSelectScrollOffset - r4;
    }
    while (--r4 != 0xFFFF)
        PrintWordSelectText(r5++);
}

void sub_80E9D7C(void)
{
    u16 r6;
    u16 r4;
    u16 i;

    BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
    if (gEasyChatScreen->scrollChange < 0)
    {
        r6 = -gEasyChatScreen->scrollChange;
        r4 = gEasyChatScreen->keyboardScrollOffset - r6;
    }
    else
    {
        r6 = gEasyChatScreen->scrollChange;
        r4 = gEasyChatScreen->keyboardScrollOffset + NUM_GROUP_NAME_ROWS;
    }
    for (i = 0; i < r6; i++)
    {
        PrintKeyboardGroupNames(gEasyChatScreen->unk9DC9, r4);
        r4++;
    }
}

void InitLowerWindowScroll(u8 speed)
{
    gEasyChatScreen->scrollDest = (gEasyChatScreen->scrollOffset + gEasyChatScreen->scrollChange * 16) & 0x7F;
    gEasyChatScreen->scrollSpeed = (gEasyChatScreen->scrollChange < 0) ? -speed : speed;
}

bool8 UpdateLowerWindowScroll(void)
{
    gEasyChatScreen->scrollOffset = (gEasyChatScreen->scrollOffset + gEasyChatScreen->scrollSpeed) & 0x7F;
    return (gEasyChatScreen->scrollOffset == gEasyChatScreen->scrollDest);
}

void nullsub_23(void)
{
}

void sub_80E9E98(void)
{
    gEasyChatScreen->unkBE = 0;
}

bool8 sub_80E9EA8(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        sub_80EA24C();
        gEasyChatScreen->unkBE++;
        // fall through
    case 1:
        if (sub_80EA1E0() != 0)
        {
            sub_80EA4A4();
            gEasyChatScreen->unkBE++;
        }
        break;
    case 2:
        if (sub_80EA1E0() != 0)
        {
            sub_80EA704();
            gEasyChatScreen->unkBE++;
        }
        break;
    case 3:
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 4:
        gEasyChatScreen->unkBE++;
        break;
    case 5:
        return TRUE;
    }
    return FALSE;
}

bool8 sub_80E9F50(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        nullsub_23();
        sub_80EA764();
        gEasyChatScreen->unkBE++;
        // fall through
    case 1:
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 2:
        sub_80EA5A0();
        gEasyChatScreen->unkBE++;
        // fall through
    case 3:
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 4:
        sub_80EA348();
        gEasyChatScreen->unkBE++;
        // fall through
    case 5:
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 6:
        return TRUE;
    }
    return FALSE;
}

bool8 sub_80E9FD4(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        nullsub_23();
        sub_80EA5A0();
        gEasyChatScreen->unkBE++;
        // fall through
    case 1:
        if (sub_80EA1E0() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 sub_80EA014(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        sub_80EA4A4();
        gEasyChatScreen->unkBE++;
        // fall through
    case 1:
        if (sub_80EA1E0() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 sub_80EA050(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        nullsub_23();
        sub_80EA764();
        gEasyChatScreen->unkBE++;
        break;
    case 1:
        if (sub_80EA1E0() != 0)
        {
            sub_80EA7F4();
            gEasyChatScreen->unkBE++;
        }
        break;
    case 2:
        sub_80E9108(1);
        if (sub_80EA1E0() != 0)
        {
            sub_80EA8BC();
            gEasyChatScreen->unkBE++;
        }
        break;
    case 3:
        sub_80E9108(1);
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 sub_80EA0E4(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        sub_80EA948();
        gEasyChatScreen->unkBE++;
        // fall through
    case 1:
        sub_80E9108(-1);
        if (sub_80EA1E0() != 0)
        {
            sub_80EAA44();
            gEasyChatScreen->unkBE++;
        }
        break;
    case 2:
        sub_80E9108(-1);
        if (sub_80EA1E0() != 0)
        {
            sub_80EA704();
            gEasyChatScreen->unkBE++;
        }
        break;
    case 3:
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 sub_80EA184(void)
{
    switch (gEasyChatScreen->unkBE)
    {
    case 0:
        sub_80EAAD4();
        gEasyChatScreen->unkBE++;
        // fall through
    case 1:
        if (sub_80EA1E0() != 0)
            gEasyChatScreen->unkBE++;
        break;
    case 2:
        sub_80E9178();
        return TRUE;
    }
    return FALSE;
}

bool8 sub_80EA1E0(void)
{
    u16 i;

    if (gEasyChatScreen->unkC4 != 0)
    {
        for (i = 0; i < gEasyChatScreen->unkC2; i++)
        {
            sub_80EAC0C(gEasyChatScreen->unkC8[i]);
            sub_80EAC48(&gEasyChatScreen->unk148[i]);
        }
        gEasyChatScreen->unkBC = 1;
        gEasyChatScreen->unkC4--;
        return FALSE;
    }
    return TRUE;
}

void sub_80EA24C(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 13, 14, 13, 15, -2, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 12, 14, 12, 15, 0, 0, 2, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 30, 0, -2, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 13, 15, 13, 16, -2, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 0, 9, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[3], 12, 15, 12, 16, 0, 0, 2, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[3], 30, 9, -2, 0, gEasyChatScreen->unk6C8);

    gEasyChatScreen->unkC2 = 4;
    gEasyChatScreen->unkC4 = 6;
}

void sub_80EA348(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 1, 14, 13, 15, 2, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 12, 14, 24, 15, 0, 0, -2, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 18, 0, 2, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 1, 15, 13, 16, 2, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 0, 9, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[3], 12, 15, 24, 16, 0, 0, -2, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[3], 18, 9, 2, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[4], 1, 14, 1, 16, 0, 0, 2, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[4], 1, 14, 0, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[5], 24, 14, 24, 16, -2, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[5], 24, 14, -2, 0, gEasyChatScreen->unk1C8);

    gEasyChatScreen->unkC2 = 6;
    gEasyChatScreen->unkC4 = 6;
}

void sub_80EA4A4(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 1, 14, 13, 15, 0, -1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 12, 14, 24, 15, 0, -1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 18, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 1, 15, 13, 16, 0, 0, 0, 1);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 0, 9, 0, -1, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[3], 12, 15, 24, 16, 0, 0, 0, 1);
    sub_80EAC30(&gEasyChatScreen->unk148[3], 18, 9, 0, -1, gEasyChatScreen->unk6C8);

    gEasyChatScreen->unkC2 = 4;
    gEasyChatScreen->unkC4 = 4;
}

void sub_80EA5A0(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 1, 10, 13, 15, 0, 1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 12, 10, 24, 15, 0, 1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 18, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 1, 15, 13, 20, 0, 0, 0, -1);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 0, 5, 0, 1, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[3], 12, 15, 24, 20, 0, 0, 0, -1);
    sub_80EAC30(&gEasyChatScreen->unk148[3], 18, 5, 0, 1, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[4], 1, 10, 24, 10, 0, 0, 0, 1);
    sub_80EAC30(&gEasyChatScreen->unk148[4], 1, 10, 0, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[5], 1, 20, 24, 20, 0, -1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[5], 1, 20, 0, -1, gEasyChatScreen->unk1C8);

    gEasyChatScreen->unkC2 = 6;
    gEasyChatScreen->unkC4 = 4;
}

void sub_80EA704(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 24, 12, 25, 20, 0, 0, 1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 5, 10, -1, 0, gEasyChatScreen->unk6C8);

    gEasyChatScreen->unkC2 = 1;
    gEasyChatScreen->unkC4 = 5;
}

void sub_80EA764(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 24, 12, 30, 20, 0, 0, -1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 10, 1, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 30, 12, 31, 20, -1, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 30, 12, -1, 0, gEasyChatScreen->unk1C8);

    gEasyChatScreen->unkC2 = 2;
    gEasyChatScreen->unkC4 = 6;
}

void sub_80EA7F4(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 20, 10, 25, 20, 0, 0, 1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 25, 0, -1, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 0, 10, 1, 20, 0, 0, 1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 0, 10, 0, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 1, 10, 4, 20, 1, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    gEasyChatScreen->unkC2 = 3;
    gEasyChatScreen->unkC4 = 2;
}

void sub_80EA8BC(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 3, 10, 4, 20, 0, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 0, 10, 2, 20, 0, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 0, 10, 0, 0, gEasyChatScreen->unk1C8);

    gEasyChatScreen->unkC2 = 2;
    gEasyChatScreen->unkC4 = 1;
}

void sub_80EA948(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 0, 10, 2, 20, 0, 0, -1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 10, 0, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 3, 10, 5, 20, -1, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 26, 10, 30, 20, -1, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 26, 10, -1, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[3], 25, 10, 26, 20, -1, 0, -1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[3], 29, 0, 0, 0, gEasyChatScreen->unk6C8);

    gEasyChatScreen->unkC2 = 4;
    gEasyChatScreen->unkC4 = 2;
}

void sub_80EAA44(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 24, 10, 30, 20, 0, 0, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 24, 10, 0, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 23, 10, 24, 20, 0, 0, -1, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 29, 0, 0, 0, gEasyChatScreen->unk6C8);

    gEasyChatScreen->unkC2 = 2;
    gEasyChatScreen->unkC4 = 1;
}

void sub_80EAAD4(void)
{
    sub_80EABD4(gEasyChatScreen->unkC8[0], 0, 10, 30, 15, 0, 1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[0], 0, 0, 0, 0, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[1], 0, 15, 30, 20, 0, 0, 0, -1);
    sub_80EAC30(&gEasyChatScreen->unk148[1], 0, 5, 0, 1, gEasyChatScreen->unk6C8);

    sub_80EABD4(gEasyChatScreen->unkC8[2], 0, 10, 30, 10, 0, 0, 0, 1);
    sub_80EAC30(&gEasyChatScreen->unk148[2], 0, 10, 0, 0, gEasyChatScreen->unk1C8);

    sub_80EABD4(gEasyChatScreen->unkC8[3], 0, 20, 30, 20, 0, -1, 0, 0);
    sub_80EAC30(&gEasyChatScreen->unk148[3], 0, 20, 0, -1, gEasyChatScreen->unk1C8);

    gEasyChatScreen->unkC2 = 4;
    gEasyChatScreen->unkC4 = 5;
}

void sub_80EABD4(u16 *a, u16 b, u16 c, u16 d, u16 e, u16 f, u16 g, u16 h, u16 i)
{
    a[0] = b;
    a[1] = d;
    a[2] = c;
    a[3] = e;
    a[4] = f;
    a[5] = h;
    a[6] = g;
    a[7] = i;
}

void sub_80EAC0C(u16 *a)
{
    a[0] += a[4];
    a[1] += a[5];
    a[2] += a[6];
    a[3] += a[7];
}

void sub_80EAC30(struct UnknownEasyChatStruct1 *a, u16 b, u16 c, u16 d, u16 e, void *f)
{
    a->unk0 = b;
    a->unk2 = c;
    a->unk4 = d;
    a->unk6 = e;
    a->unk8 = f;
}

void sub_80EAC48(struct UnknownEasyChatStruct1 *a)
{
    a->unk0 += a->unk4;
    a->unk2 += a->unk6;
}

void sub_80EAC5C(void)
{
    u16 i;

    if (gEasyChatScreen->unkBC != 0)
    {
        for (i = 0; i < gEasyChatScreen->unkC2; i++)
            sub_80EACBC(BG_SCREEN_ADDR(13), gEasyChatScreen->unkC8[i], &gEasyChatScreen->unk148[i]);
        gEasyChatScreen->unkBC = 0;
    }
}

void sub_80EACBC(void *a, u16 *b, struct UnknownEasyChatStruct1 *c)
{
    s16 r6 = b[1] - b[0];
    s16 r5 = b[3] - b[2];

    if (r6 > 0 && r5 > 0)
        CopyTilemapRectFixedWidth(a, b[0], b[2], c->unk8, c->unk0, c->unk2, r6, r5);
}

// Strange...
void sub_80EAD08(void)
{
    u16 *r4;
    u16 r2;
    u16 i;

    r4 = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    r4 += 88;
    r2 = (gEasyChatScreen->scrollOffset - 88) & 0xFF;

    for (i = 0; i < 64; i++)
    {
        if (gEasyChatScreen->scrollOffset + i == 128)
            r2 = (-i - 88) & 0xFF;
        *r4++ = r2;
    }
}

u8 *CopyEasyChatGroupName(u8 *dest, u8 groupId, int unused)
{
    return StringCopy(dest, sEasyChatGroupNamePointers[groupId]);
}

bool8 IsEasyChatGroupUnlocked(u8 groupId)
{
    switch (groupId)
    {
    case EC_GROUP_TRENDY_SAYING:
        return FlagGet(FLAG_UNLOCKED_TRENDY_SAYINGS);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        return FlagGet(FLAG_SYS_GAME_CLEAR);
    case EC_GROUP_POKEMON_NATIONAL:
        return EasyChatIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

bool8 IsEasyChatIndexAndGroupUnlocked(u8 groupId, u16 wordIndex)
{
    switch (groupId)
    {
    case EC_GROUP_TRENDY_SAYING:
        if (gEasyChatScreen->alphabetGroupIds[2][11 + groupId] == 0)
            return FALSE;
        return IsTrendySayingUnlocked(wordIndex);
    case EC_GROUP_POKEMON:
        return GetSetPokedexFlag(SpeciesToNationalPokedexNum(wordIndex), FLAG_GET_SEEN);
    case EC_GROUP_EVENTS:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        if (gEasyChatScreen->alphabetGroupIds[2][11 + groupId] == 0)
            return FALSE;
        return TRUE;
    case EC_GROUP_POKEMON_NATIONAL:
        return EasyChatIsNationalPokedexEnabled();
    default:
        return TRUE;
    }
}

u16 EasyChat_GetNumWordsInGroup(u8 groupId)
{
    switch (groupId)
    {
    case EC_GROUP_POKEMON:
        return GetHoennPokedexCount(FLAG_GET_SEEN);
    case EC_GROUP_TRENDY_SAYING:
        return GetNumTrendySayingsUnlocked();
    default:
        if (IsEasyChatGroupUnlocked(groupId))
            return gEasyChatGroupSizes[groupId];
        return FALSE;
    }
}

#if GERMAN
NAKED
void SetUnlockedWordsByAlphabet(void)
{
    asm(".syntax unified\n\
	push {r4-r7,lr}\n\
	mov r7, r10\n\
	mov r6, r9\n\
	mov r5, r8\n\
	push {r5-r7}\n\
	sub sp, 0x10\n\
	movs r7, 0\n\
	ldr r1, _080EAF08 @ =gEasyChatScreen\n\
	ldr r0, [r1]\n\
	ldr r3, _080EAF0C @ =0x0000446c\n\
	adds r3, r0, r3\n\
	str r3, [sp, 0x4]\n\
_080EAEE4:\n\
	ldr r1, _080EAF10 @ =gEasyChatWordsByLetter\n\
	lsls r2, r7, 1\n\
	adds r0, r2, r1\n\
	ldrh r4, [r0]\n\
	adds r3, r7, 0x1\n\
	lsls r0, r3, 1\n\
	adds r0, r1\n\
	ldrh r0, [r0]\n\
	str r0, [sp]\n\
	ldr r0, [sp, 0x4]\n\
	adds r1, r0, r2\n\
	movs r0, 0\n\
	strh r0, [r1]\n\
	mov r9, r0\n\
	adds r6, r4, 0\n\
	mov r10, r2\n\
	str r3, [sp, 0x8]\n\
	b _080EB00C\n\
	.align 2, 0\n\
_080EAF08: .4byte gEasyChatScreen\n\
_080EAF0C: .4byte 0x0000446c\n\
_080EAF10: .4byte gEasyChatWordsByLetter\n\
_080EAF14:\n\
	ldr r2, _080EAFAC @ =gEasyChatWordsAlphabetized\n\
	adds r0, r6, 0\n\
	adds r1, r0, 0x1\n\
	lsls r1, 16\n\
	lsrs r6, r1, 16\n\
	lsls r0, 1\n\
	adds r0, r2\n\
	ldrh r1, [r0]\n\
	adds r4, r1, 0\n\
	ldr r0, _080EAFB0 @ =0x0000feff\n\
	cmp r1, r0\n\
	bls _080EAFC8\n\
	movs r0, 0xFF\n\
	ands r1, r0\n\
	movs r3, 0\n\
	subs r0, r1, 0x1\n\
	lsls r0, 16\n\
	lsrs r5, r0, 16\n\
	ldr r0, _080EAFB4 @ =0x0000ffff\n\
	cmp r5, r0\n\
	beq _080EB00C\n\
	lsls r0, r7, 4\n\
	adds r0, r7\n\
	lsls r0, 3\n\
	subs r0, r7\n\
	lsls r0, 2\n\
	mov r8, r0\n\
_080EAF4A:\n\
	adds r1, r6, 0\n\
	adds r0, r1, 0x1\n\
	lsls r0, 16\n\
	lsrs r6, r0, 16\n\
	lsls r1, 1\n\
	ldr r0, _080EAFAC @ =gEasyChatWordsAlphabetized\n\
	adds r1, r0\n\
	ldrh r4, [r1]\n\
	lsrs r0, r4, 9\n\
	ldr r1, _080EAFB8 @ =0x000001ff\n\
	adds r2, r1, 0\n\
	adds r1, r4, 0\n\
	ands r1, r2\n\
	str r3, [sp, 0xC]\n\
	bl IsEasyChatIndexAndGroupUnlocked\n\
	lsls r0, 24\n\
	ldr r3, [sp, 0xC]\n\
	cmp r0, 0\n\
	beq _080EAF9E\n\
	cmp r3, 0\n\
	bne _080EAF9E\n\
	ldr r3, _080EAFBC @ =gEasyChatScreen\n\
	ldr r2, [r3]\n\
	mov r1, r9\n\
	adds r0, r1, 0x1\n\
	lsls r0, 16\n\
	lsrs r0, 16\n\
	mov r9, r0\n\
	lsls r1, 1\n\
	add r1, r8\n\
	ldr r3, _080EAFC0 @ =0x00000b78\n\
	adds r0, r2, r3\n\
	adds r0, r1\n\
	strh r4, [r0]\n\
	ldr r0, _080EAFC4 @ =0x0000446c\n\
	adds r2, r0\n\
	add r2, r10\n\
	ldrh r0, [r2]\n\
	adds r0, 0x1\n\
	strh r0, [r2]\n\
	movs r3, 0x1\n\
_080EAF9E:\n\
	subs r0, r5, 0x1\n\
	lsls r0, 16\n\
	lsrs r5, r0, 16\n\
	ldr r1, _080EAFB4 @ =0x0000ffff\n\
	cmp r5, r1\n\
	bne _080EAF4A\n\
	b _080EB00C\n\
	.align 2, 0\n\
_080EAFAC: .4byte gEasyChatWordsAlphabetized\n\
_080EAFB0: .4byte 0x0000feff\n\
_080EAFB4: .4byte 0x0000ffff\n\
_080EAFB8: .4byte 0x000001ff\n\
_080EAFBC: .4byte gEasyChatScreen\n\
_080EAFC0: .4byte 0x00000b78\n\
_080EAFC4: .4byte 0x0000446c\n\
_080EAFC8:\n\
	lsrs r0, r4, 9\n\
	ldr r3, _080EB030 @ =0x000001ff\n\
	adds r2, r3, 0\n\
	adds r1, r4, 0\n\
	ands r1, r2\n\
	bl IsEasyChatIndexAndGroupUnlocked\n\
	lsls r0, 24\n\
	cmp r0, 0\n\
	beq _080EB00C\n\
	ldr r0, _080EB034 @ =gEasyChatScreen\n\
	ldr r2, [r0]\n\
	mov r1, r9\n\
	adds r0, r1, 0x1\n\
	lsls r0, 16\n\
	lsrs r0, 16\n\
	mov r9, r0\n\
	lsls r1, 1\n\
	lsls r0, r7, 4\n\
	adds r0, r7\n\
	lsls r0, 3\n\
	subs r0, r7\n\
	lsls r0, 2\n\
	adds r1, r0\n\
	ldr r3, _080EB038 @ =0x00000b78\n\
	adds r0, r2, r3\n\
	adds r0, r1\n\
	strh r4, [r0]\n\
	ldr r0, _080EB03C @ =0x0000446c\n\
	adds r2, r0\n\
	add r2, r10\n\
	ldrh r0, [r2]\n\
	adds r0, 0x1\n\
	strh r0, [r2]\n\
_080EB00C:\n\
	ldr r1, [sp]\n\
	cmp r6, r1\n\
	bcs _080EB014\n\
	b _080EAF14\n\
_080EB014:\n\
	ldr r3, [sp, 0x8]\n\
	lsls r0, r3, 16\n\
	lsrs r7, r0, 16\n\
	cmp r7, 0x1A\n\
	bhi _080EB020\n\
	b _080EAEE4\n\
_080EB020:\n\
	add sp, 0x10\n\
	pop {r3-r5}\n\
	mov r8, r3\n\
	mov r9, r4\n\
	mov r10, r5\n\
	pop {r4-r7}\n\
	pop {r0}\n\
	bx r0\n\
	.align 2, 0\n\
_080EB030: .4byte 0x000001ff\n\
_080EB034: .4byte gEasyChatScreen\n\
_080EB038: .4byte 0x00000b78\n\
_080EB03C: .4byte 0x0000446c\n\
    .syntax divided\n");
}
#else
void SetUnlockedWordsByAlphabet(void)
{
    u16 i;
    u16 index;
    u16 r6;
    u16 r5;
    bool8 r7;

    for (i = 0; i < EC_NUM_ALPHABET_GROUPS; i++)
    {
        u16 word = gEasyChatWordsByLetter[i];
        u16 sp0 = gEasyChatWordsByLetter[i + 1];

        gEasyChatScreen->numUnlockedAlphabetWords[i] = 0;
        index = 0;
        r6 = word;
        while (r6 < sp0)
        {
            u16 word = gEasyChatWordsAlphabetized[r6++];

            if (word > 0xFEFF)
            {
                r5 = word & 0xFF;
                r7 = FALSE;
                while (--r5 != 0xFFFF)
                {
                    word = gEasyChatWordsAlphabetized[r6++];
                    if (IsEasyChatIndexAndGroupUnlocked(EC_GROUP(word), EC_INDEX(word)) && !r7)
                    {
                        gEasyChatScreen->unlockedAlphabetWords[i][index++] = word;
                        gEasyChatScreen->numUnlockedAlphabetWords[i]++;
                        r7 = TRUE;
                    }
                }
            }
            else
            {
                if (IsEasyChatIndexAndGroupUnlocked(EC_GROUP(word), EC_INDEX(word)))
                {
                    gEasyChatScreen->unlockedAlphabetWords[i][index++] = word;
                    gEasyChatScreen->numUnlockedAlphabetWords[i]++;
                }
            }
        }
    }
}
#endif

// loads strings of all easy chat words except for the species and move names.
void LoadEasyChatStrings(void)
{
    u16 group;
    u16 index;

    for (group = 0; group < EC_NUM_GROUPS; group++)
    {
        if (group != EC_GROUP_POKEMON
         && group != EC_GROUP_POKEMON_NATIONAL
         && group != EC_GROUP_MOVE_1
         && group != EC_GROUP_MOVE_2)
        {
            const u8 *wordText = gEasyChatGroupWords[group];

            index = 0;
            while (*wordText != EOS)
            {
                gEasyChatScreen->ecWordStrings[group][index] = wordText;

                // Find the end of the current word
                while (*wordText != EOS)
                    wordText++;
                // Skip over the EOS
                wordText++;

                index++;
            }
        }
    }
}

void SetSelectedWordGroup(void)
{
    const u16 *list;
    u16 r7;
    u16 r9;
    u16 i;

    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        u16 groupId = gEasyChatScreen->selectedGroupId;

        gEasyChatScreen->numUnlockedWordsByGroup[groupId] = 0;
        r7 = 0;
        r9 = 0;
        list = gEasyChatGroupOrders[groupId];
        for (i = 0; i < gEasyChatGroupSizes[gEasyChatScreen->selectedGroupId]; i++)
        {
            if (IsEasyChatIndexAndGroupUnlocked(groupId, list[i]))
            {
                gEasyChatScreen->selectedGroupWords[r9][r7] = EC_WORD(groupId, list[i]);
                gEasyChatScreen->numUnlockedWordsByGroup[groupId]++;
                r7++;
                if (r7 >= NUM_WORD_SELECT_COLUMNS)
                {
                    r7 = 0;
                    r9++;
                }
            }
        }
    }
    else
    {
        u8 groupId = gEasyChatScreen->selectedGroupId;
        u16 r3 = 0;
        u16 r6 = 0;
        u16 i;

        for (i = 0; i < gEasyChatScreen->numUnlockedAlphabetWords[groupId]; i++)
        {
            gEasyChatScreen->selectedGroupWords[r6][r3] = gEasyChatScreen->unlockedAlphabetWords[groupId][i];
            r3++;
            if (r3 >= NUM_WORD_SELECT_COLUMNS)
            {
                r3 = 0;
                r6++;
            }
        }
    }
}

u8 *CopyEasyChatWordPadded(u8 *dest, u16 easyChatWord, u16 totalChars)
{
    u8 *str;

    if (IsEasyChatWordInvalid(easyChatWord))
    {
        str = StringCopy(dest, gText_ThreeQuestionMarks);
    }
    else if (easyChatWord == EC_EMPTY_WORD)
    {
        str = dest;
        str[0] = EOS;  // Why? It's going to get overwritten.
    }
    else
    {
        u16 groupId = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        switch (groupId)
        {
        case EC_GROUP_POKEMON:
        case EC_GROUP_POKEMON_NATIONAL:
            str = StringCopy(dest, gSpeciesNames[index]);
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            str = StringCopy(dest, gMoveNames[index]);
            break;
        default:
            str = StringCopy(dest, gEasyChatScreen->ecWordStrings[groupId][index]);
            break;
        }
    }

    str[0] = EXT_CTRL_CODE_BEGIN;
    str[1] = EXT_CTRL_CODE_CLEAR_TO;
    str[2] = totalChars * 8;
    str += 3;

    *str = EOS;

    return str;
}

u16 GetEasyChatWordStringLength(u16 easyChatWord)
{
    const u8 *wordText;
    u16 length;

    if (IsEasyChatWordInvalid(easyChatWord))
    {
        return StringLength(gText_ThreeQuestionMarks);
    }
    else if (easyChatWord == EC_EMPTY_WORD)
    {
        return 0;
    }
    else
    {
        u16 groupId = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        switch (groupId)
        {
        case EC_GROUP_POKEMON:
        case EC_GROUP_POKEMON_NATIONAL:
            wordText = gSpeciesNames[index];
            break;
        case EC_GROUP_MOVE_1:
        case EC_GROUP_MOVE_2:
            wordText = gMoveNames[index];
            break;
        default:
            wordText = gEasyChatScreen->ecWordStrings[groupId][index];
            break;
        }
    }

    length = 0;
    while (*wordText != EOS)
    {
        wordText++;
        length++;
    }
    return length;
}

static bool8 IsEasyChatWordInvalid(u16 easyChatWord)
{
    const u16 *list;
    u16 i;

    if (easyChatWord == EC_EMPTY_WORD)
    {
        return FALSE;
    }
    else
    {
        u16 groupId = EC_GROUP(easyChatWord);
        u16 index = EC_INDEX(easyChatWord);

        if (groupId < EC_NUM_GROUPS)
        {
            switch (groupId)
            {
            case EC_GROUP_POKEMON:
            case EC_GROUP_POKEMON_NATIONAL:
            case EC_GROUP_MOVE_1:
            case EC_GROUP_MOVE_2:
                list = (u16 *)gEasyChatGroupWords[groupId];
                for (i = 0; i < gEasyChatGroupSizes[groupId]; i++)
                {
                    if (index == list[i])
                        return FALSE;
                }
                break;
            default:
                if (index < gEasyChatGroupSizes[groupId])
                    return FALSE;
                break;
            }
        }
        return TRUE;
    }
}

#if GERMAN
u32 de_sub_80EB748(s32 group, s32 index)
{
    s32 i;
    u16 *words;
    u32 r7 = 0;

    switch (group)
    {
    case EC_GROUP_POKEMON:
    case EC_GROUP_POKEMON_NATIONAL:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        words = (u16 *)gEasyChatGroupWords[group];
        for (i = 0; i < gEasyChatGroupSizes[group]; i++)
        {
            if (index == words[i])
            {
                r7 = i;
                break;
            }
        }
        break;
    default:
        r7 = index;
        break;
    }

    return r7;
}
#endif

// returns the end of the destination buffer text
u8 *CopyEasyChatWord(u8 *dest, u16 easyChatWord)
{
    u16 groupId;
    u16 wordIndex;
    const u8 *src;
    u16 i;

    if (IsEasyChatWordInvalid(easyChatWord))
        return StringCopy(dest, gText_ThreeQuestionMarks);

    if (easyChatWord == EC_EMPTY_WORD)
    {
        *dest = EOS;
        return dest;
    }
    else
    {
        groupId = EC_GROUP(easyChatWord);
        wordIndex = EC_INDEX(easyChatWord);
        switch (groupId)
        {
        case EC_GROUP_POKEMON: // 0
        case EC_GROUP_POKEMON_NATIONAL: // 21
            dest = StringCopy(dest, gSpeciesNames[wordIndex]);
            break;
        case EC_GROUP_MOVE_1: // 18
        case EC_GROUP_MOVE_2: // 19
            dest = StringCopy(dest, gMoveNames[wordIndex]);
            break;
        default:
            src = gEasyChatGroupWords[groupId];
            for (i = wordIndex - 1; i != 0xFFFF; i--)
            {
                while (*src++ != EOS)
                    ;
            }
            dest = StringCopy(dest, src);
            break;
        }
        *dest = EOS;
        return dest;
    }
}

u8 *ConvertEasyChatWordsToString(u8 *dest, u16 *src, u16 columns, u16 rows)
{
    u16 i;
    u16 j;

    const u16 numColumns = columns - 1;

    for (i = 0; i < rows; i++)
    {
        u16 word;

        for (j = 0; j < numColumns; j++)
        {
            dest = CopyEasyChatWord(dest, src[0]);

            if (src[0] != EC_EMPTY_WORD)
            {
                dest[0] = CHAR_SPACE;
                dest++;
            }

            src++;
        }

        word = src[0];
        src++;
        dest = CopyEasyChatWord(dest, word);

        dest[0] = CHAR_NEWLINE;
        dest++;
    }

    dest--;
    dest[0] = EOS;

    return dest;
}

u8 *sub_80EB544(u8 *dest, u16 *src, u16 columns, u16 rows)
{
    u16 i;
    u16 j;

    const u16 numColumns = columns - 1;

    for (i = 0; i < rows; i++)
    {
        u16 word;

        for (j = 0; j < numColumns; j++)
        {
            dest = CopyEasyChatWord(dest, src[0]);

            if (src[0] != EC_EMPTY_WORD)
            {
                dest[0] = CHAR_SPACE;
                dest++;
            }

            src++;
        }

        word = src[0];
        src++;
        dest = CopyEasyChatWord(dest, word);

        // Only difference with ConvertEasyChatWordsToString
        dest[0] = (i == 0) ? CHAR_NEWLINE : CHAR_PROMPT_SCROLL;
        dest++;
    }

    dest--;
    dest[0] = EOS;

    return dest;
}


u16 unref_sub_80EB5E0(u16 easyChatWord)
{
    const u8 *chars;
    u16 i;
    u16 length;
    int groupId, word;


    if (easyChatWord == EC_EMPTY_WORD)
        return 0;

    groupId = EC_GROUP(easyChatWord);
    word = EC_INDEX(easyChatWord);
    switch (groupId)
    {
    case EC_GROUP_POKEMON: // 0
    case EC_GROUP_POKEMON_NATIONAL: // 21
        chars = gSpeciesNames[word];
        break;
    case EC_GROUP_MOVE_1: // 18
    case EC_GROUP_MOVE_2: // 19
        chars = gMoveNames[word];
        break;
    default:
        chars = gEasyChatGroupWords[groupId];
        for (i = word - 1; i != 0xFFFF; i--)
        {
            while (*chars++ != EOS)
                ;
        }
        break;
    }

    length = 0;
    while (*chars != EOS)
    {
        chars++;
        length++;
    }

    return length;
}

bool8 CanPhraseFitInXRowsYCols(u16 *easyChatWords, u16 numRows, u16 numColumns, u16 maxLength)
{
    return FALSE;
}

void unref_sub_80EB684(u8 arg0, u16 arg1)
{
    u16 *ptr;
    u16 c;

    // FIXME: find actual tv shows used
    switch (arg0)
    {
    case 5:
        c = 6;
        ptr = (u16*)((void *)&gSaveBlock1.tvShows[arg1] + 0x04);
        break;
    case 7:
        c = 2;
        ptr = (u16*)((void *)&gSaveBlock1.tvShows[arg1] + 0x1C);
        break;
    case 8:
        c = 1;
        ptr = (u16*)((void *)&gSaveBlock1.tvShows[arg1] + 0x02);
        break;
    default:
        return;
    }

    c -= 1;
    while (c != 0xFFFF)
    {
        *ptr = EC_EMPTY_WORD;
        ptr++;
        c -= 1;
    }
}

void InitializeEasyChatWordArray(u16 *words, u16 length)
{
    u16 i;

    for (i = length - 1; i != EC_EMPTY_WORD; i--)
    {
        *words = EC_EMPTY_WORD;
        words++;
    }

}

u16 GetRandomEasyChatWordFromGroup(u16 groupId)
{
    u16 index = Random() % gEasyChatGroupSizes[groupId];

    if (groupId == EC_GROUP_POKEMON
     || groupId == EC_GROUP_POKEMON_NATIONAL
     || groupId == EC_GROUP_MOVE_1
     || groupId == EC_GROUP_MOVE_2)
    {
        index = ((u16 *) gEasyChatGroupWords[groupId])[index];
    }

    return EC_WORD(groupId, index);
}

u16 GetRandomEasyChatWordFromUnlockedGroup(u16 groupId)
{
    if (!IsEasyChatGroupUnlocked(groupId))
        return EC_EMPTY_WORD;

    if (groupId != EC_GROUP_POKEMON)
    {
        if (groupId == EC_GROUP_TRENDY_SAYING)
            return GetRandomUnlockedTrendySaying();
    }
    else
    {
        return GetRandomUnlockedEasyChatPokemon();
    }

    return GetRandomEasyChatWordFromGroup(groupId);
}

void ShowEasyChatProfile(void)
{
    u16 *easyChatWords;
    u16 columns, rows;

    switch (gSpecialVar_0x8004)
    {
    case EASY_CHAT_TYPE_PROFILE:
        easyChatWords = gSaveBlock1.easyChats.easyChatProfile;
        columns = 2;
        rows = 2;
        break;
    case EASY_CHAT_TYPE_BATTLE_START:
        easyChatWords = gSaveBlock1.easyChats.easyChatBattleStart;
        if (CanPhraseFitInXRowsYCols(gSaveBlock1.easyChats.easyChatBattleStart, 3, 2, 20))
        {
            columns = 2;
            rows = 3;
        }
        else
        {
            columns = 3;
            rows = 2;
        }
        break;
    case EASY_CHAT_TYPE_BATTLE_WON:
        easyChatWords = gSaveBlock1.easyChats.easyChatBattleWon;
        columns = 3;
        rows = 2;
        break;
    case EASY_CHAT_TYPE_BATTLE_LOST:
        easyChatWords = gSaveBlock1.easyChats.easyChatBattleLost;
        columns = 3;
        rows = 2;
        break;
    default:
        return;
    }

    ConvertEasyChatWordsToString(gStringVar4, easyChatWords, columns, rows);
    ShowFieldAutoScrollMessage(gStringVar4);
}

void BufferRandomHobbyOrLifestyleString(void)
{
    u16 groupId, easyChatWord;

    if (Random() & 1)
        groupId = EC_GROUP_HOBBIES;
    else
        groupId = EC_GROUP_LIFESTYLE;

    easyChatWord = GetRandomEasyChatWordFromUnlockedGroup(groupId);
    CopyEasyChatWord(gStringVar2, easyChatWord);
}

static bool8 IsTrendySayingUnlocked(u8 wordIndex)
{
    int shift;
    int byteOffset;

    byteOffset = wordIndex / 8;
    shift = wordIndex % 8;
    return (gSaveBlock1.unlockedTrendySayings[byteOffset] >> shift) & 1;
}

void UnlockTrendySaying(u8 wordIndex)
{
    int shift;
    int byteOffset;

    if (wordIndex < NUM_TRENDY_SAYINGS)
    {
        byteOffset = wordIndex / 8;
        shift = wordIndex % 8;
        gSaveBlock1.unlockedTrendySayings[byteOffset] |= 1 << shift;
    }
}

static u8 GetNumTrendySayingsUnlocked(void)
{
    u8 i, numUnlocked;

    for (i = 0, numUnlocked = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i))
            numUnlocked++;
    }
    return numUnlocked;
}

u16 UnlockRandomTrendySaying(void)
{
    u16 i;
    u16 numUnlocked, numToSkip;

    numUnlocked = GetNumTrendySayingsUnlocked();
    if (numUnlocked == NUM_TRENDY_SAYINGS)
        return EC_EMPTY_WORD;

    numToSkip = Random() % (NUM_TRENDY_SAYINGS - numUnlocked);
    for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i) == 0)
        {
            if (numToSkip == 0)
            {
                UnlockTrendySaying(i);
                return EC_WORD(EC_GROUP_TRENDY_SAYING, i);
            }
            numToSkip--;
        }
    }
    return EC_EMPTY_WORD;
}

static u16 GetRandomUnlockedTrendySaying(void)
{
    u16 i;
    u16 n;

    n = GetNumTrendySayingsUnlocked();
    if (n == 0)
        return EC_EMPTY_WORD;

    n = Random() % n;
    for (i = 0; i < NUM_TRENDY_SAYINGS; i++)
    {
        if (IsTrendySayingUnlocked(i))
        {
            if (n == 0)
                return EC_WORD(EC_GROUP_TRENDY_SAYING, i);
            n--;
        }
    }

    return EC_EMPTY_WORD;
}

static bool8 EasyChatIsNationalPokedexEnabled(void)
{
    return IsNationalPokedexEnabled();
}

static u16 GetRandomUnlockedEasyChatPokemon(void)
{
    u16 *species;
    u16 index;
    u16 i;
    u8 numWords;

    index = EasyChat_GetNumWordsInGroup(EC_GROUP_POKEMON);

    if (index == 0)
        return EC_EMPTY_WORD;

    index = Random() % index;
    species = (u16 *)gEasyChatGroupWords[EC_GROUP_POKEMON];
    for (i = 0, numWords = gEasyChatGroupSizes[EC_GROUP_POKEMON]; i < numWords; i++)
    {
        const u16 dexNum = SpeciesToNationalPokedexNum(*species);
        const u8 local2 = GetSetPokedexFlag(dexNum, FLAG_GET_SEEN);

        if (local2)
        {
            if (index == 0)
                return EC_WORD(EC_GROUP_POKEMON, *species);
            index--;
        }
        species++;
    }
    return EC_EMPTY_WORD;
}
