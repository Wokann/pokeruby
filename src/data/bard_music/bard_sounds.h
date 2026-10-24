#ifndef GUARD_BARD_SOUNDS_TABLE_H
#define GUARD_BARD_SOUNDS_TABLE_H

// Indicates that the previous sound should be held.
#define PREV_BARD_SOUND { .songId = NUM_PHONEME_SONGS }

// Invalid sound, indicates the end of the sounds for the word.
#define NULL_BARD_SOUND { .songId = PHONEME_ID_NONE }

#include "pokemon.h"
#include "trainer.h"
#include "status.h"
#include "battle.h"
#include "greetings.h"
#include "people.h"
#include "voices.h"
#include "speech.h"
#include "endings.h"
#include "feelings.h"
#include "conditions.h"
#include "actions.h"
#include "lifestyle.h"
#include "hobbies.h"
#include "time.h"
#include "misc.h"
#include "adjectives.h"
#include "events.h"
#include "moves.h"
#include "trendysaying.h"
#include "pokemon_2.h"

static const struct BardSoundTemplate (*const sBardSoundTemplatesTable[EC_NUM_GROUPS])[MAX_BARD_SOUNDS_PER_WORD] = {
    [EC_GROUP_POKEMON] = gBardSounds_Pokemon,
    [EC_GROUP_TRAINER] = sBardSoundTemplates_Trainer,
    [EC_GROUP_STATUS] = sBardSoundTemplates_Status,
    [EC_GROUP_BATTLE] = sBardSoundTemplates_Battle,
    [EC_GROUP_GREETINGS] = sBardSoundTemplates_Greetings,
    [EC_GROUP_PEOPLE] = sBardSoundTemplates_People,
    [EC_GROUP_VOICES] = sBardSoundTemplates_Voices,
    [EC_GROUP_SPEECH] = sBardSoundTemplates_Speech,
    [EC_GROUP_ENDINGS] = sBardSoundTemplates_Endings,
    [EC_GROUP_FEELINGS] = sBardSoundTemplates_Feelings,
    [EC_GROUP_CONDITIONS] = sBardSoundTemplates_Conditions,
    [EC_GROUP_ACTIONS] = sBardSoundTemplates_Actions,
    [EC_GROUP_LIFESTYLE] = sBardSoundTemplates_Lifestyle,
    [EC_GROUP_HOBBIES] = sBardSoundTemplates_Hobbies,
    [EC_GROUP_TIME] = sBardSoundTemplates_Time,
    [EC_GROUP_MISC] = sBardSoundTemplates_Misc,
    [EC_GROUP_ADJECTIVES] = sBardSoundTemplates_Adjectives,
    [EC_GROUP_EVENTS] = sBardSoundTemplates_Events,
    [EC_GROUP_MOVE_1] = gBardSounds_Moves1,
    [EC_GROUP_MOVE_2] = gBardSounds_Moves2,
    [EC_GROUP_TRENDY_SAYING] = sBardSoundTemplates_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = gBardSounds_Pokemon2,
};

#endif //GUARD_BARD_SOUNDS_TABLE_H
