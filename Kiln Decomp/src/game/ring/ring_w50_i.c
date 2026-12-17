/* Ring spell cast flash spawner (0x001A64E8 - 0x001A65F0). */
#include "common.h"
#include "ring/ring_w50_i.h"
#include <string.h>

void ring_w50_i_spawn_cast_flash(RingW50ISpell *spell) {
    f32 vel[4];
    RingW50IVec4 scale;
    RingW50IVec4 color;

    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(vel, spell->rot);
    vel[1] += PI;
    vel[1] -= (vel[1] > PI) ? TWO_PI : ((vel[1] < -PI) ? -TWO_PI : 0.0f);
    vel[0] = vel[2] = 0.0f;
    effect_particle_params.life = 0x5A;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    ((volatile RingW50IParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
    spell->active_slot = effect_spawn_particle(0x79, 0xA, spell->pos, vel, scale.vec, color.vec);
}
