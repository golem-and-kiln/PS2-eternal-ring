/* Pillar spell effect active state (0x0018C030 - 0x0018C1F7). */
#include "common.h"
#include "effect/effect_w32_b.h"
#include <stdlib.h>
#include <string.h>

void effect_w32_b_pillar_active(EffectW32BSpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    EffectW32BVec4 scale;
    EffectW32BVec4 color;
    f32 cur_scale;
    f32 bright;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    cur_scale = spell->scale;
    cur_scale += (1.5f - cur_scale) * 0.03125f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    rot_vec[1] = HALF_PI;
    spell->scale = cur_scale;
    scale.vec[1] = cur_scale;
    bright = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 8.0f) + 32.0f;
    color.vec[2] = bright;
    color.vec[1] = bright;
    color.vec[0] = bright;
    effect_spawn_particle(0x2B, 0xA, spell->pos, rot_vec, scale.vec, color.vec);
    Vector_Copy(work_vec, spell->pos);
    work_vec[1] = -1.0f;
    effect_spawn_particle(0x2C, 0xA, work_vec, rot_vec, scale.vec, color.vec);
    if (spell->timer == 1) {
        spell->timer = 0x4B;
        spell->state++;
    }
}
