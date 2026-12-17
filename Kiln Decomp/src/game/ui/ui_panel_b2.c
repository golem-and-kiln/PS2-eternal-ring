/* Ring spell bolt B initialization and state dispatcher (part 2: 0x001B2E28 - 0x001B2E78). */
#include "common.h"
#include "ui/ui_panel_b.h"

void ui_panel_b_bolt_b_init(UiPanelBSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->timer = 0xA;
    spell->active_flag = 1;
}

void ui_panel_b_bolt_b_update(UiPanelBSpell *spell) {
    effect_w33_c_find_spell_target();
    ui_prism_wave_spell_funcs[spell->state](spell);
}
