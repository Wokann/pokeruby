Common_EventScript_PkmnCenterNurse:: @ 819FD5B
	lock
	faceplayer
	msgbox gText_WouldYouLikeToRestYourPkmn, MSGBOX_YESNO
	compare VAR_RESULT, YES
	goto_if_eq EventScript_PkmnCenterNurse_HealPkmn
	compare VAR_RESULT, NO
	goto_if_eq EventScript_PkmnCenterNurse_Goodbye
	end

EventScript_PkmnCenterNurse_HealPkmn:: @ 819FD7C
	incrementgamestat GAME_STAT_USED_POKECENTER
	message gText_IllTakeYourPkmn
	waitmessage
	applymovement VAR_0x800B, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_NONE
	dofieldeffect FLDEFF_POKECENTER_HEAL
	waitfieldeffect FLDEFF_POKECENTER_HEAL
	applymovement VAR_0x800B, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_NONE
	special HealPlayerParty
	goto_if_unset FLAG_POKERUS_EXPLAINED, EventScript_PkmnCenterNurse_CheckPokerus
	goto EventScript_PkmnCenterNurse_ReturnPkmn
	end

EventScript_PkmnCenterNurse_ReturnPkmn:: @ 819FDB0
	message gText_RestoredPkmnToFullHealth
	waitmessage
	applymovement VAR_0x800B, Movement_PkmnCenterNurse_Bow
	waitmovement LOCALID_NONE
	message gText_WeHopeToSeeYouAgain
	waitmessage
	return

EventScript_PkmnCenterNurse_Goodbye:: @ 819FDC7
	message gText_WeHopeToSeeYouAgain
	waitmessage
	return

EventScript_PkmnCenterNurse_CheckPokerus:: @ 819FDCE
	specialvar VAR_RESULT, IsPokerusInParty
	compare VAR_RESULT, TRUE
	goto_if_eq EventScript_PkmnCenterNurse_ExplainPokerus
	compare VAR_RESULT, FALSE
	goto_if_eq EventScript_PkmnCenterNurse_ReturnPkmn
	end

EventScript_PkmnCenterNurse_ExplainPokerus:: @ 819FDEA
	message gText_PokerusExplanation
	waitmessage
	setflag FLAG_POKERUS_EXPLAINED
	return

Movement_PkmnCenterNurse_Bow:: @ 819FDF4
	nurse_joy_bow
	delay_4
	step_end
