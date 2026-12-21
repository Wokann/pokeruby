EventScript_RepelWoreOff:: @ 81C33E6
	msgbox Text_RepelWoreOff, MSGBOX_SIGN
	end

.ifdef ITALIAN
	.include "data/text/italian/repel.inc"
.else
.ifdef FRENCH
	.include "data/text/french/repel.inc"
.else
.ifdef SPANISH
	.include "data/text/spanish/repel.inc"
.else
.ifdef GERMAN
	.include "data/text/german/repel.inc"
.else
	.include "data/text/repel.inc"
.endif
.endif
.endif
.endif
