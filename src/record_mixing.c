#include "global.h"
#include <stddef.h>
#include "random.h"
#include "constants/items.h"
#include "item.h"
#include "task.h"
#include "save.h"
#include "load_save.h"
#include "cable_club.h"
#include "link.h"
#include "tv.h"
#include "battle_tower.h"
#include "mystery_event_script.h"
#include "secret_base.h"
#include "mauville_old_man.h"
#include "sound.h"
#include "constants/songs.h"
#include "menu.h"
#include "overworld.h"
#include "fldeff_misc.h"
#include "script.h"
#include "event_data.h"
#include "strings.h"
#include "string_util.h"
#include "record_mixing.h"
#include "daycare.h"
#include "dewford_trend.h"
#include "ewram.h"

// Number of bytes of the record transferred at a time
#define BUFFER_CHUNK_SIZE 200

#define NUM_SWAP_COMBOS 3

// Used by several tasks in this file
#define tState        data[0]

struct PlayerRecordRS
{
    struct SecretBase secretBases[SECRET_BASES_COUNT];
    TVShow tvShows[TV_SHOWS_COUNT];
    PokeNews pokeNews[POKE_NEWS_COUNT];
    OldMan oldMan;
    struct DewfordTrend dewfordTrends[SAVED_TRENDS_COUNT];
    struct RecordMixingDaycareMail daycareMail;
    struct RSBattleTowerRecord battleTowerRecord;
    u16 giftItem;
    u16 filler11CA[0x33];
};

#define eReceivedRecords                (*(struct PlayerRecordRS *)(gSharedMem + 0x08000))
#define eSentRecord                     (*(struct PlayerRecordRS *)(gSharedMem + 0x18000))

EWRAM_DATA static struct RecordMixingDaycareMail sRecordMixMail = {0};

COMMON_DATA u32 gRecordStructSize = 0;

static bool8 sReadyToReceive;
static u8 sBattleTowerPlayerIndices[MAX_LINK_PLAYERS];

static struct SecretBase *sSecretBasesSave = gSaveBlock1.secretBases;
static TVShow *sTvShowsSave = gSaveBlock1.tvShows;
static PokeNews *sPokeNewsSave = gSaveBlock1.pokeNews;
static OldMan *sOldManSave = &gSaveBlock1.oldMan;
static struct DewfordTrend *sDewfordTrendsSave = gSaveBlock1.dewfordTrends;
static struct RecordMixingDaycareMail *sRecordMixMailSave = &sRecordMixMail;
static struct RSBattleTowerRecord *sBattleTowerSave = &gSaveBlock2.battleTower.playerRecord;

static void PrepareExchangePacket(void);
static void ReceiveExchangePacket(u32 multiplayerId);
static void Task_RecordMixing_SoundEffect(u8 taskId);
static void Task_MixingRecordsRecv(u8 taskId);
static void Task_SendPacket(u8 taskId);
static void Task_CopyReceiveBuffer(u8 taskId);
static void Task_WaitReceivePacket(u8 taskId);
static void Task_ReceivePacket(u8 taskId);
static void Task_SendPacket_SwitchToReceive(u8 taskId);
static void *LoadPtrFromTaskData(const u16 *taskData);
static void StorePtrInTaskData(void *records, u16 *taskData);
static u8 GetMultiplayerId_(void);
static u16 *GetPlayerRecvBuffer(u8 player);
void SetRecordStructSize(void);
static void ShufflePlayerIndices(u8 *data);
static void ReceiveOldManData(OldMan *records, size_t recordSize, u8 multiplayerId);
static void ReceiveBattleTowerData(void *records, size_t recordSize, u8 multiplayerId);
static u8 GetDaycareMailItemId(struct DaycareMail *mail);
static void SwapDaycareMail(u8 *records, size_t recordSize, u8 idxs[][2], u8 playerSlot1, u8 playerSlot2);
static u8 CalculateDaycareMailRandSum(const u8 *src);
static void ReceiveDaycareMailData(struct RecordMixingDaycareMail *records, size_t recordSize, u8 multiplayerId, TVShow *shows);
static void ReceiveGiftItem(u16 *item, u8 multiplayerId);
static void Task_DoRecordMixing(u8 taskId);

static const u8 sPlayerIdxOrders_2Player[2] = {1, 0};

static const u8 sPlayerIdxOrders_3Player[2][3] =
{
    {1, 2, 0},
    {2, 0, 1},
};

static const u8 sPlayerIdxOrders_4Player[9][4] =
{
    {1, 0, 3, 2},
    {3, 0, 1, 2},
    {2, 0, 3, 1},
    {1, 3, 0, 2},
    {2, 3, 0, 1},
    {3, 2, 0, 1},
    {1, 2, 3, 0},
    {2, 3, 1, 0},
    {3, 2, 1, 0},
};

// When 3 players can swap mail, the TV data selects a pair and the third player is left out.
static const u8 sDaycareMailSwapIds_3Player[NUM_SWAP_COMBOS][2] =
{
    {0, 1},
    {1, 2},
    {2, 0},
};

static const u8 sDaycareMailSwapIds_4Player[NUM_SWAP_COMBOS][MAX_LINK_PLAYERS] =
{
    {0, 1,   2, 3}, // 0 swaps with 1, 2 swaps with 3
    {0, 2,   1, 3},
    {0, 3,   2, 1},
};

void RecordMixingPlayerSpotTriggered(void)
{
    CreateTask_EnterCableClubSeat(Task_RecordMixing_Main);
}

static void PrepareExchangePacket(void)
{
    SetPlayerSecretBaseParty();
    DeactivateAllNormalTVShows();

    memcpy(eSentRecord.secretBases, sSecretBasesSave, sizeof(eSentRecord.secretBases));
    memcpy(eSentRecord.tvShows, sTvShowsSave, sizeof(eSentRecord.tvShows));
    memcpy(eSentRecord.pokeNews, sPokeNewsSave, sizeof(eSentRecord.pokeNews));
    memcpy(&eSentRecord.oldMan, sOldManSave, sizeof(eSentRecord.oldMan));
    memcpy(eSentRecord.dewfordTrends, sDewfordTrendsSave, sizeof(eSentRecord.dewfordTrends));
    sRecordMixMail.mail[0] = gSaveBlock1.daycare.misc.mail[0];
    sRecordMixMail.mail[1] = gSaveBlock1.daycare.misc.mail[1];
    InitDaycareMailRecordMixing(gSaveBlock1.daycare.mons, &sRecordMixMail);
    memcpy(&eSentRecord.daycareMail, sRecordMixMailSave, sizeof(struct RecordMixingDaycareMail));
    memcpy(&eSentRecord.battleTowerRecord, sBattleTowerSave, sizeof(struct RSBattleTowerRecord));

    if (GetMultiplayerId() == 0)
        eSentRecord.giftItem = GetRecordMixingGift();
}

static void ReceiveExchangePacket(u32 multiplayerId)
{
    ReceiveSecretBasesData(eReceivedRecords.secretBases, sizeof(struct PlayerRecordRS), multiplayerId);
    ReceiveTvShowsData(eReceivedRecords.tvShows, sizeof(struct PlayerRecordRS), multiplayerId);
    ReceivePokeNewsData(eReceivedRecords.pokeNews, sizeof(struct PlayerRecordRS), multiplayerId);
    ReceiveOldManData(&eReceivedRecords.oldMan, sizeof(struct PlayerRecordRS), multiplayerId);
    ReceiveDewfordTrendData(eReceivedRecords.dewfordTrends, sizeof(struct PlayerRecordRS), multiplayerId);
    ReceiveDaycareMailData(&eReceivedRecords.daycareMail,
        sizeof(struct PlayerRecordRS),
        multiplayerId,
        eReceivedRecords.tvShows);
    ReceiveBattleTowerData(&eReceivedRecords.battleTowerRecord, sizeof(struct PlayerRecordRS), multiplayerId);
    ReceiveGiftItem(&eReceivedRecords.giftItem, multiplayerId);
}

#define tCounter data[0]

static void Task_RecordMixing_SoundEffect(u8 taskId)
{
    if (++gTasks[taskId].tCounter == 50)
    {
        PlaySE(SE_M_ATTRACT);
        gTasks[taskId].tCounter = 0;
    }
}

#undef tCounter

#define tTimer       data[8]
#define tLinkTaskId  data[10]
#define tSoundTaskId data[15]

// Note: gSpecialVar_0x8005 here contains the player's spot id.
void Task_RecordMixing_Main(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    switch (tState)
    {
    case 0: // init
        SetLocalLinkPlayerId(gSpecialVar_0x8005);
        VarSet(VAR_TEMP_MIXED_RECORDS, 1);
        sReadyToReceive = FALSE;
        PrepareExchangePacket();
        CreateRecordMixingLights();
        tState = 1;
        tLinkTaskId = CreateTask(Task_MixingRecordsRecv, 80);
        tSoundTaskId = CreateTask(Task_RecordMixing_SoundEffect, 81);
        break;
    case 1: // wait for Task_MixingRecordsRecv
        if (!gTasks[tLinkTaskId].isActive)
        {
            tState = 2;
            FlagSet(FLAG_SYS_MIX_RECORD);
            DestroyRecordMixingLights();
            DestroyTask(tSoundTaskId);
        }
        break;
    case 2:
        tLinkTaskId = CreateTask(Task_DoRecordMixing, 10);
        tState = 3;
        PlaySE(SE_M_BATON_PASS);
        break;
    case 3: // wait for Task_DoRecordMixing
        if (!gTasks[tLinkTaskId].isActive)
        {
            tState = 4;
            tLinkTaskId = CreateTask_ReestablishCableClubLink();
            Menu_ClearWindowText();
            Menu_PrintText(gText_RecordMixingComplete, 2, 15);
            tTimer = 0;
        }
        break;
    case 4: // wait 60 frames
        if (++tTimer > 60)
            tState = 5;
        break;
    case 5: // Wait for the task created by CreateTask_ReestablishCableClubLink
        if (!gTasks[tLinkTaskId].isActive)
        {
            SetLinkWaitingForScript();
            Menu_EraseScreen();
            DestroyTask(taskId);
            ScriptContext_Enable();
        }
        break;
    }
}

#undef tTimer
#undef tLinkTaskId
#undef tSoundTaskId

// Task data for Task_MixingRecordsRecv and subsequent tasks
#define tSentRecord    data[2] // Used to store a ptr, so data[2] and data[3]
#define tNumChunksSent data[4]
#define tMultiplayerId data[5]
#define tCopyTaskId    data[10]

// Task data for Task_CopyReceiveBuffer
#define tParentTaskId     data[0]
#define tNumChunksRecv(i) data[1 + (i)] // Number of chunks of the record received per player
#define tRecvRecords      data[5] // Used to store a ptr, so data[5] and data[6]

static void Task_MixingRecordsRecv(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case 0:
        SetRecordStructSize();
        Menu_DisplayDialogueFrame();
        Menu_PrintText(gText_MixingRecords, 2, 15);
        task->data[8] = 0x708;
        task->tState = 400;
        ClearLinkCallback_2();
        break;
    case 100: // wait 20 frames
        if (++task->data[12] > 20)
        {
            task->data[12] = 0;
            task->tState = 101;
        }
        break;
    case 101:
        {
            u8 players = GetLinkPlayerCount_2();
            if (IsLinkMaster() == TRUE)
            {
                if (players == GetSavedPlayerCount())
                {
                    PlaySE(SE_PIN);
                    task->tState = 201;
                    task->data[12] = 0;
                }
            }
            else
            {
                PlaySE(SE_BOO);
                task->tState = 301;
            }
        }
        break;
    case 201:
        // We're the link master. Delay for 30 frames per connected player.
        if (GetSavedPlayerCount() == GetLinkPlayerCount_2() && ++task->data[12] > (GetLinkPlayerCount_2() * 30))
        {
            CheckShouldAdvanceLinkState();
            task->tState = 1;
        }
        break;
    case 301:
        if (GetSavedPlayerCount() == GetLinkPlayerCount_2())
            task->tState = 1;
        break;
    case 400: // wait 20 frames
        if (++task->data[12] > 20)
        {
            task->tState = 1;
            task->data[12] = 0;
        }
        break;
    case 1: // wait for handshake
        if (gReceivedRemoteLinkPlayers)
        {
            ConvertIntToDecimalStringN(gStringVar1, GetMultiplayerId_(), STR_CONV_MODE_LEADING_ZEROS, 2);
            task->tState = 5;
        }
        break;
    case 2:
        {
            u8 subTaskId;

            task->data[6] = GetLinkPlayerCount_2();
            task->tState = 0;
            task->tMultiplayerId = GetMultiplayerId_();
            task->func = Task_SendPacket;
            StorePtrInTaskData(&eSentRecord, &task->tSentRecord);
            subTaskId = CreateTask(Task_CopyReceiveBuffer, 0x50);
            task->tCopyTaskId = subTaskId;
            gTasks[subTaskId].tParentTaskId = taskId;
            StorePtrInTaskData((u8 *)&eReceivedRecords, &gTasks[subTaskId].tRecvRecords);
        }
        break;
    case 5: // wait 60 frames
        if (++task->data[10] > 60)
        {
            task->data[10] = 0;
            task->tState = 2;
        }
        break;
    }
}

static void Task_SendPacket(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    switch (task->tState)
    {
    case 0: // Copy record data chunk to send buffer
        {
            void *recordData = (u8 *)LoadPtrFromTaskData(&task->tSentRecord) + BUFFER_CHUNK_SIZE * task->tNumChunksSent;

            memcpy(gBlockSendBuffer, recordData, BUFFER_CHUNK_SIZE);
            task->tState++;
        }
        break;
    case 1:
        if (GetMultiplayerId() == 0)
            SendBlockRequest(BLOCK_REQ_SIZE_200);
        task->tState++;
        break;
    case 2:
        break;
    case 3:
        // The 4656-byte record takes 24 chunks. Only 56 bytes of the last chunk are copied on receipt.
        task->tNumChunksSent++;
        if ((u16)task->tNumChunksSent == (s32)(sizeof(struct PlayerRecordRS) / BUFFER_CHUNK_SIZE + 1))
            task->tState++;
        else
            task->tState = 0;
        break;
    case 4:
        if (!gTasks[task->tCopyTaskId].isActive)
            task->func = Task_SendPacket_SwitchToReceive;
    }
}

static void Task_CopyReceiveBuffer(u8 taskId)
{
    struct Task *task = &gTasks[taskId];
    s32 recvStatus = GetBlockReceivedStatus();
    u8 handledPlayers = 0;

    if (recvStatus == GetSavedLinkPlayerCountAsBitFlags())
    {
        u8 player;

        for (player = 0; player < GetLinkPlayerCount(); player++)
        {
            void *src;
            u8 *dest;

            if ((recvStatus >> player) & 1)
            {
                dest = LoadPtrFromTaskData(&task->tRecvRecords) + task->tNumChunksRecv(player) * BUFFER_CHUNK_SIZE + player * sizeof(struct PlayerRecordRS);
                src = GetPlayerRecvBuffer(player);
                if ((task->tNumChunksRecv(player) + 1) * BUFFER_CHUNK_SIZE > sizeof(struct PlayerRecordRS))
                    memcpy(dest, src, sizeof(struct PlayerRecordRS) - task->tNumChunksRecv(player) * BUFFER_CHUNK_SIZE);
                else
                    memcpy(dest, src, BUFFER_CHUNK_SIZE);
                ResetBlockReceivedFlag(player);
                task->tNumChunksRecv(player)++;
                if ((u16)task->tNumChunksRecv(player) == (s32)(sizeof(struct PlayerRecordRS) / BUFFER_CHUNK_SIZE + 1))
                    handledPlayers++;
            }
        }
        gTasks[task->tParentTaskId].tState++;
    }

    if (handledPlayers == GetLinkPlayerCount())
        DestroyTask(taskId);
}

static void Task_WaitReceivePacket(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    // Wait for Task_CopyReceiveBuffer to finish
    if (!gTasks[task->tCopyTaskId].isActive)
        DestroyTask(taskId);
}

static void Task_ReceivePacket(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    task->func = Task_WaitReceivePacket;
    if (sReadyToReceive == TRUE)
        ReceiveExchangePacket(task->tMultiplayerId);
}

static void Task_SendPacket_SwitchToReceive(u8 taskId)
{
    gTasks[taskId].func = Task_ReceivePacket;
    sReadyToReceive = TRUE;
}

static void *LoadPtrFromTaskData(const u16 *taskData)
{
    return (void *)(taskData[0] | (taskData[1] << 16));
}

static void StorePtrInTaskData(void *records, u16 *taskData)
{
    taskData[0] = (u32)records;
    taskData[1] = (u32)records >> 16;
}

static u8 GetMultiplayerId_(void)
{
    return GetMultiplayerId();
}

static u16 *GetPlayerRecvBuffer(u8 player)
{
    return gBlockRecvBuffer[player];
}

#undef tSentRecord
#undef tNumChunksSent
#undef tMultiplayerId
#undef tCopyTaskId
#undef tParentTaskId
#undef tNumChunksRecv
#undef tRecvRecords

void SetRecordStructSize(void)
{
    gRecordStructSize = sizeof(struct PlayerRecordRS);
}

static void ShufflePlayerIndices(u8 *data)
{
    u32 i;
    u32 linkTrainerId;
    u32 players = GetLinkPlayerCount();

    switch (players)
    {
    case 2:
        for (i = 0; i < ARRAY_COUNT(sPlayerIdxOrders_2Player); i++)
            data[i] = sPlayerIdxOrders_2Player[i];
        break;
    case 3:
        linkTrainerId = GetLinkPlayerTrainerId(0) % ARRAY_COUNT(sPlayerIdxOrders_3Player);
        for (i = 0; i < ARRAY_COUNT(sPlayerIdxOrders_3Player[0]); i++)
            data[i] = sPlayerIdxOrders_3Player[linkTrainerId][i];
        break;
    case 4:
        linkTrainerId = GetLinkPlayerTrainerId(0) % ARRAY_COUNT(sPlayerIdxOrders_4Player);
        for (i = 0; i < ARRAY_COUNT(sPlayerIdxOrders_4Player[0]); i++)
            data[i] = sPlayerIdxOrders_4Player[linkTrainerId][i];
        break;
    }
}

static void ReceiveOldManData(OldMan *records, size_t recordSize, u8 multiplayerId)
{
    u8 mixIndices[MAX_LINK_PLAYERS];
    OldMan *oldManSave;

    ShufflePlayerIndices(mixIndices);
    // Probably not how it was originally written, but this matches.
    // Moving the assignment before memcpy or using sOldManSave directly changes agbcc output.
    memcpy((void *)records + multiplayerId * recordSize, (oldManSave = sOldManSave), sizeof(OldMan));
    memcpy(oldManSave, (void *)records + mixIndices[multiplayerId] * recordSize, sizeof(OldMan));
    ResetMauvilleOldManFlag();
}

static void ReceiveBattleTowerData(void *records, size_t recordSize, u8 multiplayerId)
{
    ShufflePlayerIndices(sBattleTowerPlayerIndices);
    memcpy(records + recordSize * multiplayerId, records + recordSize * sBattleTowerPlayerIndices[multiplayerId], sizeof(struct RSBattleTowerRecord));
    PutNewBattleTowerRecord(records + recordSize * multiplayerId);
}

static u8 GetDaycareMailItemId(struct DaycareMail *mail)
{
    return mail->message.itemId;
}

// Indexes for a 2 element array used to store the multiplayer id and daycare
// slot that correspond to a daycare Pokémon that can hold an item.
enum {
    MULTIPLAYER_ID,
    DAYCARE_SLOT,
};

static void SwapDaycareMail(u8 *records, size_t recordSize, u8 idxs[][2], u8 playerSlot1, u8 playerSlot2)
{
    struct DaycareMail temp;
    struct RecordMixingDaycareMail *mixMail1, *mixMail2;

    // 1st player's daycare mail --> temp
    mixMail1 = (void *)records + recordSize * idxs[playerSlot1][MULTIPLAYER_ID];
    temp = mixMail1->mail[idxs[playerSlot1][DAYCARE_SLOT]];

    // 2nd player's daycare mail --> 1st player's daycare mail
    mixMail2 = (void *)records + recordSize * idxs[playerSlot2][MULTIPLAYER_ID];
    mixMail1->mail[idxs[playerSlot1][DAYCARE_SLOT]] = mixMail2->mail[idxs[playerSlot2][DAYCARE_SLOT]];

    // temp --> 2nd player's daycare mail
    mixMail2->mail[idxs[playerSlot2][DAYCARE_SLOT]] = temp;
}

static u8 CalculateDaycareMailRandSum(const u8 *src)
{
    int i;
    u8 sum = 0;

    for (i = 0; i < 256; i++)
        sum += src[i];
    return sum;
}

static void ReceiveDaycareMailData(struct RecordMixingDaycareMail *records, size_t recordSize, u8 multiplayerId, TVShow *shows)
{
    {
        u16 i, j;
        u8 linkPlayerCount;
        u8 tableId;
        struct RecordMixingDaycareMail *mixMail;
        u8 playerSlot1, playerSlot2;
        void *ptr;
        u8 unusedArr1[MAX_LINK_PLAYERS];
        u8 unusedArr2[MAX_LINK_PLAYERS];
        struct RecordMixingDaycareMail *unusedMixMail[MAX_LINK_PLAYERS];
        bool8 canHoldItem[MAX_LINK_PLAYERS][DAYCARE_MON_COUNT];
        u8 idxs[MAX_LINK_PLAYERS][2];
        u8 numDaycareCanHold;
        u16 oldSeed;

        oldSeed = Random();
        SeedRng(gLinkPlayers[0].trainerId);
        linkPlayerCount = GetLinkPlayerCount();
        for (i = 0; i < MAX_LINK_PLAYERS; i++)
        {
            unusedArr1[i] = 0xFF;
            unusedArr2[i] = 0;
            canHoldItem[i][0] = FALSE;
            canHoldItem[i][1] = FALSE;
        }
        numDaycareCanHold = 0;
        for (i = 0; i < linkPlayerCount; i++)
        {
            mixMail = (void *)records + recordSize * i;
            if (mixMail->numDaycareMons == 0)
                continue;

            for (j = 0; j < mixMail->numDaycareMons; j++)
            {
                if (!mixMail->cantHoldItem[j])
                    canHoldItem[i][j] = TRUE;
            }
        }

        j = 0;
        for (i = 0; i < linkPlayerCount; i++)
        {
            mixMail = (void *)records + recordSize * i;
            if (canHoldItem[i][0] == TRUE || canHoldItem[i][1] == TRUE)
                numDaycareCanHold++;

            if (canHoldItem[i][0] == TRUE && canHoldItem[i][1] == FALSE)
            {
                idxs[j][MULTIPLAYER_ID] = i;
                idxs[j][DAYCARE_SLOT] = 0;
                j++;
            }
            else if (canHoldItem[i][0] == FALSE && canHoldItem[i][1] == TRUE)
            {
                idxs[j][MULTIPLAYER_ID] = i;
                idxs[j][DAYCARE_SLOT] = 1;
                j++;
            }
            else if (canHoldItem[i][0] == TRUE && canHoldItem[i][1] == TRUE)
            {
                u32 itemId1, itemId2;

                idxs[j][MULTIPLAYER_ID] = i;
                itemId1 = GetDaycareMailItemId(&mixMail->mail[0]);
                itemId2 = GetDaycareMailItemId(&mixMail->mail[1]);
                if ((!itemId1 && !itemId2) || (itemId1 && itemId2))
                    idxs[j][DAYCARE_SLOT] = Random() % DAYCARE_MON_COUNT;
                else if (itemId1 && !itemId2)
                    idxs[j][DAYCARE_SLOT] = 0;
                else if (!itemId1 && itemId2)
                    idxs[j][DAYCARE_SLOT] = 1;
                j++;
            }
        }

        for (i = 0; i < MAX_LINK_PLAYERS; i++)
        {
            mixMail = &records[recordSize * multiplayerId];
            unusedMixMail[i] = mixMail;
        }

        tableId = CalculateDaycareMailRandSum((void *)shows) % NUM_SWAP_COMBOS;
        switch (numDaycareCanHold)
        {
        case 2:
            SwapDaycareMail((void *)records, recordSize, idxs, 0, 1);
            break;
        case 3:
            playerSlot1 = sDaycareMailSwapIds_3Player[tableId][0];
            playerSlot2 = sDaycareMailSwapIds_3Player[tableId][1];
            SwapDaycareMail((void *)records, recordSize, idxs, playerSlot1, playerSlot2);
            break;
        case 4:
            ptr = idxs;
            playerSlot1 = sDaycareMailSwapIds_4Player[tableId][0];
            playerSlot2 = sDaycareMailSwapIds_4Player[tableId][1];
            SwapDaycareMail((void *)records, recordSize, ptr, playerSlot1, playerSlot2);
            playerSlot1 = sDaycareMailSwapIds_4Player[tableId][2];
            playerSlot2 = sDaycareMailSwapIds_4Player[tableId][3];
            SwapDaycareMail((void *)records, recordSize, ptr, playerSlot1, playerSlot2);
            break;
        }

        mixMail = (void *)records + multiplayerId * recordSize;
        gSaveBlock1.daycare.misc.mail[0] = mixMail->mail[0];
        gSaveBlock1.daycare.misc.mail[1] = mixMail->mail[1];
        //memcpy(&gSaveBlock1.daycare.misc.mail[0], &mixMail->mail[0], sizeof(struct DaycareMail));
        //memcpy(&gSaveBlock1.daycare.misc.mail[1], &mixMail->mail[1], sizeof(struct DaycareMail));
        SeedRng(oldSeed);
    }
}


static void ReceiveGiftItem(u16 *item, u8 multiplayerId)
{
    if (multiplayerId != 0 && *item != ITEM_NONE)
    {
        if (GetPocketByItemId(*item) == POCKET_KEY_ITEMS)
        {
            if (!CheckBagHasItem(*item, 1) && !CheckPCHasItem(*item, 1) && AddBagItem(*item, 1))
            {
                VarSet(VAR_TEMP_RECORD_MIX_GIFT_ITEM, *item);
                StringCopy(gStringVar1, gLinkPlayers[0].name);
                if (*item == ITEM_EON_TICKET)
                    FlagSet(FLAG_ENABLE_SHIP_SOUTHERN_ISLAND);
            }
            else
            {
                VarSet(VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE);
            }
        }
        else
        {
            if (AddBagItem(*item, 1) == TRUE)
            {
                VarSet(VAR_TEMP_RECORD_MIX_GIFT_ITEM, *item);
                StringCopy(gStringVar1, gLinkPlayers[0].name);
            }
            else
            {
                VarSet(VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE);
            }
        }
    }
}

static void Task_DoRecordMixing(u8 taskId)
{
    struct Task *task = &gTasks[taskId];

    switch (task->tState)
    {
    case 0:
        task->tState++;
        break;
    case 1:
        task->tState++;
        break;
    case 2:
        SetContinueGameWarpStatusToDynamicWarp();
        WriteSaveBlock2();
        task->tState++;
        break;
    case 3:
        if (WriteSaveBlock1Sector() != 0)
        {
            ClearContinueGameWarpStatus2();
            task->tState++;
            task->data[1] = 0;
        }
        break;
    case 4:
        if (++task->data[1] > 10)
        {
            SetCloseLinkCallback();
            task->tState++;
        }
        break;
    case 5:
        if (!gReceivedRemoteLinkPlayers)
            DestroyTask(taskId);
        break;
    }
}
