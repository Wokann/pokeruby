#include "global.h"
#include "data.h"
#include "dma3.h"
#include "ewram.h"
#include "item.h"
#include "load_save.h"
#include "menu.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "pokemon_summary_screen.h"
#include "pokemon_storage_system.h"
#include "pokemon_storage_system_internal.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "trig.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/species.h"

enum {
    MODE_PARTY,
    MODE_BOX,
    MODE_MOVE,
};

enum {
    CURSOR_AREA_IN_BOX,
    CURSOR_AREA_IN_PARTY,
    CURSOR_AREA_BOX_TITLE,
    CURSOR_AREA_BUTTONS, // Party Pokémon and Close Box
};

enum {
    RELEASE_ANIM_RELEASE,
    RELEASE_ANIM_CAME_BACK,
};

// Input handlers
static void AddBoxOptionsMenu(void);
static bool8 SetMenuTexts_Mon(void);

// Options menus
static s8 GetMenuItemTextId(u8 menuIdx);

// Pokémon sprites
static void SpriteCB_BoxMonIconScrollOut(struct Sprite *sprite);
static void MovePartySpriteToNextSlot(struct Sprite *sprite, u16 partyId);
static void SpriteCB_MovePartyMonToNextSlot(struct Sprite *sprite);
static void SpriteCB_HeldMon(struct Sprite *sprite);
static struct Sprite *CreateMonIconSprite(u16 species, u32 personality, s16 x, s16 y, u8 oamPriority, u8 subpriority);
static void DestroyBoxMonIcon(struct Sprite *sprite);

// Pokémon data
static void MoveMon(void);
static void PlaceMon(void);
static void SetMovingMonData(u8 boxId, u8 position);
static void SetPlacedMonData(u8 boxId, u8 position);
static void PurgeMonOrBoxMon(u8 boxId, u8 position);
static void SetShiftedMonData(u8 boxId, u8 position);
static void TryRefreshDisplayMon(void);
static void ReshowDisplayMon(void);
static void SetDisplayMonData(void *pokemon, u8 mode);

// Cursor
static void CreateCursorSprites(void);
static void ToggleCursorAutoAction(void);
static void DoCursorNewPosUpdate(void);
static bool8 MonPlaceChange_Shift(void);
static bool8 MonPlaceChange_Grab(void);
static bool8 MonPlaceChange_Place(void);
static bool8 MonPlaceChange_CursorDown(void);
static bool8 MonPlaceChange_CursorUp(void);
static bool8 IsCursorOnBoxTitle(void);

// Scroll arrows
static void CreateBoxScrollArrows(void);
static void StartBoxScrollArrowsSlide(s8 direction);
static void StopBoxScrollArrowsSlide(void);
static void SpriteCB_Arrow(struct Sprite *sprite);

// Box title
static void InitBoxTitle(u8 boxId);
static void CreateIncomingBoxTitle(u8 boxId, s8 direction);
static void CycleBoxTitleSprites(void);
static void SpriteCB_IncomingBoxTitle(struct Sprite *sprite);
static void SpriteCB_OutgoingBoxTitle(struct Sprite *sprite);
static void CycleBoxTitleColor(void);
static s16 GetBoxTitleBaseX(u8 width);

// Wallpaper
static void LoadWallpaperGfx(u8 boxId, s8 direction);
static void CopyWallpaperTilemap(u16 *buffer, const u16 *tilemap, s8 direction, u8 offset);
static void ClearLowestWallpaperTiles(u16 *buffer);

// General box
static s8 DetermineBoxScrollDirection(u8 boxId);

// Misc
void TilemapRectQueue_Copy(struct TilemapRectOp*);
static void TilemapRectQueue_Clear(struct TilemapRectOp*);

static const struct OamData sOamData_MonIcon;
static const struct SpriteTemplate sSpriteTemplate_MonIcon =
{
    .tileTag = GFXTAG_MON_ICON,
    .paletteTag = PALTAG_MON_ICON_0,
    .oam = &sOamData_MonIcon,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sOamData_MonIcon =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0
};

static const union AffineAnimCmd sAffineAnim_ReleaseMon_Release[] =
{
    AFFINEANIMCMD_FRAME(-2, -2, 0, 120),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sAffineAnim_ReleaseMon_CameBack[] =
{
    AFFINEANIMCMD_FRAME(16, 16, 0, 0),
    AFFINEANIMCMD_FRAME(16, 16, 0, 15),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_ReleaseMon[] =
{
    [RELEASE_ANIM_RELEASE]   = sAffineAnim_ReleaseMon_Release,
    [RELEASE_ANIM_CAME_BACK] = sAffineAnim_ReleaseMon_CameBack
};

u8 StorageGetCurrentBox(void)
{
    return gPokemonStorage.currentBox;
}

//------------------------------------------------------------------------------
//  SECTION: Pokémon sprites
//
//  The below functions generally handle the Pokémon icon sprites, including
//  moving them with a scrolling box, shifting the party sprites, and
//  animating released Pokémon.
//------------------------------------------------------------------------------


void InitMonIconFields(void)
{
    u16 i;

    LoadMonIconPalettes();
    for (i = 0; i < MAX_MON_ICONS; i++)
        gPokemonStorageSystemPtr->numIconsPerSpecies[i] = 0;
    for (i = 0; i < MAX_MON_ICONS; i++)
        gPokemonStorageSystemPtr->iconSpeciesList[i] = SPECIES_NONE;
    for (i = 0; i < PARTY_SIZE; i++)
        gPokemonStorageSystemPtr->partySprites[i] = NULL;
    for (i = 0; i < IN_BOX_COUNT; i++)
        gPokemonStorageSystemPtr->boxMonsSprites[i] = NULL;

    gPokemonStorageSystemPtr->movingMonSprite = NULL;
    gPokemonStorageSystemPtr->unkUnused1 = 0;
}

static void CreateMovingMonIcon(void)
{
    u32 personality = GetMonData(&gPokemonStorageSystemPtr->movingMon, MON_DATA_PERSONALITY);
    u16 species = GetMonData(&gPokemonStorageSystemPtr->movingMon, MON_DATA_SPECIES_OR_EGG);

    gPokemonStorageSystemPtr->movingMonSprite = CreateMonIconSprite(species, personality, 0, 0, 1, 7);
    gPokemonStorageSystemPtr->movingMonSprite->callback = SpriteCB_HeldMon;
}

static void InitBoxMonSprites(u8 boxId)
{
    struct BoxPokemon *box = gPokemonStorage.boxes[boxId];
    u16 i;
    u16 count = 0;

    // For each box slot, create a Pokémon icon if a species is present
    for (i = 0; i < IN_BOX_ROWS; i++)
    {
        u16 j;
        for (j = 0; j < IN_BOX_COLUMNS; j++)
        {
            u16 species = GetBoxMonData(box, MON_DATA_SPECIES_OR_EGG);
            if (species != SPECIES_NONE)
                gPokemonStorageSystemPtr->boxMonsSprites[count] = CreateMonIconSprite(species, GetBoxMonData(box, MON_DATA_PERSONALITY), 8 * (3 * j) + 100, 8 * (3 * i) + 44, 2, 18 - j);
            else
                gPokemonStorageSystemPtr->boxMonsSprites[count] = NULL;
            box++;
            count++;
        }
    }
}

static void CreateBoxMonIconAtPos(u8 boxPosition)
{
    struct BoxPokemon *mon = gPokemonStorage.boxes[StorageGetCurrentBox()] + boxPosition;
    u16 species = GetBoxMonData(mon, MON_DATA_SPECIES_OR_EGG);
    if (species != SPECIES_NONE)
    {
        s16 x = 8 * (3 * (boxPosition % IN_BOX_COLUMNS)) + 100;
        s16 y = 8 * (3 * (boxPosition / IN_BOX_COLUMNS)) + 44;
        gPokemonStorageSystemPtr->boxMonsSprites[boxPosition] = CreateMonIconSprite(species, GetBoxMonData(mon, MON_DATA_PERSONALITY), x, y, 2, 18 - (boxPosition % IN_BOX_COLUMNS));
    }
}

#define sDistance      data[1]
#define sSpeed         data[2]
#define sScrollInDestX data[3]
#define sDelay         data[4]
#define sScrollOutX    data[5]

static void StartBoxMonIconsScrollOut(s16 speed)
{
    u16 i;

    for (i = 0; i < IN_BOX_COUNT; i++)
    {
        if (gPokemonStorageSystemPtr->boxMonsSprites[i] != NULL)
        {
            gPokemonStorageSystemPtr->boxMonsSprites[i]->sSpeed = speed;
            gPokemonStorageSystemPtr->boxMonsSprites[i]->sDelay = 1;
            gPokemonStorageSystemPtr->boxMonsSprites[i]->callback = SpriteCB_BoxMonIconScrollOut;
        }
    }
}

static void SpriteCB_BoxMonIconScrollIn(struct Sprite *sprite)
{
    if (sprite->sDistance != 0)
    {
        // Icon moving
        sprite->sDistance--;
        sprite->x += sprite->sSpeed;
    }
    else
    {
        // Icon arrived
        gPokemonStorageSystemPtr->iconScrollNumIncoming--;
        sprite->x = sprite->sScrollInDestX;
        sprite->callback = SpriteCallbackDummy;
    }
}

static void SpriteCB_BoxMonIconScrollOut(struct Sprite *sprite)
{
    if (sprite->sDelay != 0)
    {
        sprite->sDelay--;
    }
    else
    {
        // Icon moving
        sprite->x += sprite->sSpeed;
        sprite->sScrollOutX = sprite->x + sprite->x2;

        // Check if icon offscreen
        if (sprite->sScrollOutX <= 68 || sprite->sScrollOutX >= 252)
            sprite->callback = SpriteCallbackDummy;
    }
}

// Sprites for Pokémon icons are destroyed during
// the box scroll once they've gone offscreen
static void DestroyBoxMonIconsInColumn(u8 column)
{
    u16 row;
    u8 boxPosition = column;

    for (row = 0; row < IN_BOX_ROWS; row++)
    {
        if (gPokemonStorageSystemPtr->boxMonsSprites[boxPosition] != NULL)
        {
            DestroyBoxMonIcon(gPokemonStorageSystemPtr->boxMonsSprites[boxPosition]);
            gPokemonStorageSystemPtr->boxMonsSprites[boxPosition] = NULL;
        }
        boxPosition += IN_BOX_COLUMNS;
    }
}

// Create the appearing icons for the incoming scrolling box
static u8 CreateBoxMonIconsInColumn(u8 boxPosition, u16 distance, s16 speed)
{
    u16 i;
    u16 xDest;
    u16 y;
    u8 iconsCreated;
    u8 subpriority;
    u16 x;

    y = 44;
    xDest = 24 * boxPosition + 100;
    x = xDest - (distance + 1) * speed;
    subpriority = 18 - boxPosition;
    iconsCreated = 0;

    for (i = 0; i < IN_BOX_ROWS; i++)
    {
        u16 species = GetBoxMonData(gPokemonStorage.boxes[gPokemonStorageSystemPtr->iconScrollToBoxId] + boxPosition, MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE)
        {
            gPokemonStorageSystemPtr->boxMonsSprites[boxPosition] = CreateMonIconSprite(species, GetBoxMonData(gPokemonStorage.boxes[gPokemonStorageSystemPtr->iconScrollToBoxId] + boxPosition, MON_DATA_PERSONALITY), x, y, 2, subpriority);
            if (gPokemonStorageSystemPtr->boxMonsSprites[boxPosition] != NULL)
            {
                gPokemonStorageSystemPtr->boxMonsSprites[boxPosition]->sDistance = distance;
                gPokemonStorageSystemPtr->boxMonsSprites[boxPosition]->sSpeed = speed;
                gPokemonStorageSystemPtr->boxMonsSprites[boxPosition]->sScrollInDestX = xDest;
                gPokemonStorageSystemPtr->boxMonsSprites[boxPosition]->callback = SpriteCB_BoxMonIconScrollIn;
                iconsCreated++;
            }
        }
        boxPosition += IN_BOX_COLUMNS;
        y += 24;
    }
    return iconsCreated;
}

#undef sDistance
#undef sSpeed
#undef sScrollInDestX
#undef sDelay
#undef sScrollOutX

static void InitBoxMonIconScroll(u8 boxId, s8 direction)
{
    gPokemonStorageSystemPtr->iconScrollState = 0;
    gPokemonStorageSystemPtr->iconScrollToBoxId = boxId;
    gPokemonStorageSystemPtr->iconScrollDirection = direction;
    gPokemonStorageSystemPtr->iconScrollDistance = 32;
    gPokemonStorageSystemPtr->iconScrollSpeed = -(6 * direction);
    gPokemonStorageSystemPtr->iconScrollNumIncoming = 0;
    if (direction > 0)
        gPokemonStorageSystemPtr->iconScrollCurColumn = 0;
    else
        gPokemonStorageSystemPtr->iconScrollCurColumn = IN_BOX_COLUMNS - 1;

    gPokemonStorageSystemPtr->iconScrollPos = (24 * gPokemonStorageSystemPtr->iconScrollCurColumn) + 100;
    StartBoxMonIconsScrollOut(gPokemonStorageSystemPtr->iconScrollSpeed);
}

static bool8 UpdateBoxMonIconScroll(void)
{
    if (gPokemonStorageSystemPtr->iconScrollDistance != 0)
        gPokemonStorageSystemPtr->iconScrollDistance--;

    switch (gPokemonStorageSystemPtr->iconScrollState)
    {
    case 0:
        gPokemonStorageSystemPtr->iconScrollPos += gPokemonStorageSystemPtr->iconScrollSpeed;
        if (gPokemonStorageSystemPtr->iconScrollPos <= 64 || gPokemonStorageSystemPtr->iconScrollPos >= 252)
        {
            // A column of icons has gone offscreen, destroy them
            DestroyBoxMonIconsInColumn(gPokemonStorageSystemPtr->iconScrollCurColumn);
            gPokemonStorageSystemPtr->iconScrollPos += gPokemonStorageSystemPtr->iconScrollDirection * 24;
            gPokemonStorageSystemPtr->iconScrollState++;
        }
        break;
    case 1:
        // Create the new incoming column of icons
        gPokemonStorageSystemPtr->iconScrollPos += gPokemonStorageSystemPtr->iconScrollSpeed;
        gPokemonStorageSystemPtr->iconScrollNumIncoming += CreateBoxMonIconsInColumn(gPokemonStorageSystemPtr->iconScrollCurColumn, gPokemonStorageSystemPtr->iconScrollDistance, gPokemonStorageSystemPtr->iconScrollSpeed);

        if ((gPokemonStorageSystemPtr->iconScrollDirection > 0 && gPokemonStorageSystemPtr->iconScrollCurColumn == IN_BOX_COLUMNS - 1)
         || (gPokemonStorageSystemPtr->iconScrollDirection < 0 && gPokemonStorageSystemPtr->iconScrollCurColumn == 0))
        {
            // Scroll has reached final column
            gPokemonStorageSystemPtr->iconScrollState++;
        }
        else
        {
            // Continue scrolling
            gPokemonStorageSystemPtr->iconScrollCurColumn += gPokemonStorageSystemPtr->iconScrollDirection;
            gPokemonStorageSystemPtr->iconScrollState = 0;
        }
        break;
    case 2:
        // Wait to make sure all icons have arrived
        if (gPokemonStorageSystemPtr->iconScrollNumIncoming == 0)
        {
            gPokemonStorageSystemPtr->iconScrollDistance++;
            return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    return TRUE;
}

void CreatePartyMonsSprites(bool8 visible)
{
    u16 i, count;
    u16 species = GetMonData(&gPlayerParty[0], MON_DATA_SPECIES_OR_EGG);
    u32 personality = GetMonData(&gPlayerParty[0], MON_DATA_PERSONALITY);
    gPokemonStorageSystemPtr->partySprites[0] = CreateMonIconSprite(species, personality, 104, 64, 1, 11);
    count = 1;
    for (i = 1; i < PARTY_SIZE; i++)
    {
        species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE)
        {
            personality = GetMonData(&gPlayerParty[i], MON_DATA_PERSONALITY);
            gPokemonStorageSystemPtr->partySprites[i] = CreateMonIconSprite(species, personality, 152,  8 * (3 * (i - 1)) + 16, 1, 11);
            count++;
        }
        else
        {
            gPokemonStorageSystemPtr->partySprites[i] = NULL;
        }
    }

    if (!visible)
    {
        for (i = 0; i < count; i++)
        {
            // this routine assumes CompactPartySlots has been called
            gPokemonStorageSystemPtr->partySprites[i]->y -= DISPLAY_HEIGHT;
            gPokemonStorageSystemPtr->partySprites[i]->invisible = TRUE;
        }
    }
}

void CompactPartySprites(void)
{
    u16 i, targetSlot;

    gPokemonStorageSystemPtr->numPartyToCompact = 0;
    for (i = 0, targetSlot = 0; i < PARTY_SIZE; i++)
    {
        if (gPokemonStorageSystemPtr->partySprites[i] != NULL)
        {
            if (i != targetSlot)
            {
                MovePartySpriteToNextSlot(gPokemonStorageSystemPtr->partySprites[i], targetSlot);
                gPokemonStorageSystemPtr->partySprites[i] = NULL;
                gPokemonStorageSystemPtr->numPartyToCompact++;
            }
            targetSlot++;
        }
    }
}

u8 GetNumPartySpritesCompacting(void)
{
    return gPokemonStorageSystemPtr->numPartyToCompact;
}

#define sPartyId   data[1]
#define sMonX      data[2]
#define sMonY      data[3]
#define sSpeedX    data[4]
#define sSpeedY    data[5]
#define sMoveSteps data[6]

static void MovePartySpriteToNextSlot(struct Sprite *sprite, u16 partyId)
{
    s16 x, y;

    sprite->sPartyId = partyId;
    if (partyId == 0)
    {
        x = 104;
        y = 64;
    }
    else
    {
        x = 152;
        y = 8 * (3 * (partyId - 1)) + 16;
    }
    sprite->sMonX = sprite->x << 3;
    sprite->sMonY = sprite->y << 3;
    sprite->sSpeedX = (x * 8 - sprite->sMonX) / 8;
    sprite->sSpeedY = (y * 8 - sprite->sMonY) / 8;
    sprite->sMoveSteps = 8;
    sprite->callback = SpriteCB_MovePartyMonToNextSlot;
}

static void SpriteCB_MovePartyMonToNextSlot(struct Sprite *sprite)
{
    if (sprite->sMoveSteps != 0)
    {
        sprite->sMonX += sprite->sSpeedX;
        sprite->sMonY += sprite->sSpeedY;
        sprite->x = sprite->sMonX >> 3;
        sprite->y = sprite->sMonY >> 3;
        sprite->sMoveSteps--;
    }
    else
    {
        if (sprite->sPartyId == 0)
        {
            sprite->x = 104;
            sprite->y = 64;
        }
        else
        {
            sprite->x = 152;
            sprite->y = 8 * (3 * (sprite->sPartyId - 1)) + 16;
        }
        sprite->callback = SpriteCallbackDummy;
        gPokemonStorageSystemPtr->partySprites[sprite->sPartyId] = sprite;
        gPokemonStorageSystemPtr->numPartyToCompact--;
    }
}

#undef sPartyId
#undef sMonX
#undef sMonY
#undef sSpeedX
#undef sSpeedY
#undef sMoveSteps

static void DestroyMovingMonIcon(void)
{
    if (gPokemonStorageSystemPtr->movingMonSprite != NULL)
    {
        DestroyBoxMonIcon(gPokemonStorageSystemPtr->movingMonSprite);
        gPokemonStorageSystemPtr->movingMonSprite = NULL;
    }
}

void MovePartySprites(s16 yDelta)
{
    u16 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (gPokemonStorageSystemPtr->partySprites[i] != NULL)
        {
            s16 posY;
            gPokemonStorageSystemPtr->partySprites[i]->y += yDelta;
            posY = gPokemonStorageSystemPtr->partySprites[i]->y + gPokemonStorageSystemPtr->partySprites[i]->y2 + gPokemonStorageSystemPtr->partySprites[i]->centerToCornerVecY;
            if (posY < -0x10 || posY > 0xb0)
                gPokemonStorageSystemPtr->partySprites[i]->invisible = TRUE;
            else
                gPokemonStorageSystemPtr->partySprites[i]->invisible = FALSE;
        }
    }
}

static void DestroyPartyMonIcon(u8 partyId)
{
    if (gPokemonStorageSystemPtr->partySprites[partyId] != NULL)
    {
        DestroyBoxMonIcon(gPokemonStorageSystemPtr->partySprites[partyId]);
        gPokemonStorageSystemPtr->partySprites[partyId] = NULL;
    }
}

void DestroyAllPartyMonIcons(void)
{
    u16 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (gPokemonStorageSystemPtr->partySprites[i] != NULL)
        {
            DestroyBoxMonIcon(gPokemonStorageSystemPtr->partySprites[i]);
            gPokemonStorageSystemPtr->partySprites[i] = NULL;
        }
    }
}

static void SetMovingMonSprite(u8 mode, u8 id)
{
    if (mode == MODE_PARTY)
    {
        gPokemonStorageSystemPtr->movingMonSprite = gPokemonStorageSystemPtr->partySprites[id];
        gPokemonStorageSystemPtr->partySprites[id] = NULL;
    }
    else if (mode == MODE_BOX)
    {
        gPokemonStorageSystemPtr->movingMonSprite = gPokemonStorageSystemPtr->boxMonsSprites[id];
        gPokemonStorageSystemPtr->boxMonsSprites[id] = NULL;
    }
    else
    {
        return;
    }
    gPokemonStorageSystemPtr->movingMonSprite->callback = SpriteCB_HeldMon;
    gPokemonStorageSystemPtr->movingMonSprite->oam.priority = 1;
    gPokemonStorageSystemPtr->movingMonSprite->subpriority = 7;
}

static void SetPlacedMonSprite(u8 boxId, u8 position)
{
    if (boxId == TOTAL_BOXES_COUNT) // party mon
    {
        gPokemonStorageSystemPtr->partySprites[position] = gPokemonStorageSystemPtr->movingMonSprite;
        gPokemonStorageSystemPtr->partySprites[position]->oam.priority = 1;
        gPokemonStorageSystemPtr->partySprites[position]->subpriority = 11;
    }
    else
    {
        gPokemonStorageSystemPtr->boxMonsSprites[position] = gPokemonStorageSystemPtr->movingMonSprite;
        gPokemonStorageSystemPtr->boxMonsSprites[position]->oam.priority = 2;
        gPokemonStorageSystemPtr->boxMonsSprites[position]->subpriority = 18 - (position % IN_BOX_COLUMNS);
    }
    gPokemonStorageSystemPtr->movingMonSprite->callback = SpriteCallbackDummy;
    gPokemonStorageSystemPtr->movingMonSprite = NULL;
}

static void SaveMonSpriteAtPos(u8 boxId, u8 position)
{
    if (boxId == TOTAL_BOXES_COUNT) // party mon
        gPokemonStorageSystemPtr->shiftMonSpritePtr = &gPokemonStorageSystemPtr->partySprites[position];
    else
        gPokemonStorageSystemPtr->shiftMonSpritePtr = &gPokemonStorageSystemPtr->boxMonsSprites[position];

    gPokemonStorageSystemPtr->movingMonSprite->callback = SpriteCallbackDummy;
    gPokemonStorageSystemPtr->shiftTimer = 0;
}

static bool8 MoveShiftingMons(void)
{
    if (gPokemonStorageSystemPtr->shiftTimer == 16)
        return FALSE;
    gPokemonStorageSystemPtr->shiftTimer++;
    if (gPokemonStorageSystemPtr->shiftTimer & 1)
    {
        (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->y--;
        gPokemonStorageSystemPtr->movingMonSprite->y++;
    }
    (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->x2 = gSineTable[gPokemonStorageSystemPtr->shiftTimer * 8] / 16;
    gPokemonStorageSystemPtr->movingMonSprite->x2 = -(gSineTable[gPokemonStorageSystemPtr->shiftTimer * 8] / 16);
    if (gPokemonStorageSystemPtr->shiftTimer == 8)
    {
        gPokemonStorageSystemPtr->movingMonSprite->oam.priority = (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->oam.priority;
        gPokemonStorageSystemPtr->movingMonSprite->subpriority = (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->subpriority;
        (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->oam.priority = 1;
        (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->subpriority = 7;
    }
    if (gPokemonStorageSystemPtr->shiftTimer == 16)
    {
        struct Sprite *sprite = gPokemonStorageSystemPtr->movingMonSprite;
        gPokemonStorageSystemPtr->movingMonSprite = *(gPokemonStorageSystemPtr->shiftMonSpritePtr);
        (*gPokemonStorageSystemPtr->shiftMonSpritePtr) = sprite;
        gPokemonStorageSystemPtr->movingMonSprite->callback = SpriteCB_HeldMon;
        (*gPokemonStorageSystemPtr->shiftMonSpritePtr)->callback = SpriteCallbackDummy;
    }

    return TRUE;
}

static void SetReleaseMon(u8 mode, u8 position)
{
    switch (mode)
    {
    case MODE_PARTY:
        gPokemonStorageSystemPtr->releaseMonSpritePtr = &gPokemonStorageSystemPtr->partySprites[position];
        break;
    case MODE_BOX:
        gPokemonStorageSystemPtr->releaseMonSpritePtr = &gPokemonStorageSystemPtr->boxMonsSprites[position];
        break;
    case MODE_MOVE:
        gPokemonStorageSystemPtr->releaseMonSpritePtr = &gPokemonStorageSystemPtr->movingMonSprite;
        break;
    default:
        return;
    }

    if (*gPokemonStorageSystemPtr->releaseMonSpritePtr != NULL)
    {
        InitSpriteAffineAnim(*gPokemonStorageSystemPtr->releaseMonSpritePtr);
        (*gPokemonStorageSystemPtr->releaseMonSpritePtr)->oam.affineMode = ST_OAM_AFFINE_NORMAL;
        (*gPokemonStorageSystemPtr->releaseMonSpritePtr)->affineAnims = sAffineAnims_ReleaseMon;
        StartSpriteAffineAnim(*gPokemonStorageSystemPtr->releaseMonSpritePtr, RELEASE_ANIM_RELEASE);
    }
}

static bool8 TryHideReleaseMonSprite(void)
{
    if (*gPokemonStorageSystemPtr->releaseMonSpritePtr == NULL
    || (*gPokemonStorageSystemPtr->releaseMonSpritePtr)->invisible)
        return FALSE;

    if ((*gPokemonStorageSystemPtr->releaseMonSpritePtr)->affineAnimEnded)
        (*gPokemonStorageSystemPtr->releaseMonSpritePtr)->invisible = TRUE;

    return TRUE;
}

static void DestroyReleaseMonIcon(void)
{
    if (*gPokemonStorageSystemPtr->releaseMonSpritePtr != NULL)
    {
        FreeOamMatrix((*gPokemonStorageSystemPtr->releaseMonSpritePtr)->oam.matrixNum);
        DestroyBoxMonIcon(*gPokemonStorageSystemPtr->releaseMonSpritePtr);
        *gPokemonStorageSystemPtr->releaseMonSpritePtr = NULL;
    }
}

void ReshowReleaseMon(void)
{
    if (*gPokemonStorageSystemPtr->releaseMonSpritePtr != NULL)
    {
        (*gPokemonStorageSystemPtr->releaseMonSpritePtr)->invisible = FALSE;
        StartSpriteAffineAnim(*gPokemonStorageSystemPtr->releaseMonSpritePtr, RELEASE_ANIM_CAME_BACK);
    }
}

bool8 ResetReleaseMonSpritePtr(void)
{
    if (gPokemonStorageSystemPtr->releaseMonSpritePtr == NULL)
        return FALSE;

    if ((*gPokemonStorageSystemPtr->releaseMonSpritePtr)->affineAnimEnded)
        gPokemonStorageSystemPtr->releaseMonSpritePtr = NULL;

    return TRUE;
}

static void SpriteCB_HeldMon(struct Sprite *sprite)
{
    sprite->x = gPokemonStorageSystemPtr->cursorSprite->x;
    sprite->y = gPokemonStorageSystemPtr->cursorSprite->y + gPokemonStorageSystemPtr->cursorSprite->y2 + 4;
}

static u16 TryLoadMonIconTiles(u16 species)
{
    u16 i, offset;

    // Search icon list for this species
    for (i = 0; i < MAX_MON_ICONS; i++)
    {
        if (gPokemonStorageSystemPtr->iconSpeciesList[i] == species)
            break;
    }

    if (i == MAX_MON_ICONS)
    {
        // Species not present in the list
        // Find first empty spot in the list to put it
        for (i = 0; i < MAX_MON_ICONS; i++)
        {
            if (gPokemonStorageSystemPtr->iconSpeciesList[i] == SPECIES_NONE)
                break;
        }

        // Failed to find an empty spot
        if (i == MAX_MON_ICONS)
            return 0xFFFF;
    }

    // Add species to icon list and load tiles
    gPokemonStorageSystemPtr->iconSpeciesList[i] = species;
    gPokemonStorageSystemPtr->numIconsPerSpecies[i]++;
    offset = 16 * i;
    CpuCopy32(gMonIconTable[species], (void *)(OBJ_VRAM0) + offset * TILE_SIZE_4BPP, 16 * TILE_SIZE_4BPP);

    return offset;
}

static void RemoveSpeciesFromIconList(u16 species)
{
    u16 i;

    for (i = 0; i < MAX_MON_ICONS; i++)
    {
        if (gPokemonStorageSystemPtr->iconSpeciesList[i] == species)
        {
            if (--gPokemonStorageSystemPtr->numIconsPerSpecies[i] == 0)
                gPokemonStorageSystemPtr->iconSpeciesList[i] = SPECIES_NONE;
            break;
        }
    }
}

static struct Sprite *CreateMonIconSprite(u16 species, u32 personality, s16 x, s16 y, u8 oamPriority, u8 subpriority)
{
    u16 tileNum;
    u8 spriteId;
    struct SpriteTemplate template = sSpriteTemplate_MonIcon;

    species = GetIconSpecies(species, personality);
    template.paletteTag = PALTAG_MON_ICON_0 + gMonIconPaletteIndices[species];
    tileNum = TryLoadMonIconTiles(species);
    if (tileNum == 0xFFFF)
        return NULL;

    spriteId = CreateSprite(&template, x, y, subpriority);
    if (spriteId == MAX_SPRITES)
    {
        RemoveSpeciesFromIconList(species);
        return NULL;
    }

    gSprites[spriteId].oam.tileNum = tileNum;
    gSprites[spriteId].oam.priority = oamPriority;
    gSprites[spriteId].data[0] = species;
    return &gSprites[spriteId];
}

static void DestroyBoxMonIcon(struct Sprite *sprite)
{
    RemoveSpeciesFromIconList(sprite->data[0]);
    DestroySprite(sprite);
}


enum {
    CURSOR_ANIM_BOUNCE,
    CURSOR_ANIM_STILL,
    CURSOR_ANIM_OPEN,
    CURSOR_ANIM_FIST,
};

struct Wallpaper {
    const u8 *tiles;
    u32 size;
    const u8 *tilemap;
    const u16 *palettes;
};

EWRAM_DATA static struct Pokemon sSavedMovingMon = {};
#if DEBUG
EWRAM_DATA bool8 gDebugStorageMonSelectionActive = FALSE;
EWRAM_DATA void (*gDebugStorageMonSelectionCallback)(void) = NULL;
EWRAM_DATA struct Pokemon *gDebugStorageMonSelectionDest = NULL;
#endif
EWRAM_DATA static s8 sCursorArea = CURSOR_AREA_IN_BOX;
EWRAM_DATA static s8 sCursorPosition = 0;
EWRAM_DATA static bool8 sIsMonBeingMoved = FALSE;
EWRAM_DATA static u8 sMovingMonOrigBoxId = 0;
EWRAM_DATA static u8 sMovingMonOrigBoxPos = 0;
EWRAM_DATA static bool8 sAutoActionOn = FALSE;
EWRAM_DATA static u8 sSavedCursorPosition = 0;
EWRAM_DATA static struct TilemapRectQueue *sTilemapRectQueue = NULL;

#include "data/wallpapers.h"

static const struct SpriteSheet sSpriteSheet_Arrow = {sArrow_Gfx, sizeof(sArrow_Gfx), GFXTAG_ARROW};
static const struct SpritePalette sSpritePalette_Arrow = {sArrow_Pal, PALTAG_STORAGE_ARROW};

static const struct OamData sOamData_BoxTitle =
{
    .shape = SPRITE_SHAPE(32x16),
    .size = SPRITE_SIZE(32x16),
    .priority = 2
};

static const union AnimCmd sAnim_BoxTitle_Left[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_BoxTitle_Right[] =
{
    ANIMCMD_FRAME(8, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_BoxTitle[] =
{
    sAnim_BoxTitle_Left,
    sAnim_BoxTitle_Right
};

static const struct SpriteTemplate sSpriteTemplate_BoxTitle =
{
    .tileTag = GFXTAG_BOX_TITLE,
    .paletteTag = PALTAG_BOX_TITLE,
    .oam = &sOamData_BoxTitle,
    .anims = sAnims_BoxTitle,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_Arrow =
{
    .shape = SPRITE_SHAPE(8x16),
    .size = SPRITE_SIZE(8x16),
    .priority = 2
};

static const union AnimCmd sAnim_Arrow_Left[] =
{
    ANIMCMD_FRAME(0, 5),
    ANIMCMD_END
};

static const union AnimCmd sAnim_Arrow_Right[] =
{
    ANIMCMD_FRAME(2, 5),
    ANIMCMD_END
};

static const union AnimCmd *const sAnims_Arrow[] =
{
    sAnim_Arrow_Left,
    sAnim_Arrow_Right
};

static const struct SpriteTemplate sSpriteTemplate_Arrow =
{
    .tileTag = GFXTAG_ARROW,
    .paletteTag = PALTAG_STORAGE_ARROW,
    .oam = &sOamData_Arrow,
    .anims = sAnims_Arrow,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Arrow
};

static const u16 sHandCursorNormal_Pal[] = INCGFX_U16("graphics/pokemon_storage/hand_cursor.png", ".gbapal");
static const u16 sHandCursorAutoAction_Pal[] =
{
    RGB(31, 24, 31),
    RGB_WHITEALPHA,
    RGB(31, 28, 11) | RGB_ALPHA,
    RGB(31, 22, 13) | RGB_ALPHA,
    RGB(31, 20, 0),
    RGB(18, 18, 21),
    RGB(14, 14, 15),
    RGB(10, 10, 11),
    RGB(8, 8, 8),
    RGB(22, 28, 14),
    RGB(23, 29, 12),
    RGB(18, 25, 7),
    RGB(31, 31, 0) | RGB_ALPHA,
    RGB(11, 23, 29),
    RGB_BLACK,
    RGB_ALPHA,
};
static const u8 sHandCursor_Gfx[] = INCGFX_U8("graphics/pokemon_storage/hand_cursor.png", ".4bpp");
static const u8 sHandCursorShadow_Gfx[] = INCGFX_U8("graphics/pokemon_storage/hand_cursor_shadow.png", ".4bpp");



//------------------------------------------------------------------------------
//  SECTION: General box
//
//  Some basic box functions, including initializing the box and scrolling.
//------------------------------------------------------------------------------


void InitBox(u8 boxId)
{
    gPokemonStorageSystemPtr->wallpaperOffset = FALSE;
    gPokemonStorageSystemPtr->bg2_X = 0;
    DmaFill32(3, 0, BG_SCREEN_ADDR(26), 2 * BG_SCREEN_SIZE);
    LoadWallpaperGfx(boxId, 0);
    InitBoxTitle(boxId);
    CreateBoxScrollArrows();
    InitBoxMonSprites(boxId);
    REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(26) | BGCNT_TXT512x256;
}

void SetUpScrollToBox(u8 boxId)
{
    s8 direction = DetermineBoxScrollDirection(boxId);
    LoadWallpaperGfx(boxId, direction);
    gPokemonStorageSystemPtr->scrollSpeed = direction * 6;
    gPokemonStorageSystemPtr->scrollTimer = 0x20;
    gPokemonStorageSystemPtr->scrollToBoxIdUnused = boxId;
    gPokemonStorageSystemPtr->scrollUnused2 = direction > 0 ? 0 : 5;
    gPokemonStorageSystemPtr->scrollDirectionUnused = direction;
    gPokemonStorageSystemPtr->scrollUnused3 = direction > 0 ? 0x108 : 0x38;
    gPokemonStorageSystemPtr->scrollUnused4 = direction > 0 ? 0 : 5;
    gPokemonStorageSystemPtr->scrollDirectionUnused2 = direction;
    gPokemonStorageSystemPtr->scrollUnused5 = 0;
    gPokemonStorageSystemPtr->scrollUnused6 = 2;
    InitBoxMonIconScroll(boxId, direction);
    CreateIncomingBoxTitle(boxId, direction);
    StartBoxScrollArrowsSlide(direction);
}

bool8 ScrollToBox(void)
{
    bool8 iconsScrolling = UpdateBoxMonIconScroll();
    if (gPokemonStorageSystemPtr->scrollTimer != 0)
    {
        gPokemonStorageSystemPtr->bg2_X += gPokemonStorageSystemPtr->scrollSpeed;
        gPokemonStorageSystemPtr->bg2_X &= 0x1ff;
        if (--gPokemonStorageSystemPtr->scrollTimer == 0)
        {
            CycleBoxTitleSprites();
            StopBoxScrollArrowsSlide();
        }
        return TRUE;
    }
    return iconsScrolling;
}

static s8 DetermineBoxScrollDirection(u8 boxId)
{
    u8 i;
    u8 currentBox = StorageGetCurrentBox();

    for (i = 0; currentBox != boxId; i++)
    {
        currentBox++;
        if (currentBox >= TOTAL_BOXES_COUNT)
            currentBox = 0;
    }

    return (i < TOTAL_BOXES_COUNT / 2) ? 1 : -1;
}

//------------------------------------------------------------------------------
//  SECTION: Wallpaper gfx
//------------------------------------------------------------------------------


void SetWallpaperForCurrentBox(u8 wallpaperId)
{
    u8 boxId = StorageGetCurrentBox();
    gPokemonStorage.boxWallpapers[boxId] = wallpaperId;
    gPokemonStorageSystemPtr->wallpaperChangeState = 0;
}

bool8 DoWallpaperGfxChange(void)
{
    switch (gPokemonStorageSystemPtr->wallpaperChangeState)
    {
    case 0:
        BeginNormalPaletteFade(gPokemonStorageSystemPtr->wallpaperPalBits, 1, 0, 16, RGB_WHITEALPHA);
        gPokemonStorageSystemPtr->wallpaperChangeState++;
        break;
    case 1:
        if (!UpdatePaletteFade())
        {
            u8 curBox = StorageGetCurrentBox();
            LoadWallpaperGfx(curBox, 0);
            CycleBoxTitleColor();
            BeginNormalPaletteFade(gPokemonStorageSystemPtr->wallpaperPalBits, 1, 16, 0, RGB_WHITEALPHA);
            gPokemonStorageSystemPtr->wallpaperChangeState++;
        }
        break;
    case 2:
        if (!UpdatePaletteFade())
            gPokemonStorageSystemPtr->wallpaperChangeState++;
        break;
    case 3:
        return FALSE;
    }

    return TRUE;
}

static void LoadWallpaperGfx(u8 boxId, s8 direction)
{
    const struct Wallpaper *wallpaper;

    if (direction)
    {
        gPokemonStorageSystemPtr->wallpaperOffset = (gPokemonStorageSystemPtr->wallpaperOffset == 0);
        ClearLowestWallpaperTiles(BG_SCREEN_ADDR(26));
    }
    wallpaper = sWallpapers +gPokemonStorage.boxWallpapers[boxId];
    LoadPalette(wallpaper->palettes, gPokemonStorageSystemPtr->wallpaperOffset * BG_PLTT_ID(3) + BG_PLTT_ID(4), 3 * PLTT_SIZE_4BPP);
    LZ77UnCompWram(wallpaper->tilemap, gPokemonStorageSystemPtr->wallpaperTilemap);
    CopyWallpaperTilemap(BG_SCREEN_ADDR(26), gPokemonStorageSystemPtr->wallpaperTilemap, direction, gPokemonStorageSystemPtr->wallpaperOffset);
    LZ77UnCompVram(wallpaper->tiles, BG_CHAR_ADDR(2) + (gPokemonStorageSystemPtr->wallpaperOffset << 13));
}

/*
    Copies the wallpaper rectangle tilemap to a buffer,
    depending on the wallpaper type.

    - buffer    : Where to copy the wallpaper to.
    - tilemap   : The wallpaper tilemap to copy.
    - direction : The direction of the wallpaper.
    - offset    : The offset of the wallpaper tilemap.

    Also depends on stored BG2 X variable in PSS.
*/
static void CopyWallpaperTilemap(u16 *buffer, const u16 *tilemap, s8 direction, u8 offset)
{
    u16 *dest; // For either all of the wallpaper tilemap, or the first half of it.
    u16 *dest2; // The second half of wallpaper tilemap; used in case of two halves.
    u16 *fillDest; // For blanking; used when direction is set.

    u16 x, y; // Temps for copying the tilemap.

    // Temps for copying the tile and palette metadata of the wallpaper.
    u16 tileMeta;
    u16 tileOffset = offset * 256;
    u16 paletteMeta;
    u16 paletteOffset = (offset * 3 + 4) << 12;

    s16 rectWidth; // The width of the wallpaper, or it's first half.
    s16 rectWidth2; // Used in case of two halves.
    s16 rectX = ((gPokemonStorageSystemPtr->bg2_X / TILE_WIDTH + 10) + (direction * 24)) & 0x3F;

    s16 fillX; // For blanking; used when direction is set.

    /*
        Bull**** agbcc behavior discovered here
        while attempting to match this function:
        x + (y + z) is NOT the same as x + y + z.
        Even though it SHOULDN'T make a difference.

        Rather, it's the same as x + z + y. That's
        old codegen for you.
    */
    if (rectX < 13)
    {
        // Copy the wallpaper in full.
        rectWidth = 20;
        rectWidth2 = 0;
        dest = buffer + (rectX + 64);
        dest2 = NULL;
    }
    else if (rectX < 32)
    {
        // Split copying the wallpaper into two operations.
        rectWidth = 32 - rectX;
        rectWidth2 = 20 - rectWidth;
        dest = buffer + (rectX + 64);
        dest2 = buffer + 0x440;
    }
    else if (rectX < 45)
    {
        // Copy the wallpaper in full.
        rectWidth = 20;
        rectWidth2 = 0;
        dest = buffer + (rectX + 0x420);
        dest2 = NULL;
    }
    else
    {
        // Split copying the wallpaper into two operations.
        rectWidth = 64 - rectX;
        rectWidth2 = 20 - rectWidth;
        dest = buffer + (rectX + 0x420);
        dest2 = buffer + 0x40;
    }

    for (y = 0; y < 18; y++)
    {
        for(x = 0; x < rectWidth; x++)
        {
            // Get the tile and palette metadata for each
            // 2 bytes, and copy over into the buffer.
            tileMeta = (*tilemap & 0xfff) + tileOffset;
            paletteMeta =  (*tilemap & 0xf000) + paletteOffset;
            dest[x] = paletteMeta | tileMeta;
            tilemap++;
        }
        for(x = 0; x < rectWidth2; x++)
        {
            // Repeat the same process again in case we need
            // to copy halves.
            tileMeta = (*tilemap & 0xfff) + tileOffset;
            paletteMeta =  (*tilemap & 0xf000) + paletteOffset;
            dest2[x] = paletteMeta | tileMeta;
            tilemap++;
        }
        dest += 0x20;
        dest2 += 0x20;
    }

    if (direction != 0)
    {
        fillX = (direction > 0 ? rectX + 20 : rectX - 4) & 0x3F;

        if(fillX < 32)
            fillDest = buffer + (fillX + 0x40);
        else
            fillDest = buffer + (fillX + 0x420);

        for(x = 0; x < 4; x++)
        {
            for(y = 0; y < 18; y++)
            {
                *fillDest = 0; // Blank the buffer.
                fillDest += 0x20;
            }
            // Needs to be one statement, or else it won't match.
            // fillX = ++fillX & 0x3F; matches, but to have consistency
            // with ClearLowestWallpaperTiles, which requires var + 1
            // instead for a similar operation, we'll use that.
            fillX = (fillX + 1) & 0x3F;

            if (fillX < 32)
                fillDest = buffer + (fillX + 0x40);
            else
                fillDest = buffer + (fillX + 0x420);
        }
    }
}

/*
    Clears the lowest line of a wallpaper buffer.
    Depends on stored BG2 X variable in PSS.

    - buffer : Wallpaper buffer.
*/
static void ClearLowestWallpaperTiles(u16 *buffer)
{
    u16 x;
    s16 rectX = ((gPokemonStorageSystemPtr->bg2_X / TILE_WIDTH) + 30) & 0x3F;

    if (rectX < 32)
        buffer += rectX + 0x260;
    else
        buffer += rectX + 0x640;

    for (x = 0; x < 44; x++)
    {
        *buffer++ = 0;
        // Needs to be one statement in order to match.
        rectX = (rectX + 1) & 0x3F;
        if (rectX == 0)
            buffer -= 0x420;
        if (rectX == 32)
            buffer += 0x3e0;
    }
}

void DrawTextWindowAndBufferTiles(const u8 *dst, const u8 *string)
{
    u8 *tileBuffer = gPokeStorageTextTileBuffer;
    DmaClear16(3, tileBuffer, 16 * TILE_SIZE_4BPP);
    Text_RenderToTileBuffer(&gPokemonStorageBoxTextWindowTemplate, tileBuffer, string);
    DmaCopy16(3, tileBuffer + 0x000, dst + 0x000, 4 * TILE_SIZE_4BPP);
    DmaCopy16(3, tileBuffer + 8 * TILE_SIZE_4BPP, dst + 4 * TILE_SIZE_4BPP, 4 * TILE_SIZE_4BPP);
    DmaCopy16(3, tileBuffer + 4 * TILE_SIZE_4BPP, dst + 8 * TILE_SIZE_4BPP, 4 * TILE_SIZE_4BPP);
    DmaCopy16(3, tileBuffer + 12 * TILE_SIZE_4BPP, dst + 12 * TILE_SIZE_4BPP, 4 * TILE_SIZE_4BPP);
}

//------------------------------------------------------------------------------
//  SECTION: Box Title
//------------------------------------------------------------------------------


static void InitBoxTitle(u8 boxId)
{
    u8 tagIndex;
    s16 x;
    u16 i;

    struct SpriteSheet spriteSheet = {gPokemonStorageSystemPtr->boxTitleTiles, 16 * TILE_SIZE_4BPP, GFXTAG_BOX_TITLE};
    struct SpritePalette palettes[] = {
        {gPokemonStorageSystemPtr->boxTitlePal, PALTAG_BOX_TITLE},
        {gPokemonStorageSystemPtr->boxTitlePal, PALTAG_BOX_TITLE_ALT},
        {}
    };

    u16 wallpaperId = gPokemonStorage.boxWallpapers[boxId];

    gPokemonStorageSystemPtr->boxTitlePal[14] = sBoxTitleColors[wallpaperId][0]; // Shadow color
    gPokemonStorageSystemPtr->boxTitlePal[15] = sBoxTitleColors[wallpaperId][1]; // Text Color
    LoadSpritePalettes(palettes);
    gPokemonStorageSystemPtr->wallpaperPalBits = 0x3f0;

    tagIndex = IndexOfSpritePaletteTag(PALTAG_BOX_TITLE);
    gPokemonStorageSystemPtr->boxTitlePalOffset = OBJ_PLTT_ID(tagIndex) + 14;
    gPokemonStorageSystemPtr->wallpaperPalBits |= 0x10000 << tagIndex;

    tagIndex = IndexOfSpritePaletteTag(PALTAG_BOX_TITLE_ALT);
    gPokemonStorageSystemPtr->boxTitleAltPalOffset = OBJ_PLTT_ID(tagIndex) + 14;
    gPokemonStorageSystemPtr->wallpaperPalBits |= 0x10000 << tagIndex;

    DrawTextWindowAndBufferTiles(gPokemonStorageSystemPtr->boxTitleTiles, gPokemonStorage.boxNames[boxId]);
    LoadSpriteSheet(&spriteSheet);
    x = GetBoxTitleBaseX(GetStringWidthInMenuWindow(gPokemonStorage.boxNames[boxId]));

    // Title is split across two sprites
    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->curBoxTitleSprites); i++)
    {
        u8 spriteId = CreateSprite(&sSpriteTemplate_BoxTitle, x + i * 32, 28, 23);
        gPokemonStorageSystemPtr->curBoxTitleSprites[i] = &gSprites[spriteId];
        StartSpriteAnim(gPokemonStorageSystemPtr->curBoxTitleSprites[i], i);
    }
    gPokemonStorageSystemPtr->boxTitleCycleId = 0;
}

// Sprite data for moving title text
#define sSpeed data[0]
// Flipped between incoming/outgoing for some reason
#define sIncomingX     data[1]
#define sIncomingDelay data[2]
#define sOutgoingDelay data[1]
#define sOutgoingX     data[2]

static void CreateIncomingBoxTitle(u8 boxId, s8 direction)
{
    u16 palOffset;
    s16 x, adjustedX;
    u16 i;
    struct SpriteSheet spriteSheet = {gPokemonStorageSystemPtr->boxTitleTiles, 16 * TILE_SIZE_4BPP, GFXTAG_BOX_TITLE};
    struct SpriteTemplate template = sSpriteTemplate_BoxTitle;

    gPokemonStorageSystemPtr->boxTitleCycleId = (gPokemonStorageSystemPtr->boxTitleCycleId == 0);
    if (gPokemonStorageSystemPtr->boxTitleCycleId == 0)
    {
        spriteSheet.tag = GFXTAG_BOX_TITLE;
        palOffset = gPokemonStorageSystemPtr->boxTitlePalOffset;
    }
    else
    {
        spriteSheet.tag = GFXTAG_BOX_TITLE_ALT;
        palOffset = gPokemonStorageSystemPtr->boxTitlePalOffset;
        template.tileTag = GFXTAG_BOX_TITLE_ALT;
        template.paletteTag = PALTAG_BOX_TITLE_ALT;
    }
    DrawTextWindowAndBufferTiles(gPokemonStorageSystemPtr->boxTitleTiles, gPokemonStorage.boxNames[boxId]);
    LoadSpriteSheet(&spriteSheet);
    LoadPalette(sBoxTitleColors[gPokemonStorage.boxWallpapers[boxId]], palOffset, sizeof(sBoxTitleColors[0]));
    x = GetBoxTitleBaseX(GetStringWidthInMenuWindow(gPokemonStorage.boxNames[boxId]));
    adjustedX = x + direction * 192;

    // Title is split across two sprites
    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->nextBoxTitleSprites); i++)
    {
        u8 spriteId = CreateSprite(&template, i * 32 + adjustedX, 28, 23);
        gPokemonStorageSystemPtr->nextBoxTitleSprites[i] = &gSprites[spriteId];
        gPokemonStorageSystemPtr->nextBoxTitleSprites[i]->sSpeed = (-direction) * 6;
        gPokemonStorageSystemPtr->nextBoxTitleSprites[i]->sIncomingX = i * 32 + x;
        gPokemonStorageSystemPtr->nextBoxTitleSprites[i]->sIncomingDelay = 1;
        gPokemonStorageSystemPtr->nextBoxTitleSprites[i]->callback = SpriteCB_IncomingBoxTitle;
        StartSpriteAnim(gPokemonStorageSystemPtr->nextBoxTitleSprites[i], i);
        gPokemonStorageSystemPtr->curBoxTitleSprites[i]->sSpeed = (-direction) * 6;
        gPokemonStorageSystemPtr->curBoxTitleSprites[i]->sOutgoingDelay = 1;
        gPokemonStorageSystemPtr->curBoxTitleSprites[i]->callback = SpriteCB_OutgoingBoxTitle;
    }
}

static void CycleBoxTitleSprites(void)
{
    if (gPokemonStorageSystemPtr->boxTitleCycleId == 0)
        FreeSpriteTilesByTag(GFXTAG_BOX_TITLE_ALT);
    else
        FreeSpriteTilesByTag(GFXTAG_BOX_TITLE);

    gPokemonStorageSystemPtr->curBoxTitleSprites[0] = gPokemonStorageSystemPtr->nextBoxTitleSprites[0];
    gPokemonStorageSystemPtr->curBoxTitleSprites[1] = gPokemonStorageSystemPtr->nextBoxTitleSprites[1];
}

static void SpriteCB_IncomingBoxTitle(struct Sprite *sprite)
{
    if (sprite->sIncomingDelay != 0)
        sprite->sIncomingDelay--;
    else if ((sprite->x += sprite->sSpeed) == sprite->sIncomingX)
        sprite->callback = SpriteCallbackDummy;
}

static void SpriteCB_OutgoingBoxTitle(struct Sprite *sprite)
{
    if (sprite->sOutgoingDelay != 0)
    {
        sprite->sOutgoingDelay--;
    }
    else
    {
        sprite->x += sprite->sSpeed;
        sprite->sOutgoingX = sprite->x + sprite->x2;
        if (sprite->sOutgoingX < 64 || sprite->sOutgoingX > DISPLAY_WIDTH + 16)
            DestroySprite(sprite);
    }
}

#undef sSpeed
#undef sIncomingX
#undef sIncomingDelay
#undef sOutgoingDelay
#undef sOutgoingX

static void CycleBoxTitleColor(void)
{
    u8 boxId = StorageGetCurrentBox();
    u8 wallpaperId = gPokemonStorage.boxWallpapers[boxId];
    if (gPokemonStorageSystemPtr->boxTitleCycleId == 0)
        CpuCopy16(sBoxTitleColors[wallpaperId], &gPlttBufferUnfaded[gPokemonStorageSystemPtr->boxTitlePalOffset], PLTT_SIZEOF(2));
    else
        CpuCopy16(sBoxTitleColors[wallpaperId], &gPlttBufferUnfaded[gPokemonStorageSystemPtr->boxTitleAltPalOffset], PLTT_SIZEOF(2));
}

static s16 GetBoxTitleBaseX(u8 width)
{
    return (DISPLAY_WIDTH - 64) - width / 2;
}

//------------------------------------------------------------------------------
//  SECTION: Scroll arrows
//------------------------------------------------------------------------------


// Sprite data for box scroll arrows
#define sState data[0]
#define sTimer data[1]
#define sSpeed data[3]

static void CreateBoxScrollArrows(void)
{
    u16 i;

    LoadSpriteSheet(&sSpriteSheet_Arrow);
    LoadSpritePalette(&sSpritePalette_Arrow);
    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->arrowSprites); i++)
    {
        u8 spriteId = CreateSprite(&sSpriteTemplate_Arrow, 92 + i * 136, 28, 21);
        if (spriteId != MAX_SPRITES)
        {
            struct Sprite *sprite = &gSprites[spriteId];
            StartSpriteAnim(sprite, i);
            sprite->sSpeed = (i == 0) ? -1 : 1;
            gPokemonStorageSystemPtr->arrowSprites[i] = sprite;
        }
    }
    if (IsCursorOnBoxTitle())
        AnimateBoxScrollArrows(TRUE);
}

// Slide box scroll arrows horizontally for box change
static void StartBoxScrollArrowsSlide(s8 direction)
{
    u16 i;

    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->arrowSprites); i++)
    {
        gPokemonStorageSystemPtr->arrowSprites[i]->x2 = 0;
        gPokemonStorageSystemPtr->arrowSprites[i]->sState = 2;
    }
    if (direction < 0)
    {
        gPokemonStorageSystemPtr->arrowSprites[0]->sTimer = 29;
        gPokemonStorageSystemPtr->arrowSprites[1]->sTimer = 5;
        gPokemonStorageSystemPtr->arrowSprites[0]->data[2] = 72;
        gPokemonStorageSystemPtr->arrowSprites[1]->data[2] = 72;
    }
    else
    {
        gPokemonStorageSystemPtr->arrowSprites[0]->sTimer = 5;
        gPokemonStorageSystemPtr->arrowSprites[1]->sTimer = 29;
        gPokemonStorageSystemPtr->arrowSprites[0]->data[2] = DISPLAY_WIDTH + 8;
        gPokemonStorageSystemPtr->arrowSprites[1]->data[2] = DISPLAY_WIDTH + 8;
    }
    gPokemonStorageSystemPtr->arrowSprites[0]->data[7] = 0;
    gPokemonStorageSystemPtr->arrowSprites[1]->data[7] = 1;
}

// New box's scroll arrows have entered, stop sliding and set their position
static void StopBoxScrollArrowsSlide(void)
{
    u16 i;

    for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->arrowSprites); i++)
    {
        gPokemonStorageSystemPtr->arrowSprites[i]->x = 136 * i + 92;
        gPokemonStorageSystemPtr->arrowSprites[i]->x2 = 0;
        gPokemonStorageSystemPtr->arrowSprites[i]->invisible = FALSE;
    }
    AnimateBoxScrollArrows(TRUE);
}

// Bounce scroll arrows while title is selected
void AnimateBoxScrollArrows(bool8 animate)
{
    u16 i;

    if (animate)
    {
        for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->arrowSprites); i++)
        {
            gPokemonStorageSystemPtr->arrowSprites[i]->sState = 1;
            gPokemonStorageSystemPtr->arrowSprites[i]->sTimer = 0;
            gPokemonStorageSystemPtr->arrowSprites[i]->data[2] = 0;
            gPokemonStorageSystemPtr->arrowSprites[i]->data[4] = 0;
        }
    }
    else
    {
        for (i = 0; i < (int)ARRAY_COUNT(gPokemonStorageSystemPtr->arrowSprites); i++)
        {
            gPokemonStorageSystemPtr->arrowSprites[i]->sState = 0;
        }
    }
}

static void SpriteCB_Arrow(struct Sprite *sprite)
{
    switch (sprite->sState)
    {
    case 0:
        sprite->x2 = 0;
        break;
    case 1:
        if (++sprite->sTimer > 3)
        {
            sprite->sTimer = 0;
            sprite->x2 += sprite->sSpeed;
            if (++sprite->data[2] > 5)
            {
                sprite->data[2] = 0;
                sprite->x2 = 0;
            }
        }
        break;
    case 2:
        sprite->sState = 3;
        break;
    case 3:
        sprite->x -= gPokemonStorageSystemPtr->scrollSpeed;
        if (sprite->x <= 72 || sprite->x >= DISPLAY_WIDTH + 8)
            sprite->invisible = TRUE;
        if (--sprite->sTimer == 0)
        {
            sprite->x = sprite->data[2];
            sprite->invisible = FALSE;
            sprite->sState = 4;
        }
        break;
    case 4:
        sprite->x -= gPokemonStorageSystemPtr->scrollSpeed;
        break;
    }
}

#undef sState
#undef sTimer
#undef sSpeed

// Arrows for Deposit/Jump Box selection
struct Sprite *CreateChooseBoxArrows(u16 x, u16 y, u8 animId, u8 priority, u8 subpriority)
{
    u8 spriteId = CreateSprite(&sSpriteTemplate_Arrow, x, y, subpriority);
    if (spriteId == MAX_SPRITES)
        return NULL;
    animId %= (int)ARRAY_COUNT(sAnims_Arrow);
    StartSpriteAnim(&gSprites[spriteId], animId);
    gSprites[spriteId].oam.priority = priority;
    gSprites[spriteId].callback = SpriteCallbackDummy;
    return &gSprites[spriteId];
}

//------------------------------------------------------------------------------
//  SECTION: Cursor movement
//
//  The functions below generally handle the cursor's movement, including
//  moving around the box and picking up/putting down Pokémon.
//------------------------------------------------------------------------------


void InitCursor(void)
{
    if (gPokemonStorageSystemPtr->boxOption != OPTION_DEPOSIT)
        sCursorArea = CURSOR_AREA_IN_BOX;
    else
        sCursorArea = CURSOR_AREA_IN_PARTY;

    sCursorPosition = 0;
    sIsMonBeingMoved = FALSE;
    sMovingMonOrigBoxId = 0;
    sMovingMonOrigBoxPos = 0;
    sAutoActionOn = FALSE;
    ClearSavedCursorPos();
    CreateCursorSprites();
    gPokemonStorageSystemPtr->cursorPrevHorizPos = 1;
    TryRefreshDisplayMon();
}

void InitCursorOnReopen(void)
{
    CreateCursorSprites();
    ReshowDisplayMon();
    gPokemonStorageSystemPtr->cursorPrevHorizPos = 1;
    if (sIsMonBeingMoved)
        CreateMovingMonIcon();
}

static void GetCursorCoordsByPos(u8 cursorArea, u8 cursorPosition, u16 *x, u16 *y)
{
    switch (cursorArea)
    {
    case CURSOR_AREA_IN_BOX:
        *x = (cursorPosition % IN_BOX_COLUMNS) * 24 + 100;
        *y = (cursorPosition / IN_BOX_COLUMNS) * 24 +  32;
        break;
    case CURSOR_AREA_IN_PARTY:
        if (cursorPosition == 0)
        {
            *x = 104;
            *y = 52;
        }
        else if (cursorPosition == PARTY_SIZE)
        {
            *x = 152;
            *y = 132;
        }
        else
        {
            *x = 152;
            *y = (cursorPosition - 1) * 24 + 4;
        }
        break;
    case CURSOR_AREA_BOX_TITLE:
        *x = 162;
        *y = 12;
        break;
    case CURSOR_AREA_BUTTONS:
        *y = sIsMonBeingMoved ? 8 : 14;
        *x = cursorPosition * 88 + 120;
        break;
    case 4:
        *x = 160;
        *y = 96;
        break;
    }
}

static u16 GetSpeciesAtCursorPosition(void)
{
    switch (sCursorArea)
    {
    case CURSOR_AREA_IN_PARTY:
        return GetMonData(&gPlayerParty[sCursorPosition], MON_DATA_SPECIES);
    case CURSOR_AREA_IN_BOX:
        return GetBoxMonData(gPokemonStorage.boxes[StorageGetCurrentBox()] + sCursorPosition, MON_DATA_SPECIES);
    default:
        return SPECIES_NONE;
    }
}

bool8 UpdateCursorPos(void)
{
    s16 tmp;

    if (gPokemonStorageSystemPtr->cursorMoveSteps == 0)
        return FALSE;
    if (--gPokemonStorageSystemPtr->cursorMoveSteps != 0)
    {
        // Update position toward target
        gPokemonStorageSystemPtr->cursorNewX += gPokemonStorageSystemPtr->cursorSpeedX;
        gPokemonStorageSystemPtr->cursorNewY += gPokemonStorageSystemPtr->cursorSpeedY;
        gPokemonStorageSystemPtr->cursorSprite->x = gPokemonStorageSystemPtr->cursorNewX >> 8;
        gPokemonStorageSystemPtr->cursorSprite->y = gPokemonStorageSystemPtr->cursorNewY >> 8;

        // Limit cursor on right
        if (gPokemonStorageSystemPtr->cursorSprite->x > DISPLAY_WIDTH + 16)
        {
            tmp = gPokemonStorageSystemPtr->cursorSprite->x - (DISPLAY_WIDTH + 16);
            gPokemonStorageSystemPtr->cursorSprite->x = tmp + 64;
        }

        // Limit cursor on left
        if (gPokemonStorageSystemPtr->cursorSprite->x < 64)
        {
            tmp = 64 - gPokemonStorageSystemPtr->cursorSprite->x;
            gPokemonStorageSystemPtr->cursorSprite->x = DISPLAY_WIDTH + 16 - tmp;
        }

        // Limit cursor on bottom
        if (gPokemonStorageSystemPtr->cursorSprite->y > DISPLAY_HEIGHT + 16)
        {
            tmp = gPokemonStorageSystemPtr->cursorSprite->y - (DISPLAY_HEIGHT + 16);
            gPokemonStorageSystemPtr->cursorSprite->y = tmp - 16;
        }

        // Limit cursor on top
        if (gPokemonStorageSystemPtr->cursorSprite->y < -16)
        {
            tmp = -16 - gPokemonStorageSystemPtr->cursorSprite->y;
            gPokemonStorageSystemPtr->cursorSprite->y = DISPLAY_HEIGHT + 16 - tmp;
        }

        // Cursor flips vertically when moving on/off the top buttons
        if (gPokemonStorageSystemPtr->cursorFlipTimer && --gPokemonStorageSystemPtr->cursorFlipTimer == 0)
            gPokemonStorageSystemPtr->cursorSprite->vFlip = (gPokemonStorageSystemPtr->cursorSprite->vFlip == FALSE);
    }
    else
    {
        // Time is up for cursor movement, make sure it's exactly at target
        gPokemonStorageSystemPtr->cursorSprite->x = gPokemonStorageSystemPtr->cursorTargetX;
        gPokemonStorageSystemPtr->cursorSprite->y = gPokemonStorageSystemPtr->cursorTargetY;
        DoCursorNewPosUpdate();
    }

    return TRUE;
}

static void InitNewCursorPos(u8 newCursorArea, u8 newCursorPosition)
{
    u16 x, y;

    GetCursorCoordsByPos(newCursorArea, newCursorPosition, &x, &y);
    gPokemonStorageSystemPtr->newCursorArea = newCursorArea;
    gPokemonStorageSystemPtr->newCursorPosition = newCursorPosition;
    gPokemonStorageSystemPtr->cursorTargetX = x;
    gPokemonStorageSystemPtr->cursorTargetY = y;
}

static void InitCursorMove(void)
{
    int yDistance, xDistance;

    if (gPokemonStorageSystemPtr->cursorVerticalWrap != 0 || gPokemonStorageSystemPtr->cursorHorizontalWrap != 0)
        gPokemonStorageSystemPtr->cursorMoveSteps = 12;
    else
        gPokemonStorageSystemPtr->cursorMoveSteps = 6;

    if (gPokemonStorageSystemPtr->cursorFlipTimer)
        gPokemonStorageSystemPtr->cursorFlipTimer = gPokemonStorageSystemPtr->cursorMoveSteps >> 1;

    switch (gPokemonStorageSystemPtr->cursorVerticalWrap)
    {
        default: // No wrap
            yDistance = gPokemonStorageSystemPtr->cursorTargetY - gPokemonStorageSystemPtr->cursorSprite->y;
            break;
        case -1: // Wrap from top to bottom
            yDistance = gPokemonStorageSystemPtr->cursorTargetY - 192 - gPokemonStorageSystemPtr->cursorSprite->y;
            break;
        case 1: // Wrap from bottom to top
            yDistance = gPokemonStorageSystemPtr->cursorTargetY + 192 - gPokemonStorageSystemPtr->cursorSprite->y;
            break;
    }

    switch (gPokemonStorageSystemPtr->cursorHorizontalWrap)
    {
        default: // No Wrap
            xDistance = gPokemonStorageSystemPtr->cursorTargetX - gPokemonStorageSystemPtr->cursorSprite->x;
            break;
        case -1: // Wrap from left to right
            xDistance = gPokemonStorageSystemPtr->cursorTargetX - 192 - gPokemonStorageSystemPtr->cursorSprite->x;
            break;
        case 1: // Wrap from right to left
            xDistance = gPokemonStorageSystemPtr->cursorTargetX + 192 - gPokemonStorageSystemPtr->cursorSprite->x;
            break;
    }

    yDistance <<= 8;
    xDistance <<= 8;
    gPokemonStorageSystemPtr->cursorSpeedX = xDistance / gPokemonStorageSystemPtr->cursorMoveSteps;
    gPokemonStorageSystemPtr->cursorSpeedY = yDistance / gPokemonStorageSystemPtr->cursorMoveSteps;
    gPokemonStorageSystemPtr->cursorNewX = gPokemonStorageSystemPtr->cursorSprite->x << 8;
    gPokemonStorageSystemPtr->cursorNewY = gPokemonStorageSystemPtr->cursorSprite->y << 8;
}

static void SetCursorPosition(u8 newCursorArea, u8 newCursorPosition)
{
    InitNewCursorPos(newCursorArea, newCursorPosition);
    InitCursorMove();
    if (!sIsMonBeingMoved)
        StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_STILL);
    if (newCursorArea == CURSOR_AREA_IN_PARTY && sCursorArea != CURSOR_AREA_IN_PARTY)
    {
        gPokemonStorageSystemPtr->cursorPrevHorizPos = newCursorArea;
        gPokemonStorageSystemPtr->cursorShadowSprite->invisible = TRUE;
    }

    switch (newCursorArea)
    {
    case CURSOR_AREA_IN_BOX:
        break;
    case CURSOR_AREA_IN_PARTY ... CURSOR_AREA_BUTTONS:
        gPokemonStorageSystemPtr->cursorShadowSprite->invisible = TRUE;
        gPokemonStorageSystemPtr->cursorShadowSprite->oam.priority = 1;
        break;
    }
}

static void DoCursorNewPosUpdate(void)
{
    sCursorArea = gPokemonStorageSystemPtr->newCursorArea;
    sCursorPosition = gPokemonStorageSystemPtr->newCursorPosition;
    if (!sIsMonBeingMoved)
        StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_BOUNCE);
    TryRefreshDisplayMon();
    switch (sCursorArea)
    {
    case CURSOR_AREA_BOX_TITLE:
        AnimateBoxScrollArrows(TRUE);
        break;
    case CURSOR_AREA_IN_PARTY:
        gPokemonStorageSystemPtr->cursorShadowSprite->subpriority = 12;
        break;
    case CURSOR_AREA_IN_BOX:
        gPokemonStorageSystemPtr->cursorShadowSprite->oam.priority = 2;
        gPokemonStorageSystemPtr->cursorShadowSprite->subpriority = 20;
        gPokemonStorageSystemPtr->cursorShadowSprite->invisible = FALSE;
        break;
    }
}

void SetCursorInParty(void)
{
    u8 partyCount;

    if (!sIsMonBeingMoved)
    {
        partyCount = 0;
    }
    else
    {
        partyCount = CalculatePlayerPartyCount();
        if (partyCount >= PARTY_SIZE)
            partyCount = PARTY_SIZE - 1;
    }
    if (gPokemonStorageSystemPtr->cursorSprite->vFlip)
        gPokemonStorageSystemPtr->cursorFlipTimer = 1;
    SetCursorPosition(CURSOR_AREA_IN_PARTY, partyCount);
}

void SetCursorBoxPosition(u8 cursorBoxPosition)
{
    SetCursorPosition(CURSOR_AREA_IN_BOX, cursorBoxPosition);
}

void ClearSavedCursorPos(void)
{
    sSavedCursorPosition = 0;
}

void SaveCursorPos(void)
{
    sSavedCursorPosition = sCursorPosition;
}

u8 GetSavedCursorPos(void)
{
    return sSavedCursorPosition;
}

void InitMonPlaceChange(u8 type)
{
    static bool8 (*const placeChangeFuncs[])(void) =
    {
        [CHANGE_GRAB]  = MonPlaceChange_Grab,
        [CHANGE_PLACE] = MonPlaceChange_Place,
        [CHANGE_SHIFT] = MonPlaceChange_Shift,
    };

    gPokemonStorageSystemPtr->monPlaceChangeFunc = placeChangeFuncs[type];
    gPokemonStorageSystemPtr->monPlaceChangeState = 0;
}

bool8 DoMonPlaceChange(void)
{
    return gPokemonStorageSystemPtr->monPlaceChangeFunc();
}

static bool8 MonPlaceChange_Grab(void)
{
    switch (gPokemonStorageSystemPtr->monPlaceChangeState)
    {
    case 0:
        if (sIsMonBeingMoved)
            return FALSE;
        StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_OPEN);
        gPokemonStorageSystemPtr->monPlaceChangeState++;
        break;
    case 1:
        if (!MonPlaceChange_CursorDown())
        {
            StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_FIST);
            MoveMon();
            gPokemonStorageSystemPtr->monPlaceChangeState++;
        }
        break;
    case 2:
        if (!MonPlaceChange_CursorUp())
            gPokemonStorageSystemPtr->monPlaceChangeState++;
        break;
    case 3:
        return FALSE;
    }

    return TRUE;
}

static bool8 MonPlaceChange_Place(void)
{
    switch (gPokemonStorageSystemPtr->monPlaceChangeState)
    {
    case 0:
        if (!MonPlaceChange_CursorDown())
        {
            StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_OPEN);
            PlaceMon();
            gPokemonStorageSystemPtr->monPlaceChangeState++;
        }
        break;
    case 1:
        if (!MonPlaceChange_CursorUp())
        {
            StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_BOUNCE);
            gPokemonStorageSystemPtr->monPlaceChangeState++;
        }
        break;
    case 2:
        return FALSE;
    }

    return TRUE;
}

static bool8 MonPlaceChange_Shift(void)
{
    switch (gPokemonStorageSystemPtr->monPlaceChangeState)
    {
    case 0:
        switch (sCursorArea)
        {
        case CURSOR_AREA_IN_PARTY:
            gPokemonStorageSystemPtr->shiftBoxId = TOTAL_BOXES_COUNT;
            break;
        case CURSOR_AREA_IN_BOX:
            gPokemonStorageSystemPtr->shiftBoxId = StorageGetCurrentBox();
            break;
        default:
            return FALSE;
        }
        StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_OPEN);
        SaveMonSpriteAtPos(gPokemonStorageSystemPtr->shiftBoxId, sCursorPosition);
        gPokemonStorageSystemPtr->monPlaceChangeState++;
        break;
    case 1:
        if (!MoveShiftingMons())
        {
            StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_FIST);
            SetShiftedMonData(gPokemonStorageSystemPtr->shiftBoxId, sCursorPosition);
            gPokemonStorageSystemPtr->monPlaceChangeState++;
        }
        break;
    case 2:
        return FALSE;
    }

    return TRUE;
}

static bool8 MonPlaceChange_CursorDown(void)
{
    switch (gPokemonStorageSystemPtr->cursorSprite->y2)
    {
    default:
        gPokemonStorageSystemPtr->cursorSprite->y2++;
        break;
    case 0:
        gPokemonStorageSystemPtr->cursorSprite->y2++;
        break;
    case 8: // Cursor has reached bottom
        return FALSE;
    }

    return TRUE;
}

static bool8 MonPlaceChange_CursorUp(void)
{
    switch (gPokemonStorageSystemPtr->cursorSprite->y2)
    {
    case 0: // Cursor has reached top
        return FALSE;
    default:
        gPokemonStorageSystemPtr->cursorSprite->y2--;
        break;
    }

    return TRUE;
}

//------------------------------------------------------------------------------
//  SECTION: Pokémon data
//
//  The functions below handle moving Pokémon data around while using the PC,
//  including changing the positions of Pokémon, releasing Pokémon, viewing the
//  summary screen, and updating the display of the currently selected Pokémon.
//------------------------------------------------------------------------------

static void MoveMon(void)
{
    switch (sCursorArea)
    {
    case CURSOR_AREA_IN_PARTY:
        SetMovingMonData(TOTAL_BOXES_COUNT, sCursorPosition);
        SetMovingMonSprite(MODE_PARTY, sCursorPosition);
        break;
    case CURSOR_AREA_IN_BOX:
        SetMovingMonData(StorageGetCurrentBox(), sCursorPosition);
        SetMovingMonSprite(MODE_BOX, sCursorPosition);
        break;
    default:
        return;
    }

    sIsMonBeingMoved = TRUE;
}

static void PlaceMon(void)
{
    u8 boxId;

    switch (sCursorArea)
    {
    case CURSOR_AREA_IN_PARTY:
        SetPlacedMonData(TOTAL_BOXES_COUNT, sCursorPosition);
        SetPlacedMonSprite(TOTAL_BOXES_COUNT, sCursorPosition);
        break;
    case CURSOR_AREA_IN_BOX:
        boxId = StorageGetCurrentBox();
        SetPlacedMonData(boxId, sCursorPosition);
        SetPlacedMonSprite(boxId, sCursorPosition);
        break;
    default:
        return;
    }

    sIsMonBeingMoved = FALSE;
}

void RefreshDisplayMon(void)
{
    TryRefreshDisplayMon();
}

static void SetMovingMonData(u8 boxId, u8 position)
{
    if (boxId == TOTAL_BOXES_COUNT)
        gPokemonStorageSystemPtr->movingMon = gPlayerParty[sCursorPosition];
    else
        BoxMonToMon(gPokemonStorage.boxes[boxId] + position, &gPokemonStorageSystemPtr->movingMon);
    PurgeMonOrBoxMon(boxId, position);
    sMovingMonOrigBoxId = boxId;
    sMovingMonOrigBoxPos = position;
}

static void SetPlacedMonData(u8 boxId, u8 position)
{
    if (boxId == TOTAL_BOXES_COUNT)
    {
        gPlayerParty[position] = gPokemonStorageSystemPtr->movingMon;
    }
    else
    {
        BoxMonRestorePP(&gPokemonStorageSystemPtr->movingMon.box);
        gPokemonStorage.boxes[boxId][position] = gPokemonStorageSystemPtr->movingMon.box;
    }
}

static void PurgeMonOrBoxMon(u8 boxId, u8 position)
{
    if (boxId == TOTAL_BOXES_COUNT)
        ZeroMonData(&gPlayerParty[position]);
    else
        ZeroBoxMonData(gPokemonStorage.boxes[boxId] + position);
}

static void SetShiftedMonData(u8 boxId, u8 position)
{
    if (boxId == TOTAL_BOXES_COUNT)
        gPokemonStorageSystemPtr->tempMon = gPlayerParty[position];
    else
        BoxMonToMon(gPokemonStorage.boxes[boxId] + position, &gPokemonStorageSystemPtr->tempMon);
    SetPlacedMonData(boxId, position);
    gPokemonStorageSystemPtr->movingMon = gPokemonStorageSystemPtr->tempMon;
    SetDisplayMonData(&gPokemonStorageSystemPtr->movingMon, MODE_PARTY);
    sMovingMonOrigBoxId = boxId;
    sMovingMonOrigBoxPos = position;
}

bool8 TryStorePartyMonInBox(u8 boxId)
{
    s16 boxPosition = GetFirstFreeBoxSpot(boxId);
    if (boxPosition == -1)
        return FALSE;

    if (sIsMonBeingMoved)
    {
        SetPlacedMonData(boxId, boxPosition);
        DestroyMovingMonIcon();
        sIsMonBeingMoved = FALSE;
    }
    else
    {
        SetMovingMonData(TOTAL_BOXES_COUNT, sCursorPosition);
        SetPlacedMonData(boxId, boxPosition);
        DestroyPartyMonIcon(sCursorPosition);
    }

    if (boxId == StorageGetCurrentBox())
        CreateBoxMonIconAtPos(boxPosition);

    StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_STILL);
    return TRUE;
}

void ResetSelectionAfterDeposit(void)
{
    StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_BOUNCE);
    TryRefreshDisplayMon();
}

void InitReleaseMon(void)
{
    u8 mode;

    if (sIsMonBeingMoved)
        mode = MODE_MOVE;
    else if (sCursorArea == CURSOR_AREA_IN_PARTY)
        mode = MODE_PARTY;
    else
        mode = MODE_BOX;

    SetReleaseMon(mode, sCursorPosition);
    StringCopy(gPokemonStorageSystemPtr->releaseMonName, gPokemonStorageSystemPtr->displayMonName);
}

bool8 TryHideReleaseMon(void)
{
    if (!TryHideReleaseMonSprite())
    {
        StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_BOUNCE);
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

void ReleaseMon(void)
{
    u8 boxId;

    DestroyReleaseMonIcon();
    if (sIsMonBeingMoved)
    {
        sIsMonBeingMoved = FALSE;
    }
    else
    {
        if (sCursorArea == CURSOR_AREA_IN_PARTY)
            boxId = TOTAL_BOXES_COUNT;
        else
            boxId = StorageGetCurrentBox();

        PurgeMonOrBoxMon(boxId, sCursorPosition);
    }
    TryRefreshDisplayMon();
}

void TrySetCursorFistAnim(void)
{
    if (sIsMonBeingMoved)
        StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_FIST);
}

void InitCanReleaseMonVars(void)
{
    u16 knownMoves;
    if (sIsMonBeingMoved)
    {
        gPokemonStorageSystemPtr->tempMon = gPokemonStorageSystemPtr->movingMon;
        gPokemonStorageSystemPtr->releaseBoxId = -1;
        gPokemonStorageSystemPtr->releaseBoxPos = -1;
    }
    else
    {
        if (sCursorArea == CURSOR_AREA_IN_PARTY)
        {
            gPokemonStorageSystemPtr->tempMon = gPlayerParty[sCursorPosition];
            gPokemonStorageSystemPtr->releaseBoxId = TOTAL_BOXES_COUNT;
        }
        else
        {
            BoxMonToMon(gPokemonStorage.boxes[gPokemonStorage.currentBox] + sCursorPosition, &gPokemonStorageSystemPtr->tempMon);
            gPokemonStorageSystemPtr->releaseBoxId = gPokemonStorage.currentBox;
        }
        gPokemonStorageSystemPtr->releaseBoxPos = sCursorPosition;
    }
    gPokemonStorageSystemPtr->restrictedReleaseSurf = 0;
    gPokemonStorageSystemPtr->restrictedReleaseDive = 0;
    gPokemonStorageSystemPtr->restrictedMoveList[0] = MOVE_SURF;
    gPokemonStorageSystemPtr->restrictedMoveList[1] = MOVE_DIVE;
    gPokemonStorageSystemPtr->restrictedMoveList[2] = MOVES_COUNT;
    knownMoves = GetMonData(&gPokemonStorageSystemPtr->tempMon, MON_DATA_KNOWN_MOVES, (u8 *)gPokemonStorageSystemPtr->restrictedMoveList);
    gPokemonStorageSystemPtr->restrictedReleaseSurf = knownMoves & 1;
    gPokemonStorageSystemPtr->restrictedReleaseDive = (knownMoves >> 1) & 1;
    if (gPokemonStorageSystemPtr->restrictedReleaseSurf || gPokemonStorageSystemPtr->restrictedReleaseDive)
        gPokemonStorageSystemPtr->releaseStatusResolved = FALSE;
    else
    {
        gPokemonStorageSystemPtr->releaseStatusResolved = TRUE;
        gPokemonStorageSystemPtr->canReleaseMon = TRUE;
    }
    gPokemonStorageSystemPtr->releaseCheckState = 0;
}

s8 RunCanReleaseMon(void)
{
    u16 i;
    u16 knownMoves;

    if (gPokemonStorageSystemPtr->releaseStatusResolved)
        return gPokemonStorageSystemPtr->canReleaseMon;
    switch (gPokemonStorageSystemPtr->releaseCheckState)
    {
    case 0:
        // Check party for other Pokémon that know any restricted
        // moves the release Pokémon knows
        for (i = 0; i < PARTY_SIZE; i++)
        {
            // Make sure party Pokémon isn't the one we're releasing first
            if (gPokemonStorageSystemPtr->releaseBoxId != TOTAL_BOXES_COUNT || gPokemonStorageSystemPtr->releaseBoxPos != i)
            {
                knownMoves = GetMonData(&gPlayerParty[i], MON_DATA_KNOWN_MOVES, (u8 *)gPokemonStorageSystemPtr->restrictedMoveList);
                if (knownMoves & 1)
                    gPokemonStorageSystemPtr->restrictedReleaseSurf = 0;
                if (knownMoves & 2)
                    gPokemonStorageSystemPtr->restrictedReleaseDive = 0;
            }
        }
        if (gPokemonStorageSystemPtr->restrictedReleaseSurf == 0 && gPokemonStorageSystemPtr->restrictedReleaseDive == 0)
        {
            // No restricted moves on release Pokémon that
            // aren't resolved by the party, it can be released.
            gPokemonStorageSystemPtr->releaseStatusResolved = TRUE;
            gPokemonStorageSystemPtr->canReleaseMon = TRUE;
        }
        else
        {
            // Release Pokémon has restricted moves not resolved by the party.
            // Continue and check the PC next
            gPokemonStorageSystemPtr->releaseCheckBoxId = 0;
            gPokemonStorageSystemPtr->releaseCheckBoxPos = 0;
            gPokemonStorageSystemPtr->releaseCheckState++;
        }
        break;
    case 1:
        // Check PC for other Pokémon that know any restricted
        // moves the release Pokémon knows, up to five slots per call.
        for (i = 0; i < 5; i++)
        {
            knownMoves = GetBoxMonData(gPokemonStorage.boxes[gPokemonStorageSystemPtr->releaseCheckBoxId] + gPokemonStorageSystemPtr->releaseCheckBoxPos, MON_DATA_KNOWN_MOVES, (u8 *)gPokemonStorageSystemPtr->restrictedMoveList);
            if (knownMoves && (gPokemonStorageSystemPtr->releaseBoxId != gPokemonStorageSystemPtr->releaseCheckBoxId || gPokemonStorageSystemPtr->releaseBoxPos != gPokemonStorageSystemPtr->releaseCheckBoxPos))
            {
                if (knownMoves & 1)
                    gPokemonStorageSystemPtr->restrictedReleaseSurf = 0;
                if (knownMoves & 2)
                    gPokemonStorageSystemPtr->restrictedReleaseDive = 0;
            }
            if (++gPokemonStorageSystemPtr->releaseCheckBoxPos >= IN_BOX_COUNT)
            {
                gPokemonStorageSystemPtr->releaseCheckBoxPos = 0;
                if (++gPokemonStorageSystemPtr->releaseCheckBoxId >= TOTAL_BOXES_COUNT)
                {
                    gPokemonStorageSystemPtr->releaseStatusResolved = TRUE;
                    gPokemonStorageSystemPtr->canReleaseMon = FALSE;
                    break;
                }
            }
        }
        if (gPokemonStorageSystemPtr->restrictedReleaseSurf == 0 && gPokemonStorageSystemPtr->restrictedReleaseDive == 0)
        {
            gPokemonStorageSystemPtr->releaseStatusResolved = TRUE;
            gPokemonStorageSystemPtr->canReleaseMon = TRUE;
        }
        break;
    }

    return -1;
}

void SaveMovingMon(void)
{
    if (sIsMonBeingMoved)
        sSavedMovingMon = gPokemonStorageSystemPtr->movingMon;
}

void LoadSavedMovingMon(void)
{
    if (sIsMonBeingMoved)
    {
        // If it came from the party load a struct Pokemon,
        // otherwise load a BoxPokemon
        if (sMovingMonOrigBoxId == TOTAL_BOXES_COUNT)
            gPokemonStorageSystemPtr->movingMon = sSavedMovingMon;
        else
            gPokemonStorageSystemPtr->movingMon.box = sSavedMovingMon.box;
    }
}

void InitSummaryScreenData(void)
{
    if (sIsMonBeingMoved)
    {
        SaveMovingMon();
        gPokemonStorageSystemPtr->summaryMon.mon = &sSavedMovingMon;
        gPokemonStorageSystemPtr->summaryStartPos = 0;
        gPokemonStorageSystemPtr->summaryMaxPos = 0;
        gPokemonStorageSystemPtr->summaryScreenMode = SUMMARY_MODE_NORMAL;
    }
    else if (sCursorArea == CURSOR_AREA_IN_PARTY)
    {
        gPokemonStorageSystemPtr->summaryMon.mon = gPlayerParty;
        gPokemonStorageSystemPtr->summaryStartPos = sCursorPosition;
        gPokemonStorageSystemPtr->summaryMaxPos = CountPartyMons() - 1;
        gPokemonStorageSystemPtr->summaryScreenMode = SUMMARY_MODE_NORMAL;
    }
    else
    {
        gPokemonStorageSystemPtr->summaryMon.box = gPokemonStorage.boxes[gPokemonStorage.currentBox];
        gPokemonStorageSystemPtr->summaryStartPos = sCursorPosition;
        gPokemonStorageSystemPtr->summaryMaxPos = IN_BOX_COUNT - 1;
        gPokemonStorageSystemPtr->summaryScreenMode = SUMMARY_MODE_BOX;
    }
}

void SetSelectionAfterSummaryScreen(void)
{
    if (sIsMonBeingMoved)
        LoadSavedMovingMon();
    else
        sCursorPosition = sMonSummaryScreen.curMonIndex;
}

s16 CompactPartySlots(void)
{
    s16 retVal = -1;
    u16 i, last;

    for (i = 0, last = 0; i < PARTY_SIZE; i++)
    {
        u16 species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES);
        if (species != SPECIES_NONE)
        {
            if (i != last)
                gPlayerParty[last] = gPlayerParty[i];
            last++;
        }
        else if (retVal == -1)
        {
            retVal = i;
        }
    }
    for (; last < PARTY_SIZE; last++)
        ZeroMonData(&gPlayerParty[last]);

    return retVal;
}

void SetPokeStorageMonMarkings(u8 markings)
{
    gPokemonStorageSystemPtr->displayMonMarkings = markings;
    if (sIsMonBeingMoved)
        SetMonData(&gPokemonStorageSystemPtr->movingMon, MON_DATA_MARKINGS, &markings);
    else
    {
        if (sCursorArea == CURSOR_AREA_IN_PARTY)
            SetMonData(gPlayerParty + sCursorPosition, MON_DATA_MARKINGS, &markings);
        if (sCursorArea == CURSOR_AREA_IN_BOX)
            SetBoxMonData(gPokemonStorage.boxes[StorageGetCurrentBox()] + sCursorPosition, MON_DATA_MARKINGS, &markings);
    }
}

bool8 IsRemovingLastPartyMon(void)
{
    if (sCursorArea == CURSOR_AREA_IN_PARTY && !sIsMonBeingMoved && CountPartyAliveNonEggMonsExcept(sCursorPosition) == 0)
        return TRUE;
    else
        return FALSE;
}

bool8 CanShiftMon(void)
{
    if (sIsMonBeingMoved)
    {
        if (sCursorArea == CURSOR_AREA_IN_PARTY && CountPartyAliveNonEggMonsExcept(sCursorPosition) == 0)
        {
            if (gPokemonStorageSystemPtr->displayMonIsEgg || GetMonData(&gPokemonStorageSystemPtr->movingMon, MON_DATA_HP) == 0)
                return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

bool8 IsMonBeingMoved(void)
{
    return sIsMonBeingMoved;
}

static bool8 IsCursorOnBoxTitle(void)
{
    return (sCursorArea == CURSOR_AREA_BOX_TITLE);
}

bool8 IsCursorOnCloseBox(void)
{
    return (sCursorArea == CURSOR_AREA_BUTTONS && sCursorPosition == 1);
}

static void TryRefreshDisplayMon(void)
{
    // If a Pokémon is currently being moved, don't start
    // mosaic or update display. Keep displaying the
    // currently held Pokémon.
    gPokemonStorageSystemPtr->setMosaic = (sIsMonBeingMoved == FALSE);
    if (!sIsMonBeingMoved)
    {
        // Update display Pokémon
        switch (sCursorArea)
        {
        case CURSOR_AREA_IN_PARTY:
            if (sCursorPosition < PARTY_SIZE)
            {
                SetDisplayMonData(&gPlayerParty[sCursorPosition], MODE_PARTY);
                break;
            }
            // fallthrough
        case CURSOR_AREA_BUTTONS:
        case CURSOR_AREA_BOX_TITLE:
            SetDisplayMonData(NULL, MODE_MOVE);
            break;
        case CURSOR_AREA_IN_BOX:
            SetDisplayMonData(gPokemonStorage.boxes[StorageGetCurrentBox()] + sCursorPosition, MODE_BOX);
            break;
        }
    }
}

static void ReshowDisplayMon(void)
{
    if (sIsMonBeingMoved)
        SetDisplayMonData(&sSavedMovingMon, MODE_PARTY);
    else
        TryRefreshDisplayMon();
}

static void SetDisplayMonData(void *pokemon, u8 mode)
{
    u8 *txtPtr;
    u16 gender = MON_MALE;
    gPokemonStorageSystemPtr->displayMonItemId = ITEM_NONE;
    if (mode == MODE_PARTY)
    {
        struct Pokemon *mon = (struct Pokemon *)pokemon;
        gPokemonStorageSystemPtr->displayMonSpecies = GetMonData(pokemon, MON_DATA_SPECIES_OR_EGG);
        if (gPokemonStorageSystemPtr->displayMonSpecies != SPECIES_NONE)
        {
            gPokemonStorageSystemPtr->displayMonIsEgg = GetMonData(mon, MON_DATA_IS_EGG);
            GetMonData(mon, MON_DATA_NICKNAME, gPokemonStorageSystemPtr->displayMonName);
            StringGet_Nickname(gPokemonStorageSystemPtr->displayMonName);
            gPokemonStorageSystemPtr->displayMonLevel = GetMonData(mon, MON_DATA_LEVEL);
            gPokemonStorageSystemPtr->displayMonMarkings = GetMonData(mon, MON_DATA_MARKINGS);
            gPokemonStorageSystemPtr->displayMonPersonality = GetMonData(mon, MON_DATA_PERSONALITY);
            gPokemonStorageSystemPtr->displayMonPalette = GetMonFrontSpritePal(mon);
            gender = GetMonGender(mon);
            gPokemonStorageSystemPtr->displayMonItemId = GetMonData(mon, MON_DATA_HELD_ITEM);
        }
    }
    else if (mode == MODE_BOX)
    {
        struct BoxPokemon *boxMon = (struct BoxPokemon *)pokemon;
        gPokemonStorageSystemPtr->displayMonSpecies = GetBoxMonData(pokemon, MON_DATA_SPECIES_OR_EGG);
        if (gPokemonStorageSystemPtr->displayMonSpecies != SPECIES_NONE)
        {
            u32 otId = GetBoxMonData(boxMon, MON_DATA_OT_ID);
            gPokemonStorageSystemPtr->displayMonIsEgg = GetBoxMonData(boxMon, MON_DATA_IS_EGG);
            GetBoxMonData(boxMon, MON_DATA_NICKNAME, gPokemonStorageSystemPtr->displayMonName);
            StringGet_Nickname(gPokemonStorageSystemPtr->displayMonName);
            gPokemonStorageSystemPtr->displayMonLevel = GetLevelFromBoxMonExp(boxMon);
            gPokemonStorageSystemPtr->displayMonMarkings = GetBoxMonData(boxMon, MON_DATA_MARKINGS);
            gPokemonStorageSystemPtr->displayMonPersonality = GetBoxMonData(boxMon, MON_DATA_PERSONALITY);
            gPokemonStorageSystemPtr->displayMonPalette = GetMonSpritePalFromSpeciesAndPersonality(gPokemonStorageSystemPtr->displayMonSpecies, otId, gPokemonStorageSystemPtr->displayMonPersonality);
            gender = GetGenderFromSpeciesAndPersonality(gPokemonStorageSystemPtr->displayMonSpecies, gPokemonStorageSystemPtr->displayMonPersonality);
            gPokemonStorageSystemPtr->displayMonItemId = GetBoxMonData(boxMon, MON_DATA_HELD_ITEM);
        }
    }
    else
    {
        gPokemonStorageSystemPtr->displayMonSpecies = SPECIES_NONE;
    }
    if (gPokemonStorageSystemPtr->displayMonSpecies == SPECIES_NONE)
    {
        gPokemonStorageSystemPtr->displayMonName[0] = EOS;
        gPokemonStorageSystemPtr->displayMonNameText[0] = EOS;
        gPokemonStorageSystemPtr->displayMonSpeciesName[0] = EOS;
        gPokemonStorageSystemPtr->displayMonGenderLvlText[0] = EOS;
        gPokemonStorageSystemPtr->displayMonItemName[0] = EOS;
    }
    else if (gPokemonStorageSystemPtr->displayMonIsEgg)
    {
        txtPtr = gPokemonStorageSystemPtr->displayMonNameText;
        txtPtr[0] = EXT_CTRL_CODE_BEGIN;
        txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
        txtPtr[2] = TEXT_COLOR_WHITE2;
        txtPtr[3] = TEXT_COLOR_TRANSPARENT;
        txtPtr[4] = TEXT_COLOR_DARK_GRAY;
        txtPtr = gPokemonStorageSystemPtr->displayMonNameText + 5;
        txtPtr = StringCopy(txtPtr, gPokemonStorageSystemPtr->displayMonName);
        gPokemonStorageSystemPtr->displayMonSpeciesName[0] = EOS;
        gPokemonStorageSystemPtr->displayMonGenderLvlText[0] = EOS;
        gPokemonStorageSystemPtr->displayMonItemName[0] = EOS;
    }
    else
    {
        if (gPokemonStorageSystemPtr->displayMonSpecies == SPECIES_NIDORAN_M || gPokemonStorageSystemPtr->displayMonSpecies == SPECIES_NIDORAN_F)
            gender = MON_GENDERLESS;
        txtPtr = gPokemonStorageSystemPtr->displayMonNameText;
        txtPtr[0] = EXT_CTRL_CODE_BEGIN;
        txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
        txtPtr[2] = TEXT_COLOR_WHITE2;
        txtPtr[3] = TEXT_COLOR_TRANSPARENT;
        txtPtr[4] = TEXT_COLOR_DARK_GRAY;
        txtPtr = gPokemonStorageSystemPtr->displayMonNameText + 5;
        txtPtr = StringCopy(txtPtr, gPokemonStorageSystemPtr->displayMonName);
        txtPtr = gPokemonStorageSystemPtr->displayMonSpeciesName;
        txtPtr[0] = EXT_CTRL_CODE_BEGIN;
        txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
        txtPtr[2] = TEXT_COLOR_WHITE2;
        txtPtr[3] = TEXT_COLOR_TRANSPARENT;
        txtPtr[4] = TEXT_COLOR_DARK_GRAY;
        txtPtr[5] = EXT_CTRL_CODE_BEGIN;
        txtPtr[6] = EXT_CTRL_CODE_CLEAR_TO;
        txtPtr[7] = 7;
        txtPtr[8] = CHAR_SLASH;
        txtPtr = gPokemonStorageSystemPtr->displayMonSpeciesName + 9;
        txtPtr = StringCopy(txtPtr, gSpeciesNames[gPokemonStorageSystemPtr->displayMonSpecies]);
        txtPtr[0] = EXT_CTRL_CODE_BEGIN;
        txtPtr[1] = EXT_CTRL_CODE_CLEAR_TO;
        txtPtr[2] = 0x50;
        txtPtr[3] = EOS;
        txtPtr = gPokemonStorageSystemPtr->displayMonGenderLvlText;
        txtPtr[0] = EXT_CTRL_CODE_BEGIN;
        txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
        txtPtr[2] = TEXT_COLOR_WHITE2;
        txtPtr[3] = TEXT_COLOR_TRANSPARENT;
        txtPtr[4] = TEXT_COLOR_DARK_GRAY;
        txtPtr[5] = EXT_CTRL_CODE_BEGIN;
        txtPtr[6] = EXT_CTRL_CODE_CLEAR_TO;
        txtPtr[7] = 8;
        txtPtr = gPokemonStorageSystemPtr->displayMonGenderLvlText + 8;
        txtPtr[0] = CHAR_LV;
        txtPtr = gPokemonStorageSystemPtr->displayMonGenderLvlText + 9;
        txtPtr = AlignInt1InMenuWindow(txtPtr, gPokemonStorageSystemPtr->displayMonLevel, 0x22, STR_CONV_MODE_RIGHT_ALIGN);
        txtPtr[0] = EXT_CTRL_CODE_BEGIN;
        txtPtr[1] = EXT_CTRL_CODE_CLEAR;
        txtPtr[2] = 8;
        txtPtr += 3;
        switch (gender)
        {
        case MON_MALE:
            txtPtr[0] = EXT_CTRL_CODE_BEGIN;
            txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
            txtPtr[2] = TEXT_COLOR_BLUE;
            txtPtr[3] = TEXT_COLOR_TRANSPARENT;
            txtPtr[4] = TEXT_COLOR_YELLOW;
            txtPtr[5] = CHAR_MALE;
            txtPtr += 6;
            break;
        case MON_FEMALE:
            txtPtr[0] = EXT_CTRL_CODE_BEGIN;
            txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
            txtPtr[2] = TEXT_COLOR_CYAN;
            txtPtr[3] = TEXT_COLOR_TRANSPARENT;
            txtPtr[4] = TEXT_COLOR_MAGENTA;
            txtPtr[5] = CHAR_FEMALE;
            txtPtr += 6;
            break;
        }
        txtPtr[0] = EOS;
        txtPtr = gPokemonStorageSystemPtr->displayMonItemName;
        if (gPokemonStorageSystemPtr->displayMonItemId)
        {
            txtPtr[0] = EXT_CTRL_CODE_BEGIN;
            txtPtr[1] = EXT_CTRL_CODE_COLOR_HIGHLIGHT_SHADOW;
            txtPtr[2] = TEXT_COLOR_WHITE2;
            txtPtr[3] = TEXT_COLOR_TRANSPARENT;
            txtPtr[4] = TEXT_COLOR_DARK_GRAY;
            txtPtr = gPokemonStorageSystemPtr->displayMonItemName + 5;
            txtPtr[0] = EXT_CTRL_CODE_BEGIN;
            txtPtr[1] = EXT_CTRL_CODE_FONT;
            txtPtr[2] = 0x04;
            txtPtr = gPokemonStorageSystemPtr->displayMonItemName + 8;
            txtPtr = StringCopy(txtPtr, GetItemName(gPokemonStorageSystemPtr->displayMonItemId));
            txtPtr[0] = EXT_CTRL_CODE_BEGIN;
            txtPtr[1] = EXT_CTRL_CODE_RESET_FONT;
            txtPtr += 2;
        }
        txtPtr[0] = EOS;
    }
}

//------------------------------------------------------------------------------
//  SECTION: Input handlers
//
//  The functions below process context-dependent input
//------------------------------------------------------------------------------


static u8 InBoxInput_Normal(void)
{
    u8 retVal;
    s8 cursorArea = sCursorArea;
    s8 cursorPosition = sCursorPosition;

    do
    {
        gPokemonStorageSystemPtr->cursorVerticalWrap = 0;
        gPokemonStorageSystemPtr->cursorHorizontalWrap = 0;
        gPokemonStorageSystemPtr->cursorFlipTimer = 0;

        if (JOY_REPEAT(DPAD_UP))
        {
            retVal = INPUT_MOVE_CURSOR;
            if (sCursorPosition >= IN_BOX_COLUMNS)
            {
                cursorPosition -= IN_BOX_COLUMNS;
            }
            else
            {
                cursorArea = CURSOR_AREA_BOX_TITLE;
                cursorPosition = 0;
            }
            break;
        }
        if (JOY_REPEAT(DPAD_DOWN))
        {
            retVal = INPUT_MOVE_CURSOR;
            cursorPosition += IN_BOX_COLUMNS;
            if (cursorPosition >= IN_BOX_COUNT)
            {
                cursorArea = CURSOR_AREA_BUTTONS;
                cursorPosition -= IN_BOX_COUNT;
                cursorPosition /= 3;
                gPokemonStorageSystemPtr->cursorVerticalWrap = 1;
                gPokemonStorageSystemPtr->cursorFlipTimer = 1;
            }
            break;
        }
        if (JOY_REPEAT(DPAD_LEFT))
        {
            retVal = INPUT_MOVE_CURSOR;
            if (sCursorPosition % IN_BOX_COLUMNS)
                cursorPosition--;
            else
            {
                gPokemonStorageSystemPtr->cursorHorizontalWrap = -1;
                cursorPosition += (IN_BOX_COLUMNS - 1);
            }
            break;
        }
        if (JOY_REPEAT(DPAD_RIGHT))
        {
            retVal = INPUT_MOVE_CURSOR;
            if ((sCursorPosition + 1) % IN_BOX_COLUMNS)
                cursorPosition++;
            else
            {
                gPokemonStorageSystemPtr->cursorHorizontalWrap = 1;
                cursorPosition -= (IN_BOX_COLUMNS - 1);
            }
            break;
        }
        if (JOY_NEW(START_BUTTON))
        {
            retVal = INPUT_MOVE_CURSOR;
            cursorArea = CURSOR_AREA_BOX_TITLE;
            cursorPosition = 0;
            break;
        }
        if ((JOY_NEW(A_BUTTON)) && SetMenuTexts_Mon())
        {
            if (sAutoActionOn == FALSE)
                return INPUT_IN_MENU;
            switch (GetMenuItemTextId(0))
            {
            case MENU_STORE:
                return INPUT_DEPOSIT;
            case MENU_WITHDRAW:
                return INPUT_WITHDRAW;
            case MENU_MOVE:
                return INPUT_MOVE_MON;
            case MENU_SHIFT:
                return INPUT_SHIFT_MON;
            case MENU_PLACE:
                return INPUT_PLACE_MON;
            }
        }

        if (JOY_NEW(B_BUTTON))
            return INPUT_PRESSED_B;
        if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
        {
            if (JOY_HELD(L_BUTTON))
                return INPUT_SCROLL_LEFT;
            if (JOY_HELD(R_BUTTON))
                return INPUT_SCROLL_RIGHT;
        }

        if (JOY_NEW(SELECT_BUTTON))
        {
            ToggleCursorAutoAction();
            return INPUT_NONE;
        }

        retVal = INPUT_NONE;

    } while (0);

    if (retVal)
        SetCursorPosition(cursorArea, cursorPosition);

    return retVal;
}

static u8 HandleInput_InParty(void)
{
    u8 retVal;
    bool8 gotoBox;
    s8 cursorArea;
    s8 cursorPosition;

    do
    {
        cursorArea = sCursorArea;
        cursorPosition = sCursorPosition;
        gPokemonStorageSystemPtr->cursorHorizontalWrap = 0;
        gPokemonStorageSystemPtr->cursorVerticalWrap = 0;
        gPokemonStorageSystemPtr->cursorFlipTimer = 0;
        gotoBox = FALSE;
        retVal = INPUT_NONE;

        if (JOY_REPEAT(DPAD_UP))
        {
            if (--cursorPosition < 0)
                cursorPosition = PARTY_SIZE;
            if (cursorPosition != sCursorPosition)
                retVal = INPUT_MOVE_CURSOR;
            break;
        }

        if (JOY_REPEAT(DPAD_DOWN))
        {
            if (++cursorPosition > PARTY_SIZE)
                cursorPosition = 0;
            if (cursorPosition != sCursorPosition)
                retVal = INPUT_MOVE_CURSOR;
            break;
        }

        if (JOY_REPEAT(DPAD_LEFT) && sCursorPosition != 0)
        {
            retVal = INPUT_MOVE_CURSOR;
            gPokemonStorageSystemPtr->cursorPrevHorizPos = sCursorPosition;
            cursorPosition = 0;
            break;
        }

        if (JOY_REPEAT(DPAD_RIGHT))
        {
            if (sCursorPosition == 0)
            {
                retVal = INPUT_MOVE_CURSOR;
                cursorPosition = gPokemonStorageSystemPtr->cursorPrevHorizPos;
            }
            else
            {
                retVal = INPUT_HIDE_PARTY;
                cursorArea = CURSOR_AREA_IN_BOX;
                cursorPosition = 0;
            }
            break;
        }

        if (JOY_NEW(A_BUTTON))
        {
            if (sCursorPosition == PARTY_SIZE)
            {
                if (gPokemonStorageSystemPtr->boxOption == OPTION_DEPOSIT)
                    return INPUT_CLOSE_BOX;

                gotoBox = TRUE;
            }
            else if (SetMenuTexts_Mon())
            {
                if (!sAutoActionOn)
                    return INPUT_IN_MENU;

                switch (GetMenuItemTextId(0))
                {
                case MENU_STORE:
                    return INPUT_DEPOSIT;
                case MENU_WITHDRAW:
                    return INPUT_WITHDRAW;
                case MENU_MOVE:
                    return INPUT_MOVE_MON;
                case MENU_SHIFT:
                    return INPUT_SHIFT_MON;
                case MENU_PLACE:
                    return INPUT_PLACE_MON;
                }
            }
        }

        if (JOY_NEW(B_BUTTON))
        {
            if (gPokemonStorageSystemPtr->boxOption == OPTION_DEPOSIT)
                return INPUT_PRESSED_B;

            gotoBox = TRUE;
        }

        if (gotoBox)
        {
            retVal = INPUT_HIDE_PARTY;
            cursorArea = CURSOR_AREA_IN_BOX;
            cursorPosition = 0;
            break;
        }

        if (JOY_NEW(SELECT_BUTTON))
        {
            ToggleCursorAutoAction();
            return INPUT_NONE;
        }

    } while (0);

    if (retVal != INPUT_NONE)
    {
        SetCursorPosition(cursorArea, cursorPosition);
    }

    return retVal;
}

static u8 HandleInput_OnBox(void)
{
    u8 retVal;
    s8 cursorArea;
    s8 cursorPosition;

    do
    {
        gPokemonStorageSystemPtr->cursorHorizontalWrap = 0;
        gPokemonStorageSystemPtr->cursorVerticalWrap = 0;
        gPokemonStorageSystemPtr->cursorFlipTimer = 0;

        if (JOY_REPEAT(DPAD_UP))
        {
            retVal = INPUT_MOVE_CURSOR;
            cursorArea = CURSOR_AREA_BUTTONS;
            cursorPosition = 0;
            gPokemonStorageSystemPtr->cursorFlipTimer = 1;
            break;
        }
        else if (JOY_REPEAT(DPAD_DOWN))
        {
            retVal = INPUT_MOVE_CURSOR;
            cursorArea = CURSOR_AREA_IN_BOX;
            cursorPosition = 2;
            break;
        }

        if (JOY_HELD(DPAD_LEFT))
            return INPUT_SCROLL_LEFT;
        if (JOY_HELD(DPAD_RIGHT))
            return INPUT_SCROLL_RIGHT;

        if (gSaveBlock2.optionsButtonMode == OPTIONS_BUTTON_MODE_LR)
        {
            if (JOY_HELD(L_BUTTON))
                return INPUT_SCROLL_LEFT;
            if (JOY_HELD(R_BUTTON))
                return INPUT_SCROLL_RIGHT;
        }

        if (JOY_NEW(A_BUTTON))
        {
            AnimateBoxScrollArrows(FALSE);
            AddBoxOptionsMenu();
            return INPUT_BOX_OPTIONS;
        }

        if (JOY_NEW(B_BUTTON))
            return INPUT_PRESSED_B;

        if (JOY_NEW(SELECT_BUTTON))
        {
            ToggleCursorAutoAction();
            return INPUT_NONE;
        }

        retVal = INPUT_NONE;

    } while (0);

    if (retVal != INPUT_NONE)
    {
        if (cursorArea != CURSOR_AREA_BOX_TITLE)
            AnimateBoxScrollArrows(FALSE);
        SetCursorPosition(cursorArea, cursorPosition);
    }

    return retVal;
}

static u8 HandleInput_OnButtons(void)
{
    u8 retVal;
    s8 cursorArea;
    s8 cursorPosition;

    do
    {
        cursorArea = sCursorArea;
        cursorPosition = sCursorPosition;
        gPokemonStorageSystemPtr->cursorHorizontalWrap = 0;
        gPokemonStorageSystemPtr->cursorVerticalWrap = 0;
        gPokemonStorageSystemPtr->cursorFlipTimer = 0;

        if (JOY_REPEAT(DPAD_UP))
        {
            retVal = INPUT_MOVE_CURSOR;
            cursorArea = CURSOR_AREA_IN_BOX;
            gPokemonStorageSystemPtr->cursorVerticalWrap = -1;
            if (sCursorPosition == 0)
                cursorPosition = IN_BOX_COUNT - IN_BOX_COLUMNS;
            else
                cursorPosition = IN_BOX_COUNT - 1;
            gPokemonStorageSystemPtr->cursorFlipTimer = 1;
            break;
        }

        if (JOY_REPEAT(DPAD_DOWN | START_BUTTON))
        {
            retVal = INPUT_MOVE_CURSOR;
            cursorArea = CURSOR_AREA_BOX_TITLE;
            cursorPosition = 0;
            gPokemonStorageSystemPtr->cursorFlipTimer = 1;
            break;
        }

        if (JOY_REPEAT(DPAD_LEFT))
        {
            retVal = INPUT_MOVE_CURSOR;
            if (--cursorPosition < 0)
            {
                gPokemonStorageSystemPtr->cursorHorizontalWrap = -1;
                cursorPosition = 1;
            }
            break;
        }

        if (JOY_REPEAT(DPAD_RIGHT))
        {
            retVal = INPUT_MOVE_CURSOR;
            if (++cursorPosition > 1)
            {
                gPokemonStorageSystemPtr->cursorHorizontalWrap = 1;
                cursorPosition = 0;
            }
            break;
        }

        if (JOY_NEW(A_BUTTON))
            return (cursorPosition == 0) ? INPUT_SHOW_PARTY : INPUT_CLOSE_BOX;

        if (JOY_NEW(B_BUTTON))
            return INPUT_PRESSED_B;

        if (JOY_NEW(SELECT_BUTTON))
        {
            ToggleCursorAutoAction();
            return INPUT_NONE;
        }

        retVal = INPUT_NONE;
    } while (0);

    if (retVal != INPUT_NONE)
        SetCursorPosition(cursorArea, cursorPosition);

    return retVal;
}

u8 HandleInput(void)
{
    static const struct PokemonStorageSystemFunc inputFuncs[] =
    {
        {InBoxInput_Normal,     CURSOR_AREA_IN_BOX},
        {HandleInput_InParty,   CURSOR_AREA_IN_PARTY},
        {HandleInput_OnBox,     CURSOR_AREA_BOX_TITLE},
        {HandleInput_OnButtons, CURSOR_AREA_BUTTONS},
        {}
    };

    u16 i = 0;
    while (inputFuncs[i].func != NULL)
    {
        if (inputFuncs[i].area == sCursorArea)
            return inputFuncs[i].func();
        i++;
    }

    return INPUT_NONE;
}

static void AddBoxOptionsMenu(void)
{
    InitPokeStorageMenu();
    SetMenuText(MENU_JUMP);
    SetMenuText(MENU_WALLPAPER);
    SetMenuText(MENU_NAME);
    SetMenuText(MENU_CANCEL);
}

#if DEBUG
u8 Debug_SetSelectionMenuTexts(void)
{
    if (!GetSpeciesAtCursorPosition())
        return FALSE;

    InitPokeStorageMenu();
    SetMenuText(MENU_DEBUG_SET);
    SetMenuText(MENU_SUMMARY);
    return TRUE;
}
#endif

static bool8 SetMenuTexts_Mon(void)
{
    u16 species;

#if DEBUG
    if (gDebugStorageMonSelectionActive)
        return Debug_SetSelectionMenuTexts();
#endif

    InitPokeStorageMenu();
    species = GetSpeciesAtCursorPosition();

    switch (gPokemonStorageSystemPtr->boxOption)
    {
    case OPTION_DEPOSIT:
        if (species != SPECIES_NONE)
            SetMenuText(MENU_STORE);
        else
            return FALSE;
        break;
    case OPTION_WITHDRAW:
        if (species != SPECIES_NONE)
            SetMenuText(MENU_WITHDRAW);
        else
            return FALSE;
        break;
    case OPTION_MOVE_MONS:
        if (sIsMonBeingMoved)
        {
            if (species != SPECIES_NONE)
                SetMenuText(MENU_SHIFT);
            else
                SetMenuText(MENU_PLACE);
        }
        else
        {
            if (species != SPECIES_NONE)
                SetMenuText(MENU_MOVE);
            else
                return FALSE;
        }
        break;
    default:
        return FALSE;
    }

    SetMenuText(MENU_SUMMARY);
    if (gPokemonStorageSystemPtr->boxOption == OPTION_MOVE_MONS)
    {
        if (!sCursorArea)
            SetMenuText(MENU_WITHDRAW);
        else
            SetMenuText(MENU_STORE);
    }

    SetMenuText(MENU_MARK);
    SetMenuText(MENU_RELEASE);
    SetMenuText(MENU_CANCEL);
    return TRUE;
}

//------------------------------------------------------------------------------
//  SECTION: Cursor
//
//  The functions below handle a few of the generic cursor features.
//------------------------------------------------------------------------------


static void SpriteCB_CursorShadow(struct Sprite *sprite)
{
    sprite->x = gPokemonStorageSystemPtr->cursorSprite->x;
    sprite->y = gPokemonStorageSystemPtr->cursorSprite->y + 20;
}

void CopyStorageMonBoxDataAtCursor(struct Pokemon *mon)
{
    if (sCursorArea == CURSOR_AREA_IN_PARTY)
    {
        mon->box = gPlayerParty[sCursorPosition].box;
    }
    else
    {
        u8 boxId = StorageGetCurrentBox();
        mon->box = gPokemonStorage.boxes[boxId][sCursorPosition];
    }
}

static void CreateCursorSprites(void)
{
    u16 x, y;
    u8 spriteId;
    u8 priority, subpriority;
    struct SpriteSheet spriteSheets[] =
    {
        {sHandCursor_Gfx, 0x800, GFXTAG_CURSOR},
        {sHandCursorShadow_Gfx, 0x80, GFXTAG_CURSOR_SHADOW},
        {}
    };

    struct SpritePalette spritePalettes[] =
    {
        {sHandCursorNormal_Pal, PALTAG_STORAGE_CURSOR_NORMAL},
        {sHandCursorAutoAction_Pal, PALTAG_STORAGE_CURSOR_AUTO_ACTION},
        {}
    };

    static const struct OamData sOamData_Cursor =
    {
        .shape = SPRITE_SHAPE(32x32),
        .size = SPRITE_SIZE(32x32),
        .priority = 1,
    };
    static const struct OamData sOamData_CursorShadow =
    {
        .shape = SPRITE_SHAPE(16x16),
        .size = SPRITE_SIZE(16x16),
        .priority = 2,
    };

    static const union AnimCmd sAnim_Cursor_Bouncing[] =
    {
        ANIMCMD_FRAME(0, 30),
        ANIMCMD_FRAME(16, 30),
        ANIMCMD_JUMP(0)
    };
    static const union AnimCmd sAnim_Cursor_Still[] =
    {
        ANIMCMD_FRAME(0, 5),
        ANIMCMD_END
    };
    static const union AnimCmd sAnim_Cursor_Open[] =
    {
        ANIMCMD_FRAME(32, 5),
        ANIMCMD_END
    };
    static const union AnimCmd sAnim_Cursor_Fist[] =
    {
        ANIMCMD_FRAME(48, 5),
        ANIMCMD_END
    };

    static const union AnimCmd *const sAnims_Cursor[] =
    {
        [CURSOR_ANIM_BOUNCE] = sAnim_Cursor_Bouncing,
        [CURSOR_ANIM_STILL]  = sAnim_Cursor_Still,
        [CURSOR_ANIM_OPEN]   = sAnim_Cursor_Open,
        [CURSOR_ANIM_FIST]   = sAnim_Cursor_Fist
    };

    static const struct SpriteTemplate sSpriteTemplate_Cursor =
    {
        .tileTag = GFXTAG_CURSOR,
        .paletteTag = PALTAG_STORAGE_CURSOR_NORMAL,
        .oam = &sOamData_Cursor,
        .anims = sAnims_Cursor,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCallbackDummy,
    };

    static const struct SpriteTemplate sSpriteTemplate_CursorShadow =
    {
        .tileTag = GFXTAG_CURSOR_SHADOW,
        .paletteTag = PALTAG_STORAGE_CURSOR_NORMAL,
        .oam = &sOamData_CursorShadow,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = gDummySpriteAffineAnimTable,
        .callback = SpriteCB_CursorShadow,
    };

    LoadSpriteSheets(spriteSheets);
    LoadSpritePalettes(spritePalettes);
    gPokemonStorageSystemPtr->cursorPalNums[0] = IndexOfSpritePaletteTag(PALTAG_STORAGE_CURSOR_NORMAL); // White hand, normal
    gPokemonStorageSystemPtr->cursorPalNums[1] = IndexOfSpritePaletteTag(PALTAG_STORAGE_CURSOR_AUTO_ACTION); // Yellow hand, when auto-action is on

    GetCursorCoordsByPos(sCursorArea, sCursorPosition, &x, &y);
    spriteId = CreateSprite(&sSpriteTemplate_Cursor, x, y, 6);
    if (spriteId != MAX_SPRITES)
    {
        gPokemonStorageSystemPtr->cursorSprite = &gSprites[spriteId];
        gPokemonStorageSystemPtr->cursorSprite->oam.paletteNum = gPokemonStorageSystemPtr->cursorPalNums[sAutoActionOn];
        if (sIsMonBeingMoved)
            StartSpriteAnim(gPokemonStorageSystemPtr->cursorSprite, CURSOR_ANIM_FIST);
    }
    else
    {
        gPokemonStorageSystemPtr->cursorSprite = NULL;
    }

    if (sCursorArea == CURSOR_AREA_IN_PARTY)
    {
        subpriority = 12;
        priority = 1;
    }
    else
    {
        subpriority = 20;
        priority = 2;
    }

    spriteId = CreateSprite(&sSpriteTemplate_CursorShadow, 0, 0, subpriority);
    if (spriteId != MAX_SPRITES)
    {
        gPokemonStorageSystemPtr->cursorShadowSprite = &gSprites[spriteId];
        gPokemonStorageSystemPtr->cursorShadowSprite->oam.priority = priority;
        if (sCursorArea)
            gPokemonStorageSystemPtr->cursorShadowSprite->invisible = TRUE;
    }
    else
    {
        gPokemonStorageSystemPtr->cursorShadowSprite = NULL;
    }
}

static void ToggleCursorAutoAction(void)
{
    sAutoActionOn = !sAutoActionOn;
    gPokemonStorageSystemPtr->cursorSprite->oam.paletteNum = gPokemonStorageSystemPtr->cursorPalNums[sAutoActionOn];
}

//------------------------------------------------------------------------------
//  SECTION: Menu
//
//  The functions below handle the generic options menu that comes up whenever
//  something in the PC is selected.
//------------------------------------------------------------------------------

void InitPokeStorageMenu(void)
{
    gPokemonStorageSystemPtr->menuItemsCount = 0;
    gPokemonStorageSystemPtr->menuWidth = 0;
}

#if DEBUG
#if DEBUG_FIX
const u8 gText_DebugPokeStorageSet[] = _("SET");
#else
const u8 gText_DebugPokeStorageSet[] = _("セットする");
#endif
#endif

static const u8 *const sMenuTexts[] =
{
    [MENU_CANCEL]     = gPCText_Cancel,
    [MENU_STORE]      = gPCText_Store,
    [MENU_WITHDRAW]   = gPCText_Withdraw,
    [MENU_MOVE]       = gPCText_Move,
    [MENU_SHIFT]      = gPCText_Shift,
    [MENU_PLACE]      = gPCText_Place,
    [MENU_SUMMARY]    = gPCText_Summary,
    [MENU_RELEASE]    = gPCText_Release,
    [MENU_MARK]       = gPCText_Mark,
    [MENU_JUMP]       = gPCText_Jump,
    [MENU_WALLPAPER]  = gPCText_Wallpaper,
    [MENU_NAME]       = gPCText_Name,
    [MENU_SCENERY_1]  = gPCText_Scenery1,
    [MENU_SCENERY_2]  = gPCText_Scenery2,
    [MENU_SCENERY_3]  = gPCText_Scenery3,
    [MENU_ETCETERA]   = gPCText_Etcetera,
    [MENU_FOREST]     = gPCText_Forest,
    [MENU_CITY]       = gPCText_City,
    [MENU_DESERT]     = gPCText_Desert,
    [MENU_SAVANNA]    = gPCText_Savanna,
    [MENU_CRAG]       = gPCText_Crag,
    [MENU_VOLCANO]    = gPCText_Volcano,
    [MENU_SNOW]       = gPCText_Snow,
    [MENU_CAVE]       = gPCText_Cave,
    [MENU_BEACH]      = gPCText_Beach,
    [MENU_SEAFLOOR]   = gPCText_Seafloor,
    [MENU_RIVER]      = gPCText_River,
    [MENU_SKY]        = gPCText_Sky,
    [MENU_POLKADOT]   = gPCText_PolkaDot,
    [MENU_POKECENTER] = gPCText_Pokecenter,
    [MENU_MACHINE]    = gPCText_Machine,
    [MENU_SIMPLE]     = gPCText_Simple,
#if DEBUG
    [MENU_DEBUG_SET] = gText_DebugPokeStorageSet,
#endif
};

void SetMenuText(u8 textId)
{
    u8 width;
    u8 widthInTiles;

    if (gPokemonStorageSystemPtr->menuItemsCount < ARRAY_COUNT(gPokemonStorageSystemPtr->menuItems))
    {
        struct StorageMenu *menu = &gPokemonStorageSystemPtr->menuItems[gPokemonStorageSystemPtr->menuItemsCount];
        menu->text = sMenuTexts[textId];
        menu->textId = textId;
        width = GetStringWidthInMenuWindow(menu->text);
        widthInTiles = (width + (TILE_WIDTH - 1)) / TILE_WIDTH;
        if (widthInTiles > gPokemonStorageSystemPtr->menuWidth)
            gPokemonStorageSystemPtr->menuWidth = widthInTiles;

        gPokemonStorageSystemPtr->menuItemsCount++;
    }
}

static s8 GetMenuItemTextId(u8 menuIdx)
{
    if (menuIdx >= gPokemonStorageSystemPtr->menuItemsCount)
        return -1;
    else
        return gPokemonStorageSystemPtr->menuItems[menuIdx].textId;
}

void AddMenu(void)
{
    gPokemonStorageSystemPtr->menuTop = 14 - gPokemonStorageSystemPtr->menuItemsCount * 2;
    gPokemonStorageSystemPtr->menuLeft = 28 - gPokemonStorageSystemPtr->menuWidth;
    Menu_DrawStdWindowFrame(gPokemonStorageSystemPtr->menuLeft, gPokemonStorageSystemPtr->menuTop, 29, 15);
    PrintMenuActionTextsAtPos(
        gPokemonStorageSystemPtr->menuLeft + 1,
        gPokemonStorageSystemPtr->menuTop + 1,
        gPokemonStorageSystemPtr->menuItemsCount,
        gPokemonStorageSystemPtr->menuItems);
    InitMenu(
        0,
        gPokemonStorageSystemPtr->menuLeft + 1,
        gPokemonStorageSystemPtr->menuTop + 1,
        gPokemonStorageSystemPtr->menuItemsCount,
        0,
        gPokemonStorageSystemPtr->menuWidth);
}

s16 HandleMenuInput(void)
{
    s32 input = MENU_NOTHING_CHOSEN;

    do
    {
        if (!(JOY_NEW(A_BUTTON)))
        {
            if (JOY_NEW(B_BUTTON))
            {
                PlaySE(SE_SELECT);
                input++;
            }

            if (JOY_NEW(DPAD_UP))
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(-1);
            }
            else if (JOY_NEW(DPAD_DOWN))
            {
                PlaySE(SE_SELECT);
                Menu_MoveCursor(1);
            }
        }
        else
        {
            input = Menu_GetCursorPos();
        }

        if (input != MENU_NOTHING_CHOSEN)
        {
            Menu_DestroyCursor();
            Menu_EraseWindowRect(
                gPokemonStorageSystemPtr->menuLeft,
                gPokemonStorageSystemPtr->menuTop,
                29,
                15);
        }
    } while (0);

    if (input >= 0)
    {
        input = gPokemonStorageSystemPtr->menuItems[input].textId;
    }

    return input;
}

//------------------------------------------------------------------------------
//  SECTION: TilemapUtil
//
//  Queue tilemap copies and clears for the storage screen.
//------------------------------------------------------------------------------


void TilemapRectQueue_Init(struct TilemapRectQueue *queue, struct TilemapRectOp *data, u8 max)
{
    sTilemapRectQueue = queue;
    queue->data = data;
    queue->max = max;
    queue->numActive = 0;
}

void TilemapRectQueue_Run(void)
{
    u16 i;

    if (sTilemapRectQueue->numActive)
    {
        for (i = 0; i < sTilemapRectQueue->numActive; i++)
        {
            struct TilemapRectOp *data = &sTilemapRectQueue->data[i];
            data->func(data);
        }

        sTilemapRectQueue->numActive = 0;
    }
}

bool8 TilemapRectQueue_AddCopy(u8 *dest, u16 dLeft, u16 dTop, const u8 *src, u16 sLeft, u16 sTop, u16 width, u16 height)
{
    struct TilemapRectOp *data;

    if (sTilemapRectQueue->numActive >= sTilemapRectQueue->max)
        return FALSE;

    data = &sTilemapRectQueue->data[sTilemapRectQueue->numActive++];
    data->size = width * (int)sizeof(u16);
    data->dest = dest + (dTop * (32 * (int)sizeof(u16))) + (dLeft * (int)sizeof(u16));
    data->src = src + (sTop * (32 * (int)sizeof(u16))) + (sLeft * (int)sizeof(u16));
    data->height = height;
    data->func = TilemapRectQueue_Copy;
    return TRUE;
}

void TilemapRectQueue_Copy(struct TilemapRectOp *data)
{
    u32 i;
    const u8 *src = data->src;
    u8 *dest = data->dest;
    int height = data->height;
    int width = data->size;
    for (i = 0; i < height; i++)
    {
        CpuCopy16(src, dest, width);
        dest += (32 * (int)sizeof(u16));
        src += (32 * (int)sizeof(u16));
    }
}

void CopyTilemapRectFixedWidth(u8 *dest, u16 dLeft, u16 dTop, const u8 *src, u16 sLeft, u16 sTop, u16 width, u16 height)
{
    const u8 *from = src + (sTop * (32 * (int)sizeof(u16))) + (sLeft * (int)sizeof(u16));
    u8 *to = dest + (dTop * (32 * (int)sizeof(u16))) + (dLeft * (int)sizeof(u16));
    u8 *end = dest + (dTop + height) * (32 * (int)sizeof(u16));
    int rowSize = width * (int)sizeof(u16);
    while (to < end)
    {
        CpuCopy16(from, to, rowSize);
        to += (32 * (int)sizeof(u16));
        from += (32 * (int)sizeof(u16));
    }
}

bool8 TilemapRectQueue_AddClear(void *dest, u16 dLeft, u16 dTop, u16 width, u16 height)
{
    struct TilemapRectOp *data;

    if (sTilemapRectQueue->numActive >= sTilemapRectQueue->max)
        return FALSE;

    data = &sTilemapRectQueue->data[sTilemapRectQueue->numActive++];
    data->size = width * (int)sizeof(u16);
    data->dest = dest + ((dTop * 32) + dLeft) * (int)sizeof(u16);
    data->height = height;
    data->func = TilemapRectQueue_Clear;
    return TRUE;
}

static void TilemapRectQueue_Clear(struct TilemapRectOp *data)
{
    u16 i;

    for (i = 0; i < data->height; i++)
    {
        Dma3FillLarge16_(0, data->dest, data->size);
        data->dest += (32 * (int)sizeof(u16));
    }
}
