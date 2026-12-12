#ifndef GUARD_CHOOSE_PARTY_H
#define GUARD_CHOOSE_PARTY_H

void InitChooseHalfPartyForBattle(void);
void InitChooseBattleTowerParty(void);
bool8 SetupBattleTowerPartyMenu(void);
void HandleBattleTowerPartyMenu(u8 taskId);
bool8 SetupLinkMultiBattlePartyMenu(void);
void Task_InitMultiPartnerPartySlideIn(u8 taskId);
void HandleDaycarePartyMenu(u8 taskId);
void StartPartyMenuExitToField(u8 taskId);
#if DEBUG
void Debug_CopyLastThreePartyMonsToMultiPartnerParty(void);
#endif

#endif // GUARD_CHOOSE_PARTY_H
