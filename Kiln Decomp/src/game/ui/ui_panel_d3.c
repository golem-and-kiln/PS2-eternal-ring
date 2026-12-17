/* Ring spell pillar initializer and state dispatcher (part 3: 0x001B4520 - 0x001B456C). */
#include "common.h"
#include "ui/ui_panel_d.h"

void ui_panel_d_init_pillar(UiPanelDSpell *spell) {
    spell->timer = 1;
    spell->effect.state = 0;
    spell->active_flag = 0;
}

void ui_panel_d_update_pillar(UiPanelDSpell *spell) {
    ui_pillar_state_funcs[spell->effect.state](spell);
}
