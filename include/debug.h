#ifndef GUARD_DEBUG_H
#define GUARD_DEBUG_H

struct MysteryEventDebugDataSource {
    const u8 * text;
    size_t (*func)(u8 * dest);
};

// start_menu_debug
void DebugMenu_OpenMainMenu(void);

// cable_car
u8 Debug_OpenMiscMenu(void);

// mail
u8 DebugOpenMailMenu(void);

// matsuda_debug_menu
void PrepareContestArtistDebugResult(void);
void Crash(const u8 *text);
bool8 InitMatsudaDebugMenu(void);

// tomomichi_debug_menu
void CB2_DebugMenuTest2NoOp(void);
bool8 InitTomomichiDebugWindow(void);

// sound_check_menu
void CB2_StartSoundCheckMenu(void);

// nakamura_debug_menu
void NakaGenderTest(void);

// ereader_debug_menu
extern const u8 gMysteryEventDebugDataSourceCount;
extern const struct MysteryEventDebugDataSource gMysteryEventDebugDataSources[];

// unknown debug menu
int InitSogabeDebugMenu(void);

// kagaya_debug_menu
bool8 InitKagayaDebugMenu(void);
bool8 Debug_TryUseSurf(void);
bool8 Debug_OpenFlyMap(void);
bool8 Debug_TryUseDive(void);

// nohara_debug_menu
bool8 InitNoharaDebugMenu(void);

// watanabe_debug_menu
void CB2_WatanabeDebugSaveGame(void);
void InitSizeComparison(void);
void InitBattleForDebug(void);
void InitCreatePokemon(void);
void InitSeePokemonGraphics(void);
void InitSeeTrainers(void);

// taya_debug_menu
bool8 InitTayaDebugWindow(void);

// nakamura_debug_menu
bool8 InitNakamuraDebugMenu(void);

#endif // GUARD_DEBUG_H
