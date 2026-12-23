#include "global.h"
#include "ewram.h"
#include "fldeff.h"
#include "menu.h"
#include "party_menu.h"
#include "pokemon.h"
#include "sound.h"
#include "sprite.h"
#include "strings.h"
#include "task.h"
#include "constants/party_menu.h"
#include "constants/songs.h"

static void Task_TryUseSoftboiledOnPartyMon(u8 taskId);
static void Task_ChooseNewMonForSoftboiled(u8 taskId);
static void Task_FinishSoftboiled(u8 taskId);
static void CantUseSoftboiledOnMon(u8 taskId);

bool8 SetUpFieldMove_SoftBoiled(void)
{
    u16 maxHp;
    u16 hp;
    u16 minHp;

    maxHp = GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_MAX_HP);
    hp = GetMonData(&gPlayerParty[gMonMenuSelection], MON_DATA_HP);

    minHp = (maxHp / 5);
    // At exactly the HP cost, the transfer can leave the user with 0 HP.
    if (hp >= minHp)
        return TRUE;
    return FALSE;
}

void ChooseMonForSoftboiled(u8 taskId)
{
    ePartyMenu.twoMonActionCallback = Task_TryUseSoftboiledOnPartyMon;
    ePartyMenu2.pmTwoMonActionPromptTextId = PARTY_MSG_USE_ON_WHICH_MON;
    DoPokemonMenu_Switch(taskId);
}

#define tMaxHP   data[10]
#define tStartHP data[11]
#define tHPToAdd data[12]

static void Task_TryUseSoftboiledOnPartyMon(u8 taskId)
{
    u8 userPartyId, recipientPartyId;
    u16 hp;
    struct Pokemon *pokemon;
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

    // Deduct HP from the user before restoring the recipient's HP.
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

static void Task_ChooseNewMonForSoftboiled(u8 taskId)
{
    if (gPartyMenuMessage_IsPrinting)
        return;
    Menu_EraseWindowRect(PARTY_MSG_WINDOW_LEFT, 14, PARTY_MSG_WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
    PrintPartyMenuPromptText(PARTY_MSG_USE_ON_WHICH_MON, 0);
    gTasks[taskId].func = HandlePartyMenuSwitchPokemonInput;
}

static void CantUseSoftboiledOnMon(u8 taskId)
{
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
    Menu_EraseWindowRect(PARTY_MSG_WINDOW_LEFT, 14, PARTY_MSG_WINDOW_RIGHT, DISPLAY_TILE_HEIGHT - 1);
    PrintPartyMenuPromptText(PARTY_MSG_CHOOSE_MON, 0);
    SwitchTaskToFollowupFunc(ePartyMenu.partyMenuTaskId);
}
