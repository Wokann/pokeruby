#ifndef GUARD_CONSTANTS_SOUND_H
#define GUARD_CONSTANTS_SOUND_H

#define FANFARE_LEVEL_UP             0
#define FANFARE_OBTAIN_ITEM          1
#define FANFARE_EVOLVED              2
#define FANFARE_OBTAIN_TMHM          3
#define FANFARE_HEAL                 4
#define FANFARE_OBTAIN_BADGE         5
#define FANFARE_MOVE_DELETED         6
#define FANFARE_OBTAIN_BERRY         7
#define FANFARE_AWAKEN_LEGEND        8
#define FANFARE_SLOTS_JACKPOT        9
#define FANFARE_SLOTS_WIN           10
#define FANFARE_TOO_BAD             11

#define CRY_MODE_NORMAL        0 // Default
#define CRY_MODE_DOUBLES       1 // Shortened cry for double battles
#define CRY_MODE_ENCOUNTER     2 // Used when starting a static encounter, or when a Pokémon is "aggressive"
#define CRY_MODE_HOWL          3 // Used by Howl; lower-pitched than the normal cry in Ruby/Sapphire
#define CRY_MODE_HYPER_VOICE   4 // Used by Hyper Voice; not reversed in Ruby/Sapphire
#define CRY_MODE_FAINT         5 // Used when a Pokémon faints

// Growl asks SoundTask_PlayCryWithMode to call PlayCry_Normal directly.
#define ANIM_CRY_GROWL 255

#define CRY_PRIORITY_NORMAL 10
#define CRY_PRIORITY_AMBIENT 1

#define CRY_VOLUME_RS 125

#endif // GUARD_CONSTANTS_SOUND_H
