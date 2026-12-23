#include "global.h"
#include "braille_puzzles.h"
#include "event_data.h"
#include "event_scripts.h"
#include "field_effect.h"
#include "fldeff.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokemon.h"
#include "script.h"
#include "string_util.h"
#include "task.h"
#include "constants/event_objects.h"
#include "constants/field_effects.h"

// static functions
static void FieldCallback_Strength(void);
static void SetUpPuzzleEffectRegirock(void);
static void StartStrengthFieldEffect(void);

// text
#if DEBUG
void Debug_UseStrength(void)
{
    if (ShouldDoBrailleRegirockEffect())
    {
        gMonMenuSelection = 0;
        gSpecialVar_Result = 0;
        SetUpPuzzleEffectRegirock();
    }
    else if (CheckObjectGraphicsInFrontOfPlayer(OBJ_EVENT_GFX_PUSHABLE_BOULDER) == TRUE)
    {
        gMonMenuSelection = 0;
        gSpecialVar_Result = 0;
        FieldCallback_Strength();
    }
    else
    {
        UnlockPlayerFieldControls();
    }
}
#endif

bool8 SetUpFieldMove_Strength(void)
{
    // In Ruby and Sapphire, Regirock's tomb is opened by using Strength. In Emerald,
    // it is opened by using Rock Smash.
    if (ShouldDoBrailleRegirockEffect())
    {
        gSpecialVar_Result = gMonMenuSelection;
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = SetUpPuzzleEffectRegirock;
    }
    else
    {
        if (CheckObjectGraphicsInFrontOfPlayer(OBJ_EVENT_GFX_PUSHABLE_BOULDER) != TRUE)
            return FALSE;
        gSpecialVar_Result = gMonMenuSelection;
        gFieldCallback = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Strength;
    }

    return TRUE;
}

static void FieldCallback_Strength(void)
{
    gFieldEffectArguments[0] = gMonMenuSelection;
    ScriptContext_SetupScript(EventScript_UseStrength);
}

static void SetUpPuzzleEffectRegirock(void)
{
    gFieldEffectArguments[0] = gMonMenuSelection;
    FieldEffectStart(FLDEFF_USE_STRENGTH);
}

bool8 FldEff_UseStrength(void)
{
    u8 taskId = CreateFieldMoveTask();
    gTasks[taskId].data[8] = (u32)StartStrengthFieldEffect >> 16;
    gTasks[taskId].data[9] = (u32)StartStrengthFieldEffect;
    GetMonNickname(&gPlayerParty[gFieldEffectArguments[0]], gStringVar1);
    return FALSE;
}

static void StartStrengthFieldEffect(void)
{
    if (ShouldDoBrailleRegirockEffect())
    {
        DoBrailleRegirockEffect();
    }
    else
    {
        // Resume EventScript_UseStrength or EventScript_StrengthBoulder after waitstate.
        FieldEffectActiveListRemove(FLDEFF_USE_STRENGTH);
        ScriptContext_Enable();
    }
}
