/* Ring spell core orb initializer and update handler (part 4: 0x001B4BE8 - 0x001B4DA8). */
#include "common.h"
#include "ui/ui_panel_d.h"

void ui_panel_d_init_core_orb(UiPanelDSpell *spell) {
    item_w44_c_copy_block64((s32 *)&effect_particle_params, &spell->max_timer);
    spell->timer = 2;
    spell->max_timer = 0;
    ui_menu_effect_spawn_core_orb(spell);
    effect_w29_b_set_spell_faction(spell, 0);
}

void ui_panel_d_update_core_orb(UiPanelDSpell *spell) {
    f32 pos[4];
    f32 vel[4];
    UiPanelDOrbNode *orb;

    orb = spell->effect.orb;
    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    if (spell->max_timer != 0) {
        orb->active = 0;
        spell->timer = 1;
    } else {
        spell->timer = 2;
        orb->param_0C = 2;
        ui_menu_effect_pulse_core_orb(spell);
        if ((game_frame_counter % 10U) == 0) {
            ui_spawn_core_orb_sparks(spell);
        }
    }
}
