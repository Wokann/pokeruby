#ifndef GUARD_FLDEFF_MISC_H
#define GUARD_FLDEFF_MISC_H

struct PCScreenEffectStruct;

void ComputerScreenOpenEffect(struct PCScreenEffectStruct *effect);
bool8 UpdateComputerScreenOpenEffect(void);
void ComputerScreenCloseEffect(struct PCScreenEffectStruct *effect);
bool8 UpdateComputerScreenCloseEffect(void);

bool8 SetUpFieldMove_SecretPower(void);
bool8 FldEff_UseSecretPowerCave(void);
bool8 FldEff_SecretPowerCave(void);
bool8 FldEff_UseSecretPowerTree(void);
bool8 FldEff_SecretPowerTree(void);
bool8 FldEff_UseSecretPowerShrub(void);
bool8 FldEff_SecretPowerShrub(void);
u32 FldEff_SecretBasePCTurnOn(void);
void DoSecretBasePCTurnOffEffect(void);
void PopSecretBaseBalloon(s16 metatileId, s16 x, s16 y);
bool8 FldEff_Nop47(void);
bool8 FldEff_Nop48(void);
void ShatterSecretBaseBreakableDoor(s16 x, s16 y);
void PlaySecretBaseMusicNoteMatSound(s16 metatileId);
void DoSecretBaseGlitterMatSparkle(void);
bool8 FldEff_SandPillar(void);
void InteractWithShieldOrTVDecoration(void);
void FldEffPoison_Start(void);
bool32 FldEffPoison_IsActive(void);
void DoWateringBerryTreeAnim(void);
u8 CreateRecordMixingLights(void);
void DestroyRecordMixingLights(void);

extern const struct SpritePalette gSpritePalette_SecretPower_Cave;
extern const struct SpritePalette gSpritePalette_SecretPower_Plant;
extern const struct SpritePalette gSpritePalette_SandPillar;
extern const u16 gTilesetPalettes_SecretBase[][16];

#if DEBUG
void Debug_SetUpFieldMove_SecretPower(void);
#endif

#endif //GUARD_FLDEFF_MISC_H
