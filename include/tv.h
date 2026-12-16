#ifndef GUARD_TV_H
#define GUARD_TV_H

#include "constants/tv.h"

extern u8 *const gTVStringVarPtrs[3];

void ClearTVShowData(void);
void StorePlayerIdInRecordMixShow(TVShow *show);
void StorePlayerIdInNormalShow(TVShow *show);
void DoTVShow(void);
void DoTVShowInSearchOfTrainers(void);
void HideBattleTowerReporter(void);
void ReceiveTvShowsData(u8 * src, u32 size, u8 playersLinkId);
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
void ConvertIntToDecimalString(u8 varIdx, s32 value);
void TryPutSmartShopperOnAir(void);
void BravoTrainerPokemonProfile_BeforeInterview2(u8 contestStandingPlace);
void StartMassOutbreak(void);
void ResetGabbyAndTy(void);
u8 CheckForPlayersHouseNews(void);
bool8 IsGabbyAndTyShowOnTheAir(void);
u8 GabbyAndTyGetBattleNum(void);

#endif //GUARD_TV_H
