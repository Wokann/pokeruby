#include "constants/species.h"
#include "constants/moves.h"
#include "constants/contest.h"

#define CONTEST_OPPONENT_JIMMY             0
#define CONTEST_OPPONENT_EDITH             1
#define CONTEST_OPPONENT_EVAN              2
#define CONTEST_OPPONENT_KELSEY            3
#define CONTEST_OPPONENT_MADISON           4
#define CONTEST_OPPONENT_RAYMOND           5
#define CONTEST_OPPONENT_GRANT             6
#define CONTEST_OPPONENT_PAIGE             7
#define CONTEST_OPPONENT_ALEC              8
#define CONTEST_OPPONENT_SYDNEY            9
#define CONTEST_OPPONENT_MORRIS           10
#define CONTEST_OPPONENT_MARIAH           11
#define CONTEST_OPPONENT_RUSSELL          12
#define CONTEST_OPPONENT_MELANIE          13
#define CONTEST_OPPONENT_CHANCE           14
#define CONTEST_OPPONENT_KARINA           15
#define CONTEST_OPPONENT_BOBBY            16
#define CONTEST_OPPONENT_CLAIRE           17
#define CONTEST_OPPONENT_WILLIE           18
#define CONTEST_OPPONENT_CASSIDY          19
#define CONTEST_OPPONENT_MORGAN           20
#define CONTEST_OPPONENT_SUMMER           21
#define CONTEST_OPPONENT_MILES            22
#define CONTEST_OPPONENT_AUDREY           23
#define CONTEST_OPPONENT_AVERY            24
#define CONTEST_OPPONENT_ARIANA           25
#define CONTEST_OPPONENT_ASHTON           26
#define CONTEST_OPPONENT_SANDRA           27
#define CONTEST_OPPONENT_CARSON           28
#define CONTEST_OPPONENT_KATRINA          29
#define CONTEST_OPPONENT_RONNIE           30
#define CONTEST_OPPONENT_CLAUDIA          31
#define CONTEST_OPPONENT_ELIAS            32
#define CONTEST_OPPONENT_JADE             33
#define CONTEST_OPPONENT_FRANCIS          34
#define CONTEST_OPPONENT_ALISHA           35
#define CONTEST_OPPONENT_SAUL             36
#define CONTEST_OPPONENT_FELICIA          37
#define CONTEST_OPPONENT_EMILIO           38
#define CONTEST_OPPONENT_KARLA            39
#define CONTEST_OPPONENT_DARRYL           40
#define CONTEST_OPPONENT_SELENA           41
#define CONTEST_OPPONENT_NOEL             42
#define CONTEST_OPPONENT_LACEY            43
#define CONTEST_OPPONENT_CORBIN           44
#define CONTEST_OPPONENT_JUSTINA          45
#define CONTEST_OPPONENT_RALPH            46
#define CONTEST_OPPONENT_ROSA             47
#define CONTEST_OPPONENT_KEATON           48
#define CONTEST_OPPONENT_MAYRA            49
#define CONTEST_OPPONENT_LAMAR            50
#define CONTEST_OPPONENT_AUBREY           51
#define CONTEST_OPPONENT_NIGEL            52
#define CONTEST_OPPONENT_CAMILLE          53
#define CONTEST_OPPONENT_DEON             54
#define CONTEST_OPPONENT_JANELLE          55
#define CONTEST_OPPONENT_HEATH            56
#define CONTEST_OPPONENT_SASHA            57
#define CONTEST_OPPONENT_FRANKIE          58
#define CONTEST_OPPONENT_HELEN            59

// All contest opponents have a common set of AI flags (which contains all of the actually
// useful AI scripts, as well as some dummys) and a random combination of 2-3 dummy flags.
// Seems that like the battle AI they had more plans for this than what ended up in the final game
#define CONTEST_AI_SET_1  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_20 | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_2  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_19 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_3  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_18 | CONTEST_AI_DUMMY_23)
#define CONTEST_AI_SET_4  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_17 | CONTEST_AI_DUMMY_23)
#define CONTEST_AI_SET_5  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_16 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_6  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_15 | CONTEST_AI_DUMMY_22)
#define CONTEST_AI_SET_7  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_14 | CONTEST_AI_DUMMY_23)
#define CONTEST_AI_SET_8  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_13 | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_9  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_12 | CONTEST_AI_DUMMY_24)
#define CONTEST_AI_SET_A  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_11 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_B  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_10 | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_C  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_9  | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_D  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_8  | CONTEST_AI_DUMMY_22 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_E  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_7  | CONTEST_AI_DUMMY_24)
#define CONTEST_AI_SET_F  (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_6  | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_10 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_20 | CONTEST_AI_DUMMY_23)
#define CONTEST_AI_SET_11 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_18 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_12 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_17 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_13 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_16 | CONTEST_AI_DUMMY_22)
#define CONTEST_AI_SET_14 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_15 | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_15 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_14 | CONTEST_AI_DUMMY_22)
#define CONTEST_AI_SET_16 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_13 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_17 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_12 | CONTEST_AI_DUMMY_23 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_18 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_10 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_19 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_9  | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_1A (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_8  | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_1B (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_7  | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_1C (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_6  | CONTEST_AI_DUMMY_21)
#define CONTEST_AI_SET_1D (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_20 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_1E (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_15 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_1F (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_14 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_20 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_12 | CONTEST_AI_DUMMY_25)
#define CONTEST_AI_SET_21 (CONTEST_AI_COMMON | CONTEST_AI_DUMMY_7  | CONTEST_AI_DUMMY_25)

// All AI contestants have the same trainer ID
#define CONTEST_AI_TRAINER_ID 0xFFFF

#define CONTEST_OPPONENT_NICKNAME_JIMMY          LANGUAGE_STRING("POOCHY", "PUPUCE", "POOCHY", "POOCHY", "FIFFI")
#define CONTEST_OPPONENT_OTNAME_JIMMY            LANGUAGE_STRING("JIMMY", "OLIVE", "JIMMY", "JULIÁN", "JIMMY")
#define CONTEST_OPPONENT_NICKNAME_EDITH          LANGUAGE_STRING("ZIGOON", "ZIGOU", "ZIGOON", "ZIGOON", "ZIGGY")
#define CONTEST_OPPONENT_OTNAME_EDITH            LANGUAGE_STRING("EDITH", "EDITH", "AMBRA", "JUDITH", "KLARA")
#define CONTEST_OPPONENT_NICKNAME_EVAN           LANGUAGE_STRING("DUSTER", "PINOX", "DUSTER", "DUSTER", "DOXU")
#define CONTEST_OPPONENT_OTNAME_EVAN             LANGUAGE_STRING("EVAN", "HUGUES", "IVANO", "ELVIO", "KARLO")
#define CONTEST_OPPONENT_NICKNAME_KELSEY         LANGUAGE_STRING("DOTS", "NIPIOT", "DOTS", "DOTS", "SAMINI")
#define CONTEST_OPPONENT_OTNAME_KELSEY           LANGUAGE_STRING("KELSEY", "JOHANN", "CAROLA", "KIKA", "TRUDI")
#define CONTEST_OPPONENT_NICKNAME_MADISON        LANGUAGE_STRING("TATAY", "NINI", "TATAY", "TATAY", "SCHWALBI")
#define CONTEST_OPPONENT_OTNAME_MADISON          LANGUAGE_STRING("MADISON", "ANNE", "LILLY", "MARISOL", "HELENA")
#define CONTEST_OPPONENT_NICKNAME_RAYMOND        LANGUAGE_STRING("NINDA", "GRINJA", "NINDA", "NINDA", "CADINJA")
#define CONTEST_OPPONENT_OTNAME_RAYMOND          LANGUAGE_STRING("RAYMOND", "SEB", "RAYMOND", "RAMÓN", "WILLI")
#define CONTEST_OPPONENT_NICKNAME_GRANT          LANGUAGE_STRING("SMISH", "BOUBOU", "SMISH", "SMISH", "KNILZLI")
#define CONTEST_OPPONENT_OTNAME_GRANT            LANGUAGE_STRING("GRANT", "QUENTIN", "GIGIO", "GERMÁN", "HARTMUT")
#define CONTEST_OPPONENT_NICKNAME_PAIGE          LANGUAGE_STRING("GULWEE", "GOELLE", "GULWEE", "GULWEE", "WINGI")
#define CONTEST_OPPONENT_OTNAME_PAIGE            LANGUAGE_STRING("PAIGE", "CHANCE", "LORENA", "PAZ", "CLAUDIA")
#define CONTEST_OPPONENT_NICKNAME_ALEC           LANGUAGE_STRING("SLOKTH", "PATROVIT", "SLOKTH", "SLOKTH", "BLUMPI")
#define CONTEST_OPPONENT_OTNAME_ALEC             LANGUAGE_STRING("ALEC", "STEF", "EZIO", "ÁLEX", "ALEC")
#define CONTEST_OPPONENT_NICKNAME_SYDNEY         LANGUAGE_STRING("WHIRIS", "CHUTI", "WHIRIS", "WHIRIS", "FLURMI")
#define CONTEST_OPPONENT_OTNAME_SYDNEY           LANGUAGE_STRING("SYDNEY", "JEREMY", "LUANA", "SONIA", "SILKE")
#define CONTEST_OPPONENT_NICKNAME_MORRIS         LANGUAGE_STRING("MAHITA", "MAHITA", "MAHITA", "MAHITA", "MAHITA")
#define CONTEST_OPPONENT_OTNAME_MORRIS           LANGUAGE_STRING("MORRIS", "DANIEL", "SABINO", "MAURI", "PEER")
#define CONTEST_OPPONENT_NICKNAME_MARIAH         LANGUAGE_STRING("RONAR", "GALI", "RONAR", "RONAR", "STOLLI")
#define CONTEST_OPPONENT_OTNAME_MARIAH           LANGUAGE_STRING("MARIAH", "MARION", "LIALA", "MARÍA", "MARIA")
#define CONTEST_OPPONENT_NICKNAME_RUSSELL        LANGUAGE_STRING("ZUTZU", "NOSFI", "ZUTZU", "ZUTZU", "BLUTBAT")
#define CONTEST_OPPONENT_OTNAME_RUSSELL          LANGUAGE_STRING("RUSSELL", "DENIS", "GIULIO", "ROSENDO", "RUDOLF")
#define CONTEST_OPPONENT_NICKNAME_MELANIE        LANGUAGE_STRING("GULIN", "SLURP", "GULIN", "GULIN", "SCHLUPPI")
#define CONTEST_OPPONENT_OTNAME_MELANIE          LANGUAGE_STRING("MELANIE", "JOANNE", "MELANIE", "MELANIA", "MELANIE")
#define CONTEST_OPPONENT_NICKNAME_CHANCE         LANGUAGE_STRING("RIKELEC", "DYNI", "RIKELEC", "RIKELEC", "FRIZZZEL")
#define CONTEST_OPPONENT_OTNAME_CHANCE           LANGUAGE_STRING("CHANCE", "CHANTAL", "BIAGIO", "ISIDRO", "BERTRAM")
#define CONTEST_OPPONENT_NICKNAME_KARINA         LANGUAGE_STRING("RELIA", "RELIA", "RELIA", "RELIA", "ROSALI")
#define CONTEST_OPPONENT_OTNAME_KARINA           LANGUAGE_STRING("KARINA", "LYDIA", "BRUNA", "CARINA", "KARINA")
#define CONTEST_OPPONENT_NICKNAME_BOBBY          LANGUAGE_STRING("DUODO", "DUODO", "DUODO", "DUODO", "DOLDI")
#define CONTEST_OPPONENT_OTNAME_BOBBY            LANGUAGE_STRING("BOBBY", "NICO", "BOBBY", "BRAULIO", "BOBBY")
#define CONTEST_OPPONENT_NICKNAME_CLAIRE         LANGUAGE_STRING("PINCHIN", "KRAKY", "PINCHIN", "PINCHIN", "KNACKI")
#define CONTEST_OPPONENT_OTNAME_CLAIRE           LANGUAGE_STRING("CLAIRE", "FRANCE", "CLARA", "INGRID", "JUDITH")
#define CONTEST_OPPONENT_NICKNAME_WILLIE         LANGUAGE_STRING("NACAC", "NACAC", "NACAC", "NACAC", "KOTUS")
#define CONTEST_OPPONENT_OTNAME_WILLIE           LANGUAGE_STRING("WILLIE", "YANNICK", "WILLY", "GUILLE", "HELMUT")
#define CONTEST_OPPONENT_NICKNAME_CASSIDY        LANGUAGE_STRING("SHRAND", "BLETTE", "SHRAND", "SHRAND", "SADAN")
#define CONTEST_OPPONENT_OTNAME_CASSIDY          LANGUAGE_STRING("CASSIDY", "RAISSA", "CLOE", "CASILDA", "BRITTA")
#define CONTEST_OPPONENT_NICKNAME_MORGAN         LANGUAGE_STRING("TOYBAL", "BALBU", "TOYBAL", "TOYBAL", "PUPPIBAL")
#define CONTEST_OPPONENT_OTNAME_MORGAN           LANGUAGE_STRING("MORGAN", "DIMITRI", "DAVIDE", "MARGA", "TORBEN")
#define CONTEST_OPPONENT_NICKNAME_SUMMER         LANGUAGE_STRING("LENUM", "MALLO", "LENUM", "LENUM", "CLAMAUK")
#define CONTEST_OPPONENT_OTNAME_SUMMER           LANGUAGE_STRING("SUMMER", "OLGA", "DIANA", "SABINA", "BIANKA")
#define CONTEST_OPPONENT_NICKNAME_MILES          LANGUAGE_STRING("SPININ", "SPININ", "SPININ", "SPININ", "SPIRRWIRR")
#define CONTEST_OPPONENT_OTNAME_MILES            LANGUAGE_STRING("MILES", "XAVIER", "MARK", "MARIO", "ALEX")
#define CONTEST_OPPONENT_NICKNAME_AUDREY         LANGUAGE_STRING("SWABY", "VEGA", "SWABY", "SWABY", "BLUPPF")
#define CONTEST_OPPONENT_OTNAME_AUDREY           LANGUAGE_STRING("AUDREY", "AUDREY", "AZZURRA", "AURORA", "SABINE")
#define CONTEST_OPPONENT_NICKNAME_AVERY          LANGUAGE_STRING("NOONE", "PYTHA", "NOONE", "NOONE", "DAKSIRAD")
#define CONTEST_OPPONENT_OTNAME_AVERY            LANGUAGE_STRING("AVERY", "GREG", "FABIO", "ÁLVARO", "AUGUST")
#define CONTEST_OPPONENT_NICKNAME_ARIANA         LANGUAGE_STRING("KECON", "CAMY", "KECON", "KECON", "KECLI")
#define CONTEST_OPPONENT_OTNAME_ARIANA           LANGUAGE_STRING("ARIANA", "ARIANE", "TAMY", "ADRIANA", "ARIANA")
#define CONTEST_OPPONENT_NICKNAME_ASHTON         LANGUAGE_STRING("GOLDEN", "RENA", "GOLDEN", "GOLDEN", "GOLDINCHEN")
#define CONTEST_OPPONENT_OTNAME_ASHTON           LANGUAGE_STRING("ASHTON", "HUBERT", "ENZO", "AUGUSTO", "TONI")
#define CONTEST_OPPONENT_NICKNAME_SANDRA         LANGUAGE_STRING("BOBOACH", "BOBACHE", "BOBOACH", "BOBOACH", "SCHMERBSE")
#define CONTEST_OPPONENT_OTNAME_SANDRA           LANGUAGE_STRING("SANDRA", "SANDRA", "SANDRA", "SANDRA", "SUSI")
#define CONTEST_OPPONENT_NICKNAME_CARSON         LANGUAGE_STRING("CORPY", "CORPY", "CORPY", "CORPY", "KREBSILI")
#define CONTEST_OPPONENT_OTNAME_CARSON           LANGUAGE_STRING("CARSON", "CARSON", "PIERRE", "CIRILO", "CLEMENS")
#define CONTEST_OPPONENT_NICKNAME_KATRINA        LANGUAGE_STRING("TADO", "PTIPIO", "TADO", "TADO", "URLOTZO")
#define CONTEST_OPPONENT_OTNAME_KATRINA          LANGUAGE_STRING("KATRINA", "GWEN", "KATRINA", "LINA", "KATRIN")
#define CONTEST_OPPONENT_NICKNAME_RONNIE         LANGUAGE_STRING("LAIRN", "GAN", "LAIRN", "LAIRN", "STROLLAK")
#define CONTEST_OPPONENT_OTNAME_RONNIE           LANGUAGE_STRING("RONNIE", "ETIENNE", "RONNIE", "ROQUE", "ACHIM")
#define CONTEST_OPPONENT_NICKNAME_CLAUDIA        LANGUAGE_STRING("NUZLE", "PALPIF", "NUZLE", "NUZLE", "BLASNI")
#define CONTEST_OPPONENT_OTNAME_CLAUDIA          LANGUAGE_STRING("CLAUDIA", "CLAUDIA", "DENISE", "CLAUDIA", "GABI")
#define CONTEST_OPPONENT_NICKNAME_ELIAS          LANGUAGE_STRING("NINAS", "NINAS", "NINAS", "NINAS", "ASKINJA")
#define CONTEST_OPPONENT_OTNAME_ELIAS            LANGUAGE_STRING("ELIAS", "GONTRAN", "ELIAS", "ELÍAS", "ROLF")
#define CONTEST_OPPONENT_NICKNAME_JADE           LANGUAGE_STRING("WELOW", "HELEDEL", "WELOW", "WELOW", "SCHWALLO")
#define CONTEST_OPPONENT_OTNAME_JADE             LANGUAGE_STRING("JADE", "ZADIA", "GIADA", "JULIO", "ELSE")
#define CONTEST_OPPONENT_NICKNAME_FRANCIS        LANGUAGE_STRING("YENA", "YENA", "YENA", "YENA", "JÄNAGI")
#define CONTEST_OPPONENT_OTNAME_FRANCIS          LANGUAGE_STRING("FRANCIS", "FRANCIS", "FRANCIS", "FRAN", "FRANK")
#define CONTEST_OPPONENT_NICKNAME_ALISHA         LANGUAGE_STRING("TIFLY", "CARMA", "TIFLY", "TIFLY", "PAPINILLI")
#define CONTEST_OPPONENT_OTNAME_ALISHA           LANGUAGE_STRING("ALISHA", "YVANA", "ALISHA", "ÁNGELA", "ANNA")
#define CONTEST_OPPONENT_NICKNAME_SAUL           LANGUAGE_STRING("KINGSEA", "ROIPI", "KINGSEA", "KINGSEA", "KINGOLA")
#define CONTEST_OPPONENT_OTNAME_SAUL             LANGUAGE_STRING("SAUL", "ENZO", "SAUL", "SALVA", "KONRAD")
#define CONTEST_OPPONENT_NICKNAME_FELICIA        LANGUAGE_STRING("ERUPAM", "ERUPAM", "ERUPAM", "ERUPAM", "ERUPTAM")
#define CONTEST_OPPONENT_OTNAME_FELICIA          LANGUAGE_STRING("FELICIA", "NOLWENN", "LIZIA", "FELICIA", "LUISE")
#define CONTEST_OPPONENT_NICKNAME_EMILIO         LANGUAGE_STRING("CHOPAM", "CHOPAM", "CHOPAM", "CHOPAM", "OLLOMA")
#define CONTEST_OPPONENT_OTNAME_EMILIO           LANGUAGE_STRING("EMILIO", "ARNAUD", "PACO", "EMILIO", "MICHAEL")
#define CONTEST_OPPONENT_NICKNAME_KARLA          LANGUAGE_STRING("LOMBE", "LOMBE", "LOMBE", "LOMBE", "OMBRE")
#define CONTEST_OPPONENT_OTNAME_KARLA            LANGUAGE_STRING("KARLA", "CARLA", "CARLA", "CARLA", "ANIKA")
#define CONTEST_OPPONENT_NICKNAME_DARRYL         LANGUAGE_STRING("VIPES", "VIPES", "VIPES", "VIPES", "PITISVI")
#define CONTEST_OPPONENT_OTNAME_DARRYL           LANGUAGE_STRING("DARRYL", "NORBERT", "RAUL", "DÁMASO", "DETLEF")
#define CONTEST_OPPONENT_NICKNAME_SELENA         LANGUAGE_STRING("MERAIL", "MERAIL", "MERAIL", "MERAIL", "WAILA")
#define CONTEST_OPPONENT_OTNAME_SELENA           LANGUAGE_STRING("SELENA", "SELENE", "SELENA", "SERENA", "XENIA")
#define CONTEST_OPPONENT_NICKNAME_NOEL           LANGUAGE_STRING("KARPAG", "KARPAG", "KARPAG", "KARPAG", "KARDORPA")
#define CONTEST_OPPONENT_OTNAME_NOEL             LANGUAGE_STRING("NOEL", "NOEL", "NOEL", "NOELIA", "FLORIAN")
#define CONTEST_OPPONENT_NICKNAME_LACEY          LANGUAGE_STRING("LUNONE", "KARTIE", "LUNONE", "LUNONE", "LUNA")
#define CONTEST_OPPONENT_OTNAME_LACEY            LANGUAGE_STRING("LACEY", "LAURIE", "LACEY", "LUZ", "DIANA")
#define CONTEST_OPPONENT_NICKNAME_CORBIN         LANGUAGE_STRING("PELIPE", "PELIPE", "PELIPE", "PELIPE", "PEPE")
#define CONTEST_OPPONENT_OTNAME_CORBIN           LANGUAGE_STRING("CORBIN", "BRAHIM", "ELIO", "COCO", "LUTZ")
#define CONTEST_OPPONENT_NICKNAME_JUSTINA        LANGUAGE_STRING("RADOS", "LELIV", "RADOS", "RADOS", "GARADI")
#define CONTEST_OPPONENT_OTNAME_JUSTINA          LANGUAGE_STRING("JUSTINA", "JUSTINE", "JUSTINA", "JUSTA", "JASMIN")
#define CONTEST_OPPONENT_NICKNAME_RALPH          LANGUAGE_STRING("LOUDERD", "BOUMBY", "LOUDERD", "LOUDERD", "KRAKEEL")
#define CONTEST_OPPONENT_OTNAME_RALPH            LANGUAGE_STRING("RALPH", "RAPH", "RALPH", "RAFA", "GERT")
#define CONTEST_OPPONENT_NICKNAME_ROSA           LANGUAGE_STRING("CATTED", "CATTID", "CATTED", "CATTED", "ENEKOTO")
#define CONTEST_OPPONENT_OTNAME_ROSA             LANGUAGE_STRING("ROSA", "LOANA", "ROSALIA", "ROCÍO", "ROSA")
#define CONTEST_OPPONENT_NICKNAME_KEATON         LANGUAGE_STRING("SLING", "YAPAFEU", "SLING", "SLING", "ASSIMAX")
#define CONTEST_OPPONENT_OTNAME_KEATON           LANGUAGE_STRING("KEATON", "KARIM", "KEATON", "COSME", "KURT")
#define CONTEST_OPPONENT_NICKNAME_MAYRA          LANGUAGE_STRING("TARIA", "TARIA", "TARIA", "TARIA", "RIA")
#define CONTEST_OPPONENT_OTNAME_MAYRA            LANGUAGE_STRING("MAYRA", "AURELIE", "MARA", "MAIRA", "SONJA")
#define CONTEST_OPPONENT_NICKNAME_LAMAR          LANGUAGE_STRING("SHEDJA", "MURIKEN", "SHEDJA", "SHEDJA", "EXUVINJA")
#define CONTEST_OPPONENT_OTNAME_LAMAR            LANGUAGE_STRING("LAMAR", "NACER", "FIORE", "LUCIO", "SÖNKE")
#define CONTEST_OPPONENT_NICKNAME_AUBREY         LANGUAGE_STRING("PLUMILE", "RAFFI", "PLUMILE", "PLUMILE", "BLUMIEFT")
#define CONTEST_OPPONENT_OTNAME_AUBREY           LANGUAGE_STRING("AUBREY", "MAYRA", "ROBERTA", "ANÍBAL", "MAGDA")
#define CONTEST_OPPONENT_NICKNAME_NIGEL          LANGUAGE_STRING("KULLUSK", "SACDOS", "KULLUSK", "KULLUSK", "WANDELBOLD")
#define CONTEST_OPPONENT_OTNAME_NIGEL            LANGUAGE_STRING("NIGEL", "WILFRID", "NIGEL", "NACHO", "SASCHA")
#define CONTEST_OPPONENT_NICKNAME_CAMILLE        LANGUAGE_STRING("UTAN", "UTAN", "UTAN", "UTAN", "TUMANI")
#define CONTEST_OPPONENT_OTNAME_CAMILLE          LANGUAGE_STRING("CAMILLE", "CAMILLE", "CAMILLA", "CAMILA", "MILA")
#define CONTEST_OPPONENT_NICKNAME_DEON           LANGUAGE_STRING("PEDOS", "PEDOS", "PEDOS", "SHARPI", "HAITODO")
#define CONTEST_OPPONENT_OTNAME_DEON             LANGUAGE_STRING("DEON", "DEON", "LEONIO", "DAMIÁN", "KNUT")
#define CONTEST_OPPONENT_NICKNAME_JANELLE        LANGUAGE_STRING("LUVIS", "LOVY", "LUVIS", "LUVIS", "KUSSLIEB")
#define CONTEST_OPPONENT_OTNAME_JANELLE          LANGUAGE_STRING("JANELLE", "EMMA", "JANETTE", "JULIETA", "INCA")
#define CONTEST_OPPONENT_NICKNAME_HEATH          LANGUAGE_STRING("HEROSS", "HEROSS", "HEROSS", "HEROSS", "SKARAB")
#define CONTEST_OPPONENT_OTNAME_HEATH            LANGUAGE_STRING("HEATH", "HEATH", "HEATH", "IRMA", "FELIX")
#define CONTEST_OPPONENT_NICKNAME_SASHA          LANGUAGE_STRING("RODLECT", "RODLECT", "RODLECT", "RODLECT", "LEKBAL")
#define CONTEST_OPPONENT_OTNAME_SASHA            LANGUAGE_STRING("SASHA", "FABOU", "SASHA", "SANCHO", "DEBORA")
#define CONTEST_OPPONENT_NICKNAME_FRANKIE        LANGUAGE_STRING("CHUPY", "CHUPY", "CHUPY", "CHUPY", "DEIBEL")
#define CONTEST_OPPONENT_OTNAME_FRANKIE          LANGUAGE_STRING("FRANKIE", "FRANKY", "VICTOR", "FREDA", "BORIS")
#define CONTEST_OPPONENT_NICKNAME_HELEN          LANGUAGE_STRING("WOBET", "TOCTOC", "WOBET", "WOBET", "WOHINGENAU")
#define CONTEST_OPPONENT_OTNAME_HELEN            LANGUAGE_STRING("HELEN", "ELSA", "HELEN", "ELENA", "DELIA")

const struct ContestPokemon gContestOpponents[] =
{
    [CONTEST_OPPONENT_JIMMY] = {
        .species = SPECIES_POOCHYENA,
        .nickname = CONTEST_OPPONENT_NICKNAME_JIMMY,
        .trainerName = CONTEST_OPPONENT_OTNAME_JIMMY,
        .trainerGfxId = OBJ_EVENT_GFX_BOY_1,
        .aiFlags = CONTEST_AI_SET_1,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_ROAR,
            MOVE_BITE,
            MOVE_TAKE_DOWN,
            MOVE_HOWL
        },
        .cool = 10,
        .beauty = 4,
        .cute = 10,
        .smart = 3,
        .tough = 4,
        .sheen = 50,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_EDITH] = {
        .species = SPECIES_ZIGZAGOON,
        .nickname = CONTEST_OPPONENT_NICKNAME_EDITH,
        .trainerName = CONTEST_OPPONENT_OTNAME_EDITH,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_1,
        .aiFlags = CONTEST_AI_SET_2,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_REST,
            MOVE_TAIL_WHIP,
            MOVE_TACKLE,
            MOVE_COVET
        },
        .cool = 10,
        .beauty = 10,
        .cute = 6,
        .smart = 1,
        .tough = 2,
        .sheen = 60,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_EVAN] = {
        .species = SPECIES_DUSTOX,
        .nickname = CONTEST_OPPONENT_NICKNAME_EVAN,
        .trainerName = CONTEST_OPPONENT_OTNAME_EVAN,
        .trainerGfxId = OBJ_EVENT_GFX_LITTLE_BOY,
        .aiFlags = CONTEST_AI_SET_3,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SILVER_WIND,
            MOVE_MOONLIGHT,
            MOVE_LIGHT_SCREEN,
            MOVE_GUST
        },
        .cool = 2,
        .beauty = 10,
        .cute = 10,
        .smart = 12,
        .tough = 4,
        .sheen = 70,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_KELSEY] = {
        .species = SPECIES_SEEDOT,
        .nickname = CONTEST_OPPONENT_NICKNAME_KELSEY,
        .trainerName = CONTEST_OPPONENT_OTNAME_KELSEY,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_1,
        .aiFlags = CONTEST_AI_SET_4,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_BIDE,
            MOVE_SYNTHESIS,
            MOVE_BULLET_SEED,
            MOVE_GROWTH
        },
        .cool = 3,
        .beauty = 3,
        .cute = 5,
        .smart = 2,
        .tough = 7,
        .sheen = 80,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MADISON] = {
        .species = SPECIES_TAILLOW,
        .nickname = CONTEST_OPPONENT_NICKNAME_MADISON,
        .trainerName = CONTEST_OPPONENT_OTNAME_MADISON,
        .trainerGfxId = OBJ_EVENT_GFX_POKEFAN_F,
        .aiFlags = CONTEST_AI_SET_5,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_WING_ATTACK,
            MOVE_AGILITY,
            MOVE_AERIAL_ACE,
            MOVE_GROWL
        },
        .cool = 1,
        .beauty = 3,
        .cute = 3,
        .smart = 5,
        .tough = 4,
        .sheen = 90,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_RAYMOND] = {
        .species = SPECIES_NINCADA,
        .nickname = CONTEST_OPPONENT_NICKNAME_RAYMOND,
        .trainerName = CONTEST_OPPONENT_OTNAME_RAYMOND,
        .trainerGfxId = OBJ_EVENT_GFX_BLACK_BELT,
        .aiFlags = CONTEST_AI_SET_6,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_LEECH_LIFE,
            MOVE_FALSE_SWIPE,
            MOVE_FURY_SWIPES,
            MOVE_MIND_READER
        },
        .cool = 5,
        .beauty = 2,
        .cute = 10,
        .smart = 7,
        .tough = 8,
        .sheen = 100,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_GRANT] = {
        .species = SPECIES_SHROOMISH,
        .nickname = CONTEST_OPPONENT_NICKNAME_GRANT,
        .trainerName = CONTEST_OPPONENT_OTNAME_GRANT,
        .trainerGfxId = OBJ_EVENT_GFX_YOUNGSTER,
        .aiFlags = CONTEST_AI_SET_7,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_STUN_SPORE,
            MOVE_LEECH_SEED,
            MOVE_MEGA_DRAIN,
            MOVE_ATTRACT
        },
        .cool = 3,
        .beauty = 3,
        .cute = 10,
        .smart = 2,
        .tough = 2,
        .sheen = 50,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_PAIGE] = {
        .species = SPECIES_WINGULL,
        .nickname = CONTEST_OPPONENT_NICKNAME_PAIGE,
        .trainerName = CONTEST_OPPONENT_OTNAME_PAIGE,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_4,
        .aiFlags = CONTEST_AI_SET_8,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_MIST,
            MOVE_WATER_GUN,
            MOVE_GROWL,
            MOVE_PURSUIT
        },
        .cool = 3,
        .beauty = 5,
        .cute = 1,
        .smart = 10,
        .tough = 10,
        .sheen = 60,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_ALEC] = {
        .species = SPECIES_SLAKOTH,
        .nickname = CONTEST_OPPONENT_NICKNAME_ALEC,
        .trainerName = CONTEST_OPPONENT_OTNAME_ALEC,
        .trainerGfxId = OBJ_EVENT_GFX_CAMPER,
        .aiFlags = CONTEST_AI_SET_9,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_STRENGTH,
            MOVE_COUNTER,
            MOVE_YAWN,
            MOVE_ENCORE
        },
        .cool = 10,
        .beauty = 4,
        .cute = 4,
        .smart = 5,
        .tough = 18,
        .sheen = 70,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_SYDNEY] = {
        .species = SPECIES_WHISMUR,
        .nickname = CONTEST_OPPONENT_NICKNAME_SYDNEY,
        .trainerName = CONTEST_OPPONENT_OTNAME_SYDNEY,
        .trainerGfxId = OBJ_EVENT_GFX_LASS,
        .aiFlags = CONTEST_AI_SET_A,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_ASTONISH,
            MOVE_SCREECH,
            MOVE_UPROAR,
            MOVE_HYPER_VOICE
        },
        .cool = 2,
        .beauty = 2,
        .cute = 7,
        .smart = 2,
        .tough = 7,
        .sheen = 80,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MORRIS] = {
        .species = SPECIES_MAKUHITA,
        .nickname = CONTEST_OPPONENT_NICKNAME_MORRIS,
        .trainerName = CONTEST_OPPONENT_OTNAME_MORRIS,
        .trainerGfxId = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .aiFlags = CONTEST_AI_SET_B,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_SEISMIC_TOSS,
            MOVE_VITAL_THROW,
            MOVE_TACKLE,
            MOVE_REVERSAL
        },
        .cool = 9,
        .beauty = 1,
        .cute = 1,
        .smart = 8,
        .tough = 1,
        .sheen = 90,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MARIAH] = {
        .species = SPECIES_ARON,
        .nickname = CONTEST_OPPONENT_NICKNAME_MARIAH,
        .trainerName = CONTEST_OPPONENT_OTNAME_MARIAH,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_2,
        .aiFlags = CONTEST_AI_SET_C,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_METAL_CLAW,
            MOVE_IRON_DEFENSE,
            MOVE_HEADBUTT,
            MOVE_TAKE_DOWN
        },
        .cool = 5,
        .beauty = 10,
        .cute = 2,
        .smart = 10,
        .tough = 2,
        .sheen = 100,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_RUSSELL] = {
        .species = SPECIES_ZUBAT,
        .nickname = CONTEST_OPPONENT_NICKNAME_RUSSELL,
        .trainerName = CONTEST_OPPONENT_OTNAME_RUSSELL,
        .trainerGfxId = OBJ_EVENT_GFX_MAN_3,
        .aiFlags = CONTEST_AI_SET_D,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_HAZE,
            MOVE_MEAN_LOOK,
            MOVE_CONFUSE_RAY,
            MOVE_LEECH_LIFE
        },
        .cool = 4,
        .beauty = 2,
        .cute = 2,
        .smart = 2,
        .tough = 10,
        .sheen = 50,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MELANIE] = {
        .species = SPECIES_GULPIN,
        .nickname = CONTEST_OPPONENT_NICKNAME_MELANIE,
        .trainerName = CONTEST_OPPONENT_OTNAME_MELANIE,
        .trainerGfxId = OBJ_EVENT_GFX_TWIN,
        .aiFlags = CONTEST_AI_SET_E,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SLUDGE,
            MOVE_AMNESIA,
            MOVE_TOXIC,
            MOVE_YAWN
        },
        .cool = 1,
        .beauty = 10,
        .cute = 1,
        .smart = 10,
        .tough = 5,
        .sheen = 60,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CHANCE] = {
        .species = SPECIES_ELECTRIKE,
        .nickname = CONTEST_OPPONENT_NICKNAME_CHANCE,
        .trainerName = CONTEST_OPPONENT_OTNAME_CHANCE,
        .trainerGfxId = OBJ_EVENT_GFX_RICH_BOY,
        .aiFlags = CONTEST_AI_SET_F,
        .whichRank = CONTEST_RANK_NORMAL,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SPARK,
            MOVE_THUNDER_WAVE,
            MOVE_THUNDER,
            MOVE_ROAR
        },
        .cool = 20,
        .beauty = 10,
        .cute = 1,
        .smart = 1,
        .tough = 1,
        .sheen = 70,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_KARINA] = {
        .species = SPECIES_ROSELIA,
        .nickname = CONTEST_OPPONENT_NICKNAME_KARINA,
        .trainerName = CONTEST_OPPONENT_OTNAME_KARINA,
        .trainerGfxId = OBJ_EVENT_GFX_PICNICKER,
        .aiFlags = CONTEST_AI_SET_10,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_PETAL_DANCE,
            MOVE_MAGICAL_LEAF,
            MOVE_GRASS_WHISTLE,
            MOVE_INGRAIN
        },
        .cool = 50,
        .beauty = 15,
        .cute = 75,
        .smart = 10,
        .tough = 20,
        .sheen = 100,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_BOBBY] = {
        .species = SPECIES_DODUO,
        .nickname = CONTEST_OPPONENT_NICKNAME_BOBBY,
        .trainerName = CONTEST_OPPONENT_OTNAME_BOBBY,
        .trainerGfxId = OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M,
        .aiFlags = CONTEST_AI_SET_2,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_PECK,
            MOVE_FURY_ATTACK,
            MOVE_RETURN,
            MOVE_GROWL
        },
        .cool = 15,
        .beauty = 21,
        .cute = 15,
        .smart = 85,
        .tough = 35,
        .sheen = 110,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CLAIRE] = {
        .species = SPECIES_TRAPINCH,
        .nickname = CONTEST_OPPONENT_NICKNAME_CLAIRE,
        .trainerName = CONTEST_OPPONENT_OTNAME_CLAIRE,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_1,
        .aiFlags = CONTEST_AI_SET_11,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_BITE,
            MOVE_SAND_ATTACK,
            MOVE_DIG,
            MOVE_FAINT_ATTACK
        },
        .cool = 75,
        .beauty = 25,
        .cute = 25,
        .smart = 10,
        .tough = 25,
        .sheen = 120,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_WILLIE] = {
        .species = SPECIES_CACNEA,
        .nickname = CONTEST_OPPONENT_NICKNAME_WILLIE,
        .trainerName = CONTEST_OPPONENT_OTNAME_WILLIE,
        .trainerGfxId = OBJ_EVENT_GFX_LITTLE_BOY,
        .aiFlags = CONTEST_AI_SET_12,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SPIKES,
            MOVE_LEER,
            MOVE_POISON_STING,
            MOVE_SAND_ATTACK
        },
        .cool = 10,
        .beauty = 30,
        .cute = 25,
        .smart = 65,
        .tough = 25,
        .sheen = 130,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CASSIDY] = {
        .species = SPECIES_SANDSHREW,
        .nickname = CONTEST_OPPONENT_NICKNAME_CASSIDY,
        .trainerName = CONTEST_OPPONENT_OTNAME_CASSIDY,
        .trainerGfxId = OBJ_EVENT_GFX_POKEFAN_F,
        .aiFlags = CONTEST_AI_SET_13,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_SLASH,
            MOVE_DEFENSE_CURL,
            MOVE_SWIFT,
            MOVE_FURY_SWIPES
        },
        .cool = 30,
        .beauty = 90,
        .cute = 30,
        .smart = 10,
        .tough = 100,
        .sheen = 140,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MORGAN] = {
        .species = SPECIES_BALTOY,
        .nickname = CONTEST_OPPONENT_NICKNAME_MORGAN,
        .trainerName = CONTEST_OPPONENT_OTNAME_MORGAN,
        .trainerGfxId = OBJ_EVENT_GFX_BLACK_BELT,
        .aiFlags = CONTEST_AI_SET_14,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SELF_DESTRUCT,
            MOVE_ROCK_TOMB,
            MOVE_PSYBEAM,
            MOVE_CONFUSION
        },
        .cool = 50,
        .beauty = 40,
        .cute = 10,
        .smart = 35,
        .tough = 35,
        .sheen = 150,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_SUMMER] = {
        .species = SPECIES_NUMEL,
        .nickname = CONTEST_OPPONENT_NICKNAME_SUMMER,
        .trainerName = CONTEST_OPPONENT_OTNAME_SUMMER,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_4,
        .aiFlags = CONTEST_AI_SET_15,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_MAGNITUDE,
            MOVE_EARTHQUAKE,
            MOVE_SUNNY_DAY,
            MOVE_FLAMETHROWER
        },
        .cool = 40,
        .beauty = 5,
        .cute = 40,
        .smart = 40,
        .tough = 40,
        .sheen = 100,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MILES] = {
        .species = SPECIES_SPINDA,
        .nickname = CONTEST_OPPONENT_NICKNAME_MILES,
        .trainerName = CONTEST_OPPONENT_OTNAME_MILES,
        .trainerGfxId = OBJ_EVENT_GFX_CAMPER,
        .aiFlags = CONTEST_AI_SET_16,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_TEETER_DANCE,
            MOVE_PSYCH_UP,
            MOVE_HYPNOSIS,
            MOVE_UPROAR
        },
        .cool = 25,
        .beauty = 75,
        .cute = 25,
        .smart = 10,
        .tough = 25,
        .sheen = 110,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_AUDREY] = {
        .species = SPECIES_SWABLU,
        .nickname = CONTEST_OPPONENT_NICKNAME_AUDREY,
        .trainerName = CONTEST_OPPONENT_OTNAME_AUDREY,
        .trainerGfxId = OBJ_EVENT_GFX_LASS,
        .aiFlags = CONTEST_AI_SET_17,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_MIRROR_MOVE,
            MOVE_PERISH_SONG,
            MOVE_SAFEGUARD,
            MOVE_MIST
        },
        .cool = 30,
        .beauty = 30,
        .cute = 40,
        .smart = 30,
        .tough = 25,
        .sheen = 120,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_AVERY] = {
        .species = SPECIES_LINOONE,
        .nickname = CONTEST_OPPONENT_NICKNAME_AVERY,
        .trainerName = CONTEST_OPPONENT_OTNAME_AVERY,
        .trainerGfxId = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .aiFlags = CONTEST_AI_SET_A,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_GROWL,
            MOVE_COVET,
            MOVE_SAND_ATTACK,
            MOVE_REST
        },
        .cool = 40,
        .beauty = 40,
        .cute = 30,
        .smart = 10,
        .tough = 30,
        .sheen = 130,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_ARIANA] = {
        .species = SPECIES_KECLEON,
        .nickname = CONTEST_OPPONENT_NICKNAME_ARIANA,
        .trainerName = CONTEST_OPPONENT_OTNAME_ARIANA,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_2,
        .aiFlags = CONTEST_AI_SET_18,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_THIEF,
            MOVE_SCREECH,
            MOVE_ANCIENT_POWER,
            MOVE_BIND
        },
        .cool = 10,
        .beauty = 10,
        .cute = 40,
        .smart = 75,
        .tough = 35,
        .sheen = 140,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_ASHTON] = {
        .species = SPECIES_GOLDEEN,
        .nickname = CONTEST_OPPONENT_NICKNAME_ASHTON,
        .trainerName = CONTEST_OPPONENT_OTNAME_ASHTON,
        .trainerGfxId = OBJ_EVENT_GFX_MAN_3,
        .aiFlags = CONTEST_AI_SET_19,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_HORN_ATTACK,
            MOVE_FURY_ATTACK,
            MOVE_HORN_DRILL,
            MOVE_TAIL_WHIP
        },
        .cool = 70,
        .beauty = 30,
        .cute = 5,
        .smart = 30,
        .tough = 25,
        .sheen = 150,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_SANDRA] = {
        .species = SPECIES_BARBOACH,
        .nickname = CONTEST_OPPONENT_NICKNAME_SANDRA,
        .trainerName = CONTEST_OPPONENT_OTNAME_SANDRA,
        .trainerGfxId = OBJ_EVENT_GFX_TWIN,
        .aiFlags = CONTEST_AI_SET_1A,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_MUD_SPORT,
            MOVE_WATER_SPORT,
            MOVE_EARTHQUAKE,
            MOVE_FUTURE_SIGHT
        },
        .cool = 45,
        .beauty = 45,
        .cute = 60,
        .smart = 25,
        .tough = 15,
        .sheen = 100,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CARSON] = {
        .species = SPECIES_SKARMORY,
        .nickname = CONTEST_OPPONENT_NICKNAME_CARSON,
        .trainerName = CONTEST_OPPONENT_OTNAME_CARSON,
        .trainerGfxId = OBJ_EVENT_GFX_YOUNGSTER,
        .aiFlags = CONTEST_AI_SET_1B,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_SWIFT,
            MOVE_DOUBLE_TEAM,
            MOVE_AGILITY,
            MOVE_CUT
        },
        .cool = 40,
        .beauty = 30,
        .cute = 25,
        .smart = 60,
        .tough = 20,
        .sheen = 110,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_KATRINA] = {
        .species = SPECIES_LOTAD,
        .nickname = CONTEST_OPPONENT_NICKNAME_KATRINA,
        .trainerName = CONTEST_OPPONENT_OTNAME_KATRINA,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_1,
        .aiFlags = CONTEST_AI_SET_1C,
        .whichRank = CONTEST_RANK_SUPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_ASTONISH,
            MOVE_GROWL,
            MOVE_RAIN_DANCE,
            MOVE_WATER_PULSE
        },
        .cool = 15,
        .beauty = 15,
        .cute = 30,
        .smart = 15,
        .tough = 75,
        .sheen = 120,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_RONNIE] = {
        .species = SPECIES_LAIRON,
        .nickname = CONTEST_OPPONENT_NICKNAME_RONNIE,
        .trainerName = CONTEST_OPPONENT_OTNAME_RONNIE,
        .trainerGfxId = OBJ_EVENT_GFX_HIKER,
        .aiFlags = CONTEST_AI_SET_1D,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_METAL_SOUND,
            MOVE_METAL_CLAW,
            MOVE_HARDEN,
            MOVE_TAKE_DOWN
        },
        .cool = 30,
        .beauty = 50,
        .cute = 35,
        .smart = 100,
        .tough = 90,
        .sheen = 200,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CLAUDIA] = {
        .species = SPECIES_NUZLEAF,
        .nickname = CONTEST_OPPONENT_NICKNAME_CLAUDIA,
        .trainerName = CONTEST_OPPONENT_OTNAME_CLAUDIA,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_1,
        .aiFlags = CONTEST_AI_SET_2,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_GROWTH,
            MOVE_RAZOR_WIND,
            MOVE_EXPLOSION,
            MOVE_EXTRASENSORY
        },
        .cool = 75,
        .beauty = 75,
        .cute = 65,
        .smart = 35,
        .tough = 70,
        .sheen = 210,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_ELIAS] = {
        .species = SPECIES_NINJASK,
        .nickname = CONTEST_OPPONENT_NICKNAME_ELIAS,
        .trainerName = CONTEST_OPPONENT_OTNAME_ELIAS,
        .trainerGfxId = OBJ_EVENT_GFX_LITTLE_BOY,
        .aiFlags = CONTEST_AI_SET_11,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_SCREECH,
            MOVE_FURY_SWIPES,
            MOVE_SAND_ATTACK,
            MOVE_BATON_PASS
        },
        .cool = 30,
        .beauty = 50,
        .cute = 95,
        .smart = 70,
        .tough = 70,
        .sheen = 220,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_JADE] = {
        .species = SPECIES_SWELLOW,
        .nickname = CONTEST_OPPONENT_NICKNAME_JADE,
        .trainerName = CONTEST_OPPONENT_OTNAME_JADE,
        .trainerGfxId = OBJ_EVENT_GFX_POKEFAN_F,
        .aiFlags = CONTEST_AI_SET_12,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_AGILITY,
            MOVE_AERIAL_ACE,
            MOVE_WING_ATTACK,
            MOVE_FLY
        },
        .cool = 65,
        .beauty = 85,
        .cute = 35,
        .smart = 75,
        .tough = 40,
        .sheen = 230,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_FRANCIS] = {
        .species = SPECIES_MIGHTYENA,
        .nickname = CONTEST_OPPONENT_NICKNAME_FRANCIS,
        .trainerName = CONTEST_OPPONENT_OTNAME_FRANCIS,
        .trainerGfxId = OBJ_EVENT_GFX_BLACK_BELT,
        .aiFlags = CONTEST_AI_SET_5,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_TAUNT,
            MOVE_THIEF,
            MOVE_ODOR_SLEUTH,
            MOVE_TAKE_DOWN
        },
        .cool = 40,
        .beauty = 80,
        .cute = 35,
        .smart = 70,
        .tough = 70,
        .sheen = 240,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_ALISHA] = {
        .species = SPECIES_BEAUTIFLY,
        .nickname = CONTEST_OPPONENT_NICKNAME_ALISHA,
        .trainerName = CONTEST_OPPONENT_OTNAME_ALISHA,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_4,
        .aiFlags = CONTEST_AI_SET_1E,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_MORNING_SUN,
            MOVE_SILVER_WIND,
            MOVE_STUN_SPORE,
            MOVE_SECRET_POWER
        },
        .cool = 40,
        .beauty = 70,
        .cute = 25,
        .smart = 80,
        .tough = 100,
        .sheen = 250,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_SAUL] = {
        .species = SPECIES_SEAKING,
        .nickname = CONTEST_OPPONENT_NICKNAME_SAUL,
        .trainerName = CONTEST_OPPONENT_OTNAME_SAUL,
        .trainerGfxId = OBJ_EVENT_GFX_CAMPER,
        .aiFlags = CONTEST_AI_SET_1F,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_FLAIL,
            MOVE_SUPERSONIC,
            MOVE_HORN_ATTACK,
            MOVE_FURY_ATTACK
        },
        .cool = 80,
        .beauty = 60,
        .cute = 30,
        .smart = 70,
        .tough = 90,
        .sheen = 200,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_FELICIA] = {
        .species = SPECIES_CAMERUPT,
        .nickname = CONTEST_OPPONENT_NICKNAME_FELICIA,
        .trainerName = CONTEST_OPPONENT_OTNAME_FELICIA,
        .trainerGfxId = OBJ_EVENT_GFX_LASS,
        .aiFlags = CONTEST_AI_SET_16,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_EARTHQUAKE,
            MOVE_FISSURE,
            MOVE_OVERHEAT,
            MOVE_HYPER_BEAM
        },
        .cool = 100,
        .beauty = 80,
        .cute = 20,
        .smart = 50,
        .tough = 65,
        .sheen = 210,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_EMILIO] = {
        .species = SPECIES_MACHOP,
        .nickname = CONTEST_OPPONENT_NICKNAME_EMILIO,
        .trainerName = CONTEST_OPPONENT_OTNAME_EMILIO,
        .trainerGfxId = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .aiFlags = CONTEST_AI_SET_20,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_SEISMIC_TOSS,
            MOVE_FOCUS_ENERGY,
            MOVE_KARATE_CHOP,
            MOVE_SCARY_FACE
        },
        .cool = 70,
        .beauty = 85,
        .cute = 25,
        .smart = 60,
        .tough = 50,
        .sheen = 220,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_KARLA] = {
        .species = SPECIES_LOMBRE,
        .nickname = CONTEST_OPPONENT_NICKNAME_KARLA,
        .trainerName = CONTEST_OPPONENT_OTNAME_KARLA,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_2,
        .aiFlags = CONTEST_AI_SET_A,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_ATTRACT,
            MOVE_FLASH,
            MOVE_UPROAR,
            MOVE_GROWL
        },
        .cool = 40,
        .beauty = 60,
        .cute = 90,
        .smart = 45,
        .tough = 70,
        .sheen = 230,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_DARRYL] = {
        .species = SPECIES_SEVIPER,
        .nickname = CONTEST_OPPONENT_NICKNAME_DARRYL,
        .trainerName = CONTEST_OPPONENT_OTNAME_DARRYL,
        .trainerGfxId = OBJ_EVENT_GFX_MAN_3,
        .aiFlags = CONTEST_AI_SET_18,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_POISON_FANG,
            MOVE_GLARE,
            MOVE_WRAP,
            MOVE_SCREECH
        },
        .cool = 35,
        .beauty = 50,
        .cute = 90,
        .smart = 40,
        .tough = 100,
        .sheen = 240,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_SELENA] = {
        .species = SPECIES_WAILMER,
        .nickname = CONTEST_OPPONENT_NICKNAME_SELENA,
        .trainerName = CONTEST_OPPONENT_OTNAME_SELENA,
        .trainerGfxId = OBJ_EVENT_GFX_EXPERT_F,
        .aiFlags = CONTEST_AI_SET_19,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_WATER_PULSE,
            MOVE_REST,
            MOVE_WATER_SPOUT,
            MOVE_SPLASH
        },
        .cool = 30,
        .beauty = 100,
        .cute = 100,
        .smart = 50,
        .tough = 30,
        .sheen = 250,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_NOEL] = {
        .species = SPECIES_MAGIKARP,
        .nickname = CONTEST_OPPONENT_NICKNAME_NOEL,
        .trainerName = CONTEST_OPPONENT_OTNAME_NOEL,
        .trainerGfxId = OBJ_EVENT_GFX_YOUNGSTER,
        .aiFlags = CONTEST_AI_SET_1A,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_TACKLE,
            MOVE_SPLASH,
            MOVE_FLAIL,
            MOVE_TACKLE
        },
        .cool = 30,
        .beauty = 30,
        .cute = 160,
        .smart = 50,
        .tough = 160,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_LACEY] = {
        .species = SPECIES_LUNATONE,
        .nickname = CONTEST_OPPONENT_NICKNAME_LACEY,
        .trainerName = CONTEST_OPPONENT_OTNAME_LACEY,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_1,
        .aiFlags = CONTEST_AI_SET_21,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_EXPLOSION,
            MOVE_FUTURE_SIGHT,
            MOVE_PSYCHIC,
            MOVE_CONFUSION
        },
        .cool = 50,
        .beauty = 70,
        .cute = 60,
        .smart = 70,
        .tough = 50,
        .sheen = 210,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CORBIN] = {
        .species = SPECIES_PELIPPER,
        .nickname = CONTEST_OPPONENT_NICKNAME_CORBIN,
        .trainerName = CONTEST_OPPONENT_OTNAME_CORBIN,
        .trainerGfxId = OBJ_EVENT_GFX_MANIAC,
        .aiFlags = CONTEST_AI_SET_F,
        .whichRank = CONTEST_RANK_HYPER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_MIST,
            MOVE_HAIL,
            MOVE_HYPER_BEAM,
            MOVE_WING_ATTACK
        },
        .cool = 95,
        .beauty = 80,
        .cute = 85,
        .smart = 35,
        .tough = 35,
        .sheen = 220,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_JUSTINA] = {
        .species = SPECIES_GYARADOS,
        .nickname = CONTEST_OPPONENT_NICKNAME_JUSTINA,
        .trainerName = CONTEST_OPPONENT_OTNAME_JUSTINA,
        .trainerGfxId = OBJ_EVENT_GFX_PICNICKER,
        .aiFlags = CONTEST_AI_SET_1D,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_HYPER_BEAM,
            MOVE_HYDRO_PUMP,
            MOVE_RAIN_DANCE,
            MOVE_BITE
        },
        .cool = 160,
        .beauty = 200,
        .cute = 20,
        .smart = 40,
        .tough = 160,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_RALPH] = {
        .species = SPECIES_LOUDRED,
        .nickname = CONTEST_OPPONENT_NICKNAME_RALPH,
        .trainerName = CONTEST_OPPONENT_OTNAME_RALPH,
        .trainerGfxId = OBJ_EVENT_GFX_EXPERT_M,
        .aiFlags = CONTEST_AI_SET_2,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_HYPER_VOICE,
            MOVE_STOMP,
            MOVE_ROAR,
            MOVE_HOWL
        },
        .cool = 170,
        .beauty = 50,
        .cute = 55,
        .smart = 150,
        .tough = 160,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_ROSA] = {
        .species = SPECIES_DELCATTY,
        .nickname = CONTEST_OPPONENT_NICKNAME_ROSA,
        .trainerName = CONTEST_OPPONENT_OTNAME_ROSA,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_1,
        .aiFlags = CONTEST_AI_SET_11,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_ATTRACT,
            MOVE_ASSIST,
            MOVE_FAINT_ATTACK,
            MOVE_TAIL_WHIP
        },
        .cool = 40,
        .beauty = 200,
        .cute = 150,
        .smart = 185,
        .tough = 60,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_KEATON] = {
        .species = SPECIES_SLAKING,
        .nickname = CONTEST_OPPONENT_NICKNAME_KEATON,
        .trainerName = CONTEST_OPPONENT_OTNAME_KEATON,
        .trainerGfxId = OBJ_EVENT_GFX_LITTLE_BOY,
        .aiFlags = CONTEST_AI_SET_12,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_COVET,
            MOVE_COUNTER,
            MOVE_ENCORE,
            MOVE_SLACK_OFF
        },
        .cool = 85,
        .beauty = 85,
        .cute = 170,
        .smart = 110,
        .tough = 150,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_MAYRA] = {
        .species = SPECIES_ALTARIA,
        .nickname = CONTEST_OPPONENT_NICKNAME_MAYRA,
        .trainerName = CONTEST_OPPONENT_OTNAME_MAYRA,
        .trainerGfxId = OBJ_EVENT_GFX_POKEFAN_F,
        .aiFlags = CONTEST_AI_SET_5,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_DRAGON_DANCE,
            MOVE_HYPER_BEAM,
            MOVE_PERISH_SONG,
            MOVE_SAFEGUARD
        },
        .cool = 170,
        .beauty = 150,
        .cute = 30,
        .smart = 30,
        .tough = 90,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_LAMAR] = {
        .species = SPECIES_KIRLIA,
        .nickname = CONTEST_OPPONENT_NICKNAME_LAMAR,
        .trainerName = CONTEST_OPPONENT_OTNAME_LAMAR,
        .trainerGfxId = OBJ_EVENT_GFX_RICH_BOY,
        .aiFlags = CONTEST_AI_SET_1E,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SHOCK_WAVE,
            MOVE_SHADOW_BALL,
            MOVE_SKILL_SWAP,
            MOVE_RETURN
        },
        .cool = 230,
        .beauty = 60,
        .cute = 60,
        .smart = 230,
        .tough = 80,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_AUBREY] = {
        .species = SPECIES_VILEPLUME,
        .nickname = CONTEST_OPPONENT_NICKNAME_AUBREY,
        .trainerName = CONTEST_OPPONENT_OTNAME_AUBREY,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_4,
        .aiFlags = CONTEST_AI_SET_1F,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_PETAL_DANCE,
            MOVE_SWEET_SCENT,
            MOVE_STUN_SPORE,
            MOVE_FLASH
        },
        .cool = 35,
        .beauty = 200,
        .cute = 150,
        .smart = 130,
        .tough = 40,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_NIGEL] = {
        .species = SPECIES_DUSKULL,
        .nickname = CONTEST_OPPONENT_NICKNAME_NIGEL,
        .trainerName = CONTEST_OPPONENT_OTNAME_NIGEL,
        .trainerGfxId = OBJ_EVENT_GFX_CAMPER,
        .aiFlags = CONTEST_AI_SET_16,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_DISABLE,
            MOVE_FUTURE_SIGHT,
            MOVE_NIGHT_SHADE,
            MOVE_PURSUIT
        },
        .cool = 25,
        .beauty = 35,
        .cute = 230,
        .smart = 150,
        .tough = 160,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_CAMILLE] = {
        .species = SPECIES_XATU,
        .nickname = CONTEST_OPPONENT_NICKNAME_CAMILLE,
        .trainerName = CONTEST_OPPONENT_OTNAME_CAMILLE,
        .trainerGfxId = OBJ_EVENT_GFX_LASS,
        .aiFlags = CONTEST_AI_SET_20,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_NIGHT_SHADE,
            MOVE_FUTURE_SIGHT,
            MOVE_CONFUSE_RAY,
            MOVE_PSYCHIC
        },
        .cool = 35,
        .beauty = 35,
        .cute = 150,
        .smart = 130,
        .tough = 170,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_DEON] = {
        .species = SPECIES_SHARPEDO,
        .nickname = CONTEST_OPPONENT_NICKNAME_DEON,
        .trainerName = CONTEST_OPPONENT_OTNAME_DEON,
        .trainerGfxId = OBJ_EVENT_GFX_SCHOOL_KID_M,
        .aiFlags = CONTEST_AI_SET_A,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_AGILITY,
            MOVE_SWAGGER,
            MOVE_TAUNT,
            MOVE_TAKE_DOWN
        },
        .cool = 140,
        .beauty = 70,
        .cute = 140,
        .smart = 75,
        .tough = 100,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_JANELLE] = {
        .species = SPECIES_LUVDISC,
        .nickname = CONTEST_OPPONENT_NICKNAME_JANELLE,
        .trainerName = CONTEST_OPPONENT_OTNAME_JANELLE,
        .trainerGfxId = OBJ_EVENT_GFX_GIRL_2,
        .aiFlags = CONTEST_AI_SET_18,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_SWEET_KISS,
            MOVE_ATTRACT,
            MOVE_TAKE_DOWN,
            MOVE_CHARM
        },
        .cool = 50,
        .beauty = 100,
        .cute = 220,
        .smart = 40,
        .tough = 190,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_HEATH] = {
        .species = SPECIES_HERACROSS,
        .nickname = CONTEST_OPPONENT_NICKNAME_HEATH,
        .trainerName = CONTEST_OPPONENT_OTNAME_HEATH,
        .trainerGfxId = OBJ_EVENT_GFX_MAN_3,
        .aiFlags = CONTEST_AI_SET_19,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = FALSE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_STRENGTH,
            MOVE_ENDURE,
            MOVE_REVERSAL,
            MOVE_ROCK_TOMB
        },
        .cool = 170,
        .beauty = 70,
        .cute = 110,
        .smart = 240,
        .tough = 140,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_SASHA] = {
        .species = SPECIES_ELECTRODE,
        .nickname = CONTEST_OPPONENT_NICKNAME_SASHA,
        .trainerName = CONTEST_OPPONENT_OTNAME_SASHA,
        .trainerGfxId = OBJ_EVENT_GFX_TWIN,
        .aiFlags = CONTEST_AI_SET_1A,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = FALSE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_EXPLOSION,
            MOVE_LIGHT_SCREEN,
            MOVE_SWIFT,
            MOVE_FLASH
        },
        .cool = 200,
        .beauty = 200,
        .cute = 30,
        .smart = 35,
        .tough = 50,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_FRANKIE] = {
        .species = SPECIES_PICHU,
        .nickname = CONTEST_OPPONENT_NICKNAME_FRANKIE,
        .trainerName = CONTEST_OPPONENT_OTNAME_FRANKIE,
        .trainerGfxId = OBJ_EVENT_GFX_YOUNGSTER,
        .aiFlags = CONTEST_AI_SET_21,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = FALSE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = TRUE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = FALSE,
        .moves =
        {
            MOVE_SWEET_KISS,
            MOVE_ATTRACT,
            MOVE_REST,
            MOVE_TAIL_WHIP
        },
        .cool = 25,
        .beauty = 150,
        .cute = 180,
        .smart = 115,
        .tough = 120,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
    [CONTEST_OPPONENT_HELEN] = {
        .species = SPECIES_WOBBUFFET,
        .nickname = CONTEST_OPPONENT_NICKNAME_HELEN,
        .trainerName = CONTEST_OPPONENT_OTNAME_HELEN,
        .trainerGfxId = OBJ_EVENT_GFX_WOMAN_1,
        .aiFlags = CONTEST_AI_SET_F,
        .whichRank = CONTEST_RANK_MASTER,
        .aiPool_Cool = TRUE,
        .aiPool_Beauty = TRUE,
        .aiPool_Cute = FALSE,
        .aiPool_Smart = TRUE,
        .aiPool_Tough = TRUE,
        .moves =
        {
            MOVE_COUNTER,
            MOVE_MIRROR_COAT,
            MOVE_SAFEGUARD,
            MOVE_DESTINY_BOND
        },
        .cool = 60,
        .beauty = 230,
        .cute = 50,
        .smart = 220,
        .tough = 210,
        .sheen = 255,
        .personality = 0,
        .otId = CONTEST_AI_TRAINER_ID,
    },
};
