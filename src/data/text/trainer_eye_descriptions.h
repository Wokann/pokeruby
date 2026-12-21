#if GERMAN
#include "german/trainer_eye_descriptions.h"
#elif ITALIAN
#include "italian/trainer_eye_descriptions.h"
#elif FRENCH
#include "french/trainer_eye_descriptions.h"
#elif SPANISH
#include "spanish/trainer_eye_descriptions.h"
#else // ENGLISH
static const u8 TrainerEyeDescription_AromaLady_Rose[] = _(
    "Becalm fighting emotions.$"
    "Fragrant GRASS POKéMON$"
    "Soothing aromas make the$"
    "body and mind healthy.");

static const u8 TrainerEyeDescription_RuinManiac_Dusty[] = _(
    "Overwhelm with power!$"
    "Craggy ROCK POKéMON$"
    "In search of ancient lore,$"
    "I travel the world.");

static const u8 TrainerEyeDescription_Tuber_Lola[] = _(
    "I'm going to try hard!$"
    "Good swimmer POKéMON$"
    "I wish I could swim without$"
    "using an inner tube.");

static const u8 TrainerEyeDescription_Tuber_Ricky[] = _(
    "I don't know. I'll try hard.$"
    "WATER POKéMON are buddies.$"
    "It's not like I can't swim.$"
    "I just like my inner tube.");

static const u8 TrainerEyeDescription_SisAndBro_RitaAndSam[] = _(
    "We split our duties.$"
    "We like friendly POKéMON.$"
    "We enjoy POKéMON together$"
    "as sister and brother.");

static const u8 TrainerEyeDescription_Cooltrainer_Brooke[] = _(
    "Exploit the foe's weakness.$"
    "Balance is crucial.$"
    "My goal is to become the$"
    "POKéMON CHAMPION.");

static const u8 TrainerEyeDescription_Cooltrainer_Wilton[] = _(
    "Upset the opponent.$"
    "Type doesn't matter.$"
    "I'm a top student at the$"
    "TRAINER'S SCHOOL.");

static const u8 TrainerEyeDescription_HexManiac_Valerie[] = _(
    "Slow, steady suffering$"
    "Scary to meet at night.$"
    "I see things that others$"
    "can't see...");

static const u8 TrainerEyeDescription_Lady_Cindy[] = _(
    "Anything to win.$"
    "Gorgeous type!$"
    "I have a pool specially for$"
    "my POKéMON at home.");

static const u8 TrainerEyeDescription_Beauty_Jessica[] = _(
    "I'll lead you astray.$"
    "Cute, of course.$"
    "I love the SAFARI ZONE.$"
    "I seem to end up there.");

static const u8 TrainerEyeDescription_RichBoy_Winston[] = _(
    "Strategy? Who needs it?$"
    "I spent big money on it!$"
    "I, being rich, sleep in a$"
    "custom POKéMON bed.");

static const u8 TrainerEyeDescription_PokeManiac_Steve[] = _(
    "Wrestle down with power.$"
    "Took all night to catch...$"
    "Big, burly, and buff$"
    "POKéMON are the best...");

static const u8 TrainerEyeDescription_Swimmer_Tony[] = _(
    "Ram at full speed!$"
    "Funky WATER type!$"
    "If I can't be out swimming,$"
    "I'll be pumping weights.");

static const u8 TrainerEyeDescription_BlackBelt_Nob[] = _(
    "Grand slam pummeling!$"
    "FIGHTING type$"
    "Not to brag, but I can bust$"
    "ten roof tiles!");

static const u8 TrainerEyeDescription_Guitarist_Dalton[] = _(
    "I'll electrify you!$"
    "They're ELECTRIC!$"
    "I want to make people cry$"
    "with songs from my heart.");

static const u8 TrainerEyeDescription_Kindler_Bernie[] = _(
    "Burn it all down!$"
    "Burn-inducing POKéMON$"
    "When you light a campfire,$"
    "be sure there's some water.");

static const u8 TrainerEyeDescription_Camper_Ethan[] = _(
    "Hang in and be tenacious!$"
    "I'll raise any POKéMON.$"
    "POKéMON raised in the wild$"
    "grow strong!");

static const u8 TrainerEyeDescription_OldCouple_JohnAndJay[] = _(
    "Our love lets us prevail.$"
    "We've had them for years.$"
    "Married 50 years, we've$"
    "devotedly raised POKéMON.");

static const u8 TrainerEyeDescription_BugManiac_Brandon[] = _(
    "Attack in waves!$"
    "BUG POKéMON are cool.$"
    "I go into the forest every$"
    "day to catch BUG POKéMON.");

static const u8 TrainerEyeDescription_Psychic_Cameron[] = _(
    "Daze and confuse!$"
    "Ones with weird powers.$"
    "I can see through exactly$"
    "what you're thinking!");

static const u8 TrainerEyeDescription_Psychic_Jacki[] = _(
    "Battle at full power.$"
    "POKéMON of many mysteries$"
    "When we spoke, I was really$"
    "using telepathy.");

static const u8 TrainerEyeDescription_Gentleman_Walter[] = _(
    "Calm and collected.$"
    "POKéMON of distinction$"
    "We enjoy a spot of tea$"
    "every day. It's imported.");

static const u8 TrainerEyeDescription_SchoolKid_Karen[] = _(
    "I use my head to battle.$"
    "I love any kind of POKéMON!$"
    "My daddy gives me spending$"
    "money if I ace a test.");

static const u8 TrainerEyeDescription_SchoolKid_Jerry[] = _(
    "My knowledge rules!$"
    "Any smart POKéMON!$"
    "I want to be a POKéMON$"
    "researcher in the future.");

static const u8 TrainerEyeDescription_SrAndJr_AnnaAndMeg[] = _(
    "We talk it over first.$"
    "POKéMON that we both like.$"
    "We're senior and junior$"
    "students into POKéMON!");

static const u8 TrainerEyeDescription_Pokefan_Isabel[] = _(
    "Go for it, my dears!$"
    "I have no likes or dislikes.$"
    "While out shopping for$"
    "supper, I battle too.");

static const u8 TrainerEyeDescription_Pokefan_Miguel[] = _(
    "I battle with love!$"
    "A POKéMON raised with love!$"
    "It's important to build$"
    "trust with your POKéMON.");

static const u8 TrainerEyeDescription_Expert_Timothy[] = _(
    "I see through your moves!$"
    "The essence of FIGHTING.$"
    "I'm not ready to give way$"
    "to the young yet!");

static const u8 TrainerEyeDescription_Expert_Shelby[] = _(
    "Attack while defending$"
    "The FIGHTING type$"
    "Being old, I have my own$"
    "style of battling.");

static const u8 TrainerEyeDescription_Youngster_Calvin[] = _(
    "I do what I can.$"
    "I use different types.$"
    "I'm going to keep working$"
    "until I beat a GYM LEADER.");

static const u8 TrainerEyeDescription_Fisherman_Elliot[] = _(
    "I battle patiently.$"
    "WATER POKéMON to battle!$"
    "I'm the world's only guy to$"
    "catch a huge POKéMON!");

static const u8 TrainerEyeDescription_Triathlete_Abigail[] = _(
    "Defense is crucial.$"
    "My POKéMON is solid.$"
    "I started this for dieting,$"
    "but I got right into it.");

static const u8 TrainerEyeDescription_Triathlete_Benjamin[] = _(
    "Push and push again!$"
    "The strength of STEEL$"
    "If you're sweating, get$"
    "fluids into you regularly.");

static const u8 TrainerEyeDescription_Triathlete_Isaiah[] = _(
    "Exploit the environment!$"
    "All hail the WATER type!$"
    "I won't be beaten by some$"
    "beach bum SWIMMER!");

static const u8 TrainerEyeDescription_Triathlete_Katelyn[] = _(
    "All-out offensive!$"
    "WATER POKéMON rule!$"
    "I must swim over 6 miles$"
    "every day.");

static const u8 TrainerEyeDescription_Triathlete_Maria[] = _(
    "Speed above all!$"
    "I use a speedy POKéMON.$"
    "A marathon is a challenge$"
    "against your own self.");

static const u8 TrainerEyeDescription_Triathlete_Dylan[] = _(
    "Strike before stricken!$"
    "A fast-running POKéMON!$"
    "If you ran and ran, you'd$"
    "become one with the wind.");

static const u8 TrainerEyeDescription_DragonTamer_Nicolas[] = _(
    "It's about POKéMON power!$"
    "See the power of DRAGONS!$"
    "I'll become legendary as the$"
    "strongest one day!");

static const u8 TrainerEyeDescription_BirdKeeper_Robert[] = _(
    "I'll show you my technique!$"
    "Elegantly wheeling BIRDS$"
    "My BIRD POKéMON, deliver my$"
    "love to that girl!");

static const u8 TrainerEyeDescription_NinjaBoy_Lao[] = _(
    "You'll suffer from poison!$"
    "Poisonous POKéMON$"
    "I undertake training so$"
    "that I may become a ninja.");

static const u8 TrainerEyeDescription_BattleGirl_Cyndy[] = _(
    "The first strike wins!$"
    "Speedy FIGHTING type$"
    "If my POKéMON lose,$"
    "I'll carry on the fight!");

static const u8 TrainerEyeDescription_ParasolLady_Madeline[] = _(
    "Go, go, my POKéMON!$"
    "I'll raise anything.$"
    "UV rays are your skin's$"
    "enemy. Get protected.");

static const u8 TrainerEyeDescription_Swimmer_Jenny[] = _(
    "No mercy!$"
    "Cute WATER POKéMON$"
    "I have too many fans.$"
    "I was interviewed on TV.");

static const u8 TrainerEyeDescription_Picnicker_Diana[] = _(
    "I think about this & that.$"
    "I like all POKéMON.$"
    "What lies beyond that$"
    "yonder hill?");

static const u8 TrainerEyeDescription_Twins_AmyAndLiv[] = _(
    "We battle together!$"
    "We train together!$"
    "We like the same POKéMON,$"
    "but different desserts.");

static const u8 TrainerEyeDescription_Sailor_Ernest[] = _(
    "I force things with power!$"
    "WATER and FIGHTING types$"
    "Seamen are rough spirits!$"
    "Any complaints?");

static const u8 TrainerEyeDescription_Collector_Edwin[] = _(
    "Protect POKéMON from harm.$"
    "I love rare POKéMON.$"
    "I want to collect all the$"
    "world's rare POKéMON.");

static const u8 TrainerEyeDescription_PkmnBreeder_Lydia[] = _(
    "I count on power.$"
    "POKéMON are my children.$"
    "It takes knowledge and$"
    "love to raise POKéMON.");

static const u8 TrainerEyeDescription_PkmnBreeder_Isaac[] = _(
    "Full-on attack!$"
    "Anything. I'll raise it.$"
    "I give them {POKEBLOCK}S for$"
    "going after CONTEST titles.");

static const u8 TrainerEyeDescription_PkmnRanger_Catherine[] = _(
    "I believe in my POKéMON.$"
    "I like strong POKéMON.$"
    "I'm training for rescue$"
    "work with my POKéMON.");

static const u8 TrainerEyeDescription_PkmnRanger_Jackson[] = _(
    "I attack in waves.$"
    "Different types$"
    "Those who destroy nature$"
    "must never be forgiven!");

static const u8 TrainerEyeDescription_Lass_Haley[] = _(
    "I'll show you some guts!$"
    "Cute POKéMON are my faves!$"
    "After a battle, I always$"
    "bathe with my POKéMON.");

static const u8 TrainerEyeDescription_BugCatcher_James[] = _(
    "Lightning-fast attack!$"
    "BUG POKéMON are number 1!$"
    "If you want to catch BUG$"
    "POKéMON, wake up early.");

static const u8 TrainerEyeDescription_Hiker_Trent[] = _(
    "I battle with power.$"
    "Hard-bodied POKéMON$"
    "I've been planning a month$"
    "for today's hike.");

static const u8 TrainerEyeDescription_YoungCouple_LoisAndHal[] = _(
    "Lovey-dovey strategy!$"
    "Lovey-dovey POKéMON!$"
    "We're lovey-dovey!$"
    "Forever lovey-dovey!");

static const u8 TrainerEyeDescription_PkmnTrainer_Wally[] = _(
    "We let it all hang out.$"
    "The 1st POKéMON I caught.$"
    "POKéMON and I have grown$"
    "stronger together.");

static const u8 TrainerEyeDescription_Leader_Roxanne[] = _(
    "ROCK-type power attack$"
    "Rock-solid types are good.$"
    "Through battling, I want to$"
    "learn all about POKéMON.");

static const u8 TrainerEyeDescription_Leader_Brawly[] = _(
    "Direct physical action!$"
    "FIGHTING POKéMON rule!$"
    "The world awaits me as the$"
    "next big wave!");

static const u8 TrainerEyeDescription_Leader_Wattson[] = _(
    "I choose to electrify.$"
    "Get shocked by electricity!$"
    "Wahahahaha! The secret to$"
    "health is laughter!");

static const u8 TrainerEyeDescription_Leader_Flannery[] = _(
    "Battle aggressively.$"
    "Burn with passion!$"
    "Wash away daily fatigue in$"
    "hot springs completely!");

static const u8 TrainerEyeDescription_Leader_Norman[] = _(
    "I flexibly adapt my style.$"
    "Grown in a balanced manner.$"
    "POKéMON are my life.$"
    "My chosen path is harsh...");

static const u8 TrainerEyeDescription_Leader_Winona[] = _(
    "I take advantage of speed.$"
    "Graceful sky dancers$"
    "I can see the ebb and flow$"
    "of the winds.");

static const u8 TrainerEyeDescription_Leader_TateAndLiza[] = _(
    "We battle in cooperation.$"
    "Always friendly POKéMON.$"
    "We understand each other,$"
    "and we understand others.");

static const u8 TrainerEyeDescription_Leader_Wallace[] = _(
    "Dignity and respect$"
    "I prefer POKéMON of grace.$"
    "Aquatic illusions best suit$"
    "my distinctive elegance.");

static const u8 TrainerEyeDescription_EliteFour_Sidney[] = _(
    "Offense over defense$"
    "The DARK side's beauties$"
    "You can talk all you want -$"
    "might is right!");

static const u8 TrainerEyeDescription_EliteFour_Phoebe[] = _(
    "Confuse and confound$"
    "There's nothing definite.$"
    "I wonder how my grandma at$"
    "MT. PYRE is doing?");

static const u8 TrainerEyeDescription_EliteFour_Glacia[] = _(
    "I use items for help.$"
    "Flaming passion in icy cold!$"
    "The ICE type can be better$"
    "trained in this hot land.");

static const u8 TrainerEyeDescription_EliteFour_Drake[] = _(
    "Harness strong abilities.$"
    "The raw power of DRAGONS!$"
    "I live to battle every day$"
    "to learn about POKéMON.");

static const u8 TrainerEyeDescription_Champion_Steven[] = _(
    "Pick on the foe's weakness.$"
    "The ultimate STEEL POKéMON$"
    "When it comes down to it,$"
    "I'm still the strongest!");
#endif

const u8 *const gTrainerEyeDescriptions[TRAINER_EYES_COUNT] =
{
    [REMATCH_ROSE] = TrainerEyeDescription_AromaLady_Rose,
    [REMATCH_DUSTY] = TrainerEyeDescription_RuinManiac_Dusty,
    [REMATCH_LOLA] = TrainerEyeDescription_Tuber_Lola,
    [REMATCH_RICKY] = TrainerEyeDescription_Tuber_Ricky,
    [REMATCH_RITA_AND_SAM] = TrainerEyeDescription_SisAndBro_RitaAndSam,
    [REMATCH_BROOKE] = TrainerEyeDescription_Cooltrainer_Brooke,
    [REMATCH_WILTON] = TrainerEyeDescription_Cooltrainer_Wilton,
    [REMATCH_VALERIE] = TrainerEyeDescription_HexManiac_Valerie,
    [REMATCH_CINDY] = TrainerEyeDescription_Lady_Cindy,
    [REMATCH_JESSICA] = TrainerEyeDescription_Beauty_Jessica,
    [REMATCH_WINSTON] = TrainerEyeDescription_RichBoy_Winston,
    [REMATCH_STEVE] = TrainerEyeDescription_PokeManiac_Steve,
    [REMATCH_TONY] = TrainerEyeDescription_Swimmer_Tony,
    [REMATCH_NOB] = TrainerEyeDescription_BlackBelt_Nob,
    [REMATCH_DALTON] = TrainerEyeDescription_Guitarist_Dalton,
    [REMATCH_BERNIE] = TrainerEyeDescription_Kindler_Bernie,
    [REMATCH_ETHAN] = TrainerEyeDescription_Camper_Ethan,
    [REMATCH_JOHN_AND_JAY] = TrainerEyeDescription_OldCouple_JohnAndJay,
    [REMATCH_BRANDON] = TrainerEyeDescription_BugManiac_Brandon,
    [REMATCH_CAMERON] = TrainerEyeDescription_Psychic_Cameron,
    [REMATCH_JACKI] = TrainerEyeDescription_Psychic_Jacki,
    [REMATCH_WALTER] = TrainerEyeDescription_Gentleman_Walter,
    [REMATCH_KAREN] = TrainerEyeDescription_SchoolKid_Karen,
    [REMATCH_JERRY] = TrainerEyeDescription_SchoolKid_Jerry,
    [REMATCH_ANNA_AND_MEG] = TrainerEyeDescription_SrAndJr_AnnaAndMeg,
    [REMATCH_ISABEL] = TrainerEyeDescription_Pokefan_Isabel,
    [REMATCH_MIGUEL] = TrainerEyeDescription_Pokefan_Miguel,
    [REMATCH_TIMOTHY] = TrainerEyeDescription_Expert_Timothy,
    [REMATCH_SHELBY] = TrainerEyeDescription_Expert_Shelby,
    [REMATCH_CALVIN] = TrainerEyeDescription_Youngster_Calvin,
    [REMATCH_ELLIOT] = TrainerEyeDescription_Fisherman_Elliot,
    [REMATCH_ABIGAIL] = TrainerEyeDescription_Triathlete_Abigail,
    [REMATCH_BENJAMIN] = TrainerEyeDescription_Triathlete_Benjamin,
    [REMATCH_ISAIAH] = TrainerEyeDescription_Triathlete_Isaiah,
    [REMATCH_KATELYN] = TrainerEyeDescription_Triathlete_Katelyn,
    [REMATCH_MARIA] = TrainerEyeDescription_Triathlete_Maria,
    [REMATCH_DYLAN] = TrainerEyeDescription_Triathlete_Dylan,
    [REMATCH_NICOLAS] = TrainerEyeDescription_DragonTamer_Nicolas,
    [REMATCH_ROBERT] = TrainerEyeDescription_BirdKeeper_Robert,
    [REMATCH_LAO] = TrainerEyeDescription_NinjaBoy_Lao,
    [REMATCH_CYNDY] = TrainerEyeDescription_BattleGirl_Cyndy,
    [REMATCH_MADELINE] = TrainerEyeDescription_ParasolLady_Madeline,
    [REMATCH_JENNY] = TrainerEyeDescription_Swimmer_Jenny,
    [REMATCH_DIANA] = TrainerEyeDescription_Picnicker_Diana,
    [REMATCH_AMY_AND_LIV] = TrainerEyeDescription_Twins_AmyAndLiv,
    [REMATCH_ERNEST] = TrainerEyeDescription_Sailor_Ernest,
    [REMATCH_EDWIN] = TrainerEyeDescription_Collector_Edwin,
    [REMATCH_LYDIA] = TrainerEyeDescription_PkmnBreeder_Lydia,
    [REMATCH_ISAAC] = TrainerEyeDescription_PkmnBreeder_Isaac,
    [REMATCH_CATHERINE] = TrainerEyeDescription_PkmnRanger_Catherine,
    [REMATCH_JACKSON] = TrainerEyeDescription_PkmnRanger_Jackson,
    [REMATCH_HALEY] = TrainerEyeDescription_Lass_Haley,
    [REMATCH_JAMES] = TrainerEyeDescription_BugCatcher_James,
    [REMATCH_TRENT] = TrainerEyeDescription_Hiker_Trent,
    [REMATCH_LOIS_AND_HAL] = TrainerEyeDescription_YoungCouple_LoisAndHal,
    [REMATCH_WALLY_VR] = TrainerEyeDescription_PkmnTrainer_Wally,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_ROXANNE] = TrainerEyeDescription_Leader_Roxanne,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_BRAWLY] = TrainerEyeDescription_Leader_Brawly,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_WATTSON] = TrainerEyeDescription_Leader_Wattson,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_FLANNERY] = TrainerEyeDescription_Leader_Flannery,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_NORMAN] = TrainerEyeDescription_Leader_Norman,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_WINONA] = TrainerEyeDescription_Leader_Winona,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_TATE_AND_LIZA] = TrainerEyeDescription_Leader_TateAndLiza,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_WALLACE] = TrainerEyeDescription_Leader_Wallace,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_SIDNEY] = TrainerEyeDescription_EliteFour_Sidney,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_PHOEBE] = TrainerEyeDescription_EliteFour_Phoebe,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_GLACIA] = TrainerEyeDescription_EliteFour_Glacia,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_DRAKE] = TrainerEyeDescription_EliteFour_Drake,
    [REMATCH_TABLE_ENTRIES + TRAINER_EYES_STEVEN] = TrainerEyeDescription_Champion_Steven,
};
