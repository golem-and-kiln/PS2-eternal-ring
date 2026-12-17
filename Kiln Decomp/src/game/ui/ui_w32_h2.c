/* Spell emitter flight and particle spawner (0x001B4ED0 - 0x001B500B). */
#include "common.h"
#include "ui/ui_w32_h.h"
#include <string.h>

void ui_w32_h_spell_fly(UiW32HSpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    UiW32HVec4 scale;
    UiW32HVec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        spell->timer = 2;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x209, 0x430050, spell->pos, 2560.0f);
        return;
    }
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    ((volatile UiW32HParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit2 = 1;
    effect_spawn_particle(0x9F, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}
