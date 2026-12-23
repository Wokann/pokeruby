#include "global.h"
#include "bard_music.h"
#include "easy_chat.h"
#include "constants/easy_chat.h"
#include "constants/songs.h"

// Indicates that the previous sound should be held.
#define PREV_BARD_SOUND { .songId = NUM_PHONEME_SONGS }

// Invalid sound, indicates the end of the sounds for the word.
#define NULL_BARD_SOUND { .songId = PHONEME_ID_NONE }

// The pitch tables below will be indexed using the number of BardSoundTemplates per word, so a table is selected
// that has at least MAX_BARD_SOUNDS_PER_WORD pitch values. Curiously they select pitch tables whose size is +1
// of the maximum number of sounds per word, so the final pitch value (before PITCH_END) isn't used.
// (i.e., 'NUM_BARD_PITCH_TABLES_PER_SIZE * (MAX_BARD_SOUNDS_PER_WORD-1)' would select a sufficiently large table).
#define BASE_PITCH_TABLE_INDEX (NUM_BARD_PITCH_TABLES_PER_SIZE * MAX_BARD_SOUNDS_PER_WORD)

#define PITCH_END 0x1800

static const s16 sPitch1_0[] = { -0x300, PITCH_END };
static const s16 sPitch1_1[] = { 0x0900, PITCH_END };
static const s16 sPitch1_2[] = { 0x0100, PITCH_END };
static const s16 sPitch1_3[] = { 0x0400, PITCH_END };
static const s16 sPitch1_4[] = { 0x0b00, PITCH_END };

static const s16 sPitch2_0[] = { -0x300, -0x100, PITCH_END };
static const s16 sPitch2_1[] = { -0x300, 0x0200, PITCH_END };
static const s16 sPitch2_2[] = { 0x0200, 0x0400, PITCH_END };
static const s16 sPitch2_3[] = { 0x0600, 0x0800, PITCH_END };
static const s16 sPitch2_4[] = { 0x0900, 0x0800, PITCH_END };

static const s16 sPitch3_0[] = { -0x300, -0x100, -0x300, PITCH_END };
static const s16 sPitch3_1[] = { 0x0400, -0x300, 0x0400, PITCH_END };
static const s16 sPitch3_2[] = { 0x0900, 0x0800, 0x0600, PITCH_END };
static const s16 sPitch3_3[] = { 0x0100, 0x0200, 0x0400, PITCH_END };
static const s16 sPitch3_4[] = { 0x0600, 0x1000, 0x0d00, PITCH_END };

static const s16 sPitch4_0[] = { 0x0400, 0x0900, 0x0400, 0x0900, PITCH_END };
static const s16 sPitch4_1[] = { 0x0900, 0x0400, 0x0d00, 0x0400, PITCH_END };
static const s16 sPitch4_2[] = { 0x0100, 0x0200, 0x0400, 0x0600, PITCH_END };
static const s16 sPitch4_3[] = { 0x0800, 0x0600, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch4_4[] = { 0x0f00, 0x0d00, 0x0b00, 0x0a00, PITCH_END };

static const s16 sPitch5_0[] = { -0x300, -0x100, 0x0100, 0x0200, 0x0400, PITCH_END };
static const s16 sPitch5_1[] = { 0x0900, 0x0800, 0x0600, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch5_2[] = { 0x0100, 0x0400, 0x0900, 0x0400, 0x0100, PITCH_END };
static const s16 sPitch5_3[] = { 0x0900, 0x0400, 0x0900, 0x0400, -0x300, PITCH_END };
static const s16 sPitch5_4[] = { 0x0b00, 0x0800, 0x0400, 0x0400, 0x0600, PITCH_END };

static const s16 sPitch6_0[] = { -0x300, -0x100, 0x0100, 0x0200, 0x0400, 0x0600, PITCH_END };
static const s16 sPitch6_1[] = { 0x0800, 0x0600, 0x0400, 0x0200, 0x0100, -0x100, PITCH_END };
static const s16 sPitch6_2[] = { 0x0100, 0x0200, 0x0400, 0x0100, 0x0200, 0x1000, PITCH_END };
static const s16 sPitch6_3[] = { 0x0400, -0x300, 0x0900, 0x0400, 0x0900, 0x0400, PITCH_END };
static const s16 sPitch6_4[] = { 0x0800, 0x0900, 0x0800, 0x0900, 0x0800, 0x0900, PITCH_END };

static const s16 sPitch7_0[] = { 0x0200, 0x0100, 0x0200, 0x0100, 0x0200, 0x0400, 0x0200, PITCH_END };
static const s16 sPitch7_1[] = { 0x0100, 0x0100, -0x100, -0x100, -0x300, 0x0400, -0x300, PITCH_END };
static const s16 sPitch7_2[] = { 0x0800, 0x0900, 0x0b00, 0x0d00, 0x0e00, 0x0d00, 0x0b00, PITCH_END };
static const s16 sPitch7_3[] = { 0x0800, 0x0600, 0x0400, 0x0200, 0x0d00, 0x0b00, 0x0900, PITCH_END };
static const s16 sPitch7_4[] = { 0x0300, 0x0400, 0x0600, 0x0800, 0x0700, 0x0800, 0x0400, PITCH_END };

// In practice only sPitch7_# below are used below.
// BASE_PITCH_TABLE_INDEX is 30 by default, and this table is always indexed with (x + 30), where x is some value 0 - 4
static const s16 *const sPitchTables[NUM_BARD_PITCH_TABLES_PER_SIZE * 7] = {
    sPitch1_0, sPitch1_1, sPitch1_2, sPitch1_3, sPitch1_4,
    sPitch2_0, sPitch2_1, sPitch2_2, sPitch2_3, sPitch2_4,
    sPitch3_0, sPitch3_1, sPitch3_2, sPitch3_3, sPitch3_4,
    sPitch4_0, sPitch4_1, sPitch4_2, sPitch4_3, sPitch4_4,
    sPitch5_0, sPitch5_1, sPitch5_2, sPitch5_3, sPitch5_4,
    sPitch6_0, sPitch6_1, sPitch6_2, sPitch6_3, sPitch6_4,
    sPitch7_0, sPitch7_1, sPitch7_2, sPitch7_3, sPitch7_4
};

// If this fails, CalcWordSounds will likely read out of bounds for sPitchTables.
STATIC_ASSERT(BASE_PITCH_TABLE_INDEX + (NUM_BARD_PITCH_TABLES_PER_SIZE-1) < ARRAY_COUNT(sPitchTables), NotEnoughPitchTablesForBardSounds)

#define PHONEME_LENGTH_OFFSET LANG_VAL(0, 0, 9, 7, 0)

static const int sPhonemeLengths[NUM_PHONEME_SONGS + 1] = {
    [PHONEME_ID(PH_TRAP_BLEND)] = 9 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_TRAP_HELD)] = 22 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_TRAP_SOLO)] = 15 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FACE_BLEND)] = 16 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FACE_HELD)] = 39 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FACE_SOLO)] = 21 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CLOTH_BLEND)] = 9 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CLOTH_HELD)] = 30 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CLOTH_SOLO)] = 24 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_DRESS_BLEND)] = 15 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_DRESS_HELD)] = 25 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_DRESS_SOLO)] = 12 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FLEECE_BLEND)] = 22 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FLEECE_HELD)] = 45 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FLEECE_SOLO)] = 24 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_KIT_BLEND)] = 15 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_KIT_HELD)] = 40 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_KIT_SOLO)] = 9 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_PRICE_BLEND)] = 21 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_PRICE_HELD)] = 42 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_PRICE_SOLO)] = 18 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_LOT_BLEND)] = 9 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_LOT_HELD)] = 22 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_LOT_SOLO)] = 15 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_GOAT_BLEND)] = 27 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_GOAT_HELD)] = 48 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_GOAT_SOLO)] = 18 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_THOUGHT_BLEND)] = 27 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_THOUGHT_HELD)] = 33 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_THOUGHT_SOLO)] = 24 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CHOICE_BLEND)] = 25 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CHOICE_HELD)] = 39 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CHOICE_SOLO)] = 19 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_MOUTH_BLEND)] = 16 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_MOUTH_HELD)] = 54 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_MOUTH_SOLO)] = 18 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FOOT_BLEND)] = 9 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FOOT_HELD)] = 45 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_FOOT_SOLO)] = 15 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_GOOSE_BLEND)] = 12 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_GOOSE_HELD)] = 39 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_GOOSE_SOLO)] = 23 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_STRUT_BLEND)] = 5 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_STRUT_HELD)] = 45 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_STRUT_SOLO)] = 12 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CURE_BLEND)] = 21 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CURE_HELD)] = 48 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_CURE_SOLO)] = 12 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_NURSE_BLEND)] = 21 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_NURSE_HELD)] = 69 + PHONEME_LENGTH_OFFSET,
    [PHONEME_ID(PH_NURSE_SOLO)] = 18 + PHONEME_LENGTH_OFFSET,
    [NUM_PHONEME_SONGS] = 15 + PHONEME_LENGTH_OFFSET, // This is the length that will be used by PREV_BARD_SOUND to hold the previous phoneme sound.
};

#if GERMAN
#include "data/bard_music/german/pokemon.h"
#include "data/bard_music/german/trainer.h"
#include "data/bard_music/german/status.h"
#include "data/bard_music/german/battle.h"
#include "data/bard_music/german/greetings.h"
#include "data/bard_music/german/people.h"
#include "data/bard_music/german/voices.h"
#include "data/bard_music/german/speech.h"
#include "data/bard_music/german/endings.h"
#include "data/bard_music/german/feelings.h"
#include "data/bard_music/german/conditions.h"
#include "data/bard_music/german/actions.h"
#include "data/bard_music/german/lifestyle.h"
#include "data/bard_music/german/hobbies.h"
#include "data/bard_music/german/time.h"
#include "data/bard_music/german/misc.h"
#include "data/bard_music/german/adjectives.h"
#include "data/bard_music/german/events.h"
#include "data/bard_music/german/moves.h"
#include "data/bard_music/german/trendysaying.h"
#include "data/bard_music/german/pokemon_2.h"
#elif ITALIAN
#include "data/bard_music/italian/pokemon.h"
#include "data/bard_music/italian/trainer.h"
#include "data/bard_music/italian/status.h"
#include "data/bard_music/italian/battle.h"
#include "data/bard_music/italian/greetings.h"
#include "data/bard_music/italian/people.h"
#include "data/bard_music/italian/voices.h"
#include "data/bard_music/italian/speech.h"
#include "data/bard_music/italian/endings.h"
#include "data/bard_music/italian/feelings.h"
#include "data/bard_music/italian/conditions.h"
#include "data/bard_music/italian/actions.h"
#include "data/bard_music/italian/lifestyle.h"
#include "data/bard_music/italian/hobbies.h"
#include "data/bard_music/italian/time.h"
#include "data/bard_music/italian/misc.h"
#include "data/bard_music/italian/adjectives.h"
#include "data/bard_music/italian/events.h"
#include "data/bard_music/italian/moves.h"
#include "data/bard_music/italian/trendysaying.h"
#include "data/bard_music/italian/pokemon_2.h"
#elif FRENCH
#include "data/bard_music/french/pokemon.h"
#include "data/bard_music/french/trainer.h"
#include "data/bard_music/french/status.h"
#include "data/bard_music/french/battle.h"
#include "data/bard_music/french/greetings.h"
#include "data/bard_music/french/people.h"
#include "data/bard_music/french/voices.h"
#include "data/bard_music/french/speech.h"
#include "data/bard_music/french/endings.h"
#include "data/bard_music/french/feelings.h"
#include "data/bard_music/french/conditions.h"
#include "data/bard_music/french/actions.h"
#include "data/bard_music/french/lifestyle.h"
#include "data/bard_music/french/hobbies.h"
#include "data/bard_music/french/time.h"
#include "data/bard_music/french/misc.h"
#include "data/bard_music/french/adjectives.h"
#include "data/bard_music/french/events.h"
#include "data/bard_music/french/moves.h"
#include "data/bard_music/french/trendysaying.h"
#include "data/bard_music/french/pokemon_2.h"
#elif SPANISH
#include "data/bard_music/spanish/pokemon.h"
#include "data/bard_music/spanish/trainer.h"
#include "data/bard_music/spanish/status.h"
#include "data/bard_music/spanish/battle.h"
#include "data/bard_music/spanish/greetings.h"
#include "data/bard_music/spanish/people.h"
#include "data/bard_music/spanish/voices.h"
#include "data/bard_music/spanish/speech.h"
#include "data/bard_music/spanish/endings.h"
#include "data/bard_music/spanish/feelings.h"
#include "data/bard_music/spanish/conditions.h"
#include "data/bard_music/spanish/actions.h"
#include "data/bard_music/spanish/lifestyle.h"
#include "data/bard_music/spanish/hobbies.h"
#include "data/bard_music/spanish/time.h"
#include "data/bard_music/spanish/misc.h"
#include "data/bard_music/spanish/adjectives.h"
#include "data/bard_music/spanish/events.h"
#include "data/bard_music/spanish/moves.h"
#include "data/bard_music/spanish/trendysaying.h"
#include "data/bard_music/spanish/pokemon_2.h"
#else
#include "data/bard_music/pokemon.h"
#include "data/bard_music/trainer.h"
#include "data/bard_music/status.h"
#include "data/bard_music/battle.h"
#include "data/bard_music/greetings.h"
#include "data/bard_music/people.h"
#include "data/bard_music/voices.h"
#include "data/bard_music/speech.h"
#include "data/bard_music/endings.h"
#include "data/bard_music/feelings.h"
#include "data/bard_music/conditions.h"
#include "data/bard_music/actions.h"
#include "data/bard_music/lifestyle.h"
#include "data/bard_music/hobbies.h"
#include "data/bard_music/time.h"
#include "data/bard_music/misc.h"
#include "data/bard_music/adjectives.h"
#include "data/bard_music/events.h"
#include "data/bard_music/moves.h"
#include "data/bard_music/trendysaying.h"
#include "data/bard_music/pokemon_2.h"
#endif

static const struct BardSoundTemplate (*const sBardSoundTemplatesTable[EC_NUM_GROUPS])[MAX_BARD_SOUNDS_PER_WORD] = {
    [EC_GROUP_POKEMON]          = sBardSoundTemplates_Pokemon,
    [EC_GROUP_TRAINER]          = sBardSoundTemplates_Trainer,
    [EC_GROUP_STATUS]           = sBardSoundTemplates_Status,
    [EC_GROUP_BATTLE]           = sBardSoundTemplates_Battle,
    [EC_GROUP_GREETINGS]        = sBardSoundTemplates_Greetings,
    [EC_GROUP_PEOPLE]           = sBardSoundTemplates_People,
    [EC_GROUP_VOICES]           = sBardSoundTemplates_Voices,
    [EC_GROUP_SPEECH]           = sBardSoundTemplates_Speech,
    [EC_GROUP_ENDINGS]          = sBardSoundTemplates_Endings,
    [EC_GROUP_FEELINGS]         = sBardSoundTemplates_Feelings,
    [EC_GROUP_CONDITIONS]       = sBardSoundTemplates_Conditions,
    [EC_GROUP_ACTIONS]          = sBardSoundTemplates_Actions,
    [EC_GROUP_LIFESTYLE]        = sBardSoundTemplates_Lifestyle,
    [EC_GROUP_HOBBIES]          = sBardSoundTemplates_Hobbies,
    [EC_GROUP_TIME]             = sBardSoundTemplates_Time,
    [EC_GROUP_MISC]             = sBardSoundTemplates_Misc,
    [EC_GROUP_ADJECTIVES]       = sBardSoundTemplates_Adjectives,
    [EC_GROUP_EVENTS]           = sBardSoundTemplates_Events,
    [EC_GROUP_MOVE_1]           = sBardSoundTemplates_Moves1,
    [EC_GROUP_MOVE_2]           = sBardSoundTemplates_Moves2,
    [EC_GROUP_TRENDY_SAYING]    = sBardSoundTemplates_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = sBardSoundTemplates_PokemonNational,
};

static s16 GetWordPitch(int tableIndex, int pitchIndex)
{
    return sPitchTables[tableIndex][pitchIndex];
}

const struct BardSoundTemplate *GetWordSoundTemplates(u16 group, u16 word)
{
    const struct BardSoundTemplate (*sounds)[MAX_BARD_SOUNDS_PER_WORD] = sBardSoundTemplatesTable[group];
#ifndef ENGLISH
    u32 index = GetEasyChatWordIndexInGroup(group, word);

    return sounds[index];
#else
    // BUG: Species and move tables are in group order. Using the species or move ID
    // as an index can read past the end of the table.
    return sounds[word];
#endif
}

// The caller resets the word length and supplies its sound templates.
// 'pitchTableIndex' is chosen depending on the easy chat word, but is essentially an arbitrary value 0-4.
s32 CalcWordSounds(struct BardSong *song, const struct BardSoundTemplate *soundTemplates, u16 pitchTableIndex)
{
    s32 i;
    s32 j;
    s32 basePitchTableIndex;

    for (i = 0; i < MAX_BARD_SOUNDS_PER_WORD; i ++)
    {
        song->sounds[i].songId = soundTemplates[i].songId;
        if (soundTemplates[i].songId != PHONEME_ID_NONE)
        {
            // Calculate the length of each phoneme from its song and template adjustment.
            s32 length = soundTemplates[i].lengthAdjustment + sPhonemeLengths[soundTemplates[i].songId];

            song->sounds[i].length = length;
            song->sounds[i].volume = soundTemplates[i].volume;

            // Add this phoneme's length to the total sound length for this word.
            song->length += length;
        }
    }

    // Pitch depends on the easy chat word and the position of the phoneme.
    for (j = 0, basePitchTableIndex = BASE_PITCH_TABLE_INDEX; j < i; j++)
        song->sounds[j].pitch = GetWordPitch(basePitchTableIndex + pitchTableIndex, j);

    song->lyricsIndex++;
    song->soundIndex = 0;
    song->timer = 0;
    song->state = SOUND_STATE_START_OR_PLAY;
    song->voiceInflection = 0;

    // No value is returned or used. Changing the return type to void changes AGBCC output.
}
