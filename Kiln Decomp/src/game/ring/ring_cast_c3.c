/* Ring cast random spark and charge orb effect spawners (0x001A5BA0 - 0x001A5EFC). */
#include "common.h"
#include "ring/ring_cast_c.h"
#include <stdlib.h>
#include <string.h>

void ring_cast_c_spawn_random_spark(f32 *pos) {
    s32 kind_idx = rand() % 2;
    s32 kinds[2] = { 0x22, 0x57 };
    f32 emit_pos[4];
    RingCastCVec4 vel;
    RingCastCVec4 scale;
    RingCastCVec4 color;
    s32 angle_idx;
    f32 dist;

    memset(emit_pos, 0, sizeof(emit_pos));
    effect_particle_params.life = 0x3C;
    emit_pos[3] = 1.0f;
    vel = ring_glow_half_pi_rot_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 0x14;
    effect_particle_params.ctrl = 0;
    angle_idx = (s32)((PI - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * TWO_PI)) * 4096.0f / TWO_PI) & 0xFFF;
    dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 350.0f;
    emit_pos[0] = pos[0] - dist * sin_cos_table[angle_idx];
    emit_pos[1] = pos[1] + 16.0f;
    emit_pos[2] = pos[2] - dist * sin_cos_table[angle_idx + 0x400];
    scale.vec[0] = 2.0f;
    scale.vec[1] = 3.0f;
    effect_particle_extra.param_00 = 0.0f;
    effect_particle_extra.param_04 = 0.4f;
    effect_particle_extra.param_08 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    effect_spawn_particle(kinds[kind_idx], 0x14, emit_pos, vel.vec, scale.vec, color.vec);
}

void ring_cast_c_spawn_charge_orb(RingCastCSpell *spell, f32 scale) {
    f32 pos[4];
    f32 vel[4];
    RingCastCVec4 scale_vec;
    RingCastCVec4 color;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale_vec = ring_charge_orb_scale_vec4;
    color = effect_color_128_vec4;
    ring_cast_c_calc_front_pos(spell, pos);
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    if (scale > 0.95f) {
        ((volatile RingCastCParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
    }
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    Vector_Scale(color.vec, color.vec, scale);
    effect_spawn_particle(0x98, 0xA, pos, vel, scale_vec.vec, color.vec);
}
