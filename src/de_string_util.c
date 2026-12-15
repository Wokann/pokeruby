#include "global.h"
#include "battle.h"
#include "data.h"
#include "international_string_util.h"
#include "pokemon.h"
#include "battle_tower.h"
#include "ewram.h"
#include "constants/trainers.h"

#if GERMAN

const u8 *GetGermanSchoolKidTrainerClassName(u8 gender)
{
    if (gender)
        gender++;
    gender = TRAINER_CLASS_SCHOOL_KID;
    return gTrainerClassNames[gender];
}

const u8 *GetGermanRivalTrainerClassName(u8 gender)
{
    if (gender)
        gender++;
    gender = TRAINER_CLASS_RIVAL;
    return gTrainerClassNames[gender];
}

const u8 *GetGermanLeaderTrainerClassName(u8 gender)
{
    if (gender)
        gender++;
    gender = TRAINER_CLASS_LEADER;
    return gTrainerClassNames[gender];
}

const u8 *GetGermanTrainerClassName(s32 trainerSource, u32 trainerId)
{
    const u8 *name;
    u8 trainerClass, facilityClass, genderOrMusicId;

    switch (trainerSource)
    {
    case TRAINER_SECRET_BASE:
        trainerClass = GetSecretBaseTrainerClass();
        genderOrMusicId = eSecretBaseRecord->gender;
        if (trainerClass == TRAINER_CLASS_SCHOOL_KID)
            name = GetGermanSchoolKidTrainerClassName(genderOrMusicId);
        else
            name = gTrainerClassNames[trainerClass];
        break;
    case BATTLE_TYPE_BATTLE_TOWER:
        facilityClass = GetBattleTowerTrainerFacilityClass();
        trainerClass = GetBattleTowerOpponentClass();
        if (facilityClass == FACILITY_CLASS_SCHOOL_KID_F)
            name = GetGermanSchoolKidTrainerClassName(FEMALE);
        else if (facilityClass == FACILITY_CLASS_MAY_1 || facilityClass == FACILITY_CLASS_MAY_2 || facilityClass == FACILITY_CLASS_MAY_3)
            name = GetGermanRivalTrainerClassName(FEMALE);
        else
            name = gTrainerClassNames[trainerClass];
        break;
    case BATTLE_TYPE_EREADER_TRAINER:
        facilityClass = GetEreaderTrainerFacilityClass();
        trainerClass = GetEreaderTrainerClassId();
        if (facilityClass == FACILITY_CLASS_SCHOOL_KID_F)
            name = GetGermanSchoolKidTrainerClassName(FEMALE);
        else if (facilityClass == FACILITY_CLASS_MAY_1 || facilityClass == FACILITY_CLASS_MAY_2 || facilityClass == FACILITY_CLASS_MAY_3)
            name = GetGermanRivalTrainerClassName(FEMALE);
        else
            name = gTrainerClassNames[trainerClass];
        break;
    default:
        trainerClass = gTrainers[trainerId].trainerClass;
        genderOrMusicId = GetTrainerEncounterMusicId(trainerId);
        if (trainerClass == TRAINER_CLASS_SCHOOL_KID)
            name = GetGermanSchoolKidTrainerClassName(genderOrMusicId);
        else if (trainerClass == TRAINER_CLASS_RIVAL && genderOrMusicId == TRAINER_ENCOUNTER_MUSIC_FEMALE)
            name = GetGermanRivalTrainerClassName(FEMALE);
        else if (trainerClass == TRAINER_CLASS_LEADER)
        {
            if (gTrainers[trainerId].doubleBattle == TRUE)
                genderOrMusicId = FEMALE;
            else
                genderOrMusicId = MALE;
            name = GetGermanLeaderTrainerClassName(genderOrMusicId);
        }
        else
            name = gTrainerClassNames[trainerClass];
        break;
    }
    return name;
}

const u8 *GetGermanBattleString(u32 unusedStringId, const u8 *battleString)
{
    return battleString;
}

#endif
