#include "global.h"
#include "menu_cursor.h"
#include "palette.h"
#include "sprite.h"

#define GFXTAG_OUTLINE_CURSOR           0xFFF0
#define GFXTAG_BLENDED_OUTLINE_CURSOR   0xFFF1
#define PALTAG_OUTLINE_CURSOR           0xFFF0
#define PALTAG_BLENDED_OUTLINE_CURSOR   0xFFF1

EWRAM_DATA static u16 sMenuCursorPalette[PLTT_SIZE_4BPP / sizeof(u16)] = {};
EWRAM_DATA static struct Subsprite sMenuCursorSubsprites[10] = {0};
EWRAM_DATA static u8 sOutlineCursorSpriteId = 0;
EWRAM_DATA static u8 sOutlineCursorWindowSpriteId = 0;
EWRAM_DATA static u8 sBlendedOutlineCursorSpriteId = 0;
EWRAM_DATA static u8 sWasObjWindowEnabled = 0;
EWRAM_DATA static u8 sSavedWinOutHigh = 0;

#if ENGLISH
#include "data/menu_cursor_en.h"
#elif GERMAN
#include "data/menu_cursor_de.h"
#endif // ENGLISH/GERMAN

void ResetOutlineCursorState(void)
{
    sOutlineCursorSpriteId = MAX_SPRITES;
    sOutlineCursorWindowSpriteId = MAX_SPRITES;
    sBlendedOutlineCursorSpriteId = MAX_SPRITES;
    sWasObjWindowEnabled = 0;
    sSavedWinOutHigh = 0;
}

u8 CreateOutlineCursor(u8 subpriority, u16 paletteTag, u8 colorIndex, u16 color, u8 rowWidth)
{
    int templateIndex;
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES || sOutlineCursorWindowSpriteId != MAX_SPRITES)
        DestroyMenuCursor();

    templateIndex = 1;
    if (paletteTag == TAG_NONE)
    {
        sMenuCursorPalette[colorIndex & 0xF] = color;
        if (LoadSpritePalette(&gOutlineCursorSpritePalette) != 0xFF)
        {
            paletteTag = PALTAG_OUTLINE_CURSOR;
            templateIndex = 0;
        }
    }

    LoadSpriteSheetDeferred(&gOutlineCursorSpriteSheets[colorIndex & 0xF]);
    sOutlineCursorSpriteId = CreateSprite(&gOutlineCursorSpriteTemplates[templateIndex], 0, DISPLAY_HEIGHT, subpriority);
    sOutlineCursorWindowSpriteId = CreateSprite(&gOutlineCursorSpriteTemplates[2], 0, DISPLAY_HEIGHT, subpriority);
    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        if (paletteTag == TAG_NONE)
            sprite->oam.paletteNum = 0;
        else
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(paletteTag);
    }
    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        if (paletteTag == TAG_NONE)
            sprite->oam.paletteNum = 0;
        else
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(paletteTag);

        if (!(REG_DISPCNT & (DISPCNT_WIN0_ON | DISPCNT_WIN1_ON)))
            *(u8 *)(REG_ADDR_WINOUT) |= WINOUT_WIN01_BG_ALL | WINOUT_WIN01_OBJ;
        sWasObjWindowEnabled = REG_DISPCNT >> 0xF;
        sSavedWinOutHigh = *(u8 *)(REG_BASE + REG_OFFSET_WINOUT + 1);
        REG_DISPCNT |= DISPCNT_OBJWIN_ON;
        *(u8 *)(REG_ADDR_WINOUT + 1) = WINOUT_WINOBJ_OBJ >> 8;
    }
    SetOutlineCursorWidth(rowWidth);
    return sOutlineCursorSpriteId;
}

// unused
u8 CreateOutlineCursorWithPaletteNum(u8 subpriority, u8 palNum, u8 colorIndex, u8 rowWidth)
{
    u8 result;
    struct Sprite *sprite;

    result = CreateOutlineCursor(subpriority, 0, colorIndex, 0, rowWidth);
    if (result != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->oam.paletteNum = palNum;
    }
    return result;
}

u8 CreateOutlineCursorWithPaletteColor(u8 subpriority, u16 color, u8 rowWidth)
{
    u16 i;
    u8 palNum = 0;
    u16 colorIndex = 0xF;

    for (i = 0; i < BG_PLTT_SIZE / sizeof(u16); i++)
    {
        if (gPlttBufferUnfaded[i] == color)
        {
            palNum = (u8)(i >> 4);
            colorIndex = i & 0xF;
        }
    }

    return CreateOutlineCursorWithPaletteNum(subpriority, palNum, colorIndex, rowWidth);
}

void DestroyMenuCursor(void)
{
    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        LoadTilesForSpriteSheet(&gOutlineCursorSpriteSheets[0]);
        DestroySpriteAndFreeResources(&gSprites[sOutlineCursorSpriteId]);
        sOutlineCursorSpriteId = MAX_SPRITES;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        DestroySpriteAndFreeResources(&gSprites[sOutlineCursorWindowSpriteId]);
        sOutlineCursorWindowSpriteId = MAX_SPRITES;
        if (!sWasObjWindowEnabled)
            REG_DISPCNT &= ~DISPCNT_OBJWIN_ON;
        *(u8 *)(REG_BASE + REG_OFFSET_WINOUT + 1) = sSavedWinOutHigh;
    }

    return;
}

void SetOutlineCursorPosition(u8 x, u8 y)
{
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->invisible = FALSE;
        sprite->centerToCornerVecX = 0;
        sprite->centerToCornerVecY = 0;
        sprite->x = x;
        sprite->y = y;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        sprite->invisible = FALSE;
        sprite->centerToCornerVecX = 0;
        sprite->centerToCornerVecY = 0;
        sprite->x = x;
        sprite->y = y;
    }

    return;
}

void HideOutlineCursor(void)
{
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->invisible = TRUE;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        sprite->invisible = TRUE;
    }

    return;
}

#if ENGLISH
#ifdef NONMATCHING
// Fix pls
void SetOutlineCursorWidth(u8 rowWidth)
{
    u8 count;
    struct Subsprite *subsprites = &sMenuCursorSubsprites[0];
    s16 r2 = -1;
    s32 _a = rowWidth;
    s16 r5;
    s16 i;

    *subsprites = (struct Subsprite){.x = 0, .y = 0, .shape = SPRITE_SHAPE(8x16), .size = SPRITE_SIZE(8x16), .tileOffset = 0, .priority = 0};
    subsprites->x = r2;
    subsprites++;
    count = 1;
    r2 = 1;
    r5 = rowWidth;
    i = r5;
    while ((i -= r2) >= 8)
    {
        if (i > 0x1F)
        {
            *subsprites = gOutlineCursorSubsprite_BodyLarge;
            subsprites->x = r2;
            r2 += 32;
            r5 = rowWidth;
        }
        //_0814A9D4
        else
        {
            r5 = rowWidth;
            if (_a > 0x27 && i > 8)
            {
                *subsprites = gOutlineCursorSubsprite_BodyLarge;
                subsprites->x = (r2 - 32) + (i & ~7);
                r2 += i & 0x18;
            }
            //_0814AA0A
            else
            {
                *subsprites = gOutlineCursorSubsprite_BodySmall;
                subsprites->x = r2;
                r2 += 8;
            }
        }
        //_0814AA20
        subsprites++;
        count++;
        i = r5;
    }
    //_0814AA3A
    *subsprites = gOutlineCursorSubsprite_Right;
    subsprites->x = r2 - 7 + i;
    count++;
    if (sOutlineCursorSpriteId != MAX_SPRITES)
        SetSubspriteTables(&gSprites[sOutlineCursorSpriteId], gDynamicOutlineCursorSubspriteTables + count);
    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
        SetSubspriteTables(&gSprites[sOutlineCursorWindowSpriteId], gDynamicOutlineCursorSubspriteTables + count);
}
#else
NAKED
void SetOutlineCursorWidth(u8 rowWidth)
{
    asm(".syntax unified\n\
    push {r4-r7,lr}\n\
    mov r7, r10\n\
    mov r6, r9\n\
    mov r5, r8\n\
    push {r5-r7}\n\
    sub sp, 0x4\n\
    lsls r0, 24\n\
    ldr r4, _0814A9C4\n\
    ldr r2, _0814A9C8\n\
    lsrs r0, 24\n\
    str r0, [sp]\n\
    movs r0, 0\n\
    movs r1, 0\n\
    movs r1, 0x2\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    strh r2, [r4]\n\
    adds r4, 0x8\n\
    movs r7, 0x1\n\
    movs r2, 0x1\n\
    ldr r1, [sp]\n\
    subs r0, r1, 0x1\n\
    lsls r0, 16\n\
    lsrs r3, r0, 16\n\
    asrs r0, 16\n\
    cmp r0, 0x7\n\
    ble _0814AA3A\n\
    ldr r0, _0814A9CC\n\
    mov r12, r0\n\
    mov r8, r1\n\
    movs r1, 0x8\n\
    negs r1, r1\n\
    mov r10, r1\n\
    ldr r5, _0814A9D0\n\
    mov r9, r5\n\
_0814A99E:\n\
    lsls r0, r3, 16\n\
    asrs r3, r0, 16\n\
    cmp r3, 0x1F\n\
    ble _0814A9D4\n\
    mov r6, r12\n\
    ldr r0, [r6]\n\
    ldr r1, [r6, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    strh r2, [r4]\n\
    lsls r0, r2, 16\n\
    movs r1, 0x80\n\
    lsls r1, 14\n\
    adds r0, r1\n\
    lsrs r2, r0, 16\n\
    ldr r3, [sp]\n\
    lsls r5, r3, 16\n\
    b _0814AA20\n\
    .align 2, 0\n\
_0814A9C4: .4byte sMenuCursorSubsprites\n\
_0814A9C8: .4byte 0x0000ffff\n\
_0814A9CC: .4byte gOutlineCursorSubsprite_BodyLarge\n\
_0814A9D0: .4byte gOutlineCursorSubsprite_BodySmall\n\
_0814A9D4:\n\
    ldr r6, [sp]\n\
    lsls r5, r6, 16\n\
    mov r0, r8\n\
    cmp r0, 0x27\n\
    ble _0814AA0A\n\
    cmp r3, 0x8\n\
    ble _0814AA0A\n\
    mov r6, r12\n\
    ldr r0, [r6]\n\
    ldr r1, [r6, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    lsls r1, r2, 16\n\
    asrs r1, 16\n\
    adds r2, r1, 0\n\
    subs r2, 0x20\n\
    adds r0, r3, 0\n\
    mov r6, r10\n\
    ands r0, r6\n\
    adds r2, r0\n\
    strh r2, [r4]\n\
    movs r0, 0x18\n\
    ands r0, r3\n\
    adds r1, r0\n\
    lsls r1, 16\n\
    lsrs r2, r1, 16\n\
    b _0814AA20\n\
_0814AA0A:\n\
    mov r3, r9\n\
    ldr r0, [r3]\n\
    ldr r1, [r3, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    strh r2, [r4]\n\
    lsls r0, r2, 16\n\
    movs r6, 0x80\n\
    lsls r6, 12\n\
    adds r0, r6\n\
    lsrs r2, r0, 16\n\
_0814AA20:\n\
    adds r4, 0x8\n\
    adds r0, r7, 0x1\n\
    lsls r0, 24\n\
    lsrs r7, r0, 24\n\
    asrs r1, r5, 16\n\
    lsls r0, r2, 16\n\
    asrs r0, 16\n\
    subs r1, r0\n\
    lsls r1, 16\n\
    lsrs r3, r1, 16\n\
    asrs r1, 16\n\
    cmp r1, 0x7\n\
    bgt _0814A99E\n\
_0814AA3A:\n\
    ldr r5, _0814AAA8\n\
    ldr r0, [r5]\n\
    ldr r1, [r5, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    lsls r1, r2, 16\n\
    asrs r1, 16\n\
    subs r1, 0x7\n\
    lsls r0, r3, 16\n\
    asrs r0, 16\n\
    adds r0, r1\n\
    strh r0, [r4]\n\
    adds r0, r7, 0x1\n\
    lsls r0, 24\n\
    lsrs r7, r0, 24\n\
    ldr r6, _0814AAAC\n\
    ldrb r0, [r6]\n\
    cmp r0, 0x40\n\
    beq _0814AA78\n\
    adds r1, r0, 0\n\
    lsls r0, r1, 4\n\
    adds r0, r1\n\
    lsls r0, 2\n\
    ldr r1, _0814AAB0\n\
    adds r2, r0, r1\n\
    lsls r1, r7, 3\n\
    ldr r0, _0814AAB4\n\
    adds r1, r0\n\
    adds r0, r2, 0\n\
    bl SetSubspriteTables\n\
_0814AA78:\n\
    ldr r1, _0814AAB8\n\
    ldrb r0, [r1]\n\
    cmp r0, 0x40\n\
    beq _0814AA98\n\
    adds r1, r0, 0\n\
    lsls r0, r1, 4\n\
    adds r0, r1\n\
    lsls r0, 2\n\
    ldr r1, _0814AAB0\n\
    adds r2, r0, r1\n\
    lsls r1, r7, 3\n\
    ldr r0, _0814AAB4\n\
    adds r1, r0\n\
    adds r0, r2, 0\n\
    bl SetSubspriteTables\n\
_0814AA98:\n\
    add sp, 0x4\n\
    pop {r3-r5}\n\
    mov r8, r3\n\
    mov r9, r4\n\
    mov r10, r5\n\
    pop {r4-r7}\n\
    pop {r0}\n\
    bx r0\n\
    .align 2, 0\n\
_0814AAA8: .4byte gOutlineCursorSubsprite_Right\n\
_0814AAAC: .4byte sOutlineCursorSpriteId\n\
_0814AAB0: .4byte gSprites\n\
_0814AAB4: .4byte gDynamicOutlineCursorSubspriteTables\n\
_0814AAB8: .4byte sOutlineCursorWindowSpriteId\n\
    .syntax divided\n");
}
#endif
#elif GERMAN
NAKED
void SetOutlineCursorWidth(u8 rowWidth)
{
    asm(".syntax unified\n\
    push {r4-r7,lr}\n\
    mov r7, r10\n\
    mov r6, r9\n\
    mov r5, r8\n\
    push {r5-r7}\n\
    sub sp, 0x4\n\
    lsls r0, 24\n\
    ldr r4, _0814A9C4 @ =sMenuCursorSubsprites\n\
    ldr r2, _0814A9C8 @ =0x0000ffff\n\
    lsrs r0, 24\n\
    str r0, [sp]\n\
    ldr r0, _0814A9CC @ =gOutlineCursorSubsprite_Left\n\
    ldr r1, [r0, 0x4]\n\
    ldr r0, [r0]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    strh r2, [r4]\n\
    adds r4, 0x8\n\
    movs r7, 0x1\n\
    movs r2, 0x1\n\
    ldr r1, [sp]\n\
    subs r0, r1, 0x1\n\
    lsls r0, 16\n\
    lsrs r3, r0, 16\n\
    asrs r0, 16\n\
    cmp r0, 0x7\n\
    ble _0814AA3E\n\
    ldr r0, _0814A9D0 @ =gOutlineCursorSubsprite_BodyLarge\n\
    mov r12, r0\n\
    mov r8, r1\n\
    movs r1, 0x8\n\
    negs r1, r1\n\
    mov r10, r1\n\
    ldr r5, _0814A9D4 @ =gOutlineCursorSubsprite_BodySmall\n\
    mov r9, r5\n\
_0814A99E:\n\
    lsls r0, r3, 16\n\
    asrs r3, r0, 16\n\
    cmp r3, 0x1F\n\
    ble _0814A9D8\n\
    mov r6, r12\n\
    ldr r0, [r6]\n\
    ldr r1, [r6, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    strh r2, [r4]\n\
    lsls r0, r2, 16\n\
    movs r1, 0x80\n\
    lsls r1, 14\n\
    adds r0, r1\n\
    lsrs r2, r0, 16\n\
    ldr r3, [sp]\n\
    lsls r5, r3, 16\n\
    b _0814AA24\n\
    .align 2, 0\n\
_0814A9C4: .4byte sMenuCursorSubsprites\n\
_0814A9C8: .4byte 0x0000ffff\n\
_0814A9CC: .4byte gOutlineCursorSubsprite_Left\n\
_0814A9D0: .4byte gOutlineCursorSubsprite_BodyLarge\n\
_0814A9D4: .4byte gOutlineCursorSubsprite_BodySmall\n\
_0814A9D8:\n\
    ldr r6, [sp]\n\
    lsls r5, r6, 16\n\
    mov r0, r8\n\
    cmp r0, 0x27\n\
    ble _0814AA0E\n\
    cmp r3, 0x8\n\
    ble _0814AA0E\n\
    mov r6, r12\n\
    ldr r0, [r6]\n\
    ldr r1, [r6, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    lsls r1, r2, 16\n\
    asrs r1, 16\n\
    adds r2, r1, 0\n\
    subs r2, 0x20\n\
    adds r0, r3, 0\n\
    mov r6, r10\n\
    ands r0, r6\n\
    adds r2, r0\n\
    strh r2, [r4]\n\
    movs r0, 0x18\n\
    ands r0, r3\n\
    adds r1, r0\n\
    lsls r1, 16\n\
    lsrs r2, r1, 16\n\
    b _0814AA24\n\
_0814AA0E:\n\
    mov r3, r9\n\
    ldr r0, [r3]\n\
    ldr r1, [r3, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    strh r2, [r4]\n\
    lsls r0, r2, 16\n\
    movs r6, 0x80\n\
    lsls r6, 12\n\
    adds r0, r6\n\
    lsrs r2, r0, 16\n\
_0814AA24:\n\
    adds r4, 0x8\n\
    adds r0, r7, 0x1\n\
    lsls r0, 24\n\
    lsrs r7, r0, 24\n\
    asrs r1, r5, 16\n\
    lsls r0, r2, 16\n\
    asrs r0, 16\n\
    subs r1, r0\n\
    lsls r1, 16\n\
    lsrs r3, r1, 16\n\
    asrs r1, 16\n\
    cmp r1, 0x7\n\
    bgt _0814A99E\n\
_0814AA3E:\n\
    ldr r5, _0814AAAC @ =gOutlineCursorSubsprite_Right\n\
    ldr r0, [r5]\n\
    ldr r1, [r5, 0x4]\n\
    str r0, [r4]\n\
    str r1, [r4, 0x4]\n\
    lsls r1, r2, 16\n\
    asrs r1, 16\n\
    subs r1, 0x7\n\
    lsls r0, r3, 16\n\
    asrs r0, 16\n\
    adds r0, r1\n\
    strh r0, [r4]\n\
    adds r0, r7, 0x1\n\
    lsls r0, 24\n\
    lsrs r7, r0, 24\n\
    ldr r6, _0814AAB0 @ =sOutlineCursorSpriteId\n\
    ldrb r0, [r6]\n\
    cmp r0, 0x40\n\
    beq _0814AA7C\n\
    adds r1, r0, 0\n\
    lsls r0, r1, 4\n\
    adds r0, r1\n\
    lsls r0, 2\n\
    ldr r1, _0814AAB4 @ =gSprites\n\
    adds r2, r0, r1\n\
    lsls r1, r7, 3\n\
    ldr r0, _0814AAB8 @ =gDynamicOutlineCursorSubspriteTables\n\
    adds r1, r0\n\
    adds r0, r2, 0\n\
    bl SetSubspriteTables\n\
_0814AA7C:\n\
    ldr r1, _0814AABC @ =sOutlineCursorWindowSpriteId\n\
    ldrb r0, [r1]\n\
    cmp r0, 0x40\n\
    beq _0814AA9C\n\
    adds r1, r0, 0\n\
    lsls r0, r1, 4\n\
    adds r0, r1\n\
    lsls r0, 2\n\
    ldr r1, _0814AAB4 @ =gSprites\n\
    adds r2, r0, r1\n\
    lsls r1, r7, 3\n\
    ldr r0, _0814AAB8 @ =gDynamicOutlineCursorSubspriteTables\n\
    adds r1, r0\n\
    adds r0, r2, 0\n\
    bl SetSubspriteTables\n\
_0814AA9C:\n\
    add sp, 0x4\n\
    pop {r3-r5}\n\
    mov r8, r3\n\
    mov r9, r4\n\
    mov r10, r5\n\
    pop {r4-r7}\n\
    pop {r0}\n\
    bx r0\n\
    .align 2, 0\n\
_0814AAAC: .4byte gOutlineCursorSubsprite_Right\n\
_0814AAB0: .4byte sOutlineCursorSpriteId\n\
_0814AAB4: .4byte gSprites\n\
_0814AAB8: .4byte gDynamicOutlineCursorSubspriteTables\n\
_0814AABC: .4byte sOutlineCursorWindowSpriteId\n\
    .syntax divided\n");
}
#endif

void SetOutlineCursorCallback(void (*callback)(struct Sprite *))
{
    struct Sprite *sprite;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        sprite->callback = callback;
    }

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        sprite->callback = callback;
    }

    return;
}

void UpdateOutlineCursorPaletteByColor(u16 color)
{
    struct Sprite *sprite;
    u8 palNum;
    u8 colorIndex;
    u16 paletteEntryIndex;

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        if (sprite->template->paletteTag == TAG_NONE)
        {
            for (palNum = 0, colorIndex = 0xF, paletteEntryIndex = 0; paletteEntryIndex < BG_PLTT_SIZE / sizeof(u16); paletteEntryIndex++)
            {
                if (gPlttBufferUnfaded[paletteEntryIndex] == color)
                {
                    palNum = paletteEntryIndex >> 4;
                    colorIndex = paletteEntryIndex & 0xF;
                }
            }
            sprite->oam.paletteNum = palNum;
            RequestSpriteSheetCopy(&gOutlineCursorSpriteSheets[colorIndex & 0xF]);
        }
    }
    return;
}

void DestroyOutlineCursorWindowSprite(void)
{
    struct Sprite *sprite;

    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        FreeSpriteOamMatrix(sprite);
        DestroySprite(sprite);
        sOutlineCursorWindowSpriteId = MAX_SPRITES;

        if (!sWasObjWindowEnabled)
            REG_DISPCNT &= ~DISPCNT_OBJWIN_ON;
        *(u8 *)(REG_ADDR_WINOUT + 1) = sSavedWinOutHigh;
    }
    return;
}

void SetOutlineCursorWindowSubsprites(int tableIndex)
{
    struct Sprite *sprite;

    CpuCopy16(gOutlineCursorWindowSubspritePointers[tableIndex], &sMenuCursorSubsprites, sizeof(sMenuCursorSubsprites));

    if (sOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorSpriteId];
        SetSubspriteTables(sprite, &gOutlineCursorWindowSubspriteTable[tableIndex]);
    }
    if (sOutlineCursorWindowSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sOutlineCursorWindowSpriteId];
        SetSubspriteTables(sprite, &gOutlineCursorWindowSubspriteTable[tableIndex]);
    }
    return;
}

u8 CreateBlendedOutlineCursor(u8 subpriority, u16 paletteTag, u8 colorIndex, u16 color, u8 widthIndex)
{
    int templateIndex;
    struct Sprite *sprite;

    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
        DestroyBlendedOutlineCursor();

    templateIndex = 1;

    if (paletteTag == TAG_NONE)
    {
        sMenuCursorPalette[colorIndex & 0xF] = color;
        if (LoadSpritePalette(&gBlendedOutlineCursorSpritePalette) != 0xFF )
        {
            paletteTag = PALTAG_BLENDED_OUTLINE_CURSOR;
            templateIndex = 0;
        }
    }

    LoadSpriteSheetDeferred(&gBlendedOutlineCursorSpriteSheets[colorIndex & 0xF]);
#if ENGLISH
    sBlendedOutlineCursorSpriteId = CreateSprite(&gBlendedOutlineCursorSpriteTemplates[templateIndex], 0, DISPLAY_HEIGHT, subpriority);
#elif GERMAN
    sBlendedOutlineCursorSpriteId = CreateSprite(&gBlendedOutlineCursorSpriteTemplates[templateIndex], 0, DISPLAY_HEIGHT + 1, subpriority);
#endif

    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sBlendedOutlineCursorSpriteId];

        if (paletteTag == TAG_NONE)
            sprite->oam.paletteNum = 0;
        else
            sprite->oam.paletteNum = IndexOfSpritePaletteTag(paletteTag);
    }
    SetBlendedOutlineCursorWidth(widthIndex);

    return sBlendedOutlineCursorSpriteId;
}

void DestroyBlendedOutlineCursor(void)
{
    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        LoadTilesForSpriteSheet(&gBlendedOutlineCursorSpriteSheets[0]);
        DestroySpriteAndFreeResources(&gSprites[sBlendedOutlineCursorSpriteId]);
        sBlendedOutlineCursorSpriteId = MAX_SPRITES;
    }
    return;
}

void SetBlendedOutlineCursorPosition(u8 x, u8 y)
{
    struct Sprite *sprite;
    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sBlendedOutlineCursorSpriteId];
        sprite->invisible = FALSE;
        sprite->centerToCornerVecX = 0;
        sprite->centerToCornerVecY = 0;
        sprite->x = x;
        sprite->y = y;
    }
    return;
}

void HideBlendedOutlineCursor()
{
    struct Sprite *sprite;
    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
    {
        sprite = &gSprites[sBlendedOutlineCursorSpriteId];
        sprite->invisible = TRUE;
    }
    return;
}

void SetBlendedOutlineCursorWidth(u8 widthIndex)
{
    if (widthIndex > ARRAY_COUNT(gBlendedOutlineCursorSubspriteTables) - 1)
        widthIndex = 0;

    if (sBlendedOutlineCursorSpriteId != MAX_SPRITES)
        SetSubspriteTables(&gSprites[sBlendedOutlineCursorSpriteId], &gBlendedOutlineCursorSubspriteTables[widthIndex]);
    return;
}

#if GERMAN
void Special_GermanNoOp(void)
{
}
#endif
