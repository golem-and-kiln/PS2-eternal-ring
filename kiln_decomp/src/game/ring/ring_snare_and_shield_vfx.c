/* Ring snare lock-ring sparks, gyro shield rings, sphere burst, and beam arc VFX. */
#include "common.h"
#include "ring/ring_snare_and_shield_vfx.h"
#include <stdlib.h>

#define RING_SNARE_RAND_SCALE (1.0f / 65536.0f)

static f32 ring_snare_shield_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

void ring_snare_vfx_spawn_node_sparks(f32 *pos) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSnareShieldVec4 scale;
    f32 color[4] = {0.0f, 0.0f, 0.0f, 128.0f};
    f32 speed;
    s32 i;

    scale = effect_scale_one_vec4;

    for (i = 0; i < 4; i++) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0xF;
        effect_particle_params.param_08 = (s32)pos[1];
        effect_particle_params.ctrl.raw = 0;

        speed = ((f32)(rand() & 0xFFFF) * RING_SNARE_RAND_SCALE * 3.0f) + 5.0f;
        effect_particle_extra.param_00 = speed;
        effect_particle_extra.param_04 = speed / -30.0f;

        effect_particle_extra.param_10 = 25.0f;
        effect_particle_extra.param_08 = (f32)(rand() & 0xFFFF) * RING_SNARE_RAND_SCALE * 3.1415927410125732f * 0.015625f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        menu_spell_get_palette_color(color, 4, 1.0f);

        scale.vec[0] = 1.5f;
        scale.vec[1] = 4.5f;
        vel[0] = 0.0f;
        vel[1] = 3.1415927410125732f - ((f32)i * 6.2831854820251465f * 0.25f);
        vel[2] = 0.0f;
        effect_spawn_particle(0xC, 0x2C, pos, vel, scale.vec, color);
    }
}

void ring_snare_vfx_spawn_lock_ring(RingSnareShieldSpell *spell) {
    f32 spark_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 node_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 front_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSnareShieldVec4 scale;
    f32 color[4] = {0.0f, 0.0f, 0.0f, 128.0f};
    f32 radial_dist;
    f32 horiz_dist;
    s32 yaw_idx;
    s32 pitch_idx;
    s32 table_idx;
    s32 i;

    scale = effect_scale_one_vec4;

    ring_cast_c_calc_front_pos(spell, front_pos);

    for (i = 0; i < 0x10; i++) {
        effect_particle_params.ctrl.raw = 0;
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.param_08 = 0xC;
        effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
        effect_particle_extra.param_00 = 32.0f;
        effect_particle_params.param_0C = (s32)((f32)(s32)spell->pos[1] + 20.0f);

        vel[0] = 1.1780972480773926f - ((f32)(rand() & 0xFFFF) * RING_SNARE_RAND_SCALE * 0.3926991f);
        vel[1] = ring_snare_shield_wrap_angle((f32)i * 6.2831854820251465f * 0.0625f);

        yaw_idx = (s32)((vel[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        pitch_idx = (s32)((vel[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        table_idx = i * 0x100;

        node_pos[0] = front_pos[0] - (sin_cos_table[table_idx] * 224.0f);
        node_pos[1] = front_pos[1] + 16.0f;
        node_pos[2] = front_pos[2] - (sin_cos_table[table_idx + 0x400] * 224.0f);

        radial_dist = effect_particle_extra.param_00 * (f32)effect_particle_params.param_08;
        horiz_dist = radial_dist * sin_cos_table[pitch_idx + 0x400];
        spark_pos[0] = node_pos[0] + (horiz_dist * sin_cos_table[yaw_idx]);
        spark_pos[1] = node_pos[1] + (radial_dist * sin_cos_table[pitch_idx]);
        spark_pos[2] = node_pos[2] + (horiz_dist * sin_cos_table[yaw_idx + 0x400]);

        scale.vec[0] = 4.0f;
        scale.vec[1] = 4.0f;
        scale.vec[2] = 3.0f;
        color[0] = 128.0f;
        color[1] = 128.0f;
        color[2] = 128.0f;
        effect_particle_extra.color[0] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        effect_spawn_particle(0x97, 0x39, spark_pos, vel, scale.vec, color);
        ring_snare_vfx_spawn_node_sparks(node_pos);
    }
}

void ring_shield_vfx_emit_gyro_rings(RingSnareShieldSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 base_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSnareShieldVec4 base_scale;
    RingSnareShieldVec4 scaled_vec;
    RingSnareShieldVec4 color;
    f32 scale_factor;

    scaled_vec = effect_scale_one_vec4;
    base_scale = effect_scale_one_vec4;
    Vector_Copy(color.vec, map_spell_trail_palette);

    scale_factor = 1.0f;
    if (spell->timer < 0x3CU) {
        scale_factor = (f32)spell->timer / 60.0f;
    }

    base_rot[0] = 3.1415927410125732f - ((f32)(game_frame_counter & 0x7FU) * 6.2831854820251465f * 0.0078125f);
    base_rot[1] = 3.1415927410125732f - (((f32)(game_frame_counter % 160U) * 6.2831854820251465f) / 160.0f);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.raw = 0;
    Vector_Copy(vel, base_rot);
    Vector_Scale(scaled_vec.vec, base_scale.vec, (sin_cos_table[(game_frame_counter * 12U) & 0xFFFU] * 0.2f * scale_factor) + scale_factor);
    effect_spawn_particle(0x17, 0xA, spell->pos, vel, scaled_vec.vec, color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    vel[0] = 1.5707963705062866f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    Vector_Add(vel, vel, base_rot);
    vel[0] = ring_snare_shield_wrap_angle(vel[0]);
    Vector_Scale(scaled_vec.vec, base_scale.vec, (sin_cos_table[(game_frame_counter * 6U) & 0xFFFU] * 0.2f * scale_factor) + scale_factor);
    effect_spawn_particle(0x17, 0xA, spell->pos, vel, scaled_vec.vec, color.vec);

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    vel[0] = 0.0f;
    vel[1] = 1.5707963705062866f;
    vel[2] = 0.0f;
    Vector_Add(vel, vel, base_rot);
    vel[0] = ring_snare_shield_wrap_angle(vel[0]);
    Vector_Scale(scaled_vec.vec, base_scale.vec, (sin_cos_table[(game_frame_counter * 8U) & 0xFFFU] * 0.2f * scale_factor) + scale_factor);
    effect_spawn_particle(0x17, 0xA, spell->pos, vel, scaled_vec.vec, color.vec);
}

void ring_shield_vfx_spawn_sphere_burst(RingSnareShieldSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSnareShieldVec4 scale;
    RingSnareShieldVec4 color;
    s32 i;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.fade = 0xF;
    effect_particle_params.life = 0x28;
    effect_particle_extra.param_00 = 20.0f;
    effect_particle_extra.param_04 = 0.25f;
    effect_particle_extra.param_08 = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.35f);
    menu_spell_get_palette_color(color.vec, 4, 0.75f);
    scale.vec[0] = 1.0f;
    scale.vec[1] = 0.0f;

    for (i = 0x3F; i >= 0; i--) {
        vel[0] = 1.5707963705062866f - ((f32)(rand() & 0xFFFF) * RING_SNARE_RAND_SCALE * 3.1415927410125732f);
        vel[1] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * RING_SNARE_RAND_SCALE * 6.2831854820251465f);
        effect_spawn_particle(2, 0x15, spell->pos, vel, scale.vec, color.vec);
    }

    effect_particle_extra.param_10 = 0.0f;
    effect_particle_params.life = 0xF;
    effect_particle_params.fade = 8;
    effect_particle_params.ctrl.raw = 0x10;
    effect_particle_extra.color[2] = 128.0f;
    effect_particle_extra.color[0] = 96.0f;
    effect_particle_extra.color[1] = 0.0f;
    color.vec[0] = 32.0f;
    color.vec[1] = 0.0f;
    color.vec[2] = 96.0f;
    vel[0] = 0.0f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;

    scale.vec[0] = 0.0f;
    scale.vec[1] = 2.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, vel, scale.vec, color.vec);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, vel, scale.vec, color.vec);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, vel, scale.vec, color.vec);
}

void ring_shield_vfx_emit_beam_arc(f32 *pos, f32 *vel, f32 *target_pos) {
    RingSnareShieldVec4 scale;
    RingSnareShieldVec4 color;
    f32 dist;

    scale = effect_scale_one_vec4;
    color = player_burst_spark_color_vec4;
    dist = Vec_Distance3D(pos, target_pos);
    effect_particle_extra.param_00 = dist;
    if (dist < 50.0f) {
        return;
    }

    effect_particle_extra.param_04 = target_pos[0];
    effect_particle_extra.param_08 = target_pos[1];
    effect_particle_extra.param_0C = target_pos[2];
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.param_08 = 1;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x5F;
    effect_particle_params.param_18 = 0;
    effect_particle_params.ctrl.raw = 0;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.5f;
    menu_spell_get_palette_color(color.vec, 9, 2.0f);
    effect_spawn_particle(0xB, 0x2B, pos, vel, scale.vec, color.vec);
}
