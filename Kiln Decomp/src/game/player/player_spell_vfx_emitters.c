/* Player spell burst rings, lightning arcs, flare halos, turn roll, aura bursts, and rising sparks. */
#include "common.h"
#include "player/player_spell_vfx_emitters.h"
#include <math.h>
#include <stdlib.h>

void player_emit_shockwave_ring_burst(PlayerVfxSpellSlot *spell) {
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerVfxVec4 scale;
    PlayerVfxVec4 color;
    s32 i;
    f32 phase_frac;
    f32 jitter_frac;

    scale = effect_scale_one_vec4;
    color = player_burst_spark_color_vec4;

    effect_particle_params.tag.words.life = 0xC;
    effect_particle_params.tag.words.fade = 2;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 7.2f;
    effect_spawn_particle(0x22, 0x10, spell->pos, spawn_rot, scale.vec, color.vec);

    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.tag.words.life = 0xF;
    effect_particle_params.ctrl |= 0x00040000U;
    effect_particle_params.tag.words.fade = 5;
    effect_particle_extra.param_00 = 10.0f;

    spawn_rot[0] = 0.0f;
    spawn_rot[1] = 0.0f;
    spawn_rot[3] = 1.0f;
    scale.vec[0] = 1.0f;
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;
    scale.vec[3] = 1.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);

    for (i = 0; i < 6; i += 1) {
        phase_frac = (f32)i / 6.0f;
        jitter_frac = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5235988f;
        spawn_rot[2] = ((phase_frac + jitter_frac) * 6.2831854820251465f) + -1.5707963705062866f;
        effect_spawn_particle(0xC, 0xC, spell->pos, spawn_rot, scale.vec, color.vec);
    }
}

void player_emit_arc_lightning_bolt(PlayerVfxSpellSlot *spell, f32 *pos_a, f32 *pos_b, f32 radius) {
    PlayerVfxVec4 scale;
    PlayerVfxVec4 color;
    f32 arc_dist;
    f32 bolt_width;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    arc_dist = Vec_Distance3D(pos_a, pos_b);
    effect_particle_extra.param_00 = arc_dist;
    if (arc_dist < 50.0f) {
        return;
    }

    effect_particle_extra.param_04 = pos_b[0];
    effect_particle_extra.param_08 = pos_b[1];
    effect_particle_extra.param_0C = pos_b[2];
    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.life = 1;
    effect_particle_params.tag.words.fade = 0;
    effect_particle_params.param_08 = 2;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x5F;
    effect_particle_params.param_18 = 0;

    bolt_width = (radius * 0.15f) / 5.0f;
    scale.vec[0] = bolt_width;
    scale.vec[1] = bolt_width;
    scale.vec[2] = radius * 0.0625f;
    menu_spell_get_palette_color(color.vec, 4, 2.0f);
    effect_spawn_particle(0xB, 0x2B, pos_a, spell->rot, scale.vec, color.vec);
}

void player_emit_flare_core_halo(f32 *pos, f32 *rot, f32 *scale_pair, f32 alpha) {
    f32 scale_small[4];
    f32 scale_large[4];
    f32 color[4];
    f32 inner_scale;
    f32 outer_scale;

    inner_scale = scale_pair[0];
    scale_small[0] = inner_scale;
    scale_small[1] = inner_scale;
    scale_small[2] = inner_scale;
    scale_small[3] = 1.0f;

    outer_scale = scale_pair[1];
    scale_large[0] = outer_scale;
    scale_large[1] = outer_scale;
    scale_large[2] = outer_scale;
    scale_large[3] = 1.0f;

    color[0] = 128.0f;
    color[1] = 128.0f;
    color[2] = 128.0f;
    color[3] = alpha;

    effect_particle_params.tag.words.life = 1;
    effect_particle_params.tag.words.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    rot[2] = (f32)(player_flare_spin_half_dp -
                   (((f64)(f32)(game_frame_counter & 7U) * 0.125) * player_flare_spin_period_dp));
    menu_spell_get_palette_color(color, 8, 1.0f);
    effect_spawn_particle(0xD, 9, pos, rot, scale_large, color);

    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.life = 1;
    effect_particle_params.tag.words.fade = 0;
    rot[2] = (f32)(player_flare_core_spin_half_dp -
                   (((f64)(f32)(game_frame_counter & 7U) * 0.125) * player_flare_core_spin_period_dp));
    Vector_Scale(scale_small, scale_small, 0.25f);
    effect_spawn_particle(0x8B, 0xA, pos, rot, scale_small, color);
}

void player_spell_update_turn_roll(PlayerVfxSpellSlot *spell) {
    f32 yaw_delta;

    yaw_delta = spell->prev_yaw - spell->rot[1];
    if (yaw_delta > 3.1415927410125732f) {
        yaw_delta -= 6.2831854820251465f;
    } else if (yaw_delta < -3.1415927410125732f) {
        yaw_delta -= -6.2831854820251465f;
    }

    spell->prev_yaw = spell->rot[1];
    spell->rot[2] = (spell->rot[2] * 0.9f) + (2.0f * yaw_delta);
}

void player_emit_aura_burst_particles(PlayerVfxSpellSlot *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerVfxVec4 scale;
    PlayerVfxVec4 color;
    f32 orbit_radius;
    f32 horiz_radius;
    s32 i;

    rand();
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    if (spell->timer == 0x3CU) {
        for (i = 2; i >= 0; i -= 1) {
            effect_particle_extra.color[1] = 124.0f;
            effect_particle_extra.color[2] = 108.0f;
            scale.vec[1] = 8.0f;
            effect_particle_params.tag.words.life = 0x1C;
            effect_particle_params.tag.words.fade = 0x14;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            effect_particle_extra.color[0] = 128.0f;
            scale.vec[0] = 0.0f;
            spawn_rot[0] = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927410125732f) +
                                 player_aura_pitch_offset_dp);
            spawn_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) +
                           -3.1415927410125732f;
            spawn_rot[2] = 0.0f;
            color.vec[2] = 0.0f;
            color.vec[1] = 0.0f;
            color.vec[0] = 0.0f;
            effect_spawn_particle(0x29, 0x12, spell->pos, spawn_rot, scale.vec, color.vec);
        }
    }

    if (spell->timer == 0x2DU) {
        for (i = 0x1F; i >= 0; i -= 1) {
            effect_particle_params.tag.words.life = 0x60;
            effect_particle_params.tag.words.fade = 0x20;
            effect_particle_params.param_08 = 0;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.param_10 = 0.08f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;
            effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f) + 4.0f;
            spawn_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * player_aura_ring_pitch_span_dp) +
                                 player_aura_ring_pitch_base_dp);
            spawn_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) +
                           -3.1415927410125732f;
            scale.vec[2] = 4.0f;
            scale.vec[1] = 4.0f;
            scale.vec[0] = 4.0f;
            color.vec[2] = 192.0f;
            color.vec[1] = 192.0f;
            color.vec[0] = 192.0f;
            effect_spawn_particle(0x22, 0x20, spell->pos, spawn_rot, scale.vec, color.vec);
        }
    }

    if (spell->timer >= 0x23U && (game_frame_counter & 1U) == 0U) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 18.0f) + 8.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_params.tag.words.fade = 0xA;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 144.0f;
        effect_particle_extra.color[2] = 96.0f;
        effect_particle_extra.param_10 = 0.0f;
        color.vec[0] = 96.0f;
        color.vec[1] = 108.0f;
        color.vec[2] = 32.0f;

        Vector_Copy(spawn_pos, spell->pos);
        spawn_rot[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f;
        spawn_rot[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f;
        orbit_radius = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f) + 32.0f;
        scale.vec[2] = orbit_radius;
        horiz_radius = orbit_radius * cosf(spawn_rot[0]);
        spawn_pos[0] -= horiz_radius * sinf(spawn_rot[1]);
        spawn_pos[1] -= orbit_radius * sinf(spawn_rot[0]);
        spawn_pos[2] -= horiz_radius * cosf(spawn_rot[1]);

        effect_particle_params.tag.words.life = (rand() % 5) + 0xF;
        effect_spawn_particle(1, 0x10, spawn_pos, spawn_rot, scale.vec, color.vec);
    }
}

void player_emit_pillar_rising_sparks(PlayerVfxSpellSlot *spell, s32 timer) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerVfxVec4 scale;
    PlayerVfxVec4 color;
    f32 ratio;
    f32 radius;
    f32 spark_scale;
    s32 angle_idx;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    angle_idx = rand() % 0x1000;
    ratio = (f32)timer / 180.0f;
    spark_scale = (ratio * 10.0f) + 3.0f;
    radius = ratio * 350.0f;

    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[2] -= radius * sin_cos_table[angle_idx + 0x400];
    spawn_pos[0] -= radius * sin_cos_table[angle_idx];
    spawn_vel[0] = 1.5707963705062866f;
    spawn_vel[1] = 0.0f;
    spawn_vel[2] = 0.0f;

    effect_particle_extra.param_00 = spark_scale;
    effect_particle_params.tag.words.fade = 0xF;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.1f;
    effect_particle_extra.param_08 = 0.09817477f;
    effect_particle_params.tag.words.life = (timer / 6) + 0x1E;

    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    effect_spawn_particle(0x21, 0x14, spawn_pos, spawn_vel, scale.vec, color.vec);
}
