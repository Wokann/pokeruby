#ifndef GUARD_POKEMON_MENU_H
#define GUARD_POKEMON_MENU_H

#include "main.h"
#include "menu.h"

extern u8 gMonMenuSelection;

void HandleDefaultPartyMenu(u8 taskId);
void SetTaskToWaitForLinkRecvQueueSpace(u32 taskId);
void DrawPartyPopupMenu(u8 left, u8 top, u8 width, u8 noOfOptions, const struct MenuAction2 *menuActions, const u8 *order);
void DoPokemonMenu_Switch(u8 taskId);
void Task_HandlePartyMenuItemUseInput(u8 taskId);
void Task_ExitPartyMenuToBag(u8 taskId);
void CB2_ReturnToPartyMenuWhileLearningMove(void);
void Debug_TryUseWaterfall(void);
void CB2_GiveHoldItem(void);

#endif // GUARD_POKEMON_MENU_H
