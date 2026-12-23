EventScript_FieldPoison::
	lockall
	special TryFieldPoisonWhiteOut
	goto_if_eq VAR_RESULT, FLDPSN_WHITEOUT, EventScript_FieldWhiteOut
	releaseall
	end

EventScript_FieldWhiteOut::
	message gText_PlayerWhitedOut
	waitmessage
	waitbuttonpress
	special Script_FadeOutMapMusic
	fadescreen FADE_TO_BLACK
	special SetCB2WhiteOut
	end
