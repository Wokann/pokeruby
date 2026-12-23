#include "global.h"
#include "task.h"
#include "menu.h"
#include "menu_helpers.h"
#include "main.h"
#include "text.h"
#include "link.h"
#include "string_util.h"
#include "sound.h"
#include "mail.h"
#include "overworld.h"
#include "constants/songs.h"
#include "constants/items.h"
#include "list_menu.h"
#include "item_menu.h"
#include "constants/maps.h"
#include "sprite.h"

static void Task_ContinueTaskAfterMessagePrints(u8 taskId);
static void Task_CallYesOrNoCallback(u8 taskId);
static void SpriteCallback_ScrollIndicatorArrow(struct Sprite *sprite);

EWRAM_DATA static u8 sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_COUNT] = {0};
EWRAM_DATA static struct YesNoFuncTable sYesNo = {0};

static TaskFunc sMessageNextTask;

static const u8 sSpriteGfx_VerticalScrollArrow_Up[] = INCGFX_U8("graphics/interface/scroll_indicator_up.png", ".4bpp");

static const u8 sSpriteGfx_VerticalScrollArrow_Down[] = INCGFX_U8("graphics/interface/scroll_indicator_down.png", ".4bpp");

static const u8 sSpriteGfx_HorizontalScrollArrow_Left[] = INCGFX_U8("graphics/interface/scroll_indicator_left.png", ".4bpp");

static const u8 sSpriteGfx_HorizontalScrollArrow_Right[] = INCGFX_U8("graphics/interface/scroll_indicator_right.png", ".4bpp");

static const u8 sSpriteGfx_SecretBaseDecorationMarker[] = INCGFX_U8("graphics/decorations/secret_base_marker.png", ".4bpp");

static const u8 sSpriteGfx_PlayerRoomDecorationMarker[] = INCGFX_U8("graphics/decorations/player_room_marker.png", ".4bpp");

static const u16 sScrollIndicatorPal[] = INCGFX_U16("graphics/interface/scroll_indicator.pal", ".gbapal");

static const struct SpritePalette sScrollIndicatorPalette = { sScrollIndicatorPal, SCROLL_INDICATOR_PAL_TAG };

static const struct OamData sOamData_DecorationMarker =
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
    .tileNum = 1,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOamData_VerticalScrollArrow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x8),
    .tileNum = 1,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct OamData sOamData_HorizontalScrollArrow =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x16),
    .tileNum = 1,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_Frame0[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd sAnim_Frame1[] =
{
    ANIMCMD_FRAME(1, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_TwoFrame[] =
{
    sAnim_Frame0,
    sAnim_Frame1,
};

static const struct SpriteFrameImage sSpriteImage_VerticalScrollArrow[] =
{
    obj_frame_tiles(sSpriteGfx_VerticalScrollArrow_Up),
    obj_frame_tiles(sSpriteGfx_VerticalScrollArrow_Down),
};

static const struct SpriteFrameImage sSpriteImage_HorizontalScrollArrow[] =
{
    obj_frame_tiles(sSpriteGfx_HorizontalScrollArrow_Left),
    obj_frame_tiles(sSpriteGfx_HorizontalScrollArrow_Right),
};

static const struct SpriteFrameImage sSpriteImage_DecorationMarker[] =
{
    obj_frame_tiles(sSpriteGfx_SecretBaseDecorationMarker),
    obj_frame_tiles(sSpriteGfx_PlayerRoomDecorationMarker),
};

static const struct SpriteTemplate sSpriteTemplate_VerticalScrollArrow =
{
    .tileTag = TAG_NONE,
    .paletteTag = SCROLL_INDICATOR_PAL_TAG,
    .oam = &sOamData_VerticalScrollArrow,
    .anims = sAnims_TwoFrame,
    .images = sSpriteImage_VerticalScrollArrow,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallback_ScrollIndicatorArrow,
};

static const struct SpriteTemplate sSpriteTemplate_HorizontalScrollArrow =
{
    .tileTag = TAG_NONE,
    .paletteTag = SCROLL_INDICATOR_PAL_TAG,
    .oam = &sOamData_HorizontalScrollArrow,
    .anims = sAnims_TwoFrame,
    .images = sSpriteImage_HorizontalScrollArrow,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallback_ScrollIndicatorArrow,
};

static const struct SpriteTemplate sSpriteTemplate_DecorationMarker =
{
    .tileTag = TAG_NONE,
    .paletteTag = SCROLL_INDICATOR_PAL_TAG,
    .oam = &sOamData_DecorationMarker,
    .anims = sAnims_TwoFrame,
    .images = sSpriteImage_DecorationMarker,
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
        sMessageNextTask(taskId);
}

void DisplayItemMessageOnField(u8 taskId, const u8 *string, TaskFunc taskFunc, u16 tile)
{
    PrintMessage(string, tile);
    sMessageNextTask = taskFunc;
    gTasks[taskId].func = Task_ContinueTaskAfterMessagePrints;
}

static void Task_CallYesOrNoCallback(u8 taskId)
{
    switch (Menu_ProcessYesNoInputNoWrap())
    {
    case 0:
        PlaySE(SE_SELECT);
        sYesNo.yesFunc(taskId);
        break;
    case 1:
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        sYesNo.noFunc(taskId);
        break;
    }
}

void DoYesNoFuncWithChoice(u8 taskId, const struct YesNoFuncTable *data)
{
    sYesNo = *data;
    gTasks[taskId].func = Task_CallYesOrNoCallback;
}

static void PrintStringWithPalette(const u8 *str, u8 paletteNum, u8 left, u8 top)
{
    u8 paletteStr[] = _("{PALETTE 0}");

    if (paletteNum != MENU_PAL_NO_CHANGE)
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
    if (paletteNum != MENU_PAL_NO_CHANGE)
    {
        PrintStringWithPalette(gStringVar1, paletteNum, left, top);
    }
    else
    {
        Menu_PrintText(gStringVar1, left, top);
    }
}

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
            return MENU_L_PRESSED;
        if (JOY_NEW(R_BUTTON))
            return MENU_R_PRESSED;
    }

    return 0;
}

u8 GetLRKeysPressedAndHeld(void)
{
    if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
    {
        if (JOY_REPEAT(L_BUTTON))
            return MENU_L_PRESSED;
        if (JOY_REPEAT(R_BUTTON))
            return MENU_R_PRESSED;
    }

    return 0;
}

bool8 IsHoldingItemAllowed(u16 itemId)
{
    // The player can't give an Enigma Berry to a Pokémon in the Trade Center.
    if (itemId == ITEM_ENIGMA_BERRY
     && gSaveBlock1.location.mapGroup == MAP_GROUP(MAP_TRADE_CENTER)
     && gSaveBlock1.location.mapNum == MAP_NUM(MAP_TRADE_CENTER))
        return FALSE;
    else
        return TRUE;
}

bool8 IsWritingMailAllowed(u16 itemId)
{
    if (IsOverworldLinkActive() == TRUE && ItemIsMail(itemId) == TRUE)
        return FALSE;
    else
        return TRUE;
}

bool8 MenuHelpers_IsLinkActive(void)
{
    if (IsOverworldLinkActive() == TRUE || gReceivedRemoteLinkPlayers == TRUE)
        return TRUE;
    else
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
    DmaFillLarge16(3, 0, (u8 *)VRAM, VRAM_SIZE, 0x1000);
    DmaClear32(3, OAM, OAM_SIZE);
    DmaClear16(3, PLTT, PLTT_SIZE);
}

void SetVBlankHBlankCallbacksToNull(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
}

void ResetScrollIndicatorState(void)
{
    u8 i;

    for (i = 0; i < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds); i++)
    {
        sScrollIndicatorArrowSpriteIds[i] = SPRITE_NONE;
    }

    FreeSpritePaletteByTag(SCROLL_INDICATOR_PAL_TAG);
    LoadSpritePalette(&sScrollIndicatorPalette);
}

void InitDecorationMarkerSpriteIds(u8 *spriteIds, u8 count)
{
    u8 i;

    for (i = 0; i < count; i++)
    {
        spriteIds[i] = SPRITE_NONE;
    }
}

void CreateDecorationMarkerSprite(u8 marker, u8 *spriteId, s16 x, s16 y)
{
    if (marker <= DECOR_MARKER_PLAYER_ROOM)
    {
        if (*spriteId == SPRITE_NONE)
        {
            *spriteId = CreateSprite(&sSpriteTemplate_DecorationMarker, x, y, 0);
        }
        marker -= DECOR_MARKER_SECRET_BASE;
        StartSpriteAnim(&gSprites[*spriteId], marker);
    }
}

void DestroyDecorationMarkerSprite(u8 *spriteId)
{
    if (*spriteId != SPRITE_NONE)
    {
        DestroySprite(&gSprites[*spriteId]);
        *spriteId = SPRITE_NONE;
    }
}

void DestroyDecorationMarkerSprites(u8 *spriteIds, u8 count)
{
    u8 i;

    for (i = 0; i < 8; i++)
    {
        DestroyDecorationMarkerSprite(&spriteIds[i]);
    }
}

#define sXDelta     data[0]
#define sXStepTimer data[1]
#define sYDelta     data[2]
#define sYStepTimer data[3]

void CreateScrollIndicatorArrow(u8 id, u16 x, u16 y)
{
    if (id >= ARRAY_COUNT(sScrollIndicatorArrowSpriteIds))
    {
        return;
    }

    switch (id)
    {
    case SCROLL_ARROW_UP:
        if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP] == SPRITE_NONE)
        {
            sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP] = CreateSprite(&sSpriteTemplate_VerticalScrollArrow, x, y, 0);
            gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP]].sYDelta = -1;
            if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN] != SPRITE_NONE)
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP]].y2 = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN]].y2 * -1;
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP]].sYStepTimer = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN]].sYStepTimer;
            }
            else
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP]].sYStepTimer = 0;
            }
        }
        break;

    case SCROLL_ARROW_DOWN:
        if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN] == SPRITE_NONE)
        {
            sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN] = CreateSprite(&sSpriteTemplate_VerticalScrollArrow, x, y, 0);
            gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN]].sYDelta = 1;
            if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP] != SPRITE_NONE)
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN]].y2 = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP]].y2 * -1;
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN]].sYStepTimer = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_UP]].sYStepTimer;
            }
            else
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_DOWN]].sYStepTimer = 0;
            }
        }
        break;

    case SCROLL_ARROW_LEFT:
        if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT] == SPRITE_NONE)
        {
            sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT] = CreateSprite(&sSpriteTemplate_HorizontalScrollArrow, x, y, 0);
            gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT]].sXDelta = -1;
            if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT] != SPRITE_NONE)
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT]].x2 = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT]].x2 * -1;
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT]].sXStepTimer = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT]].sXStepTimer;
            }
            else
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT]].sXStepTimer = 0;
            }
        }
        break;

    case SCROLL_ARROW_RIGHT:
        if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT] == SPRITE_NONE)
        {
            sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT] = CreateSprite(&sSpriteTemplate_HorizontalScrollArrow, x, y, 0);
            gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT]].sXDelta = 1;
            if (sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT] != SPRITE_NONE)
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT]].x2 = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT]].x2 * -1;
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT]].sXStepTimer = gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_LEFT]].sXStepTimer;
            }
            else
            {
                gSprites[sScrollIndicatorArrowSpriteIds[SCROLL_ARROW_RIGHT]].sXStepTimer = 0;
            }
        }
        break;
    }

    StartSpriteAnim(&gSprites[sScrollIndicatorArrowSpriteIds[id]], id & 1);
}

void SetScrollIndicatorArrowInvisibility(u8 id, bool8 invisible)
{
    if (id < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds) && sScrollIndicatorArrowSpriteIds[id] != SPRITE_NONE)
    {
        gSprites[sScrollIndicatorArrowSpriteIds[id]].invisible = invisible;
    }
}

void DestroyScrollIndicatorArrow(u8 id)
{
    if (id < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds) && sScrollIndicatorArrowSpriteIds[id] != SPRITE_NONE)
    {
        DestroySprite(&gSprites[sScrollIndicatorArrowSpriteIds[id]]);
        sScrollIndicatorArrowSpriteIds[id] = SPRITE_NONE;
    }
}

void LoadScrollIndicatorPalette(void)
{
    LoadSpritePalette(&sScrollIndicatorPalette);
}

void FreeScrollIndicatorPalette(void)
{
    FreeSpritePaletteByTag(SCROLL_INDICATOR_PAL_TAG);
}

static void SpriteCallback_ScrollIndicatorArrow(struct Sprite *sprite)
{
    if (sprite->sXStepTimer == 0)
    {
        sprite->x2 += sprite->sXDelta;
    }
    if (sprite->sYStepTimer == 0)
    {
        sprite->y2 += sprite->sYDelta;
    }
    sprite->sXStepTimer++;
    sprite->sYStepTimer++;
    if (sprite->sXStepTimer > 2)
    {
        sprite->sXStepTimer = 0;
    }
    if (sprite->sYStepTimer > 2)
    {
        sprite->sYStepTimer = 0;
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

void StopScrollIndicatorArrow(u8 id)
{
    if (sScrollIndicatorArrowSpriteIds[id] != SPRITE_NONE && id < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds))
    {
        gSprites[sScrollIndicatorArrowSpriteIds[id]].callback = SpriteCallbackDummy;
    }
}

void StartScrollIndicatorArrow(u8 id)
{
    if (sScrollIndicatorArrowSpriteIds[id] != SPRITE_NONE && id < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds))
    {
        gSprites[sScrollIndicatorArrowSpriteIds[id]].callback = SpriteCallback_ScrollIndicatorArrow;
    }
}

static void ResetScrollIndicatorArrowPosition(u8 id)
{
    if (sScrollIndicatorArrowSpriteIds[id] != SPRITE_NONE && id < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds))
    {
        gSprites[sScrollIndicatorArrowSpriteIds[id]].x2 = 0;
        gSprites[sScrollIndicatorArrowSpriteIds[id]].y2 = 0;
        gSprites[sScrollIndicatorArrowSpriteIds[id]].sXStepTimer = 0;
        gSprites[sScrollIndicatorArrowSpriteIds[id]].sYStepTimer = 0;
    }
}

#undef sXDelta
#undef sXStepTimer
#undef sYDelta
#undef sYStepTimer

void PauseScrollIndicatorArrow(u8 id)
{
    StopScrollIndicatorArrow(id);
    ResetScrollIndicatorArrowPosition(id);
}

void SetScrollIndicatorArrowPriority(u8 id, u8 priority)
{
    if (sScrollIndicatorArrowSpriteIds[id] != SPRITE_NONE && id < ARRAY_COUNT(sScrollIndicatorArrowSpriteIds))
    {
        gSprites[sScrollIndicatorArrowSpriteIds[id]].oam.priority = priority;
    }
}
