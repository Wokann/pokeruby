#ifndef GUARD_BARD_MUSIC_H
#define GUARD_BARD_MUSIC_H

// The maximum number of BardSoundTemplates/BardSounds there can be for each easy chat word.
#define MAX_BARD_SOUNDS_PER_WORD 6

// The number of pitch tables there are for each pitch table size (see sPitchTables).
#define NUM_BARD_PITCH_TABLES_PER_SIZE 5

enum
{
    SOUND_STATE_START_OR_PLAY,
    SOUND_STATE_SET_BASE,
    SOUND_STATE_END = 0xFE,
    SOUND_STATE_WAIT,
};

// This struct describes which phoneme song to play for the sound, and whether to
// make any adjustments to its length or volume. Very few sounds make any adjustments.
struct BardSoundTemplate
{
    u8 songId;
    s8 lengthAdjustment;
    u16 unused; // Only set on EC_WORD_WAAAH, and never read.
    s16 volume;
    u16 var06;
};

// This is the length and pitch to play the phoneme song at.
// These will be calculated in 'CalcWordSounds'.
struct BardSound
{
    u16 songId;
    u16 length;
    s16 pitch;
    u16 volume;
};

struct BardSong
{
    u8 lyricsIndex;
    u8 soundIndex;
    u8 timer;
    u8 state;
    s16 length; // Length of the sound for the word currently being sung (i.e. the sum of 'length' in all the current word's phonemes).
    u16 volume;
    s16 pitch;
    s16 voiceInflection;
    u16 lyrics[NUM_BARD_SONG_WORDS];
    struct BardSound sounds[MAX_BARD_SOUNDS_PER_WORD];
};

const struct BardSoundTemplate *GetWordSoundTemplates(u16 group, u16 word);
s32 CalcWordSounds(struct BardSong *song, const struct BardSoundTemplate *soundTemplates, u16 pitchTableIndex);

#endif //GUARD_BARD_MUSIC_H
