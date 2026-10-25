BattleTower_BattleRoom_MapScripts:: @ 81608DB
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleTower_BattleRoom_OnFrame
	.byte 0

BattleTower_BattleRoom_OnFrame:: @ 81608E1
	map_script_2 VAR_TEMP_0, 0, BattleTower_BattleRoom_EventScript_1608EB
	.2byte 0

BattleTower_BattleRoom_EventScript_1608EB:: @ 81608EB
	setvar VAR_TEMP_0, 1
	applymovement LOCALID_PLAYER, BattleTower_BattleRoom_Movement_PlayerEnter
	waitmovement LOCALID_NONE

BattleTower_BattleRoom_EventScript_1608FA:: @ 81608FA
	special ChooseNextBattleTowerTrainer
	addobject LOCALID_TOWER_BATTLE_OPPONENT
	applymovement LOCALID_TOWER_BATTLE_OPPONENT, BattleTower_BattleRoom_Movement_OpponentEnter
	waitmovement LOCALID_NONE
	special PrintBattleTowerTrainerGreeting
	msgbox gStringVar4, MSGBOX_DEFAULT
	waitmessage
	closemessage
	special HealPlayerParty
	setvar VAR_0x8004, SPECIAL_BATTLE_TOWER
	setvar VAR_0x8005, 0
	special DoSpecialTrainerBattle
	waitstate
	switch VAR_RESULT
	case B_OUTCOME_WON, BattleTower_BattleRoom_EventScript_160961
	special LoadPlayerParty
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 5
	special SetBattleTowerProperty
	setvar VAR_0x8004, 14
	special SetBattleTowerProperty
	setvar VAR_0x8004, FANCOUNTER_USED_BATTLE_TOWER
	special Script_TryGainNewFanFromCounter
	warp MAP_BATTLE_TOWER_LOBBY, WARP_ID_NONE, 6, 6
	waitstate

BattleTower_BattleRoom_EventScript_160961:: @ 8160961
	setvar VAR_0x8004, 6
	special SetBattleTowerProperty
	switch VAR_RESULT
	case FRONTIER_STAGES_PER_CHALLENGE + 1, BattleTower_BattleRoom_EventScript_160A56
	applymovement LOCALID_TOWER_BATTLE_OPPONENT, BattleTower_BattleRoom_Movement_OpponentExit
	waitmovement LOCALID_NONE
	removeobject LOCALID_TOWER_BATTLE_OPPONENT
	applymovement LOCALID_TOWER_BATTLE_ATTENDANT_1, BattleTower_BattleRoom_Movement_AttendantApproachPlayer
	waitmovement LOCALID_NONE
	applymovement LOCALID_PLAYER, BattleTower_BattleRoom_Movement_PlayerFaceAttendant
	waitmovement LOCALID_NONE
	msgbox BattleTower_BattleRoom_Text_RestoreMonsToFullHealth, MSGBOX_DEFAULT
	special LoadPlayerParty
	special SavePlayerParty
	special SetBattleTowerParty
	playfanfare MUS_HEAL
	waitfanfare
	special HealPlayerParty

BattleTower_BattleRoom_EventScript_1609B2:: @ 81609B2
	msgbox BattleTower_BattleRoom_Text_ReadyForOpponent, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_BattleRoom_EventScript_1609E0
	case YES, BattleTower_BattleRoom_EventScript_ContinueChallenge
	case MULTI_B_PRESSED, BattleTower_BattleRoom_EventScript_1609E0

BattleTower_BattleRoom_EventScript_1609E0:: @ 81609E0
	msgbox BattleTower_BattleRoom_Text_SaveAndQuitGame, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_BattleRoom_EventScript_160A0E
	case YES, BattleTower_BattleRoom_EventScript_160A94
	case MULTI_B_PRESSED, BattleTower_BattleRoom_EventScript_160A0E

BattleTower_BattleRoom_EventScript_160A0E:: @ 8160A0E
	msgbox BattleTower_BattleRoom_Text_CancelYourChallenge, MSGBOX_YESNO
	switch VAR_RESULT
	case NO, BattleTower_BattleRoom_EventScript_1609B2
	case YES, BattleTower_BattleRoom_EventScript_160AB1
	case MULTI_B_PRESSED, BattleTower_BattleRoom_EventScript_1609B2

BattleTower_BattleRoom_EventScript_ContinueChallenge:: @ 8160A3C
	closemessage
	applymovement LOCALID_PLAYER, BattleTower_BattleRoom_Movement_PlayerFaceBattle
	waitmovement LOCALID_NONE
	applymovement LOCALID_TOWER_BATTLE_ATTENDANT_1, BattleTower_BattleRoom_Movement_AttendantReturnToPos
	waitmovement LOCALID_NONE
	goto BattleTower_BattleRoom_EventScript_1608FA

BattleTower_BattleRoom_EventScript_160A56:: @ 8160A56
	special LoadPlayerParty
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 4
	special SetBattleTowerProperty
	setvar VAR_0x8004, 2
	setvar VAR_0x8005, 1
	special SetBattleTowerProperty
	setvar VAR_0x8004, 7
	special SetBattleTowerProperty
	setvar VAR_0x8004, 14
	special SetBattleTowerProperty
	setvar VAR_0x8004, FANCOUNTER_USED_BATTLE_TOWER
	special Script_TryGainNewFanFromCounter
	warp MAP_BATTLE_TOWER_LOBBY, WARP_ID_NONE, 6, 6
	waitstate

BattleTower_BattleRoom_EventScript_160A94:: @ 8160A94
	setvar VAR_0x8004, 2
	special SaveBattleTowerProgress
	message gText_SavingDontTurnOff
	delay 60
	waitmessage
	playse SE_SAVE
	waitse
	msgbox gText_PlayerSavedGame, MSGBOX_DEFAULT

BattleTower_BattleRoom_EventScript_160AB1:: @ 8160AB1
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
