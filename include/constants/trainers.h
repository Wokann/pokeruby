#ifndef GUARD_TRAINERS_H
#define GUARD_TRAINERS_H

#include "constants/opponents.h"
#include "constants/battle_frontier_trainers.h"

// Special Trainer Ids.
//      0-99 are Battle Tower trainers
#define TRAINER_RECORD_MIXING_FRIEND        FRONTIER_TRAINERS_COUNT
#define TRAINER_EREADER                     200
#define TRAINER_SECRET_BASE                 1024
#define TRAINER_LINK_OPPONENT               2048

#define TRAINER_PIC_RS_BRENDAN             0
#define TRAINER_PIC_RS_MAY                 1
#define TRAINER_PIC_LASS                   2
#define TRAINER_PIC_YOUNGSTER              3
#define TRAINER_PIC_HIKER                  4
#define TRAINER_PIC_BEAUTY                 5
#define TRAINER_PIC_FISHERMAN              6
#define TRAINER_PIC_LADY                   7
#define TRAINER_PIC_CYCLING_TRIATHLETE_M   8
#define TRAINER_PIC_AQUA_GRUNT_M           9
#define TRAINER_PIC_TWINS                 10
#define TRAINER_PIC_SWIMMER_F             11
#define TRAINER_PIC_BUG_CATCHER           12
#define TRAINER_PIC_SCHOOL_KID_M          13
#define TRAINER_PIC_RICH_BOY              14
#define TRAINER_PIC_SR_AND_JR             15
#define TRAINER_PIC_BLACK_BELT            16
#define TRAINER_PIC_WALLY                 17
#define TRAINER_PIC_AQUA_GRUNT_F          18
#define TRAINER_PIC_TUBER_F               19
#define TRAINER_PIC_HEX_MANIAC            20
#define TRAINER_PIC_POKEMON_BREEDER_F     21
#define TRAINER_PIC_MAGMA_GRUNT_M         22
#define TRAINER_PIC_MAGMA_GRUNT_F         23
#define TRAINER_PIC_INTERVIEWER           24
#define TRAINER_PIC_TUBER_M               25
#define TRAINER_PIC_YOUNG_COUPLE          26
#define TRAINER_PIC_GUITARIST             27
#define TRAINER_PIC_GENTLEMAN             28
#define TRAINER_PIC_STEVEN                29
#define TRAINER_PIC_MAGMA_LEADER_MAXIE    30
#define TRAINER_PIC_RUNNING_TRIATHLETE_F  31
#define TRAINER_PIC_RUNNING_TRIATHLETE_M  32
#define TRAINER_PIC_BATTLE_GIRL           33
#define TRAINER_PIC_CYCLING_TRIATHLETE_F  34
#define TRAINER_PIC_SWIMMER_M             35
#define TRAINER_PIC_POKEFAN_F             36
#define TRAINER_PIC_EXPERT_M              37
#define TRAINER_PIC_EXPERT_F              38
#define TRAINER_PIC_SWIMMING_TRIATHLETE_M 39
#define TRAINER_PIC_SWIMMING_TRIATHLETE_F 40
#define TRAINER_PIC_DRAGON_TAMER          41
#define TRAINER_PIC_BIRD_KEEPER           42
#define TRAINER_PIC_NINJA_BOY             43
#define TRAINER_PIC_PARASOL_LADY          44
#define TRAINER_PIC_BUG_MANIAC            45
#define TRAINER_PIC_SAILOR                46
#define TRAINER_PIC_COLLECTOR             47
#define TRAINER_PIC_POKEMON_BREEDER_M     48
#define TRAINER_PIC_POKEMON_RANGER_M      49
#define TRAINER_PIC_POKEMON_RANGER_F      50
#define TRAINER_PIC_MAGMA_ADMIN_M         51
#define TRAINER_PIC_MAGMA_ADMIN_F         52
#define TRAINER_PIC_AROMA_LADY            53
#define TRAINER_PIC_RUIN_MANIAC           54
#define TRAINER_PIC_COOLTRAINER_M         55
#define TRAINER_PIC_COOLTRAINER_F         56
#define TRAINER_PIC_POKEMANIAC            57
#define TRAINER_PIC_KINDLER               58
#define TRAINER_PIC_CAMPER                59
#define TRAINER_PIC_PICNICKER             60
#define TRAINER_PIC_PSYCHIC_M             61
#define TRAINER_PIC_PSYCHIC_F             62
#define TRAINER_PIC_SCHOOL_KID_F          63
#define TRAINER_PIC_POKEFAN_M             64
#define TRAINER_PIC_SIS_AND_BRO           65
#define TRAINER_PIC_OLD_COUPLE            66
#define TRAINER_PIC_AQUA_ADMIN_M          67
#define TRAINER_PIC_AQUA_ADMIN_F          68
#define TRAINER_PIC_UNUSED_AQUA           69
#define TRAINER_PIC_AQUA_LEADER_ARCHIE    70
#define TRAINER_PIC_LEADER_ROXANNE        71
#define TRAINER_PIC_LEADER_BRAWLY         72
#define TRAINER_PIC_LEADER_WATTSON        73
#define TRAINER_PIC_LEADER_FLANNERY       74
#define TRAINER_PIC_LEADER_NORMAN         75
#define TRAINER_PIC_LEADER_WINONA         76
#define TRAINER_PIC_LEADER_TATE_AND_LIZA  77
#define TRAINER_PIC_WALLACE               78
#define TRAINER_PIC_ELITE_FOUR_SIDNEY     79
#define TRAINER_PIC_ELITE_FOUR_PHOEBE     80
#define TRAINER_PIC_ELITE_FOUR_GLACIA     81
#define TRAINER_PIC_ELITE_FOUR_DRAKE      82

// The player back pics are assumed to alternate according to the gender values (MALE/FEMALE)
#define TRAINER_BACK_PIC_RUBY_SAPPHIRE_BRENDAN  0
#define TRAINER_BACK_PIC_RUBY_SAPPHIRE_MAY      1
#define TRAINER_BACK_PIC_WALLY                  2

#define FACILITY_CLASS_AQUA_LEADER_ARCHIE    0x0
#define FACILITY_CLASS_AQUA_GRUNT_M          0x1
#define FACILITY_CLASS_AQUA_GRUNT_F          0x2
#define FACILITY_CLASS_AROMA_LADY            0x3
#define FACILITY_CLASS_RUIN_MANIAC           0x4
#define FACILITY_CLASS_INTERVIEWER           0x5
#define FACILITY_CLASS_TUBER_F               0x6
#define FACILITY_CLASS_TUBER_M               0x7
#define FACILITY_CLASS_COOLTRAINER_M         0x8
#define FACILITY_CLASS_COOLTRAINER_F         0x9
#define FACILITY_CLASS_HEX_MANIAC            0xa
#define FACILITY_CLASS_LADY                  0xb
#define FACILITY_CLASS_BEAUTY                0xc
#define FACILITY_CLASS_RICH_BOY              0xd
#define FACILITY_CLASS_POKEMANIAC            0xe
#define FACILITY_CLASS_SWIMMER_M             0xf
#define FACILITY_CLASS_BLACK_BELT            0x10
#define FACILITY_CLASS_GUITARIST             0x11
#define FACILITY_CLASS_KINDLER               0x12
#define FACILITY_CLASS_CAMPER                0x13
#define FACILITY_CLASS_BUG_MANIAC            0x14
#define FACILITY_CLASS_PSYCHIC_M             0x15
#define FACILITY_CLASS_PSYCHIC_F             0x16
#define FACILITY_CLASS_GENTLEMAN             0x17
#define FACILITY_CLASS_ELITE_FOUR_M          0x18
#define FACILITY_CLASS_ELITE_FOUR_F          0x19
#define FACILITY_CLASS_LEADER_F              0x1a
#define FACILITY_CLASS_LEADER_M              0x1b
#define FACILITY_CLASS_LEADER_MF             0x1c
#define FACILITY_CLASS_SCHOOL_KID_M          0x1d
#define FACILITY_CLASS_SCHOOL_KID_F          0x1e
#define FACILITY_CLASS_SR_AND_JR             0x1f
#define FACILITY_CLASS_POKEFAN_M             0x20
#define FACILITY_CLASS_POKEFAN_F             0x21
#define FACILITY_CLASS_EXPERT_M              0x22
#define FACILITY_CLASS_EXPERT_F              0x23
#define FACILITY_CLASS_YOUNGSTER             0x24
#define FACILITY_CLASS_CHAMPION              0x25
#define FACILITY_CLASS_FISHERMAN             0x26
#define FACILITY_CLASS_CYCLING_TRIATHLETE_M  0x27
#define FACILITY_CLASS_CYCLING_TRIATHLETE_F  0x28
#define FACILITY_CLASS_RUNNING_TRIATHLETE_M  0x29
#define FACILITY_CLASS_RUNNING_TRIATHLETE_F  0x2a
#define FACILITY_CLASS_SWIMMING_TRIATHLETE_M 0x2b
#define FACILITY_CLASS_SWIMMING_TRIATHLETE_F 0x2c
#define FACILITY_CLASS_DRAGON_TAMER          0x2d
#define FACILITY_CLASS_BIRD_KEEPER           0x2e
#define FACILITY_CLASS_NINJA_BOY             0x2f
#define FACILITY_CLASS_BATTLE_GIRL           0x30
#define FACILITY_CLASS_PARASOL_LADY          0x31
#define FACILITY_CLASS_SWIMMER_F             0x32
#define FACILITY_CLASS_PICNICKER             0x33
#define FACILITY_CLASS_TWINS                 0x34
#define FACILITY_CLASS_SAILOR                0x35
#define FACILITY_CLASS_BOARDER_1             0x36
#define FACILITY_CLASS_BOARDER_2             0x37
#define FACILITY_CLASS_COLLECTOR             0x38
#define FACILITY_CLASS_WALLY                 0x39
#define FACILITY_CLASS_BRENDAN_1             0x3a
#define FACILITY_CLASS_BRENDAN_2             0x3b
#define FACILITY_CLASS_BRENDAN_3             0x3c
#define FACILITY_CLASS_MAY_1                 0x3d
#define FACILITY_CLASS_MAY_2                 0x3e
#define FACILITY_CLASS_MAY_3                 0x3f
#define FACILITY_CLASS_PKMN_BREEDER_M        0x40
#define FACILITY_CLASS_PKMN_BREEDER_F        0x41
#define FACILITY_CLASS_PKMN_RANGER_M         0x42
#define FACILITY_CLASS_PKMN_RANGER_F         0x43
#define FACILITY_CLASS_MAGMA_LEADER_MAXIE    0x44
#define FACILITY_CLASS_MAGMA_GRUNT_M         0x45
#define FACILITY_CLASS_MAGMA_GRUNT_F         0x46
#define FACILITY_CLASS_LASS                  0x47
#define FACILITY_CLASS_BUG_CATCHER           0x48
#define FACILITY_CLASS_HIKER                 0x49
#define FACILITY_CLASS_YOUNG_COUPLE          0x4a
#define FACILITY_CLASS_OLD_COUPLE            0x4b
#define FACILITY_CLASS_SIS_AND_BRO           0x4c

#define FACILITY_CLASSES_COUNT               0x4D

#define TRAINER_CLASS_PKMN_TRAINER_1 0x0  // Unused
#define TRAINER_CLASS_PKMN_TRAINER_2 0x1  // Unused
#define TRAINER_CLASS_AQUA_LEADER    0x2
#define TRAINER_CLASS_TEAM_AQUA      0x3
#define TRAINER_CLASS_AQUA_ADMIN     0x4
#define TRAINER_CLASS_AROMA_LADY     0x5
#define TRAINER_CLASS_RUIN_MANIAC    0x6
#define TRAINER_CLASS_INTERVIEWER    0x7
#define TRAINER_CLASS_TUBER_F        0x8
#define TRAINER_CLASS_TUBER_M        0x9
#define TRAINER_CLASS_COOLTRAINER    0xa
#define TRAINER_CLASS_HEX_MANIAC     0xb
#define TRAINER_CLASS_LADY           0xc
#define TRAINER_CLASS_BEAUTY         0xd
#define TRAINER_CLASS_RICH_BOY       0xe
#define TRAINER_CLASS_POKEMANIAC     0xf
#define TRAINER_CLASS_SWIMMER_M      0x10
#define TRAINER_CLASS_BLACK_BELT     0x11
#define TRAINER_CLASS_GUITARIST      0x12
#define TRAINER_CLASS_KINDLER        0x13
#define TRAINER_CLASS_CAMPER         0x14
#define TRAINER_CLASS_BUG_MANIAC     0x15
#define TRAINER_CLASS_PSYCHIC        0x16
#define TRAINER_CLASS_GENTLEMAN      0x17
#define TRAINER_CLASS_ELITE_FOUR     0x18
#define TRAINER_CLASS_LEADER         0x19
#define TRAINER_CLASS_SCHOOL_KID     0x1a
#define TRAINER_CLASS_SR_AND_JR      0x1b
#define TRAINER_CLASS_WINSTRATE      0x1c
#define TRAINER_CLASS_POKEFAN        0x1d
#define TRAINER_CLASS_EXPERT         0x1e
#define TRAINER_CLASS_YOUNGSTER      0x1f
#define TRAINER_CLASS_CHAMPION       0x20
#define TRAINER_CLASS_FISHERMAN      0x21
#define TRAINER_CLASS_TRIATHLETE     0x22
#define TRAINER_CLASS_DRAGON_TAMER   0x23
#define TRAINER_CLASS_BIRD_KEEPER    0x24
#define TRAINER_CLASS_NINJA_BOY      0x25
#define TRAINER_CLASS_BATTLE_GIRL    0x26
#define TRAINER_CLASS_PARASOL_LADY   0x27
#define TRAINER_CLASS_SWIMMER_F      0x28
#define TRAINER_CLASS_PICNICKER      0x29
#define TRAINER_CLASS_TWINS          0x2a
#define TRAINER_CLASS_SAILOR         0x2b
#define TRAINER_CLASS_BOARDER        0x2c
#define TRAINER_CLASS_COLLECTOR      0x2d
#define TRAINER_CLASS_RIVAL          0x2e
#define TRAINER_CLASS_PKMN_BREEDER   0x2f
#define TRAINER_CLASS_PKMN_RANGER    0x30
#define TRAINER_CLASS_MAGMA_LEADER   0x31
#define TRAINER_CLASS_TEAM_MAGMA     0x32
#define TRAINER_CLASS_MAGMA_ADMIN    0x33
#define TRAINER_CLASS_LASS           0x34
#define TRAINER_CLASS_BUG_CATCHER    0x35
#define TRAINER_CLASS_HIKER          0x36
#define TRAINER_CLASS_YOUNG_COUPLE   0x37
#define TRAINER_CLASS_OLD_COUPLE     0x38
#define TRAINER_CLASS_SIS_AND_BRO    0x39

#define TRAINER_ENCOUNTER_MUSIC_MALE         0 // standard male encounter music
#define TRAINER_ENCOUNTER_MUSIC_FEMALE       1 // standard female encounter music
#define TRAINER_ENCOUNTER_MUSIC_GIRL         2 // used for male Tubers and Young Couples too
#define TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS   3
#define TRAINER_ENCOUNTER_MUSIC_INTENSE      4
#define TRAINER_ENCOUNTER_MUSIC_COOL         5
#define TRAINER_ENCOUNTER_MUSIC_AQUA         6
#define TRAINER_ENCOUNTER_MUSIC_MAGMA        7
#define TRAINER_ENCOUNTER_MUSIC_SWIMMER      8
#define TRAINER_ENCOUNTER_MUSIC_TWINS        9 // used for other trainer classes too
#define TRAINER_ENCOUNTER_MUSIC_ELITE_FOUR  10
#define TRAINER_ENCOUNTER_MUSIC_HIKER       11 // used for other trainer classes too
#define TRAINER_ENCOUNTER_MUSIC_INTERVIEWER 12
#define TRAINER_ENCOUNTER_MUSIC_RICH        13 // Rich Boys and Gentlemen

#define F_TRAINER_FEMALE (1 << 7)

// All trainer parties specify the IV, level, and species for each Pokémon in the
// party. Some trainer parties also specify held items and custom moves for each
// Pokémon.
#define F_TRAINER_PARTY_CUSTOM_MOVESET (1 << 0)
#define F_TRAINER_PARTY_HELD_ITEM      (1 << 1)

#endif  // GUARD_TRAINERS_H
