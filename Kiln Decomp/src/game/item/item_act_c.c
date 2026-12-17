/* Item list menu reset helper. */
#include "common.h"
#include "item/item_act_c.h"

void item_act_c_reset_list_menu(ItemActCListMenu *menu) {
    s32 cursor_off;

    menu->state = 0;
    menu->step = 0;
    menu->scroll = 0;
    menu->result = 0;
    cursor_off = menu->selected * 0xE + 8;
    item_act_a_set_cursor_target(menu->pos_x - 0x10, menu->pos_y + cursor_off, 8);
    if (menu->item_count == 0) {
        item_act_a_set_cursor_target(-0x60, menu->pos_y + cursor_off, 8);
    }
}
