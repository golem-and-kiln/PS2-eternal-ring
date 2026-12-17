/* Spiral vortex spell lightning arcs, stacked rotating rings, core pillar, and detonation flash VFX. */
#include "common.h"
#include "ring/ring_spiral_vortex_fx.h"
#include <stdlib.h>

#define RING_SPIRAL_RAND_UNIT_SCALE (1.0f / 65536.0f)
#define RING_SPIRAL_PI 3.1415927410125732f
#define RING_SPIRAL_TWO_PI 6.2831854820251465f

static f32 ring_spiral_rand_unit(void) {
    return (f32)(rand() & 0xFFFF) * RING_SPIRAL_RAND_UNIT_SCALE;
}

static s32 ring_spiral_angle_to_idx(f32 angle) {
    return (s32)((angle * 4096.0f) / RING_SPIRAL_TWO_PI) & 0xFFF;
}

static void ring_spiral_emit_flash_pair(RingSpiralVortexSpell *spell, f32 *rot, RingSpiralVortexVec4 *scale,
                                        RingSpiralVortexVec4 *color, s32 type_a, s32 life, s32 palette_index,
                                        s32 use_flag_18, f32 scale_first, f32 scale_second) {
    effect_particle_params.life = life;
    effect_particle_params.fade = 0xA;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_params.ctrl.raw = 0;
    if (use_flag_18 != 0) {
        effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    }

    menu_spell_get_palette_color(effect_particle_extra.color, palette_index, 1.0f);
    menu_spell_get_palette_color(color->vec, palette_index, 1.5f);

    scale->vec[0] = 0.0f;
    scale->vec[1] = scale_first;
    effect_spawn_particle(type_a, 0x12, spell->pos, rot, scale->vec, color->vec);

    scale->vec[0] = 0.0f;
    scale->vec[1] = scale_second;
    effect_spawn_particle(type_a, 0x12, spell->pos, rot, scale->vec, color->vec);
}

void ring_spiral_vortex_emit_lightning_arc(RingSpiralVortexSpell *spell, f32 radius_scale) {
    f32 arc_start[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 arc_end[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 arc_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spawn_radius;
    f32 yaw_offset;
    f32 pitch_offset;
    f32 seg_len;
    f32 horiz_step;
    f32 cos_yaw;
    f32 sin_yaw;
    s32 yaw_idx;
    s32 pitch_idx;

    spawn_radius = radius_scale * 512.0f;
    yaw_offset = ring_spiral_rand_unit() * RING_SPIRAL_TWO_PI;
    yaw_idx = ring_spiral_angle_to_idx(yaw_offset);

    Vector_Copy(arc_start, spell->pos);
    arc_start[1] -= 1024.0f;

    arc_rot[0] = -0.7853982f;
    arc_rot[1] = RING_SPIRAL_PI - yaw_offset;
    arc_rot[2] = 0.0f;

    cos_yaw = sin_cos_table[yaw_idx + 0x400];
    sin_yaw = sin_cos_table[yaw_idx];
    seg_len = (ring_spiral_rand_unit() * 256.0f) + 384.0f;

    arc_start[0] -= spawn_radius * cos_yaw;
    arc_start[2] -= spawn_radius * sin_yaw;

    horiz_step = seg_len * sin_cos_table[0x1200];
    arc_end[0] = arc_start[0] - (horiz_step * cos_yaw);
    arc_end[1] = arc_start[1] - (seg_len * sin_cos_table[0xE00]);
    arc_end[2] = arc_start[2] - (horiz_step * sin_yaw);
    ring_shield_vfx_emit_beam_arc(arc_start, arc_rot, arc_end);

    Vector_Copy(arc_start, arc_end);
    pitch_offset = ring_spiral_rand_unit() * 0.3926991f;
    arc_rot[0] = -1.3744468688964844f - pitch_offset;
    pitch_idx = ring_spiral_angle_to_idx(pitch_offset);

    horiz_step = sin_cos_table[pitch_idx + 0x400] * 1024.0f;
    arc_end[0] = arc_start[0] - (horiz_step * cos_yaw);
    arc_end[1] = arc_start[1] - (sin_cos_table[pitch_idx] * 1024.0f);
    arc_end[2] = arc_start[2] - (horiz_step * sin_yaw);
    ring_shield_vfx_emit_beam_arc(arc_start, arc_rot, arc_end);

    if (!(game_frame_counter & 7U)) {
        sound_ops_a_play_se_3d(0x20A, 0x3E0050, arc_start, 2560.0f);
    }
}

void ring_spiral_vortex_emit_outer_column(RingSpiralVortexSpell *spell, f32 scale_factor, f32 color_scale) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSpiralVortexVec4 scale;
    RingSpiralVortexVec4 color;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;

    scale = ring_vortex_pillar_scale_vec4;
    color = effect_color_128_vec4;
    Vector_Scale(scale.vec, scale.vec, scale_factor);
    Vector_Scale(color.vec, color.vec, color_scale);

    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[1] -= (scale_factor * 480.0f * 0.9f) + 1024.0f;
    rot[0] = 0.0f;
    rot[1] = RING_SPIRAL_PI - ((f32)(game_frame_counter & 0x1FFU) * RING_SPIRAL_TWO_PI * 0.001953125f);
    rot[2] = 0.0f;
    effect_spawn_particle(0x8B, 0xA, spawn_pos, rot, scale.vec, color.vec);
}

void ring_spiral_vortex_emit_stacked_rings(RingSpiralVortexSpell *spell, f32 scale_factor, f32 color_scale) {
    static const RingSpiralVortexRingLayer layers[8] = {
        {512U, 512.0f, 1},
        {448U, 384.0f, 0},
        {384U, 384.0f, 1},
        {320U, 384.0f, 0},
        {250U, 384.0f, 1},
        {250U, 384.0f, 0},
        {250U, 384.0f, 1},
        {250U, 384.0f, 0},
    };
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSpiralVortexVec4 scale;
    RingSpiralVortexVec4 color;
    f32 spin_angle;
    s32 i;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;

    scale = ring_vortex_core_scale_vec4;
    color = effect_color_255_128_vec4;
    Vector_Scale(scale.vec, scale.vec, scale_factor);
    Vector_Scale(color.vec, color.vec, color_scale);

    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[1] -= 1024.0f;

    for (i = 0; i < 8; i++) {
        if (i > 0) {
            Vector_Scale(scale.vec, scale.vec, 1.25f);
        }
        spin_angle = ((f32)(game_frame_counter % layers[i].period) * RING_SPIRAL_TWO_PI) / layers[i].divisor;
        rot[0] = 0.0f;
        rot[1] = layers[i].reverse_spin ? (RING_SPIRAL_PI - spin_angle) : (spin_angle + (-RING_SPIRAL_PI));
        rot[2] = 0.0f;
        effect_spawn_particle(0x93, 0xA, spawn_pos, rot, scale.vec, color.vec);
    }
}

void ring_spiral_vortex_spawn_core_pillar(RingSpiralVortexSpell *spell) {
    f32 rot[4];
    RingSpiralVortexVec4 scale;
    RingSpiralVortexVec4 color;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
    effect_particle_params.life = 0x5A;
    effect_particle_params.fade = 0;

    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;

    rot[0] = 0.0f;
    rot[1] = spell->rot[1];
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    spell->active_slot = effect_spawn_particle(0x78, 0xA, spell->pos, rot, scale.vec, color.vec);
}

void ring_spiral_vortex_spawn_detonate_flash(RingSpiralVortexSpell *spell) {
    f32 rot[4];
    RingSpiralVortexVec4 scale;
    RingSpiralVortexVec4 color;

    rot[0] = 0.0f;
    rot[1] = spell->rot[1];
    rot[2] = 0.0f;
    rot[3] = 1.0f;

    scale = player_burst_flash_scale_vec4;
    color = player_burst_flash_color_vec4;

    ring_spiral_emit_flash_pair(spell, rot, &scale, &color, 0x94, 0x5A, 4, 1, 10.0f, 7.0f);
    ring_spiral_emit_flash_pair(spell, rot, &scale, &color, 0x23, 0x28, 5, 0, 9.0f, 12.0f);
}
