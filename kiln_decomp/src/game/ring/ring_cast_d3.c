/* Ring cast swirl particle, pillar burst, and aura pulse helpers. */
#include "common.h"
#include "ring/ring_cast_d.h"
#include <stdlib.h>
#include <string.h>

void ring_cast_d_spawn_swirl_particle(RingCastDSpell *spell, f32 radius) {
    f32 spawn_pos[4];
    f32 vel[4];
    RingCastDVec4 scale;
    RingCastDVec4 color;
    f32 angle;
    f32 size;
    s32 angle_idx;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x3C;
    effect_particle_extra.param_00 = 12.0f;
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = -0.15f;
    effect_particle_extra.param_08 = PI / 32.0f;
    vel[3] = 1.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 0, 2.0f);
    angle = PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI;
    angle_idx = (s32)((angle * 4096.0f) / TWO_PI) & 0xFFF;
    spawn_pos[0] = spell->pos[0] - radius * sin_cos_table[angle_idx];
    spawn_pos[1] = spell->pos[1];
    spawn_pos[2] = spell->pos[2] - radius * sin_cos_table[angle_idx + 0x400];
    vel[0] = HALF_PI - (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * (PI / 8.0f);
    size = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f + 2.0f;
    scale.vec[1] = size;
    scale.vec[0] = size;
    effect_spawn_particle(0x56, 0x14, spawn_pos, vel, scale.vec, color.vec);
}

void ring_cast_d_spawn_pillar_burst(RingCastDSpell *spell) {
    f32 spawn_pos[4];
    f32 vel[4];
    RingCastDVec4 scale;
    RingCastDVec4 color;
    f32 *spell_pos;

    spell_pos = spell->pos;
    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    effect_particle_params.life = 0x78;
    scale = player_burst_flash_scale_vec4;
    color = player_burst_flash_color_vec4;
    vel[1] = spell->rot[1];
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl = 0;
    vel[3] = 1.0f;
    vel[0] = vel[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 0, 1.5f);
    effect_particle_extra.param_00 = 10.0f;
    effect_particle_extra.param_04 = 10.0f;
    effect_particle_extra.param_08 = PI / 16.0f;
    effect_spawn_particle(0x95, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.param_08 = -PI / 16.0f;
    effect_spawn_particle(0x95, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.param_00 = 24.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 6.0f;
    effect_spawn_particle(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.param_00 = 16.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 9.0f;
    effect_spawn_particle(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.param_00 = 8.5f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 12.0f;
    effect_spawn_particle(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
}

void ring_cast_d_spawn_aura_pulse(RingCastDSpell *spell, f32 scale_factor) {
    f32 vel[4];
    RingCastDVec4 scale;
    RingCastDVec4 color;

    memset(vel, 0, sizeof(vel));
    effect_particle_params.life = 1;
    vel[3] = 1.0f;
    scale = ring_pillar_scale_eight_vec4;
    color = effect_color_255_128_vec4;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    Vector_Scale(color.vec, color.vec, scale_factor);
    effect_spawn_particle(0x96, 0xA, spell->pos, vel, scale.vec, color.vec);
}
