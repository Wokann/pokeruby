#if GERMAN
#include "easy_chat_group_pokemon.h"
#include "german/easy_chat_group_trainer.h"
#include "german/easy_chat_group_status.h"
#include "german/easy_chat_group_battle.h"
#include "german/easy_chat_group_greetings.h"
#include "german/easy_chat_group_people.h"
#include "german/easy_chat_group_voices.h"
#include "german/easy_chat_group_speech.h"
#include "german/easy_chat_group_endings.h"
#include "german/easy_chat_group_feelings.h"
#include "german/easy_chat_group_conditions.h"
#include "german/easy_chat_group_actions.h"
#include "german/easy_chat_group_lifestyle.h"
#include "german/easy_chat_group_hobbies.h"
#include "german/easy_chat_group_time.h"
#include "german/easy_chat_group_misc.h"
#include "german/easy_chat_group_adjectives.h"
#include "german/easy_chat_group_events.h"
#include "easy_chat_group_move_1.h"
#include "easy_chat_group_move_2.h"
#include "german/easy_chat_group_trendy_saying.h"
#include "easy_chat_group_pokemon2.h"
#elif ITALIAN
#include "easy_chat_group_pokemon.h"
#include "italian/easy_chat_group_trainer.h"
#include "italian/easy_chat_group_status.h"
#include "italian/easy_chat_group_battle.h"
#include "italian/easy_chat_group_greetings.h"
#include "italian/easy_chat_group_people.h"
#include "italian/easy_chat_group_voices.h"
#include "italian/easy_chat_group_speech.h"
#include "italian/easy_chat_group_endings.h"
#include "italian/easy_chat_group_feelings.h"
#include "italian/easy_chat_group_conditions.h"
#include "italian/easy_chat_group_actions.h"
#include "italian/easy_chat_group_lifestyle.h"
#include "italian/easy_chat_group_hobbies.h"
#include "italian/easy_chat_group_time.h"
#include "italian/easy_chat_group_misc.h"
#include "italian/easy_chat_group_adjectives.h"
#include "italian/easy_chat_group_events.h"
#include "easy_chat_group_move_1.h"
#include "easy_chat_group_move_2.h"
#include "italian/easy_chat_group_trendy_saying.h"
#include "easy_chat_group_pokemon2.h"
#elif FRENCH
#include "easy_chat_group_pokemon.h"
#include "french/easy_chat_group_trainer.h"
#include "french/easy_chat_group_status.h"
#include "french/easy_chat_group_battle.h"
#include "french/easy_chat_group_greetings.h"
#include "french/easy_chat_group_people.h"
#include "french/easy_chat_group_voices.h"
#include "french/easy_chat_group_speech.h"
#include "french/easy_chat_group_endings.h"
#include "french/easy_chat_group_feelings.h"
#include "french/easy_chat_group_conditions.h"
#include "french/easy_chat_group_actions.h"
#include "french/easy_chat_group_lifestyle.h"
#include "french/easy_chat_group_hobbies.h"
#include "french/easy_chat_group_time.h"
#include "french/easy_chat_group_misc.h"
#include "french/easy_chat_group_adjectives.h"
#include "french/easy_chat_group_events.h"
#include "easy_chat_group_move_1.h"
#include "easy_chat_group_move_2.h"
#include "french/easy_chat_group_trendy_saying.h"
#include "easy_chat_group_pokemon2.h"
#elif SPANISH
#include "easy_chat_group_pokemon.h"
#include "spanish/easy_chat_group_trainer.h"
#include "spanish/easy_chat_group_status.h"
#include "spanish/easy_chat_group_battle.h"
#include "spanish/easy_chat_group_greetings.h"
#include "spanish/easy_chat_group_people.h"
#include "spanish/easy_chat_group_voices.h"
#include "spanish/easy_chat_group_speech.h"
#include "spanish/easy_chat_group_endings.h"
#include "spanish/easy_chat_group_feelings.h"
#include "spanish/easy_chat_group_conditions.h"
#include "spanish/easy_chat_group_actions.h"
#include "spanish/easy_chat_group_lifestyle.h"
#include "spanish/easy_chat_group_hobbies.h"
#include "spanish/easy_chat_group_time.h"
#include "spanish/easy_chat_group_misc.h"
#include "spanish/easy_chat_group_adjectives.h"
#include "spanish/easy_chat_group_events.h"
#include "easy_chat_group_move_1.h"
#include "easy_chat_group_move_2.h"
#include "spanish/easy_chat_group_trendy_saying.h"
#include "easy_chat_group_pokemon2.h"
#else
#include "easy_chat_group_pokemon.h"
#include "easy_chat_group_trainer.h"
#include "easy_chat_group_status.h"
#include "easy_chat_group_battle.h"
#include "easy_chat_group_greetings.h"
#include "easy_chat_group_people.h"
#include "easy_chat_group_voices.h"
#include "easy_chat_group_speech.h"
#include "easy_chat_group_endings.h"
#include "easy_chat_group_feelings.h"
#include "easy_chat_group_conditions.h"
#include "easy_chat_group_actions.h"
#include "easy_chat_group_lifestyle.h"
#include "easy_chat_group_hobbies.h"
#include "easy_chat_group_time.h"
#include "easy_chat_group_misc.h"
#include "easy_chat_group_adjectives.h"
#include "easy_chat_group_events.h"
#include "easy_chat_group_move_1.h"
#include "easy_chat_group_move_2.h"
#include "easy_chat_group_trendy_saying.h"
#include "easy_chat_group_pokemon2.h"
#endif

const u8 *const gEasyChatGroupWords[EC_NUM_GROUPS] = {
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

#if GERMAN
#include "german/easy_chat_words_by_letter.h"
#elif ITALIAN
#include "italian/easy_chat_words_by_letter.h"
#elif FRENCH
#include "french/easy_chat_words_by_letter.h"
#elif SPANISH
#include "spanish/easy_chat_words_by_letter.h"
#else
#include "easy_chat_words_by_letter.h"
#endif

const u8 gEasyChatGroupSizes[EC_NUM_GROUPS] = {
    [EC_GROUP_POKEMON]          = ARRAY_COUNT(gEasyChatGroup_Pokemon),
    [EC_GROUP_TRAINER]          = 19,
    [EC_GROUP_STATUS]           = 109,
    [EC_GROUP_BATTLE]           = 63,
    [EC_GROUP_GREETINGS]        = 42,
    [EC_GROUP_PEOPLE]           = 75,
    [EC_GROUP_VOICES]           = 63,
    [EC_GROUP_SPEECH]           = 60,
    [EC_GROUP_ENDINGS]          = 69,
    [EC_GROUP_FEELINGS]         = 69,
    [EC_GROUP_CONDITIONS]       = 69,
    [EC_GROUP_ACTIONS]          = 78,
    [EC_GROUP_LIFESTYLE]        = 45,
    [EC_GROUP_HOBBIES]          = 54,
    [EC_GROUP_TIME]             = 45,
    [EC_GROUP_MISC]             = 42,
    [EC_GROUP_ADJECTIVES]       = 36,
    [EC_GROUP_EVENTS]           = 22,
    [EC_GROUP_MOVE_1]           = ARRAY_COUNT(gEasyChatGroup_Move1),
    [EC_GROUP_MOVE_2]           = ARRAY_COUNT(gEasyChatGroup_Move2),
    [EC_GROUP_TRENDY_SAYING]    = NUM_TRENDY_SAYINGS,
    [EC_GROUP_POKEMON_NATIONAL] = ARRAY_COUNT(gEasyChatGroup_Pokemon2),
};

#if GERMAN
#include "german/easy_chat_group_pokemon_order.h"
#include "german/easy_chat_group_trainer_order.h"
#include "german/easy_chat_group_status_order.h"
#include "german/easy_chat_group_battle_order.h"
#include "german/easy_chat_group_greetings_order.h"
#include "german/easy_chat_group_people_order.h"
#include "german/easy_chat_group_voices_order.h"
#include "german/easy_chat_group_speech_order.h"
#include "german/easy_chat_group_endings_order.h"
#include "german/easy_chat_group_feelings_order.h"
#include "german/easy_chat_group_conditions_order.h"
#include "german/easy_chat_group_actions_order.h"
#include "german/easy_chat_group_lifestyle_order.h"
#include "german/easy_chat_group_hobbies_order.h"
#include "german/easy_chat_group_time_order.h"
#include "german/easy_chat_group_misc_order.h"
#include "german/easy_chat_group_adjectives_order.h"
#include "german/easy_chat_group_events_order.h"
#include "german/easy_chat_group_move_1_order.h"
#include "german/easy_chat_group_move_2_order.h"
#include "german/easy_chat_group_trendy_saying_order.h"
#include "german/easy_chat_group_pokemon2_order.h"
#elif ITALIAN
#include "italian/easy_chat_group_pokemon_order.h"
#include "italian/easy_chat_group_trainer_order.h"
#include "italian/easy_chat_group_status_order.h"
#include "italian/easy_chat_group_battle_order.h"
#include "italian/easy_chat_group_greetings_order.h"
#include "italian/easy_chat_group_people_order.h"
#include "italian/easy_chat_group_voices_order.h"
#include "italian/easy_chat_group_speech_order.h"
#include "italian/easy_chat_group_endings_order.h"
#include "italian/easy_chat_group_feelings_order.h"
#include "italian/easy_chat_group_conditions_order.h"
#include "italian/easy_chat_group_actions_order.h"
#include "italian/easy_chat_group_lifestyle_order.h"
#include "italian/easy_chat_group_hobbies_order.h"
#include "italian/easy_chat_group_time_order.h"
#include "italian/easy_chat_group_misc_order.h"
#include "italian/easy_chat_group_adjectives_order.h"
#include "italian/easy_chat_group_events_order.h"
#include "italian/easy_chat_group_move_1_order.h"
#include "italian/easy_chat_group_move_2_order.h"
#include "italian/easy_chat_group_trendy_saying_order.h"
#include "italian/easy_chat_group_pokemon2_order.h"
#elif FRENCH
#include "french/easy_chat_group_pokemon_order.h"
#include "french/easy_chat_group_trainer_order.h"
#include "french/easy_chat_group_status_order.h"
#include "french/easy_chat_group_battle_order.h"
#include "french/easy_chat_group_greetings_order.h"
#include "french/easy_chat_group_people_order.h"
#include "french/easy_chat_group_voices_order.h"
#include "french/easy_chat_group_speech_order.h"
#include "french/easy_chat_group_endings_order.h"
#include "french/easy_chat_group_feelings_order.h"
#include "french/easy_chat_group_conditions_order.h"
#include "french/easy_chat_group_actions_order.h"
#include "french/easy_chat_group_lifestyle_order.h"
#include "french/easy_chat_group_hobbies_order.h"
#include "french/easy_chat_group_time_order.h"
#include "french/easy_chat_group_misc_order.h"
#include "french/easy_chat_group_adjectives_order.h"
#include "french/easy_chat_group_events_order.h"
#include "french/easy_chat_group_move_1_order.h"
#include "french/easy_chat_group_move_2_order.h"
#include "french/easy_chat_group_trendy_saying_order.h"
#include "french/easy_chat_group_pokemon2_order.h"
#elif SPANISH
#include "spanish/easy_chat_group_pokemon_order.h"
#include "spanish/easy_chat_group_trainer_order.h"
#include "spanish/easy_chat_group_status_order.h"
#include "spanish/easy_chat_group_battle_order.h"
#include "spanish/easy_chat_group_greetings_order.h"
#include "spanish/easy_chat_group_people_order.h"
#include "spanish/easy_chat_group_voices_order.h"
#include "spanish/easy_chat_group_speech_order.h"
#include "spanish/easy_chat_group_endings_order.h"
#include "spanish/easy_chat_group_feelings_order.h"
#include "spanish/easy_chat_group_conditions_order.h"
#include "spanish/easy_chat_group_actions_order.h"
#include "spanish/easy_chat_group_lifestyle_order.h"
#include "spanish/easy_chat_group_hobbies_order.h"
#include "spanish/easy_chat_group_time_order.h"
#include "spanish/easy_chat_group_misc_order.h"
#include "spanish/easy_chat_group_adjectives_order.h"
#include "spanish/easy_chat_group_events_order.h"
#include "spanish/easy_chat_group_move_1_order.h"
#include "spanish/easy_chat_group_move_2_order.h"
#include "spanish/easy_chat_group_trendy_saying_order.h"
#include "spanish/easy_chat_group_pokemon2_order.h"
#else
#include "easy_chat_group_pokemon_order.h"
#include "easy_chat_group_trainer_order.h"
#include "easy_chat_group_status_order.h"
#include "easy_chat_group_battle_order.h"
#include "easy_chat_group_greetings_order.h"
#include "easy_chat_group_people_order.h"
#include "easy_chat_group_voices_order.h"
#include "easy_chat_group_speech_order.h"
#include "easy_chat_group_endings_order.h"
#include "easy_chat_group_feelings_order.h"
#include "easy_chat_group_conditions_order.h"
#include "easy_chat_group_actions_order.h"
#include "easy_chat_group_lifestyle_order.h"
#include "easy_chat_group_hobbies_order.h"
#include "easy_chat_group_time_order.h"
#include "easy_chat_group_misc_order.h"
#include "easy_chat_group_adjectives_order.h"
#include "easy_chat_group_events_order.h"
#include "easy_chat_group_move_1_order.h"
#include "easy_chat_group_move_2_order.h"
#include "easy_chat_group_trendy_saying_order.h"
#include "easy_chat_group_pokemon2_order.h"
#endif

const u16 *const gEasyChatGroupOrders[EC_NUM_GROUPS] = {
    [EC_GROUP_POKEMON]          = gEasyChatGroupOrder_Pokemon,
    [EC_GROUP_TRAINER]          = gEasyChatGroupOrder_Trainer,
    [EC_GROUP_STATUS]           = gEasyChatGroupOrder_Status,
    [EC_GROUP_BATTLE]           = gEasyChatGroupOrder_Battle,
    [EC_GROUP_GREETINGS]        = gEasyChatGroupOrder_Greetings,
    [EC_GROUP_PEOPLE]           = gEasyChatGroupOrder_People,
    [EC_GROUP_VOICES]           = gEasyChatGroupOrder_Voices,
    [EC_GROUP_SPEECH]           = gEasyChatGroupOrder_Speech,
    [EC_GROUP_ENDINGS]          = gEasyChatGroupOrder_Endings,
    [EC_GROUP_FEELINGS]         = gEasyChatGroupOrder_Feelings,
    [EC_GROUP_CONDITIONS]       = gEasyChatGroupOrder_Conditions,
    [EC_GROUP_ACTIONS]          = gEasyChatGroupOrder_Actions,
    [EC_GROUP_LIFESTYLE]        = gEasyChatGroupOrder_Lifestyle,
    [EC_GROUP_HOBBIES]          = gEasyChatGroupOrder_Hobbies,
    [EC_GROUP_TIME]             = gEasyChatGroupOrder_Time,
    [EC_GROUP_MISC]             = gEasyChatGroupOrder_Misc,
    [EC_GROUP_ADJECTIVES]       = gEasyChatGroupOrder_Adjectives,
    [EC_GROUP_EVENTS]           = gEasyChatGroupOrder_Events,
    [EC_GROUP_MOVE_1]           = gEasyChatGroupOrder_Move1,
    [EC_GROUP_MOVE_2]           = gEasyChatGroupOrder_Move2,
    [EC_GROUP_TRENDY_SAYING]    = gEasyChatGroupOrder_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = gEasyChatGroupOrder_Pokemon2,
};

static const u8 *const sEasyChatGroupNamePointers[EC_NUM_GROUPS] = {
    [EC_GROUP_POKEMON]          = gEasyChatGroupName_Pokemon,
    [EC_GROUP_TRAINER]          = gEasyChatGroupName_Trainer,
    [EC_GROUP_STATUS]           = gEasyChatGroupName_Status,
    [EC_GROUP_BATTLE]           = gEasyChatGroupName_Battle,
    [EC_GROUP_GREETINGS]        = gEasyChatGroupName_Greetings,
    [EC_GROUP_PEOPLE]           = gEasyChatGroupName_People,
    [EC_GROUP_VOICES]           = gEasyChatGroupName_Voices,
    [EC_GROUP_SPEECH]           = gEasyChatGroupName_Speech,
    [EC_GROUP_ENDINGS]          = gEasyChatGroupName_Endings,
    [EC_GROUP_FEELINGS]         = gEasyChatGroupName_Feelings,
    [EC_GROUP_CONDITIONS]       = gEasyChatGroupName_Conditions,
    [EC_GROUP_ACTIONS]          = gEasyChatGroupName_Actions,
    [EC_GROUP_LIFESTYLE]        = gEasyChatGroupName_Lifestyle,
    [EC_GROUP_HOBBIES]          = gEasyChatGroupName_Hobbies,
    [EC_GROUP_TIME]             = gEasyChatGroupName_Time,
    [EC_GROUP_MISC]             = gEasyChatGroupName_Misc,
    [EC_GROUP_ADJECTIVES]       = gEasyChatGroupName_Adjectives,
    [EC_GROUP_EVENTS]           = gEasyChatGroupName_Events,
    [EC_GROUP_MOVE_1]           = gEasyChatGroupName_Move1,
    [EC_GROUP_MOVE_2]           = gEasyChatGroupName_Move2,
    [EC_GROUP_TRENDY_SAYING]    = gEasyChatGroupName_TrendySaying,
    [EC_GROUP_POKEMON_NATIONAL] = gEasyChatGroupName_Pokemon2,
};
