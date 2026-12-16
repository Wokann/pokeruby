VerdanturfTown_ContestLobby_MapScripts:: @ 8153D6A
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_ContestLobby_OnTransition
	.byte 0

VerdanturfTown_ContestLobby_OnTransition:: @ 8153D70
	call VerdanturfTown_ContestLobby_EventScript_TryShowContestReporter
	end

VerdanturfTown_ContestLobby_EventScript_ContestReceptionist:: @ 8153D76
	setvar VAR_0x800B, STDSTRING_NORMAL
	setvar VAR_CONTEST_RANK, CONTEST_RANK_NORMAL
	call VerdanturfTown_ContestLobby_EventScript_SpeakToContestReceptionist
	call VerdanturfTown_ContestLobby_EventScript_LeadToContestHall
	special SetContestTrainerGfxIds
	call VerdanturfTown_ContestLobby_EventScript_SetPlayerGfx
	setvar VAR_CONTEST_TYPE, CONTEST_TYPE_NPC_NORMAL
	warp MAP_CONTEST_HALL, WARP_ID_NONE, 7, 5
	waitstate
	end

VerdanturfTown_ContestLobby_EventScript_LeadToContestHall:: @ 8153DA1
	lockall
	applywaitmovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistApproachCounter
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_WallShadow, TRUE
	setmetatile 4, 3, METATILE_Contest_FloorShadow, TRUE
	special DrawWholeMapView
	applywaitmovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistExitCounter
	playse SE_BRIDGE_WALK
	setmetatile 4, 2, METATILE_Contest_CounterFlap_Top, TRUE
	setmetatile 4, 3, METATILE_Contest_CounterFlap_Bottom, TRUE
	special DrawWholeMapView
	delay 20
	applywaitmovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistFacePlayer
	applywaitmovement LOCALID_PLAYER, VerdanturfTown_ContestLobby_Movement_PlayerApproachReceptionist
	msgbox VerdanturfTown_ContestLobby_Text_ComeThroughHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_CONTEST_LOBBY_RECEPTIONIST, VerdanturfTown_ContestLobby_Movement_ReceptionistWalkToContestHall
	applymovement LOCALID_PLAYER, VerdanturfTown_ContestLobby_Movement_PlayerWalkToContestHall
	waitmovement LOCALID_NONE
	releaseall
	return

VerdanturfTown_ContestLobby_Movement_PlayerWalkToContestHall:: @ 8153E19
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

VerdanturfTown_ContestLobby_Movement_PlayerApproachReceptionist:: @ 8153E23
	walk_in_place_faster_left
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistApproachCounter:: @ 8153E25
	walk_left
	walk_in_place_faster_down
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistExitCounter:: @ 8153E28
	walk_down
	walk_down
	walk_in_place_faster_up
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistWalkToContestHall:: @ 8153E2C
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	delay_8
	set_invisible
	step_end

VerdanturfTown_ContestLobby_Movement_ReceptionistFacePlayer:: @ 8153E35
	walk_in_place_faster_right
	step_end

VerdanturfTown_ContestLobby_EventScript_ContestWinner1:: @ 8153E37
	lockall
	fadescreen FADE_TO_BLACK
	showcontestpainting CONTEST_WINNER_NORMAL
	releaseall
	end

VerdanturfTown_ContestLobby_EventScript_NervousAboutContestStage:: @ 8153E3E
	msgbox VerdanturfTown_ContestLobby_Text_NervousAboutContestStage, MSGBOX_NPC
	end

VerdanturfTown_ContestLobby_EventScript_AttractGiver:: @ 8153E47
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_TM_ATTRACT, VerdanturfTown_ContestLobby_EventScript_ReceivedAttract
	msgbox VerdanturfTown_ContestLobby_Text_AttractionRunsDeep, MSGBOX_DEFAULT
	giveitem ITEM_TM_ATTRACT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_TM_ATTRACT
	release
	end

VerdanturfTown_ContestLobby_EventScript_ReceivedAttract:: @ 8153E76
	msgbox VerdanturfTown_ContestLobby_Text_PokemonAttractMe, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_ContestLobby_EventScript_ChooseMonToMatchContestTheme:: @ 8153E80
	msgbox VerdanturfTown_ContestLobby_Text_ChooseMonToMatchContestTheme, MSGBOX_NPC
	end

VerdanturfTown_ContestLobby_EventScript_BerryBlenderSpeedRecords:: @ 8153E89
	lockall
	special ShowBerryBlenderRecordWindow
	waitbuttonpress
	erasebox 0, 0, 29, 19
	releaseall
	end
