.if DEBUG
#define __ASSEMBLER__ 1
#include "mystery_event_script.h"
#undef __ASSEMBLER__
#include "constants/easy_chat.h"
#include "constants/global.h"
#include "constants/map_event_ids.h"
#include "constants/pokemon.h"
#include "constants/comparison_operators.h"
#include "constants/decorations.h"
#include "constants/flags.h"
#include "constants/game_stat.h"
#include "constants/items.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/opponents.h"
#include "constants/songs.h"
#include "constants/species.h"
#include "constants/weather.h"
#include "constants/vars.h"
	.include "asm/macros.inc"
	.include "constants/constants.inc"
	.include "asm/macros/event.inc"

	.section .rodata

.ifdef ENGLISH
    .set unkConstant, 2
.else @ GERMAN
    .set unkConstant, 4
.endif @ GERMAN

.ifdef SAPPHIRE
    .set VERSION_MASK, 0x100
.else @ RUBY
    .set VERSION_MASK, 0x80
.endif @ RUBY

gDebugMysteryEventEonTicketScript::
	me_checkcompat gDebugMysteryEventEonTicketScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, _0845DAFF, _0845DAFFEnd
_0845DAFF:
	me_initramscript MAP_PETALBURG_CITY_GYM, LOCALID_PETALBURG_GYM_NORMAN, _845DB56, _845DB56End
	me_setrecordmixinggift 0x1, 0x5, ITEM_EON_TICKET
	me_runscript _0845DD0D
	me_end

.ifdef ENGLISH
_0845DB16:
	.string "Go see your father at the GYM in\n"
	.string "PETALBURG.$"
.else @ GERMAN
_0845DB16:
	.string "Lauf und besuche deinen Vater in der\n"
	.string "ARENA von BLÜTENBURG CITY.$"
.endif @ GERMAN
_845DB56:
	setvaddress _845DB56
	checkitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, _0845DBB4
	checkpcitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, _0845DBB4
	checkflag FLAG_ENCOUNTERED_LATIAS_OR_LATIOS
	vgoto_if EQUAL, _0845DBB4
	lock
	faceplayer
	vmessage _0845DBBE
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, FALSE
	vgoto_if EQUAL, _0845DBB5
	setorcopyvar VAR_0x8000, ITEM_EON_TICKET
	setorcopyvar VAR_0x8001, 0x1
	callstd STD_OBTAIN_ITEM
	setflag FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
	vmessage _0845DC00
	waitmessage
	waitbuttonpress
	release
_0845DBB4:
	endram
_0845DBB5:
	vmessage _0845DC94
	waitmessage
	waitbuttonpress
	release
	end

.ifdef ENGLISH
_0845DBBE:
	.string "DAD: {PLAYER}! Good to see you!\n"
	.string "There's a letter here for you, {PLAYER}.$"
_0845DC00:
	.string "DAD: It appears to be a ferry TICKET,\n"
	.string "but I've never seen one like it before.\p"
	.string "You should visit LILYCOVE and ask\n"
	.string "about it there.$"

_0845DC94:
	.string "DAD: {PLAYER}, the KEY ITEMS POCKET in\n"
	.string "your BAG is full.\p"
	.string "Move some key items for safekeeping\n"
	.string "in your PC, then come see me.$"
.else @ GERMAN
_0845DBBE:
	.string "VATER: {PLAYER}! Schön, dich zu sehen!\n"
	.string "Hier ist ein Brief für dich, {PLAYER}.$"
_0845DC00:
	.string "VATER: Ich bin mir nicht sicher, es\n"
	.string "könnte ein TICKET für eine Fähre sein.\p"
	.string "Du solltest nach SEEGRASULB CITY gehen\n"
	.string "und dich dort genauer erkundigen.$"

_0845DC94:
	.string "VATER: {PLAYER}, die BASIS-TASCHE\n"
	.string "deines BEUTELS ist voll.\p"
	.string "Lagere einige deiner Basis-Items in\n"
	.string "deinem PC und komm dann wieder.$"
.endif @ GERMAN

_845DB56End:
	.size _845DB56, _845DB56End - _845DB56

_0845DD0D:
	setvaddress _0845DD0D
	checkitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, _0845DD53
	checkpcitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, _0845DD53
	checkflag FLAG_ENCOUNTERED_LATIAS_OR_LATIOS
	vgoto_if EQUAL, _0845DD53
	checkitemspace ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, FALSE
	vgoto_if EQUAL, _0845DD5B
	vbuffermessage _0845DB16
	setmysteryeventstatus MEVENT_STATUS_SUCCESS
	end

_0845DD53:
	vbuffermessage _0845DD63
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

_0845DD5B:
	vbuffermessage _0845DD95
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

.ifdef ENGLISH
_0845DD63:
	.string "This EVENT may be played only once.$"
_0845DD95:
	.string "Your BAG's KEY ITEMS POCKET is full.$"
.else @ GERMAN
_0845DD63:
	.string "Dieses GESCHEHEN kann nur einmal\n"
	.string "gespielt werden.$"
_0845DD95:
	.string "Deine BASIS-TASCHE ist voll.$"
.endif @ GERMAN

_0845DAFFEnd:
	.size _0845DAFF, _0845DAFFEnd - _0845DAFF
gDebugMysteryEventEonTicketScriptEnd::

gDebugMysteryEventEnigmaBerryScript::
	me_checkcompat gDebugMysteryEventEnigmaBerryScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_checksum 0x0, _0845DDD0, _0845DDD0End
_0845DDD0:
	me_setenigmaberry gDebugMysteryEventEnigmaBerryData
	me_end

gDebugMysteryEventEnigmaBerryData::
	.space 0x530
_0845DDD0End:
	.size _0845DDD0, _0845DDD0End - _0845DDD0
gDebugMysteryEventEnigmaBerryScriptEnd::

gDebugMysteryEventLuvdiscGiftScript::
	me_checkcompat gDebugMysteryEventLuvdiscGiftScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_runscript _0845E329
	me_setmsg MEVENT_STATUS_SUCCESS, _0845E34F
	me_setmsg MEVENT_STATUS_FAILURE, _0845E387
	me_end

_0845E329:
	setvaddress _0845E329
	getpartysize
	compare VAR_RESULT, PARTY_SIZE
	vgoto_if EQUAL, _0845E34C
	givemon SPECIES_LUVDISC, 15, ITEM_BERRY_JUICE
	setmysteryeventstatus MEVENT_STATUS_SUCCESS
	end

_0845E34C:
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

.ifdef ENGLISH
_0845E34F:
	.string "A POKéMON was added to the\n"
	.string "player's party.$"

_0845E387:
	.string "The player's party is full.\n"
	.string "A POKéMON couldn't be added.$"
.else @ GERMAN
_0845E34F:
	.string "Ein POKéMON wurde in das Team des\n"
	.string "Spielers aufgenommen.$"

_0845E387:
	.string "Das Team des Spielers ist vollständig.\n"
	.string "Es kann kein weiteres POKéMON\l"
	.string "aufgenommen werden.$"
.endif @ GERMAN

gDebugMysteryEventMarineRibbonScript::
	me_checkcompat gDebugMysteryEventMarineRibbonScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, _0845E3FE, _0845E3FEEnd
_0845E3FE:
	me_giveribbon MARINE_RIBBON - FIRST_GIFT_RIBBON, 0x1
	me_end
_0845E3FEEnd:
	.size _0845E3FE, _0845E3FEEnd - _0845E3FE
gDebugMysteryEventMarineRibbonScriptEnd::

gDebugMysteryEventNationalDexScript::
	me_checkcompat gDebugMysteryEventNationalDexScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, _0845E420, _0845E420End
_0845E420:
	me_givenationaldex
	me_end
_0845E420End:
	.size _0845E420, _0845E420End - _0845E420
gDebugMysteryEventNationalDexScriptEnd::

gDebugMysteryEventRareWordScript::
	me_checkcompat gDebugMysteryEventRareWordScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, _0845E440, _0845E440End
_0845E440:
	me_addrareword EC_INDEX(EC_WORD_YES_SIR_EXCL)
	me_end
_0845E440End:
	.size _0845E440, _0845E440End - _0845E440
gDebugMysteryEventRareWordScriptEnd::

gDebugMysteryEventPokemonGiftScript::
	me_checkcompat gDebugMysteryEventPokemonGiftScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, _0845E461, _0845E461End
_0845E461:
	me_givepokemon gDebugMysteryEventPokemonGiftData
	me_end

gDebugMysteryEventPokemonGiftData::
	.space 100

gDebugMysteryEventPokemonGiftMailData::
	.space 36
_0845E461End:
	.size _0845E461, _0845E461End - _0845E461
gDebugMysteryEventPokemonGiftScriptEnd::

gDebugMysteryEventEReaderTrainerScript::
	me_checkcompat gDebugMysteryEventEReaderTrainerScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_addtrainer gDebugMysteryEventEReaderTrainerData
	me_end

gDebugMysteryEventEReaderTrainerData::
	.space 256
gDebugMysteryEventEReaderTrainerScriptEnd::

gDebugMysteryEventResetRtcScript::
	me_checkcompat gDebugMysteryEventResetRtcScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_enableresetrtc
	me_end
gDebugMysteryEventResetRtcScriptEnd::

gDebugMysteryEventGanlonBerryScript::
	me_checkcompat gDebugMysteryEventGanlonBerryScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_checksum 0x0, _0845E637, _0845E637End
_0845E637:
	me_initramscript MAP_PETALBURG_CITY_GYM, LOCALID_PETALBURG_GYM_NORMAN, _0845E683, _0845E683End
	me_setmsg MEVENT_STATUS_FF, _0845E64C
	me_setstatus MEVENT_STATUS_SUCCESS
	me_end

.ifdef ENGLISH
_0845E64C:
	.string "Go see your dad at the\n"
	.string "PETALBURG GYM.$"
.else @ GERMAN
_0845E64C:
	.string "Besuche deinen Vater in der ARENA\n"
	.string "von BLÜTENBURG CITY.$"
.endif @ GERMAN

_0845E683:
	setvaddress _0845E683
	checkitem ITEM_GANLON_BERRY, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, _0845E6BF
	checkpcitem ITEM_GANLON_BERRY, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, _0845E6BF
	lock
	faceplayer
	vmessage _0845E6C0
	waitmessage
	waitbuttonpress
	setorcopyvar VAR_0x8000, ITEM_GANLON_BERRY
	setorcopyvar VAR_0x8001, 0x1
	callstd STD_OBTAIN_ITEM
	release
	endram
_0845E6BF:
	returnram

.ifdef ENGLISH
_0845E6C0:
	.string "DAD: Hi, {PLAYER}!\p"
	.string "I just received a rare BERRY.\n"
	.string "I'd like you to have it.$"
.else @ GERMAN
_0845E6C0:
	.string "VATER: Hi, {PLAYER}!\p"
	.string "Ich habe gerade diese seltene BEERE\n"
	.string "erhalten. Ich schenke sie dir!$"
.endif @GERMAN

_0845E637End:
	.size _0845E637, _0845E637End - _0845E637
_0845E683End:
	.size _0845E683, _0845E683End - _0845E683
gDebugMysteryEventGanlonBerryScriptEnd::

gDebugMysteryEventRegisteelDollScript::
	me_checkcompat gDebugMysteryEventRegisteelDollScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, _0845E730, _0845E730End
_0845E730:
	me_runscript _0845E736
	me_end

_0845E736:
	setvaddress _0845E736
	bufferdecorationname STR_VAR_1, DECOR_REGISTEEL_DOLL
	adddecoration DECOR_REGISTEEL_DOLL
	compare VAR_RESULT, FALSE
	vgoto_if EQUAL, _0845E755
	vbuffermessage _0845E75D
	setmysteryeventstatus MEVENT_STATUS_SUCCESS
	end

_0845E755:
	vbuffermessage _0845E771
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

.ifdef ENGLISH
_0845E75D:
	.string "{STR_VAR_1} was received!$"
_0845E771:
	.string "There was no room to accept\n"
	.string "{STR_VAR_1}...$"
.else @ GERMAN
_0845E75D:
	.string "{STR_VAR_1} wurde übergeben.$"
_0845E771:
	.string "Es ist kein Platz für {STR_VAR_1}\n"
	.string "vorhanden...$"
.endif @ GERMAN

_0845E730End:
	.size _0845E730, _0845E730End - _0845E730
gDebugMysteryEventRegisteelDollScriptEnd::

gDebugMysteryEventRecordMixingGiftScript::
	me_checkcompat gDebugMysteryEventRecordMixingGiftScript, unkConstant, unkConstant, 0x4, VERSION_MASK
	me_crc 0x0, gDebugMysteryEventRecordMixingGiftData, gDebugMysteryEventRecordMixingGiftDataEnd
gDebugMysteryEventRecordMixingGiftData::
	me_setrecordmixinggift 0x1, 0x3, ITEM_POTION
	me_end
gDebugMysteryEventRecordMixingGiftDataEnd:
	.size gDebugMysteryEventRecordMixingGiftData, gDebugMysteryEventRecordMixingGiftDataEnd - gDebugMysteryEventRecordMixingGiftData
gDebugMysteryEventRecordMixingGiftScriptEnd::

.endif @ DEBUG
