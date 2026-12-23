#include "global.h"
#include "berry.h"
#include "debug.h"
#include "load_save.h"
#include "mail.h"
#include "mystery_event_script.h"
#include "new_game.h"
#include "start_menu.h"
#include "string_util.h"
#include "constants/items.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

#if DEBUG
const u8 gText_DebugMysteryEventEggNickname[] = DTR("タマゴ", "EGG");
#else
const u8 gText_DebugMysteryEventEggNickname[] = _("タマゴ");
#endif

#if DEBUG

extern u8 gDebugMysteryEventEonTicketScript[];
extern u8 gDebugMysteryEventEonTicketScriptEnd[];
extern u8 gDebugMysteryEventEnigmaBerryScript[];
extern u8 gDebugMysteryEventEnigmaBerryData[];
extern u8 gDebugMysteryEventEnigmaBerryScriptEnd[];
extern u8 gDebugMysteryEventLuvdiscGiftScript[];
extern u8 gDebugMysteryEventMarineRibbonScript[];
extern u8 gDebugMysteryEventMarineRibbonScriptEnd[];
extern u8 gDebugMysteryEventNationalDexScript[];
extern u8 gDebugMysteryEventNationalDexScriptEnd[];
extern u8 gDebugMysteryEventRareWordScript[];
extern u8 gDebugMysteryEventRareWordScriptEnd[];
extern u8 gDebugMysteryEventPokemonGiftScript[];
extern u8 gDebugMysteryEventPokemonGiftData[];
extern u8 gDebugMysteryEventPokemonGiftMailData[];
extern u8 gDebugMysteryEventPokemonGiftScriptEnd[];
extern u8 gDebugMysteryEventEReaderTrainerScript[];
extern u8 gDebugMysteryEventEReaderTrainerData[];
extern u8 gDebugMysteryEventEReaderTrainerScriptEnd[];
extern u8 gDebugMysteryEventResetRtcScript[];
extern u8 gDebugMysteryEventResetRtcScriptEnd[];
extern u8 gDebugMysteryEventGanlonBerryScript[];
extern u8 gDebugMysteryEventGanlonBerryScriptEnd[];
extern u8 gDebugMysteryEventRegisteelDollScript[];
extern u8 gDebugMysteryEventRegisteelDollScriptEnd[];
extern u8 gDebugMysteryEventRecordMixingGiftScript[];
extern u8 gDebugMysteryEventRecordMixingGiftData[];
extern u8 gDebugMysteryEventRecordMixingGiftScriptEnd[];

size_t BuildDebugMysteryEventEonTicketScript(u8 *dest)
{
    size_t size = gDebugMysteryEventEonTicketScriptEnd - gDebugMysteryEventEonTicketScript;

    memcpy(dest, gDebugMysteryEventEonTicketScript, size);
    TrySetMysteryEventScriptCRC(dest, gDebugMysteryEventEonTicketScript);
    return size;
}

size_t BuildDebugMysteryEventMarineRibbonScript(u8 *dest)
{
    size_t size = gDebugMysteryEventMarineRibbonScriptEnd - gDebugMysteryEventMarineRibbonScript;

    memcpy(dest, gDebugMysteryEventMarineRibbonScript, size);
    TrySetMysteryEventScriptCRC(dest, gDebugMysteryEventMarineRibbonScript);
    return size;
}

size_t BuildDebugMysteryEventRareWordScript(u8 *dest)
{
    size_t size = gDebugMysteryEventRareWordScriptEnd - gDebugMysteryEventRareWordScript;

    memcpy(dest, gDebugMysteryEventRareWordScript, size);
    TrySetMysteryEventScriptCRC(dest, gDebugMysteryEventRareWordScript);
    return size;
}

size_t BuildDebugMysteryEventNationalDexScript(u8 *dest)
{
    size_t size = gDebugMysteryEventNationalDexScriptEnd - gDebugMysteryEventNationalDexScript;

    memcpy(dest, gDebugMysteryEventNationalDexScript, size);
    TrySetMysteryEventScriptCRC(dest, gDebugMysteryEventNationalDexScript);
    return size;
}

size_t BuildDebugMysteryEventResetRtcScript(u8 *dest)
{
    size_t size = gDebugMysteryEventResetRtcScriptEnd - gDebugMysteryEventResetRtcScript;

    memcpy(dest, gDebugMysteryEventResetRtcScript, size);
    return size;
}

size_t BuildDebugMysteryEventGanlonBerryScript(u8 *dest)
{
    size_t size = gDebugMysteryEventGanlonBerryScriptEnd - gDebugMysteryEventGanlonBerryScript;

    memcpy(dest, gDebugMysteryEventGanlonBerryScript, size);
    TrySetMysteryEventScriptChecksum(dest, gDebugMysteryEventGanlonBerryScript);
    return size;
}

size_t BuildDebugMysteryEventRegisteelDollScript(u8 *dest)
{
    size_t size = gDebugMysteryEventRegisteelDollScriptEnd - gDebugMysteryEventRegisteelDollScript;

    memcpy(dest, gDebugMysteryEventRegisteelDollScript, size);
    TrySetMysteryEventScriptCRC(dest, gDebugMysteryEventRegisteelDollScript);
    return size;
}

size_t BuildDebugMysteryEventRecordMixingGiftScript(u8 *dest, u16 itemId)
{
    u8 *giftData;
    size_t size = gDebugMysteryEventRecordMixingGiftScriptEnd - gDebugMysteryEventRecordMixingGiftScript;

    memcpy(dest, gDebugMysteryEventRecordMixingGiftScript, size);
    giftData = gDebugMysteryEventRecordMixingGiftData - gDebugMysteryEventRecordMixingGiftScript + dest;
    giftData += 3; // Skip the command byte, gift marker and quantity.
    giftData[0] = itemId;
    giftData[1] = itemId >> 8;
    TrySetMysteryEventScriptCRC(dest, gDebugMysteryEventRecordMixingGiftScript);
    return size;
}

size_t BuildDebugMysteryEventPotionGiftScript(u8 *dest)
{
    return BuildDebugMysteryEventRecordMixingGiftScript(dest, ITEM_POTION);
}

size_t BuildDebugMysteryEventPokeBallGiftScript(u8 *dest)
{
    return BuildDebugMysteryEventRecordMixingGiftScript(dest, ITEM_POKE_BALL);
}

size_t BuildDebugMysteryEventCheriBerryGiftScript(u8 *dest)
{
    return BuildDebugMysteryEventRecordMixingGiftScript(dest, ITEM_CHERI_BERRY);
}

size_t BuildDebugMysteryEventFocusPunchGiftScript(u8 *dest)
{
    return BuildDebugMysteryEventRecordMixingGiftScript(dest, ITEM_TM_FOCUS_PUNCH);
}

const u8 gText_DebugMysteryEventExternal[] = DTR("ガイブ", "EXTERNAL");

size_t BuildDebugMysteryEventEnigmaBerryScript(u8 *dest)
{
    u8 *saveBerry = (u8 *)&gSaveBlock1.enigmaBerry;
    u8 *berry = (u8 *)(dest - gDebugMysteryEventEnigmaBerryScript + gDebugMysteryEventEnigmaBerryData);
    size_t size = gDebugMysteryEventEnigmaBerryScriptEnd - gDebugMysteryEventEnigmaBerryScript;
    int i;

    Debug_SetEnigmaBerry(gText_DebugMysteryEventExternal, 0, 0);

    for (i = 0; i < 0x1000; i++)
        dest[i] = 0;

    for (i = 0; i < size; i++)
        dest[i] = gDebugMysteryEventEnigmaBerryScript[i];

    for (i = 0; i < sizeof(struct EnigmaBerry); i++)
        berry[i] = saveBerry[i];

    ClearEnigmaBerries();
    TrySetMysteryEventScriptChecksum(dest, gDebugMysteryEventEnigmaBerryScript);
    return size;
}

const u8 gText_DebugMysteryEventOtName[] = _("ENGLISH");
const u8 gText_DebugMysteryEventNickname[] = _("TOURNAMENT");

void CreateDebugMysteryEventPokemon(struct Pokemon *mon, u16 species, u8 level, u16 itemId)
{
    u32 heldItem;

    ZeroMonData(mon);
    CreateMon(mon, species, level, USE_RANDOM_IVS, FALSE, 0, OT_ID_PRESET, 9999);
    SetMonData(mon, MON_DATA_OT_NAME, gText_DebugMysteryEventOtName);
    SetMonData(mon, MON_DATA_NICKNAME, gText_DebugMysteryEventNickname);
    heldItem = itemId;
    SetMonData(mon, MON_DATA_HELD_ITEM, &heldItem);
}

void CreateDebugMysteryEventMail(struct Pokemon *mon, struct Mail *mail)
{
    u16 itemId;

    ClearMail(mail);
    itemId = GetMonData(mon, MON_DATA_HELD_ITEM);
    if (ItemIsMail(itemId))
    {
        u8 *playerName = mail->playerName;
        u8 *trainerId = mail->trainerId;
        u8 nameBuf[PLAYER_NAME_LENGTH + 1];
        int i;

        for (i = 0; i < MAIL_WORDS_COUNT; i++)
            mail->words[i] = i + 1;

        GetMonData(mon, MON_DATA_OT_NAME, nameBuf);
        StringCopyN(playerName, nameBuf, PLAYER_NAME_LENGTH + 1);

        SetTrainerId(GetMonData(mon, MON_DATA_OT_ID), trainerId);

        mail->species = SpeciesToMailSpecies(GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_PERSONALITY));
        mail->itemId = itemId;
    }
}

size_t BuildDebugMysteryEventEggScript(u8 *dest)
{
    struct Mail mail;
    u8 *src = gDebugMysteryEventPokemonGiftScript;
    u8 *end = gDebugMysteryEventPokemonGiftScriptEnd;
    struct Pokemon *mon = gEnemyParty;
    size_t size = end - src;
    u8 dataBuffer[POKEMON_NAME_LENGTH + 1];

    memcpy(dest, src, size);
    CreateDebugMysteryEventPokemon(mon, SPECIES_PIKACHU, 5, ITEM_NONE);
    dataBuffer[0] = TRUE;
    SetMonData(mon, MON_DATA_IS_EGG, dataBuffer);
    dataBuffer[0] = 3;
    SetMonData(mon, MON_DATA_FRIENDSHIP, dataBuffer);
    dataBuffer[0] = METLOC_FATEFUL_ENCOUNTER;
    SetMonData(mon, MON_DATA_MET_LOCATION, dataBuffer);

    StringCopyN(dataBuffer, gText_DebugMysteryEventEggNickname, POKEMON_NAME_LENGTH + 1);
    SetMonData(mon, MON_DATA_NICKNAME, dataBuffer);

    dataBuffer[0] = LANGUAGE_JAPANESE;
    SetMonData(mon, MON_DATA_LANGUAGE, dataBuffer);

    memcpy(gDebugMysteryEventPokemonGiftData - src + dest, mon, sizeof(struct Pokemon));

    memcpy(gDebugMysteryEventPokemonGiftMailData - src + dest, &mail, sizeof(struct Mail));

    return size;
}

size_t BuildDebugMysteryEventUnownScript(u8 *dest)
{
    struct Mail mail;
    u8 *src = gDebugMysteryEventPokemonGiftScript;
    u8 *end = gDebugMysteryEventPokemonGiftScriptEnd;
    struct Pokemon *mon = gEnemyParty;
    size_t size = end - src;

    memcpy(dest, src, size);
    CreateDebugMysteryEventPokemon(mon, SPECIES_UNOWN, 21, ITEM_DREAM_MAIL);
    CreateDebugMysteryEventMail(mon, &mail);

    memcpy(gDebugMysteryEventPokemonGiftData - src + dest, mon, sizeof(struct Pokemon));

    memcpy(gDebugMysteryEventPokemonGiftMailData - src + dest, &mail, sizeof(struct Mail));

    TrySetMysteryEventScriptCRC(dest, src);

    return size;
}

size_t BuildDebugMysteryEventInvalidUnownScript(u8 *dest)
{
    struct Mail mail;
    u8 *src = gDebugMysteryEventPokemonGiftScript;
    u8 *end = gDebugMysteryEventPokemonGiftScriptEnd;
    struct Pokemon *mon = gEnemyParty;
    size_t size = end - src;

    memcpy(dest, src, size);
    CreateDebugMysteryEventPokemon(mon, SPECIES_UNOWN, 21, ITEM_DREAM_MAIL);
    CreateDebugMysteryEventMail(mon, &mail);
    mon->box.checksum = 0;

    memcpy(gDebugMysteryEventPokemonGiftData - src + dest, mon, sizeof(struct Pokemon));

    memcpy(gDebugMysteryEventPokemonGiftMailData - src + dest, &mail, sizeof(struct Mail));

    TrySetMysteryEventScriptCRC(dest, src);

    return size;
}

void CreateDebugMysteryEventTrainerParty(void)
{
    CreateDebugMysteryEventPokemon(gPlayerParty + 0, SPECIES_CHARMELEON, 50, ITEM_QUICK_CLAW);
    CreateDebugMysteryEventPokemon(gPlayerParty + 1, SPECIES_WARTORTLE, 50, ITEM_FOCUS_BAND);
    CreateDebugMysteryEventPokemon(gPlayerParty + 2, SPECIES_IVYSAUR, 50, ITEM_LUM_BERRY);
}

const u8 gText_DebugMysteryEventEReaderTrainerName[] = DTR("　そら　　カードイー", "eCARD TRAINER");

size_t BuildDebugMysteryEventEReaderTrainerScript(u8 *dest)
{
    u8 *src = gDebugMysteryEventEReaderTrainerScript;
    size_t size = gDebugMysteryEventEReaderTrainerScriptEnd - src;
    struct BattleTowerEReaderTrainer ereaderTrainer;

    memcpy(dest, src, size);
    SavePlayerParty();
    CreateDebugMysteryEventTrainerParty();
    Debug_CreateEReaderTrainer(&ereaderTrainer, gText_DebugMysteryEventEReaderTrainerName + 5, 9999);
    LoadPlayerParty();

    memcpy(gDebugMysteryEventEReaderTrainerData - src + dest, &ereaderTrainer, sizeof(ereaderTrainer));

    return size;
}

const u8 gText_DebugMysteryEventPokekokko[] = KANA("ポケコッコ");
const u8 gText_DebugMysteryEventEonTicket[] = _("ticket");
const u8 gText_DebugMysteryEventPokemon[] = _("{PKMN}");
const u8 gText_DebugMysteryEventInvalidPokemon[] = _("wrong {PKMN}");
const u8 gText_DebugMysteryEventRibbon[] = _("ribbon");
const u8 gText_DebugMysteryEventNationalDex[] = _("DEX");
const u8 gText_DebugMysteryEventMessage[] = _("message");
const u8 gText_DebugMysteryEventEggGift[] = _("egg");
const u8 gText_DebugMysteryEventRamSeed[] = _("RAM seed");
const u8 gText_DebugMysteryEventTrainer[] = _("trainer");
const u8 gText_DebugMysteryEventClock[] = _("clock");
const u8 gText_DebugMysteryEventItem[] = _("item");
const u8 gText_DebugMysteryEventGoods[] = _("goods");
const u8 gText_DebugMysteryEventPotion[] = _("potion");
const u8 gText_DebugMysteryEventPokeBall[] = _("ball");
const u8 gText_DebugMysteryEventCheriBerry[] = _("cheri berry");
const u8 gText_DebugMysteryEventFocusPunch[] = _("TM01");

const struct MysteryEventDebugDataSource gMysteryEventDebugDataSources[] =
{
    {gText_DebugMysteryEventEonTicket, BuildDebugMysteryEventEonTicketScript},
    {gText_DebugMysteryEventPokemon, BuildDebugMysteryEventUnownScript},
    {gText_DebugMysteryEventInvalidPokemon, BuildDebugMysteryEventInvalidUnownScript},
    {gText_DebugMysteryEventRibbon, BuildDebugMysteryEventMarineRibbonScript},
    {gText_DebugMysteryEventNationalDex, BuildDebugMysteryEventNationalDexScript},
    {gText_DebugMysteryEventMessage, BuildDebugMysteryEventRareWordScript},
    {gText_DebugMysteryEventEggGift, BuildDebugMysteryEventEggScript},
    {gText_DebugMysteryEventRamSeed, BuildDebugMysteryEventEnigmaBerryScript},
    {gText_DebugMysteryEventTrainer, BuildDebugMysteryEventEReaderTrainerScript},
    {gText_DebugMysteryEventClock, BuildDebugMysteryEventResetRtcScript},
    {gText_DebugMysteryEventItem, BuildDebugMysteryEventGanlonBerryScript},
    {gText_DebugMysteryEventGoods, BuildDebugMysteryEventRegisteelDollScript},
    {gText_DebugMysteryEventPotion, BuildDebugMysteryEventPotionGiftScript},
    {gText_DebugMysteryEventPokeBall, BuildDebugMysteryEventPokeBallGiftScript},
    {gText_DebugMysteryEventCheriBerry, BuildDebugMysteryEventCheriBerryGiftScript},
    {gText_DebugMysteryEventFocusPunch, BuildDebugMysteryEventFocusPunchGiftScript}
};

const u8 gMysteryEventDebugDataSourceCount = ARRAY_COUNT(gMysteryEventDebugDataSources);

u8 *const gDebugMysteryEventScriptTemplates[] =
{
    gDebugMysteryEventEonTicketScript,
    gDebugMysteryEventEnigmaBerryScript,
    gDebugMysteryEventLuvdiscGiftScript,
    gDebugMysteryEventMarineRibbonScript,
    gDebugMysteryEventMarineRibbonScript,
    gDebugMysteryEventNationalDexScript,
    gDebugMysteryEventNationalDexScript,
    gDebugMysteryEventRareWordScript,
    gDebugMysteryEventRareWordScript,
    gDebugMysteryEventPokemonGiftScript
};

#endif // DEBUG
