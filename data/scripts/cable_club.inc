CableClub_OnWarp:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_SINGLE_BATTLE, CableClub_EventScript_TurnAttendant
	map_script_2 VAR_CABLE_CLUB_STATE, USING_DOUBLE_BATTLE, CableClub_EventScript_TurnAttendant
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MULTI_BATTLE, CableClub_EventScript_TurnAttendant
	map_script_2 VAR_CABLE_CLUB_STATE, USING_TRADE_CENTER, CableClub_EventScript_TurnAttendant
	map_script_2 VAR_CABLE_CLUB_STATE, USING_RECORD_CORNER, CableClub_EventScript_TurnAttendant
	.2byte 0

CableClub_EventScript_TurnAttendant::
	turnobject VAR_0x8007, DIR_EAST
	end

CableClub_OnLoad:
	goto_if_eq VAR_CABLE_CLUB_STATE, USING_SINGLE_BATTLE, CableClub_EventScript_OnLoadFromColosseum
	goto_if_eq VAR_CABLE_CLUB_STATE, USING_DOUBLE_BATTLE, CableClub_EventScript_OnLoadFromColosseum
	goto_if_eq VAR_CABLE_CLUB_STATE, USING_MULTI_BATTLE, CableClub_EventScript_OnLoadFromColosseum
	goto_if_eq VAR_CABLE_CLUB_STATE, USING_TRADE_CENTER, CableClub_EventScript_OnLoadFromTradeCenter
	goto_if_eq VAR_CABLE_CLUB_STATE, USING_RECORD_CORNER, CableClub_EventScript_OnLoadFromRecordCorner
	end

CableClub_EventScript_OnLoadFromColosseum::
	setmetatile 5, 3, METATILE_PokemonCenter_Floor_Plain_Alt, FALSE
	end

CableClub_EventScript_OnLoadFromTradeCenter::
	setmetatile 8, 3, METATILE_PokemonCenter_Floor_Plain_Alt, FALSE
	end

CableClub_EventScript_OnLoadFromRecordCorner::
	setmetatile 11, 3, METATILE_PokemonCenter_Floor_Plain_Alt, FALSE
	end

CableClub_OnFrame:
	map_script_2 VAR_CABLE_CLUB_STATE, USING_SINGLE_BATTLE, CableClub_EventScript_ExitLinkRoom
	map_script_2 VAR_CABLE_CLUB_STATE, USING_DOUBLE_BATTLE, CableClub_EventScript_ExitLinkRoom
	map_script_2 VAR_CABLE_CLUB_STATE, USING_MULTI_BATTLE, CableClub_EventScript_ExitLinkRoom
	map_script_2 VAR_CABLE_CLUB_STATE, USING_TRADE_CENTER, CableClub_EventScript_ExitTradeCenter
	map_script_2 VAR_CABLE_CLUB_STATE, USING_RECORD_CORNER, CableClub_EventScript_ExitRecordCorner
	.2byte 0

CableClub_EventScript_PlayerExitRecordCorner::
	special CloseLink
	setvar VAR_CABLE_CLUB_STATE, 0
	applywaitmovement LOCALID_PLAYER, Movement_PlayerExitLinkRoom
	goto_if_eq VAR_0x8007, LOCALID_NONE, CableClub_EventScript_ExitRecordCornerRet
	applywaitmovement VAR_0x8007, Movement_AttendantFaceDown

CableClub_EventScript_ExitRecordCornerRet::
	return

CableClub_EventScript_CloseLinkAndExitLinkRoom::
	special CloseLink
	setvar VAR_CABLE_CLUB_STATE, 0
	goto_if_eq VAR_0x8007, LOCALID_NONE, CableClub_EventScript_PlayerExitLinkRoom
	applywaitmovement VAR_0x8007, Movement_AttendantFaceRight
	applywaitmovement LOCALID_PLAYER, Movement_PlayerExitLinkRoom
	applywaitmovement VAR_0x8007, Movement_AttendantFaceDown
	return

CableClub_EventScript_PlayerExitLinkRoom::
	applywaitmovement LOCALID_PLAYER, Movement_PlayerExitLinkRoom
	return

CableClub_EventScript_ExitTradeCenter::
	lockall
	call CableClub_EventScript_PlayerExitTradeCenter
	setmetatile 8, 3, METATILE_PokemonCenter_CounterBarrier, TRUE
	special DrawWholeMapView
	erasebox 0, 0, 29, 19
	releaseall
	end

CableClub_EventScript_PlayerExitTradeCenter::
	special CloseLink
	setvar VAR_CABLE_CLUB_STATE, 0
	goto_if_eq VAR_0x8007, LOCALID_NONE, CableClub_EventScript_PlayerExitLinkRoom
	applywaitmovement LOCALID_PLAYER, Movement_PlayerFaceAttendantLeft
	applywaitmovement VAR_0x8007, Movement_AttendantFaceRight
	message CableClub_Text_TrainerCardDataOverwritten
	waitmessage
	playse SE_PIN
	message CableClub_Text_HopeToSeeYouAgain
	waitmessage
	applywaitmovement LOCALID_PLAYER, Movement_PlayerExitLinkRoom
	applywaitmovement VAR_0x8007, Movement_AttendantFaceDown
	return

CableClub_EventScript_ExitRecordCorner::
	call CableClub_EventScript_PlayerExitRecordCorner
	setmetatile 11, 3, METATILE_PokemonCenter_CounterBarrier, TRUE
	special DrawWholeMapView
	end

CableClub_EventScript_ExitLinkRoom::
	lockall
	call CableClub_EventScript_CloseLinkAndExitLinkRoom
	setmetatile 5, 3, METATILE_PokemonCenter_CounterBarrier, TRUE
	special DrawWholeMapView
	erasebox 0, 0, 29, 19
	releaseall
	end

CableClub_EventScript_Colosseum::
	goto_if_unset FLAG_SYS_POKEDEX_GET, CableClub_EventScript_ColosseumAdjustments
	copyvar VAR_0x8007, VAR_LAST_TALKED
	lock
	faceplayer
	message CableClub_Text_WelcomeColosseum
	waitmessage

CableClub_EventScript_ColosseumSelect::
	multichoice 17, 6, MULTI_YESNOINFO, FALSE
	switch VAR_RESULT
	case 0, CableClub_EventScript_TryEnterColosseum
	case 1, CableClub_EventScript_AbortLink
	case 2, CableClub_EventScript_BattleModeInfo
	case MULTI_B_PRESSED, CableClub_EventScript_AbortLink

CableClub_EventScript_TryEnterColosseum::
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, CableClub_EventScript_AbortLink
	call CableClub_EventScript_SelectBattleMode
	goto_if_eq VAR_0x8004, 0, CableClub_EventScript_AbortLink
	message gText_PleaseWaitForLink
	waitmessage
	special TryBattleLinkup
	goto_if_eq VAR_RESULT, LINKUP_SUCCESS, CableClub_EventScript_EnterColosseum
	goto_if_eq VAR_RESULT, LINKUP_SOMEONE_NOT_READY, CableClub_EventScript_AbortLinkSomeoneNotReady
	goto_if_eq VAR_RESULT, LINKUP_DIFF_SELECTIONS, CableClub_EventScript_AbortLinkDifferentSelections
	goto_if_eq VAR_RESULT, LINKUP_WRONG_NUM_PLAYERS, CableClub_EventScript_AbortLinkIncorrectNumberOfBattlers
	goto_if_eq VAR_RESULT, LINKUP_FAILED, CableClub_EventScript_AbortLink
	goto_if_eq VAR_RESULT, LINKUP_CONNECTION_ERROR, CableClub_EventScript_AbortLinkConnectionError

CableClub_EventScript_EnterColosseum::
	special HealPlayerParty
	special SavePlayerParty
	special LoadPlayerBag
	copyvar VAR_CABLE_CLUB_STATE, VAR_0x8004
	messageautoscroll CableClub_Text_PleaseEnter
	waitmessage
	setmetatile 5, 3, METATILE_PokemonCenter_Floor_Plain_Alt, FALSE
	special DrawWholeMapView
	delay 60
	applywaitmovement VAR_LAST_TALKED, Movement_AttendantFaceRight
	closemessage
	applywaitmovement LOCALID_PLAYER, Movement_PlayerApproachLinkRoomRight
	opendoor 5, 1
	waitdooranim
	applywaitmovement LOCALID_PLAYER, Movement_PlayerEnterLinkRoom
	hideplayer
	closedoor 5, 1
	waitdooranim
	release
	goto_if_eq VAR_0x8004, USING_MULTI_BATTLE, CableClub_EventScript_WarpTo4PColosseum
	special SetCableClubWarp
	warp MAP_BATTLE_COLOSSEUM_2P, WARP_ID_NONE, 6, 8
	special DoCableClubWarp
	end

CableClub_EventScript_WarpTo4PColosseum::
	special SetCableClubWarp
	warp MAP_BATTLE_COLOSSEUM_4P, WARP_ID_NONE, 5, 8
	special DoCableClubWarp
	end

CableClub_EventScript_BattleModeInfo::
	message CableClub_Text_ExplainBattleModes
	waitmessage
	waitbuttonpress
	message CableClub_Text_WouldYouLikeToBattle
	waitmessage
	goto CableClub_EventScript_ColosseumSelect

CableClub_EventScript_SelectBattleMode::
	message CableClub_Text_PlayWhichBattleMode
	waitmessage
	multichoice 0, 0, MULTI_BATTLE_MODE, FALSE
	switch VAR_RESULT
	case 0, CableClub_EventScript_SingleBattleMode
	case 1, CableClub_EventScript_DoubleBattleMode
	case 2, CableClub_EventScript_MultiBattleMode
	case 3, CableClub_EventScript_CancelBattleMode
	case MULTI_B_PRESSED, CableClub_EventScript_CancelBattleMode

CableClub_EventScript_CancelBattleMode::
	setvar VAR_0x8004, 0
	return

CableClub_EventScript_MultiBattleMode::
	setvar VAR_0x8004, USING_MULTI_BATTLE
	return

CableClub_EventScript_DoubleBattleMode::
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, CableClub_EventScript_NeedTwoMonsForDoubleBattle
	setvar VAR_0x8004, USING_DOUBLE_BATTLE
	return

CableClub_EventScript_NeedTwoMonsForDoubleBattle::
	message CableClub_Text_NeedTwoMonsForDoubleBattle
	waitmessage
	waitbuttonpress
	goto CableClub_EventScript_SelectBattleMode

CableClub_EventScript_SingleBattleMode::
	setvar VAR_0x8004, USING_SINGLE_BATTLE
	return

CableClub_EventScript_AbortLinkIncorrectNumberOfBattlers::
	switch VAR_0x8004
	case USING_SINGLE_BATTLE, CableClub_EventScript_AbortLinkWrongNumberForSingleBattle
	case USING_DOUBLE_BATTLE, CableClub_EventScript_AbortLinkWrongNumberForDoubleBattle
	case USING_MULTI_BATTLE,  CableClub_EventScript_AbortLinkNeedFourPlayers
	goto CableClub_EventScript_AbortLinkIncorrectNumberOfParticipants

CableClub_EventScript_AbortLinkNeedFourPlayers::
	special CloseLink
	message CableClub_Text_NeedFourPlayers
	waitmessage
	waitbuttonpress
	goto CableClub_EventScript_ConfirmNumberAndRestart

CableClub_EventScript_AbortLinkWrongNumberForDoubleBattle::
	special CloseLink
	message CableClub_Text_CantDoubleBattleWithXPlayers
	waitmessage
	waitbuttonpress
	goto CableClub_EventScript_ConfirmNumberAndRestart

CableClub_EventScript_AbortLinkWrongNumberForSingleBattle::
	special CloseLink
	message CableClub_Text_CantSingleBattleWithXPlayers
	waitmessage
	waitbuttonpress
	goto CableClub_EventScript_ConfirmNumberAndRestart

CableClub_EventScript_ConfirmNumberAndRestart::
	special CloseLink  @ Redundant
	message CableClub_Text_PleaseConfirmNumberAndRestart
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_TradeCenter::
	goto_if_unset FLAG_SYS_POKEDEX_GET, CableClub_EventScript_TradeCenterInspections
	copyvar VAR_0x8007, VAR_LAST_TALKED
	lock
	faceplayer
	msgbox CableClub_Text_WelcomeTradeCenter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CableClub_EventScript_AbortLink
	goto_if_eq VAR_RESULT, YES, CableClub_EventScript_TryEnterTradeCenter

CableClub_EventScript_TryEnterTradeCenter::
	call CableClub_EventScript_CheckPartyTradeRequirements
	goto_if_eq VAR_RESULT, FALSE, CableClub_EventScript_AbortLink
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, CableClub_EventScript_AbortLink
	message gText_PleaseWaitForLink
	waitmessage
	special TryTradeLinkup
	goto_if_eq VAR_RESULT, LINKUP_SUCCESS, CableClub_EventScript_EnterTradeCenter
	goto_if_eq VAR_RESULT, LINKUP_SOMEONE_NOT_READY, CableClub_EventScript_AbortLinkSomeoneNotReady
	goto_if_eq VAR_RESULT, LINKUP_DIFF_SELECTIONS, CableClub_EventScript_AbortLinkDifferentSelections
	goto_if_eq VAR_RESULT, LINKUP_WRONG_NUM_PLAYERS, CableClub_EventScript_AbortLinkIncorrectNumberOfParticipants
	goto_if_eq VAR_RESULT, LINKUP_FAILED, CableClub_EventScript_AbortLink
	goto_if_eq VAR_RESULT, LINKUP_CONNECTION_ERROR, CableClub_EventScript_AbortLinkConnectionError

CableClub_EventScript_EnterTradeCenter::
	setvar VAR_0x8004, USING_TRADE_CENTER
	copyvar VAR_CABLE_CLUB_STATE, VAR_0x8004
	messageautoscroll CableClub_Text_PleaseEnter
	waitmessage
	setmetatile 8, 3, METATILE_PokemonCenter_Floor_Plain_Alt, FALSE
	special DrawWholeMapView
	delay 60
	applywaitmovement VAR_LAST_TALKED, Movement_AttendantFaceRight
	closemessage
	applywaitmovement LOCALID_PLAYER, Movement_PlayerApproachLinkRoomRight
	opendoor 8, 1
	waitdooranim
	applywaitmovement LOCALID_PLAYER, Movement_PlayerEnterLinkRoom
	hideplayer
	closedoor 8, 1
	waitdooranim
	release
	goto CableClub_EventScript_CableClubWarp

CableClub_EventScript_CheckPartyTradeRequirements::
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_lt VAR_RESULT, 2, CableClub_EventScript_NeedTwoMonsToTrade
	specialvar VAR_RESULT, DoesPartyHaveEnigmaBerry
	goto_if_eq VAR_RESULT, TRUE, CableClub_EventScript_CantTradeEnigmaBerry
	setvar VAR_RESULT, TRUE
	return

CableClub_EventScript_NeedTwoMonsToTrade::
	message CableClub_Text_NeedTwoMonsToTrade
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, FALSE
	return

CableClub_EventScript_CantTradeEnigmaBerry::
	message CableClub_Text_CantTradeEnigmaBerry
	waitmessage
	waitbuttonpress
	setvar VAR_RESULT, FALSE
	return

CableClub_EventScript_RecordCorner::
	goto_if_unset FLAG_VISITED_MAUVILLE_CITY, CableClub_EventScript_RecordCornerPreparation
	copyvar VAR_0x8007, VAR_LAST_TALKED
	lock
	faceplayer
	msgbox CableClub_Text_WelcomeRecordCorner, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CableClub_EventScript_AbortLink
	goto_if_eq VAR_RESULT, YES, CableClub_EventScript_TryEnterRecordCorner

CableClub_EventScript_TryEnterRecordCorner::
	call Common_EventScript_SaveGame
	goto_if_eq VAR_RESULT, FALSE, CableClub_EventScript_AbortLink
	message gText_PleaseWaitForLink
	waitmessage
	special TryRecordMixLinkup
	special ValidateMixingGameLanguage
	goto_if_eq VAR_RESULT, LINKUP_SUCCESS, CableClub_EventScript_EnterRecordCorner
	goto_if_eq VAR_RESULT, LINKUP_SOMEONE_NOT_READY, CableClub_EventScript_AbortLinkSomeoneNotReady
	goto_if_eq VAR_RESULT, LINKUP_DIFF_SELECTIONS, CableClub_EventScript_AbortLinkDifferentSelections
	goto_if_eq VAR_RESULT, LINKUP_WRONG_NUM_PLAYERS, CableClub_EventScript_AbortLinkIncorrectNumberOfParticipants
	goto_if_eq VAR_RESULT, LINKUP_FAILED, CableClub_EventScript_AbortLink
	goto_if_eq VAR_RESULT, LINKUP_CONNECTION_ERROR, CableClub_EventScript_AbortLinkConnectionError
	goto_if_eq VAR_RESULT, LINKUP_FOREIGN_GAME, CableClub_EventScript_AbortLinkForeignGame

CableClub_EventScript_EnterRecordCorner::
	setvar VAR_0x8004, USING_RECORD_CORNER
	copyvar VAR_CABLE_CLUB_STATE, VAR_0x8004
	messageautoscroll CableClub_Text_PleaseEnter
	waitmessage
	setmetatile 11, 3, METATILE_PokemonCenter_Floor_Plain_Alt, FALSE
	special DrawWholeMapView
	delay 60
	applywaitmovement VAR_LAST_TALKED, Movement_AttendantFaceRight
	closemessage
	applywaitmovement LOCALID_PLAYER, Movement_PlayerApproachLinkRoomRight
	opendoor 11, 1
	waitdooranim
	applywaitmovement LOCALID_PLAYER, Movement_PlayerEnterLinkRoom
	hideplayer
	closedoor 11, 1
	waitdooranim
	release
	goto CableClub_EventScript_CableClubWarp

CableClub_EventScript_AbortLinkForeignGame::
	special CloseLink
	message CableClub_Text_CantMixWithJapaneseGame
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_AbortLinkConnectionError::
	special CloseLink
	message Text_LinkErrorPleaseReset
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_AbortLinkSomeoneNotReady::
	special CloseLink
	message Text_SomeoneIsNotReadyToLink
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_AbortLinkDifferentSelections::
	special CloseLink
	message Text_PlayersMadeDifferentSelections
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_AbortLink::
	special CloseLink
	message CableClub_Text_PleaseVisitAgain
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_CableClubWarp::
	special SetCableClubWarp
	special DoCableClubWarp
	end

CableClub_EventScript_AbortLinkIncorrectNumberOfParticipants::
	special CloseLink
	message CableClub_Text_IncorrectNumberOfParticipants
	waitmessage
	waitbuttonpress
	release
	end

CableClub_EventScript_TradeCenterInspections::
	msgbox gText_SorryTradeCenterInspections, MSGBOX_NPC
	end

CableClub_EventScript_ColosseumAdjustments::
	msgbox gText_SorryColosseumAdjustments, MSGBOX_NPC
	end

CableClub_EventScript_RecordCornerPreparation::
	msgbox gText_SorryRecordCornerPreparation, MSGBOX_NPC
	end

Movement_AttendantFaceDown:
	face_down
	step_end

Movement_AttendantFaceRight:
	face_right
	step_end

Movement_PlayerExitLinkRoom:
	walk_down
	walk_down
	step_end

Movement_PlayerApproachLinkRoomRight:
	walk_right
	walk_up
	walk_up
	step_end

Movement_PlayerEnterLinkRoom:
	walk_up
	step_end

Movement_PlayerFaceAttendantLeft:
	face_left
	step_end

EventScript_CableBoxResults::
	lockall
	special ShowLinkBattleRecords
	waitbuttonpress
	erasebox 0, 0, 29, 19
	releaseall
	end

EventScript_BattleColosseum_2P_PlayerSpot0::
	setvar VAR_0x8005, 0
	special ColosseumPlayerSpotTriggered
	end

EventScript_BattleColosseum_2P_PlayerSpot1::
	setvar VAR_0x8005, 1
	special ColosseumPlayerSpotTriggered
	end

EventScript_BattleColosseum_4P_PlayerSpot0::
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_eq VAR_RESULT, FALSE, EventScript_BattleColosseum_4P_CancelSpotTrigger
	setvar VAR_0x8005, 0
	special ColosseumPlayerSpotTriggered
	end

EventScript_BattleColosseum_4P_PlayerSpot1::
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_eq VAR_RESULT, FALSE, EventScript_BattleColosseum_4P_CancelSpotTrigger
	setvar VAR_0x8005, 1
	special ColosseumPlayerSpotTriggered
	end

EventScript_BattleColosseum_4P_PlayerSpot2::
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_eq VAR_RESULT, FALSE, EventScript_BattleColosseum_4P_CancelSpotTrigger
	setvar VAR_0x8005, 2
	special ColosseumPlayerSpotTriggered
	end

EventScript_BattleColosseum_4P_PlayerSpot3::
	fadescreen FADE_TO_BLACK
	special ChooseHalfPartyForBattle
	goto_if_eq VAR_RESULT, FALSE, EventScript_BattleColosseum_4P_CancelSpotTrigger
	setvar VAR_0x8005, 3
	special ColosseumPlayerSpotTriggered
	end

EventScript_BattleColosseum_4P_CancelSpotTrigger::
	end

EventScript_TradeCenter_Chair0::
	setvar VAR_0x8005, 0
	special PlayerEnteredTradeSeat
	end

EventScript_TradeCenter_Chair1::
	setvar VAR_0x8005, 1
	special PlayerEnteredTradeSeat
	end

/* Never used */
EventScript_TradeCenter_Chair2::
	setvar VAR_0x8005, 2
	special PlayerEnteredTradeSeat
	end

/* Never used */
EventScript_TradeCenter_Chair3::
	setvar VAR_0x8005, 3
	special PlayerEnteredTradeSeat
	end

EventScript_RecordCenter_Spot0::
	setvar VAR_0x8005, 0
	special RecordMixingPlayerSpotTriggered
	goto_if_ne VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE, RecordCorner_EventScript_ReceivedGiftItem
	end

EventScript_RecordCenter_Spot1::
	setvar VAR_0x8005, 1
	special RecordMixingPlayerSpotTriggered
	goto_if_ne VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE, RecordCorner_EventScript_ReceivedGiftItem
	end

EventScript_RecordCenter_Spot2::
	setvar VAR_0x8005, 2
	special RecordMixingPlayerSpotTriggered
	goto_if_ne VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE, RecordCorner_EventScript_ReceivedGiftItem
	end

EventScript_RecordCenter_Spot3::
	setvar VAR_0x8005, 3
	special RecordMixingPlayerSpotTriggered
	goto_if_ne VAR_TEMP_RECORD_MIX_GIFT_ITEM, ITEM_NONE, RecordCorner_EventScript_ReceivedGiftItem
	end

RecordCorner_EventScript_ReceivedGiftItem::
	bufferitemname STR_VAR_2, VAR_TEMP_RECORD_MIX_GIFT_ITEM
	message RecordCorner_Text_PlayerSentOverOneX
	waitmessage
	waitbuttonpress
	releaseall
	end

CableClub_EventScript_ReadTrainerCard::
	message CableClub_Text_GotToLookAtTrainerCard
	waitmessage
	waitbuttonpress
	fadescreen FADE_TO_BLACK
	special Script_ShowLinkTrainerCard
	end

CableClub_EventScript_ReadTrainerCardColored::
	message CableClub_Text_GotToLookAtColoredTrainerCard
	waitmessage
	waitbuttonpress
	fadescreen FADE_TO_BLACK
	special Script_ShowLinkTrainerCard
	end

CableClub_EventScript_TooBusyToNotice::
	message CableClub_Text_TooBusyToNotice
	waitmessage
	waitbuttonpress
	closemessage
	end

BattleColosseum_2P_EventScript_Attendant::
	special Script_FacePlayer
	message BattleColosseum_2P_Text_TakePlaceStartBattle
	waitmessage
	waitbuttonpress
	special Script_ClearHeldMovement
	closemessage
	end

TradeCenter_EventScript_Attendant::
	special Script_FacePlayer
	message TradeCenter_Text_TakeSeatStartTrade
	waitmessage
	waitbuttonpress
	special Script_ClearHeldMovement
	closemessage
	end

RecordCorner_EventScript_Attendant::
	goto_if_ne VAR_TEMP_MIXED_RECORDS, FALSE, RecordCorner_EventScript_AlreadyMixed
	special Script_FacePlayer
	message RecordCorner_Text_TakeSeatAndWait
	waitmessage
	waitbuttonpress
	special Script_ClearHeldMovement
	closemessage
	end

RecordCorner_EventScript_AlreadyMixed::
	special Script_FacePlayer
	message RecordCorner_Text_ThanksForComing
	waitmessage
	waitbuttonpress
	special Script_ClearHeldMovement
	closemessage
	end

EventScript_ConfirmLeaveCableClubRoom::
	msgbox Text_TerminateLinkConfirmation, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, EventScript_TerminateLink
	erasebox 0, 0, 29, 19
	end

EventScript_TerminateLink::
	messageautoscroll Text_TerminateLinkPleaseWait
	waitmessage
	special ExitLinkRoom
	end

EventScript_DoLinkRoomExit::
	special CleanupLinkRoomState
	special ReturnFromLinkRoom
	end
