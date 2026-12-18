/* Orb slot effect initialization (0x0015F868 - 0x0015F87F). */
#include "common.h"
#include "item/item_w44_g.h"

void item_w44_g_init_orb_slot(ItemW44GEffect *effect) {
    effect->timer = 0x96;
    effect->active = 1;
    effect->duration = 0;
}
