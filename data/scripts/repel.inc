EventScript_RepelWoreOff:: @ 81C33E6
	msgbox Text_RepelWoreOff, MSGBOX_SIGN
	end

.ifdef GERMAN
	.include "data/text/german/repel.inc"
.else
	.include "data/text/repel.inc"
.endif
