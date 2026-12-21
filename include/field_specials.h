#ifndef GUARD_FIELD_SPECIALS_H
#define GUARD_FIELD_SPECIALS_H

#include "constants/field_specials.h"

extern bool8 gBikeCyclingChallenge;
extern u8 gBikeCollisions;

extern const u8 gFanClubMemberIds_Gain[NUM_TRAINER_FAN_CLUB_MEMBERS];
extern const u8 gFanClubMemberIds_Lose[NUM_TRAINER_FAN_CLUB_MEMBERS];

u8 GetLeadMonIndex(void);
void UpdateTrainerFansAfterLinkBattle(void);
bool32 CountSSTidalStep(u16 delta);
u8 GetSSTidalLocation(s8 *mapGroup, s8 *mapNum, s16 *x, s16 *y);
void ScriptAddElevatorMenuItem(u8 floorTextId, u8 mapGroup, u8 mapNum, u8 unused);
void ScriptShowElevatorMenu(void);
u8 TryGainNewFanFromCounter(u8 incrementId);
void SetShoalItemFlag(u16 unused);
void ResetCyclingRoadChallengeData(void);
void ResetFanClub(void);
u16 GetSlotMachineId(void);
void UpdateTrainerFanClubGameClear(void);
int PlayerGainRandomTrainerFan(void);
int PlayerLoseRandomTrainerFan(void);

#endif // GUARD_FIELD_SPECIALS_H
