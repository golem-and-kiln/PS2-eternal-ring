/* Stage particle emitter setup helper. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include <string.h>

void gfx_spawn_stage_particles_c(void) {
    f32 pos[4];
    f32 vel[4];
    GfxVec4 scale;
    GfxVec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = stage_particle_unit_scale_vec;
    color = stage_particle_neutral_color_vec;
    effect_particle_params.ctrl = 0x10000000;
    pos[0] = 0.0f;
    pos[1] = 0.0f;
    pos[2] = 0.0f;
    effect_spawn_particle(0x35, 0x11, pos, vel, &scale, &color);
}
