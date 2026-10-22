
const struct PokedexEntry gPokedexEntries[] =
{
    [NATIONAL_DEX_NONE] =
    {
        // Dummy
        .categoryName = _("UNBEKANNT"),
        .height = 0,
        .weight = 0,
        .descriptionPage1 = DexDescription_Dummy_1,
        .descriptionPage2 = DexDescription_Dummy_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BULBASAUR] =
    {
        // Bisasam
        .categoryName = _("SAMEN"),
        .height = 7,
        .weight = 69,
        .descriptionPage1 = DexDescription_Bisasam_1,
        .descriptionPage2 = DexDescription_Bisasam_2,
        .pokemonScale = 356,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_IVYSAUR] =
    {
        // Bisaknosp
        .categoryName = _("SAMEN"),
        .height = 10,
        .weight = 130,
        .descriptionPage1 = DexDescription_Bisaknosp_1,
        .descriptionPage2 = DexDescription_Bisaknosp_2,
        .pokemonScale = 335,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VENUSAUR] =
    {
        // Bisaflor
        .categoryName = _("SAMEN"),
        .height = 20,
        .weight = 1000,
        .descriptionPage1 = DexDescription_Bisaflor_1,
        .descriptionPage2 = DexDescription_Bisaflor_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 388,
        .trainerOffset = 6,
    },
    [NATIONAL_DEX_CHARMANDER] =
    {
        // Glumanda
        .categoryName = _("ECHSE"),
        .height = 6,
        .weight = 85,
        .descriptionPage1 = DexDescription_Glumanda_1,
        .descriptionPage2 = DexDescription_Glumanda_2,
        .pokemonScale = 444,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CHARMELEON] =
    {
        // Glutexo
        .categoryName = _("FLAMME"),
        .height = 11,
        .weight = 190,
        .descriptionPage1 = DexDescription_Glutexo_1,
        .descriptionPage2 = DexDescription_Glutexo_2,
        .pokemonScale = 302,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CHARIZARD] =
    {
        // Glurak
        .categoryName = _("FLAMME"),
        .height = 17,
        .weight = 905,
        .descriptionPage1 = DexDescription_Glurak_1,
        .descriptionPage2 = DexDescription_Glurak_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 302,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_SQUIRTLE] =
    {
        // Schiggy
        .categoryName = _("MINIKRÖTE"),
        .height = 5,
        .weight = 90,
        .descriptionPage1 = DexDescription_Schiggy_1,
        .descriptionPage2 = DexDescription_Schiggy_2,
        .pokemonScale = 412,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WARTORTLE] =
    {
        // Schillok
        .categoryName = _("KRÖTE"),
        .height = 10,
        .weight = 225,
        .descriptionPage1 = DexDescription_Schillok_1,
        .descriptionPage2 = DexDescription_Schillok_2,
        .pokemonScale = 332,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BLASTOISE] =
    {
        // Turtok
        .categoryName = _("PANZERTIER"),
        .height = 16,
        .weight = 855,
        .descriptionPage1 = DexDescription_Turtok_1,
        .descriptionPage2 = DexDescription_Turtok_2,
        .pokemonScale = 256,
        .pokemonOffset = 65535,
        .trainerScale = 293,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_CATERPIE] =
    {
        // Raupy
        .categoryName = _("WURM"),
        .height = 3,
        .weight = 29,
        .descriptionPage1 = DexDescription_Raupy_1,
        .descriptionPage2 = DexDescription_Raupy_2,
        .pokemonScale = 549,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_METAPOD] =
    {
        // Safcon
        .categoryName = _("KOKON"),
        .height = 7,
        .weight = 99,
        .descriptionPage1 = DexDescription_Safcon_1,
        .descriptionPage2 = DexDescription_Safcon_2,
        .pokemonScale = 350,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BUTTERFREE] =
    {
        // Smettbo
        .categoryName = _("FALTER"),
        .height = 11,
        .weight = 320,
        .descriptionPage1 = DexDescription_Smettbo_1,
        .descriptionPage2 = DexDescription_Smettbo_2,
        .pokemonScale = 312,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WEEDLE] =
    {
        // Hornliu
        .categoryName = _("RAUPE"),
        .height = 3,
        .weight = 32,
        .descriptionPage1 = DexDescription_Hornliu_1,
        .descriptionPage2 = DexDescription_Hornliu_2,
        .pokemonScale = 455,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KAKUNA] =
    {
        // Kokuna
        .categoryName = _("KOKON"),
        .height = 6,
        .weight = 100,
        .descriptionPage1 = DexDescription_Kokuna_1,
        .descriptionPage2 = DexDescription_Kokuna_2,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BEEDRILL] =
    {
        // Bibor
        .categoryName = _("GIFTBIENE"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = DexDescription_Bibor_1,
        .descriptionPage2 = DexDescription_Bibor_2,
        .pokemonScale = 366,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PIDGEY] =
    {
        // Taubsi
        .categoryName = _("KLEINVOGEL"),
        .height = 3,
        .weight = 18,
        .descriptionPage1 = DexDescription_Taubsi_1,
        .descriptionPage2 = DexDescription_Taubsi_2,
        .pokemonScale = 508,
        .pokemonOffset = 65533,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PIDGEOTTO] =
    {
        // Tauboga
        .categoryName = _("VOGEL"),
        .height = 11,
        .weight = 300,
        .descriptionPage1 = DexDescription_Tauboga_1,
        .descriptionPage2 = DexDescription_Tauboga_2,
        .pokemonScale = 331,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PIDGEOT] =
    {
        // Tauboss
        .categoryName = _("VOGEL"),
        .height = 15,
        .weight = 395,
        .descriptionPage1 = DexDescription_Tauboss_1,
        .descriptionPage2 = DexDescription_Tauboss_2,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RATTATA] =
    {
        // Rattfratz
        .categoryName = _("MAUS"),
        .height = 3,
        .weight = 35,
        .descriptionPage1 = DexDescription_Rattfratz_1,
        .descriptionPage2 = DexDescription_Rattfratz_2,
        .pokemonScale = 481,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RATICATE] =
    {
        // Rattikarl
        .categoryName = _("MAUS"),
        .height = 7,
        .weight = 185,
        .descriptionPage1 = DexDescription_Rattikarl_1,
        .descriptionPage2 = DexDescription_Rattikarl_2,
        .pokemonScale = 459,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SPEAROW] =
    {
        // Habitak
        .categoryName = _("KLEINVOGEL"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = DexDescription_Habitak_1,
        .descriptionPage2 = DexDescription_Habitak_2,
        .pokemonScale = 571,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FEAROW] =
    {
        // Ibitak
        .categoryName = _("PICKVOGEL"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = DexDescription_Ibitak_1,
        .descriptionPage2 = DexDescription_Ibitak_2,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_EKANS] =
    {
        // Rettan
        .categoryName = _("SCHLANGE"),
        .height = 20,
        .weight = 69,
        .descriptionPage1 = DexDescription_Rettan_1,
        .descriptionPage2 = DexDescription_Rettan_2,
        .pokemonScale = 298,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ARBOK] =
    {
        // Arbok
        .categoryName = _("KOBRA"),
        .height = 35,
        .weight = 650,
        .descriptionPage1 = DexDescription_Arbok_1,
        .descriptionPage2 = DexDescription_Arbok_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 296,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_PIKACHU] =
    {
        // Pikachu
        .categoryName = _("MAUS"),
        .height = 4,
        .weight = 60,
        .descriptionPage1 = DexDescription_Pikachu_1,
        .descriptionPage2 = DexDescription_Pikachu_2,
        .pokemonScale = 479,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RAICHU] =
    {
        // Raichu
        .categoryName = _("MAUS"),
        .height = 8,
        .weight = 300,
        .descriptionPage1 = DexDescription_Raichu_1,
        .descriptionPage2 = DexDescription_Raichu_2,
        .pokemonScale = 426,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SANDSHREW] =
    {
        // Sandan
        .categoryName = _("MAUS"),
        .height = 6,
        .weight = 120,
        .descriptionPage1 = DexDescription_Sandan_1,
        .descriptionPage2 = DexDescription_Sandan_2,
        .pokemonScale = 365,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SANDSLASH] =
    {
        // Sandamer
        .categoryName = _("MAUS"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = DexDescription_Sandamer_1,
        .descriptionPage2 = DexDescription_Sandamer_2,
        .pokemonScale = 341,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NIDORAN_F] =
    {
        // Nidoran♀
        .categoryName = _("GIFTDORN"),
        .height = 4,
        .weight = 70,
        .descriptionPage1 = DexDescription_NidoranF_1,
        .descriptionPage2 = DexDescription_NidoranF_2,
        .pokemonScale = 488,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NIDORINA] =
    {
        // Nidorina
        .categoryName = _("GIFTDORN"),
        .height = 8,
        .weight = 200,
        .descriptionPage1 = DexDescription_Nidorina_1,
        .descriptionPage2 = DexDescription_Nidorina_2,
        .pokemonScale = 381,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NIDOQUEEN] =
    {
        // Nidoqueen
        .categoryName = _("BOHRER"),
        .height = 13,
        .weight = 600,
        .descriptionPage1 = DexDescription_Nidoqueen_1,
        .descriptionPage2 = DexDescription_Nidoqueen_2,
        .pokemonScale = 293,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NIDORAN_M] =
    {
        // Nidoran♂
        .categoryName = _("GIFTDORN"),
        .height = 5,
        .weight = 90,
        .descriptionPage1 = DexDescription_NidoranM_1,
        .descriptionPage2 = DexDescription_NidoranM_2,
        .pokemonScale = 511,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NIDORINO] =
    {
        // Nidorino
        .categoryName = _("GIFTDORN"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = DexDescription_Nidorino_1,
        .descriptionPage2 = DexDescription_Nidorino_2,
        .pokemonScale = 408,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NIDOKING] =
    {
        // Nidoking
        .categoryName = _("BOHRER"),
        .height = 14,
        .weight = 620,
        .descriptionPage1 = DexDescription_Nidoking_1,
        .descriptionPage2 = DexDescription_Nidoking_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CLEFAIRY] =
    {
        // Piepi
        .categoryName = _("FEE"),
        .height = 6,
        .weight = 75,
        .descriptionPage1 = DexDescription_Piepi_1,
        .descriptionPage2 = DexDescription_Piepi_2,
        .pokemonScale = 441,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CLEFABLE] =
    {
        // Pixi
        .categoryName = _("FEE"),
        .height = 13,
        .weight = 400,
        .descriptionPage1 = DexDescription_Pixi_1,
        .descriptionPage2 = DexDescription_Pixi_2,
        .pokemonScale = 256,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VULPIX] =
    {
        // Vulpix
        .categoryName = _("FUCHS"),
        .height = 6,
        .weight = 99,
        .descriptionPage1 = DexDescription_Vulpix_1,
        .descriptionPage2 = DexDescription_Vulpix_2,
        .pokemonScale = 542,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NINETALES] =
    {
        // Vulnona
        .categoryName = _("FUCHS"),
        .height = 11,
        .weight = 199,
        .descriptionPage1 = DexDescription_Vulnona_1,
        .descriptionPage2 = DexDescription_Vulnona_2,
        .pokemonScale = 339,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_JIGGLYPUFF] =
    {
        // Pummeluff
        .categoryName = _("BALLON"),
        .height = 5,
        .weight = 55,
        .descriptionPage1 = DexDescription_Pummeluff_1,
        .descriptionPage2 = DexDescription_Pummeluff_2,
        .pokemonScale = 433,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WIGGLYTUFF] =
    {
        // Knuddeluff
        .categoryName = _("BALLON"),
        .height = 10,
        .weight = 120,
        .descriptionPage1 = DexDescription_Knuddeluff_1,
        .descriptionPage2 = DexDescription_Knuddeluff_2,
        .pokemonScale = 328,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ZUBAT] =
    {
        // Zubat
        .categoryName = _("FLEDERMAUS"),
        .height = 8,
        .weight = 75,
        .descriptionPage1 = DexDescription_Zubat_1,
        .descriptionPage2 = DexDescription_Zubat_2,
        .pokemonScale = 362,
        .pokemonOffset = 65531,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GOLBAT] =
    {
        // Golbat
        .categoryName = _("FLEDERMAUS"),
        .height = 16,
        .weight = 550,
        .descriptionPage1 = DexDescription_Golbat_1,
        .descriptionPage2 = DexDescription_Golbat_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ODDISH] =
    {
        // Myrapla
        .categoryName = _("UNKRAUT"),
        .height = 5,
        .weight = 54,
        .descriptionPage1 = DexDescription_Myrapla_1,
        .descriptionPage2 = DexDescription_Myrapla_2,
        .pokemonScale = 423,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GLOOM] =
    {
        // Duflor
        .categoryName = _("UNKRAUT"),
        .height = 8,
        .weight = 86,
        .descriptionPage1 = DexDescription_Duflor_1,
        .descriptionPage2 = DexDescription_Duflor_2,
        .pokemonScale = 329,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VILEPLUME] =
    {
        // Giflor
        .categoryName = _("BLUME"),
        .height = 12,
        .weight = 186,
        .descriptionPage1 = DexDescription_Giflor_1,
        .descriptionPage2 = DexDescription_Giflor_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PARAS] =
    {
        // Paras
        .categoryName = _("PILZ"),
        .height = 3,
        .weight = 54,
        .descriptionPage1 = DexDescription_Paras_1,
        .descriptionPage2 = DexDescription_Paras_2,
        .pokemonScale = 593,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PARASECT] =
    {
        // Parasek
        .categoryName = _("PILZ"),
        .height = 10,
        .weight = 295,
        .descriptionPage1 = DexDescription_Parasek_1,
        .descriptionPage2 = DexDescription_Parasek_2,
        .pokemonScale = 307,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VENONAT] =
    {
        // Bluzuk
        .categoryName = _("INSEKT"),
        .height = 10,
        .weight = 300,
        .descriptionPage1 = DexDescription_Bluzuk_1,
        .descriptionPage2 = DexDescription_Bluzuk_2,
        .pokemonScale = 360,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 65535,
    },
    [NATIONAL_DEX_VENOMOTH] =
    {
        // Omot
        .categoryName = _("GIFTMOTTE"),
        .height = 15,
        .weight = 125,
        .descriptionPage1 = DexDescription_Omot_1,
        .descriptionPage2 = DexDescription_Omot_2,
        .pokemonScale = 285,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_DIGLETT] =
    {
        // Digda
        .categoryName = _("MAULWURF"),
        .height = 2,
        .weight = 8,
        .descriptionPage1 = DexDescription_Digda_1,
        .descriptionPage2 = DexDescription_Digda_2,
        .pokemonScale = 833,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DUGTRIO] =
    {
        // Digdri
        .categoryName = _("MAULWURF"),
        .height = 7,
        .weight = 333,
        .descriptionPage1 = DexDescription_Digdri_1,
        .descriptionPage2 = DexDescription_Digdri_2,
        .pokemonScale = 406,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MEOWTH] =
    {
        // Mauzi
        .categoryName = _("KATZE"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = DexDescription_Mauzi_1,
        .descriptionPage2 = DexDescription_Mauzi_2,
        .pokemonScale = 480,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PERSIAN] =
    {
        // Snobilikat
        .categoryName = _("RASSEKATZE"),
        .height = 10,
        .weight = 320,
        .descriptionPage1 = DexDescription_Snobilikat_1,
        .descriptionPage2 = DexDescription_Snobilikat_2,
        .pokemonScale = 320,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PSYDUCK] =
    {
        // Enton
        .categoryName = _("ENTE"),
        .height = 8,
        .weight = 196,
        .descriptionPage1 = DexDescription_Enton_1,
        .descriptionPage2 = DexDescription_Enton_2,
        .pokemonScale = 369,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GOLDUCK] =
    {
        // Entoron
        .categoryName = _("ENTE"),
        .height = 17,
        .weight = 766,
        .descriptionPage1 = DexDescription_Entoron_1,
        .descriptionPage2 = DexDescription_Entoron_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 273,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_MANKEY] =
    {
        // Menki
        .categoryName = _("SCHW./ AFFE"),
        .height = 5,
        .weight = 280,
        .descriptionPage1 = DexDescription_Menki_1,
        .descriptionPage2 = DexDescription_Menki_2,
        .pokemonScale = 404,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PRIMEAPE] =
    {
        // Rasaff
        .categoryName = _("SCHW./ AFFE"),
        .height = 10,
        .weight = 320,
        .descriptionPage1 = DexDescription_Rasaff_1,
        .descriptionPage2 = DexDescription_Rasaff_2,
        .pokemonScale = 326,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GROWLITHE] =
    {
        // Fukano
        .categoryName = _("HUND"),
        .height = 7,
        .weight = 190,
        .descriptionPage1 = DexDescription_Fukano_1,
        .descriptionPage2 = DexDescription_Fukano_2,
        .pokemonScale = 346,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ARCANINE] =
    {
        // Arkani
        .categoryName = _("LEGENDÄR"),
        .height = 19,
        .weight = 1550,
        .descriptionPage1 = DexDescription_Arkani_1,
        .descriptionPage2 = DexDescription_Arkani_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 4,
    },
    [NATIONAL_DEX_POLIWAG] =
    {
        // Quapsel
        .categoryName = _("KAULQUAPPE"),
        .height = 6,
        .weight = 124,
        .descriptionPage1 = DexDescription_Quapsel_1,
        .descriptionPage2 = DexDescription_Quapsel_2,
        .pokemonScale = 369,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_POLIWHIRL] =
    {
        // Quaputzi
        .categoryName = _("KAULQUAPPE"),
        .height = 10,
        .weight = 200,
        .descriptionPage1 = DexDescription_Quaputzi_1,
        .descriptionPage2 = DexDescription_Quaputzi_2,
        .pokemonScale = 288,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_POLIWRATH] =
    {
        // Quappo
        .categoryName = _("KAULQUAPPE"),
        .height = 13,
        .weight = 540,
        .descriptionPage1 = DexDescription_Quappo_1,
        .descriptionPage2 = DexDescription_Quappo_2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ABRA] =
    {
        // Abra
        .categoryName = _("PSI"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = DexDescription_Abra_1,
        .descriptionPage2 = DexDescription_Abra_2,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KADABRA] =
    {
        // Kadabra
        .categoryName = _("PSI"),
        .height = 13,
        .weight = 565,
        .descriptionPage1 = DexDescription_Kadabra_1,
        .descriptionPage2 = DexDescription_Kadabra_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ALAKAZAM] =
    {
        // Simsala
        .categoryName = _("PSI"),
        .height = 15,
        .weight = 480,
        .descriptionPage1 = DexDescription_Simsala_1,
        .descriptionPage2 = DexDescription_Simsala_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MACHOP] =
    {
        // Machollo
        .categoryName = _("KRAFTPROTZ"),
        .height = 8,
        .weight = 195,
        .descriptionPage1 = DexDescription_Machollo_1,
        .descriptionPage2 = DexDescription_Machollo_2,
        .pokemonScale = 342,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MACHOKE] =
    {
        // Maschock
        .categoryName = _("KRAFTPROTZ"),
        .height = 15,
        .weight = 705,
        .descriptionPage1 = DexDescription_Maschock_1,
        .descriptionPage2 = DexDescription_Maschock_2,
        .pokemonScale = 323,
        .pokemonOffset = 9,
        .trainerScale = 257,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MACHAMP] =
    {
        // Machomei
        .categoryName = _("KRAFTPROTZ"),
        .height = 16,
        .weight = 1300,
        .descriptionPage1 = DexDescription_Machomei_1,
        .descriptionPage2 = DexDescription_Machomei_2,
        .pokemonScale = 280,
        .pokemonOffset = 1,
        .trainerScale = 269,
        .trainerOffset = 65535,
    },
    [NATIONAL_DEX_BELLSPROUT] =
    {
        // Knofensa
        .categoryName = _("BLUME"),
        .height = 7,
        .weight = 40,
        .descriptionPage1 = DexDescription_Knofensa_1,
        .descriptionPage2 = DexDescription_Knofensa_2,
        .pokemonScale = 354,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WEEPINBELL] =
    {
        // Ultrigaria
        .categoryName = _("FLIEGENTOT"),
        .height = 10,
        .weight = 64,
        .descriptionPage1 = DexDescription_Ultrigaria_1,
        .descriptionPage2 = DexDescription_Ultrigaria_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VICTREEBEL] =
    {
        // Sarzenia
        .categoryName = _("FLIEGENTOT"),
        .height = 17,
        .weight = 155,
        .descriptionPage1 = DexDescription_Sarzenia_1,
        .descriptionPage2 = DexDescription_Sarzenia_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 312,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_TENTACOOL] =
    {
        // Tentacha
        .categoryName = _("QUALLE"),
        .height = 9,
        .weight = 455,
        .descriptionPage1 = DexDescription_Tentacha_1,
        .descriptionPage2 = DexDescription_Tentacha_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TENTACRUEL] =
    {
        // Tentoxa
        .categoryName = _("QUALLE"),
        .height = 16,
        .weight = 550,
        .descriptionPage1 = DexDescription_Tentoxa_1,
        .descriptionPage2 = DexDescription_Tentoxa_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 312,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_GEODUDE] =
    {
        // Kleinstein
        .categoryName = _("GESTEIN"),
        .height = 4,
        .weight = 200,
        .descriptionPage1 = DexDescription_Kleinstein_1,
        .descriptionPage2 = DexDescription_Kleinstein_2,
        .pokemonScale = 347,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GRAVELER] =
    {
        // Georok
        .categoryName = _("GESTEIN"),
        .height = 10,
        .weight = 1050,
        .descriptionPage1 = DexDescription_Georok_1,
        .descriptionPage2 = DexDescription_Georok_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GOLEM] =
    {
        // Geowaz
        .categoryName = _("URGESTEIN"),
        .height = 14,
        .weight = 3000,
        .descriptionPage1 = DexDescription_Geowaz_1,
        .descriptionPage2 = DexDescription_Geowaz_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 296,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_PONYTA] =
    {
        // Ponita
        .categoryName = _("FEUERPFERD"),
        .height = 10,
        .weight = 300,
        .descriptionPage1 = DexDescription_Ponita_1,
        .descriptionPage2 = DexDescription_Ponita_2,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RAPIDASH] =
    {
        // Gallopa
        .categoryName = _("FEUERPFERD"),
        .height = 17,
        .weight = 950,
        .descriptionPage1 = DexDescription_Gallopa_1,
        .descriptionPage2 = DexDescription_Gallopa_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 289,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_SLOWPOKE] =
    {
        // Flegmon
        .categoryName = _("SCHNARCHER"),
        .height = 12,
        .weight = 360,
        .descriptionPage1 = DexDescription_Flegmon_1,
        .descriptionPage2 = DexDescription_Flegmon_2,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SLOWBRO] =
    {
        // Lahmus
        .categoryName = _("SYMBIOSE"),
        .height = 16,
        .weight = 785,
        .descriptionPage1 = DexDescription_Lahmus_1,
        .descriptionPage2 = DexDescription_Lahmus_2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 296,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_MAGNEMITE] =
    {
        // Magnetilo
        .categoryName = _("MAGNET"),
        .height = 3,
        .weight = 60,
        .descriptionPage1 = DexDescription_Magnetilo_1,
        .descriptionPage2 = DexDescription_Magnetilo_2,
        .pokemonScale = 288,
        .pokemonOffset = 65527,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAGNETON] =
    {
        // Magneton
        .categoryName = _("MAGNET"),
        .height = 10,
        .weight = 600,
        .descriptionPage1 = DexDescription_Magneton_1,
        .descriptionPage2 = DexDescription_Magneton_2,
        .pokemonScale = 292,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FARFETCHD] =
    {
        // Porenta
        .categoryName = _("WILDENTE"),
        .height = 8,
        .weight = 150,
        .descriptionPage1 = DexDescription_Porenta_1,
        .descriptionPage2 = DexDescription_Porenta_2,
        .pokemonScale = 330,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_DODUO] =
    {
        // Dodu
        .categoryName = _("DUOVOGEL"),
        .height = 14,
        .weight = 392,
        .descriptionPage1 = DexDescription_Dodu_1,
        .descriptionPage2 = DexDescription_Dodu_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 65535,
    },
    [NATIONAL_DEX_DODRIO] =
    {
        // Dodri
        .categoryName = _("TRIVOGEL"),
        .height = 18,
        .weight = 852,
        .descriptionPage1 = DexDescription_Dodri_1,
        .descriptionPage2 = DexDescription_Dodri_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SEEL] =
    {
        // Jurob
        .categoryName = _("SEEHUND"),
        .height = 11,
        .weight = 900,
        .descriptionPage1 = DexDescription_Jurob_1,
        .descriptionPage2 = DexDescription_Jurob_2,
        .pokemonScale = 297,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DEWGONG] =
    {
        // Jugong
        .categoryName = _("SEEHUND"),
        .height = 17,
        .weight = 1200,
        .descriptionPage1 = DexDescription_Jugong_1,
        .descriptionPage2 = DexDescription_Jugong_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 275,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GRIMER] =
    {
        // Sleima
        .categoryName = _("SCHLAMM"),
        .height = 9,
        .weight = 300,
        .descriptionPage1 = DexDescription_Sleima_1,
        .descriptionPage2 = DexDescription_Sleima_2,
        .pokemonScale = 258,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MUK] =
    {
        // Sleimok
        .categoryName = _("SCHLAMM"),
        .height = 12,
        .weight = 300,
        .descriptionPage1 = DexDescription_Sleimok_1,
        .descriptionPage2 = DexDescription_Sleimok_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHELLDER] =
    {
        // Muschas
        .categoryName = _("MUSCHEL"),
        .height = 3,
        .weight = 40,
        .descriptionPage1 = DexDescription_Muschas_1,
        .descriptionPage2 = DexDescription_Muschas_2,
        .pokemonScale = 675,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CLOYSTER] =
    {
        // Austos
        .categoryName = _("MUSCHEL"),
        .height = 15,
        .weight = 1325,
        .descriptionPage1 = DexDescription_Austos_1,
        .descriptionPage2 = DexDescription_Austos_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 269,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_GASTLY] =
    {
        // Nebulak
        .categoryName = _("GAS"),
        .height = 13,
        .weight = 1,
        .descriptionPage1 = DexDescription_Nebulak_1,
        .descriptionPage2 = DexDescription_Nebulak_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HAUNTER] =
    {
        // Alpollo
        .categoryName = _("GAS"),
        .height = 16,
        .weight = 1,
        .descriptionPage1 = DexDescription_Alpollo_1,
        .descriptionPage2 = DexDescription_Alpollo_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 293,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_GENGAR] =
    {
        // Gengar
        .categoryName = _("SCHATTEN"),
        .height = 15,
        .weight = 405,
        .descriptionPage1 = DexDescription_Gengar_1,
        .descriptionPage2 = DexDescription_Gengar_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 302,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_ONIX] =
    {
        // Onix
        .categoryName = _("FELSNATTER"),
        .height = 88,
        .weight = 2100,
        .descriptionPage1 = DexDescription_Onix_1,
        .descriptionPage2 = DexDescription_Onix_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 515,
        .trainerOffset = 14,
    },
    [NATIONAL_DEX_DROWZEE] =
    {
        // Traumato
        .categoryName = _("HYPNOSE"),
        .height = 10,
        .weight = 324,
        .descriptionPage1 = DexDescription_Traumato_1,
        .descriptionPage2 = DexDescription_Traumato_2,
        .pokemonScale = 274,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HYPNO] =
    {
        // Hypno
        .categoryName = _("HYPNOSE"),
        .height = 16,
        .weight = 756,
        .descriptionPage1 = DexDescription_Hypno_1,
        .descriptionPage2 = DexDescription_Hypno_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KRABBY] =
    {
        // Krabby
        .categoryName = _("KRABBE"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = DexDescription_Krabby_1,
        .descriptionPage2 = DexDescription_Krabby_2,
        .pokemonScale = 469,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KINGLER] =
    {
        // Kingler
        .categoryName = _("KNEIFER"),
        .height = 13,
        .weight = 600,
        .descriptionPage1 = DexDescription_Kingler_1,
        .descriptionPage2 = DexDescription_Kingler_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VOLTORB] =
    {
        // Voltobal
        .categoryName = _("BALL"),
        .height = 5,
        .weight = 104,
        .descriptionPage1 = DexDescription_Voltobal_1,
        .descriptionPage2 = DexDescription_Voltobal_2,
        .pokemonScale = 364,
        .pokemonOffset = 65528,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ELECTRODE] =
    {
        // Lektrobal
        .categoryName = _("BALL"),
        .height = 12,
        .weight = 666,
        .descriptionPage1 = DexDescription_Lektrobal_1,
        .descriptionPage2 = DexDescription_Lektrobal_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_EXEGGCUTE] =
    {
        // Owei
        .categoryName = _("EI"),
        .height = 4,
        .weight = 25,
        .descriptionPage1 = DexDescription_Owei_1,
        .descriptionPage2 = DexDescription_Owei_2,
        .pokemonScale = 489,
        .pokemonOffset = 65532,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_EXEGGUTOR] =
    {
        // Kokowei
        .categoryName = _("PALMFRUCHT"),
        .height = 20,
        .weight = 1200,
        .descriptionPage1 = DexDescription_Kokowei_1,
        .descriptionPage2 = DexDescription_Kokowei_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },
    [NATIONAL_DEX_CUBONE] =
    {
        // Tragosso
        .categoryName = _("EINSAM"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = DexDescription_Tragosso_1,
        .descriptionPage2 = DexDescription_Tragosso_2,
        .pokemonScale = 545,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAROWAK] =
    {
        // Knogga
        .categoryName = _("KNOCHENFAN"),
        .height = 10,
        .weight = 450,
        .descriptionPage1 = DexDescription_Knogga_1,
        .descriptionPage2 = DexDescription_Knogga_2,
        .pokemonScale = 293,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HITMONLEE] =
    {
        // Kicklee
        .categoryName = _("KICKER"),
        .height = 15,
        .weight = 498,
        .descriptionPage1 = DexDescription_Kicklee_1,
        .descriptionPage2 = DexDescription_Kicklee_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 259,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_HITMONCHAN] =
    {
        // Nockchan
        .categoryName = _("PUNCHER"),
        .height = 14,
        .weight = 502,
        .descriptionPage1 = DexDescription_Nockchan_1,
        .descriptionPage2 = DexDescription_Nockchan_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 277,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_LICKITUNG] =
    {
        // Schlurp
        .categoryName = _("SCHLECKER"),
        .height = 12,
        .weight = 655,
        .descriptionPage1 = DexDescription_Schlurp_1,
        .descriptionPage2 = DexDescription_Schlurp_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KOFFING] =
    {
        // Smogon
        .categoryName = _("GIFTWOLKE"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = DexDescription_Smogon_1,
        .descriptionPage2 = DexDescription_Smogon_2,
        .pokemonScale = 369,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WEEZING] =
    {
        // Smogmog
        .categoryName = _("GIFTWOLKE"),
        .height = 12,
        .weight = 95,
        .descriptionPage1 = DexDescription_Smogmog_1,
        .descriptionPage2 = DexDescription_Smogmog_2,
        .pokemonScale = 305,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RHYHORN] =
    {
        // Rihorn
        .categoryName = _("STACHLER"),
        .height = 10,
        .weight = 1150,
        .descriptionPage1 = DexDescription_Rihorn_1,
        .descriptionPage2 = DexDescription_Rihorn_2,
        .pokemonScale = 267,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RHYDON] =
    {
        // Rizeros
        .categoryName = _("BOHRER"),
        .height = 19,
        .weight = 1200,
        .descriptionPage1 = DexDescription_Rizeros_1,
        .descriptionPage2 = DexDescription_Rizeros_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 299,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_CHANSEY] =
    {
        // Chaneira
        .categoryName = _("EI"),
        .height = 11,
        .weight = 346,
        .descriptionPage1 = DexDescription_Chaneira_1,
        .descriptionPage2 = DexDescription_Chaneira_2,
        .pokemonScale = 257,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TANGELA] =
    {
        // Tangela
        .categoryName = _("RANKE"),
        .height = 10,
        .weight = 350,
        .descriptionPage1 = DexDescription_Tangela_1,
        .descriptionPage2 = DexDescription_Tangela_2,
        .pokemonScale = 304,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KANGASKHAN] =
    {
        // Kangama
        .categoryName = _("MUTTERTIER"),
        .height = 22,
        .weight = 800,
        .descriptionPage1 = DexDescription_Kangama_1,
        .descriptionPage2 = DexDescription_Kangama_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },
    [NATIONAL_DEX_HORSEA] =
    {
        // Seeper
        .categoryName = _("DRACHE"),
        .height = 4,
        .weight = 80,
        .descriptionPage1 = DexDescription_Seeper_1,
        .descriptionPage2 = DexDescription_Seeper_2,
        .pokemonScale = 399,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SEADRA] =
    {
        // Seemon
        .categoryName = _("DRACHE"),
        .height = 12,
        .weight = 250,
        .descriptionPage1 = DexDescription_Seemon_1,
        .descriptionPage2 = DexDescription_Seemon_2,
        .pokemonScale = 299,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GOLDEEN] =
    {
        // Goldini
        .categoryName = _("GOLDFISCH"),
        .height = 6,
        .weight = 150,
        .descriptionPage1 = DexDescription_Goldini_1,
        .descriptionPage2 = DexDescription_Goldini_2,
        .pokemonScale = 379,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SEAKING] =
    {
        // Golking
        .categoryName = _("GOLDFISCH"),
        .height = 13,
        .weight = 390,
        .descriptionPage1 = DexDescription_Golking_1,
        .descriptionPage2 = DexDescription_Golking_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_STARYU] =
    {
        // Sterndu
        .categoryName = _("STERNFORM"),
        .height = 8,
        .weight = 345,
        .descriptionPage1 = DexDescription_Sterndu_1,
        .descriptionPage2 = DexDescription_Sterndu_2,
        .pokemonScale = 326,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_STARMIE] =
    {
        // Starmie
        .categoryName = _("MYSTERIÖS"),
        .height = 11,
        .weight = 800,
        .descriptionPage1 = DexDescription_Starmie_1,
        .descriptionPage2 = DexDescription_Starmie_2,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MR_MIME] =
    {
        // Pantimos
        .categoryName = _("SPERRE"),
        .height = 13,
        .weight = 545,
        .descriptionPage1 = DexDescription_Pantimos_1,
        .descriptionPage2 = DexDescription_Pantimos_2,
        .pokemonScale = 258,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SCYTHER] =
    {
        // Sichlor
        .categoryName = _("MANTIS"),
        .height = 15,
        .weight = 560,
        .descriptionPage1 = DexDescription_Sichlor_1,
        .descriptionPage2 = DexDescription_Sichlor_2,
        .pokemonScale = 256,
        .pokemonOffset = 1,
        .trainerScale = 293,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_JYNX] =
    {
        // Rossana
        .categoryName = _("HUMANOTYP"),
        .height = 14,
        .weight = 406,
        .descriptionPage1 = DexDescription_Rossana_1,
        .descriptionPage2 = DexDescription_Rossana_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 300,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_ELECTABUZZ] =
    {
        // Elektek
        .categoryName = _("ELEKTRO"),
        .height = 11,
        .weight = 300,
        .descriptionPage1 = DexDescription_Elektek_1,
        .descriptionPage2 = DexDescription_Elektek_2,
        .pokemonScale = 351,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAGMAR] =
    {
        // Magmar
        .categoryName = _("BRENNER"),
        .height = 13,
        .weight = 445,
        .descriptionPage1 = DexDescription_Magmar_1,
        .descriptionPage2 = DexDescription_Magmar_2,
        .pokemonScale = 277,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PINSIR] =
    {
        // Pinsir
        .categoryName = _("KNEIFKÄFER"),
        .height = 15,
        .weight = 550,
        .descriptionPage1 = DexDescription_Pinsir_1,
        .descriptionPage2 = DexDescription_Pinsir_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TAUROS] =
    {
        // Tauros
        .categoryName = _("WILDBULLE"),
        .height = 14,
        .weight = 884,
        .descriptionPage1 = DexDescription_Tauros_1,
        .descriptionPage2 = DexDescription_Tauros_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAGIKARP] =
    {
        // Karpador
        .categoryName = _("FISCH"),
        .height = 9,
        .weight = 100,
        .descriptionPage1 = DexDescription_Karpador_1,
        .descriptionPage2 = DexDescription_Karpador_2,
        .pokemonScale = 310,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GYARADOS] =
    {
        // Garados
        .categoryName = _("GRAUSAM"),
        .height = 65,
        .weight = 2350,
        .descriptionPage1 = DexDescription_Garados_1,
        .descriptionPage2 = DexDescription_Garados_2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 481,
        .trainerOffset = 13,
    },
    [NATIONAL_DEX_LAPRAS] =
    {
        // Lapras
        .categoryName = _("TRANSPORT"),
        .height = 25,
        .weight = 2200,
        .descriptionPage1 = DexDescription_Lapras_1,
        .descriptionPage2 = DexDescription_Lapras_2,
        .pokemonScale = 257,
        .pokemonOffset = 10,
        .trainerScale = 423,
        .trainerOffset = 8,
    },
    [NATIONAL_DEX_DITTO] =
    {
        // Ditto
        .categoryName = _("TRANSFORM"),
        .height = 3,
        .weight = 40,
        .descriptionPage1 = DexDescription_Ditto_1,
        .descriptionPage2 = DexDescription_Ditto_2,
        .pokemonScale = 633,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_EEVEE] =
    {
        // Evoli
        .categoryName = _("EVOLUTION"),
        .height = 3,
        .weight = 65,
        .descriptionPage1 = DexDescription_Evoli_1,
        .descriptionPage2 = DexDescription_Evoli_2,
        .pokemonScale = 476,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VAPOREON] =
    {
        // Aquana
        .categoryName = _("BLUBBLASE"),
        .height = 10,
        .weight = 290,
        .descriptionPage1 = DexDescription_Aquana_1,
        .descriptionPage2 = DexDescription_Aquana_2,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_JOLTEON] =
    {
        // Blitza
        .categoryName = _("BLITZ"),
        .height = 8,
        .weight = 245,
        .descriptionPage1 = DexDescription_Blitza_1,
        .descriptionPage2 = DexDescription_Blitza_2,
        .pokemonScale = 283,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FLAREON] =
    {
        // Flamara
        .categoryName = _("FEUER"),
        .height = 9,
        .weight = 250,
        .descriptionPage1 = DexDescription_Flamara_1,
        .descriptionPage2 = DexDescription_Flamara_2,
        .pokemonScale = 306,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PORYGON] =
    {
        // Porygon
        .categoryName = _("VIRTUELL"),
        .height = 8,
        .weight = 365,
        .descriptionPage1 = DexDescription_Porygon_1,
        .descriptionPage2 = DexDescription_Porygon_2,
        .pokemonScale = 328,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_OMANYTE] =
    {
        // Amonitas
        .categoryName = _("SPIRALE"),
        .height = 4,
        .weight = 75,
        .descriptionPage1 = DexDescription_Amonitas_1,
        .descriptionPage2 = DexDescription_Amonitas_2,
        .pokemonScale = 521,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_OMASTAR] =
    {
        // Amoroso
        .categoryName = _("SPIRALE"),
        .height = 10,
        .weight = 350,
        .descriptionPage1 = DexDescription_Amoroso_1,
        .descriptionPage2 = DexDescription_Amoroso_2,
        .pokemonScale = 307,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KABUTO] =
    {
        // Kabuto
        .categoryName = _("PANZERTIER"),
        .height = 5,
        .weight = 115,
        .descriptionPage1 = DexDescription_Kabuto_1,
        .descriptionPage2 = DexDescription_Kabuto_2,
        .pokemonScale = 454,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KABUTOPS] =
    {
        // Kabutops
        .categoryName = _("PANZERTIER"),
        .height = 13,
        .weight = 405,
        .descriptionPage1 = DexDescription_Kabutops_1,
        .descriptionPage2 = DexDescription_Kabutops_2,
        .pokemonScale = 271,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_AERODACTYL] =
    {
        // Aerodactyl
        .categoryName = _("FOSSIL"),
        .height = 18,
        .weight = 590,
        .descriptionPage1 = DexDescription_Aerodactyl_1,
        .descriptionPage2 = DexDescription_Aerodactyl_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 302,
        .trainerOffset = 4,
    },
    [NATIONAL_DEX_SNORLAX] =
    {
        // Relaxo
        .categoryName = _("TAGTRÄUMER"),
        .height = 21,
        .weight = 4600,
        .descriptionPage1 = DexDescription_Relaxo_1,
        .descriptionPage2 = DexDescription_Relaxo_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 423,
        .trainerOffset = 11,
    },
    [NATIONAL_DEX_ARTICUNO] =
    {
        // Arktos
        .categoryName = _("EIS"),
        .height = 17,
        .weight = 554,
        .descriptionPage1 = DexDescription_Arktos_1,
        .descriptionPage2 = DexDescription_Arktos_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_ZAPDOS] =
    {
        // Zapdos
        .categoryName = _("ELEKTRO"),
        .height = 16,
        .weight = 526,
        .descriptionPage1 = DexDescription_Zapdos_1,
        .descriptionPage2 = DexDescription_Zapdos_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 318,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_MOLTRES] =
    {
        // Lavados
        .categoryName = _("FLAMME"),
        .height = 20,
        .weight = 600,
        .descriptionPage1 = DexDescription_Lavados_1,
        .descriptionPage2 = DexDescription_Lavados_2,
        .pokemonScale = 270,
        .pokemonOffset = 0,
        .trainerScale = 387,
        .trainerOffset = 8,
    },
    [NATIONAL_DEX_DRATINI] =
    {
        // Dratini
        .categoryName = _("DRACHE"),
        .height = 18,
        .weight = 33,
        .descriptionPage1 = DexDescription_Dratini_1,
        .descriptionPage2 = DexDescription_Dratini_2,
        .pokemonScale = 256,
        .pokemonOffset = 8,
        .trainerScale = 386,
        .trainerOffset = 6,
    },
    [NATIONAL_DEX_DRAGONAIR] =
    {
        // Dragonir
        .categoryName = _("DRACHE"),
        .height = 40,
        .weight = 165,
        .descriptionPage1 = DexDescription_Dragonir_1,
        .descriptionPage2 = DexDescription_Dragonir_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 411,
        .trainerOffset = 5,
    },
    [NATIONAL_DEX_DRAGONITE] =
    {
        // Dragoran
        .categoryName = _("DRACHE"),
        .height = 22,
        .weight = 2100,
        .descriptionPage1 = DexDescription_Dragoran_1,
        .descriptionPage2 = DexDescription_Dragoran_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },
    [NATIONAL_DEX_MEWTWO] =
    {
        // Mewtu
        .categoryName = _("GENMUTANT"),
        .height = 20,
        .weight = 1220,
        .descriptionPage1 = DexDescription_Mewtu_1,
        .descriptionPage2 = DexDescription_Mewtu_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 4,
    },
    [NATIONAL_DEX_MEW] =
    {
        // Mew
        .categoryName = _("NEUE ART"),
        .height = 4,
        .weight = 40,
        .descriptionPage1 = DexDescription_Mew_1,
        .descriptionPage2 = DexDescription_Mew_2,
        .pokemonScale = 457,
        .pokemonOffset = 65534,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CHIKORITA] =
    {
        // Endivie
        .categoryName = _("LAUB"),
        .height = 9,
        .weight = 64,
        .descriptionPage1 = DexDescription_Endivie_1,
        .descriptionPage2 = DexDescription_Endivie_2,
        .pokemonScale = 512,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BAYLEEF] =
    {
        // Lorblatt
        .categoryName = _("LAUB"),
        .height = 12,
        .weight = 158,
        .descriptionPage1 = DexDescription_Lorblatt_1,
        .descriptionPage2 = DexDescription_Lorblatt_2,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MEGANIUM] =
    {
        // Meganie
        .categoryName = _("KRÄUTER"),
        .height = 18,
        .weight = 1005,
        .descriptionPage1 = DexDescription_Meganie_1,
        .descriptionPage2 = DexDescription_Meganie_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 277,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_CYNDAQUIL] =
    {
        // Feurigel
        .categoryName = _("FEUERMAUS"),
        .height = 5,
        .weight = 79,
        .descriptionPage1 = DexDescription_Feurigel_1,
        .descriptionPage2 = DexDescription_Feurigel_2,
        .pokemonScale = 539,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_QUILAVA] =
    {
        // Igelavar
        .categoryName = _("VULKAN"),
        .height = 9,
        .weight = 190,
        .descriptionPage1 = DexDescription_Igelavar_1,
        .descriptionPage2 = DexDescription_Igelavar_2,
        .pokemonScale = 329,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TYPHLOSION] =
    {
        // Tornupto
        .categoryName = _("VULKAN"),
        .height = 17,
        .weight = 795,
        .descriptionPage1 = DexDescription_Tornupto_1,
        .descriptionPage2 = DexDescription_Tornupto_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_TOTODILE] =
    {
        // Karnimani
        .categoryName = _("GROSSMAUL"),
        .height = 6,
        .weight = 95,
        .descriptionPage1 = DexDescription_Karnimani_1,
        .descriptionPage2 = DexDescription_Karnimani_2,
        .pokemonScale = 487,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CROCONAW] =
    {
        // Tyracroc
        .categoryName = _("GROSSMAUL"),
        .height = 11,
        .weight = 250,
        .descriptionPage1 = DexDescription_Tyracroc_1,
        .descriptionPage2 = DexDescription_Tyracroc_2,
        .pokemonScale = 378,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FERALIGATR] =
    {
        // Impergator
        .categoryName = _("GROSSMAUL"),
        .height = 23,
        .weight = 888,
        .descriptionPage1 = DexDescription_Impergator_1,
        .descriptionPage2 = DexDescription_Impergator_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_SENTRET] =
    {
        // Wiesor
        .categoryName = _("SPÄHER"),
        .height = 8,
        .weight = 60,
        .descriptionPage1 = DexDescription_Wiesor_1,
        .descriptionPage2 = DexDescription_Wiesor_2,
        .pokemonScale = 439,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FURRET] =
    {
        // Wiesenior
        .categoryName = _("LANGLEIB"),
        .height = 18,
        .weight = 325,
        .descriptionPage1 = DexDescription_Wiesenior_1,
        .descriptionPage2 = DexDescription_Wiesenior_2,
        .pokemonScale = 346,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HOOTHOOT] =
    {
        // Hoothoot
        .categoryName = _("EULE"),
        .height = 7,
        .weight = 212,
        .descriptionPage1 = DexDescription_Hoothoot_1,
        .descriptionPage2 = DexDescription_Hoothoot_2,
        .pokemonScale = 380,
        .pokemonOffset = 65534,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NOCTOWL] =
    {
        // Noctuh
        .categoryName = _("EULE"),
        .height = 16,
        .weight = 408,
        .descriptionPage1 = DexDescription_Noctuh_1,
        .descriptionPage2 = DexDescription_Noctuh_2,
        .pokemonScale = 278,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LEDYBA] =
    {
        // Ledyba
        .categoryName = _("FÜNF-PUNKT"),
        .height = 10,
        .weight = 108,
        .descriptionPage1 = DexDescription_Ledyba_1,
        .descriptionPage2 = DexDescription_Ledyba_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LEDIAN] =
    {
        // Ledian
        .categoryName = _("FÜNF-PUNKT"),
        .height = 14,
        .weight = 356,
        .descriptionPage1 = DexDescription_Ledian_1,
        .descriptionPage2 = DexDescription_Ledian_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SPINARAK] =
    {
        // Webarak
        .categoryName = _("FADENWURF"),
        .height = 5,
        .weight = 85,
        .descriptionPage1 = DexDescription_Webarak_1,
        .descriptionPage2 = DexDescription_Webarak_2,
        .pokemonScale = 414,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ARIADOS] =
    {
        // Ariados
        .categoryName = _("LANGBEIN"),
        .height = 11,
        .weight = 335,
        .descriptionPage1 = DexDescription_Ariados_1,
        .descriptionPage2 = DexDescription_Ariados_2,
        .pokemonScale = 316,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CROBAT] =
    {
        // Iksbat
        .categoryName = _("FLEDERMAUS"),
        .height = 18,
        .weight = 750,
        .descriptionPage1 = DexDescription_Iksbat_1,
        .descriptionPage2 = DexDescription_Iksbat_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 281,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_CHINCHOU] =
    {
        // Lampi
        .categoryName = _("ANGLER"),
        .height = 5,
        .weight = 120,
        .descriptionPage1 = DexDescription_Lampi_1,
        .descriptionPage2 = DexDescription_Lampi_2,
        .pokemonScale = 424,
        .pokemonOffset = 65534,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LANTURN] =
    {
        // Lanturn
        .categoryName = _("LEUCHTE"),
        .height = 12,
        .weight = 225,
        .descriptionPage1 = DexDescription_Lanturn_1,
        .descriptionPage2 = DexDescription_Lanturn_2,
        .pokemonScale = 269,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PICHU] =
    {
        // Pichu
        .categoryName = _("BABYMAUS"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = DexDescription_Pichu_1,
        .descriptionPage2 = DexDescription_Pichu_2,
        .pokemonScale = 508,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CLEFFA] =
    {
        // Pii
        .categoryName = _("STERNFORM"),
        .height = 3,
        .weight = 30,
        .descriptionPage1 = DexDescription_Pii_1,
        .descriptionPage2 = DexDescription_Pii_2,
        .pokemonScale = 462,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_IGGLYBUFF] =
    {
        // Fluffeluff
        .categoryName = _("BALLON"),
        .height = 3,
        .weight = 10,
        .descriptionPage1 = DexDescription_Fluffeluff_1,
        .descriptionPage2 = DexDescription_Fluffeluff_2,
        .pokemonScale = 457,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TOGEPI] =
    {
        // Togepi
        .categoryName = _("ZACKENBALL"),
        .height = 3,
        .weight = 15,
        .descriptionPage1 = DexDescription_Togepi_1,
        .descriptionPage2 = DexDescription_Togepi_2,
        .pokemonScale = 507,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TOGETIC] =
    {
        // Togetic
        .categoryName = _("FREUDE"),
        .height = 6,
        .weight = 32,
        .descriptionPage1 = DexDescription_Togetic_1,
        .descriptionPage2 = DexDescription_Togetic_2,
        .pokemonScale = 424,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NATU] =
    {
        // Natu
        .categoryName = _("KLEINVOGEL"),
        .height = 2,
        .weight = 20,
        .descriptionPage1 = DexDescription_Natu_1,
        .descriptionPage2 = DexDescription_Natu_2,
        .pokemonScale = 610,
        .pokemonOffset = 25,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_XATU] =
    {
        // Xatu
        .categoryName = _("MYSTIK"),
        .height = 15,
        .weight = 150,
        .descriptionPage1 = DexDescription_Xatu_1,
        .descriptionPage2 = DexDescription_Xatu_2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 318,
        .trainerOffset = 4,
    },
    [NATIONAL_DEX_MAREEP] =
    {
        // Voltilamm
        .categoryName = _("WOLLE"),
        .height = 6,
        .weight = 78,
        .descriptionPage1 = DexDescription_Voltilamm_1,
        .descriptionPage2 = DexDescription_Voltilamm_2,
        .pokemonScale = 379,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FLAAFFY] =
    {
        // Waaty
        .categoryName = _("WOLLE"),
        .height = 8,
        .weight = 133,
        .descriptionPage1 = DexDescription_Waaty_1,
        .descriptionPage2 = DexDescription_Waaty_2,
        .pokemonScale = 372,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_AMPHAROS] =
    {
        // Ampharos
        .categoryName = _("LEUCHTE"),
        .height = 14,
        .weight = 615,
        .descriptionPage1 = DexDescription_Ampharos_1,
        .descriptionPage2 = DexDescription_Ampharos_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BELLOSSOM] =
    {
        // Blubella
        .categoryName = _("BLUME"),
        .height = 4,
        .weight = 58,
        .descriptionPage1 = DexDescription_Blubella_1,
        .descriptionPage2 = DexDescription_Blubella_2,
        .pokemonScale = 472,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MARILL] =
    {
        // Marill
        .categoryName = _("AQUAMAUS"),
        .height = 4,
        .weight = 85,
        .descriptionPage1 = DexDescription_Marill_1,
        .descriptionPage2 = DexDescription_Marill_2,
        .pokemonScale = 476,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_AZUMARILL] =
    {
        // Azumarill
        .categoryName = _("AQUAHASE"),
        .height = 8,
        .weight = 285,
        .descriptionPage1 = DexDescription_Azumarill_1,
        .descriptionPage2 = DexDescription_Azumarill_2,
        .pokemonScale = 448,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SUDOWOODO] =
    {
        // Mogelbaum
        .categoryName = _("IMITATION"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = DexDescription_Mogelbaum_1,
        .descriptionPage2 = DexDescription_Mogelbaum_2,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_POLITOED] =
    {
        // Quaxo
        .categoryName = _("FROSCH"),
        .height = 11,
        .weight = 339,
        .descriptionPage1 = DexDescription_Quaxo_1,
        .descriptionPage2 = DexDescription_Quaxo_2,
        .pokemonScale = 289,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HOPPIP] =
    {
        // Hoppspross
        .categoryName = _("LÖWENZAHN"),
        .height = 4,
        .weight = 5,
        .descriptionPage1 = DexDescription_Hoppspross_1,
        .descriptionPage2 = DexDescription_Hoppspross_2,
        .pokemonScale = 562,
        .pokemonOffset = 65529,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SKIPLOOM] =
    {
        // Hubelupf
        .categoryName = _("LÖWENZAHN"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = DexDescription_Hubelupf_1,
        .descriptionPage2 = DexDescription_Hubelupf_2,
        .pokemonScale = 387,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_JUMPLUFF] =
    {
        // Papungha
        .categoryName = _("LÖWENZAHN"),
        .height = 8,
        .weight = 30,
        .descriptionPage1 = DexDescription_Papungha_1,
        .descriptionPage2 = DexDescription_Papungha_2,
        .pokemonScale = 418,
        .pokemonOffset = 65532,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_AIPOM] =
    {
        // Griffel
        .categoryName = _("LANGSCHWEIF"),
        .height = 8,
        .weight = 115,
        .descriptionPage1 = DexDescription_Griffel_1,
        .descriptionPage2 = DexDescription_Griffel_2,
        .pokemonScale = 363,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SUNKERN] =
    {
        // Sonnkern
        .categoryName = _("SAMEN"),
        .height = 3,
        .weight = 18,
        .descriptionPage1 = DexDescription_Sonnkern_1,
        .descriptionPage2 = DexDescription_Sonnkern_2,
        .pokemonScale = 541,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SUNFLORA] =
    {
        // Sonnflora
        .categoryName = _("SONNE"),
        .height = 8,
        .weight = 85,
        .descriptionPage1 = DexDescription_Sonnflora_1,
        .descriptionPage2 = DexDescription_Sonnflora_2,
        .pokemonScale = 444,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_YANMA] =
    {
        // Yanma
        .categoryName = _("LIBELLE"),
        .height = 12,
        .weight = 380,
        .descriptionPage1 = DexDescription_Yanma_1,
        .descriptionPage2 = DexDescription_Yanma_2,
        .pokemonScale = 274,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WOOPER] =
    {
        // Felino
        .categoryName = _("FISCH"),
        .height = 4,
        .weight = 85,
        .descriptionPage1 = DexDescription_Felino_1,
        .descriptionPage2 = DexDescription_Felino_2,
        .pokemonScale = 479,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_QUAGSIRE] =
    {
        // Morlord
        .categoryName = _("FISCH"),
        .height = 14,
        .weight = 750,
        .descriptionPage1 = DexDescription_Morlord_1,
        .descriptionPage2 = DexDescription_Morlord_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ESPEON] =
    {
        // Psiana
        .categoryName = _("SONNE"),
        .height = 9,
        .weight = 265,
        .descriptionPage1 = DexDescription_Psiana_1,
        .descriptionPage2 = DexDescription_Psiana_2,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_UMBREON] =
    {
        // Nachtara
        .categoryName = _("MONDSCHEIN"),
        .height = 10,
        .weight = 270,
        .descriptionPage1 = DexDescription_Nachtara_1,
        .descriptionPage2 = DexDescription_Nachtara_2,
        .pokemonScale = 317,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MURKROW] =
    {
        // Kramurx
        .categoryName = _("FINSTERNIS"),
        .height = 5,
        .weight = 21,
        .descriptionPage1 = DexDescription_Kramurx_1,
        .descriptionPage2 = DexDescription_Kramurx_2,
        .pokemonScale = 401,
        .pokemonOffset = 65528,
        .trainerScale = 256,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_SLOWKING] =
    {
        // Laschoking
        .categoryName = _("MONARCH"),
        .height = 20,
        .weight = 795,
        .descriptionPage1 = DexDescription_Laschoking_1,
        .descriptionPage2 = DexDescription_Laschoking_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 309,
        .trainerOffset = 5,
    },
    [NATIONAL_DEX_MISDREAVUS] =
    {
        // Traunfugil
        .categoryName = _("KREISCHER"),
        .height = 7,
        .weight = 10,
        .descriptionPage1 = DexDescription_Traunfugil_1,
        .descriptionPage2 = DexDescription_Traunfugil_2,
        .pokemonScale = 407,
        .pokemonOffset = 65528,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_UNOWN] =
    {
        // Icognito
        .categoryName = _("SYMBOL"),
        .height = 5,
        .weight = 50,
        .descriptionPage1 = DexDescription_Icognito_1,
        .descriptionPage2 = DexDescription_Icognito_2,
        .pokemonScale = 411,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WOBBUFFET] =
    {
        // Woingenau
        .categoryName = _("GEDULD"),
        .height = 13,
        .weight = 285,
        .descriptionPage1 = DexDescription_Woingenau_1,
        .descriptionPage2 = DexDescription_Woingenau_2,
        .pokemonScale = 274,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GIRAFARIG] =
    {
        // Girafarig
        .categoryName = _("LANGHALS"),
        .height = 15,
        .weight = 415,
        .descriptionPage1 = DexDescription_Girafarig_1,
        .descriptionPage2 = DexDescription_Girafarig_2,
        .pokemonScale = 281,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PINECO] =
    {
        // Tannza
        .categoryName = _("BEUTELWURM"),
        .height = 6,
        .weight = 72,
        .descriptionPage1 = DexDescription_Tannza_1,
        .descriptionPage2 = DexDescription_Tannza_2,
        .pokemonScale = 445,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FORRETRESS] =
    {
        // Forstellka
        .categoryName = _("BEUTELWURM"),
        .height = 12,
        .weight = 1258,
        .descriptionPage1 = DexDescription_Forstellka_1,
        .descriptionPage2 = DexDescription_Forstellka_2,
        .pokemonScale = 293,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DUNSPARCE] =
    {
        // Dummisel
        .categoryName = _("SCHLANGE"),
        .height = 15,
        .weight = 140,
        .descriptionPage1 = DexDescription_Dummisel_1,
        .descriptionPage2 = DexDescription_Dummisel_2,
        .pokemonScale = 316,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GLIGAR] =
    {
        // Skorgla
        .categoryName = _("FLUGSKORPI"),
        .height = 11,
        .weight = 648,
        .descriptionPage1 = DexDescription_Skorgla_1,
        .descriptionPage2 = DexDescription_Skorgla_2,
        .pokemonScale = 350,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_STEELIX] =
    {
        // Stahlos
        .categoryName = _("STAHLBOA"),
        .height = 92,
        .weight = 4000,
        .descriptionPage1 = DexDescription_Stahlos_1,
        .descriptionPage2 = DexDescription_Stahlos_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 516,
        .trainerOffset = 13,
    },
    [NATIONAL_DEX_SNUBBULL] =
    {
        // Snubbull
        .categoryName = _("FEE"),
        .height = 6,
        .weight = 78,
        .descriptionPage1 = DexDescription_Snubbull_1,
        .descriptionPage2 = DexDescription_Snubbull_2,
        .pokemonScale = 465,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GRANBULL] =
    {
        // Granbull
        .categoryName = _("FEE"),
        .height = 14,
        .weight = 487,
        .descriptionPage1 = DexDescription_Granbull_1,
        .descriptionPage2 = DexDescription_Granbull_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_QWILFISH] =
    {
        // Baldorfish
        .categoryName = _("BALLON"),
        .height = 5,
        .weight = 39,
        .descriptionPage1 = DexDescription_Baldorfish_1,
        .descriptionPage2 = DexDescription_Baldorfish_2,
        .pokemonScale = 430,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SCIZOR] =
    {
        // Scherox
        .categoryName = _("KNEIFER"),
        .height = 18,
        .weight = 1180,
        .descriptionPage1 = DexDescription_Scherox_1,
        .descriptionPage2 = DexDescription_Scherox_2,
        .pokemonScale = 278,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHUCKLE] =
    {
        // Pottrott
        .categoryName = _("SCHIMMEL"),
        .height = 6,
        .weight = 205,
        .descriptionPage1 = DexDescription_Pottrott_1,
        .descriptionPage2 = DexDescription_Pottrott_2,
        .pokemonScale = 485,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HERACROSS] =
    {
        // Skaraborn
        .categoryName = _("EINZELHORN"),
        .height = 15,
        .weight = 540,
        .descriptionPage1 = DexDescription_Skaraborn_1,
        .descriptionPage2 = DexDescription_Skaraborn_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SNEASEL] =
    {
        // Sniebel
        .categoryName = _("STICHKLAUE"),
        .height = 9,
        .weight = 280,
        .descriptionPage1 = DexDescription_Sniebel_1,
        .descriptionPage2 = DexDescription_Sniebel_2,
        .pokemonScale = 413,
        .pokemonOffset = 65533,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TEDDIURSA] =
    {
        // Teddiursa
        .categoryName = _("KLEINBÄR"),
        .height = 6,
        .weight = 88,
        .descriptionPage1 = DexDescription_Teddiursa_1,
        .descriptionPage2 = DexDescription_Teddiursa_2,
        .pokemonScale = 455,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_URSARING] =
    {
        // Ursaring
        .categoryName = _("SCHLÄFER"),
        .height = 18,
        .weight = 1258,
        .descriptionPage1 = DexDescription_Ursaring_1,
        .descriptionPage2 = DexDescription_Ursaring_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SLUGMA] =
    {
        // Schneckmag
        .categoryName = _("LAVA"),
        .height = 7,
        .weight = 350,
        .descriptionPage1 = DexDescription_Schneckmag_1,
        .descriptionPage2 = DexDescription_Schneckmag_2,
        .pokemonScale = 329,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAGCARGO] =
    {
        // Magcargo
        .categoryName = _("LAVA"),
        .height = 8,
        .weight = 550,
        .descriptionPage1 = DexDescription_Magcargo_1,
        .descriptionPage2 = DexDescription_Magcargo_2,
        .pokemonScale = 332,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SWINUB] =
    {
        // Quiekel
        .categoryName = _("FERKEL"),
        .height = 4,
        .weight = 65,
        .descriptionPage1 = DexDescription_Quiekel_1,
        .descriptionPage2 = DexDescription_Quiekel_2,
        .pokemonScale = 324,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PILOSWINE] =
    {
        // Keifel
        .categoryName = _("SCHWEIN"),
        .height = 11,
        .weight = 558,
        .descriptionPage1 = DexDescription_Keifel_1,
        .descriptionPage2 = DexDescription_Keifel_2,
        .pokemonScale = 306,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CORSOLA] =
    {
        // Corasonn
        .categoryName = _("KORALLE"),
        .height = 6,
        .weight = 50,
        .descriptionPage1 = DexDescription_Corasonn_1,
        .descriptionPage2 = DexDescription_Corasonn_2,
        .pokemonScale = 410,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_REMORAID] =
    {
        // Remoraid
        .categoryName = _("HOCHDRUCK"),
        .height = 6,
        .weight = 120,
        .descriptionPage1 = DexDescription_Remoraid_1,
        .descriptionPage2 = DexDescription_Remoraid_2,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_OCTILLERY] =
    {
        // Octillery
        .categoryName = _("HOCHDRUCK"),
        .height = 9,
        .weight = 285,
        .descriptionPage1 = DexDescription_Octillery_1,
        .descriptionPage2 = DexDescription_Octillery_2,
        .pokemonScale = 296,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DELIBIRD] =
    {
        // Botogel
        .categoryName = _("LIEFERANT"),
        .height = 9,
        .weight = 160,
        .descriptionPage1 = DexDescription_Botogel_1,
        .descriptionPage2 = DexDescription_Botogel_2,
        .pokemonScale = 293,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MANTINE] =
    {
        // Mantax
        .categoryName = _("FLUGROCHEN"),
        .height = 21,
        .weight = 2200,
        .descriptionPage1 = DexDescription_Mantax_1,
        .descriptionPage2 = DexDescription_Mantax_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 342,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_SKARMORY] =
    {
        // Panzaeron
        .categoryName = _("FLUGSTAHL"),
        .height = 17,
        .weight = 505,
        .descriptionPage1 = DexDescription_Panzaeron_1,
        .descriptionPage2 = DexDescription_Panzaeron_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 271,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_HOUNDOUR] =
    {
        // Hunduster
        .categoryName = _("HADES"),
        .height = 6,
        .weight = 108,
        .descriptionPage1 = DexDescription_Hunduster_1,
        .descriptionPage2 = DexDescription_Hunduster_2,
        .pokemonScale = 393,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HOUNDOOM] =
    {
        // Hundemon
        .categoryName = _("HADES"),
        .height = 14,
        .weight = 350,
        .descriptionPage1 = DexDescription_Hundemon_1,
        .descriptionPage2 = DexDescription_Hundemon_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KINGDRA] =
    {
        // Seedraking
        .categoryName = _("DRACHE"),
        .height = 18,
        .weight = 1520,
        .descriptionPage1 = DexDescription_Seedraking_1,
        .descriptionPage2 = DexDescription_Seedraking_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 287,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PHANPY] =
    {
        // Phanpy
        .categoryName = _("LANGRÜSSEL"),
        .height = 5,
        .weight = 335,
        .descriptionPage1 = DexDescription_Phanpy_1,
        .descriptionPage2 = DexDescription_Phanpy_2,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DONPHAN] =
    {
        // Donphan
        .categoryName = _("PANZERTIER"),
        .height = 11,
        .weight = 1200,
        .descriptionPage1 = DexDescription_Donphan_1,
        .descriptionPage2 = DexDescription_Donphan_2,
        .pokemonScale = 313,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PORYGON2] =
    {
        // Porygon2
        .categoryName = _("VIRTUELL"),
        .height = 6,
        .weight = 325,
        .descriptionPage1 = DexDescription_Porygon2_1,
        .descriptionPage2 = DexDescription_Porygon2_2,
        .pokemonScale = 320,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_STANTLER] =
    {
        // Damhirplex
        .categoryName = _("VIELENDER"),
        .height = 14,
        .weight = 712,
        .descriptionPage1 = DexDescription_Damhirplex_1,
        .descriptionPage2 = DexDescription_Damhirplex_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SMEARGLE] =
    {
        // Farbeagle
        .categoryName = _("MALER"),
        .height = 12,
        .weight = 580,
        .descriptionPage1 = DexDescription_Farbeagle_1,
        .descriptionPage2 = DexDescription_Farbeagle_2,
        .pokemonScale = 287,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TYROGUE] =
    {
        // Rabauz
        .categoryName = _("RACKER"),
        .height = 7,
        .weight = 210,
        .descriptionPage1 = DexDescription_Rabauz_1,
        .descriptionPage2 = DexDescription_Rabauz_2,
        .pokemonScale = 292,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HITMONTOP] =
    {
        // Kapoera
        .categoryName = _("KOPFSTAND"),
        .height = 14,
        .weight = 480,
        .descriptionPage1 = DexDescription_Kapoera_1,
        .descriptionPage2 = DexDescription_Kapoera_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 257,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SMOOCHUM] =
    {
        // Kussilla
        .categoryName = _("KUSS"),
        .height = 4,
        .weight = 60,
        .descriptionPage1 = DexDescription_Kussilla_1,
        .descriptionPage2 = DexDescription_Kussilla_2,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ELEKID] =
    {
        // Elekid
        .categoryName = _("ELEKTRO"),
        .height = 6,
        .weight = 235,
        .descriptionPage1 = DexDescription_Elekid_1,
        .descriptionPage2 = DexDescription_Elekid_2,
        .pokemonScale = 363,
        .pokemonOffset = 14,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAGBY] =
    {
        // Magby
        .categoryName = _("GLUTHERD"),
        .height = 7,
        .weight = 214,
        .descriptionPage1 = DexDescription_Magby_1,
        .descriptionPage2 = DexDescription_Magby_2,
        .pokemonScale = 284,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MILTANK] =
    {
        // Miltank
        .categoryName = _("MILCHKUH"),
        .height = 12,
        .weight = 755,
        .descriptionPage1 = DexDescription_Miltank_1,
        .descriptionPage2 = DexDescription_Miltank_2,
        .pokemonScale = 280,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BLISSEY] =
    {
        // Heiteira
        .categoryName = _("FREUDE"),
        .height = 15,
        .weight = 468,
        .descriptionPage1 = DexDescription_Heiteira_1,
        .descriptionPage2 = DexDescription_Heiteira_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 310,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_RAIKOU] =
    {
        // Raikou
        .categoryName = _("DONNER"),
        .height = 19,
        .weight = 1780,
        .descriptionPage1 = DexDescription_Raikou_1,
        .descriptionPage2 = DexDescription_Raikou_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_ENTEI] =
    {
        // Entei
        .categoryName = _("VULKAN"),
        .height = 21,
        .weight = 1980,
        .descriptionPage1 = DexDescription_Entei_1,
        .descriptionPage2 = DexDescription_Entei_2,
        .pokemonScale = 259,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_SUICUNE] =
    {
        // Suicune
        .categoryName = _("POLARLICHT"),
        .height = 20,
        .weight = 1870,
        .descriptionPage1 = DexDescription_Suicune_1,
        .descriptionPage2 = DexDescription_Suicune_2,
        .pokemonScale = 269,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_LARVITAR] =
    {
        // Larvitar
        .categoryName = _("FELSHAUT"),
        .height = 6,
        .weight = 720,
        .descriptionPage1 = DexDescription_Larvitar_1,
        .descriptionPage2 = DexDescription_Larvitar_2,
        .pokemonScale = 472,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PUPITAR] =
    {
        // Pupitar
        .categoryName = _("HARTSCHALE"),
        .height = 12,
        .weight = 1520,
        .descriptionPage1 = DexDescription_Pupitar_1,
        .descriptionPage2 = DexDescription_Pupitar_2,
        .pokemonScale = 292,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TYRANITAR] =
    {
        // Despotar
        .categoryName = _("PANZERTIER"),
        .height = 20,
        .weight = 2020,
        .descriptionPage1 = DexDescription_Despotar_1,
        .descriptionPage2 = DexDescription_Despotar_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 345,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_LUGIA] =
    {
        // Lugia
        .categoryName = _("TAUCHER"),
        .height = 52,
        .weight = 2160,
        .descriptionPage1 = DexDescription_Lugia_1,
        .descriptionPage2 = DexDescription_Lugia_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 721,
        .trainerOffset = 19,
    },
    [NATIONAL_DEX_HO_OH] =
    {
        // Ho-oh
        .categoryName = _("REGENBOGEN"),
        .height = 38,
        .weight = 1990,
        .descriptionPage1 = DexDescription_HoOh_1,
        .descriptionPage2 = DexDescription_HoOh_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 610,
        .trainerOffset = 17,
    },
    [NATIONAL_DEX_CELEBI] =
    {
        // Celebi
        .categoryName = _("ZEITREISE"),
        .height = 6,
        .weight = 50,
        .descriptionPage1 = DexDescription_Celebi_1,
        .descriptionPage2 = DexDescription_Celebi_2,
        .pokemonScale = 393,
        .pokemonOffset = 65526,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TREECKO] =
    {
        // Geckarbor
        .categoryName = _("WALDGECKO"),
        .height = 5,
        .weight = 50,
        .descriptionPage1 = DexDescription_Geckarbor_1,
        .descriptionPage2 = DexDescription_Geckarbor_2,
        .pokemonScale = 541,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GROVYLE] =
    {
        // Reptain
        .categoryName = _("WALDGECKO"),
        .height = 9,
        .weight = 216,
        .descriptionPage1 = DexDescription_Reptain_1,
        .descriptionPage2 = DexDescription_Reptain_2,
        .pokemonScale = 360,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SCEPTILE] =
    {
        // Gewaldro
        .categoryName = _("DSCHUNGEL"),
        .height = 17,
        .weight = 522,
        .descriptionPage1 = DexDescription_Gewaldro_1,
        .descriptionPage2 = DexDescription_Gewaldro_2,
        .pokemonScale = 256,
        .pokemonOffset = 65535,
        .trainerScale = 275,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_TORCHIC] =
    {
        // Flemmli
        .categoryName = _("KÜKEN"),
        .height = 4,
        .weight = 25,
        .descriptionPage1 = DexDescription_Flemmli_1,
        .descriptionPage2 = DexDescription_Flemmli_2,
        .pokemonScale = 566,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_COMBUSKEN] =
    {
        // Jungglut
        .categoryName = _("KLEINHAHN"),
        .height = 9,
        .weight = 195,
        .descriptionPage1 = DexDescription_Jungglut_1,
        .descriptionPage2 = DexDescription_Jungglut_2,
        .pokemonScale = 343,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BLAZIKEN] =
    {
        // Lohgock
        .categoryName = _("GROSSBRAND"),
        .height = 19,
        .weight = 520,
        .descriptionPage1 = DexDescription_Lohgock_1,
        .descriptionPage2 = DexDescription_Lohgock_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 4,
    },
    [NATIONAL_DEX_MUDKIP] =
    {
        // Hydropi
        .categoryName = _("LEHMHÜPFER"),
        .height = 4,
        .weight = 76,
        .descriptionPage1 = DexDescription_Hydropi_1,
        .descriptionPage2 = DexDescription_Hydropi_2,
        .pokemonScale = 535,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MARSHTOMP] =
    {
        // Moorabbel
        .categoryName = _("LEHMHÜPFER"),
        .height = 7,
        .weight = 280,
        .descriptionPage1 = DexDescription_Moorabbel_1,
        .descriptionPage2 = DexDescription_Moorabbel_2,
        .pokemonScale = 340,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SWAMPERT] =
    {
        // Sumpex
        .categoryName = _("LEHMHÜPFER"),
        .height = 15,
        .weight = 819,
        .descriptionPage1 = DexDescription_Sumpex_1,
        .descriptionPage2 = DexDescription_Sumpex_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_POOCHYENA] =
    {
        // Fiffyen
        .categoryName = _("BISS"),
        .height = 5,
        .weight = 136,
        .descriptionPage1 = DexDescription_Fiffyen_1,
        .descriptionPage2 = DexDescription_Fiffyen_2,
        .pokemonScale = 481,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MIGHTYENA] =
    {
        // Magnayen
        .categoryName = _("BISS"),
        .height = 10,
        .weight = 370,
        .descriptionPage1 = DexDescription_Magnayen_1,
        .descriptionPage2 = DexDescription_Magnayen_2,
        .pokemonScale = 362,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ZIGZAGOON] =
    {
        // Zigzachs
        .categoryName = _("KLEINDACHS"),
        .height = 4,
        .weight = 175,
        .descriptionPage1 = DexDescription_Zigzachs_1,
        .descriptionPage2 = DexDescription_Zigzachs_2,
        .pokemonScale = 560,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LINOONE] =
    {
        // Geradaks
        .categoryName = _("SPRINTER"),
        .height = 5,
        .weight = 325,
        .descriptionPage1 = DexDescription_Geradaks_1,
        .descriptionPage2 = DexDescription_Geradaks_2,
        .pokemonScale = 321,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WURMPLE] =
    {
        // Waumpel
        .categoryName = _("WURM"),
        .height = 3,
        .weight = 36,
        .descriptionPage1 = DexDescription_Waumpel_1,
        .descriptionPage2 = DexDescription_Waumpel_2,
        .pokemonScale = 711,
        .pokemonOffset = 24,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SILCOON] =
    {
        // Schaloko
        .categoryName = _("KOKON"),
        .height = 6,
        .weight = 100,
        .descriptionPage1 = DexDescription_Schaloko_1,
        .descriptionPage2 = DexDescription_Schaloko_2,
        .pokemonScale = 431,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BEAUTIFLY] =
    {
        // Papinella
        .categoryName = _("FALTER"),
        .height = 10,
        .weight = 284,
        .descriptionPage1 = DexDescription_Papinella_1,
        .descriptionPage2 = DexDescription_Papinella_2,
        .pokemonScale = 298,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CASCOON] =
    {
        // Panekon
        .categoryName = _("KOKON"),
        .height = 7,
        .weight = 115,
        .descriptionPage1 = DexDescription_Panekon_1,
        .descriptionPage2 = DexDescription_Panekon_2,
        .pokemonScale = 391,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DUSTOX] =
    {
        // Pudox
        .categoryName = _("GIFTMOTTE"),
        .height = 12,
        .weight = 316,
        .descriptionPage1 = DexDescription_Pudox_1,
        .descriptionPage2 = DexDescription_Pudox_2,
        .pokemonScale = 269,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LOTAD] =
    {
        // Loturzel
        .categoryName = _("WASSERLINSE"),
        .height = 5,
        .weight = 26,
        .descriptionPage1 = DexDescription_Loturzel_1,
        .descriptionPage2 = DexDescription_Loturzel_2,
        .pokemonScale = 406,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LOMBRE] =
    {
        // Lombrero
        .categoryName = _("FROHMUT"),
        .height = 12,
        .weight = 325,
        .descriptionPage1 = DexDescription_Lombrero_1,
        .descriptionPage2 = DexDescription_Lombrero_2,
        .pokemonScale = 277,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LUDICOLO] =
    {
        // Kappalores
        .categoryName = _("SORGLOS"),
        .height = 15,
        .weight = 550,
        .descriptionPage1 = DexDescription_Kappalores_1,
        .descriptionPage2 = DexDescription_Kappalores_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 65535,
    },
    [NATIONAL_DEX_SEEDOT] =
    {
        // Samurzel
        .categoryName = _("EICHELNUSS"),
        .height = 5,
        .weight = 40,
        .descriptionPage1 = DexDescription_Samurzel_1,
        .descriptionPage2 = DexDescription_Samurzel_2,
        .pokemonScale = 472,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NUZLEAF] =
    {
        // Blanas
        .categoryName = _("HINTERLIST"),
        .height = 10,
        .weight = 280,
        .descriptionPage1 = DexDescription_Blanas_1,
        .descriptionPage2 = DexDescription_Blanas_2,
        .pokemonScale = 299,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHIFTRY] =
    {
        // Tengulist
        .categoryName = _("VERSCHLAGEN"),
        .height = 13,
        .weight = 596,
        .descriptionPage1 = DexDescription_Tengulist_1,
        .descriptionPage2 = DexDescription_Tengulist_2,
        .pokemonScale = 290,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TAILLOW] =
    {
        // Schwalbini
        .categoryName = _("SCHWÄLBLEIN"),
        .height = 3,
        .weight = 23,
        .descriptionPage1 = DexDescription_Schwalbini_1,
        .descriptionPage2 = DexDescription_Schwalbini_2,
        .pokemonScale = 465,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SWELLOW] =
    {
        // Schwalboss
        .categoryName = _("SCHWALBE"),
        .height = 7,
        .weight = 198,
        .descriptionPage1 = DexDescription_Schwalboss_1,
        .descriptionPage2 = DexDescription_Schwalboss_2,
        .pokemonScale = 428,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WINGULL] =
    {
        // Wingull
        .categoryName = _("SEEMÖWE"),
        .height = 6,
        .weight = 95,
        .descriptionPage1 = DexDescription_Wingull_1,
        .descriptionPage2 = DexDescription_Wingull_2,
        .pokemonScale = 295,
        .pokemonOffset = 65534,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PELIPPER] =
    {
        // Pelipper
        .categoryName = _("WASSERVOGEL"),
        .height = 12,
        .weight = 280,
        .descriptionPage1 = DexDescription_Pelipper_1,
        .descriptionPage2 = DexDescription_Pelipper_2,
        .pokemonScale = 288,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RALTS] =
    {
        // Trasla
        .categoryName = _("GEFÜHL"),
        .height = 4,
        .weight = 66,
        .descriptionPage1 = DexDescription_Trasla_1,
        .descriptionPage2 = DexDescription_Trasla_2,
        .pokemonScale = 457,
        .pokemonOffset = 65533,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KIRLIA] =
    {
        // Kirlia
        .categoryName = _("EMOTION"),
        .height = 8,
        .weight = 202,
        .descriptionPage1 = DexDescription_Kirlia_1,
        .descriptionPage2 = DexDescription_Kirlia_2,
        .pokemonScale = 354,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GARDEVOIR] =
    {
        // Guardevoir
        .categoryName = _("UMARMUNG"),
        .height = 16,
        .weight = 484,
        .descriptionPage1 = DexDescription_Guardevoir_1,
        .descriptionPage2 = DexDescription_Guardevoir_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SURSKIT] =
    {
        // Gehweiher
        .categoryName = _("WASSERGEHER"),
        .height = 5,
        .weight = 17,
        .descriptionPage1 = DexDescription_Gehweiher_1,
        .descriptionPage2 = DexDescription_Gehweiher_2,
        .pokemonScale = 375,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MASQUERAIN] =
    {
        // Maskeregen
        .categoryName = _("AUGE"),
        .height = 8,
        .weight = 36,
        .descriptionPage1 = DexDescription_Maskeregen_1,
        .descriptionPage2 = DexDescription_Maskeregen_2,
        .pokemonScale = 378,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHROOMISH] =
    {
        // Knilz
        .categoryName = _("PILZ"),
        .height = 4,
        .weight = 45,
        .descriptionPage1 = DexDescription_Knilz_1,
        .descriptionPage2 = DexDescription_Knilz_2,
        .pokemonScale = 513,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BRELOOM] =
    {
        // Kapilz
        .categoryName = _("PILZ"),
        .height = 12,
        .weight = 392,
        .descriptionPage1 = DexDescription_Kapilz_1,
        .descriptionPage2 = DexDescription_Kapilz_2,
        .pokemonScale = 324,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SLAKOTH] =
    {
        // Bummelz
        .categoryName = _("FAULPELZ"),
        .height = 8,
        .weight = 240,
        .descriptionPage1 = DexDescription_Bummelz_1,
        .descriptionPage2 = DexDescription_Bummelz_2,
        .pokemonScale = 291,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VIGOROTH] =
    {
        // Muntier
        .categoryName = _("WILDAFFE"),
        .height = 14,
        .weight = 465,
        .descriptionPage1 = DexDescription_Muntier_1,
        .descriptionPage2 = DexDescription_Muntier_2,
        .pokemonScale = 301,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SLAKING] =
    {
        // Letarking
        .categoryName = _("MÜSSIG"),
        .height = 20,
        .weight = 1305,
        .descriptionPage1 = DexDescription_Letarking_1,
        .descriptionPage2 = DexDescription_Letarking_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 300,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_NINCADA] =
    {
        // Nincada
        .categoryName = _("VORBEREITER"),
        .height = 5,
        .weight = 55,
        .descriptionPage1 = DexDescription_Nincada_1,
        .descriptionPage2 = DexDescription_Nincada_2,
        .pokemonScale = 405,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NINJASK] =
    {
        // Ninjask
        .categoryName = _("NINJA"),
        .height = 8,
        .weight = 120,
        .descriptionPage1 = DexDescription_Ninjask_1,
        .descriptionPage2 = DexDescription_Ninjask_2,
        .pokemonScale = 383,
        .pokemonOffset = 65527,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHEDINJA] =
    {
        // Ninjatom
        .categoryName = _("HÄUTUNG"),
        .height = 8,
        .weight = 12,
        .descriptionPage1 = DexDescription_Ninjatom_1,
        .descriptionPage2 = DexDescription_Ninjatom_2,
        .pokemonScale = 372,
        .pokemonOffset = 65528,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WHISMUR] =
    {
        // Flurmel
        .categoryName = _("FLÜSTER"),
        .height = 6,
        .weight = 163,
        .descriptionPage1 = DexDescription_Flurmel_1,
        .descriptionPage2 = DexDescription_Flurmel_2,
        .pokemonScale = 373,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LOUDRED] =
    {
        // Krakeelo
        .categoryName = _("LAUTHALS"),
        .height = 10,
        .weight = 405,
        .descriptionPage1 = DexDescription_Krakeelo_1,
        .descriptionPage2 = DexDescription_Krakeelo_2,
        .pokemonScale = 356,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_EXPLOUD] =
    {
        // Krawumms
        .categoryName = _("KRACH"),
        .height = 15,
        .weight = 840,
        .descriptionPage1 = DexDescription_Krawumms_1,
        .descriptionPage2 = DexDescription_Krawumms_2,
        .pokemonScale = 284,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAKUHITA] =
    {
        // Makuhita
        .categoryName = _("COURAGE"),
        .height = 10,
        .weight = 864,
        .descriptionPage1 = DexDescription_Makuhita_1,
        .descriptionPage2 = DexDescription_Makuhita_2,
        .pokemonScale = 256,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HARIYAMA] =
    {
        // Hariyama
        .categoryName = _("ARMWURF"),
        .height = 23,
        .weight = 2538,
        .descriptionPage1 = DexDescription_Hariyama_1,
        .descriptionPage2 = DexDescription_Hariyama_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 343,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_AZURILL] =
    {
        // Azurill
        .categoryName = _("GEPUNKTET"),
        .height = 2,
        .weight = 20,
        .descriptionPage1 = DexDescription_Azurill_1,
        .descriptionPage2 = DexDescription_Azurill_2,
        .pokemonScale = 603,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_NOSEPASS] =
    {
        // Nasgnet
        .categoryName = _("KOMPASS"),
        .height = 10,
        .weight = 970,
        .descriptionPage1 = DexDescription_Nasgnet_1,
        .descriptionPage2 = DexDescription_Nasgnet_2,
        .pokemonScale = 256,
        .pokemonOffset = 9,
        .trainerScale = 289,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_SKITTY] =
    {
        // Eneco
        .categoryName = _("KÄTZCHEN"),
        .height = 6,
        .weight = 110,
        .descriptionPage1 = DexDescription_Eneco_1,
        .descriptionPage2 = DexDescription_Eneco_2,
        .pokemonScale = 492,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DELCATTY] =
    {
        // Enekoro
        .categoryName = _("EINGEBILDET"),
        .height = 11,
        .weight = 326,
        .descriptionPage1 = DexDescription_Enekoro_1,
        .descriptionPage2 = DexDescription_Enekoro_2,
        .pokemonScale = 322,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SABLEYE] =
    {
        // Zobiris
        .categoryName = _("FINSTERNIS"),
        .height = 5,
        .weight = 110,
        .descriptionPage1 = DexDescription_Zobiris_1,
        .descriptionPage2 = DexDescription_Zobiris_2,
        .pokemonScale = 451,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MAWILE] =
    {
        // Flunkifer
        .categoryName = _("SCHWINDLER"),
        .height = 6,
        .weight = 115,
        .descriptionPage1 = DexDescription_Flunkifer_1,
        .descriptionPage2 = DexDescription_Flunkifer_2,
        .pokemonScale = 466,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ARON] =
    {
        // Stollunior
        .categoryName = _("EISENPANZER"),
        .height = 4,
        .weight = 600,
        .descriptionPage1 = DexDescription_Stollunior_1,
        .descriptionPage2 = DexDescription_Stollunior_2,
        .pokemonScale = 419,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LAIRON] =
    {
        // Stollrak
        .categoryName = _("EISENPANZER"),
        .height = 9,
        .weight = 1200,
        .descriptionPage1 = DexDescription_Stollrak_1,
        .descriptionPage2 = DexDescription_Stollrak_2,
        .pokemonScale = 275,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_AGGRON] =
    {
        // Stolloss
        .categoryName = _("EISENPANZER"),
        .height = 21,
        .weight = 3600,
        .descriptionPage1 = DexDescription_Stolloss_1,
        .descriptionPage2 = DexDescription_Stolloss_2,
        .pokemonScale = 256,
        .pokemonOffset = 65535,
        .trainerScale = 350,
        .trainerOffset = 6,
    },
    [NATIONAL_DEX_MEDITITE] =
    {
        // Meditie
        .categoryName = _("MEDITATION"),
        .height = 6,
        .weight = 112,
        .descriptionPage1 = DexDescription_Meditie_1,
        .descriptionPage2 = DexDescription_Meditie_2,
        .pokemonScale = 465,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MEDICHAM] =
    {
        // Meditalis
        .categoryName = _("MEDITATION"),
        .height = 13,
        .weight = 315,
        .descriptionPage1 = DexDescription_Meditalis_1,
        .descriptionPage2 = DexDescription_Meditalis_2,
        .pokemonScale = 298,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ELECTRIKE] =
    {
        // Frizelbliz
        .categoryName = _("GEWITTER"),
        .height = 6,
        .weight = 152,
        .descriptionPage1 = DexDescription_Frizelbliz_1,
        .descriptionPage2 = DexDescription_Frizelbliz_2,
        .pokemonScale = 290,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MANECTRIC] =
    {
        // Voltenso
        .categoryName = _("ENTLADUNG"),
        .height = 15,
        .weight = 402,
        .descriptionPage1 = DexDescription_Voltenso_1,
        .descriptionPage2 = DexDescription_Voltenso_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 257,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_PLUSLE] =
    {
        // Plusle
        .categoryName = _("JUBEL"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = DexDescription_Plusle_1,
        .descriptionPage2 = DexDescription_Plusle_2,
        .pokemonScale = 515,
        .pokemonOffset = 65527,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MINUN] =
    {
        // Minun
        .categoryName = _("JUBEL"),
        .height = 4,
        .weight = 42,
        .descriptionPage1 = DexDescription_Minun_1,
        .descriptionPage2 = DexDescription_Minun_2,
        .pokemonScale = 512,
        .pokemonOffset = 65529,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VOLBEAT] =
    {
        // Volbeat
        .categoryName = _("LIBELLE"),
        .height = 7,
        .weight = 177,
        .descriptionPage1 = DexDescription_Volbeat_1,
        .descriptionPage2 = DexDescription_Volbeat_2,
        .pokemonScale = 442,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ILLUMISE] =
    {
        // Illumise
        .categoryName = _("LIBELLE"),
        .height = 6,
        .weight = 177,
        .descriptionPage1 = DexDescription_Illumise_1,
        .descriptionPage2 = DexDescription_Illumise_2,
        .pokemonScale = 572,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ROSELIA] =
    {
        // Roselia
        .categoryName = _("DORN"),
        .height = 3,
        .weight = 20,
        .descriptionPage1 = DexDescription_Roselia_1,
        .descriptionPage2 = DexDescription_Roselia_2,
        .pokemonScale = 677,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GULPIN] =
    {
        // Schluppuck
        .categoryName = _("MAGEN"),
        .height = 4,
        .weight = 103,
        .descriptionPage1 = DexDescription_Schluppuck_1,
        .descriptionPage2 = DexDescription_Schluppuck_2,
        .pokemonScale = 593,
        .pokemonOffset = 23,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SWALOT] =
    {
        // Schlukwech
        .categoryName = _("GIFTBEUTEL"),
        .height = 17,
        .weight = 800,
        .descriptionPage1 = DexDescription_Schlukwech_1,
        .descriptionPage2 = DexDescription_Schlukwech_2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 345,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_CARVANHA] =
    {
        // Kanivanha
        .categoryName = _("GNADENLOS"),
        .height = 8,
        .weight = 208,
        .descriptionPage1 = DexDescription_Kanivanha_1,
        .descriptionPage2 = DexDescription_Kanivanha_2,
        .pokemonScale = 362,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHARPEDO] =
    {
        // Tohaido
        .categoryName = _("BRUTAL"),
        .height = 18,
        .weight = 888,
        .descriptionPage1 = DexDescription_Tohaido_1,
        .descriptionPage2 = DexDescription_Tohaido_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 317,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_WAILMER] =
    {
        // Wailmer
        .categoryName = _("KUGELWAL"),
        .height = 20,
        .weight = 1300,
        .descriptionPage1 = DexDescription_Wailmer_1,
        .descriptionPage2 = DexDescription_Wailmer_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 493,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WAILORD] =
    {
        // Wailord
        .categoryName = _("FLUTWAL"),
        .height = 145,
        .weight = 3980,
        .descriptionPage1 = DexDescription_Wailord_1,
        .descriptionPage2 = DexDescription_Wailord_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 1352,
        .trainerOffset = 18,
    },
    [NATIONAL_DEX_NUMEL] =
    {
        // Camaub
        .categoryName = _("TAUBHEIT"),
        .height = 7,
        .weight = 240,
        .descriptionPage1 = DexDescription_Camaub_1,
        .descriptionPage2 = DexDescription_Camaub_2,
        .pokemonScale = 342,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CAMERUPT] =
    {
        // Camerupt
        .categoryName = _("AUSBRUCH"),
        .height = 19,
        .weight = 2200,
        .descriptionPage1 = DexDescription_Camerupt_1,
        .descriptionPage2 = DexDescription_Camerupt_2,
        .pokemonScale = 256,
        .pokemonOffset = 7,
        .trainerScale = 345,
        .trainerOffset = 6,
    },
    [NATIONAL_DEX_TORKOAL] =
    {
        // Qurtel
        .categoryName = _("KOHLE"),
        .height = 5,
        .weight = 804,
        .descriptionPage1 = DexDescription_Qurtel_1,
        .descriptionPage2 = DexDescription_Qurtel_2,
        .pokemonScale = 390,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SPOINK] =
    {
        // Spoink
        .categoryName = _("SPRUNGFEDER"),
        .height = 7,
        .weight = 306,
        .descriptionPage1 = DexDescription_Spoink_1,
        .descriptionPage2 = DexDescription_Spoink_2,
        .pokemonScale = 423,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GRUMPIG] =
    {
        // Groink
        .categoryName = _("MANIPULATOR"),
        .height = 9,
        .weight = 715,
        .descriptionPage1 = DexDescription_Groink_1,
        .descriptionPage2 = DexDescription_Groink_2,
        .pokemonScale = 358,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SPINDA] =
    {
        // Pandir
        .categoryName = _("PUNKT-PANDA"),
        .height = 11,
        .weight = 50,
        .descriptionPage1 = DexDescription_Pandir_1,
        .descriptionPage2 = DexDescription_Pandir_2,
        .pokemonScale = 321,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_TRAPINCH] =
    {
        // Knacklion
        .categoryName = _("AMEISENLÖWE"),
        .height = 7,
        .weight = 150,
        .descriptionPage1 = DexDescription_Knacklion_1,
        .descriptionPage2 = DexDescription_Knacklion_2,
        .pokemonScale = 298,
        .pokemonOffset = 17,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_VIBRAVA] =
    {
        // Vibrava
        .categoryName = _("VIBRATION"),
        .height = 11,
        .weight = 153,
        .descriptionPage1 = DexDescription_Vibrava_1,
        .descriptionPage2 = DexDescription_Vibrava_2,
        .pokemonScale = 370,
        .pokemonOffset = 11,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FLYGON] =
    {
        // Libelldra
        .categoryName = _("MYSTIK"),
        .height = 20,
        .weight = 820,
        .descriptionPage1 = DexDescription_Libelldra_1,
        .descriptionPage2 = DexDescription_Libelldra_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 268,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_CACNEA] =
    {
        // Tuska
        .categoryName = _("KAKTUS"),
        .height = 4,
        .weight = 513,
        .descriptionPage1 = DexDescription_Tuska_1,
        .descriptionPage2 = DexDescription_Tuska_2,
        .pokemonScale = 455,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CACTURNE] =
    {
        // Noktuska
        .categoryName = _("VOGELSCHOCK"),
        .height = 13,
        .weight = 774,
        .descriptionPage1 = DexDescription_Noktuska_1,
        .descriptionPage2 = DexDescription_Noktuska_2,
        .pokemonScale = 327,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SWABLU] =
    {
        // Wablu
        .categoryName = _("WOLLVOGEL"),
        .height = 4,
        .weight = 12,
        .descriptionPage1 = DexDescription_Wablu_1,
        .descriptionPage2 = DexDescription_Wablu_2,
        .pokemonScale = 422,
        .pokemonOffset = 65528,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ALTARIA] =
    {
        // Altaria
        .categoryName = _("SUMMSEL"),
        .height = 11,
        .weight = 206,
        .descriptionPage1 = DexDescription_Altaria_1,
        .descriptionPage2 = DexDescription_Altaria_2,
        .pokemonScale = 327,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ZANGOOSE] =
    {
        // Sengo
        .categoryName = _("FRETTKATZ"),
        .height = 13,
        .weight = 403,
        .descriptionPage1 = DexDescription_Sengo_1,
        .descriptionPage2 = DexDescription_Sengo_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SEVIPER] =
    {
        // Vipitis
        .categoryName = _("REISSZAHN"),
        .height = 27,
        .weight = 525,
        .descriptionPage1 = DexDescription_Vipitis_1,
        .descriptionPage2 = DexDescription_Vipitis_2,
        .pokemonScale = 275,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LUNATONE] =
    {
        // Lunastein
        .categoryName = _("METEORIT"),
        .height = 10,
        .weight = 1680,
        .descriptionPage1 = DexDescription_Lunastein_1,
        .descriptionPage2 = DexDescription_Lunastein_2,
        .pokemonScale = 300,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SOLROCK] =
    {
        // Sonnfel
        .categoryName = _("METEORIT"),
        .height = 12,
        .weight = 1540,
        .descriptionPage1 = DexDescription_Sonnfel_1,
        .descriptionPage2 = DexDescription_Sonnfel_2,
        .pokemonScale = 328,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BARBOACH] =
    {
        // Schmerbe
        .categoryName = _("BARTHAAR"),
        .height = 4,
        .weight = 19,
        .descriptionPage1 = DexDescription_Schmerbe_1,
        .descriptionPage2 = DexDescription_Schmerbe_2,
        .pokemonScale = 581,
        .pokemonOffset = 65533,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WHISCASH] =
    {
        // Welsar
        .categoryName = _("BARTHAAR"),
        .height = 9,
        .weight = 236,
        .descriptionPage1 = DexDescription_Welsar_1,
        .descriptionPage2 = DexDescription_Welsar_2,
        .pokemonScale = 317,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CORPHISH] =
    {
        // Krebscorps
        .categoryName = _("GROBIAN"),
        .height = 6,
        .weight = 115,
        .descriptionPage1 = DexDescription_Krebscorps_1,
        .descriptionPage2 = DexDescription_Krebscorps_2,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CRAWDAUNT] =
    {
        // Krebutack
        .categoryName = _("SCHLINGEL"),
        .height = 11,
        .weight = 328,
        .descriptionPage1 = DexDescription_Krebutack_1,
        .descriptionPage2 = DexDescription_Krebutack_2,
        .pokemonScale = 365,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BALTOY] =
    {
        // Puppance
        .categoryName = _("LEHMPUPPE"),
        .height = 5,
        .weight = 215,
        .descriptionPage1 = DexDescription_Puppance_1,
        .descriptionPage2 = DexDescription_Puppance_2,
        .pokemonScale = 457,
        .pokemonOffset = 21,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CLAYDOL] =
    {
        // Lepumentas
        .categoryName = _("LEHMPUPPE"),
        .height = 15,
        .weight = 1080,
        .descriptionPage1 = DexDescription_Lepumentas_1,
        .descriptionPage2 = DexDescription_Lepumentas_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 280,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_LILEEP] =
    {
        // Liliep
        .categoryName = _("SEEANEMONE"),
        .height = 10,
        .weight = 238,
        .descriptionPage1 = DexDescription_Liliep_1,
        .descriptionPage2 = DexDescription_Liliep_2,
        .pokemonScale = 305,
        .pokemonOffset = 8,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CRADILY] =
    {
        // Wielie
        .categoryName = _("RANKFÜSSER"),
        .height = 15,
        .weight = 604,
        .descriptionPage1 = DexDescription_Wielie_1,
        .descriptionPage2 = DexDescription_Wielie_2,
        .pokemonScale = 267,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ANORITH] =
    {
        // Anorith
        .categoryName = _("KREBSSENIOR"),
        .height = 7,
        .weight = 125,
        .descriptionPage1 = DexDescription_Anorith_1,
        .descriptionPage2 = DexDescription_Anorith_2,
        .pokemonScale = 296,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ARMALDO] =
    {
        // Armaldo
        .categoryName = _("SCHILD"),
        .height = 15,
        .weight = 682,
        .descriptionPage1 = DexDescription_Armaldo_1,
        .descriptionPage2 = DexDescription_Armaldo_2,
        .pokemonScale = 312,
        .pokemonOffset = 3,
        .trainerScale = 271,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_FEEBAS] =
    {
        // Barschwa
        .categoryName = _("FISCH"),
        .height = 6,
        .weight = 74,
        .descriptionPage1 = DexDescription_Barschwa_1,
        .descriptionPage2 = DexDescription_Barschwa_2,
        .pokemonScale = 423,
        .pokemonOffset = 65532,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_MILOTIC] =
    {
        // Milotic
        .categoryName = _("ZARTHEIT"),
        .height = 62,
        .weight = 1620,
        .descriptionPage1 = DexDescription_Milotic_1,
        .descriptionPage2 = DexDescription_Milotic_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 360,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_CASTFORM] =
    {
        // Formeo
        .categoryName = _("WETTER"),
        .height = 3,
        .weight = 8,
        .descriptionPage1 = DexDescription_Formeo_1,
        .descriptionPage2 = DexDescription_Formeo_2,
        .pokemonScale = 435,
        .pokemonOffset = 65531,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_KECLEON] =
    {
        // Kecleon
        .categoryName = _("FARBENSPIEL"),
        .height = 10,
        .weight = 220,
        .descriptionPage1 = DexDescription_Kecleon_1,
        .descriptionPage2 = DexDescription_Kecleon_2,
        .pokemonScale = 316,
        .pokemonOffset = 10,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHUPPET] =
    {
        // Shuppet
        .categoryName = _("PUPPE"),
        .height = 6,
        .weight = 23,
        .descriptionPage1 = DexDescription_Shuppet_1,
        .descriptionPage2 = DexDescription_Shuppet_2,
        .pokemonScale = 440,
        .pokemonOffset = 20,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BANETTE] =
    {
        // Banette
        .categoryName = _("MARIONETTE"),
        .height = 11,
        .weight = 125,
        .descriptionPage1 = DexDescription_Banette_1,
        .descriptionPage2 = DexDescription_Banette_2,
        .pokemonScale = 262,
        .pokemonOffset = 9,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DUSKULL] =
    {
        // Zwirrlicht
        .categoryName = _("REQUIEM"),
        .height = 8,
        .weight = 150,
        .descriptionPage1 = DexDescription_Zwirrlicht_1,
        .descriptionPage2 = DexDescription_Zwirrlicht_2,
        .pokemonScale = 406,
        .pokemonOffset = 65532,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DUSCLOPS] =
    {
        // Zwirrklop
        .categoryName = _("WINK"),
        .height = 16,
        .weight = 306,
        .descriptionPage1 = DexDescription_Zwirrklop_1,
        .descriptionPage2 = DexDescription_Zwirrklop_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 299,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_TROPIUS] =
    {
        // Tropius
        .categoryName = _("OBST"),
        .height = 20,
        .weight = 1000,
        .descriptionPage1 = DexDescription_Tropius_1,
        .descriptionPage2 = DexDescription_Tropius_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 344,
        .trainerOffset = 7,
    },
    [NATIONAL_DEX_CHIMECHO] =
    {
        // Palimpalim
        .categoryName = _("WINDSPIEL"),
        .height = 6,
        .weight = 10,
        .descriptionPage1 = DexDescription_Palimpalim_1,
        .descriptionPage2 = DexDescription_Palimpalim_2,
        .pokemonScale = 505,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_ABSOL] =
    {
        // Absol
        .categoryName = _("DESASTER"),
        .height = 12,
        .weight = 470,
        .descriptionPage1 = DexDescription_Absol_1,
        .descriptionPage2 = DexDescription_Absol_2,
        .pokemonScale = 301,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WYNAUT] =
    {
        // Isso
        .categoryName = _("STRAHLEKIND"),
        .height = 6,
        .weight = 140,
        .descriptionPage1 = DexDescription_Isso_1,
        .descriptionPage2 = DexDescription_Isso_2,
        .pokemonScale = 484,
        .pokemonOffset = 19,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SNORUNT] =
    {
        // Schneppke
        .categoryName = _("SCHNEEHUT"),
        .height = 7,
        .weight = 168,
        .descriptionPage1 = DexDescription_Schneppke_1,
        .descriptionPage2 = DexDescription_Schneppke_2,
        .pokemonScale = 380,
        .pokemonOffset = 15,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GLALIE] =
    {
        // Firnontor
        .categoryName = _("ANTLITZ"),
        .height = 15,
        .weight = 2565,
        .descriptionPage1 = DexDescription_Firnontor_1,
        .descriptionPage2 = DexDescription_Firnontor_2,
        .pokemonScale = 256,
        .pokemonOffset = 3,
        .trainerScale = 344,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SPHEAL] =
    {
        // Seemops
        .categoryName = _("APPLAUS"),
        .height = 8,
        .weight = 395,
        .descriptionPage1 = DexDescription_Seemops_1,
        .descriptionPage2 = DexDescription_Seemops_2,
        .pokemonScale = 315,
        .pokemonOffset = 16,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SEALEO] =
    {
        // Seejong
        .categoryName = _("SPIELBALL"),
        .height = 11,
        .weight = 876,
        .descriptionPage1 = DexDescription_Seejong_1,
        .descriptionPage2 = DexDescription_Seejong_2,
        .pokemonScale = 338,
        .pokemonOffset = 13,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_WALREIN] =
    {
        // Walraisa
        .categoryName = _("EISBRECHER"),
        .height = 14,
        .weight = 1506,
        .descriptionPage1 = DexDescription_Walraisa_1,
        .descriptionPage2 = DexDescription_Walraisa_2,
        .pokemonScale = 316,
        .pokemonOffset = 4,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_CLAMPERL] =
    {
        // Perlu
        .categoryName = _("MUSCHEL"),
        .height = 4,
        .weight = 525,
        .descriptionPage1 = DexDescription_Perlu_1,
        .descriptionPage2 = DexDescription_Perlu_2,
        .pokemonScale = 691,
        .pokemonOffset = 22,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_HUNTAIL] =
    {
        // Aalabyss
        .categoryName = _("TIEFSEE"),
        .height = 17,
        .weight = 270,
        .descriptionPage1 = DexDescription_Aalabyss_1,
        .descriptionPage2 = DexDescription_Aalabyss_2,
        .pokemonScale = 307,
        .pokemonOffset = 1,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_GOREBYSS] =
    {
        // Saganabyss
        .categoryName = _("SÜDSEE"),
        .height = 18,
        .weight = 226,
        .descriptionPage1 = DexDescription_Saganabyss_1,
        .descriptionPage2 = DexDescription_Saganabyss_2,
        .pokemonScale = 278,
        .pokemonOffset = 5,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_RELICANTH] =
    {
        // Relicanth
        .categoryName = _("BESTAND"),
        .height = 10,
        .weight = 234,
        .descriptionPage1 = DexDescription_Relicanth_1,
        .descriptionPage2 = DexDescription_Relicanth_2,
        .pokemonScale = 316,
        .pokemonOffset = 7,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LUVDISC] =
    {
        // Liebiskus
        .categoryName = _("RENDEZVOUS"),
        .height = 6,
        .weight = 87,
        .descriptionPage1 = DexDescription_Liebiskus_1,
        .descriptionPage2 = DexDescription_Liebiskus_2,
        .pokemonScale = 371,
        .pokemonOffset = 2,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BAGON] =
    {
        // Kindwurm
        .categoryName = _("STEINHAUPT"),
        .height = 6,
        .weight = 421,
        .descriptionPage1 = DexDescription_Kindwurm_1,
        .descriptionPage2 = DexDescription_Kindwurm_2,
        .pokemonScale = 448,
        .pokemonOffset = 18,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SHELGON] =
    {
        // Draschel
        .categoryName = _("DURCHSTEHER"),
        .height = 11,
        .weight = 1105,
        .descriptionPage1 = DexDescription_Draschel_1,
        .descriptionPage2 = DexDescription_Draschel_2,
        .pokemonScale = 311,
        .pokemonOffset = 12,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_SALAMENCE] =
    {
        // Brutalanda
        .categoryName = _("DRACHE"),
        .height = 15,
        .weight = 1026,
        .descriptionPage1 = DexDescription_Brutalanda_1,
        .descriptionPage2 = DexDescription_Brutalanda_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_BELDUM] =
    {
        // Tanhel
        .categoryName = _("EISENKUGEL"),
        .height = 6,
        .weight = 952,
        .descriptionPage1 = DexDescription_Tanhel_1,
        .descriptionPage2 = DexDescription_Tanhel_2,
        .pokemonScale = 414,
        .pokemonOffset = 65535,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_METANG] =
    {
        // Metang
        .categoryName = _("EISENKLAUE"),
        .height = 12,
        .weight = 2025,
        .descriptionPage1 = DexDescription_Metang_1,
        .descriptionPage2 = DexDescription_Metang_2,
        .pokemonScale = 256,
        .pokemonOffset = 6,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_METAGROSS] =
    {
        // Metagross
        .categoryName = _("EISENFUSS"),
        .height = 16,
        .weight = 5500,
        .descriptionPage1 = DexDescription_Metagross_1,
        .descriptionPage2 = DexDescription_Metagross_2,
        .pokemonScale = 256,
        .pokemonOffset = 4,
        .trainerScale = 447,
        .trainerOffset = 9,
    },
    [NATIONAL_DEX_REGIROCK] =
    {
        // Regirock
        .categoryName = _("STEINGIPFEL"),
        .height = 17,
        .weight = 2300,
        .descriptionPage1 = DexDescription_Regirock_1,
        .descriptionPage2 = DexDescription_Regirock_2,
        .pokemonScale = 256,
        .pokemonOffset = 2,
        .trainerScale = 309,
        .trainerOffset = 1,
    },
    [NATIONAL_DEX_REGICE] =
    {
        // Regice
        .categoryName = _("EISBERG"),
        .height = 18,
        .weight = 1750,
        .descriptionPage1 = DexDescription_Regice_1,
        .descriptionPage2 = DexDescription_Regice_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 301,
        .trainerOffset = 2,
    },
    [NATIONAL_DEX_REGISTEEL] =
    {
        // Registeel
        .categoryName = _("EISEN"),
        .height = 19,
        .weight = 2050,
        .descriptionPage1 = DexDescription_Registeel_1,
        .descriptionPage2 = DexDescription_Registeel_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 359,
        .trainerOffset = 6,
    },
    [NATIONAL_DEX_LATIAS] =
    {
        // Latias
        .categoryName = _("ÄON"),
        .height = 14,
        .weight = 400,
        .descriptionPage1 = DexDescription_Latias_1,
        .descriptionPage2 = DexDescription_Latias_2,
        .pokemonScale = 304,
        .pokemonOffset = 3,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_LATIOS] =
    {
        // Latios
        .categoryName = _("ÄON"),
        .height = 20,
        .weight = 600,
        .descriptionPage1 = DexDescription_Latios_1,
        .descriptionPage2 = DexDescription_Latios_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 294,
        .trainerOffset = 3,
    },
    [NATIONAL_DEX_KYOGRE] =
    {
        // Kyogre
        .categoryName = _("SEEGRÜNDLER"),
        .height = 45,
        .weight = 3520,
        .descriptionPage1 = DexDescription_Kyogre_1,
        .descriptionPage2 = DexDescription_Kyogre_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 614,
        .trainerOffset = 13,
    },
    [NATIONAL_DEX_GROUDON] =
    {
        // Groudon
        .categoryName = _("KONTINENT"),
        .height = 35,
        .weight = 9500,
        .descriptionPage1 = DexDescription_Groudon_1,
        .descriptionPage2 = DexDescription_Groudon_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 515,
        .trainerOffset = 14,
    },
    [NATIONAL_DEX_RAYQUAZA] =
    {
        // Rayquaza
        .categoryName = _("HIMMELHOCH"),
        .height = 70,
        .weight = 2065,
        .descriptionPage1 = DexDescription_Rayquaza_1,
        .descriptionPage2 = DexDescription_Rayquaza_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 448,
        .trainerOffset = 12,
    },
    [NATIONAL_DEX_JIRACHI] =
    {
        // Jirachi
        .categoryName = _("WÜNSCHER"),
        .height = 3,
        .weight = 11,
        .descriptionPage1 = DexDescription_Jirachi_1,
        .descriptionPage2 = DexDescription_Jirachi_2,
        .pokemonScale = 608,
        .pokemonOffset = 65528,
        .trainerScale = 256,
        .trainerOffset = 0,
    },
    [NATIONAL_DEX_DEOXYS] =
    {
        // Deoxys
        .categoryName = _("DNS"),
        .height = 17,
        .weight = 608,
        .descriptionPage1 = DexDescription_Deoxys_1,
        .descriptionPage2 = DexDescription_Deoxys_2,
        .pokemonScale = 256,
        .pokemonOffset = 0,
        .trainerScale = 290,
        .trainerOffset = 2,
    },
};
