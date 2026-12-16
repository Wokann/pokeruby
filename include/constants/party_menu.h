#ifndef GUARD_CONSTANTS_PARTY_MENU_H
#define GUARD_CONSTANTS_PARTY_MENU_H

#define PARTY_NOTHING_CHOSEN 0xFF

#define AILMENT_NONE  0
#define AILMENT_PSN   1
#define AILMENT_PRZ   2
#define AILMENT_SLP   3
#define AILMENT_FRZ   4
#define AILMENT_BRN   5
#define AILMENT_PKRS  6
#define AILMENT_FNT   7

#define PARTY_LAYOUT_SINGLE          0
#define PARTY_LAYOUT_DOUBLE          1
#define PARTY_LAYOUT_MULTI           2
#define PARTY_LAYOUT_MULTI_SHOWCASE  3  // The layout during the screen that appears just before a multi battle
#define PARTY_LAYOUT_COUNT           4
#define KEEP_BATTLE_TYPE_FLAGS       0xFF

#define PARTY_MENU_TYPE_FIELD                     0
#define PARTY_MENU_TYPE_IN_BATTLE                 1
#define PARTY_MENU_TYPE_CONTEST                   2
#define PARTY_MENU_TYPE_CHOOSE_MON                3
#define PARTY_MENU_TYPE_CHOOSE_HALF               4  // multi battles, eReader battles, and Battle Tower
#define PARTY_MENU_TYPE_MULTI_SHOWCASE            5
#define PARTY_MENU_TYPE_DAYCARE                   6
#define PARTY_MENU_TYPE_MOVE_RELEARNER            7

#define PARTY_ACTION_CHOOSE_MON         0
#define PARTY_ACTION_SEND_OUT           1
#define PARTY_ACTION_CANT_SWITCH        2
#define PARTY_ACTION_USE_ITEM           3
#define PARTY_ACTION_ABILITY_PREVENTS   4
#define PARTY_ACTION_GIVE_ITEM          5

// Results shared by the field and battle party menus.
enum
{
    PARTY_MENU_RESULT_NONE,
    PARTY_MENU_RESULT_SUCCESS,
    PARTY_MENU_RESULT_WRITE_MAIL,
};

// Ruby/Sapphire party message IDs differ from Emerald's table positions.
#define PARTY_MSG_CHOOSE_MON                0
#define PARTY_MSG_MOVE_TO_WHERE             1
#define PARTY_MSG_TEACH_WHICH_MON_2         2
#define PARTY_MSG_USE_ON_WHICH_MON          3
#define PARTY_MSG_GIVE_TO_WHICH_MON         4
#define PARTY_MSG_DO_WHAT_WITH_MON          5
#define PARTY_MSG_NOTHING_TO_CUT            6
#define PARTY_MSG_CANT_SURF_HERE            7
#define PARTY_MSG_ALREADY_SURFING           8
#define PARTY_MSG_CANT_USE_HERE             9
#define PARTY_MSG_RESTORE_WHICH_MOVE        10
#define PARTY_MSG_BOOST_PP_WHICH_MOVE       11
#define PARTY_MSG_EMPTY                     12
#define PARTY_MSG_DO_WHAT_WITH_ITEM         13
#define PARTY_MSG_NO_MON_FOR_BATTLE         14
#define PARTY_MSG_CHOOSE_MON_2              15
#define PARTY_MSG_NOT_ENOUGH_HP             16
#define PARTY_MSG_THREE_MONS_ARE_NEEDED     17
#define PARTY_MSG_MONS_CANT_BE_SAME         18
#define PARTY_MSG_NO_SAME_HOLD_ITEMS        19
#define PARTY_MSG_TEACH_WHICH_MON           20
#define PARTY_MSG_NONE                      0xFF

// Each party box description occupies two rows of seven tiles.
#define PARTYBOX_DESC_SIZE        (7 * 2)
#define PARTYBOX_DESC_NO_USE      (0 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_FIRST       (2 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_SECOND      (3 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_THIRD       (4 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_GENDERLESS  (5 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_MALE        (6 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_FEMALE      (7 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_ABLE        (8 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_NOT_ABLE    (9 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_ABLE_2      (10 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_NOT_ABLE_2  (11 * PARTYBOX_DESC_SIZE)
#define PARTYBOX_DESC_LEARNED     (12 * PARTYBOX_DESC_SIZE)

#endif // GUARD_CONSTANTS_PARTY_MENU_H
