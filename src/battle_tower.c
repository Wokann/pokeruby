#include "global.h"
#include "battle_tower.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_message.h"
#include "battle_setup.h"
#include "battle_transition.h"
#include "constants/battle_tower_mons.h"
#include "constants/battle_tower_trainers.h"
#include "constants/battle_tower.h"
#include "constants/characters.h"
#include "constants/easy_chat.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/species.h"
#include "constants/vars.h"
#include "script_pokemon_util.h"
#include "data.h"
#include "easy_chat.h"
#include "event_data.h"
#include "ewram.h"
#include "item.h"
#include "main.h"
#include "new_game.h"
#include "overworld.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "save.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "tv.h"
#include "constants/trainers.h"

#if ENGLISH
#include "data/battle_tower/trainers.h"
#elif GERMAN
#include "data/battle_tower/trainers_de.h"
#endif

static const u16 sBattleTowerHeldItems[] =
{
    [BATTLE_TOWER_ITEM_NONE]           = ITEM_NONE,
    [BATTLE_TOWER_ITEM_KINGS_ROCK]     = ITEM_KINGS_ROCK,
    [BATTLE_TOWER_ITEM_SITRUS_BERRY]   = ITEM_SITRUS_BERRY,
    [BATTLE_TOWER_ITEM_ORAN_BERRY]     = ITEM_ORAN_BERRY,
    [BATTLE_TOWER_ITEM_CHESTO_BERRY]   = ITEM_CHESTO_BERRY,
    [BATTLE_TOWER_ITEM_HARD_STONE]     = ITEM_HARD_STONE,
    [BATTLE_TOWER_ITEM_FOCUS_BAND]     = ITEM_FOCUS_BAND,
    [BATTLE_TOWER_ITEM_PERSIM_BERRY]   = ITEM_PERSIM_BERRY,
    [BATTLE_TOWER_ITEM_MIRACLE_SEED]   = ITEM_MIRACLE_SEED,
    [BATTLE_TOWER_ITEM_BERRY_JUICE]    = ITEM_BERRY_JUICE,
    [BATTLE_TOWER_ITEM_MACHO_BRACE]    = ITEM_MACHO_BRACE,
    [BATTLE_TOWER_ITEM_SILVER_POWDER]  = ITEM_SILVER_POWDER,
    [BATTLE_TOWER_ITEM_CHERI_BERRY]    = ITEM_CHERI_BERRY,
    [BATTLE_TOWER_ITEM_BLACK_GLASSES]  = ITEM_BLACK_GLASSES,
    [BATTLE_TOWER_ITEM_BLACK_BELT]     = ITEM_BLACK_BELT,
    [BATTLE_TOWER_ITEM_SOUL_DEW]       = ITEM_SOUL_DEW,
    [BATTLE_TOWER_ITEM_CHOICE_BAND]    = ITEM_CHOICE_BAND,
    [BATTLE_TOWER_ITEM_MAGNET]         = ITEM_MAGNET,
    [BATTLE_TOWER_ITEM_SILK_SCARF]     = ITEM_SILK_SCARF,
    [BATTLE_TOWER_ITEM_WHITE_HERB]     = ITEM_WHITE_HERB,
    [BATTLE_TOWER_ITEM_DEEP_SEA_SCALE] = ITEM_DEEP_SEA_SCALE,
    [BATTLE_TOWER_ITEM_DEEP_SEA_TOOTH] = ITEM_DEEP_SEA_TOOTH,
    [BATTLE_TOWER_ITEM_MYSTIC_WATER]   = ITEM_MYSTIC_WATER,
    [BATTLE_TOWER_ITEM_SHARP_BEAK]     = ITEM_SHARP_BEAK,
    [BATTLE_TOWER_ITEM_QUICK_CLAW]     = ITEM_QUICK_CLAW,
    [BATTLE_TOWER_ITEM_LEFTOVERS]      = ITEM_LEFTOVERS,
    [BATTLE_TOWER_ITEM_RAWST_BERRY]    = ITEM_RAWST_BERRY,
    [BATTLE_TOWER_ITEM_LIGHT_BALL]     = ITEM_LIGHT_BALL,
    [BATTLE_TOWER_ITEM_POISON_BARB]    = ITEM_POISON_BARB,
    [BATTLE_TOWER_ITEM_NEVER_MELT_ICE] = ITEM_NEVER_MELT_ICE,
    [BATTLE_TOWER_ITEM_ASPEAR_BERRY]   = ITEM_ASPEAR_BERRY,
    [BATTLE_TOWER_ITEM_SPELL_TAG]      = ITEM_SPELL_TAG,
    [BATTLE_TOWER_ITEM_BRIGHT_POWDER]  = ITEM_BRIGHT_POWDER,
    [BATTLE_TOWER_ITEM_LEPPA_BERRY]    = ITEM_LEPPA_BERRY,
    [BATTLE_TOWER_ITEM_SCOPE_LENS]     = ITEM_SCOPE_LENS,
    [BATTLE_TOWER_ITEM_TWISTED_SPOON]  = ITEM_TWISTED_SPOON,
    [BATTLE_TOWER_ITEM_METAL_COAT]     = ITEM_METAL_COAT,
    [BATTLE_TOWER_ITEM_MENTAL_HERB]    = ITEM_MENTAL_HERB,
    [BATTLE_TOWER_ITEM_CHARCOAL]       = ITEM_CHARCOAL,
    [BATTLE_TOWER_ITEM_PECHA_BERRY]    = ITEM_PECHA_BERRY,
    [BATTLE_TOWER_ITEM_SOFT_SAND]      = ITEM_SOFT_SAND,
    [BATTLE_TOWER_ITEM_LUM_BERRY]      = ITEM_LUM_BERRY,
    [BATTLE_TOWER_ITEM_DRAGON_SCALE]   = ITEM_DRAGON_SCALE,
    [BATTLE_TOWER_ITEM_DRAGON_FANG]    = ITEM_DRAGON_FANG,
    [BATTLE_TOWER_ITEM_IAPAPA_BERRY]   = ITEM_IAPAPA_BERRY,
    [BATTLE_TOWER_ITEM_WIKI_BERRY]     = ITEM_WIKI_BERRY,
    [BATTLE_TOWER_ITEM_SEA_INCENSE]    = ITEM_SEA_INCENSE,
    [BATTLE_TOWER_ITEM_SHELL_BELL]     = ITEM_SHELL_BELL,
    [BATTLE_TOWER_ITEM_SALAC_BERRY]    = ITEM_SALAC_BERRY,
    [BATTLE_TOWER_ITEM_LANSAT_BERRY]   = ITEM_LANSAT_BERRY,
    [BATTLE_TOWER_ITEM_APICOT_BERRY]   = ITEM_APICOT_BERRY,
    [BATTLE_TOWER_ITEM_STARF_BERRY]    = ITEM_STARF_BERRY,
    [BATTLE_TOWER_ITEM_LIECHI_BERRY]   = ITEM_LIECHI_BERRY,
    [BATTLE_TOWER_ITEM_STICK]          = ITEM_STICK,
    [BATTLE_TOWER_ITEM_LAX_INCENSE]    = ITEM_LAX_INCENSE,
    [BATTLE_TOWER_ITEM_AGUAV_BERRY]    = ITEM_AGUAV_BERRY,
    [BATTLE_TOWER_ITEM_FIGY_BERRY]     = ITEM_FIGY_BERRY,
    [BATTLE_TOWER_ITEM_THICK_CLUB]     = ITEM_THICK_CLUB,
    [BATTLE_TOWER_ITEM_MAGO_BERRY]     = ITEM_MAGO_BERRY,
    [BATTLE_TOWER_ITEM_METAL_POWDER]   = ITEM_METAL_POWDER,
    [BATTLE_TOWER_ITEM_PETAYA_BERRY]   = ITEM_PETAYA_BERRY,
    [BATTLE_TOWER_ITEM_LUCKY_PUNCH]    = ITEM_LUCKY_PUNCH,
    [BATTLE_TOWER_ITEM_GANLON_BERRY]   = ITEM_GANLON_BERRY,
};

#include "data/battle_tower/level_50_mons.h"
#include "data/battle_tower/level_100_mons.h"

const u8 gTowerMaleFacilityClasses[30] =
{
    FACILITY_CLASS_RUIN_MANIAC,
    FACILITY_CLASS_TUBER_M,
    FACILITY_CLASS_COOLTRAINER_M,
    FACILITY_CLASS_RICH_BOY,
    FACILITY_CLASS_POKEMANIAC,
    FACILITY_CLASS_SWIMMER_M,
    FACILITY_CLASS_BLACK_BELT,
    FACILITY_CLASS_GUITARIST,
    FACILITY_CLASS_KINDLER,
    FACILITY_CLASS_CAMPER,
    FACILITY_CLASS_BUG_MANIAC,
    FACILITY_CLASS_PSYCHIC_M,
    FACILITY_CLASS_GENTLEMAN,
    FACILITY_CLASS_SCHOOL_KID_M,
    FACILITY_CLASS_POKEFAN_M,
    FACILITY_CLASS_EXPERT_M,
    FACILITY_CLASS_YOUNGSTER,
    FACILITY_CLASS_FISHERMAN,
    FACILITY_CLASS_CYCLING_TRIATHLETE_M,
    FACILITY_CLASS_RUNNING_TRIATHLETE_M,
    FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
    FACILITY_CLASS_DRAGON_TAMER,
    FACILITY_CLASS_BIRD_KEEPER,
    FACILITY_CLASS_NINJA_BOY,
    FACILITY_CLASS_SAILOR,
    FACILITY_CLASS_COLLECTOR,
    FACILITY_CLASS_PKMN_BREEDER_M,
    FACILITY_CLASS_PKMN_RANGER_M,
    FACILITY_CLASS_BUG_CATCHER,
    FACILITY_CLASS_HIKER,
};

const u8 gTowerFemaleFacilityClasses[20] =
{
    FACILITY_CLASS_AROMA_LADY,
    FACILITY_CLASS_TUBER_F,
    FACILITY_CLASS_COOLTRAINER_F,
    FACILITY_CLASS_HEX_MANIAC,
    FACILITY_CLASS_LADY,
    FACILITY_CLASS_BEAUTY,
    FACILITY_CLASS_PSYCHIC_F,
    FACILITY_CLASS_SCHOOL_KID_F,
    FACILITY_CLASS_POKEFAN_F,
    FACILITY_CLASS_EXPERT_F,
    FACILITY_CLASS_CYCLING_TRIATHLETE_F,
    FACILITY_CLASS_RUNNING_TRIATHLETE_F,
    FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
    FACILITY_CLASS_BATTLE_GIRL,
    FACILITY_CLASS_PARASOL_LADY,
    FACILITY_CLASS_SWIMMER_F,
    FACILITY_CLASS_PICNICKER,
    FACILITY_CLASS_PKMN_BREEDER_F,
    FACILITY_CLASS_PKMN_RANGER_F,
    FACILITY_CLASS_LASS,
};

const u8 gTowerMaleTrainerGfxIds[30] =
{
    OBJ_EVENT_GFX_HIKER,
    OBJ_EVENT_GFX_TUBER_M,
    OBJ_EVENT_GFX_MAN_3,
    OBJ_EVENT_GFX_RICH_BOY,
    OBJ_EVENT_GFX_MANIAC,
    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M,
    OBJ_EVENT_GFX_BLACK_BELT,
    OBJ_EVENT_GFX_MAN_5,
    OBJ_EVENT_GFX_MAN_5,
    OBJ_EVENT_GFX_CAMPER,
    OBJ_EVENT_GFX_MANIAC,
    OBJ_EVENT_GFX_PSYCHIC_M,
    OBJ_EVENT_GFX_GENTLEMAN,
    OBJ_EVENT_GFX_SCHOOL_KID_M,
    OBJ_EVENT_GFX_POKEFAN_M,
    OBJ_EVENT_GFX_EXPERT_M,
    OBJ_EVENT_GFX_YOUNGSTER,
    OBJ_EVENT_GFX_FISHERMAN,
    OBJ_EVENT_GFX_CYCLING_TRIATHLETE_M,
    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M,
    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M,
    OBJ_EVENT_GFX_MAN_3,
    OBJ_EVENT_GFX_MAN_5,
    OBJ_EVENT_GFX_NINJA_BOY,
    OBJ_EVENT_GFX_SAILOR,
    OBJ_EVENT_GFX_MANIAC,
    OBJ_EVENT_GFX_MAN_4,
    OBJ_EVENT_GFX_CAMPER,
    OBJ_EVENT_GFX_BUG_CATCHER,
    OBJ_EVENT_GFX_HIKER,
};

const u8 gTowerFemaleTrainerGfxIds[20] =
{
    OBJ_EVENT_GFX_WOMAN_2,
    OBJ_EVENT_GFX_TUBER_F,
    OBJ_EVENT_GFX_WOMAN_5,
    OBJ_EVENT_GFX_WOMAN_1,
    OBJ_EVENT_GFX_WOMAN_2,
    OBJ_EVENT_GFX_BEAUTY,
    OBJ_EVENT_GFX_LASS,
    OBJ_EVENT_GFX_GIRL_3,
    OBJ_EVENT_GFX_POKEFAN_F,
    OBJ_EVENT_GFX_EXPERT_F,
    OBJ_EVENT_GFX_CYCLING_TRIATHLETE_F,
    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F,
    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F,
    OBJ_EVENT_GFX_GIRL_3,
    OBJ_EVENT_GFX_WOMAN_5,
    OBJ_EVENT_GFX_RUNNING_TRIATHLETE_F,
    OBJ_EVENT_GFX_PICNICKER,
    OBJ_EVENT_GFX_WOMAN_2,
    OBJ_EVENT_GFX_PICNICKER,
    OBJ_EVENT_GFX_LASS,
};

const u16 gBattleTowerBannedSpecies[] =
{
    SPECIES_MEW,
    SPECIES_MEWTWO,
    SPECIES_HO_OH,
    SPECIES_LUGIA,
    SPECIES_CELEBI,
    SPECIES_KYOGRE,
    SPECIES_GROUDON,
    SPECIES_RAYQUAZA,
    SPECIES_JIRACHI,
    SPECIES_DEOXYS,
    0xFFFF,
};

// Item prizes for battle tower streaks of 5 or fewer sets.
static const u16 sShortStreakPrizes[] =
{
    ITEM_HP_UP,
    ITEM_PROTEIN,
    ITEM_IRON,
    ITEM_CALCIUM,
    ITEM_CARBOS,
    ITEM_ZINC,
};

// Item prizes for battle tower streaks of greater than 5 sets.
static const u16 sLongStreakPrizes[] =
{
    ITEM_BRIGHT_POWDER,
    ITEM_WHITE_HERB,
    ITEM_QUICK_CLAW,
    ITEM_LEFTOVERS,
    ITEM_MENTAL_HERB,
    ITEM_KINGS_ROCK,
    ITEM_FOCUS_BAND,
    ITEM_SCOPE_LENS,
    ITEM_CHOICE_BAND,
};

static void ResetBattleTowerStreak(u8 levelType);
static void ValidateBattleTowerRecordChecksums(void);
static void CopyEReaderTrainerFarewellMessage(void);
extern void SetBattleTowerTrainerGfxId(u8 trainerId);
static void SaveCurrentWinStreak(void);
static void SetTowerInterviewData(void);
static void AppendIfValid(u16 species, u16 heldItem, u16 hp, u8 battleTowerLevelType, u8 monLevel, u16 *validPartySpecies, u16 *validPartyHeldItems, u8 *numValid);
static void ClearBattleTowerRecord(struct RSBattleTowerRecord *record);

void SetBattleTowerLobbyState(void)
{
    u8 numPendingChallenges = 0;
    s32 levelType;

    for (levelType = BATTLE_TOWER_LVL_50; levelType < BATTLE_TOWER_LVL_MODE_COUNT; levelType++)
    {
        switch (gSaveBlock2.battleTower.challengeStatus[levelType])
        {
        case BATTLE_TOWER_CHALLENGE_STATUS_INACTIVE:
        default:
            ResetBattleTowerStreak(levelType);
            if (!numPendingChallenges)
                VarSet(VAR_TEMP_CHALLENGE_STATUS, 5);
            break;
        case BATTLE_TOWER_CHALLENGE_STATUS_IN_PROGRESS:
            ResetBattleTowerStreak(levelType);
            VarSet(VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING);
            numPendingChallenges++;
            break;
        case BATTLE_TOWER_CHALLENGE_STATUS_WON:
            VarSet(VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_WON);
            numPendingChallenges++;
            break;
        case BATTLE_TOWER_CHALLENGE_STATUS_LOST:
            VarSet(VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST);
            numPendingChallenges++;
            break;
        case BATTLE_TOWER_CHALLENGE_STATUS_PAUSED:
            VarSet(VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_PAUSED);
            numPendingChallenges++;
            break;
        case BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES:
        case BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL:
            break;
        }
    }

    if ((gSaveBlock2.battleTower.challengeStatus[BATTLE_TOWER_LVL_50] == BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES
      || gSaveBlock2.battleTower.challengeStatus[BATTLE_TOWER_LVL_50] == BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL)
     && (gSaveBlock2.battleTower.challengeStatus[BATTLE_TOWER_LVL_100] == BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES
      || gSaveBlock2.battleTower.challengeStatus[BATTLE_TOWER_LVL_100] == BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL))
        VarSet(VAR_TEMP_CHALLENGE_STATUS, 5);

    ValidateBattleTowerRecordChecksums();
}

void ResetBattleTowerStreak(u8 levelType)
{
    gSaveBlock2.battleTower.challengeStatus[levelType] = BATTLE_TOWER_CHALLENGE_STATUS_INACTIVE;
    gSaveBlock2.battleTower.curChallengeBattleNum[levelType] = 1;
    gSaveBlock2.battleTower.curStreakChallengesNum[levelType] = 1;
}

// Checks if the next trainer in Battle Tower should be the E-Reader trainer.
bool8 ShouldBattleEReaderTrainer(u8 levelType, u16 winStreak)
{
    u8 trainerTeamLevel;
    u8 monLevel;
    s32 i;
    u16 validPartySpecies[PARTY_SIZE];
    u16 validPartyHeldItems[PARTY_SIZE];
    u8 numValid;

    numValid = 0;

    ValidateEReaderTrainer();

    if (gSpecialVar_Result != 0 || gSaveBlock2.battleTower.ereaderTrainer.winStreak != winStreak)
        return FALSE;

    if (levelType != BATTLE_TOWER_LVL_50)
        trainerTeamLevel = MAX_LEVEL;
    else
        trainerTeamLevel = BATTLE_TOWER_MAX_LEVEL_50;

    for (i = 0; i < BATTLE_TOWER_PARTY_SIZE; i++)
    {
        monLevel = gSaveBlock2.battleTower.ereaderTrainer.party[i].level;
        if (gSaveBlock2.battleTower.ereaderTrainer.party[i].level != trainerTeamLevel)
            return FALSE;

        AppendIfValid(
            gSaveBlock2.battleTower.ereaderTrainer.party[i].species,
            gSaveBlock2.battleTower.ereaderTrainer.party[i].heldItem,
            1,
            levelType,
            monLevel,
            validPartySpecies,
            validPartyHeldItems,
            &numValid);
    }

    return (numValid == BATTLE_TOWER_PARTY_SIZE);
}

// Tries to choose an E-Reader or record-mixing trainer for the next Battle
// Tower trainer opponent.
bool8 ChooseSpecialBattleTowerTrainer(void)
{
    s32 recordIndex, j;
    u8 battleTowerLevelType;
    u16 winStreak;
    bool8 retVal;
    s32 numCandidates;
    u32 trainerIds[BATTLE_TOWER_RECORD_COUNT];

    numCandidates = 0;
    battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    winStreak = GetCurrentBattleTowerWinStreak(battleTowerLevelType);
    if (ShouldBattleEReaderTrainer(battleTowerLevelType, winStreak))
    {
        gSaveBlock2.battleTower.battleTowerTrainerId = BATTLE_TOWER_EREADER_TRAINER_ID;
        retVal = TRUE;
    }
    else
    {
        // Check if one of the battle tower trainers from record mixing should be the next trainer.
        for (recordIndex = 0; recordIndex < BATTLE_TOWER_RECORD_COUNT; recordIndex++)
        {
            u32 *record = (u32 *)(&gSaveBlock2.battleTower.records[recordIndex]);
            u32 recordHasData = 0;
            u32 checksum = 0;

            for (j = 0; j < sizeof(struct RSBattleTowerRecord) / sizeof(u32) - 1; j++)
            {
                recordHasData |= record[j];
                checksum += record[j];
            }

            if (gSaveBlock2.battleTower.records[recordIndex].winStreak == winStreak
             && gSaveBlock2.battleTower.records[recordIndex].lvlMode == battleTowerLevelType
             && recordHasData
             && gSaveBlock2.battleTower.records[recordIndex].checksum == checksum)
            {
                trainerIds[numCandidates] = recordIndex;
                numCandidates++;
            }
        }

        if (numCandidates == 0)
        {
            retVal = FALSE;
        }
        else
        {
            gSaveBlock2.battleTower.battleTowerTrainerId = trainerIds[Random() % numCandidates] + BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID;
            retVal = TRUE;
        }
    }

    return retVal;
}

// Chooses the next battle tower trainer id opponent. It keeps track of the
// trainer who have already been battled in the current 7-battle challenge
// to ensure no duplicates are fought.
void ChooseNextBattleTowerTrainer(void)
{
    int i;
    u16 trainerId;
    bool8 levelType;

    levelType = gSaveBlock2.battleTower.battleTowerLevelType;
    if (ChooseSpecialBattleTowerTrainer())
    {
        SetBattleTowerTrainerGfxId(gSaveBlock2.battleTower.battleTowerTrainerId);
        gSaveBlock2.battleTower.battledTrainerIds[gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1] = gSaveBlock2.battleTower.battleTowerTrainerId;
        return;
    }

    if (gSaveBlock2.battleTower.curStreakChallengesNum[levelType] <= 7)
    {
        if (gSaveBlock2.battleTower.curChallengeBattleNum[levelType] == BATTLE_TOWER_STAGES_PER_CHALLENGE)
        {
            while (1)
            {
                trainerId = ((Random() & 0xFF) * 5) >> 7;
                trainerId += (gSaveBlock2.battleTower.curStreakChallengesNum[levelType] - 1) * 10 + 20;

                // Ensure trainer wasn't previously fought in this challenge.
                for (i = 0; i < gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1 && gSaveBlock2.battleTower.battledTrainerIds[i] != trainerId; i++);
                if (i == gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1)
                {
                    gSaveBlock2.battleTower.battleTowerTrainerId = trainerId;
                    break;
                }
            }
        }
        else
        {
            while (1)
            {
                trainerId = (((Random() & 0xFF) * 5) >> 6);
                trainerId += (gSaveBlock2.battleTower.curStreakChallengesNum[levelType] - 1) * 10;

                // Ensure trainer wasn't previously fought in this challenge.
                for (i = 0; i < gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1 && gSaveBlock2.battleTower.battledTrainerIds[i] != trainerId; i++);
                if (i == gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1)
                {
                    gSaveBlock2.battleTower.battleTowerTrainerId = trainerId;
                    break;
                }
            }
        }
    }
    else
    {
        while (1)
        {
            trainerId = (((Random() & 0xFF) * 30) >> 8) + 70;

            // Ensure trainer wasn't previously fought in this challenge.
            for (i = 0; i < gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1 && gSaveBlock2.battleTower.battledTrainerIds[i] != trainerId; i++);
            if (i == gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1)
            {
                gSaveBlock2.battleTower.battleTowerTrainerId = trainerId;
                break;
            }
        }
    }

    SetBattleTowerTrainerGfxId(gSaveBlock2.battleTower.battleTowerTrainerId);
    // Don't bother saving this trainer, since it's the last one in the challenge.
    if (gSaveBlock2.battleTower.curChallengeBattleNum[levelType] < BATTLE_TOWER_STAGES_PER_CHALLENGE)
        gSaveBlock2.battleTower.battledTrainerIds[gSaveBlock2.battleTower.curChallengeBattleNum[levelType] - 1] = gSaveBlock2.battleTower.battleTowerTrainerId;
}

void SetBattleTowerTrainerGfxId(u8 trainerId)
{
    u32 i;
    u8 facilityClass;
    u8 trainerObjectGfxId;

    if (trainerId < BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
        facilityClass = gBattleTowerTrainers[trainerId].facilityClass;
    else if (trainerId < BATTLE_TOWER_EREADER_TRAINER_ID)
        facilityClass = gSaveBlock2.battleTower.records[trainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].facilityClass;
    else
        facilityClass = gSaveBlock2.battleTower.ereaderTrainer.facilityClass;

    for (i = 0; i < ARRAY_COUNT(gTowerMaleFacilityClasses); i++)
    {
        if (gTowerMaleFacilityClasses[i] == facilityClass)
            break;
    }
    if (i != ARRAY_COUNT(gTowerMaleFacilityClasses))
    {
        trainerObjectGfxId = gTowerMaleTrainerGfxIds[i];
        VarSet(VAR_OBJ_GFX_ID_0, trainerObjectGfxId);
        return;
    }

    for (i = 0; i < ARRAY_COUNT(gTowerFemaleFacilityClasses); i++)
    {
        if (gTowerFemaleFacilityClasses[i] == facilityClass)
            break;
    }
    if (i != ARRAY_COUNT(gTowerFemaleFacilityClasses))
    {
        trainerObjectGfxId = gTowerFemaleTrainerGfxIds[i];
        VarSet(VAR_OBJ_GFX_ID_0, trainerObjectGfxId);
        return;
    }

    VarSet(VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_BOY_1);
}

void SetEReaderTrainerGfxId(void)
{
    SetBattleTowerTrainerGfxId(BATTLE_TOWER_EREADER_TRAINER_ID);
}

void PutNewBattleTowerRecord(struct RSBattleTowerRecord *record)
{
    u16 slotValues[6];
    u16 slotIds[6];
    s32 i, j, k;
    s32 slotsCount = 0;
    struct RSBattleTowerRecord *newRecord = record; // Needed to match.

    // Find a record slot of the same player and replace it.
    for (i = 0; i < BATTLE_TOWER_RECORD_COUNT; i++)
    {
        k = 0;
        for (j = 0; j < TRAINER_ID_LENGTH; j++)
        {
            if (gSaveBlock2.battleTower.records[i].trainerId[j] != newRecord->trainerId[j])
                break;
        }
        if (j == TRAINER_ID_LENGTH)
        {
            for (k = 0; k < PLAYER_NAME_LENGTH; k++)
            {
            // Incorrect index being used
            #ifdef BUGFIX
                #define INDEX k
            #else
                #define INDEX j
            #endif
                if (gSaveBlock2.battleTower.records[i].name[INDEX] != newRecord->name[INDEX])
                    break;
                if (newRecord->name[INDEX] == EOS)
                {
                    k = PLAYER_NAME_LENGTH;
                    break;
                }
            }
        }

        if (k == PLAYER_NAME_LENGTH)
            break;
    }
    if (i < BATTLE_TOWER_RECORD_COUNT)
    {
        gSaveBlock2.battleTower.records[i] = *newRecord;
        return;
    }

    // Find an empty record slot.
    for (i = 0; i < BATTLE_TOWER_RECORD_COUNT; i++)
    {
        if (gSaveBlock2.battleTower.records[i].winStreak == 0)
            break;
    }
    if (i < BATTLE_TOWER_RECORD_COUNT)
    {
        gSaveBlock2.battleTower.records[i] = *newRecord;
        return;
    }

    // Find possible slots to replace the record.
    slotValues[0] = gSaveBlock2.battleTower.records[0].winStreak;
    slotIds[0] = 0;
    slotsCount++;

    for (i = 1; i < BATTLE_TOWER_RECORD_COUNT; i++)
    {
        for (j = 0; j < slotsCount; j++)
        {
            if (gSaveBlock2.battleTower.records[i].winStreak < slotValues[j])
            {
                j = 0;
                slotsCount = 1;
                slotValues[0] = gSaveBlock2.battleTower.records[i].winStreak;
                slotIds[0] = i;
                break;
            }
            else if (gSaveBlock2.battleTower.records[i].winStreak > slotValues[j])
            {
                break;
            }
        }

        if (j == slotsCount)
        {
            slotValues[slotsCount] = gSaveBlock2.battleTower.records[i].winStreak;
            slotIds[slotsCount] = i;
            slotsCount++;
        }
    }

    i = Random() % slotsCount;
    gSaveBlock2.battleTower.records[slotIds[i]] = *newRecord;
}

u8 GetBattleTowerTrainerFrontSpriteId(void)
{
    if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
        return gFacilityClassToPicIndex[gSaveBlock2.battleTower.ereaderTrainer.facilityClass];
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
        return gFacilityClassToPicIndex[gBattleTowerTrainers[gSaveBlock2.battleTower.battleTowerTrainerId].facilityClass];
    else
        return gFacilityClassToPicIndex[gSaveBlock2.battleTower.records[gSaveBlock2.battleTower.battleTowerTrainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].facilityClass];
}

u8 GetBattleTowerOpponentClass(void)
{
    if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
        return gFacilityClassToTrainerClass[gSaveBlock2.battleTower.ereaderTrainer.facilityClass];
    else if (gSaveBlock2.battleTower.battleTowerTrainerId >= BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
        return gFacilityClassToTrainerClass[gSaveBlock2.battleTower.records[gSaveBlock2.battleTower.battleTowerTrainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].facilityClass];
    else
        return gFacilityClassToTrainerClass[gBattleTowerTrainers[gSaveBlock2.battleTower.battleTowerTrainerId].facilityClass];
}

void GetBattleTowerTrainerName(u8* dest)
{
    s32 i;

    if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
    {
        for (i = 0; i < PLAYER_NAME_LENGTH; i++)
            dest[i] = gSaveBlock2.battleTower.ereaderTrainer.name[i];
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
    {
        for (i = 0; i < PLAYER_NAME_LENGTH; i++)
            dest[i] = gBattleTowerTrainers[gSaveBlock2.battleTower.battleTowerTrainerId].trainerName[i];
    }
    else
    {
        for (i = 0; i < PLAYER_NAME_LENGTH; i++)
            dest[i] = gSaveBlock2.battleTower.records[gSaveBlock2.battleTower.battleTowerTrainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].name[i];
    }

    dest[i] = EOS;
}

void FillBattleTowerTrainerParty(void)
{
    s32 partyIndex, j;
    u16 chosenMonIndices[BATTLE_TOWER_PARTY_SIZE];
    u8 friendship;
    u8 level;
    u8 fixedIV;
    u8 battleMonsOffset;
    u8 monPoolSize;
    u8 teamFlags;
    const struct FacilityMon *battleTowerMons;

    battleMonsOffset = 0;
    monPoolSize = 60;
    friendship = MAX_FRIENDSHIP;

    ZeroEnemyPartyMons();

    // Different trainers have access to different sets of pokemon to use in battle.
    // The pokemon later in gBattleTowerLevel100Mons or gBattleTowerLevel50Mons are
    // stronger. Additionally, the later trainers' pokemon are granted higher IVs.
    if (gSaveBlock2.battleTower.battleTowerTrainerId < 20)
    {
        fixedIV = 6;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < 30)
    {
        fixedIV = 9;
        battleMonsOffset = 30;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < 40)
    {
        fixedIV = 12;
        battleMonsOffset = 60;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < 50)
    {
        fixedIV = 15;
        battleMonsOffset = 90;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < 60)
    {
        fixedIV = 18;
        battleMonsOffset = 120;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < 70)
    {
        fixedIV = 21;
        battleMonsOffset = 150;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < 80)
    {
        fixedIV = MAX_PER_STAT_IVS;
        battleMonsOffset = 180;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
    {
        fixedIV = MAX_PER_STAT_IVS;
        battleMonsOffset = 200;
        monPoolSize = 100;
    }
    else if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
    {
        // Load E-Reader trainer's party.
        for (partyIndex = 0; partyIndex < BATTLE_TOWER_PARTY_SIZE; partyIndex++)
            CreateBattleTowerMon(&gEnemyParty[partyIndex], &gSaveBlock2.battleTower.ereaderTrainer.party[partyIndex]);
        return;
    }
    else
    {
        // Load a battle tower record's party. (From record mixing)
        for (partyIndex = 0; partyIndex < BATTLE_TOWER_PARTY_SIZE; partyIndex++)
        {
            CreateBattleTowerMon(
                &gEnemyParty[partyIndex],
                &gSaveBlock2.battleTower.records[gSaveBlock2.battleTower.battleTowerTrainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].party[partyIndex]);
        }
        return;
    }

    // Use the appropriate list of pokemon and level depending on the
    // current challenge type. (level 50 or level 100 challenge)
    if (gSaveBlock2.battleTower.battleTowerLevelType != BATTLE_TOWER_LVL_50)
    {
        battleTowerMons = gBattleTowerLevel100Mons;
        level = MAX_LEVEL;
    }
    else
    {
        battleTowerMons = gBattleTowerLevel50Mons;
        level = BATTLE_TOWER_MAX_LEVEL_50;
    }

    teamFlags = gBattleTowerTrainers[gSaveBlock2.battleTower.battleTowerTrainerId].teamFlags;

    // Attempt to fill the trainer's party with random Pokemon until 3 have been
    // successfully chosen. The trainer's party may not have duplicate pokemon species
    // or duplicate held items. Each pokemon must have all of the trainer's team flags
    // set, as well.  If any of those conditions are not met, then the loop starts over
    // and another pokemon is chosen at random.
    partyIndex = 0;
    while (partyIndex != BATTLE_TOWER_PARTY_SIZE)
    {
        // Pick a random pokemon index based on the number of pokemon available to choose from
        // and the starting offset in the battle tower pokemon array.
        s32 battleMonIndex = ((Random() & 0xFF) * monPoolSize) / 256 + battleMonsOffset;

        // Ensure the chosen pokemon has compatible team flags with the trainer.
        if (teamFlags == 0 || (battleTowerMons[battleMonIndex].teamFlags & teamFlags) == teamFlags)
        {
            // Ensure this pokemon species isn't a duplicate.
            for (j = 0; j < partyIndex; j++)
            {
                if (GetMonData(&gEnemyParty[j], MON_DATA_SPECIES, NULL) == battleTowerMons[battleMonIndex].species)
                    break;
            }

            if (j != partyIndex)
                continue;

            // Ensure this pokemon's held item isn't a duplicate.
            for (j = 0; j < partyIndex; j++)
            {
                if (GetMonData(&gEnemyParty[j], MON_DATA_HELD_ITEM, NULL) != ITEM_NONE
                 && GetMonData(&gEnemyParty[j], MON_DATA_HELD_ITEM, NULL) == sBattleTowerHeldItems[battleTowerMons[battleMonIndex].itemTableId])
                    break;
            }

            if (j != partyIndex)
                continue;

            // Ensure this exact pokemon index isn't a duplicate. This check doesn't seem necessary
            // because the species and held items were already checked directly above. Perhaps this
            // is leftover code before the logic for duplicate species and held items was added.
            //for (j = 0; j < partyIndex && chosenMonIndices[j] != battleMonIndex; j++);
            for (j = 0; j < partyIndex; j++)
            {
                if (chosenMonIndices[j] == battleMonIndex)
                    break;
            }

            if (j != partyIndex)
                continue;

            chosenMonIndices[partyIndex] = battleMonIndex;

            // Place the chosen pokemon into the trainer's party.
            CreateMonWithEVSpread(
                &gEnemyParty[partyIndex],
                battleTowerMons[battleMonIndex].species,
                level,
                fixedIV,
                battleTowerMons[battleMonIndex].evSpread);

            // Give the chosen pokemon its specified moves.
            for (j = 0; j < MAX_MON_MOVES; j++)
            {
                SetMonMoveSlot(&gEnemyParty[partyIndex], battleTowerMons[battleMonIndex].moves[j], j);
                if (battleTowerMons[battleMonIndex].moves[j] == MOVE_FRUSTRATION)
                    friendship = 0;  // MOVE_FRUSTRATION is more powerful the lower the pokemon's friendship is.
            }

            SetMonData(&gEnemyParty[partyIndex], MON_DATA_FRIENDSHIP, &friendship);
            SetMonData(&gEnemyParty[partyIndex], MON_DATA_HELD_ITEM, &sBattleTowerHeldItems[battleTowerMons[battleMonIndex].itemTableId]);

            // The pokemon was successfully added to the trainer's party, so it's safe to move on to
            // the next party slot.
            partyIndex++;
        }
    }
}

u32 CountBattleTowerBanlistCaught(void)
{
    s32 i;
    u32 numCaught = 0;

    for (i = 0; gBattleTowerBannedSpecies[i] != 0xFFFF; i++)
    {
        if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(gBattleTowerBannedSpecies[i]), FLAG_GET_CAUGHT))
            numCaught++;
    }

    return numCaught;
}

u8 AppendCaughtBannedMonSpeciesName(u16 species, u8 curIndexToAppend, s32 numBannedMonsCaught)
{
    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
    {
        curIndexToAppend++;
        switch (curIndexToAppend - 1)
        {
        case 0:
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
            if (numBannedMonsCaught == curIndexToAppend)
                StringAppend(gStringVar1, gText_SpaceAndSpace);
            else if (numBannedMonsCaught > curIndexToAppend)
                StringAppend(gStringVar1, gText_CommaSpace);
            break;
        case 1:
            if (curIndexToAppend == numBannedMonsCaught)
                StringAppend(gStringVar1, gText_SpaceAndSpace);
            else
                StringAppend(gStringVar1, gText_CommaSpace);
            StringAppend(gStringVar1, gText_NewLine);
            break;
        case 3:
        case 5:
        case 7:
        case 9:
        default:
            if (curIndexToAppend == numBannedMonsCaught)
                StringAppend(gStringVar1, gText_SpaceAndSpace);
            else
                StringAppend(gStringVar1, gText_CommaSpace);
            StringAppend(gStringVar1, gText_LineBreak);
            break;
        }
        StringAppend(gStringVar1, gSpeciesNames[species]);
    }

    return curIndexToAppend;
}

void AppendIfValid(u16 species, u16 heldItem, u16 hp, u8 battleTowerLevelType, u8 monLevel, u16 *validPartySpecies, u16 *validPartyHeldItems, u8 *numValid)
{
    s32 i;
    u32 counter = 0;

    if (species == SPECIES_EGG || species == SPECIES_NONE)
        return;

    while (1)
    {
        if (gBattleTowerBannedSpecies[counter] == 0xFFFF)
            break;

        if (gBattleTowerBannedSpecies[counter] == species)
            break;

        counter++;
    }

    if (gBattleTowerBannedSpecies[counter] != 0xFFFF)
        return;

    if (battleTowerLevelType == BATTLE_TOWER_LVL_50 && monLevel > BATTLE_TOWER_MAX_LEVEL_50)
        return;

    for (i = 0; i < *numValid && validPartySpecies[i] != species ; i++);
    if (i != *numValid)
        return;

    if (heldItem != ITEM_NONE)
    {
        for (i = 0; i < *numValid && validPartyHeldItems[i] != heldItem ; i++);
        if (i != *numValid)
            return;
    }

    validPartySpecies[*numValid] = species;
    validPartyHeldItems[*numValid] = heldItem;
    *numValid = *numValid + 1;
}

void CheckBattleTowerPartyIneligibility(void)
{
    s32 i;
    u16 species;
    u16 heldItem;
    u8 level;
    u16 hp;
    u32 caughtBannedMons;
    u16 validPartySpecies[PARTY_SIZE];
    u16 validPartyHeldItems[PARTY_SIZE];
    u8 counter;

    counter = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        species = GetMonData(&gPlayerParty[i], MON_DATA_SPECIES_OR_EGG);
        heldItem = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
        level = GetMonData(&gPlayerParty[i], MON_DATA_LEVEL);
        hp = GetMonData(&gPlayerParty[i], MON_DATA_HP);

        AppendIfValid(species, heldItem, hp, gSpecialVar_Result, level, validPartySpecies, validPartyHeldItems, &counter);
    }

    if (counter < BATTLE_TOWER_PARTY_SIZE)
    {
        gStringVar1[0] = EOS;
        gSpecialVar_0x8004 = 1;
        counter = 0;

        caughtBannedMons = CountBattleTowerBanlistCaught();

        for (i = 0; gBattleTowerBannedSpecies[i] != 0xFFFF; i++)
            counter = AppendCaughtBannedMonSpeciesName(gBattleTowerBannedSpecies[i], counter, caughtBannedMons);

        if (counter == 0)
        {
            StringAppend(gStringVar1, gText_Space2);
            StringAppend(gStringVar1, gText_Are);
            return;
        }

        if (1 & counter)
            StringAppend(gStringVar1, gText_LineBreak);
        else
            StringAppend(gStringVar1, gText_Space2);

        StringAppend(gStringVar1, gText_Are2);
    }
    else
    {
        gSpecialVar_0x8004 = 0;
        gSaveBlock2.battleTower.battleTowerLevelType = gSpecialVar_Result;
    }
}

void BattleTowerSpeechToString(u16 *words)
{
    ConvertEasyChatWordsToStringWithScroll(gStringVar4, words, 2, 3);
}

void GetBattleTowerOpponentIntroSpeech(void)
{
    if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
        BattleTowerSpeechToString(gSaveBlock2.battleTower.ereaderTrainer.greeting);
    else if (gSaveBlock2.battleTower.battleTowerTrainerId < BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
        BattleTowerSpeechToString((u16 *)gBattleTowerTrainers[gSaveBlock2.battleTower.battleTowerTrainerId].speechBefore);
    else
        BattleTowerSpeechToString(gSaveBlock2.battleTower.records[gSaveBlock2.battleTower.battleTowerTrainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].greeting);
}

static void HandleSpecialTrainerBattleEnd(void)
{
    s32 i;

    switch (gSpecialVar_0x8004)
    {
    case SPECIAL_BATTLE_TOWER:
        break;
    case SPECIAL_BATTLE_SECRET_BASE:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            u16 itemBefore = GetMonData(&gSaveBlock1.playerParty[i], MON_DATA_HELD_ITEM);
            SetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM, &itemBefore);
        }
        break;
    case SPECIAL_BATTLE_EREADER:
        CopyEReaderTrainerFarewellMessage();
        break;
    }

    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_StartBattleAfterTransition(u8 taskId)
{
    if (IsBattleTransitionDone() == TRUE)
    {
        gMain.savedCallback = HandleSpecialTrainerBattleEnd;
        SetMainCallback2(CB2_InitBattle);
        DestroyTask(taskId);
    }
}

void DoSpecialTrainerBattle(void)
{
    s32 i;
    u8 transition;

    switch (gSpecialVar_0x8004)
    {
    case SPECIAL_BATTLE_TOWER: // battle tower battle
        gBattleTypeFlags = (BATTLE_TYPE_BATTLE_TOWER | BATTLE_TYPE_TRAINER);
        gTrainerBattleOpponent_A = 0;

        FillBattleTowerTrainerParty();

        CreateTask(Task_StartBattleAfterTransition, 1);
        PlayMapChosenOrBattleBGM(0);
        transition = GetSpecialBattleTransition();
        BattleTransition_StartOnField(transition);
        break;
    case SPECIAL_BATTLE_SECRET_BASE: // secret base battle
        for (i = 0; i < PARTY_SIZE; i++)
        {
            u16 itemBefore = GetMonData(&gPlayerParty[i], MON_DATA_HELD_ITEM);
            SetMonData(&gSaveBlock1.playerParty[i], MON_DATA_HELD_ITEM, &itemBefore);
        }

        CreateTask(Task_StartBattleAfterTransition, 1);
        PlayMapChosenOrBattleBGM(0);
        transition = GetSpecialBattleTransition();
        BattleTransition_StartOnField(transition);
        break;
    case SPECIAL_BATTLE_EREADER: // e-reader trainer battle
        ZeroEnemyPartyMons();

        for (i = 0; i < BATTLE_TOWER_PARTY_SIZE; i++)
            CreateBattleTowerMon(&gEnemyParty[i], &gSaveBlock2.battleTower.ereaderTrainer.party[i]);

        gBattleTypeFlags = (BATTLE_TYPE_EREADER_TRAINER | BATTLE_TYPE_TRAINER);
        gTrainerBattleOpponent_A = 0;

        CreateTask(Task_StartBattleAfterTransition, 1);
        PlayMapChosenOrBattleBGM(0);
        transition = GetSpecialBattleTransition();
        BattleTransition_StartOnField(transition);
        break;
    }
}

void SetBattleTowerProperty(void)
{
    s32 i;
    u8 battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    switch (gSpecialVar_0x8004)
    {
    case BATTLE_TOWER_FUNC_CHALLENGE_STATUS:
        gBattleStruct->battleTowerPreviousChallengeStatus = gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType];
        gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType] = gSpecialVar_0x8005;
        break;
    case BATTLE_TOWER_FUNC_LVL_MODE:
        gSaveBlock2.battleTower.battleTowerLevelType = gSpecialVar_0x8005;
        break;
    case BATTLE_TOWER_FUNC_BATTLE_NUM:
        gSaveBlock2.battleTower.curChallengeBattleNum[battleTowerLevelType] = gSpecialVar_0x8005;
        break;
    case BATTLE_TOWER_FUNC_CHALLENGE_NUM:
        gSaveBlock2.battleTower.curStreakChallengesNum[battleTowerLevelType] = gSpecialVar_0x8005;
        break;
    case BATTLE_TOWER_FUNC_TRAINER_ID:
        gSaveBlock2.battleTower.battleTowerTrainerId = gSpecialVar_0x8005;
        break;
    case BATTLE_TOWER_FUNC_SAVE_PARTY:
        for (i = 0; i < BATTLE_TOWER_PARTY_SIZE; i++)
            gSaveBlock2.battleTower.selectedPartyMons[i] = gSelectedOrderFromParty[i];
        break;
    case BATTLE_TOWER_FUNC_RECORD_WIN:
        if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
            ClearEReaderTrainer(&gSaveBlock2.battleTower.ereaderTrainer);
        if (gSaveBlock2.battleTower.totalBattleTowerWins < 9999)
            gSaveBlock2.battleTower.totalBattleTowerWins++;
        gSaveBlock2.battleTower.curChallengeBattleNum[battleTowerLevelType]++;
        SaveCurrentWinStreak();
        gSpecialVar_Result = gSaveBlock2.battleTower.curChallengeBattleNum[battleTowerLevelType];
        gStringVar1[0] = gSaveBlock2.battleTower.curChallengeBattleNum[battleTowerLevelType] + CHAR_0;
        gStringVar1[1] = EOS;
        break;
    case BATTLE_TOWER_FUNC_INCREMENT_CHALLENGE:
        if (gSaveBlock2.battleTower.curStreakChallengesNum[battleTowerLevelType] < 1430)
            gSaveBlock2.battleTower.curStreakChallengesNum[battleTowerLevelType]++;
        SaveCurrentWinStreak();
        gSpecialVar_Result = gSaveBlock2.battleTower.curStreakChallengesNum[battleTowerLevelType];
        break;
    case BATTLE_TOWER_FUNC_SKIP_PROGRESS_SAVE:
        gSaveBlock2.battleTower.skipProgressSave = gSpecialVar_0x8005;
        break;
    case BATTLE_TOWER_FUNC_GET_WIN_STREAK:
        break;
    case BATTLE_TOWER_FUNC_UPDATE_BEST_STREAK_STAT:
        SetGameStat(GAME_STAT_BATTLE_TOWER_BEST_STREAK, gSaveBlock2.battleTower.bestBattleTowerWinStreak);
        break;
    case BATTLE_TOWER_FUNC_RESET_STREAK:
        if (gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType] != BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES)
            ResetBattleTowerStreak(battleTowerLevelType);
        break;
    case BATTLE_TOWER_FUNC_RESTORE_CHALLENGE_STATUS:
        gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType] = gBattleStruct->battleTowerPreviousChallengeStatus;
        break;
    case BATTLE_TOWER_FUNC_SAVE_WIN_STREAK:
        gSaveBlock2.battleTower.currentWinStreaks[battleTowerLevelType] = GetCurrentBattleTowerWinStreak(battleTowerLevelType);
        break;
    case BATTLE_TOWER_FUNC_SAVE_LAST_LVL_MODE:
        gSaveBlock2.battleTower.lastStreakLevelType = gSaveBlock2.battleTower.battleTowerLevelType;
        break;
    }
}

void BattleTowerUtil(void)
{
    u8 battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    switch (gSpecialVar_0x8004)
    {
    case BATTLE_TOWER_FUNC_CHALLENGE_STATUS:
        gSpecialVar_Result = gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType];
        break;
    case BATTLE_TOWER_FUNC_LVL_MODE:
        gSpecialVar_Result = gSaveBlock2.battleTower.battleTowerLevelType;
        break;
    case BATTLE_TOWER_FUNC_BATTLE_NUM:
        gSpecialVar_Result = gSaveBlock2.battleTower.curChallengeBattleNum[battleTowerLevelType];
        break;
    case BATTLE_TOWER_FUNC_CHALLENGE_NUM:
        gSpecialVar_Result = gSaveBlock2.battleTower.curStreakChallengesNum[battleTowerLevelType];
        break;
    case BATTLE_TOWER_FUNC_TRAINER_ID:
        gSpecialVar_Result = gSaveBlock2.battleTower.battleTowerTrainerId;
        break;
    case BATTLE_TOWER_FUNC_SAVE_PARTY:
    case BATTLE_TOWER_FUNC_RECORD_WIN:
    case BATTLE_TOWER_FUNC_INCREMENT_CHALLENGE:
        break;
    case BATTLE_TOWER_FUNC_SKIP_PROGRESS_SAVE:
        gSpecialVar_Result = gSaveBlock2.battleTower.skipProgressSave;
        break;
    case BATTLE_TOWER_FUNC_GET_WIN_STREAK:
        gSpecialVar_Result = GetCurrentBattleTowerWinStreak(battleTowerLevelType);
        break;
    case BATTLE_TOWER_FUNC_UPDATE_BEST_STREAK_STAT:
        SetGameStat(GAME_STAT_BATTLE_TOWER_BEST_STREAK, gSaveBlock2.battleTower.bestBattleTowerWinStreak);
        break;
    case BATTLE_TOWER_FUNC_RESET_STREAK:
        ResetBattleTowerStreak(battleTowerLevelType);
        break;
    case BATTLE_TOWER_FUNC_RESTORE_CHALLENGE_STATUS:
        gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType] = gBattleStruct->battleTowerPreviousChallengeStatus;
        break;
    case BATTLE_TOWER_FUNC_SAVE_WIN_STREAK:
        gSaveBlock2.battleTower.currentWinStreaks[battleTowerLevelType] = GetCurrentBattleTowerWinStreak(battleTowerLevelType);
        break;
    case BATTLE_TOWER_FUNC_SAVE_LAST_LVL_MODE:
        gSaveBlock2.battleTower.lastStreakLevelType = gSaveBlock2.battleTower.battleTowerLevelType;
        break;
    }
}

void SetBattleTowerParty(void)
{
    s32 i;

    for (i = 0; i < BATTLE_TOWER_PARTY_SIZE; i++)
        gSelectedOrderFromParty[i] = gSaveBlock2.battleTower.selectedPartyMons[i];

    ReducePlayerPartyToSelectedMons();
}

static void SaveCurrentWinStreak(void)
{
    u8 levelType = gSaveBlock2.battleTower.battleTowerLevelType;
    u16 winStreak = GetCurrentBattleTowerWinStreak(levelType);

    if (gSaveBlock2.battleTower.recordWinStreaks[levelType] < winStreak)
        gSaveBlock2.battleTower.recordWinStreaks[levelType] = winStreak;

    if (gSaveBlock2.battleTower.recordWinStreaks[BATTLE_TOWER_LVL_50] > gSaveBlock2.battleTower.recordWinStreaks[BATTLE_TOWER_LVL_100])
    {
        winStreak = gSaveBlock2.battleTower.recordWinStreaks[BATTLE_TOWER_LVL_50];
        SetGameStat(GAME_STAT_BATTLE_TOWER_BEST_STREAK, winStreak);

        if (winStreak > MAX_STREAK)
            gSaveBlock2.battleTower.bestBattleTowerWinStreak = MAX_STREAK;
        else
            gSaveBlock2.battleTower.bestBattleTowerWinStreak = winStreak;
    }
    else
    {
        winStreak = gSaveBlock2.battleTower.recordWinStreaks[BATTLE_TOWER_LVL_100];
        SetGameStat(GAME_STAT_BATTLE_TOWER_BEST_STREAK, winStreak);

        if (winStreak > MAX_STREAK)
            gSaveBlock2.battleTower.bestBattleTowerWinStreak = MAX_STREAK;
        else
            gSaveBlock2.battleTower.bestBattleTowerWinStreak = winStreak;
    }
}

static void SaveBattleTowerRecord(void)
{
    s32 i;
    u8 trainerClass;
    struct RSBattleTowerRecord *playerRecord = &gSaveBlock2.battleTower.playerRecord;
    u8 battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    if (gSaveBlock2.playerGender != MALE)
    {
        trainerClass = gTowerFemaleFacilityClasses[(gSaveBlock2.playerTrainerId[0] + gSaveBlock2.playerTrainerId[1]
                                    + gSaveBlock2.playerTrainerId[2] + gSaveBlock2.playerTrainerId[3]) % ARRAY_COUNT(gTowerFemaleFacilityClasses)];
    }
    else
    {
        trainerClass = gTowerMaleFacilityClasses[(gSaveBlock2.playerTrainerId[0] + gSaveBlock2.playerTrainerId[1]
                                    + gSaveBlock2.playerTrainerId[2] + gSaveBlock2.playerTrainerId[3]) % ARRAY_COUNT(gTowerMaleFacilityClasses)];
    }

    playerRecord->lvlMode = battleTowerLevelType;
    playerRecord->facilityClass = trainerClass;

    CopyTrainerId(playerRecord->trainerId, gSaveBlock2.playerTrainerId);
    StringCopy_TrainerRecordName(playerRecord->name, gSaveBlock2.playerName);

    playerRecord->winStreak = GetCurrentBattleTowerWinStreak(battleTowerLevelType);

    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
        playerRecord->greeting[i] = gSaveBlock1.easyChatBattleStart[i];

    for (i = 0; i < BATTLE_TOWER_PARTY_SIZE; i++)
        ConvertPokemonToBattleTowerPokemon(&gPlayerParty[gSaveBlock2.battleTower.selectedPartyMons[i] - 1], &playerRecord->party[i]);

    CalcRubyBattleTowerChecksum(&gSaveBlock2.battleTower.playerRecord);
    SaveCurrentWinStreak();
}

void SaveBattleTowerProgress(void)
{
    u8 battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    if (gSpecialVar_0x8004 == BATTLE_TOWER_SAVE_KEEP_STATUS || gSpecialVar_0x8004 == BATTLE_TOWER_CHALLENGE_STATUS_INACTIVE)
    {
        if (gSaveBlock2.battleTower.curStreakChallengesNum[battleTowerLevelType] > 1
         || gSaveBlock2.battleTower.curChallengeBattleNum[battleTowerLevelType] > 1)
            SaveBattleTowerRecord();
    }

    SetTowerInterviewData();

    gSaveBlock2.battleTower.battleOutcome = gBattleOutcome;

    if (gSpecialVar_0x8004 != BATTLE_TOWER_SAVE_KEEP_STATUS)
        gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType] = gSpecialVar_0x8004;

    VarSet(VAR_TEMP_0, 0);
    gSaveBlock2.battleTower.skipProgressSave = 1;
    TrySavingData(SAVE_BATTLE_TOWER);
}

void BattleTower_SoftReset(void)
{
    DoSoftReset();
}

void ValidateBattleTowerRecordChecksums(void)
{
    u32 j;
    s32 recordIndex;
    u32 *record = (u32 *)(&gSaveBlock2.battleTower.playerRecord);
    u32 checksum;

    checksum = 0;
    for (j = 0; j < (sizeof(struct RSBattleTowerRecord) / sizeof(u32)) - 1; j++)
        checksum += record[j];

    if (gSaveBlock2.battleTower.playerRecord.checksum != checksum)
        ClearBattleTowerRecord(&gSaveBlock2.battleTower.playerRecord);

    for (recordIndex = 0; recordIndex < BATTLE_TOWER_RECORD_COUNT; recordIndex++)
    {
        record = (u32 *)(&gSaveBlock2.battleTower.records[recordIndex]);
        checksum = 0;
        for (j = 0; j < (sizeof(struct RSBattleTowerRecord) / sizeof(u32)) - 1; j++)
            checksum += record[j];

        if (gSaveBlock2.battleTower.records[recordIndex].checksum != checksum)
            ClearBattleTowerRecord(&gSaveBlock2.battleTower.records[recordIndex]);
    }
}

void CalcRubyBattleTowerChecksum(struct RSBattleTowerRecord *record)
{
    u32 i;

    record->checksum = 0;
    for (i = 0; i < (sizeof(struct RSBattleTowerRecord) / sizeof(u32)) - 1; i++)
        record->checksum += ((u32 *)record)[i];
}

void ClearBattleTowerRecord(struct RSBattleTowerRecord *record)
{
    u32 i;

    for (i = 0; i < sizeof(struct RSBattleTowerRecord) / sizeof(u32); i++)
        ((u32 *)record)[i] = 0;
}

void SetTowerInterviewData(void)
{
    s32 i;

    GetBattleTowerTrainerName(gSaveBlock2.battleTower.defeatedByTrainerName);
    gSaveBlock2.battleTower.defeatedBySpecies = gBattleMons[1].species;
    gSaveBlock2.battleTower.firstMonSpecies = gBattleMons[0].species;

    for (i = 0; i < POKEMON_NAME_LENGTH; i++)
        gSaveBlock2.battleTower.firstMonNickname[i] = gBattleMons[0].nickname[i];
}

u16 GetCurrentBattleTowerWinStreak(u8 lvlMode)
{
    u16 winStreak = ((gSaveBlock2.battleTower.curStreakChallengesNum[lvlMode] - 1) * BATTLE_TOWER_STAGES_PER_CHALLENGE - 1)
                    + gSaveBlock2.battleTower.curChallengeBattleNum[lvlMode];

    if (winStreak > MAX_STREAK)
        return MAX_STREAK;
    else
        return winStreak;
}

void DetermineBattleTowerPrize(void)
{
    u8 levelType = gSaveBlock2.battleTower.battleTowerLevelType;

    if (gSaveBlock2.battleTower.curStreakChallengesNum[levelType] - 1 > 5)
        gSaveBlock2.battleTower.prizeItem = sLongStreakPrizes[Random() % ARRAY_COUNT(sLongStreakPrizes)];
    else
        gSaveBlock2.battleTower.prizeItem = sShortStreakPrizes[Random() % ARRAY_COUNT(sShortStreakPrizes)];
}

void GiveBattleTowerPrize(void)
{
    u8 battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    if (AddBagItem(gSaveBlock2.battleTower.prizeItem, 1) == TRUE)
    {
        CopyItemName(gSaveBlock2.battleTower.prizeItem, gStringVar1);
        gSpecialVar_Result = TRUE;
    }
    else
    {
        gSpecialVar_Result = FALSE;
        gSaveBlock2.battleTower.challengeStatus[battleTowerLevelType] = BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL;
    }
}

void AwardBattleTowerRibbons(void)
{
    s32 i;
    u32 partyIndex;
    struct Pokemon *pokemon;
    u8 ribbonType;
    u8 battleTowerLevelType = gSaveBlock2.battleTower.battleTowerLevelType;

    if (battleTowerLevelType != BATTLE_TOWER_LVL_50)
        ribbonType = MON_DATA_VICTORY_RIBBON;
    else
        ribbonType = MON_DATA_WINNING_RIBBON;

    gSpecialVar_Result = FALSE;

    if (GetCurrentBattleTowerWinStreak(battleTowerLevelType) > 55)
    {
        for (i = 0; i < BATTLE_TOWER_PARTY_SIZE; i++)
        {
            partyIndex = gSaveBlock2.battleTower.selectedPartyMons[i] - 1;
            pokemon = &gPlayerParty[partyIndex];
            if (!GetMonData(pokemon, ribbonType))
            {
                gSpecialVar_Result = TRUE;
                SetMonData(pokemon, ribbonType, &gSpecialVar_Result);
            }
        }
    }

    if (gSpecialVar_Result != 0)
        IncrementGameStat(GAME_STAT_RECEIVED_RIBBONS);
}

// This is a leftover debugging function that is used to populate the E-Reader
// trainer with the player's current data.
void FillEReaderTrainerWithPlayerData(void)
{
    struct BattleTowerEReaderTrainer *ereaderTrainer = &gSaveBlock2.battleTower.ereaderTrainer;
    s32 i, j;


    if (gSaveBlock2.playerGender != MALE)
    {
        ereaderTrainer->facilityClass = gTowerFemaleFacilityClasses[(gSaveBlock2.playerTrainerId[0] + gSaveBlock2.playerTrainerId[1]
                                                        + gSaveBlock2.playerTrainerId[2] + gSaveBlock2.playerTrainerId[3]) % ARRAY_COUNT(gTowerFemaleFacilityClasses)];
    }
    else
    {
        ereaderTrainer->facilityClass = gTowerMaleFacilityClasses[(gSaveBlock2.playerTrainerId[0] + gSaveBlock2.playerTrainerId[1]
                                                        + gSaveBlock2.playerTrainerId[2] + gSaveBlock2.playerTrainerId[3]) % ARRAY_COUNT(gTowerMaleFacilityClasses)];
    }

    CopyTrainerId(ereaderTrainer->trainerId, gSaveBlock2.playerTrainerId);
    StringCopy_TrainerRecordName(ereaderTrainer->name, gSaveBlock2.playerName);

    ereaderTrainer->winStreak = 1;

    j = 7;
    for (i = 0; i < EASY_CHAT_BATTLE_WORDS_COUNT; i++)
    {
        ereaderTrainer->greeting[i] = gSaveBlock1.easyChatBattleStart[i];
        ereaderTrainer->farewellPlayerLost[i] = j;
        ereaderTrainer->farewellPlayerWon[i] = j + 6;
        j++;
    }

    for (i = 0; i < (int)ARRAY_COUNT(ereaderTrainer->party); i++)
        ConvertPokemonToBattleTowerPokemon(&gPlayerParty[i], &ereaderTrainer->party[i]);

    SetEReaderTrainerChecksum(ereaderTrainer);
}

u8 GetEreaderTrainerFrontSpriteId(void)
{
    return gFacilityClassToPicIndex[gSaveBlock2.battleTower.ereaderTrainer.facilityClass];
}

u8 GetEreaderTrainerClassId(void)
{
    return gFacilityClassToTrainerClass[gSaveBlock2.battleTower.ereaderTrainer.facilityClass];
}

void GetEreaderTrainerName(u8 *trainerName)
{
    s32 i;

    for (i = 0; i < PLAYER_NAME_LENGTH; i++)
        trainerName[i] = gSaveBlock2.battleTower.ereaderTrainer.name[i];

    trainerName[i] = EOS;
}

// Checks if the saved E-Reader trainer is valid.
void ValidateEReaderTrainer(void)
{
    u32 i;
    u32 checksum;
    struct BattleTowerEReaderTrainer *ereaderTrainer;

    gSpecialVar_Result = FALSE;
    ereaderTrainer = &gSaveBlock2.battleTower.ereaderTrainer;

    checksum = 0;
    for (i = 0; i < sizeof(struct BattleTowerEReaderTrainer) / sizeof(u32) - 1; i++)
        checksum |= ((u32 *)ereaderTrainer)[i];

    if (checksum == 0)
    {
        gSpecialVar_Result = TRUE;
        return;
    }

    checksum = 0;
    for (i = 0; i < sizeof(struct BattleTowerEReaderTrainer) / sizeof(u32) - 1; i++)
        checksum += ((u32 *)ereaderTrainer)[i];

    if (gSaveBlock2.battleTower.ereaderTrainer.checksum != checksum)
    {
        ClearEReaderTrainer(&gSaveBlock2.battleTower.ereaderTrainer);
        gSpecialVar_Result = TRUE;
    }
}

void SetEReaderTrainerChecksum(struct BattleTowerEReaderTrainer *ereaderTrainer)
{
    s32 i;

    ereaderTrainer->checksum = 0;
    for (i = 0; i < sizeof(struct BattleTowerEReaderTrainer) / sizeof(u32) - 1; i++)
        ereaderTrainer->checksum += ((u32 *)ereaderTrainer)[i];
}

void ClearEReaderTrainer(struct BattleTowerEReaderTrainer *ereaderTrainer)
{
    u32 i;

    for (i = 0; i < sizeof(struct BattleTowerEReaderTrainer) / sizeof(u32); i++)
        ((u32 *)ereaderTrainer)[i] = 0;
}

void CopyEReaderTrainerGreeting(void)
{
    BattleTowerSpeechToString(gSaveBlock2.battleTower.ereaderTrainer.greeting);
}

void CopyEReaderTrainerFarewellMessage(void)
{
    if (gBattleOutcome == B_OUTCOME_DREW)
        gStringVar4[0] = EOS;
    else if (gBattleOutcome == B_OUTCOME_WON)
        BattleTowerSpeechToString(gSaveBlock2.battleTower.ereaderTrainer.farewellPlayerWon);
    else
        BattleTowerSpeechToString(gSaveBlock2.battleTower.ereaderTrainer.farewellPlayerLost);
}

void TryHideBattleTowerReporter(void)
{
    s32 i;

    for (i = 0; i < (s32) ARRAY_COUNT(gSaveBlock2.battleTower.challengeStatus); i++)
    {
        if (gSaveBlock2.battleTower.challengeStatus[i] == BATTLE_TOWER_CHALLENGE_STATUS_IN_PROGRESS)
            HideBattleTowerReporter();
    }
}

#if GERMAN
u8 GetBattleTowerTrainerFacilityClass(void)
{
    if (gSaveBlock2.battleTower.battleTowerTrainerId == BATTLE_TOWER_EREADER_TRAINER_ID)
        return gSaveBlock2.battleTower.ereaderTrainer.facilityClass;
    else if (gSaveBlock2.battleTower.battleTowerTrainerId >= BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID)
        return gSaveBlock2.battleTower.records[gSaveBlock2.battleTower.battleTowerTrainerId - BATTLE_TOWER_RECORD_MIXING_TRAINER_BASE_ID].facilityClass;
    else
        return gBattleTowerTrainers[gSaveBlock2.battleTower.battleTowerTrainerId].facilityClass;
}

u8 GetEreaderTrainerFacilityClass(void)
{
    return gSaveBlock2.battleTower.ereaderTrainer.facilityClass;
}
#endif
