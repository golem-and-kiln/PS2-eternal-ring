/* Beam emitter and floor spell lifecycle helpers (0x0018C938 - 0x0018CACF). */
#include "common.h"
#include "effect/effect_w31_h.h"
#include <string.h>

void effect_w31_h_beam_emitter_init(EffectW31HSpell *spell) {
    EffectW31HVec4 scale;
    EffectW31HVec4 color;

    scale = effect_scale_one_vec4;
    color = effect_color_127_128_vec4;
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    spell->max_timer = 0;
    spell->timer = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0x01000000;
    spell->state.particle = effect_spawn_particle(spell->sub_timer, 0xE, spell->pos, spell->rot, scale.vec, color.vec);
    spell->active_flag = 0;
}

void effect_w31_h_beam_emitter_update(EffectW31HSpell *spell) {
    EffectW31HParticle *particle = spell->state.particle;

    if (spell->max_timer != 0) {
        particle->active = 0;
        spell->timer = 1;
    } else {
        spell->timer = 2;
    }
}

void effect_w31_h_clear_active_flag(EffectW31HSpell *spell) {
    spell->active_flag = 0;
}

void effect_w31_h_noop(EffectW31HSpell *spell) {
    (void)spell;
}

void effect_w31_h_floor_spell_init(EffectW31HSpell *spell) {
    f32 work_pos[4];
    f32 floor_y;

    memset(work_pos, 0, sizeof(work_pos));
    work_pos[3] = 1.0f;
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    Vector_Copy(work_pos, spell->pos);
    work_pos[1] -= 96.0f;
    if (effect_w29_b_check_floor(work_pos, &floor_y) != 0) {
        spell->active = 0;
    }
    spell->pos[1] = floor_y;
    spell->timer = 0x190;
    spell->max_timer = 0x190;
    spell->sub_timer = 0;
    spell->state.life = 0;
    spell->active_flag = 1;
}
