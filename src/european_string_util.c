#include "global.h"
#include "battle.h"
#include "data.h"
#include "international_string_util.h"
#include "pokemon.h"
#include "battle_tower.h"
#include "ewram.h"
#include "constants/trainers.h"

#include "battle_message.h"
#include "battle_setup.h"
#include "constants/characters.h"
#include "constants/battle_string_ids.h"
#include "string_util.h"
#include "strings.h"

#if !ENGLISH

const u8 *GetLocalizedSchoolKidTrainerClassName(u8 gender)
{
#if ITALIAN
    const u8 *name;
    if (gender == MALE)
    {
        gender = TRAINER_CLASS_SCHOOL_KID;
        name = gTrainerClassNames[gender];
    }
    else
        name = gText_TrainerClassSchoolKidFemale;
    return name;
#else
    if (gender)
        gender++;
    gender = TRAINER_CLASS_SCHOOL_KID;
    return gTrainerClassNames[gender];
#endif
}

const u8 *GetLocalizedRivalTrainerClassName(u8 gender)
{
#if SPANISH
    const u8 *name;
    if (gender == MALE)
    {
        gender = TRAINER_CLASS_RIVAL;
        name = gTrainerClassNames[gender];
    }
    else
        name = gText_TrainerClassRivalFemale;
    return name;
#else
    if (gender)
        gender++;
    gender = TRAINER_CLASS_RIVAL;
    return gTrainerClassNames[gender];
#endif
}

const u8 *GetLocalizedLeaderTrainerClassName(u8 gender)
{
#if ITALIAN || SPANISH
    const u8 *name;
    if (gender == MALE)
    {
        gender = TRAINER_CLASS_LEADER;
        name = gTrainerClassNames[gender];
    }
    else
        name = gText_TrainerClassLeaderPair;
    return name;
#else
    if (gender)
        gender++;
    gender = TRAINER_CLASS_LEADER;
    return gTrainerClassNames[gender];
#endif
}

const u8 *GetLocalizedTrainerClassName(s32 trainerSource, u32 trainerId)
{
    const u8 *name;
    u8 trainerClass, facilityClass, genderOrMusicId;

    switch (trainerSource)
    {
    case TRAINER_SECRET_BASE:
        trainerClass = GetSecretBaseTrainerClass();
        genderOrMusicId = eSecretBaseRecord->gender;
        if (trainerClass == TRAINER_CLASS_SCHOOL_KID)
            name = GetLocalizedSchoolKidTrainerClassName(genderOrMusicId);
        else
            name = gTrainerClassNames[trainerClass];
        break;
    case BATTLE_TYPE_BATTLE_TOWER:
        facilityClass = GetBattleTowerTrainerFacilityClass();
        trainerClass = GetBattleTowerOpponentClass();
        if (facilityClass == FACILITY_CLASS_SCHOOL_KID_F)
            name = GetLocalizedSchoolKidTrainerClassName(FEMALE);
        else if (facilityClass == FACILITY_CLASS_MAY_1 || facilityClass == FACILITY_CLASS_MAY_2 || facilityClass == FACILITY_CLASS_MAY_3)
            name = GetLocalizedRivalTrainerClassName(FEMALE);
        else
            name = gTrainerClassNames[trainerClass];
        break;
    case BATTLE_TYPE_EREADER_TRAINER:
        facilityClass = GetEreaderTrainerFacilityClass();
        trainerClass = GetEreaderTrainerClassId();
        if (facilityClass == FACILITY_CLASS_SCHOOL_KID_F)
            name = GetLocalizedSchoolKidTrainerClassName(FEMALE);
        else if (facilityClass == FACILITY_CLASS_MAY_1 || facilityClass == FACILITY_CLASS_MAY_2 || facilityClass == FACILITY_CLASS_MAY_3)
            name = GetLocalizedRivalTrainerClassName(FEMALE);
        else
            name = gTrainerClassNames[trainerClass];
        break;
    default:
        trainerClass = gTrainers[trainerId].trainerClass;
        genderOrMusicId = GetTrainerEncounterMusicId(trainerId);
        if (trainerClass == TRAINER_CLASS_SCHOOL_KID)
            name = GetLocalizedSchoolKidTrainerClassName(genderOrMusicId);
        else if (trainerClass == TRAINER_CLASS_RIVAL && genderOrMusicId == TRAINER_ENCOUNTER_MUSIC_FEMALE)
            name = GetLocalizedRivalTrainerClassName(FEMALE);
        else if (trainerClass == TRAINER_CLASS_LEADER)
        {
            if (gTrainers[trainerId].doubleBattle == TRUE)
                genderOrMusicId = FEMALE;
            else
                genderOrMusicId = MALE;
            name = GetLocalizedLeaderTrainerClassName(genderOrMusicId);
        }
        else
            name = gTrainerClassNames[trainerClass];
        break;
    }
    return name;
}

#if FRENCH || SPANISH
static void SwapTrainerClassAndName(void)
{
    u32 i = 0;
    u32 state = 0;

    for (; gStringVar3[i] != EOS; i++)
    {
        if (gStringVar3[i] == PLACEHOLDER_BEGIN)
        {
            switch (state)
            {
            case 0:
                if ((gStringVar3 + 1)[i] == B_TXT_TRAINER1_CLASS)
                {
                    (gStringVar3 + 1)[i] = B_TXT_TRAINER1_NAME;
                    state++;
                    i++;
                }
                break;
            case 1:
                if ((gStringVar3 + 1)[i] == B_TXT_TRAINER1_NAME)
                {
                    (gStringVar3 + 1)[i] = B_TXT_TRAINER1_CLASS;
                    return;
                }
                break;
            }
        }
    }
}
#endif

const u8 *GetLocalizedBattleString(u16 stringId, const u8 *battleString)
{
#if FRENCH || SPANISH
    if ((gBattleTypeFlags & BATTLE_TYPE_TRAINER) || (gBattleTypeFlags & BATTLE_TYPE_DOUBLE))
    {
        if (gTrainers[gTrainerBattleOpponent_A].trainerClass == TRAINER_CLASS_TEAM_AQUA
         || gTrainers[gTrainerBattleOpponent_A].trainerClass == TRAINER_CLASS_TEAM_MAGMA)
        {
            switch (stringId)
            {
            case STRINGID_TRAINER1USEDITEM:
                StringCopy(gStringVar3, battleString);
                SwapTrainerClassAndName();
                battleString = gStringVar3;
                // fall through
            case STRINGID_ENEMYABOUTTOSWITCHPKMN:
            case STRINGID_PLAYERDEFEATEDTRAINER1:
            case 0xFFFF:
                StringCopy(gStringVar3, battleString);
                SwapTrainerClassAndName();
                battleString = gStringVar3;
                return battleString;
            default:
                return battleString;
            }
        }
    }
#endif
    return battleString;
}

#endif
