/* Beam and arc emitter handlers (0x00183D78 - 0x00183EDF). */
#include "common.h"
#include "effect/effect_emit_d.h"
#include "math/vec_math.h"
#include "math/vu0.h"
#include <string.h>

void effect_emit_d_beam_init(EffectEmitDSpell *spell) {
    spell->active_flag = 0;
    spell->timer = 1;
}

void effect_emit_d_beam_update(EffectEmitDSpell *spell) {
    f32 pos[4];
    EffectEmitDOwner *owner;

    memset(pos, 0, sizeof(pos));
    owner = spell->owner;
    pos[3] = 1.0f;
    if (owner != NULL && !(owner->flags & 0x80)) {
        Vector_Copy(pos, game_camera);
        effect_particle_params.life = 0xF;
        effect_particle_params.param_14 = 0x5A;
        effect_particle_params.param_18 = 0;
        effect_particle_params.fade = 1;
        effect_particle_params.param_08 = 1;
        effect_particle_params.param_0C = 1;
        effect_particle_extra.param_00 = Vec_Distance3D(pos, spell->pos);
        effect_particle_extra.param_04 = pos[0];
        effect_particle_extra.param_08 = pos[1];
        effect_particle_extra.param_0C = pos[2];
        effect_particle_extra.color[1] = 1.0f;
        effect_particle_extra.color[0] = 1.0f;
        effect_particle_extra.color[2] = 1.0f;
        effect_w29_b_spawn_spell(0x12, spell->pos, spell->rot, spell->kind, spell->flags)->meta = spell_def_table + 0x2040;
    }
}

void effect_emit_d_arc_init(EffectEmitDSpell *spell) {
    f32 rot_x;

    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    rot_x = spell->rot[0];
    spell->timer = 2;
    spell->active_flag = 1;
    spell->radius_scale = rot_x;
    spell->rot[0] = -rot_x;
}
