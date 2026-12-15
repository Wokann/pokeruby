SlateportCity_ContestLobby_MapScripts:: @ 8155411
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_ContestLobby_OnTransition
	.byte 0

SlateportCity_ContestLobby_OnTransition:: @ 8155417
	call SlateportCity_ContestLobby_EventScript_TryShowContestReporter
	end

SlateportCity_ContestLobby_EventScript_ContestReceptionist:: @ 815541D
	setvar VAR_0x800B, STDSTRING_HYPER
	setvar VAR_CONTEST_RANK, CONTEST_RANK_HYPER
	call SlateportCity_ContestLobby_EventScript_SpeakToContestReceptionist
	call SlateportCity_ContestLobby_EventScript_LeadToContestHall
	special SetContestTrainerGfxIds
	call SlateportCity_ContestLobby_EventScript_SetPlayerGfx
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_HYPER
	warp MAP_LINK_CONTEST_ROOM1, WARP_ID_NONE, 7, 5
	waitstate
	end

SlateportCity_ContestLobby_EventScript_LeadToContestHall:: @ 8155448
	lockall
	applywaitmovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistApproachCounter
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_WallShadow, TRUE
	setmetatile 4, 3, METATILE_Contest_FloorShadow, TRUE
	special DrawWholeMapView
	applywaitmovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistExitCounter
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_CounterFlap_Top, TRUE
	setmetatile 4, 3, METATILE_Contest_CounterFlap_Bottom, TRUE
	special DrawWholeMapView
	delay 20
	applywaitmovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistFacePlayer
	applywaitmovement LOCALID_PLAYER, SlateportCity_ContestLobby_Movement_PlayerApproachReceptionist
	msgbox SlateportCity_ContestLobby_Text_ComeThroughHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, SlateportCity_ContestLobby_Movement_ReceptionistWalkToContestHall
	applymovement LOCALID_PLAYER, SlateportCity_ContestLobby_Movement_PlayerWalkToContestHall
	waitmovement LOCALID_NONE
	releaseall
	return

SlateportCity_ContestLobby_Movement_PlayerWalkToContestHall:: @ 81554C0
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

SlateportCity_ContestLobby_Movement_PlayerApproachReceptionist:: @ 81554CA
	walk_in_place_faster_left
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistApproachCounter:: @ 81554CC
	walk_left
	walk_in_place_faster_down
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistExitCounter:: @ 81554CF
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistWalkToContestHall:: @ 81554D3
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

SlateportCity_ContestLobby_Movement_ReceptionistFacePlayer:: @ 81554DC
	walk_in_place_faster_right
	step_end

SlateportCity_ContestLobby_EventScript_Man:: @ 81554DE
	msgbox SlateportCity_ContestLobby_Text_WantToRaiseUltimateMon, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_Girl:: @ 81554E7
	msgbox SlateportCity_ContestLobby_Text_DoYourFriendsHaveBerries, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_Woman:: @ 81554F0
	msgbox SlateportCity_ContestLobby_Text_ContestWinnerPostersOnWall, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_LittleGirl:: @ 81554F9
	lockall
	goto_if_set FLAG_RECEIVED_POKEBLOCK_CASE, SlateportCity_ContestLobby_EventScript_HavePokeblockCase
	applywaitmovement LOCALID_CONTEST_LOBBY_LITTLE_GIRL, Common_Movement_FacePlayer
	msgbox SlateportCity_ContestLobby_Text_YouCanHavePokeblockCase, MSGBOX_DEFAULT
	giveitem ITEM_POKEBLOCK_CASE
	setflag FLAG_RECEIVED_POKEBLOCK_CASE
	releaseall
	end

SlateportCity_ContestLobby_EventScript_HavePokeblockCase:: @ 8155526
	msgbox SlateportCity_ContestLobby_Text_MakePokeblocksDifferentBerries, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_ContestWinner:: @ 815552F
	lockall
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_HYPER_1
	releaseall
	end

SlateportCity_ContestLobby_EventScript_Boy:: @ 8155536
	msgbox BerryBlender_Text_LetsGetBlendingAlready, MSGBOX_NPC
	end

SlateportCity_ContestLobby_EventScript_BerryBlenderSpeedRecordsLocal: @ 815553F
	lockall
	special ShowBerryBlenderRecordWindow
	waitbuttonpress
	erasebox 0, 0, 29, 19
	releaseall
	end
