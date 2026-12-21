EventScript_CutTree:: @ 81B0DCC
	lockall
	goto_if_unset FLAG_BADGE01_GET, EventScript_CheckTreeCantCut
	checkpartymove MOVE_CUT
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CheckTreeCantCut
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_CUT
	msgbox Text_WantToCut, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelCut
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_CUT_ON_TREE
	waitstate
	goto EventScript_CutTreeDown
	end

EventScript_UseCut:: @ 81B0E16
	lockall
	dofieldeffect FLDEFF_USE_CUT_ON_TREE
	waitstate
	goto EventScript_CutTreeDown
	end

EventScript_CutTreeDown:: @ 81B0E21
	applywaitmovement VAR_LAST_TALKED, Movement_CutTreeDown @ tree cut animation
	removeobject VAR_LAST_TALKED @ tree disappears
	releaseall
	end

Movement_CutTreeDown: @ 81B0E30
	cut_tree
	step_end

EventScript_CheckTreeCantCut:: @ 81B0E32
	msgbox Text_CantCut, MSGBOX_SIGN
	releaseall
	end

EventScript_CancelCut:: @ 81B0E3C
	closemessage
	releaseall
	end

.ifdef ITALIAN
	.include "data/text/italian/cut.inc"
.else
.ifdef FRENCH
	.include "data/text/french/cut.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/cut.inc"
.else
.ifdef GERMAN
	.include "data/text/german/cut.inc"
.else
	.include "data/text/cut.inc"
.endif
.endif
.endif
.endif

EventScript_RockSmash:: @ 81B0EB7
	lockall
	goto_if_unset FLAG_BADGE03_GET, EventScript_CantSmashRock
	checkpartymove MOVE_ROCK_SMASH
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantSmashRock
	setfieldeffectargument 0, VAR_RESULT
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	buffermovename STR_VAR_2, MOVE_ROCK_SMASH
	msgbox Text_WantToSmash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelSmash
	msgbox Text_MonUsedFieldMove, MSGBOX_DEFAULT
	closemessage
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	goto EventScript_SmashRock
	end

EventScript_UseRockSmash:: @ 81B0F01
	lockall
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	goto EventScript_SmashRock
	end

EventScript_SmashRock:: @ 81B0F0C
	applywaitmovement VAR_LAST_TALKED, Movement_SmashRock
	removeobject VAR_LAST_TALKED
	specialvar VAR_RESULT, TryUpdateRusturfTunnelState
	goto_if_eq VAR_RESULT, TRUE, EventScript_EndSmash
	special RockSmashWildEncounter
	goto_if_eq VAR_RESULT, FALSE, EventScript_EndSmash
	waitstate
	releaseall
	end

EventScript_EndSmash:: @ 81B0F3A
	releaseall
	end

Movement_SmashRock: @ 81B0F3C
	rock_smash_break
	step_end

EventScript_CantSmashRock:: @ 81B0F3E
	msgbox Text_CantSmash, MSGBOX_SIGN
	releaseall
	end

EventScript_CancelSmash:: @ 81B0F48
	closemessage
	releaseall
	end

.ifdef ITALIAN
	.include "data/text/italian/rock_smash.inc"
.else
.ifdef FRENCH
	.include "data/text/french/rock_smash.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/rock_smash.inc"
.else
.ifdef GERMAN
	.include "data/text/german/rock_smash.inc"
.else
	.include "data/text/rock_smash.inc"
.endif
.endif
.endif
.endif

EventScript_StrengthBoulder:: @ 81B0FCB
	lockall
	goto_if_unset FLAG_BADGE04_GET, EventScript_CantStrength
	goto_if_set FLAG_SYS_USE_STRENGTH, EventScript_CheckActivatedBoulder
	checkpartymove MOVE_STRENGTH
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantStrength
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToStrength, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_CancelStrength
	closemessage
	dofieldeffect FLDEFF_USE_STRENGTH
	waitstate
	goto EventScript_ActivateStrength
	end

EventScript_UseStrength:: @ 81B100E
	lockall
	dofieldeffect FLDEFF_USE_STRENGTH
	waitstate
	goto EventScript_ActivateStrength
	end

EventScript_ActivateStrength:: @ 81B1019
	setflag FLAG_SYS_USE_STRENGTH
	msgbox Text_MonUsedStrength, MSGBOX_SIGN
	releaseall
	end

EventScript_CantStrength:: @ 81B1026
	msgbox Text_CantStrength, MSGBOX_SIGN
	releaseall
	end

EventScript_CheckActivatedBoulder:: @ 81B1030
	msgbox Text_StrengthActivated, MSGBOX_SIGN
	releaseall
	end

EventScript_CancelStrength:: @ 81B103A
	closemessage
	releaseall
	end

.ifdef ITALIAN
	.include "data/text/italian/strength.inc"
.else
.ifdef FRENCH
	.include "data/text/french/strength.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/strength.inc"
.else
.ifdef GERMAN
	.include "data/text/german/strength.inc"
.else
	.include "data/text/strength.inc"
.endif
.endif
.endif
.endif

EventScript_UseWaterfall:: @ 81B115A
	lockall
	checkpartymove MOVE_WATERFALL
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantWaterfall
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	msgbox Text_WantToWaterfall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndWaterfall
	msgbox Text_MonUsedWaterfall, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_WATERFALL
	goto EventScript_EndWaterfall

EventScript_CannotUseWaterfall:: @ 81B1194
	lockall
EventScript_CantWaterfall:: @ 81B1195
	msgbox Text_CantWaterfall, MSGBOX_DEFAULT
EventScript_EndWaterfall::  @ 81B119D
	releaseall
	end

.ifdef ITALIAN
	.include "data/text/italian/waterfall.inc"
.else
.ifdef FRENCH
	.include "data/text/french/waterfall.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/waterfall.inc"
.else
.ifdef GERMAN
	.include "data/text/german/waterfall.inc"
.else
	.include "data/text/waterfall.inc"
.endif
.endif
.endif
.endif

EventScript_UseDive:: @ 81B1220
	lockall
	checkpartymove MOVE_DIVE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantDive
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	setfieldeffectargument 1, 1
	msgbox Text_WantToDive, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndDive
	msgbox Text_MonUsedDive, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_DIVE
	goto EventScript_EndDive
	lockall

EventScript_CantDive:: @ 81B125F
	msgbox Text_CantDive, MSGBOX_DEFAULT

EventScript_EndDive:: @ 81B1267
	releaseall
	end

EventScript_UseDiveUnderwater:: @ 81B1269
	lockall
	checkpartymove MOVE_DIVE
	goto_if_eq VAR_RESULT, PARTY_SIZE, EventScript_CantSurface
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	setfieldeffectargument 0, VAR_RESULT
	setfieldeffectargument 1, 1
	msgbox Text_WantToSurface, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EventScript_EndSurface
	msgbox Text_MonUsedDive, MSGBOX_DEFAULT
	dofieldeffect FLDEFF_USE_DIVE
	goto EventScript_EndSurface

EventScript_CantSurface:: @ 81B12A7
	lockall
	msgbox Text_CantSurface, MSGBOX_DEFAULT
	goto EventScript_EndSurface

@ not used
EventScript_SurfacingBlocked: @ 81B12B5
	lockall
	msgbox Text_SurfacingBlocked, MSGBOX_DEFAULT

EventScript_EndSurface:: @ 81B12BE
	releaseall
	end

.ifdef ITALIAN
	.include "data/text/italian/dive.inc"
.else
.ifdef FRENCH
	.include "data/text/french/dive.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/dive.inc"
.else
.ifdef GERMAN
	.include "data/text/german/dive.inc"
.else
	.include "data/text/dive.inc"
.endif
.endif
.endif
.endif

EventScript_FailSweetScent:: @ 81B140C
	msgbox Text_FailSweetScent, MSGBOX_SIGN
	end

.ifdef ITALIAN
	.include "data/text/italian/sweet_scent.inc"
.else
.ifdef FRENCH
	.include "data/text/french/sweet_scent.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/sweet_scent.inc"
.else
.ifdef GERMAN
	.include "data/text/german/sweet_scent.inc"
.else
	.include "data/text/sweet_scent.inc"
.endif
.endif
.endif
.endif
