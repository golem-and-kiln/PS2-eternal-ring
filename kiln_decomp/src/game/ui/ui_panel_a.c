/* Spell effect release helper (part 1: 0x001B5E68). */
#include "common.h"
#include "ui/ui_panel_a.h"

void ui_panel_a_release_effect(UiPanelASpell *spell) {
    item_w44_c_copy_block64((s32 *)&effect_particle_params, &spell->max_timer);
    spell->max_timer = 0;
    spell->timer = 2;
    effect_w29_b_set_spell_faction(spell, 0);
}
