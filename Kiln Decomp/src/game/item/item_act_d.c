/* Item menu slot reset and tab prompt drawing. */
#include "common.h"
#include "item/item_act_d.h"
#include <stdint.h>

void item_act_d_reset_menu_slots(void) {
    ItemActDSlot **slot_ptr;
    ItemActDSlot *slot;
    s32 i;

    item_tex_state->sub_state = 0;
    item_tex_state->timer = 0;
    slot_ptr = item_altar_gem_slot_ptrs;
    for (i = 5; i >= 0; i--) {
        slot = *slot_ptr++;
        slot->step_state = 0;
        slot->active = 0;
    }
}

void item_act_d_draw_page_tabs(s32 page, s32 show_all) {
    switch (page) {
        case 0:
            effect_emit_a_draw_element_icon(1, 0x110, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(0, 0x174, 0xC6, 0x80, 0x80);
            item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(uintptr_t)str_choose_a_ring, 0);
            item_act_h_draw_text_fmt_b(0x130, 0xC9, (s32)(uintptr_t)str_ring_combine_ok, 0);
            item_act_h_draw_text_fmt_b(0x194, 0xC9, (s32)(uintptr_t)str_item_tab_cancel, 0x668);
            break;
        case 1:
            effect_emit_a_draw_element_icon(1, 0x98, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(2, 0xE8, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(3, 0x138, 0xC6, 0x80, (show_all == 0) ? 0x30 : 0x80);
            effect_emit_a_draw_element_icon(0, 0x198, 0xC6, 0x80, 0x80);
            item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(uintptr_t)str_choose_location_prompt, 0);
            item_act_h_draw_text_fmt_b(0xB8, 0xC9, (s32)(uintptr_t)str_ring_combine_ok, 0);
            item_act_h_draw_text_fmt_b(0x108, 0xC9, (s32)(uintptr_t)str_ring_craft_reset_label, 0);
            item_act_h_draw_text_fmt_b(0x158, 0xC9, (s32)(uintptr_t)((show_all == 0) ? str_combine_dimmed_label : str_ring_combine_enabled), 0);
            item_act_h_draw_text_fmt_b(0x1B8, 0xC9, (s32)(uintptr_t)str_item_tab_cancel, 0);
            break;
        case 2:
            effect_emit_a_draw_element_icon(1, 0x110, 0xC6, 0x80, 0x80);
            effect_emit_a_draw_element_icon(0, 0x174, 0xC6, 0x80, 0x80);
            item_act_h_draw_text_fmt_b(0x90, 0xBC, (s32)(uintptr_t)str_choose_gem_to_combine, 0);
            item_act_h_draw_text_fmt_b(0x130, 0xC9, (s32)(uintptr_t)str_ring_combine_ok, 0);
            item_act_h_draw_text_fmt_b(0x194, 0xC9, (s32)(uintptr_t)str_item_tab_cancel, 0x668);
            break;
    }
}
