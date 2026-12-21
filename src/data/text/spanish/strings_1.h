// placeholder strings
const u8 gText_ExpandedPlaceholder_Empty[] = _("");
const u8 gText_ExpandedPlaceholder_Kun[] = _("");
const u8 gText_ExpandedPlaceholder_Chan[] = _("");
const u8 gText_ExpandedPlaceholder_Sapphire[] = _("ZAFIRO");
const u8 gText_ExpandedPlaceholder_Ruby[] = _("RUBÍ");
const u8 gText_ExpandedPlaceholder_Aqua[] = _("AQUA");
const u8 gText_ExpandedPlaceholder_Magma[] = _("MAGMA");
const u8 gText_ExpandedPlaceholder_Archie[] = _("AQUILES");
const u8 gText_ExpandedPlaceholder_Maxie[] = _("MAGNO");
const u8 gText_ExpandedPlaceholder_Kyogre[] = _("KYOGRE");
const u8 gText_ExpandedPlaceholder_Groudon[] = _("GROUDON");
const u8 gText_ExpandedPlaceholder_Brendan[] = _("BRUNO");
const u8 gText_ExpandedPlaceholder_May[] = _("AURA");

// system text
const u8 gText_EggNickname[] = _("HUEVO");
const u8 gText_Pokemon[] = _("POKéMON");

// main menu text
const u8 gText_MainMenuNewGame[] = _("PARTIDA NUEVA");
const u8 gText_MainMenuContinue[] = _("CONTINUAR");
const u8 gText_MainMenuOption[] = _("OPCIONES");
const u8 gText_MainMenuMysteryEvents[] = _("EVENTOS MISTERIOSOS");

// system text 2
const u8 gText_UpdatingSaveExternalData[] = _("Actualizando partida con datos \nexternos. Espera un instante.");
const u8 gText_SaveFileUpdated[] = _("Partida actualizada.");
const u8 SystemText_SaveUpdatedExchangeBackup[] = _("Partida actualizada.\pNo se pueden guardar más datos del \njuego en la memoria de seguridad.\pCambia la memoria de seguridad.\pConsulta con el Serv. de Atención\nal Consumidor de Nintendo.");
const u8 SystemText_SaveNotUpdated[] = _("Partida no actualizada.\pCambia la memoria \nde seguridad.\pConsulta con el Serv. de Atención\nal Consumidor de Nintendo.");

// save file text
const u8 gText_SaveFileCorrupted[] = _("Partida dañada. Se cargará \npartida guardada anterior.");
const u8 gText_SaveFileErased[] = _(" Partida eliminada...");

// system text 3
const u8 gBoardNotInstalledMessage[] = _("La tarjeta del subcircuito 1M \nno está instalada.");
const u8 gText_BatteryRunDry[] = _("La pila interna está agotada,\npero se puede jugar.\pSin embargo, no se producirá  \nningún evento temporal.");

// main menu text 2
const u8 gText_ContinueMenuPlayer[] = _("JUGADOR");
const u8 gText_ContinueMenuPokedex[] = _("POKéDEX");
const u8 gText_Time[] = _("TIEMPO J.");
const u8 gText_ContinueMenuBadges[] = _("MEDALLAS");

// birch text
const u8 gText_BirchBoy[] = _("CHICO");
const u8 gText_BirchGirl[] = _("CHICA");
const u8 gBirchText_NewName[] = _("OTRO NOMBRE");

#ifdef SAPPHIRE
const u8 gDefaultBoyName1[] = _("MARINO");
#else
const u8 gDefaultBoyName1[] = _("TEREN");
#endif
const u8 gDefaultBoyName2[] = _("QUIMI");
const u8 gDefaultBoyName3[] = _("RUFO");
const u8 gDefaultBoyName4[] = _("ARTURO");

#ifdef SAPPHIRE
const u8 gDefaultGirlName1[] = _("MARINA");
#else
const u8 gDefaultGirlName1[] = _("TERESA");
#endif
const u8 gDefaultGirlName2[] = _("RAQUEL");
const u8 gDefaultGirlName3[] = _("MARIAU");
const u8 gDefaultGirlName4[] = _("SARA");

const u8 gSystemText_IntroWeCall[] = _("Aquí tenéis lo que \nllamamos “POKéMON”.");
const u8 gSystemText_NewPara[] = _("\p");

const u8 gText_5MarksPokemon[] = _("POKéMON (?)");
const u8 gText_UnkHeight[] = _("???,?  m");
const u8 gText_UnkWeight[] = _("???,?  kg$");
const u8 gText_CryOf[] = _("{CLEAR_TO 2}GRITO DE$");
const u8 gText_SizeComparedTo[] = _("TAMAÑO COMPARADO CON ");
const u8 gText_PokedexRegistration[] = _("Registro de POKéDEX completo.");
const u8 gText_SearchingPleaseWait[] = _("Buscando...\nEspera un instante.");
const u8 gText_SearchCompleted[] = _("Búsqueda realizada.");
const u8 gText_NoMatchingPkmnWereFound[] = _("No se encontraron POKéMON coincidentes.");

const u8 gText_SearchForPkmnBasedOnParameters[] = _("Buscar POKéMON según los\nparámetros seleccionados.");
const u8 gText_SwitchPokedexListings[] = _("Cambiar el orden de la POKéDEX.");
const u8 gText_ReturnToPokedex[] = _("Volver a la POKéDEX.");
const u8 gText_SelectPokedexMode[] = _("Elegir el modo de la POKéDEX.");
const u8 gText_SelectPokedexListingMode[] = _("Elegir el modo de ordenar la POKéDEX.");
const u8 gText_ListByFirstLetter[] = _("Ordenar por la inicial del nombre.\nSólo POKéMON avistados.");
const u8 gText_ListByBodyColor[] = _("Ordenar por colores.\nSólo POKéMON avistados.");
const u8 gText_ListByType[] = _("Ordenar por tipo.\nSólo POKéMON capturados.");
const u8 gText_ExecuteSearchSwitch[] = _("Realizar la búsqueda.");
const u8 gText_DexHoennTitle[] = _("DEX HOENN");
const u8 gText_DexNatTitle[] = _("DEX NACIONAL");
const u8 gText_DexSortNumericalTitle[] = _("NUMÉRICO");
const u8 gText_DexSortAtoZTitle[] = _("ALFABÉTICO");
const u8 gText_DexSortHeaviestTitle[] = _("MÁS PESADOS");
const u8 gText_DexSortLightestTitle[] = _("MÁS LIGEROS");
const u8 gText_DexSortTallestTitle[] = _("MÁS ALTOS");
const u8 gText_DexSortSmallestTitle[] = _("MÁS BAJOS");
const u8 gText_DexSearchAlphaABC[] = _("ABC");
const u8 gText_DexSearchAlphaDEF[] = _("DEF");
const u8 gText_DexSearchAlphaGHI[] = _("GHI");
const u8 gText_DexSearchAlphaJKL[] = _("JKL");
const u8 gText_DexSearchAlphaMNO[] = _("MNO");
const u8 gText_DexSearchAlphaPQR[] = _("PQR");
const u8 gText_DexSearchAlphaSTU[] = _("STU");
const u8 gText_DexSearchAlphaVWX[] = _("VWX");
const u8 gText_DexSearchAlphaYZ[] = _("YZ");
const u8 gText_DexSearchColorRed[] = _("ROJO");
const u8 gText_DexSearchColorBlue[] = _("AZUL");
const u8 gText_DexSearchColorYellow[] = _("AMARILLO");
const u8 gText_DexSearchColorGreen[] = _("VERDE");
const u8 gText_DexSearchColorBlack[] = _("NEGRO");
const u8 gText_DexSearchColorBrown[] = _("MARRÓN");
const u8 gText_DexSearchColorPurple[] = _("MORADO");
const u8 gText_DexSearchColorGray[] = _("GRIS");
const u8 gText_DexSearchColorWhite[] = _("BLANCO");
const u8 gText_DexSearchColorPink[] = _("ROSA");
const u8 gText_DexHoennDescription[] = _("POKéDEX de la región de HOENN");
const u8 gText_DexNatDescription[] = _("Edición nacional de POKéDEX");
const u8 gText_DexSortNumericalDescription[] = _("POKéMON ordenados según \nsu numeración.");
const u8 gText_DexSortAtoZDescription[] = _("POKéMON avistados y capturados \nordenados alfabéticamente.");
const u8 gText_DexSortHeaviestDescription[] = _("POKéMON capturados ordenados\nde mayor a menor peso.");
const u8 gText_DexSortLightestDescription[] = _("POKéMON capturados ordenados\nde menor a mayor peso.");
const u8 gText_DexSortTallestDescription[] = _("POKéMON capturados ordenados\nde mayor a menor altura.");
const u8 gText_DexSortSmallestDescription[] = _("POKéMON capturados ordenados\nde menor a mayor altura.");
const u8 gText_DexEmptyString[] = _("");
const u8 gText_DexSearchDontSpecify[] = _("CUALQUIERA");
const u8 gText_DexSearchTypeNone[] = _("TODOS");
const u8 gText_SelectorArrow[] = _("▶");
const u8 DexText_Terminator6[] = _(" ");

const u8 gText_WelcomeToHOF[] = _("¡Hola! ¡Éste es el HALL de la FAMA!");
const u8 gText_HOFDexRating[] = _("POKéMON avistados: ¡{STR_VAR_1}!\nPOKéMON capturados: ¡{STR_VAR_2}!\p¡Evaluación de POKéDEX del PROF. ABEDUL!\pPROF. ABEDUL: Veamos...\p");
const u8 gText_HOFDexSaving[] = _("GUARDANDO...\nNO APAGUES LA CONSOLA.");
const u8 gText_HOFCorrupted[] = _("Datos del HALL de la FAMA dañados.");
const u8 gText_HOFNumber[] = _("HALL de la FAMA n.º ");
const u8 gText_LeagueChamp[] = _("¡HAS GANADO EL CAMPEONATO!\n¡ENHORABUENA!");

const u8 gText_Number[] = _("N.º ");
const u8 gText_Level[] = _("Nv. ");
const u8 gText_IdNumberSlash[] = _("N.ºID. /");
const u8 gText_Name[] = _("NOMBRE /");
const u8 gText_IDNumber[] = _("N.ºID. /");
const u8 gText_BirchInTrouble[] = _("{HIGHLIGHT WHITE2}{COLOR DARK_GRAY}¡El PROF. ABEDUL tiene problemas!\n¡Elige un POKéMON y ayúdale!");
const u8 gText_ConfirmStarterChoice[] = _("{HIGHLIGHT WHITE2}{COLOR DARK_GRAY}¿Quieres este POKéMON?");
const u8 gText_Pokemon4[] = _("{PKMN}");

const u8 gText_SaveError[] = _("Error al guardar.\pCambia la memoria\nde seguridad.");
const u8 gText_FlyToWhere[] = _("¿VOLAR adónde?");

const u8 gMenuText_Use[] = _("USAR");
const u8 gMenuText_Toss[] = _("TIRAR");
const u8 gMenuText_Register[] = _("ASIGNAR");
const u8 gMenuText_Give[] = _("DAR");
const u8 gMenuText_CheckTag[] = _("VER FICHA");
const u8 gMenuText_Confirm[] = _("ECHAR");
const u8 gMenuText_Walk[] = _("CAMINAR");

const u8 gText_Exit[] = _("SALIR");
const u8 gText_Cancel2[] = _("SALIR");
const u8 gText_EmptyString2[] = _("");
const u8 gText_Cancel7[] = _("SALIR");

const u8 gText_Item[] = _("OBJETO");
const u8 gText_Mail[] = _("CARTA");
const u8 gText_Take[] = _("QUITAR");
const u8 gText_Store[] = _("GUARDAR");

const u8 gMenuText_Check[] = _("VER");
const u8 gText_None[] = _("NO TIENE");

const u8 gText_ThreeMarks[] = _("(?)");

const u8 gText_FiveMarks[] = _("(?)");
const u8 gText_Slash[] = _("/");

const u8 gText_OneDash[] = _("-");
const u8 gText_TwoDashes[] = _("--");
const u8 gText_ThreeDashes[] = _("---");
const u8 gText_MaleSymbol[] = _("♂");
const u8 gText_FemaleSymbol[] = _("♀");
const u8 gText_Lv[] = _("Nv.");
const u8 gText_PlusSymbol[] = _("{TALL_PLUS}");
const u8 gText_RightArrow[] = _("{RIGHT_ARROW}");
const u8 gText_GoBackPrevMenu[] = _("Volver al menú\nanterior.");
const u8 gText_WhatWouldYouLike[] = _("¿Qué quieres hacer?");

const u8 gText_xVar1[] = _("×{STR_VAR_1}");
const u8 gText_Berry2[] = _("BAYA ");
const u8 gText_Coins[] = _("FICHAS {STR_VAR_1}");
const u8 gText_CloseBag[] = _("CERRAR LA MOCHILA");

const u8 gText_TheField[] = _("al juego.");
const u8 gText_TheBattle[] = _("al combate.");
const u8 gText_ThePokemonList[] = _("a la LISTA POKéMON.");
const u8 gText_TheShop[] = _("a la tienda.");
const u8 gText_TheField2[] = _("al juego.");
const u8 gText_TheField3[] = _("al juego.");
const u8 gText_ThePC[] = _("al PC.");
