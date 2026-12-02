#ifndef GUARD_CONTEST_UTIL_H
#define GUARD_CONTEST_UTIL_H

void BufferContestantTrainerName(void);
void BufferContestantMonNickname(void);
void StartContest(void);
void BufferContestantMonSpecies(void);
void ShowContestResults(void);
void ContestLinkTransfer(u8 category);

u8 CountPlayerMuseumPaintings(void);
void ShowContestPainting(void);

void CB2_StartShowContestResults(void);
void Contest_CopyAndConvertTrainerName_Intl(u8 *, const u8 *);
void Contest_CopyAndConvertNicknameByIndex(u8 *, u8);

#endif // GUARD_CONTEST_UTIL_H
