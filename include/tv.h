#ifndef GUARD_TV_H
#define GUARD_TV_H

#define LAST_TVSHOW_IDX (TV_SHOWS_COUNT - 1)

enum {
    TVGROUP_NONE,
    TVGROUP_UNUSED,
    TVGROUP_NORMAL,
    TVGROUP_RECORD_MIX,
    TVGROUP_OUTBREAK,
};

extern u8 *const gTVStringVarPtrs[3];

void ClearTVShowData(void);
void StorePlayerIdInRecordMixShow(TVShow *show);
void StorePlayerIdInNormalShow(TVShow *show);
void DoTVShow(void);
void DoTVShowInSearchOfTrainers(void);
void HideBattleTowerReporter(void);
void ReceiveTvShowsData(void *src, u32 size, u8 playersLinkId);
u32 GetPlayerIDAsU32(void);
bool8 IsPokeNewsActive(u8 newsKind);
size_t CountDigits(int value);
void CompactTVShowArray(TVShow shows[]);
void ReceivePokeNewsData(void *src, u32 size, u8 playersLinkId);
void DeactivateAllNormalTVShows(void);
void RecordFishingAttemptForTV(bool8 caughtFish);
void SetPokemonAnglerSpecies(u16 species);
void UpdateTVShowsPerDay(u16 days);
void TryPutPokemonTodayOnAir(void);
u8 GetTVGroupByShowId(u8 kind);
void CompactPokeNews(void);
void BravoTrainerPokemonProfile_BeforeInterview1(u16 move);
void InterviewBefore(void);
void InterviewAfter(void);
void UpdateTVScreensOnMap(int width, int height);
void ConvertIntToDecimalString(u8 varIdx, int value);
void TryPutSmartShopperOnAir(void);
void BravoTrainerPokemonProfile_BeforeInterview2(u8 contestStandingPlace);
void StartMassOutbreak(void);
void ResetGabbyAndTy(void);
u8 CheckForPlayersHouseNews(void);
bool8 IsGabbyAndTyShowOnTheAir(void);
u8 GabbyAndTyGetBattleNum(void);

#endif //GUARD_TV_H
