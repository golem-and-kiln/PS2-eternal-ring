/* Ring slot icon upload and slot reset helpers. */
#include "common.h"
#include "item/item_act_c.h"

void item_act_c_upload_slot_icon(void) {
    item_tex_state->upload_active = 1;
    ring_upload_64x64_texture(0x2740, item_tex_state->icon_tex_buf + (item_tex_state->slot_idx << 14));
}

void item_act_c_clear_ring_slots(void) {
    s16 *slot_ptr;
    s32 i;

    item_tex_state->slot_state = 0;
    slot_ptr = &item_tex_state->slots[7];
    for (i = 7; i >= 0; i--) {
        *slot_ptr-- = 0;
    }
}
