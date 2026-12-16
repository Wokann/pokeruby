#ifndef GUARD_PARTY_MENU_H
#define GUARD_PARTY_MENU_H

#include "main.h"
#include "menu.h"
#include "constants/party_menu.h"
#include "task.h"

#if ENGLISH
#define PARTY_MSG_WINDOW_LEFT  3
#define PARTY_MSG_WINDOW_RIGHT 26
#elif GERMAN
#define PARTY_MSG_WINDOW_LEFT  0
#define PARTY_MSG_WINDOW_RIGHT 29
#endif

struct MultiPartnerMenuPokemon;

struct PartyPopupMenu
{
    /*0x0*/u8 numChoices; // number of menu choices
    /*0x1*/u8 width; // menu width (number of characters it can fit horizontally)
    /*0x4*/const u8 *items;  // menu item ids (ids for a MenuAction2 array)
};

#define pmStatGrowths                  data
#define pmSetupState                   data[0]
#define pmMonIndex                     data[1]
#define pmUnk268                       data[2]
#define pmTwoMonActionPromptTextId     data[7]
#define pmSacredAshRestoreInProgress   data[13]
#define pmBattleTowerHeldItem          data[14]
#define pmSacredAshHadEffect           data[14]
#define pmBattleTowerSpecies           data[15]
#define pmMoveLearningFromLevelUp      data[15]
#define pmPartyMenuHpBarValue          data[15]

struct PartyMenuWorkState
{
    struct Pokemon partyBuffer[6];
    u8 menuType;
    u8 promptTextId;
    TaskFunc menuHandler;
    u8 menuHandlerTaskId;
    u8 backgroundRedrawState;
    u8 unk262; // Never read
    u8 battleTowerSelectionMode;
    s16 data[16];
};

struct PartyMenuTwoMonActionState
{
    u8 partyMenuTaskId;
    u8 slotId;
    u8 slotId2;
    u8 lowerMonIconSpriteId;
    u8 higherMonIconSpriteId;
    u8 lowerMonIndex;
    u8 higherMonIndex;
    u8 unk7;
    s16 lowerMonBackgroundX;
    s16 higherMonBackgroundX;
    TaskFunc twoMonActionCallback;
    u16 array[53561];
};

struct PartyMenu
{
    /*0x00*/ struct Pokemon *pokemon;
    /*0x04*/ u8 menuTaskId;
    /*0x05*/ u8 primarySelectedMonIndex;
    /*0x06*/ u16 secondarySelectedIndex;
    /*0x08*/ u16 moveToLearn;
    /*0x0A*/ u8 pad_0A[2];
    /*0x0C*/ s32 hpBarAnimationState;
    /*0x10*/ TaskFunc followupCallback;
    /*0x14*/ TaskFunc afterHpAnimationCallback;
};

#define gPartyMenu                      (*(struct PartyMenu *)(gSharedMem + 0x1C000))

void CB2_PartyMenuFromStartMenu(void);
void CB2_ReturnToPartyMenuFromFlyMap(void);
void CB2_ShowPartyMenuForItemUse(void);
void FieldCallback_PrepareFadeInFromMenu(void);
void CB2_UpdatePartyMenu(void);
void ChangeBattleTowerPartyMenuSelection(u8 taskId, s8 directionPressed);
void SetPartyMenuSettings(u8 menuType, u8 battleTypeFlags, TaskFunc menuHandlerFunc, u8 textId);
void OpenPartyMenu(u8 menuType, u8 battleFlags);
bool8 InitPartyMenu(void);
bool8 IsLinkDoubleBattle(void);
u8 DrawPartyMonBackground(u8);
void DrawLinkMultiBattlePartyMonBackgrounds(void);
void DrawMonDescriptorStatus(u8 monIndex, u8 descriptorOffset);
void DrawPartyMonGenderDescriptorStatuses(void);
u8 CreatePartyMenuCursor(u8, u8);
u8 CreatePartyMenuCursor(u8, u8);
u16 HandleDefaultPartyMenuInput(u8 taskId);
u16 HandleBattleTowerPartyMenuInput(u8 taskId);
void DrawPartyMenuMonBackgroundAt(const u8 *coords, u8 paletteNum);
void ChangePartyMenuSelection(u8 taskId, s8 directionPressed);
void SelectBattleTowerOKButton(u8 taskId);
void SetPartyMenuCursorSelection(u8 taskId, u8 selection);
u8 GetCursorSelectionMonId(u8 taskID);
void HandlePartyMenuSwitchPokemonInput(u8 taskId);
void RestoreTwoMonActionPalettes(void);
void CancelTwoMonAction(u8 taskId);
void UpdateLinkMultiBattlePartnerPartyBackgrounds(u8 taskId, u16 species1, u16 species2);
void StartLinkMultiBattlePartnerMonIconSlide(u8 taskId, u16 species, u8 partnerMonIndex);
void OffsetLinkMultiBattlePartnerMonIcon(u8 taskId, u8 monIndex);
void PrintPartyMenuPromptText(u8 textId, u8 frameWidthId);
void PartyMenuEraseMsgBoxAndFrame(void);
void CreatePartyMenuMonIcon(u8 taskId, u8 monIndex, u8 c, struct Pokemon *pokemon);
void TryCreatePartyMenuMonIcon(u8 a, u8 monIndex, struct Pokemon *pokemon);
void LoadHeldItemIcons(void);
void PartyMenuTryGiveMonHeldItem(u8 taskId, u16 newItem, TaskFunc returnTask);
void SetMonIconSpriteId(u8 taskId, u8 monIndex, u8 spriteId);
void CreatePartyMonHeldItemSprite(u8 taskId, u8 monIndex, u16 item);
void CreatePartyMenuHeldItemSprites(u8 taskId);
void DrawHeldItemIconsForTrade(u8 *partyCounts, u8 *partySpriteIds, u8 whichParty);
void SetHeldItemIconVisibility(u8 a, u8 monIndex);
void PartyMenuDoPrintMonNickname(u8 monIndex, int unusedMenuLayout, const u8 *nameBuffer);
void PrintPartyMenuMonNickname(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon);
void PrintPartyMenuMonNicknames(void);
void CreateMonIcon_LinkMultiBattle(u8 taskId, u8 monIndex, u8 menuType, struct MultiPartnerMenuPokemon *pokemon);
u8 *GetMonNickname(struct Pokemon *mon, u8 *dest);
u8 GetAilmentFromStatus(u32 status);
u8 GetMonAilment(struct Pokemon *mon);
void PartyMenuPutStatusTilemap(u8 monIndex, u8 b, u8 status);
void PartyMenuDoPrintLevel(u8 monIndex, u8 b, u8 level);
void PartyMenuPrintHP(u8 monIndex, u8 menuLayout, struct Pokemon *pokemon);
void PartyMenuPrintLevel(u8 monIndex, u8 b, struct Pokemon *pokemon);
void PartyMenuPrintMonLevelOrStatus(u8 monIndex, struct Pokemon *pokemon);
void PartyMenuPrintMonsLevelOrStatus(void);
void PartyMenuDoPrintGenderIcon(u16 species, u8 gender, u8 c, u8 monIndex, u8 *nickname);
void PartyMenuPrintGenderIcon(u8 monIndex, u8 b, struct Pokemon *pokemon);
void PartyMenuDoPrintHP(u8 monIndex, u8 unusedMenuLayout, u16 currentHP, u16 maxHP);
void PartyMenuTryPrintMonsHP(void);
void DummyPartyMenuAfterMonsHP(void);
void PartyMenuDoDrawHPBar(u8 monIndex, u8 b, u16 currentHP, u16 maxHP);
void PartyMenuDrawHPBar(u8 monIndex, u8 b, struct Pokemon *pokemon);
void PartyMenuTryDrawHPBar(u8 monIndex, struct Pokemon *pokemon);
void PartyMenuDrawHPBars(void);
void SwapPartyPokemon(struct Pokemon *mon1, struct Pokemon *mon2);
void SetPartyPopupMenuOffsets(u8 menuIndex, u8 *left, u8 *top, const struct PartyPopupMenu *menu);
void ShowPartyPopupMenu(u8 menuIndex, const struct PartyPopupMenu *menu, const struct MenuAction2 *menuActions, u8 cursorPos);
void ClosePartyPopupMenu(u8 index, const struct PartyPopupMenu *menu);
TaskFunc PartyMenuGetPopupMenuFunc(u8 menuIndex, const struct PartyPopupMenu *menus, const struct MenuAction2 *menuActions, u8 itemIndex);
u8 DisplayPartyMenuMessage(const u8 *message, bool8 keepOpen);
void SetPartyMenuItemUseContext(u8 taskId, u16 itemId, TaskFunc callback);
void Task_UpdateHeldItemSpriteAndResumeParent(u8);
void Task_SwitchItemsYesNo(u8);
void DisplayGiveHeldItemMessage(u8, u16, bool8);
void DisplayTakeHeldItemMessage(u8, u16, bool8);
void Task_SendMailToPCYesNo(u8);
u16 ItemIdToBattleMoveId(u16);
bool8 MonKnowsMove(struct Pokemon *mon, u16 move);
void ItemUseCB_TMHM(u8 taskId, u16 itemId, TaskFunc task);
void Task_TryLearnTMMove(u8);
void Task_LearnedMove(u8);
void Task_DoLearnedMoveFanfareAfterText(u8);
void Task_LearnNextMoveOrResumeParent(u8);
void Task_ReplaceMoveYesNo(u8);
void Task_HandleReplaceMoveYesNoInput(u8);
void Task_ShowSummaryScreenToForgetMove(u8);
void Task_PartyMenuReplaceMove(u8);
void StopLearningMovePrompt(u8);
void Task_StopLearningMoveYesNo(u8);
void Task_HandleStopLearningMoveYesNoInput(u8);
void Task_AnimatePartyMenuHpRestore(u8 taskId);
void Task_SoftboiledReduceUserHp(u8 taskId);
void Task_WaitForPartyMenuMessage(u8 taskId);
void Task_WaitForPartyMenuMessageThenFollowup(u8);
void PartyMenuUpdateLevelOrStatus(struct Pokemon *, u8);
bool8 ExecuteTableBasedItemEffect_(u8 partyMonIndex, u16 item, u8 monMoveIndex);
void ItemUseCB_Medicine(u8 taskId, u16 itemId, TaskFunc task);
bool8 IsBlueYellowRedFlute(u16);
void ItemUseCB_SacredAsh(u8 taskId, u16 itemId, TaskFunc task);
void UseSacredAsh(u8);
void Task_SacredAshLoop(u8 taskId);
void ItemUseCB_PPRecovery(u8 taskId, u16 itemId, TaskFunc task);
void TryUsePPItem(u8);
void ItemUseCB_PPUp(u8 taskId, u16 itemId, TaskFunc task);
void ItemUseCB_RareCandy(u8 taskId, u16 itemId, TaskFunc task);
void Task_DisplayLevelUpStatsPg1(u8);
void Task_DisplayLevelUpStatsPg2(u8);
void DisplayLevelUpStatsPg1(u8 taskId);
void DisplayLevelUpStatsPg2(u8 taskId);
void UpdateMonDisplayInfoAfterRareCandy(u8, struct Pokemon *);
void Task_TryLearnNewMoves(u8);
void Task_TryLearningNextMove(u8);
void ItemUseCB_EvolutionStone(u8 taskId, u16 evolutionStoneItem, TaskFunc task);
u8 GetItemEffectType(u16 item);
void SetupDefaultPartyMenuSwitchPokemon(u8 taskId);
void SwitchSelectedMons(u8 taskId);
void DoTakeMail(u8 taskId, TaskFunc func);
void PartyMenuTryTakeMonHeldItem(u8 taskId, TaskFunc func);
void PartyMenuTryGiveMonMail(u8 taskId, TaskFunc func);
void ClearPartyMonDescriptorStatus(u8 monIndex);
void Task_DisplayPartyMenuForgotMoveMessage(u8 taskId);
void Task_ReturnToPartyMenuAndStopLearningMove(u8 taskId);
bool8 IsMoveHm(u16 move);

extern MainCallback gPostMenuFieldCallback;
extern void (*gPokemonItemUseCallback)(u8 taskId, u16 itemId, TaskFunc task);
extern u8 gPartyMenuActionResult;
extern u8 gMonMenuSelection;
extern u8 gSelectedMonPartyId;
extern u8 gPartyMenuMessage_IsPrinting;
extern u16 gPartyMenuItemId;
// Ruby and Sapphire reuse the same EWRAM word for battle messages and party selection.
union BattleMessageOrPartyOrder
{
    struct BattleMsgData *battleMsgData;
    u8 selectedOrder[FRONTIER_PARTY_SIZE];
};

extern union BattleMessageOrPartyOrder gBattleMessageOrPartyOrder;
#define gSelectedOrderFromParty (gBattleMessageOrPartyOrder.selectedOrder)
extern u8 gBattlePartyCurrentOrder[PARTY_SIZE / 2];

#if DEBUG
extern const u8 gDebugEnigmaBerryItemEffect[];
extern const u8 gDebugText_ExecutionCountAndTime[];
#endif

void HandleBattlePartyMenu(u8 taskId);
bool8 SetUpBattlePartyMenu(void);
u8 GetPartyIdFromBattleSlot(u8 slot);
void OpenPartyMenuInBattle(u8 partyAction);
void ChooseMonForInBattleItem(void);
void BufferBattlePartyCurrentOrder(void);
void BufferBattlePartyCurrentOrderBySide(u8 battler, u8 flankId);
void SwitchPartyOrderLinkMulti(u8 battler, u8 slot, u8 slot2);
void SwitchPartyMonSlots(u8 slot, u8 slot2);
u8 GetPartyIdFromBattlePartyId(u8 battlePartyId);

void ChooseContestMon(void);
void ChoosePartyMon(void);
void ChooseMonForMoveRelearner(void);
void IsSelectedMonEgg(void);
void MoveDeleterChooseMoveToForget(void);
void GetNumMovesSelectedMonHas(void);
void BufferMoveDeleterNicknameAndMove(void);
void MoveDeleterForgetMove(void);

void HandleDefaultPartyMenu(u8 taskId);
void SetTaskToWaitForLinkRecvQueueSpace(u32 taskId);
void DrawPartyPopupMenu(u8 left, u8 top, u8 width, u8 noOfOptions, const struct MenuAction2 *menuActions, const u8 *order);
void DoPokemonMenu_Switch(u8 taskId);
void Task_HandlePartyMenuItemUseInput(u8 taskId);
void Task_ExitPartyMenuToBag(u8 taskId);
void CB2_ReturnToPartyMenuWhileLearningMove(void);
void CB2_GiveHoldItem(void);
#if DEBUG
void Debug_TryUseWaterfall(void);
#endif

void InitChooseHalfPartyForBattle(void);
void InitChooseBattleTowerParty(void);
bool8 SetupBattleTowerPartyMenu(void);
void HandleBattleTowerPartyMenu(u8 taskId);
bool8 SetupLinkMultiBattlePartyMenu(void);
void Task_InitMultiPartnerPartySlideIn(u8 taskId);
void HandleDaycarePartyMenu(u8 taskId);
void StartPartyMenuExitToField(u8 taskId);
#if DEBUG
void Debug_CopyLastThreePartyMonsToMultiPartnerParty(void);
#endif

void HandleSelectPartyMenu(u8 taskId);
bool8 SetupContestPartyMenu(void);
void HandleMoveRelearnerPartyMenu(u8 taskId);
bool8 SetupMoveRelearnerPartyMenu(void);

#endif // GUARD_PARTY_MENU_H
