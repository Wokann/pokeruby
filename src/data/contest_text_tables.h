#if GERMAN
#include "text/german/contest/effect_descriptions.h"
#elif ITALIAN
#include "text/italian/contest/effect_descriptions.h"
#elif FRENCH
#include "text/french/contest/effect_descriptions.h"
#elif SPANISH
#include "text/spanish/contest/effect_descriptions.h"
#else
#include "text/contest/effect_descriptions.h"
#endif

const u8 *const gContestEffectDescriptionPointers[] =
{
    [CONTEST_EFFECT_HIGHLY_APPEALING]                      = gText_HighlyAppealingMove,
    [CONTEST_EFFECT_USER_MORE_EASILY_STARTLED]             = gText_UserMoreEasilyStartled,
    [CONTEST_EFFECT_GREAT_APPEAL_BUT_NO_MORE_MOVES]        = gText_GreatAppealButNoMoreToEnd,
    [CONTEST_EFFECT_REPETITION_NOT_BORING]                 = gText_UsedRepeatedlyWithoutBoringJudge,
    [CONTEST_EFFECT_AVOID_STARTLE_ONCE]                    = gText_AvoidStartledByOthersOnce,
    [CONTEST_EFFECT_AVOID_STARTLE]                         = gText_AvoidStartledByOthers,
    [CONTEST_EFFECT_AVOID_STARTLE_SLIGHTLY]                = gText_AvoidStartledByOthersLittle,
    [CONTEST_EFFECT_USER_LESS_EASILY_STARTLED]             = gText_UserLessLikelyStartled,
    [CONTEST_EFFECT_STARTLE_FRONT_MON]                     = gText_SlightlyStartleFrontMon,
    [CONTEST_EFFECT_SLIGHTLY_STARTLE_PREV_MONS]            = gText_SlightlyStartleAppealed,
    [CONTEST_EFFECT_STARTLE_PREV_MON]                      = gText_StartleAppealedBeforeUser,
    [CONTEST_EFFECT_STARTLE_PREV_MONS]                     = gText_StartleAllAppealed,
    [CONTEST_EFFECT_BADLY_STARTLE_FRONT_MON]               = gText_BadlyStartleFrontMon,
    [CONTEST_EFFECT_BADLY_STARTLE_PREV_MONS]               = gText_BadlyStartleAppealed,
    [CONTEST_EFFECT_STARTLE_PREV_MON_2]                    = gText_StartleAppealedBeforeUser2,
    [CONTEST_EFFECT_STARTLE_PREV_MONS_2]                   = gText_StartleAllAppealed2,
    [CONTEST_EFFECT_SHIFT_JUDGE_ATTENTION]                 = gText_ShiftJudgesAttentionFromOthers,
    [CONTEST_EFFECT_STARTLE_MON_WITH_JUDGES_ATTENTION]     = gText_StartleMonHasJudgesAttention,
    [CONTEST_EFFECT_JAMS_OTHERS_BUT_MISS_ONE_TURN]         = gText_JamOthersMissesTurn,
    [CONTEST_EFFECT_STARTLE_MONS_SAME_TYPE_APPEAL]         = gText_StartleMonsMadeSameTypeAppeal,
    [CONTEST_EFFECT_STARTLE_MONS_COOL_APPEAL]              = gText_BadlyStartleCoolAppeals,
    [CONTEST_EFFECT_STARTLE_MONS_BEAUTY_APPEAL]            = gText_BadlyStartleBeautyAppeals,
    [CONTEST_EFFECT_STARTLE_MONS_CUTE_APPEAL]              = gText_BadlyStartleCuteAppeals,
    [CONTEST_EFFECT_STARTLE_MONS_SMART_APPEAL]             = gText_BadlyStartleSmartAppeals,
    [CONTEST_EFFECT_STARTLE_MONS_TOUGH_APPEAL]             = gText_BadlyStartleToughAppeals,
    [CONTEST_EFFECT_MAKE_FOLLOWING_MON_NERVOUS]            = gText_MakeMonAfterUserNervous,
    [CONTEST_EFFECT_MAKE_FOLLOWING_MONS_NERVOUS]           = gText_MakeAllMonsAfterUserNervous,
    [CONTEST_EFFECT_WORSEN_CONDITION_OF_PREV_MONS]         = gText_WorsenConditionOfThoseMadeAppeals,
    [CONTEST_EFFECT_BADLY_STARTLES_MONS_IN_GOOD_CONDITION] = gText_BadlyStartleMonsGoodCondition,
    [CONTEST_EFFECT_BETTER_IF_FIRST]                       = gText_AppealGreatIfPerformedFirst,
    [CONTEST_EFFECT_BETTER_IF_LAST]                        = gText_AppealGreatIfPerformedLast,
    [CONTEST_EFFECT_APPEAL_AS_GOOD_AS_PREV_ONES]           = gText_AppealAsGoodAsThoseBeforeIt,
    [CONTEST_EFFECT_APPEAL_AS_GOOD_AS_PREV_ONE]            = gText_AppealAsGoodAsOneBeforeIt,
    [CONTEST_EFFECT_BETTER_WHEN_LATER]                     = gText_AppealBetterLaterItsPerformed,
    [CONTEST_EFFECT_QUALITY_DEPENDS_ON_TIMING]             = gText_AppealVariesDependingOnTiming,
    [CONTEST_EFFECT_BETTER_IF_SAME_TYPE]                   = gText_WorksWellIfSameTypeAsBefore,
    [CONTEST_EFFECT_BETTER_IF_DIFF_TYPE]                   = gText_WorksWellIfDifferentTypeAsBefore,
    [CONTEST_EFFECT_AFFECTED_BY_PREV_APPEAL]               = gText_AffectedByAppealInFront,
    [CONTEST_EFFECT_IMPROVE_CONDITION_PREVENT_NERVOUSNESS] = gText_UpsConditionHelpsPreventNervousness,
    [CONTEST_EFFECT_BETTER_WITH_GOOD_CONDITION]            = gText_AppealWorksWellIfConditionGood,
    [CONTEST_EFFECT_NEXT_APPEAL_EARLIER]                   = gText_NextAppealMadeEarlier,
    [CONTEST_EFFECT_NEXT_APPEAL_LATER]                     = gText_NextAppealMadeLater,
    [CONTEST_EFFECT_MAKE_SCRAMBLING_TURN_ORDER_EASIER]     = gText_TurnOrderMoreEasilyScrambled,
    [CONTEST_EFFECT_SCRAMBLE_NEXT_TURN_ORDER]              = gText_ScrambleOrderOfNextAppeals,
    [CONTEST_EFFECT_EXCITE_AUDIENCE_IN_ANY_CONTEST]        = gText_AppealExcitesAudienceInAnyContest,
    [CONTEST_EFFECT_BADLY_STARTLE_MONS_WITH_GOOD_APPEALS]  = gText_BadlyStartlesMonsGoodAppeals,
    [CONTEST_EFFECT_BETTER_WHEN_AUDIENCE_EXCITED]          = gText_AppealBestMoreCrowdExcited,
    [CONTEST_EFFECT_DONT_EXCITE_AUDIENCE]                  = gText_TemporarilyStopCrowdExcited,
};

#if GERMAN
#include "text/german/contest/combo_move_names.h"
#elif ITALIAN
#include "text/italian/contest/combo_move_names.h"
#elif FRENCH
#include "text/french/contest/combo_move_names.h"
#elif SPANISH
#include "text/spanish/contest/combo_move_names.h"
#else
#include "text/contest/combo_move_names.h"
#endif

// Unreferenced array of pointers to move names.
// All of the moves except Conversion are combo starters, so this may have
// been an early list of combo starters.
static const u8 *const sUnusedComboMoveNameTexts[] =
{
    gText_RainDance,
    gText_RainDance,
    gText_Rage,
    gText_FocusEnergy,
    gText_Hypnosis,
    gText_Softboiled,
    gText_HornAttack,
    gText_SwordsDance,
    gText_Conversion,
    gText_SunnyDay,
    gText_Rest2,
    gText_Vicegrip,
    gText_DefenseCurl,
    gText_LockOn,
};

#if GERMAN
#include "text/german/contest/move_types.h"
#elif ITALIAN
#include "text/italian/contest/move_types.h"
#elif FRENCH
#include "text/french/contest/move_types.h"
#elif SPANISH
#include "text/spanish/contest/move_types.h"
#else
#include "text/contest/move_types.h"
#endif

const u8 *const gContestMoveTypeTextPointers[] =
{
    [CONTEST_CATEGORY_COOL]   = gContestMoveTypeCoolText,
    [CONTEST_CATEGORY_BEAUTY] = gContestMoveTypeBeautyText,
    [CONTEST_CATEGORY_CUTE]   = gContestMoveTypeCuteText,
    [CONTEST_CATEGORY_SMART]  = gContestMoveTypeSmartText,
    [CONTEST_CATEGORY_TOUGH]  = gContestMoveTypeToughText,
};

#if GERMAN
#include "text/german/contest/appeal_messages.h"
#elif ITALIAN
#include "text/italian/contest/appeal_messages.h"
#elif FRENCH
#include "text/french/contest/appeal_messages.h"
#elif SPANISH
#include "text/spanish/contest/appeal_messages.h"
#else
#include "text/contest/appeal_messages.h"
#endif

static const u8 *const sUnusedAppealResultTexts[] =
{
    gText_ButAppealWasJammed,
    gText_FollowedAnotherMonsLead,
    gText_ButItMessedUp,
    gText_WentBetterThanUsual,
    gText_WentBetterThanUsual,
    gText_JudgeLookedAwayForSomeReason,
    gText_WorkedHardToBuildOnPastMistakes,
    gText_CantMakeAnyMoreMoves,
    gText_WorkedFrighteninglyWell,
    gText_WorkedHardAsStandoutMon,
    gText_JudgedLookedOnExpectantly,
    gText_WorkedRatherWell,
    gText_WorkedLittleBetterThanUsual,
};

#if GERMAN
#include "text/german/contest/round_results.h"
#elif ITALIAN
#include "text/italian/contest/round_results.h"
#elif FRENCH
#include "text/french/contest/round_results.h"
#elif SPANISH
#include "text/spanish/contest/round_results.h"
#else
#include "text/contest/round_results.h"
#endif

// Takes the .attentionLevel of a contestant as an index. Only 0-5 are used
static const u8 *const sRoundResultTexts[] =
{
    gText_MonFailedToStandOutAtAll,
    gText_MonDidntStandOutVeryMuch,
    gText_MonCaughtALittleAttention,
    gText_MonAttractedALotOfAttention,
    gText_MonCommandedTotalAttention,
    gText_MonHasntMadeItsAppeal,
};

#if GERMAN
#include "text/german/contest/round_messages.h"
#elif ITALIAN
#include "text/italian/contest/round_messages.h"
#elif FRENCH
#include "text/french/contest/round_messages.h"
#elif SPANISH
#include "text/spanish/contest/round_messages.h"
#else
#include "text/contest/round_messages.h"
#endif

static const u8 *const sUnusedRoundResultTexts[] =
{
    gText_JudgesViewsOnMonHeldFirm,
    gText_MonsXChangedPerceptions,
    gText_EmptyContestString,
    gText_MonsAppealEffectWoreOff,
    gText_SpecialAppealsEffectWoreOff,
    gText_EveryonesAppealsMadeToLookSame,
    gText_CheapenedMonsAppeal,
    gText_CheapenedAppealOfThoseAhead,
    gText_StoleAttentionAwayFromMon,
    gText_CheapenedMonsAppeal2,
    gText_SeverelyCheapenedOtherAppeals,
    gText_AnticipationSwelledForMonsAppealNext,
    gText_CheapenedAppealOfThoseAhead2,
    gText_CheapenedJudgesFavoriteAppeal,
    gText_AppealsOfOthersCheapenedByHalf,
    gText_StoodOutToMakeUpForBeingJammed,
    gText_CantParticipateInAppealsAnyMore,
    gText_TouchedJudgeForFantasticAppeal,
    gText_AnticipationRoseForUpcomingAppeals,
    gText_StoodOutAsMuchAsSpecialAppeals,
    gText_StoodOutAsMuchAsMon,
    gText_EmptyContestString,
    gText_EmptyContestString,
    gText_EmptyContestString,
    gText_JammedAppealsMadeEvenLessNoticeable,
    gText_EveryonesAppealsMadeSame,
};

#if GERMAN
#include "text/german/contest/appeal_results.h"
#elif ITALIAN
#include "text/italian/contest/appeal_results.h"
#elif FRENCH
#include "text/french/contest/appeal_results.h"
#elif SPANISH
#include "text/spanish/contest/appeal_results.h"
#else
#include "text/contest/appeal_results.h"
#endif

static const u8 *const sAppealResultTexts[] =
{
    [CONTEST_STRING_MORE_CONSCIOUS]            = gText_BecameMoreConsciousOfOtherMons,
    [CONTEST_STRING_NO_APPEAL]                 = gText_MonCantMakeAnAppealAfterThis,
    [CONTEST_STRING_SETTLE_DOWN]               = gText_SettledDownJustLittleBit,
    [CONTEST_STRING_OBLIVIOUS_TO_OTHERS]       = gText_BecameObliviousToOtherMons,
    [CONTEST_STRING_LESS_AWARE]                = gText_BecameLessAwareOfOtherMons,
    [CONTEST_STRING_STOPPED_CARING]            = gText_StoppedCaringAboutOtherMons,
    [CONTEST_STRING_STARTLE_ATTEMPT]           = gText_TriedToStartleOtherMons,
    [CONTEST_STRING_DAZZLE_ATTEMPT]            = gText_TriedToDazzleOthers,
    [CONTEST_STRING_JUDGE_LOOK_AWAY2]          = gText_JudgeLookedAwayFromMon,
    [CONTEST_STRING_UNNERVE_ATTEMPT]           = gText_TriedToUnnerveNextMon,
    [CONTEST_STRING_NERVOUS]                   = gText_MonBecameNervous,
    [CONTEST_STRING_UNNERVE_WAITING]           = gText_AppealTriedToUnnerveWaitingMons,
    [CONTEST_STRING_TAUNT_WELL]                = gText_TauntedMonsDoingWell,
    [CONTEST_STRING_REGAINED_FORM]             = gText_MonRegainedItsForm,
    [CONTEST_STRING_JAM_WELL]                  = gText_TriedToJamMonDoingWell,
    [CONTEST_STRING_HUSTLE_STANDOUT]           = gText_StandoutMonHustledEvenMore,
    [CONTEST_STRING_WORK_HARD_UNNOTICED]       = gText_LargelyUnnoticedMonWorkedHard,
    [CONTEST_STRING_WORK_BEFORE]               = gText_WorkedAsMuchAsMonBefore,
    [CONTEST_STRING_APPEAL_NOT_WELL]           = gText_MonsAppealDidNotGoWell,
    [CONTEST_STRING_WORK_PRECEDING]            = gText_WorkedAsMuchAsPrecedingMon,
    [CONTEST_STRING_APPEAL_NOT_WELL2]          = gText_MonsAppealDidNotGoWell2,
    [CONTEST_STRING_APPEAL_NOT_SHOWN_WELL]     = gText_MonsAppealDidNotGoWell3,
    [CONTEST_STRING_APPEAL_SLIGHTLY_WELL]      = gText_MonsAppealWentSlightlyWell,
    [CONTEST_STRING_APPEAL_PRETTY_WELL]        = gText_MonsAppealWentPrettyWell,
    [CONTEST_STRING_APPEAL_EXCELLENTLY]        = gText_MonsAppealWentExcellently,
    [CONTEST_STRING_APPEAL_DUD]                = gText_MonsAppealWasDud,
    [CONTEST_STRING_APPEAL_NOT_VERY_WELL]      = gText_MonsAppealDidNotWorkVeryWell,
    [CONTEST_STRING_APPEAL_SLIGHTLY_WELL2]     = gText_MonsAppealWentSlightlyWell2,
    [CONTEST_STRING_APPEAL_PRETTY_WELL2]       = gText_MonsAppealWentPrettyWell2,
    [CONTEST_STRING_APPEAL_VERY_WELL]          = gText_MonsAppealWentVeryWell,
    [CONTEST_STRING_APPEAL_EXCELLENTLY2]       = gText_MonsAppealWentExcellently2,
    [CONTEST_STRING_SAME_TYPE_GOOD]            = gText_SameTypeAsOneBeforeGood,
    [CONTEST_STRING_DIFF_TYPE_GOOD]            = gText_NotSameTypeAsOneBeforeGood,
    [CONTEST_STRING_STOOD_OUT_AS_MUCH]         = gText_StoodOutMuchMoreThanMonBefore,
    [CONTEST_STRING_NOT_AS_WELL]               = gText_DidntDoAsWellAsMonBefore,
    [CONTEST_STRING_CONDITION_ROSE]            = gText_MonsConditionRoseAboveUsual,
    [CONTEST_STRING_HOT_STATUS]                = gText_MonsHotStatusMadeGreatAppeal,
    [CONTEST_STRING_MOVE_UP_LINE]              = gText_MovedUpInLineForNextAppeal,
    [CONTEST_STRING_MOVE_BACK_LINE]            = gText_MovedBackInLineForNextAppeal,
    [CONTEST_STRING_SCRAMBLE_ORDER]            = gText_ScrambledUpOrderForNextTurn,
    [CONTEST_STRING_JUDGE_EXPECTANTLY2]        = gText_JudgeLookedAtMonExpectantly,
    [CONTEST_STRING_WENT_OVER_WELL]            = gText_AppealComboWentOverWell,
    [CONTEST_STRING_WENT_OVER_VERY_WELL]       = gText_AppealComboWentOverVeryWell,
    [CONTEST_STRING_APPEAL_COMBO_EXCELLENTLY]  = gText_AppealComboWentOverExcellently,
    [CONTEST_STRING_AVERT_GAZE]                = gText_MonManagedToAvertGaze,
    [CONTEST_STRING_AVOID_SEEING]              = gText_MonManagedToAvoidSeeingIt,
    [CONTEST_STRING_NOT_FAZED]                 = gText_MonIsntFazedByThatSortOfThing,
    [CONTEST_STRING_LITTLE_DISTRACTED]         = gText_MonBecameALittleDistracted,
    [CONTEST_STRING_ATTEMPT_STARTLE]           = gText_TriedToStartleOtherPokemon,
    [CONTEST_STRING_LOOKED_DOWN]               = gText_MonLookedDownOutOfDistraction,
    [CONTEST_STRING_TURNED_BACK]               = gText_MonTurnedBackOutOfDistraction,
    [CONTEST_STRING_UTTER_CRY]                 = gText_MonCouldntHelpUtteringCry,
    [CONTEST_STRING_LEAPT_UP]                  = gText_MonCouldntHelpLeapingUp,
    [CONTEST_STRING_TRIPPED_OVER]              = gText_MonTrippedOutOfDistraction,
    [CONTEST_STRING_MESSED_UP2]                = gText_ButItMessedUp2,
    [CONTEST_STRING_FAILED_TARGET_NERVOUS]     = gText_ButItFailedToMakeTargetNervous,
    [CONTEST_STRING_FAILED_ANYONE_NERVOUS]     = gText_ButItFailedToMakeAnyoneNervous,
    [CONTEST_STRING_IGNORED]                   = gText_ButItWasIgnored,
    [CONTEST_STRING_NO_CONDITION_IMPROVE]      = gText_CouldntImproveItsCondition,
    [CONTEST_STRING_BAD_CONDITION_WEAK_APPEAL] = gText_BadConditionResultedInWeakAppeal,
    [CONTEST_STRING_UNAFFECTED]                = gText_MonWasUnaffected,
    [CONTEST_STRING_ATTRACTED_ATTENTION]       = gText_AttractedCrowdsAttention,
};

#if GERMAN
#include "text/german/contest/conditions.h"
#elif ITALIAN
#include "text/italian/contest/conditions.h"
#elif FRENCH
#include "text/french/contest/conditions.h"
#elif SPANISH
#include "text/spanish/contest/conditions.h"
#else
#include "text/contest/conditions.h"
#endif

static const u8 *const sContestConditions[] =
{
    [CONTEST_CATEGORY_COOL]   = gText_Contest_Coolness,
    [CONTEST_CATEGORY_BEAUTY] = gText_Contest_Beauty,
    [CONTEST_CATEGORY_CUTE]   = gText_Contest_Cuteness,
    [CONTEST_CATEGORY_SMART]  = gText_Contest_Smartness,
    [CONTEST_CATEGORY_TOUGH]  = gText_Contest_Toughness,
};

#if GERMAN
#include "text/german/contest/invalid_moves.h"
#elif ITALIAN
#include "text/italian/contest/invalid_moves.h"
#elif FRENCH
#include "text/french/contest/invalid_moves.h"
#elif SPANISH
#include "text/spanish/contest/invalid_moves.h"
#else
#include "text/contest/invalid_moves.h"
#endif

static const u8 *const sInvalidContestMoveNames[] =
{
    [CONTEST_CATEGORY_COOL]    = gText_CoolMove,
    [CONTEST_CATEGORY_BEAUTY]  = gText_BeautyMove,
    [CONTEST_CATEGORY_CUTE]    = gText_CuteMove,
    [CONTEST_CATEGORY_SMART]   = gText_SmartMove,
    [CONTEST_CATEGORY_TOUGH]   = gText_ToughMove,
    [CONTEST_CATEGORIES_COUNT] = gText_3QuestionMarks,
};

#if GERMAN
#include "text/german/contest/results.h"
#elif ITALIAN
#include "text/italian/contest/results.h"
#elif FRENCH
#include "text/french/contest/results.h"
#elif SPANISH
#include "text/spanish/contest/results.h"
#else
#include "text/contest/results.h"
#endif
