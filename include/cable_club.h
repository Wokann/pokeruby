#ifndef GUARD_CABLE_CLUB_H
#define GUARD_CABLE_CLUB_H

#include "task.h"
#include "constants/cable_club.h"

void TryBattleLinkup(void);
void TryTradeLinkup(void);
void TryRecordMixLinkup(void);
void ValidateMixingGameLanguage(void);
void TryBerryBlenderLinkup(void);
void TryContestGModeLinkup(void);
void CableClubSaveGame(void);
void CleanupLinkRoomState(void);
void ExitLinkRoom(void);
void PlayerEnteredTradeSeat(void);
void Script_StartWiredTrade(void);
void ColosseumPlayerSpotTriggered(void);
void Script_ShowLinkTrainerCard(void);
void CreateTask_EnterCableClubSeat(TaskFunc followupFunc);
u8 CreateTask_ReestablishCableClubLink(void);
void CB2_ReturnFromCableClubBattle(void);
void Task_WaitForLinkPlayerConnection(u8 taskId);
bool32 GetLinkTrainerCardColor(u8 linkPlayerIndex);
#if DEBUG
void Debug_SetLinkBlockReceivedFlag(u8 linkPlayerId);
#endif

#endif //GUARD_CABLE_CLUB_H
