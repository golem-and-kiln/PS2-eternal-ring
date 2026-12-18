/* Sky-bolt impact burst VFX and twin-helix orbit, arc, and flare emitters. */
#include "common.h"
#include "ring/ring_bolt_and_helix_fx.h"
#include <stdlib.h>

#define RING_BOLT_RAND_SCALE (1.0f / 65536.0f)

static void ring_bolt_emit_impact_wave(RingBoltHelixSpell *spell, s32 particle_type, s32 count, s32 life, s32 fade,
                                       s32 use_flag_18, s32 color_palette, f32 speed_span, f32 speed_base,
                                       f32 size_span, f32 size_base, RingBoltHelixVec4 *scale, RingBoltHelixVec4 *color) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 yaw;
    f32 particle_size;
    s32 angle_idx;
    s32 i;

    effect_particle_params.ctrl.raw = 0;
    if (use_flag_18 != 0) {
        effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    }
    effect_particle_params.life = life;
    effect_particle_params.fade = fade;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_0C = (s32)spell->pos[1];
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color->vec, color_palette, 1.0f);

    for (i = 0; i < count; i++) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * RING_BOLT_RAND_SCALE * speed_span) + speed_base;
        vel[0] = ((f32)(rand() & 0xFFFF) * RING_BOLT_RAND_SCALE * 0.3926991f) + 0.7853982f;
        yaw = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * RING_BOLT_RAND_SCALE * 6.2831854820251465f);
        vel[1] = yaw;
        angle_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= sin_cos_table[angle_idx] * 50.0f;
        spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 50.0f;
        particle_size = ((f32)(rand() & 0xFFFF) * RING_BOLT_RAND_SCALE * size_span) + size_base;
        scale->vec[0] = particle_size;
        scale->vec[1] = particle_size;
        scale->vec[2] = particle_size;
        effect_particle_extra.param_10 = particle_size / (f32)effect_particle_params.life;
        effect_spawn_particle(particle_type, 0x20, spawn_pos, vel, scale->vec, color->vec);
    }
}

static void ring_helix_emit_arc_core(RingBoltHelixSpell *spell, f32 *pos_a, f32 *pos_b, s32 arc_param,
                                     s32 palette_index, f32 scale_x, f32 scale_y, f32 scale_z) {
    RingBoltHelixVec4 color;
    f32 scale[4];
    f32 dist;

    color = effect_color_128_vec4;
    dist = Vec_Distance3D(pos_a, pos_b);
    effect_particle_extra.param_00 = dist;
    if (dist < 50.0f) {
        return;
    }

    effect_particle_extra.param_04 = pos_b[0];
    effect_particle_extra.param_08 = pos_b[1];
    effect_particle_extra.param_0C = pos_b[2];
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.param_08 = 1;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = arc_param;
    effect_particle_params.param_18 = 0;
    scale[0] = scale_x;
    scale[1] = scale_y;
    scale[2] = scale_z;
    scale[3] = 1.0f;
    menu_spell_get_palette_color(color.vec, palette_index, 2.0f);
    effect_spawn_particle(0xB, 0x2B, pos_a, spell->rot, scale, color.vec);
}

void ring_bolt_spawn_triple_flash(RingBoltHelixSpell *spell) {
    static const f32 height_scales[3] = {10.0f, 14.0f, 10.0f};
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBoltHelixVec4 scale;
    RingBoltHelixVec4 color;
    s32 i;

    scale = effect_scale_one_vec4;
    color = player_burst_flash_color_vec4;

    Vector_Copy(spawn_pos, spell->pos);
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    effect_particle_params.life = 0x5A;
    effect_particle_params.fade = 0xA;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);

    for (i = 0; i < 3; i++) {
        spawn_pos[1] -= 64.0f;
        scale.vec[0] = 4.0f;
        scale.vec[1] = height_scales[i];
        effect_spawn_particle(0x29, 0x12, spawn_pos, vel, scale.vec, color.vec);
    }
}

void ring_bolt_spawn_impact_burst(RingBoltHelixSpell *spell) {
    RingBoltHelixVec4 scale;
    RingBoltHelixVec4 color;

    scale = player_burst_flash_scale_vec4;
    color = effect_color_128_vec4;

    ring_bolt_emit_impact_wave(spell, 0x22, 4, 0x28, 0xA, 1, 3, 16.0f, 4.0f, 5.0f, 3.0f, &scale, &color);
    ring_bolt_emit_impact_wave(spell, 0x57, 0xC, 0x50, 0xF, 0, 4, 10.0f, 10.0f, 4.0f, 2.0f, &scale, &color);
}

void ring_bolt_spawn_sky_strike(RingBoltHelixSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBoltHelixVec4 vel;
    RingBoltHelixVec4 scale;
    RingBoltHelixVec4 color;
    f32 yaw;
    f32 radius;
    s32 angle_idx;

    vel = ring_bolt_downward_rot_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.ctrl_hi_bit2 = 1;
    effect_particle_params.ctrl.bits.ctrl_hi_bit3 = 1;
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 6;

    yaw = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * RING_BOLT_RAND_SCALE * 6.2831854820251465f);
    angle_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    radius = (f32)(rand() & 0xFFFF) * RING_BOLT_RAND_SCALE * 350.0f;

    spawn_pos[0] = spell->pos[0] - (radius * sin_cos_table[angle_idx]);
    spawn_pos[1] = (f32)((f64)spell->pos[1] - 768.0);
    spawn_pos[2] = spell->pos[2] - (radius * sin_cos_table[angle_idx + 0x400]);

    effect_particle_extra.param_00 = 8.0f;
    effect_particle_extra.param_04 = 2.0f;
    effect_particle_extra.param_08 = 0.0f;
    scale.vec[0] = 2.0f;
    scale.vec[1] = 8.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 5, 0.5f);
    menu_spell_get_palette_color(color.vec, 5, 1.0f);
    effect_spawn_particle(0x25, 0x14, spawn_pos, vel.vec, scale.vec, color.vec);
}

void ring_helix_bolt_compute_orbit_points(RingBoltHelixSpell *spell, f32 *out_pos_a, f32 *out_pos_b, f32 radius) {
    f32 phase_a;
    f32 phase_b;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    s32 idx_a;
    s32 idx_b;

    phase_a = spell->orbit_phase_a + 0.02454369328916073f;
    if (phase_a > 3.1415927410125732f) {
        phase_a -= 6.2831854820251465f;
    }
    spell->orbit_phase_a = phase_a;

    phase_b = spell->orbit_phase_b - 0.05711987f;
    if (phase_b < -3.1415927410125732f) {
        phase_b += 6.2831854820251465f;
    }
    spell->orbit_phase_b = phase_b;

    idx_a = (s32)((phase_a * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    idx_b = (s32)((phase_b * 4096.0f) / 6.2831854820251465f) & 0xFFF;

    offset_x = radius * sin_cos_table[idx_a + 0x400] * sin_cos_table[idx_b];
    offset_y = radius * sin_cos_table[idx_a];
    offset_z = radius * sin_cos_table[idx_a + 0x400] * sin_cos_table[idx_b + 0x400];

    out_pos_a[0] = spell->pos[0] + offset_x;
    out_pos_a[1] = spell->pos[1] + offset_y;
    out_pos_a[2] = spell->pos[2] + offset_z;
    out_pos_b[0] = spell->pos[0] - offset_x;
    out_pos_b[1] = spell->pos[1] - offset_y;
    out_pos_b[2] = spell->pos[2] - offset_z;
}

void ring_helix_bolt_spawn_arc_segment(RingBoltHelixSpell *spell, f32 *pos_a, f32 *pos_b) {
    ring_helix_emit_arc_core(spell, pos_a, pos_b, 0x64, 9, 0.25f, 0.25f, 0.125f);
}

void ring_helix_spawn_scaled_arc_segment(RingBoltHelixSpell *spell, f32 *pos_a, f32 *pos_b, f32 radius) {
    f32 thickness;

    thickness = (radius * 0.15f) / 5.0f;
    ring_helix_emit_arc_core(spell, pos_a, pos_b, 0x5F, 5, thickness, thickness, radius * 0.0625f);
}

void ring_helix_emit_flare_pair(f32 *pos, f32 *rot, f32 *scale_pair, f32 alpha) {
    f32 scale_a[4];
    f32 scale_b[4];
    f32 color[4];

    scale_a[0] = scale_pair[0];
    scale_a[1] = scale_pair[0];
    scale_a[2] = scale_pair[0];
    scale_a[3] = 1.0f;

    scale_b[0] = scale_pair[1];
    scale_b[1] = scale_pair[1];
    scale_b[2] = scale_pair[1];
    scale_b[3] = 1.0f;

    color[0] = 128.0f;
    color[1] = 128.0f;
    color[2] = 128.0f;
    color[3] = alpha;

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    rot[2] = (f32)(ring_helix_flare_a_half_dp - ((f64)(game_frame_counter & 7U) * 0.125 * ring_helix_flare_a_period_dp));
    menu_spell_get_palette_color(color, 5, 1.0f);
    effect_spawn_particle(0xD, 9, pos, rot, scale_b, color);

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit2 = 1;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    rot[2] = (f32)(ring_helix_flare_b_half_dp - ((f64)(game_frame_counter & 7U) * 0.125 * ring_helix_flare_b_period_dp));
    Vector_Scale(scale_a, scale_a, 0.25f);
    effect_spawn_particle(0x8B, 0xA, pos, rot, scale_a, color);
}
