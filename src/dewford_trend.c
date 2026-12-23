#include "global.h"
#include "dewford_trend.h"
#include "easy_chat.h"
#include "event_data.h"
#include "link.h"
#include "ewram.h"
#include "random.h"
#include "text.h"
#include "string_util.h"
#include "constants/easy_chat.h"

/*
    ## Overview ##
    This file handles the "Dewford Trend", a pair of Easy Chat words
    repeated by NPCs around Dewford Hall.

    The NPC outside Dewford Hall will ask what the player thinks of the
    current trendy phrase, and the player may submit a new pair of words.
    The first new phrase is accepted automatically if the player hasn't
    mixed records. Otherwise it must outrank the current phrase to replace it
    (see TrySetTrendyPhrase).

    ## struct DewfordTrend ##
    Information about a Dewford trend is stored in a struct DewfordTrend.
    In addition to the two easy chat words that make up the trend's phrase,
    each trend has a few randomly generated values associated with it.
    - rand:
        SeedTrendRng assigns this 16-bit value when it initializes a trend.
        It's used in calculations for Feebas tiles and Slot Machines.
    - trendiness / maxTrendiness:
        maxTrendiness starts between 30 and 127 inclusive. The initial
        trendiness ranges from 30 to maxTrendiness.
    - gainingTrendiness:
        This is a flag that determines whether a phrase should be gaining or losing
        trendiness. The direction reverses at 0 and maxTrendiness.

    ## Saving trends ##
    Each new phrase is saved in gSaveBlock1.dewfordTrends[].
    Up to SAVED_TRENDS_COUNT (5) trends may be saved at one time. The trends in this array are kept
    in sorted order from most trendy to least trendy. The current trendy phrase is always at
    gSaveBlock1.dewfordTrends[0]. Mixing records pools the players' trends and keeps the
    trendier copy of each duplicate phrase (see ReceiveDewfordTrendData).
*/

enum {
    SORT_MODE_NORMAL,
    SORT_MODE_MAX_FIRST,
    SORT_MODE_FULL,
};

static void SortTrends(struct DewfordTrend *trends, u16 numTrends, u8 mode);
static bool8 CompareTrends(struct DewfordTrend *a, struct DewfordTrend *b, u8 mode);
static void SeedTrendRng(struct DewfordTrend *trend);
static bool8 IsPhraseInSavedTrends(u16 *phrase);
static bool8 IsEasyChatPairEqual(u16 *words1, u16 *words2);
static s16 GetSavedTrendIndex(struct DewfordTrend *trend, u16 numSaved);

void InitDewfordTrend(void)
{
    u16 i;

    for (i = 0; i < SAVED_TRENDS_COUNT; i++)
    {
        gSaveBlock1.dewfordTrends[i].words[0] = GetRandomEasyChatWordFromGroup(EC_GROUP_CONDITIONS);

        if (Random() & 1)
            gSaveBlock1.dewfordTrends[i].words[1] = GetRandomEasyChatWordFromGroup(EC_GROUP_LIFESTYLE);
        else
            gSaveBlock1.dewfordTrends[i].words[1] = GetRandomEasyChatWordFromGroup(EC_GROUP_HOBBIES);

        gSaveBlock1.dewfordTrends[i].gainingTrendiness = Random() & 1;
        SeedTrendRng(&gSaveBlock1.dewfordTrends[i]);
    }
    SortTrends(gSaveBlock1.dewfordTrends, SAVED_TRENDS_COUNT, SORT_MODE_NORMAL);
}

void UpdateDewfordTrendPerDay(u16 days)
{
    u16 i;

    if (days != 0)
    {
        u32 clockRand = days * 5;

        for (i = 0; i < SAVED_TRENDS_COUNT; i++)
        {
            u32 trendiness;
            u32 rand = clockRand;
            struct DewfordTrend *trend = &gSaveBlock1.dewfordTrends[i];

            if (!trend->gainingTrendiness)
            {
                // Lose trendiness until it becomes 0
                if (trend->trendiness >= (u16)rand)
                {
                    trend->trendiness -= rand;
                    if (trend->trendiness == 0)
                        trend->gainingTrendiness = TRUE;
                    continue;
                }
                rand -= trend->trendiness;
                trend->trendiness = 0;
                trend->gainingTrendiness = TRUE;
            }

            trendiness = trend->trendiness + rand;
            if ((u16)trendiness > trend->maxTrendiness)
            {
                // Reached limit, reset trendiness
                u32 newTrendiness = trendiness % trend->maxTrendiness;
                trendiness = trendiness / trend->maxTrendiness;

                trend->gainingTrendiness = trendiness ^ 1;
                if (trend->gainingTrendiness)
                    trend->trendiness = newTrendiness;
                else
                    trend->trendiness = trend->maxTrendiness - newTrendiness;
            }
            else
            {
                // Increase trendiness
                trend->trendiness = trendiness;

                // Start losing trendiness when the trend reaches its max
                if (trend->trendiness == trend->maxTrendiness)
                    trend->gainingTrendiness = FALSE;
            }
        }
        SortTrends(gSaveBlock1.dewfordTrends, SAVED_TRENDS_COUNT, SORT_MODE_NORMAL);
    }
}

// Returns TRUE if the current trendy phrase was successfully changed to the given phrase
// Returns FALSE otherwise
// Regardless of whether or not the current trendy phrase was changed, the submitted
// phrase is in gSaveBlock1.dewfordTrends when this function returns.
bool8 TrySetTrendyPhrase(u16 *phrase)
{
    struct DewfordTrend trend = {0};
    u16 i;

    if (!IsPhraseInSavedTrends(phrase))
    {
        if (!FlagGet(FLAG_SYS_CHANGED_DEWFORD_TREND))
        {
            FlagSet(FLAG_SYS_CHANGED_DEWFORD_TREND);

            // Check whether the player has mixed records
            if (!FlagGet(FLAG_SYS_MIX_RECORD))
            {
                // This is the first new phrase submitted before mixing records
                // Keep the current trend values and just set the new words
                gSaveBlock1.dewfordTrends[0].words[0] = phrase[0];
                gSaveBlock1.dewfordTrends[0].words[1] = phrase[1];
                return TRUE;
            }
        }

        // Initialize DewfordTrend using given phrase
        trend.words[0] = phrase[0];
        trend.words[1] = phrase[1];
        trend.gainingTrendiness = TRUE;
        SeedTrendRng(&trend);

        for (i = 0; i < SAVED_TRENDS_COUNT; i++)
        {
            if (CompareTrends(&trend, &gSaveBlock1.dewfordTrends[i], SORT_MODE_NORMAL))
            {
                // The new trend won the comparison with dewfordTrends[i]
                // Shift other trends back to insert new trend
                u16 j = SAVED_TRENDS_COUNT - 1;
                while (j > i)
                {
                    gSaveBlock1.dewfordTrends[j] = gSaveBlock1.dewfordTrends[j - 1];
                    j--;
                }
                gSaveBlock1.dewfordTrends[i] = trend;

                // If i is 0, the given phrase is the new current phrase
                return (i == 0);
            }
        }

        // The new trend won no comparisons, put it in last
        gSaveBlock1.dewfordTrends[SAVED_TRENDS_COUNT - 1] = trend;
    }
    return FALSE;
}


static void SortTrends(struct DewfordTrend *trends, u16 numTrends, u8 mode)
{
    u16 i;
    for (i = 0; i < numTrends; i++)
    {
        u16 j;
        for (j = i + 1; j < numTrends; j++)
        {
            if (CompareTrends(&trends[j], &trends[i], mode))
            {
                struct DewfordTrend temp;
                SWAP(trends[j], trends[i], temp);
            }
        }
    }
}

#define SAVED_TRENDS_SIZE (sizeof(struct DewfordTrend) * SAVED_TRENDS_COUNT)

void ReceiveDewfordTrendData(struct DewfordTrend *linkedTrends, size_t size, u8 unused)
{
    u16 i;
    u16 j;
    u16 numTrends;
    struct DewfordTrend *src;
    struct DewfordTrend *dst;
    u16 players = GetLinkPlayerCount();

    // Buffer the new trends being received via Record Mixing
    for (i = 0; i < players; i++)
        memcpy(&eLinkedDewfordTrendsBuffer[i * SAVED_TRENDS_COUNT], (u8 *)linkedTrends + i * size, SAVED_TRENDS_SIZE);

    // Determine which of the received trends should be saved.
    src = eLinkedDewfordTrendsBuffer;
    dst = eSavedDewfordTrendsBuffer;
    numTrends = 0;
    for (i = 0; i < players; i++)
    {
        for (j = 0; j < SAVED_TRENDS_COUNT; j++)
        {
            s16 idx = GetSavedTrendIndex(src, numTrends);
            if (idx < 0)
            {
                // This phrase is not a currently saved trend, save it
                *(dst++) = *src;
                numTrends++;
            }
            else
            {
                // This phrase already exists as a saved phrase
                // Only overwrite it if it's "trendier"
                if (eSavedDewfordTrendsBuffer[idx].trendiness < src->trendiness)
                    eSavedDewfordTrendsBuffer[idx] = *src;
            }
            src++;
        }
    }
    SortTrends(eSavedDewfordTrendsBuffer, numTrends, SORT_MODE_FULL);

    // Overwrite current saved trends with new saved trends
    src = eSavedDewfordTrendsBuffer;
    dst = gSaveBlock1.dewfordTrends;
    for (i = 0; i < SAVED_TRENDS_COUNT; i++)
        *(dst++) = *(src++);
}

void BufferTrendyPhraseString(void)
{
    struct DewfordTrend *trend = &gSaveBlock1.dewfordTrends[gSpecialVar_0x8004];
    ConvertEasyChatWordsToString(gStringVar1, trend->words, 2, 1);
}

// Set VAR_RESULT to TRUE if the current trendy phrase is "boring", FALSE otherwise
// This only influences the comment of an NPC inside the Dewford Town Hall
void IsTrendyPhraseBoring(void)
{
    bool16 result = FALSE;

    do
    {
        if (gSaveBlock1.dewfordTrends[0].trendiness - gSaveBlock1.dewfordTrends[1].trendiness > 1)
            break;
        if (gSaveBlock1.dewfordTrends[0].gainingTrendiness)
            break;
        if (!gSaveBlock1.dewfordTrends[1].gainingTrendiness)
            break;
        result = TRUE;
    } while (0);

    gSpecialVar_Result = result;
}

// A painting hangs on the wall of the Dewford Hall
// The eight indices select four painting titles and five debate scripts.
// See DewfordTown_Hall_EventScript_Painting and DewfordTown_Hall_EventScript_DoTrendDebate
void GetDewfordHallPaintingNameIndex(void)
{
    gSpecialVar_Result = (gSaveBlock1.dewfordTrends[0].words[0] + gSaveBlock1.dewfordTrends[0].words[1]) & 7;
}

// Returns TRUE if a > b (a is "trendier" than b), FALSE if a < b (b is "trendier" than a)
// How one trend is compared to the other depends on the mode
// Ties return TRUE in SORT_MODE_FULL and are broken randomly in the other modes.
static bool8 CompareTrends(struct DewfordTrend *a, struct DewfordTrend *b, u8 mode)
{
    switch (mode)
    {
    case SORT_MODE_NORMAL:
        if (a->trendiness > b->trendiness) return TRUE;
        if (a->trendiness < b->trendiness) return FALSE;

        if (a->maxTrendiness > b->maxTrendiness) return TRUE;
        if (a->maxTrendiness < b->maxTrendiness) return FALSE;
        break;
    case SORT_MODE_MAX_FIRST: // Unused
        if (a->maxTrendiness > b->maxTrendiness) return TRUE;
        if (a->maxTrendiness < b->maxTrendiness) return FALSE;

        if (a->trendiness > b->trendiness) return TRUE;
        if (a->trendiness < b->trendiness) return FALSE;
        break;
    case SORT_MODE_FULL:
        if (a->trendiness > b->trendiness) return TRUE;
        if (a->trendiness < b->trendiness) return FALSE;

        if (a->maxTrendiness > b->maxTrendiness) return TRUE;
        if (a->maxTrendiness < b->maxTrendiness) return FALSE;

        if (a->rand > b->rand) return TRUE;
        if (a->rand < b->rand) return FALSE;

        if (a->words[0] > b->words[0]) return TRUE;
        if (a->words[0] < b->words[0]) return FALSE;

        if (a->words[1] > b->words[1]) return TRUE;
        if (a->words[1] < b->words[1]) return FALSE;
        return TRUE;
    }

    // Invalid mode given, or trends are equal in SORT_MODE_NORMAL or SORT_MODE_MAX_FIRST
    // Randomly pick one of the phrases
    return Random() & 1;
}

static void SeedTrendRng(struct DewfordTrend *trend)
{
    u16 rand;

    rand = Random() % 98;
    if (rand > 50)
    {
        rand = Random() % 98;
        if (rand > 80)
            rand = Random() % 98;
    }
    trend->maxTrendiness = rand + 30;
    trend->trendiness = (Random() % (rand + 1)) + 30;
    trend->rand = Random();
}

static bool8 IsPhraseInSavedTrends(u16 *phrase)
{
    u16 i;

    for (i = 0; i < SAVED_TRENDS_COUNT; i++)
    {
        if (IsEasyChatPairEqual(phrase, gSaveBlock1.dewfordTrends[i].words))
            return TRUE;
    }
    return FALSE;
}

static bool8 IsEasyChatPairEqual(u16 *words1, u16 *words2)
{
    u16 i;

    for (i = 0; i < 2; i++)
    {
        if (*(words1++) != *(words2++))
            return FALSE;
    }
    return TRUE;
}

static s16 GetSavedTrendIndex(struct DewfordTrend *trend, u16 numSaved)
{
    s16 i;
    struct DewfordTrend *savedTrends = eSavedDewfordTrendsBuffer;

    for (i = 0; i < numSaved; i++)
    {
        if (IsEasyChatPairEqual(trend->words, savedTrends->words))
            return i;
        savedTrends++;
    }
    return -1;
}
