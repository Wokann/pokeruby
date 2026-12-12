#ifndef GUARD_MATSUDADEBUG_H
#define GUARD_MATSUDADEBUG_H

#define BIT(n) (1 << (n))

void PrintMatsudaDebugContestantNames(u8);
void PrintMatsudaDebugContestRank(u8);
void PrintMatsudaDebugContestantData(u8);
bool8 MatsudaDebugMenu_Contest(void);
bool8 MatsudaDebugMenu_ContestResults(void);
bool8 MatsudaDebugMenu_ContestComm(void);
bool8 MatsudaDebugMenu_CommTest(void);
bool8 MatsudaDebugMenu_SetHighScore(void);
bool8 MatsudaDebugMenu_ResetHighScore(void);
bool8 MatsudaDebugMenu_SetArtMuseumItems(void);
void SpriteCB_MatsudaDebugContestCursor(struct Sprite *sprite);
void SelectMatsudaDebugContestant0(struct Sprite *, s8);
void SelectMatsudaDebugContestant1(struct Sprite *, s8);
void SelectMatsudaDebugContestant2(struct Sprite *, s8);
void SelectMatsudaDebugContestant3(struct Sprite *, s8);
void AdjustMatsudaDebugContestRank(struct Sprite *, s8);
void AdjustMatsudaDebugContestRank(struct Sprite *, s8);
void AdjustMatsudaDebugContestantCool(struct Sprite *, s8);
void AdjustMatsudaDebugContestantCute(struct Sprite *, s8);
void AdjustMatsudaDebugContestantBeauty(struct Sprite *, s8);
void AdjustMatsudaDebugContestantSmart(struct Sprite *, s8);
void AdjustMatsudaDebugContestantTough(struct Sprite *, s8);
void AdjustMatsudaDebugContestantSheen(struct Sprite *, s8);
void AdjustMatsudaDebugContestantMove1(struct Sprite *, s8);
void AdjustMatsudaDebugContestantMove2(struct Sprite *, s8);
void AdjustMatsudaDebugContestantMove3(struct Sprite *, s8);
void AdjustMatsudaDebugContestantMove4(struct Sprite *, s8);
void AdjustMatsudaDebugContestCategory(struct Sprite *, s8);
void ReturnToFieldWithMatsudaDebugContestScores(struct Sprite *, s8);

#endif
