const struct PokedexEntry gPokedexEntries[] =
{
    [NATIONAL_DEX_NONE] =
    {
        .categoryName = LANGUAGE_STRING("UNKNOWN", "INCONNU", "SCONOSC", "DESCON.", "UNBEKANNT"),
        .height = 0,
        .weight = 0,
        .descriptionPage1 = sDummyPokedexText_Page1,
        .descriptionPage2 = sDummyPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BULBASAUR] =
    {
        .categoryName = LANGUAGE_STRING("SEED", "GRAINE", "SEME", "SEMILLA", "SAMEN"),
        .height = 7,
        .weight = 69,
        .descriptionPage1 = sBulbasaurPokedexText_Page1,
        .descriptionPage2 = sBulbasaurPokedexText_Page2,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_IVYSAUR] =
    {
        .categoryName = LANGUAGE_STRING("SEED", "GRAINE", "SEME", "SEMILLA", "SAMEN"),
        .height = 10,
        .weight = 130,
        .descriptionPage1 = sIvysaurPokedexText_Page1,
        .descriptionPage2 = sIvysaurPokedexText_Page2,
        .pokemonScale = 335,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VENUSAUR] =
    {
        .categoryName = LANGUAGE_STRING("SEED", "GRAINE", "SEME", "SEMILLA", "SAMEN"),
        .height = 20,
        .weight = 1000,
        .descriptionPage1 = sVenusaurPokedexText_Page1,
        .descriptionPage2 = sVenusaurPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 388,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_CHARMANDER] =
    {
        .categoryName = LANGUAGE_STRING("LIZARD", "LEZARD", "LUCERTOLA", "LAGARTIJA", "ECHSE"),
        .height = 6,
        .weight = 85,
        .descriptionPage1 = sCharmanderPokedexText_Page1,
        .descriptionPage2 = sCharmanderPokedexText_Page2,
        .pokemonScale = 444,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CHARMELEON] =
    {
        .categoryName = LANGUAGE_STRING("FLAME", "FLAMME", "FIAMMA", "LLAMA", "FLAMME"),
        .height = 11,
        .weight = 190,
        .descriptionPage1 = sCharmeleonPokedexText_Page1,
        .descriptionPage2 = sCharmeleonPokedexText_Page2,
        .pokemonScale = 302,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CHARIZARD] =
    {
        .categoryName = LANGUAGE_STRING("FLAME", "FLAMME", "FIAMMA", "LLAMA", "FLAMME"),
        .height = 17,
        .weight = 905,
        .descriptionPage1 = sCharizardPokedexText_Page1,
        .descriptionPage2 = sCharizardPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 302,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_SQUIRTLE] =
    {
        .categoryName = LANGUAGE_STRING("TINY TURTLE", "MINITORTUE", "TARTAGHINA", "TORTUGUITA", "MINIKRÖTE"),
        .height = 5,
        .weight = 90,
        .descriptionPage1 = sSquirtlePokedexText_Page1,
        .descriptionPage2 = sSquirtlePokedexText_Page2,
        .pokemonScale = 412,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WARTORTLE] =
    {
        .categoryName = LANGUAGE_STRING("TURTLE", "TORTUE", "TARTARUGA", "TORTUGA", "KRÖTE"),
        .height = 10,
        .weight = 225,
        .descriptionPage1 = sWartortlePokedexText_Page1,
        .descriptionPage2 = sWartortlePokedexText_Page2,
        .pokemonScale = 332,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BLASTOISE] =
    {
        .categoryName = LANGUAGE_STRING("SHELLFISH", "CARAPACE", "CROSTACEO", "MARISCO", "PANZERTIER"),
        .height = 16,
        .weight = 855,
        .descriptionPage1 = sBlastoisePokedexText_Page1,
        .descriptionPage2 = sBlastoisePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_CATERPIE] =
    {
        .categoryName = LANGUAGE_STRING("WORM", "VER", "BACO", "GUSANO", "WURM"),
        .height = 3,
        .weight = 29,
        .descriptionPage1 = sCaterpiePokedexText_Page1,
        .descriptionPage2 = sCaterpiePokedexText_Page2,
        .pokemonScale = 549,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_METAPOD] =
    {
        .categoryName = LANGUAGE_STRING("COCOON", "COCON", "BOZZOLO", "CAPULLO", "KOKON"),
        .height = 7,
        .weight = 99,
        .descriptionPage1 = sMetapodPokedexText_Page1,
        .descriptionPage2 = sMetapodPokedexText_Page2,
        .pokemonScale = 350,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BUTTERFREE] =
    {
        .categoryName = LANGUAGE_STRING("BUTTERFLY", "PAPILLON", "FARFALLA", "MARIPOSA", "FALTER"),
        .height = 11,
        .weight = 320,
        .descriptionPage1 = sButterfreePokedexText_Page1,
        .descriptionPage2 = sButterfreePokedexText_Page2,
        .pokemonScale = 312,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WEEDLE] =
    {
        .categoryName = LANGUAGE_STRING("HAIRY BUG", "INSECTOPIC", "MILLEPIEDI", "ORUGA", "RAUPE"),
        .height = 3,
        .weight = 32,
        .descriptionPage1 = sWeedlePokedexText_Page1,
        .descriptionPage2 = sWeedlePokedexText_Page2,
        .pokemonScale = 455,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KAKUNA] =
    {
        .categoryName = LANGUAGE_STRING("COCOON", "COCON", "BOZZOLO", "CAPULLO", "KOKON"),
        .height = 6,
        .weight = 100,
        .descriptionPage1 = sKakunaPokedexText_Page1,
        .descriptionPage2 = sKakunaPokedexText_Page2,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BEEDRILL] =
    {
        .categoryName = LANGUAGE_STRING("POISON BEE", "GUEPOISON", "VELENAPE", "ABEJA VEN.", "GIFTBIENE"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = sBeedrillPokedexText_Page1,
        .descriptionPage2 = sBeedrillPokedexText_Page2,
        .pokemonScale = 366,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PIDGEY] =
    {
        .categoryName = LANGUAGE_STRING("TINY BIRD", "MINOISEAU", "UCCELLINO", "PAJARITO", "KLEINVOGEL"),
        .height = 3,
        .weight = 18,
        .descriptionPage1 = sPidgeyPokedexText_Page1,
        .descriptionPage2 = sPidgeyPokedexText_Page2,
        .pokemonScale = 508,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PIDGEOTTO] =
    {
        .categoryName = LANGUAGE_STRING("BIRD", "OISEAU", "UCCELLO", "PÁJARO", "VOGEL"),
        .height = 11,
        .weight = 300,
        .descriptionPage1 = sPidgeottoPokedexText_Page1,
        .descriptionPage2 = sPidgeottoPokedexText_Page2,
        .pokemonScale = 331,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PIDGEOT] =
    {
        .categoryName = LANGUAGE_STRING("BIRD", "OISEAU", "UCCELLO", "PÁJARO", "VOGEL"),
        .height = 15,
        .weight = 395,
        .descriptionPage1 = sPidgeotPokedexText_Page1,
        .descriptionPage2 = sPidgeotPokedexText_Page2,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RATTATA] =
    {
        .categoryName = LANGUAGE_STRING("MOUSE", "SOURIS", "TOPO", "RATÓN", "MAUS"),
        .height = 3,
        .weight = 35,
        .descriptionPage1 = sRattataPokedexText_Page1,
        .descriptionPage2 = sRattataPokedexText_Page2,
        .pokemonScale = 481,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RATICATE] =
    {
        .categoryName = LANGUAGE_STRING("MOUSE", "SOURIS", "TOPO", "RATÓN", "MAUS"),
        .height = 7,
        .weight = 185,
        .descriptionPage1 = sRaticatePokedexText_Page1,
        .descriptionPage2 = sRaticatePokedexText_Page2,
        .pokemonScale = 459,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPEAROW] =
    {
        .categoryName = LANGUAGE_STRING("TINY BIRD", "MINOISEAU", "UCCELLINO", "PAJARITO", "KLEINVOGEL"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = sSpearowPokedexText_Page1,
        .descriptionPage2 = sSpearowPokedexText_Page2,
        .pokemonScale = 571,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FEAROW] =
    {
        .categoryName = LANGUAGE_STRING("BEAK", "BEC-OISEAU", "BECCO", "PICO", "PICKVOGEL"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = sFearowPokedexText_Page1,
        .descriptionPage2 = sFearowPokedexText_Page2,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EKANS] =
    {
        .categoryName = LANGUAGE_STRING("SNAKE", "SERPENT", "SERPENTE", "SERPIENTE", "SCHLANGE"),
        .height = 20,
        .weight = 69,
        .descriptionPage1 = sEkansPokedexText_Page1,
        .descriptionPage2 = sEkansPokedexText_Page2,
        .pokemonScale = 298,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARBOK] =
    {
        .categoryName = LANGUAGE_STRING("COBRA", "COBRA", "COBRA", "COBRA", "KOBRA"),
        .height = 35,
        .weight = 650,
        .descriptionPage1 = sArbokPokedexText_Page1,
        .descriptionPage2 = sArbokPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_PIKACHU] =
    {
        .categoryName = LANGUAGE_STRING("MOUSE", "SOURIS", "TOPO", "RATÓN", "MAUS"),
        .height = 4,
        .weight = 60,
        .descriptionPage1 = sPikachuPokedexText_Page1,
        .descriptionPage2 = sPikachuPokedexText_Page2,
        .pokemonScale = 479,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RAICHU] =
    {
        .categoryName = LANGUAGE_STRING("MOUSE", "SOURIS", "TOPO", "RATÓN", "MAUS"),
        .height = 8,
        .weight = 300,
        .descriptionPage1 = sRaichuPokedexText_Page1,
        .descriptionPage2 = sRaichuPokedexText_Page2,
        .pokemonScale = 426,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SANDSHREW] =
    {
        .categoryName = LANGUAGE_STRING("MOUSE", "SOURIS", "TOPO", "RATÓN", "MAUS"),
        .height = 6,
        .weight = 120,
        .descriptionPage1 = sSandshrewPokedexText_Page1,
        .descriptionPage2 = sSandshrewPokedexText_Page2,
        .pokemonScale = 365,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SANDSLASH] =
    {
        .categoryName = LANGUAGE_STRING("MOUSE", "SOURIS", "TOPO", "RATÓN", "MAUS"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = sSandslashPokedexText_Page1,
        .descriptionPage2 = sSandslashPokedexText_Page2,
        .pokemonScale = 341,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORAN_F] =
    {
        .categoryName = LANGUAGE_STRING("POISON PIN", "VENEPIC", "VELENAGO", "PIN VENENO", "GIFTDORN"),
        .height = 4,
        .weight = 70,
        .descriptionPage1 = sNidoranFPokedexText_Page1,
        .descriptionPage2 = sNidoranFPokedexText_Page2,
        .pokemonScale = 488,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORINA] =
    {
        .categoryName = LANGUAGE_STRING("POISON PIN", "VENEPIC", "VELENAGO", "PIN VENENO", "GIFTDORN"),
        .height = 8,
        .weight = 200,
        .descriptionPage1 = sNidorinaPokedexText_Page1,
        .descriptionPage2 = sNidorinaPokedexText_Page2,
        .pokemonScale = 381,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDOQUEEN] =
    {
        .categoryName = LANGUAGE_STRING("DRILL", "PERCEUR", "TRAPANO", "TALADRO", "BOHRER"),
        .height = 13,
        .weight = 600,
        .descriptionPage1 = sNidoqueenPokedexText_Page1,
        .descriptionPage2 = sNidoqueenPokedexText_Page2,
        .pokemonScale = 293,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORAN_M] =
    {
        .categoryName = LANGUAGE_STRING("POISON PIN", "VENEPIC", "VELENAGO", "PIN VENENO", "GIFTDORN"),
        .height = 5,
        .weight = 90,
        .descriptionPage1 = sNidoranMPokedexText_Page1,
        .descriptionPage2 = sNidoranMPokedexText_Page2,
        .pokemonScale = 511,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDORINO] =
    {
        .categoryName = LANGUAGE_STRING("POISON PIN", "VENEPIC", "VELENAGO", "PIN VENENO", "GIFTDORN"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = sNidorinoPokedexText_Page1,
        .descriptionPage2 = sNidorinoPokedexText_Page2,
        .pokemonScale = 408,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NIDOKING] =
    {
        .categoryName = LANGUAGE_STRING("DRILL", "PERCEUR", "TRAPANO", "TALADRO", "BOHRER"),
        .height = 14,
        .weight = 620,
        .descriptionPage1 = sNidokingPokedexText_Page1,
        .descriptionPage2 = sNidokingPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLEFAIRY] =
    {
        .categoryName = LANGUAGE_STRING("FAIRY", "FEE", "FATA", "HADA", "FEE"),
        .height = 6,
        .weight = 75,
        .descriptionPage1 = sClefairyPokedexText_Page1,
        .descriptionPage2 = sClefairyPokedexText_Page2,
        .pokemonScale = 441,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLEFABLE] =
    {
        .categoryName = LANGUAGE_STRING("FAIRY", "FEE", "FATA", "HADA", "FEE"),
        .height = 13,
        .weight = 400,
        .descriptionPage1 = sClefablePokedexText_Page1,
        .descriptionPage2 = sClefablePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VULPIX] =
    {
        .categoryName = LANGUAGE_STRING("FOX", "RENARD", "VOLPE", "ZORRO", "FUCHS"),
        .height = 6,
        .weight = 99,
        .descriptionPage1 = sVulpixPokedexText_Page1,
        .descriptionPage2 = sVulpixPokedexText_Page2,
        .pokemonScale = 542,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NINETALES] =
    {
        .categoryName = LANGUAGE_STRING("FOX", "RENARD", "VOLPE", "ZORRO", "FUCHS"),
        .height = 11,
        .weight = 199,
        .descriptionPage1 = sNinetalesPokedexText_Page1,
        .descriptionPage2 = sNinetalesPokedexText_Page2,
        .pokemonScale = 339,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_JIGGLYPUFF] =
    {
        .categoryName = LANGUAGE_STRING("BALLOON", "BOUBOULE", "PALLONE", "GLOBO", "BALLON"),
        .height = 5,
        .weight = 55,
        .descriptionPage1 = sJigglypuffPokedexText_Page1,
        .descriptionPage2 = sJigglypuffPokedexText_Page2,
        .pokemonScale = 433,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WIGGLYTUFF] =
    {
        .categoryName = LANGUAGE_STRING("BALLOON", "BOUBOULE", "PALLONE", "GLOBO", "BALLON"),
        .height = 10,
        .weight = 120,
        .descriptionPage1 = sWigglytuffPokedexText_Page1,
        .descriptionPage2 = sWigglytuffPokedexText_Page2,
        .pokemonScale = 328,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ZUBAT] =
    {
        .categoryName = LANGUAGE_STRING("BAT", "CHOVSOURIS", "PIPISTREL.", "MURCIÉLAGO", "FLEDERMAUS"),
        .height = 8,
        .weight = 75,
        .descriptionPage1 = sZubatPokedexText_Page1,
        .descriptionPage2 = sZubatPokedexText_Page2,
        .pokemonScale = 362,
        .pokemonOffset = -5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLBAT] =
    {
        .categoryName = LANGUAGE_STRING("BAT", "CHOVSOURIS", "PIPISTREL.", "MURCIÉLAGO", "FLEDERMAUS"),
        .height = 16,
        .weight = 550,
        .descriptionPage1 = sGolbatPokedexText_Page1,
        .descriptionPage2 = sGolbatPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ODDISH] =
    {
        .categoryName = LANGUAGE_STRING("WEED", "RACINE", "MALERBA", "HIERBAJO", "UNKRAUT"),
        .height = 5,
        .weight = 54,
        .descriptionPage1 = sOddishPokedexText_Page1,
        .descriptionPage2 = sOddishPokedexText_Page2,
        .pokemonScale = 423,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GLOOM] =
    {
        .categoryName = LANGUAGE_STRING("WEED", "RACINE", "MALERBA", "HIERBAJO", "UNKRAUT"),
        .height = 8,
        .weight = 86,
        .descriptionPage1 = sGloomPokedexText_Page1,
        .descriptionPage2 = sGloomPokedexText_Page2,
        .pokemonScale = 329,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VILEPLUME] =
    {
        .categoryName = LANGUAGE_STRING("FLOWER", "FLEUR", "FIORE", "FLOR", "BLUME"),
        .height = 12,
        .weight = 186,
        .descriptionPage1 = sVileplumePokedexText_Page1,
        .descriptionPage2 = sVileplumePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PARAS] =
    {
        .categoryName = LANGUAGE_STRING("MUSHROOM", "CHAMPIGNON", "FUNGO", "HONGO", "PILZ"),
        .height = 3,
        .weight = 54,
        .descriptionPage1 = sParasPokedexText_Page1,
        .descriptionPage2 = sParasPokedexText_Page2,
        .pokemonScale = 593,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PARASECT] =
    {
        .categoryName = LANGUAGE_STRING("MUSHROOM", "CHAMPIGNON", "FUNGO", "HONGO", "PILZ"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = sParasectPokedexText_Page1,
        .descriptionPage2 = sParasectPokedexText_Page2,
        .pokemonScale = 307,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VENONAT] =
    {
        .categoryName = LANGUAGE_STRING("INSECT", "VERMINE", "INSETTO", "INSECTO", "INSEKT"),
        .height = 10,
        .weight = 300,
        .descriptionPage1 = sVenonatPokedexText_Page1,
        .descriptionPage2 = sVenonatPokedexText_Page2,
        .pokemonScale = 360,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_VENOMOTH] =
    {
        .categoryName = LANGUAGE_STRING("POISON MOTH", "PAPIPOISON", "VELENTARMA", "POLILLA V.", "GIFTMOTTE"),
        .height = 15,
        .weight = 125,
        .descriptionPage1 = sVenomothPokedexText_Page1,
        .descriptionPage2 = sVenomothPokedexText_Page2,
        .pokemonScale = 285,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_DIGLETT] =
    {
        .categoryName = LANGUAGE_STRING("MOLE", "TAUPE", "TALPA", "TOPO", "MAULWURF"),
        .height = 2,
        .weight = 8,
        .descriptionPage1 = sDiglettPokedexText_Page1,
        .descriptionPage2 = sDiglettPokedexText_Page2,
        .pokemonScale = 833,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUGTRIO] =
    {
        .categoryName = LANGUAGE_STRING("MOLE", "TAUPE", "TALPA", "TOPO", "MAULWURF"),
        .height = 7,
        .weight = 333,
        .descriptionPage1 = sDugtrioPokedexText_Page1,
        .descriptionPage2 = sDugtrioPokedexText_Page2,
        .pokemonScale = 406,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MEOWTH] =
    {
        .categoryName = LANGUAGE_STRING("SCRATCH CAT", "CHADEGOUT", "GRAFFIMIAO", "GATO ARAÑA", "KATZE"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = sMeowthPokedexText_Page1,
        .descriptionPage2 = sMeowthPokedexText_Page2,
        .pokemonScale = 480,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PERSIAN] =
    {
        .categoryName = LANGUAGE_STRING("CLASSY CAT", "CHADEVILLE", "NOBILGATTO", "GATO FINO", "RASSEKATZE"),
        .height = 10,
        .weight = 320,
        .descriptionPage1 = sPersianPokedexText_Page1,
        .descriptionPage2 = sPersianPokedexText_Page2,
        .pokemonScale = 320,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PSYDUCK] =
    {
        .categoryName = LANGUAGE_STRING("DUCK", "CANARD", "PAPERO", "PATO", "ENTE"),
        .height = 8,
        .weight = 196,
        .descriptionPage1 = sPsyduckPokedexText_Page1,
        .descriptionPage2 = sPsyduckPokedexText_Page2,
        .pokemonScale = 369,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLDUCK] =
    {
        .categoryName = LANGUAGE_STRING("DUCK", "CANARD", "PAPERO", "PATO", "ENTE"),
        .height = 17,
        .weight = 766,
        .descriptionPage1 = sGolduckPokedexText_Page1,
        .descriptionPage2 = sGolduckPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 273,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_MANKEY] =
    {
        .categoryName = LANGUAGE_STRING("PIG MONKEY", "PORSINGE", "SUINPANZÉ", "MONO CERDO", "SCHW./ AFFE"),
        .height = 5,
        .weight = 280,
        .descriptionPage1 = sMankeyPokedexText_Page1,
        .descriptionPage2 = sMankeyPokedexText_Page2,
        .pokemonScale = 404,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PRIMEAPE] =
    {
        .categoryName = LANGUAGE_STRING("PIG MONKEY", "PORSINGE", "SUINPANZÉ", "MONO CERDO", "SCHW./ AFFE"),
        .height = 10,
        .weight = 320,
        .descriptionPage1 = sPrimeapePokedexText_Page1,
        .descriptionPage2 = sPrimeapePokedexText_Page2,
        .pokemonScale = 326,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GROWLITHE] =
    {
        .categoryName = LANGUAGE_STRING("PUPPY", "CHIOT", "CAGNOLINO", "PERRITO", "HUND"),
        .height = 7,
        .weight = 190,
        .descriptionPage1 = sGrowlithePokedexText_Page1,
        .descriptionPage2 = sGrowlithePokedexText_Page2,
        .pokemonScale = 346,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARCANINE] =
    {
        .categoryName = LANGUAGE_STRING("LEGENDARY", "LEGENDAIRE", "LEGGENDA", "LEGENDARIO", "LEGENDÄR"),
        .height = 19,
        .weight = 1550,
        .descriptionPage1 = sArcaninePokedexText_Page1,
        .descriptionPage2 = sArcaninePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_POLIWAG] =
    {
        .categoryName = LANGUAGE_STRING("TADPOLE", "TETARD", "GIRINO", "RENACUAJO", "KAULQUAPPE"),
        .height = 6,
        .weight = 124,
        .descriptionPage1 = sPoliwagPokedexText_Page1,
        .descriptionPage2 = sPoliwagPokedexText_Page2,
        .pokemonScale = 369,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POLIWHIRL] =
    {
        .categoryName = LANGUAGE_STRING("TADPOLE", "TETARD", "GIRINO", "RENACUAJO", "KAULQUAPPE"),
        .height = 10,
        .weight = 200,
        .descriptionPage1 = sPoliwhirlPokedexText_Page1,
        .descriptionPage2 = sPoliwhirlPokedexText_Page2,
        .pokemonScale = 288,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POLIWRATH] =
    {
        .categoryName = LANGUAGE_STRING("TADPOLE", "TETARD", "GIRINO", "RENACUAJO", "KAULQUAPPE"),
        .height = 13,
        .weight = 540,
        .descriptionPage1 = sPoliwrathPokedexText_Page1,
        .descriptionPage2 = sPoliwrathPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ABRA] =
    {
        .categoryName = LANGUAGE_STRING("PSI", "PSY", "PSICO", "PSI", "PSI"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = sAbraPokedexText_Page1,
        .descriptionPage2 = sAbraPokedexText_Page2,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KADABRA] =
    {
        .categoryName = LANGUAGE_STRING("PSI", "PSY", "PSICO", "PSI", "PSI"),
        .height = 13,
        .weight = 565,
        .descriptionPage1 = sKadabraPokedexText_Page1,
        .descriptionPage2 = sKadabraPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ALAKAZAM] =
    {
        .categoryName = LANGUAGE_STRING("PSI", "PSY", "PSICO", "PSI", "PSI"),
        .height = 15,
        .weight = 480,
        .descriptionPage1 = sAlakazamPokedexText_Page1,
        .descriptionPage2 = sAlakazamPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MACHOP] =
    {
        .categoryName = LANGUAGE_STRING("SUPERPOWER", "COLOSSE", "MEGAFORZA", "SUPERPODER", "KRAFTPROTZ"),
        .height = 8,
        .weight = 195,
        .descriptionPage1 = sMachopPokedexText_Page1,
        .descriptionPage2 = sMachopPokedexText_Page2,
        .pokemonScale = 342,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MACHOKE] =
    {
        .categoryName = LANGUAGE_STRING("SUPERPOWER", "COLOSSE", "MEGAFORZA", "SUPERPODER", "KRAFTPROTZ"),
        .height = 15,
        .weight = 705,
        .descriptionPage1 = sMachokePokedexText_Page1,
        .descriptionPage2 = sMachokePokedexText_Page2,
        .pokemonScale = 323,
        .pokemonOffset = 9,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MACHAMP] =
    {
        .categoryName = LANGUAGE_STRING("SUPERPOWER", "COLOSSE", "MEGAFORZA", "SUPERPODER", "KRAFTPROTZ"),
        .height = 16,
        .weight = 1300,
        .descriptionPage1 = sMachampPokedexText_Page1,
        .descriptionPage2 = sMachampPokedexText_Page2,
        .pokemonScale = 280,
        .pokemonOffset = 1,
        .trainerScale = 269,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_BELLSPROUT] =
    {
        .categoryName = LANGUAGE_STRING("FLOWER", "FLEUR", "FIORE", "FLOR", "BLUME"),
        .height = 7,
        .weight = 40,
        .descriptionPage1 = sBellsproutPokedexText_Page1,
        .descriptionPage2 = sBellsproutPokedexText_Page2,
        .pokemonScale = 354,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WEEPINBELL] =
    {
        .categoryName = LANGUAGE_STRING("FLYCATCHER", "CARNIVORE", "MOSCHIVORO", "MATAMOSCAS", "FLIEGENTOT"),
        .height = 10,
        .weight = 64,
        .descriptionPage1 = sWeepinbellPokedexText_Page1,
        .descriptionPage2 = sWeepinbellPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VICTREEBEL] =
    {
        .categoryName = LANGUAGE_STRING("FLYCATCHER", "CARNIVORE", "MOSCHIVORO", "MATAMOSCAS", "FLIEGENTOT"),
        .height = 17,
        .weight = 155,
        .descriptionPage1 = sVictreebelPokedexText_Page1,
        .descriptionPage2 = sVictreebelPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_TENTACOOL] =
    {
        .categoryName = LANGUAGE_STRING("JELLYFISH", "MOLLUSQUE", "MEDUSA", "MEDUSA", "QUALLE"),
        .height = 9,
        .weight = 455,
        .descriptionPage1 = sTentacoolPokedexText_Page1,
        .descriptionPage2 = sTentacoolPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TENTACRUEL] =
    {
        .categoryName = LANGUAGE_STRING("JELLYFISH", "MOLLUSQUE", "MEDUSA", "MEDUSA", "QUALLE"),
        .height = 16,
        .weight = 550,
        .descriptionPage1 = sTentacruelPokedexText_Page1,
        .descriptionPage2 = sTentacruelPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 312,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_GEODUDE] =
    {
        .categoryName = LANGUAGE_STRING("ROCK", "ROCHE", "ROCCIA", "ROCA", "GESTEIN"),
        .height = 4,
        .weight = 200,
        .descriptionPage1 = sGeodudePokedexText_Page1,
        .descriptionPage2 = sGeodudePokedexText_Page2,
        .pokemonScale = 347,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRAVELER] =
    {
        .categoryName = LANGUAGE_STRING("ROCK", "ROCHE", "ROCCIA", "ROCA", "GESTEIN"),
        .height = 10,
        .weight = 1050,
        .descriptionPage1 = sGravelerPokedexText_Page1,
        .descriptionPage2 = sGravelerPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLEM] =
    {
        .categoryName = LANGUAGE_STRING("MEGATON", "TITANESQUE", "MEGATONE", "MEGATÓN", "URGESTEIN"),
        .height = 14,
        .weight = 3000,
        .descriptionPage1 = sGolemPokedexText_Page1,
        .descriptionPage2 = sGolemPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_PONYTA] =
    {
        .categoryName = LANGUAGE_STRING("FIRE HORSE", "CHEVAL FEU", "CAVALFUOCO", "CABALLO F.", "FEUERPFERD"),
        .height = 10,
        .weight = 300,
        .descriptionPage1 = sPonytaPokedexText_Page1,
        .descriptionPage2 = sPonytaPokedexText_Page2,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RAPIDASH] =
    {
        .categoryName = LANGUAGE_STRING("FIRE HORSE", "CHEVAL FEU", "CAVALFUOCO", "CABALLO F.", "FEUERPFERD"),
        .height = 17,
        .weight = 950,
        .descriptionPage1 = sRapidashPokedexText_Page1,
        .descriptionPage2 = sRapidashPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 289,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_SLOWPOKE] =
    {
        .categoryName = LANGUAGE_STRING("DOPEY", "CRETIN", "RONFONE", "ATONTADO", "SCHNARCHER"),
        .height = 12,
        .weight = 360,
        .descriptionPage1 = sSlowpokePokedexText_Page1,
        .descriptionPage2 = sSlowpokePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLOWBRO] =
    {
        .categoryName = LANGUAGE_STRING("HERMIT CRAB", "SYMBIOSE", "PAGURO", "ERMITAÑO", "SYMBIOSE"),
        .height = 16,
        .weight = 785,
        .descriptionPage1 = sSlowbroPokedexText_Page1,
        .descriptionPage2 = sSlowbroPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 296,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_MAGNEMITE] =
    {
        .categoryName = LANGUAGE_STRING("MAGNET", "MAGNETIQUE", "CALAMITA", "IMÁN", "MAGNET"),
        .height = 3,
        .weight = 60,
        .descriptionPage1 = sMagnemitePokedexText_Page1,
        .descriptionPage2 = sMagnemitePokedexText_Page2,
        .pokemonScale = 288,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGNETON] =
    {
        .categoryName = LANGUAGE_STRING("MAGNET", "MAGNETIQUE", "CALAMITA", "IMÁN", "MAGNET"),
        .height = 10,
        .weight = 600,
        .descriptionPage1 = sMagnetonPokedexText_Page1,
        .descriptionPage2 = sMagnetonPokedexText_Page2,
        .pokemonScale = 292,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FARFETCHD] =
    {
        .categoryName = LANGUAGE_STRING("WILD DUCK", "CANARD FOU", "SELVANATRA", "PATO SALV.", "WILDENTE"),
        .height = 8,
        .weight = 150,
        .descriptionPage1 = sFarfetchdPokedexText_Page1,
        .descriptionPage2 = sFarfetchdPokedexText_Page2,
        .pokemonScale = 330,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_DODUO] =
    {
        .categoryName = LANGUAGE_STRING("TWIN BIRD", "DUOISEAU", "BIUCCELLO", "AVE GEMELA", "DUOVOGEL"),
        .height = 14,
        .weight = 392,
        .descriptionPage1 = sDoduoPokedexText_Page1,
        .descriptionPage2 = sDoduoPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_DODRIO] =
    {
        .categoryName = LANGUAGE_STRING("TRIPLE BIRD", "TRIOISEAU", "TRIUCCELLO", "AVE TRIPLE", "TRIVOGEL"),
        .height = 18,
        .weight = 852,
        .descriptionPage1 = sDodrioPokedexText_Page1,
        .descriptionPage2 = sDodrioPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEEL] =
    {
        .categoryName = LANGUAGE_STRING("SEA LION", "OTARIE", "OTARIA", "LEÓN MAR.", "SEEHUND"),
        .height = 11,
        .weight = 900,
        .descriptionPage1 = sSeelPokedexText_Page1,
        .descriptionPage2 = sSeelPokedexText_Page2,
        .pokemonScale = 297,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DEWGONG] =
    {
        .categoryName = LANGUAGE_STRING("SEA LION", "OTARIE", "OTARIA", "LEÓN MAR.", "SEEHUND"),
        .height = 17,
        .weight = 1200,
        .descriptionPage1 = sDewgongPokedexText_Page1,
        .descriptionPage2 = sDewgongPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 275,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRIMER] =
    {
        .categoryName = LANGUAGE_STRING("SLUDGE", "DEGUEU", "MELMA", "LODO", "SCHLAMM"),
        .height = 9,
        .weight = 300,
        .descriptionPage1 = sGrimerPokedexText_Page1,
        .descriptionPage2 = sGrimerPokedexText_Page2,
        .pokemonScale = 258,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MUK] =
    {
        .categoryName = LANGUAGE_STRING("SLUDGE", "DEGUEU", "MELMA", "LODO", "SCHLAMM"),
        .height = 12,
        .weight = 300,
        .descriptionPage1 = sMukPokedexText_Page1,
        .descriptionPage2 = sMukPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHELLDER] =
    {
        .categoryName = LANGUAGE_STRING("BIVALVE", "BIVALVE", "BIVALVE", "BIVALVO", "MUSCHEL"),
        .height = 3,
        .weight = 40,
        .descriptionPage1 = sShellderPokedexText_Page1,
        .descriptionPage2 = sShellderPokedexText_Page2,
        .pokemonScale = 675,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLOYSTER] =
    {
        .categoryName = LANGUAGE_STRING("BIVALVE", "BIVALVE", "BIVALVE", "BIVALVO", "MUSCHEL"),
        .height = 15,
        .weight = 1325,
        .descriptionPage1 = sCloysterPokedexText_Page1,
        .descriptionPage2 = sCloysterPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 269,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_GASTLY] =
    {
        .categoryName = LANGUAGE_STRING("GAS", "GAZ", "GAS", "GAS", "GAS"),
        .height = 13,
        .weight = 1,
        .descriptionPage1 = sGastlyPokedexText_Page1,
        .descriptionPage2 = sGastlyPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HAUNTER] =
    {
        .categoryName = LANGUAGE_STRING("GAS", "GAZ", "GAS", "GAS", "GAS"),
        .height = 16,
        .weight = 1,
        .descriptionPage1 = sHaunterPokedexText_Page1,
        .descriptionPage2 = sHaunterPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_GENGAR] =
    {
        .categoryName = LANGUAGE_STRING("SHADOW", "OMBRE", "OMBRA", "SOMBRA", "SCHATTEN"),
        .height = 15,
        .weight = 405,
        .descriptionPage1 = sGengarPokedexText_Page1,
        .descriptionPage2 = sGengarPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 302,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_ONIX] =
    {
        .categoryName = LANGUAGE_STRING("ROCK SNAKE", "SERPENROC", "SERPESASSO", "SERP. ROCA", "FELSNATTER"),
        .height = 88,
        .weight = 2100,
        .descriptionPage1 = sOnixPokedexText_Page1,
        .descriptionPage2 = sOnixPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 515,
        .trainerOffset = 14,
    },

    [NATIONAL_DEX_DROWZEE] =
    {
        .categoryName = LANGUAGE_STRING("HYPNOSIS", "HYPNOSE", "IPNOSI", "HIPNOSIS", "HYPNOSE"),
        .height = 10,
        .weight = 324,
        .descriptionPage1 = sDrowzeePokedexText_Page1,
        .descriptionPage2 = sDrowzeePokedexText_Page2,
        .pokemonScale = 274,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HYPNO] =
    {
        .categoryName = LANGUAGE_STRING("HYPNOSIS", "HYPNOSE", "IPNOSI", "HIPNOSIS", "HYPNOSE"),
        .height = 16,
        .weight = 756,
        .descriptionPage1 = sHypnoPokedexText_Page1,
        .descriptionPage2 = sHypnoPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KRABBY] =
    {
        .categoryName = LANGUAGE_STRING("RIVER CRAB", "DOUX CRABE", "GRANCHIO", "CANGREJO", "KRABBE"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = sKrabbyPokedexText_Page1,
        .descriptionPage2 = sKrabbyPokedexText_Page2,
        .pokemonScale = 469,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KINGLER] =
    {
        .categoryName = LANGUAGE_STRING("PINCER", "PINCE", "CHELA", "TENAZA", "KNEIFER"),
        .height = 13,
        .weight = 600,
        .descriptionPage1 = sKinglerPokedexText_Page1,
        .descriptionPage2 = sKinglerPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VOLTORB] =
    {
        .categoryName = LANGUAGE_STRING("BALL", "BALLE", "BALL", "BOLA", "BALL"),
        .height = 5,
        .weight = 104,
        .descriptionPage1 = sVoltorbPokedexText_Page1,
        .descriptionPage2 = sVoltorbPokedexText_Page2,
        .pokemonScale = 364,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ELECTRODE] =
    {
        .categoryName = LANGUAGE_STRING("BALL", "BALLE", "BALL", "BOLA", "BALL"),
        .height = 12,
        .weight = 666,
        .descriptionPage1 = sElectrodePokedexText_Page1,
        .descriptionPage2 = sElectrodePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EXEGGCUTE] =
    {
        .categoryName = LANGUAGE_STRING("EGG", "OEUF", "UOVO", "HUEVO", "EI"),
        .height = 4,
        .weight = 25,
        .descriptionPage1 = sExeggcutePokedexText_Page1,
        .descriptionPage2 = sExeggcutePokedexText_Page2,
        .pokemonScale = 489,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EXEGGUTOR] =
    {
        .categoryName = LANGUAGE_STRING("COCONUT", "FRUITPALME", "NOCECOCCO", "COCO", "PALMFRUCHT"),
        .height = 20,
        .weight = 1200,
        .descriptionPage1 = sExeggutorPokedexText_Page1,
        .descriptionPage2 = sExeggutorPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },

    [NATIONAL_DEX_CUBONE] =
    {
        .categoryName = LANGUAGE_STRING("LONELY", "SOLITAIRE", "SOLITARIO", "SOLITARIO", "EINSAM"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = sCubonePokedexText_Page1,
        .descriptionPage2 = sCubonePokedexText_Page2,
        .pokemonScale = 545,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAROWAK] =
    {
        .categoryName = LANGUAGE_STRING("BONE KEEPER", "GARD'OS", "GUARDAOSSI", "APILAHUESO", "KNOCHENFAN"),
        .height = 10,
        .weight = 450,
        .descriptionPage1 = sMarowakPokedexText_Page1,
        .descriptionPage2 = sMarowakPokedexText_Page2,
        .pokemonScale = 293,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HITMONLEE] =
    {
        .categoryName = LANGUAGE_STRING("KICKING", "LATTEUR", "TIRACALCI", "PATADA", "KICKER"),
        .height = 15,
        .weight = 498,
        .descriptionPage1 = sHitmonleePokedexText_Page1,
        .descriptionPage2 = sHitmonleePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 259,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_HITMONCHAN] =
    {
        .categoryName = LANGUAGE_STRING("PUNCHING", "PUNCHEUR", "TIRAPUGNI", "PUÑETAZO", "PUNCHER"),
        .height = 14,
        .weight = 502,
        .descriptionPage1 = sHitmonchanPokedexText_Page1,
        .descriptionPage2 = sHitmonchanPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 277,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_LICKITUNG] =
    {
        .categoryName = LANGUAGE_STRING("LICKING", "LECHEUR", "LINGUACCIA", "LAMETAZO", "SCHLECKER"),
        .height = 12,
        .weight = 655,
        .descriptionPage1 = sLickitungPokedexText_Page1,
        .descriptionPage2 = sLickitungPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KOFFING] =
    {
        .categoryName = LANGUAGE_STRING("POISON GAS", "GAZ MORTEL", "VELENUVOLA", "GAS VENENO", "GIFTWOLKE"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = sKoffingPokedexText_Page1,
        .descriptionPage2 = sKoffingPokedexText_Page2,
        .pokemonScale = 369,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WEEZING] =
    {
        .categoryName = LANGUAGE_STRING("POISON GAS", "GAZ MORTEL", "VELENUVOLA", "GAS VENENO", "GIFTWOLKE"),
        .height = 12,
        .weight = 95,
        .descriptionPage1 = sWeezingPokedexText_Page1,
        .descriptionPage2 = sWeezingPokedexText_Page2,
        .pokemonScale = 305,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RHYHORN] =
    {
        .categoryName = LANGUAGE_STRING("SPIKES", "PIQUANT", "PUNZONI", "CLAVOS", "STACHLER"),
        .height = 10,
        .weight = 1150,
        .descriptionPage1 = sRhyhornPokedexText_Page1,
        .descriptionPage2 = sRhyhornPokedexText_Page2,
        .pokemonScale = 267,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RHYDON] =
    {
        .categoryName = LANGUAGE_STRING("DRILL", "PERCEUR", "TRAPANO", "TALADRO", "BOHRER"),
        .height = 19,
        .weight = 1200,
        .descriptionPage1 = sRhydonPokedexText_Page1,
        .descriptionPage2 = sRhydonPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 299,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_CHANSEY] =
    {
        .categoryName = LANGUAGE_STRING("EGG", "OEUF", "UOVO", "HUEVO", "EI"),
        .height = 11,
        .weight = 346,
        .descriptionPage1 = sChanseyPokedexText_Page1,
        .descriptionPage2 = sChanseyPokedexText_Page2,
        .pokemonScale = 257,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TANGELA] =
    {
        .categoryName = LANGUAGE_STRING("VINE", "VIGNE", "LIANA", "ENREDADERA", "RANKE"),
        .height = 10,
        .weight = 350,
        .descriptionPage1 = sTangelaPokedexText_Page1,
        .descriptionPage2 = sTangelaPokedexText_Page2,
        .pokemonScale = 304,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KANGASKHAN] =
    {
        .categoryName = LANGUAGE_STRING("PARENT", "MATERNEL", "GENITORE", "PADRES", "MUTTERTIER"),
        .height = 22,
        .weight = 800,
        .descriptionPage1 = sKangaskhanPokedexText_Page1,
        .descriptionPage2 = sKangaskhanPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },

    [NATIONAL_DEX_HORSEA] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 4,
        .weight = 80,
        .descriptionPage1 = sHorseaPokedexText_Page1,
        .descriptionPage2 = sHorseaPokedexText_Page2,
        .pokemonScale = 399,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEADRA] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 12,
        .weight = 250,
        .descriptionPage1 = sSeadraPokedexText_Page1,
        .descriptionPage2 = sSeadraPokedexText_Page2,
        .pokemonScale = 299,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOLDEEN] =
    {
        .categoryName = LANGUAGE_STRING("GOLDFISH", "POISSON", "PESCEROSSO", "PEZ COLOR", "GOLDFISCH"),
        .height = 6,
        .weight = 150,
        .descriptionPage1 = sGoldeenPokedexText_Page1,
        .descriptionPage2 = sGoldeenPokedexText_Page2,
        .pokemonScale = 379,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEAKING] =
    {
        .categoryName = LANGUAGE_STRING("GOLDFISH", "POISSON", "PESCEROSSO", "PEZ COLOR", "GOLDFISCH"),
        .height = 13,
        .weight = 390,
        .descriptionPage1 = sSeakingPokedexText_Page1,
        .descriptionPage2 = sSeakingPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STARYU] =
    {
        .categoryName = LANGUAGE_STRING("STAR SHAPE", "ETOILE", "STELLA", "ESTRELLADA", "STERNFORM"),
        .height = 8,
        .weight = 345,
        .descriptionPage1 = sStaryuPokedexText_Page1,
        .descriptionPage2 = sStaryuPokedexText_Page2,
        .pokemonScale = 326,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STARMIE] =
    {
        .categoryName = LANGUAGE_STRING("MYSTERIOUS", "MYSTERIEUX", "MISTERIOSO", "MISTERIOSO", "MYSTERIÖS"),
        .height = 11,
        .weight = 800,
        .descriptionPage1 = sStarmiePokedexText_Page1,
        .descriptionPage2 = sStarmiePokedexText_Page2,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MR_MIME] =
    {
        .categoryName = LANGUAGE_STRING("BARRIER", "BLOQUEUR", "BARRIERA", "BARRERA", "SPERRE"),
        .height = 13,
        .weight = 545,
        .descriptionPage1 = sMrMimePokedexText_Page1,
        .descriptionPage2 = sMrMimePokedexText_Page2,
        .pokemonScale = 258,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SCYTHER] =
    {
        .categoryName = LANGUAGE_STRING("MANTIS", "MANTE", "MANTIDE", "MANTIS", "MANTIS"),
        .height = 15,
        .weight = 560,
        .descriptionPage1 = sScytherPokedexText_Page1,
        .descriptionPage2 = sScytherPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_JYNX] =
    {
        .categoryName = LANGUAGE_STRING("HUMAN SHAPE", "HUMANOIDE", "UMANOIDE", "F. HUMANA", "HUMANOTYP"),
        .height = 14,
        .weight = 406,
        .descriptionPage1 = sJynxPokedexText_Page1,
        .descriptionPage2 = sJynxPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 300,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_ELECTABUZZ] =
    {
        .categoryName = LANGUAGE_STRING("ELECTRIC", "ELECTRIQUE", "ELETTRICO", "ELÉCTRICO", "ELEKTRO"),
        .height = 11,
        .weight = 300,
        .descriptionPage1 = sElectabuzzPokedexText_Page1,
        .descriptionPage2 = sElectabuzzPokedexText_Page2,
        .pokemonScale = 351,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGMAR] =
    {
        .categoryName = LANGUAGE_STRING("SPITFIRE", "CRACHE-FEU", "SPUTAFUOCO", "ESCUPFUEGO", "BRENNER"),
        .height = 13,
        .weight = 445,
        .descriptionPage1 = sMagmarPokedexText_Page1,
        .descriptionPage2 = sMagmarPokedexText_Page2,
        .pokemonScale = 277,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PINSIR] =
    {
        .categoryName = LANGUAGE_STRING("STAG BEETLE", "SCARABEE", "CERVOLANTE", "ESCARABAJO", "KNEIFKÄFER"),
        .height = 15,
        .weight = 550,
        .descriptionPage1 = sPinsirPokedexText_Page1,
        .descriptionPage2 = sPinsirPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TAUROS] =
    {
        .categoryName = LANGUAGE_STRING("WILD BULL", "BUFFLE", "TOROBRADO", "TORO BRAVO", "WILDBULLE"),
        .height = 14,
        .weight = 884,
        .descriptionPage1 = sTaurosPokedexText_Page1,
        .descriptionPage2 = sTaurosPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGIKARP] =
    {
        .categoryName = LANGUAGE_STRING("FISH", "POISSON", "PESCE", "PEZ", "FISCH"),
        .height = 9,
        .weight = 100,
        .descriptionPage1 = sMagikarpPokedexText_Page1,
        .descriptionPage2 = sMagikarpPokedexText_Page2,
        .pokemonScale = 310,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GYARADOS] =
    {
        .categoryName = LANGUAGE_STRING("ATROCIOUS", "TERRIFIANT", "ATROCE", "ATROCIDAD", "GRAUSAM"),
        .height = 65,
        .weight = 2350,
        .descriptionPage1 = sGyaradosPokedexText_Page1,
        .descriptionPage2 = sGyaradosPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 481,
        .trainerOffset = 13,
    },

    [NATIONAL_DEX_LAPRAS] =
    {
        .categoryName = LANGUAGE_STRING("TRANSPORT", "TRANSPORT", "TRASPORTO", "TRANSPORTE", "TRANSPORT"),
        .height = 25,
        .weight = 2200,
        .descriptionPage1 = sLaprasPokedexText_Page1,
        .descriptionPage2 = sLaprasPokedexText_Page2,
        .pokemonScale = 257,
        .pokemonOffset = 10,
        .trainerScale = 423,
        .trainerOffset = 8,
    },

    [NATIONAL_DEX_DITTO] =
    {
        .categoryName = LANGUAGE_STRING("TRANSFORM", "MORPHING", "MUTANTE", "TRANSFORM.", "TRANSFORM"),
        .height = 3,
        .weight = 40,
        .descriptionPage1 = sDittoPokedexText_Page1,
        .descriptionPage2 = sDittoPokedexText_Page2,
        .pokemonScale = 633,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EEVEE] =
    {
        .categoryName = LANGUAGE_STRING("EVOLUTION", "EVOLUTIF", "EVOLUZIONE", "EVOLUCIÓN", "EVOLUTION"),
        .height = 3,
        .weight = 65,
        .descriptionPage1 = sEeveePokedexText_Page1,
        .descriptionPage2 = sEeveePokedexText_Page2,
        .pokemonScale = 476,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VAPOREON] =
    {
        .categoryName = LANGUAGE_STRING("BUBBLE JET", "BULLEUR", "BOLLAJET", "BURBUJA", "BLUBBLASE"),
        .height = 10,
        .weight = 290,
        .descriptionPage1 = sVaporeonPokedexText_Page1,
        .descriptionPage2 = sVaporeonPokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_JOLTEON] =
    {
        .categoryName = LANGUAGE_STRING("LIGHTNING", "ORAGE", "LUMINOSO", "RELÁMPAGO", "BLITZ"),
        .height = 8,
        .weight = 245,
        .descriptionPage1 = sJolteonPokedexText_Page1,
        .descriptionPage2 = sJolteonPokedexText_Page2,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FLAREON] =
    {
        .categoryName = LANGUAGE_STRING("FLAME", "FLAMME", "FIAMMA", "LLAMA", "FEUER"),
        .height = 9,
        .weight = 250,
        .descriptionPage1 = sFlareonPokedexText_Page1,
        .descriptionPage2 = sFlareonPokedexText_Page2,
        .pokemonScale = 306,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PORYGON] =
    {
        .categoryName = LANGUAGE_STRING("VIRTUAL", "VIRTUEL", "VIRTUALE", "VIRTUAL", "VIRTUELL"),
        .height = 8,
        .weight = 365,
        .descriptionPage1 = sPorygonPokedexText_Page1,
        .descriptionPage2 = sPorygonPokedexText_Page2,
        .pokemonScale = 328,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_OMANYTE] =
    {
        .categoryName = LANGUAGE_STRING("SPIRAL", "SPIRALE", "SPIRALE", "ESPIRAL", "SPIRALE"),
        .height = 4,
        .weight = 75,
        .descriptionPage1 = sOmanytePokedexText_Page1,
        .descriptionPage2 = sOmanytePokedexText_Page2,
        .pokemonScale = 521,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_OMASTAR] =
    {
        .categoryName = LANGUAGE_STRING("SPIRAL", "SPIRALE", "SPIRALE", "ESPIRAL", "SPIRALE"),
        .height = 10,
        .weight = 350,
        .descriptionPage1 = sOmastarPokedexText_Page1,
        .descriptionPage2 = sOmastarPokedexText_Page2,
        .pokemonScale = 307,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KABUTO] =
    {
        .categoryName = LANGUAGE_STRING("SHELLFISH", "CARAPACE", "CROSTACEO", "MARISCO", "PANZERTIER"),
        .height = 5,
        .weight = 115,
        .descriptionPage1 = sKabutoPokedexText_Page1,
        .descriptionPage2 = sKabutoPokedexText_Page2,
        .pokemonScale = 454,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KABUTOPS] =
    {
        .categoryName = LANGUAGE_STRING("SHELLFISH", "CARAPACE", "CROSTACEO", "MARISCO", "PANZERTIER"),
        .height = 13,
        .weight = 405,
        .descriptionPage1 = sKabutopsPokedexText_Page1,
        .descriptionPage2 = sKabutopsPokedexText_Page2,
        .pokemonScale = 271,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AERODACTYL] =
    {
        .categoryName = LANGUAGE_STRING("FOSSIL", "FOSSILE", "FOSSILE", "FÓSIL", "FOSSIL"),
        .height = 18,
        .weight = 590,
        .descriptionPage1 = sAerodactylPokedexText_Page1,
        .descriptionPage2 = sAerodactylPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 302,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_SNORLAX] =
    {
        .categoryName = LANGUAGE_STRING("SLEEPING", "PIONCEUR", "SONNO", "DORMIR", "TAGTRÄUMER"),
        .height = 21,
        .weight = 4600,
        .descriptionPage1 = sSnorlaxPokedexText_Page1,
        .descriptionPage2 = sSnorlaxPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 423,
        .trainerOffset = 11,
    },

    [NATIONAL_DEX_ARTICUNO] =
    {
        .categoryName = LANGUAGE_STRING("FREEZE", "GLACIAIRE", "GELO", "CONGELAR", "EIS"),
        .height = 17,
        .weight = 554,
        .descriptionPage1 = sArticunoPokedexText_Page1,
        .descriptionPage2 = sArticunoPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_ZAPDOS] =
    {
        .categoryName = LANGUAGE_STRING("ELECTRIC", "ELECTRIQUE", "ELETTRICO", "ELÉCTRICO", "ELEKTRO"),
        .height = 16,
        .weight = 526,
        .descriptionPage1 = sZapdosPokedexText_Page1,
        .descriptionPage2 = sZapdosPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 318,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_MOLTRES] =
    {
        .categoryName = LANGUAGE_STRING("FLAME", "FLAMME", "FIAMMA", "LLAMA", "FLAMME"),
        .height = 20,
        .weight = 600,
        .descriptionPage1 = sMoltresPokedexText_Page1,
        .descriptionPage2 = sMoltresPokedexText_Page2,
        .pokemonScale = 270,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },

    [NATIONAL_DEX_DRATINI] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 18,
        .weight = 33,
        .descriptionPage1 = sDratiniPokedexText_Page1,
        .descriptionPage2 = sDratiniPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 8,
        .trainerScale = 386,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_DRAGONAIR] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 40,
        .weight = 165,
        .descriptionPage1 = sDragonairPokedexText_Page1,
        .descriptionPage2 = sDragonairPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 411,
        .trainerOffset = 5,
    },

    [NATIONAL_DEX_DRAGONITE] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 22,
        .weight = 2100,
        .descriptionPage1 = sDragonitePokedexText_Page1,
        .descriptionPage2 = sDragonitePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MEWTWO] =
    {
        .categoryName = LANGUAGE_STRING("GENETIC", "GENETIQUE", "GENETICO", "GENÉTICO", "GENMUTANT"),
        .height = 20,
        .weight = 1220,
        .descriptionPage1 = sMewtwoPokedexText_Page1,
        .descriptionPage2 = sMewtwoPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MEW] =
    {
        .categoryName = LANGUAGE_STRING("NEW SPECIES", "NOUVEAU", "NOVASPECIE", "N. ESPECIE", "NEUE ART"),
        .height = 4,
        .weight = 40,
        .descriptionPage1 = sMewPokedexText_Page1,
        .descriptionPage2 = sMewPokedexText_Page2,
        .pokemonScale = 457,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CHIKORITA] =
    {
        .categoryName = LANGUAGE_STRING("LEAF", "FEUILLE", "FOGLIA", "HOJA", "LAUB"),
        .height = 9,
        .weight = 64,
        .descriptionPage1 = sChikoritaPokedexText_Page1,
        .descriptionPage2 = sChikoritaPokedexText_Page2,
        .pokemonScale = 512,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BAYLEEF] =
    {
        .categoryName = LANGUAGE_STRING("LEAF", "FEUILLE", "FOGLIA", "HOJA", "LAUB"),
        .height = 12,
        .weight = 158,
        .descriptionPage1 = sBayleefPokedexText_Page1,
        .descriptionPage2 = sBayleefPokedexText_Page2,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MEGANIUM] =
    {
        .categoryName = LANGUAGE_STRING("HERB", "HERBE", "ERBE", "HIERBA", "KRÄUTER"),
        .height = 18,
        .weight = 1005,
        .descriptionPage1 = sMeganiumPokedexText_Page1,
        .descriptionPage2 = sMeganiumPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 277,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_CYNDAQUIL] =
    {
        .categoryName = LANGUAGE_STRING("FIRE MOUSE", "SOURIS FEU", "FUOCOTOPO", "RATÓNFUEGO", "FEUERMAUS"),
        .height = 5,
        .weight = 79,
        .descriptionPage1 = sCyndaquilPokedexText_Page1,
        .descriptionPage2 = sCyndaquilPokedexText_Page2,
        .pokemonScale = 539,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_QUILAVA] =
    {
        .categoryName = LANGUAGE_STRING("VOLCANO", "VOLCAN", "VULCANO", "VOLCÁN", "VULKAN"),
        .height = 9,
        .weight = 190,
        .descriptionPage1 = sQuilavaPokedexText_Page1,
        .descriptionPage2 = sQuilavaPokedexText_Page2,
        .pokemonScale = 329,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TYPHLOSION] =
    {
        .categoryName = LANGUAGE_STRING("VOLCANO", "VOLCAN", "VULCANO", "VOLCÁN", "VULKAN"),
        .height = 17,
        .weight = 795,
        .descriptionPage1 = sTyphlosionPokedexText_Page1,
        .descriptionPage2 = sTyphlosionPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_TOTODILE] =
    {
        .categoryName = LANGUAGE_STRING("BIG JAW", "MACHOIRE", "MASCELLONE", "FAUCES", "GROSSMAUL"),
        .height = 6,
        .weight = 95,
        .descriptionPage1 = sTotodilePokedexText_Page1,
        .descriptionPage2 = sTotodilePokedexText_Page2,
        .pokemonScale = 487,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CROCONAW] =
    {
        .categoryName = LANGUAGE_STRING("BIG JAW", "MACHOIRE", "MASCELLONE", "FAUCES", "GROSSMAUL"),
        .height = 11,
        .weight = 250,
        .descriptionPage1 = sCroconawPokedexText_Page1,
        .descriptionPage2 = sCroconawPokedexText_Page2,
        .pokemonScale = 378,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FERALIGATR] =
    {
        .categoryName = LANGUAGE_STRING("BIG JAW", "MACHOIRE", "MASCELLONE", "FAUCES", "GROSSMAUL"),
        .height = 23,
        .weight = 888,
        .descriptionPage1 = sFeraligatrPokedexText_Page1,
        .descriptionPage2 = sFeraligatrPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_SENTRET] =
    {
        .categoryName = LANGUAGE_STRING("SCOUT", "ESPION", "ESPLORANTE", "EXPLORADOR", "SPÄHER"),
        .height = 8,
        .weight = 60,
        .descriptionPage1 = sSentretPokedexText_Page1,
        .descriptionPage2 = sSentretPokedexText_Page2,
        .pokemonScale = 439,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FURRET] =
    {
        .categoryName = LANGUAGE_STRING("LONG BODY", "ALLONGE", "LUNGOCORPO", "ALARGADO", "LANGLEIB"),
        .height = 18,
        .weight = 325,
        .descriptionPage1 = sFurretPokedexText_Page1,
        .descriptionPage2 = sFurretPokedexText_Page2,
        .pokemonScale = 346,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HOOTHOOT] =
    {
        .categoryName = LANGUAGE_STRING("OWL", "HIBOU", "GUFO", "BÚHO", "EULE"),
        .height = 7,
        .weight = 212,
        .descriptionPage1 = sHoothootPokedexText_Page1,
        .descriptionPage2 = sHoothootPokedexText_Page2,
        .pokemonScale = 380,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NOCTOWL] =
    {
        .categoryName = LANGUAGE_STRING("OWL", "HIBOU", "GUFO", "BÚHO", "EULE"),
        .height = 16,
        .weight = 408,
        .descriptionPage1 = sNoctowlPokedexText_Page1,
        .descriptionPage2 = sNoctowlPokedexText_Page2,
        .pokemonScale = 278,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LEDYBA] =
    {
        .categoryName = LANGUAGE_STRING("FIVE STAR", "5 ETOILES", "PENTASTRA", "5ESTRELLAS", "FÜNF-PUNKT"),
        .height = 10,
        .weight = 108,
        .descriptionPage1 = sLedybaPokedexText_Page1,
        .descriptionPage2 = sLedybaPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LEDIAN] =
    {
        .categoryName = LANGUAGE_STRING("FIVE STAR", "5 ETOILES", "PENTASTRA", "5ESTRELLAS", "FÜNF-PUNKT"),
        .height = 14,
        .weight = 356,
        .descriptionPage1 = sLedianPokedexText_Page1,
        .descriptionPage2 = sLedianPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPINARAK] =
    {
        .categoryName = LANGUAGE_STRING("STRING SPIT", "CRACHE FIL", "TELA", "ESCUPESOGA", "FADENWURF"),
        .height = 5,
        .weight = 85,
        .descriptionPage1 = sSpinarakPokedexText_Page1,
        .descriptionPage2 = sSpinarakPokedexText_Page2,
        .pokemonScale = 414,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARIADOS] =
    {
        .categoryName = LANGUAGE_STRING("LONG LEG", "LONG-PATTE", "LUNGAZAMPA", "PATA LARGA", "LANGBEIN"),
        .height = 11,
        .weight = 335,
        .descriptionPage1 = sAriadosPokedexText_Page1,
        .descriptionPage2 = sAriadosPokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CROBAT] =
    {
        .categoryName = LANGUAGE_STRING("BAT", "CHOVSOURIS", "PIPISTREL.", "MURCIÉLAGO", "FLEDERMAUS"),
        .height = 18,
        .weight = 750,
        .descriptionPage1 = sCrobatPokedexText_Page1,
        .descriptionPage2 = sCrobatPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 281,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_CHINCHOU] =
    {
        .categoryName = LANGUAGE_STRING("ANGLER", "POISSON", "PESCATORE", "RAPE", "ANGLER"),
        .height = 5,
        .weight = 120,
        .descriptionPage1 = sChinchouPokedexText_Page1,
        .descriptionPage2 = sChinchouPokedexText_Page2,
        .pokemonScale = 424,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LANTURN] =
    {
        .categoryName = LANGUAGE_STRING("LIGHT", "LUMIERE", "LUCE", "LUZ", "LEUCHTE"),
        .height = 12,
        .weight = 225,
        .descriptionPage1 = sLanturnPokedexText_Page1,
        .descriptionPage2 = sLanturnPokedexText_Page2,
        .pokemonScale = 269,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PICHU] =
    {
        .categoryName = LANGUAGE_STRING("TINY MOUSE", "MINISOURIS", "TOPINO", "RATONCITO", "BABYMAUS"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = sPichuPokedexText_Page1,
        .descriptionPage2 = sPichuPokedexText_Page2,
        .pokemonScale = 508,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLEFFA] =
    {
        .categoryName = LANGUAGE_STRING("STAR SHAPE", "ETOILE", "STELLA", "ESTRELLADA", "STERNFORM"),
        .height = 3,
        .weight = 30,
        .descriptionPage1 = sCleffaPokedexText_Page1,
        .descriptionPage2 = sCleffaPokedexText_Page2,
        .pokemonScale = 462,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_IGGLYBUFF] =
    {
        .categoryName = LANGUAGE_STRING("BALLOON", "BOUBOULE", "PALLONE", "GLOBO", "BALLON"),
        .height = 3,
        .weight = 10,
        .descriptionPage1 = sIgglybuffPokedexText_Page1,
        .descriptionPage2 = sIgglybuffPokedexText_Page2,
        .pokemonScale = 457,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TOGEPI] =
    {
        .categoryName = LANGUAGE_STRING("SPIKE BALL", "BALLE PIC", "PALLAPUNTE", "BOLACLAVOS", "ZACKENBALL"),
        .height = 3,
        .weight = 15,
        .descriptionPage1 = sTogepiPokedexText_Page1,
        .descriptionPage2 = sTogepiPokedexText_Page2,
        .pokemonScale = 507,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TOGETIC] =
    {
        .categoryName = LANGUAGE_STRING("HAPPINESS", "BONHEUR", "FELICITÀ", "FELICIDAD", "FREUDE"),
        .height = 6,
        .weight = 32,
        .descriptionPage1 = sTogeticPokedexText_Page1,
        .descriptionPage2 = sTogeticPokedexText_Page2,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NATU] =
    {
        .categoryName = LANGUAGE_STRING("TINY BIRD", "MINOISEAU", "UCCELLINO", "PAJARITO", "KLEINVOGEL"),
        .height = 2,
        .weight = 20,
        .descriptionPage1 = sNatuPokedexText_Page1,
        .descriptionPage2 = sNatuPokedexText_Page2,
        .pokemonScale = 610,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_XATU] =
    {
        .categoryName = LANGUAGE_STRING("MYSTIC", "MYSTIQUE", "MAGICO", "MÍSTICO", "MYSTIK"),
        .height = 15,
        .weight = 150,
        .descriptionPage1 = sXatuPokedexText_Page1,
        .descriptionPage2 = sXatuPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 318,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MAREEP] =
    {
        .categoryName = LANGUAGE_STRING("WOOL", "LAINE", "LANA", "LANA", "WOLLE"),
        .height = 6,
        .weight = 78,
        .descriptionPage1 = sMareepPokedexText_Page1,
        .descriptionPage2 = sMareepPokedexText_Page2,
        .pokemonScale = 379,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FLAAFFY] =
    {
        .categoryName = LANGUAGE_STRING("WOOL", "LAINE", "LANA", "LANA", "WOLLE"),
        .height = 8,
        .weight = 133,
        .descriptionPage1 = sFlaaffyPokedexText_Page1,
        .descriptionPage2 = sFlaaffyPokedexText_Page2,
        .pokemonScale = 372,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AMPHAROS] =
    {
        .categoryName = LANGUAGE_STRING("LIGHT", "LUMIERE", "LUCE", "LUZ", "LEUCHTE"),
        .height = 14,
        .weight = 615,
        .descriptionPage1 = sAmpharosPokedexText_Page1,
        .descriptionPage2 = sAmpharosPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BELLOSSOM] =
    {
        .categoryName = LANGUAGE_STRING("FLOWER", "FLEUR", "FIORE", "FLOR", "BLUME"),
        .height = 4,
        .weight = 58,
        .descriptionPage1 = sBellossomPokedexText_Page1,
        .descriptionPage2 = sBellossomPokedexText_Page2,
        .pokemonScale = 472,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MARILL] =
    {
        .categoryName = LANGUAGE_STRING("AQUA MOUSE", "AQUASOURIS", "ACQUATOPO", "RATÓN AGUA", "AQUAMAUS"),
        .height = 4,
        .weight = 85,
        .descriptionPage1 = sMarillPokedexText_Page1,
        .descriptionPage2 = sMarillPokedexText_Page2,
        .pokemonScale = 476,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AZUMARILL] =
    {
        .categoryName = LANGUAGE_STRING("AQUA RABBIT", "AQUALAPIN", "ACQUNIGLIO", "CONEJOAGUA", "AQUAHASE"),
        .height = 8,
        .weight = 285,
        .descriptionPage1 = sAzumarillPokedexText_Page1,
        .descriptionPage2 = sAzumarillPokedexText_Page2,
        .pokemonScale = 448,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SUDOWOODO] =
    {
        .categoryName = LANGUAGE_STRING("IMITATION", "IMITATION", "IMITAZIONE", "IMITACIÓN", "IMITATION"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = sSudowoodoPokedexText_Page1,
        .descriptionPage2 = sSudowoodoPokedexText_Page2,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POLITOED] =
    {
        .categoryName = LANGUAGE_STRING("FROG", "GRENOUILLE", "RANA", "RANA", "FROSCH"),
        .height = 11,
        .weight = 339,
        .descriptionPage1 = sPolitoedPokedexText_Page1,
        .descriptionPage2 = sPolitoedPokedexText_Page2,
        .pokemonScale = 289,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HOPPIP] =
    {
        .categoryName = LANGUAGE_STRING("COTTONWEED", "PISSENLIT", "GRAMIGNA", "ALGADÓN", "LÖWENZAHN"),
        .height = 4,
        .weight = 5,
        .descriptionPage1 = sHoppipPokedexText_Page1,
        .descriptionPage2 = sHoppipPokedexText_Page2,
        .pokemonScale = 562,
        .pokemonOffset = -7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SKIPLOOM] =
    {
        .categoryName = LANGUAGE_STRING("COTTONWEED", "PISSENLIT", "GRAMIGNA", "ALGADÓN", "LÖWENZAHN"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = sSkiploomPokedexText_Page1,
        .descriptionPage2 = sSkiploomPokedexText_Page2,
        .pokemonScale = 387,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_JUMPLUFF] =
    {
        .categoryName = LANGUAGE_STRING("COTTONWEED", "PISSENLIT", "GRAMIGNA", "ALGADÓN", "LÖWENZAHN"),
        .height = 8,
        .weight = 30,
        .descriptionPage1 = sJumpluffPokedexText_Page1,
        .descriptionPage2 = sJumpluffPokedexText_Page2,
        .pokemonScale = 418,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AIPOM] =
    {
        .categoryName = LANGUAGE_STRING("LONG TAIL", "LONGQUEUE", "LUNGACODA", "COLA LARGA", "LANGSCHWEIF"),
        .height = 8,
        .weight = 115,
        .descriptionPage1 = sAipomPokedexText_Page1,
        .descriptionPage2 = sAipomPokedexText_Page2,
        .pokemonScale = 363,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SUNKERN] =
    {
        .categoryName = LANGUAGE_STRING("SEED", "GRAINE", "SEME", "SEMILLA", "SAMEN"),
        .height = 3,
        .weight = 18,
        .descriptionPage1 = sSunkernPokedexText_Page1,
        .descriptionPage2 = sSunkernPokedexText_Page2,
        .pokemonScale = 541,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SUNFLORA] =
    {
        .categoryName = LANGUAGE_STRING("SUN", "SOLEIL", "SOLE", "SOL", "SONNE"),
        .height = 8,
        .weight = 85,
        .descriptionPage1 = sSunfloraPokedexText_Page1,
        .descriptionPage2 = sSunfloraPokedexText_Page2,
        .pokemonScale = 444,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_YANMA] =
    {
        .categoryName = LANGUAGE_STRING("CLEAR WING", "TRANSLAILE", "ALACHIARA", "ALA CLARA", "LIBELLE"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = sYanmaPokedexText_Page1,
        .descriptionPage2 = sYanmaPokedexText_Page2,
        .pokemonScale = 274,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WOOPER] =
    {
        .categoryName = LANGUAGE_STRING("WATER FISH", "POISSON", "ACQUAPESCE", "PEZ AGUA", "FISCH"),
        .height = 4,
        .weight = 85,
        .descriptionPage1 = sWooperPokedexText_Page1,
        .descriptionPage2 = sWooperPokedexText_Page2,
        .pokemonScale = 479,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_QUAGSIRE] =
    {
        .categoryName = LANGUAGE_STRING("WATER FISH", "POISSON", "ACQUAPESCE", "PEZ AGUA", "FISCH"),
        .height = 14,
        .weight = 750,
        .descriptionPage1 = sQuagsirePokedexText_Page1,
        .descriptionPage2 = sQuagsirePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ESPEON] =
    {
        .categoryName = LANGUAGE_STRING("SUN", "SOLEIL", "SOLE", "SOL", "SONNE"),
        .height = 9,
        .weight = 265,
        .descriptionPage1 = sEspeonPokedexText_Page1,
        .descriptionPage2 = sEspeonPokedexText_Page2,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_UMBREON] =
    {
        .categoryName = LANGUAGE_STRING("MOONLIGHT", "LUNE", "LUCELUNARE", "LUZ LUNAR", "MONDSCHEIN"),
        .height = 10,
        .weight = 270,
        .descriptionPage1 = sUmbreonPokedexText_Page1,
        .descriptionPage2 = sUmbreonPokedexText_Page2,
        .pokemonScale = 317,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MURKROW] =
    {
        .categoryName = LANGUAGE_STRING("DARKNESS", "OBSCURITE", "OSCURITÀ", "OSCURIDAD", "FINSTERNIS"),
        .height = 5,
        .weight = 21,
        .descriptionPage1 = sMurkrowPokedexText_Page1,
        .descriptionPage2 = sMurkrowPokedexText_Page2,
        .pokemonScale = 401,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_SLOWKING] =
    {
        .categoryName = LANGUAGE_STRING("ROYAL", "ROYAL", "REALE", "REGIO", "MONARCH"),
        .height = 20,
        .weight = 795,
        .descriptionPage1 = sSlowkingPokedexText_Page1,
        .descriptionPage2 = sSlowkingPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },

    [NATIONAL_DEX_MISDREAVUS] =
    {
        .categoryName = LANGUAGE_STRING("SCREECH", "STRIDENT", "STRIDO", "CHIRRIDO", "KREISCHER"),
        .height = 7,
        .weight = 10,
        .descriptionPage1 = sMisdreavusPokedexText_Page1,
        .descriptionPage2 = sMisdreavusPokedexText_Page2,
        .pokemonScale = 407,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_UNOWN] =
    {
        .categoryName = LANGUAGE_STRING("SYMBOL", "SYMBOLIQUE", "SIMBOLO", "SÍMBOLO", "SYMBOL"),
        .height = 5,
        .weight = 50,
        .descriptionPage1 = sUnownPokedexText_Page1,
        .descriptionPage2 = sUnownPokedexText_Page2,
        .pokemonScale = 411,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WOBBUFFET] =
    {
        .categoryName = LANGUAGE_STRING("PATIENT", "PATIENT", "PAZIENZA", "PACIENTE", "GEDULD"),
        .height = 13,
        .weight = 285,
        .descriptionPage1 = sWobbuffetPokedexText_Page1,
        .descriptionPage2 = sWobbuffetPokedexText_Page2,
        .pokemonScale = 274,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GIRAFARIG] =
    {
        .categoryName = LANGUAGE_STRING("LONG NECK", "LONG-COU", "LUNGOCOLLO", "GRANCUELLO", "LANGHALS"),
        .height = 15,
        .weight = 415,
        .descriptionPage1 = sGirafarigPokedexText_Page1,
        .descriptionPage2 = sGirafarigPokedexText_Page2,
        .pokemonScale = 281,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PINECO] =
    {
        .categoryName = LANGUAGE_STRING("BAGWORM", "VER CACHE", "LARVA", "LARVA", "BEUTELWURM"),
        .height = 6,
        .weight = 72,
        .descriptionPage1 = sPinecoPokedexText_Page1,
        .descriptionPage2 = sPinecoPokedexText_Page2,
        .pokemonScale = 445,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FORRETRESS] =
    {
        .categoryName = LANGUAGE_STRING("BAGWORM", "VER CACHE", "LARVA", "LARVA", "BEUTELWURM"),
        .height = 12,
        .weight = 1258,
        .descriptionPage1 = sForretressPokedexText_Page1,
        .descriptionPage2 = sForretressPokedexText_Page2,
        .pokemonScale = 293,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUNSPARCE] =
    {
        .categoryName = LANGUAGE_STRING("LAND SNAKE", "SERPENT", "TERRASERPE", "SERPTIERRA", "SCHLANGE"),
        .height = 15,
        .weight = 140,
        .descriptionPage1 = sDunsparcePokedexText_Page1,
        .descriptionPage2 = sDunsparcePokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GLIGAR] =
    {
        .categoryName = LANGUAGE_STRING("FLYSCORPION", "SCORPIVOL", "ALISCORPIO", "ESCORPIALA", "FLUGSKORPI"),
        .height = 11,
        .weight = 648,
        .descriptionPage1 = sGligarPokedexText_Page1,
        .descriptionPage2 = sGligarPokedexText_Page2,
        .pokemonScale = 350,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STEELIX] =
    {
        .categoryName = LANGUAGE_STRING("IRON SNAKE", "SERPENFER", "FERROSERPE", "SERPFÉRREA", "STAHLBOA"),
        .height = 92,
        .weight = 4000,
        .descriptionPage1 = sSteelixPokedexText_Page1,
        .descriptionPage2 = sSteelixPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 516,
        .trainerOffset = 13,
    },

    [NATIONAL_DEX_SNUBBULL] =
    {
        .categoryName = LANGUAGE_STRING("FAIRY", "FEE", "FATA", "HADA", "FEE"),
        .height = 6,
        .weight = 78,
        .descriptionPage1 = sSnubbullPokedexText_Page1,
        .descriptionPage2 = sSnubbullPokedexText_Page2,
        .pokemonScale = 465,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRANBULL] =
    {
        .categoryName = LANGUAGE_STRING("FAIRY", "FEE", "FATA", "HADA", "FEE"),
        .height = 14,
        .weight = 487,
        .descriptionPage1 = sGranbullPokedexText_Page1,
        .descriptionPage2 = sGranbullPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_QWILFISH] =
    {
        .categoryName = LANGUAGE_STRING("BALLOON", "BOUBOULE", "PALLONE", "GLOBO", "BALLON"),
        .height = 5,
        .weight = 39,
        .descriptionPage1 = sQwilfishPokedexText_Page1,
        .descriptionPage2 = sQwilfishPokedexText_Page2,
        .pokemonScale = 430,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SCIZOR] =
    {
        .categoryName = LANGUAGE_STRING("PINCER", "PINCE", "CHELA", "TENAZA", "KNEIFER"),
        .height = 18,
        .weight = 1180,
        .descriptionPage1 = sScizorPokedexText_Page1,
        .descriptionPage2 = sScizorPokedexText_Page2,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHUCKLE] =
    {
        .categoryName = LANGUAGE_STRING("MOLD", "POURRI", "MUFFA", "MOHO", "SCHIMMEL"),
        .height = 6,
        .weight = 205,
        .descriptionPage1 = sShucklePokedexText_Page1,
        .descriptionPage2 = sShucklePokedexText_Page2,
        .pokemonScale = 485,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HERACROSS] =
    {
        .categoryName = LANGUAGE_STRING("SINGLE HORN", "UNICORNE", "MONOCORNO", "UNICORNIO", "EINZELHORN"),
        .height = 15,
        .weight = 540,
        .descriptionPage1 = sHeracrossPokedexText_Page1,
        .descriptionPage2 = sHeracrossPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SNEASEL] =
    {
        .categoryName = LANGUAGE_STRING("SHARP CLAW", "GRIFACEREE", "LAMARTIGLI", "GARRA FILO", "STICHKLAUE"),
        .height = 9,
        .weight = 280,
        .descriptionPage1 = sSneaselPokedexText_Page1,
        .descriptionPage2 = sSneaselPokedexText_Page2,
        .pokemonScale = 413,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TEDDIURSA] =
    {
        .categoryName = LANGUAGE_STRING("LITTLE BEAR", "MINI OURS", "ORSETTO", "OSITO", "KLEINBÄR"),
        .height = 6,
        .weight = 88,
        .descriptionPage1 = sTeddiursaPokedexText_Page1,
        .descriptionPage2 = sTeddiursaPokedexText_Page2,
        .pokemonScale = 455,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_URSARING] =
    {
        .categoryName = LANGUAGE_STRING("HIBERNATOR", "HIBERNANT", "LETARGO", "HIBERNANTE", "SCHLÄFER"),
        .height = 18,
        .weight = 1258,
        .descriptionPage1 = sUrsaringPokedexText_Page1,
        .descriptionPage2 = sUrsaringPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLUGMA] =
    {
        .categoryName = LANGUAGE_STRING("LAVA", "LAVE", "LAVA", "LAVA", "LAVA"),
        .height = 7,
        .weight = 350,
        .descriptionPage1 = sSlugmaPokedexText_Page1,
        .descriptionPage2 = sSlugmaPokedexText_Page2,
        .pokemonScale = 329,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGCARGO] =
    {
        .categoryName = LANGUAGE_STRING("LAVA", "LAVE", "LAVA", "LAVA", "LAVA"),
        .height = 8,
        .weight = 550,
        .descriptionPage1 = sMagcargoPokedexText_Page1,
        .descriptionPage2 = sMagcargoPokedexText_Page2,
        .pokemonScale = 332,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWINUB] =
    {
        .categoryName = LANGUAGE_STRING("PIG", "COCHON", "MAIALE", "CERDO", "FERKEL"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = sSwinubPokedexText_Page1,
        .descriptionPage2 = sSwinubPokedexText_Page2,
        .pokemonScale = 324,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PILOSWINE] =
    {
        .categoryName = LANGUAGE_STRING("SWINE", "PORC", "SUINO", "PUERCO", "SCHWEIN"),
        .height = 11,
        .weight = 558,
        .descriptionPage1 = sPiloswinePokedexText_Page1,
        .descriptionPage2 = sPiloswinePokedexText_Page2,
        .pokemonScale = 306,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CORSOLA] =
    {
        .categoryName = LANGUAGE_STRING("CORAL", "CORAIL", "CORALLO", "CORAL", "KORALLE"),
        .height = 6,
        .weight = 50,
        .descriptionPage1 = sCorsolaPokedexText_Page1,
        .descriptionPage2 = sCorsolaPokedexText_Page2,
        .pokemonScale = 410,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_REMORAID] =
    {
        .categoryName = LANGUAGE_STRING("JET", "JET", "JET", "REACTOR", "HOCHDRUCK"),
        .height = 6,
        .weight = 120,
        .descriptionPage1 = sRemoraidPokedexText_Page1,
        .descriptionPage2 = sRemoraidPokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_OCTILLERY] =
    {
        .categoryName = LANGUAGE_STRING("JET", "JET", "JET", "REACTOR", "HOCHDRUCK"),
        .height = 9,
        .weight = 285,
        .descriptionPage1 = sOctilleryPokedexText_Page1,
        .descriptionPage2 = sOctilleryPokedexText_Page2,
        .pokemonScale = 296,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DELIBIRD] =
    {
        .categoryName = LANGUAGE_STRING("DELIVERY", "LIVRAISON", "CONSEGNA", "REPARTO", "LIEFERANT"),
        .height = 9,
        .weight = 160,
        .descriptionPage1 = sDelibirdPokedexText_Page1,
        .descriptionPage2 = sDelibirdPokedexText_Page2,
        .pokemonScale = 293,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MANTINE] =
    {
        .categoryName = LANGUAGE_STRING("KITE", "CERVOLANT", "AQUILONE", "MILANO", "FLUGROCHEN"),
        .height = 21,
        .weight = 2200,
        .descriptionPage1 = sMantinePokedexText_Page1,
        .descriptionPage2 = sMantinePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_SKARMORY] =
    {
        .categoryName = LANGUAGE_STRING("ARMOR BIRD", "ARMOISEAU", "ARMUCCELLO", "CORAZA AVE", "FLUGSTAHL"),
        .height = 17,
        .weight = 505,
        .descriptionPage1 = sSkarmoryPokedexText_Page1,
        .descriptionPage2 = sSkarmoryPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 271,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_HOUNDOUR] =
    {
        .categoryName = LANGUAGE_STRING("DARK", "SOMBRE", "BUIO", "SINIESTRO", "HADES"),
        .height = 6,
        .weight = 108,
        .descriptionPage1 = sHoundourPokedexText_Page1,
        .descriptionPage2 = sHoundourPokedexText_Page2,
        .pokemonScale = 393,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HOUNDOOM] =
    {
        .categoryName = LANGUAGE_STRING("DARK", "SOMBRE", "BUIO", "SINIESTRO", "HADES"),
        .height = 14,
        .weight = 350,
        .descriptionPage1 = sHoundoomPokedexText_Page1,
        .descriptionPage2 = sHoundoomPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KINGDRA] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 18,
        .weight = 1520,
        .descriptionPage1 = sKingdraPokedexText_Page1,
        .descriptionPage2 = sKingdraPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 287,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PHANPY] =
    {
        .categoryName = LANGUAGE_STRING("LONG NOSE", "LONG-NEZ", "NASONE", "NARIZOTAS", "LANGRÜSSEL"),
        .height = 5,
        .weight = 335,
        .descriptionPage1 = sPhanpyPokedexText_Page1,
        .descriptionPage2 = sPhanpyPokedexText_Page2,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DONPHAN] =
    {
        .categoryName = LANGUAGE_STRING("ARMOR", "ARMURE", "ARMATURA", "CORAZA", "PANZERTIER"),
        .height = 11,
        .weight = 1200,
        .descriptionPage1 = sDonphanPokedexText_Page1,
        .descriptionPage2 = sDonphanPokedexText_Page2,
        .pokemonScale = 313,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PORYGON2] =
    {
        .categoryName = LANGUAGE_STRING("VIRTUAL", "VIRTUEL", "VIRTUALE", "VIRTUAL", "VIRTUELL"),
        .height = 6,
        .weight = 325,
        .descriptionPage1 = sPorygon2PokedexText_Page1,
        .descriptionPage2 = sPorygon2PokedexText_Page2,
        .pokemonScale = 320,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_STANTLER] =
    {
        .categoryName = LANGUAGE_STRING("BIG HORN", "MAXI CORNE", "GRANCORNO", "GRANCUERNO", "VIELENDER"),
        .height = 14,
        .weight = 712,
        .descriptionPage1 = sStantlerPokedexText_Page1,
        .descriptionPage2 = sStantlerPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SMEARGLE] =
    {
        .categoryName = LANGUAGE_STRING("PAINTER", "PEINTRE", "PITTORE", "PINTOR", "MALER"),
        .height = 12,
        .weight = 580,
        .descriptionPage1 = sSmearglePokedexText_Page1,
        .descriptionPage2 = sSmearglePokedexText_Page2,
        .pokemonScale = 287,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TYROGUE] =
    {
        .categoryName = LANGUAGE_STRING("SCUFFLE", "BAGARREUR", "BARUFFA", "PELEÓN", "RACKER"),
        .height = 7,
        .weight = 210,
        .descriptionPage1 = sTyroguePokedexText_Page1,
        .descriptionPage2 = sTyroguePokedexText_Page2,
        .pokemonScale = 292,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HITMONTOP] =
    {
        .categoryName = LANGUAGE_STRING("HANDSTAND", "POIRIER", "VERTICALE", "BOCA ABAJO", "KOPFSTAND"),
        .height = 14,
        .weight = 480,
        .descriptionPage1 = sHitmontopPokedexText_Page1,
        .descriptionPage2 = sHitmontopPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SMOOCHUM] =
    {
        .categoryName = LANGUAGE_STRING("KISS", "BISOU", "BACIO", "BESO", "KUSS"),
        .height = 4,
        .weight = 60,
        .descriptionPage1 = sSmoochumPokedexText_Page1,
        .descriptionPage2 = sSmoochumPokedexText_Page2,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ELEKID] =
    {
        .categoryName = LANGUAGE_STRING("ELECTRIC", "ELECTRIQUE", "ELETTRICO", "ELÉCTRICO", "ELEKTRO"),
        .height = 6,
        .weight = 235,
        .descriptionPage1 = sElekidPokedexText_Page1,
        .descriptionPage2 = sElekidPokedexText_Page2,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAGBY] =
    {
        .categoryName = LANGUAGE_STRING("LIVE COAL", "CHARBON", "CARBONVIVO", "ASCUAS", "GLUTHERD"),
        .height = 7,
        .weight = 214,
        .descriptionPage1 = sMagbyPokedexText_Page1,
        .descriptionPage2 = sMagbyPokedexText_Page2,
        .pokemonScale = 284,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MILTANK] =
    {
        .categoryName = LANGUAGE_STRING("MILK COW", "VACHALAIT", "BOVINO", "LECHERA", "MILCHKUH"),
        .height = 12,
        .weight = 755,
        .descriptionPage1 = sMiltankPokedexText_Page1,
        .descriptionPage2 = sMiltankPokedexText_Page2,
        .pokemonScale = 280,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BLISSEY] =
    {
        .categoryName = LANGUAGE_STRING("HAPPINESS", "BONHEUR", "FELICITÀ", "FELICIDAD", "FREUDE"),
        .height = 15,
        .weight = 468,
        .descriptionPage1 = sBlisseyPokedexText_Page1,
        .descriptionPage2 = sBlisseyPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 310,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_RAIKOU] =
    {
        .categoryName = LANGUAGE_STRING("THUNDER", "FOUDRE", "TUONO", "TRUENO", "DONNER"),
        .height = 19,
        .weight = 1780,
        .descriptionPage1 = sRaikouPokedexText_Page1,
        .descriptionPage2 = sRaikouPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_ENTEI] =
    {
        .categoryName = LANGUAGE_STRING("VOLCANO", "VOLCAN", "VULCANO", "VOLCÁN", "VULKAN"),
        .height = 21,
        .weight = 1980,
        .descriptionPage1 = sEnteiPokedexText_Page1,
        .descriptionPage2 = sEnteiPokedexText_Page2,
        .pokemonScale = 259,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_SUICUNE] =
    {
        .categoryName = LANGUAGE_STRING("AURORA", "AURORE", "AURORA", "AURORA", "POLARLICHT"),
        .height = 20,
        .weight = 1870,
        .descriptionPage1 = sSuicunePokedexText_Page1,
        .descriptionPage2 = sSuicunePokedexText_Page2,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_LARVITAR] =
    {
        .categoryName = LANGUAGE_STRING("ROCK SKIN", "PEAUPIERRE", "PELDISASSO", "PIEL ROCA", "FELSHAUT"),
        .height = 6,
        .weight = 720,
        .descriptionPage1 = sLarvitarPokedexText_Page1,
        .descriptionPage2 = sLarvitarPokedexText_Page2,
        .pokemonScale = 472,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PUPITAR] =
    {
        .categoryName = LANGUAGE_STRING("HARD SHELL", "CARAPADURE", "GUSCIODURO", "CAPARAZÓN", "HARTSCHALE"),
        .height = 12,
        .weight = 1520,
        .descriptionPage1 = sPupitarPokedexText_Page1,
        .descriptionPage2 = sPupitarPokedexText_Page2,
        .pokemonScale = 292,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TYRANITAR] =
    {
        .categoryName = LANGUAGE_STRING("ARMOR", "ARMURE", "ARMATURA", "CORAZA", "PANZERTIER"),
        .height = 20,
        .weight = 2020,
        .descriptionPage1 = sTyranitarPokedexText_Page1,
        .descriptionPage2 = sTyranitarPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_LUGIA] =
    {
        .categoryName = LANGUAGE_STRING("DIVING", "PLONGEON", "IMMERSIONE", "BUCEO", "TAUCHER"),
        .height = 52,
        .weight = 2160,
        .descriptionPage1 = sLugiaPokedexText_Page1,
        .descriptionPage2 = sLugiaPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 721,
        .trainerOffset = 19,
    },

    [NATIONAL_DEX_HO_OH] =
    {
        .categoryName = LANGUAGE_STRING("RAINBOW", "ARCENCIEL", "ARCOBALENO", "ARCO IRIS", "REGENBOGEN"),
        .height = 38,
        .weight = 1990,
        .descriptionPage1 = sHoOhPokedexText_Page1,
        .descriptionPage2 = sHoOhPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 610,
        .trainerOffset = 17,
    },

    [NATIONAL_DEX_CELEBI] =
    {
        .categoryName = LANGUAGE_STRING("TIME TRAVEL", "TEMPOREL", "TEMPOVIA", "VIAJETIEMPO", "ZEITREISE"),
        .height = 6,
        .weight = 50,
        .descriptionPage1 = sCelebiPokedexText_Page1,
        .descriptionPage2 = sCelebiPokedexText_Page2,
        .pokemonScale = 393,
        .pokemonOffset = -10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TREECKO] =
    {
        .categoryName = LANGUAGE_STRING("WOOD GECKO", "BOIS GECKO", "LEGNOGECO", "GECO BOSQUE", "WALDGECKO"),
        .height = 5,
        .weight = 50,
        .descriptionPage1 = sTreeckoPokedexText_Page1,
        .descriptionPage2 = sTreeckoPokedexText_Page2,
        .pokemonScale = 541,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GROVYLE] =
    {
        .categoryName = LANGUAGE_STRING("WOOD GECKO", "BOIS GECKO", "LEGNOGECO", "GECO BOSQUE", "WALDGECKO"),
        .height = 9,
        .weight = 216,
        .descriptionPage1 = sGrovylePokedexText_Page1,
        .descriptionPage2 = sGrovylePokedexText_Page2,
        .pokemonScale = 360,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SCEPTILE] =
    {
        .categoryName = LANGUAGE_STRING("FOREST", "FORET", "FORESTA", "MONTE", "DSCHUNGEL"),
        .height = 17,
        .weight = 522,
        .descriptionPage1 = sSceptilePokedexText_Page1,
        .descriptionPage2 = sSceptilePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 275,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_TORCHIC] =
    {
        .categoryName = LANGUAGE_STRING("CHICK", "POUSSIN", "PULCINO", "POLLUELO", "KÜKEN"),
        .height = 4,
        .weight = 25,
        .descriptionPage1 = sTorchicPokedexText_Page1,
        .descriptionPage2 = sTorchicPokedexText_Page2,
        .pokemonScale = 566,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_COMBUSKEN] =
    {
        .categoryName = LANGUAGE_STRING("YOUNG FOWL", "POULET", "RAMPOLLO", "AVE CORRAL", "KLEINHAHN"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = sCombuskenPokedexText_Page1,
        .descriptionPage2 = sCombuskenPokedexText_Page2,
        .pokemonScale = 343,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BLAZIKEN] =
    {
        .categoryName = LANGUAGE_STRING("BLAZE", "ARDENT", "VAMPE", "LLAMEANTE", "GROSSBRAND"),
        .height = 19,
        .weight = 520,
        .descriptionPage1 = sBlazikenPokedexText_Page1,
        .descriptionPage2 = sBlazikenPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 4,
    },

    [NATIONAL_DEX_MUDKIP] =
    {
        .categoryName = LANGUAGE_STRING("MUD FISH", "POISSONBOUE", "FANGO PESCE", "PEZ LODO", "LEHMHÜPFER"),
        .height = 4,
        .weight = 76,
        .descriptionPage1 = sMudkipPokedexText_Page1,
        .descriptionPage2 = sMudkipPokedexText_Page2,
        .pokemonScale = 535,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MARSHTOMP] =
    {
        .categoryName = LANGUAGE_STRING("MUD FISH", "POISSONBOUE", "FANGO PESCE", "PEZ LODO", "LEHMHÜPFER"),
        .height = 7,
        .weight = 280,
        .descriptionPage1 = sMarshtompPokedexText_Page1,
        .descriptionPage2 = sMarshtompPokedexText_Page2,
        .pokemonScale = 340,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWAMPERT] =
    {
        .categoryName = LANGUAGE_STRING("MUD FISH", "POISSONBOUE", "FANGO PESCE", "PEZ LODO", "LEHMHÜPFER"),
        .height = 15,
        .weight = 819,
        .descriptionPage1 = sSwampertPokedexText_Page1,
        .descriptionPage2 = sSwampertPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_POOCHYENA] =
    {
        .categoryName = LANGUAGE_STRING("BITE", "MORSURE", "MORSO", "MORDISCO", "BISS"),
        .height = 5,
        .weight = 136,
        .descriptionPage1 = sPoochyenaPokedexText_Page1,
        .descriptionPage2 = sPoochyenaPokedexText_Page2,
        .pokemonScale = 481,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MIGHTYENA] =
    {
        .categoryName = LANGUAGE_STRING("BITE", "MORSURE", "MORSO", "MORDISCO", "BISS"),
        .height = 10,
        .weight = 370,
        .descriptionPage1 = sMightyenaPokedexText_Page1,
        .descriptionPage2 = sMightyenaPokedexText_Page2,
        .pokemonScale = 362,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ZIGZAGOON] =
    {
        .categoryName = LANGUAGE_STRING("TINYRACCOON", "PETIT RATON", "PROCIONE", "MAPACHITO", "KLEINDACHS"),
        .height = 4,
        .weight = 175,
        .descriptionPage1 = sZigzagoonPokedexText_Page1,
        .descriptionPage2 = sZigzagoonPokedexText_Page2,
        .pokemonScale = 560,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LINOONE] =
    {
        .categoryName = LANGUAGE_STRING("RUSHING", "FONCEUR", "SFRECCIANTE", "LANZADO", "SPRINTER"),
        .height = 5,
        .weight = 325,
        .descriptionPage1 = sLinoonePokedexText_Page1,
        .descriptionPage2 = sLinoonePokedexText_Page2,
        .pokemonScale = 321,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WURMPLE] =
    {
        .categoryName = LANGUAGE_STRING("WORM", "VER", "BACO", "GUSANO", "WURM"),
        .height = 3,
        .weight = 36,
        .descriptionPage1 = sWurmplePokedexText_Page1,
        .descriptionPage2 = sWurmplePokedexText_Page2,
        .pokemonScale = 711,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SILCOON] =
    {
        .categoryName = LANGUAGE_STRING("COCOON", "COCON", "BOZZOLO", "CAPULLO", "KOKON"),
        .height = 6,
        .weight = 100,
        .descriptionPage1 = sSilcoonPokedexText_Page1,
        .descriptionPage2 = sSilcoonPokedexText_Page2,
        .pokemonScale = 431,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BEAUTIFLY] =
    {
        .categoryName = LANGUAGE_STRING("BUTTERFLY", "PAPILLON", "FARFALLA", "MARIPOSA", "FALTER"),
        .height = 10,
        .weight = 284,
        .descriptionPage1 = sBeautiflyPokedexText_Page1,
        .descriptionPage2 = sBeautiflyPokedexText_Page2,
        .pokemonScale = 298,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CASCOON] =
    {
        .categoryName = LANGUAGE_STRING("COCOON", "COCON", "BOZZOLO", "CAPULLO", "KOKON"),
        .height = 7,
        .weight = 115,
        .descriptionPage1 = sCascoonPokedexText_Page1,
        .descriptionPage2 = sCascoonPokedexText_Page2,
        .pokemonScale = 391,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUSTOX] =
    {
        .categoryName = LANGUAGE_STRING("POISON MOTH", "PAPIPOISON", "VELENTARMA", "POLILLA V.", "GIFTMOTTE"),
        .height = 12,
        .weight = 316,
        .descriptionPage1 = sDustoxPokedexText_Page1,
        .descriptionPage2 = sDustoxPokedexText_Page2,
        .pokemonScale = 269,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LOTAD] =
    {
        .categoryName = LANGUAGE_STRING("WATER WEED", "AQUAPLANTE", "ALGA", "ALGA", "WASSERLINSE"),
        .height = 5,
        .weight = 26,
        .descriptionPage1 = sLotadPokedexText_Page1,
        .descriptionPage2 = sLotadPokedexText_Page2,
        .pokemonScale = 406,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LOMBRE] =
    {
        .categoryName = LANGUAGE_STRING("JOLLY", "JOVIAL", "GIOCOSO", "ALEGRE", "FROHMUT"),
        .height = 12,
        .weight = 325,
        .descriptionPage1 = sLombrePokedexText_Page1,
        .descriptionPage2 = sLombrePokedexText_Page2,
        .pokemonScale = 277,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LUDICOLO] =
    {
        .categoryName = LANGUAGE_STRING("CAREFREE", "INSOUCIANT", "SPENSIERATO", "OPTIMISTA", "SORGLOS"),
        .height = 15,
        .weight = 550,
        .descriptionPage1 = sLudicoloPokedexText_Page1,
        .descriptionPage2 = sLudicoloPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = -1,
    },

    [NATIONAL_DEX_SEEDOT] =
    {
        .categoryName = LANGUAGE_STRING("ACORN", "GLAND", "GHIANDA", "BELLOTA", "EICHELNUSS"),
        .height = 5,
        .weight = 40,
        .descriptionPage1 = sSeedotPokedexText_Page1,
        .descriptionPage2 = sSeedotPokedexText_Page2,
        .pokemonScale = 472,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NUZLEAF] =
    {
        .categoryName = LANGUAGE_STRING("WILY", "MALIN", "SCALTRO", "ASTUTO", "HINTERLIST"),
        .height = 10,
        .weight = 280,
        .descriptionPage1 = sNuzleafPokedexText_Page1,
        .descriptionPage2 = sNuzleafPokedexText_Page2,
        .pokemonScale = 299,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHIFTRY] =
    {
        .categoryName = LANGUAGE_STRING("WICKED", "MALVEILLANT", "BURBERO", "MALVADO", "VERSCHLAGEN"),
        .height = 13,
        .weight = 596,
        .descriptionPage1 = sShiftryPokedexText_Page1,
        .descriptionPage2 = sShiftryPokedexText_Page2,
        .pokemonScale = 290,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TAILLOW] =
    {
        .categoryName = LANGUAGE_STRING("TINYSWALLOW", "MINIRONDEL", "RONDINELLA", "PEQUEBUCHE", "SCHWÄLBLEIN"),
        .height = 3,
        .weight = 23,
        .descriptionPage1 = sTaillowPokedexText_Page1,
        .descriptionPage2 = sTaillowPokedexText_Page2,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWELLOW] =
    {
        .categoryName = LANGUAGE_STRING("SWALLOW", "HIRONDELLE", "RONDINE", "BUCHE", "SCHWALBE"),
        .height = 7,
        .weight = 198,
        .descriptionPage1 = sSwellowPokedexText_Page1,
        .descriptionPage2 = sSwellowPokedexText_Page2,
        .pokemonScale = 428,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WINGULL] =
    {
        .categoryName = LANGUAGE_STRING("SEAGULL", "MOUETTE", "GABBIANO", "GAVIOTA", "SEEMÖWE"),
        .height = 6,
        .weight = 95,
        .descriptionPage1 = sWingullPokedexText_Page1,
        .descriptionPage2 = sWingullPokedexText_Page2,
        .pokemonScale = 295,
        .pokemonOffset = -2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PELIPPER] =
    {
        .categoryName = LANGUAGE_STRING("WATER BIRD", "OISEAUDO", "ALACQUATICO", "AVE AGUA", "WASSERVOGEL"),
        .height = 12,
        .weight = 280,
        .descriptionPage1 = sPelipperPokedexText_Page1,
        .descriptionPage2 = sPelipperPokedexText_Page2,
        .pokemonScale = 288,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RALTS] =
    {
        .categoryName = LANGUAGE_STRING("FEELING", "SENTIMENT", "SENSAZIONE", "SENSIBLE", "GEFÜHL"),
        .height = 4,
        .weight = 66,
        .descriptionPage1 = sRaltsPokedexText_Page1,
        .descriptionPage2 = sRaltsPokedexText_Page2,
        .pokemonScale = 457,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KIRLIA] =
    {
        .categoryName = LANGUAGE_STRING("EMOTION", "EMOTION", "EMOZIONE", "SENSORIO", "EMOTION"),
        .height = 8,
        .weight = 202,
        .descriptionPage1 = sKirliaPokedexText_Page1,
        .descriptionPage2 = sKirliaPokedexText_Page2,
        .pokemonScale = 354,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GARDEVOIR] =
    {
        .categoryName = LANGUAGE_STRING("EMBRACE", "ETREINTE", "ABBRACCIO", "ENVOLVENTE", "UMARMUNG"),
        .height = 16,
        .weight = 484,
        .descriptionPage1 = sGardevoirPokedexText_Page1,
        .descriptionPage2 = sGardevoirPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SURSKIT] =
    {
        .categoryName = LANGUAGE_STRING("POND SKATER", "MARESURFEUR", "SFIORAPOZZE", "ZAPATERO", "WASSERGEHER"),
        .height = 5,
        .weight = 17,
        .descriptionPage1 = sSurskitPokedexText_Page1,
        .descriptionPage2 = sSurskitPokedexText_Page2,
        .pokemonScale = 375,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MASQUERAIN] =
    {
        .categoryName = LANGUAGE_STRING("EYEBALL", "BOULE OEIL", "OCCHI", "GLOBOCULAR", "AUGE"),
        .height = 8,
        .weight = 36,
        .descriptionPage1 = sMasquerainPokedexText_Page1,
        .descriptionPage2 = sMasquerainPokedexText_Page2,
        .pokemonScale = 378,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHROOMISH] =
    {
        .categoryName = LANGUAGE_STRING("MUSHROOM", "CHAMPIGNON", "FUNGO", "HONGO", "PILZ"),
        .height = 4,
        .weight = 45,
        .descriptionPage1 = sShroomishPokedexText_Page1,
        .descriptionPage2 = sShroomishPokedexText_Page2,
        .pokemonScale = 513,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BRELOOM] =
    {
        .categoryName = LANGUAGE_STRING("MUSHROOM", "CHAMPIGNON", "FUNGO", "HONGO", "PILZ"),
        .height = 12,
        .weight = 392,
        .descriptionPage1 = sBreloomPokedexText_Page1,
        .descriptionPage2 = sBreloomPokedexText_Page2,
        .pokemonScale = 324,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLAKOTH] =
    {
        .categoryName = LANGUAGE_STRING("SLACKER", "FLANEUR", "OZIOSO", "GANDUL", "FAULPELZ"),
        .height = 8,
        .weight = 240,
        .descriptionPage1 = sSlakothPokedexText_Page1,
        .descriptionPage2 = sSlakothPokedexText_Page2,
        .pokemonScale = 291,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VIGOROTH] =
    {
        .categoryName = LANGUAGE_STRING("WILD MONKEY", "TURBUSINGE", "INDOCILE", "MONO FEROZ", "WILDAFFE"),
        .height = 14,
        .weight = 465,
        .descriptionPage1 = sVigorothPokedexText_Page1,
        .descriptionPage2 = sVigorothPokedexText_Page2,
        .pokemonScale = 301,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SLAKING] =
    {
        .categoryName = LANGUAGE_STRING("LAZY", "FAINEANT", "PIGRIZIA", "HOLGAZÁN", "MÜSSIG"),
        .height = 20,
        .weight = 1305,
        .descriptionPage1 = sSlakingPokedexText_Page1,
        .descriptionPage2 = sSlakingPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 300,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_NINCADA] =
    {
        .categoryName = LANGUAGE_STRING("TRAINEE", "APPRENTI", "NOVIZIO", "APRENDIZ", "VORBEREITER"),
        .height = 5,
        .weight = 55,
        .descriptionPage1 = sNincadaPokedexText_Page1,
        .descriptionPage2 = sNincadaPokedexText_Page2,
        .pokemonScale = 405,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NINJASK] =
    {
        .categoryName = LANGUAGE_STRING("NINJA", "NINJA", "NINJA", "NINJA", "NINJA"),
        .height = 8,
        .weight = 120,
        .descriptionPage1 = sNinjaskPokedexText_Page1,
        .descriptionPage2 = sNinjaskPokedexText_Page2,
        .pokemonScale = 383,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHEDINJA] =
    {
        .categoryName = LANGUAGE_STRING("SHED", "EXUVIE", "CAMBIAPELLE", "MUDA", "HÄUTUNG"),
        .height = 8,
        .weight = 12,
        .descriptionPage1 = sShedinjaPokedexText_Page1,
        .descriptionPage2 = sShedinjaPokedexText_Page2,
        .pokemonScale = 372,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WHISMUR] =
    {
        .categoryName = LANGUAGE_STRING("WHISPER", "CHUCHOTEUR", "SUSSURRO", "SUSURRO", "FLÜSTER"),
        .height = 6,
        .weight = 163,
        .descriptionPage1 = sWhismurPokedexText_Page1,
        .descriptionPage2 = sWhismurPokedexText_Page2,
        .pokemonScale = 373,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LOUDRED] =
    {
        .categoryName = LANGUAGE_STRING("BIG VOICE", "GROSSE VOIX", "VOCIONE", "CHILLÓN", "LAUTHALS"),
        .height = 10,
        .weight = 405,
        .descriptionPage1 = sLoudredPokedexText_Page1,
        .descriptionPage2 = sLoudredPokedexText_Page2,
        .pokemonScale = 356,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_EXPLOUD] =
    {
        .categoryName = LANGUAGE_STRING("LOUD NOISE", "BRUIT SOURD", "FRAGORE", "ESCANDALOSO", "KRACH"),
        .height = 15,
        .weight = 840,
        .descriptionPage1 = sExploudPokedexText_Page1,
        .descriptionPage2 = sExploudPokedexText_Page2,
        .pokemonScale = 284,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAKUHITA] =
    {
        .categoryName = LANGUAGE_STRING("GUTS", "TENACE", "CORAGGIO", "VALIENTE", "COURAGE"),
        .height = 10,
        .weight = 864,
        .descriptionPage1 = sMakuhitaPokedexText_Page1,
        .descriptionPage2 = sMakuhitaPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HARIYAMA] =
    {
        .categoryName = LANGUAGE_STRING("ARM THRUST", "COGNEUR", "SBERLETESE", "EMPUJE", "ARMWURF"),
        .height = 23,
        .weight = 2538,
        .descriptionPage1 = sHariyamaPokedexText_Page1,
        .descriptionPage2 = sHariyamaPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 343,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_AZURILL] =
    {
        .categoryName = LANGUAGE_STRING("POLKA DOT", "POINT POLKA", "POIS", "A TOPOS", "GEPUNKTET"),
        .height = 2,
        .weight = 20,
        .descriptionPage1 = sAzurillPokedexText_Page1,
        .descriptionPage2 = sAzurillPokedexText_Page2,
        .pokemonScale = 603,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_NOSEPASS] =
    {
        .categoryName = LANGUAGE_STRING("COMPASS", "BOUSSOLE", "BUSSOLA", "BRÚJULA", "KOMPASS"),
        .height = 10,
        .weight = 970,
        .descriptionPage1 = sNosepassPokedexText_Page1,
        .descriptionPage2 = sNosepassPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 9,
        .trainerScale = 289,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_SKITTY] =
    {
        .categoryName = LANGUAGE_STRING("KITTEN", "CHATON", "MICIO", "GATITO", "KÄTZCHEN"),
        .height = 6,
        .weight = 110,
        .descriptionPage1 = sSkittyPokedexText_Page1,
        .descriptionPage2 = sSkittyPokedexText_Page2,
        .pokemonScale = 492,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DELCATTY] =
    {
        .categoryName = LANGUAGE_STRING("PRIM", "GUINDE", "FINEZZA", "CURSI", "EINGEBILDET"),
        .height = 11,
        .weight = 326,
        .descriptionPage1 = sDelcattyPokedexText_Page1,
        .descriptionPage2 = sDelcattyPokedexText_Page2,
        .pokemonScale = 322,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SABLEYE] =
    {
        .categoryName = LANGUAGE_STRING("DARKNESS", "OBSCURITE", "OSCURITÀ", "OSCURIDAD", "FINSTERNIS"),
        .height = 5,
        .weight = 110,
        .descriptionPage1 = sSableyePokedexText_Page1,
        .descriptionPage2 = sSableyePokedexText_Page2,
        .pokemonScale = 451,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MAWILE] =
    {
        .categoryName = LANGUAGE_STRING("DECEIVER", "TROMPEUR", "INGANNO", "TRAMPOSO", "SCHWINDLER"),
        .height = 6,
        .weight = 115,
        .descriptionPage1 = sMawilePokedexText_Page1,
        .descriptionPage2 = sMawilePokedexText_Page2,
        .pokemonScale = 466,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARON] =
    {
        .categoryName = LANGUAGE_STRING("IRON ARMOR", "ARMURFER", "CORAZZA", "COR. FÉRREA", "EISENPANZER"),
        .height = 4,
        .weight = 600,
        .descriptionPage1 = sAronPokedexText_Page1,
        .descriptionPage2 = sAronPokedexText_Page2,
        .pokemonScale = 419,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LAIRON] =
    {
        .categoryName = LANGUAGE_STRING("IRON ARMOR", "ARMURFER", "CORAZZA", "COR. FÉRREA", "EISENPANZER"),
        .height = 9,
        .weight = 1200,
        .descriptionPage1 = sLaironPokedexText_Page1,
        .descriptionPage2 = sLaironPokedexText_Page2,
        .pokemonScale = 275,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_AGGRON] =
    {
        .categoryName = LANGUAGE_STRING("IRON ARMOR", "ARMURFER", "CORAZZA", "COR. FÉRREA", "EISENPANZER"),
        .height = 21,
        .weight = 3600,
        .descriptionPage1 = sAggronPokedexText_Page1,
        .descriptionPage2 = sAggronPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = -1,
        .trainerScale = 350,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_MEDITITE] =
    {
        .categoryName = LANGUAGE_STRING("MEDITATE", "MEDITATION", "MEDITAZIONE", "MEDITADOR", "MEDITATION"),
        .height = 6,
        .weight = 112,
        .descriptionPage1 = sMedititePokedexText_Page1,
        .descriptionPage2 = sMedititePokedexText_Page2,
        .pokemonScale = 465,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MEDICHAM] =
    {
        .categoryName = LANGUAGE_STRING("MEDITATE", "MEDITATION", "MEDITAZIONE", "MEDITADOR", "MEDITATION"),
        .height = 13,
        .weight = 315,
        .descriptionPage1 = sMedichamPokedexText_Page1,
        .descriptionPage2 = sMedichamPokedexText_Page2,
        .pokemonScale = 298,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ELECTRIKE] =
    {
        .categoryName = LANGUAGE_STRING("LIGHTNING", "ORAGE", "LAMPO", "CALAMBRE", "GEWITTER"),
        .height = 6,
        .weight = 152,
        .descriptionPage1 = sElectrikePokedexText_Page1,
        .descriptionPage2 = sElectrikePokedexText_Page2,
        .pokemonScale = 290,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MANECTRIC] =
    {
        .categoryName = LANGUAGE_STRING("DISCHARGE", "DECHARGE", "SCOSSA", "DESCARGA", "ENTLADUNG"),
        .height = 15,
        .weight = 402,
        .descriptionPage1 = sManectricPokedexText_Page1,
        .descriptionPage2 = sManectricPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_PLUSLE] =
    {
        .categoryName = LANGUAGE_STRING("CHEERING", "ACCLAMEUR", "INCITAMENTO", "ÁNIMO", "JUBEL"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = sPluslePokedexText_Page1,
        .descriptionPage2 = sPluslePokedexText_Page2,
        .pokemonScale = 515,
        .pokemonOffset = -9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MINUN] =
    {
        .categoryName = LANGUAGE_STRING("CHEERING", "ACCLAMEUR", "INCITAMENTO", "ÁNIMO", "JUBEL"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = sMinunPokedexText_Page1,
        .descriptionPage2 = sMinunPokedexText_Page2,
        .pokemonScale = 512,
        .pokemonOffset = -7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VOLBEAT] =
    {
        .categoryName = LANGUAGE_STRING("FIREFLY", "LUCIOLE", "LUCCIOLA", "LUCIÉRNAGA", "LIBELLE"),
        .height = 7,
        .weight = 177,
        .descriptionPage1 = sVolbeatPokedexText_Page1,
        .descriptionPage2 = sVolbeatPokedexText_Page2,
        .pokemonScale = 442,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ILLUMISE] =
    {
        .categoryName = LANGUAGE_STRING("FIREFLY", "LUCIOLE", "LUCCIOLA", "LUCIÉRNAGA", "LIBELLE"),
        .height = 6,
        .weight = 177,
        .descriptionPage1 = sIllumisePokedexText_Page1,
        .descriptionPage2 = sIllumisePokedexText_Page2,
        .pokemonScale = 572,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ROSELIA] =
    {
        .categoryName = LANGUAGE_STRING("THORN", "EPINE", "SPINA", "ESPINA", "DORN"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = sRoseliaPokedexText_Page1,
        .descriptionPage2 = sRoseliaPokedexText_Page2,
        .pokemonScale = 677,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GULPIN] =
    {
        .categoryName = LANGUAGE_STRING("STOMACH", "ESTOMAC", "STOMACO", "ESTÓMAGO", "MAGEN"),
        .height = 4,
        .weight = 103,
        .descriptionPage1 = sGulpinPokedexText_Page1,
        .descriptionPage2 = sGulpinPokedexText_Page2,
        .pokemonScale = 593,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWALOT] =
    {
        .categoryName = LANGUAGE_STRING("POISON BAG", "SAC POISON", "VELENOSACCO", "BOLSA VEN.", "GIFTBEUTEL"),
        .height = 17,
        .weight = 800,
        .descriptionPage1 = sSwalotPokedexText_Page1,
        .descriptionPage2 = sSwalotPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 345,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_CARVANHA] =
    {
        .categoryName = LANGUAGE_STRING("SAVAGE", "FEROCE", "FEROCE", "FEROZ", "GNADENLOS"),
        .height = 8,
        .weight = 208,
        .descriptionPage1 = sCarvanhaPokedexText_Page1,
        .descriptionPage2 = sCarvanhaPokedexText_Page2,
        .pokemonScale = 362,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHARPEDO] =
    {
        .categoryName = LANGUAGE_STRING("BRUTAL", "BRUTAL", "BRUTALE", "VORAZ", "BRUTAL"),
        .height = 18,
        .weight = 888,
        .descriptionPage1 = sSharpedoPokedexText_Page1,
        .descriptionPage2 = sSharpedoPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 317,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_WAILMER] =
    {
        .categoryName = LANGUAGE_STRING("BALL WHALE", "BALEINBOULE", "BALENOTTERO", "BALLENABOLA", "KUGELWAL"),
        .height = 20,
        .weight = 1300,
        .descriptionPage1 = sWailmerPokedexText_Page1,
        .descriptionPage2 = sWailmerPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 493,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WAILORD] =
    {
        .categoryName = LANGUAGE_STRING("FLOAT WHALE", "CACHABOUEE", "MEGABALENA", "BALLENAFLOT", "FLUTWAL"),
        .height = 145,
        .weight = 3980,
        .descriptionPage1 = sWailordPokedexText_Page1,
        .descriptionPage2 = sWailordPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 1352,
        .trainerOffset = 18,
    },

    [NATIONAL_DEX_NUMEL] =
    {
        .categoryName = LANGUAGE_STRING("NUMB", "ENGOURDI", "TORPORE", "TORPE", "TAUBHEIT"),
        .height = 7,
        .weight = 240,
        .descriptionPage1 = sNumelPokedexText_Page1,
        .descriptionPage2 = sNumelPokedexText_Page2,
        .pokemonScale = 342,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CAMERUPT] =
    {
        .categoryName = LANGUAGE_STRING("ERUPTION", "ERUPTION", "ERUZIONE", "ERUPCIÓN", "AUSBRUCH"),
        .height = 19,
        .weight = 2200,
        .descriptionPage1 = sCameruptPokedexText_Page1,
        .descriptionPage2 = sCameruptPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 7,
        .trainerScale = 345,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_TORKOAL] =
    {
        .categoryName = LANGUAGE_STRING("COAL", "CHARBON", "CARBONE", "CARBÓN", "KOHLE"),
        .height = 5,
        .weight = 804,
        .descriptionPage1 = sTorkoalPokedexText_Page1,
        .descriptionPage2 = sTorkoalPokedexText_Page2,
        .pokemonScale = 390,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPOINK] =
    {
        .categoryName = LANGUAGE_STRING("BOUNCE", "REBOND", "MOLLA", "SALTARÍN", "SPRUNGFEDER"),
        .height = 7,
        .weight = 306,
        .descriptionPage1 = sSpoinkPokedexText_Page1,
        .descriptionPage2 = sSpoinkPokedexText_Page2,
        .pokemonScale = 423,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GRUMPIG] =
    {
        .categoryName = LANGUAGE_STRING("MANIPULATE", "MAGOUILLEUR", "RAGGIRO", "MANIPULADOR", "MANIPULATOR"),
        .height = 9,
        .weight = 715,
        .descriptionPage1 = sGrumpigPokedexText_Page1,
        .descriptionPage2 = sGrumpigPokedexText_Page2,
        .pokemonScale = 358,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPINDA] =
    {
        .categoryName = LANGUAGE_STRING("SPOT PANDA", "PANDA TACHE", "MACCHIPANDA", "PANDA TOPOS", "PUNKT-PANDA"),
        .height = 11,
        .weight = 50,
        .descriptionPage1 = sSpindaPokedexText_Page1,
        .descriptionPage2 = sSpindaPokedexText_Page2,
        .pokemonScale = 321,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_TRAPINCH] =
    {
        .categoryName = LANGUAGE_STRING("ANT PIT", "PIEGEUR", "TRAPPOLA", "HORMIGALEÓN", "AMEISENLÖWE"),
        .height = 7,
        .weight = 150,
        .descriptionPage1 = sTrapinchPokedexText_Page1,
        .descriptionPage2 = sTrapinchPokedexText_Page2,
        .pokemonScale = 298,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_VIBRAVA] =
    {
        .categoryName = LANGUAGE_STRING("VIBRATION", "VIBRATION", "VIBRAZIONE", "VIBRANTE", "VIBRATION"),
        .height = 11,
        .weight = 153,
        .descriptionPage1 = sVibravaPokedexText_Page1,
        .descriptionPage2 = sVibravaPokedexText_Page2,
        .pokemonScale = 370,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FLYGON] =
    {
        .categoryName = LANGUAGE_STRING("MYSTIC", "MYSTIQUE", "MAGICO", "MÍSTICO", "MYSTIK"),
        .height = 20,
        .weight = 820,
        .descriptionPage1 = sFlygonPokedexText_Page1,
        .descriptionPage2 = sFlygonPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_CACNEA] =
    {
        .categoryName = LANGUAGE_STRING("CACTUS", "CACTUS", "CACTUS", "CACTUS", "KAKTUS"),
        .height = 4,
        .weight = 513,
        .descriptionPage1 = sCacneaPokedexText_Page1,
        .descriptionPage2 = sCacneaPokedexText_Page2,
        .pokemonScale = 455,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CACTURNE] =
    {
        .categoryName = LANGUAGE_STRING("SCARECROW", "EPOUVANTAIL", "SPAVENTO", "ESPANTAJO", "VOGELSCHOCK"),
        .height = 13,
        .weight = 774,
        .descriptionPage1 = sCacturnePokedexText_Page1,
        .descriptionPage2 = sCacturnePokedexText_Page2,
        .pokemonScale = 327,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SWABLU] =
    {
        .categoryName = LANGUAGE_STRING("COTTON BIRD", "OISEAUCOTON", "ALIDICOTONE", "AVE ALGODÓN", "WOLLVOGEL"),
        .height = 4,
        .weight = 12,
        .descriptionPage1 = sSwabluPokedexText_Page1,
        .descriptionPage2 = sSwabluPokedexText_Page2,
        .pokemonScale = 422,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ALTARIA] =
    {
        .categoryName = LANGUAGE_STRING("HUMMING", "VIREVOLTEUR", "CANTERINO", "CANTOR", "SUMMSEL"),
        .height = 11,
        .weight = 206,
        .descriptionPage1 = sAltariaPokedexText_Page1,
        .descriptionPage2 = sAltariaPokedexText_Page2,
        .pokemonScale = 327,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ZANGOOSE] =
    {
        .categoryName = LANGUAGE_STRING("CAT FERRET", "CHAT FURET", "FUROGATTO", "GATO HURÓN", "FRETTKATZ"),
        .height = 13,
        .weight = 403,
        .descriptionPage1 = sZangoosePokedexText_Page1,
        .descriptionPage2 = sZangoosePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEVIPER] =
    {
        .categoryName = LANGUAGE_STRING("FANG SNAKE", "SERPACROC", "ZANNASERPE", "COLMILLOS", "REISSZAHN"),
        .height = 27,
        .weight = 525,
        .descriptionPage1 = sSeviperPokedexText_Page1,
        .descriptionPage2 = sSeviperPokedexText_Page2,
        .pokemonScale = 275,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LUNATONE] =
    {
        .categoryName = LANGUAGE_STRING("METEORITE", "METEORITE", "METEORITE", "METEORITO", "METEORIT"),
        .height = 10,
        .weight = 1680,
        .descriptionPage1 = sLunatonePokedexText_Page1,
        .descriptionPage2 = sLunatonePokedexText_Page2,
        .pokemonScale = 300,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SOLROCK] =
    {
        .categoryName = LANGUAGE_STRING("METEORITE", "METEORITE", "METEORITE", "METEORITO", "METEORIT"),
        .height = 12,
        .weight = 1540,
        .descriptionPage1 = sSolrockPokedexText_Page1,
        .descriptionPage2 = sSolrockPokedexText_Page2,
        .pokemonScale = 328,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BARBOACH] =
    {
        .categoryName = LANGUAGE_STRING("WHISKERS", "BARBILLON", "BAFFETTI", "BIGOTUDO", "BARTHAAR"),
        .height = 4,
        .weight = 19,
        .descriptionPage1 = sBarboachPokedexText_Page1,
        .descriptionPage2 = sBarboachPokedexText_Page2,
        .pokemonScale = 581,
        .pokemonOffset = -3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WHISCASH] =
    {
        .categoryName = LANGUAGE_STRING("WHISKERS", "BARBILLON", "BAFFETTI", "BIGOTUDO", "BARTHAAR"),
        .height = 9,
        .weight = 236,
        .descriptionPage1 = sWhiscashPokedexText_Page1,
        .descriptionPage2 = sWhiscashPokedexText_Page2,
        .pokemonScale = 317,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CORPHISH] =
    {
        .categoryName = LANGUAGE_STRING("RUFFIAN", "BRUTE", "BIRBONE", "RUFIÁN", "GROBIAN"),
        .height = 6,
        .weight = 115,
        .descriptionPage1 = sCorphishPokedexText_Page1,
        .descriptionPage2 = sCorphishPokedexText_Page2,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CRAWDAUNT] =
    {
        .categoryName = LANGUAGE_STRING("ROGUE", "CRAPULE", "CANAGLIA", "GRANUJA", "SCHLINGEL"),
        .height = 11,
        .weight = 328,
        .descriptionPage1 = sCrawdauntPokedexText_Page1,
        .descriptionPage2 = sCrawdauntPokedexText_Page2,
        .pokemonScale = 365,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BALTOY] =
    {
        .categoryName = LANGUAGE_STRING("CLAY DOLL", "POUPARGILE", "ARGILLA", "MUÑ. BARRO", "LEHMPUPPE"),
        .height = 5,
        .weight = 215,
        .descriptionPage1 = sBaltoyPokedexText_Page1,
        .descriptionPage2 = sBaltoyPokedexText_Page2,
        .pokemonScale = 457,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLAYDOL] =
    {
        .categoryName = LANGUAGE_STRING("CLAY DOLL", "POUPARGILE", "ARGILLA", "MUÑ. BARRO", "LEHMPUPPE"),
        .height = 15,
        .weight = 1080,
        .descriptionPage1 = sClaydolPokedexText_Page1,
        .descriptionPage2 = sClaydolPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 280,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_LILEEP] =
    {
        .categoryName = LANGUAGE_STRING("SEA LILY", "LIS D'EAU", "FIORDIMARE", "LILA MAR", "SEEANEMONE"),
        .height = 10,
        .weight = 238,
        .descriptionPage1 = sLileepPokedexText_Page1,
        .descriptionPage2 = sLileepPokedexText_Page2,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CRADILY] =
    {
        .categoryName = LANGUAGE_STRING("BARNACLE", "BERNACLE", "LEPADE", "PERCEBE", "RANKFÜSSER"),
        .height = 15,
        .weight = 604,
        .descriptionPage1 = sCradilyPokedexText_Page1,
        .descriptionPage2 = sCradilyPokedexText_Page2,
        .pokemonScale = 267,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ANORITH] =
    {
        .categoryName = LANGUAGE_STRING("OLD SHRIMP", "CRUSTAGE", "PRIMACEO", "CAMARÓN", "KREBSSENIOR"),
        .height = 7,
        .weight = 125,
        .descriptionPage1 = sAnorithPokedexText_Page1,
        .descriptionPage2 = sAnorithPokedexText_Page2,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ARMALDO] =
    {
        .categoryName = LANGUAGE_STRING("PLATE", "BLINDAGE", "PIASTRE", "ARMADURA", "SCHILD"),
        .height = 15,
        .weight = 682,
        .descriptionPage1 = sArmaldoPokedexText_Page1,
        .descriptionPage2 = sArmaldoPokedexText_Page2,
        .pokemonScale = 312,
        .pokemonOffset = 3,
        .trainerScale = 271,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_FEEBAS] =
    {
        .categoryName = LANGUAGE_STRING("FISH", "POISSON", "PESCE", "PEZ", "FISCH"),
        .height = 6,
        .weight = 74,
        .descriptionPage1 = sFeebasPokedexText_Page1,
        .descriptionPage2 = sFeebasPokedexText_Page2,
        .pokemonScale = 423,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_MILOTIC] =
    {
        .categoryName = LANGUAGE_STRING("TENDER", "TENDRE", "TENEREZZA", "TIERNO", "ZARTHEIT"),
        .height = 62,
        .weight = 1620,
        .descriptionPage1 = sMiloticPokedexText_Page1,
        .descriptionPage2 = sMiloticPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 360,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_CASTFORM] =
    {
        .categoryName = LANGUAGE_STRING("WEATHER", "CLIMAT", "METEO", "CLIMA", "WETTER"),
        .height = 3,
        .weight = 8,
        .descriptionPage1 = sCastformPokedexText_Page1,
        .descriptionPage2 = sCastformPokedexText_Page2,
        .pokemonScale = 435,
        .pokemonOffset = -5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_KECLEON] =
    {
        .categoryName = LANGUAGE_STRING("COLOR SWAP", "MULTICOLOR", "MUTACOLORE", "CAMALEÓNICO", "FARBENSPIEL"),
        .height = 10,
        .weight = 220,
        .descriptionPage1 = sKecleonPokedexText_Page1,
        .descriptionPage2 = sKecleonPokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHUPPET] =
    {
        .categoryName = LANGUAGE_STRING("PUPPET", "POUPEE", "PUPAZZO", "TÍTERE", "PUPPE"),
        .height = 6,
        .weight = 23,
        .descriptionPage1 = sShuppetPokedexText_Page1,
        .descriptionPage2 = sShuppetPokedexText_Page2,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BANETTE] =
    {
        .categoryName = LANGUAGE_STRING("MARIONETTE", "MARIONETTE", "MARIONETTA", "MARIONETA", "MARIONETTE"),
        .height = 11,
        .weight = 125,
        .descriptionPage1 = sBanettePokedexText_Page1,
        .descriptionPage2 = sBanettePokedexText_Page2,
        .pokemonScale = 262,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUSKULL] =
    {
        .categoryName = LANGUAGE_STRING("REQUIEM", "REQUIEM", "REQUIEM", "RÉQUIEM", "REQUIEM"),
        .height = 8,
        .weight = 150,
        .descriptionPage1 = sDuskullPokedexText_Page1,
        .descriptionPage2 = sDuskullPokedexText_Page2,
        .pokemonScale = 406,
        .pokemonOffset = -4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DUSCLOPS] =
    {
        .categoryName = LANGUAGE_STRING("BECKON", "APPEL", "IPNOSGUARDO", "ATRAYENTE", "WINK"),
        .height = 16,
        .weight = 306,
        .descriptionPage1 = sDusclopsPokedexText_Page1,
        .descriptionPage2 = sDusclopsPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 299,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_TROPIUS] =
    {
        .categoryName = LANGUAGE_STRING("FRUIT", "FRUIT", "FRUTTO", "FRUTO", "OBST"),
        .height = 20,
        .weight = 1000,
        .descriptionPage1 = sTropiusPokedexText_Page1,
        .descriptionPage2 = sTropiusPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 344,
        .trainerOffset = 7,
    },

    [NATIONAL_DEX_CHIMECHO] =
    {
        .categoryName = LANGUAGE_STRING("WIND CHIME", "CARILLON", "VENCAMPANA", "SONIDO AIRE", "WINDSPIEL"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = sChimechoPokedexText_Page1,
        .descriptionPage2 = sChimechoPokedexText_Page2,
        .pokemonScale = 505,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_ABSOL] =
    {
        .categoryName = LANGUAGE_STRING("DISASTER", "DESASTRE", "CATASTROFE", "CATÁSTROFE", "DESASTER"),
        .height = 12,
        .weight = 470,
        .descriptionPage1 = sAbsolPokedexText_Page1,
        .descriptionPage2 = sAbsolPokedexText_Page2,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WYNAUT] =
    {
        .categoryName = LANGUAGE_STRING("BRIGHT", "RAVI", "BRILLANTE", "RADIANTE", "STRAHLEKIND"),
        .height = 6,
        .weight = 140,
        .descriptionPage1 = sWynautPokedexText_Page1,
        .descriptionPage2 = sWynautPokedexText_Page2,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SNORUNT] =
    {
        .categoryName = LANGUAGE_STRING("SNOW HAT", "CAPUCHE", "CAPPELNEVE", "GORRO NIEVE", "SCHNEEHUT"),
        .height = 7,
        .weight = 168,
        .descriptionPage1 = sSnoruntPokedexText_Page1,
        .descriptionPage2 = sSnoruntPokedexText_Page2,
        .pokemonScale = 380,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GLALIE] =
    {
        .categoryName = LANGUAGE_STRING("FACE", "FACE", "TUTTOMUSO", "CARA", "ANTLITZ"),
        .height = 15,
        .weight = 2565,
        .descriptionPage1 = sGlaliePokedexText_Page1,
        .descriptionPage2 = sGlaliePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 344,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SPHEAL] =
    {
        .categoryName = LANGUAGE_STRING("CLAP", "CLAP CLAP", "ROTOLANTE", "APLAUSO", "APPLAUS"),
        .height = 8,
        .weight = 395,
        .descriptionPage1 = sSphealPokedexText_Page1,
        .descriptionPage2 = sSphealPokedexText_Page2,
        .pokemonScale = 315,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SEALEO] =
    {
        .categoryName = LANGUAGE_STRING("BALL ROLL", "ROULE BOULE", "ROTAPALLA", "RODABOLA", "SPIELBALL"),
        .height = 11,
        .weight = 876,
        .descriptionPage1 = sSealeoPokedexText_Page1,
        .descriptionPage2 = sSealeoPokedexText_Page2,
        .pokemonScale = 338,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_WALREIN] =
    {
        .categoryName = LANGUAGE_STRING("ICE BREAK", "BRISE GLACE", "SPACCAGELO", "ROMPEHIELO", "EISBRECHER"),
        .height = 14,
        .weight = 1506,
        .descriptionPage1 = sWalreinPokedexText_Page1,
        .descriptionPage2 = sWalreinPokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_CLAMPERL] =
    {
        .categoryName = LANGUAGE_STRING("BIVALVE", "BIVALVE", "BIVALVE", "BIVALVO", "MUSCHEL"),
        .height = 4,
        .weight = 525,
        .descriptionPage1 = sClamperlPokedexText_Page1,
        .descriptionPage2 = sClamperlPokedexText_Page2,
        .pokemonScale = 691,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_HUNTAIL] =
    {
        .categoryName = LANGUAGE_STRING("DEEP SEA", "ABYSSE", "ABISSI", "ABISAL", "TIEFSEE"),
        .height = 17,
        .weight = 270,
        .descriptionPage1 = sHuntailPokedexText_Page1,
        .descriptionPage2 = sHuntailPokedexText_Page2,
        .pokemonScale = 307,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_GOREBYSS] =
    {
        .categoryName = LANGUAGE_STRING("SOUTH SEA", "MER DU SUD", "SUDMARINO", "MAR DEL SUR", "SÜDSEE"),
        .height = 18,
        .weight = 226,
        .descriptionPage1 = sGorebyssPokedexText_Page1,
        .descriptionPage2 = sGorebyssPokedexText_Page2,
        .pokemonScale = 278,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_RELICANTH] =
    {
        .categoryName = LANGUAGE_STRING("LONGEVITY", "LONGEVITE", "LONGEVITÀ", "LONGEVO", "BESTAND"),
        .height = 10,
        .weight = 234,
        .descriptionPage1 = sRelicanthPokedexText_Page1,
        .descriptionPage2 = sRelicanthPokedexText_Page2,
        .pokemonScale = 316,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LUVDISC] =
    {
        .categoryName = LANGUAGE_STRING("RENDEZVOUS", "RENDEZVOUS", "RENDEZVOUS", "CITA", "RENDEZVOUS"),
        .height = 6,
        .weight = 87,
        .descriptionPage1 = sLuvdiscPokedexText_Page1,
        .descriptionPage2 = sLuvdiscPokedexText_Page2,
        .pokemonScale = 371,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BAGON] =
    {
        .categoryName = LANGUAGE_STRING("ROCK HEAD", "TETE DE ROC", "ROCCIOTESTA", "CABEZA ROCA", "STEINHAUPT"),
        .height = 6,
        .weight = 421,
        .descriptionPage1 = sBagonPokedexText_Page1,
        .descriptionPage2 = sBagonPokedexText_Page2,
        .pokemonScale = 448,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SHELGON] =
    {
        .categoryName = LANGUAGE_STRING("ENDURANCE", "ENDURANT", "RESISTENZA", "RESISTENCIA", "DURCHSTEHER"),
        .height = 11,
        .weight = 1105,
        .descriptionPage1 = sShelgonPokedexText_Page1,
        .descriptionPage2 = sShelgonPokedexText_Page2,
        .pokemonScale = 311,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_SALAMENCE] =
    {
        .categoryName = LANGUAGE_STRING("DRAGON", "DRAGON", "DRAGO", "DRAGÓN", "DRACHE"),
        .height = 15,
        .weight = 1026,
        .descriptionPage1 = sSalamencePokedexText_Page1,
        .descriptionPage2 = sSalamencePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_BELDUM] =
    {
        .categoryName = LANGUAGE_STRING("IRON BALL", "BOULEFER", "FERROSFERA", "BOLA HIERRO", "EISENKUGEL"),
        .height = 6,
        .weight = 952,
        .descriptionPage1 = sBeldumPokedexText_Page1,
        .descriptionPage2 = sBeldumPokedexText_Page2,
        .pokemonScale = 414,
        .pokemonOffset = -1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_METANG] =
    {
        .categoryName = LANGUAGE_STRING("IRON CLAW", "PINCEFER", "FERRUNGHIA", "GARRAHIERRO", "EISENKLAUE"),
        .height = 12,
        .weight = 2025,
        .descriptionPage1 = sMetangPokedexText_Page1,
        .descriptionPage2 = sMetangPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_METAGROSS] =
    {
        .categoryName = LANGUAGE_STRING("IRON LEG", "PATTEFER", "FERRARTO", "PATA HIERRO", "EISENFUSS"),
        .height = 16,
        .weight = 5500,
        .descriptionPage1 = sMetagrossPokedexText_Page1,
        .descriptionPage2 = sMetagrossPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 447,
        .trainerOffset = 9,
    },

    [NATIONAL_DEX_REGIROCK] =
    {
        .categoryName = LANGUAGE_STRING("ROCK PEAK", "PIC ROCHEUX", "PICCO", "PICO ROCA", "STEINGIPFEL"),
        .height = 17,
        .weight = 2300,
        .descriptionPage1 = sRegirockPokedexText_Page1,
        .descriptionPage2 = sRegirockPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 309,
        .trainerOffset = 1,
    },

    [NATIONAL_DEX_REGICE] =
    {
        .categoryName = LANGUAGE_STRING("ICEBERG", "ICEBERG", "ICEBERG", "ICEBERG", "EISBERG"),
        .height = 18,
        .weight = 1750,
        .descriptionPage1 = sRegicePokedexText_Page1,
        .descriptionPage2 = sRegicePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 2,
    },

    [NATIONAL_DEX_REGISTEEL] =
    {
        .categoryName = LANGUAGE_STRING("IRON", "FER", "FERRO", "HIERRO", "EISEN"),
        .height = 19,
        .weight = 2050,
        .descriptionPage1 = sRegisteelPokedexText_Page1,
        .descriptionPage2 = sRegisteelPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 359,
        .trainerOffset = 6,
    },

    [NATIONAL_DEX_LATIAS] =
    {
        .categoryName = LANGUAGE_STRING("EON", "EON", "EONE", "EÓN", "ÄON"),
        .height = 14,
        .weight = 400,
        .descriptionPage1 = sLatiasPokedexText_Page1,
        .descriptionPage2 = sLatiasPokedexText_Page2,
        .pokemonScale = 304,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_LATIOS] =
    {
        .categoryName = LANGUAGE_STRING("EON", "EON", "EONE", "EÓN", "ÄON"),
        .height = 20,
        .weight = 600,
        .descriptionPage1 = sLatiosPokedexText_Page1,
        .descriptionPage2 = sLatiosPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 294,
        .trainerOffset = 3,
    },

    [NATIONAL_DEX_KYOGRE] =
    {
        .categoryName = LANGUAGE_STRING("SEA BASIN", "BASSINMARIN", "OCEANO", "CUENCA MAR", "SEEGRÜNDLER"),
        .height = 45,
        .weight = 3520,
        .descriptionPage1 = sKyogrePokedexText_Page1,
        .descriptionPage2 = sKyogrePokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 614,
        .trainerOffset = 13,
    },

    [NATIONAL_DEX_GROUDON] =
    {
        .categoryName = LANGUAGE_STRING("CONTINENT", "CONTINENT", "CONTINENTE", "CONTINENTE", "KONTINENT"),
        .height = 35,
        .weight = 9500,
        .descriptionPage1 = sGroudonPokedexText_Page1,
        .descriptionPage2 = sGroudonPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 515,
        .trainerOffset = 14,
    },

    [NATIONAL_DEX_RAYQUAZA] =
    {
        .categoryName = LANGUAGE_STRING("SKY HIGH", "CIEUX", "STRATOSFERA", "CIELO", "HIMMELHOCH"),
        .height = 70,
        .weight = 2065,
        .descriptionPage1 = sRayquazaPokedexText_Page1,
        .descriptionPage2 = sRayquazaPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 448,
        .trainerOffset = 12,
    },

    [NATIONAL_DEX_JIRACHI] =
    {
        .categoryName = LANGUAGE_STRING("WISH", "SOUHAIT", "DESIDERIO", "DESEO", "WÜNSCHER"),
        .height = 3,
        .weight = 11,
        .descriptionPage1 = sJirachiPokedexText_Page1,
        .descriptionPage2 = sJirachiPokedexText_Page2,
        .pokemonScale = 608,
        .pokemonOffset = -8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },

    [NATIONAL_DEX_DEOXYS] =
    {
        .categoryName = LANGUAGE_STRING("DNA", "ADN", "DNA", "ADN", "DNS"),
        .height = 17,
        .weight = 608,
        .descriptionPage1 = sDeoxysPokedexText_Page1,
        .descriptionPage2 = sDeoxysPokedexText_Page2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 290,
        .trainerOffset = 2,
    },
};
