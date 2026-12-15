BattleTower_BattleRoom_MapScripts:: @ 81608DB
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower_BattleRoom_OnFrame
	.byte 0

BattleTower_BattleRoom_OnFrame:: @ 81608E1
	map_script_2 VAR_TEMP_0, 0, BattleTower_BattleRoom_EventScript_EnterRoom
	.2byte 0

BattleTower_BattleRoom_EventScript_EnterRoom:: @ 81608EB
	setvar VAR_TEMP_0, 1
	applywaitmovement LOCALID_PLAYER, BattleTower_BattleRoom_Movement_PlayerEnter

BattleTower_BattleRoom_EventScript_OpponentEnter:: @ 81608FA
	special ChooseNextBattleTowerTrainer
	addobject LOCALID_TOWER_BATTLE_OPPONENT
	applywaitmovement LOCALID_TOWER_BATTLE_OPPONENT, BattleTower_BattleRoom_Movement_OpponentEnter
	special GetBattleTowerOpponentIntroSpeech
	msgbox gStringVar4, MSGBOX_DEFAULT
	waitmessage
	closemessage
	special HealPlayerParty
	setvar VAR_0x8004, SPECIAL_BATTLE_TOWER
	setvar VAR_0x8005, 0
	special DoSpecialTrainerBattle
	switch VAR_RESULT
	case B_OUTCOME_WON, BattleTower_BattleRoom_EventScript_DefeatedOpponent
	special LoadPlayerParty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_CHALLENGE_STATUS
	setvar VAR_0x8005, BATTLE_TOWER_CHALLENGE_STATUS_LOST
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SAVE_LAST_LVL_MODE
	special SetBattleTowerProperty
	setvar VAR_0x8004, FANCOUNTER_USED_BATTLE_TOWER
	special Script_TryGainNewFanFromCounter
	warp MAP_BATTLE_TOWER_LOBBY, WARP_ID_NONE, 6, 6
	waitstate

BattleTower_BattleRoom_EventScript_DefeatedOpponent:: @ 8160961
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_RECORD_WIN
	special SetBattleTowerProperty
	switch VAR_RESULT
	case FRONTIER_STAGES_PER_CHALLENGE + 1, BattleTower_BattleRoom_EventScript_WarpToLobbyWon
	applywaitmovement LOCALID_TOWER_BATTLE_OPPONENT, BattleTower_BattleRoom_Movement_OpponentExit
	removeobject LOCALID_TOWER_BATTLE_OPPONENT
	applywaitmovement LOCALID_TOWER_BATTLE_ATTENDANT_1, BattleTower_BattleRoom_Movement_AttendantApproachPlayer
	applywaitmovement LOCALID_PLAYER, BattleTower_BattleRoom_Movement_PlayerFaceAttendant
	msgbox BattleTower_BattleRoom_Text_RestoreMonsToFullHealth, MSGBOX_DEFAULT
	special LoadPlayerParty
	special SavePlayerParty
	special SetBattleTowerParty
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty

BattleTower_BattleRoom_EventScript_AskReadyForOpponent:: @ 81609B2
	msgbox BattleTower_BattleRoom_Text_ReadyForOpponent, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_BattleRoom_EventScript_AskPauseChallenge
	case YES, BattleTower_BattleRoom_EventScript_ContinueChallenge
	case MULTI_B_PRESSED, BattleTower_BattleRoom_EventScript_AskPauseChallenge

BattleTower_BattleRoom_EventScript_AskPauseChallenge:: @ 81609E0
	msgbox BattleTower_BattleRoom_Text_SaveAndQuitGame, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_BattleRoom_EventScript_AskRetireChallenge
	case YES, BattleTower_BattleRoom_EventScript_PauseChallenge
	case MULTI_B_PRESSED, BattleTower_BattleRoom_EventScript_AskRetireChallenge

BattleTower_BattleRoom_EventScript_AskRetireChallenge:: @ 8160A0E
	msgbox BattleTower_BattleRoom_Text_CancelYourChallenge, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_BattleRoom_EventScript_AskReadyForOpponent
	case YES, BattleTower_BattleRoom_EventScript_SoftResetAfterChallengeExit
	case MULTI_B_PRESSED, BattleTower_BattleRoom_EventScript_AskReadyForOpponent

BattleTower_BattleRoom_EventScript_ContinueChallenge:: @ 8160A3C
	closemessage
	applywaitmovement LOCALID_PLAYER, BattleTower_BattleRoom_Movement_PlayerFaceBattle
	applywaitmovement LOCALID_TOWER_BATTLE_ATTENDANT_1, BattleTower_BattleRoom_Movement_AttendantReturnToPos
	goto BattleTower_BattleRoom_EventScript_OpponentEnter

BattleTower_BattleRoom_EventScript_WarpToLobbyWon:: @ 8160A56
	special LoadPlayerParty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_CHALLENGE_STATUS
	setvar VAR_0x8005, BATTLE_TOWER_CHALLENGE_STATUS_WON
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_BATTLE_NUM
	setvar VAR_0x8005, 1
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_INCREMENT_CHALLENGE
	special SetBattleTowerProperty
	setvar VAR_0x8004, BATTLE_TOWER_FUNC_SAVE_LAST_LVL_MODE
	special SetBattleTowerProperty
	setvar VAR_0x8004, FANCOUNTER_USED_BATTLE_TOWER
	special Script_TryGainNewFanFromCounter
	warp MAP_BATTLE_TOWER_LOBBY, WARP_ID_NONE, 6, 6
	waitstate

BattleTower_BattleRoom_EventScript_PauseChallenge:: @ 8160A94
	setvar VAR_0x8004, BATTLE_TOWER_CHALLENGE_STATUS_PAUSED
	special SaveBattleTowerProgress
	message gText_SavingDontTurnOff
	delay 60
	waitmessage
	playse SE_SAVE
	waitse
	msgbox gText_PlayerSavedGame, MSGBOX_DEFAULT

BattleTower_BattleRoom_EventScript_SoftResetAfterChallengeExit:: @ 8160AB1
	fadescreen FADE_TO_BLACK
	special BattleTower_SoftReset
	end

BattleTower_BattleRoom_Movement_PlayerEnter:: @ 8160AB7
	walk_up
	walk_up
	walk_up
	face_right
	step_end

BattleTower_BattleRoom_Movement_PlayerFaceAttendant:: @ 8160ABC
	face_down
	step_end

BattleTower_BattleRoom_Movement_PlayerFaceBattle:: @ 8160ABE
	face_right
	step_end

BattleTower_BattleRoom_Movement_OpponentEnter:: @ 8160AC0
	walk_down
	walk_down
	walk_down
	walk_down
	face_left
	step_end

BattleTower_BattleRoom_Movement_OpponentExit:: @ 8160AC6
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

BattleTower_BattleRoom_Movement_AttendantApproachPlayer:: @ 8160ACB
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

BattleTower_BattleRoom_Movement_AttendantReturnToPos:: @ 8160AD0
	walk_down
	walk_left
	walk_left
	walk_left
	face_right
	step_end
