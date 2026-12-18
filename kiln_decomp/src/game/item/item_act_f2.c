/* Quick-item bar close helper. */
#include "common.h"
#include "item/item_act_f.h"

void item_act_f_close_quick_item_bar(void) {
    item_quick_bar_state.timer = 0;
    item_quick_bar_state.item_id = player_active_spell_slot[0];
}
