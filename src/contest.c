#include "global.h"
#include "constants/rgb.h"
#include "contest.h"
#include "battle.h"
#include "battle_anim.h"
#include "constants/event_objects.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "contest_ai.h"
#include "contest_effect.h"
#include "contest_link.h"
#include "data.h"
#include "decompress.h"
#include "ewram.h"
#include "graphics.h"
#include "link.h"
#include "m4a.h"
#include "main.h"
#include "menu.h"
#include "menu_cursor.h"
#include "overworld.h"
#include "palette.h"
#include "random.h"
#include "scanline_effect.h"
#include "script.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "tv.h"
#include "util.h"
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

void Task_WaitForAppealNumberText(u8);
void Task_EndWaitForLink(u8 taskId);
void Task_WaitPrintRoundResultText(u8 taskId);
void ReplaceContestDigitPlaceholder(u8 *, s32);
bool8 IsPlayerLinkLeader(void);
void CopyContestTilemapToOffscreenRows(void *);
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
void ClearUnusedContestantMoveText(u8);
void RankContestants(void);
void SetAttentionLevels(void);
void ContestPrintLinkStandby(void);
void Task_UpdateUnusedAppealHearts(u8 taskId);
void FillContestantWindowBgs(void);
u8 UpdateAppealHearts(s16 startAppeal, s16 appealDelta, u8 contestant);
void CreateSliderHeartSprites(void);
void UpdateHeartSliders(void);
bool8 SlidersDoneUpdating(void);
void SetBottomSliderHeartsInvisibility(bool8 invisible);
void CreateNextTurnSprites(void);
void CreateApplauseMeterSprite(void);
void nullsub_18(s8);
void SpriteCB_StartUnusedContestantRankingSpriteAnim(struct Sprite *);
void SpriteCB_WaitHideUnusedContestantRankingSprite(struct Sprite *);
void SpriteCB_ShowUnusedContestantRankingSprite(struct Sprite *);
void SpriteCB_FinishUnusedContestantRankingSpriteAnim(struct Sprite *);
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

enum {
    APPEALSTATE_START_TURN,
    APPEALSTATE_WAIT_LINK,
    APPEALSTATE_CHECK_SKIP_TURN,
    APPEALSTATE_SLIDE_MON_IN,
    APPEALSTATE_WAIT_SLIDE_MON,
    APPEALSTATE_PRINT_USED_MOVE_MSG,
    APPEALSTATE_WAIT_USED_MOVE_MSG,
    APPEALSTATE_MOVE_ANIM,
    APPEALSTATE_WAIT_MOVE_ANIM,
    APPEALSTATE_MOVE_ANIM_MULTITURN,
    APPEALSTATE_SLIDE_MON_OUT,
    APPEALSTATE_FREE_MON_SPRITE,
    APPEALSTATE_UPDATE_MOVE_USERS_HEARTS,
    APPEALSTATE_WAIT_MOVE_USERS_HEARTS,
    APPEALSTATE_PRINT_COMBO_MSG,
    APPEALSTATE_TRY_UPDATE_HEARTS_FROM_COMBO,
    APPEALSTATE_WAIT_HEARTS_FROM_COMBO,
    APPEALSTATE_CHECK_REPEATED_MOVE,
    APPEALSTATE_WAIT_HEARTS_FROM_REPEAT,
    APPEALSTATE_UPDATE_HEARTS_FROM_REPEAT,
    APPEALSTATE_START_TURN_END_DELAY,
    APPEALSTATE_TURN_END_DELAY,
    APPEALSTATE_START_NEXT_TURN,
    APPEALSTATE_TRY_PRINT_MOVE_RESULT,
    APPEALSTATE_WAIT_MOVE_RESULT_MSG,
    APPEALSTATE_UPDATE_OPPONENTS,
    APPEALSTATE_UPDATE_OPPONENT,
    APPEALSTATE_WAIT_OPPONENT_RESPONSE_MSG,
    APPEALSTATE_UPDATE_OPPONENT_HEARTS,
    APPEALSTATE_WAIT_OPPONENT_HEARTS,
    APPEALSTATE_UPDATE_OPPONENT_STATUS,
    APPEALSTATE_PRINT_SKIP_TURN_MSG,
    APPEALSTATE_WAIT_SKIP_TURN_MSG,
    APPEALSTATE_PRINT_TOO_NERVOUS_MSG,
    APPEALSTATE_WAIT_TOO_NERVOUS_MSG,
    APPEALSTATE_TRY_JUDGE_STAR,
    APPEALSTATE_WAIT_JUDGE_STAR,
    APPEALSTATE_UPDATE_MOVE_USERS_STARS,
    APPEALSTATE_WAIT_MOVE_USERS_STARS,
    APPEALSTATE_UPDATE_OPPONENT_STARS,
    APPEALSTATE_WAIT_OPPONENT_STARS,
    APPEALSTATE_UPDATE_CROWD,
    APPEALSTATE_42, // Unused state
    APPEALSTATE_WAIT_EXCITEMENT_HEARTS,
    APPEALSTATE_44, // Unused state
    APPEALSTATE_WAIT_JUDGE_COMBO,
    APPEALSTATE_WAIT_JUDGE_REPEATED_MOVE,
    APPEALSTATE_TRY_SHOW_NEXT_TURN_GFX,
    APPEALSTATE_CHECK_TURN_ORDER_MOD,
    APPEALSTATE_WAIT_JUDGE_TURN_ORDER,
    APPEALSTATE_UPDATE_MOVE_USERS_STATUS,
    APPEALSTATE_TRY_PRINT_SKIP_NEXT_TURN_MSG,
    APPEALSTATE_WAIT_SKIP_NEXT_TURN_MSG,
    APPEALSTATE_DO_CROWD_UNEXCITED,
    APPEALSTATE_DO_CROWD_EXCITED,
    APPEALSTATE_SLIDE_APPLAUSE_OUT,
    APPEALSTATE_WAIT_SLIDE_APPLAUSE,
    APPEALSTATE_PRINT_CROWD_WATCHES_MSG,
    APPEALSTATE_PRINT_MON_MOVE_IGNORED_MSG,
    APPEALSTATE_WAIT_MON_MOVE_IGNORED_MSG,
};

static void TaskDummy1(u8 taskId);
static void SetupContestGpuRegs(void);
static void InitContestWindows(void);
static void LoadContestPalettes(void);
static void InitContestResources(void);
static void Task_StartContestWaitFade(u8 taskId);
static void Task_TryStartLinkContest(u8 taskId);
static void Task_CommunicateMonIdxs(u8 taskId);
static void Task_EndCommunicateMonIdxs(u8 taskId);
static void Task_ReadyStartLinkContest(u8 taskId);
static bool8 SetupContestGraphics(u8 *stateVar);
static void Task_WaitToRaiseCurtainAtStart(u8 taskId);
static void Task_RaiseCurtainAtStart(u8 taskId);
static void CB2_ContestMain(void);
static void VBlankCB_Contest(void);
static void Task_DisplayAppealNumberText(u8 taskId);
static void Task_TryShowMoveSelectScreen(u8 taskId);
static void Task_ShowMoveSelectScreen(u8 taskId);
static void Task_HandleMoveSelectInput(u8 taskId);
static void DrawMoveSelectArrow(s8 moveIndex);
static void EraseMoveSelectArrow(s8 moveIndex);
static void Task_SelectedMove(u8 taskId);
static void Task_EndCommunicateMoveSelections(u8 taskId);
static void Task_HideMoveSelectScreen(u8 taskId);
static void Task_HideApplauseMeterForAppealStart(u8 taskId);
static void Task_WaitHideApplauseMeterForAppealStart(u8 taskId);
static void Task_AppealSetup(u8 taskId);
static void Task_DoAppeals(u8 taskId);
static void SpriteCB_MonSlideIn(struct Sprite *sprite);
static void SpriteCB_MonSlideOut(struct Sprite *sprite);
static void Task_FinishRoundOfAppeals(u8 taskId);
static void Task_ReadyUpdateHeartSliders(u8 taskId);
static void Task_UpdateHeartSliders(u8 taskId);
static void Task_WaitForHeartSliders(u8 taskId);
static void Task_RestorePlttBufferUnfaded(u8 taskId);
static void Task_WaitPrintRoundResult(u8 taskId);
static void Task_PrintRoundResultText(u8 taskId);
static void Task_ReUpdateHeartSliders(u8 taskId);
static void Task_WaitForHeartSlidersAgain(u8 taskId);
static void Task_DropCurtainAtRoundEnd(u8 taskId);
static void Task_TryStartNextRoundOfAppeals(u8 taskId);
static void Task_StartNewRoundOfAppeals(u8 taskId);
static void Task_EndAppeals(u8 taskId);
static void Task_WaitForOutOfTimeMsg(u8 taskId);
static void Task_DropCurtainAtAppealsEnd(u8 taskId);
static void Task_TryCommunicateFinalStandings(u8 taskId);
static void Task_CommunicateFinalStandings(u8 taskId);
static void Task_EndCommunicateFinalStandings(u8 taskId);
static void Task_ContestReturnToField(u8 taskId);
static void FieldCB_ContestReturnToField(void);

extern u8 gUnknown_020297ED;

extern struct Window gWindowTemplate_Contest_MoveDescription;
u32 gContestRngValue;

extern const u8 gContestMoveSelectTextRects[][4];
extern const u8 gText_AppealNumWhichMoveWillBePlayed[];
extern const u8 gText_AppealNumButItCantParticipate[];
extern const u8 gText_MonAppealedWithMove[];
extern const u8 gText_MonWasWatchingOthers[];
extern const u8 gText_JudgeLookedAtMonExpectantly[];
extern const u8 gText_AppealComboWentOverWell[];
extern const u8 gText_AppealComboWentOverVeryWell[];
extern const u8 gText_AppealComboWentOverExcellently[];
extern const u8 gText_MonWasTooNervousToMove[];
extern const u8 gText_AllOutOfAppealTime[];
extern const u8 *const gContestStandOutStrings[];
extern const u8 gText_RepeatedAppeal[];
extern const u8 gText_MonsXWentOverGreat[];
extern const u8 gText_MonsXDidntGoOverWell[];
extern const u8 gText_MonsXGotTheCrowdGoing[];
extern const u8 gText_MonCantAppealNextTurn[];
extern const u8 gText_CrowdContinuesToWatchMon[];
extern const u8 gText_MonsMoveIsIgnored[];
extern const u8 *const gContestCategoryStrings[];
extern const u8 *const sInvalidContestMoveNames[];
extern const u8 gText_ContestComboMoveColor[];
extern const u8 gText_ContestRepeatedMoveColor[];

EWRAM_DATA u8 gContestArtistDebugActive = 0;
EWRAM_DATA struct ContestPokemon gContestMons[CONTESTANT_COUNT] = {0};
EWRAM_DATA s16 gContestMonRound1Points[CONTESTANT_COUNT] = {0};
EWRAM_DATA s16 gContestMonTotalPoints[CONTESTANT_COUNT] = {0};
EWRAM_DATA s16 gContestMonAppealPointTotals[CONTESTANT_COUNT] = {0};
EWRAM_DATA s16 gContestMonRound2Points[CONTESTANT_COUNT] = {0};
EWRAM_DATA u8 gContestFinalStandings[CONTESTANT_COUNT] = {0};  // What "place" each participant came in.
EWRAM_DATA u8 gContestMonPartyIndex = 0;
EWRAM_DATA u8 gContestPlayerMonIndex = 0;
EWRAM_DATA u8 gContestantTurnOrder[CONTESTANT_COUNT] = {0};
EWRAM_DATA u8 gLinkContestFlags = 0;
EWRAM_DATA u8 gContestLinkLeaderIndex = 0;
EWRAM_DATA u16 gSpecialVar_ContestCategory = 0;
EWRAM_DATA u16 gSpecialVar_ContestRank = 0;

enum {
    STAT_SYMBOL_CIRCLE,
    STAT_SYMBOL_WAVE,
    STAT_SYMBOL_X,
    STAT_SYMBOL_SWIRL,
    STAT_SYMBOL_SQUARE,
};

#define TAG_CONTEST_SYMBOLS_PAL        0xABE0
#define TAG_JUDGE_SYMBOLS_GFX          0xABE0
#define TAG_APPLAUSE_METER             0xABE2

// Ruby keeps 20000-20003 for its unused number sprites.
#define TAG_UNUSED_RANKING_NUMBERS_GFX  20000
#define TAG_UNUSED_RANKING_NUMBERS_PAL0 20000
#define TAG_UNUSED_RANKING_NUMBERS_PAL1 20001
#define TAG_UNUSED_RANKING_NUMBERS_PAL2 20002
#define TAG_UNUSED_RANKING_NUMBERS_PAL3 20003
#define TAG_SLIDER_HEART               0x4E24
#define TAG_JUDGE                      0x4E25
#define TAG_NEXT_TURN_PAL              0x4E26
#define TAG_NEXT_TURN_1_GFX            0x4E26
#define TAG_NEXT_TURN_2_GFX            0x4E27
#define TAG_NEXT_TURN_3_GFX            0x4E28
#define TAG_NEXT_TURN_4_GFX            0x4E29
#define TAG_BLINK_EFFECT_CONTESTANT0   0x80E8
#define TAG_BLINK_EFFECT_CONTESTANT1   0x80E9
#define TAG_BLINK_EFFECT_CONTESTANT2   0x80EA
#define TAG_BLINK_EFFECT_CONTESTANT3   0x80EB

#define TILE_FILLED_APPEAL_HEART 0x5012
#define TILE_FILLED_JAM_HEART    0x5014
#define TILE_EMPTY_APPEAL_HEART  0x5035
#define TILE_EMPTY_JAM_HEART     0x5036

static void TryPutPlayerLast(void);
static void DrawContestantWindowText(void);
static u8 *Contest_CopyStringWithColor(u8 *dest, const u8 *src, u8 color);
static void PrintContestantTrainerName(u8 contestant);
static void PrintContestantTrainerNameWithColor(u8 contestant, u8 color);
static void PrintContestantMonName(u8 contestant);
static void PrintContestantMonNameWithColor(u8 contestant, u8 color);
static u16 GetMoveEffectSymbolTileOffset(u16 move, u8 contestant);
static void DrawMoveEffectSymbol(u16 move, u8 contestant);
static u16 GetStarTileOffset(u8 unused);
static void DrawConditionStars(void);
static u16 GetStatusSymbolTileOffset(u8 unused, u8 status);
static bool8 ContestantCanUseTurn(u8 contestant);
static void SetContestantStatusesForNextRound(void);
static void CalculateTotalPointsForContestant(u8 contestant);
static s16 GetContestantRound2Points(u8 contestant);
static void DetermineFinalStandings(void);
static bool8 DidContestantPlaceHigher(s32 a, s32 b, struct ContestFinalStandings *standings);
static u16 GetAppealHeartTileOffset(u8 contestant);
static s8 GetNumHeartsFromAppealPoints(s16 appeal);
static void Task_UpdateAppealHearts(u8 taskId);
static void UpdateHeartSlider(u8 contestant);
static void SpriteCB_UpdateHeartSlider(struct Sprite *sprite);
static void UpdateSliderHeartSpriteYPositions(void);
static void StartFlashJudgeAttentionEye(u8 contestant);
static void Task_StopFlashJudgeAttentionEye(u8 taskId);
static void Task_FlashJudgeAttentionEye(u8 taskId);
static void InitUnusedBlendTaskData(u8 contestant);
static void UpdateBlendTaskContestantsData(void);
static void UpdateBlendTaskContestantData(u8 contestant);
static void Task_UnusedBlend(u8 taskId);
static void DestroyContestantBoxBlinkSprites(u8 spriteId);
static void SetBlendForContestantBoxBlink(void);
static void ResetBlendForContestantBoxBlink(void);
static void SpriteCB_BlinkContestantBox(struct Sprite *sprite);
static void SpriteCB_EndBlinkContestantBox(struct Sprite *sprite);
static void SpriteCB_JudgeSpeechBubble(struct Sprite *sprite);
static u8 StartApplauseOverflowAnimation(void);
static void Task_ApplauseOverflowAnimation(u8 taskId);
static void Task_SlideApplauseMeterIn(u8 taskId);
static void Task_SlideApplauseMeterOut(u8 taskId);
static void Task_ShowAndUpdateApplauseMeter(u8 taskId);
static void Task_AnimateAudience(u8 taskId);
static void Task_BlendAudienceBackground(u8 taskId);
static const u8 *GetTurnOrderNumberGfx(u8 contestant);
static void Task_UpdateCurtainDropAtRoundEnd(u8 taskId);
static void Task_ResetForNextRound(u8 taskId);
static void Task_UpdateRaiseCurtainAtRoundEnd(u8 taskId);
static void Task_WaitRaiseCurtainAtRoundEnd(u8 taskId);
static void Task_StartRaiseCurtainAtRoundEnd(u8 taskId);
static void Task_WaitForSliderHeartAnim(u8 taskId);
static u16 SanitizeSpecies(u16 species);
static void SetBattleTargetSpritePosition(void);

extern void Task_UpdateContestantBoxOrder(u8 taskId);

extern struct Window gWindowTemplate_Contest_MoveDescription;
extern void (*const gContestEffectFuncs[])(void);

#include "data/contest_opponents.h"

const u8 gContestantMonNameTextCoords[CONTESTANT_COUNT][2] = {
    {19,  0},
    {19,  5},
    {19, 10},
    {19, 15},
};

const u8 gContestantTrainerNameTextCoords[CONTESTANT_COUNT][2] = {
    {25,  0},
    {25,  5},
    {25, 10},
    {25, 15},
};

const u8 gUnknown_083CA318[][2] = {
    {  20,   2 },
    {  20,   7 },
    {  20,  12 },
    {  20,  17 },
    {  24,   2 },
    {  24,   7 },
    {  24,  12 },
    {  24,  17 },
    { 220,  24 },
    { 220,  64 },
    { 220, 104 },
    { 220, 144 },
};

const u8 gUnusedContestantRankingSpriteCoords[CONTESTANT_COUNT][2] = {
    { 224,  24 },
    { 224,  64 },
    { 224, 104 },
    { 224, 144 },
};

static const u8 sSliderHeartYPositions[CONTESTANT_COUNT] = { 36, 76, 116, 156 };
static const u8 sNextTurnSpriteYPositions[CONTESTANT_COUNT] = { 36, 76, 116, 156 };

const u8 gContestMoveSelectTextRects[MAX_MON_MOVES][4] = {
    { 0, 31, 9, 39 },
    { 0, 33, 9, 39 },
    { 0, 35, 9, 39 },
    { 0, 37, 9, 39 },
};

static const struct SpriteSheet sSpriteSheet_SliderHeart = {
    .data = gContestSliderHeart_Gfx,
    .size = TILE_SIZE_4BPP,
    .tag = TAG_SLIDER_HEART
};

static const struct OamData sOam_SliderHeart = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

// Idle
static const union AffineAnimCmd sAffineAnim_SliderHeart_Normal[] = {
    AFFINEANIMCMD_FRAME(Q_8_8(1.0), Q_8_8(1.0), 0, 0),
    AFFINEANIMCMD_END
};

// Shrink
static const union AffineAnimCmd sAffineAnim_SliderHeart_SpinDisappear[] = {
    AFFINEANIMCMD_FRAME(Q_8_8(1.0), Q_8_8(1.0),   0,  0),
    AFFINEANIMCMD_FRAME(-10, -10, -20, 20),
    AFFINEANIMCMD_END
};

// Grow
static const union AffineAnimCmd sAffineAnim_SliderHeart_SpinAppear[] = {
    AFFINEANIMCMD_FRAME(56, 56,  0,  0),
    AFFINEANIMCMD_FRAME(10, 10, 20, 20),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_SliderHeart[] = {
    [SLIDER_HEART_ANIM_NORMAL] = sAffineAnim_SliderHeart_Normal,
    [SLIDER_HEART_ANIM_DISAPPEAR] = sAffineAnim_SliderHeart_SpinDisappear,
    [SLIDER_HEART_ANIM_APPEAR] = sAffineAnim_SliderHeart_SpinAppear,
};

static const struct SpriteTemplate sSpriteTemplate_SliderHeart = {
    .tileTag = TAG_SLIDER_HEART,
    .paletteTag = TAG_CONTEST_SYMBOLS_PAL,
    .oam = &sOam_SliderHeart,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = sAffineAnims_SliderHeart,
    .callback = SpriteCallbackDummy
};

// One graphic for each contestant.
// Yes, it's loaded four times.
static const struct CompressedSpriteSheet sSpriteSheet_NextTurn[CONTESTANT_COUNT] = {
    { .data = gContestNextTurnGfx, .size = 0x100, .tag = TAG_NEXT_TURN_1_GFX },
    { .data = gContestNextTurnGfx, .size = 0x100, .tag = TAG_NEXT_TURN_2_GFX },
    { .data = gContestNextTurnGfx, .size = 0x100, .tag = TAG_NEXT_TURN_3_GFX },
    { .data = gContestNextTurnGfx, .size = 0x100, .tag = TAG_NEXT_TURN_4_GFX },
};

static const struct SpritePalette sSpritePalette_NextTurn = {
    .data = gContestPal, .tag = TAG_NEXT_TURN_PAL
};

static const struct OamData sOam_NextTurn = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

static const struct SpriteTemplate sSpriteTemplates_NextTurn[CONTESTANT_COUNT] = {
    { .tileTag = TAG_NEXT_TURN_1_GFX, .paletteTag = TAG_NEXT_TURN_PAL, .oam = &sOam_NextTurn, .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy },
    { .tileTag = TAG_NEXT_TURN_2_GFX, .paletteTag = TAG_NEXT_TURN_PAL, .oam = &sOam_NextTurn, .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy },
    { .tileTag = TAG_NEXT_TURN_3_GFX, .paletteTag = TAG_NEXT_TURN_PAL, .oam = &sOam_NextTurn, .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy },
    { .tileTag = TAG_NEXT_TURN_4_GFX, .paletteTag = TAG_NEXT_TURN_PAL, .oam = &sOam_NextTurn, .anims = gDummySpriteAnimTable, .images = NULL, .affineAnims = gDummySpriteAffineAnimTable, .callback = SpriteCallbackDummy },
};

static const struct Subsprite sSubsprites_NextTurn[] = {
    { .x = -26, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 0, .priority = 0 },
    { .x =   6, .y = -4, .shape = SPRITE_SHAPE(32x8), .size = SPRITE_SIZE(32x8), .tileOffset = 4, .priority = 0 },
};

static const struct SubspriteTable sSubspriteTable_NextTurn[] = {
    { ARRAY_COUNT(sSubsprites_NextTurn), sSubsprites_NextTurn },
};

static const struct CompressedSpriteSheet sSpriteSheet_ApplauseMeter = {
    .data = gContestApplauseGfx,
    .size = 0x400,
    .tag = TAG_APPLAUSE_METER
};

static const struct SpritePalette sSpritePalette_ApplauseMeter = {
    .data = gContestPal,
    .tag = TAG_APPLAUSE_METER
};

static const struct OamData sOam_ApplauseMeter = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x32),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

static const struct SpriteTemplate sSpriteTemplate_ApplauseMeter = {
    .tileTag = TAG_APPLAUSE_METER,
    .paletteTag = TAG_APPLAUSE_METER,
    .oam = &sOam_ApplauseMeter,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOam_Judge = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 3,
    .paletteNum = 2
};

static const struct SpriteTemplate sSpriteTemplate_Judge = {
    .tileTag = TAG_JUDGE,
    .paletteTag = TAG_JUDGE,
    .oam = &sOam_Judge,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct CompressedSpriteSheet sSpriteSheet_Judge = {
    .data = gContestJudgeGfx,
    .size = 0x800,
    .tag = TAG_JUDGE
};

static const struct CompressedSpriteSheet sSpriteSheet_JudgeSymbols = {
    .data = gContestJudgeSymbolsGfx,
    .size = 0x380,
    .tag = TAG_JUDGE_SYMBOLS_GFX
};

static const struct CompressedSpritePalette sSpritePalette_JudgeSymbols = {
    .data = gContestJudgeSymbolsPal,
    .tag = TAG_CONTEST_SYMBOLS_PAL
};

static const struct SpriteTemplate sSpriteTemplate_JudgeSpeechBubble = {
    .tileTag = TAG_JUDGE_SYMBOLS_GFX,
    .paletteTag = TAG_CONTEST_SYMBOLS_PAL,
    .oam = &gOamData_AffineOff_ObjNormal_16x16,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

#if defined(ENGLISH)
#include "data/contest_text_tables.h"
#elif defined(GERMAN)
#include "data/contest_text_tables_de.h"
#endif //ENGLISH

UNUSED
const u8 ALIGNED(2) _unk_83CC3BE[] = __("ピラ");
const u8 gText_ContestComboMoveColor[] = _("{COLOR GREEN}{SHADOW RED}");
const u8 gText_ContestRepeatedMoveColor[] = _("{COLOR LIGHT_GRAY}");

const struct CompressedSpriteSheet gSpriteSheet_UnusedContestantRanking = {
    .data = (const u32 *)gContestNumbers_UnusedGfx,
    .size = 0x200,
    .tag = TAG_UNUSED_RANKING_NUMBERS_GFX
};

const struct CompressedSpritePalette gSpritePalettes_UnusedContestantRanking[CONTESTANT_COUNT] = {
    { .data = (const u32 *)gContestNumbers_UnusedPal, .tag = TAG_UNUSED_RANKING_NUMBERS_PAL0 },
    { .data = (const u32 *)gContestNumbers_UnusedPal, .tag = TAG_UNUSED_RANKING_NUMBERS_PAL1 },
    { .data = (const u32 *)gContestNumbers_UnusedPal, .tag = TAG_UNUSED_RANKING_NUMBERS_PAL2 },
    { .data = (const u32 *)gContestNumbers_UnusedPal, .tag = TAG_UNUSED_RANKING_NUMBERS_PAL3 },
};

const union AnimCmd gAnim_UnusedContestantRanking_0[] = {
    ANIMCMD_FRAME( 0, 1),
    ANIMCMD_END
};

const union AnimCmd gAnim_UnusedContestantRanking_1[] = {
    ANIMCMD_FRAME( 4, 1),
    ANIMCMD_END
};

const union AnimCmd gAnim_UnusedContestantRanking_2[] = {
    ANIMCMD_FRAME( 8, 1),
    ANIMCMD_END
};

const union AnimCmd gAnim_UnusedContestantRanking_3[] = {
    ANIMCMD_FRAME(12, 1),
    ANIMCMD_END
};

const union AnimCmd *const gAnims_UnusedContestantRanking[CONTESTANT_COUNT] = {
    gAnim_UnusedContestantRanking_0,
    gAnim_UnusedContestantRanking_1,
    gAnim_UnusedContestantRanking_2,
    gAnim_UnusedContestantRanking_3,
};

const union AffineAnimCmd gAffineAnim_UnusedContestantRanking_Normal[] = {
    AFFINEANIMCMD_FRAME(0, 0, 0, 1),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd gAffineAnim_UnusedContestantRanking_Shrink[] = {
    AFFINEANIMCMD_FRAME(-15, -15, 0, 15),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd gAffineAnim_UnusedContestantRanking_Grow[] = {
    AFFINEANIMCMD_FRAME(31, 31, 0, 0),
    AFFINEANIMCMD_FRAME(15, 15, 0, 15),
    AFFINEANIMCMD_END
};

const union AffineAnimCmd *const gAffineAnims_UnusedContestantRanking[] = {
    gAffineAnim_UnusedContestantRanking_Normal,
    gAffineAnim_UnusedContestantRanking_Shrink,
    gAffineAnim_UnusedContestantRanking_Grow,
    NULL,
};

const struct OamData gOam_UnusedContestantRanking = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

const struct SpriteTemplate gSpriteTemplates_UnusedContestantRanking[CONTESTANT_COUNT] = {
    {
        .tileTag = TAG_UNUSED_RANKING_NUMBERS_GFX,
        .paletteTag = TAG_UNUSED_RANKING_NUMBERS_PAL0,
        .oam = &gOam_UnusedContestantRanking,
        .anims = gAnims_UnusedContestantRanking,
        .images = NULL,
        .affineAnims = gAffineAnims_UnusedContestantRanking,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_UNUSED_RANKING_NUMBERS_GFX,
        .paletteTag = TAG_UNUSED_RANKING_NUMBERS_PAL1,
        .oam = &gOam_UnusedContestantRanking,
        .anims = gAnims_UnusedContestantRanking,
        .images = NULL,
        .affineAnims = gAffineAnims_UnusedContestantRanking,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_UNUSED_RANKING_NUMBERS_GFX,
        .paletteTag = TAG_UNUSED_RANKING_NUMBERS_PAL2,
        .oam = &gOam_UnusedContestantRanking,
        .anims = gAnims_UnusedContestantRanking,
        .images = NULL,
        .affineAnims = gAffineAnims_UnusedContestantRanking,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_UNUSED_RANKING_NUMBERS_GFX,
        .paletteTag = TAG_UNUSED_RANKING_NUMBERS_PAL3,
        .oam = &gOam_UnusedContestantRanking,
        .anims = gAnims_UnusedContestantRanking,
        .images = NULL,
        .affineAnims = gAffineAnims_UnusedContestantRanking,
        .callback = SpriteCallbackDummy,
    },
};
#undef TAG_UNUSED_RANKING_NUMBERS_GFX
#undef TAG_UNUSED_RANKING_NUMBERS_PAL0
#undef TAG_UNUSED_RANKING_NUMBERS_PAL1
#undef TAG_UNUSED_RANKING_NUMBERS_PAL2
#undef TAG_UNUSED_RANKING_NUMBERS_PAL3


static const struct CompressedSpriteSheet sSpriteSheets_ContestantsTurnBlinkEffect[CONTESTANT_COUNT] = {
    { .data = gBlankGfxCompressed, .size = 0x1000, .tag = TAG_BLINK_EFFECT_CONTESTANT0 },
    { .data = gBlankGfxCompressed, .size = 0x1000, .tag = TAG_BLINK_EFFECT_CONTESTANT1 },
    { .data = gBlankGfxCompressed, .size = 0x1000, .tag = TAG_BLINK_EFFECT_CONTESTANT2 },
    { .data = gBlankGfxCompressed, .size = 0x1000, .tag = TAG_BLINK_EFFECT_CONTESTANT3 },
};

static const struct SpritePalette sSpritePalettes_ContestantsTurnBlinkEffect[CONTESTANT_COUNT] = {
    { .data = eContestTempSave.cachedWindowPalettes[5], .tag = TAG_BLINK_EFFECT_CONTESTANT0 },
    { .data = eContestTempSave.cachedWindowPalettes[6], .tag = TAG_BLINK_EFFECT_CONTESTANT1 },
    { .data = eContestTempSave.cachedWindowPalettes[7], .tag = TAG_BLINK_EFFECT_CONTESTANT2 },
    { .data = eContestTempSave.cachedWindowPalettes[8], .tag = TAG_BLINK_EFFECT_CONTESTANT3 },
};

static const struct OamData sOam_ContestantsTurnBlinkEffect = {
    .y = 0,
    .affineMode = ST_OAM_AFFINE_DOUBLE,
    .objMode = ST_OAM_OBJ_BLEND,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0
};

static const union AffineAnimCmd sAffineAnim_ContestantsTurnBlinkEffect_0[] = {
    AFFINEANIMCMD_FRAME(Q_8_8(1.0), Q_8_8(1.0), 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd sAffineAnim_ContestantsTurnBlinkEffect_1[] = {
    AFFINEANIMCMD_FRAME( 3,  3, 0, 15),
    AFFINEANIMCMD_FRAME(-3, -3, 0, 15),
    AFFINEANIMCMD_FRAME( 3,  3, 0, 15),
    AFFINEANIMCMD_FRAME(-3, -3, 0, 15),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sAffineAnims_ContestantsTurnBlinkEffect[] = {
    sAffineAnim_ContestantsTurnBlinkEffect_0,
    sAffineAnim_ContestantsTurnBlinkEffect_1,
};

static const struct SpriteTemplate sSpriteTemplates_ContestantsTurnBlinkEffect[CONTESTANT_COUNT] = {
    {
        .tileTag = TAG_BLINK_EFFECT_CONTESTANT0,
        .paletteTag = TAG_BLINK_EFFECT_CONTESTANT0,
        .oam = &sOam_ContestantsTurnBlinkEffect,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = sAffineAnims_ContestantsTurnBlinkEffect,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_BLINK_EFFECT_CONTESTANT1,
        .paletteTag = TAG_BLINK_EFFECT_CONTESTANT1,
        .oam = &sOam_ContestantsTurnBlinkEffect,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = sAffineAnims_ContestantsTurnBlinkEffect,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_BLINK_EFFECT_CONTESTANT2,
        .paletteTag = TAG_BLINK_EFFECT_CONTESTANT2,
        .oam = &sOam_ContestantsTurnBlinkEffect,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = sAffineAnims_ContestantsTurnBlinkEffect,
        .callback = SpriteCallbackDummy,
    },
    {
        .tileTag = TAG_BLINK_EFFECT_CONTESTANT3,
        .paletteTag = TAG_BLINK_EFFECT_CONTESTANT3,
        .oam = &sOam_ContestantsTurnBlinkEffect,
        .anims = gDummySpriteAnimTable,
        .images = NULL,
        .affineAnims = sAffineAnims_ContestantsTurnBlinkEffect,
        .callback = SpriteCallbackDummy,
    },
};

const u8 gText_ContestantTextColorPrefix[] = _("{HIGHLIGHT TRANSPARENT}{COLOR}");
static const u8 sText_Slash[] = _("/");

const u16 gContestUnusedBoxBlendColors[] = {
    RGB(19, 3, 0),
    RGB(6, 15, 6),
    RGB(19, 18, 0),
    RGB(4, 6, 19),
    RGB(31, 0, 0),
    RGB(0, 31, 0),
    RGB(31, 31, 0),
    RGB(0, 0, 31),
};

static const u8 sContestExcitementTable[CONTEST_CATEGORIES_COUNT][CONTEST_CATEGORIES_COUNT] =
{
    [CONTEST_CATEGORY_COOL] = {
        [CONTEST_CATEGORY_COOL]   = +1,
        [CONTEST_CATEGORY_BEAUTY] =  0,
        [CONTEST_CATEGORY_CUTE]   = -1,
        [CONTEST_CATEGORY_SMART]  = -1,
        [CONTEST_CATEGORY_TOUGH]  =  0
    },
    [CONTEST_CATEGORY_BEAUTY] = {
        [CONTEST_CATEGORY_COOL]   =  0,
        [CONTEST_CATEGORY_BEAUTY] = +1,
        [CONTEST_CATEGORY_CUTE]   =  0,
        [CONTEST_CATEGORY_SMART]  = -1,
        [CONTEST_CATEGORY_TOUGH]  = -1
    },
    [CONTEST_CATEGORY_CUTE] = {
        [CONTEST_CATEGORY_COOL]   = -1,
        [CONTEST_CATEGORY_BEAUTY] =  0,
        [CONTEST_CATEGORY_CUTE]   = +1,
        [CONTEST_CATEGORY_SMART]  =  0,
        [CONTEST_CATEGORY_TOUGH]  = -1
    },
    [CONTEST_CATEGORY_SMART] = {
        [CONTEST_CATEGORY_COOL]   = -1,
        [CONTEST_CATEGORY_BEAUTY] = -1,
        [CONTEST_CATEGORY_CUTE]   =  0,
        [CONTEST_CATEGORY_SMART]  = +1,
        [CONTEST_CATEGORY_TOUGH]  =  0
    },
    [CONTEST_CATEGORY_TOUGH] = {
        [CONTEST_CATEGORY_COOL]   =  0,
        [CONTEST_CATEGORY_BEAUTY] = -1,
        [CONTEST_CATEGORY_CUTE]   = -1,
        [CONTEST_CATEGORY_SMART]  =  0,
        [CONTEST_CATEGORY_TOUGH]  = +1
    }
};

#if defined(ENGLISH)
#define CONTEST_WINNER_1_NICKNAME    "TAILTA"
#define CONTEST_WINNER_1_OTNAME      "WYATT"
#define CONTEST_WINNER_2_NICKNAME    "BRELO"
#define CONTEST_WINNER_2_OTNAME      "LIANA"
#define CONTEST_WINNER_3_NICKNAME    "PELEP"
#define CONTEST_WINNER_3_OTNAME      "TIERA"
#define CONTEST_WINNER_4_NICKNAME    "PELEP"
#define CONTEST_WINNER_4_OTNAME      "TIERA"
#define CONTEST_WINNER_5_NICKNAME    "PELEP"
#define CONTEST_WINNER_5_OTNAME      "TIERA"
#define CONTEST_WINNER_6_NICKNAME    "KITSY"
#define CONTEST_WINNER_6_OTNAME      "OMAR"
#define CONTEST_WINNER_7_NICKNAME    "GULPS"
#define CONTEST_WINNER_7_OTNAME      "MACIE"
#define CONTEST_WINNER_8_NICKNAME    "LOUDED"
#define CONTEST_WINNER_8_OTNAME      "BRYANT"
#elif defined(GERMAN)
#define CONTEST_WINNER_1_NICKNAME    "SCHWALBI"
#define CONTEST_WINNER_1_OTNAME      "ROSEL"
#define CONTEST_WINNER_2_NICKNAME    "TUFUNG"
#define CONTEST_WINNER_2_OTNAME      "WITOLD"
#define CONTEST_WINNER_3_NICKNAME    "LIPPER"
#define CONTEST_WINNER_3_OTNAME      "RUFUS"
#define CONTEST_WINNER_4_NICKNAME    "LIPPER"
#define CONTEST_WINNER_4_OTNAME      "ELLEN"
#define CONTEST_WINNER_5_NICKNAME    "LIPPER"
#define CONTEST_WINNER_5_OTNAME      "AVIA"
#define CONTEST_WINNER_6_NICKNAME    "CONEC"
#define CONTEST_WINNER_6_OTNAME      "HAUBERT"
#define CONTEST_WINNER_7_NICKNAME    "SCHLUCKI"
#define CONTEST_WINNER_7_OTNAME      "HEILWIG"
#define CONTEST_WINNER_8_NICKNAME    "KEELO"
#define CONTEST_WINNER_8_OTNAME      "ISEGRIM"
#endif

const struct ContestWinner gDefaultContestWinners[] = {
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_TAILLOW,
        .contestCategory = CONTEST_CATEGORY_SMART,
        .monName = _(CONTEST_WINNER_1_NICKNAME),
        .trainerName = _(CONTEST_WINNER_1_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_BRELOOM,
        .contestCategory = CONTEST_CATEGORY_BEAUTY,
        .monName = _(CONTEST_WINNER_2_NICKNAME),
        .trainerName = _(CONTEST_WINNER_2_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_PELIPPER,
        .contestCategory = CONTEST_CATEGORY_COOL,
        .monName = _(CONTEST_WINNER_3_NICKNAME),
        .trainerName = _(CONTEST_WINNER_3_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_PELIPPER,
        .contestCategory = CONTEST_CATEGORY_COOL,
        .monName = _(CONTEST_WINNER_4_NICKNAME),
        .trainerName = _(CONTEST_WINNER_4_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_PELIPPER,
        .contestCategory = CONTEST_CATEGORY_COOL,
        .monName = _(CONTEST_WINNER_5_NICKNAME),
        .trainerName = _(CONTEST_WINNER_5_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_DELCATTY,
        .contestCategory = CONTEST_CATEGORY_SMART,
        .monName = _(CONTEST_WINNER_6_NICKNAME),
        .trainerName = _(CONTEST_WINNER_6_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_GULPIN,
        .contestCategory = CONTEST_CATEGORY_CUTE,
        .monName = _(CONTEST_WINNER_7_NICKNAME),
        .trainerName = _(CONTEST_WINNER_7_OTNAME),
    },
    {
        .personality = 0,
        .trainerId = 0xFFFF,
        .species = SPECIES_LOUDRED,
        .contestCategory = CONTEST_CATEGORY_TOUGH,
        .monName = _(CONTEST_WINNER_8_NICKNAME),
        .trainerName = _(CONTEST_WINNER_8_OTNAME),
    },
};

static void TaskDummy1(u8 taskId)
{
}

void ResetLinkContestBoolean(void)
{
    gLinkContestFlags = FALSE;
}

static void SetupContestGpuRegs(void)
{
    u16 savedIme;

    REG_DISPCNT = DISPCNT_MODE_0 | DISPCNT_OBJ_1D_MAP;
    savedIme = REG_IME;
    REG_IME = 0;
    REG_IE |= INTR_FLAG_VBLANK;
    REG_IME = savedIme;
    REG_DISPSTAT = DISPSTAT_VBLANK_INTR;
    REG_BG0CNT = BGCNT_SCREENBASE(24) | BGCNT_TXT256x512;
    REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(30) | BGCNT_TXT256x512;
    REG_BG2CNT = BGCNT_SCREENBASE(28) | BGCNT_TXT256x512;
    REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_SCREENBASE(26) | BGCNT_WRAP;
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
    REG_BLDY = 0;
    REG_WININ = WININ_WIN0_ALL | WININ_WIN1_ALL;
    REG_WINOUT = WINOUT_WIN01_ALL | WINOUT_WINOBJ_ALL;
    REG_DISPCNT |= DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;

    gBattle_BG0_X = 0;
    gBattle_BG0_Y = 0;
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;
    gBattle_BG2_X = 0;
    gBattle_BG2_Y = 0;
    gBattle_BG3_X = 0;
    gBattle_BG3_Y = 0;
    gBattle_WIN0H = 0;
    gBattle_WIN0V = 0;
    gBattle_WIN1H = 0;
    gBattle_WIN1V = 0;
}

void LoadContestBgAfterMoveAnim(void)
{
    s32 i;

    LZDecompressVram(gContestInterfaceGfx, (void *)VRAM);
    LZDecompressVram(gContestAudienceGfx, BG_SCREEN_ADDR(4));
    LZDecompressVram(gContestAudienceTilemap, BG_SCREEN_ADDR(26));
    LoadCompressedPalette(gContestInterfaceAudiencePalette, BG_PLTT_OFFSET, BG_PLTT_SIZE);
    LoadContestPalettes();
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u32 contestantWindowId = 5 + i;

        LoadPalette(eContestTempSave.cachedWindowPalettes[contestantWindowId], BG_PLTT_ID(5 + gContestantTurnOrder[i]), PLTT_SIZE_4BPP);
    }
}

static void InitContestWindows(void)
{
    Text_LoadWindowTemplate(&gContestMainWindowTemplate);
    Text_InitWindowWithTemplate(&gWindowTemplate_Contest_MoveDescription, &gContestMainWindowTemplate);
    Text_InitWindowWithTemplate(&gMenuWindow, &gContestMenuWindowTemplate);
}

static void LoadContestPalettes(void)
{
    u8 i;

    LoadFontDefaultPalette(&gContestMainWindowTemplate);
    FillPalette(RGB_BLACK, BG_PLTT_OFFSET, PLTT_SIZEOF(1));
    for (i = CONTESTANT_TEXT_COLOR_START; i < CONTESTANT_TEXT_COLOR_START + CONTESTANT_COUNT; i++)
        LoadPalette(gPlttBufferUnfaded + BG_PLTT_ID(15) + 1, BG_PLTT_ID(15) + i, PLTT_SIZEOF(1));
    FillPalette(RGB(31, 17, 31), BG_PLTT_ID(15) + 3, PLTT_SIZEOF(1));
}

static void InitContestResources(void)
{
    s32 i;

    memset(&eContest, 0, sizeof(eContest));
    for (i = 0; i < CONTESTANT_COUNT; i++)
        eContest.unk19206[i] = 0xFF;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        memset(&eContestantStatus[i], 0, sizeof(eContestantStatus[i]));
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        eContestantStatus[i].ranking = 0;
        eContestantStatus[i].effectStringId = CONTEST_STRING_NONE;
        eContestantStatus[i].effectStringId2 = CONTEST_STRING_NONE;
    }

    memset(&eContestAppealResults, 0, sizeof(eContestAppealResults));
    eContestAI = (struct ContestAIInfo){};
    memset(&eContestExcitement, 0, sizeof(eContestExcitement));
    memset(eContestGfxState, 0, CONTESTANT_COUNT * sizeof(*eContestGfxState));
    if (!(gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK))
        SortContestants(FALSE);
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        eContestantStatus[i].nextTurnOrder = CONTESTANT_NONE;
        eContest.prevTurnOrder[i] = gContestantTurnOrder[i];
    }
    ApplyNextTurnOrder();
}

void CB2_StartContest(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankCallback(NULL);
        InitContestWindows();
        SetupContestGpuRegs();
        ScanlineEffect_Clear();
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        DmaClearLarge32(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        ResetSpriteData();
        ResetTasks();
        FreeAllSpritePalettes();
        gReservedSpritePaletteCount = 4;
        //eContestTempSave.unk18000 = 0;
        eContestDebugMode = CONTEST_DEBUG_MODE_OFF;
        ClearBattleMonForms();
        InitContestResources();
        gMain.state++;
        break;
    case 1:
        LoadContestPalettes();
        gMain.state++;
        break;
    case 2:
        if (SetupContestGraphics(&eContest.contestSetupState) == FALSE)
            break;
        eContest.contestSetupState = 0;
        gMain.state++;
        break;
    case 3:
        SetBgForCurtainDrop();
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = 0;
        BeginFastPaletteFade(FAST_FADE_IN_FROM_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        SetVBlankCallback(VBlankCB_Contest);
        eContest.mainTaskId = CreateTask(Task_StartContestWaitFade, 10);
        SetMainCallback2(CB2_ContestMain);
        break;
    }
}

static void Task_StartContestWaitFade(u8 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_TryStartLinkContest;
}

static void Task_TryStartLinkContest(u8 taskId)
{
    if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
    {
        if (!gPaletteFade.active)
        {
            gPaletteFade.bufferTransferDisabled = FALSE;
            ContestPrintLinkStandby();
            CreateTask(Task_CommunicateMonIdxs, 0);
            gTasks[taskId].func = TaskDummy1;
        }
    }
    else
    {
        gTasks[taskId].func = Task_WaitToRaiseCurtainAtStart;
    }
}

static void Task_CommunicateMonIdxs(u8 taskId)
{
    SetTaskFuncWithFollowupFunc(taskId, Task_LinkContest_CommunicateMonIdxs, Task_EndCommunicateMonIdxs);
}

static void Task_EndCommunicateMonIdxs(u8 taskId)
{
    u16 one = 1;

    gTasks[taskId].data[0] = one;
    gTasks[taskId].func = Task_ReadyStartLinkContest;
}

static void Task_ReadyStartLinkContest(u8 taskId)
{
    if (--gTasks[taskId].data[0] > 0)
        return;
    GetMultiplayerId(); // unused return value
    DestroyTask(taskId);
    gTasks[eContest.mainTaskId].func = Task_WaitToRaiseCurtainAtStart;
    gRngValue = gContestRngValue;
}

static bool8 SetupContestGraphics(u8 *stateVar)
{
    u16 tempPalette1[16];
    u16 tempPalette2[16];

    switch (*stateVar)
    {
    case 0:
        gPaletteFade.bufferTransferDisabled = TRUE;
        DmaClearLarge32(3, (void *)VRAM, VRAM_SIZE, 0x1000);
        break;
    case 1:
        LZDecompressVram(gContestInterfaceGfx, (void *)VRAM);
        break;
    case 2:
        LZDecompressVram(gContestAudienceGfx, BG_SCREEN_ADDR(4));
        DmaCopyLarge32(3, BG_SCREEN_ADDR(4), eUnzippedContestAudience_Gfx, 0x2000, 0x1000);
        break;
    case 3:
        LZDecompressVram(gContestAudienceTilemap, BG_SCREEN_ADDR(26));
        break;
    case 4:
        LZDecompressVram(gContestInterfaceTilemap, BG_SCREEN_ADDR(28));
        DmaCopy32Defvars(3, BG_SCREEN_ADDR(28), eContestTempSave.savedJunk, sizeof(eContestTempSave.savedJunk));
        break;
    case 5:
        LoadCompressedPalette(gContestInterfaceAudiencePalette, BG_PLTT_OFFSET, BG_PLTT_SIZE);
        CpuCopy32(gPlttBufferUnfaded + BG_PLTT_ID(8), tempPalette1, PLTT_SIZE_4BPP);
        CpuCopy32(gPlttBufferUnfaded + BG_PLTT_ID(5 + gContestPlayerMonIndex), tempPalette2, PLTT_SIZE_4BPP);
        CpuCopy32(tempPalette2, gPlttBufferUnfaded + BG_PLTT_ID(8), PLTT_SIZE_4BPP);
        CpuCopy32(tempPalette1, gPlttBufferUnfaded + BG_PLTT_ID(5 + gContestPlayerMonIndex), PLTT_SIZE_4BPP);
        DmaCopy32Defvars(3, gPlttBufferUnfaded, eContestTempSave.cachedWindowPalettes, sizeof(eContestTempSave.cachedWindowPalettes));
        LoadContestPalettes();
        break;
    case 6:
        DrawContestantWindows();
        FillContestantWindowBgs();
        SwapMoveDescAndContestTilemaps();
        eContest.judgeSpeechBubbleSpriteId = CreateJudgeSpeechBubbleSprite();
        CreateSliderHeartSprites();
        CreateNextTurnSprites();
        CreateApplauseMeterSprite();
        CreateJudgeAttentionEyeTask();
        CreateUnusedBlendTask();
        gBattlerPositions[B_BATTLER_0] = B_POSITION_PLAYER_LEFT;
        gBattlerPositions[B_BATTLER_1] = B_POSITION_OPPONENT_LEFT;
        gBattlerPositions[B_BATTLER_2] = B_POSITION_OPPONENT_RIGHT;
        gBattlerPositions[B_BATTLER_3] = B_POSITION_PLAYER_RIGHT;
        gBattleTypeFlags = 0;
        gBattlerAttacker = B_BATTLER_2;
        gBattlerTarget = B_BATTLER_3;
        gBattlerSpriteIds[gBattlerAttacker] = CreateJudgeSprite();
        CreateInvisibleBattleTargetSprite();
        break;
    default:
        *stateVar = 0;
        return TRUE;
    }

    (*stateVar)++;
    return FALSE;
}

static void Task_WaitToRaiseCurtainAtStart(u8 taskId)
{
    gPaletteFade.bufferTransferDisabled = FALSE;
    if (!gPaletteFade.active)
    {
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = 0;
        gTasks[taskId].func = Task_RaiseCurtainAtStart;
    }
}

static void Task_RaiseCurtainAtStart(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
    case 0:
        if (gTasks[taskId].data[1]++ <= 60)
            break;
        gTasks[taskId].data[1] = 0;
        PlaySE12WithPanning(SE_CONTEST_CURTAIN_RISE, 0);
        gTasks[taskId].data[0]++;
        break;
    case 1:
        if ((s16)(gBattle_BG1_Y += 7) <= DISPLAY_HEIGHT)
            break;
        gTasks[taskId].data[0]++;
        break;
    case 2:
        UpdateContestantBoxOrder();
        gTasks[taskId].data[0]++;
        break;
    case 3:
        REG_BG0CNT_BITFIELD.priority = 0;
        REG_BG2CNT_BITFIELD.priority = 0;
        SlideApplauseMeterIn();
        gTasks[taskId].data[0]++;
        break;
    case 4:
    default:
        if (eContest.applauseMeterIsMoving)
            break;
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = 0;
        gTasks[taskId].func = Task_DisplayAppealNumberText;
        break;
    }
}

static void CB2_ContestMain(void)
{
#if DEBUG
    if (gUnknown_020297ED == 1 && gMain.newKeys == SELECT_BUTTON)
	ContestDebugTogglePointTotal();
#endif
    AnimateSprites();
    RunTasks();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB_Contest(void)
{
    REG_BG0HOFS = gBattle_BG0_X;
    REG_BG0VOFS = gBattle_BG0_Y;
    REG_BG1HOFS = gBattle_BG1_X;
    REG_BG1VOFS = gBattle_BG1_Y;
    REG_BG2HOFS = gBattle_BG2_X;
    REG_BG2VOFS = gBattle_BG2_Y;
    REG_BG3HOFS = gBattle_BG3_X;
    REG_BG3VOFS = gBattle_BG3_Y;
    REG_WIN0H = gBattle_WIN0H;
    REG_WIN0V = gBattle_WIN0V;
    REG_WIN1H = gBattle_WIN1H;
    REG_WIN1V = gBattle_WIN1V;
    TransferPlttBuffer();
    LoadOam();
    ProcessSpriteCopyRequests();
    ScanlineEffect_InitHBlankDmaTransfer();
}

static void Task_DisplayAppealNumberText(u8 taskId)
{
    gBattle_BG0_Y = 0;
    gBattle_BG2_Y = 0;
    ContestDebugDoPrint();
    DmaCopy32Defvars(3, gPlttBufferUnfaded, eContestTempSave.cachedPlttBufferUnfaded, PLTT_SIZE);
    if (!Contest_IsMonsTurnDisabled(gContestPlayerMonIndex))
        StringCopy(gDisplayedStringBattle, gText_AppealNumWhichMoveWillBePlayed);
    else
        StringCopy(gDisplayedStringBattle, gText_AppealNumButItCantParticipate);
    ReplaceContestDigitPlaceholder(gDisplayedStringBattle, eContest.appealNumber + 1);
    ContestClearGeneralTextWindow();
    StringExpandPlaceholders(gStringVar4, gDisplayedStringBattle);
    Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
    gTasks[taskId].func = Task_WaitForAppealNumberText;
}

void Task_WaitForAppealNumberText(u8 taskId)
{
    if (Contest_RunTextPrinter(&gMenuWindow) == TRUE)
        gTasks[taskId].func = Task_TryShowMoveSelectScreen;
}

static void Task_TryShowMoveSelectScreen(u8 taskId)
{
    if (JOY_NEW(A_BUTTON) || (gMain.newKeys == B_BUTTON))
    {
        PlaySE(SE_SELECT);
        if (!Contest_IsMonsTurnDisabled(gContestPlayerMonIndex))
        {
            SetBottomSliderHeartsInvisibility(TRUE);
            gTasks[taskId].func = Task_ShowMoveSelectScreen;
        }
        else
        {
            gTasks[taskId].func = Task_SelectedMove;
        }
    }
}

// Print the move list
static void Task_ShowMoveSelectScreen(u8 taskId)
{
    u8 i;
    u8 moveName[32];

    gBattle_BG0_Y = DISPLAY_HEIGHT;
    gBattle_BG2_Y = DISPLAY_HEIGHT;
    Text_FillWindowRectDefPalette(
      &gWindowTemplate_Contest_MoveDescription,
      0,
      gContestMoveSelectTextRects[0][0],
      gContestMoveSelectTextRects[0][1],
      gContestMoveSelectTextRects[0][2],
      gContestMoveSelectTextRects[0][3]);

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        u16 move = gContestMons[gContestPlayerMonIndex].moves[i];
        u8 *moveNameBuffer = moveName;

        if (eContestantStatus[gContestPlayerMonIndex].prevMove != MOVE_NONE
         &&
            IsContestantAllowedToCombo(gContestPlayerMonIndex)
         && AreMovesContestCombo(eContestantStatus[gContestPlayerMonIndex].prevMove, move) != 0
         && eContestantStatus[gContestPlayerMonIndex].hasJudgesAttention)
        {
            moveNameBuffer = StringCopy(moveName, gText_ContestComboMoveColor);
        }
        else if (move != MOVE_NONE
         && eContestantStatus[gContestPlayerMonIndex].prevMove == move
         && gContestMoves[move].effect != CONTEST_EFFECT_REPETITION_NOT_BORING)
        {
            // Gray the text because it is a repeated move
            moveNameBuffer = StringCopy(moveName, gText_ContestRepeatedMoveColor);
        }
        moveNameBuffer = StringCopy(moveNameBuffer, gMoveNames[move]);

        Text_InitWindowAtPixelPosition(
          &gWindowTemplate_Contest_MoveDescription,
          moveName,
          776 + i * 20,
          gContestMoveSelectTextRects[i][0] * TILE_WIDTH + 4,
          gContestMoveSelectTextRects[i][1] * TILE_HEIGHT,
          1);
        Text_PrintWindowToEnd(&gWindowTemplate_Contest_MoveDescription);
    }

    CreateOutlineCursor(0, TAG_NONE, 12, RGB(31, 12, 11), 72);
    DrawMoveSelectArrow(eContest.playerMoveChoice);
    PrintContestMoveDescription(gContestMons[gContestPlayerMonIndex].moves[eContest.playerMoveChoice]);
    gTasks[taskId].func = Task_HandleMoveSelectInput;
}

void Task_DebugSelectContestMove(u8);

// Handle move selection input
static void Task_HandleMoveSelectInput(u8 taskId)
{
    u8 numMoves = 0;
    s32 i;

    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        if (gContestMons[gContestPlayerMonIndex].moves[i] != MOVE_NONE)
            numMoves++;
    }

    if (JOY_NEW(A_BUTTON))
    {
        DestroyMenuCursor();
        PlaySE(SE_SELECT);
        gTasks[taskId].func = Task_SelectedMove;
    }
    else
    {
        switch (gMain.newAndRepeatedKeys)
        {
        case B_BUTTON:
            HideOutlineCursor();
            PlaySE(SE_SELECT);
            SetBottomSliderHeartsInvisibility(FALSE);
            Text_FillWindowRectDefPalette(
              &gWindowTemplate_Contest_MoveDescription,
              0,
              gContestMoveSelectTextRects[0][0],
              gContestMoveSelectTextRects[0][1],
              gContestMoveSelectTextRects[0][2],
              gContestMoveSelectTextRects[0][3]);
            if (!Contest_IsMonsTurnDisabled(gContestPlayerMonIndex))
                StringCopy(gDisplayedStringBattle, gText_AppealNumWhichMoveWillBePlayed);
            else
                StringCopy(gDisplayedStringBattle, gText_AppealNumButItCantParticipate);
            ReplaceContestDigitPlaceholder(gDisplayedStringBattle, eContest.appealNumber + 1);
            ContestClearGeneralTextWindow();
            StringExpandPlaceholders(gStringVar4, gDisplayedStringBattle);
            Text_InitWindowAndPrintText(&gMenuWindow, gStringVar4, 776, 1, 15);
            gBattle_BG0_Y = 0;
            gBattle_BG2_Y = 0;
            gTasks[taskId].func = Task_TryShowMoveSelectScreen;
            break;
        case DPAD_LEFT:
        case DPAD_RIGHT:
            break;
        case DPAD_UP:
            EraseMoveSelectArrow(eContest.playerMoveChoice);
            if (eContest.playerMoveChoice == 0)
                eContest.playerMoveChoice = numMoves - 1;
            else
                eContest.playerMoveChoice--;
            DrawMoveSelectArrow(eContest.playerMoveChoice);
            Contest_ClearMoveDescriptionBox();
            PrintContestMoveDescription(gContestMons[gContestPlayerMonIndex].moves[eContest.playerMoveChoice]);
            if (numMoves > 1)
                PlaySE(SE_SELECT);
            break;
        case DPAD_DOWN:
            EraseMoveSelectArrow(eContest.playerMoveChoice);
            if (eContest.playerMoveChoice == numMoves - 1)
                eContest.playerMoveChoice = 0;
            else
                eContest.playerMoveChoice++;
            DrawMoveSelectArrow(eContest.playerMoveChoice);
            Contest_ClearMoveDescriptionBox();
            PrintContestMoveDescription(gContestMons[gContestPlayerMonIndex].moves[eContest.playerMoveChoice]);
            if (numMoves > 1)
                PlaySE(SE_SELECT);
            break;
#if DEBUG
#define tDebugMoveState       data[0]
#define tDebugMoveId          data[1]
#define tDebugMoveSpriteId    data[2]
#define tDebugMoveDelay       data[3]
#define tDebugMoveRepeatDelay data[10]

	case START_BUTTON:
	    if (gUnknown_020297ED == 1 && !(gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK))
	    {
		gTasks[taskId].tDebugMoveState = 0;
		gTasks[taskId].tDebugMoveId = gContestMons[gContestPlayerMonIndex].moves[0];
		gTasks[taskId].func = Task_DebugSelectContestMove;
	    }
	    break;
#endif
        }
    }
}

#if DEBUG

void Task_DebugPreviewContestMove(u8);

void Task_DebugSelectContestMove(u8 taskId)
{
    u8 text[100];

    switch (gTasks[taskId].tDebugMoveState)
    {
    case 0:
	Text_FillWindowRectDefPalette(
	  &gWindowTemplate_Contest_MoveDescription,
	  0,
	  gContestMoveSelectTextRects[0][0],
	  gContestMoveSelectTextRects[0][1],
	  gContestMoveSelectTextRects[0][2],
	  gContestMoveSelectTextRects[0][3]);
	Text_InitWindowAndPrintText(
	  &gWindowTemplate_Contest_MoveDescription,
	  gMoveNames[gTasks[taskId].tDebugMoveId],
	  776,
	  gContestMoveSelectTextRects[0][0],
	  gContestMoveSelectTextRects[0][1]);
	ConvertIntToDecimalStringN(text, gTasks[taskId].tDebugMoveId, STR_CONV_MODE_LEADING_ZEROS, 3);
	Text_InitWindowAndPrintText(
	  &gWindowTemplate_Contest_MoveDescription,
	  text,
	  796,
	  gContestMoveSelectTextRects[1][0],
	  gContestMoveSelectTextRects[1][1]);
        Contest_ClearMoveDescriptionBox();
	PrintContestMoveDescription(gTasks[taskId].tDebugMoveId);
	gTasks[taskId].tDebugMoveState++;
	break;
    case 1:
	switch (gMain.newAndRepeatedKeys)
	{
	case DPAD_LEFT:
	    gTasks[taskId].tDebugMoveId -= 1;
	    if (gTasks[taskId].tDebugMoveId < 1)
		gTasks[taskId].tDebugMoveId = MOVES_COUNT - 1;
	    gTasks[taskId].tDebugMoveState--;
	    break;
	case L_BUTTON:
	    gTasks[taskId].tDebugMoveId -= 10;
	    if (gTasks[taskId].tDebugMoveId < 1)
		gTasks[taskId].tDebugMoveId = MOVES_COUNT - 1;
	    gTasks[taskId].tDebugMoveState--;
	    break;
	case DPAD_RIGHT:
	    gTasks[taskId].tDebugMoveId += 1;
	    if (gTasks[taskId].tDebugMoveId > MOVES_COUNT - 1)
		gTasks[taskId].tDebugMoveId = 1;
	    gTasks[taskId].tDebugMoveState--;
	    break;
	case R_BUTTON:
	    gTasks[taskId].tDebugMoveId += 10;
	    if (gTasks[taskId].tDebugMoveId > MOVES_COUNT - 1)
		gTasks[taskId].tDebugMoveId = 1;
	    gTasks[taskId].tDebugMoveState--;
	    break;
	case SELECT_BUTTON:
	case START_BUTTON:
	    gBattle_BG0_Y = 0;
	    gBattle_BG2_Y = 0;
	    SlideApplauseMeterOut();
	    gTasks[taskId].tDebugMoveState = 0;
	    gTasks[taskId].func = Task_DebugPreviewContestMove;
	    break;
	case B_BUTTON:
	    gBattle_BG0_Y = DISPLAY_HEIGHT;
	    gBattle_BG2_Y = DISPLAY_HEIGHT;
	    gContestMons[gContestPlayerMonIndex].moves[0] = gTasks[taskId].tDebugMoveId;
	    gTasks[taskId].tDebugMoveState = 0;
	    gTasks[taskId].tDebugMoveId = 0;
	    gTasks[taskId].tDebugMoveSpriteId = 0;
	    gTasks[taskId].tDebugMoveDelay = 0;
	    gTasks[taskId].func = Task_ShowMoveSelectScreen;
	    break;
	}
	break;
    }
}

void Task_DebugPreviewContestMove(u8 taskId)
{
    s32 battler;
    u8 spriteId;

    switch (gTasks[taskId].tDebugMoveState)
    {
    case 0:
	for (battler = 0; battler < MAX_BATTLERS_COUNT; battler++)
	    gBattleMonForms[battler] = 0;
	memset(&gContestResources__moveAnim, 0, sizeof(gContestResources__moveAnim));
	SetMoveAnimAttackerData(gContestPlayerMonIndex);
	spriteId = CreateContestantSprite(
	  gContestMons[gContestPlayerMonIndex].species, 
	  gContestMons[gContestPlayerMonIndex].otId, 
	  gContestMons[gContestPlayerMonIndex].personality);
	gSprites[spriteId].x2 = 120;
	gSprites[spriteId].callback = SpriteCB_MonSlideIn;
	gTasks[taskId].tDebugMoveSpriteId = spriteId;
	gBattlerSpriteIds[gBattlerAttacker] = spriteId;
	gTasks[taskId].tDebugMoveDelay = 0;
	gTasks[taskId].tDebugMoveState++;
	eContest.moveAnimTurnCount = 0;
	break;
    case 1:
	spriteId = gTasks[taskId].tDebugMoveSpriteId;
	if (gSprites[spriteId].callback == SpriteCallbackDummy)
	{
	    eContestantStatus[gContestPlayerMonIndex].currMove = gTasks[taskId].tDebugMoveId;
	    SetMoveSpecificAnimData(gContestPlayerMonIndex);
	    SetMoveAnimAttackerData(gContestPlayerMonIndex);
	    SetMoveTargetPosition(gTasks[taskId].tDebugMoveId);
	    DoMoveAnim(gTasks[taskId].tDebugMoveId);
	    gTasks[taskId].tDebugMoveDelay = 0;
	    gTasks[taskId].tDebugMoveState++;
	}
	break;
    case 2:
	gAnimScriptCallback();
	if (!gAnimScriptActive)
	{
	    ClearMoveAnimData(gContestPlayerMonIndex);
	    if (eContest.moveAnimTurnCount != 0)
	    {
		gTasks[taskId].tDebugMoveRepeatDelay = 0;
		gTasks[taskId].tDebugMoveState = 20;
	    }
	    else
	    {
		gTasks[taskId].tDebugMoveState++;
	    }
	}
	break;
    case 3:
	gTasks[taskId].tDebugMoveDelay++;
	if (gTasks[taskId].tDebugMoveDelay == 21)
	{
	    spriteId = gTasks[taskId].tDebugMoveSpriteId;
	    gSprites[spriteId].callback = SpriteCB_MonSlideOut;
	    SlideApplauseMeterIn();
	    gTasks[taskId].tDebugMoveDelay = 0;
	    gTasks[taskId].tDebugMoveState++;
	}
	break;
    case 4:
	spriteId = gTasks[taskId].tDebugMoveSpriteId;
	if (gSprites[spriteId].invisible)
	{
	    FreeSpriteOamMatrix(&gSprites[spriteId]);
	    DestroySprite(&gSprites[spriteId]);
	    gTasks[taskId].tDebugMoveState = 0;
	    gTasks[taskId].func = Task_DebugSelectContestMove;
	    gBattle_BG0_Y = DISPLAY_HEIGHT;
	    gBattle_BG2_Y = DISPLAY_HEIGHT;
	}
	break;
    case 20:
	if (gTasks[taskId].tDebugMoveRepeatDelay++ > 30)
	{
	    gTasks[taskId].tDebugMoveRepeatDelay = 0;
	    gTasks[taskId].tDebugMoveState = 1;
	}
	break;
    }
}

#undef tDebugMoveState
#undef tDebugMoveId
#undef tDebugMoveSpriteId
#undef tDebugMoveDelay
#undef tDebugMoveRepeatDelay

#endif

static void DrawMoveSelectArrow(s8 moveIndex)
{
    SetOutlineCursorPosition(4, 88 + moveIndex * 16);
}

static void EraseMoveSelectArrow(s8 moveIndex)
{
}

static void Task_SelectedMove(u8 taskId)
{
    if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
    {
        u16 move = GetChosenMove(gContestPlayerMonIndex);
        u8 taskId2;

        eContestantStatus[gContestPlayerMonIndex].currMove = move;
        taskId2 = CreateTask(Task_LinkContest_CommunicateMoveSelections, 0);
        SetTaskFuncWithFollowupFunc(taskId2, Task_LinkContest_CommunicateMoveSelections, Task_EndCommunicateMoveSelections);
        gTasks[taskId].func = TaskDummy1;
        ContestPrintLinkStandby();
        SetBottomSliderHeartsInvisibility(FALSE);
    }
    else
    {
        GetAllChosenMoves();
        gTasks[taskId].func = Task_HideMoveSelectScreen;
    }
}

static void Task_EndCommunicateMoveSelections(u8 taskId)
{
    DestroyTask(taskId);
    gTasks[eContest.mainTaskId].func = Task_HideMoveSelectScreen;
}

static void Task_HideMoveSelectScreen(u8 taskId)
{
    ContestClearGeneralTextWindow();
    gBattle_BG0_Y = 0;
    gBattle_BG2_Y = 0;
    SetBottomSliderHeartsInvisibility(FALSE);
    DmaCopy32Defvars(3, gPlttBufferFaded, eContestTempSave.cachedPlttBufferFaded, PLTT_SIZE);
    LoadPalette(eContestTempSave.cachedPlttBufferUnfaded, BG_PLTT_OFFSET, PLTT_SIZE);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 0;
    gTasks[taskId].func = Task_HideApplauseMeterForAppealStart;
}

static void Task_HideApplauseMeterForAppealStart(u8 taskId)
{
    if (++gTasks[taskId].data[0] > 2)
    {
        gTasks[taskId].data[0] = 0;
        if (++gTasks[taskId].data[1] == 2)
        {
            SlideApplauseMeterOut();
            AnimateSliderHearts(SLIDER_HEART_ANIM_DISAPPEAR);
            gTasks[taskId].func = Task_WaitHideApplauseMeterForAppealStart;
        }
    }
}

static void Task_WaitHideApplauseMeterForAppealStart(u8 taskId)
{
    if (!eContest.applauseMeterIsMoving && !eContest.sliderHeartsAnimating)
        gTasks[taskId].func = Task_AppealSetup;
}

#define tState data[0]
#define tMonSpriteId data[2]
#define tCounter data[10]

static void Task_AppealSetup(u8 taskId)
{
    if (++gTasks[taskId].data[0] > 19)
    {
        eContest.turnNumber = 0;
        eContest.unusedRng = gRngValue;
        gTasks[taskId].tState = APPEALSTATE_START_TURN;
        gTasks[taskId].func = Task_DoAppeals;
    }
}

static void Task_DoAppeals(u8 taskId)
{
    u8 spriteId;
    s32 i;
    u8 contestant = eContest.currentContestant;
    s8 r4;

    switch (gTasks[taskId].tState)
    {
    case APPEALSTATE_START_TURN:
        ContestDebugDoPrint();
        for (i = 0; eContest.turnNumber != eContestAppealResults.turnOrder[i]; i++)
            ;
        eContest.currentContestant = i;
        contestant = eContest.currentContestant;
        if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
        {
            u8 taskId2;

            eContest.waitForLink = TRUE;
            if (IsPlayerLinkLeader())
                CalculateAppealMoveImpact(eContest.currentContestant);
            taskId2 = CreateTask(Task_LinkContest_CommunicateAppealsState, 0);
            SetTaskFuncWithFollowupFunc(
                taskId2, Task_LinkContest_CommunicateAppealsState, Task_EndWaitForLink);
            ContestPrintLinkStandby();
            gTasks[taskId].tState = APPEALSTATE_WAIT_LINK;
        }
        else
        {
            CalculateAppealMoveImpact(eContest.currentContestant);
            gTasks[taskId].tState = APPEALSTATE_CHECK_SKIP_TURN;
        }
        return;
    case APPEALSTATE_WAIT_LINK:
        if (!eContest.waitForLink)
            gTasks[taskId].tState = APPEALSTATE_CHECK_SKIP_TURN;
        return;
    case APPEALSTATE_CHECK_SKIP_TURN:
        if (eContestantStatus[contestant].numTurnsSkipped != 0
         || eContestantStatus[contestant].noMoreTurns)
        {
            gTasks[taskId].tState = APPEALSTATE_PRINT_SKIP_TURN_MSG;
        }
        else
        {
            ContestClearGeneralTextWindow();
            Unused_EndBlinkingState(contestant, 0);
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_SLIDE_MON_IN;
        }
        return;
    case APPEALSTATE_SLIDE_MON_IN:
        for (i = 0; i < MAX_BATTLERS_COUNT; i++)
            gBattleMonForms[i] = 0;
        memset(&gContestResources__moveAnim, 0, sizeof(gContestResources__moveAnim));
        SetMoveAnimAttackerData(eContest.currentContestant);
        spriteId = CreateContestantSprite(
          gContestMons[eContest.currentContestant].species,
          gContestMons[eContest.currentContestant].otId,
          gContestMons[eContest.currentContestant].personality);
        gSprites[spriteId].x2 = 120;
        gSprites[spriteId].callback = SpriteCB_MonSlideIn;
        gTasks[taskId].tMonSpriteId = spriteId;
        gBattlerSpriteIds[gBattlerAttacker] = spriteId;
        BlinkContestantBox(CreateContestantBoxBlinkSprites(eContest.currentContestant), FALSE);
        gTasks[taskId].tState = APPEALSTATE_WAIT_SLIDE_MON;
        return;
    case APPEALSTATE_WAIT_SLIDE_MON:
        spriteId = gTasks[taskId].tMonSpriteId;
        if (gSprites[spriteId].callback == SpriteCallbackDummy)
        {
            if (!eContestGfxState[contestant].boxBlinking)
                gTasks[taskId].tState = APPEALSTATE_PRINT_USED_MOVE_MSG;
        }
        return;
    case APPEALSTATE_PRINT_USED_MOVE_MSG:
        if (eContestantStatus[contestant].nervous)
        {
            gTasks[taskId].tState = APPEALSTATE_PRINT_TOO_NERVOUS_MSG;
        }
        else
        {
            ContestClearGeneralTextWindow();
            StringCopy(gStringVar1, gContestMons[contestant].nickname);
            if (eContestantStatus[contestant].currMove < MOVES_COUNT)
                StringCopy(gStringVar2, gMoveNames[eContestantStatus[contestant].currMove]);
            else
                StringCopy(gStringVar2,
                    sInvalidContestMoveNames[eContestantStatus[contestant].moveCategory]);
            StringExpandPlaceholders(gStringVar4, gText_MonAppealedWithMove);
            Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
            gTasks[taskId].tState = APPEALSTATE_WAIT_USED_MOVE_MSG;
        }
        return;
    case APPEALSTATE_WAIT_USED_MOVE_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
        {
            eContest.moveAnimTurnCount = 0;
            gTasks[taskId].tState = APPEALSTATE_MOVE_ANIM;
        }
        return;
    case APPEALSTATE_MOVE_ANIM:
        {
            u16 move = SanitizeMove(eContestantStatus[eContest.currentContestant].currMove);

            SetMoveSpecificAnimData(eContest.currentContestant);
            SetMoveAnimAttackerData(eContest.currentContestant);
            SetMoveTargetPosition(move);
            DoMoveAnim(move);
            gTasks[taskId].tState = APPEALSTATE_WAIT_MOVE_ANIM;
        }
        return;
    case APPEALSTATE_WAIT_MOVE_ANIM:
        gAnimScriptCallback();
        if (!gAnimScriptActive)
        {
            ClearMoveAnimData(contestant);
            if (eContest.moveAnimTurnCount != 0)
            {
                gTasks[taskId].tCounter = 0;
                gTasks[taskId].tState = APPEALSTATE_MOVE_ANIM_MULTITURN;
            }
            else
            {
                if (!eContestantStatus[contestant].hasJudgesAttention)
                    StopFlashJudgeAttentionEye(contestant);
                DrawUnnervedSymbols();
                gTasks[taskId].tState = APPEALSTATE_TRY_PRINT_MOVE_RESULT;
            }
        }
        return;
    case APPEALSTATE_MOVE_ANIM_MULTITURN:
        if (gTasks[taskId].tCounter++ > 30)
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_MOVE_ANIM;
        }
        return;
    case APPEALSTATE_TRY_PRINT_MOVE_RESULT:
        gTasks[taskId].data[1] = 0;
        if (eContestantStatus[contestant].effectStringId != CONTEST_STRING_NONE)
        {
            PrintAppealMoveResultText(contestant, eContestantStatus[contestant].effectStringId);
            eContestantStatus[contestant].effectStringId = CONTEST_STRING_NONE;
            gTasks[taskId].tState = APPEALSTATE_WAIT_MOVE_RESULT_MSG;
        }
        else
        {
            if (eContestantStatus[contestant].effectStringId2 != CONTEST_STRING_NONE)
            {
                for (i = 0; i < CONTESTANT_COUNT; i++)
                {
                    if (i != contestant && eContestantStatus[i].effectStringId != CONTEST_STRING_NONE)
                        break;
                }
                if (i == CONTESTANT_COUNT)
                {
                    PrintAppealMoveResultText(
                        contestant, eContestantStatus[contestant].effectStringId2);
                    eContestantStatus[contestant].effectStringId2 = CONTEST_STRING_NONE;
                    gTasks[taskId].tState = APPEALSTATE_WAIT_MOVE_RESULT_MSG;
                }
                else
                {
                    gTasks[taskId].tState = APPEALSTATE_CHECK_TURN_ORDER_MOD;
                }
            }
            else
            {
                gTasks[taskId].tState = APPEALSTATE_CHECK_TURN_ORDER_MOD;
            }
        }
        return;
    case APPEALSTATE_WAIT_MOVE_RESULT_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
            gTasks[taskId].tState = APPEALSTATE_TRY_PRINT_MOVE_RESULT;
        return;
    case APPEALSTATE_CHECK_TURN_ORDER_MOD:
        if (eContestantStatus[contestant].turnOrderModAction == 1)
        {
            DoJudgeSpeechBubble(JUDGE_SYMBOL_NUMBER_ONE);
        }
        else if (eContestantStatus[contestant].turnOrderModAction == 2)
        {
            DoJudgeSpeechBubble(JUDGE_SYMBOL_NUMBER_FOUR);
        }
        else if (eContestantStatus[contestant].turnOrderModAction == 3)
        {
            DoJudgeSpeechBubble(JUDGE_SYMBOL_QUESTION_MARK);
        }
        else
        {
            gTasks[taskId].tState = APPEALSTATE_TRY_SHOW_NEXT_TURN_GFX;
            return;
        }
        gTasks[taskId].tState = APPEALSTATE_WAIT_JUDGE_TURN_ORDER;
        return;
    case APPEALSTATE_WAIT_JUDGE_TURN_ORDER:
        if (!eContest.waitForJudgeSpeechBubble)
            gTasks[taskId].tState = APPEALSTATE_TRY_SHOW_NEXT_TURN_GFX;
        return;
    case APPEALSTATE_TRY_SHOW_NEXT_TURN_GFX:
        ShowHideNextTurnGfx(TRUE);
        gTasks[taskId].tState = APPEALSTATE_UPDATE_MOVE_USERS_HEARTS;
        return;
    case APPEALSTATE_UPDATE_MOVE_USERS_HEARTS:
        UpdateAppealHearts(0, eContestantStatus[contestant].appeal, contestant);
        gTasks[taskId].tState = APPEALSTATE_WAIT_MOVE_USERS_HEARTS;
        return;
    case APPEALSTATE_WAIT_MOVE_USERS_HEARTS:
        if (!eContestGfxState[eContest.currentContestant].updatingAppealHearts)
            gTasks[taskId].tState = APPEALSTATE_TRY_JUDGE_STAR;
        return;
    case APPEALSTATE_TRY_JUDGE_STAR:
        if (eContestantStatus[contestant].conditionMod == CONDITION_GAIN)
            DoJudgeSpeechBubble(JUDGE_SYMBOL_STAR);
        gTasks[taskId].tState = APPEALSTATE_WAIT_JUDGE_STAR;
        return;
    case APPEALSTATE_WAIT_JUDGE_STAR:
        if (!eContest.waitForJudgeSpeechBubble)
            gTasks[taskId].tState = APPEALSTATE_UPDATE_MOVE_USERS_STARS;
        return;
    case APPEALSTATE_UPDATE_MOVE_USERS_STARS:
        if (UpdateConditionStars(contestant, TRUE))
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_WAIT_MOVE_USERS_STARS;
        }
        else
        {
            gTasks[taskId].tState = APPEALSTATE_UPDATE_MOVE_USERS_STATUS;
        }
        return;
    case APPEALSTATE_WAIT_MOVE_USERS_STARS:
        if (++gTasks[taskId].tCounter > 20)
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_UPDATE_MOVE_USERS_STATUS;
        }
        return;
    case APPEALSTATE_UPDATE_MOVE_USERS_STATUS:
        if (DrawStatusSymbol(contestant))
            PlaySE(SE_CONTEST_ICON_CHANGE);
        gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENTS;
        return;
    case APPEALSTATE_UPDATE_OPPONENTS:
        gTasks[taskId].data[1] = 0;
        gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENT;
        return;
    case APPEALSTATE_UPDATE_OPPONENT:
        {
            s32 j = 0;

            r4 = 0;
            for (i = gTasks[taskId].data[1]; i < CONTESTANT_COUNT; i++)
            {
                r4 = 0;
                for (j = 0; j < CONTESTANT_COUNT; j++)
                {
                    if (j != contestant && gContestantTurnOrder[j] == i
                     && eContestantStatus[j].effectStringId != CONTEST_STRING_NONE)
                    {
                        r4 = 1;
                        break;
                    }
                }
                if (r4 != 0)
                    break;
            }
            if (r4)
            {
                gTasks[taskId].data[1] = gContestantTurnOrder[j];
                PrintAppealMoveResultText(j, eContestantStatus[j].effectStringId);
                eContestantStatus[j].effectStringId = CONTEST_STRING_NONE;
                gTasks[taskId].tState = APPEALSTATE_WAIT_OPPONENT_RESPONSE_MSG;
            }
            else
            {
                gTasks[taskId].data[1] = 0;
                gTasks[taskId].tCounter = 0;
                gTasks[taskId].tState = APPEALSTATE_TRY_PRINT_SKIP_NEXT_TURN_MSG;
                DrawStatusSymbols();
            }
        }
        return;
    case APPEALSTATE_WAIT_OPPONENT_RESPONSE_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
            gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENT_HEARTS;
        return;
    case APPEALSTATE_UPDATE_OPPONENT_HEARTS:
        for (i = 0; gTasks[taskId].data[1] != gContestantTurnOrder[i]; i++)
            ;
        UpdateAppealHearts(
            eContestantStatus[i].appeal + eContestantStatus[i].jam, -eContestantStatus[i].jam, i);
        gTasks[taskId].tState = APPEALSTATE_WAIT_OPPONENT_HEARTS;
        return;
    case APPEALSTATE_WAIT_OPPONENT_HEARTS:
        for (i = 0; gTasks[taskId].data[1] != gContestantTurnOrder[i]; i++)
            ;
        if (!eContestGfxState[i].updatingAppealHearts)
            gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENT_STARS;
        return;
    case APPEALSTATE_UPDATE_OPPONENT_STARS:
        for (i = 0; gTasks[taskId].data[1] != gContestantTurnOrder[i]; i++)
            ;
        if (UpdateConditionStars(i, TRUE))
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_WAIT_OPPONENT_STARS;
        }
        else
        {
            gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENT_STATUS;
        }
        return;
    case APPEALSTATE_WAIT_OPPONENT_STARS:
        if (++gTasks[taskId].tCounter > 20)
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENT_STATUS;
        }
        return;
    case APPEALSTATE_UPDATE_OPPONENT_STATUS:
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            if (gContestantTurnOrder[i] == gTasks[taskId].data[1])
                break;
        }
        if (DrawStatusSymbol(i))
            PlaySE(SE_CONTEST_ICON_CHANGE);
        else
            PlaySE(SE_CONTEST_ICON_CLEAR);
        if (eContestantStatus[i].judgesAttentionWasRemoved)
        {
            StopFlashJudgeAttentionEye(i);
            eContestantStatus[i].judgesAttentionWasRemoved = FALSE;
        }
        gTasks[taskId].data[1]++;
        gTasks[taskId].tState = APPEALSTATE_UPDATE_OPPONENT;
        return;
    case APPEALSTATE_TRY_PRINT_SKIP_NEXT_TURN_MSG:
        if (gTasks[taskId].tCounter++ > 9)
        {
            gTasks[taskId].tCounter = 0;
            if (eContestantStatus[contestant].numTurnsSkipped != 0
             || eContestantStatus[contestant].turnSkipped)
            {
                ContestClearGeneralTextWindow();
                StringCopy(gStringVar1, gContestMons[contestant].nickname);
                StringExpandPlaceholders(gStringVar4, gText_MonCantAppealNextTurn);
                Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
            }
            gTasks[taskId].tState = APPEALSTATE_WAIT_SKIP_NEXT_TURN_MSG;
        }
        return;
    case APPEALSTATE_WAIT_SKIP_NEXT_TURN_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
        {
            if (!eContestantStatus[contestant].usedComboMove)
                gTasks[taskId].tState = APPEALSTATE_CHECK_REPEATED_MOVE;
            else
                gTasks[taskId].tState = APPEALSTATE_PRINT_COMBO_MSG;
        }
        return;
    case APPEALSTATE_PRINT_COMBO_MSG:
        r4 = eContestantStatus[contestant].completedCombo;
        if (eContestantStatus[contestant].completedCombo != 0)
        {
            ContestClearGeneralTextWindow();
            if (r4 == 1)
                Contest_StartTextPrinter(&gMenuWindow, gText_AppealComboWentOverWell, 776, 1, 15);
            else if (r4 == 2)
                Contest_StartTextPrinter(&gMenuWindow, gText_AppealComboWentOverVeryWell, 776, 1, 15);
            else
                Contest_StartTextPrinter(&gMenuWindow, gText_AppealComboWentOverExcellently, 776, 1, 15);
            DoJudgeSpeechBubble(JUDGE_SYMBOL_TWO_EXCLAMATIONS);
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_WAIT_JUDGE_COMBO;
        }
        else
        {
            ContestClearGeneralTextWindow();
            StringCopy(gStringVar1, gContestMons[contestant].nickname);
            StringExpandPlaceholders(gStringVar4, gText_JudgeLookedAtMonExpectantly);
            Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
            DoJudgeSpeechBubble(JUDGE_SYMBOL_ONE_EXCLAMATION);
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_WAIT_JUDGE_COMBO;
        }
        return;
    case APPEALSTATE_WAIT_JUDGE_COMBO:
        if (!eContest.waitForJudgeSpeechBubble)
        {
            StartStopFlashJudgeAttentionEye(eContest.currentContestant);
            gTasks[taskId].tState = APPEALSTATE_TRY_UPDATE_HEARTS_FROM_COMBO;
        }
        return;
    case APPEALSTATE_TRY_UPDATE_HEARTS_FROM_COMBO:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
        {
            if (++gTasks[taskId].tCounter > 50)
            {
                if (!eContestantStatus[contestant].hasJudgesAttention)
                {
                    UpdateAppealHearts(
                        eContestantStatus[contestant].appeal, eContestantStatus[contestant].comboAppealBonus,
                        contestant);
                    eContestantStatus[contestant].appeal += eContestantStatus[contestant].comboAppealBonus;
                }
                gTasks[taskId].tState = APPEALSTATE_WAIT_HEARTS_FROM_COMBO;
            }
        }
        return;
    case APPEALSTATE_WAIT_HEARTS_FROM_COMBO:
        if (!eContestGfxState[contestant].updatingAppealHearts)
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_CHECK_REPEATED_MOVE;
        }
        return;
    case APPEALSTATE_CHECK_REPEATED_MOVE:
        if (eContestantStatus[contestant].repeatedMove)
        {
            ContestClearGeneralTextWindow();
            StringCopy(gStringVar1, gContestMons[contestant].nickname);
            StringExpandPlaceholders(gStringVar4, gText_RepeatedAppeal);
            Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
            gTasks[taskId].tCounter = 0;
            DoJudgeSpeechBubble(JUDGE_SYMBOL_SWIRL);
            gTasks[taskId].tState = APPEALSTATE_WAIT_JUDGE_REPEATED_MOVE;
        }
        else
        {
            gTasks[taskId].tState = APPEALSTATE_UPDATE_CROWD;
        }
        return;
    case APPEALSTATE_WAIT_JUDGE_REPEATED_MOVE:
        if (!eContest.waitForJudgeSpeechBubble)
            gTasks[taskId].tState = APPEALSTATE_UPDATE_HEARTS_FROM_REPEAT;
        return;
    case APPEALSTATE_UPDATE_HEARTS_FROM_REPEAT:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
        {
            UpdateAppealHearts(eContestantStatus[contestant].appeal, -eContestantStatus[contestant].repeatJam,
                contestant);
            eContestantStatus[contestant].appeal -= eContestantStatus[contestant].repeatJam;
            gTasks[taskId].tState = APPEALSTATE_WAIT_HEARTS_FROM_REPEAT;
        }
        return;
    case APPEALSTATE_WAIT_HEARTS_FROM_REPEAT:
        ContestDebugDoPrint();
        if (!eContestGfxState[contestant].updatingAppealHearts)
        {
            gTasks[taskId].tCounter = 0;
            ContestClearGeneralTextWindow();
            gTasks[taskId].tState = APPEALSTATE_UPDATE_CROWD;
        }
        return;
    case APPEALSTATE_UPDATE_CROWD:
        if (eContestExcitement.frozen &&
            contestant != eContestExcitement.freezer)
        {
            gTasks[taskId].tState = APPEALSTATE_PRINT_CROWD_WATCHES_MSG;
        }
        else
        {
            r4 = eContestExcitement.moveExcitement;
            if (eContestantStatus[contestant].overrideCategoryExcitementMod)
            {
                r4 = 1;
                StringCopy(gStringVar3, gMoveNames[eContestantStatus[contestant].currMove]);
            }
            else
            {
                StringCopy(gStringVar3, gContestCategoryStrings[gContestMoves[eContestantStatus[contestant].currMove].contestCategory]);
            }
            if (r4 > 0)
            {
                if (eContestantStatus[contestant].repeatedMove)
                    r4 = 0;
            }
            ContestClearGeneralTextWindow();
            StringCopy(gStringVar1, gContestMons[contestant].nickname);
            eContest.applauseLevel += r4;
            if (eContest.applauseLevel < 0)
                eContest.applauseLevel = 0;
            if (r4 == 0)
            {
                gTasks[taskId].tState = APPEALSTATE_SLIDE_APPLAUSE_OUT;
            }
            else
            {
                if (r4 < 0)
                    StringExpandPlaceholders(gStringVar4, gText_MonsXDidntGoOverWell);
                else if (r4 > 0 && eContest.applauseLevel <= APPLAUSE_METER_SIZE - 1)
                    StringExpandPlaceholders(gStringVar4, gText_MonsXWentOverGreat);
                else
                    StringExpandPlaceholders(gStringVar4, gText_MonsXGotTheCrowdGoing);
                Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
                gTasks[taskId].tCounter = 0;
                gTasks[taskId].data[11] = 0;
                if (r4 < 0)
                    gTasks[taskId].tState = APPEALSTATE_DO_CROWD_UNEXCITED;
                else
                    gTasks[taskId].tState = APPEALSTATE_DO_CROWD_EXCITED;
            }
        }
        return;
    case APPEALSTATE_DO_CROWD_UNEXCITED:
        switch (gTasks[taskId].tCounter)
        {
        case 0:
            BlendAudienceBackground(-1, 1);
            PlayFanfare(MUS_TOO_BAD);
            gTasks[taskId].tCounter++;
            break;
        case 1:
            if (!eContest.waitForAudienceBlend && Contest_RunTextPrinter(&gMenuWindow) != FALSE)
            {
                ShowAndUpdateApplauseMeter(-1);
                gTasks[taskId].tCounter++;
            }
            break;
        case 2:
            if (!eContest.isShowingApplauseMeter)
            {
                if (gTasks[taskId].data[11]++ > 29)
                {
                    gTasks[taskId].data[11] = 0;
                    BlendAudienceBackground(-1, -1);
                    gTasks[taskId].tCounter++;
                }
            }
            break;
        case 3:
            if (!gPaletteFade.active)
            {
                gTasks[taskId].tCounter = 0;
                gTasks[taskId].data[11] = 0;
                gTasks[taskId].tState = APPEALSTATE_WAIT_EXCITEMENT_HEARTS;
            }
            break;
        }
        return;
    case APPEALSTATE_DO_CROWD_EXCITED:
        switch (gTasks[taskId].tCounter)
        {
        case 0:
            if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
            {
                BlendAudienceBackground(1, 1);
                gTasks[taskId].tCounter++;
            }
            break;
        case 1:
            if (!eContest.waitForAudienceBlend)
            {
                AnimateAudience();
                PlaySE(SE_M_ENCORE2);
                ShowAndUpdateApplauseMeter(1);
                gTasks[taskId].tCounter++;
            }
            break;
        case 2:
            if (!eContest.isShowingApplauseMeter)
            {
                if (gTasks[taskId].data[11]++ > 29)
                {
                    gTasks[taskId].data[11] = 0;
                    UpdateAppealHearts(
                        eContestantStatus[contestant].appeal, eContestExcitement.excitementAppealBonus,
                        contestant);
                    eContestantStatus[contestant].appeal += eContestExcitement.excitementAppealBonus;
                    gTasks[taskId].tCounter++;
                }
            }
            break;
        case 3:
            if (!eContestGfxState[contestant].updatingAppealHearts)
            {
                if (!eContest.animatingAudience)
                {
                    BlendAudienceBackground(1, -1);
                    gTasks[taskId].tCounter++;
                }
            }
            break;
        case 4:
            if (!gPaletteFade.active)
            {
                gTasks[taskId].tCounter = 0;
                gTasks[taskId].data[11] = 0;
                gTasks[taskId].tState = APPEALSTATE_WAIT_EXCITEMENT_HEARTS;
            }
            break;
        }
        return;
    case APPEALSTATE_WAIT_EXCITEMENT_HEARTS:
        if (!eContestGfxState[contestant].updatingAppealHearts)
        {
            ContestClearGeneralTextWindow();
            gTasks[taskId].tState = APPEALSTATE_SLIDE_APPLAUSE_OUT;
        }
        return;
    case APPEALSTATE_PRINT_CROWD_WATCHES_MSG:
        ContestClearGeneralTextWindow();
        StringCopy(gStringVar3, gContestMons[eContestExcitement.freezer].nickname);
        StringCopy(gStringVar1, gContestMons[contestant].nickname);
        StringCopy(gStringVar2, gMoveNames[eContestantStatus[contestant].currMove]);
        StringExpandPlaceholders(gStringVar4, gText_CrowdContinuesToWatchMon);
        Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
        gTasks[taskId].tState = APPEALSTATE_PRINT_MON_MOVE_IGNORED_MSG;
        return;
    case APPEALSTATE_PRINT_MON_MOVE_IGNORED_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
        {
            ContestClearGeneralTextWindow();
            StringExpandPlaceholders(gStringVar4, gText_MonsMoveIsIgnored);
            Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
            gTasks[taskId].tState = APPEALSTATE_WAIT_MON_MOVE_IGNORED_MSG;
        }
        return;
    case APPEALSTATE_WAIT_MON_MOVE_IGNORED_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
        {
            ContestClearGeneralTextWindow();
            gTasks[taskId].tState = APPEALSTATE_SLIDE_APPLAUSE_OUT;
        }
        return;
    case APPEALSTATE_PRINT_TOO_NERVOUS_MSG:
        if (eContestantStatus[contestant].hasJudgesAttention)
            eContestantStatus[contestant].hasJudgesAttention = FALSE;
        StartStopFlashJudgeAttentionEye(contestant);
        StringCopy(gStringVar1, gContestMons[contestant].nickname);
        StringCopy(gStringVar2, gMoveNames[eContestantStatus[contestant].currMove]);
        StringExpandPlaceholders(gStringVar4, gText_MonWasTooNervousToMove);
        Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
        gTasks[taskId].tState = APPEALSTATE_WAIT_TOO_NERVOUS_MSG;
        return;
    case APPEALSTATE_WAIT_TOO_NERVOUS_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
            gTasks[taskId].tState = APPEALSTATE_SLIDE_APPLAUSE_OUT;
        return;
    case APPEALSTATE_SLIDE_APPLAUSE_OUT:
        SlideApplauseMeterOut();
        gTasks[taskId].tState = APPEALSTATE_WAIT_SLIDE_APPLAUSE;
        return;
    case APPEALSTATE_WAIT_SLIDE_APPLAUSE:
        if (!eContest.applauseMeterIsMoving)
        {
            if (eContest.applauseLevel > APPLAUSE_METER_SIZE - 1)
            {
                eContest.applauseLevel = 0;
                UpdateApplauseMeter();
            }
            gTasks[taskId].tState = APPEALSTATE_SLIDE_MON_OUT;
        }
        return;
    case APPEALSTATE_SLIDE_MON_OUT:
        spriteId = gTasks[taskId].tMonSpriteId;
        gSprites[spriteId].callback = SpriteCB_MonSlideOut;
        gTasks[taskId].tState = APPEALSTATE_FREE_MON_SPRITE;
        return;
    case APPEALSTATE_FREE_MON_SPRITE:
        spriteId = gTasks[taskId].tMonSpriteId;
        if (gSprites[spriteId].invisible)
        {
            FreeSpriteOamMatrix(&gSprites[spriteId]);
            DestroySprite(&gSprites[spriteId]);
            gTasks[taskId].tState = APPEALSTATE_START_TURN_END_DELAY;
        }
        return;
    case APPEALSTATE_START_TURN_END_DELAY:
        for (i = 0; i < CONTESTANT_COUNT; i++)
            Unused_EndBlinkingState(i, 1);
        gTasks[taskId].tCounter = 0;
        gTasks[taskId].tState = APPEALSTATE_TURN_END_DELAY;
        return;
    case APPEALSTATE_PRINT_SKIP_TURN_MSG:
        ContestClearGeneralTextWindow();
        StringCopy(gStringVar1, gContestMons[contestant].nickname);
        StringExpandPlaceholders(gStringVar4, gText_MonWasWatchingOthers);
        Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
        gTasks[taskId].tState = APPEALSTATE_WAIT_SKIP_TURN_MSG;
        return;
    case APPEALSTATE_WAIT_SKIP_TURN_MSG:
        if (Contest_RunTextPrinter(&gMenuWindow) != FALSE)
            gTasks[taskId].tState = APPEALSTATE_TURN_END_DELAY;
        return;
    case APPEALSTATE_TURN_END_DELAY:
        if (++gTasks[taskId].tCounter > 29)
        {
            gTasks[taskId].tCounter = 0;
            gTasks[taskId].tState = APPEALSTATE_START_NEXT_TURN;
        }
        return;
    case APPEALSTATE_START_NEXT_TURN:
        if (++eContest.turnNumber == CONTESTANT_COUNT)
        {
            gTasks[taskId].tState = 0;
            gTasks[taskId].data[1] = 0;
            gTasks[taskId].tMonSpriteId = 0;
            gTasks[taskId].func = Task_FinishRoundOfAppeals;
        }
        else
        {
            gTasks[taskId].tState = APPEALSTATE_START_TURN;
        }
        nullsub_18(0);
        return;
    }
}

#undef tState
#undef tMonSpriteId
#undef tCounter

void Task_EndWaitForLink(u8 taskId)
{
    eContest.waitForLink = FALSE;
    DestroyTask(taskId);
}

static void SpriteCB_MonSlideIn(struct Sprite *sprite)
{
    if (sprite->x2 != 0)
    {
        sprite->x2 -= 2;
    }
    else
    {
        if (++sprite->data[0] == 31)
        {
            sprite->data[0] = 0;
            sprite->callback = SpriteCallbackDummy;
        }
    }
}

static void SpriteCB_MonSlideOut(struct Sprite *sprite)
{
    sprite->x2 -= 6;
    if (sprite->x + sprite->x2 < -32)
    {
        sprite->callback = SpriteCallbackDummy;
        sprite->invisible = TRUE;
    }
}

static void Task_FinishRoundOfAppeals(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
    case 0:
        if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
        {
            u8 taskId2;

            eContest.waitForLink = TRUE;
            if (IsPlayerLinkLeader())
            {
                RankContestants();
                SetAttentionLevels();
            }
            taskId2 = CreateTask(Task_LinkContest_CommunicateAppealsState, 0);
            SetTaskFuncWithFollowupFunc(
                taskId2, Task_LinkContest_CommunicateAppealsState, Task_EndWaitForLink);
            ContestPrintLinkStandby();
            gTasks[taskId].data[0] = 1;
        }
        else
        {
            RankContestants();
            SetAttentionLevels();
            gTasks[taskId].data[0] = 2;
        }
        break;
    case 1:
        if (!eContest.waitForLink)
            gTasks[taskId].data[0] = 2;
        break;
    case 2:
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_ReadyUpdateHeartSliders;
        break;
    }
}

static void Task_ReadyUpdateHeartSliders(u8 taskId)
{
    ShowHideNextTurnGfx(FALSE);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 0;
    gTasks[taskId].func = Task_UpdateHeartSliders;
}

static void Task_UpdateHeartSliders(u8 taskId)
{
    switch (gTasks[taskId].data[0])
    {
    case 0:
        if (++gTasks[taskId].data[1] > 20)
        {
            AnimateSliderHearts(SLIDER_HEART_ANIM_APPEAR);
            gTasks[taskId].data[1] = 0;
            gTasks[taskId].data[0]++;
        }
        break;
    case 1:
        if (!eContest.sliderHeartsAnimating)
        {
            if (++gTasks[taskId].data[1] > 20)
            {
                gTasks[taskId].data[1] = 0;
                gTasks[taskId].data[0]++;
            }
        }
        break;
    case 2:
        UpdateHeartSliders();
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = 0;
        gTasks[taskId].func = Task_WaitForHeartSliders;
        break;
    }
}

static void Task_WaitForHeartSliders(u8 taskId)
{
    if (SlidersDoneUpdating())
        gTasks[taskId].func = Task_RestorePlttBufferUnfaded;
}

static void Task_RestorePlttBufferUnfaded(u8 taskId)
{
    DmaCopy32Defvars(3, eContestTempSave.cachedPlttBufferUnfaded, gPlttBufferUnfaded, PLTT_SIZE);
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].data[1] = 2;
    gTasks[taskId].func = Task_WaitPrintRoundResult;
}

static void Task_WaitPrintRoundResult(u8 taskId)
{
    if (++gTasks[taskId].data[0] > 2)
    {
        gTasks[taskId].data[0] = 0;
        if (--gTasks[taskId].data[1] == 0)
            gTasks[taskId].func = Task_PrintRoundResultText;
    }
}

static void Task_PrintRoundResultText(u8 taskId)
{
    u8 attention = eContestantStatus[gContestPlayerMonIndex].attentionLevel;

    ContestClearGeneralTextWindow();
    StringCopy(gStringVar1, gContestMons[gContestPlayerMonIndex].nickname);
    StringExpandPlaceholders(gStringVar4, gContestStandOutStrings[attention]);
    Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
    gTasks[taskId].func = Task_WaitPrintRoundResultText;
}

void Task_WaitPrintRoundResultText(u8 taskId)
{
    if (Contest_RunTextPrinter(&gMenuWindow) == TRUE)
    {
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_ReUpdateHeartSliders;
        ContestDebugDoPrint();
    }
}

static void Task_ReUpdateHeartSliders(u8 taskId)
{
    if (gTasks[taskId].data[0]++ > 29)
    {
        gTasks[taskId].data[0] = 0;
        UpdateHeartSliders();
        gTasks[taskId].func = Task_WaitForHeartSlidersAgain;
    }
}

static void Task_WaitForHeartSlidersAgain(u8 taskId)
{
    if (SlidersDoneUpdating())
    {
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_DropCurtainAtRoundEnd;
    }
}

static void Task_DropCurtainAtRoundEnd(u8 taskId)
{
    SetBgForCurtainDrop();
    gTasks[taskId].func = Task_StartDropCurtainAtRoundEnd;
}

void Task_UpdateContestantBoxOrder(u8 taskId)
{
    UpdateContestantBoxOrder();
    gTasks[taskId].func = Task_TryStartNextRoundOfAppeals;
}

static void Task_TryStartNextRoundOfAppeals(u8 taskId)
{
    REG_BG0CNT_BITFIELD.priority = 0;
    REG_BG2CNT_BITFIELD.priority = 0;
    if (++eContest.appealNumber == CONTEST_NUM_APPEALS)
    {
        gTasks[taskId].func = Task_EndAppeals;
    }
    else
    {
        SlideApplauseMeterIn();
        gTasks[taskId].func = Task_StartNewRoundOfAppeals;
    }
}

static void Task_StartNewRoundOfAppeals(u8 taskId)
{
    if (!eContest.applauseMeterIsMoving)
        gTasks[taskId].func = Task_DisplayAppealNumberText;
}

static void Task_EndAppeals(u8 taskId)
{
    s32 i;

    gBattle_BG0_Y = 0;
    gBattle_BG2_Y = 0;
    for (i = 0; i < CONTESTANT_COUNT; i++)
        gContestMonAppealPointTotals[i] = eContestantStatus[i].pointTotal;
    CalculateFinalScores();
    ContestClearGeneralTextWindow();
    BravoTrainerPokemonProfile_BeforeInterview1(eContestantStatus[gContestPlayerMonIndex].prevMove);
    gContestRngValue = gRngValue;
    StringExpandPlaceholders(gStringVar4, gText_AllOutOfAppealTime);
    Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
    gTasks[taskId].data[2] = 0;
    gTasks[taskId].func = Task_WaitForOutOfTimeMsg;
}

static void Task_WaitForOutOfTimeMsg(u8 taskId)
{
    if (Contest_RunTextPrinter(&gMenuWindow) == TRUE)
    {
        SetBgForCurtainDrop();
        gBattle_BG1_X = 0;
        gBattle_BG1_Y = DISPLAY_HEIGHT;
        PlaySE12WithPanning(SE_CONTEST_CURTAIN_FALL, 0);
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_DropCurtainAtAppealsEnd;
    }
}

static void Task_DropCurtainAtAppealsEnd(u8 taskId)
{
    if ((s16)(gBattle_BG1_Y -= 7) < 0)
        gBattle_BG1_Y = 0;
    if (gBattle_BG1_Y == 0)  // Why cast?
    {
        gTasks[taskId].func = Task_TryCommunicateFinalStandings;
        gTasks[taskId].data[0] = 0;
    }
}

static void Task_TryCommunicateFinalStandings(u8 taskId)
{
    if (gTasks[taskId].data[0]++ >= 50)
    {
        gTasks[taskId].data[0] = 0;
        if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
        {
            gTasks[taskId].func = Task_CommunicateFinalStandings;
        }
        else
        {
            BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
            gTasks[taskId].func = Task_ContestReturnToField;
        }
    }
}

static void Task_CommunicateFinalStandings(u8 taskId)
{
    u8 taskId2 = CreateTask(Task_LinkContest_CommunicateFinalStandings, 0);

    SetTaskFuncWithFollowupFunc(
        taskId2, Task_LinkContest_CommunicateFinalStandings, Task_EndCommunicateFinalStandings);
    gTasks[taskId].func = TaskDummy1;
    ContestPrintLinkStandby();
    SetBottomSliderHeartsInvisibility(FALSE);
}

static void Task_EndCommunicateFinalStandings(u8 taskId)
{
    DestroyTask(taskId);
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
    gTasks[eContest.mainTaskId].func = Task_ContestReturnToField;
}

static void Task_ContestReturnToField(u8 taskId)
{
    if (!gPaletteFade.active)
    {
        DestroyTask(taskId);
        gFieldCallback = FieldCB_ContestReturnToField;
        SetMainCallback2(CB2_ReturnToField);
    }
}

static void FieldCB_ContestReturnToField(void)
{
    // Why disable and re-enable again?
    UnlockPlayerFieldControls();
    ScriptContext_Enable();
}

// Expands a one-digit number in the string
void ReplaceContestDigitPlaceholder(u8 *text, s32 digit)
{
    while (1)
    {
        if (*text == EOS)
            break;
        // Find the EXT_CTRL_CODE_BEGIN, 0 sequence, and place the number there
        if (*text == EXT_CTRL_CODE_BEGIN && *(text + 1) == 0)
        {
            u8 *digitEnd;

            digitEnd = ConvertIntToDecimalStringN(text, digit, STR_CONV_MODE_LEFT_ALIGN, 1);
            *digitEnd = EOS;  // ConvertIntToDecimalStringN already does this.
            StringAppend(digitEnd, text + 2);  // Shift the rest of the string over.
            break;
        }
        text++;
    }
}

static void TryPutPlayerLast(void)
{
    if (!(gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK))
        gContestPlayerMonIndex = CONTESTANT_COUNT - 1;
}

bool8 IsPlayerLinkLeader(void)
{
    if (gContestPlayerMonIndex == gContestLinkLeaderIndex)
        return TRUE;
    else
        return FALSE;
}

void CreateContestMonFromParty(u8 partyIndex)
{
    u8 name[20];
    u16 heldItem;
    s16 cool;
    s16 beauty;
    s16 cute;
    s16 smart;
    s16 tough;

    StringCopy(name, gSaveBlock2.playerName);
    StripExtCtrlCodes(name);
    if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
    {
        u8 chr = name[5];

        name[5] = EOS;
        name[PLAYER_NAME_LENGTH] = chr;
    }
    memcpy(gContestMons[gContestPlayerMonIndex].trainerName, name, PLAYER_NAME_LENGTH + 1);
    if (gSaveBlock2.playerGender == MALE)
        gContestMons[gContestPlayerMonIndex].trainerGfxId = OBJ_EVENT_GFX_LINK_BRENDAN;
    else
        gContestMons[gContestPlayerMonIndex].trainerGfxId = OBJ_EVENT_GFX_LINK_MAY;
    gContestMons[gContestPlayerMonIndex].aiFlags = 0;
    gContestMons[gContestPlayerMonIndex].unk2C[0] = 0;
    gContestMons[gContestPlayerMonIndex].species = GetMonData(&gPlayerParty[partyIndex], MON_DATA_SPECIES);
    GetMonData(&gPlayerParty[partyIndex], MON_DATA_NICKNAME, name);
    StringGet_Nickname(name);
    if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
    {
        StripExtCtrlCodes(name);
        if (GetMonData(&gPlayerParty[partyIndex], MON_DATA_LANGUAGE) == LANGUAGE_JAPANESE)
        {
            name[5] = EOS;
            name[POKEMON_NAME_LENGTH] = EXT_CTRL_CODE_BEGIN;
        }
        else
        {
            u8 chr = name[5];

            name[5] = EOS;
            name[POKEMON_NAME_LENGTH] = chr;
        }
    }
    memcpy(gContestMons[gContestPlayerMonIndex].nickname, name, POKEMON_NAME_LENGTH + 1);
    gContestMons[gContestPlayerMonIndex].cool = GetMonData(&gPlayerParty[partyIndex], MON_DATA_COOL);
    gContestMons[gContestPlayerMonIndex].beauty = GetMonData(&gPlayerParty[partyIndex], MON_DATA_BEAUTY);
    gContestMons[gContestPlayerMonIndex].cute = GetMonData(&gPlayerParty[partyIndex], MON_DATA_CUTE);
    gContestMons[gContestPlayerMonIndex].smart = GetMonData(&gPlayerParty[partyIndex], MON_DATA_SMART);
    gContestMons[gContestPlayerMonIndex].tough = GetMonData(&gPlayerParty[partyIndex], MON_DATA_TOUGH);
    gContestMons[gContestPlayerMonIndex].sheen = GetMonData(&gPlayerParty[partyIndex], MON_DATA_SHEEN);
    gContestMons[gContestPlayerMonIndex].moves[0] = GetMonData(&gPlayerParty[partyIndex], MON_DATA_MOVE1);
    gContestMons[gContestPlayerMonIndex].moves[1] = GetMonData(&gPlayerParty[partyIndex], MON_DATA_MOVE2);
    gContestMons[gContestPlayerMonIndex].moves[2] = GetMonData(&gPlayerParty[partyIndex], MON_DATA_MOVE3);
    gContestMons[gContestPlayerMonIndex].moves[3] = GetMonData(&gPlayerParty[partyIndex], MON_DATA_MOVE4);
    gContestMons[gContestPlayerMonIndex].personality = GetMonData(&gPlayerParty[partyIndex], MON_DATA_PERSONALITY);
    gContestMons[gContestPlayerMonIndex].otId = GetMonData(&gPlayerParty[partyIndex], MON_DATA_OT_ID);

    heldItem = GetMonData(&gPlayerParty[partyIndex], MON_DATA_HELD_ITEM);
    cool   = gContestMons[gContestPlayerMonIndex].cool;
    beauty = gContestMons[gContestPlayerMonIndex].beauty;
    cute   = gContestMons[gContestPlayerMonIndex].cute;
    smart  = gContestMons[gContestPlayerMonIndex].smart;
    tough  = gContestMons[gContestPlayerMonIndex].tough;
    if      (heldItem == ITEM_RED_SCARF)
        cool += 20;
    else if (heldItem == ITEM_BLUE_SCARF)
        beauty += 20;
    else if (heldItem == ITEM_PINK_SCARF)
        cute += 20;
    else if (heldItem == ITEM_GREEN_SCARF)
        smart += 20;
    else if (heldItem == ITEM_YELLOW_SCARF)
        tough += 20;
    if (cool > MAX_CONDITION)
        cool = MAX_CONDITION;
    if (beauty > MAX_CONDITION)
        beauty = MAX_CONDITION;
    if (cute > MAX_CONDITION)
        cute = MAX_CONDITION;
    if (smart > MAX_CONDITION)
        smart = MAX_CONDITION;
    if (tough > MAX_CONDITION)
        tough = MAX_CONDITION;
    gContestMons[gContestPlayerMonIndex].cool = cool;
    gContestMons[gContestPlayerMonIndex].beauty = beauty;
    gContestMons[gContestPlayerMonIndex].cute = cute;
    gContestMons[gContestPlayerMonIndex].smart = smart;
    gContestMons[gContestPlayerMonIndex].tough = tough;
}

void SetContestants(u8 contestType, u8 rank)
{
    s32 i, j;
    u8 opponents[ARRAY_COUNT(gContestOpponents) + 1];
    u8 opponentsCount = 0;
    u8 uselessVar;

    TryPutPlayerLast();

    // Find all suitable opponents
    for (i = 0; i < (s32)ARRAY_COUNT(gContestOpponents); i++)
    {
        uselessVar = 0;
        if (rank != gContestOpponents[i].whichRank)
            continue;
        if (contestType == CONTEST_CATEGORY_COOL && gContestOpponents[i].aiPool_Cool)
            uselessVar++;
        else if (contestType == CONTEST_CATEGORY_BEAUTY && gContestOpponents[i].aiPool_Beauty)
            uselessVar++;
        else if (contestType == CONTEST_CATEGORY_CUTE && gContestOpponents[i].aiPool_Cute)
            uselessVar++;
        else if (contestType == CONTEST_CATEGORY_SMART && gContestOpponents[i].aiPool_Smart)
            uselessVar++;
        else if (contestType == CONTEST_CATEGORY_TOUGH && gContestOpponents[i].aiPool_Tough)
            uselessVar++;
        else
            continue;

        opponents[opponentsCount++] = i;
    }
    opponents[opponentsCount] = CONTESTANT_NONE;

    // Choose three random opponents from the list
    for (i = 0; i < CONTESTANT_COUNT - 1; i++)
    {
        u16 rnd = Random() % opponentsCount;
        gContestMons[i] = gContestOpponents[opponents[rnd]];
        for (j = rnd; opponents[j] != CONTESTANT_NONE; j++)
            opponents[j] = opponents[j + 1];
        opponentsCount--;
    }

    CreateContestMonFromParty(gContestMonPartyIndex);
}

u8 GetContestEntryEligibility(struct Pokemon *pkmn)
{
    u8 ribbon;
    u8 eligibility;

    if (GetMonData(pkmn, MON_DATA_IS_EGG))
        return CANT_ENTER_CONTEST_EGG;
    if (GetMonData(pkmn, MON_DATA_HP) == 0)
        return CANT_ENTER_CONTEST_FAINTED;
    switch (gSpecialVar_ContestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        ribbon = GetMonData(pkmn, MON_DATA_COOL_RIBBON);
        break;
    case CONTEST_CATEGORY_BEAUTY:
        ribbon = GetMonData(pkmn, MON_DATA_BEAUTY_RIBBON);
        break;
    case CONTEST_CATEGORY_CUTE:
        ribbon = GetMonData(pkmn, MON_DATA_CUTE_RIBBON);
        break;
    case CONTEST_CATEGORY_SMART:
        ribbon = GetMonData(pkmn, MON_DATA_SMART_RIBBON);
        break;
    case CONTEST_CATEGORY_TOUGH:
        ribbon = GetMonData(pkmn, MON_DATA_TOUGH_RIBBON);
        break;
    default:
        return CANT_ENTER_CONTEST;
    }

    // Couldn't get this to match any other way.
    // Returns 2, 1, or 0 respectively if ribbon's rank is above, equal, or below
    // the current contest rank.
    if (ribbon > gSpecialVar_ContestRank)
        eligibility = CAN_ENTER_CONTEST_HIGH_RANK;
    else if (ribbon >= gSpecialVar_ContestRank)
        eligibility = CAN_ENTER_CONTEST_EQUAL_RANK;
    else
        eligibility = CANT_ENTER_CONTEST;
    return eligibility;
}

static void DrawContestantWindowText(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        Text_FillWindowRectDefPalette(
            &gWindowTemplate_Contest_MoveDescription,
            0,
            gContestantMonNameTextCoords[gContestantTurnOrder[i]][0],
            gContestantMonNameTextCoords[gContestantTurnOrder[i]][1],
            gContestantTrainerNameTextCoords[gContestantTurnOrder[i]][0] + 5,
            gContestantTrainerNameTextCoords[gContestantTurnOrder[i]][1] + 1);
        PrintContestantTrainerName(i);
        PrintContestantMonName(i);
    }
}

static u8 *Contest_CopyStringWithColor(u8 *dest, const u8 *src, u8 color)
{
    dest = StringCopy(dest, gText_ContestantTextColorPrefix); // {HIGHLIGHT TRANSPARENT}{COLOR}$
    *dest++ = color;
    dest = StringCopy(dest, src);
    return dest;
}

static void PrintContestantTrainerName(u8 contestant)
{
    PrintContestantTrainerNameWithColor(contestant, contestant + CONTESTANT_TEXT_COLOR_START);
}

static void PrintContestantTrainerNameWithColor(u8 contestant, u8 color)
{
    u8 *str = gDisplayedStringBattle;

    str = Contest_CopyStringWithColor(str, gText_EmptyString, color);
    str[0] = EXT_CTRL_CODE_BEGIN;
    str[1] = EXT_CTRL_CODE_FONT;
    str[2] = 4;
    str += 3;

    *str++ = CHAR_SLASH;

    if ((gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK) && gLinkPlayers[contestant].language == LANGUAGE_JAPANESE)
    {
        StringCopy(str, gLinkPlayers[contestant].name);
        Text_InitWindowAtPixelPositionAndPrint(
            &gWindowTemplate_Contest_MoveDescription,
            gDisplayedStringBattle,
            592 + gContestantTurnOrder[contestant] * 22,
            251 + gContestantTrainerNameTextCoords[gContestantTurnOrder[contestant]][0] * TILE_WIDTH,
            gContestantTrainerNameTextCoords[gContestantTurnOrder[contestant]][1] * TILE_HEIGHT,
            1);
    }
    else
    {
        StringCopy(str, gContestMons[contestant].trainerName);
        Text_InitWindowAndPrintText(
            &gWindowTemplate_Contest_MoveDescription,
            gDisplayedStringBattle,
            592 + gContestantTurnOrder[contestant] * 22,
            gContestantTrainerNameTextCoords[gContestantTurnOrder[contestant]][0],
            gContestantTrainerNameTextCoords[gContestantTurnOrder[contestant]][1]);
    }
}

static void PrintContestantMonName(u8 contestant)
{
    PrintContestantMonNameWithColor(contestant, contestant + CONTESTANT_TEXT_COLOR_START);
}

static void PrintContestantMonNameWithColor(u8 contestant, u8 color)
{
    u8 *str = gDisplayedStringBattle;

    str[0] = EXT_CTRL_CODE_BEGIN;
    str[1] = EXT_CTRL_CODE_FONT;
    str[2] = 4;
    str += 3;

    str = Contest_CopyStringWithColor(str, gContestMons[contestant].nickname, color);
    *str = EOS;

    Text_InitWindowAtPixelPositionAndPrint(
        &gWindowTemplate_Contest_MoveDescription,
        gDisplayedStringBattle,
        512 + gContestantTurnOrder[contestant] * 20,
        253 + gContestantMonNameTextCoords[gContestantTurnOrder[contestant]][0] * TILE_WIDTH,
        gContestantMonNameTextCoords[gContestantTurnOrder[contestant]][1] * TILE_HEIGHT,
        1);
}

u16 CalculateContestantRound1Points(u8 who, u8 contestCategory)
{
    u8 statMain;
    u8 statSub1;
    u8 statSub2;

    switch (contestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        statMain = gContestMons[who].cool;
        statSub1 = gContestMons[who].tough;
        statSub2 = gContestMons[who].beauty;
        break;
    case CONTEST_CATEGORY_BEAUTY:
        statMain = gContestMons[who].beauty;
        statSub1 = gContestMons[who].cool;
        statSub2 = gContestMons[who].cute;
        break;
    case CONTEST_CATEGORY_CUTE:
        statMain = gContestMons[who].cute;
        statSub1 = gContestMons[who].beauty;
        statSub2 = gContestMons[who].smart;
        break;
    case CONTEST_CATEGORY_SMART:
        statMain = gContestMons[who].smart;
        statSub1 = gContestMons[who].cute;
        statSub2 = gContestMons[who].tough;
        break;
    case CONTEST_CATEGORY_TOUGH:
    default:
        statMain = gContestMons[who].tough;
        statSub1 = gContestMons[who].smart;
        statSub2 = gContestMons[who].cool;
        break;
    }
    return statMain + (statSub1 + statSub2 + gContestMons[who].sheen) / 2;
}

void CalculateRound1Points(u8 contestCategory)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        gContestMonRound1Points[i] = CalculateContestantRound1Points(i, contestCategory);
}

u8 CreateJudgeSprite(void)
{
    u8 spriteId;

    LoadCompressedSpriteSheet(&sSpriteSheet_Judge);
    LoadCompressedPalette(gContest2Pal, OBJ_PLTT_ID(1), PLTT_SIZE_4BPP);
    spriteId = CreateSprite(&sSpriteTemplate_Judge, 112, 36, 30);
    gSprites[spriteId].oam.paletteNum = 1;
    gSprites[spriteId].callback = SpriteCallbackDummy;
    return spriteId;
}

u8 CreateJudgeSpeechBubbleSprite(void)
{
    u8 spriteId;

    LoadCompressedSpriteSheet(&sSpriteSheet_JudgeSymbols);
    LoadCompressedSpritePalette(&sSpritePalette_JudgeSymbols);
    spriteId = CreateSprite(&sSpriteTemplate_JudgeSpeechBubble, 96, 10, 29);
    gSprites[spriteId].invisible = TRUE;
    gSprites[spriteId].data[0] = gSprites[spriteId].oam.tileNum;
    return spriteId;
}

UNUSED
u8 CreateUnusedContestantFrontSprite(void)
{
    u16 species = gContestMons[gContestPlayerMonIndex].species;
    u8 spriteId;

    DecompressPicFromTable_2(
        &gMonFrontPicTable[species],
        gMonFrontPicCoords[species].size,
        gMonFrontPicCoords[species].y_offset,
        (void *)EWRAM,
        gMonSpriteGfx_Sprite_ptr[1],
        species);
    LoadCompressedPalette(gMonPaletteTable[species].data, OBJ_PLTT_ID(1), PLTT_SIZE_4BPP);
    SetMultiuseSpriteTemplateToPokemon(gContestMons[gContestPlayerMonIndex].species, B_POSITION_OPPONENT_LEFT);
    spriteId = CreateSprite(
        &gMultiuseSpriteTemplate,
        112, 80 + (8 - gMonFrontPicCoords[gContestMons[gContestPlayerMonIndex].species].size) * 4,
        30);
    gSprites[spriteId].oam.paletteNum = 1;
    gSprites[spriteId].callback = SpriteCallbackDummy;
    gSprites[spriteId].affineAnims = gAffineAnims_BattleSpriteContest;
    StartSpriteAffineAnim(&gSprites[spriteId], BATTLER_AFFINE_NORMAL);
    return spriteId;
}

u8 CreateContestantSprite(u16 species, u32 otId, u32 personality)
{
    const u32 *lzPaletteData;
    u8 spriteId;

    species = SanitizeSpecies(species);
    HandleLoadSpecialPokePic(
        &gMonBackPicTable[species],
        gMonBackPicCoords[species].size,
        gMonBackPicCoords[species].y_offset,
        (void *)EWRAM,
        gMonSpriteGfx_Sprite_ptr[0],
        species,
        personality);
    lzPaletteData = GetMonSpritePalFromSpeciesAndPersonality(species, otId, personality);
    LoadCompressedPalette(lzPaletteData, OBJ_PLTT_ID(2), PLTT_SIZE_4BPP);
    SetMultiuseSpriteTemplateToPokemon(species, B_POSITION_PLAYER_LEFT);
    spriteId = CreateSprite(&gMultiuseSpriteTemplate, 112, GetBattlerSpriteFinal_Y(B_BATTLER_2, species, FALSE), 30);
    gSprites[spriteId].oam.paletteNum = 2;
    gSprites[spriteId].oam.priority = 2;
    gSprites[spriteId].subpriority = GetBattlerSpriteSubpriority(B_BATTLER_2);
    gSprites[spriteId].callback = SpriteCallbackDummy;
    gSprites[spriteId].data[0] = gSprites[spriteId].oam.paletteNum;
    gSprites[spriteId].data[2] = species;
    if (IsSpeciesNotUnown(species))
        gSprites[spriteId].affineAnims = gAffineAnims_BattleSpriteContest;
    else
        gSprites[spriteId].affineAnims = gAffineAnims_BattleSpriteOpponentSide;
    StartSpriteAffineAnim(&gSprites[spriteId], BATTLER_AFFINE_NORMAL);
    return spriteId;
}

bool8 IsSpeciesNotUnown(u16 species)
{
    if (species == SPECIES_UNOWN)
        return FALSE;
    else
        return TRUE;
}

// The contestant info windows and general-purpose text box are drawn on one half, while
// the moves and move description windows are drawn on another screen. Only the first 32 * 20
// tiles are actually drawn on screen.
void SwapMoveDescAndContestTilemaps(void)
{
    CopyContestTilemapToOffscreenRows(BG_SCREEN_ADDR(24));
    CopyContestTilemapToOffscreenRows(BG_SCREEN_ADDR(28));
}

void CopyContestTilemapToOffscreenRows(void *tilemap)
{
    DmaCopy16Defvars(3, tilemap, (u8 *)tilemap + 0x500, 0x280);
}

static u16 GetMoveEffectSymbolTileOffset(u16 move, u8 contestant)
{
    u16 offset;

    switch (gContestEffects[gContestMoves[move].effect].effectType)
    {
    case CONTEST_EFFECT_TYPE_APPEAL:
    case CONTEST_EFFECT_TYPE_AVOID_STARTLE:
    case CONTEST_EFFECT_TYPE_UNKNOWN:
        offset = 0x9082;
        break;
    case CONTEST_EFFECT_TYPE_STARTLE_MON:
    case CONTEST_EFFECT_TYPE_STARTLE_MONS:
        offset = 0x9088;
        break;
    default:
        offset = 0x9086;
        break;
    }
    offset += 0x9000 + (contestant << 12);
    return offset;
}

void PrintContestMoveDescription(u16 move)
{
    u8 category;
    u16 categoryTile;
    s32 i;
    u8 numHearts;

    Text_FillWindowRectDefPalette(&gWindowTemplate_Contest_MoveDescription, 0, 11, 31, 16, 34);

    category = gContestMoves[move].contestCategory;
    if      (category == CONTEST_CATEGORY_COOL)
        categoryTile = 0x4040;
    else if (category == CONTEST_CATEGORY_BEAUTY)
        categoryTile = 0x4045;
    else if (category == CONTEST_CATEGORY_CUTE)
        categoryTile = 0x404A;
    else if (category == CONTEST_CATEGORY_SMART)
        categoryTile = 0x406A;
    else
        categoryTile = 0x408A;

    for (i = 0; i < 5; i++)
    {
        *(u16 *)(VRAM + 0xC7D6 + i * 2) = categoryTile;
        *(u16 *)(VRAM + 0xC816 + i * 2) = categoryTile + 16;
        categoryTile++;
    }

    if (gContestEffects[gContestMoves[move].effect].appeal == 0xFF)
        numHearts = 0;
    else
        numHearts = gContestEffects[gContestMoves[move].effect].appeal / 10;
    if (numHearts > MAX_CONTEST_MOVE_HEARTS)
        numHearts = MAX_CONTEST_MOVE_HEARTS;
    for (i = 0; i < MAX_CONTEST_MOVE_HEARTS; i++)
    {
        if (i < numHearts) // Filled hearts
            *(u16 *)(VRAM + 0xC7EA + i * 2) = TILE_FILLED_APPEAL_HEART;
        else               // Empty hearts
            *(u16 *)(VRAM + 0xC7EA + i * 2) = TILE_EMPTY_APPEAL_HEART;
    }

    if (gContestEffects[gContestMoves[move].effect].jam == 0xFF)
        numHearts = 0;
    else
        numHearts = gContestEffects[gContestMoves[move].effect].jam / 10;
    if (numHearts > MAX_CONTEST_MOVE_HEARTS)
        numHearts = MAX_CONTEST_MOVE_HEARTS;
    for (i = 0; i < MAX_CONTEST_MOVE_HEARTS; i++)
    {
        if (i < numHearts) // Filled hearts
            *(u16 *)(VRAM + 0xC82A + i * 2) = TILE_FILLED_JAM_HEART;
        else               // Empty hearts
            *(u16 *)(VRAM + 0xC82A + i * 2) = TILE_EMPTY_JAM_HEART;
    }

    Text_InitWindowAndPrintText(&gWindowTemplate_Contest_MoveDescription, gContestEffectDescriptionPointers[gContestMoves[move].effect], 868, 11, 35);
    Text_InitWindowAndPrintText(&gWindowTemplate_Contest_MoveDescription, sText_Slash, 866, 16, 31);
}

void Contest_ClearMoveDescriptionBox(void)
{
    Text_FillWindowRectDefPalette(&gWindowTemplate_Contest_MoveDescription, 0, 11, 35, 28, 40);
}

UNUSED
static void DrawMoveEffectSymbol(u16 move, u8 contestant)
{
    u8 contestantOffset = gContestantTurnOrder[contestant] * 5 + 2;

    if (!Contest_IsMonsTurnDisabled(contestant) && move != MOVE_NONE)
    {
        u16 tile = GetMoveEffectSymbolTileOffset(move, contestant);

        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64) = tile;
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64 + 2) = tile + 1;

        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64) = tile + 16;
        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64 + 2) = tile + 17;

    }
    else
    {
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64) = 0;
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64 + 2) = 0;

        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64) = 0;
        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64 + 2) = 0;
    }
}

UNUSED
static void UNUSED DrawMoveEffectSymbols(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        DrawMoveEffectSymbol(eContestantStatus[i].currMove, i);
}

static u16 GetStarTileOffset(u8 unused)
{
    return 0x2034;
}

bool8 UpdateConditionStars(u8 contestantIdx, bool8 resetMod)
{
    u8 contestantOffset;
    u16 starTile;
    s32 starIndex;

    if (eContestantStatus[contestantIdx].conditionMod == CONDITION_NO_CHANGE)
        return FALSE;
    contestantOffset = gContestantTurnOrder[contestantIdx] * 5 + 2;
    if (eContestantStatus[contestantIdx].conditionMod == CONDITION_GAIN)
    {
        starTile = GetStarTileOffset(contestantIdx);
        starIndex = 0;
        while (eContestantStatus[contestantIdx].condition / 10 > starIndex)
        {
            *(u16 *)(VRAM + 0xC026 + (contestantOffset + starIndex) * 64) = starTile;
            starIndex++;
        }
        if (resetMod != FALSE)
        {
            PlaySE(SE_EXP_MAX);
            eContestantStatus[contestantIdx].conditionMod = CONDITION_NO_CHANGE;
        }
    }
    else // CONDITION_LOSE
    {
        starTile = 0;
        starIndex = 3;
        while (eContestantStatus[contestantIdx].condition / 10 < starIndex)
        {
            *(u16 *)(VRAM + 0xBFE6 + (contestantOffset + starIndex) * 64) = starTile;
            starIndex--;
        }
        if (resetMod != FALSE)
        {
            PlaySE(SE_CONTEST_CONDITION_LOSE);
            eContestantStatus[contestantIdx].conditionMod = CONDITION_NO_CHANGE;
        }
    }
    return TRUE;
}

static void DrawConditionStars(void)
{
    s32 i;
    s32 starIndex;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 contestantOffset = gContestantTurnOrder[i] * 5 + 2;
        u16 starOffset = GetStarTileOffset(i);

        starIndex = 0;
        while (starIndex < eContestantStatus[i].condition / 10)
        {
            *(u16 *)(VRAM + 0xC026 + (contestantOffset + starIndex) * 64) = starOffset;
            starIndex++;
        }
        starOffset = 0;
        while (starIndex < 3)
        {
            *(u16 *)(VRAM + 0xC026 + (contestantOffset + starIndex) * 64) = starOffset;
            starIndex++;
        }
    }
}

static u16 GetStatusSymbolTileOffset(u8 unused, u8 status)
{
    u16 offset = 0;

    switch (status)
    {
    case STAT_SYMBOL_CIRCLE: // For resistant
        offset = 0x80;
        break;
    case STAT_SYMBOL_WAVE: // For nervous
        offset = 0x84;
        break;
    case STAT_SYMBOL_X: // For turn skipped
        offset = 0x86;
        break;
    case STAT_SYMBOL_SWIRL: // For jammed/unnerved
        offset = 0x88;
        break;
    case STAT_SYMBOL_SQUARE: // Never used
        offset = 0x82;
        break;
    }
    offset += 0x9000;
    return offset;
}

bool8 DrawStatusSymbol(u8 contestant)
{
    bool8 statused = TRUE;
    u16 symbolOffset = 0;
    u8 contestantOffset = gContestantTurnOrder[contestant] * 5 + 2;

    if (eContestantStatus[contestant].resistant != 0 || eContestantStatus[contestant].immune != 0 || eContestantStatus[contestant].jamSafetyCount != 0 || eContestantStatus[contestant].jamReduction != 0)
        symbolOffset = GetStatusSymbolTileOffset(contestant, STAT_SYMBOL_CIRCLE);
    else if (eContestantStatus[contestant].nervous)
        symbolOffset = GetStatusSymbolTileOffset(contestant, STAT_SYMBOL_WAVE);
    else if (eContestantStatus[contestant].numTurnsSkipped != 0 || eContestantStatus[contestant].noMoreTurns)
        symbolOffset = GetStatusSymbolTileOffset(contestant, STAT_SYMBOL_X);
    else
        statused = FALSE;
    if (statused)
    {
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64) = symbolOffset;
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64 + 2) = symbolOffset + 1;
        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64) = symbolOffset + 16;
        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64 + 2) = symbolOffset + 17;
    }
    else
    {
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64) = 0;
        *(u16 *)(VRAM + 0xC028 + contestantOffset * 64 + 2) = 0;
        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64) = 0;
        *(u16 *)(VRAM + 0xC068 + contestantOffset * 64 + 2) = 0;
    }
    return statused;
}

void DrawStatusSymbols(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        DrawStatusSymbol(i);
}

void ContestClearGeneralTextWindow(void)
{
    Text_FillWindowRectDefPalette(&gWindowTemplate_Contest_MoveDescription, 0, 1, 15, 17, 18);
}

u16 GetChosenMove(u8 contestant)
{
    if (Contest_IsMonsTurnDisabled(contestant))
        return MOVE_NONE;
    if (contestant == gContestPlayerMonIndex)
    {
        return gContestMons[contestant].moves[eContest.playerMoveChoice];
    }
    else
    {
        u8 moveChoice;

        ContestAI_ResetAI(contestant);
        moveChoice = ContestAI_GetActionToUse();
        return gContestMons[contestant].moves[moveChoice];
    }
}

void GetAllChosenMoves(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        eContestantStatus[i].currMove = GetChosenMove(i);
}

UNUSED
void PrintUnusedContestantMoveText(u8 contestant, u8 useFixedColor)
{
    u8 color;

    if (useFixedColor == 0)
        color = contestant + CONTESTANT_TEXT_COLOR_START;
    else
        color = 14;
    if (eContestantStatus[contestant].currMove == MOVE_NONE)
        Contest_CopyStringWithColor(gDisplayedStringBattle, gTest_MissedTurn, color);
    else
        Contest_CopyStringWithColor(
            gDisplayedStringBattle, gMoveNames[eContestantStatus[contestant].currMove], color);
    ClearUnusedContestantMoveText(contestant);
    Text_InitWindowAndPrintText(
        &gWindowTemplate_Contest_MoveDescription,
        gDisplayedStringBattle,
        696 + contestant * 20,
        gUnknown_083CA318[contestant][0],
        gUnknown_083CA318[contestant][1]);
}

UNUSED
void PrintUnusedContestantMoveTexts(u8 useFixedColor)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        PrintUnusedContestantMoveText(i, useFixedColor);
}

UNUSED
void ClearUnusedContestantMoveText(u8 contestant)
{
    Text_FillWindowRectDefPalette(
        &gWindowTemplate_Contest_MoveDescription,
        0,
        gUnknown_083CA318[contestant][0],
        gUnknown_083CA318[contestant][1],
        gUnknown_083CA318[contestant][0] + 7,
        gUnknown_083CA318[contestant][1] + 1);
}

UNUSED
void ClearUnusedContestantMoveTexts(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        ClearUnusedContestantMoveText(i);
}

void RankContestants(void)
{
    u8 i;
    u8 j;
    s16 arr[CONTESTANT_COUNT];

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        eContestantStatus[i].pointTotal += eContestantStatus[i].appeal;
        arr[i] = eContestantStatus[i].pointTotal;
    }

    // Sort the point totals using bubble-sort.
    for (i = 0; i < CONTESTANT_COUNT - 1; i++)
    {
        for (j = CONTESTANT_COUNT - 1; j > i; j--)
        {
            if (arr[j - 1] < arr[j])
            {
                u16 temp = arr[j];

                arr[j] = arr[j - 1];
                arr[j - 1] = temp;
            }
        }
    }

    // For each contestant, find the best rank with their point total.
    // Normally, each point total is different, and this will output the
    // rankings as expected. However, if two pokemon are tied, then they
    // both get the best rank for that point total.
    //
    // For example if the point totals are [100, 80, 80, 50], the ranks will
    // be [1, 2, 2, 4]. The pokemon with a point total of 80 stop looking
    // when they see the first 80 in the array, so they both share the '2'
    // rank.
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        for (j = 0; j < CONTESTANT_COUNT; j++)
        {
            if (eContestantStatus[i].pointTotal == arr[j])
            {
                eContestantStatus[i].ranking = j;
                break;
            }
        }
    }
    SortContestants(TRUE);
    ApplyNextTurnOrder();
}

void SetAttentionLevels(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 attentionLevel;

        if (eContestantStatus[i].currMove == MOVE_NONE)
            attentionLevel = 5;
        else if (eContestantStatus[i].appeal <= 0)
            attentionLevel = 0;
        else if (eContestantStatus[i].appeal < 30)
            attentionLevel = 1;
        else if (eContestantStatus[i].appeal < 60)
            attentionLevel = 2;
        else if (eContestantStatus[i].appeal < 80)
            attentionLevel = 3;
        else
            attentionLevel = 4;

        eContestantStatus[i].attentionLevel = attentionLevel;
    }
}

static bool8 ContestantCanUseTurn(u8 contestant)
{
    if (eContestantStatus[contestant].numTurnsSkipped != 0 || eContestantStatus[contestant].noMoreTurns)
        return FALSE;
    else
        return TRUE;
}

static void SetContestantStatusesForNextRound(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        // This is bitfield hell...
        eContestantStatus[i].appeal = 0;
        eContestantStatus[i].baseAppeal = 0;
        eContestantStatus[i].jamSafetyCount = 0;
        if (eContestantStatus[i].numTurnsSkipped > 0)
            eContestantStatus[i].numTurnsSkipped--;
        eContestantStatus[i].jam = 0;
        eContestantStatus[i].resistant = FALSE;
        eContestantStatus[i].jamReduction = 0;
        eContestantStatus[i].immune = FALSE;
        eContestantStatus[i].moreEasilyStartled = FALSE;
        eContestantStatus[i].usedRepeatableMove = FALSE;
        eContestantStatus[i].nervous = FALSE;
        eContestantStatus[i].effectStringId = CONTEST_STRING_NONE;
        eContestantStatus[i].effectStringId2 = CONTEST_STRING_NONE;
        eContestantStatus[i].conditionMod = CONDITION_NO_CHANGE;
        eContestantStatus[i].repeatedPrevMove = eContestantStatus[i].repeatedMove;
        eContestantStatus[i].repeatedMove = FALSE;
        eContestantStatus[i].turnOrderModAction = 0;
        eContestantStatus[i].appealTripleCondition = FALSE;
        if (eContestantStatus[i].turnSkipped)
        {
            eContestantStatus[i].numTurnsSkipped = 1;
            eContestantStatus[i].turnSkipped = FALSE;
        }
        if (eContestantStatus[i].exploded)
        {
            eContestantStatus[i].noMoreTurns = TRUE;
            eContestantStatus[i].exploded = FALSE;
        }
        eContestantStatus[i].overrideCategoryExcitementMod = FALSE;
    }
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        eContestantStatus[i].prevMove = eContestantStatus[i].currMove;
        eContest.moveHistory[eContest.appealNumber][i] = eContestantStatus[i].prevMove;
        eContest.excitementHistory[eContest.appealNumber][i] = Contest_GetMoveExcitement(eContestantStatus[i].currMove);
        eContestantStatus[i].currMove = MOVE_NONE;
    }
    eContestExcitement.frozen = FALSE;
}

bool8 Contest_IsMonsTurnDisabled(u8 contestant)
{
    if (eContestantStatus[contestant].numTurnsSkipped != 0 || eContestantStatus[contestant].noMoreTurns)
        return TRUE;
    else
        return FALSE;
}

UNUSED
bool8 unref_sub_80AF5D0(u8 a, u8 b)
{
    u8 i;

    if (a != gContestPlayerMonIndex)
        return TRUE;
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (b == 3)
        {
            eContest.unk1920A_0 = 1;
            return TRUE;
        }
        if (b == 4)
        {
            eContest.unk1920A_1 = 1;
            return TRUE;
        }
        if (eContest.unk19206[i] == b)
            return TRUE;
        if (eContest.unk19206[i] == 0xFF)
        {
            eContest.unk19206[i] = b;
            return TRUE;
        }
    }
    return FALSE;
}

static void CalculateTotalPointsForContestant(u8 contestant)
{
    gContestMonRound2Points[contestant] = GetContestantRound2Points(contestant);
    gContestMonTotalPoints[contestant] = gContestMonRound1Points[contestant] + gContestMonRound2Points[contestant];
}

void CalculateFinalScores(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        CalculateTotalPointsForContestant(i);
    DetermineFinalStandings();
}

static s16 GetContestantRound2Points(u8 contestant)
{
    return gContestMonAppealPointTotals[contestant] * 2;
}

static void DetermineFinalStandings(void)
{
    u16 randomOrdering[CONTESTANT_COUNT] = {0};
    struct ContestFinalStandings standings[CONTESTANT_COUNT];
    s32 i;

    // Seed random order in case of ties
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        s32 j;
        randomOrdering[i] = Random();
        for (j = 0; j < i; j++)
        {
            if (randomOrdering[i] == randomOrdering[j])
            {
                i--;
                break;
            }
        }
    }

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        standings[i].totalPoints = gContestMonTotalPoints[i];
        standings[i].round1Points = gContestMonRound1Points[i];
        standings[i].random = randomOrdering[i];
        standings[i].contestant = i;
    }

    // Rank contestants
    for (i = 0; i < CONTESTANT_COUNT - 1; i++)
    {
        s32 j;
        for (j = CONTESTANT_COUNT - 1; j > i; j--)
        {
            if (DidContestantPlaceHigher(j - 1, j, standings))
            {
                // Swap contestants in array
                struct ContestFinalStandings temp;

                temp.totalPoints = standings[j - 1].totalPoints;
                temp.round1Points = standings[j - 1].round1Points;
                temp.random = standings[j - 1].random;
                temp.contestant = standings[j - 1].contestant;

                standings[j - 1].totalPoints = standings[j].totalPoints;
                standings[j - 1].round1Points = standings[j].round1Points;
                standings[j - 1].random = standings[j].random;
                standings[j - 1].contestant = standings[j].contestant;

                standings[j].totalPoints = temp.totalPoints;
                standings[j].round1Points = temp.round1Points;
                standings[j].random = temp.random;
                standings[j].contestant = temp.contestant;
            }
        }
    }

    // Assign placements. i is the placing (0 is 1st, 1 is 2nd...)
    for (i = 0; i < CONTESTANT_COUNT; i++)
        gContestFinalStandings[standings[i].contestant] = i;
}

static bool8 DidContestantPlaceHigher(s32 a, s32 b, struct ContestFinalStandings *standings)
{
    bool8 retVal;

    if      (standings[a].totalPoints < standings[b].totalPoints)
        retVal = TRUE;
    else if (standings[a].totalPoints > standings[b].totalPoints)
        retVal = FALSE;
    else if (standings[a].round1Points < standings[b].round1Points)
        retVal = TRUE;
    else if (standings[a].round1Points > standings[b].round1Points)
        retVal = FALSE;
    else if (standings[a].random < standings[b].random)
        retVal = TRUE;
    else
        retVal = FALSE;
    return retVal;
}

void ContestPrintLinkStandby(void)
{
    gBattle_BG0_Y = 0;
    gBattle_BG2_Y = 0;
    ContestClearGeneralTextWindow();
    Text_InitWindowAndPrintText(&gMenuWindow, gText_LinkStandby4, 776, 1, 15);
}

#define tUnusedHeartCount      data[0]
#define tUnusedHeartDelta      data[1]
#define tUnusedHeartTile       data[2]
#define tUnusedHeartContestant data[3]
#define tUnusedHeartDelay      data[10]

UNUSED
u8 UpdateUnusedAppealHearts(s16 appealStart, s16 appealDelta, u8 tileOffset, u8 contestant)
{
    u8 taskId;
    u8 heartsStart;
    s8 heartsDelta;
    u16 baseTileEntry;

    eContestGfxState[contestant].updatingAppealHearts = TRUE;
    taskId = CreateTask(Task_UpdateUnusedAppealHearts, 20);
    heartsStart = GetNumHeartsFromAppealPoints(appealStart);
    heartsDelta = GetNumHeartsFromAppealPoints(appealStart + appealDelta) - heartsStart;
    baseTileEntry = GetAppealHeartTileOffset(contestant);
    gTasks[taskId].tUnusedHeartCount = heartsStart;
    gTasks[taskId].tUnusedHeartDelta = heartsDelta;
    gTasks[taskId].tUnusedHeartTile = baseTileEntry + tileOffset;
    gTasks[taskId].tUnusedHeartContestant = contestant;
    if (appealDelta < 0)
        nullsub_19(contestant);
    return taskId;
}

UNUSED
void Task_UpdateUnusedAppealHearts(u8 taskId)
{
    u8 contestant = gTasks[taskId].tUnusedHeartContestant;

    if (gTasks[taskId].tUnusedHeartDelta == 0)
    {
        nullsub_19(contestant);
        DestroyTask(taskId);
        eContestGfxState[contestant].updatingAppealHearts = FALSE;
    }
    else if (++gTasks[taskId].tUnusedHeartDelay > 29)
    {
        u8 numHearts;

        gTasks[taskId].tUnusedHeartDelay = 0;
        if (gTasks[taskId].tUnusedHeartDelta < 0)
        {
            numHearts = gTasks[taskId].tUnusedHeartCount--;
            gTasks[taskId].tUnusedHeartDelta++;
            PlaySE(SE_BOO);
        }
        else
        {
            numHearts = ++gTasks[taskId].tUnusedHeartCount;
            gTasks[taskId].tUnusedHeartDelta--;
            PlaySE(SE_PIN);
        }
        if ((u16)gTasks[taskId].tUnusedHeartTile != 0xFFFF)
        {
            RequestSpriteCopy(
                &gTasks[taskId].tUnusedHeartTile,
                (void *)(VRAM + 0xC000 + (147 + numHearts + contestant * 160) * 2),
                2);
        }
        else
        {
            u8 i;

            for (i = 0; i < 3; i++)
            {
                if (gTasks[taskId].data[i + 4] < 0)
                {
                    RequestSpriteCopy(
                        &gTasks[taskId].data[i + 7],
                        (void *)(VRAM + 0xC000 + (147 + numHearts + contestant * 160) * 2),
                        2);
                    gTasks[taskId].data[i + 4]++;
                    break;
                }
            }
        }
    }
}

#undef tUnusedHeartCount
#undef tUnusedHeartDelta
#undef tUnusedHeartTile
#undef tUnusedHeartContestant
#undef tUnusedHeartDelay

void FillContestantWindowBgs(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        DmaClear16(3, (void *)(VRAM + 0xC000 + (86 + i * 160) * 2), 16);
        DmaClear16(3, (void *)(VRAM + 0xC000 + (118 + i * 160) * 2), 16);
    }
}

UNUSED
void DrawUnusedAppealHearts(s16 appeal, u8 contestant)
{
    u8 numHearts = GetNumHeartsFromAppealPoints(appeal);
    u16 heartTile;
    u8 i;
    u16 tiles[9];

    if (contestant == 0)
        heartTile = 0x50A2;
    else if (contestant == 1)
        heartTile = 0x60A2;
    else if (contestant == 2)
        heartTile = 0x70A2;
    else
        heartTile = 0x80A2;

    for (i = 0; i < 9; i++)
    {
        if (i < numHearts)
            tiles[i] = heartTile;
        else
            tiles[i] = 0;
    }

    DmaCopy16Defvars(3, tiles, (void *)(VRAM + 0xC000 + (148 + contestant * 160) * 2), sizeof(tiles));
}

static u16 GetAppealHeartTileOffset(u8 contestant)
{
    u16 offset;

    if (contestant == 0)
        offset = 0x5011;
    else if (contestant == 1)
        offset = 0x6011;
    else if (contestant == 2)
        offset = 0x7011;
    else
        offset = 0x8011;
    return offset + 1;
}

static s8 GetNumHeartsFromAppealPoints(s16 appeal)
{
    s8 hearts = appeal / 10;

    if (hearts > 16)
        hearts = 16;
    else if (hearts < -16)
        hearts = -16;
    return hearts;
}

#define tNumHearts   data[0]
#define tHeartsDelta data[1]
#define tHeartsSign  data[2]
#define tContestant  data[3]
#define tDelayTimer  data[10]

u8 UpdateAppealHearts(s16 startAppeal, s16 appealDelta, u8 contestant)
{
    u8 taskId;
    s8 startHearts;
    s8 heartsDelta;

    eContestGfxState[contestant].updatingAppealHearts = TRUE;
    taskId = CreateTask(Task_UpdateAppealHearts, 20);
    startHearts = GetNumHeartsFromAppealPoints(startAppeal);
    heartsDelta = GetNumHeartsFromAppealPoints(startAppeal + appealDelta) - startHearts;
    GetAppealHeartTileOffset(contestant);  // unused return value
    gTasks[taskId].tNumHearts = abs(startHearts);
    gTasks[taskId].tHeartsDelta = heartsDelta;
    if (startHearts > 0 || (startHearts == 0 && heartsDelta > 0))
        gTasks[taskId].tHeartsSign = 1;
    else
        gTasks[taskId].tHeartsSign = -1;
    gTasks[taskId].tContestant = contestant;
    if (appealDelta < 0)
        nullsub_19(contestant);
    return taskId;
}

static void Task_UpdateAppealHearts(u8 taskId)
{
    u8 contestant = gTasks[taskId].tContestant;
    s16 startHearts = gTasks[taskId].tNumHearts;
    s16 heartsDelta = gTasks[taskId].tHeartsDelta;

    if (++gTasks[taskId].tDelayTimer > 14)
    {
        u16 heartOffset;
        u8 newNumHearts;
        u8 pitchMod;

        gTasks[taskId].tDelayTimer = 0;
        if (gTasks[taskId].tHeartsDelta == 0)
        {
            nullsub_19(contestant);
            DestroyTask(taskId);
            eContestGfxState[contestant].updatingAppealHearts = FALSE;
            return;
        }
        else if (startHearts == 0)
        {
            if (heartsDelta < 0)
            {
                heartOffset = GetAppealHeartTileOffset(contestant) + 2;
                gTasks[taskId].tHeartsDelta++;
            }
            else
            {
                heartOffset = GetAppealHeartTileOffset(contestant);
                gTasks[taskId].tHeartsDelta--;
            }
            newNumHearts = gTasks[taskId].tNumHearts++;
        }
        else
        {
            if (gTasks[taskId].tHeartsSign < 0)
            {
                if (heartsDelta < 0)
                {
                    newNumHearts = gTasks[taskId].tNumHearts++;
                    gTasks[taskId].tHeartsDelta++;
                    heartOffset = GetAppealHeartTileOffset(contestant) + 2;
                }
                else
                {
                    newNumHearts = --gTasks[taskId].tNumHearts;
                    heartOffset = 0;
                    gTasks[taskId].tHeartsDelta--;
                }
            }
            else
            {
                if (heartsDelta < 0)
                {
                    newNumHearts = --gTasks[taskId].tNumHearts;
                    heartOffset = 0;
                    gTasks[taskId].tHeartsDelta++;
                }
                else
                {
                    newNumHearts = gTasks[taskId].tNumHearts++;
                    gTasks[taskId].tHeartsDelta--;
                    heartOffset = GetAppealHeartTileOffset(contestant);
                }
            }
        }
        pitchMod = newNumHearts;
        if (newNumHearts >= 8)
            newNumHearts += 32 - 8; // jump to second line
        // Seriously, a 2-byte CpuFill? Why?
        CpuFill16(heartOffset, (void *)(VRAM + 0xC000 + (0x56 + newNumHearts + gContestantTurnOrder[contestant] * 160) * 2), 2);
        if (heartsDelta > 0) // Appeal
        {
            PlaySE(SE_CONTEST_HEART);
            m4aMPlayImmInit(&gMPlayInfo_SE1);
            m4aMPlayPitchControl(&gMPlayInfo_SE1, TRACKS_ALL, pitchMod * 256);
        }
        else // Jam
        {
            PlaySE(SE_BOO);
        }
        if (newNumHearts == 0 && heartOffset == 0)
            gTasks[taskId].tHeartsSign = -gTasks[taskId].tHeartsSign;
    }
}

#undef tNumHearts
#undef tHeartsDelta
#undef tHeartsSign
#undef tContestant
#undef tDelayTimer

void CreateSliderHeartSprites(void)
{
    s32 i;

    LoadSpriteSheet(&sSpriteSheet_SliderHeart);
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 y = sSliderHeartYPositions[gContestantTurnOrder[i]];

        eContestGfxState[i].sliderHeartSpriteId = CreateSprite(&sSpriteTemplate_SliderHeart, 180, y, 1);
    }
}

#define sContestant data[0]
#define sTargetX    data[1]
#define sMoveX      data[2]

static void UpdateHeartSlider(u8 contestant)
{
    u8 spriteId;
    s16 slideTarget;

    eContestGfxState[contestant].sliderUpdating = TRUE;
    spriteId = eContestGfxState[contestant].sliderHeartSpriteId;
    slideTarget = eContestantStatus[contestant].pointTotal / 10 * 2;
    if (slideTarget > 56)
        slideTarget = 56;
    else if (slideTarget < 0)
        slideTarget = 0;
    gSprites[spriteId].invisible = FALSE;
    gSprites[spriteId].sContestant = contestant;
    gSprites[spriteId].sTargetX = slideTarget;
    if (gSprites[spriteId].sTargetX > gSprites[spriteId].x2)
        gSprites[spriteId].sMoveX = 1;
    else
        gSprites[spriteId].sMoveX = -1;
    gSprites[spriteId].callback = SpriteCB_UpdateHeartSlider;
}

void UpdateHeartSliders(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        UpdateHeartSlider(i);
}

bool8 SlidersDoneUpdating(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (eContestGfxState[i].sliderUpdating)
            break;
    }
    if (i == CONTESTANT_COUNT)
        return TRUE;
    else
        return FALSE;
}

static void SpriteCB_UpdateHeartSlider(struct Sprite *sprite)
{
    if (sprite->x2 == sprite->sTargetX)
    {
        eContestGfxState[sprite->sContestant].sliderUpdating = FALSE;
        sprite->callback = SpriteCallbackDummy;
    }
    else
    {
        sprite->x2 += sprite->sMoveX;
    }
}

#undef sContestant
#undef sTargetX
#undef sMoveX

static void UpdateSliderHeartSpriteYPositions(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        gSprites[eContestGfxState[i].sliderHeartSpriteId].y = sSliderHeartYPositions[gContestantTurnOrder[i]];
}

void SetBottomSliderHeartsInvisibility(bool8 invisible)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (gContestantTurnOrder[i] > 1)
        {
            if (!invisible)
                gSprites[eContestGfxState[i].sliderHeartSpriteId].x = 180;
            else
                gSprites[eContestGfxState[i].sliderHeartSpriteId].x = 256;
        }
    }
}

void CreateNextTurnSprites(void)
{
    s32 i;

    LoadSpritePalette(&sSpritePalette_NextTurn);
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        LoadCompressedSpriteSheet(&sSpriteSheet_NextTurn[i]);
        eContestGfxState[i].nextTurnSpriteId = CreateSprite(
            &sSpriteTemplates_NextTurn[i],
            204, sNextTurnSpriteYPositions[gContestantTurnOrder[i]],
            0);
        SetSubspriteTables(&gSprites[eContestGfxState[i].nextTurnSpriteId], sSubspriteTable_NextTurn);
        gSprites[eContestGfxState[i].nextTurnSpriteId].invisible = TRUE;
    }
}

void CreateApplauseMeterSprite(void)
{
    u8 spriteId;

    LoadCompressedSpriteSheet(&sSpriteSheet_ApplauseMeter);
    LoadSpritePalette(&sSpritePalette_ApplauseMeter);
    spriteId = CreateSprite(&sSpriteTemplate_ApplauseMeter, 30, 44, 1);
    gSprites[spriteId].invisible = TRUE;
    eContest.applauseMeterSpriteId = spriteId;
}

void nullsub_18(s8 unused)
{
}

#define sUnusedRankingContestant data[0]

void CreateUnusedContestantRankingSprites(void)
{
    u8 i;

    LoadCompressedSpriteSheet(&gSpriteSheet_UnusedContestantRanking);
    for (i = 0; i < CONTESTANT_COUNT; i++)
        LoadCompressedSpritePalette(&gSpritePalettes_UnusedContestantRanking[i]);
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 spriteId = CreateSprite(
            &gSpriteTemplates_UnusedContestantRanking[i],
            gUnusedContestantRankingSpriteCoords[i][0], gUnusedContestantRankingSpriteCoords[i][1],
            5);

        gSprites[spriteId].invisible = TRUE;
        gSprites[spriteId].sUnusedRankingContestant = i;
        eContest.rankingSpriteIds[i] = spriteId;
    }
}

void StartUnusedContestantRankingSpriteAnims(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        gSprites[eContest.rankingSpriteIds[i]].callback = SpriteCB_StartUnusedContestantRankingSpriteAnim;
}

bool8 AreUnusedContestantRankingSpriteAnimsFinished(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (gSprites[eContest.rankingSpriteIds[i]].callback != SpriteCallbackDummy)
            break;
    }
    if (i == CONTESTANT_COUNT)
        return TRUE;
    else
        return FALSE;
}

void SpriteCB_StartUnusedContestantRankingSpriteAnim(struct Sprite *sprite)
{
    sprite->oam.affineMode = ST_OAM_AFFINE_NORMAL;
    InitSpriteAffineAnim(sprite);
    if (sprite->invisible)
    {
        sprite->callback = SpriteCB_ShowUnusedContestantRankingSprite;
    }
    else
    {
        StartSpriteAffineAnim(sprite, 1);
        sprite->callback = SpriteCB_WaitHideUnusedContestantRankingSprite;
    }
}

void SpriteCB_WaitHideUnusedContestantRankingSprite(struct Sprite *sprite)
{
    if (sprite->affineAnimEnded)
    {
        sprite->invisible = TRUE;
        sprite->callback = SpriteCB_ShowUnusedContestantRankingSprite;
    }
}

void SpriteCB_ShowUnusedContestantRankingSprite(struct Sprite *sprite)
{
    sprite->invisible = FALSE;
    StartSpriteAnim(sprite, eContestantStatus[sprite->sUnusedRankingContestant].ranking);
    StartSpriteAffineAnim(sprite, 2);
    sprite->callback = SpriteCB_FinishUnusedContestantRankingSpriteAnim;
    PlaySE(SE_CONTEST_PLACE);
}

void SpriteCB_FinishUnusedContestantRankingSpriteAnim(struct Sprite *sprite)
{
    if (sprite->affineAnimEnded)
    {
        FreeSpriteOamMatrix(sprite);
        sprite->oam.affineMode = ST_OAM_AFFINE_OFF;
        sprite->callback = SpriteCallbackDummy;
    }
}

#undef sUnusedRankingContestant

void CreateJudgeAttentionEyeTask(void)
{
    u8 i;
    u8 taskId = CreateTask(Task_FlashJudgeAttentionEye, 30);

    eContest.judgeAttentionTaskId = taskId;
    for (i = 0; i < CONTESTANT_COUNT; i++)
        gTasks[taskId].data[i * 4] = 0xFF;
}

static void StartFlashJudgeAttentionEye(u8 contestant)
{
    gTasks[eContest.judgeAttentionTaskId].data[contestant * 4 + 0] = 0;
    gTasks[eContest.judgeAttentionTaskId].data[contestant * 4 + 1] = 0;
}

void StopFlashJudgeAttentionEye(u8 contestant)
{
    u8 taskId = CreateTask(Task_StopFlashJudgeAttentionEye, 31);

    gTasks[taskId].data[0] = contestant;
}

static void Task_StopFlashJudgeAttentionEye(u8 taskId)
{
    u8 contestant = gTasks[taskId].data[0];

    if (gTasks[eContest.judgeAttentionTaskId].data[contestant * 4 + 0] == 0
        || gTasks[eContest.judgeAttentionTaskId].data[contestant * 4 + 0] == 0xFF)
    {
        gTasks[eContest.judgeAttentionTaskId].data[contestant * 4 + 0] = 0xFF;
        gTasks[eContest.judgeAttentionTaskId].data[contestant * 4 + 1] = 0;
        BlendPalette(BG_PLTT_ID(eContest.prevTurnOrder[contestant] + 5) + 6, 2, 0, RGB(31, 31, 18));
        DestroyTask(taskId);
    }
}

static void Task_FlashJudgeAttentionEye(u8 taskId)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 offset = i * 4;

        if (gTasks[taskId].data[offset + 0] != 0xFF)
        {
            if (gTasks[taskId].data[offset + 1] == 0)
                gTasks[taskId].data[offset + 0]++;
            else
                gTasks[taskId].data[offset + 0]--;

            if (gTasks[taskId].data[offset + 0] == 16
                || gTasks[taskId].data[offset + 0] == 0)
                gTasks[taskId].data[offset + 1] ^= 1;

            BlendPalette(
                BG_PLTT_ID(eContest.prevTurnOrder[i] + 5) + 6,
                2,
                gTasks[taskId].data[offset + 0],
                RGB(31, 31, 18));
        }
    }
}

void CreateUnusedBlendTask(void)
{
    u8 i;

    eContest.blendTaskId = CreateTask(Task_UnusedBlend, 30);
    for (i = 0; i < CONTESTANT_COUNT; i++)
        InitUnusedBlendTaskData(i);
}

static void InitUnusedBlendTaskData(u8 contestant)
{
    gTasks[eContest.blendTaskId].data[contestant * 4 + 0] = 0xFF;
    gTasks[eContest.blendTaskId].data[contestant * 4 + 1] = 0;
}

static void UpdateBlendTaskContestantsData(void)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
        UpdateBlendTaskContestantData(i);
}

static void UpdateBlendTaskContestantData(u8 contestant)
{
    InitUnusedBlendTaskData(contestant);

    // 2-byte DMA copy? Why?

    DmaCopy16Defvars(
        3,
        &gPlttBufferUnfaded[BG_PLTT_ID(5 + contestant) + 10],
        &gPlttBufferFaded[BG_PLTT_ID(5 + contestant) + 10],
        PLTT_SIZEOF(1));

    DmaCopy16Defvars(
        3,
        &gPlttBufferUnfaded[BG_PLTT_ID(5 + contestant) + 12 + contestant],
        &gPlttBufferFaded[BG_PLTT_ID(5 + contestant) + 12 + contestant],
        PLTT_SIZEOF(1));
}

void nullsub_19(int unused)
{
}

static void Task_UnusedBlend(u8 taskId)
{
    u8 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 idx = i * 4;

        if (gTasks[taskId].data[idx + 0] != 0xFF)
        {
            if (++gTasks[taskId].data[idx + 2] > 2)
            {
                gTasks[taskId].data[idx + 2] = 0;

                if (gTasks[taskId].data[idx + 1] == 0)
                    gTasks[taskId].data[idx + 0]++;
                else
                    gTasks[taskId].data[idx + 0]--;

                if (gTasks[taskId].data[idx + 0] == 16
                    || gTasks[taskId].data[idx + 0] == 0)
                    gTasks[taskId].data[idx + 1] ^= 1;

                BlendPalette(BG_PLTT_ID(i + 5) + 10, 1, gTasks[taskId].data[idx + 0], RGB(31, 31, 18));
                BlendPalette(BG_PLTT_ID(i + 5) + 12 + i, 1, gTasks[taskId].data[idx + 0], RGB(31, 31, 18));
            }
        }
    }
}

// This task is never used
u8 CreateUnusedBrokenBlendTask(u8 *blendModes)
{
    u8 i;
    u8 taskId = CreateTask(Task_UnusedBrokenBlend, 10);

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        u8 dataOffset = i * 4;

        gTasks[taskId].data[dataOffset] = blendModes[i];
        if (blendModes[i] != 0)
            eContestGfxState[i].boxBlinking = TRUE;
    }
    return taskId;
}

#ifdef NONMATCHING
void Task_UnusedBrokenBlend(u8 taskId)
{
    u8 i;
    u8 r4;
    u8 r4_2;
    u8 r1;
    u8 r7;

    for (i = 0; i < 4; i++)
    {
        //#define r4 r4_2
        r4 = gContestantTurnOrder[i];
        r1 = r4 * 4;
        r7 = gTasks[taskId].data[r1 + 0];

        if (r7 != 0)
        {
            //_080B079C
            u8 r8 = gTasks[taskId].data[r1 + 1];
            u8 r5 = gTasks[taskId].data[r1 + 2];
            u8 r6 = gTasks[taskId].data[r1 + 3];

            if (r7 == 1)
            {
                r6++;
                if (r6 == 1)
                {
                    //_080B07D2
                    r6 = 0;
                    BlendPalette((r4 + 5) * 16 + 1, 3, r5, RGB(31, 31, 31));
                    if (r5 == 0 && r8 == 4)
                    {
                        gTasks[taskId].data[r1 + 0] = 0;
                        //asm("");
                    }
                    //_080B0800
                    else
                    {
                        r5 += 2;
                        if (r5 > 13)
                        {
                            r5 = 0;
                            r8++;
                        }
                    }
                }
                //to _080B08EA
            }
            //_080B0818
            else if (r7 == 2 || r7 == 4)
            {
                r6++;
                if (r6 == 3)
                {
                    r6 = 0;
                    BlendPalette((r4 + 5) * 16 + 1, 3, r5, gContestUnusedBoxBlendColors[r4]);
                    if (r5 == 0 && r8 == 2)
                    {
                        gTasks[taskId].data[r1 + 0] = 0;
                    }
                    //_080B0858
                    else
                    {
                        r5 += 1;
                        if (r5 == 14)
                        {
                            r5 = 0;
                            r8++;
                            if (r7 == 4 && r8 == 1)
                            {
                                BlendPalette((r4 + 9) * 16 + 2, 1, 4, RGB(0, 0, 0));
                                BlendPalette((r4 + 9) * 16 + 5, 1, 4, RGB(0, 0, 0));
                            }
                        }
                    }
                }
                //to _080B08EA
            }
            //_080B0896
            else if (r7 == 3)
            {
                r6++;
                if (r6 == 12)
                {
                    r6 = 0;
                    BlendPalette((r4 + 5) * 16 + 1, 3, r5, RGB(0, 0, 0));
                    r5 += 1;
                    if (r5 == 5)
                    {
                        // What the hell? These aren't pointers.
                        // This code would crash if run.
                        DmaCopy16Defvars(3, (void *)(u32)gPlttBufferFaded[(r4 + 5) * 16 + 1],
                            (void *)(u32)gPlttBufferUnfaded[(r4 + 5) * 16 + 1], 6);
                        gTasks[taskId].data[r1 + 0] = 0;
                    }
                }
            }
            //_080B08EA
            gTasks[taskId].data[r1 + 1] = r8;
            gTasks[taskId].data[r1 + 2] = r5;
            gTasks[taskId].data[r1 + 3] = r6;
        }
        //_080B0910
    }
    //_080B0920

    #define i r4_2
    for (i = 0; i < 4; i++)  // r4 is i
    {
        if (gTasks[taskId].data[i * 4 + 0] != 0)
            break;
    }
    //_080B0958
    if (i == 4)
    {
        for (i = 0; i < 4; i++)
            eContestGfxState[i].boxBlinking = FALSE;
        DestroyTask(taskId);
    }
    #undef i
}
#else
NAKED
void Task_UnusedBrokenBlend(u8 taskId)
{
    asm(".syntax unified\n\
	push {r4-r7,lr}\n\
	mov r7, r10\n\
	mov r6, r9\n\
	mov r5, r8\n\
	push {r5-r7}\n\
	sub sp, 0x20\n\
	lsls r0, 24\n\
	lsrs r0, 24\n\
	str r0, [sp]\n\
	movs r0, 0\n\
	str r0, [sp, 0x4]\n\
	ldr r2, _080B07F4 @ =gTasks\n\
	movs r1, 0x8\n\
	adds r1, r2\n\
	mov r10, r1\n\
	ldr r3, [sp]\n\
	lsls r3, 2\n\
	str r3, [sp, 0x1C]\n\
	ldr r1, [sp]\n\
	adds r0, r3, r1\n\
	lsls r0, 3\n\
	str r0, [sp, 0xC]\n\
_080B0774:\n\
	ldr r0, _080B07F8 @ =gContestantTurnOrder\n\
	ldr r3, [sp, 0x4]\n\
	adds r0, r3, r0\n\
	ldrb r4, [r0]\n\
	lsls r0, r4, 26\n\
	lsrs r1, r0, 24\n\
	lsls r0, r1, 1\n\
	str r0, [sp, 0x8]\n\
	ldr r3, [sp]\n\
	lsls r0, r3, 2\n\
	adds r0, r3\n\
	lsls r6, r0, 3\n\
	ldr r3, [sp, 0x8]\n\
	adds r0, r3, r6\n\
	add r0, r10\n\
	mov r9, r0\n\
	ldrb r7, [r0]\n\
	cmp r7, 0\n\
	bne _080B079C\n\
	b _080B0910\n\
_080B079C:\n\
	adds r3, r1, 0x1\n\
	lsls r0, r3, 1\n\
	adds r0, r6\n\
	add r0, r10\n\
	ldrb r0, [r0]\n\
	mov r8, r0\n\
	adds r2, r1, 0x2\n\
	lsls r0, r2, 1\n\
	adds r0, r6\n\
	add r0, r10\n\
	ldrb r5, [r0]\n\
	adds r1, 0x3\n\
	lsls r0, r1, 1\n\
	adds r0, r6\n\
	add r0, r10\n\
	ldrb r6, [r0]\n\
	str r3, [sp, 0x10]\n\
	str r2, [sp, 0x14]\n\
	str r1, [sp, 0x18]\n\
	cmp r7, 0x1\n\
	bne _080B0818\n\
	adds r0, r6, 0x1\n\
	lsls r0, 24\n\
	lsrs r6, r0, 24\n\
	cmp r6, 0x1\n\
	beq _080B07D2\n\
	b _080B08EA\n\
_080B07D2:\n\
	movs r6, 0\n\
	adds r0, r4, 0x5\n\
	lsls r0, 4\n\
	adds r0, 0x1\n\
	movs r1, 0x3\n\
	adds r2, r5, 0\n\
	ldr r3, _080B07FC @ =0x00007fff\n\
	bl BlendPalette\n\
	cmp r5, 0\n\
	bne _080B0800\n\
	mov r0, r8\n\
	cmp r0, 0x4\n\
	bne _080B0800\n\
	mov r1, r9\n\
	strh r6, [r1]\n\
	b _080B08EA\n\
	.align 2, 0\n\
_080B07F4: .4byte gTasks\n\
_080B07F8: .4byte gContestantTurnOrder\n\
_080B07FC: .4byte 0x00007fff\n\
_080B0800:\n\
	adds r0, r5, 0x2\n\
	lsls r0, 24\n\
	lsrs r5, r0, 24\n\
	cmp r5, 0xD\n\
	bls _080B08EA\n\
	movs r5, 0\n\
	mov r0, r8\n\
	adds r0, 0x1\n\
	lsls r0, 24\n\
	lsrs r0, 24\n\
	mov r8, r0\n\
	b _080B08EA\n\
_080B0818:\n\
	cmp r7, 0x2\n\
	beq _080B0820\n\
	cmp r7, 0x4\n\
	bne _080B0896\n\
_080B0820:\n\
	adds r0, r6, 0x1\n\
	lsls r0, 24\n\
	lsrs r6, r0, 24\n\
	cmp r6, 0x3\n\
	bne _080B08EA\n\
	movs r6, 0\n\
	adds r0, r4, 0x5\n\
	lsls r0, 4\n\
	adds r0, 0x1\n\
	ldr r2, _080B0854 @ =gContestUnusedBoxBlendColors\n\
	lsls r1, r4, 1\n\
	adds r1, r2\n\
	ldrh r3, [r1]\n\
	movs r1, 0x3\n\
	adds r2, r5, 0\n\
	bl BlendPalette\n\
	cmp r5, 0\n\
	bne _080B0858\n\
	mov r2, r8\n\
	cmp r2, 0x2\n\
	bne _080B0858\n\
	mov r3, r9\n\
	strh r6, [r3]\n\
	b _080B08EA\n\
	.align 2, 0\n\
_080B0854: .4byte gContestUnusedBoxBlendColors\n\
_080B0858:\n\
	adds r0, r5, 0x1\n\
	lsls r0, 24\n\
	lsrs r5, r0, 24\n\
	cmp r5, 0xE\n\
	bne _080B08EA\n\
	movs r5, 0\n\
	mov r0, r8\n\
	adds r0, 0x1\n\
	lsls r0, 24\n\
	lsrs r0, 24\n\
	mov r8, r0\n\
	cmp r7, 0x4\n\
	bne _080B08EA\n\
	cmp r0, 0x1\n\
	bne _080B08EA\n\
	adds r4, 0x9\n\
	lsls r4, 4\n\
	adds r0, r4, 0x2\n\
	movs r1, 0x1\n\
	movs r2, 0x4\n\
	movs r3, 0\n\
	bl BlendPalette\n\
	adds r4, 0x5\n\
	adds r0, r4, 0\n\
	movs r1, 0x1\n\
	movs r2, 0x4\n\
	movs r3, 0\n\
	bl BlendPalette\n\
	b _080B08EA\n\
_080B0896:\n\
	cmp r7, 0x3\n\
	bne _080B08EA\n\
	adds r0, r6, 0x1\n\
	lsls r0, 24\n\
	lsrs r6, r0, 24\n\
	cmp r6, 0xC\n\
	bne _080B08EA\n\
	movs r6, 0\n\
	adds r0, r4, 0x5\n\
	lsls r0, 4\n\
	adds r4, r0, 0x1\n\
	adds r0, r4, 0\n\
	movs r1, 0x3\n\
	adds r2, r5, 0\n\
	movs r3, 0\n\
	bl BlendPalette\n\
	adds r0, r5, 0x1\n\
	lsls r0, 24\n\
	lsrs r5, r0, 24\n\
	cmp r5, 0x5\n\
	bne _080B08EA\n\
	ldr r0, _080B0930 @ =gPlttBufferFaded\n\
	lsls r1, r4, 1\n\
	adds r0, r1, r0\n\
	ldrh r2, [r0]\n\
	ldr r0, _080B0934 @ =gPlttBufferUnfaded\n\
	adds r1, r0\n\
	ldrh r0, [r1]\n\
	ldr r1, _080B0938 @ =0x040000d4\n\
	str r2, [r1]\n\
	str r0, [r1, 0x4]\n\
	movs r0, 0x80\n\
	lsls r0, 24\n\
	orrs r7, r0\n\
	str r7, [r1, 0x8]\n\
	ldr r0, [r1, 0x8]\n\
	ldr r1, [sp, 0x8]\n\
	ldr r2, [sp, 0xC]\n\
	adds r0, r1, r2\n\
	add r0, r10\n\
	strh r6, [r0]\n\
_080B08EA:\n\
	ldr r3, [sp, 0x10]\n\
	lsls r0, r3, 1\n\
	ldr r1, [sp, 0xC]\n\
	adds r0, r1\n\
	add r0, r10\n\
	mov r2, r8\n\
	strh r2, [r0]\n\
	ldr r3, [sp, 0x14]\n\
	lsls r0, r3, 1\n\
	adds r0, r1\n\
	add r0, r10\n\
	strh r5, [r0]\n\
	ldr r1, [sp, 0x18]\n\
	lsls r0, r1, 1\n\
	ldr r2, [sp, 0xC]\n\
	adds r0, r2\n\
	add r0, r10\n\
	strh r6, [r0]\n\
	ldr r2, _080B093C @ =gTasks\n\
_080B0910:\n\
	ldr r0, [sp, 0x4]\n\
	adds r0, 0x1\n\
	lsls r0, 24\n\
	lsrs r0, 24\n\
	str r0, [sp, 0x4]\n\
	cmp r0, 0x3\n\
	bhi _080B0920\n\
	b _080B0774\n\
_080B0920:\n\
	movs r4, 0\n\
	ldr r3, [sp, 0x1C]\n\
	ldr r1, [sp]\n\
	adds r0, r3, r1\n\
	lsls r1, r0, 3\n\
	adds r2, 0x8\n\
	adds r0, r1, r2\n\
	b _080B0950\n\
	.align 2, 0\n\
_080B0930: .4byte gPlttBufferFaded\n\
_080B0934: .4byte gPlttBufferUnfaded\n\
_080B0938: .4byte 0x040000d4\n\
_080B093C: .4byte gTasks\n\
_080B0940:\n\
	adds r0, r4, 0x1\n\
	lsls r0, 24\n\
	lsrs r4, r0, 24\n\
	cmp r4, 0x3\n\
	bhi _080B0958\n\
	lsls r0, r4, 3\n\
	adds r0, r1\n\
	adds r0, r2\n\
_080B0950:\n\
	movs r3, 0\n\
	ldrsh r0, [r0, r3]\n\
	cmp r0, 0\n\
	beq _080B0940\n\
_080B0958:\n\
	cmp r4, 0x4\n\
	bne _080B0980\n\
	movs r4, 0\n\
	ldr r3, _080B0990 @ =gSharedMem + 0x19338\n\
	movs r5, 0x3\n\
	negs r5, r5\n\
_080B0964:\n\
	lsls r1, r4, 2\n\
	adds r1, r3\n\
	ldrb r2, [r1, 0x2]\n\
	adds r0, r5, 0\n\
	ands r0, r2\n\
	strb r0, [r1, 0x2]\n\
	adds r0, r4, 0x1\n\
	lsls r0, 24\n\
	lsrs r4, r0, 24\n\
	cmp r4, 0x3\n\
	bls _080B0964\n\
	ldr r0, [sp]\n\
	bl DestroyTask\n\
_080B0980:\n\
	add sp, 0x20\n\
	pop {r3-r5}\n\
	mov r8, r3\n\
	mov r9, r4\n\
	mov r10, r5\n\
	pop {r4-r7}\n\
	pop {r0}\n\
	bx r0\n\
	.align 2, 0\n\
_080B0990: .4byte gSharedMem + 0x19338\n\
    .syntax divided\n");
}
#endif

void unref_sub_80B0994(u8 a)
{
    if (a != 0)
        eContest.unk1920A_2 = 1;
}

void StartStopFlashJudgeAttentionEye(u8 contestant)
{
    if (eContestantStatus[contestant].hasJudgesAttention)
        StartFlashJudgeAttentionEye(contestant);
    else
        StopFlashJudgeAttentionEye(contestant);
}


u8 CreateContestantBoxBlinkSprites(u8 contestant)
{
    u8 y = gContestantTurnOrder[contestant] * 40 + 32;
    u8 spriteId1;
    u8 spriteId2;
    volatile u8 zero;

    LoadCompressedSpriteSheet(&sSpriteSheets_ContestantsTurnBlinkEffect[contestant]);
    LoadSpritePalette(&sSpritePalettes_ContestantsTurnBlinkEffect[contestant]);
    spriteId1 = CreateSprite(&sSpriteTemplates_ContestantsTurnBlinkEffect[contestant], 184, y, 29);
    spriteId2 = CreateSprite(&sSpriteTemplates_ContestantsTurnBlinkEffect[contestant], 248, y, 29);
    gSprites[spriteId2].oam.tileNum += 64;

    CopySpriteTiles(SPRITE_SHAPE(64x64), SPRITE_SIZE(64x64), (void *)VRAM, (u16 *)(VRAM + 0xE000 + gContestantTurnOrder[contestant] * 5 * 64 + 0x26), (u8 *)(OBJ_VRAM0 + gSprites[spriteId1].oam.tileNum * TILE_SIZE_4BPP));
    CopySpriteTiles(SPRITE_SHAPE(64x64), SPRITE_SIZE(64x64), (void *)VRAM, (u16 *)(VRAM + 0xE000 + gContestantTurnOrder[contestant] * 5 * 64 + 0x36), (u8 *)(OBJ_VRAM0 + gSprites[spriteId2].oam.tileNum * TILE_SIZE_4BPP));

    DmaFill32Defvars(3, 0, (void *)(OBJ_VRAM0 + (0x28 + gSprites[spriteId1].oam.tileNum) * TILE_SIZE_4BPP), 0x300);

    // What is this?
    zero = 0;
    zero = 0;

    DmaFill32Defvars(3, 0, (void *)(OBJ_VRAM0 + (0x28 + gSprites[spriteId2].oam.tileNum) * TILE_SIZE_4BPP), 0x300);

    gSprites[spriteId1].data[0] = spriteId2;
    gSprites[spriteId2].data[0] = spriteId1;
    gSprites[spriteId1].data[1] = contestant;
    gSprites[spriteId2].data[1] = contestant;
    return spriteId1;
}

static void DestroyContestantBoxBlinkSprites(u8 spriteId)
{
    u8 spriteId2 = gSprites[spriteId].data[0];

    FreeSpriteOamMatrix(&gSprites[spriteId2]);
    DestroySprite(&gSprites[spriteId2]);
    DestroySpriteAndFreeResources(&gSprites[spriteId]);
}

static void SetBlendForContestantBoxBlink(void)
{
    REG_BLDCNT = BLDCNT_TGT2_ALL | BLDCNT_EFFECT_BLEND;
    REG_BLDALPHA = BLDALPHA_BLEND(7, 9);
}

static void ResetBlendForContestantBoxBlink(void)
{
    REG_BLDCNT = 0;
    REG_BLDALPHA = 0;
}

void BlinkContestantBox(u8 spriteId, bool8 b)
{
    u8 spriteId2;

    SetBlendForContestantBoxBlink();
    eContestGfxState[gSprites[spriteId].data[1]].boxBlinking = TRUE;
    spriteId2 = gSprites[spriteId].data[0];
    StartSpriteAffineAnim(&gSprites[spriteId], 1);
    StartSpriteAffineAnim(&gSprites[spriteId2], 1);
    gSprites[spriteId].callback = SpriteCB_BlinkContestantBox;
    gSprites[spriteId2].callback = SpriteCallbackDummy;
    if (b == FALSE)
        PlaySE(SE_CONTEST_MONS_TURN);
    else
        PlaySE(SE_PC_LOGIN);
}

static void SpriteCB_BlinkContestantBox(struct Sprite *sprite)
{
    if (sprite->affineAnimEnded)
    {
        u8 spriteId2 = sprite->data[0];

        if (gSprites[spriteId2].affineAnimEnded)
        {
            sprite->invisible = TRUE;
            gSprites[spriteId2].invisible = TRUE;
            sprite->callback = SpriteCB_EndBlinkContestantBox;
        }
    }
}

static void SpriteCB_EndBlinkContestantBox(struct Sprite *sprite)
{
    eContestGfxState[sprite->data[1]].boxBlinking = FALSE;
    DestroyContestantBoxBlinkSprites(sprite->data[0]);
    ResetBlendForContestantBoxBlink();
}

void Unused_EndBlinkingState(u8 contestant, int unused)
{
    eContestGfxState[contestant].boxBlinking = FALSE;
}

void ContestDebugTogglePointTotal(void)
{
    eContestDebugMode ^= CONTEST_DEBUG_MODE_PRINT_POINT_TOTAL;
    if (eContestDebugMode == CONTEST_DEBUG_MODE_OFF)
    {
        u8 i;

        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            Text_FillWindowRectDefPalette(
                &gWindowTemplate_Contest_MoveDescription,
                0,
                gContestantMonNameTextCoords[i][0],
                gContestantMonNameTextCoords[i][1],
                gContestantTrainerNameTextCoords[i][0] + 5,
                gContestantTrainerNameTextCoords[i][1] + 1);
        }
        DrawContestantWindowText();
        SwapMoveDescAndContestTilemaps();
    }
    else
    {
        ContestDebugDoPrint();
    }
}

void ContestDebugDoPrint(void)
{
    u8 digitOffset = 0;
    u8 text[8];

    if (eContestDebugMode != CONTEST_DEBUG_MODE_OFF)
    {
        u8 i;
        s16 value;

        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            Text_FillWindowRectDefPalette(
                &gWindowTemplate_Contest_MoveDescription,
                0,
                gContestantMonNameTextCoords[i][0],
                gContestantMonNameTextCoords[i][1],
                gContestantTrainerNameTextCoords[i][0] + 5,
                gContestantTrainerNameTextCoords[i][1] + 1);
        }
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            value = eContestantStatus[i].pointTotal;
            if (value < 0)
            {
                value = -value;
                text[0] = CHAR_HYPHEN;
                digitOffset++;
            }
            ConvertIntToDecimalStringN(text + digitOffset, value, STR_CONV_MODE_LEFT_ALIGN, 4);
            Text_InitWindowAndPrintText(
                &gWindowTemplate_Contest_MoveDescription,
                text,
                592 + gContestantTurnOrder[i] * 22,
                gContestantTrainerNameTextCoords[gContestantTurnOrder[i]][0],
                gContestantTrainerNameTextCoords[gContestantTurnOrder[i]][1]);
            digitOffset = 0;
        }
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            value = eContestantStatus[i].appeal;
            if (value < 0)
            {
                value = -value;
                text[0] = CHAR_HYPHEN;
                digitOffset++;
            }
            ConvertIntToDecimalStringN(text + digitOffset, value, STR_CONV_MODE_LEFT_ALIGN, 4);
            Text_InitWindowAndPrintText(
                &gWindowTemplate_Contest_MoveDescription,
                text,
                512 + gContestantTurnOrder[i] * 20,
                gContestantMonNameTextCoords[gContestantTurnOrder[i]][0],
                gContestantMonNameTextCoords[gContestantTurnOrder[i]][1]);
            digitOffset = 0;
        }
        SwapMoveDescAndContestTilemaps();
    }
}

void UnusedSortS32Array(s32 *values, s32 count)
{
    s32 i;
    s32 j;

    for (i = 0; i < count - 1; i++)
    {
        for (j = count - 1; j > i; j--)
        {
            if (values[j - 1] > values[j])
            {
                s32 value = values[j];

                values[j] = values[j - 1];
                values[j - 1] = value;
            }
        }
    }
}

// something to do with contest NPC opponents, I think.
void SortContestants(bool8 useRanking)
{
    u8 scratch[CONTESTANT_COUNT];
    u16 randomOrdering[CONTESTANT_COUNT] = {0};
    s32 i;
    s32 j;
    s32 r4;

    // Generate a unique random number for each contestant.
    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        randomOrdering[i] = Random();

        // Loop through all the numbers generated so far.
        for (j = 0; j < i; j++)
        {
            if (randomOrdering[i] == randomOrdering[j])
            {
                // This number isn't unique; try generating again.
                i--;
                break;
            }
        }
    }

    if (useRanking == FALSE)
    {
        // Order based on the results of the Conditions round using Insertion Sort.
        // Use the randomOrdering to break ties.
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            // Append this contestant to the list.
            gContestantTurnOrder[i] = i;

            // Determine where the contestant should be ordered.
            for (r4 = 0; r4 < i; r4++)
            {
                if (gContestMonRound1Points[gContestantTurnOrder[r4]] < gContestMonRound1Points[i]
                    || (gContestMonRound1Points[gContestantTurnOrder[r4]] == gContestMonRound1Points[i] && randomOrdering[gContestantTurnOrder[r4]] < randomOrdering[i]))
                {
                    // Shift everything larger up to make room.
                    for (j = i; j > r4; j--)
                        gContestantTurnOrder[j] = gContestantTurnOrder[j - 1];

                    // Insert into the new spot.
                    gContestantTurnOrder[r4] = i;
                    break;
                }
            }

            // This is redundant.
            // Perhaps GF switched from true insertion sort to in-place insertion sort, and forgot to
            // remove this check?
            if (r4 == i)
                gContestantTurnOrder[i] = i;
        }

        // Invert gContestantTurnOrder; above, it was a list of contestant IDs. Now it's a list of turn orderings.
        //
        // For example, if contestant 3 had the first turn, then `gContestantTurnOrder[1] = 3`. The turn is the index,
        // the contestant is the data. After inverting the list, `gContestantTurnOrder[3] = 1`. The contestant is the index,
        // and the turn is the data.
        memcpy(scratch, gContestantTurnOrder, sizeof(scratch));
        for (i = 0; i < CONTESTANT_COUNT; i++)
            gContestantTurnOrder[scratch[i]] = i;
    }
    else
    {
        // Order contestants based on their ranking.
        // If contestants have tied ranking, fill in the next available slot.
        //
        // Note that ranking is calculated so that shared places still take up a ranking
        // space. A ranking like [1, 2, 2, 3] is not possible; it would be [1, 2, 2, 4]
        // instead.
        memset(scratch, CONTESTANT_NONE, sizeof(scratch));
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            u8 j = eContestantStatus[i].ranking;

            while (1)
            {
                u8 *ptr = &scratch[j];
                if (*ptr == CONTESTANT_NONE)
                {
                    *ptr = i;
                    gContestantTurnOrder[i] = j;
                    break;
                }
                j++;
            }
        }

        // Randomize the order of contestants with tied rankings using Selection Sort.
        //
        // Look through the array for tied ranks, and use randomOrdering to break the tie.
        // This ensures that contestants with the same rank will be randomly ordered. This
        // uses an in-place slection sort, which involves a lot of extra swapping.
        for (i = 0; i < CONTESTANT_COUNT - 1; i++)
        {
            for (r4 = CONTESTANT_COUNT - 1; r4 > i; r4--)
            {
                if (eContestantStatus[r4 - 1].ranking == eContestantStatus[r4].ranking && gContestantTurnOrder[r4 - 1] < gContestantTurnOrder[r4]
                    && randomOrdering[r4 - 1] < randomOrdering[r4])
                {
                    u8 temp = gContestantTurnOrder[r4];

                    gContestantTurnOrder[r4] = gContestantTurnOrder[r4 - 1];
                    gContestantTurnOrder[r4 - 1] = temp;
                }
            }
        }
    }
}

void DrawContestantWindows(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        s32 windowId = i + 5;
        LoadPalette(
            eContestTempSave.cachedWindowPalettes[windowId], BG_PLTT_ID(gContestantTurnOrder[i] + 5), PLTT_SIZE_4BPP);
    }
    DrawContestantWindowText();
}

void CalculateAppealMoveImpact(u8 contestant)
{
    bool8 canUseTurn;
    s32 i;

    eContestantStatus[contestant].appeal = 0;
    eContestantStatus[contestant].baseAppeal = 0;
    canUseTurn = ContestantCanUseTurn(contestant);
    if (canUseTurn)
    {
        u16 move = eContestantStatus[contestant].currMove;
        u8 effect = gContestMoves[move].effect;
        u8 rnd;

        eContestantStatus[contestant].moveCategory = gContestMoves[eContestantStatus[contestant].currMove].contestCategory;
        if (eContestantStatus[contestant].currMove == eContestantStatus[contestant].prevMove && eContestantStatus[contestant].currMove != MOVE_NONE)
        {
            eContestantStatus[contestant].repeatedMove = TRUE;
            eContestantStatus[contestant].moveRepeatCount++;
        }
        else
        {
            eContestantStatus[contestant].moveRepeatCount = 0;
        }
        eContestantStatus[contestant].baseAppeal = gContestEffects[effect].appeal;
        eContestantStatus[contestant].appeal = gContestEffects[effect].appeal;
        eContestAppealResults.jam = gContestEffects[effect].jam;
        eContestAppealResults.jam2 = gContestEffects[effect].jam;
        eContestAppealResults.contestant = contestant;
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            eContestantStatus[i].jam = 0;
            eContestAppealResults.unnervedPokes[i] = 0;
        }
        if (eContestantStatus[contestant].hasJudgesAttention && AreMovesContestCombo(eContestantStatus[contestant].prevMove, eContestantStatus[contestant].currMove) == 0)
            eContestantStatus[contestant].hasJudgesAttention = FALSE;
        gContestEffectFuncs[effect]();
        if (eContestantStatus[contestant].conditionMod == CONDITION_GAIN)
            eContestantStatus[contestant].appeal += eContestantStatus[contestant].condition - 10;
        else if (eContestantStatus[contestant].appealTripleCondition)
            eContestantStatus[contestant].appeal += eContestantStatus[contestant].condition * 3;
        else
            eContestantStatus[contestant].appeal += eContestantStatus[contestant].condition;
        eContestantStatus[contestant].completedCombo = 0;
        eContestantStatus[contestant].usedComboMove = FALSE;
        if (IsContestantAllowedToCombo(contestant))
        {
            bool8 completedCombo = AreMovesContestCombo(eContestantStatus[contestant].prevMove, eContestantStatus[contestant].currMove);

            if (completedCombo != 0 && eContestantStatus[contestant].hasJudgesAttention)
            {
                eContestantStatus[contestant].completedCombo = completedCombo;
                eContestantStatus[contestant].usedComboMove = TRUE;
                eContestantStatus[contestant].hasJudgesAttention = FALSE;
                eContestantStatus[contestant].comboAppealBonus = eContestantStatus[contestant].baseAppeal * eContestantStatus[contestant].completedCombo;
                eContestantStatus[contestant].completedComboFlag = TRUE;
            }
            else
            {
                if (gContestMoves[eContestantStatus[contestant].currMove].comboStarterId != 0)
                {
                    eContestantStatus[contestant].hasJudgesAttention = TRUE;
                    eContestantStatus[contestant].usedComboMove = TRUE;
                }
                else
                {
                    eContestantStatus[contestant].hasJudgesAttention = FALSE;
                }
            }
        }
        if (eContestantStatus[contestant].repeatedMove)
            eContestantStatus[contestant].repeatJam = (eContestantStatus[contestant].moveRepeatCount + 1) * 10;
        if (eContestantStatus[contestant].nervous)
        {
            eContestantStatus[contestant].hasJudgesAttention = FALSE;
            eContestantStatus[contestant].appeal = 0;
            eContestantStatus[contestant].baseAppeal = 0;
        }
        eContestExcitement.moveExcitement = Contest_GetMoveExcitement(eContestantStatus[contestant].currMove);
        if (eContestantStatus[contestant].overrideCategoryExcitementMod)
            eContestExcitement.moveExcitement = 1;
        if (eContestExcitement.moveExcitement > 0)
        {
            if (eContest.applauseLevel + eContestExcitement.moveExcitement > APPLAUSE_METER_SIZE - 1)
                eContestExcitement.excitementAppealBonus = 60;
            else
                eContestExcitement.excitementAppealBonus = 10;
        }
        else
        {
            eContestExcitement.excitementAppealBonus = 0;
        }

        rnd = Random() % (CONTESTANT_COUNT - 1);
        for (i = 0; i < CONTESTANT_COUNT; i++)
        {
            if (i != contestant)
            {
                if (rnd == 0)
                    break;
                rnd--;
            }
        }
        eContestantStatus[contestant].contestantAnimTarget = i;
    }
}

void SetContestantEffectStringID(u8 contestant, u8 effectStringId)
{
    eContestantStatus[contestant].effectStringId = effectStringId;
}

void SetContestantEffectStringID2(u8 contestant, u8 effectStringId)
{
    eContestantStatus[contestant].effectStringId2 = effectStringId;
}

void SetStartledString(u8 contestant, u8 jam)
{
    if      (jam >= 60)
        SetContestantEffectStringID(contestant, CONTEST_STRING_TRIPPED_OVER);
    else if (jam >= 40)
        SetContestantEffectStringID(contestant, CONTEST_STRING_LEAPT_UP);
    else if (jam >= 30)
        SetContestantEffectStringID(contestant, CONTEST_STRING_UTTER_CRY);
    else if (jam >= 20)
        SetContestantEffectStringID(contestant, CONTEST_STRING_TURNED_BACK);
    else if (jam >= 10)
        SetContestantEffectStringID(contestant, CONTEST_STRING_LOOKED_DOWN);
}

void PrintAppealMoveResultText(u8 contestant, u8 stringId)
{
    StringCopy(gStringVar1, gContestMons[contestant].nickname);
    StringCopy(gStringVar2, gMoveNames[eContestantStatus[contestant].currMove]);
    if      (gContestMoves[eContestantStatus[eContestAppealResults.contestant].currMove].contestCategory == CONTEST_CATEGORY_COOL)
        StringCopy(gStringVar3, gText_Contest_Shyness);
    else if (gContestMoves[eContestantStatus[eContestAppealResults.contestant].currMove].contestCategory == CONTEST_CATEGORY_BEAUTY)
        StringCopy(gStringVar3, gText_Contest_Anxiety);
    else if (gContestMoves[eContestantStatus[eContestAppealResults.contestant].currMove].contestCategory == CONTEST_CATEGORY_CUTE)
        StringCopy(gStringVar3, gText_Contest_Laziness);
    else if (gContestMoves[eContestantStatus[eContestAppealResults.contestant].currMove].contestCategory == CONTEST_CATEGORY_SMART)
        StringCopy(gStringVar3, gText_Contest_Hesitancy);
    else
        StringCopy(gStringVar3, gText_Contest_Fear);
    StringExpandPlaceholders(gStringVar4, sAppealResultTexts[stringId]);
    ContestClearGeneralTextWindow();
    Contest_StartTextPrinter(&gMenuWindow, gStringVar4, 776, 1, 15);
}

void MakeContestantNervous(u8 p)
{
    eContestantStatus[p].nervous = TRUE;
    eContestantStatus[p].currMove = MOVE_NONE;
}

// This function calculates the new turn order for the next round. The
// algorithm first checks for explicit turn assignments in the
// ContestantStatus::nextTurnOrder field of each contestant. The remaining
// turns are assigned such that the turn order will reverse.
//
// For example, if no pokemon have a defined nextTurnOrder, then the 4th
// will become 1st, the 3rd will become 2nd, etc.
//
// Note: This function assumes that multiple pokemon cannot have the same
// nextTurnOrder value.
void ApplyNextTurnOrder(void)
{
    u8 nextContestant = 0;
    s32 i;
    s32 j;
    u8 newTurnOrder[CONTESTANT_COUNT];
    bool8 isContestantOrdered[CONTESTANT_COUNT];

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        newTurnOrder[i] = gContestantTurnOrder[i];
        isContestantOrdered[i] = FALSE;
    }

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        for (j = 0; j < CONTESTANT_COUNT; j++)
        {
            if (eContestantStatus[j].nextTurnOrder == i)
            {
                newTurnOrder[j] = i;
                isContestantOrdered[j] = TRUE;
                break;
            }
        }
        if (j == CONTESTANT_COUNT)
        {
            for (j = 0; j < CONTESTANT_COUNT; j++)
            {
                if (isContestantOrdered[j] == FALSE && eContestantStatus[j].nextTurnOrder == CONTESTANT_NONE)
                {
                    nextContestant = j;
                    j++;
                    break;
                }
            }
            for (; j < CONTESTANT_COUNT; j++)
            {
                if (isContestantOrdered[j] == FALSE && eContestantStatus[j].nextTurnOrder == CONTESTANT_NONE
                    && gContestantTurnOrder[nextContestant] > gContestantTurnOrder[j])
                    nextContestant = j;
            }
            newTurnOrder[nextContestant] = i;
            isContestantOrdered[nextContestant] = TRUE;
        }
    }

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        eContestAppealResults.turnOrder[i] = newTurnOrder[i];
        eContestantStatus[i].nextTurnOrder = CONTESTANT_NONE;
        eContestantStatus[i].turnOrderMod = 0;
        gContestantTurnOrder[i] = newTurnOrder[i];
    }
}

static void SpriteCB_JudgeSpeechBubble(struct Sprite *sprite)
{
    if (sprite->data[1]++ > 84)
    {
        sprite->data[1] = 0;
        sprite->invisible = TRUE;
        sprite->callback = SpriteCallbackDummy;
        eContest.waitForJudgeSpeechBubble = FALSE;
    }
}

void DoJudgeSpeechBubble(u8 symbolId)
{
    u8 spriteId = eContest.judgeSpeechBubbleSpriteId;

    switch (symbolId)
    {
    case JUDGE_SYMBOL_SWIRL:
    case JUDGE_SYMBOL_SWIRL_UNUSED:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0];
        PlaySE(SE_FAILURE);
        break;
    case JUDGE_SYMBOL_ONE_EXCLAMATION:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 4;
        PlaySE(SE_SUCCESS);
        break;
    case JUDGE_SYMBOL_TWO_EXCLAMATIONS:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 8;
        PlaySE(SE_SUCCESS);
        break;
    case JUDGE_SYMBOL_NUMBER_ONE_UNUSED:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 12;
        PlaySE(SE_WARP_IN);
        break;
    case JUDGE_SYMBOL_NUMBER_ONE:  // exactly the same as case 4
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 12;
        PlaySE(SE_WARP_IN);
        break;
    case JUDGE_SYMBOL_NUMBER_FOUR:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 16;
        PlaySE(SE_WARP_IN);
        break;
    case JUDGE_SYMBOL_STAR:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 24;
        PlaySE(SE_M_HEAL_BELL);
        break;
    case JUDGE_SYMBOL_QUESTION_MARK:
    default:
        gSprites[spriteId].oam.tileNum = gSprites[spriteId].data[0] + 20;
        PlaySE(SE_WARP_IN);
        break;
    }
    gSprites[spriteId].data[1] = 0;
    gSprites[spriteId].invisible = FALSE;
    gSprites[spriteId].callback = SpriteCB_JudgeSpeechBubble;
    eContest.waitForJudgeSpeechBubble = TRUE;
}

void UpdateApplauseMeter(void)
{
    s32 i;

    for (i = 0; i < APPLAUSE_METER_SIZE; i++)
    {
        const u8 *src;

        if (i < eContest.applauseLevel)
            src = gContestApplauseMeterGfx + 64;
        else
            src = gContestApplauseMeterGfx;
        CpuCopy32(src,      (void *)(OBJ_VRAM0 + (gSprites[eContest.applauseMeterSpriteId].oam.tileNum + 17 + i) * TILE_SIZE_4BPP), TILE_SIZE_4BPP);
        CpuCopy32(src + TILE_SIZE_4BPP, (void *)(OBJ_VRAM0 + (gSprites[eContest.applauseMeterSpriteId].oam.tileNum + 25 + i) * TILE_SIZE_4BPP), TILE_SIZE_4BPP);
        if (eContest.applauseLevel > APPLAUSE_METER_SIZE - 1)
            StartApplauseOverflowAnimation();
    }
}

UNUSED
void PrintUnusedContestTensionText(void)
{
    u8 text[20];
    StringCopy(text, gText_Tension);
    Text_InitWindowAndPrintText(&gWindowTemplate_Contest_MoveDescription, text, 680, 0, 0);
}

s8 Contest_GetMoveExcitement(u16 move)
{
    return sContestExcitementTable[gSpecialVar_ContestCategory][gContestMoves[move].contestCategory];
}

// Launches crowd movement task, maybe
static u8 StartApplauseOverflowAnimation(void)
{
    u8 taskId = CreateTask(Task_ApplauseOverflowAnimation, 10);

    gTasks[taskId].data[1] = 1;
    gTasks[taskId].data[2] = IndexOfSpritePaletteTag(TAG_APPLAUSE_METER);
    return taskId;
}

static void Task_ApplauseOverflowAnimation(u8 taskId)
{
    if (++gTasks[taskId].data[0] == 1)
    {
        gTasks[taskId].data[0] = 0;
        if (gTasks[taskId].data[3] == 0)
            gTasks[taskId].data[4]++;
        else
            gTasks[taskId].data[4]--;
        BlendPalette(OBJ_PLTT_ID(gTasks[taskId].data[2]) + 8, 1, gTasks[taskId].data[4], RGB_WHITE);
        if (gTasks[taskId].data[4] == 0 || gTasks[taskId].data[4] == 16)
        {
            gTasks[taskId].data[3] ^= 1;
            if (eContest.applauseLevel < APPLAUSE_METER_SIZE)
            {
                BlendPalette(OBJ_PLTT_ID(gTasks[taskId].data[2]) + 8, 1, 0, RGB_RED);
                DestroyTask(taskId);
            }
        }
    }
}

void SlideApplauseMeterIn(void)
{
    CreateTask(Task_SlideApplauseMeterIn, 10);
    gSprites[eContest.applauseMeterSpriteId].x2 = -70;
    gSprites[eContest.applauseMeterSpriteId].invisible = FALSE;
    eContest.applauseMeterIsMoving = TRUE;
}

static void Task_SlideApplauseMeterIn(u8 taskId)
{
    struct Sprite *sprite = &gSprites[eContest.applauseMeterSpriteId];

    gTasks[taskId].data[10] += Q_8_8(6.5);
    sprite->x2 += gTasks[taskId].data[10] >> 8;
    gTasks[taskId].data[10] = gTasks[taskId].data[10] & 0xFF;
    if (sprite->x2 > 0)
        sprite->x2 = 0;
    if (sprite->x2 == 0)
    {
        eContest.applauseMeterIsMoving = FALSE;
        DestroyTask(taskId);
    }
}

void SlideApplauseMeterOut(void)
{
    if (gSprites[eContest.applauseMeterSpriteId].invisible == TRUE)
    {
        eContest.applauseMeterIsMoving = FALSE;
    }
    else
    {
        CreateTask(Task_SlideApplauseMeterOut, 10);
        gSprites[eContest.applauseMeterSpriteId].x2 = 0;
        eContest.applauseMeterIsMoving = TRUE;
    }
}

static void Task_SlideApplauseMeterOut(u8 taskId)
{
    struct Sprite *sprite = &gSprites[eContest.applauseMeterSpriteId];

    gTasks[taskId].data[10] += Q_8_8(6.5);
    sprite->x2 -= gTasks[taskId].data[10] >> 8;
    gTasks[taskId].data[10] = gTasks[taskId].data[10] & 0xFF;
    if (sprite->x2 < -70)
        sprite->x2 = -70;
    if (sprite->x2 == -70)
    {
        sprite->invisible = TRUE;
        eContest.applauseMeterIsMoving = FALSE;
        DestroyTask(taskId);
    }
}

void ShowAndUpdateApplauseMeter(s8 unused)
{
    u8 taskId = CreateTask(Task_ShowAndUpdateApplauseMeter, 5);

    gTasks[taskId].data[0] = unused;
    eContest.isShowingApplauseMeter = TRUE;
}

static void Task_ShowAndUpdateApplauseMeter(u8 taskId)
{
    switch (gTasks[taskId].data[10])
    {
    case 0:
        SlideApplauseMeterIn();
        gTasks[taskId].data[10]++;
        break;
    case 1:
        if (!eContest.applauseMeterIsMoving)
        {
            nullsub_18(gTasks[taskId].data[0]);
            gTasks[taskId].data[10]++;
        }
        break;
    case 2:
        if (gTasks[taskId].data[11]++ > 20)
        {
            gTasks[taskId].data[11] = 0;
            UpdateApplauseMeter();
            eContest.isShowingApplauseMeter = FALSE;
            DestroyTask(taskId);
        }
        break;
    }
}

UNUSED
static void UNUSED HideApplauseMeterNoAnim(void)
{
    gSprites[eContest.applauseMeterSpriteId].x2 = 0;
    gSprites[eContest.applauseMeterSpriteId].invisible = FALSE;
}

UNUSED
static void UNUSED ShowApplauseMeterNoAnim(void)
{
    gSprites[eContest.applauseMeterSpriteId].invisible = TRUE;
}

void AnimateAudience(void)
{
    CreateTask(Task_AnimateAudience, 15);
    eContest.animatingAudience = TRUE;
}

#define tDelay  data[10]
#define tFrame  data[11]
#define tCycles data[12]

static void Task_AnimateAudience(u8 taskId)
{
    if (gTasks[taskId].tDelay++ > 6)
    {
#ifndef NONMATCHING
        register struct Task *task asm("r0");
        register u32 r4 asm("r4") = taskId * 4;
#endif

        gTasks[taskId].tDelay = 0;
        if (gTasks[taskId].tFrame == 0)
        {
            DmaCopy32Defvars(3, eContestAudienceFrame2_Gfx, BG_SCREEN_ADDR(4), 0x1000);
        }
        else
        {
            DmaCopy32Defvars(3, eUnzippedContestAudience_Gfx, BG_SCREEN_ADDR(4), 0x1000);
            gTasks[taskId].tCycles++;
        }

#ifdef NONMATCHING
        gTasks[taskId].tFrame ^= 1;
        if (gTasks[taskId].tCycles == 9)
#else
        // Why won't this match the normal way?
        asm("add %0, %1, #0\n\t"
            "add %0, %3\n\t"
            "lsl %0, #3\n\t"
            "add %0, %2\n\t"
        : "=r"(task):"r"(r4),"r"(gTasks),"r"(taskId));

        task->tFrame ^= 1;
        if (task->tCycles == 9)
#endif
        {
            eContest.animatingAudience = FALSE;
            DestroyTask(taskId);
        }
    }
}

#undef tDelay
#undef tFrame
#undef tCycles

#define tBlendColor       data[0]
#define tBlendCoeff       data[1]
#define tBlendDir         data[2]
#define tTargetBlendCoeff data[3]
#define tBlendDelay       data[10]

void BlendAudienceBackground(s8 excitementDir, s8 blendDir)
{
    u8 taskId = CreateTask(Task_BlendAudienceBackground, 10);
    u16 blendColor;
    u8 blendCoeff;
    u8 targetBlendCoeff;

    if (excitementDir > 0)
    {
        blendColor = RGB(30, 27, 8);
        if (blendDir > 0)
        {
            blendCoeff = 0;
            targetBlendCoeff = eContest.applauseLevel * 3;
        }
        else
        {
            blendCoeff = eContest.applauseLevel * 3;
            targetBlendCoeff = 0;
        }
    }
    else
    {
        blendColor = RGB_BLACK;
        if (blendDir > 0)
        {
            blendCoeff = 0;
            targetBlendCoeff = 12;
        }
        else
        {
            blendCoeff = 12;
            targetBlendCoeff = 0;
        }
    }
    gTasks[taskId].tBlendColor = blendColor;
    gTasks[taskId].tBlendCoeff = blendCoeff;
    gTasks[taskId].tBlendDir = blendDir;
    gTasks[taskId].tTargetBlendCoeff = targetBlendCoeff;
    // Because this isn't set to TRUE here, the main task doesn't wait for the color blend
    // Unclear if this was intentional or not (perhaps waiting added too much delay). In any case it does nothing now
    eContest.waitForAudienceBlend = FALSE;
}

static void Task_BlendAudienceBackground(u8 taskId)
{
    if (gTasks[taskId].tBlendDelay++ >= 0)
    {
        gTasks[taskId].tBlendDelay = 0;
        if (gTasks[taskId].tBlendDir > 0)
            gTasks[taskId].tBlendCoeff++;
        else
            gTasks[taskId].tBlendCoeff--;
        BlendPalette(BG_PLTT_ID(1) + 1, 1, gTasks[taskId].tBlendCoeff, gTasks[taskId].tBlendColor);
        BlendPalette(BG_PLTT_ID(1) + 10, 1, gTasks[taskId].tBlendCoeff, gTasks[taskId].tBlendColor);
        if (gTasks[taskId].tBlendCoeff == gTasks[taskId].tTargetBlendCoeff)
        {
            DestroyTask(taskId);
            eContest.waitForAudienceBlend = FALSE;
        }
    }
}

#undef tBlendColor
#undef tBlendCoeff
#undef tBlendDir
#undef tTargetBlendCoeff
#undef tBlendDelay

void ShowHideNextTurnGfx(bool8 show)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (eContestantStatus[i].turnOrderMod != 0 && show)
        {
            CpuCopy32(
                GetTurnOrderNumberGfx(i),
                (void *)(OBJ_VRAM0 + (gSprites[eContestGfxState[i].nextTurnSpriteId].oam.tileNum + 5) * TILE_SIZE_4BPP),
                2 * TILE_SIZE_4BPP);
            gSprites[eContestGfxState[i].nextTurnSpriteId].y = sNextTurnSpriteYPositions[gContestantTurnOrder[i]];
            gSprites[eContestGfxState[i].nextTurnSpriteId].invisible = FALSE;
        }
        else
        {
            gSprites[eContestGfxState[i].nextTurnSpriteId].invisible = TRUE;
        }
    }
}

static const u8 *GetTurnOrderNumberGfx(u8 contestant)
{
    if (eContestantStatus[contestant].turnOrderMod != 1)
        return gContestNextTurnRandomGfx;
    else
        return gContestNextTurnNumbersGfx + eContestantStatus[contestant].nextTurnOrder * (2 * TILE_SIZE_4BPP);
}

void DrawUnnervedSymbols(void)
{
    s32 i;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        if (eContestAppealResults.unnervedPokes[i] != 0 && !Contest_IsMonsTurnDisabled(i))
        {
            u8 contestantOffset = gContestantTurnOrder[i] * 5 + 2;
            u16 symbolOffset = GetStatusSymbolTileOffset(i, STAT_SYMBOL_SWIRL);

            *(u16 *)(VRAM + 0xC000 + contestantOffset * 64 + 0x28) = symbolOffset;
            *(u16 *)(VRAM + 0xC000 + contestantOffset * 64 + 0x2A) = symbolOffset + 1;
            *(u16 *)(VRAM + 0xC000 + (contestantOffset + 1) * 64 + 0x28) = symbolOffset + 16;
            *(u16 *)(VRAM + 0xC000 + (contestantOffset + 1) * 64 + 0x2A) = symbolOffset + 17;
            PlaySE(SE_CONTEST_ICON_CHANGE);
        }
    }
}

bool8 IsContestantAllowedToCombo(u8 contestant)
{
    if (eContestantStatus[contestant].repeatedMove || eContestantStatus[contestant].nervous)
        return FALSE;
    else
        return TRUE;
}

void SetBgForCurtainDrop(void)
{
    s32 i;

    ((vBgCnt *)&REG_BG1CNT)->priority = 0;
    ((vBgCnt *)&REG_BG1CNT)->screenSize = 1;
    ((vBgCnt *)&REG_BG1CNT)->areaOverflowMode = 0;

    gBattle_BG1_X = DISPLAY_WIDTH;
    gBattle_BG1_Y = DISPLAY_HEIGHT;
    REG_BG1HOFS = DISPLAY_WIDTH;
    REG_BG1VOFS = DISPLAY_HEIGHT;

    DmaClear32(3, BG_SCREEN_ADDR(30), BG_SCREEN_SIZE * 2);
    LZDecompressVram(gContestCurtainTilemap, BG_SCREEN_ADDR(30));

    ((vBgCnt *)&REG_BG1CNT)->charBaseBlock = 0;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        gSprites[eContestGfxState[i].sliderHeartSpriteId].oam.priority = 1;
        gSprites[eContestGfxState[i].nextTurnSpriteId].oam.priority = 1;
    }

    ((vBgCnt *)&REG_BG2CNT)->priority = 1;
    ((vBgCnt *)&REG_BG0CNT)->priority = 1;
    ((vBgCnt *)&REG_BG1CNT)->screenSize = 2;
}

void UpdateContestantBoxOrder(void)
{
    s32 i;

    DmaClearLarge32(3, BG_CHAR_ADDR(2), 0x2000, 0x1000);
    DmaClear32(3, BG_SCREEN_ADDR(30), BG_SCREEN_SIZE * 2);

    gBattle_BG1_X = 0;
    gBattle_BG1_Y = 0;

    ((vBgCnt *)&REG_BG1CNT)->priority = 1;
    ((vBgCnt *)&REG_BG1CNT)->screenSize = 0;
    ((vBgCnt *)&REG_BG1CNT)->areaOverflowMode = 0;
    ((vBgCnt *)&REG_BG1CNT)->charBaseBlock = 2;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        gSprites[eContestGfxState[i].sliderHeartSpriteId].oam.priority = 0;
        gSprites[eContestGfxState[i].nextTurnSpriteId].oam.priority = 0;
    }
}

void Task_StartDropCurtainAtRoundEnd(u8 taskId)
{
    gBattle_BG1_X = 0;
    gBattle_BG1_Y = DISPLAY_HEIGHT;
    PlaySE12WithPanning(SE_CONTEST_CURTAIN_FALL, 0);
    gTasks[taskId].func = Task_UpdateCurtainDropAtRoundEnd;
}

static void Task_UpdateCurtainDropAtRoundEnd(u8 taskId)
{
    if ((s16)(gBattle_BG1_Y -= 7) < 0)
        gBattle_BG1_Y = 0;
    if (gBattle_BG1_Y == 0)  // Why cast?
    {
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].data[1] = 0;
        gTasks[taskId].data[2] = 0;
        gTasks[taskId].func = Task_ResetForNextRound;
    }
}

static void Task_ResetForNextRound(u8 taskId)
{
    s32 i;

    switch (gTasks[taskId].data[0])
    {
    case 0:
        for (i = 0; i < CONTESTANT_COUNT; i++)
            eContest.prevTurnOrder[i] = gContestantTurnOrder[i];
        FillContestantWindowBgs();
        UpdateBlendTaskContestantsData();
        DrawConditionStars();
        DrawContestantWindows();
        ShowHideNextTurnGfx(TRUE);
        UpdateSliderHeartSpriteYPositions();
        gTasks[taskId].data[0] = 1;
        break;
    case 1:
        if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
        {
            u8 taskId2;

            eContest.waitForLink = TRUE;
            if (IsPlayerLinkLeader())
                SetContestantStatusesForNextRound();
            taskId2 = CreateTask(Task_LinkContest_CommunicateAppealsState, 0);
            SetTaskFuncWithFollowupFunc(
                taskId2, Task_LinkContest_CommunicateAppealsState, Task_EndWaitForLink);
            ContestPrintLinkStandby();
            gTasks[taskId].data[0] = 2;
        }
        else
        {
            SetContestantStatusesForNextRound();
            gTasks[taskId].data[0] = 3;
        }
        break;
    case 2:
        if (!eContest.waitForLink)
            gTasks[taskId].data[0] = 3;
        break;
    case 3:
        DrawStatusSymbols();
        SwapMoveDescAndContestTilemaps();
        gTasks[taskId].data[0] = 0;
        gTasks[taskId].func = Task_WaitRaiseCurtainAtRoundEnd;
        break;
    }
}

static void Task_UpdateRaiseCurtainAtRoundEnd(u8 taskId)
{
    if ((s16)(gBattle_BG1_Y += 7) > DISPLAY_HEIGHT)
        gTasks[taskId].func = Task_UpdateContestantBoxOrder;
}

static void Task_WaitRaiseCurtainAtRoundEnd(u8 taskId)
{
    if (gTasks[taskId].data[2] < 10)
    {
        gTasks[taskId].data[2]++;
    }
    else
    {
        if (gTasks[taskId].data[1] == 0)
        {
            if (gTasks[taskId].data[0] == 16)
                gTasks[taskId].data[1]++;
            else
                gTasks[taskId].data[0]++;
        }
        else
        {
            if (gTasks[taskId].data[0] == 0)
            {
                gTasks[taskId].data[1] = 0;
                gTasks[taskId].data[2] = 0;
                gTasks[taskId].func = Task_StartRaiseCurtainAtRoundEnd;
            }
            else
            {
                gTasks[taskId].data[0]--;
            }
        }
    }
}

static void Task_StartRaiseCurtainAtRoundEnd(u8 taskId)
{
    if (gTasks[taskId].data[2] < 10)
    {
        gTasks[taskId].data[2]++;
    }
    else
    {
        gTasks[taskId].data[2] = 0;
        PlaySE12WithPanning(SE_CONTEST_CURTAIN_RISE, 0);
        gTasks[taskId].func = Task_UpdateRaiseCurtainAtRoundEnd;
    }
}

#define tAnimId data[0]

void AnimateSliderHearts(u8 animId)
{
    s32 i;
    u8 taskId;

    for (i = 0; i < CONTESTANT_COUNT; i++)
    {
        gSprites[eContestGfxState[i].sliderHeartSpriteId].oam.matrixNum = AllocOamMatrix();
        gSprites[eContestGfxState[i].sliderHeartSpriteId].oam.affineMode = ST_OAM_AFFINE_NORMAL;
        StartSpriteAffineAnim(&gSprites[eContestGfxState[i].sliderHeartSpriteId], animId);
        if (animId == SLIDER_HEART_ANIM_APPEAR)
        {
            AnimateSprite(&gSprites[eContestGfxState[i].sliderHeartSpriteId]);
            gSprites[eContestGfxState[i].sliderHeartSpriteId].invisible = FALSE;
        }
    }
    taskId = CreateTask(Task_WaitForSliderHeartAnim, 5);
    gTasks[taskId].tAnimId = animId;
    eContest.sliderHeartsAnimating = TRUE;
}

static void Task_WaitForSliderHeartAnim(u8 taskId)
{
    s32 i;

    if (gSprites[eContestGfxState[0].sliderHeartSpriteId].affineAnimEnded)
    {
        if ((u8)gTasks[taskId].tAnimId == SLIDER_HEART_ANIM_DISAPPEAR)
        {
            for (i = 0; i < CONTESTANT_COUNT; i++)
                gSprites[eContestGfxState[i].sliderHeartSpriteId].invisible = TRUE;
        }
        for (i = 0; i < CONTESTANT_COUNT; i++)
            FreeSpriteOamMatrix(&gSprites[eContestGfxState[i].sliderHeartSpriteId]);
        eContest.sliderHeartsAnimating = FALSE;
        DestroyTask(taskId);
    }
}

#undef tAnimId

u16 SanitizeMove(u16 move)
{
    if (move >= MOVES_COUNT)
        move = MOVE_POUND;
    return move;
}

static u16 SanitizeSpecies(u16 species)
{
    if (species >= NUM_SPECIES)
        species = SPECIES_NONE;
    return species;
}

void SetMoveSpecificAnimData(u8 contestant)
{
    s32 i;
    u16 move = SanitizeMove(eContestantStatus[contestant].currMove);
    u16 species = SanitizeSpecies(gContestMons[contestant].species);
    u8 targetContestant;

    memset(&gContestResources__moveAnim, 0, sizeof(gContestResources__moveAnim));
    ClearBattleAnimationVars();
    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        gBattleMonForms[i] = 0;
    switch (move)
    {
    case MOVE_CURSE:
        if (gSpeciesInfo[species].types[0] == TYPE_GHOST || gSpeciesInfo[species].types[1] == TYPE_GHOST)
            gAnimMoveTurn = 0;
        else
            gAnimMoveTurn = 1;
        break;
    case MOVE_TRANSFORM:
    case MOVE_ROLE_PLAY:
        targetContestant = eContestantStatus[contestant].contestantAnimTarget;
        gContestResources__moveAnim.targetSpecies = SanitizeSpecies(gContestMons[targetContestant].species);
        gContestResources__moveAnim.targetPersonality = gContestMons[targetContestant].personality;
        gContestResources__moveAnim.hasTargetAnim = TRUE;
        break;
    case MOVE_RETURN:
        gAnimFriendship = MAX_FRIENDSHIP;
        break;
    case MOVE_FRUSTRATION:
        gAnimFriendship = 0;
        break;
    case MOVE_SOLAR_BEAM:
    case MOVE_RAZOR_WIND:
    case MOVE_SKULL_BASH:
    case MOVE_SKY_ATTACK:
        if (eContest.moveAnimTurnCount == 0)
        {
            eContest.moveAnimTurnCount = 2;
            gAnimMoveTurn = 0;
        }
        else
        {
            gAnimMoveTurn = 1;
        }
        break;
    }
    SetBattleTargetSpritePosition();
}

void ClearMoveAnimData(UNUSED u8 contestant)
{
    memset(&gContestResources__moveAnim, 0, sizeof(gContestResources__moveAnim));
    if (eContest.moveAnimTurnCount != 0)
        eContest.moveAnimTurnCount--;
}

void SetMoveAnimAttackerData(u8 contestant)
{
    gContestResources__moveAnim.contestant = contestant;
    gContestResources__moveAnim.species = SanitizeSpecies(gContestMons[contestant].species);
    gContestResources__moveAnim.personality = gContestMons[contestant].personality;
    gContestResources__moveAnim.otId = gContestMons[contestant].otId;
}

void CreateInvisibleBattleTargetSprite(void)
{
    gBattlerSpriteIds[B_BATTLER_3] = CreateInvisibleSpriteWithCallback(SpriteCallbackDummy);
    InitSpriteAffineAnim(&gSprites[gBattlerSpriteIds[gBattlerTarget]]);
    SetBattleTargetSpritePosition();
}

static void SetBattleTargetSpritePosition(void)
{
    struct Sprite *sprite = &gSprites[gBattlerSpriteIds[B_BATTLER_3]];

    sprite->x2 = 0;
    sprite->y2 = 0;
    sprite->x = GetBattlerSpriteCoord(B_BATTLER_3, BATTLER_COORD_X);
    sprite->y = GetBattlerSpriteCoord(B_BATTLER_3, BATTLER_COORD_Y);
    sprite->invisible = TRUE;
}

void SetMoveTargetPosition(u16 move)
{
    switch (gBattleMoves[move].target)
    {
    case MOVE_TARGET_USER_OR_SELECTED:
    case MOVE_TARGET_USER:
        gBattlerTarget = B_BATTLER_2;
        break;
    case MOVE_TARGET_SELECTED:
    case MOVE_TARGET_RANDOM:
    case MOVE_TARGET_BOTH:
    case MOVE_TARGET_FOES_AND_ALLY:
    default:
        gBattlerTarget = B_BATTLER_3;
        break;
    }
}

bool8 SaveContestWinner(u8 rank)
{
    s32 i;
    u8 captionId = Random() % NUM_PAINTING_CAPTIONS;

    // Get the index of the winner among the contestants
    for (i = 0; i < CONTESTANT_COUNT - 1; i++)
    {
        if (gContestFinalStandings[i] == 0)
            break;
    }

    // Exit if attempting to save a Pokémon other than the player's to the museum
    if (rank == CONTEST_SAVE_FOR_MUSEUM && i != gContestPlayerMonIndex)
        return FALSE;

    // Adjust the random painting caption depending on the category
    switch (gSpecialVar_ContestCategory)
    {
    case CONTEST_CATEGORY_COOL:
        captionId += NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_COOL;
        break;
    case CONTEST_CATEGORY_BEAUTY:
        captionId += NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_BEAUTY;
        break;
    case CONTEST_CATEGORY_CUTE:
        captionId += NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_CUTE;
        break;
    case CONTEST_CATEGORY_SMART:
        captionId += NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_SMART;
        break;
    case CONTEST_CATEGORY_TOUGH:
        captionId += NUM_PAINTING_CAPTIONS * CONTEST_CATEGORY_TOUGH;
        break;
    }
    if (rank != CONTEST_SAVE_FOR_ARTIST)
    {
        // Save winner in the saveblock
        // Used to save any winner for the Contest Hall or the Museum
        // but excludes the temporary save used by the artist
        u8 saveIdx = GetContestWinnerSaveIdx(rank, TRUE);

        gSaveBlock1.contestWinners[saveIdx].personality = gContestMons[i].personality;
        gSaveBlock1.contestWinners[saveIdx].species = gContestMons[i].species;
        gSaveBlock1.contestWinners[saveIdx].trainerId = gContestMons[i].otId;
        StringCopy(gSaveBlock1.contestWinners[saveIdx].monName, gContestMons[i].nickname);
        StringCopy(gSaveBlock1.contestWinners[saveIdx].trainerName, gContestMons[i].trainerName);
        if (rank != CONTEST_SAVE_FOR_MUSEUM)
            gSaveBlock1.contestWinners[saveIdx].contestCategory = gSpecialVar_ContestCategory;
        else
            gSaveBlock1.contestWinners[saveIdx].contestCategory = captionId;
    }
    else
    {
        gCurContestWinner.personality = gContestMons[i].personality;
        gCurContestWinner.trainerId = gContestMons[i].otId;
        gCurContestWinner.species = gContestMons[i].species;
        StringCopy(gCurContestWinner.monName, gContestMons[i].nickname);
        if (gLinkContestFlags & LINK_CONTEST_FLAG_IS_LINK)
            StringCopy(gCurContestWinner.trainerName, gLinkPlayers[i].name);
        else
            StringCopy(gCurContestWinner.trainerName, gContestMons[i].trainerName);
        gCurContestWinner.contestCategory = captionId;
    }
    return TRUE;
}

// Rank is either a regular contest rank (for saving winners to show in the Contest Hall)
// Or one of two special IDs listed below (for saving winners to show in Museum, or from the artist)
// If just retrieving the index where the winner *would* go, shift is FALSE
// If actually preparing to insert the winner into the saveblock, shift is TRUE
u8 GetContestWinnerSaveIdx(u8 rank, bool8 shift)
{
    s32 i;

    switch (rank)
    {
    case CONTEST_RANK_NORMAL:
    case CONTEST_RANK_SUPER:
        return rank;
    case CONTEST_RANK_HYPER:
        if (shift)
        {
            for (i = CONTEST_WINNER_HYPER_3 - 1; i > CONTEST_WINNER_HYPER_1 - 1; i--)
                memcpy(&gSaveBlock1.contestWinners[i], &gSaveBlock1.contestWinners[i - 1], sizeof(struct ContestWinner));
        }
        return CONTEST_WINNER_HYPER_1 - 1;
    case CONTEST_RANK_MASTER:
        if (shift)
        {
            for (i = CONTEST_WINNER_MASTER_3 - 1; i > CONTEST_WINNER_MASTER_1 - 1; i--)
                memcpy(&gSaveBlock1.contestWinners[i], &gSaveBlock1.contestWinners[i - 1], sizeof(struct ContestWinner));
        }
        return CONTEST_WINNER_MASTER_1 - 1;
    default:
//  case CONTEST_SAVE_FOR_MUSEUM:
//  case CONTEST_SAVE_FOR_ARTIST:
        switch (gSpecialVar_ContestCategory)
        {
        case CONTEST_CATEGORY_COOL:
            return CONTEST_WINNER_MUSEUM_COOL - 1;
        case CONTEST_CATEGORY_BEAUTY:
            return CONTEST_WINNER_MUSEUM_BEAUTY - 1;
        case CONTEST_CATEGORY_CUTE:
            return CONTEST_WINNER_MUSEUM_CUTE - 1;
        case CONTEST_CATEGORY_SMART:
            return CONTEST_WINNER_MUSEUM_SMART - 1;
        case CONTEST_CATEGORY_TOUGH:
        default:
            return CONTEST_WINNER_MUSEUM_TOUGH - 1;
        }
    }
}

void ClearContestWinnerPicsInContestHall(void)
{
    s32 i;

    for (i = 0; i < MUSEUM_CONTEST_WINNERS_START; i++)
        gSaveBlock1.contestWinners[i] = gDefaultContestWinners[i];
}
