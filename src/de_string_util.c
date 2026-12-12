#include "global.h"
#include <stddef.h>
#include "battle.h"
#include "data.h"
#include "de_string_util.h"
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

#ifdef NONMATCHING


const u8 *GetGermanTrainerClassName(s32 trainerSource, u32 trainerId)
{
    u8 trainerClass, facilityClass, gender;
    const struct Trainer *trainer;
    u8 encounterMusicId;

    switch (trainerSource)
    {
    case TRAINER_SECRET_BASE:
        trainerClass = GetSecretBaseTrainerClass();
        gender = eSecretBaseRecord->gender;
        if (trainerClass == TRAINER_CLASS_SCHOOL_KID)
            return GetGermanSchoolKidTrainerClassName(gender);
        return gTrainerClassNames[trainerClass];
    case BATTLE_TYPE_BATTLE_TOWER:
        facilityClass = GetBattleTowerTrainerFacilityClass();
        trainerClass = GetBattleTowerOpponentClass();
        if (facilityClass == FACILITY_CLASS_SCHOOL_KID_F)
            return GetGermanSchoolKidTrainerClassName(FEMALE);
        if (facilityClass == FACILITY_CLASS_MAY_1 || facilityClass == FACILITY_CLASS_MAY_2 || facilityClass == FACILITY_CLASS_MAY_3)
            return GetGermanRivalTrainerClassName(FEMALE);
        return gTrainerClassNames[trainerClass];
    case BATTLE_TYPE_EREADER_TRAINER:
        facilityClass = GetEreaderTrainerFacilityClass();
        trainerClass = GetEreaderTrainerClassId();
        if (facilityClass == FACILITY_CLASS_SCHOOL_KID_F)
            return GetGermanSchoolKidTrainerClassName(FEMALE);
        if (facilityClass == FACILITY_CLASS_MAY_1 || facilityClass == FACILITY_CLASS_MAY_2 || facilityClass == FACILITY_CLASS_MAY_3)
            return GetGermanRivalTrainerClassName(FEMALE);
        return gTrainerClassNames[trainerClass];
    default:
        trainer = &gTrainers[trainerId];
        trainerClass = trainer->trainerClass;
        encounterMusicId = GetTrainerEncounterMusicId(trainerId);
        if (trainerClass == TRAINER_CLASS_SCHOOL_KID)
            return GetGermanSchoolKidTrainerClassName(encounterMusicId);
        if (trainerClass == TRAINER_CLASS_RIVAL && encounterMusicId == TRAINER_ENCOUNTER_MUSIC_FEMALE)
            return GetGermanRivalTrainerClassName(FEMALE);
        if (trainerClass == TRAINER_CLASS_LEADER)
        {
            if (gTrainers[trainerId].doubleBattle == TRUE)
                return GetGermanLeaderTrainerClassName(FEMALE);
            else
                return GetGermanLeaderTrainerClassName(MALE);
        }
        return gTrainerClassNames[trainerClass];
    }
}
#else

// AGBCC permits ten asm operands. Expand macro constants as text,
// reserving operands for enum values and C layout expressions.
#define ASM_CONST_IMPL(value) #value
#define ASM_CONST(value) ASM_CONST_IMPL(value)

NAKED
const u8 *GetGermanTrainerClassName(s32 trainerSource, u32 trainerId)
{
    asm(
        ".syntax unified\n"
        "    push {r4-r6,lr}\n"
        "    adds r2, r0, 0\n"
        "    adds r6, r1, 0\n"
        "    movs r0, (" ASM_CONST(TRAINER_SECRET_BASE >> 3) ")\n"
        "    lsls r0, 3\n"
        "    cmp r2, r0\n"
        "    beq _0804104A\n"
        "    cmp r2, r0\n"
        "    bgt _08041040\n"
        "    movs r0, (" ASM_CONST(BATTLE_TYPE_BATTLE_TOWER >> 1) ")\n"
        "    lsls r0, 1\n"
        "    cmp r2, r0\n"
        "    beq _08041064\n"
        "    b _0804109C\n"
        "_08041040:\n"
        "    movs r0, (" ASM_CONST(BATTLE_TYPE_EREADER_TRAINER >> 4) ")\n"
        "    lsls r0, 4\n"
        "    cmp r2, r0\n"
        "    beq _08041086\n"
        "    b _0804109C\n"
        "_0804104A:\n"
        "    bl GetSecretBaseTrainerClass\n"
        "    lsls r0, 24\n"
        "    lsrs r5, r0, 24\n"
        "    ldr r0, _08041060 @ =eSecretBaseRecord\n"
        "    ldrb r0, [r0, 0x1]\n"
        "    lsls r0, 27\n"
        "    lsrs r2, r0, 31\n"
        "    cmp r5, %0 @ TRAINER_CLASS_SCHOOL_KID\n"
        "    beq _080410B8\n"
        "    b _080410F8\n"
        "    .align 2, 0\n"
        "_08041060: .4byte gSharedMem + %a9 @ eSecretBaseRecord\n"
        "_08041064:\n"
        "    bl GetBattleTowerTrainerFacilityClass\n"
        "    lsls r0, 24\n"
        "    lsrs r4, r0, 24\n"
        "    bl GetBattleTowerOpponentClass\n"
        "_08041070:\n"
        "    lsls r0, 24\n"
        "    lsrs r5, r0, 24\n"
        "    cmp r4, %1 @ FACILITY_CLASS_SCHOOL_KID_F\n"
        "    beq _08041094\n"
        "    adds r0, r4, 0\n"
        "    subs r0, %2 @ FACILITY_CLASS_MAY_1\n"
        "    lsls r0, 24\n"
        "    lsrs r0, 24\n"
        "    cmp r0, %3 @ FACILITY_CLASS_MAY_3 - FACILITY_CLASS_MAY_1\n"
        "    bls _080410CC\n"
        "    b _080410F8\n"
        "_08041086:\n"
        "    bl GetEreaderTrainerFacilityClass\n"
        "    lsls r0, 24\n"
        "    lsrs r4, r0, 24\n"
        "    bl GetEreaderTrainerClassId\n"
        "    b _08041070\n"
        "_08041094:\n"
        "    movs r0, " ASM_CONST(FEMALE) "\n"
        "    bl GetGermanSchoolKidTrainerClassName\n"
        "    b _08041102\n"
        "_0804109C:\n"
        "    ldr r1, _080410C0 @ =gTrainers\n"
        "    lsls r4, r6, 2\n"
        "    adds r0, r4, r6\n"
        "    lsls r0, 3\n"
        "    adds r0, r1\n"
        "    ldrb r5, [r0, %8] @ Trainer.trainerClass\n"
        "    lsls r0, r6, 16\n"
        "    lsrs r0, 16\n"
        "    bl GetTrainerEncounterMusicId\n"
        "    lsls r0, 24\n"
        "    lsrs r2, r0, 24\n"
        "    cmp r5, %0 @ TRAINER_CLASS_SCHOOL_KID\n"
        "    bne _080410C4\n"
        "_080410B8:\n"
        "    adds r0, r2, 0\n"
        "    bl GetGermanSchoolKidTrainerClassName\n"
        "    b _08041102\n"
        "    .align 2, 0\n"
        "_080410C0: .4byte gTrainers\n"
        "_080410C4:\n"
        "    cmp r5, %4 @ TRAINER_CLASS_RIVAL\n"
        "    bne _080410D4\n"
        "    cmp r2, " ASM_CONST(TRAINER_ENCOUNTER_MUSIC_FEMALE) "\n"
        "    bne _080410D4\n"
        "_080410CC:\n"
        "    movs r0, " ASM_CONST(FEMALE) "\n"
        "    bl GetGermanRivalTrainerClassName\n"
        "    b _08041102\n"
        "_080410D4:\n"
        "    cmp r5, %5 @ TRAINER_CLASS_LEADER\n"
        "    bne _080410F8\n"
        "    ldr r0, _080410F4 @ =gTrainers\n"
        "    adds r1, r4, r6\n"
        "    lsls r1, 3\n"
        "    adds r1, r0\n"
        "    ldrb r0, [r1, %6] @ Trainer.doubleBattle\n"
        "    movs r2, " ASM_CONST(MALE) "\n"
        "    cmp r0, " ASM_CONST(TRUE) "\n"
        "    bne _080410EA\n"
        "    movs r2, " ASM_CONST(FEMALE) "\n"
        "_080410EA:\n"
        "    adds r0, r2, 0\n"
        "    bl GetGermanLeaderTrainerClassName\n"
        "    b _08041102\n"
        "    .align 2, 0\n"
        "_080410F4: .4byte gTrainers\n"
        "_080410F8:\n"
        "    movs r0, %7 @ sizeof(gTrainerClassNames[0])\n"
        "    adds r1, r5, 0\n"
        "    muls r1, r0\n"
        "    ldr r0, _08041108 @ =gTrainerClassNames\n"
        "    adds r0, r1, r0\n"
        "_08041102:\n"
        "    pop {r4-r6}\n"
        "    pop {r1}\n"
        "    bx r1\n"
        "    .align 2, 0\n"
        "_08041108: .4byte gTrainerClassNames\n"
        "    .syntax divided\n"
        :
        : "i"(TRAINER_CLASS_SCHOOL_KID),
          "i"(FACILITY_CLASS_SCHOOL_KID_F),
          "i"(FACILITY_CLASS_MAY_1),
          "i"(FACILITY_CLASS_MAY_3 - FACILITY_CLASS_MAY_1),
          "i"(TRAINER_CLASS_RIVAL),
          "i"(TRAINER_CLASS_LEADER),
          "i"(offsetof(struct Trainer, doubleBattle)),
          "i"(sizeof(gTrainerClassNames[0])),
          "i"(offsetof(struct Trainer, trainerClass)),
          "i"((u8 *)eSecretBaseRecord - gSharedMem));
}
#endif

const u8 *GetGermanBattleString(u32 unusedStringId, const u8 *battleString)
{
    return battleString;
}

#endif
