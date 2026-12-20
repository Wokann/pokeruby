#include "global.h"
#include "battle.h"
#include "battle_tower.h"
#include "constants/battle_tower.h"
#include "menu.h"
#include "start_menu.h"

static u8 SogabeDebugMenu_SetRound(void);
static u8 SogabeDebugMenu_HandleInput(void);

const u8 gText_Sogabe1stRound[] = _("1st round");
const u8 gText_Sogabe2ndRound[] = _("2nd round");
const u8 gText_Sogabe3rdRound[] = _("3rd round");
const u8 gText_Sogabe4thRound[] = _("4th round");
const u8 gText_Sogabe5thRound[] = _("5th round");
const u8 gText_Sogabe6thRound[] = _("6th round");
const u8 gText_Sogabe7thRound[] = _("7th round");
const u8 gText_Sogabe8thRound[] = _("8th round");


const struct MenuAction gSogabeBattleTowerRoundMenuActions[] = {
    {gText_Sogabe1stRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe2ndRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe3rdRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe4thRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe5thRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe6thRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe7thRound, {.u8_void = SogabeDebugMenu_SetRound}},
    {gText_Sogabe8thRound, {.u8_void = SogabeDebugMenu_SetRound}}
};

int InitSogabeDebugMenu(void)
{
    Menu_EraseScreen();
    Menu_DrawStdWindowFrame(0, 0, 16, 18);
    PrintMenuActionTextsAtPos(2, 1, ARRAY_COUNT(gSogabeBattleTowerRoundMenuActions), gSogabeBattleTowerRoundMenuActions);
    InitMenu(0, 1, 1, ARRAY_COUNT(gSogabeBattleTowerRoundMenuActions), 0, 15);
    gMenuCallback = SogabeDebugMenu_HandleInput;
    return FALSE;
}

static u8 SogabeDebugMenu_HandleInput(void)
{
    s8 result = Menu_ProcessInput();
    if (result == MENU_NOTHING_CHOSEN)
    {
        return FALSE;
    }
    else if (result == MENU_B_PRESSED)
    {
        CloseMenu();
        return TRUE;
    }
    else
    {
        gBattleCommunication[0] = result;
        gMenuCallback = gSogabeBattleTowerRoundMenuActions[result].func.u8_void;
        return FALSE;
    }
}

static u8 SogabeDebugMenu_SetRound(void)
{
    gSaveBlock2.battleTower.challengeStatus[BATTLE_TOWER_LVL_50] = BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES;
    gSaveBlock2.battleTower.challengeStatus[BATTLE_TOWER_LVL_100] = BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES;
    gSaveBlock2.battleTower.curStreakChallengesNum[BATTLE_TOWER_LVL_50] = gBattleCommunication[0] + 1;
    gSaveBlock2.battleTower.curStreakChallengesNum[BATTLE_TOWER_LVL_100] = gBattleCommunication[0] + 1;
    gSaveBlock2.battleTower.curChallengeBattleNum[BATTLE_TOWER_LVL_50] = 1;
    gSaveBlock2.battleTower.curChallengeBattleNum[BATTLE_TOWER_LVL_100] = 1;
    CloseMenu();
    return TRUE;
}
