#ifndef GUARD_CONSTANTS_TV_H
#define GUARD_CONSTANTS_TV_H

#define POKENEWS_NONE         0
#define POKENEWS_SLATEPORT    1
#define POKENEWS_GAME_CORNER  2
#define POKENEWS_LILYCOVE     3
#define NUM_POKENEWS_TYPES    3 // Excludes NONE

#define POKENEWS_STATE_INACTIVE 0
#define POKENEWS_STATE_UPCOMING 1
#define POKENEWS_STATE_ACTIVE   2

// Number of days to count down until the news event occurs.
// Nothing is aired on TV the first day
#define POKENEWS_COUNTDOWN 4

// TV shows are categorized as being in one of 3 groups
// - TVGROUP_NORMAL, TV shows that can appear without Record Mixing
// - TVGROUP_RECORD_MIX, TV shows that can only appear via Record Mixing
// - TVGROUP_OUTBREAK, just contains TVSHOW_MASS_OUTBREAK
// Each group was allotted 20 spaces arbitrarily, though none use all 20

#define TVSHOW_OFF_AIR                              0

// TVGROUP_NORMAL
#define TVGROUP_NORMAL_START                        1
#define TVSHOW_FAN_CLUB_LETTER                      1
#define TVSHOW_RECENT_HAPPENINGS                    2
#define TVSHOW_PKMN_FAN_CLUB_OPINIONS               3
#define TVSHOW_DUMMY                                4
#define TVSHOW_NAME_RATER_SHOW                      5
#define TVSHOW_BRAVO_TRAINER_POKEMON_PROFILE        6
#define TVSHOW_BRAVO_TRAINER_BATTLE_TOWER_PROFILE   7
//
#define TVGROUP_NORMAL_END                          20

// TVGROUP_RECORD_MIX
#define TVGROUP_RECORD_MIX_START                    21
#define TVSHOW_POKEMON_TODAY_CAUGHT                 21
#define TVSHOW_SMART_SHOPPER                        22
#define TVSHOW_POKEMON_TODAY_FAILED                 23
#define TVSHOW_FISHING_ADVICE                       24
#define TVSHOW_WORLD_OF_MASTERS                     25
#define TVGROUP_RECORD_MIX_END                      40

// TVGROUP_OUTBREAK
#define TVGROUP_OUTBREAK_START                      41
#define TVSHOW_MASS_OUTBREAK                        41
//
#define TVGROUP_OUTBREAK_END                        60

// The first 5 elements of gSaveBlock1.tvShows are reserved
// for TV shows from TVGROUP_NORMAL. The remainder are for TV
// shows from TVGROUP_RECORD_MIX.
#define NUM_NORMAL_TVSHOW_SLOTS 5
#define TV_SHOWS_COUNT (NUM_NORMAL_TVSHOW_SLOTS + 20)

#define PLAYERS_HOUSE_TV_NONE  0
#define PLAYERS_HOUSE_TV_LATI  1
#define PLAYERS_HOUSE_TV_MOVIE 2

// TV Show states for Smart Shopper
#define SMARTSHOPPER_STATE_INTRO           0
#define SMARTSHOPPER_STATE_CLERK_NORMAL    1
#define SMARTSHOPPER_STATE_RAND_COMMENT_1  2
#define SMARTSHOPPER_STATE_RAND_COMMENT_2  3
#define SMARTSHOPPER_STATE_RAND_COMMENT_3  4
#define SMARTSHOPPER_STATE_RAND_COMMENT_4  5
#define SMARTSHOPPER_STATE_SECOND_ITEM     6
#define SMARTSHOPPER_STATE_THIRD_ITEM      7
#define SMARTSHOPPER_STATE_DURING_SALE     8
#define SMARTSHOPPER_STATE_OUTRO_NORMAL    9
#define SMARTSHOPPER_STATE_IS_VIP         10
#define SMARTSHOPPER_STATE_CLERK_MAX      11
#define SMARTSHOPPER_STATE_OUTRO_MAX      12

#define SMARTSHOPPER_NUM_ITEMS 3

// TV Show states for Bravo Trainer's Battle Tower interview
#define BRAVOTOWER_STATE_INTRO                 0
#define BRAVOTOWER_STATE_NEW_RECORD            1
#define BRAVOTOWER_STATE_LOST                  2
#define BRAVOTOWER_STATE_WON                   3
#define BRAVOTOWER_STATE_LOST_FINAL            4
#define BRAVOTOWER_STATE_SATISFIED             5
#define BRAVOTOWER_STATE_UNSATISFIED           6
#define BRAVOTOWER_STATE_UNUSED_1              7
#define BRAVOTOWER_STATE_UNUSED_2              8
#define BRAVOTOWER_STATE_UNUSED_3              9
#define BRAVOTOWER_STATE_UNUSED_4             10
#define BRAVOTOWER_STATE_RESPONSE             11
#define BRAVOTOWER_STATE_RESPONSE_SATISFIED   12
#define BRAVOTOWER_STATE_RESPONSE_UNSATISFIED 13
#define BRAVOTOWER_STATE_OUTRO                14

#endif //GUARD_CONSTANTS_TV_H
