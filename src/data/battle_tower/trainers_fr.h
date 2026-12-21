const struct BattleTowerTrainer gBattleTowerTrainers[BATTLE_TOWER_TRAINERS_COUNT] =
{
    [BATTLE_TOWER_TRAINER_ALVIN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = _("ABEL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_APOLOGIZE, EC_WORD_EXCL, EC_WORD_HERE_I_COME, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("CLEMENT"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_OKAY, EC_WORD_EXCL, EC_WORD_PARDON, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("CECILE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_A, EC_WORD_OPPONENT, EC_WORD_EASY, EC_WORD_PARDON, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("CHEN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_MY, EC_WORD_SPIRIT, EC_WORD_WHO_WAS, EC_WORD_ENOUGH, EC_WORD_SNORT, EC_WORD_ARRGH}
    },
    [BATTLE_TOWER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("YOSHI"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_GO, EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_FIGHTS, EC_WORD_THE, EC_WORD_FIGHTING}
    },
    [BATTLE_TOWER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("TINA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_STUDY, EC_WORD_IS, EC_WORD_BORING, EC_WORD_THAT_S, EC_WORD_FIGHTING, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("DIDIER"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_HEY, EC_WORD_WILL, EC_WORD_SIBLINGS, EC_WORD_SHOW, EC_WORD_DAUGHTER, EC_MOVE(STRENGTH)}
    },
    [BATTLE_TOWER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("GILLES"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_NEED, EC_WORD_OF, EC_WORD_HOLIDAY, EC_WORD_MOOD, EC_WORD_NOW, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = _("LOTTE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WE, EC_WORD_TO_US, EC_WORD_EVER, EC_WORD_A_LOT, EC_WORD_CASE, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("JULIA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_AN, EC_WORD_WOMAN, EC_WORD_BEAUTIFUL, EC_WORD_YES, EC_WORD_LIE}
    },
    [BATTLE_TOWER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("JB"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TO_US, EC_WORD_SHOULD, EC_WORD_START, EC_WORD_TODAY, EC_WORD_ISN_T_IT_QUES, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("MATHIEU"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_FROM, EC_WORD_NOW, EC_WORD_TO_US, EC_WORD_IS, EC_WORD_FRIEND, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("KENZA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_VERY, EC_WORD_FAST, EC_WORD_AND, EC_WORD_HIM, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("DEV"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAHAHAHA, EC_WORD_BUT, EC_WORD_IT_S, EC_WORD_THE, EC_MOVE2(PAY_DAY), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CASSIE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("THEMIS"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_YOU_VE, EC_WORD_A, EC_WORD_GOOD, EC_WORD_LEVEL, EC_WORD_ISN_T_IT_QUES, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("JULIAN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_FUFUFU, EC_WORD_IMPOSSIBLE, EC_WORD_FOR, EC_WORD_HIM, EC_WORD_OF, EC_WORD_WIN}
    },
    [BATTLE_TOWER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("JOYCE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_FEELING, EC_WORD_IDOL, EC_WORD_WILL_BE_HERE, EC_WORD_DIGITAL, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_LES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("JM"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_SUPER, EC_WORD_YOU_RE, EC_WORD_JUST, EC_WORD_NOT, EC_WORD_BAD}
    },
    [BATTLE_TOWER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = _("NEIL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_VE, EC_WORD_FEELING, EC_WORD_ROUGH_SKIN, EC_WORD_NEED, EC_WORD_GIMME, EC_WORD_NATURAL_CURE}
    },
    [BATTLE_TOWER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = _("SAMIR"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_EXCITING, EC_WORD_CAN, EC_WORD_WIN, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_RACHAEL] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = _("RACHAEL"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_LIKE, EC_WORD_WALKING, EC_WORD_WITH, EC_WORD_WHO_IS, EC_WORD_POKEMON, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("HAROLD"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_HERE_IT_IS, EC_WORD_FEELING, EC_MOVE(FOCUS_ENERGY), EC_WORD_OF, EC_WORD_WHO_IS, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = _("ROMAIN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_A, EC_WORD_GENIUS, EC_WORD_WILL, EC_WORD_WIN, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_IRWIN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("WILL"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_DIDN_T, EC_WORD_APOLOGIZE, EC_WORD_EVEN_SO, EC_WORD_MY, EC_WORD_FIRE, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("MIREIA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_WILL, EC_WORD_SIBLINGS, EC_WORD_STORES, EC_WORD_THAT_S, EC_WORD_FIGHTING, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("ESTELLE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_SORRY, EC_WORD_BUT, EC_WORD_LIKELY_TO, EC_WORD_LOSE, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("AURORE"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_DAUGHTER, EC_MOVE(FOCUS_ENERGY), EC_WORD_IS, EC_WORD_BIG, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("MAURICE"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WHO_IS, EC_WORD_POKEMON, EC_WORD_THAN, EC_WORD_A_LOT, EC_WORD_OF, EC_WORD_COOLNESS}
    },
    [BATTLE_TOWER_TRAINER_TREVOR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("TREVOR"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_MY, EC_WORD_OPPONENT, EC_WORD_IS, EC_WORD_LIE, EC_WORD_EXCELLENT, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_COLETTE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("COLETTE"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_I_VE, EC_WORD_HUNGRY, EC_WORD_REALLY, EC_WORD_VERY, EC_WORD_HUNGRY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PAULA] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("PAULA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_MOVE(SPITE), EC_WORD_IS, EC_WORD_AN, EC_WORD_SUPER, EC_WORD_MOVE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("HUGO"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_LIKE, EC_WORD_THE, EC_WORD_FIGHTING, EC_WORD_AND, EC_WORD_MISS, EC_WORD_ADVENTURE}
    },
    [BATTLE_TOWER_TRAINER_TROY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("STEEVY"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_IMPOSSIBLE, EC_WORD_OF, EC_WORD_LOSE, EC_WORD_VERSUS, EC_WORD_A, EC_WORD_KID}
    },
    [BATTLE_TOWER_TRAINER_ED] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = _("ED"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_AWESOME, EC_WORD_CASE, EC_WORD_POKEMON, EC_WORD_EVEN_SO, EC_WORD_MISS, EC_WORD_SCHOOL}
    },
    [BATTLE_TOWER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("ELLA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_DOES, EC_WORD_NICE, EC_WORD_WITH, EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("ARNIE"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_FOR, EC_WORD_ME, EC_WORD_THE, EC_WORD_FIGHTING, EC_WORD_IT_S, EC_WORD_SERIOUS}
    },
    [BATTLE_TOWER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("ADELE"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_OH, EC_WORD_I_AM, EC_WORD_TIRED, EC_WORD_READY, EC_WORD_EVEN_SO, EC_WORD_SLEEP}
    },
    [BATTLE_TOWER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("LAUREN"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_REALLY, EC_WORD_A, EC_WORD_TRAINER, EC_WORD_EXCITING, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("AIMEE"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_YOU, EC_WORD_SENSE, EC_WORD_BAD, EC_WORD_OR, EC_WORD_GOOD, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("DARYL"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_ELLIPSIS, EC_WORD_I, EC_WORD_CASE, EC_WORD_ON}
    },
    [BATTLE_TOWER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("KATHY"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_WILL, EC_WORD_MAKE, EC_WORD_OF, EC_WORD_MY, EC_WORD_BETTER, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_HARRIS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("HARRIS"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_EHEHE, EC_MOVE(FAKE_TEARS)}
    },
    [BATTLE_TOWER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("GLENN"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_OWN, EC_WORD_DAUGHTER, EC_WORD_SONG, EC_WORD_OF, EC_WORD_ANIME, EC_WORD_LOUSY}
    },
    [BATTLE_TOWER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("ARSENE"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_ALWAYS, EC_WORD_THAT_S, EC_WORD_FIGHTING, EC_WORD_DIDN_T, EC_WORD_OTHER, EC_WORD_THING}
    },
    [BATTLE_TOWER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("BERNY"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_WHOM, EC_WORD_WILL_BE_HERE, EC_WORD_TIME, EC_WORD_FOR, EC_WORD_FIGHT, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("ABBIE"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_MISS, EC_MOVE(MORNING_SUN), EC_WORD_EVEN_SO, EC_WORD_A_LOT, EC_WORD_OF, EC_MOVE(COSMIC_POWER)}
    },
    [BATTLE_TOWER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("AL"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_GO, EC_WORD_HERE_GOES, EC_WORD_THIS, EC_WORD_FIGHTING, EC_WORD_EXCITING, EC_WORD_AIYEEH}
    },
    [BATTLE_TOWER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("PEGGY"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_GO, EC_WORD_A_LITTLE, EC_WORD_OF, EC_WORD_GUTSY, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_NAOMI] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("NAOMI"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_THAT_WAS, EC_WORD_AWESOME, EC_WORD_WONDER, EC_WORD_BE, EC_WORD_RIVAL, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KENJI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("KENJI"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_ISN_T, EC_WORD_LET_S, EC_WORD_NOT, EC_WORD_MEAN, EC_WORD_WITH, EC_WORD_ME}
    },
    [BATTLE_TOWER_TRAINER_ROSS] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("ROSS"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAKE_UP, EC_WORD_DAUGHTER, EC_MOVE2(HIDDEN_POWER), EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EDNA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("EDNA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_FEELING, EC_WORD_THOSE_ARE, EC_WORD_FIGHTING, EC_WORD_IT_S, EC_WORD_AWESOME, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("ANTON"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_THICK_FAT, EC_WORD_AND, EC_WORD_CHLOROPHYLL, EC_WORD_IT_S, EC_WORD_SUPER, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("MITCH"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_CAN_T, EC_WORD_AN, EC_WORD_GIRL, EC_WORD_ABOUT, EC_WORD_AN, EC_MOVE(SCARY_FACE)}
    },
    [BATTLE_TOWER_TRAINER_ROD] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("ODILE"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_NOT, EC_WORD_OF, EC_WORD_FIGHTING, EC_WORD_OF, EC_WORD_WIMPY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("BLAISE"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_MISS, EC_WORD_WATER, EC_WORD_IT_S, EC_WORD_LIE, EC_WORD_HIP_AND, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DANIEL] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("DANIEL"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_GO, EC_WORD_WHO_IS, EC_WORD_POKEMON, EC_WORD_ALL, EC_WORD_LOVEY_DOVEY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("GLORIA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_THIS, EC_WORD_FIGHTING, EC_WORD_BELONGS_TO, EC_WORD_BE, EC_WORD_FIERY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("NELSON"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_FEELING, EC_WORD_MUSIC, EC_WORD_IT_S, EC_WORD_DAUGHTER, EC_WORD_THESE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("FERRIS"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_GOOD, EC_WORD_REALLY, EC_WORD_SUPER, EC_WORD_GOOD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("AMANDA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_WHAT, EC_WORD_TYPE, EC_WORD_OF, EC_WORD_TRAINER, EC_WORD_DOES, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("BRUNO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_I, EC_WORD_ISN_T, EC_WORD_KNOWS, EC_WORD_NOT, EC_WORD_FEELING, EC_WORD_LOSS}
    },
    [BATTLE_TOWER_TRAINER_NATE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("VICENTE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_CASE, EC_WORD_POKEMON, EC_WORD_DRAGON, EC_WORD_ARE, EC_WORD_TRENDY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("MIRIAM"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_YOU_VE, EC_WORD_RECOMMEND, EC_WORD_OF, EC_MOVE(STRENGTH), EC_WORD_FOR, EC_WORD_ME}
    },
    [BATTLE_TOWER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("THEO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_ADORE, EC_WORD_MY, EC_WORD_SUPER, EC_WORD_PLUSH_DOLL, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("PAMELA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_HERE_I_COME, EC_WORD_FEELING, EC_WORD_THIN, EC_WORD_IDOL, EC_WORD_WILL_BE_HERE, EC_MOVE2(WATER_SPORT)}
    },
    [BATTLE_TOWER_TRAINER_ALISSA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("ALISSA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHAT, EC_WORD_MATCH, EC_WORD_PREPOSTEROUS, EC_WORD_WHAT, EC_WORD_REAR, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("LILIAN"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_PLEASE, EC_WORD_BOOK, EC_WORD_A, EC_WORD_GOOD, EC_WORD_FIGHTING, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("MARCY"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_BEAUTIFUL, EC_WORD_AND, EC_WORD_INVINCIBLE, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("VIVIEN"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_I, EC_WORD_WHO_WAS, EC_WORD_BESIDE, EC_WORD_ANOTHER, EC_WORD_I_AM, EC_WORD_INVINCIBLE}
    },
    [BATTLE_TOWER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("TANGUY"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_GIGGLE, EC_WORD_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("MOLLY"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_THE, EC_WORD_MONDAY, EC_WORD_MORNING, EC_WORD_OI, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("YOURI"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_RULE, EC_WORD_CASE, EC_WORD_POKEMON, EC_WORD_WATER, EC_WORD_AND, EC_WORD_BUG}
    },
    [BATTLE_TOWER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("AVA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHERE, EC_WORD_IS, EC_WORD_THIS_IS_IT_EXCL, EC_WORD_PRESSURE, EC_WORD_ELLIPSIS, EC_WORD_STATIC}
    },
    [BATTLE_TOWER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("SERGE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_A, EC_WORD_KID, EC_WORD_LIKELY_TO, EC_WORD_LOSE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("PETER"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_REALLY, EC_WORD_TERRIBLE, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MINDY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("PAULINE"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WOULD, EC_WORD_BE, EC_WORD_A, EC_WORD_GOOD, EC_WORD_TRAINER, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_DWIGHT] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("DAVY"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_ROCK_SOLID, EC_WORD_TO, EC_WORD_FEAR, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("JUDITH"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_DO, EC_WORD_ALWAYS, EC_WORD_BUT, EC_WORD_NOT, EC_WORD_TODAY, EC_WORD_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("MEGAN"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_ISN_T, EC_WORD_DIDN_T, EC_WORD_NOT, EC_WORD_THIS_IS_IT_EXCL, EC_MOVE(SCARY_FACE), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_SIERRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("SIERRA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_RUN, EC_WORD_A_LOT, EC_WORD_AS, EC_WORD_I_AM, EC_WORD_HEALTHY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("ARNOLD"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_HEALTHY, EC_WORD_WHO_IS, EC_WORD_POKEMON, EC_WORD_OFF, EC_WORD_COME_ON}
    },
    [BATTLE_TOWER_TRAINER_XIN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("XIN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HOO_HAH, EC_WORD_APOLOGIZE, EC_WORD_IF, EC_WORD_BELONGS_TO, EC_WORD_DECIDED, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("KELLY"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_RECOMMEND, EC_WORD_RIVAL, EC_WORD_FOR, EC_WORD_WHO_WAS, EC_WORD_WHEN_I_WIN}
    },
    [BATTLE_TOWER_TRAINER_VANCE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("JUSTE"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_MOOD, EC_WORD_POKEMON, EC_WORD_LAY, EC_WORD_MOOD, EC_WORD_POKEMON, EC_WORD_WOWEE}
    },
    [BATTLE_TOWER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("MANU"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_A, EC_WORD_FIGHTING, EC_WORD_IT_S, EC_WORD_NOT, EC_WORD_WILL_BE_HERE, EC_WORD_SPORTS}
    },
    [BATTLE_TOWER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("PACOME"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_DON_T, EC_WORD_ABSOLUTELY, EC_WORD_WIN, EC_WORD_PLEASE, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ZOE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_SCARY, EC_WORD_PLEASE, EC_WORD_LET_S, EC_WORD_NICE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("EMMA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_IMPOSSIBLE, EC_WORD_YOU, EC_WORD_ISN_T, EC_WORD_COULD, EC_WORD_NOT, EC_WORD_OFFENSIVE}
    },
    [BATTLE_TOWER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("VINCE"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_YAHOO, EC_WORD_YOU, EC_WORD_ON, EC_WORD_EXCUSE, EC_WORD_LISTENS, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("NESTOR"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_OVER, EC_WORD_EVEN_SO, EC_WORD_FIGHT, EC_WORD_CORRECT, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("GERAUD"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_HER, EC_WORD_UM, EC_WORD_OF, EC_WORD_FIGHT, EC_WORD_A, EC_WORD_CHILD_S_PLAY}
    },
    [BATTLE_TOWER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("CASIMIR"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_HEY, EC_WORD_BABE, EC_WORD_HOW_DO, EC_WORD_A_LITTLE, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("ISIDORE"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_I_VE, EC_WORD_OF, EC_WORD_FEELING, EC_WORD_STICKY_HOLD, EC_WORD_FOR, EC_WORD_HIM}
    },
    [BATTLE_TOWER_TRAINER_JENN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("NADEGE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_I, EC_WORD_SEARCH, EC_WORD_A, EC_WORD_TRAINER, EC_WORD_REALLY, EC_WORD_TOUGH}
    },
    [BATTLE_TOWER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("JOEL"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_DID, EC_WORD_BELIEVE, EC_WORD_IN, EC_WORD_HIS, EC_WORD_POKEMON, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KYLE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("REMI"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_LIKE, EC_WORD_EXCUSE, EC_WORD_FEELING, EC_MOVE2(FORESIGHT), EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("CLINT"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_MY, EC_WORD_OVERWHELMING, EC_MOVE(FOCUS_ENERGY), EC_WORD_SIBLINGS, EC_WORD_WON_T, EC_WORD_DISAPPEAR}
    },
    [BATTLE_TOWER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("GWLADYS"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_TRAINER, EC_WORD_EXCL, EC_WORD_HEY_QUES, EC_WORD_THAT, EC_WORD_YOU_RE, EC_WORD_CAPABLE}
    },
    [BATTLE_TOWER_TRAINER_GILLIAN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("REINE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_GO, EC_WORD_EXCUSE_ME, EC_WORD_HER, EC_MOVE(STRENGTH), EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
};
