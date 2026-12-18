/* Ring menu close animation step. */
#include "common.h"
#include "item/item_act_d.h"

void item_act_d_close_ring_menu(void) {
    s8 unused_buf[0x50];
    s32 step_scaled;

    (void)unused_buf;
    item_draw_menu_screen_frame();
    step_scaled = (8 - ring_menu_work.step) * 2;
    item_draw_status_summary_panel(0x1C, step_scaled * 0xC - 0xB0);
    sound_draw_clock_header(0x288 - ((step_scaled * 0xF8) / 16), 0x14);
    sound_draw_element_stats(0x1A0, 0xE0 - ((step_scaled * 0x74) / 16), 0x90, 0);
    effect_update_config_menu(0, -1);
    ring_menu_work.step += 1;
    if (ring_menu_work.step >= 9) {
        ring_clear_menu_selection();
        ring_menu_work.result = -1;
    }
}
