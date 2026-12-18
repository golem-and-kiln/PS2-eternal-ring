/* Ring spell ground snap and core orb helpers (part 4: 0x001B9918 - 0x001B9A38). */
#include "common.h"
#include "ui/ui_menu.h"

s32 ui_menu_effect_is_above_ground(UiMenuSpell *spell, f32 *out_pos) {
    return ui_menu_effect_snap_to_ground(spell, out_pos) != 0;
}

s32 ui_menu_effect_snap_to_ground(UiMenuSpell *spell, f32 *out_pos) {
    f32 ground_y;

    if (effect_w29_b_check_floor(out_pos, (s32 *)&ground_y) == 0) {
        spell->pos[1] = ground_y + 125.0f;
        Vector_Copy(out_pos, spell->pos);
        out_pos[1] -= 1536.0f;
        return 0;
    }
    return 1;
}

void ui_menu_effect_spawn_core_orb(UiMenuSpell *spell) {
    RingSpellVec4 scale;
    RingSpellVec4 color;

    scale = wind_spell_unit_vec;
    color = wind_spell_white_color;
    effect_particle_params.tag.words.low = 0xA;
    effect_particle_params.tag.words.high = 0;
    effect_particle_params.ctrl = 0;
    spell->effect.orb = effect_spawn_particle(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
}

void ui_menu_effect_pulse_core_orb(UiMenuSpell *spell) {
    f32 pulse;
    UiMenuOrbNode *orb;

    orb = spell->effect.orb;
    pulse = (f32)(sinf(PI - (((f32)(spell->timer % 60U) / 60.0f) * TWO_PI)) * 0.2f + 1.0);
    if (orb != NULL) {
        orb->scale[0] = orb->scale[1] = orb->scale[2] = pulse;
    }
}
