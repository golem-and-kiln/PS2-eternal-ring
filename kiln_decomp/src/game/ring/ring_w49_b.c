/* Ring burst spell particle updater (0x001AF320 - 0x001AF653). */
#include "common.h"
#include "ring/ring_w49_b.h"
#include <stdlib.h>
#include <string.h>

void ring_w49_b_burst_spell_update(RingW49BSpell *spell) {
    f32 rot_vec[4];
    RingW49BVec4 scale;
    RingW49BVec4 color;

    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = wind_spell_unit_vec;
    color = wind_spell_white_color;
    if ((spell->sub_timer == 0) && (spell->timer < 2U)) {
        spell->timer = 1;
        return;
    }
    effect_particle_params.life = 0x64;
    effect_particle_params.fade = 0x14;
    effect_particle_extra.param_00 = 27.5f;
    effect_particle_extra.param_04 = -0.025f;
    effect_particle_extra.param_08 = DEG_TO_RAD(6.0f);
    effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 192.0f;
    scale.vec[0] = 2.0f;
    scale.vec[1] = 15.0f;
    rot_vec[0] = (spell->rot[0] + (PI / 24.0f)) - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * (PI / 12.0f));
    rot_vec[1] = (spell->rot[1] + (PI / 24.0f)) - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * (PI / 12.0f));
    effect_spawn_particle(4, 0x14, spell->pos, rot_vec, scale.vec, color.vec);

    effect_particle_extra.param_00 = 27.0f;
    effect_particle_extra.param_04 = -0.02f;
    scale.vec[2] = 4.0f;
    rot_vec[0] = (spell->rot[0] + (PI / 32.0f)) - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * (PI / 16.0f));
    rot_vec[1] = (spell->rot[1] + (PI / 32.0f)) - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * (PI / 16.0f));
    color.vec[0] = color.vec[1] = color.vec[2] = color.vec[3] = 128.0f;
    effect_spawn_particle(4, 7, spell->pos, rot_vec, scale.vec, color.vec);

    effect_particle_params.life = 0x3C;
    effect_particle_extra.param_00 = 8.0f;
    effect_particle_extra.param_10 = 0.04f;
    effect_particle_params.ctrl = effect_particle_params.fade = 0;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 3.0f;
    Vector_Copy(rot_vec, spell->rot);
    rot_vec[2] = PI - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * TWO_PI);
    color.vec[0] = color.vec[1] = color.vec[2] = 96.0f;
    color.vec[3] = 48.0f;
    effect_spawn_particle(5, 0x27, spell->pos, rot_vec, scale.vec, color.vec);
}
