/* Orb A emitter dispatcher, flight, and burst (0x001812C8 - 0x00181577). */
#include "common.h"
#include "effect/effect_emit_f.h"
#include <string.h>

void effect_emit_f_orb_a_update(EffectEmitFSpell *spell) {
    effect_w33_c_find_spell_target();
    effect_orb_a_state_funcs[spell->state](spell);
}

void effect_emit_f_orb_a_fly(EffectEmitFSpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    EffectEmitFVec4 scale;
    EffectEmitFVec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (effect_check_spell_hit(spell, 2, 0.5f) != 0) {
        spell->timer = 2;
        spell->state = 2;
    } else {
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_spawn_particle(0xE, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
        effect_particle_params.life = 0;
        if (spell->timer == 1) {
            spell->timer = 2;
            spell->state = 1;
        }
    }
}

void effect_emit_f_orb_a_burst(EffectEmitFSpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    EffectEmitFVec4 scale;
    EffectEmitFVec4 color;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = player_burst_spark_color_vec4;
    effect_w29_b_set_spell_faction(spell, 0);
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 2.0f);
    scale.vec[1] = 2.0f;
    effect_particle_extra.param_10 = PI / 16.0f;
    scale.vec[0] = 0.0f;
    effect_spawn_particle(0xD, 0x10, spell->pos, rot_vec, scale.vec, color.vec);
}
