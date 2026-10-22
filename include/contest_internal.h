#ifndef GUARD_CONTEST_INTERNAL_H
#define GUARD_CONTEST_INTERNAL_H

enum {
    JUDGE_SYMBOL_SWIRL,
    JUDGE_SYMBOL_SWIRL_UNUSED,
    JUDGE_SYMBOL_ONE_EXCLAMATION,
    JUDGE_SYMBOL_TWO_EXCLAMATIONS,
    JUDGE_SYMBOL_NUMBER_ONE_UNUSED,
    JUDGE_SYMBOL_NUMBER_ONE,
    JUDGE_SYMBOL_NUMBER_FOUR,
    JUDGE_SYMBOL_QUESTION_MARK,
    JUDGE_SYMBOL_STAR,
};

enum {
    SLIDER_HEART_ANIM_NORMAL,
    SLIDER_HEART_ANIM_DISAPPEAR,
    SLIDER_HEART_ANIM_APPEAR,
};

enum {
    CONTEST_DEBUG_MODE_OFF,
    CONTEST_DEBUG_MODE_PRINT_POINT_TOTAL,
};

#define CONTESTANT_TEXT_COLOR_START 10

void sub_80ABC3C(u8);
void Task_EndWaitForLink(u8 taskId);
void Task_WaitPrintRoundResultText(u8 taskId);
void InsertStringDigit(u8 *, s32);
bool8 IsPlayerLinkLeader(void);
void __copy_tilemap(void *);
u8 CreateJudgeSprite(void);
u8 CreateJudgeSpeechBubbleSprite(void);
u8 CreateContestantSprite(u16 species, u32 otId, u32 personality);
void SwapMoveDescAndContestTilemaps(void);
void PrintContestMoveDescription(u16 move);
void Contest_ClearMoveDescriptionBox(void);
bool8 UpdateConditionStars(u8 contestantIdx, bool8 resetMod);
bool8 DrawStatusSymbol(u8 contestant);
void DrawStatusSymbols(void);
void ContestClearGeneralTextWindow(void);
u16 GetChosenMove(u8 contestant);
void GetAllChosenMoves(void);
void sub_80AF2A0(u8);
void RankContestants(void);
void SetAttentionLevels(void);
void ContestPrintLinkStandby(void);
void Task_unused_80AF94C(u8 taskId);
void FillContestantWindowBgs(void);
u8 UpdateAppealHearts(s16 startAppeal, s16 appealDelta, u8 contestant);
void CreateSliderHeartSprites(void);
void UpdateHeartSliders(void);
bool8 SlidersDoneUpdating(void);
void SetBottomSliderHeartsInvisibility(bool8 invisible);
void CreateNextTurnSprites(void);
void CreateApplauseMeterSprite(void);
void nullsub_18(s8);
void sub_80B0238(struct Sprite *);
void sub_80B0280(struct Sprite *);
void sub_80B02A8(struct Sprite *);
void sub_80B02F4(struct Sprite *);
void CreateJudgeAttentionEyeTask(void);
void StopFlashJudgeAttentionEye(u8 contestant);
void CreateUnusedBlendTask(void);
void nullsub_19(int);
void Task_UnusedBrokenBlend(u8 taskId);
void StartStopFlashJudgeAttentionEye(u8 contestant);
u8 CreateContestantBoxBlinkSprites(u8 contestant);
void BlinkContestantBox(u8 spriteId, bool8 b);
void Unused_EndBlinkingState(u8 a, int unused);
void ContestDebugTogglePointTotal(void);
void ContestDebugDoPrint(void);
void DrawContestantWindows(void);
void CalculateAppealMoveImpact(u8 contestant);
void PrintAppealMoveResultText(u8 contestant, u8 stringId);
void ApplyNextTurnOrder(void);
void DoJudgeSpeechBubble(u8 symbolId);
void UpdateApplauseMeter(void);
void SlideApplauseMeterIn(void);
void SlideApplauseMeterOut(void);
void ShowAndUpdateApplauseMeter(s8 unused);
void AnimateAudience(void);
void BlendAudienceBackground(s8 excitementDir, s8 blendDir);
void ShowHideNextTurnGfx(bool8 show);
void DrawUnnervedSymbols(void);
void SetBgForCurtainDrop(void);
void UpdateContestantBoxOrder(void);
void Task_StartDropCurtainAtRoundEnd(u8 taskId);
void AnimateSliderHearts(u8 animId);
u16 SanitizeMove(u16 move);
void SetMoveSpecificAnimData(u8 contestant);
void ClearMoveAnimData(u8 contestant);
void SetMoveAnimAttackerData(u8 contestant);
void CreateInvisibleBattleTargetSprite(void);
void SetMoveTargetPosition(u16 move);

#endif //GUARD_CONTEST_INTERNAL_H
