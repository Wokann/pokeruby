// placeholder strings
const u8 gText_ExpandedPlaceholder_Empty[] = _("");
const u8 gText_ExpandedPlaceholder_Kun[] = _("");
const u8 gText_ExpandedPlaceholder_Chan[] = _("");
const u8 gText_ExpandedPlaceholder_Sapphire[] = _("ZAFFIRO");
const u8 gText_ExpandedPlaceholder_Ruby[] = _("RUBINO");
const u8 gText_ExpandedPlaceholder_Aqua[] = _("IDRO");
const u8 gText_ExpandedPlaceholder_Magma[] = _("MAGMA");
const u8 gText_ExpandedPlaceholder_Archie[] = _("IVAN");
const u8 gText_ExpandedPlaceholder_Maxie[] = _("MAX");
const u8 gText_ExpandedPlaceholder_Kyogre[] = _("KYOGRE");
const u8 gText_ExpandedPlaceholder_Groudon[] = _("GROUDON");
const u8 gText_ExpandedPlaceholder_Brendan[] = _("BRENDON");
const u8 gText_ExpandedPlaceholder_May[] = _("VERA");

// system text
const u8 gText_EggNickname[] = _("UOVO");
const u8 gText_Pokemon[] = _("POKéMON");

// main menu text
const u8 gText_MainMenuNewGame[] = _("NUOVO GIOCO");
const u8 gText_MainMenuContinue[] = _("CONTINUA");
const u8 gText_MainMenuOption[] = _("OPZIONI");
const u8 gText_MainMenuMysteryEvents[] = _("EVENTI SEGRETI");

// system text 2
const u8 gText_UpdatingSaveExternalData[] = _("Aggiornamento con dati di gioco\nesterni. Attendere...");
const u8 gText_SaveFileUpdated[] = _("I dati di gioco sono aggiornati.");
const u8 SystemText_SaveUpdatedExchangeBackup[] = _("I dati di gioco sono aggiornati.\pImpossibile salvare altri dati di\ngioco nella memoria di backup.\pSostituire la memoria di backup.\pPer maggiori dettagli, contattare\nl'assistenza Nintendo.");
const u8 SystemText_SaveNotUpdated[] = _("Impossibile aggiornare dati gioco.\pSostituire la memoria di backup.\pPer maggiori dettagli, contattare\nl'assistenza Nintendo.");

// save file text
const u8 gText_SaveFileCorrupted[] = _("I dati di gioco sono corrotti.\nSaranno caricati i dati precedenti.");
const u8 gText_SaveFileErased[] = _("Dati di gioco cancellati!");

// system text 3
const u8 gBoardNotInstalledMessage[] = _("La scheda sottocircuito 1M\nnon è installata.");
const u8 gText_BatteryRunDry[] = _("La batteria interna è scarica.\nÈ possibile giocare.\pTuttavia, non si verificheranno\ngli eventi collegati all'orologio.");

// main menu text 2
const u8 gText_ContinueMenuPlayer[] = _("GIOCA");
const u8 gText_ContinueMenuPokedex[] = _("POKéDEX");
const u8 gText_Time[] = _("TEMPO");
const u8 gText_ContinueMenuBadges[] = _("MEDAGLIE");

// birch text
const u8 gText_BirchBoy[] = _("BIMBO");
const u8 gText_BirchGirl[] = _("BIMBA");
const u8 gBirchText_NewName[] = _("NUOVO");

#ifdef SAPPHIRE
const u8 gDefaultBoyName1[] = _("MARTIN");
#else
const u8 gDefaultBoyName1[] = _("LANDON");
#endif
const u8 gDefaultBoyName2[] = _("MARCO");
const u8 gDefaultBoyName3[] = _("PAOLO");
const u8 gDefaultBoyName4[] = _("LUCIO");

#ifdef SAPPHIRE
const u8 gDefaultGirlName1[] = _("MARINA");
#else
const u8 gDefaultGirlName1[] = _("TERESA");
#endif
const u8 gDefaultGirlName2[] = _("ANNIE");
const u8 gDefaultGirlName3[] = _("ELISA");
const u8 gDefaultGirlName4[] = _("SARA");

const u8 gSystemText_IntroWeCall[] = _("Questo è un “POKéMON”.");
const u8 gSystemText_NewPara[] = _("\p");

const u8 gText_5MarksPokemon[] = _("POKéMON ?????");
const u8 gText_UnkHeight[] = _("???,?  m");
const u8 gText_UnkWeight[] = _("???,?  kg$");
const u8 gText_CryOf[] = _("{CLEAR_TO 2}VERSO DI$");
const u8 gText_SizeComparedTo[] = _("DIMENSIONI RISPETTO A ");
const u8 gText_PokedexRegistration[] = _("Registrazione POKéDEX completata.");
const u8 gText_SearchingPleaseWait[] = _("Ricerca in corso.\nAttendere...");
const u8 gText_SearchCompleted[] = _("Ricerca completata.");
const u8 gText_NoMatchingPkmnWereFound[] = _("Nessun POKéMON con i requisiti indicati.");

const u8 gText_SearchForPkmnBasedOnParameters[] = _("Ricerca di POKéMON in base ai\nparametri selezionati.");
const u8 gText_SwitchPokedexListings[] = _("Modifica modalità elenco POKéDEX.");
const u8 gText_ReturnToPokedex[] = _("Torna al POKéDEX.");
const u8 gText_SelectPokedexMode[] = _("Seleziona modalità POKéDEX.");
const u8 gText_SelectPokedexListingMode[] = _("Seleziona modalità ordine POKéDEX.");
const u8 gText_ListByFirstLetter[] = _("Ordina per iniziale del nome.\n/Solo POKéMON visti");
const u8 gText_ListByBodyColor[] = _("Ordina per colore del corpo.\n/Solo POKéMON visti");
const u8 gText_ListByType[] = _("Ordina per tipo.\n/Solo POKéMON catturati");
const u8 gText_ExecuteSearchSwitch[] = _("Esegui ricerca/modifica.");
const u8 gText_DexHoennTitle[] = _("DEX HOENN");
const u8 gText_DexNatTitle[] = _("DEX NAZIONALE");
const u8 gText_DexSortNumericalTitle[] = _("NUMERICO");
const u8 gText_DexSortAtoZTitle[] = _("A-Z");
const u8 gText_DexSortHeaviestTitle[] = _("DAL PIÙ PESANTE");
const u8 gText_DexSortLightestTitle[] = _("DAL PIÙ LEGGERO");
const u8 gText_DexSortTallestTitle[] = _("DAL PIÙ ALTO");
const u8 gText_DexSortSmallestTitle[] = _("DAL PIÙ BASSO");
const u8 gText_DexSearchAlphaABC[] = _("ABC");
const u8 gText_DexSearchAlphaDEF[] = _("DEF");
const u8 gText_DexSearchAlphaGHI[] = _("GHI");
const u8 gText_DexSearchAlphaJKL[] = _("JKL");
const u8 gText_DexSearchAlphaMNO[] = _("MNO");
const u8 gText_DexSearchAlphaPQR[] = _("PQR");
const u8 gText_DexSearchAlphaSTU[] = _("STU");
const u8 gText_DexSearchAlphaVWX[] = _("VWX");
const u8 gText_DexSearchAlphaYZ[] = _("YZ");
const u8 gText_DexSearchColorRed[] = _("ROSSO");
const u8 gText_DexSearchColorBlue[] = _("BLU");
const u8 gText_DexSearchColorYellow[] = _("GIALLO");
const u8 gText_DexSearchColorGreen[] = _("VERDE");
const u8 gText_DexSearchColorBlack[] = _("NERO");
const u8 gText_DexSearchColorBrown[] = _("MARRONE");
const u8 gText_DexSearchColorPurple[] = _("VIOLA");
const u8 gText_DexSearchColorGray[] = _("GRIGIO");
const u8 gText_DexSearchColorWhite[] = _("BIANCO");
const u8 gText_DexSearchColorPink[] = _("ROSA");
const u8 gText_DexHoennDescription[] = _("POKéDEX regione di HOENN");
const u8 gText_DexNatDescription[] = _("POKéDEX edizione nazionale");
const u8 gText_DexSortNumericalDescription[] = _("I POKéMON sono elencati in\nbase al numero.");
const u8 gText_DexSortAtoZDescription[] = _("I POKéMON visti e catturati sono\nelencati in ordine alfabetico.");
const u8 gText_DexSortHeaviestDescription[] = _("I POKéMON catturati sono elencati\ndal più pesante al più leggero.");
const u8 gText_DexSortLightestDescription[] = _("I POKéMON catturati sono elencati\ndal più leggero al più pesante.");
const u8 gText_DexSortTallestDescription[] = _("I POKéMON catturati sono elencati\ndal più alto al più basso.");
const u8 gText_DexSortSmallestDescription[] = _("I POKéMON catturati sono elencati\ndal più basso al più alto.");
const u8 gText_DexEmptyString[] = _("");
const u8 gText_DexSearchDontSpecify[] = _("NESSUNO");
const u8 gText_DexSearchTypeNone[] = _("TUTTI");
const u8 gText_SelectorArrow[] = _("▶");
const u8 DexText_Terminator6[] = _(" ");

const u8 gText_WelcomeToHOF[] = _("Benvenuti alla SALA d'ONORE!");
const u8 gText_HOFDexRating[] = _("POKéMON visti: {STR_VAR_1}!\nPOKéMON catturati: {STR_VAR_2}!\pValutazione POKéDEX PROF. BIRCH!\pPROF. BIRCH: Vediamo...\p");
const u8 gText_HOFDexSaving[] = _("SALVATAGGIO IN CORSO...\nNON SPEGNERE!");
const u8 gText_HOFCorrupted[] = _("Errore nei dati della SALA d'ONORE.");
const u8 gText_HOFNumber[] = _("SALA d'ONORE nº ");
const u8 gText_LeagueChamp[] = _("CAMPIONE LEGA POKéMON!\nCONGRATULAZIONI!");

const u8 gText_Number[] = _("Nº ");
const u8 gText_Level[] = _("L. ");
const u8 gText_IdNumberSlash[] = _("NºID. /");
const u8 gText_Name[] = _("NOME /");
const u8 gText_IDNumber[] = _("NºID. /");
const u8 gText_BirchInTrouble[] = _("{HIGHLIGHT WHITE2}{COLOR DARK_GRAY}Il PROF. BIRCH è nei guai!\nLibera un POKéMON per salvarlo!");
const u8 gText_ConfirmStarterChoice[] = _("{HIGHLIGHT WHITE2}{COLOR DARK_GRAY}Scegli questo POKéMON?");
const u8 gText_Pokemon4[] = _("PKMN");

const u8 gText_SaveError[] = _("Errore di salvataggio.\pSostituire la memoria\ndi backup.");
const u8 gText_FlyToWhere[] = _("VOLO per dove?");

const u8 gMenuText_Use[] = _("USA");
const u8 gMenuText_Toss[] = _("BUTTA");
const u8 gMenuText_Register[] = _("ASSEGNA");
const u8 gMenuText_Give[] = _("DAI");
const u8 gMenuText_CheckTag[] = _("VEDI ETICHETTA");
const u8 gMenuText_Confirm[] = _("OK");
const u8 gMenuText_Walk[] = _("SCENDI");

const u8 gText_Exit[] = _("ESCI");
const u8 gText_Cancel2[] = _("ESCI");
const u8 gText_EmptyString2[] = _("");
const u8 gText_Cancel7[] = _("ANNULLA");

const u8 gText_Item[] = _("STRUM.");
const u8 gText_Mail[] = _("MESS.");
const u8 gText_Take[] = _("PRENDI");
const u8 gText_Store[] = _("CONSEGNA");

const u8 gMenuText_Check[] = _("VEDI");
const u8 gText_None[] = _("NESSUNO");

const u8 gText_ThreeMarks[] = _("???");

const u8 gText_FiveMarks[] = _("?????");
const u8 gText_Slash[] = _("/");

const u8 gText_OneDash[] = _("-");
const u8 gText_TwoDashes[] = _("--");
const u8 gText_ThreeDashes[] = _("---");
const u8 gText_MaleSymbol[] = _("♂");
const u8 gText_FemaleSymbol[] = _("♀");
const u8 gText_Lv[] = _("L.");
const u8 gText_PlusSymbol[] = _("{TALL_PLUS}");
const u8 gText_RightArrow[] = _("{RIGHT_ARROW}");
const u8 gText_GoBackPrevMenu[] = _("Torna al menu \nprecedente.");
const u8 gText_WhatWouldYouLike[] = _("Cosa desideri fare?");

const u8 gText_xVar1[] = _("×{STR_VAR_1}");
const u8 gText_Berry2[] = _("BACCA");
const u8 gText_Coins[] = _("GETT.: {STR_VAR_1}");
const u8 gText_CloseBag[] = _("CHIUDI ZAINO");

const u8 gText_TheField[] = _("al menu principale.");
const u8 gText_TheBattle[] = _("alla lotta.");
const u8 gText_ThePokemonList[] = _("all'elenco POKéMON.");
const u8 gText_TheShop[] = _("al negozio.");
const u8 gText_TheField2[] = _("al menu principale.");
const u8 gText_TheField3[] = _("al menu principale.");
const u8 gText_ThePC[] = _("al PC.");
