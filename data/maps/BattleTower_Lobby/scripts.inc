BattleTower_Lobby_MapScripts:: @ 816027E
	map_script MAP_SCRIPT_ON_RESUME, BattleTower_Lobby_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, BattleTower_Lobby_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower_Lobby_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, BattleTower_Lobby_OnWarp
	.byte 0

BattleTower_Lobby_OnResume:: @ 8160293
	special TryHideBattleTowerReporter
	call BattleTower_Lobby_EventScript_RefreshShieldAwardMan
	end

BattleTower_Lobby_EventScript_RefreshShieldAwardMan:: @ 816029C
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_UPDATE_BEST_STREAK_STAT
	special SetBattleTowerProperty
	goto_if_set FLAG_RECEIVED_GOLD_SHIELD, BattleTower_Lobby_EventScript_HideShieldAwardMan
	goto_if_set FLAG_RECEIVED_SILVER_SHIELD, BattleTower_Lobby_EventScript_TryShowGoldShieldAwardMan
	specialvar VAR_0x8007, GetBestBattleTowerStreak
	compare VAR_0x8007, 50
	goto_if_lt BattleTower_Lobby_EventScript_HideShieldAwardMan
	clearflag FLAG_HIDE_AWARD_MAN_BATTLE_TOWER
	special TryInitBattleTowerAwardManObjectEvent
	return

BattleTower_Lobby_EventScript_TryShowGoldShieldAwardMan:: @ 81602CD
	specialvar VAR_0x8007, GetBestBattleTowerStreak
	compare VAR_0x8007, 100
	goto_if_lt BattleTower_Lobby_EventScript_HideShieldAwardMan
	clearflag FLAG_HIDE_AWARD_MAN_BATTLE_TOWER
	special TryInitBattleTowerAwardManObjectEvent
	return

BattleTower_Lobby_EventScript_HideShieldAwardMan:: @ 81602E4
	setflag FLAG_HIDE_AWARD_MAN_BATTLE_TOWER
	return

BattleTower_Lobby_OnTransition:: @ 81602E8
	call BattleTower_Lobby_EventScript_ShowOrHideReporter
	end

BattleTower_Lobby_OnWarp:: @ 81602EE
	map_script_2 VAR_TEMP_1, 0, BattleTower_Lobby_EventScript_PlayerFaceNorth
	.2byte 0

BattleTower_Lobby_EventScript_PlayerFaceNorth:: @ 81602F8
	setvar VAR_TEMP_1, 1
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

BattleTower_Lobby_OnFrame:: @ 8160302
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, 0, BattleTower_Lobby_EventScript_GetChallengeStatus
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_SAVING, BattleTower_Lobby_EventScript_QuitWithoutSaving
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_WON, BattleTower_Lobby_EventScript_WonChallenge
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_LOST, BattleTower_Lobby_EventScript_LostChallenge
	map_script_2 VAR_TEMP_CHALLENGE_STATUS, CHALLENGE_STATUS_PAUSED, BattleTower_Lobby_EventScript_ResumeChallenge
	.2byte 0

BattleTower_Lobby_EventScript_GetChallengeStatus:: @ 816032C
	special SetBattleTowerLobbyState
	end

BattleTower_Lobby_EventScript_QuitWithoutSaving:: @ 8160330
	lock
	faceplayer
	msgbox BattleTower_Lobby_Text_DidntSaveBeforeQuitting, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 5
	release
	end

BattleTower_Lobby_EventScript_WonChallenge:: @ 8160342
	lock
	faceplayer
	message BattleTower_Lobby_Text_CongratsBeatenSeven
	waitmessage
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_CHALLENGE_STATUS
	special BattleTowerUtil
	compare VAR_RESULT, BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL
	goto_if_eq BattleTower_Lobby_EventScript_HandleChallengeRecordAndPrize
	special AwardBattleTowerRibbons
	goto_if_eq VAR_RESULT, FALSE, BattleTower_Lobby_EventScript_HandleChallengeRecordAndPrize
	message BattleTower_Lobby_Text_HereAreSomeRibbons
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox BattleTower_Lobby_Text_PutRibbonOnMons, MSGBOX_DEFAULT

BattleTower_Lobby_EventScript_HandleChallengeRecordAndPrize:: @ 816037D
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SKIP_PROGRESS_SAVE
	special BattleTowerUtil
	compare VAR_RESULT, 1
	goto_if_eq BattleTower_Lobby_EventScript_GiveChallengePrize
	message BattleTower_Lobby_Text_RecordWillBeSaved
	waitmessage
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SAVE_WIN_STREAK
	special SetBattleTowerProperty
	special DetermineBattleTowerPrize
	setvar VAR_0x8004, BATTLE_TOWER_SAVE_KEEP_STATUS
	special SaveBattleTowerProgress
	playse SE_SAVE
	waitse

BattleTower_Lobby_EventScript_GiveChallengePrize:: @ 81603AD
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_CHALLENGE_STATUS
	setvar VAR_0x8005, BATTLE_TOWER_CHALLENGE_STATUS_BETWEEN_CHALLENGES
	special SetBattleTowerProperty
	message BattleTower_Lobby_Text_EarnedFabulousPrize
	waitmessage
	special GiveBattleTowerPrize
	switch VAR_RESULT
	case FALSE, BattleTower_Lobby_EventScript_ChallengePrizeBagFull
	message BattleTower_Lobby_Text_ReceivedPrize
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_GET_WIN_STREAK
	special BattleTowerUtil
	goto_if_ne VAR_RESULT, 49, BattleTower_Lobby_EventScript_LookForwardToChallenge
	msgbox BattleTower_Lobby_Text_AboutToFace50thTrainer, MSGBOX_DEFAULT

BattleTower_Lobby_EventScript_LookForwardToChallenge:: @ 81603F8
	msgbox BattleTower_Lobby_Text_LookForwardToAnotherChallenge, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 5
	release
	end

BattleTower_Lobby_EventScript_ChallengePrizeBagFull:: @ 8160408
	msgbox BattleTower_Lobby_Text_BagFullMakeRoom, MSGBOX_DEFAULT
	waitmessage
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 5
	release
	end

BattleTower_Lobby_EventScript_LostChallenge:: @ 8160419
	lock
	faceplayer
	message BattleTower_Lobby_Text_ThankYouForPlaying
	waitmessage
	message BattleTower_Lobby_Text_RecordWillBeSaved
	waitmessage
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SAVE_WIN_STREAK
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_CHALLENGE_STATUS_INACTIVE
	special SaveBattleTowerProgress
	playse SE_SAVE
	waitse
	msgbox BattleTower_Lobby_Text_LookForwardToAnotherChallenge, MSGBOX_DEFAULT
	closemessage
	setvar VAR_TEMP_CHALLENGE_STATUS, 5
	release
	end

BattleTower_Lobby_EventScript_ResumeChallenge:: @ 816044B
	lock
	faceplayer
	setvar VAR_BRAVO_TRAINER_BATTLE_TOWER_ON, TRUE
	message BattleTower_Lobby_Text_WeveBeenWaitingForYou
	waitmessage
	message BattleTower_Lobby_Text_ProgressWillBeSaved
	waitmessage
	setvar VAR_0x8004, BATTLE_TOWER_CHALLENGE_STATUS_IN_PROGRESS
	special SaveBattleTowerProgress
	playse SE_SAVE
	waitse
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SKIP_PROGRESS_SAVE
	setvar VAR_0x8005, 0
	special SetBattleTowerProperty
	setvar VAR_TEMP_CHALLENGE_STATUS, 5
	special SavePlayerParty
	special SetBattleTowerParty
	msgbox BattleTower_Lobby_Text_DirectYouToBattleRoom, MSGBOX_DEFAULT
	closemessage
	call BattleTower_Lobby_EventScript_WalkToElevator
	warp MAP_BATTLE_TOWER_ELEVATOR, WARP_ID_NONE, 1, 6
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	waitstate

BattleTower_Lobby_EventScript_SinglesAttendant:: @ 816049E
	lock
	faceplayer
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_CHALLENGE_STATUS
	special BattleTowerUtil
	compare VAR_RESULT, BATTLE_TOWER_CHALLENGE_STATUS_PRIZE_BAG_FULL
	goto_if_eq BattleTower_Lobby_EventScript_WonChallenge
	special SavePlayerParty
	msgbox BattleTower_Lobby_Text_WelcomSingleBattle, MSGBOX_DEFAULT

BattleTower_Lobby_EventScript_AskEnterSinglesChallenge:: @ 81604BE
	message BattleTower_Lobby_Text_TakeSinglesChallenge
	waitmessage
	multichoice 15, 6, MULTI_CHALLENGEINFO, FALSE
	switch VAR_RESULT
	case 0, BattleTower_Lobby_EventScript_TryEnterSinglesChallenge
	case 1, BattleTower_Lobby_EventScript_ExplainSinglesChallenge
	case 2, BattleTower_Lobby_EventScript_CancelChallenge
	case MULTI_B_PRESSED, BattleTower_Lobby_EventScript_CancelChallenge

BattleTower_Lobby_EventScript_TryEnterSinglesChallenge:: @ 81604FA
	message BattleTower_Lobby_Text_WhichLevelMode
	waitmessage
	multichoice 18, 6, MULTI_LEVEL_MODE, FALSE
	switch VAR_RESULT
	case 2, BattleTower_Lobby_EventScript_CancelChallenge
	case MULTI_B_PRESSED, BattleTower_Lobby_EventScript_CancelChallenge
	special CheckBattleTowerPartyIneligibility
	goto_if_eq VAR_0x8004, TRUE, BattleTower_Lobby_EventScript_NotEnoughValidMons
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_LVL_MODE
	copyvar VAR_0x8005, VAR_RESULT
	copyvar VAR_0x8006, VAR_RESULT
	special SetBattleTowerProperty
	msgbox BattleTower_Lobby_Text_PleaseSelectMons, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	special ChoosePartyForBattleTower
	waitstate
	goto_if_eq VAR_RESULT, FALSE, BattleTower_Lobby_EventScript_LoadPartyCancelChallenge
	msgbox BattleTower_Lobby_Text_OkayToSaveBeforeEntering, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_Lobby_EventScript_LoadPartyCancelChallenge
	case YES, BattleTower_Lobby_EventScript_SaveBeforeSinglesChallenge
	case MULTI_B_PRESSED, BattleTower_Lobby_EventScript_LoadPartyCancelChallenge

BattleTower_Lobby_EventScript_SaveBeforeSinglesChallenge:: @ 8160587
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SAVE_PARTY
	special SetBattleTowerProperty
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_RESET_STREAK
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_CHALLENGE_STATUS
	setvar VAR_0x8005, BATTLE_TOWER_CHALLENGE_STATUS_IN_PROGRESS
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SKIP_PROGRESS_SAVE
	setvar VAR_0x8005, 0
	special SetBattleTowerProperty
	special LoadPlayerParty
	closemessage
	delay 2
	call Common_EventScript_SaveGame
	setvar VAR_TEMP_CHALLENGE_STATUS, 5
	erasebox 0, 0, 15, 10
	goto_if_eq VAR_RESULT, FALSE, BattleTower_Lobby_EventScript_CancelChallengeSaveFailed
	incrementgamestat GAME_STAT_ENTERED_BATTLE_TOWER
	special SavePlayerParty
	special SetBattleTowerParty
	setvar VAR_BRAVO_TRAINER_BATTLE_TOWER_ON, TRUE
	msgbox BattleTower_Lobby_Text_DirectYouToBattleRoom, MSGBOX_DEFAULT
	closemessage
	call BattleTower_Lobby_EventScript_WalkToElevator
	warp MAP_BATTLE_TOWER_ELEVATOR, WARP_ID_NONE, 1, 6
	setvar VAR_TEMP_CHALLENGE_STATUS, 0
	waitstate

BattleTower_Lobby_EventScript_ExplainSinglesChallenge:: @ 8160600
	msgbox BattleTower_Lobby_Text_ExplainSinglesChallenge, MSGBOX_DEFAULT
	goto BattleTower_Lobby_EventScript_AskEnterSinglesChallenge

BattleTower_Lobby_EventScript_NotEnoughValidMons:: @ 816060D
	switch VAR_RESULT
	case FRONTIER_LVL_50, BattleTower_Lobby_EventScript_NotEnoughValidMonsLv50Singles
	case FRONTIER_LVL_100, BattleTower_Lobby_EventScript_NotEnoughValidMonsLv100Singles

BattleTower_Lobby_EventScript_NotEnoughValidMonsLv50Singles:: @ 8160628
	msgbox BattleTower_Lobby_Text_NotEnoughValidMonsLv50Singles, MSGBOX_DEFAULT
	goto BattleTower_Lobby_EventScript_EndCancelChallenge

BattleTower_Lobby_EventScript_NotEnoughValidMonsLv100Singles:: @ 8160635
	msgbox BattleTower_Lobby_Text_NotEnoughValidMonsLv100Singles, MSGBOX_DEFAULT
	goto BattleTower_Lobby_EventScript_EndCancelChallenge

BattleTower_Lobby_EventScript_CancelChallengeSaveFailed:: @ 8160642
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_RESTORE_CHALLENGE_STATUS
	special SetBattleTowerProperty
	goto BattleTower_Lobby_EventScript_CancelChallenge

BattleTower_Lobby_EventScript_LoadPartyCancelChallenge:: @ 816064F
	special LoadPlayerParty

BattleTower_Lobby_EventScript_CancelChallenge:: @ 8160652
	msgbox BattleTower_Lobby_Text_LookForwardToAnotherChallenge, MSGBOX_DEFAULT
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_RESET_STREAK
	special SetBattleTowerProperty

BattleTower_Lobby_EventScript_EndCancelChallenge:: @ 8160662
	release
	end

BattleTower_Lobby_EventScript_WalkToElevator:: @ 8160664
	applymovement LOCALID_TOWER_ATTENDANT_SINGLES, BattleTower_Lobby_Movement_WalkToElevator
	applymovement LOCALID_PLAYER, BattleTower_Lobby_Movement_WalkToElevator
	waitmovement LOCALID_NONE
	opendoor 6, 1
	waitdooranim
	applymovement LOCALID_TOWER_ATTENDANT_SINGLES, BattleTower_Lobby_Movement_AttendantEnterElevator
	applymovement LOCALID_PLAYER, BattleTower_Lobby_Movement_PlayerEnterElevator
	waitmovement LOCALID_NONE
	closedoor 6, 1
	waitdooranim
	return

BattleTower_Lobby_Movement_WalkToElevator:: @ 8160693
	walk_up
	walk_up
	walk_up
	step_end

BattleTower_Lobby_Movement_AttendantEnterElevator:: @ 8160697
	walk_up
	set_invisible
	step_end

BattleTower_Lobby_Movement_PlayerEnterElevator:: @ 816069A
	walk_up
	walk_up
	set_invisible
	step_end

BattleTower_Lobby_Movement_UnusedEnterElevator: @ 816069E
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	set_invisible
	step_end

BattleTower_Lobby_EventScript_FeelingsMan:: @ 81606A5
	lock
	faceplayer
	msgbox BattleTower_Lobby_Text_DescribeFeelingsAboutBattleTower, MSGBOX_YESNO
	switch VAR_RESULT
	case YES, BattleTower_Lobby_EventScript_FeelingsBattleNow
	case NO, BattleTower_Lobby_EventScript_FeelingsWontTell
	release
	end

BattleTower_Lobby_EventScript_FeelingsBattleNow:: @ 81606CC
	msgbox BattleTower_Lobby_Text_FeelWhatWhenYouBegin, MSGBOX_DEFAULT
	setvar VAR_0x8004, EASY_CHAT_TYPE_BATTLE_START
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, FALSE, BattleTower_Lobby_EventScript_CanceledEasyChat
	goto_if_eq VAR_RESULT, TRUE, BattleTower_Lobby_EventScript_SubmittedFeelings
	end

BattleTower_Lobby_EventScript_FeelingsWontTell:: @ 81606F7
	msgbox BattleTower_Lobby_Text_DontThinkMuchAboutIt, MSGBOX_DEFAULT
	release
	end

BattleTower_Lobby_EventScript_CanceledEasyChat:: @ 8160701
	msgbox BattleTower_Lobby_Text_ChangedYourMind, MSGBOX_DEFAULT
	release
	end

BattleTower_Lobby_EventScript_SubmittedFeelings:: @ 816070B
	msgbox BattleTower_Lobby_Text_ThatsHowYouFeel, MSGBOX_DEFAULT
	release
	end

BattleTower_Lobby_EventScript_Woman:: @ 8160715
	msgbox BattleTower_Lobby_Text_WinsInRowRecorded, MSGBOX_NPC
	end

BattleTower_Lobby_EventScript_Boy:: @ 816071E
	msgbox BattleTower_Lobby_Text_CanLeaveUntilLossOrSevenWins, MSGBOX_NPC
	end

BattleTower_Lobby_EventScript_ShowSinglesResults:: @ 8160727
	lockall
	special ShowBattleTowerRecords
	waitbuttonpress
	erasebox 0, 0, 29, 19
	releaseall
	end

BattleTower_Lobby_EventScript_AwardMan:: @ 8160733
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_GOLD_SHIELD, BattleTower_Lobby_EventScript_AwardManSatisfied
	goto_if_set FLAG_RECEIVED_SILVER_SHIELD, BattleTower_Lobby_EventScript_TryAwardGoldShield
	msgbox BattleTower_Lobby_Text_OfferSilverShield, MSGBOX_DEFAULT
	setvar VAR_0x8008, DECOR_SILVER_SHIELD
	givedecoration DECOR_SILVER_SHIELD
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower_Lobby_EventScript_ShieldDecorationStorageFull
	setflag FLAG_RECEIVED_SILVER_SHIELD
	msgbox BattleTower_Lobby_Text_DisplayShield, MSGBOX_DEFAULT
	release
	end

BattleTower_Lobby_EventScript_TryAwardGoldShield:: @ 8160773
	specialvar VAR_RESULT, GetBestBattleTowerStreak
	compare VAR_RESULT, 100
	goto_if_lt BattleTower_Lobby_EventScript_AwardManSatisfied
	msgbox BattleTower_Lobby_Text_OfferGoldShield, MSGBOX_DEFAULT
	setvar VAR_0x8008, DECOR_GOLD_SHIELD
	givedecoration DECOR_GOLD_SHIELD
	compare VAR_RESULT, FALSE
	goto_if_eq BattleTower_Lobby_EventScript_ShieldDecorationStorageFull
	setflag FLAG_RECEIVED_GOLD_SHIELD
	msgbox BattleTower_Lobby_Text_DisplayShield, MSGBOX_DEFAULT
	release
	end

BattleTower_Lobby_EventScript_ShieldDecorationStorageFull:: @ 81607AF
	bufferdecorationname STR_VAR_2, VAR_0x8008
	msgbox gText_NoRoomLeftForAnother, MSGBOX_DEFAULT
	msgbox BattleTower_Lobby_Text_PleaseComeBackForShield, MSGBOX_DEFAULT
	release
	end

BattleTower_Lobby_EventScript_AwardManSatisfied:: @ 81607C5
	msgbox BattleTower_Lobby_Text_AwardManSatisfied, MSGBOX_DEFAULT
	release
	end
