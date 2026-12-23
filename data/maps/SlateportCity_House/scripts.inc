SlateportCity_House_MapScripts::
	.byte 0

SlateportCity_House_EventScript_PokefanM::
	msgbox SlateportCity_House_Text_NatureToDoWithStatGains, MSGBOX_NPC
	end

SlateportCity_House_EventScript_Girl::
	lock
	faceplayer
	checkitem ITEM_CONTEST_PASS, 1
	goto_if_eq VAR_RESULT, TRUE, SlateportCity_House_EventScript_HaveContestPass
	msgbox SlateportCity_House_Text_NeedContestPass, MSGBOX_DEFAULT
	release
	end

SlateportCity_House_EventScript_HaveContestPass::
	msgbox SlateportCity_House_Text_HaveContestPass, MSGBOX_DEFAULT
	release
	end
