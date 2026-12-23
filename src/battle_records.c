#include "global.h"
#include "battle_records.h"
#include "link.h"
#include "battle.h"
#include "battle_tower.h"
#include "overworld.h"
#include "strings.h"
#include "string_util.h"
#include "trainer_card.h"
#include "menu.h"
#include "constants/battle_tower.h"
#include "constants/game_stat.h"

struct DebugLinkBattleRecord
{
    u16 trainerId;
    u8 playerName[10];
};

#if DEBUG
const struct DebugLinkBattleRecord gDebugLinkBattleRecords[] =
{
    { 1, _("NUMBER1") },
    { 2, DTR("ナンバー2", "NUMBER2") },
    { 3, DTR("ナンバー3", "NUMBER3") },
    { 4, DTR("ナンバー4", "NUMBER4") },
    { 5, DTR("ナンバー5", "NUMBER5") },
    { 6, DTR("ナンバー6", "NUMBER6") },
    { 7, DTR("ナンバー7", "NUMBER7") },
};

const struct {u8 playerNumber; u8 battleOutcome;} gDebugLinkBattleRecordUpdates[] =
{
    { 1, B_OUTCOME_WON },
    { 2, B_OUTCOME_WON },
    { 3, B_OUTCOME_WON },
};
#endif

static void ClearLinkBattleRecord(struct LinkBattleRecord *record)
{
    CpuFill16(0, record, sizeof(struct LinkBattleRecord));
    record->name[0] = EOS;
    record->trainerId = 0;
    record->wins = 0;
    record->losses = 0;
    record->draws = 0;
}

static void ClearLinkBattleRecords(struct LinkBattleRecord *records)
{
    s32 i;
    for (i = 0; i < LINK_B_RECORDS_COUNT; i++)
    {
        ClearLinkBattleRecord(records + i);
    }
    SetGameStat(GAME_STAT_LINK_BATTLE_WINS, 0);
    SetGameStat(GAME_STAT_LINK_BATTLE_LOSSES, 0);
    SetGameStat(GAME_STAT_LINK_BATTLE_DRAWS, 0);
}

static s32 GetLinkBattleRecordTotalBattles(struct LinkBattleRecord *record)
{
    return record->wins + record->losses + record->draws;
}

static s32 FindLinkBattleRecord(struct LinkBattleRecord *records, const u8 *name, u16 trainerId)
{
    s32 i;

    for (i = 0; i < LINK_B_RECORDS_COUNT; i++)
    {
        memcpy(gStringVar1, records[i].name, PLAYER_NAME_LENGTH);
        gStringVar1[PLAYER_NAME_LENGTH] = EOS;
        if (!StringCompareWithoutExtCtrlCodes(gStringVar1, name) && records[i].trainerId == trainerId)
            return i;
    }

    return LINK_B_RECORDS_COUNT;
}

static void SortLinkBattleRecords(struct LinkBattleRecord *records)
{
    s32 i, j;

    for (i = LINK_B_RECORDS_COUNT - 1; i > 0; i--)
    {
        for (j = i - 1; j >= 0; j--)
        {
            s32 totalBattlesI = GetLinkBattleRecordTotalBattles(&records[i]);
            s32 totalBattlesJ = GetLinkBattleRecordTotalBattles(&records[j]);

            if (totalBattlesI > totalBattlesJ)
            {
                struct LinkBattleRecord temp = records[i];
                records[i] = records[j];
                records[j] = temp;
            }
        }
    }
}

static void UpdateLinkBattleRecord(struct LinkBattleRecord *record, s32 battleOutcome)
{
    switch (battleOutcome)
    {
    case B_OUTCOME_WON:
        record->wins++;
        if (record->wins > 9999)
            record->wins = 9999;
        break;
    case B_OUTCOME_LOST:
        record->losses++;
        if (record->losses > 9999)
            record->losses = 9999;
        break;
    case B_OUTCOME_DREW:
        record->draws++;
        if (record->draws > 9999)
            record->draws = 9999;
        break;
    }
}

static void UpdateLinkBattleGameStats(s32 battleOutcome)
{
    u8 stat;

    switch (battleOutcome)
    {
    case B_OUTCOME_WON:
        stat = GAME_STAT_LINK_BATTLE_WINS;
        break;
    case B_OUTCOME_LOST:
        stat = GAME_STAT_LINK_BATTLE_LOSSES;
        break;
    case B_OUTCOME_DREW:
        stat = GAME_STAT_LINK_BATTLE_DRAWS;
        break;
    default:
        return;
    }

    if (GetGameStat(stat) < 9999)
        IncrementGameStat(stat);
}

static void UpdateLinkBattleRecords(struct LinkBattleRecord *records, const u8 *name, u16 trainerId, s32 battleOutcome, u8 language)
{
    s32 index;

    UpdateLinkBattleGameStats(battleOutcome);
    SortLinkBattleRecords(records);
    index = FindLinkBattleRecord(records, name, trainerId);
    if (index == LINK_B_RECORDS_COUNT)
    {
        index = LINK_B_RECORDS_COUNT - 1;
        ClearLinkBattleRecord(&records[index]);
        if (language == LANGUAGE_JAPANESE)
        {
            records[index].name[0] = EXT_CTRL_CODE_BEGIN;
            records[index].name[1] = EXT_CTRL_CODE_JPN;
            StringCopyN(records[index].name + 2, name, PLAYER_NAME_LENGTH - 2);
        }
        else
        {
            StringCopyN(records[index].name, name, PLAYER_NAME_LENGTH);
        }

        // needed block to match
        {
            struct LinkBattleRecord *record = &records[index];
            record->trainerId = trainerId;
        }
    }
    UpdateLinkBattleRecord(&records[index], battleOutcome);
    SortLinkBattleRecords(records);
}

void ClearPlayerLinkBattleRecords(void)
{
    ClearLinkBattleRecords(gSaveBlock1.linkBattleRecords);
}

static void IncTrainerCardWins(s32 battler)
{
    u16 *wins = &gTrainerCards[battler].linkBattleWins;
    (*wins)++;
    if (*wins > 9999)
        *wins = 9999;
}

static void IncTrainerCardLosses(s32 battler)
{
    u16 *losses = &gTrainerCards[battler].linkBattleLosses;
    (*losses)++;
    if (*losses > 9999)
        *losses = 9999;
}

static void UpdateTrainerCardWinsLosses(s32 battler)
{
    switch (gBattleOutcome)
    {
    case B_OUTCOME_WON:
        IncTrainerCardWins(BATTLE_OPPOSITE(battler));
        IncTrainerCardLosses(battler);
        break;
    case B_OUTCOME_LOST:
        IncTrainerCardLosses(BATTLE_OPPOSITE(battler));
        IncTrainerCardWins(battler);
        break;
    }
}

void UpdatePlayerLinkBattleRecords(s32 battler)
{
    UpdateTrainerCardWinsLosses(battler);
    UpdateLinkBattleRecords(
        gSaveBlock1.linkBattleRecords,
        gTrainerCards[battler].playerName,
        gTrainerCards[battler].trainerId,
        gBattleOutcome,
        gLinkPlayers[gLinkPlayerObjectEvents[battler].linkPlayerId].language);
}

#if DEBUG
void Debug_CreateSampleLinkBattleRecords(void)
{
    u32 i;

    ClearPlayerLinkBattleRecords();
    for (i = 0; i < ARRAY_COUNT(gDebugLinkBattleRecordUpdates); i++)
    {
        u32 id = gDebugLinkBattleRecordUpdates[i].playerNumber - 1;

        UpdateLinkBattleRecords(
            gSaveBlock1.linkBattleRecords,
            gDebugLinkBattleRecords[id].playerName,
            gDebugLinkBattleRecords[id].trainerId,
            gDebugLinkBattleRecordUpdates[i].battleOutcome,
            gLinkPlayers[gLinkPlayerObjectEvents[id].linkPlayerId].language);
    }
}
#endif

static void PrintLinkBattleWinsLossesDraws(struct LinkBattleRecord *records)
{
    ConvertIntToDecimalStringN_DigitWidth6(gStringVar1, GetGameStat(GAME_STAT_LINK_BATTLE_WINS), STR_CONV_MODE_RIGHT_ALIGN, 4);
    ConvertIntToDecimalStringN_DigitWidth6(gStringVar2, GetGameStat(GAME_STAT_LINK_BATTLE_LOSSES), STR_CONV_MODE_RIGHT_ALIGN, 4);
    ConvertIntToDecimalStringN_DigitWidth6(gStringVar3, GetGameStat(GAME_STAT_LINK_BATTLE_DRAWS), STR_CONV_MODE_RIGHT_ALIGN, 4);
    Menu_PrintText(gText_TotalRecordWLD, 3, 3);
}

static void PrintLinkBattleRecord(struct LinkBattleRecord *record, u8 y)
{
    if (record->wins == 0 && record->losses == 0 && record->draws == 0)
    {
        // empty slot
        u8 buffer[16];
        buffer[0] = EXT_CTRL_CODE_BEGIN;
        buffer[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        buffer[2] = 6;
        buffer[3] = EXT_CTRL_CODE_BEGIN;
        buffer[4] = EXT_CTRL_CODE_CLEAR;
        buffer[5] = 1;
        StringCopy(buffer + 6, sText_DashesNoPlayer);
        Menu_PrintText(buffer, 3, y);
        StringCopy(buffer + 6, sText_DashesNoScore);
        Menu_PrintText(buffer, 11, y);
        Menu_PrintText(buffer, 17, y);
        Menu_PrintText(buffer, 23, y);
    }
    else
    {
        StringFillWithTerminator(gStringVar1, PLAYER_NAME_LENGTH + 1);
        StringCopyN(gStringVar1, record->name, PLAYER_NAME_LENGTH);
        Menu_PrintText(gStringVar1, 3, y);
        gStringVar1[0] = EXT_CTRL_CODE_BEGIN;
        gStringVar1[1] = EXT_CTRL_CODE_MIN_LETTER_SPACING;
        gStringVar1[2] = 6;
        ConvertIntToDecimalStringN(gStringVar1 + 3, record->wins, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(gStringVar1, 11, y);
        ConvertIntToDecimalStringN(gStringVar1 + 3, record->losses, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(gStringVar1, 17, y);
        ConvertIntToDecimalStringN(gStringVar1 + 3, record->draws, STR_CONV_MODE_RIGHT_ALIGN, 4);
        Menu_PrintText(gStringVar1, 23, y);
    }
}

void ShowLinkBattleRecords(void)
{
    s32 i;

    Menu_DrawStdWindowFrame(1, 0, 28, 18);
    MenuPrint_Centered(gText_PlayersBattleResults, 0, 1, 240);

    PrintLinkBattleWinsLossesDraws(gSaveBlock1.linkBattleRecords);
#if ENGLISH || SPANISH
    Menu_PrintText(gText_WinLoseDraw, 12, 6);
#elif ITALIAN
    Menu_PrintTextPixelCoords(gText_WinLoseDraw, 82, 48, 1);
#elif FRENCH
    Menu_PrintTextPixelCoords(gText_WinLoseDraw, 85, 48, 1);
#else
    Menu_PrintTextPixelCoords(gText_WinLoseDraw, 88, 48, 1);
#endif

    for (i = 0; i < LINK_B_RECORDS_COUNT; i++)
    {
        PrintLinkBattleRecord(&gSaveBlock1.linkBattleRecords[i], 6 + (i + 1) * 2);
    }
}

static bool32 IsWinStreakActive(u8 lvlMode)
{
    struct BattleTowerData *battleTower = &gSaveBlock2.battleTower;

    switch (battleTower->challengeStatus[lvlMode])
    {
    case BATTLE_TOWER_CHALLENGE_STATUS_INACTIVE:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_IN_PROGRESS:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_PAUSED:
        return TRUE;
    case BATTLE_TOWER_CHALLENGE_STATUS_WON:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES:
        return TRUE;
    case BATTLE_TOWER_CHALLENGE_STATUS_LOST:
        return FALSE;
    case BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL:
        return TRUE;
    default:
        return FALSE;
    }
}

static void TowerPrintStreak(const u8 *str, u16 streak, u8 left, u8 top)
{
    Menu_PrintText(str, left, top);
    if (streak > MAX_STREAK)
        streak = MAX_STREAK;
    AlignInt1InMenuWindow(gStringVar1, streak, 24, 1);
    Menu_PrintText(gText_WinStreak, left + LANG_VAL(7, 6, 7, 7, 7), top);
}

static void TowerPrintRecordStreak(u8 lvlMode, u8 left, u8 top)
{
    struct BattleTowerData *battleTower = &gSaveBlock2.battleTower;
    u16 winStreak = battleTower->recordWinStreaks[lvlMode];
    TowerPrintStreak(gText_Record, winStreak, left, top);
}

static u16 TowerGetWinStreak(u8 lvlMode)
{
    u16 winStreak = gSaveBlock2.battleTower.currentWinStreaks[lvlMode];
    if (winStreak > MAX_STREAK)
        return MAX_STREAK;
    else
        return winStreak;
}

static void TowerPrintPrevOrCurrentStreak(u8 lvlMode, u8 left, u8 top)
{
    u16 winStreak = TowerGetWinStreak(lvlMode);
    if (IsWinStreakActive(lvlMode) == TRUE)
        TowerPrintStreak(gText_Current, winStreak, left, top);
    else
        TowerPrintStreak(gText_Prev, winStreak, left, top);
}

void ShowBattleTowerRecords(void)
{
    u16 i;
    Menu_DrawStdWindowFrame(3, 1, 27, 17);
    MenuPrint_Centered(gText_BattleTowerResults, 3, 2, 0xC8);
    Menu_PrintText(gText_Lv502, 5, 6);
    Menu_PrintText(gText_Lv1002, 5, 12);
    for (i = 5; i < 26; i++)
    {
        Menu_PrintChar(CHAR_HYPHEN, i, 10);
    }
    TowerPrintPrevOrCurrentStreak(BATTLE_TOWER_LVL_50, 10, 6);
    TowerPrintRecordStreak(BATTLE_TOWER_LVL_50, 10, 8);
    TowerPrintPrevOrCurrentStreak(BATTLE_TOWER_LVL_100, 10, 12);
    TowerPrintRecordStreak(BATTLE_TOWER_LVL_100, 10, 14);
}
