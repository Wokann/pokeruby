@ 0 ==
@ 1 !=
@ 2 <
@ 3 >
@ 4 &=

	.macro calculatedamage
	critical
	atk5
	atk6
	atk7
	.endm


	.macro attackcanceler
	.byte B_SCR_OP_ATTACKCANCELER
	.endm

	.macro accuracycheck failPtr, move
	.byte B_SCR_OP_ACCURACYCHECK
	.4byte \failPtr
	.2byte \move
	.endm

	.macro attackstring
	.byte B_SCR_OP_ATTACKSTRING
	.endm

	.macro ppreduce
	.byte B_SCR_OP_PPREDUCE
	.endm

	.macro critcalc
	.byte B_SCR_OP_CRITCALC
	.endm

	.macro damagecalc
	.byte B_SCR_OP_DAMAGECALC
	.endm

	.macro typecalc
	.byte B_SCR_OP_TYPECALC
	.endm

	.macro adjustnormaldamage
	.byte B_SCR_OP_ADJUSTNORMALDAMAGE
	.endm

	.macro adjustnormaldamage2
	.byte B_SCR_OP_ADJUSTNORMALDAMAGE2
	.endm

	.macro attackanimation
	.byte B_SCR_OP_ATTACKANIMATION
	.endm

	.macro waitanimation
	.byte B_SCR_OP_WAITANIMATION
	.endm

	.macro healthbarupdate battler
	.byte B_SCR_OP_HEALTHBARUPDATE
	.byte \battler
	.endm

	.macro datahpupdate battler
	.byte B_SCR_OP_DATAHPUPDATE
	.byte \battler
	.endm

	.macro critmessage
	.byte B_SCR_OP_CRITMESSAGE
	.endm

	.macro effectivenesssound
	.byte B_SCR_OP_EFFECTIVENESSSOUND
	.endm

	.macro resultmessage
	.byte B_SCR_OP_RESULTMESSAGE
	.endm

	.macro printstring id
	.byte B_SCR_OP_PRINTSTRING
	.2byte \id
	.endm

	.macro printselectionstring id
	.byte B_SCR_OP_PRINTSELECTIONSTRING
	.2byte \id
	.endm

	.macro waitmessage time
	.byte B_SCR_OP_WAITMESSAGE
	.2byte \time
	.endm

	.macro printfromtable table
	.byte B_SCR_OP_PRINTFROMTABLE
	.4byte \table
	.endm

	.macro printselectionstringfromtable table
	.byte B_SCR_OP_PRINTSELECTIONSTRINGFROMTABLE
	.4byte \table
	.endm

	.macro seteffectwithchance
	.byte B_SCR_OP_SETEFFECTWITHCHANCE
	.endm

	.macro seteffectprimary
	.byte B_SCR_OP_SETEFFECTPRIMARY
	.endm

	.macro seteffectsecondary
	.byte B_SCR_OP_SETEFFECTSECONDARY
	.endm

	.macro clearstatusfromeffect battler
	.byte B_SCR_OP_CLEARSTATUSFROMEFFECT
	.byte \battler
	.endm

	.macro tryfaintmon battler, checkFainted, ptr
	.byte B_SCR_OP_TRYFAINTMON
	.byte \battler
	.byte \checkFainted
	.4byte \ptr
	.endm

	.macro dofaintanimation battler
	.byte B_SCR_OP_DOFAINTANIMATION
	.byte \battler
	.endm

	.macro cleareffectsonfaint battler
	.byte B_SCR_OP_CLEAREFFECTSONFAINT
	.byte \battler
	.endm

	.macro jumpifstatus battler, status1, ptr
	.byte B_SCR_OP_JUMPIFSTATUS
	.byte \battler
	.4byte \status1
	.4byte \ptr
	.endm

	.macro jumpifstatus2 battler, status2, ptr
	.byte B_SCR_OP_JUMPIFSTATUS2
	.byte \battler
	.4byte \status2
	.4byte \ptr
	.endm

	.macro jumpifability battler, ability, ptr
	.byte B_SCR_OP_JUMPIFABILITY
	.byte \battler
	.byte \ability
	.4byte \ptr
	.endm

	.macro jumpifsideaffecting battler, sidestatus, ptr
	.byte B_SCR_OP_JUMPIFSIDEAFFECTING
	.byte \battler
	.2byte \sidestatus
	.4byte \ptr
	.endm

	.macro jumpifstat battler, ifflag, stat, value, ptr
	.byte B_SCR_OP_JUMPIFSTAT
	.byte \battler
	.byte \ifflag
	.byte \stat
	.byte \value
	.4byte \ptr
	.endm

	.macro jumpifstatus3condition battler, status3, condition, ptr
	.byte B_SCR_OP_JUMPIFSTATUS3CONDITION
	.byte \battler
	.4byte \status3
	.byte \condition
	.4byte \ptr
	.endm

	.macro jumpiftype battler, type, ptr
	.byte B_SCR_OP_JUMPIFTYPE
	.byte \battler
	.byte \type
	.4byte \ptr
	.endm

	.macro getexp battler
	.byte B_SCR_OP_GETEXP
	.byte \battler
	.endm

	.macro checkteamslost ptr
	.byte B_SCR_OP_CHECKTEAMSLOST
	.4byte \ptr
	.endm

	.macro movevaluescleanup
	.byte B_SCR_OP_MOVEVALUESCLEANUP
	.endm

	.macro setmultihit value
	.byte B_SCR_OP_SETMULTIHIT
	.byte \value
	.endm

	.macro decrementmultihit address
	.byte B_SCR_OP_DECREMENTMULTIHIT
	.4byte \address
	.endm

	.macro goto ptr
	.byte B_SCR_OP_GOTO
	.4byte \ptr
	.endm

	.macro jumpifbyte ifflag, checkaddr, byte, ptr
	.byte B_SCR_OP_JUMPIFBYTE
	.byte \ifflag
	.4byte \checkaddr
	.byte \byte
	.4byte \ptr
	.endm

	.macro jumpifhalfword ifflag, checkaddr, hword, ptr
	.byte B_SCR_OP_JUMPIFHALFWORD
	.byte \ifflag
	.4byte \checkaddr
	.2byte \hword
	.4byte \ptr
	.endm

	.macro jumpifword ifflag, checkaddr, word, ptr
	.byte B_SCR_OP_JUMPIFWORD
	.byte \ifflag
	.4byte \checkaddr
	.4byte \word
	.4byte \ptr
	.endm

	.macro jumpifarrayequal mem1, mem2, size, ptr
	.byte B_SCR_OP_JUMPIFARRAYEQUAL
	.4byte \mem1
	.4byte \mem2
	.byte \size
	.4byte \ptr
	.endm

	.macro jumpifarraynotequal mem1, mem2, size, ptr
	.byte B_SCR_OP_JUMPIFARRAYNOTEQUAL
	.4byte \mem1
	.4byte \mem2
	.byte \size
	.4byte \ptr
	.endm

	.macro setbyte ptr, byte
	.byte B_SCR_OP_SETBYTE
	.4byte \ptr
	.byte \byte
	.endm

	.macro addbyte ptr, byte
	.byte B_SCR_OP_ADDBYTE
	.4byte \ptr
	.byte \byte
	.endm

	.macro subbyte ptr, byte
	.byte B_SCR_OP_SUBBYTE
	.4byte \ptr
	.byte \byte
	.endm

	.macro copyarray dest, src, size
	.byte B_SCR_OP_COPYARRAY
	.4byte \dest
	.4byte \src
	.byte \size
	.endm

	.macro copyarraywithindex dest, src, index, size
	.byte B_SCR_OP_COPYARRAYWITHINDEX
	.4byte \dest
	.4byte \src
	.4byte \index
	.byte \size
	.endm

	.macro orbyte ptr, byte
	.byte B_SCR_OP_ORBYTE
	.4byte \ptr
	.byte \byte
	.endm

	.macro orhalfword ptr, hword
	.byte B_SCR_OP_ORHALFWORD
	.4byte \ptr
	.2byte \hword
	.endm

	.macro orword ptr, word
	.byte B_SCR_OP_ORWORD
	.4byte \ptr
	.4byte \word
	.endm

	.macro bicbyte ptr, byte
	.byte B_SCR_OP_BICBYTE
	.4byte \ptr
	.byte \byte
	.endm

	.macro bichalfword ptr, hword
	.byte B_SCR_OP_BICHALFWORD
	.4byte \ptr
	.2byte \hword
	.endm

	.macro bicword ptr, word
	.byte B_SCR_OP_BICWORD
	.4byte \ptr
	.4byte \word
	.endm

	.macro pause time
	.byte B_SCR_OP_PAUSE
	.2byte \time
	.endm

	.macro waitstate
	.byte B_SCR_OP_WAITSTATE
	.endm

	.macro healthbar_update battler
	.byte B_SCR_OP_HEALTHBAR_UPDATE
	.byte \battler
	.endm

	.macro return
	.byte B_SCR_OP_RETURN
	.endm

	.macro end
	.byte B_SCR_OP_END
	.endm

	.macro end2
	.byte B_SCR_OP_END2
	.endm

	.macro end3
	.byte B_SCR_OP_END3
	.endm

	.macro jumpifaffectedbyprotect ptr
	.byte B_SCR_OP_JUMPIFAFFECTEDBYPROTECT
	.4byte \ptr
	.endm

	.macro call ptr
	.byte B_SCR_OP_CALL
	.4byte \ptr
	.endm

	.macro jumpiftype2 battler, type, ptr
	.byte B_SCR_OP_JUMPIFTYPE2
	.byte \battler
	.byte \type
	.4byte \ptr
	.endm

	.macro jumpifabilitypresent ability, ptr
	.byte B_SCR_OP_JUMPIFABILITYPRESENT
	.byte \ability
	.4byte \ptr
	.endm

	.macro endselectionscript
	.byte B_SCR_OP_ENDSELECTIONSCRIPT
	.endm

	.macro playanimation battler, animType, arg
	.byte B_SCR_OP_PLAYANIMATION
	.byte \battler
	.byte \animType
	.4byte \arg
	.endm

	.macro playanimation_var battler, animType, arg
	.byte B_SCR_OP_PLAYANIMATION_VAR
	.byte \battler
	.4byte \animType
	.4byte \arg
	.endm

	.macro setgraphicalstatchangevalues
	.byte B_SCR_OP_SETGRAPHICALSTATCHANGEVALUES
	.endm

	.macro playstatchangeanimation battler, stats, statchange
	.byte B_SCR_OP_PLAYSTATCHANGEANIMATION
	.byte \battler
	.byte \stats
	.byte \statchange
	.endm

	.macro moveend endMode, endState
	.byte B_SCR_OP_MOVEEND
	.byte \endMode
	.byte \endState
	.endm

	.macro typecalc2
	.byte B_SCR_OP_TYPECALC2
	.endm

	.macro returnatktoball
	.byte B_SCR_OP_RETURNATKTOBALL
	.endm

	.macro getswitchedmondata battler
	.byte B_SCR_OP_GETSWITCHEDMONDATA
	.byte \battler
	.endm

	.macro switchindataupdate battler
	.byte B_SCR_OP_SWITCHINDATAUPDATE
	.byte \battler
	.endm

	.macro switchinanim battler, dontclearsubstitutebit
	.byte B_SCR_OP_SWITCHINANIM
	.byte \battler
	.byte \dontclearsubstitutebit
	.endm

	.macro jumpifcantswitch battler, ptr
	.byte B_SCR_OP_JUMPIFCANTSWITCH
	.byte \battler
	.4byte \ptr
	.endm

	.macro openpartyscreen battler, ptr
	.byte B_SCR_OP_OPENPARTYSCREEN
	.byte \battler
	.4byte \ptr
	.endm

	.macro switchhandleorder battler, state
	.byte B_SCR_OP_SWITCHHANDLEORDER
	.byte \battler
	.byte \state
	.endm

	.macro switchineffects battler
	.byte B_SCR_OP_SWITCHINEFFECTS
	.byte \battler
	.endm

	.macro trainerslidein battler
	.byte B_SCR_OP_TRAINERSLIDEIN
	.byte \battler
	.endm

	.macro playse song
	.byte B_SCR_OP_PLAYSE
	.2byte \song
	.endm

	.macro fanfare song
	.byte B_SCR_OP_FANFARE
	.2byte \song
	.endm

	.macro playfaintcry battler
	.byte B_SCR_OP_PLAYFAINTCRY
	.byte \battler
	.endm

	.macro endlinkbattle
	.byte B_SCR_OP_ENDLINKBATTLE
	.endm

	.macro returntoball battler
	.byte B_SCR_OP_RETURNTOBALL
	.byte \battler
	.endm

	.macro handlelearnnewmove learnedMovePtr, nothingToLearnPtr, isFirstMove
	.byte B_SCR_OP_HANDLELEARNNEWMOVE
	.4byte \learnedMovePtr
	.4byte \nothingToLearnPtr
	.byte \isFirstMove
	.endm

	.macro yesnoboxlearnmove forgotMovePtr
	.byte B_SCR_OP_YESNOBOXLEARNMOVE
	.4byte \forgotMovePtr
	.endm

	.macro yesnoboxstoplearningmove noPtr
	.byte B_SCR_OP_YESNOBOXSTOPLEARNINGMOVE
	.4byte \noPtr
	.endm

	.macro hitanimation battler
	.byte B_SCR_OP_HITANIMATION
	.byte \battler
	.endm

	.macro getmoneyreward
	.byte B_SCR_OP_GETMONEYREWARD
	.endm

	.macro updatebattlermoves battler
	.byte B_SCR_OP_UPDATEBATTLERMOVES
	.byte \battler
	.endm

	.macro swapattackerwithtarget
	.byte B_SCR_OP_SWAPATTACKERWITHTARGET
	.endm

	.macro incrementgamestat stat
	.byte B_SCR_OP_INCREMENTGAMESTAT
	.byte \stat
	.endm

	.macro drawpartystatussummary battler
	.byte B_SCR_OP_DRAWPARTYSTATUSSUMMARY
	.byte \battler
	.endm

	.macro hidepartystatussummary battler
	.byte B_SCR_OP_HIDEPARTYSTATUSSUMMARY
	.byte \battler
	.endm

	.macro jumptocalledmove notChosenMove
	.byte B_SCR_OP_JUMPTOCALLEDMOVE
	.byte \notChosenMove
	.endm

	.macro statusanimation battler
	.byte B_SCR_OP_STATUSANIMATION
	.byte \battler
	.endm

	.macro status2animation battler, status2
	.byte B_SCR_OP_STATUS2ANIMATION
	.byte \battler
	.4byte \status2
	.endm

	.macro chosenstatusanimation battler, isStatus2, status
	.byte B_SCR_OP_CHOSENSTATUSANIMATION
	.byte \battler
	.byte \isStatus2
	.4byte \status
	.endm

	.macro yesnobox
	.byte B_SCR_OP_YESNOBOX
	.endm

	.macro cancelallactions
	.byte B_SCR_OP_CANCELALLACTIONS
	.endm

	.macro adjustsetdamage
	.byte B_SCR_OP_ADJUSTSETDAMAGE
	.endm

	.macro removeitem battler
	.byte B_SCR_OP_REMOVEITEM
	.byte \battler
	.endm

	.macro atknameinbuff1
	.byte B_SCR_OP_ATKNAMEINBUFF1
	.endm

	.macro drawlvlupbox
	.byte B_SCR_OP_DRAWLVLUPBOX
	.endm

	.macro resetsentmonsvalue
	.byte B_SCR_OP_RESETSENTMONSVALUE
	.endm

	.macro setatktoplayer0
	.byte B_SCR_OP_SETATKTOPLAYER0
	.endm

	.macro makevisible battler
	.byte B_SCR_OP_MAKEVISIBLE
	.byte \battler
	.endm

	.macro recordlastability battler
	.byte B_SCR_OP_RECORDLASTABILITY
	.byte \battler
	.endm

	.macro buffermovetolearn
	.byte B_SCR_OP_BUFFERMOVETOLEARN
	.endm

	.macro jumpifplayerran ptr
	.byte B_SCR_OP_JUMPIFPLAYERRAN
	.4byte \ptr
	.endm

	.macro hpthresholds battler
	.byte B_SCR_OP_HPTHRESHOLDS
	.byte \battler
	.endm

	.macro hpthresholds2 battler
	.byte B_SCR_OP_HPTHRESHOLDS2
	.byte \battler
	.endm

	.macro useitemonopponent
	.byte B_SCR_OP_USEITEMONOPPONENT
	.endm

	.macro various battler, id
	.byte B_SCR_OP_VARIOUS
	.byte \battler
	.byte \id
	.endm

	.macro setprotectlike
	.byte B_SCR_OP_SETPROTECTLIKE
	.endm

	.macro tryexplosion
	.byte B_SCR_OP_TRYEXPLOSION
	.endm

	.macro setatkhptozero
	.byte B_SCR_OP_SETATKHPTOZERO
	.endm

	.macro jumpifnexttargetvalid ptr
	.byte B_SCR_OP_JUMPIFNEXTTARGETVALID
	.4byte \ptr
	.endm

	.macro tryhealhalfhealth ptr, battler
	.byte B_SCR_OP_TRYHEALHALFHEALTH
	.4byte \ptr
	.byte \battler
	.endm

	.macro trymirrormove
	.byte B_SCR_OP_TRYMIRRORMOVE
	.endm

	.macro setrain
	.byte B_SCR_OP_SETRAIN
	.endm

	.macro setreflect
	.byte B_SCR_OP_SETREFLECT
	.endm

	.macro setseeded
	.byte B_SCR_OP_SETSEEDED
	.endm

	.macro manipulatedamage mode
	.byte B_SCR_OP_MANIPULATEDAMAGE
	.byte \mode
	.endm

	.macro trysetrest ptr
	.byte B_SCR_OP_TRYSETREST
	.4byte \ptr
	.endm

	.macro jumpifnotfirstturn ptr
	.byte B_SCR_OP_JUMPIFNOTFIRSTTURN
	.4byte \ptr
	.endm

	.macro nop
	.byte B_SCR_OP_NOP
	.endm

	.macro jumpifcantmakeasleep ptr
	.byte B_SCR_OP_JUMPIFCANTMAKEASLEEP
	.4byte \ptr
	.endm

	.macro stockpile
	.byte B_SCR_OP_STOCKPILE
	.endm

	.macro stockpiletobasedamage ptr
	.byte B_SCR_OP_STOCKPILETOBASEDAMAGE
	.4byte \ptr
	.endm

	.macro stockpiletohpheal ptr
	.byte B_SCR_OP_STOCKPILETOHPHEAL
	.4byte \ptr
	.endm

	.macro negativedamage
	.byte B_SCR_OP_NEGATIVEDAMAGE
	.endm

	.macro statbuffchange flags, jumpptr
	.byte B_SCR_OP_STATBUFFCHANGE
	.byte \flags
	.4byte \jumpptr
	.endm

	.macro normalisebuffs
	.byte B_SCR_OP_NORMALISEBUFFS
	.endm

	.macro setbide
	.byte B_SCR_OP_SETBIDE
	.endm

	.macro confuseifrepeatingattackends
	.byte B_SCR_OP_CONFUSEIFREPEATINGATTACKENDS
	.endm

	.macro setmultihitcounter count
	.byte B_SCR_OP_SETMULTIHITCOUNTER
	.byte \count
	.endm

	.macro initmultihitstring
	.byte B_SCR_OP_INITMULTIHITSTRING
	.endm

	.macro forcerandomswitch ptr
	.byte B_SCR_OP_FORCERANDOMSWITCH
	.4byte \ptr
	.endm

	.macro tryconversiontypechange ptr
	.byte B_SCR_OP_TRYCONVERSIONTYPECHANGE
	.4byte \ptr
	.endm

	.macro givepaydaymoney
	.byte B_SCR_OP_GIVEPAYDAYMONEY
	.endm

	.macro setlightscreen
	.byte B_SCR_OP_SETLIGHTSCREEN
	.endm

	.macro tryKO ptr
	.byte B_SCR_OP_TRYKO
	.4byte \ptr
	.endm

	.macro damagetohalftargethp
	.byte B_SCR_OP_DAMAGETOHALFTARGETHP
	.endm

	.macro setsandstorm
	.byte B_SCR_OP_SETSANDSTORM
	.endm

	.macro weatherdamage
	.byte B_SCR_OP_WEATHERDAMAGE
	.endm

	.macro tryinfatuating ptr
	.byte B_SCR_OP_TRYINFATUATING
	.4byte \ptr
	.endm

	.macro updatestatusicon battler
	.byte B_SCR_OP_UPDATESTATUSICON
	.byte \battler
	.endm

	.macro setmist
	.byte B_SCR_OP_SETMIST
	.endm

	.macro setfocusenergy
	.byte B_SCR_OP_SETFOCUSENERGY
	.endm

	.macro transformdataexecution
	.byte B_SCR_OP_TRANSFORMDATAEXECUTION
	.endm

	.macro setsubstitute
	.byte B_SCR_OP_SETSUBSTITUTE
	.endm

	.macro mimicattackcopy ptr
	.byte B_SCR_OP_MIMICATTACKCOPY
	.4byte \ptr
	.endm

	.macro metronome
	.byte B_SCR_OP_METRONOME
	.endm

	.macro dmgtolevel
	.byte B_SCR_OP_DMGTOLEVEL
	.endm

	.macro psywavedamageeffect
	.byte B_SCR_OP_PSYWAVEDAMAGEEFFECT
	.endm

	.macro counterdamagecalculator ptr
	.byte B_SCR_OP_COUNTERDAMAGECALCULATOR
	.4byte \ptr
	.endm

	.macro mirrorcoatdamagecalculator ptr
	.byte B_SCR_OP_MIRRORCOATDAMAGECALCULATOR
	.4byte \ptr
	.endm

	.macro disablelastusedattack ptr
	.byte B_SCR_OP_DISABLELASTUSEDATTACK
	.4byte \ptr
	.endm

	.macro trysetencore ptr
	.byte B_SCR_OP_TRYSETENCORE
	.4byte \ptr
	.endm

	.macro painsplitdmgcalc ptr
	.byte B_SCR_OP_PAINSPLITDMGCALC
	.4byte \ptr
	.endm

	.macro settypetorandomresistance ptr
	.byte B_SCR_OP_SETTYPETORANDOMRESISTANCE
	.4byte \ptr
	.endm

	.macro setalwayshitflag
	.byte B_SCR_OP_SETALWAYSHITFLAG
	.endm

	.macro copymovepermanently ptr
	.byte B_SCR_OP_COPYMOVEPERMANENTLY
	.4byte \ptr
	.endm

	.macro trychoosesleeptalkmove ptr
	.byte B_SCR_OP_TRYCHOOSESLEEPTALKMOVE
	.4byte \ptr
	.endm

	.macro setdestinybond
	.byte B_SCR_OP_SETDESTINYBOND
	.endm

	.macro trysetdestinybondtohappen
	.byte B_SCR_OP_TRYSETDESTINYBONDTOHAPPEN
	.endm

	.macro remaininghptopower
	.byte B_SCR_OP_REMAININGHPTOPOWER
	.endm

	.macro tryspiteppreduce ptr
	.byte B_SCR_OP_TRYSPITEPPREDUCE
	.4byte \ptr
	.endm

	.macro healpartystatus
	.byte B_SCR_OP_HEALPARTYSTATUS
	.endm

	.macro cursetarget ptr
	.byte B_SCR_OP_CURSETARGET
	.4byte \ptr
	.endm

	.macro trysetspikes ptr
	.byte B_SCR_OP_TRYSETSPIKES
	.4byte \ptr
	.endm

	.macro setforesight
	.byte B_SCR_OP_SETFORESIGHT
	.endm

	.macro trysetperishsong ptr
	.byte B_SCR_OP_TRYSETPERISHSONG
	.4byte \ptr
	.endm

	.macro rolloutdamagecalculation
	.byte B_SCR_OP_ROLLOUTDAMAGECALCULATION
	.endm

	.macro jumpifconfusedandstatmaxed stat, ptr
	.byte B_SCR_OP_JUMPIFCONFUSEDANDSTATMAXED
	.byte \stat
	.4byte \ptr
	.endm

	.macro furycuttercalc
	.byte B_SCR_OP_FURYCUTTERCALC
	.endm

	.macro friendshiptodamagecalculation
	.byte B_SCR_OP_FRIENDSHIPTODAMAGECALCULATION
	.endm

	.macro presentdamagecalculation
	.byte B_SCR_OP_PRESENTDAMAGECALCULATION
	.endm

	.macro setsafeguard
	.byte B_SCR_OP_SETSAFEGUARD
	.endm

	.macro magnitudedamagecalculation
	.byte B_SCR_OP_MAGNITUDEDAMAGECALCULATION
	.endm

	.macro jumpifnopursuitswitchdmg ptr
	.byte B_SCR_OP_JUMPIFNOPURSUITSWITCHDMG
	.4byte \ptr
	.endm

	.macro setsunny
	.byte B_SCR_OP_SETSUNNY
	.endm

	.macro maxattackhalvehp ptr
	.byte B_SCR_OP_MAXATTACKHALVEHP
	.4byte \ptr
	.endm

	.macro copyfoestats ptr
	.byte B_SCR_OP_COPYFOESTATS
	.4byte \ptr
	.endm

	.macro rapidspinfree
	.byte B_SCR_OP_RAPIDSPINFREE
	.endm

	.macro setdefensecurlbit
	.byte B_SCR_OP_SETDEFENSECURLBIT
	.endm

	.macro recoverbasedonsunlight ptr
	.byte B_SCR_OP_RECOVERBASEDONSUNLIGHT
	.4byte \ptr
	.endm

	.macro hiddenpowercalc
	.byte B_SCR_OP_HIDDENPOWERCALC
	.endm

	.macro selectfirstvalidtarget
	.byte B_SCR_OP_SELECTFIRSTVALIDTARGET
	.endm

	.macro trysetfutureattack ptr
	.byte B_SCR_OP_TRYSETFUTUREATTACK
	.4byte \ptr
	.endm

	.macro trydobeatup endPtr, failPtr
	.byte B_SCR_OP_TRYDOBEATUP
	.4byte \endPtr
	.4byte \failPtr
	.endm

	.macro setsemiinvulnerablebit
	.byte B_SCR_OP_SETSEMIINVULNERABLEBIT
	.endm

	.macro clearsemiinvulnerablebit
	.byte B_SCR_OP_CLEARSEMIINVULNERABLEBIT
	.endm

	.macro setminimize
	.byte B_SCR_OP_SETMINIMIZE
	.endm

	.macro sethail
	.byte B_SCR_OP_SETHAIL
	.endm

	.macro trymemento ptr
	.byte B_SCR_OP_TRYMEMENTO
	.4byte \ptr
	.endm

	.macro setforcedtarget
	.byte B_SCR_OP_SETFORCEDTARGET
	.endm

	.macro setcharge
	.byte B_SCR_OP_SETCHARGE
	.endm

	.macro callenvironmentattack
	.byte B_SCR_OP_CALLENVIRONMENTATTACK
	.endm

	.macro cureifburnedparalyzedorpoisoned ptr
	.byte B_SCR_OP_CUREIFBURNEDPARALYZEDORPOISONED
	.4byte \ptr
	.endm

	.macro settorment ptr
	.byte B_SCR_OP_SETTORMENT
	.4byte \ptr
	.endm

	.macro jumpifnodamage ptr
	.byte B_SCR_OP_JUMPIFNODAMAGE
	.4byte \ptr
	.endm

	.macro settaunt ptr
	.byte B_SCR_OP_SETTAUNT
	.4byte \ptr
	.endm

	.macro trysethelpinghand ptr
	.byte B_SCR_OP_TRYSETHELPINGHAND
	.4byte \ptr
	.endm

	.macro tryswapitems ptr
	.byte B_SCR_OP_TRYSWAPITEMS
	.4byte \ptr
	.endm

	.macro trycopyability ptr
	.byte B_SCR_OP_TRYCOPYABILITY
	.4byte \ptr
	.endm

	.macro trywish turnNumber, ptr
	.byte B_SCR_OP_TRYWISH
	.byte \turnNumber
	.4byte \ptr
	.endm

	.macro trysetroots ptr
	.byte B_SCR_OP_TRYSETROOTS
	.4byte \ptr
	.endm

	.macro doubledamagedealtifdamaged
	.byte B_SCR_OP_DOUBLEDAMAGEDEALTIFDAMAGED
	.endm

	.macro setyawn ptr
	.byte B_SCR_OP_SETYAWN
	.4byte \ptr
	.endm

	.macro setdamagetohealthdifference ptr
	.byte B_SCR_OP_SETDAMAGETOHEALTHDIFFERENCE
	.4byte \ptr
	.endm

	.macro scaledamagebyhealthratio
	.byte B_SCR_OP_SCALEDAMAGEBYHEALTHRATIO
	.endm

	.macro tryswapabilities ptr
	.byte B_SCR_OP_TRYSWAPABILITIES
	.4byte \ptr
	.endm

	.macro tryimprison ptr
	.byte B_SCR_OP_TRYIMPRISON
	.4byte \ptr
	.endm

	.macro trysetgrudge ptr
	.byte B_SCR_OP_TRYSETGRUDGE
	.4byte \ptr
	.endm

	.macro weightdamagecalculation
	.byte B_SCR_OP_WEIGHTDAMAGECALCULATION
	.endm

	.macro assistattackselect ptr
	.byte B_SCR_OP_ASSISTATTACKSELECT
	.4byte \ptr
	.endm

	.macro trysetmagiccoat ptr
	.byte B_SCR_OP_TRYSETMAGICCOAT
	.4byte \ptr
	.endm

	.macro trysetsnatch ptr
	.byte B_SCR_OP_TRYSETSNATCH
	.4byte \ptr
	.endm

	.macro trygetintimidatetarget ptr
	.byte B_SCR_OP_TRYGETINTIMIDATETARGET
	.4byte \ptr
	.endm

	.macro switchoutabilities battler
	.byte B_SCR_OP_SWITCHOUTABILITIES
	.byte \battler
	.endm

	.macro jumpifhasnohp battler, ptr
	.byte B_SCR_OP_JUMPIFHASNOHP
	.byte \battler
	.4byte \ptr
	.endm

	.macro getsecretpowereffect
	.byte B_SCR_OP_GETSECRETPOWEREFFECT
	.endm

	.macro pickup
	.byte B_SCR_OP_PICKUP
	.endm

	.macro docastformchangeanimation
	.byte B_SCR_OP_DOCASTFORMCHANGEANIMATION
	.endm

	.macro trycastformdatachange
	.byte B_SCR_OP_TRYCASTFORMDATACHANGE
	.endm

	.macro settypebasedhalvers ptr
	.byte B_SCR_OP_SETTYPEBASEDHALVERS
	.4byte \ptr
	.endm

	.macro setweatherballtype
	.byte B_SCR_OP_SETWEATHERBALLTYPE
	.endm

	.macro tryrecycleitem ptr
	.byte B_SCR_OP_TRYRECYCLEITEM
	.4byte \ptr
	.endm

	.macro settypetoenvironment ptr
	.byte B_SCR_OP_SETTYPETOENVIRONMENT
	.4byte \ptr
	.endm

	.macro pursuitdoubles ptr
	.byte B_SCR_OP_PURSUITDOUBLES
	.4byte \ptr
	.endm

	.macro snatchsetbattlers
	.byte B_SCR_OP_SNATCHSETBATTLERS
	.endm

	.macro removelightscreenreflect
	.byte B_SCR_OP_REMOVELIGHTSCREENREFLECT
	.endm

	.macro handleballthrow
	.byte B_SCR_OP_HANDLEBALLTHROW
	.endm

	.macro givecaughtmon
	.byte B_SCR_OP_GIVECAUGHTMON
	.endm

	.macro trysetcaughtmondexflags ptr
	.byte B_SCR_OP_TRYSETCAUGHTMONDEXFLAGS
	.4byte \ptr
	.endm

	.macro displaydexinfo
	.byte B_SCR_OP_DISPLAYDEXINFO
	.endm

	.macro trygivecaughtmonnick ptr
	.byte B_SCR_OP_TRYGIVECAUGHTMONNICK
	.4byte \ptr
	.endm

	.macro subattackerhpbydmg
	.byte B_SCR_OP_SUBATTACKERHPBYDMG
	.endm

	.macro removeattackerstatus1
	.byte B_SCR_OP_REMOVEATTACKERSTATUS1
	.endm

	.macro finishaction
	.byte B_SCR_OP_FINISHACTION
	.endm

	.macro finishturn
	.byte B_SCR_OP_FINISHTURN
	.endm

	.macro trainerslideout bank
	.byte 0xf8
	.byte \bank
	.endm

@ various command changed to more readable macros
	.macro cancelmultiturnmoves battler
	various \battler, VARIOUS_CANCEL_MULTI_TURN_MOVES
	.endm

	.macro setmagiccoattarget battler
	various \battler, VARIOUS_SET_MAGIC_COAT_TARGET
	.endm

	.macro getifcantrunfrombattle battler
	various \battler, VARIOUS_IS_RUNNING_IMPOSSIBLE
	.endm

	.macro getmovetarget battler
	various \battler, VARIOUS_GET_MOVE_TARGET
	.endm

	.macro getbattlerfainted battler
	various \battler, 4
	.endm

	.macro resetintimidatetracebits battler
	various \battler, VARIOUS_RESET_INTIMIDATE_TRACE_BITS
	.endm

	.macro updatechoicemoveonlvlup battler
	various \battler, VARIOUS_UPDATE_CHOICE_MOVE_ON_LVL_UP
	.endm

	.macro various7 bank
	various \bank, 7
	.endm

	.macro various8 bank
	various \bank, 8
	.endm

	.macro various9 bank
	various \bank, 9
	.endm

	.macro various10 bank
	various \bank, 10
	.endm

	.macro various11 bank
	various \bank, 11
	.endm

	.macro various12 bank
	various \bank, 12
	.endm

	.macro forfeityesnobox battler
	various \battler, VARIOUS_EMIT_YESNOBOX
	.endm

	.macro various14 bank
	various \bank, 14
	.endm

	.macro various15 bank
	various \bank, 15
	.endm

	.macro various16 bank
	various \bank, 16
	.endm

	.macro various17 bank
	various \bank, 17
	.endm

	.macro waitcry battler
	various \battler, VARIOUS_WAIT_CRY
	.endm

	.macro returnopponentmon1toball battler
	various \battler, VARIOUS_RETURN_OPPONENT_MON1
	.endm

	.macro returnopponentmon2toball battler
	various \battler, VARIOUS_RETURN_OPPONENT_MON2
	.endm

	.macro various21 bank
	various \bank, 21
	.endm

	.macro various22 bank
	various \bank, 22
	.endm

	.macro various23 bank
	various \bank, 23
	.endm

	.macro various24 bank
	various \bank, 24
	.endm

	.macro setoutcomeonteleport battler
	various \battler, VARIOUS_SET_TELEPORT_OUTCOME
	.endm

	.macro playtrainerdefeatbgm battler
	various \battler, VARIOUS_PLAY_TRAINER_DEFEATED_MUSIC
	.endm

@ helpful macros
	.macro setstatchanger stat, stages, down
	setbyte sSTATCHANGER, \stat | \stages << 4 | \down << 7
	.endm
	
	.macro setmoveeffect effect
	setbyte cEFFECT_CHOOSER, \effect
	.endm
	
	.macro chosenstatus1animation battler, status
	chosenstatusanimation \battler 0x0 \status
	.endm
	
	.macro chosenstatus2animation battler, status
	chosenstatusanimation \battler, 0x1, \status
	.endm
	
	.macro sethword dst, value
	setbyte \dst, \value & 0xFF
	setbyte \dst + 1, (\value >> 8) & 0xFF
	.endm
	
	.macro setword dst, value
	setbyte \dst, \value & 0xFF
	setbyte \dst + 1, (\value >> 8) & 0xFF
	setbyte \dst + 2, (\value >> 16) & 0xFF
	setbyte \dst + 3, (\value >> 24) & 0xFF
	.endm
	
	.macro copybyte dst, src
	copyarray \dst, \src, 0x1
	.endm
	
	.macro copyhword dst, src
	copyarray \dst, \src, 0x2
	.endm
	
	.macro copyword dst, src
	copyarray \dst, \src, 0x4
	.endm
	
	.macro jumpifbytenotequal byte1, byte2, jumpptr
	jumpifarraynotequal \byte1, \byte2, 0x1, \jumpptr
	.endm
	
	.macro jumpifbyteequal byte1, byte2, jumpptr
	jumpifarrayequal \byte1, \byte2, 0x1, \jumpptr
	.endm
	
	.macro jumpifmove move, jumpptr
	jumpifhalfword CMP_EQUAL, gCurrentMove, \move, \jumpptr
	.endm

	.macro jumpifnotmove move, jumpptr
	jumpifhalfword CMP_NOT_EQUAL, gCurrentMove, \move, \jumpptr
	.endm
	
	.macro jumpifstatus3 battler, status, jumpptr
	jumpifstatus3condition \battler, \status, 0x0, \jumpptr
	.endm
	
	.macro jumpifnostatus3 battler, status, jumpptr
	jumpifstatus3condition \battler, \status, 0x1, \jumpptr
	.endm
	
	.macro jumpifmovehadnoeffect jumpptr
	jumpifbyte CMP_COMMON_BITS, gMoveResultFlags, MOVE_RESULT_MISSED | MOVE_RESULT_DOESNT_AFFECT_FOE | MOVE_RESULT_FAILED, \jumpptr
	.endm
	
	.macro jumpifbattletype flags, jumpptr
	jumpifhalfword CMP_COMMON_BITS, gBattleTypeFlags, \flags, \jumpptr
	.endm
	
	.macro jumpifnotbattletype flags, jumpptr
	jumpifhalfword CMP_NO_COMMON_BITS, gBattleTypeFlags, \flags, \jumpptr
	.endm
