#ifndef DATA_TEXT_EASY_CHAT_GROUP_SIZES
#define DATA_TEXT_EASY_CHAT_GROUP_SIZES

u8 gEasyChatGroupSizes[EC_NUM_GROUPS] = {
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

#endif // DATA_TEXT_EASY_CHAT_GROUP_SIZES
