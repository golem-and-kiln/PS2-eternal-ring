/* Ring spell bolt C initialization and state dispatcher (part 3: 0x001B3440 - 0x001B3498). */
#include "common.h"
#include "ui/ui_panel_b.h"

void ui_panel_b_bolt_c_init(UiPanelBSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->variant = 0;
    spell->timer = 0xA;
    spell->max_timer = 0xC8;
    spell->active_flag = 1;
}

void ui_panel_b_bolt_c_update(UiPanelBSpell *spell) {
    effect_w33_c_find_spell_target();
    ui_prism_bolt_state_funcs[spell->state](spell);
    spell->variant %= 6;
}
