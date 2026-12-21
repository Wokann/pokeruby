const struct BattleTowerTrainer gBattleTowerTrainers[BATTLE_TOWER_TRAINERS_COUNT] =
{
    [BATTLE_TOWER_TRAINER_ALVIN] = {
        .facilityClass = FACILITY_CLASS_YOUNGSTER,
        .trainerName = _("EDO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_WHERE, EC_WORD_STRONG, EC_WORD_QUES, EC_WORD_HERE_I_COME, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_DIRK] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("NEREO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WHICH, EC_WORD_GIVE, EC_WORD_MAKING, EC_WORD_ISN_T_IT_QUES, EC_WORD_AHAHA, EC_WORD_AHAHA}
    },
    [BATTLE_TOWER_TRAINER_CYBIL] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("ANGELA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WEREN_T, EC_WORD_SINCE, EC_WORD_IS, EC_WORD_TO, EC_WORD_DECIDED, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_CHEN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("ISIDORO"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_ARE, EC_WORD_A, EC_WORD_SMALL, EC_WORD_REJECT, EC_WORD_GWAHAHAHA, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_YOSHI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("YOSHI"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_GO_AHEAD, EC_WORD_TOO, EC_WORD_WHOSE, EC_WORD_POKEMON, EC_WORD_ANGERS, EC_WORD_BUSY}
    },
    [BATTLE_TOWER_TRAINER_TINA] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("TIZIANA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_APPEARS, EC_WORD_BORING, EC_WORD_THESE, EC_WORD_LISTEN, EC_WORD_HEARING, EC_WORD_QUES_EXCL}
    },
    [BATTLE_TOWER_TRAINER_COREY] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("LEONE"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_WHICH, EC_WORD_GIVE, EC_WORD_MAKING, EC_WORD_WEREN_T, EC_WORD_BETTER, EC_MOVE(STRENGTH)}
    },
    [BATTLE_TOWER_TRAINER_GORDON] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("SERGIO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_HEARING, EC_WORD_LAY, EC_WORD_DO, EC_WORD_IS, EC_WORD_AS, EC_WORD_NICE}
    },
    [BATTLE_TOWER_TRAINER_ANN] = {
        .facilityClass = FACILITY_CLASS_TUBER_F,
        .trainerName = _("ANNY"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_TRAINS, EC_WORD_JUST, EC_WORD_THOSE_ARE, EC_WORD_RECOMMEND, EC_WORD_TOO, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_JULIA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("JULIA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_WASN_T, EC_WORD_RUN, EC_WORD_MISS, EC_WORD_ARE, EC_WORD_PERFECT, EC_WORD_WAIT}
    },
    [BATTLE_TOWER_TRAINER_GREGORY] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("GREGORY"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_COULD, EC_WORD_BEGINNING, EC_WORD_FROM, EC_WORD_IF_I_LOSE, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_KEITH] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("HARRY"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_NEARLY, EC_WORD_OR, EC_WORD_WHOSE, EC_WORD_WHO_IS, EC_WORD_OKAY, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_KENDRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("AURORA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_ABOUT, EC_MOVE(SWIFT), EC_WORD_ARE, EC_WORD_THIRSTY, EC_WORD_BACK, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_DEV] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("TULLIO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_MISS, EC_WORD_BEAUTIFUL, EC_WORD_TODAY, EC_WORD_IS, EC_WORD_IT, EC_MOVE2(PAY_DAY)}
    },
    [BATTLE_TOWER_TRAINER_CASSIE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ELI"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_TRAINS, EC_WORD_MAKING, EC_WORD_IF, EC_WORD_WILL_BE_HERE, EC_WORD_STRONG, EC_WORD_LOWS}
    },
    [BATTLE_TOWER_TRAINER_JULIAN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("JULIAN"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_LEARN, EC_WORD_IF_I_WIN, EC_WORD_VERSUS, EC_WORD_LISTEN, EC_WORD_DON_T}
    },
    [BATTLE_TOWER_TRAINER_JOYCE] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("GIULIA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_ARE, EC_WORD_A, EC_WORD_IDOL, EC_WORD_I_AM, EC_WORD_LAY, EC_WORD_DON_T}
    },
    [BATTLE_TOWER_TRAINER_LES] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("GINO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_ARE, EC_WORD_SUPER, EC_WORD_LET_S, EC_WORD_WILL_BE_HERE, EC_WORD_OKAY}
    },
    [BATTLE_TOWER_TRAINER_CLINTON] = {
        .facilityClass = FACILITY_CLASS_RICH_BOY,
        .trainerName = _("NADIR"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_IS_IT_QUES, EC_WORD_AWFULLY, EC_WORD_ROUGH_SKIN, EC_WORD_NOW, EC_WORD_TRAINS, EC_WORD_NATURAL_CURE}
    },
    [BATTLE_TOWER_TRAINER_LEWIS] = {
        .facilityClass = FACILITY_CLASS_BUG_CATCHER,
        .trainerName = _("ENNIO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WHOM, EC_WORD_GIVES, EC_WORD_IF_I_WIN, EC_WORD_QUES, EC_WORD_IS, EC_WORD_EXCITING}
    },
    [BATTLE_TOWER_TRAINER_RACHAEL] = {
        .facilityClass = FACILITY_CLASS_PICNICKER,
        .trainerName = _("RACHELE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_DISASTER, EC_WORD_WALK, EC_WORD_LAY, EC_WORD_ALL, EC_WORD_TOO, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_HAROLD] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("HAROLD"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_ARE, EC_WORD_TO, EC_WORD_GO_EASY, EC_MOVE2(SUPERPOWER), EC_WORD_ANYWHERE, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_KIPP] = {
        .facilityClass = FACILITY_CLASS_TUBER_M,
        .trainerName = _("PLACIDO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_TRUMP_CARD, EC_WORD_WEREN_T, EC_WORD_VICTORY, EC_WORD_IS, EC_WORD_BETTER, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_IRWIN] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("SAVINO"),
        .teamFlags = 0x05,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_OVERDO, EC_WORD_GAME, EC_WORD_LAY, EC_WORD_IT, EC_WORD_FIRE}
    },
    [BATTLE_TOWER_TRAINER_EILEEN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("TATIANA"),
        .teamFlags = 0x0A,
        .speechBefore = {EC_WORD_TIRED, EC_WORD_SOMETHING, EC_WORD_FIGHTING, EC_WORD_LAY, EC_MOVE(ASTONISH), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ANNE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("ANNE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_SORRY, EC_WORD_BUT, EC_WORD_AS_IF, EC_WORD_LEARN, EC_WORD_IF_I_WIN, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_RUTH] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("RUTH"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_TO, EC_WORD_DUDE, EC_WORD_STRONG, EC_WORD_COME, EC_WORD_POKEMON, EC_WORD_SCATTER}
    },
    [BATTLE_TOWER_TRAINER_JEREMY] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("JEREMY"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_ALL, EC_WORD_TOO, EC_WORD_ARE, EC_WORD_POKEMON, EC_WORD_COOL, EC_WORD_BATTLE}
    },
    [BATTLE_TOWER_TRAINER_TREVOR] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("SAVERIO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_CURRENT, EC_WORD_STORY, EC_WORD_HEARING, EC_WORD_ELLIPSIS, EC_WORD_YAY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_COLETTE] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("COLETTE"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_CAN_WIN, EC_WORD_LAY, EC_MOVE2(POUND), EC_WORD_AND, EC_MOVE2(BELLY_DRUM), EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_PAULA] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("PAOLA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_IF, EC_WORD_SPIRIT, EC_WORD_WHOM, EC_WORD_GIVES, EC_WORD_A, EC_MOVE(SPITE)}
    },
    [BATTLE_TOWER_TRAINER_STANLY] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("FEDELE"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_DISASTER, EC_WORD_ABOUT, EC_WORD_FIGHTS, EC_WORD_AND, EC_WORD_FOR, EC_WORD_ADVENTURE}
    },
    [BATTLE_TOWER_TRAINER_TROY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("EMILIO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_PLEASE, EC_WORD_IF_I_LOSE, EC_WORD_VERSUS, EC_WORD_LISTEN, EC_WORD_DO}
    },
    [BATTLE_TOWER_TRAINER_ED] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_M,
        .trainerName = _("ED"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_KNOWS, EC_WORD_MEAN, EC_WORD_SCHOOL, EC_WORD_LAY, EC_WORD_ALL, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_ELLEN] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("ELLEN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_MEET, EC_WORD_LAY, EC_WORD_ALL, EC_WORD_POKEMON, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_ARNIE] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("TINO"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_OK_QUES, EC_WORD_RUN, EC_WORD_MAKE, EC_WORD_LAY, EC_WORD_WEREN_T, EC_MOVE(DIG)}
    },
    [BATTLE_TOWER_TRAINER_HAL] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("LUCA"),
        .teamFlags = 0x09,
        .speechBefore = {EC_WORD_IS, EC_WORD_NOW, EC_WORD_LISTEN, EC_WORD_ALLOW, EC_WORD_MEAN, EC_WORD_NAP}
    },
    [BATTLE_TOWER_TRAINER_LAUREN] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("SVEVA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_HEARING, EC_WORD_LAY, EC_WORD_DO, EC_WORD_IS, EC_WORD_AS, EC_WORD_MODERN}
    },
    [BATTLE_TOWER_TRAINER_STACY] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("GISELLA"),
        .teamFlags = 0x06,
        .speechBefore = {EC_WORD_IS, EC_WORD_A, EC_WORD_STENCH, EC_WORD_FEELING, EC_WORD_A, EC_MOVE(SWEET_SCENT)}
    },
    [BATTLE_TOWER_TRAINER_DARYL] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("LUIGI"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_IT, EC_WORD_EVER, EC_WORD_POKEMON, EC_WORD_ELLIPSIS, EC_WORD_IS, EC_WORD_WITH}
    },
    [BATTLE_TOWER_TRAINER_KATHY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("KATHY"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_ARE, EC_WORD_TO, EC_WORD_HEROINE, EC_WORD_AS_IF, EC_WORD_LEARN, EC_WORD_IF_I_WIN}
    },
    [BATTLE_TOWER_TRAINER_HARRIS] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("NATALE"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_SIGH, EC_WORD_AWW, EC_WORD_UH_HUH, EC_WORD_LOL, EC_WORD_HERE_GOES, EC_MOVE(FAKE_TEARS)}
    },
    [BATTLE_TOWER_TRAINER_GLENN] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("LORIS"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_OFF, EC_WORD_YES, EC_WORD_MISS, EC_WORD_IS, EC_WORD_MUSIC, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_NICO] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("NICO"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_HEARING, EC_WORD_AS_IF, EC_WORD_IS, EC_WORD_HERE, EC_WORD_SOMETHING, EC_WORD_LIFE}
    },
    [BATTLE_TOWER_TRAINER_BAILEY] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("DARIO"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_COME_ON, EC_WORD_AS_IF, EC_WORD_COULD, EC_WORD_BEGINNING, EC_WORD_FROM, EC_WORD_IF_I_LOSE}
    },
    [BATTLE_TOWER_TRAINER_ABBIE] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("LICIA"),
        .teamFlags = 0x08,
        .speechBefore = {EC_MOVE(MORNING_SUN), EC_WORD_HAVE, EC_WORD_TO, EC_WORD_THIN, EC_MOVE(COSMIC_POWER), EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_AL] = {
        .facilityClass = FACILITY_CLASS_CAMPER,
        .trainerName = _("ALE"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_PLAYS, EC_WORD_TO, EC_WORD_FIGHTING, EC_WORD_KTHX_BYE, EC_WORD_GRAAAH, EC_WORD_GRAAAH}
    },
    [BATTLE_TOWER_TRAINER_PEGGY] = {
        .facilityClass = FACILITY_CLASS_SCHOOL_KID_F,
        .trainerName = _("RINA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_A, EC_WORD_HERO, EC_WORD_TOO_LATE, EC_MOVE(GROWTH), EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_NAOMI] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("NAOMI"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_WEREN_T, EC_WORD_BEAUTY, EC_WORD_AS_IF, EC_WORD_IS, EC_WORD_NITWIT, EC_WORD_ALWAYS}
    },
    [BATTLE_TOWER_TRAINER_KENJI] = {
        .facilityClass = FACILITY_CLASS_NINJA_BOY,
        .trainerName = _("KENJI"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_CONCEDE, EC_WORD_WANDERING, EC_WORD_LAY, EC_WORD_DON_T, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_ROSS] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_M,
        .trainerName = _("ROSS"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_LET_ME_WIN, EC_WORD_LAY, EC_MOVE2(HIDDEN_POWER), EC_WORD_I_CHOOSE_YOU, EC_WORD_LAY, EC_MOVE(ASTONISH)}
    },
    [BATTLE_TOWER_TRAINER_EDNA] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_F,
        .trainerName = _("IRMA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_WEREN_T, EC_WORD_BATTLE_TOWER, EC_WORD_WHOM, EC_WORD_LIKES, EC_WORD_TERRIBLE, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_ANTON] = {
        .facilityClass = FACILITY_CLASS_RUIN_MANIAC,
        .trainerName = _("ANTON"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_YEAH_YEAH, EC_WORD_BLEND, EC_WORD_LAY, EC_WORD_THICK_FAT, EC_WORD_AND, EC_WORD_CHLOROPHYLL}
    },
    [BATTLE_TOWER_TRAINER_MITCH] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_M,
        .trainerName = _("NUCCIO"),
        .teamFlags = 0x81,
        .speechBefore = {EC_WORD_LOW, EC_WORD_LAY, EC_WORD_IT, EC_WORD_WITH, EC_MOVE(SCARY_FACE), EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_ROD] = {
        .facilityClass = FACILITY_CLASS_HEX_MANIAC,
        .trainerName = _("LUNA"),
        .teamFlags = 0x42,
        .speechBefore = {EC_WORD_TRAINS, EC_WORD_TOUGHNESS, EC_WORD_SOMETHING, EC_WORD_FIGHTING, EC_WORD_WILL, EC_WORD_AGREE}
    },
    [BATTLE_TOWER_TRAINER_RICH] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_M,
        .trainerName = _("DANILO"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_FOR, EC_WORD_WATER, EC_WORD_PLAYED, EC_WORD_VERY, EC_WORD_THOSE_ARE, EC_WORD_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_DANIEL] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_M,
        .trainerName = _("DANIEL"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_ALL, EC_WORD_TOO, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_PERFECT, EC_WORD_LOVEY_DOVEY}
    },
    [BATTLE_TOWER_TRAINER_GLORIA] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_F,
        .trainerName = _("GLORIA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_PLAYS, EC_WORD_TO, EC_WORD_FIGHTING, EC_WORD_EXPENSIVE, EC_WORD_THESE, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_NELSON] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("NELSON"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WEREN_T, EC_WORD_MUSIC, EC_WORD_IS, EC_WORD_HERE, EC_WORD_NITWIT, EC_WORD_DON_T}
    },
    [BATTLE_TOWER_TRAINER_FERRIS] = {
        .facilityClass = FACILITY_CLASS_KINDLER,
        .trainerName = _("DANY"),
        .teamFlags = 0x41,
        .speechBefore = {EC_WORD_ABOUT, EC_WORD_THINGS, EC_WORD_WHOM, EC_WORD_THINKS, EC_WORD_MODE, EC_WORD_THIN}
    },
    [BATTLE_TOWER_TRAINER_AMANDA] = {
        .facilityClass = FACILITY_CLASS_AROMA_LADY,
        .trainerName = _("AMANDA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_MISS, EC_WORD_TYPE, EC_WORD_LISTEN, EC_WORD_TRAINER, EC_WORD_WILL_BE_HERE, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_MASON] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("GIGI"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_RUN, EC_WORD_IF_I_LOSE, EC_WORD_ELLIPSIS, EC_WORD_YUP, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_NATE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("ADI"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_RECOMMEND, EC_WORD_POKEMON, EC_WORD_DRAGON, EC_WORD_LIKES, EC_WORD_FAINT, EC_MOVE(RAGE)}
    },
    [BATTLE_TOWER_TRAINER_MIRIAM] = {
        .facilityClass = FACILITY_CLASS_LASS,
        .trainerName = _("MIRIAM"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_REFRESHING, EC_WORD_AM, EC_WORD_NITWIT, EC_WORD_DON_T, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_THEO] = {
        .facilityClass = FACILITY_CLASS_POKEMANIAC,
        .trainerName = _("THEO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_DISASTER, EC_WORD_GAME, EC_WORD_LAY, EC_WORD_ALL, EC_WORD_PLUSH_DOLL, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_PAMELA] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_F,
        .trainerName = _("PAMELA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_HERE_GOES, EC_WORD_WEREN_T, EC_WORD_THIN, EC_WORD_HEROINE, EC_WORD_LISTEN, EC_MOVE2(WATER_SPORT)}
    },
    [BATTLE_TOWER_TRAINER_ALISSA] = {
        .facilityClass = FACILITY_CLASS_POKEFAN_F,
        .trainerName = _("FULVIA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_MISS, EC_WORD_FIGHTING, EC_WORD_INCREDIBLE, EC_WORD_ELLIPSIS, EC_WORD_ARE, EC_WORD_SURPRISE}
    },
    [BATTLE_TOWER_TRAINER_ARTHUR] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("ARTURO"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_LAY, EC_WORD_DO, EC_WORD_TRAINS, EC_WORD_MAKE, EC_WORD_TO, EC_WORD_DECIDE}
    },
    [BATTLE_TOWER_TRAINER_MARCY] = {
        .facilityClass = FACILITY_CLASS_SWIMMER_F,
        .trainerName = _("FLORA"),
        .teamFlags = 0x82,
        .speechBefore = {EC_WORD_CAN_WIN, EC_WORD_LAY, EC_WORD_WEREN_T, EC_WORD_BETTER, EC_WORD_BEAUTY, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_MILLER] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("FURIO"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_SAID, EC_WORD_DAILY, EC_WORD_AS_IF, EC_WORD_PLEASE, EC_WORD_IF_I_LOSE, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_OLIVER] = {
        .facilityClass = FACILITY_CLASS_BIRD_KEEPER,
        .trainerName = _("OLIVER"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_GIGGLE, EC_WORD_ELLIPSIS, EC_WORD_OOPS, EC_WORD_ELLIPSIS, EC_WORD_OOPS, EC_WORD_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_MOLLY] = {
        .facilityClass = FACILITY_CLASS_CYCLING_TRIATHLETE_F,
        .trainerName = _("LAURA"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_WILL_BE_HERE, EC_WORD_STRONG, EC_WORD_ALSO, EC_WORD_IT, EC_WORD_MONDAY, EC_WORD_QUES}
    },
    [BATTLE_TOWER_TRAINER_JASON] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("CHRIS"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_AIYEEH, EC_WORD_ALL, EC_WORD_POKEMON, EC_WORD_WATER, EC_WORD_AND, EC_WORD_BUG}
    },
    [BATTLE_TOWER_TRAINER_AVA] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("AVA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_MISS, EC_WORD_PRESSURE, EC_WORD_PRAISE, EC_WORD_FAINT, EC_WORD_STATIC, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_HANK] = {
        .facilityClass = FACILITY_CLASS_FISHERMAN,
        .trainerName = _("GIANNI"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_HIM, EC_WORD_VERSUS, EC_WORD_LISTEN, EC_WORD_DON_T, EC_WORD_EXCL}
    },
    [BATTLE_TOWER_TRAINER_PETER] = {
        .facilityClass = FACILITY_CLASS_SAILOR,
        .trainerName = _("PETER"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_ARE, EC_WORD_INVINCIBLE, EC_WORD_MISS, EC_WORD_OK_QUES, EC_WORD_PLEASE, EC_WORD_MAKE}
    },
    [BATTLE_TOWER_TRAINER_MINDY] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("STELLA"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_WILL_BE_HERE, EC_WORD_WHEN, EC_WORD_THOSE_WERE, EC_WORD_HOW, EC_WORD_TRAINER}
    },
    [BATTLE_TOWER_TRAINER_DWIGHT] = {
        .facilityClass = FACILITY_CLASS_BUG_MANIAC,
        .trainerName = _("NANNI"),
        .teamFlags = 0x11,
        .speechBefore = {EC_WORD_SHOCKED, EC_WORD_WILL_BE_HERE, EC_WORD_STRONG, EC_WORD_KTHX_BYE, EC_WORD_GRAAAH, EC_WORD_GRAAAH}
    },
    [BATTLE_TOWER_TRAINER_REENA] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_F,
        .trainerName = _("DORA"),
        .teamFlags = 0x12,
        .speechBefore = {EC_WORD_LOSE, EC_WORD_ALWAYS, EC_WORD_BUT, EC_WORD_NATURALLY, EC_WORD_TODAY, EC_WORD_ELLIPSIS}
    },
    [BATTLE_TOWER_TRAINER_MEGAN] = {
        .facilityClass = FACILITY_CLASS_PARASOL_LADY,
        .trainerName = _("ENZA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_MAKE, EC_WORD_IT, EC_MOVE(SCARY_FACE), EC_WORD_LAY, EC_WORD_DON_T}
    },
    [BATTLE_TOWER_TRAINER_SIERRA] = {
        .facilityClass = FACILITY_CLASS_RUNNING_TRIATHLETE_F,
        .trainerName = _("ELOISA"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_ARE, EC_WORD_ALONE, EC_WORD_HIT, EC_WORD_KNOWS, EC_WORD_MEAN, EC_WORD_FESTIVAL}
    },
    [BATTLE_TOWER_TRAINER_ARNOLD] = {
        .facilityClass = FACILITY_CLASS_PKMN_RANGER_M,
        .trainerName = _("EROS"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_ALL, EC_WORD_TOO, EC_WORD_POKEMON, EC_WORD_ARE, EC_WORD_HOWEVER, EC_WORD_BREAK}
    },
    [BATTLE_TOWER_TRAINER_XIN] = {
        .facilityClass = FACILITY_CLASS_BLACK_BELT,
        .trainerName = _("XIN"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_THAT_WAS, EC_WORD_MEAN, EC_WORD_TO, EC_WORD_FIGHTING, EC_WORD_WHEN, EC_WORD_THOSE_WERE}
    },
    [BATTLE_TOWER_TRAINER_KELLY] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("GIOIA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_ARE, EC_WORD_KIND, EC_WORD_BABE, EC_WORD_REJECT, EC_WORD_AHAHA, EC_WORD_AHAHA}
    },
    [BATTLE_TOWER_TRAINER_VANCE] = {
        .facilityClass = FACILITY_CLASS_COLLECTOR,
        .trainerName = _("PIPPO"),
        .teamFlags = 0x80,
        .speechBefore = {EC_WORD_WHOM, EC_WORD_LIKES, EC_WORD_PERFECT, EC_WORD_HERE, EC_WORD_HOWEVER, EC_WORD_POKEMON}
    },
    [BATTLE_TOWER_TRAINER_TOBY] = {
        .facilityClass = FACILITY_CLASS_SWIMMING_TRIATHLETE_M,
        .trainerName = _("TOBY"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_AS_IF, EC_WORD_SAID, EC_WORD_NITWIT, EC_WORD_SPORTS, EC_WORD_SAID, EC_WORD_HIGHS}
    },
    [BATTLE_TOWER_TRAINER_NORTON] = {
        .facilityClass = FACILITY_CLASS_GENTLEMAN,
        .trainerName = _("GUSTAVO"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_PRAISE, EC_WORD_IF_I_WIN, EC_WORD_NITWIT, EC_WORD_OFF, EC_WORD_TIME, EC_WORD_GENIUS}
    },
    [BATTLE_TOWER_TRAINER_ZOE] = {
        .facilityClass = FACILITY_CLASS_BATTLE_GIRL,
        .trainerName = _("ZOE"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_IS_IT_QUES, EC_WORD_FEAR, EC_WORD_I_AM, EC_WORD_AS_IF, EC_WORD_WHEN_I_WIN, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_EMMA] = {
        .facilityClass = FACILITY_CLASS_BEAUTY,
        .trainerName = _("EMILIE"),
        .teamFlags = 0x20,
        .speechBefore = {EC_WORD_LAY, EC_MOVE(FLAIL), EC_WORD_OVERDO, EC_WORD_TAKE_THAT, EC_WORD_TOO_LATE, EC_MOVE(WITHDRAW)}
    },
    [BATTLE_TOWER_TRAINER_VINCE] = {
        .facilityClass = FACILITY_CLASS_HIKER,
        .trainerName = _("VINCE"),
        .teamFlags = 0x04,
        .speechBefore = {EC_WORD_YAHOO, EC_WORD_HUH_QUES, EC_WORD_IS, EC_WORD_IMPORTANT, EC_WORD_ELLIPSIS, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_MARV] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("BEPPE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_WHICH, EC_WORD_GIVE, EC_WORD_MAKING, EC_WORD_HOW, EC_WORD_THERE, EC_WORD_FIGHTING}
    },
    [BATTLE_TOWER_TRAINER_TODD] = {
        .facilityClass = FACILITY_CLASS_PKMN_BREEDER_M,
        .trainerName = _("SIRO"),
        .teamFlags = 0x40,
        .speechBefore = {EC_WORD_IF_I_WIN, EC_WORD_LAY, EC_WORD_DO, EC_WORD_IS, EC_WORD_A, EC_WORD_TRENDY}
    },
    [BATTLE_TOWER_TRAINER_GAVIN] = {
        .facilityClass = FACILITY_CLASS_GUITARIST,
        .trainerName = _("ARNOLD"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WASN_T, EC_WORD_WORKS, EC_WORD_MISS, EC_WORD_WILL_BE_HERE, EC_WORD_A, EC_WORD_SMALL}
    },
    [BATTLE_TOWER_TRAINER_QUINN] = {
        .facilityClass = FACILITY_CLASS_PSYCHIC_M,
        .trainerName = _("TOMMASO"),
        .teamFlags = 0x08,
        .speechBefore = {EC_WORD_ISN_T_IT_QUES, EC_WORD_USE, EC_WORD_STICKY_HOLD, EC_WORD_EXCL, EC_WORD_REJECT, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JENN] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_F,
        .trainerName = _("GIORGIA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_TRAINS, EC_WORD_KNOW, EC_WORD_A, EC_WORD_TRAINER, EC_WORD_TOUGH, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_JOEL] = {
        .facilityClass = FACILITY_CLASS_EXPERT_M,
        .trainerName = _("GASTONE"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_WONDER, EC_WORD_COME, EC_WORD_THOSE_ARE, EC_WORD_RECOMMEND, EC_WORD_POKEMON, EC_WORD_WINS}
    },
    [BATTLE_TOWER_TRAINER_KYLE] = {
        .facilityClass = FACILITY_CLASS_DRAGON_TAMER,
        .trainerName = _("CECCO"),
        .teamFlags = 0x0C,
        .speechBefore = {EC_WORD_WEREN_T, EC_MOVE2(FORESIGHT), EC_WORD_WHOM, EC_WORD_LIKES, EC_WORD_INSTEAD, EC_WORD_OUR}
    },
    [BATTLE_TOWER_TRAINER_BRET] = {
        .facilityClass = FACILITY_CLASS_COOLTRAINER_M,
        .trainerName = _("FILI"),
        .teamFlags = 0x01,
        .speechBefore = {EC_WORD_WEREN_T, EC_WORD_BETTER, EC_WORD_OVERWHELMING, EC_WORD_POWER, EC_WORD_HEALTHY, EC_EMPTY_WORD}
    },
    [BATTLE_TOWER_TRAINER_CARRIE] = {
        .facilityClass = FACILITY_CLASS_EXPERT_F,
        .trainerName = _("GILIOLA"),
        .teamFlags = 0x10,
        .speechBefore = {EC_WORD_TRAINER, EC_WORD_MUCH, EC_WORD_NITWIT, EC_WORD_IT, EC_WORD_EVER, EC_WORD_SKILLED}
    },
    [BATTLE_TOWER_TRAINER_GILLIAN] = {
        .facilityClass = FACILITY_CLASS_LADY,
        .trainerName = _("GIANNA"),
        .teamFlags = 0x02,
        .speechBefore = {EC_WORD_TRAINS, EC_WORD_MAKE, EC_WORD_TO, EC_WORD_FIGHTING, EC_WORD_LOWS, EC_WORD_BEAT}
    },
};
