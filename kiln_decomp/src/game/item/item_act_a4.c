/* Item menu cursor target setup helpers. */
#include "common.h"
#include "item/item_act_a.h"

void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration) {
    item_cursor_interp.start_x = item_cursor_pos_x;
    item_cursor_interp.start_y = item_cursor_pos_y;
    item_cursor_interp.duration = duration;
    item_cursor_interp.target_x = target_x;
    item_cursor_interp.target_y = target_y;
    item_cursor_interp.step = 0;
}

void item_act_a_move_cursor_to_slot(s32 slot_idx, s32 row_idx, s32 duration) {
    ItemActAMenuSlot *slot;

    item_cursor_interp.start_x = item_cursor_pos_x;
    slot = &effect_config_menus[slot_idx];
    item_cursor_interp.start_y = item_cursor_pos_y;
    item_cursor_interp.duration = duration;
    item_cursor_interp.target_x = slot->pos_x - 0x10;
    item_cursor_interp.target_y = slot->pos_y + row_idx * 0x10;
    item_cursor_interp.step = 0;
}
