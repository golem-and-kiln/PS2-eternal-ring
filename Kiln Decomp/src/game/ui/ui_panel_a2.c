/* Shield spell state dispatcher (part 2: 0x001B6660). */
#include "common.h"
#include "ui/ui_panel_a.h"

void ui_panel_a_update_shield_b(UiPanelASpell *spell) {
    effect_w33_c_find_spell_target();
    ui_shield_spell_funcs[spell->state](spell);
}
