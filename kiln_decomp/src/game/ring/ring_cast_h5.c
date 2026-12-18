/* Ring cast orb effect spawner (part 5: 0x001A4710 - 0x001A47B0). */
#include "common.h"
#include "ring/ring_cast_h.h"
#include <string.h>

void ring_cast_h_spawn_orb_a(RingCastHSpell *spell, f32 *color) {
    f32 vel[4];
    RingCastHVec4 scale;

    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = ring_vortex_core_scale_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    effect_spawn_particle(0x8F, 0xA, spell->pos, vel, scale.vec, color);
}
