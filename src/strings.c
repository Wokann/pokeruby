#include "global.h"
#include "event_scripts.h"
#include "strings.h"
#include "item_menu.h"

#if GERMAN
#include "data/text/german/strings_1.h"
#elif ITALIAN
#include "data/text/italian/strings_1.h"
#elif FRENCH
#include "data/text/french/strings_1.h"
#elif SPANISH
#include "data/text/spanish/strings_1.h"
#else
#include "data/text/strings_1.h"
#endif

const u8 *const gBagMenu_ReturnToStrings[7] =
{
    [ITEMMENULOCATION_FIELD]               = gText_TheField,
    [ITEMMENULOCATION_BATTLE]              = gText_TheBattle,
    [ITEMMENULOCATION_PARTY]               = gText_ThePokemonList,
    [ITEMMENULOCATION_SHOP]                = gText_TheShop,
    [ITEMMENULOCATION_BERRY_TREE]          = gText_TheField2,
    [ITEMMENULOCATION_BERRY_BLENDER]       = gText_TheField3,
    [ITEMMENULOCATION_ITEMPC]              = gText_ThePC,
};

#if GERMAN
#include "data/text/german/strings_2.h"
#elif ITALIAN
#include "data/text/italian/strings_2.h"
#elif FRENCH
#include "data/text/french/strings_2.h"
#elif SPANISH
#include "data/text/spanish/strings_2.h"
#else
#include "data/text/strings_2.h"
#endif
