const struct BattleTowerTrainer gBattleTowerTrainers[FRONTIER_TRAINERS_COUNT] =
{
    [FRONTIER_TRAINER_ALVIN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = _("ALVIN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_READY, EC_WORD_QUES, EC_WORD_HERE_I_COME, EC_WORD_EXCL}
    },
    [FRONTIER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("DIRK"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_OKAY, EC_WORD_I_AM, EC_WORD_GOING, EC_WORD_FOR, EC_WORD_IT, EC_WORD_EXCL}
    },
    [FRONTIER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("CYBIL"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_A, EC_WORD_PUSHOVER, EC_WORD_LET_S, EC_WORD_GET, EC_WORD_GOING}
    },
    [FRONTIER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("CHEN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_MY, EC_WORD_SPIRIT, EC_WORD_IS, EC_WORD_ENOUGH, EC_WORD_SNORT, EC_WORD_ARRGH}
    },
    [FRONTIER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("YOSHI"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_GO, EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_FIGHT, EC_WORD_THE, EC_WORD_BATTLE}
    },
    [FRONTIER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("TINA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_STUDY, EC_WORD_IS, EC_WORD_BORING, EC_WORD_LET_S, EC_WORD_BATTLE, EC_WORD_NOW}
    },
    [FRONTIER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("COREY"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_HEY, EC_WORD_I, EC_WORD_WILL, EC_MOVE2(TRANSFORM), EC_WORD_FOR, EC_MOVE(STRENGTH)}
    },
    [FRONTIER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("GORDON"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I, EC_WORD_NEED, EC_WORD_A, EC_WORD_VACATION, EC_WORD_RIGHT, EC_WORD_NOW}
    },
    [FRONTIER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = _("ANN"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WE, EC_WORD_ALL, EC_WORD_ADORE, EC_WORD_POKEMON, EC_WORD_ABSOLUTELY, EC_WORD_TRULY}
    },
    [FRONTIER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("JULIA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_A, EC_WORD_CUTE, EC_WORD_LADY, EC_WORD_YES, EC_WORD_I_AM}
    },
    [FRONTIER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("GREGORY"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I, EC_WORD_THINK, EC_WORD_WE, EC_WORD_SHOULD, EC_WORD_START, EC_WORD_TODAY}
    },
    [FRONTIER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("KEITH"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_FROM, EC_WORD_NOW, EC_WORD_ON}
    },
    [FRONTIER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("KENDRA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_I_AM, EC_MOVE(SWIFT), EC_WORD_HOW, EC_WORD_ABOUT, EC_WORD_YOU, EC_WORD_QUES}
    },
    [FRONTIER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("DEV"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAHAHAHA, EC_WORD_I_AM, EC_WORD_FEELING, EC_WORD_LIKE, EC_WORD_IT_S, EC_MOVE2(PAY_DAY)}
    },
    [FRONTIER_TRAINER_CASSIE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("CASSIE"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_STRONG, EC_WORD_AREN_T, EC_EMPTY_WORD, EC_WORD_YOU, EC_WORD_QUES}
    },
    [FRONTIER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("JULIAN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_FUFUFU, EC_EMPTY_WORD, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_WIN, EC_WORD_KID}
    },
    [FRONTIER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("JOYCE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_BE, EC_WORD_KIND, EC_WORD_TO, EC_WORD_THE, EC_WORD_DIGITAL, EC_WORD_IDOL}
    },
    [FRONTIER_TRAINER_LES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("LES"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_GREAT, EC_WORD_YOU_RE, EC_WORD_JUST, EC_WORD_RATHER, EC_WORD_OKAY}
    },
    [FRONTIER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = _("CLINTON"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I, EC_WORD_HAVE, EC_WORD_ROUGH_SKIN, EC_WORD_I, EC_WORD_NEED, EC_WORD_NATURAL_CURE}
    },
    [FRONTIER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = _("LEWIS"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THIS, EC_WORD_IS, EC_WORD_EXCITING, EC_WORD_CAN, EC_WORD_I, EC_WORD_WIN}
    },
    [FRONTIER_TRAINER_RACHAEL] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = _("RACHAEL"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_I, EC_WORD_LIKE, EC_WORD_WALKING, EC_WORD_WITH, EC_WORD_MY, EC_WORD_POKEMON}
    },
    [FRONTIER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("HAROLD"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_HERE, EC_WORD_THEY, EC_WORD_COME, EC_WORD_MY, EC_MOVE2(SUPERPOWER), EC_WORD_POKEMON}
    },
    [FRONTIER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = _("KIPP"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_A, EC_WORD_GENIUS, EC_WORD_I, EC_WORD_SHOULD, EC_WORD_WIN}
    },
    [FRONTIER_TRAINER_IRWIN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("IRWIN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_YOU, EC_WORD_WILL, EC_WORD_BE, EC_WORD_FEELING, EC_WORD_MY, EC_WORD_FIRE}
    },
    [FRONTIER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("EILEEN"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_I, EC_WORD_WILL, EC_MOVE(ASTONISH), EC_WORD_YOU, EC_WORD_IN, EC_WORD_BATTLE}
    },
    [FRONTIER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("ANNE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_SORRY, EC_WORD_BUT, EC_WORD_YOU, EC_WORD_WILL, EC_WORD_NOT, EC_WORD_WIN}
    },
    [FRONTIER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("RUTH"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_A, EC_WORD_STRONG, EC_WORD_GIRL, EC_WORD_WANTS, EC_WORD_TOUGH, EC_WORD_POKEMON}
    },
    [FRONTIER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("JEREMY"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_COOL, EC_WORD_YOURS, EC_WORD_CAN_T_WIN}
    },
    [FRONTIER_TRAINER_TREVOR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("TREVOR"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_MY, EC_WORD_OPPONENT, EC_WORD_IS, EC_WORD_FINALLY, EC_WORD_HERE, EC_WORD_EXCELLENT}
    },
    [FRONTIER_TRAINER_COLETTE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("COLETTE"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_I, EC_WORD_AM, EC_WORD_HUNGRY, EC_MOVE2(POUND), EC_WORD_MY, EC_MOVE2(BELLY_DRUM)}
    },
    [FRONTIER_TRAINER_PAULA] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("PAULA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_HARD, EC_WORD_TO, EC_WORD_TAKE, EC_WORD_UGLY, EC_MOVE(SPITE)}
    },
    [FRONTIER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("STANLY"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_ADVENTURE, EC_WORD_AND, EC_WORD_BATTLE, EC_WORD_ARE, EC_WORD_MY, EC_WORD_LIKES}
    },
    [FRONTIER_TRAINER_TROY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("TROY"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_LOSE, EC_WORD_TO, EC_WORD_A, EC_WORD_KID}
    },
    [FRONTIER_TRAINER_ED] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = _("ED"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_DAILY, EC_WORD_AT, EC_WORD_SCHOOL, EC_WORD_IT_S, EC_WORD_AWESOME}
    },
    [FRONTIER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("ELLEN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_KIND, EC_WORD_TO, EC_WORD_YOUR, EC_WORD_POKEMON}
    },
    [FRONTIER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("ARNIE"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_I, EC_WORD_BATTLE, EC_WORD_SERIOUSLY, EC_WORD_BEAUTIFUL, EC_WORD_YOU, EC_MOVE(DIG)}
    },
    [FRONTIER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("HAL"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_BOY, EC_WORD_I_AM, EC_WORD_TIRED, EC_WORD_READY, EC_WORD_FOR, EC_WORD_SLEEP}
    },
    [FRONTIER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("LAUREN"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_A, EC_WORD_TRAINER, EC_WORD_LIKE, EC_WORD_YOU, EC_WORD_IS, EC_WORD_EXCITING}
    },
    [FRONTIER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("STACY"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_HAVE, EC_WORD_YOU, EC_WORD_A, EC_WORD_STENCH, EC_WORD_OR, EC_MOVE(SWEET_SCENT)}
    },
    [FRONTIER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("DARYL"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_I, EC_WORD_WANT, EC_WORD_IT}
    },
    [FRONTIER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("KATHY"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_I, EC_WORD_WILL, EC_WORD_TRY, EC_WORD_MY, EC_WORD_BEST, EC_WORD_TODAY}
    },
    [FRONTIER_TRAINER_HARRIS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("HARRIS"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_EHEHE, EC_MOVE(FAKE_TEARS)}
    },
    [FRONTIER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("GLENN"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_LISTEN, EC_WORD_TO, EC_WORD_MY, EC_WORD_LOUSY, EC_WORD_ANIME, EC_WORD_SONG}
    },
    [FRONTIER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("NICO"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_DON_T, EC_WORD_JUST, EC_WORD_BATTLE, EC_WORD_DO, EC_WORD_SOMETHING, EC_WORD_ELSE}
    },
    [FRONTIER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("BAILEY"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_BUSY, EC_WORD_GET, EC_WORD_WITH, EC_WORD_IT}
    },
    [FRONTIER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("ABBIE"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_THE, EC_MOVE(MORNING_SUN), EC_WORD_HAS, EC_WORD_SO, EC_WORD_MUCH, EC_MOVE(COSMIC_POWER)}
    },
    [FRONTIER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("AL"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_LET_S, EC_WORD_HAVE, EC_WORD_AN, EC_WORD_EXCITING, EC_WORD_BATTLE, EC_WORD_YEEHAW_EXCL}
    },
    [FRONTIER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("PEGGY"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_I, EC_WORD_WANT, EC_WORD_TO, EC_WORD_SEE, EC_WORD_SOME, EC_MOVE(GROWTH)}
    },
    [FRONTIER_TRAINER_NAOMI] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("NAOMI"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_IT, EC_WORD_WAS, EC_WORD_GREAT, EC_WORD_TO, EC_WORD_BE, EC_WORD_YOUNG}
    },
    [FRONTIER_TRAINER_KENJI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("KENJI"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_PLEASE, EC_EMPTY_WORD, EC_WORD_DON_T, EC_WORD_BE, EC_WORD_MEAN, EC_WORD_TO_ME}
    },
    [FRONTIER_TRAINER_ROSS] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("ROSS"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAKE_UP, EC_WORD_MY, EC_MOVE2(HIDDEN_POWER), EC_WORD_AND, EC_MOVE(ASTONISH), EC_WORD_ME}
    },
    [FRONTIER_TRAINER_EDNA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("EDNA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_BATTLE_TOWER, EC_WORD_IS, EC_WORD_SO, EC_WORD_ENTERTAINING, EC_WORD_IT_S, EC_WORD_AWESOME}
    },
    [FRONTIER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("ANTON"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_BLEND, EC_WORD_THICK_FAT, EC_WORD_AND, EC_WORD_CHLOROPHYLL, EC_WORD_IT_S, EC_WORD_TASTY}
    },
    [FRONTIER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("MITCH"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_NEXT, EC_WORD_A, EC_WORD_GIRL, EC_WORD_WITH, EC_WORD_A, EC_MOVE(SCARY_FACE)}
    },
    [FRONTIER_TRAINER_ROD] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("ROD"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_GIMME, EC_WORD_A, EC_WORD_TOUGH, EC_WORD_BATTLE, EC_WORD_NOT, EC_WORD_WIMPY}
    },
    [FRONTIER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("RICH"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TASTY, EC_WORD_WATER, EC_WORD_IS, EC_WORD_HIP_AND, EC_WORD_HAPPENING, EC_WORD_YES_SIR_EXCL}
    },
    [FRONTIER_TRAINER_DANIEL] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("DANIEL"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_GO, EC_WORD_FOR, EC_WORD_IT, EC_WORD_MY, EC_WORD_LOVEY_DOVEY, EC_WORD_POKEMON}
    },
    [FRONTIER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("GLORIA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_LET_S, EC_WORD_GET, EC_WORD_THIS, EC_WORD_FIERY, EC_WORD_BATTLE, EC_WORD_HAPPENING}
    },
    [FRONTIER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("NELSON"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_MUSIC, EC_WORD_IS, EC_WORD_MY, EC_WORD_ALL, EC_WORD_MY, EC_WORD_DESTINY}
    },
    [FRONTIER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("FERRIS"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_GOOD, EC_WORD_IT, EC_WORD_IS, EC_WORD_SO, EC_WORD_VERY, EC_WORD_GOOD}
    },
    [FRONTIER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("AMANDA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_WHAT, EC_WORD_KIND, EC_WORD_OF, EC_WORD_TRAINER, EC_WORD_ARE, EC_WORD_YOU}
    },
    [FRONTIER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("MASON"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_I, EC_WORD_DON_T, EC_WORD_KNOW, EC_WORD_HOW, EC_WORD_TO, EC_WORD_LOSE}
    },
    [FRONTIER_TRAINER_NATE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("NATE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_DRAGON, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_ALL, EC_WORD_THE, EC_MOVE(RAGE)}
    },
    [FRONTIER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("MIRIAM"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_TOO_STRONG, EC_WORD_SERIOUSLY, EC_WORD_IT_S, EC_WORD_BAD, EC_WORD_NEWS}
    },
    [FRONTIER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("THEO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_I, EC_WORD_ADORE, EC_WORD_MY, EC_WORD_MEGA, EC_WORD_CUTE, EC_WORD_PLUSH_DOLL}
    },
    [FRONTIER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("PAMELA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_HERE_I_COME, EC_WORD_I_AM, EC_WORD_THE, EC_WORD_CUTE, EC_MOVE2(WATER_SPORT), EC_WORD_IDOL}
    },
    [FRONTIER_TRAINER_ALISSA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("ALISSA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_A, EC_WORD_PREPOSTEROUS, EC_WORD_MATCH, EC_WORD_I_AM, EC_WORD_SHOCKED}
    },
    [FRONTIER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("ARTHUR"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_PLEASE, EC_WORD_GIVE, EC_WORD_ME, EC_WORD_A, EC_WORD_GOOD, EC_WORD_BATTLE}
    },
    [FRONTIER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("MARCY"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_BEAUTIFUL, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_BEAT, EC_WORD_ME}
    },
    [FRONTIER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("MILLER"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_I, EC_WORD_BATTLE, EC_WORD_DAILY, EC_WORD_I, EC_WORD_WON_T, EC_WORD_LOSE}
    },
    [FRONTIER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("OLIVER"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_GIGGLE, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [FRONTIER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("MOLLY"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_HOW, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_ON, EC_WORD_MONDAY, EC_WORD_MORNING}
    },
    [FRONTIER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("JASON"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WATER, EC_WORD_AND, EC_WORD_BUG, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_GREAT}
    },
    [FRONTIER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("AVA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHAT, EC_WORD_IS, EC_WORD_THIS, EC_WORD_PRESSURE, EC_WORD_ELLIPSIS, EC_WORD_STATIC}
    },
    [FRONTIER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("HANK"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_A, EC_WORD_KID, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_WIN}
    },
    [FRONTIER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("PETER"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_SERIOUSLY, EC_WORD_TERRIBLE, EC_WORD_I, EC_WORD_REALLY, EC_WORD_THINK}
    },
    [FRONTIER_TRAINER_MINDY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("MINDY"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_YOU, EC_WORD_APPEAR, EC_WORD_TO, EC_WORD_TRAIN, EC_WORD_VERY, EC_WORD_WELL}
    },
    [FRONTIER_TRAINER_DWIGHT] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("DWIGHT"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_STRONG, EC_WORD_YOU, EC_WORD_ARE, EC_WORD_SCARY}
    },
    [FRONTIER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("REENA"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_I, EC_WORD_ALWAYS, EC_WORD_LOSE, EC_WORD_MAYBE, EC_WORD_TODAY, EC_WORD_ELLIPSIS}
    },
    [FRONTIER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("MEGAN"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_DON_T, EC_WORD_MAKE, EC_WORD_THAT, EC_MOVE(SCARY_FACE), EC_WORD_AT, EC_WORD_ME}
    },
    [FRONTIER_TRAINER_SIERRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("SIERRA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_I_VE, EC_WORD_RUN, EC_WORD_A_LOT, EC_WORD_SO, EC_WORD_I_AM, EC_WORD_HEALTHY}
    },
    [FRONTIER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("ARNOLD"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_FEELING, EC_WORD_AWESOME, EC_WORD_MY, EC_WORD_POKEMON, EC_WORD_ROCK}
    },
    [FRONTIER_TRAINER_XIN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("XIN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HOO_HAH, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_READY, EC_WORD_TO, EC_WORD_ROCK}
    },
    [FRONTIER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("KELLY"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_YOU, EC_WORD_COULDN_T, EC_WORD_BEAT, EC_WORD_ME, EC_WORD_EVER, EC_WORD_KID}
    },
    [FRONTIER_TRAINER_VANCE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("VANCE"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_ALL, EC_WORD_OVER, EC_WORD_THE, EC_WORD_PLACE, EC_WORD_WOWEE}
    },
    [FRONTIER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("TOBY"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THIS, EC_WORD_ISN_T, EC_WORD_SPORTS, EC_WORD_IT_S, EC_WORD_A, EC_WORD_BATTLE}
    },
    [FRONTIER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("NORTON"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_I, EC_WORD_HAVE, EC_WORD_TO, EC_WORD_WIN, EC_WORD_PLEASE, EC_WORD_LOSE}
    },
    [FRONTIER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ZOE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_THIS, EC_WORD_IS, EC_WORD_SCARY, EC_WORD_PLEASE, EC_WORD_BE, EC_WORD_NICE}
    },
    [FRONTIER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("EMMA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_DON_T, EC_WORD_YOU, EC_MOVE(FLAIL), EC_WORD_YOU, EC_WORD_CAN_T, EC_MOVE(WITHDRAW)}
    },
    [FRONTIER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("VINCE"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_YAHOO, EC_WORD_YAHOO, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_LISTENING, EC_WORD_QUES}
    },
    [FRONTIER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("MARV"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_LEARN, EC_WORD_TO, EC_WORD_BATTLE, EC_WORD_THE, EC_WORD_CORRECT, EC_WORD_WAY}
    },
    [FRONTIER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("TODD"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_THE, EC_WORD_WAY, EC_WORD_YOU, EC_WORD_BATTLE, EC_WORD_IT_S, EC_WORD_CHILD_S_PLAY}
    },
    [FRONTIER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("GAVIN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_BABY, EC_WORD_BABY, EC_WORD_BABY, EC_WORD_ROCK, EC_WORD_ME, EC_WORD_HARD}
    },
    [FRONTIER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("QUINN"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_I, EC_WORD_HAVE, EC_WORD_A, EC_WORD_STICKY_HOLD, EC_WORD_ON, EC_WORD_YOU}
    },
    [FRONTIER_TRAINER_JENN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("JENN"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_ON, EC_WORD_A, EC_WORD_TOUGH, EC_WORD_TRAINER, EC_WORD_SEARCH}
    },
    [FRONTIER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("JOEL"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_BELIEVE, EC_WORD_IN, EC_WORD_YOUR, EC_WORD_POKEMON, EC_WORD_AND, EC_WORD_WIN}
    },
    [FRONTIER_TRAINER_KYLE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("KYLE"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_I, EC_WORD_LIKE, EC_WORD_A, EC_WORD_GIRL, EC_WORD_WITH, EC_MOVE2(FORESIGHT)}
    },
    [FRONTIER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("BRET"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TAKE, EC_WORD_MY, EC_WORD_OVERWHELMING, EC_WORD_POWER, EC_WORD_AND, EC_WORD_DISAPPEAR}
    },
    [FRONTIER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("CARRIE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_TRAINER, EC_WORD_I, EC_WORD_SEE, EC_WORD_YOU, EC_WORD_ARE, EC_WORD_CAPABLE}
    },
    [FRONTIER_TRAINER_GILLIAN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("GILLIAN"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_COME_ON, EC_WORD_SHOW, EC_WORD_ME, EC_WORD_AN, EC_WORD_EXCELLENT, EC_WORD_TIME}
    },
};
