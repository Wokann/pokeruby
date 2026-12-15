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
#include "pokemon_storage_system.h"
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


void CreateMainCursorSprite(void);
void SpriteCB_Cursor(struct Sprite *);
void UpdateRectangleCursorAnim(void);
void SpriteCB_RectangleCursorPrimary(struct Sprite *);
void SpriteCB_RectangleCursorMiddle(struct Sprite *);
void SpriteCB_RectangleCursorEnd(struct Sprite *);
void CreateWordSelectCursorSprite(void);
void SpriteCB_WordSelectCursor(struct Sprite *);
void CreateScrollAndPageIndicatorSprites(void);
void SpriteCB_ScrollAndPageIndicator(struct Sprite *);
void InitEasyChatFramePaletteBlend(void);
void SetEasyChatMessageId(u8);
void PrintEasyChatStdMessage(u8);
void DrawEasyChatPhraseFrame(void);
void PrintCurrentPhrase(void);
void PrintCurrentPhraseWords(u16, u16);
void PrintCurrentPhraseAsTextAt(u16, u16);
void ResetLowerWindowScroll(void);
void PrintEasyChatTextAt(const u8 *, u16, u16);
void BufferEasyChatGroupNamesRow(u8 *, u16);
void ClearWordSelectWindow(void);
void EraseWordSelectRows(u16);
u8 UpdateLowerWindowAnim(void);
void InitLowerWindowExpandHorizontalAnim(void);
void InitLowerWindowCollapseHorizontalAnim(void);
void InitKeyboardExpandVerticalAnim(void);
void InitKeyboardCollapseVerticalAnim(void);
void InitKeyboardRightPanelExpandAnim(void);
void InitKeyboardRightPanelCollapseAnim(void);
void InitWordSelectRevealAnim(void);
void InitWordSelectRevealFinishAnim(void);
void InitWordSelectHideAnim(void);
void InitKeyboardRestoreAfterWordSelectAnim(void);
void InitWordSelectCollapseVerticalAnim(void);
void InitLowerWindowAnimRect(u16 *, u16, u16, u16, u16, u16, u16, u16, u16);
void UpdateLowerWindowAnimRect(u16 *);
void InitLowerWindowAnimSource(struct EasyChatWindowAnimSource *, u16, u16, u16, u16, void *);
void UpdateLowerWindowAnimSource(struct EasyChatWindowAnimSource *);
void CopyLowerWindowAnimRectToVram(void *, u16 *, struct EasyChatWindowAnimSource *);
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

EWRAM_DATA u8 gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_GROUP;

static u8 sEasyChatMessageId;

static const u16 sTriangleCursor_Pal[] = INCBIN_U16("graphics/easy_chat/triangle_cursor.gbapal");
const u16 gEasyChatRectangleCursor_Pal[] = INCBIN_U16("graphics/easy_chat/rectangle_cursor.gbapal");
static const u8 sScrollIndicator_Gfx[] = INCBIN_U8("graphics/easy_chat/scroll_indicator.4bpp");
static const u8 sStartSelectButtons_Gfx[] = INCBIN_U8("graphics/easy_chat/start_select_buttons.4bpp");
static const u16 sRSInterviewFrame_Pal[] = INCBIN_U16("graphics/easy_chat/interview_frame.gbapal");
static const u32 sRSInterviewFrame_Gfx[] = INCBIN_U32("graphics/easy_chat/interview_frame.4bpp.lz");
static const u8 sTriangleCursor_Gfx[] = INCBIN_U8("graphics/easy_chat/triangle_cursor.4bpp");

void LoadEasyChatGfx(void)
{
    struct SpriteSheet spriteSheets[] =
    {
        {sTriangleCursor_Gfx, sizeof(sTriangleCursor_Gfx), GFXTAG_TRIANGLE_CURSOR},
        {gEasyChatRectangleCursor_Gfx, 0x700, GFXTAG_RECTANGLE_CURSOR},
        {sScrollIndicator_Gfx, sizeof(sScrollIndicator_Gfx), GFXTAG_SCROLL_INDICATOR},
        {sStartSelectButtons_Gfx, sizeof(sStartSelectButtons_Gfx), GFXTAG_START_SELECT_BUTTONS},
        {NULL, 0, 0},
    };
    struct SpritePalette spritePalettes[] =
    {
        {sTriangleCursor_Pal, PALTAG_TRIANGLE_CURSOR},
        {gEasyChatRectangleCursor_Pal, PALTAG_RECTANGLE_CURSOR},
        {NULL, 0},
    };

    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);
    CreateMainCursorSprite();
    CreateWordSelectCursorSprite();
    CreateScrollAndPageIndicatorSprites();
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
            u16 row = gEasyChatScreen->mainCursorRow;
            u16 column = gEasyChatScreen->mainCursorColumn;
            u16 wordSpacing = 0;
            u16 i;

            for (i = 0; i < column; i++)
                wordSpacing += gEasyChatScreen->phraseWordSpacing[row][i];

            if (row == gEasyChatScreen->numRows)
            {
                sprite->y = 96;
                sprite->x = (column * 7  + 3) * 8 + 4;
            }
            else
            {
                sprite->y = (gEasyChatScreen->phraseFrameTop + row * 2) * 8 + 8;
                sprite->x = (gEasyChatScreen->phraseFrameLeft + wordSpacing + column * 11) * 8 + 4;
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

void SetMainCursorState(u8 state)
{
    switch (state)
    {
    case 0:
        gEasyChatScreen->mainCursorSprite->data[1] = state;
        gEasyChatScreen->mainCursorSprite->x2 = state;
        gEasyChatScreen->mainCursorSprite->invisible = FALSE;
        break;
    case 1:
        gEasyChatScreen->mainCursorSprite->data[1] = state;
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

static const struct OamData sOamData_RectangleCursor =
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

static const union AnimCmd sAnim_RectangleCursorPrimary_OnGroup[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnButton[] =
{
#if ENGLISH
    ANIMCMD_FRAME(8, 5),
#else
    ANIMCMD_FRAME(0, 5),
#endif
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnOthers[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorPrimary_OnLetter[] =
{
    ANIMCMD_FRAME(24, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnGroup[] =
{
    ANIMCMD_FRAME(32, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnButton[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnOthers[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorMiddle_OnLetter[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorEnd_OnGroup[] =
{
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorEnd_OnButton[] =
{
#if ENGLISH
    ANIMCMD_FRAME(40, 5),
#else
    ANIMCMD_FRAME(16, 5),
#endif
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorEnd_OnOthers[] =
{
    ANIMCMD_FRAME(48, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_RectangleCursorEnd_OnLetter[] =
{
    ANIMCMD_FRAME(40, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_RectangleCursorPrimary[] =
{
    sAnim_RectangleCursorPrimary_OnGroup,
    sAnim_RectangleCursorPrimary_OnButton,
    sAnim_RectangleCursorPrimary_OnOthers,
    sAnim_RectangleCursorPrimary_OnLetter,
};

static const union AnimCmd *const sAnims_RectangleCursorMiddle[] =
{
    sAnim_RectangleCursorMiddle_OnGroup,
    sAnim_RectangleCursorMiddle_OnButton,
    sAnim_RectangleCursorMiddle_OnOthers,
    sAnim_RectangleCursorMiddle_OnLetter,
};

static const union AnimCmd *const sAnims_RectangleCursorEnd[] =
{
    sAnim_RectangleCursorEnd_OnGroup,
    sAnim_RectangleCursorEnd_OnButton,
    sAnim_RectangleCursorEnd_OnOthers,
    sAnim_RectangleCursorEnd_OnLetter,
};

void CreateRectangleCursorSprites(void)
{
    struct SpriteTemplate spriteTemplate =
    {
        .tileTag = GFXTAG_RECTANGLE_CURSOR,
        .paletteTag = PALTAG_RECTANGLE_CURSOR,
        .oam = &sOamData_RectangleCursor,
        .anims = sAnims_RectangleCursorPrimary,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_RectangleCursorPrimary,
    };
    u8 spriteId;

    spriteId = CreateSprite(&spriteTemplate, 0, 0, 3);
    gEasyChatScreen->rectangleCursorPrimarySprite = &gSprites[spriteId];

    spriteTemplate.anims = sAnims_RectangleCursorMiddle;
    spriteTemplate.callback = SpriteCB_RectangleCursorMiddle;
    spriteId = CreateSprite(&spriteTemplate, 0, 0, 4);
    gEasyChatScreen->rectangleCursorMiddleSprite = &gSprites[spriteId];

    spriteTemplate.anims = sAnims_RectangleCursorEnd;
    spriteTemplate.callback = SpriteCB_RectangleCursorEnd;
    spriteId = CreateSprite(&spriteTemplate, 0, 0, 5);
    gEasyChatScreen->rectangleCursorEndSprite = &gSprites[spriteId];

    gEasyChatScreen->rectangleCursorPrimarySprite->data[0] = 0;
    gEasyChatScreen->rectangleCursorMiddleSprite->data[0] = 0;
    gEasyChatScreen->rectangleCursorEndSprite->data[0] = 0;

    gEasyChatScreen->rectangleCursorPrimarySprite->data[3] = 0x0101 + IndexOfSpritePaletteTag(PALTAG_RECTANGLE_CURSOR) * 16;
    UpdateRectangleCursorAnim();
    gEasyChatScreen->keyboardCursorMoved = 1;
    REG_BLDCNT = BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
}

void DestroyRectangleCursorSprites(void)
{
    DestroySprite(gEasyChatScreen->rectangleCursorPrimarySprite);
    DestroySprite(gEasyChatScreen->rectangleCursorMiddleSprite);
    DestroySprite(gEasyChatScreen->rectangleCursorEndSprite);
}

void UpdateRectangleCursorAnim(void)
{
    if (gEasyChatScreen->inButtonWindow != 0)
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_BUTTON;
    else if (gEasyChatScreen->inAlphabetMode == 0)
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_GROUP;
    else if (gEasyChatScreen->keyboardRow == 0 && gEasyChatScreen->keyboardColumn == NUM_ALPHABET_COLUMNS - 1)
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_OTHERS;
    else
        gEasyChatRectangleCursorAnim = RECTCURSOR_ANIM_ON_LETTER;

    gEasyChatScreen->rectangleCursorPrimarySprite->data[2] = gEasyChatRectangleCursorAnim;
    gEasyChatScreen->rectangleCursorMiddleSprite->data[2] = gEasyChatRectangleCursorAnim;
    gEasyChatScreen->rectangleCursorEndSprite->data[2] = gEasyChatRectangleCursorAnim;

    StartSpriteAnim(gEasyChatScreen->rectangleCursorPrimarySprite, gEasyChatRectangleCursorAnim);
    StartSpriteAnim(gEasyChatScreen->rectangleCursorMiddleSprite, gEasyChatRectangleCursorAnim);
    StartSpriteAnim(gEasyChatScreen->rectangleCursorEndSprite, gEasyChatRectangleCursorAnim);

    gEasyChatScreen->rectangleCursorPrimarySprite->data[5] = 8;
    gEasyChatScreen->rectangleCursorPrimarySprite->data[6] = 8;
    gEasyChatScreen->rectangleCursorPrimarySprite->data[1] = 0;
}

static const s8 sEasyChatAlphabetCursorColumnOffsets[][NUM_ALPHABET_COLUMNS] =
{
    {1,  3,  5,  8, 10, 12, 15},
    {1,  3,  5,  8, 10, 12,  0},
    {1,  3,  5,  8, 10, 12, 14},
    {1,  3,  5,  8, 10, 12, 14},
};

void SpriteCB_RectangleCursorPrimary(struct Sprite *sprite)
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
        UpdateRectangleCursorAnim();

        gEasyChatScreen->rectangleCursorPrimarySprite->data[5] = 8;
        gEasyChatScreen->rectangleCursorPrimarySprite->data[6] = 8;
        gEasyChatScreen->rectangleCursorPrimarySprite->data[1] = 0;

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
            sprite->x = sEasyChatAlphabetCursorColumnOffsets[gEasyChatScreen->keyboardRow][gEasyChatScreen->keyboardColumn] * 8 + 31;
            sprite->y = (gEasyChatScreen->keyboardRow - gEasyChatScreen->keyboardScrollOffset) * 16 + 96;
            break;
        }
    }
}


void SpriteCB_RectangleCursorMiddle(struct Sprite *sprite)
{
    if (gEasyChatScreen->keyboardCursorMoved != 0 && sprite->data[2] == RECTCURSOR_ANIM_ON_GROUP)
    {
        sprite->x = gEasyChatScreen->rectangleCursorPrimarySprite->x + 32;
        sprite->y = gEasyChatScreen->rectangleCursorPrimarySprite->y;
    }
}

void SpriteCB_RectangleCursorEnd(struct Sprite *sprite)
{
    if (gEasyChatScreen->keyboardCursorMoved != 0)
    {
        switch (sprite->data[2])
        {
        case RECTCURSOR_ANIM_ON_GROUP:
            sprite->x = gEasyChatScreen->rectangleCursorPrimarySprite->x + 64;
            sprite->y = gEasyChatScreen->rectangleCursorPrimarySprite->y;
            break;
#if GERMAN
        case RECTCURSOR_ANIM_ON_BUTTON:
            sprite->x = gEasyChatScreen->rectangleCursorPrimarySprite->x + 28;
            sprite->y = gEasyChatScreen->rectangleCursorPrimarySprite->y;
            break;
#endif
        case RECTCURSOR_ANIM_ON_OTHERS:
            sprite->x = gEasyChatScreen->rectangleCursorPrimarySprite->x + 21;
            sprite->y = gEasyChatScreen->rectangleCursorPrimarySprite->y;
            break;
        }
    }
}

void SetWordSelectCursorAnimEnabled(u8 visible)
{
    gEasyChatScreen->wordSelectCursorSprite->data[1] = (visible == 0);
    gEasyChatScreen->wordSelectCursorSprite->x2 = 0;
}

void SetWordSelectCursorVisibility(u8 visible)
{
    gEasyChatScreen->wordSelectCursorSprite->invisible = (visible == 0);
    SetWordSelectCursorAnimEnabled(visible);
    if (visible != 0)
        gEasyChatScreen->wordSelectCursorMoved = 1;
}

void CreateWordSelectCursorSprite(void)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_TriangleCursor, 0, 0, 0);

    gSprites[spriteId].data[0] = 0;
    gSprites[spriteId].data[1] = 0;
    gEasyChatScreen->wordSelectCursorSprite = &gSprites[spriteId];
    gEasyChatScreen->wordSelectCursorSprite->callback = SpriteCB_WordSelectCursor;
    SetWordSelectCursorVisibility(0);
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

void HideScrollAndPageIndicators(void)
{
    u16 i;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->scrollIndicatorSprites); i++)
    {
        gEasyChatScreen->scrollIndicatorSprites[i]->invisible = TRUE;
        gEasyChatScreen->scrollIndicatorSprites[i]->data[1] = 0;
        gEasyChatScreen->startSelectButtonSprites[i]->invisible = TRUE;
        gEasyChatScreen->startSelectButtonSprites[i]->data[1] = 0;
    }
    gEasyChatScreen->scrollIndicatorsActive = 0;
}

void SetScrollAndPageIndicatorMode(u8 animNum)
{
    s16 indicatorX;
    u16 i;

    if (animNum == 0)
    {
        indicatorX = 100;
        gEasyChatScreen->indicatorScrollOffsetPtr = &gEasyChatScreen->keyboardScrollOffset;
        if (gEasyChatScreen->inAlphabetMode == 0)
            gEasyChatScreen->indicatorScrollOffsetMax = gEasyChatScreen->keyboardLastRow - NUM_GROUP_NAME_ROWS;
        else
            gEasyChatScreen->indicatorScrollOffsetMax = 0;
    }
    else
    {
        indicatorX = 120;
        gEasyChatScreen->indicatorScrollOffsetPtr = &gEasyChatScreen->wordSelectScrollOffset;
        gEasyChatScreen->indicatorScrollOffsetMax = gEasyChatScreen->numWordSelectRows - NUM_WORD_SELECT_ROWS;
        for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->startSelectButtonSprites); i++)
        {
            gEasyChatScreen->startSelectButtonSprites[i]->invisible = FALSE;
            gEasyChatScreen->startSelectButtonSprites[i]->data[1] = 1;
        }
    }

    if (gEasyChatScreen->indicatorScrollOffsetMax < 0)
        gEasyChatScreen->indicatorScrollOffsetMax = 0;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->scrollIndicatorSprites); i++)
    {
        gEasyChatScreen->scrollIndicatorSprites[i]->x = indicatorX;
        gEasyChatScreen->scrollIndicatorSprites[i]->invisible = FALSE;
        gEasyChatScreen->scrollIndicatorSprites[i]->data[1] = 1;
        StartSpriteAnim(gEasyChatScreen->scrollIndicatorSprites[i], animNum);
    }

    gEasyChatScreen->scrollIndicatorsActive = 1;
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

static const union AnimCmd sAnim_ScrollIndicator_Keyboard[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ScrollIndicator_WordSelect[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_ScrollIndicator[] =
{
    sAnim_ScrollIndicator_Keyboard,
    sAnim_ScrollIndicator_WordSelect,
};

static const union AnimCmd sAnim_StartButton[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_SelectButton[] =
{
    ANIMCMD_FRAME(4, 5),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_StartSelectButtons[] =
{
    sAnim_StartButton,
    sAnim_SelectButton,
};

void CreateScrollAndPageIndicatorSprites(void)
{
    struct SpriteTemplate spriteTemplate =
    {
        .tileTag = GFXTAG_SCROLL_INDICATOR,
        .paletteTag = PALTAG_TRIANGLE_CURSOR,
        .oam = &sOamData_ScrollIndicator,
        .anims = sAnims_ScrollIndicator,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_ScrollAndPageIndicator,
    };
    u16 i;
    u8 spriteId;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->scrollIndicatorSprites); i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 0, 84 + i * 72 , 0);
        gEasyChatScreen->scrollIndicatorSprites[i] = &gSprites[spriteId];
        gEasyChatScreen->scrollIndicatorSprites[i]->data[0] = i;
        gEasyChatScreen->scrollIndicatorSprites[i]->vFlip = i;
    }

    spriteTemplate.tileTag = GFXTAG_START_SELECT_BUTTONS;
    spriteTemplate.anims = sAnims_StartSelectButtons;

    for (i = 0; i < ARRAY_COUNT(gEasyChatScreen->startSelectButtonSprites); i++)
    {
        spriteId = CreateSprite(&spriteTemplate, 142 + i * 40, 88, 0);
        gEasyChatScreen->startSelectButtonSprites[i] = &gSprites[spriteId];
        gEasyChatScreen->startSelectButtonSprites[i]->data[0] = i;
        gEasyChatScreen->startSelectButtonSprites[i]->oam.shape = SPRITE_SHAPE(32x8);
        gEasyChatScreen->startSelectButtonSprites[i]->oam.size = SPRITE_SIZE(32x8);
        StartSpriteAnim(gEasyChatScreen->startSelectButtonSprites[i], i);
    }

    SetScrollAndPageIndicatorMode(0);
    HideScrollAndPageIndicators();
}

void SpriteCB_ScrollAndPageIndicator(struct Sprite *sprite)
{
    bool8 invisible;

    if (gEasyChatScreen->scrollIndicatorsActive != 0 && sprite->data[1] != 0)
    {
        if (sprite->data[0] == 0)
        {
            invisible = FALSE;
            if (*gEasyChatScreen->indicatorScrollOffsetPtr == 0)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
        else
        {
            invisible = FALSE;
            if (*gEasyChatScreen->indicatorScrollOffsetPtr == gEasyChatScreen->indicatorScrollOffsetMax)
                invisible = TRUE;
            sprite->invisible = invisible;
        }
    }
}

// defined below
static const struct SpriteTemplate sSpriteTemplate_InterviewFrame;

void CreateInterviewSceneSprites(u8 displayedPersonType, u8 frameId)
{
    struct CompressedSpriteSheet interviewFrameSheet = {sRSInterviewFrame_Gfx, 2048, 0x0006};
    struct SpritePalette interviewFramePalette = {sRSInterviewFrame_Pal, 0x0004};
    s16 x;
    s16 y;
    u16 reporterGfxId;
    u8 spriteId;

    switch (frameId)
    {
    case FRAMEID_INTERVIEW_SHOW_PERSON:
    default:
        x = 64;
        y = 40;
        break;
    case FRAMEID_INTERVIEW:
        x = 36;
        y = 48;
        break;
    }

    switch (displayedPersonType)
    {
    case EASY_CHAT_PERSON_REPORTER_MALE:  // Male reporter
    default:
        reporterGfxId = OBJ_EVENT_GFX_REPORTER_M;
        break;
    case EASY_CHAT_PERSON_REPORTER_FEMALE:  // Female reporter
        reporterGfxId = OBJ_EVENT_GFX_REPORTER_F;
        break;
    }

    LoadCompressedSpriteSheet(&interviewFrameSheet);
    LoadSpritePalette(&interviewFramePalette);
    CreateSprite(&sSpriteTemplate_InterviewFrame, x, y, 1);

    spriteId = CreateObjectGraphicsSprite(
      (gSaveBlock2.playerGender == MALE) ? OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL : OBJ_EVENT_GFX_RIVAL_MAY_NORMAL,
      SpriteCallbackDummy, x - 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 3);
    }

    spriteId = CreateObjectGraphicsSprite(reporterGfxId, SpriteCallbackDummy, x + 12, y, 0);
    if (spriteId != MAX_SPRITES)
    {
        gSprites[spriteId].oam.priority = 0;
        StartSpriteAnim(&gSprites[spriteId], 2);
    }
}

static const struct OamData sOamData_InterviewFrame =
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

static const struct SpriteTemplate sSpriteTemplate_InterviewFrame =
{
    .tileTag = 6,
    .paletteTag = 4,
    .oam = &sOamData_InterviewFrame,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sEasyChatModeWindowSpriteSheet = {gEasyChatMode_Gfx, 4096, 0x0007};

static const struct SpritePalette sEasyChatModeWindowSpritePalette = {gEasyChatMode_Pal, 0x0005};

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

static const union AnimCmd sAnim_ModeWindow_Hidden[] =
{
    ANIMCMD_FRAME(96, 3),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ToAlphabet[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(96, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(0, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ToGroup[] =
{
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(96, 4),
    ANIMCMD_FRAME(64, 4),
    ANIMCMD_FRAME(32, 4),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ShowGroup[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(32, 2),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ShowAlphabet[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(0, 2),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_ModeWindow_ToHidden[] =
{
    ANIMCMD_FRAME(64, 2),
    ANIMCMD_FRAME(96, 2),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_ModeWindow[] =
{
    sAnim_ModeWindow_Hidden,
    sAnim_ModeWindow_ToAlphabet,
    sAnim_ModeWindow_ToGroup,
    sAnim_ModeWindow_ShowGroup,
    sAnim_ModeWindow_ShowAlphabet,
    sAnim_ModeWindow_ToHidden,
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

void CreateModeWindowSprite(void)
{
    u8 spriteId;

    LoadCompressedSpriteSheet(&sEasyChatModeWindowSpriteSheet);
    LoadSpritePalette(&sEasyChatModeWindowSpritePalette);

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

void SetModeWindowAnimForVisibility(u8 visible)
{
    if (gEasyChatScreen->modeWindowSprite != NULL)
    {
        if (visible != 0)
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

static const u16 sEasyChatEmptyWordTilemap[] =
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

static const u8 sEasyChatClearPhraseRowText[] = _("{CLEAR_TO 88}");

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

    CpuCopy16(gEasyChatWordGroup_Tilemap, gEasyChatScreen->wordGroupTilemapBuffer, sizeof(gEasyChatScreen->wordGroupTilemapBuffer));
    LZ77UnCompWram(gEasyChatInputSelect_Tilemap, gEasyChatScreen->inputSelectTilemapBuffer);
    LZ77UnCompVram(gMenuWordGroupFrame_Gfx, BG_CHAR_ADDR(2));
    CpuCopy16(gEasyChatScreen->wordGroupTilemapBuffer, BG_SCREEN_ADDR(13), sizeof(gEasyChatScreen->wordGroupTilemapBuffer));
    LoadPalette(gMenuWordGroupFrame1_Pal, BG_PLTT_ID(4), 2 * PLTT_SIZE_4BPP);

    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_16COLOR | BGCNT_SCREENBASE(14) | BGCNT_TXT256x256;

    DmaClear16(3, BG_SCREEN_ADDR(14), BG_SCREEN_SIZE);
    DmaCopy16Defvars(3, gEasyChatBg2_Gfx, BG_SCREEN_ADDR(12), 64);
    LZ77UnCompVram(gEasyChatBg2_Tilemap, BG_SCREEN_ADDR(14));
    LoadPalette(gEasyChatBg2_Pal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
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

    gEasyChatScreen->lowerWindowAnimDirty = 0;
    InitEasyChatFramePaletteBlend();
    DrawEasyChatPhraseFrame();
    SetEasyChatMessageId(10);
    PrintEasyChatStdMessage(0);
    PrintCurrentPhrase();

    REG_BLDCNT = BLDCNT_EFFECT_NONE;
}

// The components are ORed in the reverse order from the normal RGB macro
#define RGB_(r, g, b) ((((b) & 0x1F) << 10) | (((g) & 0x1F) << 5) | ((r) & 0x1F))

#define R_VAL(color) ((color) & 0x1F)
#define G_VAL(color) (((color) >> 5) & 0x1F)
#define B_VAL(color) (((color) >> 10) & 0x1F)

void InitEasyChatFramePaletteBlend(void)
{
    u16 i;
    u16 colorComponent;
    u16 blendStep;
    s32 startColors[3];
    s32 endColors[3];
    s32 colorSteps[3];

    for (i = 0; i < 3; i++)
    {
        startColors[0] = R_VAL(*(gMenuWordGroupFrame2_Pal + i + 1)) << 8;
        endColors[0] = R_VAL(*(gMenuWordGroupFrame2_Pal + i + 4)) << 8;
        startColors[1] = G_VAL(*(gMenuWordGroupFrame2_Pal + i + 1)) << 8;
        endColors[1] = G_VAL(*(gMenuWordGroupFrame2_Pal + i + 4)) << 8;
        startColors[2] = B_VAL(*(gMenuWordGroupFrame2_Pal + i + 1)) << 8;
        endColors[2] = B_VAL(*(gMenuWordGroupFrame2_Pal + i + 4)) << 8;

        for (colorComponent = 0; colorComponent < 3; colorComponent++)
            colorSteps[colorComponent] = (endColors[colorComponent] - startColors[colorComponent]) / 8;

        for (blendStep = 0; blendStep < 8; blendStep++)
        {
            gEasyChatScreen->framePaletteBlendColors[i][blendStep] = RGB_(startColors[0] >> 8, startColors[1] >> 8, startColors[2] >> 8);
            for (colorComponent = 0; colorComponent < 3; colorComponent++)
                startColors[colorComponent] += colorSteps[colorComponent];
        }
        gEasyChatScreen->framePaletteBlendColors[i][blendStep] = RGB_(endColors[0] >> 8, endColors[1] >> 8, endColors[2] >> 8);
    }
    gEasyChatScreen->framePaletteBlendIndex = 0;
}

void UpdateEasyChatFramePaletteBlend(s8 blendDelta)
{
    u16 i;

    gEasyChatScreen->framePaletteBlendIndex += blendDelta;
    for (i = 0; i < 3; i++)
    {
        gPlttBufferUnfaded[BG_PLTT_ID(5) + 1 + i] = gEasyChatScreen->framePaletteBlendColors[i][gEasyChatScreen->framePaletteBlendIndex];
        gPlttBufferFaded[BG_PLTT_ID(5) + 1 + i] = gEasyChatScreen->framePaletteBlendColors[i][gEasyChatScreen->framePaletteBlendIndex];
    }
}

void ResetEasyChatFramePaletteBlend(void)
{
    gEasyChatScreen->framePaletteBlendIndex = 0;
    UpdateEasyChatFramePaletteBlend(0);
}

void SetEasyChatMessageId(u8 messageId)
{
    sEasyChatMessageId = messageId;
}

u8 GetEasyChatMessageId(void)
{
    return sEasyChatMessageId;
}

void PrintEasyChatText(const u8 *str, u8 x, u8 y, u8 heightInTiles)
{
    Menu_PrintTextAndClearRemainingRows(str, x * 8, y * 8, 176, heightInTiles * 8, 1);
}

void PrintEasyChatStdMessage(u8 msgId)
{
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);

    if (msgId == 10)
    {
        Menu_EraseWindowRect(3, 14, 26, 19);
        SetEasyChatMessageId(10);
        return;
    }

    if (GetEasyChatMessageId() == 10)
        Menu_DrawStdWindowFrame(3, 14, 26, 19);

    SetEasyChatMessageId(msgId);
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
    case EASY_CHAT_TYPE_DUMMY_SHOW:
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
    gEasyChatScreen->titlePrintBuffer[0] = EXT_CTRL_CODE_BEGIN;
    gEasyChatScreen->titlePrintBuffer[1] = EXT_CTRL_CODE_PALETTE;
    gEasyChatScreen->titlePrintBuffer[2] = 1;
    if (titleText != NULL)
    {
        AlignStringInMenuWindow(gEasyChatScreen->titlePrintBuffer + 3, titleText, DISPLAY_WIDTH, 2);
        Menu_PrintText(gEasyChatScreen->titlePrintBuffer, 0, 0);
    }
    else
    {
        u8 *str = gEasyChatScreen->titlePrintBuffer + 3;

        str[0] = EXT_CTRL_CODE_BEGIN;
        str[1] = EXT_CTRL_CODE_CLEAR;
        str[2] = 0x10;
        str[3] = EOS;

        Menu_PrintText(gEasyChatScreen->titlePrintBuffer, 0, 0);
        Menu_PrintText(gEasyChatScreen->titlePrintBuffer, 28, 0);
    }
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void DrawEasyChatPhraseFrame(void)
{
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 3, 3, gEasyChatFrame_Tilemap, 0, 26, 24, 6);
        break;
    case FRAMEID_INTERVIEW:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 14, 2, gEasyChatFrame_Tilemap, 0, 18, 13, 8);
        break;
    case FRAMEID_GENERAL_2x3:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 2, 2, gEasyChatFrame_Tilemap, 0, 10, 26, 8);
        break;
    case FRAMEID_MAIL:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 2, 0, gEasyChatFrame_Tilemap, 0, 0, 26, 10);
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 14, 3, gEasyChatFrame_Tilemap, 13, 18, 13, 4);
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        CopyTilemapRectFixedWidth(BG_SCREEN_ADDR(13), 3, 2, gEasyChatFrame_Tilemap, 0, 32, 24, 4);
        break;
    }
}

void PrintCurrentPhrase(void)
{
    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        PrintCurrentPhraseWords(4, 6);
        break;
    case FRAMEID_INTERVIEW:
        PrintCurrentPhraseWords(2, 17);
        break;
    case FRAMEID_GENERAL_2x3:
        PrintCurrentPhraseWords(3, 5);
        break;
    case FRAMEID_MAIL:
        PrintCurrentPhraseWords(0, 5);
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        PrintCurrentPhraseWords(4, 17);
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        PrintCurrentPhraseWords(3, 6);
        break;
    }
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void PrintCurrentPhraseWords(u16 top, u16 left)
{
    u16 i;
    u16 j;
    u16 phraseWordIndex = 0;
    u16 y = top;

    for (i = 0; i < gEasyChatScreen->numRows; i++)
    {
        u16 x = left;

        for (j = 0; j < gEasyChatScreen->numColumns; j++)
        {
            if (phraseWordIndex >= gEasyChatScreen->maxWords)
            {
                Menu_PrintText(sEasyChatClearPhraseRowText, x, y);
                break;
            }
            if (gEasyChatScreen->currentPhrase[phraseWordIndex] == EC_EMPTY_WORD)
            {
                WriteRectCpu(BG_SCREEN_ADDR(14), x, y, sEasyChatEmptyWordTilemap, 0, 0, 9, 2, 9);
                x += 11;
            }
            else
            {
                CopyEasyChatWordPadded(gEasyChatScreen->wordPrintBuffer, gEasyChatScreen->currentPhrase[phraseWordIndex], 11);
                Menu_PrintText(gEasyChatScreen->wordPrintBuffer, x, y);
                x += gEasyChatScreen->phraseWordSpacing[i][j] + 11;
            }
            phraseWordIndex++;
        }
        y += 2;
    }
}

void PrintCurrentPhraseAsText(void)
{
    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        PrintCurrentPhraseAsTextAt(4, 6);
        break;
    case FRAMEID_INTERVIEW:
        PrintCurrentPhraseAsTextAt(2, 17);
        break;
    case FRAMEID_GENERAL_2x3:
        PrintCurrentPhraseAsTextAt(3, 5);
        break;
    case FRAMEID_MAIL:
        PrintCurrentPhraseAsTextAt(0, 5);
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        PrintCurrentPhraseAsTextAt(4, 17);
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        PrintCurrentPhraseAsTextAt(3, 6);
        break;
    }
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void PrintCurrentPhraseAsTextAt(u16 top, u16 left)
{
    u8 i;
    u8 phraseWordIndex = 0;

    asm("":::"r9");

    for (i = 0; i < gEasyChatScreen->numRows; i++)
    {
        u8 column;
        u8 *text = gEasyChatScreen->phrasePrintBuffer;
        u32 textWidth;

        for (column = 0; column < gEasyChatScreen->numColumns; column++)
        {
            if (phraseWordIndex >= gEasyChatScreen->maxWords)
                break;
            if (gEasyChatScreen->currentPhrase[phraseWordIndex] != EC_EMPTY_WORD)
            {
                text = CopyEasyChatWordPadded(text, gEasyChatScreen->currentPhrase[phraseWordIndex], 0);
                *text++ = CHAR_SPACE;
            }
            phraseWordIndex++;
        }

        textWidth = gEasyChatScreen->numColumns * 11;
        text[0] = EXT_CTRL_CODE_BEGIN;
        text[1] = EXT_CTRL_CODE_CLEAR_TO;
        text[2] = textWidth * 8;
        text[3] = EOS;

        Menu_PrintText(gEasyChatScreen->phrasePrintBuffer, left, top);

        top += 2;
    }
}

void ClearPhraseWindow(void)
{
    u8 topRow;
    u8 numRows;

    BasicInitMenuWindow(&gEasyChatTitleAndPhraseWindowTemplate);
    switch (gEasyChatScreen->frameId)
    {
    case FRAMEID_GENERAL_2x2:
        topRow = 4;
        numRows = 2;
        break;
    case FRAMEID_INTERVIEW:
        topRow = 3;
        numRows = 2;
        break;
    case FRAMEID_GENERAL_2x3:
        topRow = 3;
        numRows = 2;
        break;
    case FRAMEID_MAIL:
        topRow = 1;
        numRows = 3;
        break;
    case FRAMEID_INTERVIEW_SHOW_PERSON:
        topRow = 4;
        numRows = 1;
        break;
    case FRAMEID_COMBINE_TWO_WORDS:
        topRow = 3;
        numRows = 1;
        break;
    default:
        return;
    }
    Menu_BlankWindowRect(2, topRow, 27, numRows * 2 + topRow - 1);
    BasicInitMenuWindow(&gEasyChatMessageWindowTemplate);
}

void PrintKeyboardGroupNames(u8 *text, u8 row)
{
    u8 visibleRow = (row & 7);

    Menu_BlankWindowRect(2, visibleRow * 2, 31, visibleRow * 2 + 1);
    BufferEasyChatGroupNamesRow(text, row);
    PrintEasyChatTextAt(text, 2, visibleRow * 2);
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

static const u8 sEasyChatGermanAlphabetRow0[] = _("{MIN_LETTER_SPACING 8} A B C  D E F  {MIN_LETTER_SPACING 0}mehr");
static const u8 sEasyChatGermanAlphabetRow1[] = _("{MIN_LETTER_SPACING 8} G H I  J K L      ");
static const u8 sEasyChatGermanAlphabetRow2[] = _("{MIN_LETTER_SPACING 8} M N O  P Q R S    ");
static const u8 sEasyChatGermanAlphabetRow3[] = _("{MIN_LETTER_SPACING 8} T U V  W X Y Z    ");
static const u8 *const sEasyChatKeyboardAlphabet[] =
{
    sEasyChatGermanAlphabetRow0,
    sEasyChatGermanAlphabetRow1,
    sEasyChatGermanAlphabetRow2,
    sEasyChatGermanAlphabetRow3,
    sEasyChatGermanAlphabetRow0 + 21,  // pointer to "mehr". What is this for?
};

#endif

void PrintKeyboardText(void)
{
    BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        u16 i;

        for (i = gEasyChatScreen->keyboardScrollOffset; i < gEasyChatScreen->keyboardScrollOffset + NUM_GROUP_NAME_ROWS; i++)
            PrintKeyboardGroupNames(gEasyChatScreen->groupNamePrintBuffer, i);
    }
    else
    {
        ClearWordSelectWindow();
        PrintEasyChatTextAt(sEasyChatKeyboardAlphabet[0], 2, 0);
        PrintEasyChatTextAt(sEasyChatKeyboardAlphabet[1], 2, 2);
        PrintEasyChatTextAt(sEasyChatKeyboardAlphabet[2], 2, 4);
        PrintEasyChatTextAt(sEasyChatKeyboardAlphabet[3], 2, 6);
    }
}

void RestoreKeyboardScrollOffset(void)
{
    ResetLowerWindowScroll();
    if (gEasyChatScreen->inAlphabetMode == 0)
        gEasyChatScreen->scrollOffset += gEasyChatScreen->keyboardScrollOffset * 16;
}

void ResetLowerWindowScroll(void)
{
    gEasyChatScreen->scrollOffset = 0;
}

void PrintEasyChatTextAt(const u8 *text, u16 left, u16 top)
{
    top &= 0xF;
    Menu_PrintText(text, left, top);
}

void BufferEasyChatGroupNamesRow(u8 *dest, u16 row)
{
    u16 i;
    u16 groupIndex = row * 2;

    for (i = 0; i < NUM_GROUP_NAME_COLUMNS; i++)
    {
        dest[0] = EXT_CTRL_CODE_BEGIN;
        dest[1] = EXT_CTRL_CODE_SKIP_TO;
        dest[2] = 88 * i;
        dest += 3;

        dest = CopyEasyChatGroupName(dest, gEasyChatScreen->unlockedGroupIds[row][i], 11);
        groupIndex++;
        if (groupIndex >= gEasyChatScreen->numUnlockedGroups)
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
    u8 *wordText;
    u16 i;

    EraseWordSelectRows(scrollOffset);

    wordText = gEasyChatScreen->wordPrintBuffer;
    wordText[0] = EXT_CTRL_CODE_BEGIN;
    wordText[1] = EXT_CTRL_CODE_CLEAR;
    wordText[2] = 0x10;
    wordText += 3;

    if (gEasyChatScreen->restrictLongWords != 0)
    {
        for (i = 0; i < gEasyChatScreen->wordSelectRowLengths[scrollOffset]; i++)
        {
            if (GetEasyChatWordStringLength(gEasyChatScreen->selectedGroupWords[scrollOffset][i]) == 7)
                BasicInitMenuWindow(&gEasyChatWordSelectLongWordWindowTemplate);
            else
                BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
            CopyEasyChatWordPadded(wordText, gEasyChatScreen->selectedGroupWords[scrollOffset][i], 9);
            PrintEasyChatTextAt(gEasyChatScreen->wordPrintBuffer, i * 11 + 4, scrollOffset * 2);
        }
    }
    else
    {
        BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
        for (i = 0; i < gEasyChatScreen->wordSelectRowLengths[scrollOffset]; i++)
        {
            CopyEasyChatWordPadded(wordText, gEasyChatScreen->selectedGroupWords[scrollOffset][i], 9);
            PrintEasyChatTextAt(gEasyChatScreen->wordPrintBuffer, i * 11 + 4, scrollOffset * 2);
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
    u16 rowsToPrint = min(gEasyChatScreen->numWordSelectRows, NUM_WORD_SELECT_ROWS);
    u16 i;

    for (i = 0; i < rowsToPrint; i++)
        PrintWordSelectText(gEasyChatScreen->wordSelectScrollOffset + i);
    while (i < NUM_WORD_SELECT_ROWS)
        EraseWordSelectRows(i++);
}

void PrintWordSelectRowsDuringScroll(void)
{
    u16 rowsToPrint;
    u16 row;

    if (gEasyChatScreen->scrollChange > 0)
    {
        rowsToPrint = gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->wordSelectScrollOffset + NUM_WORD_SELECT_ROWS;
    }
    else
    {
        rowsToPrint = -gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->wordSelectScrollOffset - rowsToPrint;
    }
    while (--rowsToPrint != 0xFFFF)
        PrintWordSelectText(row++);
}

void PrintKeyboardRowsDuringScroll(void)
{
    u16 rowsToPrint;
    u16 row;
    u16 i;

    BasicInitMenuWindow(&gEasyChatInputSelectWindowTemplate);
    if (gEasyChatScreen->scrollChange < 0)
    {
        rowsToPrint = -gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->keyboardScrollOffset - rowsToPrint;
    }
    else
    {
        rowsToPrint = gEasyChatScreen->scrollChange;
        row = gEasyChatScreen->keyboardScrollOffset + NUM_GROUP_NAME_ROWS;
    }
    for (i = 0; i < rowsToPrint; i++)
    {
        PrintKeyboardGroupNames(gEasyChatScreen->groupNamePrintBuffer, row);
        row++;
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

void DummyBeforeKeyboardCollapse(void)
{
}

void ResetLowerWindowAnimState(void)
{
    gEasyChatScreen->lowerWindowAnimState = 0;
}

bool8 RunKeyboardOpenAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitLowerWindowExpandHorizontalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardExpandVerticalAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 2:
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardRightPanelExpandAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 3:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 5:
        return TRUE;
    }
    return FALSE;
}

bool8 RunKeyboardCloseAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        DummyBeforeKeyboardCollapse();
        InitKeyboardRightPanelCollapseAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 2:
        InitKeyboardCollapseVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 3:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        InitLowerWindowCollapseHorizontalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 5:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 6:
        return TRUE;
    }
    return FALSE;
}

bool8 RunKeyboardModeSwitchCloseAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        DummyBeforeKeyboardCollapse();
        InitKeyboardCollapseVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 RunKeyboardModeSwitchOpenAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitKeyboardExpandVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            return TRUE;
        break;
    }
    return FALSE;
}

bool8 RunWordSelectOpenAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        DummyBeforeKeyboardCollapse();
        InitKeyboardRightPanelCollapseAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 1:
        if (UpdateLowerWindowAnim() != 0)
        {
            InitWordSelectRevealAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 2:
        UpdateEasyChatFramePaletteBlend(1);
        if (UpdateLowerWindowAnim() != 0)
        {
            InitWordSelectRevealFinishAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 3:
        UpdateEasyChatFramePaletteBlend(1);
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 RunReturnToKeyboardAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitWordSelectHideAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        UpdateEasyChatFramePaletteBlend(-1);
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardRestoreAfterWordSelectAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 2:
        UpdateEasyChatFramePaletteBlend(-1);
        if (UpdateLowerWindowAnim() != 0)
        {
            InitKeyboardRightPanelExpandAnim();
            gEasyChatScreen->lowerWindowAnimState++;
        }
        break;
    case 3:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 4:
        return TRUE;
    }
    return FALSE;
}

bool8 RunWordSelectCloseAnimation(void)
{
    switch (gEasyChatScreen->lowerWindowAnimState)
    {
    case 0:
        InitWordSelectCollapseVerticalAnim();
        gEasyChatScreen->lowerWindowAnimState++;
        // fall through
    case 1:
        if (UpdateLowerWindowAnim() != 0)
            gEasyChatScreen->lowerWindowAnimState++;
        break;
    case 2:
        ResetEasyChatFramePaletteBlend();
        return TRUE;
    }
    return FALSE;
}

bool8 UpdateLowerWindowAnim(void)
{
    u16 i;

    if (gEasyChatScreen->lowerWindowAnimFramesRemaining != 0)
    {
        for (i = 0; i < gEasyChatScreen->lowerWindowAnimRectCount; i++)
        {
            UpdateLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[i]);
            UpdateLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[i]);
        }
        gEasyChatScreen->lowerWindowAnimDirty = 1;
        gEasyChatScreen->lowerWindowAnimFramesRemaining--;
        return FALSE;
    }
    return TRUE;
}

void InitLowerWindowExpandHorizontalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 13, 14, 13, 15, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 14, 12, 15, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 30, 0, -2, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 13, 15, 13, 16, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 9, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 12, 16, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 30, 9, -2, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 6;
}

void InitLowerWindowCollapseHorizontalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 1, 14, 13, 15, 2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 14, 24, 15, 0, 0, -2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 18, 0, 2, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 15, 13, 16, 2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 9, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 24, 16, 0, 0, -2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 18, 9, 2, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[4], 1, 14, 1, 16, 0, 0, 2, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[4], 1, 14, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[5], 24, 14, 24, 16, -2, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[5], 24, 14, -2, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 6;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 6;
}

void InitKeyboardExpandVerticalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 1, 14, 13, 15, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 14, 24, 15, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 18, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 15, 13, 16, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 9, 0, -1, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 24, 16, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 18, 9, 0, -1, gEasyChatScreen->inputSelectTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 4;
}

void InitKeyboardCollapseVerticalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 1, 10, 13, 15, 0, 1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 12, 10, 24, 15, 0, 1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 18, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 15, 13, 20, 0, 0, 0, -1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 5, 0, 1, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 12, 15, 24, 20, 0, 0, 0, -1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 18, 5, 0, 1, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[4], 1, 10, 24, 10, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[4], 1, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[5], 1, 20, 24, 20, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[5], 1, 20, 0, -1, gEasyChatScreen->wordGroupTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 6;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 4;
}

void InitKeyboardRightPanelExpandAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 24, 12, 25, 20, 0, 0, 1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 5, 10, -1, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 1;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 5;
}

void InitKeyboardRightPanelCollapseAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 24, 12, 30, 20, 0, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 10, 1, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 30, 12, 31, 20, -1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 30, 12, -1, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 2;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 6;
}

void InitWordSelectRevealAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 20, 10, 25, 20, 0, 0, 1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 25, 0, -1, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 0, 10, 1, 20, 0, 0, 1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 0, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 1, 10, 4, 20, 1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 3;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 2;
}

void InitWordSelectRevealFinishAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 3, 10, 4, 20, 0, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 0, 10, 2, 20, 0, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 0, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 2;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 1;
}

void InitWordSelectHideAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 0, 10, 2, 20, 0, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 3, 10, 5, 20, -1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 26, 10, 30, 20, -1, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 26, 10, -1, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 25, 10, 26, 20, -1, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 29, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 2;
}

void InitKeyboardRestoreAfterWordSelectAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 24, 10, 30, 20, 0, 0, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 24, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 23, 10, 24, 20, 0, 0, -1, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 29, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 2;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 1;
}

void InitWordSelectCollapseVerticalAnim(void)
{
    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[0], 0, 10, 30, 15, 0, 1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[0], 0, 0, 0, 0, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[1], 0, 15, 30, 20, 0, 0, 0, -1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[1], 0, 5, 0, 1, gEasyChatScreen->inputSelectTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[2], 0, 10, 30, 10, 0, 0, 0, 1);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[2], 0, 10, 0, 0, gEasyChatScreen->wordGroupTilemapBuffer);

    InitLowerWindowAnimRect(gEasyChatScreen->lowerWindowAnimRects[3], 0, 20, 30, 20, 0, -1, 0, 0);
    InitLowerWindowAnimSource(&gEasyChatScreen->lowerWindowAnimSources[3], 0, 20, 0, -1, gEasyChatScreen->wordGroupTilemapBuffer);

    gEasyChatScreen->lowerWindowAnimRectCount = 4;
    gEasyChatScreen->lowerWindowAnimFramesRemaining = 5;
}

void InitLowerWindowAnimRect(u16 *rect, u16 left, u16 top, u16 right, u16 bottom, u16 leftStep, u16 topStep, u16 rightStep, u16 bottomStep)
{
    rect[0] = left;
    rect[1] = right;
    rect[2] = top;
    rect[3] = bottom;
    rect[4] = leftStep;
    rect[5] = rightStep;
    rect[6] = topStep;
    rect[7] = bottomStep;
}

void UpdateLowerWindowAnimRect(u16 *rect)
{
    rect[0] += rect[4];
    rect[1] += rect[5];
    rect[2] += rect[6];
    rect[3] += rect[7];
}

void InitLowerWindowAnimSource(struct EasyChatWindowAnimSource *source, u16 tilemapX, u16 tilemapY, u16 tilemapXStep, u16 tilemapYStep, void *tilemap)
{
    source->tilemapX = tilemapX;
    source->tilemapY = tilemapY;
    source->tilemapXStep = tilemapXStep;
    source->tilemapYStep = tilemapYStep;
    source->tilemap = tilemap;
}

void UpdateLowerWindowAnimSource(struct EasyChatWindowAnimSource *source)
{
    source->tilemapX += source->tilemapXStep;
    source->tilemapY += source->tilemapYStep;
}

void CopyLowerWindowAnimToVram(void)
{
    u16 i;

    if (gEasyChatScreen->lowerWindowAnimDirty != 0)
    {
        for (i = 0; i < gEasyChatScreen->lowerWindowAnimRectCount; i++)
            CopyLowerWindowAnimRectToVram(BG_SCREEN_ADDR(13), gEasyChatScreen->lowerWindowAnimRects[i], &gEasyChatScreen->lowerWindowAnimSources[i]);
        gEasyChatScreen->lowerWindowAnimDirty = 0;
    }
}

void CopyLowerWindowAnimRectToVram(void *destTilemap, u16 *rect, struct EasyChatWindowAnimSource *source)
{
    s16 width = rect[1] - rect[0];
    s16 height = rect[3] - rect[2];

    if (width > 0 && height > 0)
        CopyTilemapRectFixedWidth(destTilemap, rect[0], rect[2], source->tilemap, source->tilemapX, source->tilemapY, width, height);
}

// Strange...
void UpdateEasyChatScanlineEffect(void)
{
    u16 *scanlineBuffer;
    u16 scanlineOffset;
    u16 i;

    scanlineBuffer = gScanlineEffectRegBuffers[gScanlineEffect.srcBuffer];
    scanlineBuffer += 88;
    scanlineOffset = (gEasyChatScreen->scrollOffset - 88) & 0xFF;

    for (i = 0; i < 64; i++)
    {
        if (gEasyChatScreen->scrollOffset + i == 128)
            scanlineOffset = (-i - 88) & 0xFF;
        *scanlineBuffer++ = scanlineOffset;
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
    u16 wordListIndex;
    u16 wordsRemaining;
    bool8 hasUnlockedWord;

    for (i = 0; i < EC_NUM_ALPHABET_GROUPS; i++)
    {
        u16 firstWordIndex = gEasyChatWordsByLetter[i];
        u16 nextLetterWordIndex = gEasyChatWordsByLetter[i + 1];

        gEasyChatScreen->numUnlockedAlphabetWords[i] = 0;
        index = 0;
        wordListIndex = firstWordIndex;
        while (wordListIndex < nextLetterWordIndex)
        {
            u16 word = gEasyChatWordsAlphabetized[wordListIndex++];

            if (word > 0xFEFF)
            {
                wordsRemaining = word & 0xFF;
                hasUnlockedWord = FALSE;
                while (--wordsRemaining != 0xFFFF)
                {
                    word = gEasyChatWordsAlphabetized[wordListIndex++];
                    if (IsEasyChatIndexAndGroupUnlocked(EC_GROUP(word), EC_INDEX(word)) && !hasUnlockedWord)
                    {
                        gEasyChatScreen->unlockedAlphabetWords[i][index++] = word;
                        gEasyChatScreen->numUnlockedAlphabetWords[i]++;
                        hasUnlockedWord = TRUE;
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
    u16 column;
    u16 row;
    u16 i;

    if (gEasyChatScreen->inAlphabetMode == 0)
    {
        u16 groupId = gEasyChatScreen->selectedGroupId;

        gEasyChatScreen->numUnlockedWordsByGroup[groupId] = 0;
        column = 0;
        row = 0;
        list = gEasyChatGroupOrders[groupId];
        for (i = 0; i < gEasyChatGroupSizes[gEasyChatScreen->selectedGroupId]; i++)
        {
            if (IsEasyChatIndexAndGroupUnlocked(groupId, list[i]))
            {
                gEasyChatScreen->selectedGroupWords[row][column] = EC_WORD(groupId, list[i]);
                gEasyChatScreen->numUnlockedWordsByGroup[groupId]++;
                column++;
                if (column >= NUM_WORD_SELECT_COLUMNS)
                {
                    column = 0;
                    row++;
                }
            }
        }
    }
    else
    {
        u8 groupId = gEasyChatScreen->selectedGroupId;
        u16 alphabetColumn = 0;
        u16 alphabetRow = 0;
        u16 i;

        for (i = 0; i < gEasyChatScreen->numUnlockedAlphabetWords[groupId]; i++)
        {
            gEasyChatScreen->selectedGroupWords[alphabetRow][alphabetColumn] = gEasyChatScreen->unlockedAlphabetWords[groupId][i];
            alphabetColumn++;
            if (alphabetColumn >= NUM_WORD_SELECT_COLUMNS)
            {
                alphabetColumn = 0;
                alphabetRow++;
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
u32 GetEasyChatWordIndexInGroup(s32 group, s32 wordId)
{
    s32 i;
    u16 *words;
    u32 wordIndex = 0;

    switch (group)
    {
    case EC_GROUP_POKEMON:
    case EC_GROUP_POKEMON_NATIONAL:
    case EC_GROUP_MOVE_1:
    case EC_GROUP_MOVE_2:
        words = (u16 *)gEasyChatGroupWords[group];
        for (i = 0; i < gEasyChatGroupSizes[group]; i++)
        {
            if (wordId == words[i])
            {
                wordIndex = i;
                break;
            }
        }
        break;
    default:
        wordIndex = wordId;
        break;
    }

    return wordIndex;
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

u8 *ConvertEasyChatWordsToStringWithScroll(u8 *dest, u16 *src, u16 columns, u16 rows)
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


u16 UnusedGetEasyChatWordStringLength(u16 easyChatWord)
{
    const u8 *chars;
    u16 i;
    u16 length;
    int groupId, wordIndex;


    if (easyChatWord == EC_EMPTY_WORD)
        return 0;

    groupId = EC_GROUP(easyChatWord);
    wordIndex = EC_INDEX(easyChatWord);
    switch (groupId)
    {
    case EC_GROUP_POKEMON: // 0
    case EC_GROUP_POKEMON_NATIONAL: // 21
        chars = gSpeciesNames[wordIndex];
        break;
    case EC_GROUP_MOVE_1: // 18
    case EC_GROUP_MOVE_2: // 19
        chars = gMoveNames[wordIndex];
        break;
    default:
        chars = gEasyChatGroupWords[groupId];
        for (i = wordIndex - 1; i != 0xFFFF; i--)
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

void ClearTVShowEasyChatWords(u8 group, u16 showIndex)
{
    u16 *words;
    u16 wordCount;

    // FIXME: find actual tv shows used
    switch (group)
    {
    case 5:
        wordCount = 6;
        words = (u16*)((void *)&gSaveBlock1.tvShows[showIndex] + 0x04);
        break;
    case 7:
        wordCount = 2;
        words = (u16*)((void *)&gSaveBlock1.tvShows[showIndex] + 0x1C);
        break;
    case 8:
        wordCount = 1;
        words = (u16*)((void *)&gSaveBlock1.tvShows[showIndex] + 0x02);
        break;
    default:
        return;
    }

    wordCount -= 1;
    while (wordCount != 0xFFFF)
    {
        *words = EC_EMPTY_WORD;
        words++;
        wordCount -= 1;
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
        const u8 isSeen = GetSetPokedexFlag(dexNum, FLAG_GET_SEEN);

        if (isSeen)
        {
            if (index == 0)
                return EC_WORD(EC_GROUP_POKEMON, *species);
            index--;
        }
        species++;
    }
    return EC_EMPTY_WORD;
}
