#include "global.h"
#include "list_menu.h"
#include "item_menu.h"
#include "constants/items.h"
#include "link.h"
#include "mail.h"
#include "main.h"
#include "constants/maps.h"
#include "menu.h"
#include "menu_helpers.h"
#include "overworld.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "task.h"
#include "string_util.h"
#include "text.h"

#define SCROLL_INDICATOR_PAL_TAG 6

static void SpriteCallback_ScrollIndicatorArrow(struct Sprite *sprite);

static EWRAM_DATA u8 gVerticalScrollIndicatorIds[4] = {0};
static EWRAM_DATA struct YesNoFuncTable sYesNo = {0};

static TaskFunc sMessageNextTask;

static const u8 gSpriteImage_83E5808[] = INCBIN_U8("graphics/unknown_sprites/83E59A0/0.4bpp");

static const u8 gSpriteImage_83E5848[] = INCBIN_U8("graphics/unknown_sprites/83E59A0/1.4bpp");

static const u8 gSpriteImage_83E5888[] = INCBIN_U8("graphics/unknown_sprites/83E59B0/0.4bpp");

static const u8 gSpriteImage_83E58C8[] = INCBIN_U8("graphics/unknown_sprites/83E59B0/1.4bpp");

static const u8 gSpriteImage_83E5908[] = INCBIN_U8("graphics/unknown_sprites/83E59C0/0.4bpp");

static const u8 gSpriteImage_83E5928[] = INCBIN_U8("graphics/unknown_sprites/83E59C0/1.4bpp");

static const u16 Palette_3E5948[] = INCBIN_U16("graphics/interface/83E5948.gbapal");

static const struct SpritePalette gUnknown_083E5968 = { Palette_3E5948, SCROLL_INDICATOR_PAL_TAG };

static const struct OamData gOamData_83E5970 =
{
    .tileNum = 1
};

static const struct OamData gOamData_83E5978 =
{
    .shape = ST_OAM_H_RECTANGLE,
    .tileNum = 1
};

static const struct OamData gOamData_83E5980 =
{
    .shape = ST_OAM_V_RECTANGLE,
    .tileNum = 1
};

static const union AnimCmd gSpriteAnim_83E5988[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd gSpriteAnim_83E5990[] =
{
    ANIMCMD_FRAME(1, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const gSpriteAnimTable_83E5998[] =
{
    gSpriteAnim_83E5988,
    gSpriteAnim_83E5990,
};

static const struct SpriteFrameImage gSpriteImageTable_83E59A0[] =
{
    obj_frame_tiles(gSpriteImage_83E5808),
    obj_frame_tiles(gSpriteImage_83E5848),
};

static const struct SpriteFrameImage gSpriteImageTable_83E59B0[] =
{
    obj_frame_tiles(gSpriteImage_83E5888),
    obj_frame_tiles(gSpriteImage_83E58C8),
};

static const struct SpriteFrameImage gSpriteImageTable_83E59C0[] =
{
    obj_frame_tiles(gSpriteImage_83E5908),
    obj_frame_tiles(gSpriteImage_83E5928),
};

static const struct SpriteTemplate gSpriteTemplate_83E59D0 =
{
    .tileTag = TAG_NONE,
    .paletteTag = SCROLL_INDICATOR_PAL_TAG,
    .oam = &gOamData_83E5978,
    .anims = gSpriteAnimTable_83E5998,
    .images = gSpriteImageTable_83E59A0,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallback_ScrollIndicatorArrow,
};

static const struct SpriteTemplate gSpriteTemplate_83E59E8 =
{
    .tileTag = TAG_NONE,
    .paletteTag = SCROLL_INDICATOR_PAL_TAG,
    .oam = &gOamData_83E5980,
    .anims = gSpriteAnimTable_83E5998,
    .images = gSpriteImageTable_83E59B0,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallback_ScrollIndicatorArrow,
};

static const struct SpriteTemplate gSpriteTemplate_83E5A00 =
{
    .tileTag = TAG_NONE,
    .paletteTag = SCROLL_INDICATOR_PAL_TAG,
    .oam = &gOamData_83E5970,
    .anims = gSpriteAnimTable_83E5998,
    .images = gSpriteImageTable_83E59C0,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

void ClearBGTilemapBuffers(void)
{
    memset(&gBGTilemapBuffers[1], 0, BG_SCREEN_SIZE);
    memset(&gBGTilemapBuffers[2], 0, BG_SCREEN_SIZE);
    memset(&gBGTilemapBuffers[3], 0, BG_SCREEN_SIZE);
}

// display message box, fill box with tile if tile is not zero, print string
static void PrintMessage(const u8 *string, u16 tile)
{
    Menu_DisplayDialogueFrame();
    if (tile)
    {
        FillTilemapRectFixedWidth(&gBGTilemapBuffers[1][0], 2, 15, 26, 4, tile);
    }
    MenuPrintMessageDefaultCoords(string);
}

static void Task_ContinueTaskAfterMessagePrints(u8 taskId)
{
    if (Menu_UpdateWindowText() == TRUE)
    {
        sMessageNextTask(taskId);
    }
}

void DisplayItemMessageOnField(u8 taskId, const u8 *string, TaskFunc taskFunc, u16 tile)
{
    PrintMessage(string, tile);
    sMessageNextTask = taskFunc;
    gTasks[taskId].func = Task_ContinueTaskAfterMessagePrints;
}

static void Task_CallYesOrNoCallback(u8 taskId)
{
    switch (Menu_ProcessInputNoWrap_())
    {
    case 0:
        PlaySE(SE_SELECT);
        sYesNo.yesFunc(taskId);
        break;
    case 1:
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        sYesNo.noFunc(taskId);
    }
}

void DoYesNoFuncWithChoice(u8 taskId, const struct YesNoFuncTable *funcTable)
{
    sYesNo = *funcTable;
    gTasks[taskId].func = Task_CallYesOrNoCallback;
}

static void PrintStringWithPalette(const u8 *str, u8 paletteNum, u8 left, u8 top)
{
    u8 paletteStr[] = _("{PALETTE 0}");

    if (paletteNum != 0xFF)
    {
        paletteStr[2] = paletteNum;
        StringCopy(gStringVar4, paletteStr);
        StringAppend(gStringVar4, str);
        paletteStr[2] = gMenuWindowPtr->paletteNum;
        StringAppend(gStringVar4, paletteStr);
    }
    else
    {
        StringCopy(gStringVar4, str);
    }

    Menu_PrintText(gStringVar4, left, top);
}

// unused
void PrintNumberWithPalette(s32 value, u8 paletteNum, u8 n, u8 mode, u8 left, u8 top)
{
    ConvertIntToDecimalStringN(gStringVar1, value, mode, n);
    if (paletteNum != 0xFF)
    {
        PrintStringWithPalette(gStringVar1, paletteNum, left, top);
    }
    else
    {
        Menu_PrintText(gStringVar1, left, top);
    }
}

// unused
void PrintTriangleCursorWithPalette(u8 left, u8 top, u8 paletteNum)
{
    u8 cursorStr[] = _("▶");
    PrintStringWithPalette(cursorStr, paletteNum, left, top);
}

u8 GetLRKeysPressed(void)
{
    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
    {
        if (JOY_NEW(L_BUTTON))
        {
            return MENU_L_PRESSED;
        }
        if (JOY_NEW(R_BUTTON))
        {
            return MENU_R_PRESSED;
        }
    }

    return 0;
}

u8 GetLRKeysPressedAndHeld(void)
{
    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
    {
        if (JOY_REPEAT(L_BUTTON))
        {
            return MENU_L_PRESSED;
        }
        if (JOY_REPEAT(R_BUTTON))
        {
            return MENU_R_PRESSED;
        }
    }

    return 0;
}

bool8 IsHoldingItemAllowed(u16 itemId)
{
    if (itemId != ITEM_ENIGMA_BERRY)
    {
        return TRUE;
    }

    if (!(gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_TRADE_CENTER) && gSaveBlock1.location.mapNum == MAP_NUM(MAP_TRADE_CENTER)))
    {
        return TRUE;
    }

    return FALSE;
}

bool8 IsWritingMailAllowed(u16 itemId)
{
    if (IsOverworldLinkActive() != TRUE)
    {
        return TRUE;
    }

    if (ItemIsMail(itemId) != TRUE)
    {
        return TRUE;
    }

    return FALSE;
}

bool8 MenuHelpers_IsLinkActive(void)
{
    if (IsOverworldLinkActive() == TRUE || gReceivedRemoteLinkPlayers == TRUE)
    {
        return TRUE;
    }

    return FALSE;
}

void ResetVramOamAndBgCntRegs(void)
{
    REG_DISPCNT = 0;
    REG_BG3CNT = 0;
    REG_BG2CNT = 0;
    REG_BG1CNT = 0;
    REG_BG0CNT = 0;
    REG_BG3HOFS = 0;
    REG_BG3VOFS = 0;
    REG_BG2HOFS = 0;
    REG_BG2VOFS = 0;
    REG_BG1HOFS = 0;
    REG_BG1VOFS = 0;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    DmaFill16Large(3, 0, (u8 *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, OAM, OAM_SIZE);
    DmaClear16(3, PLTT, PLTT_SIZE);
}

void SetVBlankHBlankCallbacksToNull(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
}

void ClearVerticalScrollIndicatorPalettes(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(gVerticalScrollIndicatorIds); i++)
    {
        gVerticalScrollIndicatorIds[i] = SPRITE_NONE;
    }

    FreeSpritePaletteByTag(SCROLL_INDICATOR_PAL_TAG);
    LoadSpritePalette(&gUnknown_083E5968);
}

void sub_80F9480(u8 *data, u8 n)
{
    u8 i;

    for (i = 0; i < n; i++)
    {
        data[i] = SPRITE_NONE;
    }
}

void sub_80F94A4(u8 animNum, u8 *spriteId, s16 x, s16 y)
{
    if (animNum <= 5)
    {
        if (*spriteId == SPRITE_NONE)
        {
            *spriteId = CreateSprite(&gSpriteTemplate_83E5A00, x, y, 0);
        }
        animNum -= 4;
        StartSpriteAnim(&gSprites[*spriteId], animNum);
    }
}

void sub_80F94F8(u8 *spriteId)
{
    if (*spriteId != SPRITE_NONE)
    {
        DestroySprite(&gSprites[*spriteId]);
        *spriteId = SPRITE_NONE;
    }
}

void sub_80F9520(u8 *data, u8 n)
{
    u8 i;

    for (i = 0; i < 8; i++)
    {
        sub_80F94F8(&data[i]);
    }
}

void CreateVerticalScrollIndicators(u8 id, u16 x, u16 y)
{
    if (id >= ARRAY_COUNT(gVerticalScrollIndicatorIds))
    {
        return;
    }

    switch (id)
    {
    case SCROLL_ARROW_UP:
        if (gVerticalScrollIndicatorIds[SCROLL_ARROW_UP] == SPRITE_NONE)
        {
            gVerticalScrollIndicatorIds[SCROLL_ARROW_UP] = CreateSprite(&gSpriteTemplate_83E59D0, x, y, 0);
            gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_UP]].data[2] = -1;
            if (gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN] != SPRITE_NONE)
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_UP]].y2 = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN]].y2 * -1;
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_UP]].data[3] = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN]].data[3];
            }
            else
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_UP]].data[3] = 0;
            }
        }
        break;

    case SCROLL_ARROW_DOWN:
        if (gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN] == SPRITE_NONE)
        {
            gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN] = CreateSprite(&gSpriteTemplate_83E59D0, x, y, 0);
            gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN]].data[2] = 1;
            if (gVerticalScrollIndicatorIds[SCROLL_ARROW_UP] != SPRITE_NONE)
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN]].y2 = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_UP]].y2 * -1;
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN]].data[3] = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_UP]].data[3];
            }
            else
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_DOWN]].data[3] = 0;
            }
        }
        break;

     case SCROLL_ARROW_LEFT:
        if (gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT] == SPRITE_NONE)
        {
            gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT] = CreateSprite(&gSpriteTemplate_83E59E8, x, y, 0);
            gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT]].data[0] = -1;
            if (gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT] != SPRITE_NONE)
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT]].x2 = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT]].x2 * -1;
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT]].data[1] = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT]].data[1];
            }
            else
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT]].data[1] = 0;
            }
        }
        break;

    case SCROLL_ARROW_RIGHT:
        if (gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT] == SPRITE_NONE)
        {
            gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT] = CreateSprite(&gSpriteTemplate_83E59E8, x, y, 0);
            gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT]].data[0] = 1;
            if (gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT] != SPRITE_NONE)
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT]].x2 = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT]].x2 * -1;
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT]].data[1] = gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_LEFT]].data[1];
            }
            else
            {
                gSprites[gVerticalScrollIndicatorIds[SCROLL_ARROW_RIGHT]].data[1] = 0;
            }
        }
        break;
    }

    StartSpriteAnim(&gSprites[gVerticalScrollIndicatorIds[id]], id & 1);
}

void SetVerticalScrollIndicators(u8 id, bool8 invisible)
{
    if (id < ARRAY_COUNT(gVerticalScrollIndicatorIds) && gVerticalScrollIndicatorIds[id] != SPRITE_NONE)
    {
        gSprites[gVerticalScrollIndicatorIds[id]].invisible = invisible;
    }
}

void DestroyVerticalScrollIndicator(u8 id)
{
    if (id < ARRAY_COUNT(gVerticalScrollIndicatorIds) && gVerticalScrollIndicatorIds[id] != SPRITE_NONE)
    {
        DestroySprite(&gSprites[gVerticalScrollIndicatorIds[id]]);
        gVerticalScrollIndicatorIds[id] = SPRITE_NONE;
    }
}

void LoadScrollIndicatorPalette(void)
{
    LoadSpritePalette(&gUnknown_083E5968);
}

void BuyMenuFreeMemory(void)
{
    FreeSpritePaletteByTag(SCROLL_INDICATOR_PAL_TAG);
}

static void SpriteCallback_ScrollIndicatorArrow(struct Sprite *sprite)
{
    if (sprite->data[1] == 0)
    {
        sprite->x2 += sprite->data[0];
    }
    if (sprite->data[3] == 0)
    {
        sprite->y2 += sprite->data[2];
    }
    sprite->data[1]++;
    sprite->data[3]++;
    if (sprite->data[1] > 2)
    {
        sprite->data[1] = 0;
    }
    if (sprite->data[3] > 2)
    {
        sprite->data[3] = 0;
    }
    if (sprite->x2 == 8 || sprite->x2 == -8)
    {
        sprite->x2 = 0;
    }
    if (sprite->y2 == 8 || sprite->y2 == -8)
    {
        sprite->y2 = 0;
    }
}

void StopVerticalScrollIndicators(u8 id)
{
    if (gVerticalScrollIndicatorIds[id] != SPRITE_NONE && id < ARRAY_COUNT(gVerticalScrollIndicatorIds))
    {
        gSprites[gVerticalScrollIndicatorIds[id]].callback = SpriteCallbackDummy;
    }
}

void StartVerticalScrollIndicators(u8 id)
{
    if (gVerticalScrollIndicatorIds[id] != SPRITE_NONE && id < ARRAY_COUNT(gVerticalScrollIndicatorIds))
    {
        gSprites[gVerticalScrollIndicatorIds[id]].callback = SpriteCallback_ScrollIndicatorArrow;
    }
}

static void ResetVerticalScrollIndicators(u8 id)
{
    if (gVerticalScrollIndicatorIds[id] != SPRITE_NONE && id < ARRAY_COUNT(gVerticalScrollIndicatorIds))
    {
        gSprites[gVerticalScrollIndicatorIds[id]].x2 = 0;
        gSprites[gVerticalScrollIndicatorIds[id]].y2 = 0;
        gSprites[gVerticalScrollIndicatorIds[id]].data[1] = 0;
        gSprites[gVerticalScrollIndicatorIds[id]].data[3] = 0;
    }
}

void PauseVerticalScrollIndicator(u8 id)
{
    StopVerticalScrollIndicators(id);
    ResetVerticalScrollIndicators(id);
}

void SetVerticalScrollIndicatorPriority(u8 id, u8 priority)
{
    if (gVerticalScrollIndicatorIds[id] != SPRITE_NONE && id < ARRAY_COUNT(gVerticalScrollIndicatorIds))
    {
        gSprites[gVerticalScrollIndicatorIds[id]].oam.priority = priority;
    }
}
