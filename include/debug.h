#ifndef GUARD_DEBUG_H
#define GUARD_DEBUG_H

struct MysteryEventDebugDataSource
{
    const u8 *text;
    size_t (*func)(u8 *dest);
};

// start_menu_debug
void DebugMenu_InitTestMenu(void);
void DebugMenu_OpenMainMenu(void);

// tomomichi_debug_menu
bool8 InitTomomichiDebugWindow(void);
void CB2_DebugMenuTest2NoOp(void);

// nohara_debug_menu
bool8 InitNoharaDebugMenu(void);

// taya_debug_window
bool8 InitTayaDebugWindow(void);
bool8 TayaDebugMenu_OpenFlyMap(void);

// kagaya_debug_menu
bool8 InitKagayaDebugMenu(void);
bool8 Debug_TryUseSurf(void);
bool8 Debug_OpenFlyMap(void);
bool8 Debug_TryUseDive(void);

// matsuda_debug_menu
bool8 InitMatsudaDebugMenu(void);
void PrepareContestArtistDebugResult(void);

// crash
void Crash(const u8 *text);

// watanabe_debug_menu
void CB2_WatanabeDebugSaveGame(void);
void InitSizeComparison(void);
void InitBattleForDebug(void);
void InitCreatePokemon(void);
void InitSeePokemonGraphics(void);
void InitSeeTrainers(void);

// sound_check_menu
void CB2_StartSoundCheckMenu(void);

// mail
u8 DebugOpenMailMenu(void);

// cable_car
u8 Debug_OpenMiscMenu(void);

// ereader_debug_menu
extern const struct MysteryEventDebugDataSource gMysteryEventDebugDataSources[];
extern const u8 gMysteryEventDebugDataSourceCount;

// nakamura_debug_menu
bool8 InitNakamuraDebugMenu(void);
void NakaGenderTest(void);
bool8 DebugMenu_EffortValues(void);
bool8 DebugMenu_RandomNumberTest(void);

// sogabe_debug_menu
int InitSogabeDebugMenu(void);

#endif // GUARD_DEBUG_H
