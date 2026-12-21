#ifndef GUARD_SECRET_BASE_H
#define GUARD_SECRET_BASE_H

void CopyCurSecretBaseOwnerName_StrVar1(void);
void SetPlayerSecretBaseParty(void);
u8 *GetSecretBaseMapName(u8 *dest);
const u8 *GetSecretBaseTrainerLoseText(void);
void SetOccupiedSecretBaseEntranceMetatiles(struct MapEvents const *events);
void InitSecretBaseAppearance(bool8 hidePC);
bool8 CurMapIsSecretBase(void);
void SecretBasePerStepCallback(u8 taskId);
bool8 TrySetCurSecretBase(void);
void WarpIntoSecretBase(const struct MapPosition *position, const struct MapEvents *events);
bool8 SecretBaseMapPopupEnabled(void);
void ClearSecretBases(void);
void SetCurSecretBaseIdFromPosition(const struct MapPosition *position, const struct MapEvents *events);
void TrySetCurSecretBaseIndex(void);
void CheckPlayerHasSecretBase(void);
void ToggleSecretBaseEntranceMetatile(void);
void ReceiveSecretBasesData(void *secretBases, size_t recordSize, u8 linkIdx);
#if DEBUG
void Debug_SetSecretBaseTestMon(u8 secretBaseIndex);
u8 *GetSecretBaseName(u8 *dest, u8 secretBaseIdx);
#endif

#endif //GUARD_SECRET_BASE_H
