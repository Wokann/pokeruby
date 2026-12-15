#ifndef DATA_TEXT_EASY_CHAT_GROUP_WORDS
#define DATA_TEXT_EASY_CHAT_GROUP_WORDS

#include "groups/pokemon/words.h"
#include "groups/trainer/words.h"
#include "groups/status/words.h"
#include "groups/battle/words.h"
#include "groups/greetings/words.h"
#include "groups/people/words.h"
#include "groups/voices/words.h"
#include "groups/speech/words.h"
#include "groups/endings/words.h"
#include "groups/feelings/words.h"
#include "groups/conditions/words.h"
#include "groups/actions/words.h"
#include "groups/lifestyle/words.h"
#include "groups/hobbies/words.h"
#include "groups/time/words.h"
#include "groups/misc/words.h"
#include "groups/adjectives/words.h"
#include "groups/events/words.h"
#include "groups/move_1/words.h"
#include "groups/move_2/words.h"
#include "groups/trendy_saying/words.h"
#include "groups/pokemon_2/words.h"

const u8 * gEasyChatGroupWords[EC_NUM_GROUPS] = {
    [EC_GROUP_POKEMON]          = (const u8 *)gEasyChatGroup_Pokemon,
    [EC_GROUP_TRAINER]          = gEasyChatGroupWords_Trainer,
    [EC_GROUP_STATUS]           = gEasyChatGroupWords_Status,
    [EC_GROUP_BATTLE]           = gEasyChatGroupWords_Battle,
    [EC_GROUP_GREETINGS]        = gEasyChatGroupWords_Greetings,
    [EC_GROUP_PEOPLE]           = gEasyChatGroupWords_People,
    [EC_GROUP_VOICES]           = gEasyChatGroupWords_Voices,
    [EC_GROUP_SPEECH]           = gEasyChatGroupWords_Speech,
    [EC_GROUP_ENDINGS]          = gEasyChatGroupWords_Endings,
    [EC_GROUP_FEELINGS]         = gEasyChatGroupWords_Feelings,
    [EC_GROUP_CONDITIONS]       = gEasyChatGroupWords_Conditions,
    [EC_GROUP_ACTIONS]          = gEasyChatGroupWords_Actions,
    [EC_GROUP_LIFESTYLE]        = gEasyChatGroupWords_Lifestyle,
    [EC_GROUP_HOBBIES]          = gEasyChatGroupWords_Hobbies,
    [EC_GROUP_TIME]             = gEasyChatGroupWords_Time,
    [EC_GROUP_MISC]             = gEasyChatGroupWords_Misc,
    [EC_GROUP_ADJECTIVES]       = gEasyChatGroupWords_Adjectives,
    [EC_GROUP_EVENTS]           = gEasyChatGroupWords_Events,
    [EC_GROUP_MOVE_1]           = (const u8 *)gEasyChatGroup_Move1,
    [EC_GROUP_MOVE_2]           = (const u8 *)gEasyChatGroup_Move2,
    [EC_GROUP_TRENDY_SAYING]    = gEasyChatGroupWords_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = (const u8 *)gEasyChatGroup_Pokemon2,
};
#endif // DATA_TEXT_EASY_CHAT_GROUP_WORDS
