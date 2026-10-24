#include "global.h"
#include "decoration.h"
#include "decoration_inventory.h"
#include "sprite.h"
#include "task.h"
#include "constants/decorations.h"

#define DECOR_INV(ptr) {.items = ptr, .size = ARRAY_COUNT(ptr)}

struct DecorationInventory const gDecorationInventories[DECORCAT_COUNT] = {
    [DECORCAT_DESK] = DECOR_INV(gSaveBlock1.decorationDesks),
    [DECORCAT_CHAIR] = DECOR_INV(gSaveBlock1.decorationChairs),
    [DECORCAT_PLANT] = DECOR_INV(gSaveBlock1.decorationPlants),
    [DECORCAT_ORNAMENT] = DECOR_INV(gSaveBlock1.decorationOrnaments),
    [DECORCAT_MAT] = DECOR_INV(gSaveBlock1.decorationMats),
    [DECORCAT_POSTER] = DECOR_INV(gSaveBlock1.decorationPosters),
    [DECORCAT_DOLL] = DECOR_INV(gSaveBlock1.decorationDolls),
    [DECORCAT_CUSHION] = DECOR_INV(gSaveBlock1.decorationCushions)
};

static void ClearDecorationInventory(u8 category)
{
    u8 i;
    for (i = 0; i < gDecorationInventories[category].size; i++)
    {
        gDecorationInventories[category].items[i] = DECOR_NONE;
    }
}

void ClearDecorationInventories(void)
{
    u8 category;
    for (category = 0; category < DECORCAT_COUNT; category++)
    {
        ClearDecorationInventory(category);
    }
}

s8 GetFirstEmptyDecorSlot(u8 category)
{
    s8 i;
    for (i = 0; i < (s8)gDecorationInventories[category].size; i++)
    {
        if (gDecorationInventories[category].items[i] == DECOR_NONE)
            return i;
    }

    return -1;
}

bool8 CheckHasDecoration(u8 decorationId)
{
    u8 i;
    u8 category = gDecorations[decorationId].category;
    for (i = 0; i < gDecorationInventories[category].size; i++)
    {
        if (gDecorationInventories[category].items[i] == decorationId)
            return TRUE;
    }

    return FALSE;
}

bool8 DecorationAdd(u8 decorationId)
{
    u8 category;
    s8 slot;
    if (decorationId == DECOR_NONE)
        return FALSE;

    category = gDecorations[decorationId].category;
    slot = GetFirstEmptyDecorSlot(category);
    if (slot == -1)
        return FALSE;

    gDecorationInventories[category].items[slot] = decorationId;
    return TRUE;
}

bool8 DecorationCheckSpace(u8 decorationId)
{
    u8 category;
    if (decorationId == DECOR_NONE)
        return FALSE;

    category = gDecorations[decorationId].category;
    if (GetFirstEmptyDecorSlot(category) == -1)
        return FALSE;

    return TRUE;
}

s8 DecorationRemove(u8 decorationId)
{
    u8 category;
    u8 i = 0;
    if (decorationId == DECOR_NONE)
        return FALSE;

    for (i = 0; i < gDecorationInventories[gDecorations[decorationId].category].size; i++)
    {
        category = gDecorations[decorationId].category;
        if (gDecorationInventories[category].items[i] == decorationId)
        {
            gDecorationInventories[category].items[i] = DECOR_NONE;
            CondenseDecorationsInCategory(category);
            return TRUE;
        }
    }

    return FALSE;
}

void CondenseDecorationsInCategory(u8 category)
{
    u8 i;
    u8 j;
    u8 tmp;
    for (i = 0; i < gDecorationInventories[category].size; i++)
    {
        for (j = i + 1; j < gDecorationInventories[category].size; j++)
        {
            if (gDecorationInventories[category].items[j] != DECOR_NONE && (gDecorationInventories[category].items[i] == DECOR_NONE || gDecorationInventories[category].items[i] > gDecorationInventories[category].items[j]))
            {
                tmp = gDecorationInventories[category].items[i];
                gDecorationInventories[category].items[i] = gDecorationInventories[category].items[j];
                gDecorationInventories[category].items[j] = tmp;
            }
        }
    }
}

u8 GetNumOwnedDecorationsInCategory(u8 category)
{
    u8 i;
    u8 count = 0;
    for (i = 0; i < gDecorationInventories[category].size; i++)
    {
        if (gDecorationInventories[category].items[i] != DECOR_NONE)
            count++;
    }

    return count;
}

u8 GetNumOwnedDecorations(void)
{
    u8 category;
    u8 count = 0;
    for (category = 0; category < DECORCAT_COUNT; category++)
        count += GetNumOwnedDecorationsInCategory(category);

    return count;
}

#if DEBUG
void Debug_GiveAllDecorations(void)
{
    u8 decor;

    for (decor = 0; decor < DECOR_COUNT; decor++)
        DecorationAdd(decor);
}
#endif
