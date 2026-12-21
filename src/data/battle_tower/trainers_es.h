const struct BattleTowerTrainer gBattleTowerTrainers[BATTLE_TOWER_TRAINERS_COUNT] =
{
    [BATTLE_TOWER_TRAINER_ALVIN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = _("ABEL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_HAVE, EC_WORD_THOSE_ARE, EC_WORD_LIE, EC_WORD_FIGHTS, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("GASPAR"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_LAY, EC_WORD_OR, EC_WORD_LISTEN, EC_WORD_PUSHOVER, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("CELINA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_LIKE, EC_WORD_THAT_S, EC_WORD_ADVENTURE, EC_WORD_AND, EC_WORD_FIGHTS}
    },
    [BATTLE_TOWER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("CHEN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_UM, EC_WORD_JUST, EC_WORD_SPIRIT, EC_WORD_RECOMMEND, EC_WORD_WIN}
    },
    [BATTLE_TOWER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("YOSHI"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_NITWIT, EC_WORD_TOO_LATE, EC_WORD_POKEMON, EC_WORD_OUT, EC_WORD_A_TINY_BIT, EC_WORD_BATTLE}
    },
    [BATTLE_TOWER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("TEÓFILA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_AIM, EC_WORD_HOBBY, EC_WORD_EXCL_EXCL, EC_WORD_HIGH, EC_WORD_FIGHTS, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("CEFE"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_HEH, EC_WORD_ABSOLUTELY, EC_WORD_GO_EASY, EC_WORD_AND, EC_WORD_ABSOLUTELY, EC_WORD_TAKE_THAT}
    },
    [BATTLE_TOWER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("GIL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_A, EC_WORD_AN, EC_WORD_MUST_BE, EC_WORD_VACATION, EC_WORD_CHOICE, EC_WORD_DEEP}
    },
    [BATTLE_TOWER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = _("ADA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_TO_THEM, EC_WORD_THERE, EC_WORD_SHALLOW, EC_WORD_LISTEN, EC_WORD_ONLY, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("QUINA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_ARE, EC_WORD_NOT_VERY, EC_WORD_NATURALLY, EC_WORD_DESTROYED, EC_WORD_I_VE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("GRAU"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_OK_QUES, EC_WORD_NITWIT, EC_WORD_MAYBE, EC_WORD_ABOUT, EC_WORD_CONFUSED, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("IMANOL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_NOW, EC_WORD_OR, EC_WORD_LISTEN, EC_WORD_BE, EC_WORD_I, EC_WORD_DECIDED}
    },
    [BATTLE_TOWER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("CÁNDIDA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_MOMENTUM, EC_WORD_QUES_EXCL, EC_WORD_AND, EC_WORD_YOU, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("EVELIO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_GWAHAHAHA, EC_WORD_ABSOLUTELY, EC_WORD_TIMES, EC_WORD_MEAN, EC_WORD_THE, EC_MOVE2(PAY_DAY)}
    },
    [BATTLE_TOWER_TRAINER_CASSIE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("CONSU"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_LET_S, EC_WORD_VERY, EC_WORD_APPROVED, EC_EMPTY_WORD, EC_WORD_SOMEHOW, EC_WORD_THOSE}
    },
    [BATTLE_TOWER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("JACINTO"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_HEH, EC_EMPTY_WORD, EC_WORD_WHERE, EC_WORD_OVER, EC_WORD_CAN_T_WIN, EC_WORD_ANOTHER}
    },
    [BATTLE_TOWER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("JOSEFA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_BELOW, EC_WORD_EVEN_SO, EC_WORD_LAY, EC_WORD_ALL, EC_WORD_THE, EC_WORD_BATTLE}
    },
    [BATTLE_TOWER_TRAINER_LES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("LÁZARO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I, EC_WORD_ISN_T_IT_QUES, EC_WORD_BEING, EC_WORD_AND, EC_WORD_YOU, EC_WORD_NORMAL}
    },
    [BATTLE_TOWER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = _("CELES"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ISN_T, EC_WORD_WHERE, EC_WORD_EASY, EC_WORD_PLUS, EC_WORD_THAT_S, EC_WORD_THOSE_WERE}
    },
    [BATTLE_TOWER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = _("LAUREN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_DOWN, EC_WORD_CAN_WIN, EC_WORD_EXCL, EC_WORD_CAN, EC_WORD_WIN}
    },
    [BATTLE_TOWER_TRAINER_RACHAEL] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = _("REBECA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_LIKE, EC_WORD_WALK, EC_WORD_MISS, EC_WORD_TOO_LATE, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("HORACIO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_HERE, EC_WORD_FOR, EC_WORD_TOO_LATE, EC_WORD_SHINE, EC_WORD_TWIRLING, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = _("MANOLO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_FOR_NOW, EC_WORD_GENIUS, EC_WORD_AND, EC_WORD_ON, EC_WORD_WIN}
    },
    [BATTLE_TOWER_TRAINER_IRWIN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("IÑAQUI"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_TOO, EC_WORD_TRULY, EC_WORD_JUST, EC_WORD_MATCH, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("ELADIA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_WONDER, EC_WORD_LISTEN, EC_WORD_SMITE, EC_WORD_THE, EC_WORD_A_TINY_BIT, EC_WORD_BATTLE}
    },
    [BATTLE_TOWER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("AMPARO"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_AROUND, EC_WORD_TIMES, EC_WORD_BUT, EC_WORD_WHERE, EC_WORD_ABSOLUTELY, EC_WORD_DECIDE}
    },
    [BATTLE_TOWER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("RENATA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_NATURALLY, EC_WORD_AREN_T, EC_WORD_APPROVED, EC_WORD_TO, EC_WORD_POKEMON, EC_WORD_FULL}
    },
    [BATTLE_TOWER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("ADOLFO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_DECIDE, EC_WORD_LISTEN, EC_WORD_TOO_LATE, EC_WORD_LATE, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_TREVOR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("TORIBIO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_RICKETY, EC_WORD_JUST, EC_WORD_RIVAL, EC_WORD_CHOICE, EC_WORD_DON_T, EC_WORD_HERE}
    },
    [BATTLE_TOWER_TRAINER_COLETTE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("CONCHI"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_LOOK, EC_WORD_MISS, EC_WORD_JUST, EC_MOVE2(BELLY_DRUM), EC_WORD_SHINE, EC_MOVE2(POUND)}
    },
    [BATTLE_TOWER_TRAINER_PAULA] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("PAULA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_NATURALLY, EC_WORD_YOU_RE, EC_WORD_BUT, EC_WORD_WHERE, EC_WORD_YET}
    },
    [BATTLE_TOWER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("SILVANO"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_LEFT, EC_WORD_LET_S, EC_WORD_NATURALLY, EC_WORD_ROCK_SOLID, EC_WORD_EEK, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_TROY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("MARCOS"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_OVER, EC_WORD_FAINT, EC_WORD_LISTEN, EC_WORD_FOR_NOW, EC_WORD_YOU_VE}
    },
    [BATTLE_TOWER_TRAINER_ED] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = _("MANU"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_IS, EC_WORD_BEING, EC_WORD_HOBBY, EC_WORD_RIGHT, EC_WORD_ONLY, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("ELOÍSA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_WITH, EC_WORD_LIE, EC_WORD_AS_MUCH_AS, EC_WORD_POKEMON, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("AMADEO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_LIKE, EC_WORD_A_LOT, EC_WORD_WALKING, EC_WORD_AND, EC_WORD_LISTENS}
    },
    [BATTLE_TOWER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("HIGINIO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_EVERY, EC_WORD_DOWNCAST, EC_WORD_NITWIT, EC_WORD_WON_T, EC_WORD_ANIME}
    },
    [BATTLE_TOWER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("LUCERO"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_EVER, EC_WORD_ONLY, EC_WORD_HE_S, EC_WORD_MEAN, EC_WORD_YOU}
    },
    [BATTLE_TOWER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("NARCISA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_HAVE, EC_MOVE(SWEET_SCENT), EC_WORD_ENOUGH, EC_WORD_STENCH, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("CIPRI"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_SINCE, EC_WORD_OF, EC_WORD_MISS, EC_WORD_AS_MUCH_AS, EC_WORD_POKEMON, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("CORA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_TODAY, EC_EMPTY_WORD, EC_WORD_ABSOLUTELY, EC_WORD_TALENT, EC_WORD_FEELING, EC_WORD_ABOVE}
    },
    [BATTLE_TOWER_TRAINER_HARRIS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("DIEGO"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_LAY, EC_WORD_AT, EC_WORD_JUST, EC_MOVE(FAKE_TEARS), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("LADIS"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_IN, EC_WORD_JUST, EC_WORD_HOPELESS, EC_WORD_AND, EC_WORD_TICKLISH, EC_WORD_FRONT}
    },
    [BATTLE_TOWER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("NICO"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_DO, EC_WORD_A_LITTLE, EC_WORD_PLUS, EC_WORD_BACK, EC_WORD_LIE, EC_WORD_FIGHTS}
    },
    [BATTLE_TOWER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("BENITO"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_DIDN_T, EC_WORD_FIGHTS, EC_WORD_QUES, EC_WORD_JOKING, EC_WORD_GO}
    },
    [BATTLE_TOWER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("ABRIL"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_A_TINY_BIT, EC_MOVE(MORNING_SUN), EC_WORD_DON_T, EC_WORD_LOVEY_DOVEY, EC_WORD_LIE, EC_MOVE(COSMIC_POWER)}
    },
    [BATTLE_TOWER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("ÁXEL"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_RESUSCITATE, EC_WORD_MISS, EC_WORD_THEIR, EC_WORD_FAR, EC_WORD_WHEN_I_WIN, EC_WORD_EH_QUES}
    },
    [BATTLE_TOWER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("PILI"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_SINCE, EC_WORD_LIKELY_TO, EC_WORD_TOTALLY, EC_MOVE(GROWTH), EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_NAOMI] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("NOEMÍ"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_IS, EC_WORD_BEING, EC_WORD_BE, EC_WORD_LOWS, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_KENJI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("KENJI"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WHEN, EC_WORD_WHERE, EC_WORD_ABSOLUTELY, EC_WORD_DOESN_T, EC_WORD_NATURALLY, EC_WORD_IF_I_LOSE}
    },
    [BATTLE_TOWER_TRAINER_ROSS] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("SÉPTIMO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THAN, EC_WORD_JUST, EC_MOVE2(HIDDEN_POWER), EC_WORD_WILD, EC_WORD_SENSE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EDNA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("ELSA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_THAT_S, EC_WORD_BATTLE_TOWER, EC_WORD_IS, EC_WORD_SEEMS, EC_WORD_WILD, EC_WORD_INCREDIBLE}
    },
    [BATTLE_TOWER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("AMADOR"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_BLEND, EC_WORD_THICK_FAT, EC_WORD_AND, EC_WORD_CHLOROPHYLL, EC_WORD_WALKS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("MELCHOR"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_LAY, EC_WORD_WONDER, EC_WORD_LISTEN, EC_WORD_WOULD, EC_WORD_MISS, EC_MOVE(SCARY_FACE)}
    },
    [BATTLE_TOWER_TRAINER_ROD] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("ROSANA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_GUARD, EC_WORD_MISS, EC_WORD_STRONG, EC_WORD_AND, EC_WORD_MISS, EC_WORD_STRATEGY}
    },
    [BATTLE_TOWER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("NORBER"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_A_TINY_BIT, EC_WORD_WATER, EC_WORD_IS, EC_WORD_BREAK, EC_WORD_AND, EC_WORD_HAPPILY}
    },
    [BATTLE_TOWER_TRAINER_DANIEL] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("ALEXIS"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_LAY, EC_WORD_TOO_STRONG, EC_WORD_LISTEN, EC_WORD_TOO_LATE, EC_WORD_REAR, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("GERTRU"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_RESUSCITATE, EC_WORD_FOR_NOW, EC_WORD_NONE, EC_WORD_BATTLE, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("MODESTO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THAT_S, EC_WORD_MUSIC, EC_WORD_IS, EC_WORD_JUST, EC_WORD_GOOD, EC_WORD_RECEIVED}
    },
    [BATTLE_TOWER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("FLOREN"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_A_TINY_BIT, EC_WORD_FIRE, EC_WORD_IS, EC_WORD_JUST, EC_WORD_SPIRALING, EC_WORD_ALLY}
    },
    [BATTLE_TOWER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("DALIA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_COULD, EC_WORD_LISTEN, EC_WORD_DOWN, EC_WORD_LET_ME_WIN, EC_WORD_KNOWS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("MARIANO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_DOES, EC_WORD_AROUND, EC_WORD_NITWIT, EC_WORD_BRAG, EC_WORD_LOSS}
    },
    [BATTLE_TOWER_TRAINER_NATE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("NANDO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_ONLY, EC_WORD_POKEMON, EC_WORD_DRAGON, EC_WORD_WAS, EC_WORD_CASE, EC_WORD_WEIRD}
    },
    [BATTLE_TOWER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("MIRNA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_LIE, EC_WORD_THESE_WERE, EC_WORD_LET_S, EC_WORD_APPROVED, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("FÉLIX"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_SINCE, EC_WORD_LISTEN, EC_WORD_JUST, EC_WORD_HUNGRY, EC_WORD_PLUSH_DOLL, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("PAMELA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_A_TINY_BIT, EC_WORD_IDOL, EC_WORD_HIT, EC_MOVE2(WATER_SPORT), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ALISSA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("ALMU"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_WERE, EC_WORD_FOR_NOW, EC_WORD_BATTLE, EC_WORD_WANDERING, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("ARMANDO"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHILE, EC_WORD_HERE, EC_WORD_AND, EC_WORD_GUARD, EC_WORD_THING, EC_WORD_NEAR}
    },
    [BATTLE_TOWER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("MARCELA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_PSYCHIC, EC_WORD_EXCL_EXCL, EC_WORD_ISN_T_IT_QUES, EC_WORD_INVINCIBLE, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("MILTON"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_FIGHT, EC_WORD_RIGHT, EC_WORD_AND, EC_WORD_WHERE, EC_WORD_ABSOLUTELY, EC_WORD_GIVE_UP}
    },
    [BATTLE_TOWER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("ÓSCAR"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_WROOOAAR_EXCL, EC_WORD_WROOOAAR_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_WORD_WROOOAAR_EXCL, EC_WORD_WROOOAAR_EXCL}
    },
    [BATTLE_TOWER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("MILA"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_LAY, EC_WORD_IT, EC_WORD_ONLY, EC_WORD_MONDAY, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("JAIRO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WATER, EC_WORD_AND, EC_WORD_BUG, EC_WORD_WAS, EC_WORD_ONLY, EC_WORD_THIRSTY}
    },
    [BATTLE_TOWER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ABI"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_DOWN, EC_WORD_PRESSURE, EC_WORD_WITHOUT, EC_WORD_THAT_S, EC_WORD_STATIC, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("HILARIO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_INSIDE, EC_WORD_LAY, EC_WORD_WHICH, EC_WORD_THIS_IS_IT_EXCL, EC_WORD_WHERE, EC_WORD_DECIDE}
    },
    [BATTLE_TOWER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("PLÁCIDO"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_OK_QUES, EC_WORD_NITWIT, EC_WORD_LET_S, EC_WORD_LEFT, EC_WORD_TERRIBLE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MINDY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("MAITE"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_DID, EC_WORD_NITWIT, EC_WORD_LAY, EC_WORD_WILL, EC_WORD_POINTS, EC_WORD_THING}
    },
    [BATTLE_TOWER_TRAINER_DWIGHT] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("JUSTINO"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_QUES_EXCL, EC_WORD_LET_S, EC_WORD_APPROVED, EC_WORD_QUES, EC_WORD_DOWN, EC_WORD_HAS}
    },
    [BATTLE_TOWER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("ROMINA"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_ALWAYS, EC_WORD_FAINTED, EC_WORD_BUT, EC_WORD_OUTSIDE, EC_WORD_TODAY, EC_WORD_WHERE}
    },
    [BATTLE_TOWER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("MABEL"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_ABSOLUTELY, EC_WORD_NOT, EC_WORD_AS_IF, EC_MOVE(SCARY_FACE), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_SIERRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("SUSA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_PLAYS, EC_WORD_SO, EC_WORD_A_LOT, EC_WORD_AND, EC_WORD_WILL_BE_HERE, EC_WORD_BESIDE}
    },
    [BATTLE_TOWER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("AVELINO"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_TIMES, EC_WORD_BEING, EC_WORD_MISS, EC_WORD_POKEMON, EC_WORD_ROCK}
    },
    [BATTLE_TOWER_TRAINER_XIN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("XIN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HAHAHA, EC_WORD_HAVEN_T, EC_WORD_A_TINY_BIT, EC_WORD_FINISH, EC_WORD_LIE, EC_WORD_FIGHTS}
    },
    [BATTLE_TOWER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("ELI"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_EXCL_EXCL, EC_WORD_ANOTHER, EC_WORD_AS, EC_WORD_COME_ON, EC_WORD_PATTERN, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_VANCE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("VINICIO"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_BELONGS_TO, EC_WORD_POKEMON, EC_WORD_HOWEVER, EC_WORD_THEIR, EC_WORD_AM, EC_WORD_UH_HUH}
    },
    [BATTLE_TOWER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("TANIO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I, EC_WORD_WHERE, EC_WORD_CHILD_S_PLAY, EC_EMPTY_WORD, EC_WORD_I, EC_WORD_SERIOUS}
    },
    [BATTLE_TOWER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("NICANOR"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHOM, EC_WORD_NITWIT, EC_WORD_WIN, EC_EMPTY_WORD, EC_WORD_YOU, EC_WORD_NO_MATCH}
    },
    [BATTLE_TOWER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ZOE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_USELESS, EC_WORD_WHERE, EC_WORD_GIMME, EC_WORD_FIGHTING, EC_WORD_WHEN}
    },
    [BATTLE_TOWER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("EMMA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_PARTNER, EC_WORD_WHERE, EC_WORD_LAY, EC_WORD_OTHER, EC_WORD_HOW_DO}
    },
    [BATTLE_TOWER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("OSVALDO"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HEH, EC_WORD_SNORT, EC_WORD_EXCL_EXCL, EC_WORD_OFF, EC_WORD_THAT_WAS, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("MARCELO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_WEAK, EC_WORD_LISTEN, EC_WORD_FIGHTS, EC_WORD_LIE, EC_WORD_WHY, EC_WORD_CORRECT}
    },
    [BATTLE_TOWER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("TEÓFILO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_HAVE, EC_WORD_FOR_NOW, EC_WORD_WHAT, EC_WORD_LIE, EC_WORD_BATTLE, EC_WORD_HIGHS}
    },
    [BATTLE_TOWER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("GASTÓN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_OH_YEAH, EC_WORD_OH_YEAH, EC_WORD_OH_YEAH, EC_WORD_OPPOSITE, EC_WORD_NEAR, EC_WORD_OPPOSITE}
    },
    [BATTLE_TOWER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("OCTAVIO"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_WHOM, EC_WORD_DARN, EC_WORD_A_LITTLE, EC_WORD_WAIT, EC_WORD_RECOMMEND, EC_WORD_REALLY}
    },
    [BATTLE_TOWER_TRAINER_JENN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("GLENDA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_BEFORE, EC_WORD_LISTEN, EC_WORD_FOR_NOW, EC_WORD_TRAINER, EC_WORD_APPROVED}
    },
    [BATTLE_TOWER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("JIMENO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_ANYWHERE, EC_WORD_THE, EC_WORD_AS_MUCH_AS, EC_WORD_POKEMON, EC_WORD_AND, EC_WORD_DECIDE}
    },
    [BATTLE_TOWER_TRAINER_KYLE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("ISIDORO"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_ABSOLUTELY, EC_WORD_IT, EC_WORD_A_LOT, EC_WORD_PROBABLY, EC_WORD_COLOR, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("BASTIÁN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TOO, EC_WORD_JUST, EC_WORD_INCREDIBLE, EC_WORD_POWER, EC_WORD_AND, EC_WORD_AFTER}
    },
    [BATTLE_TOWER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("INÉS"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_BETTER, EC_WORD_NITWIT, EC_WORD_LET_S, EC_WORD_BECOMES, EC_WORD_FOE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_GILLIAN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("GALENIA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_GWAH, EC_EMPTY_WORD, EC_WORD_SINCE, EC_WORD_ONCE, EC_WORD_VERY, EC_WORD_THING}
    },
};
