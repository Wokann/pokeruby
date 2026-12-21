#ifndef GUARD_INTERNATIONAL_STRING_UTIL_H
#define GUARD_INTERNATIONAL_STRING_UTIL_H

void ConvertInternationalPlayerName(u8 *str);
void TVShowConvertInternationalString(u8 *dest, const u8 *src, u8 language);
void PadNameString(u8 *dest, u8 padChar);

#if !ENGLISH
const u8 *GetLocalizedTrainerClassName(s32 trainerSource, u32 trainerId);
const u8 *GetLocalizedBattleString(u16 stringId, const u8 *battleString);
void LocalizedStringReplaceNamePlaceholder(u8 *buffer, u8 *name);
u8 *LocalizedStringFormatName(u8 *name, const u8 *format);
#endif

#endif // GUARD_INTERNATIONAL_STRING_UTIL_H
