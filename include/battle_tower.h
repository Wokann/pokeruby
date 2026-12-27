#ifndef GUARD_BATTLE_TOWER_H
#define GUARD_BATTLE_TOWER_H

#include "constants/battle_tower.h"

struct RSBattleTowerRecord // record mixing
{
    /*0x00*/ u8 lvlMode; // 0 = level 50, 1 = level 100
    /*0x01*/ u8 facilityClass;
    /*0x02*/ u16 winStreak;
    /*0x04*/ u8 name[PLAYER_NAME_LENGTH + 1];
    /*0x0C*/ u8 trainerId[TRAINER_ID_LENGTH];
    /*0x10*/ u16 greeting[EASY_CHAT_BATTLE_WORDS_COUNT];
    /*0x1C*/ struct BattleTowerPokemon party[BATTLE_TOWER_PARTY_SIZE];
    /*0xA0*/ u32 checksum;
};

struct BattleTowerTrainer
{
    /*0x00*/ u8 facilityClass;
    /*0x01*/ u8 trainerName[PLAYER_NAME_LENGTH + 1];
    /*0x09*/ u8 teamFlags;
             u8 filler0A[2];
    /*0x0C*/ u16 speechBefore[EASY_CHAT_BATTLE_WORDS_COUNT];
};

struct FacilityMon
{
    /*0x00*/ u16 species;
    /*0x02*/ u8 itemTableId; // entry in sBattleTowerHeldItems
    /*0x03*/ u8 teamFlags;
    /*0x04*/ u16 moves[MAX_MON_MOVES];
    /*0x0C*/ u8 evSpread;
    /*0x0D*/ u8 nature; // Not used by FillBattleTowerTrainerParty.
};

extern const u16 gBattleTowerBannedSpecies[];
extern const u8 gTowerMaleFacilityClasses[30];
extern const u8 gTowerMaleTrainerGfxIds[30];
extern const u8 gTowerFemaleFacilityClasses[20];
extern const u8 gTowerFemaleTrainerGfxIds[20];

void SetBattleTowerTrainerGfxId(u8 trainerId);
void SetEReaderTrainerGfxId(void);
void PutNewBattleTowerRecord(struct RSBattleTowerRecord *record);
u8 GetBattleTowerTrainerFrontSpriteId(void);
u8 GetBattleTowerOpponentClass(void);
void GetBattleTowerTrainerName(u8 *dest);
void BattleTowerSpeechToString(const u16 *words);
void DoSpecialTrainerBattle(void);
void CalcRubyBattleTowerChecksum(struct RSBattleTowerRecord *record);
u16 GetCurrentBattleTowerWinStreak(u8 lvlMode);
u8 GetEreaderTrainerFrontSpriteId(void);
u8 GetEreaderTrainerClassId(void);
void GetEreaderTrainerName(u8 *trainerName);
void ValidateEReaderTrainer(void);
void ClearEReaderTrainer(struct BattleTowerEReaderTrainer *ereaderTrainer);
void SetEReaderTrainerChecksum(struct BattleTowerEReaderTrainer *ereaderTrainer);
void CopyEReaderTrainerGreeting(void);
void TryHideBattleTowerReporter(void);

#if !ENGLISH
u8 GetBattleTowerTrainerFacilityClass(void);
u8 GetEreaderTrainerFacilityClass(void);
#endif

#endif //GUARD_BATTLE_TOWER_H
