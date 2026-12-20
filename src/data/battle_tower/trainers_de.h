const struct BattleTowerTrainer gBattleTowerTrainers[BATTLE_TOWER_TRAINERS_COUNT] =
{
    [BATTLE_TOWER_TRAINER_ALVIN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = _("ALWIN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_READY, EC_WORD_QUES, EC_WORD_HERE_I_COME, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("DIRK"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_OH_KAY, EC_WORD_I_AM, EC_WORD_READY, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("SIBILLE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_THAT, EC_WORD_BECOMES, EC_WORD_A, EC_WORD_CHILD_S_PLAY, EC_WORD_GO, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("OLAF"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_MY, EC_WORD_GHOST, EC_WORD_IS, EC_WORD_FULL, EC_WORD_TOUGHNESS, EC_WORD_SNORT}
    },
    [BATTLE_TOWER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("JOST"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_GO, EC_WORD_WHO_WAS, EC_WORD_POKEMON, EC_WORD_FIGHT, EC_WORD_FIGHT, EC_WORD_FIGHT}
    },
    [BATTLE_TOWER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("TINA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_STUDY, EC_WORD_IS, EC_WORD_BORING, EC_WORD_LET_S, EC_WORD_BETTER, EC_WORD_FIGHT}
    },
    [BATTLE_TOWER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("HAJO"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_TOUGHNESS, EC_WORD_AND, EC_MOVE2(TRANSFORM), EC_WORD_WILL, EC_WORD_BABE, EC_WORD_FAINT}
    },
    [BATTLE_TOWER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("GEORG"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_IT, EC_WORD_GOES, EC_WORD_NOTHING, EC_WORD_OVER, EC_WORD_FISHING, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = _("ANNE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_POKEMON, EC_WORD_MUST_BE, EC_WORD_MAN, EC_WORD_SIMPLE, EC_WORD_ADORE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("JULIA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_CUTE, EC_WORD_I_AM, EC_WORD_QUITE, EC_WORD_AN, EC_WORD_LADY}
    },
    [BATTLE_TOWER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("JOHANN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THE, EC_WORD_DAY, EC_WORD_IS, EC_WORD_PERFECT, EC_WORD_FOR, EC_WORD_BATTLE}
    },
    [BATTLE_TOWER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("KARL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_NOW, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_MY, EC_WORD_FRIEND, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("KENDRA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_SMART, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_AND, EC_WORD_YOU, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("DAVID"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAHAHAHA, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_TODAY, EC_WORD_IS, EC_MOVE2(PAY_DAY), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CASSIE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("KEA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_TOUGH, EC_WORD_OR, EC_WORD_QUES, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("JULIAN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_FUFUFU, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_DON_T, EC_WORD_WINS, EC_WORD_KID}
    },
    [BATTLE_TOWER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("JOSI"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_BE, EC_WORD_KIND, EC_WORD_TO, EC_WORD_GIRL, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_LES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("LEIF"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_GREAT, EC_WORD_YOU_RE, EC_WORD_RATHER, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_OKAY}
    },
    [BATTLE_TOWER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = _("INGO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I, EC_WORD_HAVE, EC_WORD_ROUGH_SKIN, EC_WORD_NATURAL_CURE, EC_WORD_IS, EC_WORD_ALL_RIGHT}
    },
    [BATTLE_TOWER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = _("LUDWIG"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_IF_I_WIN, EC_WORD_IS, EC_WORD_THAT, EC_WORD_EXCITING, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_RACHAEL] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = _("RAJA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WITH, EC_WORD_POKEMON, EC_WORD_TO, EC_WORD_WALKING, EC_WORD_IS, EC_WORD_GREAT}
    },
    [BATTLE_TOWER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("HARALD"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_HERE_GOES, EC_WORD_MY, EC_WORD_HUGE_POWER, EC_EMPTY_WORD, EC_WORD_POKEMON, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = _("KIM"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_A, EC_WORD_GENIUS, EC_WORD_WE, EC_WORD_WILL, EC_WORD_WINS}
    },
    [BATTLE_TOWER_TRAINER_IRWIN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("ERWIN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_MY, EC_WORD_FIRE, EC_WORD_IS, EC_WORD_VERY, EC_WORD_HOT, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("EIKA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_FIGHTING, EC_MOVE(ASTONISH), EC_WORD_AND, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("ANNINA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_SORRY, EC_WORD_YOURS, EC_WORD_POKEMON, EC_WORD_WILL, EC_WORD_DON_T, EC_WORD_WINS}
    },
    [BATTLE_TOWER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("RUTH"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_TOUGH, EC_WORD_WHO_WAS, EC_WORD_POKEMON, EC_WORD_TOO, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("JENS"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WHO_WAS, EC_WORD_POKEMON, EC_WORD_THOSE, EC_WORD_COOL, EC_WORD_YOURS, EC_WORD_LOSE}
    },
    [BATTLE_TOWER_TRAINER_TREVOR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("TITUS"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_MY, EC_WORD_FOE, EC_WORD_IS, EC_WORD_FINALLY, EC_WORD_HERE, EC_WORD_EXCELLENT}
    },
    [BATTLE_TOWER_TRAINER_COLETTE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("NICOLA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_VORACIOUS, EC_MOVE2(POUND), EC_WORD_AND, EC_MOVE2(BELLY_DRUM), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PAULA] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("PAULA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_IS_IT_QUES, EC_WORD_THOSE_ARE, EC_WORD_UGLY, EC_MOVE(SPITE), EC_WORD_TO, EC_WORD_TAKE}
    },
    [BATTLE_TOWER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("SÖREN"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_ADVENTURE, EC_WORD_AND, EC_WORD_BATTLE, EC_WORD_THOSE, EC_WORD_WHO_WAS, EC_WORD_LIKES}
    },
    [BATTLE_TOWER_TRAINER_TROY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("RAINER"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_WE, EC_WORD_CAN, EC_WORD_VERSUS, EC_WORD_CHILDREN, EC_WORD_DON_T, EC_WORD_LOSE}
    },
    [BATTLE_TOWER_TRAINER_ED] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = _("FABIAN"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_DAILY, EC_WORD_POKEMON, EC_WORD_IN, EC_WORD_THE, EC_WORD_SCHOOL, EC_WORD_AWESOME}
    },
    [BATTLE_TOWER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("ELLEN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_ALL_RIGHT, EC_WORD_TO, EC_WORD_POKEMON, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("ARNIE"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_MY, EC_WORD_FIGHTING, EC_WORD_IS, EC_WORD_PERFECTION, EC_WORD_YOUR, EC_WORD_USELESS}
    },
    [BATTLE_TOWER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("HARDI"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_BOY, EC_WORD_I_AM, EC_WORD_MAYBE, EC_WORD_TIRED, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("LINA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_A, EC_WORD_TRAINER, EC_WORD_HOW_DO, EC_WORD_YOU, EC_WORD_IS, EC_WORD_EXCITING}
    },
    [BATTLE_TOWER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("SELINA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_YOU_VE, EC_WORD_STENCH, EC_WORD_OR, EC_MOVE(SWEET_SCENT), EC_WORD_QUES, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("DANTE"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_YOURS, EC_WORD_POKEMON, EC_WORD_I, EC_WORD_WANTS, EC_WORD_SHE, EC_WORD_EXCL_EXCL}
    },
    [BATTLE_TOWER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("KATJA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_TODAY, EC_WORD_WANTS, EC_WORD_I, EC_WORD_MY, EC_WORD_BEST, EC_WORD_GIVE}
    },
    [BATTLE_TOWER_TRAINER_HARRIS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("HORST"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_WAAAH, EC_WORD_EHEHE, EC_MOVE(FAKE_TEARS)}
    },
    [BATTLE_TOWER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("GERRIT"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_MY, EC_WORD_ANIME, EC_WORD_SONG, EC_WORD_IS, EC_WORD_DON_T, EC_WORD_LOUSY}
    },
    [BATTLE_TOWER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("NIKO"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_BATTLE, EC_WORD_DON_T, EC_WORD_JUST, EC_WORD_DO, EC_WORD_SOMETHING, EC_WORD_ELSE}
    },
    [BATTLE_TOWER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("BALDO"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_BUSY, EC_WORD_HAS, EC_WORD_THAT, EC_WORD_TIME}
    },
    [BATTLE_TOWER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("ALMA"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_THAT, EC_MOVE(MORNING_SUN), EC_WORD_HAS, EC_WORD_SO, EC_WORD_A_LOT, EC_MOVE(COSMIC_POWER)}
    },
    [BATTLE_TOWER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("ADAM"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_EXCITING, EC_WORD_BATTLE, EC_WORD_THOSE, EC_WORD_GREAT, EC_WORD_YEEHAW_EXCL, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("GRETE"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_I, EC_WORD_WANTS, EC_WORD_SOMETHING, EC_MOVE(GROWTH), EC_WORD_WORKS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_NAOMI] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("NAOMI"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_IT, EC_WORD_WAS, EC_WORD_GREAT, EC_WORD_YOUNG, EC_WORD_TO, EC_WORD_HIS}
    },
    [BATTLE_TOWER_TRAINER_KENJI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("KENO"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_PLEASE, EC_WORD_BE, EC_WORD_DON_T, EC_WORD_SO, EC_WORD_MEAN, EC_WORD_TO_ME}
    },
    [BATTLE_TOWER_TRAINER_ROSS] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("REMUS"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WAKES_UP, EC_MOVE2(HIDDEN_POWER), EC_WORD_AND, EC_MOVE(ASTONISH), EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EDNA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("EDITH"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_THE, EC_WORD_BATTLE_TOWER, EC_WORD_IS, EC_WORD_SO, EC_WORD_ENTERTAINING, EC_WORD_AWESOME}
    },
    [BATTLE_TOWER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("ANTON"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_THICK_FAT, EC_WORD_AND, EC_WORD_CHLOROPHYLL, EC_WORD_BLEND, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_TASTY}
    },
    [BATTLE_TOWER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("MALTE"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_AN, EC_MOVE(SCARY_FACE), EC_WORD_IS, EC_WORD_DON_T, EC_WORD_QUITE, EC_WORD_TERRIBLE}
    },
    [BATTLE_TOWER_TRAINER_ROD] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("RAOUL"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_RUN_AWAY, EC_WORD_GIVE_ME, EC_WORD_SON, EC_WORD_BEST, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("RICK"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WATER, EC_WORD_IS, EC_WORD_TASTY, EC_WORD_HIP_AND, EC_WORD_REFRESHING, EC_WORD_YES_SIR_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DANIEL] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("DENNIS"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_GO, EC_WORD_WHO_WAS, EC_WORD_POKEMON, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("GLORIA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_THE, EC_WORD_FIGHTING, EC_WORD_MUST_BE, EC_WORD_HOT, EC_WORD_HIS, EC_WORD_FIERY}
    },
    [BATTLE_TOWER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("NINO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_MUSIC, EC_WORD_IS, EC_WORD_MY, EC_WORD_EVERY, EC_WORD_MY, EC_WORD_DESTINY}
    },
    [BATTLE_TOWER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("FIETE"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_ALL_RIGHT, EC_WORD_VERY, EC_WORD_ALL_RIGHT, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("AMANDA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_WHAT, EC_WORD_FOR, EC_WORD_A, EC_WORD_TRAINER, EC_WORD_ARE, EC_WORD_YOU}
    },
    [BATTLE_TOWER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("MAREK"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_WE_VE, EC_WORD_UNTIL, EC_WORD_NOW, EC_WORD_TOTALLY, EC_WORD_NEVER, EC_WORD_LOST}
    },
    [BATTLE_TOWER_TRAINER_NATE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("NATHAN"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_DRAGON, EC_EMPTY_WORD, EC_WORD_POKEMON, EC_WORD_THOSE, EC_WORD_FANTASTIC, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("MIRIAM"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_QUITE, EC_WORD_TOO_STRONG, EC_WORD_AM, EC_WORD_BAD, EC_WORD_NEWS}
    },
    [BATTLE_TOWER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("THEO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_PLUSH_DOLL, EC_WORD_MUST_BE, EC_WORD_MAN, EC_WORD_SIMPLE, EC_WORD_ADORE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("PIA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_HERE_I_COME, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_CUTE, EC_WORD_A, EC_WORD_CHANNEL, EC_WORD_IDOL}
    },
    [BATTLE_TOWER_TRAINER_ALISSA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("ALISSA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_YOURS, EC_WORD_POKEMON, EC_WORD_THOSE, EC_WORD_PREPOSTEROUS, EC_WORD_I_AM, EC_WORD_SHOCKED}
    },
    [BATTLE_TOWER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("ARTUR"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_PLEASE, EC_WORD_ALL, EC_WORD_BATTLE, EC_WORD_WEREN_T, EC_WORD_GREAT, EC_WORD_HIS}
    },
    [BATTLE_TOWER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("MAJA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_I_AM, EC_WORD_PRETTY, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_DON_T, EC_WORD_WINS}
    },
    [BATTLE_TOWER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("MARIUS"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_I, EC_WORD_BATTLE, EC_WORD_DAILY, EC_WORD_I, EC_WORD_WON_T, EC_WORD_LOSE}
    },
    [BATTLE_TOWER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("OLIVER"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_GIGGLE, EC_WORD_GIGGLE, EC_WORD_SNORT, EC_WORD_HAPPILY, EC_WORD_GIGGLE, EC_WORD_MUFUFU}
    },
    [BATTLE_TOWER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("MOLLY"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_IS, EC_WORD_TODAY, EC_WORD_MONDAY, EC_WORD_QUES, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("JÖRG"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_WATER, EC_EMPTY_WORD, EC_WORD_AND, EC_WORD_BUG, EC_EMPTY_WORD, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ANKE"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WHAT, EC_WORD_IS, EC_WORD_PRESSURE, EC_WORD_STATIC, EC_WORD_IS, EC_WORD_SUPER}
    },
    [BATTLE_TOWER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("HANS"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_KID, EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_DON_T, EC_WORD_WINS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("PETER"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_QUITE, EC_WORD_TERRIBLE, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_MODE, EC_WORD_I}
    },
    [BATTLE_TOWER_TRAINER_MINDY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("MARA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_YOU_RE, EC_WORD_VERY, EC_WORD_ALL_RIGHT, EC_WORD_TRAINS, EC_WORD_OR, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_DWIGHT] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("DARIUS"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_ARE, EC_WORD_YOU, EC_WORD_TOUGH, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_SCARY}
    },
    [BATTLE_TOWER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("REGINA"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_TODAY, EC_WORD_WIN, EC_WORD_I, EC_WORD_MAYBE, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("MAIKE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_SO, EC_WORD_AN, EC_MOVE(SCARY_FACE), EC_WORD_IS, EC_WORD_NOT_VERY, EC_WORD_KIND}
    },
    [BATTLE_TOWER_TRAINER_SIERRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("SANDRA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_SPORTS, EC_WORD_IS, EC_WORD_HEALTHY, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_SPIRALING, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("ARNOLD"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_AWESOME, EC_WORD_WHO_WAS, EC_WORD_POKEMON, EC_WORD_THOSE, EC_WORD_ROCK_SOLID, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_XIN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("XENO"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HOO_HAH, EC_WORD_ARE, EC_WORD_YOU, EC_WORD_READY, EC_WORD_FOR, EC_WORD_SHADY}
    },
    [BATTLE_TOWER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("KARLA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_YOU, EC_WORD_CAN_T, EC_WORD_ME, EC_WORD_NEVER, EC_WORD_SMITE, EC_WORD_KID}
    },
    [BATTLE_TOWER_TRAINER_VANCE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("VOLKER"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_FROM, EC_WORD_PLACE, EC_WORD_TO, EC_WORD_PLACE, EC_WORD_POKEMON, EC_WORD_WOWEE}
    },
    [BATTLE_TOWER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("TOBIAS"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_THAT, EC_WORD_ISN_T, EC_WORD_SPORTS, EC_WORD_IT_S, EC_WORD_A, EC_WORD_FIGHTING}
    },
    [BATTLE_TOWER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("NORBERT"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_I, EC_WORD_MUST_BE, EC_WORD_WINS, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_PLEASE, EC_WORD_PLEASE}
    },
    [BATTLE_TOWER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ZITA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_THAT, EC_WORD_IS, EC_WORD_SCARY, EC_WORD_PLEASE, EC_WORD_BE, EC_WORD_NICE}
    },
    [BATTLE_TOWER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("ELKE"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_WITHOUT, EC_MOVE(FLAIL), EC_WORD_NONE, EC_MOVE(WITHDRAW), EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("VITUS"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_YAHOO, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS, EC_WORD_LISTENS, EC_WORD_HER, EC_WORD_TO, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("MALTE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_LEARN, EC_WORD_CORRECT, EC_WORD_TO, EC_WORD_FIGHT, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("TIM"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_IT_S, EC_WORD_A, EC_WORD_FIGHTING, EC_WORD_NONE, EC_WORD_CHILD_S_PLAY, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("GAVIN"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_SHADY, EC_WORD_BABY, EC_WORD_BABY, EC_WORD_BABY, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("RALF"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_STICKY_HOLD, EC_WORD_THOSE, EC_WORD_IMPORTANT, EC_WORD_ISN_T_IT_QUES, EC_EMPTY_WORD, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JENN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("JENNY"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_I, EC_WORD_SEARCH, EC_WORD_TRAINER, EC_WORD_ABSOLUTELY, EC_WORD_TOUGH, EC_WORD_THOSE}
    },
    [BATTLE_TOWER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("JOEL"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_BELIEVE, EC_WORD_ON, EC_WORD_YOURS, EC_WORD_POKEMON, EC_WORD_AND, EC_WORD_WIN}
    },
    [BATTLE_TOWER_TRAINER_KYLE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("KOLJA"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_GIRL, EC_WORD_WITH, EC_MOVE2(FORESIGHT), EC_WORD_THOSE, EC_WORD_NICE, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("BILL"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WHO_WAS, EC_WORD_POWER, EC_WORD_IS, EC_WORD_OVERWHELMING, EC_WORD_DISAPPEAR, EC_WORD_BETTER}
    },
    [BATTLE_TOWER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("CALLA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_TRAINER, EC_WORD_YOU, EC_WORD_ARE, EC_WORD_SEEMS, EC_WORD_CAPABLE, EC_WORD_ELLIPSIS_ELLIPSIS_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_GILLIAN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("GESA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_COME_ON, EC_WORD_ABSOLUTELY, EC_WORD_TIME, EC_WORD_BECOMES, EC_WORD_EXCELLENT, EC_EMPTY_WORD}
    },
};
