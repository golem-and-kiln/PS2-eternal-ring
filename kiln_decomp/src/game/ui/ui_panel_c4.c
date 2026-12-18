/* Gale spell initialization and dispatch (part 4: 0x001B1960 - 0x001B19A8). */
#include "common.h"
#include "ui/ui_panel_c.h"

void ui_panel_c_init_gale(UiPanelCSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->timer = 1;
    spell->state = 0;
    spell->active_flag = 1;
}

void ui_panel_c_dispatch_gale(UiPanelCSpell *spell) {
    effect_w33_c_find_spell_target();
    ui_ring_burst_state_funcs[spell->state](spell);
}
