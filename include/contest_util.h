#ifndef GUARD_CONTEST_UTIL_H
#define GUARD_CONTEST_UTIL_H

void BufferContestantTrainerName(void);
void BufferContestantMonNickname(void);
void StartContest(void);
void BufferContestantMonSpecies(void);
void ShowContestResults(void);
void ContestLinkTransfer(u8 category);
void ShowContestPainting(void);
u8 CountPlayerMuseumPaintings(void);

void CB2_StartShowContestResults(void);
void Contest_CopyAndConvertTrainerName_Intl(u8 *dest, const u8 *src);
void Contest_CopyAndConvertNicknameByIndex(u8 *dest, u8 monIndex);

#endif // GUARD_CONTEST_UTIL_H
