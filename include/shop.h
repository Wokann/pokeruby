#ifndef GUARD_SHOP_H
#define GUARD_SHOP_H

#include "constants/tv.h"

extern struct ItemSlot gMartPurchaseHistory[SMARTSHOPPER_NUM_ITEMS];

void CreatePokemartMenu(const u16 *itemsForSale);
void CreateDecorationShop1Menu(const u16 *itemsForSale);
void CreateDecorationShop2Menu(const u16 *itemsForSale);
void Shop_RunExitSellMenuTask(u8 taskId);
void MapPostLoadHook_ReturnToShopMenu(void);

#endif // GUARD_SHOP_H
