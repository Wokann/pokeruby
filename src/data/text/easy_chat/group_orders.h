#ifndef DATA_TEXT_EASY_CHAT_GROUP_ORDERS
#define DATA_TEXT_EASY_CHAT_GROUP_ORDERS

#include "groups/pokemon/order.h"
#include "groups/trainer/order.h"
#include "groups/status/order.h"
#include "groups/battle/order.h"
#include "groups/greetings/order.h"
#include "groups/people/order.h"
#include "groups/voices/order.h"
#include "groups/speech/order.h"
#include "groups/endings/order.h"
#include "groups/feelings/order.h"
#include "groups/conditions/order.h"
#include "groups/actions/order.h"
#include "groups/lifestyle/order.h"
#include "groups/hobbies/order.h"
#include "groups/time/order.h"
#include "groups/misc/order.h"
#include "groups/adjectives/order.h"
#include "groups/events/order.h"
#include "groups/move_1/order.h"
#include "groups/move_2/order.h"
#include "groups/trendy_saying/order.h"
#include "groups/pokemon_2/order.h"

const u16 * gEasyChatGroupOrders[EC_NUM_GROUPS] = {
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
#endif // DATA_TEXT_EASY_CHAT_GROUP_ORDERS
