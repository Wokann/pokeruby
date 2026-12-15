#include "global.h"
#include "fldeff.h"
#include "menu.h"
#include "party_menu.h"
#include "pokemon.h"
#include "pokemon_menu.h"
#include "constants/songs.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "task.h"
#include "ewram.h"

#if ENGLISH
#define WINDOW_LEFT 3
#define WINDOW_RIGHT 26
#elif GERMAN
#define WINDOW_LEFT 0
#define WINDOW_RIGHT 29
#endif

// Static
static void Task_TryUseSoftboiledOnPartyMon(u8 taskId);
static void Task_ChooseNewMonForSoftboiled(u8 taskId);
static void CantUseSoftboiledOnMon(u8 taskId);
static void Task_FinishSoftboiled(u8 taskId);

bool8 SetUpFieldMove_SoftBoiled(void) {
    u16 maxHp;
    u16 hp;
    u16 minHp;

    maxHp = GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_MAX_HP);
    hp = GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HP);

    minHp = (maxHp / 5);
    if (hp >= minHp)
    {
        return TRUE;
    }

    return FALSE;
}

void ChooseMonForSoftboiled(u8 taskId) {
    ePartyMenu.twoMonActionCallback = Task_TryUseSoftboiledOnPartyMon;
    ePartyMenu2.pmTwoMonActionPromptTextId = PARTY_MSG_USE_ON_WHICH_MON;
    DoPokemonMenu_Switch(taskId);
}

#define tMaxHP   data[10]
#define tStartHP data[11]
#define tHPToAdd data[12]

static void Task_TryUseSoftboiledOnPartyMon(u8 taskId) {
    u8 userPartyId, recipientPartyId;
    u16 hp;
    struct Pokemon *pokemon;
    //struct Task *task;

    struct Sprite *sprites = gSprites;

    userPartyId = sprites[ePartyMenu.slotId].data[0];
    recipientPartyId = sprites[ePartyMenu.slotId2].data[0];

    if (userPartyId > PARTY_SIZE - 1 || recipientPartyId > PARTY_SIZE - 1)
    {
        CancelTwoMonAction(taskId);
        return;
    }

    gPartyMenu.pokemon = &gPlayerParty[sprites[ePartyMenu.slotId2].data[0]];
    hp = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);

    if (hp == 0 || userPartyId == recipientPartyId || GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP) == hp)
    {
        CantUseSoftboiledOnMon(taskId);
        return;
    }

    PlaySE(SE_USE_ITEM);

    gPartyMenu.primarySelectedMonIndex = gSprites[ePartyMenu.slotId].data[0];

    pokemon = &gPlayerParty[gPartyMenu.primarySelectedMonIndex];
    gPartyMenu.pokemon = pokemon;
    gPartyMenu.secondarySelectedIndex = 0;
    gPartyMenu.hpBarAnimationState = -0x8000;
    gPartyMenu.followupCallback = Task_FinishSoftboiled;


    gTasks[taskId].tMaxHP = GetMonData(gPartyMenu.pokemon, MON_DATA_MAX_HP);
    gTasks[taskId].tStartHP = GetMonData(gPartyMenu.pokemon, MON_DATA_HP);
    gTasks[taskId].tHPToAdd = gTasks[taskId].tMaxHP / 5;

    PartyMenuEraseMsgBoxAndFrame();
    gTasks[taskId].func = Task_SoftboiledReduceUserHp;
    ePartyMenu2.pmPartyMenuHpBarValue = gTasks[taskId].tStartHP;
}

#undef tMaxHP
#undef tStartHP
#undef tHPToAdd

static void Task_ChooseNewMonForSoftboiled(u8 taskId) {
    if (gPartyMenuMessage_IsPrinting)
    {
        return;
    }

    Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
    PrintPartyMenuPromptText(PARTY_MSG_USE_ON_WHICH_MON, 0);
    gTasks[taskId].func = HandlePartyMenuSwitchPokemonInput;
}

static void CantUseSoftboiledOnMon(u8 taskId) {
    gPartyMenuActionResult = PARTY_MENU_RESULT_NONE;
    PartyMenuEraseMsgBoxAndFrame();
    DisplayPartyMenuMessage(gText_CantBeUsedOnPkmn, TRUE);
    gTasks[taskId].func = Task_ChooseNewMonForSoftboiled;
}

static void Task_FinishSoftboiled(u8 taskId)
{
    RestoreTwoMonActionPalettes();
    ePartyMenu2.backgroundRedrawState = 2;
    DestroySprite(&gSprites[ePartyMenu.slotId]);
    Menu_EraseWindowRect(WINDOW_LEFT, 14, WINDOW_RIGHT, 19);
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
    SwitchTaskToFollowupFunc(ePartyMenu.partyMenuTaskId);
}
