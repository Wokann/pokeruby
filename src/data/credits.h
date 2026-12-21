enum
{
    PAGE_TITLE,
    PAGE_DIRECTOR,
    PAGE_ART_DIRECTOR,
    PAGE_BATTLE_DIRECTOR,
    PAGE_MAIN_PROGRAMMER,
    PAGE_BATTLE_SYSTEM_PROGRAMMER,
    PAGE_PROGRAMMERS_1,
    PAGE_PROGRAMMERS_2,
    PAGE_PROGRAMMERS_3,
    PAGE_MAIN_GRAPHICS_DESIGNER,
    PAGE_POKEMON_GRAPHIC_DESIGNERS_1,
    PAGE_POKEMON_GRAPHIC_DESIGNERS_2,
    PAGE_POKEMON_GRAPHIC_DESIGNERS_3,
    PAGE_POKEMON_DESIGNERS_1,
    PAGE_POKEMON_DESIGNERS_2,
    PAGE_MUSIC_COMPOSITION,
    PAGE_SOUND_EFFECTS,
    PAGE_GAME_DESIGNERS_1,
    PAGE_GAME_DESIGNERS_2,
    PAGE_GAME_DESIGNERS_3,
    PAGE_SCENARIO_PLOT,
    PAGE_SCENARIO,
    PAGE_SCRIPT_DESIGNERS,
    PAGE_MAP_DESIGNERS,
    PAGE_MAP_DATA_DESIGNERS,
    PAGE_PARAMETRIC_DESIGNERS,
    PAGE_POKEDEX_TEXT,
    PAGE_ENVIRONMENT_TOOLS,
    PAGE_PRODUCT_TESTING,
    PAGE_SPECIAL_THANKS,
    PAGE_SPECIAL_THANKS_1,
    PAGE_SPECIAL_THANKS_2,
    PAGE_SPECIAL_THANKS_3,
    PAGE_INFORMATION_SUPERVISORS,
    PAGE_COORDINATORS,
    PAGE_TASK_MANAGERS,
    PAGE_PRODUCERS,
    PAGE_EXECUTIVE_DIRECTOR,
    PAGE_EXECUTIVE_PRODUCERS_1,
    PAGE_EXECUTIVE_PRODUCERS_2,
    PAGE_TRANSLATION_COORDINATOR,
    PAGE_TRANSLATORS,
    PAGE_PROGRAMMERS,
    PAGE_GRAPHIC_DESIGNERS,
    PAGE_PRODUCT_SUPPORT,

#if ENGLISH
    PAGE_ARTWORK,
    PAGE_TEXT_EDITOR,
    PAGE_NOA_TESTING,
    PAGE_BRAILLE_CODE_CHECK_1,
    PAGE_BRAILLE_CODE_CHECK_2,
#else
    PAGE_NOE_TESTING,
    PAGE_BRAILLE_CODE_CHECK_1,
#endif

    PAGE_SPECIAL_THANKS_4,
    PAGE_SPECIAL_THANKS_5,

    PAGE_COUNT
};

#if GERMAN
#include "text/german/credits.h"
#elif ITALIAN
#include "text/italian/credits.h"
#elif FRENCH
#include "text/french/credits.h"
#elif SPANISH
#include "text/spanish/credits.h"
#else
#include "text/credits.h"
#endif

static const struct CreditsEntry sCreditsEntry_EmptyString = {0, sCreditsText_EmptyString};
#if ENGLISH
#ifdef SAPPHIRE
static const struct CreditsEntry sCreditsEntry_PkmnVersion = {7, sCreditsText_PkmnVersion};
#else
static const struct CreditsEntry sCreditsEntry_PkmnVersion = {8, sCreditsText_PkmnVersion};
#endif
#endif
static const struct CreditsEntry sCreditsEntry_Credits = {11, sCreditsText_Credits};
static const struct CreditsEntry sCreditsEntry_ExecutiveDirector = {8, sCreditsText_ExecutiveDirector};
#if !ENGLISH
static const struct CreditsEntry sCreditsEntry_Director = {12, sCreditsText_Director};
static const struct CreditsEntry sCreditsEntry_ArtDirector = {10, sCreditsText_ArtDirector};
static const struct CreditsEntry sCreditsEntry_BattleDirector = {10, sCreditsText_BattleDirector};
static const struct CreditsEntry sCreditsEntry_MainProgrammer = {10, sCreditsText_MainProgrammer};
#else
static const struct CreditsEntry sCreditsEntry_Director = {12,  sCreditsText_Director};
static const struct CreditsEntry sCreditsEntry_ArtDirector = {10,  sCreditsText_ArtDirector};
static const struct CreditsEntry sCreditsEntry_BattleDirector = {10,  sCreditsText_BattleDirector};
static const struct CreditsEntry sCreditsEntry_MainProgrammer = {10,  sCreditsText_MainProgrammer};
#endif
static const struct CreditsEntry sCreditsEntry_BattleSystemPgrms = {8, sCreditsText_BattleSystemPgrms};
static const struct CreditsEntry sCreditsEntry_FieldSystemPgrms = {7, sCreditsText_FieldSystemPgrms};
#if !ENGLISH
static const struct CreditsEntry sCreditsEntry_Programmers = {12, sCreditsText_Programmers};
static const struct CreditsEntry sCreditsEntry_MainGraphicDesigner = {7, sCreditsText_MainGraphicDesigner};
#else
static const struct CreditsEntry sCreditsEntry_Programmers = {12,  sCreditsText_Programmers};
static const struct CreditsEntry sCreditsEntry_MainGraphicDesigner = {7,  sCreditsText_MainGraphicDesigner};
#endif
static const struct CreditsEntry sCreditsEntry_PkmnGraphicDesigners = {6, sCreditsText_PkmnGraphicDesigners};
#if !ENGLISH
static const struct CreditsEntry sCreditsEntry_PkmnDesigners = {10, sCreditsText_PkmnDesigners};
static const struct CreditsEntry sCreditsEntry_MusicComposition = {13, sCreditsText_MusicComposition};
#else
static const struct CreditsEntry sCreditsEntry_PkmnDesigners = {10,  sCreditsText_PkmnDesigners};
static const struct CreditsEntry sCreditsEntry_MusicComposition = {13,  sCreditsText_MusicComposition};
#endif
static const struct CreditsEntry sCreditsEntry_SoundEffectsAndPkmnVoices = {4, sCreditsText_SoundEffectsAndPkmnVoices};
static const struct CreditsEntry sCreditsEntry_GameDesigners = {11, sCreditsText_GameDesigners};
static const struct CreditsEntry sCreditsEntry_ScenarioPlot = {11, sCreditsText_ScenarioPlot};
static const struct CreditsEntry sCreditsEntry_Scenario = {13, sCreditsText_Scenario};
static const struct CreditsEntry sCreditsEntry_ScriptDesigners = {10, sCreditsText_ScriptDesigners};
static const struct CreditsEntry sCreditsEntry_MapDesigners = {11, sCreditsText_MapDesigners};
static const struct CreditsEntry sCreditsEntry_MapDataDesigners = {9, sCreditsText_MapDataDesigners};
static const struct CreditsEntry sCreditsEntry_ParametricDesigners = {9, sCreditsText_ParametricDesigners};
static const struct CreditsEntry sCreditsEntry_PokedexText = {11, sCreditsText_PokedexText};
static const struct CreditsEntry sCreditsEntry_EnvAndToolPgrms = {6, sCreditsText_EnvAndToolPgrms};
static const struct CreditsEntry sCreditsEntry_NCLProductTesting = {11, sCreditsText_NCLProductTesting};
static const struct CreditsEntry sCreditsEntry_SpecialThanks = {10, sCreditsText_SpecialThanks};
static const struct CreditsEntry sCreditsEntry_Coordinators = {11, sCreditsText_Coordinators};
static const struct CreditsEntry sCreditsEntry_Producers = {11, sCreditsText_Producers};
static const struct CreditsEntry sCreditsEntry_ExecProducers = {7, sCreditsText_ExecProducers};
static const struct CreditsEntry sCreditsEntry_InfoSupervisors = {10, sCreditsText_InfoSupervisors};
static const struct CreditsEntry sCreditsEntry_TaskManagers = {8, sCreditsText_TaskManagers};
static const struct CreditsEntry sCreditsEntry_BrailleCodeCheck = {10, sCreditsText_BrailleCodeCheck};
static const struct CreditsEntry sCreditsEntry_SatoshiTajiri = {11, sCreditsText_SatoshiTajiri};
static const struct CreditsEntry sCreditsEntry_JunichiMasuda = {11, sCreditsText_JunichiMasuda};
static const struct CreditsEntry sCreditsEntry_KenSugimori = {11, sCreditsText_KenSugimori};
static const struct CreditsEntry sCreditsEntry_ShigekiMorimoto = {11, sCreditsText_ShigekiMorimoto};
static const struct CreditsEntry sCreditsEntry_TetsuyaWatanabe = {11, sCreditsText_TetsuyaWatanabe};
static const struct CreditsEntry sCreditsEntry_HisashiSogabe = {11, sCreditsText_HisashiSogabe};
static const struct CreditsEntry sCreditsEntry_SousukeTamada = {11, sCreditsText_SousukeTamada};
static const struct CreditsEntry sCreditsEntry_AkitoMori = {11, sCreditsText_AkitoMori};
static const struct CreditsEntry sCreditsEntry_KeitaKagaya = {11, sCreditsText_KeitaKagaya};
static const struct CreditsEntry sCreditsEntry_YoshinoriMatsuda = {11, sCreditsText_YoshinoriMatsuda};
static const struct CreditsEntry sCreditsEntry_HiroyukiNakamura = {11, sCreditsText_HiroyukiNakamura};
static const struct CreditsEntry sCreditsEntry_MasaoTaya = {11, sCreditsText_MasaoTaya};
static const struct CreditsEntry sCreditsEntry_SatoshiNohara = {11, sCreditsText_SatoshiNohara};
static const struct CreditsEntry sCreditsEntry_TomomichiOhta = {11, sCreditsText_TomomichiOhta};
static const struct CreditsEntry sCreditsEntry_MiyukiIwasawa = {11, sCreditsText_MiyukiIwasawa};
static const struct CreditsEntry sCreditsEntry_TakenoriOhta = {11, sCreditsText_TakenoriOhta};
static const struct CreditsEntry sCreditsEntry_HironobuYoshida = {11, sCreditsText_HironobuYoshida};
static const struct CreditsEntry sCreditsEntry_MotofumiFujiwara = {11, sCreditsText_MotofumiFujiwara};
static const struct CreditsEntry sCreditsEntry_SatoshiOhta = {11, sCreditsText_SatoshiOhta};
static const struct CreditsEntry sCreditsEntry_AsukaIwashita = {11, sCreditsText_AsukaIwashita};
static const struct CreditsEntry sCreditsEntry_AimiTomita = {11, sCreditsText_AimiTomita};
static const struct CreditsEntry sCreditsEntry_TakaoUnno = {11, sCreditsText_TakaoUnno};
static const struct CreditsEntry sCreditsEntry_KanakoEo = {11, sCreditsText_KanakoEo};
static const struct CreditsEntry sCreditsEntry_JunOkutani = {11, sCreditsText_JunOkutani};
static const struct CreditsEntry sCreditsEntry_AtsukoNishida = {11, sCreditsText_AtsukoNishida};
static const struct CreditsEntry sCreditsEntry_MuneoSaito = {11, sCreditsText_MuneoSaito};
static const struct CreditsEntry sCreditsEntry_RenaYoshikawa = {11, sCreditsText_RenaYoshikawa};
static const struct CreditsEntry sCreditsEntry_GoIchinose = {11, sCreditsText_GoIchinose};
static const struct CreditsEntry sCreditsEntry_MorikazuAoki = {11, sCreditsText_MorikazuAoki};
static const struct CreditsEntry sCreditsEntry_KojiNishino = {11, sCreditsText_KojiNishino};
static const struct CreditsEntry sCreditsEntry_KenjiMatsushima = {11, sCreditsText_KenjiMatsushima};
static const struct CreditsEntry sCreditsEntry_TetsujiOhta = {11, sCreditsText_TetsujiOhta};
static const struct CreditsEntry sCreditsEntry_HitomiSato = {11, sCreditsText_HitomiSato};
static const struct CreditsEntry sCreditsEntry_TakeshiKawachimaru = {11, sCreditsText_TakeshiKawachimaru};
static const struct CreditsEntry sCreditsEntry_TeruyukiShimoyamada = {11, sCreditsText_TeruyukiShimoyamada};
static const struct CreditsEntry sCreditsEntry_ShigeruOhmori = {11, sCreditsText_ShigeruOhmori};
static const struct CreditsEntry sCreditsEntry_TadashiTakahashi = {11, sCreditsText_TadashiTakahashi};
static const struct CreditsEntry sCreditsEntry_ToshinobuMatsumiya = {11, sCreditsText_ToshinobuMatsumiya};
static const struct CreditsEntry sCreditsEntry_AkihitoTomisawa = {11, sCreditsText_AkihitoTomisawa};
static const struct CreditsEntry sCreditsEntry_HirokiEnomoto = {11, sCreditsText_HirokiEnomoto};
static const struct CreditsEntry sCreditsEntry_KazuyukiTerada = {11, sCreditsText_KazuyukiTerada};
static const struct CreditsEntry sCreditsEntry_YuriSakurai = {11, sCreditsText_YuriSakurai};
static const struct CreditsEntry sCreditsEntry_HiromiSagawa = {11, sCreditsText_HiromiSagawa};
static const struct CreditsEntry sCreditsEntry_KenjiTominaga = {11, sCreditsText_KenjiTominaga};
static const struct CreditsEntry sCreditsEntry_YoshioTajiri = {11, sCreditsText_YoshioTajiri};
static const struct CreditsEntry sCreditsEntry_TeikoSasaki = {11, sCreditsText_TeikoSasaki};
static const struct CreditsEntry sCreditsEntry_SachikoHamano = {11, sCreditsText_SachikoHamano};
static const struct CreditsEntry sCreditsEntry_ChieMatsumiya = {11, sCreditsText_ChieMatsumiya};
static const struct CreditsEntry sCreditsEntry_AkikoShinozaki = {11, sCreditsText_AkikoShinozaki};
static const struct CreditsEntry sCreditsEntry_AtsukoFujii = {11, sCreditsText_AtsukoFujii};
static const struct CreditsEntry sCreditsEntry_NCLSuperMarioClub = {11, sCreditsText_NCLSuperMarioClub};
static const struct CreditsEntry sCreditsEntry_AtsushiTada = {11, sCreditsText_AtsushiTada};
static const struct CreditsEntry sCreditsEntry_TakahiroOhnishi = {11, sCreditsText_TakahiroOhnishi};
static const struct CreditsEntry sCreditsEntry_NorihideOkamura = {11, sCreditsText_NorihideOkamura};
static const struct CreditsEntry sCreditsEntry_HiroNakamura = {11, sCreditsText_HiroNakamura};
static const struct CreditsEntry sCreditsEntry_HiroyukiUesugi = {11, sCreditsText_HiroyukiUesugi};
static const struct CreditsEntry sCreditsEntry_TerukiMurakawa = {11, sCreditsText_TerukiMurakawa};
static const struct CreditsEntry sCreditsEntry_AkiraKinashi = {11, sCreditsText_AkiraKinashi};
static const struct CreditsEntry sCreditsEntry_MichikoTakizawa = {11, sCreditsText_MichikoTakizawa};
static const struct CreditsEntry sCreditsEntry_MakikoTakada = {11, sCreditsText_MakikoTakada};
static const struct CreditsEntry sCreditsEntry_TakanaoKondo = {11, sCreditsText_TakanaoKondo};
static const struct CreditsEntry sCreditsEntry_AiMashima = {11, sCreditsText_AiMashima};
static const struct CreditsEntry sCreditsEntry_GakujiNomoto = {11, sCreditsText_GakujiNomoto};
static const struct CreditsEntry sCreditsEntry_TakehiroIzushi = {11, sCreditsText_TakehiroIzushi};
static const struct CreditsEntry sCreditsEntry_HitoshiYamagami = {11, sCreditsText_HitoshiYamagami};
static const struct CreditsEntry sCreditsEntry_KyokoWatanabe = {11, sCreditsText_KyokoWatanabe};
static const struct CreditsEntry sCreditsEntry_TakaoNakano = {11, sCreditsText_TakaoNakano};
static const struct CreditsEntry sCreditsEntry_HiroyukiJinnai = {11, sCreditsText_HiroyukiJinnai};
static const struct CreditsEntry sCreditsEntry_HiroakiTsuru = {11, sCreditsText_HiroakiTsuru};
static const struct CreditsEntry sCreditsEntry_TsunekazIshihara = {11, sCreditsText_TsunekazIshihara};
static const struct CreditsEntry sCreditsEntry_SatoruIwata = {11, sCreditsText_SatoruIwata};
static const struct CreditsEntry sCreditsEntry_KazuyaSuyama = {11, sCreditsText_KazuyaSuyama};
static const struct CreditsEntry sCreditsEntry_SatoshiMitsuhara = {11, sCreditsText_SatoshiMitsuhara};
static const struct CreditsEntry sCreditsEntry_JapanBrailleLibrary = {9, sCreditsText_JapanBrailleLibrary};
static const struct CreditsEntry sCreditsEntry_TomotakaKomura = {11, sCreditsText_TomotakaKomura};
static const struct CreditsEntry sCreditsEntry_MikikoOhashi = {11, sCreditsText_MikikoOhashi};
#if !ENGLISH
static const struct CreditsEntry sCreditsEntry_Translators = {0, sCreditsText_Translators};
#else
static const struct CreditsEntry sCreditsEntry_EnglishVersion = {0, sCreditsText_EnglishVersion};
static const struct CreditsEntry sCreditsEntry_Translator = {0, sCreditsText_Translator};
#endif
static const struct CreditsEntry sCreditsEntry_ProductSupport = {0, sCreditsText_ProductSupport};
static const struct CreditsEntry sCreditsEntry_Artwork = {0, sCreditsText_Artwork};
static const struct CreditsEntry sCreditsEntry_TextEditor = {0, sCreditsText_TextEditor};
#if ENGLISH
static const struct CreditsEntry sCreditsEntry_NOAProductTesting = {0, sCreditsText_NOAProductTesting};
#endif
static const struct CreditsEntry sCreditsEntry_GraphicDesigners = {0, sCreditsText_GraphicDesigners};
#if ENGLISH
static const struct CreditsEntry sCreditsEntry_SethMcMahill = {0, sCreditsText_SethMcMahill};
static const struct CreditsEntry sCreditsEntry_NobOgasawara = {0, sCreditsText_NobOgasawara};
#endif
static const struct CreditsEntry sCreditsEntry_SouichiYamamoto = {0, sCreditsText_SouichiYamamoto};
#if ENGLISH || GERMAN
static const struct CreditsEntry sCreditsEntry_MasanoriFunakoshi = {0, sCreditsText_MasanoriFunakoshi};
#else
static const struct CreditsEntry sCreditsEntry_MasanoriFunakoshi = {0, sCreditsText_EmptyDesigner};
#endif
#if ENGLISH
static const struct CreditsEntry sCreditsEntry_KazuhiroFujihara = {0, sCreditsText_KazuhiroFujihara};
#endif
static const struct CreditsEntry sCreditsEntry_KimikoNakamichi = {0, sCreditsText_KimikoNakamichi};
static const struct CreditsEntry sCreditsEntry_DaisukeHara = {0, sCreditsText_DaisukeHara};
#if ENGLISH
static const struct CreditsEntry sCreditsEntry_AtsushiOkada = {0, sCreditsText_AtsushiOkada};
static const struct CreditsEntry sCreditsEntry_TeresaLillygren = {0, sCreditsText_TeresaLillygren};
static const struct CreditsEntry sCreditsEntry_ThomasHertzog = {0, sCreditsText_ThomasHertzog};
static const struct CreditsEntry sCreditsEntry_EdRidgeway = {0, sCreditsText_EdRidgeway};
static const struct CreditsEntry sCreditsEntry_NationalFederationBlind = {0, sCreditsText_NationalFederationBlind};
static const struct CreditsEntry sCreditsEntry_PatriciaAMaurer = {0, sCreditsText_PatriciaAMaurer};
#endif
static const struct CreditsEntry sCreditsEntry_SayokoBlodgettFord = {0, sCreditsText_SayokoBlodgettFord};
static const struct CreditsEntry sCreditsEntry_NicolaPrattBarlow = {0, sCreditsText_NicolaPrattBarlow};
static const struct CreditsEntry sCreditsEntry_KojiUyama = {0, sCreditsText_KojiUyama};
#if ENGLISH
static const struct CreditsEntry sCreditsEntry_AnthonyHowitt = {0, sCreditsText_AnthonyHowitt};
static const struct CreditsEntry sCreditsEntry_GailTilden = {0, sCreditsText_GailTilden};
#endif
static const struct CreditsEntry sCreditsEntry_EuropeanBlindUnion = {0, sCreditsText_EuropeanBlindUnion};
#if !ENGLISH
#ifdef SAPPHIRE
static const struct CreditsEntry sCreditsEntry_PkmnVersion = {0, sCreditsText_PkmnSapphireVersion};
#else
static const struct CreditsEntry sCreditsEntry_PkmnVersion = {0, sCreditsText_PkmnRubyVersion};
#endif
static const struct CreditsEntry sCreditsEntry_NOEProductTesting = {0, sCreditsText_NOEProductTesting};
static const struct CreditsEntry sCreditsEntry_NaokoSaeki = {0, sCreditsText_NaokoSaeki};
static const struct CreditsEntry sCreditsEntry_KayoSadahisa = {0, sCreditsText_KayoSadahisa};
static const struct CreditsEntry sCreditsEntry_VersionCoordinators = {0, sCreditsText_VersionCoordinators};
static const struct CreditsEntry sCreditsEntry_VersionCoordinator1 = {0, sCreditsText_VersionCoordinator1};
static const struct CreditsEntry sCreditsEntry_VersionCoordinator2 = {0, sCreditsText_VersionCoordinator2};
static const struct CreditsEntry sCreditsEntry_VersionCoordinator3 = {0, sCreditsText_VersionCoordinator3};
static const struct CreditsEntry sCreditsEntry_AngelVictoria = {0, sCreditsText_AngelVictoria};
static const struct CreditsEntry sCreditsEntry_MatthewMawer = {0, sCreditsText_MatthewMawer};
static const struct CreditsEntry sCreditsEntry_AlessioDanieli = {0, sCreditsText_AlessioDanieli};
static const struct CreditsEntry sCreditsEntry_RudiSchnitzer = {0, sCreditsText_RudiSchnitzer};
static const struct CreditsEntry sCreditsEntry_GabrieraPujos = {0, sCreditsText_GabrieraPujos};
#else
static const struct CreditsEntry sCreditsEntry_AustralianBrailleAuthority = {0, sCreditsText_AustralianBrailleAuthority};
static const struct CreditsEntry sCreditsEntry_RoyalNewZealandFederationBlind = {0, sCreditsText_RoyalNewZealandFederationBlind};
#endif

#define ENTRIES_PER_PAGE 5
#define _ &sCreditsEntry_EmptyString
static const struct CreditsEntry *const sCreditsEntryPointerTable[PAGE_COUNT][ENTRIES_PER_PAGE] =
{
    [PAGE_TITLE] = {
        _,
        &sCreditsEntry_PkmnVersion,
        &sCreditsEntry_Credits,
        _,
        _,
    },
    [PAGE_DIRECTOR] = {
        _,
        &sCreditsEntry_Director,
        &sCreditsEntry_JunichiMasuda,
        _,
        _,
    },
    [PAGE_ART_DIRECTOR] = {
        _,
        &sCreditsEntry_ArtDirector,
        &sCreditsEntry_KenSugimori,
        _,
        _,
    },
    [PAGE_BATTLE_DIRECTOR] = {
        _,
        &sCreditsEntry_BattleDirector,
        &sCreditsEntry_ShigekiMorimoto,
        _,
        _,
    },
    [PAGE_MAIN_PROGRAMMER] = {
        _,
        &sCreditsEntry_MainProgrammer,
        &sCreditsEntry_TetsuyaWatanabe,
        _,
        _,
    },
    [PAGE_BATTLE_SYSTEM_PROGRAMMER] = {
        &sCreditsEntry_BattleSystemPgrms,
        &sCreditsEntry_HisashiSogabe,
        &sCreditsEntry_FieldSystemPgrms,
        &sCreditsEntry_SousukeTamada,
        _,
    },
    [PAGE_PROGRAMMERS_1] = {
        &sCreditsEntry_Programmers,
        &sCreditsEntry_AkitoMori,
        &sCreditsEntry_KeitaKagaya,
        &sCreditsEntry_YoshinoriMatsuda,
        _,
    },
    [PAGE_PROGRAMMERS_2] = {
        &sCreditsEntry_Programmers,
        &sCreditsEntry_HiroyukiNakamura,
        &sCreditsEntry_MasaoTaya,
        &sCreditsEntry_SatoshiNohara,
        _,
    },
    [PAGE_PROGRAMMERS_3] = {
        &sCreditsEntry_Programmers,
        &sCreditsEntry_TomomichiOhta,
        &sCreditsEntry_MiyukiIwasawa,
        &sCreditsEntry_TakenoriOhta,
        _,
    },
    [PAGE_MAIN_GRAPHICS_DESIGNER] = {
        _,
        &sCreditsEntry_MainGraphicDesigner,
        &sCreditsEntry_HironobuYoshida,
        _,
        _,
    },
    [PAGE_POKEMON_GRAPHIC_DESIGNERS_1] = {
        &sCreditsEntry_PkmnGraphicDesigners,
        &sCreditsEntry_KenSugimori,
        &sCreditsEntry_HironobuYoshida,
        _,
        _,
    },
    [PAGE_POKEMON_GRAPHIC_DESIGNERS_2] = {
        &sCreditsEntry_PkmnGraphicDesigners,
        &sCreditsEntry_MotofumiFujiwara,
        &sCreditsEntry_SatoshiOhta,
        &sCreditsEntry_AsukaIwashita,
        _,
    },
    [PAGE_POKEMON_GRAPHIC_DESIGNERS_3] = {
        &sCreditsEntry_PkmnGraphicDesigners,
        &sCreditsEntry_AimiTomita,
        &sCreditsEntry_TakaoUnno,
        &sCreditsEntry_KanakoEo,
        _,
    },
    [PAGE_POKEMON_DESIGNERS_1] = {
        &sCreditsEntry_PkmnDesigners,
        &sCreditsEntry_ShigekiMorimoto,
        &sCreditsEntry_JunOkutani,
        &sCreditsEntry_AtsukoNishida,
        _,
    },
    [PAGE_POKEMON_DESIGNERS_2] = {
        &sCreditsEntry_PkmnDesigners,
        &sCreditsEntry_MuneoSaito,
        &sCreditsEntry_RenaYoshikawa,
        _,
        _,
    },
    [PAGE_MUSIC_COMPOSITION] = {
        &sCreditsEntry_MusicComposition,
        &sCreditsEntry_GoIchinose,
        &sCreditsEntry_MorikazuAoki,
        &sCreditsEntry_JunichiMasuda,
        _,
    },
    [PAGE_SOUND_EFFECTS] = {
        _,
        &sCreditsEntry_SoundEffectsAndPkmnVoices,
        &sCreditsEntry_MorikazuAoki,
        _,
        _,
    },
    [PAGE_GAME_DESIGNERS_1] = {
        &sCreditsEntry_GameDesigners,
        &sCreditsEntry_JunichiMasuda,
        &sCreditsEntry_ShigekiMorimoto,
        &sCreditsEntry_KojiNishino,
        _,
    },
    [PAGE_GAME_DESIGNERS_2] = {
        &sCreditsEntry_GameDesigners,
        &sCreditsEntry_KenjiMatsushima,
        &sCreditsEntry_TetsujiOhta,
        &sCreditsEntry_HitomiSato,
        &sCreditsEntry_TakeshiKawachimaru,
    },
    [PAGE_GAME_DESIGNERS_3] = {
        &sCreditsEntry_GameDesigners,
        &sCreditsEntry_TeruyukiShimoyamada,
        &sCreditsEntry_ShigeruOhmori,
        &sCreditsEntry_TadashiTakahashi,
        _,
    },
    [PAGE_SCENARIO_PLOT] = {
        &sCreditsEntry_ScenarioPlot,
        &sCreditsEntry_JunichiMasuda,
        &sCreditsEntry_AkihitoTomisawa,
        &sCreditsEntry_KojiNishino,
        _,
    },
    [PAGE_SCENARIO] = {
        &sCreditsEntry_Scenario,
        &sCreditsEntry_ToshinobuMatsumiya,
        &sCreditsEntry_AkihitoTomisawa,
        _,
        _,
    },
    [PAGE_SCRIPT_DESIGNERS] = {
        &sCreditsEntry_ScriptDesigners,
        &sCreditsEntry_SatoshiNohara,
        &sCreditsEntry_TetsujiOhta,
        &sCreditsEntry_TomomichiOhta,
        _,
    },
    [PAGE_MAP_DESIGNERS] = {
        &sCreditsEntry_MapDesigners,
        &sCreditsEntry_ShigeruOhmori,
        &sCreditsEntry_TetsujiOhta,
        &sCreditsEntry_KojiNishino,
        _,
    },
    [PAGE_MAP_DATA_DESIGNERS] = {
        &sCreditsEntry_MapDataDesigners,
        &sCreditsEntry_TetsujiOhta,
        &sCreditsEntry_TadashiTakahashi,
        _,
        _,
    },
    [PAGE_PARAMETRIC_DESIGNERS] = {
        &sCreditsEntry_ParametricDesigners,
        &sCreditsEntry_KojiNishino,
        &sCreditsEntry_ShigekiMorimoto,
        &sCreditsEntry_TetsujiOhta,
        &sCreditsEntry_TeruyukiShimoyamada,
    },
    [PAGE_POKEDEX_TEXT] = {
        _,
        &sCreditsEntry_PokedexText,
        &sCreditsEntry_KenjiMatsushima,
        _,
        _,
    },
    [PAGE_ENVIRONMENT_TOOLS] = {
        &sCreditsEntry_EnvAndToolPgrms,
        &sCreditsEntry_HisashiSogabe,
        &sCreditsEntry_SousukeTamada,
        &sCreditsEntry_HiroyukiNakamura,
        &sCreditsEntry_AkitoMori,
    },
    [PAGE_PRODUCT_TESTING] = {
        &sCreditsEntry_NCLProductTesting,
        &sCreditsEntry_NCLSuperMarioClub,
        &sCreditsEntry_AtsushiTada,
        &sCreditsEntry_TakahiroOhnishi,
        &sCreditsEntry_NorihideOkamura,
    },
    [PAGE_SPECIAL_THANKS] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_KenjiTominaga,
        &sCreditsEntry_YoshioTajiri,
        &sCreditsEntry_TeikoSasaki,
        _,
    },
    [PAGE_SPECIAL_THANKS_1] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_SachikoHamano,
        &sCreditsEntry_ChieMatsumiya,
        &sCreditsEntry_AkikoShinozaki,
        &sCreditsEntry_AtsukoFujii,
    },
    [PAGE_SPECIAL_THANKS_2] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_KazuyaSuyama,
        &sCreditsEntry_SatoshiMitsuhara,
        &sCreditsEntry_TomotakaKomura,
        &sCreditsEntry_MikikoOhashi,
    },
    [PAGE_SPECIAL_THANKS_3] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_MichikoTakizawa,
        &sCreditsEntry_MakikoTakada,
        &sCreditsEntry_TakanaoKondo,
        &sCreditsEntry_AiMashima,
    },
    [PAGE_INFORMATION_SUPERVISORS] = {
        &sCreditsEntry_InfoSupervisors,
        &sCreditsEntry_HirokiEnomoto,
        &sCreditsEntry_KazuyukiTerada,
        &sCreditsEntry_YuriSakurai,
        &sCreditsEntry_HiromiSagawa,
    },
    [PAGE_COORDINATORS] = {
        &sCreditsEntry_Coordinators,
        &sCreditsEntry_KyokoWatanabe,
        &sCreditsEntry_TakaoNakano,
        _,
        _,
    },
    [PAGE_TASK_MANAGERS] = {
        &sCreditsEntry_TaskManagers,
        &sCreditsEntry_HitoshiYamagami,
        &sCreditsEntry_GakujiNomoto,
        _,
        _,
    },
    [PAGE_PRODUCERS] = {
        &sCreditsEntry_Producers,
        &sCreditsEntry_HiroyukiJinnai,
        &sCreditsEntry_TakehiroIzushi,
        &sCreditsEntry_HiroakiTsuru,
        _,
    },
    [PAGE_EXECUTIVE_DIRECTOR] = {
        _,
        &sCreditsEntry_ExecutiveDirector,
        &sCreditsEntry_SatoshiTajiri,
        _,
        _,
    },
    [PAGE_EXECUTIVE_PRODUCERS_1] = {
        _,
        &sCreditsEntry_ExecProducers,
        &sCreditsEntry_SatoruIwata,
        _,
        _,
    },
    [PAGE_EXECUTIVE_PRODUCERS_2] = {
        _,
        &sCreditsEntry_ExecProducers,
        &sCreditsEntry_TsunekazIshihara,
        _,
        _,
    },
#if !ENGLISH
    [PAGE_TRANSLATION_COORDINATOR] = {
        &sCreditsEntry_VersionCoordinators,
        &sCreditsEntry_HiroyukiUesugi,
        &sCreditsEntry_KayoSadahisa,
        _,
        _,
    },
    [PAGE_TRANSLATORS] = {
        &sCreditsEntry_Translators,
        &sCreditsEntry_VersionCoordinator1,
        &sCreditsEntry_VersionCoordinator2,
        &sCreditsEntry_VersionCoordinator3,
        _,
    },
    [PAGE_PROGRAMMERS] = {
        &sCreditsEntry_Programmers,
        &sCreditsEntry_TerukiMurakawa,
        &sCreditsEntry_SouichiYamamoto,
        &sCreditsEntry_AkiraKinashi,
        _,
    },
#else
    [PAGE_TRANSLATION_COORDINATOR] = {
        &sCreditsEntry_EnglishVersion,
        &sCreditsEntry_HiroNakamura,
        &sCreditsEntry_SethMcMahill,
        _,
        _,
    },
    [PAGE_TRANSLATORS] = {
        _,
        &sCreditsEntry_Translator,
        &sCreditsEntry_NobOgasawara,
        _,
        _,
    },
    [PAGE_PROGRAMMERS] = {
        &sCreditsEntry_Programmers,
        &sCreditsEntry_TerukiMurakawa,
        &sCreditsEntry_SouichiYamamoto,
        &sCreditsEntry_MasanoriFunakoshi,
        &sCreditsEntry_AkiraKinashi,
    },
#endif
    [PAGE_GRAPHIC_DESIGNERS] = {
        &sCreditsEntry_GraphicDesigners,
        &sCreditsEntry_SouichiYamamoto,
        &sCreditsEntry_AkiraKinashi,
        _,
        _,
    },
#if !ENGLISH
    [PAGE_PRODUCT_SUPPORT] = {
        &sCreditsEntry_ProductSupport,
        &sCreditsEntry_KimikoNakamichi,
        &sCreditsEntry_NaokoSaeki,
        &sCreditsEntry_DaisukeHara,
        _,
    },
    [PAGE_NOE_TESTING] = {
        &sCreditsEntry_NOEProductTesting,
        &sCreditsEntry_AngelVictoria,
        &sCreditsEntry_MatthewMawer,
        &sCreditsEntry_AlessioDanieli,
        &sCreditsEntry_RudiSchnitzer,
    },
    [PAGE_BRAILLE_CODE_CHECK_1] = {
        _,
        &sCreditsEntry_BrailleCodeCheck,
        &sCreditsEntry_EuropeanBlindUnion,
        _,
        _,
    },
    [PAGE_SPECIAL_THANKS_4] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_HiroNakamura,
        &sCreditsEntry_SayokoBlodgettFord,
        &sCreditsEntry_NicolaPrattBarlow,
        _,
    },
    [PAGE_SPECIAL_THANKS_5] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_KojiUyama,
        &sCreditsEntry_GabrieraPujos,
        _,
        _,
    },
#else
    [PAGE_PRODUCT_SUPPORT] = {
        &sCreditsEntry_ProductSupport,
        &sCreditsEntry_KimikoNakamichi,
        &sCreditsEntry_DaisukeHara,
        _,
        _,
    },
    [PAGE_ARTWORK] = {
        _,
        &sCreditsEntry_Artwork,
        &sCreditsEntry_AtsushiOkada,
        _,
        _,
    },
    [PAGE_TEXT_EDITOR] = {
        _,
        &sCreditsEntry_TextEditor,
        &sCreditsEntry_TeresaLillygren,
        _,
        _,
    },
    [PAGE_NOA_TESTING] = {
        &sCreditsEntry_NOAProductTesting,
        &sCreditsEntry_ThomasHertzog,
        &sCreditsEntry_EdRidgeway,
        _,
        _,
    },
    [PAGE_BRAILLE_CODE_CHECK_1] = {
        &sCreditsEntry_BrailleCodeCheck,
        &sCreditsEntry_NationalFederationBlind,
        &sCreditsEntry_PatriciaAMaurer,
        &sCreditsEntry_JapanBrailleLibrary,
        &sCreditsEntry_EuropeanBlindUnion,
    },
    [PAGE_BRAILLE_CODE_CHECK_2] = {
        &sCreditsEntry_BrailleCodeCheck,
        &sCreditsEntry_AustralianBrailleAuthority,
        &sCreditsEntry_RoyalNewZealandFederationBlind,
        _,
        _,
    },
    [PAGE_SPECIAL_THANKS_4] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_SayokoBlodgettFord,
        &sCreditsEntry_NicolaPrattBarlow,
        &sCreditsEntry_HiroyukiUesugi,
        &sCreditsEntry_KojiUyama,
    },
    [PAGE_SPECIAL_THANKS_5] = {
        &sCreditsEntry_SpecialThanks,
        &sCreditsEntry_AnthonyHowitt,
        &sCreditsEntry_GailTilden,
        &sCreditsEntry_KazuhiroFujihara,
        _,
    },
#endif
};
#undef _
