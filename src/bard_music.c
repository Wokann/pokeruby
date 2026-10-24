#include "global.h"
#include "bard_music.h"
#include "easy_chat.h"
#include "constants/easy_chat.h"
#include "constants/songs.h"

#define BASE_PITCH_TABLE_INDEX (NUM_BARD_PITCH_TABLES_PER_SIZE * MAX_BARD_SOUNDS_PER_WORD)
#define PITCH_END 0x1800

#include "data/bard_music/word_pitch.h"
#include "data/bard_music/length_table.h"
#include "data/bard_music/bard_sounds.h"

static s16 GetWordPitch(int tableIndex, int pitchIndex)
{
    return sPitchTables[tableIndex][pitchIndex];
}

#if ENGLISH
const struct BardSoundTemplate *GetWordSoundTemplates(u16 group, u16 word)
{
    const struct BardSoundTemplate (*sounds)[MAX_BARD_SOUNDS_PER_WORD] = sBardSoundTemplatesTable[group];

    return sounds[word];
}
#elif GERMAN
const struct BardSoundTemplate *GetWordSoundTemplates(u16 group, u16 word)
{
    const struct BardSoundTemplate (*sounds)[MAX_BARD_SOUNDS_PER_WORD] = sBardSoundTemplatesTable[group];
    u32 index = de_sub_80EB748(group, word);

    return sounds[index];
}
#endif

s32 GetWordPhonemes(struct BardSong *song, const struct BardSoundTemplate *soundTemplates, u16 pitchTableIndex)
{
    s32 i;
    s32 j;
    s32 thirty;

    for (i = 0; i < MAX_BARD_SOUNDS_PER_WORD; i++)
    {
        song->sounds[i].sound = soundTemplates[i].songId;
        if (soundTemplates[i].songId != PHONEME_ID_NONE)
        {
            s32 length = soundTemplates[i].lengthAdjustment + sPhonemeLengths[soundTemplates[i].songId];

            song->sounds[i].length = length;
            song->sounds[i].volume = soundTemplates[i].volume;
            song->length += length;
        }
    }

    for (j = 0, thirty = BASE_PITCH_TABLE_INDEX; j < i; j++)
        song->sounds[j].pitch = GetWordPitch(thirty + pitchTableIndex, j);

    song->lyricsIndex++;
    song->soundIndex = 0;
    song->timer = 0;
    song->state = 0;
    song->voiceInflection = 0;

    //warning: no return statement in function returning non-void
}
