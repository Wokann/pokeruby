@ Interact with cuttable tree
EventScript_CutTree::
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

@ Use cut from party menu
EventScript_UseCut::
	lockall
	dofieldeffect FLDEFF_USE_CUT_ON_TREE
	waitstate
	goto EventScript_CutTreeDown
	end

EventScript_CutTreeDown::
	applywaitmovement VAR_LAST_TALKED, Movement_CutTreeDown @ tree cut animation
	removeobject VAR_LAST_TALKED @ tree disappears
	releaseall
	end

Movement_CutTreeDown:
	cut_tree
	step_end

EventScript_CheckTreeCantCut::
	msgbox Text_CantCut, MSGBOX_SIGN
	releaseall
	end

EventScript_CancelCut::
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

@ Interact with smashable rock
EventScript_RockSmash::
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

@ Use rock smash from party menu
EventScript_UseRockSmash::
	lockall
	dofieldeffect FLDEFF_USE_ROCK_SMASH
	waitstate
	goto EventScript_SmashRock
	end

EventScript_SmashRock::
	applywaitmovement VAR_LAST_TALKED, Movement_SmashRock
	removeobject VAR_LAST_TALKED
	specialvar VAR_RESULT, TryUpdateRusturfTunnelState
	goto_if_eq VAR_RESULT, TRUE, EventScript_EndSmash
	special RockSmashWildEncounter
	goto_if_eq VAR_RESULT, FALSE, EventScript_EndSmash
	waitstate
	releaseall
	end

EventScript_EndSmash::
	releaseall
	end

Movement_SmashRock:
	rock_smash_break
	step_end

EventScript_CantSmashRock::
	msgbox Text_CantSmash, MSGBOX_SIGN
	releaseall
	end

EventScript_CancelSmash::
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

EventScript_StrengthBoulder::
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

EventScript_UseStrength::
	lockall
	dofieldeffect FLDEFF_USE_STRENGTH
	waitstate
	goto EventScript_ActivateStrength
	end

EventScript_ActivateStrength::
	setflag FLAG_SYS_USE_STRENGTH
	msgbox Text_MonUsedStrength, MSGBOX_SIGN
	releaseall
	end

EventScript_CantStrength::
	msgbox Text_CantStrength, MSGBOX_SIGN
	releaseall
	end

EventScript_CheckActivatedBoulder::
	msgbox Text_StrengthActivated, MSGBOX_SIGN
	releaseall
	end

EventScript_CancelStrength::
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

EventScript_UseWaterfall::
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

EventScript_CannotUseWaterfall::
	lockall

EventScript_CantWaterfall::
	msgbox Text_CantWaterfall, MSGBOX_DEFAULT

EventScript_EndWaterfall::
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

EventScript_UseDive::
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

EventScript_CantDive::
	msgbox Text_CantDive, MSGBOX_DEFAULT

EventScript_EndDive::
	releaseall
	end

EventScript_UseDiveUnderwater::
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

EventScript_CantSurface::
	lockall
	msgbox Text_CantSurface, MSGBOX_DEFAULT
	goto EventScript_EndSurface

@ Unused
EventScript_SurfacingBlocked:
	lockall
	msgbox Text_SurfacingBlocked, MSGBOX_DEFAULT

EventScript_EndSurface::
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

EventScript_FailSweetScent::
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
