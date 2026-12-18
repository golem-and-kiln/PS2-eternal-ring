/* Ring burst spell emitter and end helper (0x0017F3C0 - 0x0017F57F). */
#include "common.h"
#include "effect/effect_w34_e.h"
#include <string.h>

void effect_w34_e_ring_burst_emit(EffectW34ESpell *spell) {
    f32 work_pos[4];
    f32 work_rot[4];
    EffectW34EVec4 scale;
    EffectW34EVec4 color;
    f32 zero;

    memset(work_pos, 0, sizeof(work_pos));
    work_pos[3] = 1.0f;
    zero = 0.0f;
    memset(work_rot, 0, sizeof(work_rot));
    work_rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_w29_b_set_spell_faction(spell, 0);
    effect_particle_extra.param_10 = zero;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.75f);
    menu_spell_get_palette_color(color.vec, 3, 0.25f);
    work_rot[3] = 1.0f;
    work_rot[2] = zero;
    work_rot[1] = zero;
    work_rot[0] = zero;
    scale.vec[0] = zero;
    scale.vec[1] = 2.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, work_rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, work_rot, scale.vec, color.vec);
}

void effect_w34_e_spell_end(EffectW34ESpell *spell) {
    spell->active_flag = 0;
    spell->timer = 1;
}
