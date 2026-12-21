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
	.include "asm/macros/mystery_event_script.inc"

.if DEBUG
	.section .rodata

@ The 16-bit check groups all European languages together; the 32-bit check distinguishes them.
.ifdef ENGLISH
    .set LANGUAGE_MASK_16, MEVENT_LANGUAGE_ENGLISH
.else
    .set LANGUAGE_MASK_16, MEVENT_LANGUAGE_GERMAN
.endif

.ifdef ENGLISH
    .set LANGUAGE_MASK_32, MEVENT_LANGUAGE_ENGLISH
.endif
.ifdef GERMAN
    .set LANGUAGE_MASK_32, MEVENT_LANGUAGE_GERMAN
.endif
.ifdef ITALIAN
    .set LANGUAGE_MASK_32, MEVENT_LANGUAGE_ITALIAN
.endif
.ifdef FRENCH
    .set LANGUAGE_MASK_32, MEVENT_LANGUAGE_FRENCH
.endif
.ifdef SPANISH
    .set LANGUAGE_MASK_32, MEVENT_LANGUAGE_SPANISH
.endif

.ifdef SAPPHIRE
    .set VERSION_MASK, MEVENT_VERSION_SAPPHIRE
.else @ RUBY
    .set VERSION_MASK, MEVENT_VERSION_RUBY
.endif @ RUBY

gDebugMysteryEventEonTicketScript::
	me_checkcompat gDebugMysteryEventEonTicketScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, sDebugMysteryEventEonTicketPayload, sDebugMysteryEventEonTicketPayloadEnd
sDebugMysteryEventEonTicketPayload:
	me_initramscript MAP_PETALBURG_CITY_GYM, LOCALID_PETALBURG_GYM_NORMAN, sDebugMysteryEventEonTicketRamScript, sDebugMysteryEventEonTicketRamScriptEnd
	me_setrecordmixinggift 0x1, 0x5, ITEM_EON_TICKET
	me_runscript sDebugMysteryEventEonTicketResultScript
	me_end

.ifdef ENGLISH
sText_DebugMysteryEventEonTicketCollect:
	.string "Go see your father at the GYM in\n"
	.string "PETALBURG.$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventEonTicketCollect:
	.string "Lauf und besuche deinen Vater in der\n"
	.string "ARENA von BLÜTENBURG CITY.$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventEonTicketCollect:
	.string "Vai da tuo padre alla PALESTRA di\n"
	.string "PETALIPOLI.$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventEonTicketCollect:
	.string "Va voir ton père à l’ARENE de\n"
	.string "CLEMENTI-VILLE.$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventEonTicketCollect:
	.string "Ve a ver a tu padre al GIMNASIO de\n"
	.string "PETALIA.$"
.endif
sDebugMysteryEventEonTicketRamScript:
	setvaddress sDebugMysteryEventEonTicketRamScript
	checkitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, sDebugMysteryEventEonTicketRamScriptFinish
	checkpcitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, sDebugMysteryEventEonTicketRamScriptFinish
	checkflag FLAG_ENCOUNTERED_LATIAS_OR_LATIOS
	vgoto_if EQUAL, sDebugMysteryEventEonTicketRamScriptFinish
	lock
	faceplayer
	vmessage sText_DebugMysteryEventEonTicketLetter
	waitmessage
	waitbuttonpress
	checkitemspace ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, FALSE
	vgoto_if EQUAL, sDebugMysteryEventEonTicketNoKeyItemSpace
	setorcopyvar VAR_0x8000, ITEM_EON_TICKET
	setorcopyvar VAR_0x8001, 0x1
	callstd STD_OBTAIN_ITEM
	setflag FLAG_ENABLE_SHIP_SOUTHERN_ISLAND
	vmessage sText_DebugMysteryEventEonTicketReceived
	waitmessage
	waitbuttonpress
	release
sDebugMysteryEventEonTicketRamScriptFinish:
	endram
sDebugMysteryEventEonTicketNoKeyItemSpace:
	vmessage sText_DebugMysteryEventEonTicketKeyItemsFull
	waitmessage
	waitbuttonpress
	release
	end

.ifdef ENGLISH
sText_DebugMysteryEventEonTicketLetter:
	.string "DAD: {PLAYER}! Good to see you!\n"
	.string "There's a letter here for you, {PLAYER}.$"
sText_DebugMysteryEventEonTicketReceived:
	.string "DAD: It appears to be a ferry TICKET,\n"
	.string "but I've never seen one like it before.\p"
	.string "You should visit LILYCOVE and ask\n"
	.string "about it there.$"

sText_DebugMysteryEventEonTicketKeyItemsFull:
	.string "DAD: {PLAYER}, the KEY ITEMS POCKET in\n"
	.string "your BAG is full.\p"
	.string "Move some key items for safekeeping\n"
	.string "in your PC, then come see me.$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventEonTicketLetter:
	.string "VATER: {PLAYER}! Schön, dich zu sehen!\n"
	.string "Hier ist ein Brief für dich, {PLAYER}.$"
sText_DebugMysteryEventEonTicketReceived:
	.string "VATER: Ich bin mir nicht sicher, es\n"
	.string "könnte ein TICKET für eine Fähre sein.\p"
	.string "Du solltest nach SEEGRASULB CITY gehen\n"
	.string "und dich dort genauer erkundigen.$"

sText_DebugMysteryEventEonTicketKeyItemsFull:
	.string "VATER: {PLAYER}, die BASIS-TASCHE\n"
	.string "deines BEUTELS ist voll.\p"
	.string "Lagere einige deiner Basis-Items in\n"
	.string "deinem PC und komm dann wieder.$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventEonTicketLetter:
	.string "PAPÀ: {PLAYER}! Che bello vederti!\n"
	.string "C’è una lettera per te, {PLAYER}.$"
sText_DebugMysteryEventEonTicketReceived:
	.string "PAPÀ: Sembra il BIGLIETTO per un\n"
	.string "traghetto, mai visto uno così.\p"
	.string "Dovresti andare ad ALGHEPOLI\n"
	.string "e chiedere informazioni in proposito.$"
sText_DebugMysteryEventEonTicketKeyItemsFull:
	.string "PAPÀ: {PLAYER}, la TASCA STRUMENTI\n"
	.string "BASE nel tuo ZAINO è piena.\p"
	.string "Sposta qualche STRUMENTO BASE\n"
	.string "nel tuo PC e poi torna.$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventEonTicketLetter:
	.string "PAPA: {PLAYER}! Content de te voir!\n"
	.string "Il y a une lettre là pour toi, {PLAYER}.$"
sText_DebugMysteryEventEonTicketReceived:
	.string "PAPA: On dirait un PASSE pour le ferry,\n"
	.string "mais je n’en avais encore jamais vu.\p"
	.string "Tu devrais aller à NENUCRIQUE\n"
	.string "pour te renseigner.$"
sText_DebugMysteryEventEonTicketKeyItemsFull:
	.string "PAPA: {PLAYER}, la POCHE OBJETS RARES\n"
	.string "de ton SAC est pleine.\p"
	.string "Mets quelques-uns de ces objets en\n"
	.string "sûreté sur ton PC et reviens me voir.$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventEonTicketLetter:
	.string "PAPÁ: ¡{PLAYER}! ¡Qué alegría verte!\n"
	.string "Tengo una carta para ti.$"
sText_DebugMysteryEventEonTicketReceived:
	.string "PAPÁ: Parece que contiene un TICKET\n"
	.string "para el ferry. Pero es un poco raro...\p"
	.string "Deberías ir a CALAGUA para que te\n"
	.string "den más información.$"
sText_DebugMysteryEventEonTicketKeyItemsFull:
	.string "PAPÁ: {PLAYER}, el BOLSILLO de OBJETOS\n"
	.string "CLAVE de la MOCHILA está lleno.\p"
	.string "Guarda algunos objetos en tu PC para\n"
	.string "más seguridad y vuelve a visitarme.$"
.endif

sDebugMysteryEventEonTicketRamScriptEnd:
	.size sDebugMysteryEventEonTicketRamScript, sDebugMysteryEventEonTicketRamScriptEnd - sDebugMysteryEventEonTicketRamScript

sDebugMysteryEventEonTicketResultScript:
	setvaddress sDebugMysteryEventEonTicketResultScript
	checkitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, sDebugMysteryEventEonTicketAlreadyUsed
	checkpcitem ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, sDebugMysteryEventEonTicketAlreadyUsed
	checkflag FLAG_ENCOUNTERED_LATIAS_OR_LATIOS
	vgoto_if EQUAL, sDebugMysteryEventEonTicketAlreadyUsed
	checkitemspace ITEM_EON_TICKET, 0x1
	compare VAR_RESULT, FALSE
	vgoto_if EQUAL, sDebugMysteryEventEonTicketBagFull
	vbuffermessage sText_DebugMysteryEventEonTicketCollect
	setmysteryeventstatus MEVENT_STATUS_SUCCESS
	end

sDebugMysteryEventEonTicketAlreadyUsed:
	vbuffermessage sText_DebugMysteryEventEonTicketAlreadyUsed
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

sDebugMysteryEventEonTicketBagFull:
	vbuffermessage sText_DebugMysteryEventEonTicketBagFull
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

.ifdef ENGLISH
sText_DebugMysteryEventEonTicketAlreadyUsed:
	.string "This EVENT may be played only once.$"
sText_DebugMysteryEventEonTicketBagFull:
	.string "Your BAG's KEY ITEMS POCKET is full.$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventEonTicketAlreadyUsed:
	.string "Dieses GESCHEHEN kann nur einmal\n"
	.string "gespielt werden.$"
sText_DebugMysteryEventEonTicketBagFull:
	.string "Deine BASIS-TASCHE ist voll.$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventEonTicketAlreadyUsed:
	.string "Si può partecipare a questo EVENTO solo\n"
	.string "una volta.$"
sText_DebugMysteryEventEonTicketBagFull:
	.string "La TASCA STRUMENTI BASE \n"
	.string "del tuo ZAINO è piena.$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventEonTicketAlreadyUsed:
	.string "Cet EVENEMENT ne se produit\n"
	.string "qu’une seule fois.$"
sText_DebugMysteryEventEonTicketBagFull:
	.string "La POCHE OBJETS RARES de ton SAC\n"
	.string "est pleine.$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventEonTicketAlreadyUsed:
	.string "Sólo se puede jugar a este EVENTO\n"
	.string "una vez.$"
sText_DebugMysteryEventEonTicketBagFull:
	.string "El BOLSILLO de OBJETOS CLAVE\n"
	.string "de la MOCHILA está lleno.$"
.endif

sDebugMysteryEventEonTicketPayloadEnd:
	.size sDebugMysteryEventEonTicketPayload, sDebugMysteryEventEonTicketPayloadEnd - sDebugMysteryEventEonTicketPayload
gDebugMysteryEventEonTicketScriptEnd::

gDebugMysteryEventEnigmaBerryScript::
	me_checkcompat gDebugMysteryEventEnigmaBerryScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_checksum 0x0, sDebugMysteryEventEnigmaBerryPayload, sDebugMysteryEventEnigmaBerryPayloadEnd
sDebugMysteryEventEnigmaBerryPayload:
	me_setenigmaberry gDebugMysteryEventEnigmaBerryData
	me_end

gDebugMysteryEventEnigmaBerryData::
	.space 0x530
sDebugMysteryEventEnigmaBerryPayloadEnd:
	.size sDebugMysteryEventEnigmaBerryPayload, sDebugMysteryEventEnigmaBerryPayloadEnd - sDebugMysteryEventEnigmaBerryPayload
gDebugMysteryEventEnigmaBerryScriptEnd::

gDebugMysteryEventLuvdiscGiftScript::
	me_checkcompat gDebugMysteryEventLuvdiscGiftScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_runscript sDebugMysteryEventLuvdiscGiftResultScript
	me_setmsg MEVENT_STATUS_SUCCESS, sText_DebugMysteryEventLuvdiscGiftReceived
	me_setmsg MEVENT_STATUS_FAILURE, sText_DebugMysteryEventLuvdiscGiftPartyFull
	me_end

sDebugMysteryEventLuvdiscGiftResultScript:
	setvaddress sDebugMysteryEventLuvdiscGiftResultScript
	getpartysize
	compare VAR_RESULT, PARTY_SIZE
	vgoto_if EQUAL, sDebugMysteryEventLuvdiscGiftPartyFull
	givemon SPECIES_LUVDISC, 15, ITEM_BERRY_JUICE
	setmysteryeventstatus MEVENT_STATUS_SUCCESS
	end

sDebugMysteryEventLuvdiscGiftPartyFull:
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

.ifdef ENGLISH
sText_DebugMysteryEventLuvdiscGiftReceived:
	.string "A POKéMON was added to the\n"
	.string "player's party.$"

sText_DebugMysteryEventLuvdiscGiftPartyFull:
	.string "The player's party is full.\n"
	.string "A POKéMON couldn't be added.$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventLuvdiscGiftReceived:
	.string "Ein POKéMON wurde in das Team des\n"
	.string "Spielers aufgenommen.$"

sText_DebugMysteryEventLuvdiscGiftPartyFull:
	.string "Das Team des Spielers ist vollständig.\n"
	.string "Es kann kein weiteres POKéMON\l"
	.string "aufgenommen werden.$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventLuvdiscGiftReceived:
	.string "È stato aggiunto un POKéMON\n"
	.string "alla tua squadra.$"
sText_DebugMysteryEventLuvdiscGiftPartyFull:
	.string "La tua squadra è completa.\n"
	.string "Impossibile aggiungere un POKéMON.$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventLuvdiscGiftReceived:
	.string "Un POKéMON a été ajouté à l’équipe\n"
	.string "du joueur.$"
sText_DebugMysteryEventLuvdiscGiftPartyFull:
	.string "L’équipe du joueur est complète.\n"
	.string "Impossible d’y ajouter un POKéMON.$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventLuvdiscGiftReceived:
	.string "Se ha añadido un POKéMON al\n"
	.string "equipo del jugador.$"
sText_DebugMysteryEventLuvdiscGiftPartyFull:
	.string "El equipo del jugador está completo.\n"
	.string "No se ha podido añadir ningún POKéMON.$"
.endif

gDebugMysteryEventMarineRibbonScript::
	me_checkcompat gDebugMysteryEventMarineRibbonScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, sDebugMysteryEventMarineRibbonPayload, sDebugMysteryEventMarineRibbonPayloadEnd
sDebugMysteryEventMarineRibbonPayload:
	me_giveribbon MARINE_RIBBON - FIRST_GIFT_RIBBON, 0x1
	me_end
sDebugMysteryEventMarineRibbonPayloadEnd:
	.size sDebugMysteryEventMarineRibbonPayload, sDebugMysteryEventMarineRibbonPayloadEnd - sDebugMysteryEventMarineRibbonPayload
gDebugMysteryEventMarineRibbonScriptEnd::

gDebugMysteryEventNationalDexScript::
	me_checkcompat gDebugMysteryEventNationalDexScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, sDebugMysteryEventNationalDexPayload, sDebugMysteryEventNationalDexPayloadEnd
sDebugMysteryEventNationalDexPayload:
	me_givenationaldex
	me_end
sDebugMysteryEventNationalDexPayloadEnd:
	.size sDebugMysteryEventNationalDexPayload, sDebugMysteryEventNationalDexPayloadEnd - sDebugMysteryEventNationalDexPayload
gDebugMysteryEventNationalDexScriptEnd::

gDebugMysteryEventRareWordScript::
	me_checkcompat gDebugMysteryEventRareWordScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, sDebugMysteryEventRareWordPayload, sDebugMysteryEventRareWordPayloadEnd
sDebugMysteryEventRareWordPayload:
	me_addrareword EC_INDEX(EC_WORD_YES_SIR_EXCL)
	me_end
sDebugMysteryEventRareWordPayloadEnd:
	.size sDebugMysteryEventRareWordPayload, sDebugMysteryEventRareWordPayloadEnd - sDebugMysteryEventRareWordPayload
gDebugMysteryEventRareWordScriptEnd::

gDebugMysteryEventPokemonGiftScript::
	me_checkcompat gDebugMysteryEventPokemonGiftScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, sDebugMysteryEventPokemonGiftPayload, sDebugMysteryEventPokemonGiftPayloadEnd
sDebugMysteryEventPokemonGiftPayload:
	me_givepokemon gDebugMysteryEventPokemonGiftData
	me_end

gDebugMysteryEventPokemonGiftData::
	.space 100

gDebugMysteryEventPokemonGiftMailData::
	.space 36
sDebugMysteryEventPokemonGiftPayloadEnd:
	.size sDebugMysteryEventPokemonGiftPayload, sDebugMysteryEventPokemonGiftPayloadEnd - sDebugMysteryEventPokemonGiftPayload
gDebugMysteryEventPokemonGiftScriptEnd::

gDebugMysteryEventEReaderTrainerScript::
	me_checkcompat gDebugMysteryEventEReaderTrainerScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_addtrainer gDebugMysteryEventEReaderTrainerData
	me_end

gDebugMysteryEventEReaderTrainerData::
	.space 256
gDebugMysteryEventEReaderTrainerScriptEnd::

gDebugMysteryEventResetRtcScript::
	me_checkcompat gDebugMysteryEventResetRtcScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_enableresetrtc
	me_end
gDebugMysteryEventResetRtcScriptEnd::

gDebugMysteryEventGanlonBerryScript::
	me_checkcompat gDebugMysteryEventGanlonBerryScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_checksum 0x0, sDebugMysteryEventGanlonBerryPayload, sDebugMysteryEventGanlonBerryPayloadEnd
sDebugMysteryEventGanlonBerryPayload:
	me_initramscript MAP_PETALBURG_CITY_GYM, LOCALID_PETALBURG_GYM_NORMAN, sDebugMysteryEventGanlonBerryRamScript, sDebugMysteryEventGanlonBerryRamScriptEnd
	me_setmsg MEVENT_STATUS_FF, sText_DebugMysteryEventGanlonBerryCollect
	me_setstatus MEVENT_STATUS_SUCCESS
	me_end

.ifdef ENGLISH
sText_DebugMysteryEventGanlonBerryCollect:
	.string "Go see your dad at the\n"
	.string "PETALBURG GYM.$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventGanlonBerryCollect:
	.string "Besuche deinen Vater in der ARENA\n"
	.string "von BLÜTENBURG CITY.$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventGanlonBerryCollect:
	.string "Vai a trovare tuo padre alla\n"
	.string "PALESTRA di PETALIPOLI.$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventGanlonBerryCollect:
	.string "Va voir ton père à l’ARENE de\n"
	.string "CLEMENTI-VILLE.$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventGanlonBerryCollect:
	.string "Ve a ver a tu padre al GIMNASIO\n"
	.string "de PETALIA.$"
.endif

sDebugMysteryEventGanlonBerryRamScript:
	setvaddress sDebugMysteryEventGanlonBerryRamScript
	checkitem ITEM_GANLON_BERRY, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, sDebugMysteryEventGanlonBerryAlreadyReceived
	checkpcitem ITEM_GANLON_BERRY, 0x1
	compare VAR_RESULT, TRUE
	vgoto_if EQUAL, sDebugMysteryEventGanlonBerryAlreadyReceived
	lock
	faceplayer
	vmessage sText_DebugMysteryEventGanlonBerryReceived
	waitmessage
	waitbuttonpress
	setorcopyvar VAR_0x8000, ITEM_GANLON_BERRY
	setorcopyvar VAR_0x8001, 0x1
	callstd STD_OBTAIN_ITEM
	release
	endram
sDebugMysteryEventGanlonBerryAlreadyReceived:
	returnram

.ifdef ENGLISH
sText_DebugMysteryEventGanlonBerryReceived:
	.string "DAD: Hi, {PLAYER}!\p"
	.string "I just received a rare BERRY.\n"
	.string "I'd like you to have it.$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventGanlonBerryReceived:
	.string "VATER: Hi, {PLAYER}!\p"
	.string "Ich habe gerade diese seltene BEERE\n"
	.string "erhalten. Ich schenke sie dir!$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventGanlonBerryReceived:
	.string "PAPÀ: Ciao, {PLAYER}!\p"
	.string "Ho appena ricevuto una BACCA rara.\n"
	.string "Vorrei che la prendessi tu.$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventGanlonBerryReceived:
	.string "PAPA: Bonjour, {PLAYER}!\p"
	.string "Je viens de recevoir une BAIE rare.\n"
	.string "Tiens, je te la donne.$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventGanlonBerryReceived:
	.string "PAPÁ: ¡Hola, {PLAYER}!\p"
	.string "Acabo de recibir una BAYA rara.\n"
	.string "Quiero que la veas.$"
.endif

sDebugMysteryEventGanlonBerryPayloadEnd:
	.size sDebugMysteryEventGanlonBerryPayload, sDebugMysteryEventGanlonBerryPayloadEnd - sDebugMysteryEventGanlonBerryPayload
sDebugMysteryEventGanlonBerryRamScriptEnd:
	.size sDebugMysteryEventGanlonBerryRamScript, sDebugMysteryEventGanlonBerryRamScriptEnd - sDebugMysteryEventGanlonBerryRamScript
gDebugMysteryEventGanlonBerryScriptEnd::

gDebugMysteryEventRegisteelDollScript::
	me_checkcompat gDebugMysteryEventRegisteelDollScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, sDebugMysteryEventRegisteelDollPayload, sDebugMysteryEventRegisteelDollPayloadEnd
sDebugMysteryEventRegisteelDollPayload:
	me_runscript sDebugMysteryEventRegisteelDollResultScript
	me_end

sDebugMysteryEventRegisteelDollResultScript:
	setvaddress sDebugMysteryEventRegisteelDollResultScript
	bufferdecorationname STR_VAR_1, DECOR_REGISTEEL_DOLL
	adddecoration DECOR_REGISTEEL_DOLL
	compare VAR_RESULT, FALSE
	vgoto_if EQUAL, sDebugMysteryEventRegisteelDollNoRoom
	vbuffermessage sText_DebugMysteryEventRegisteelDollReceived
	setmysteryeventstatus MEVENT_STATUS_SUCCESS
	end

sDebugMysteryEventRegisteelDollNoRoom:
	vbuffermessage sText_DebugMysteryEventRegisteelDollNoRoom
	setmysteryeventstatus MEVENT_STATUS_FAILURE
	end

.ifdef ENGLISH
sText_DebugMysteryEventRegisteelDollReceived:
	.string "{STR_VAR_1} was received!$"
sText_DebugMysteryEventRegisteelDollNoRoom:
	.string "There was no room to accept\n"
	.string "{STR_VAR_1}...$"
.endif
.ifdef GERMAN
sText_DebugMysteryEventRegisteelDollReceived:
	.string "{STR_VAR_1} wurde übergeben.$"
sText_DebugMysteryEventRegisteelDollNoRoom:
	.string "Es ist kein Platz für {STR_VAR_1}\n"
	.string "vorhanden...$"
.endif
.ifdef ITALIAN
sText_DebugMysteryEventRegisteelDollReceived:
	.string "Hai ricevuto {STR_VAR_1}!$"
sText_DebugMysteryEventRegisteelDollNoRoom:
	.string "Non hai spazio per {STR_VAR_1}...$"
.endif
.ifdef FRENCH
sText_DebugMysteryEventRegisteelDollReceived:
	.string "Tu as reçu {STR_VAR_1}!$"
sText_DebugMysteryEventRegisteelDollNoRoom:
	.string "Il n’y a pas de place pour recevoir\n"
	.string "{STR_VAR_1}...$"
.endif
.ifdef SPANISH
sText_DebugMysteryEventRegisteelDollReceived:
	.string "¡Has recibido {STR_VAR_1}!$"
sText_DebugMysteryEventRegisteelDollNoRoom:
	.string "No hay sitio para recibir\n"
	.string "{STR_VAR_1}...$"
.endif

sDebugMysteryEventRegisteelDollPayloadEnd:
	.size sDebugMysteryEventRegisteelDollPayload, sDebugMysteryEventRegisteelDollPayloadEnd - sDebugMysteryEventRegisteelDollPayload
gDebugMysteryEventRegisteelDollScriptEnd::

gDebugMysteryEventRecordMixingGiftScript::
	me_checkcompat gDebugMysteryEventRecordMixingGiftScript, LANGUAGE_MASK_16, LANGUAGE_MASK_32, 0x4, VERSION_MASK
	me_crc 0x0, gDebugMysteryEventRecordMixingGiftData, gDebugMysteryEventRecordMixingGiftDataEnd
gDebugMysteryEventRecordMixingGiftData::
	me_setrecordmixinggift 0x1, 0x3, ITEM_POTION
	me_end
gDebugMysteryEventRecordMixingGiftDataEnd:
	.size gDebugMysteryEventRecordMixingGiftData, gDebugMysteryEventRecordMixingGiftDataEnd - gDebugMysteryEventRecordMixingGiftData
gDebugMysteryEventRecordMixingGiftScriptEnd::

.endif @ DEBUG
