/* Ring wave and spark spell initializers, state updates, and particle emitters. */
#include "common.h"
#include "ring/ring_wave_and_spark_spells.h"
#include <stdlib.h>

#define RING_WAVE_RAND_UNIT_SCALE (1.0f / 65536.0f)

void ring_wave_spell_init(RingWaveSparkSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->timer = 0xAU;
    spell->sub_timer = 0;
    spell->state = 0;
}

void ring_wave_spell_charge_state(RingWaveSparkSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
    }
}

void ring_wave_spell_active_state(RingWaveSparkSpell *spell) {
    f32 rot_vec[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingWaveSparkVec4 scale;
    RingWaveSparkVec4 color;
    s32 hit_flags;
    f32 frame_phase;

    scale = ring_bolt_trail_scale_vec4;
    color = ring_wave_tint_color_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    hit_flags = effect_check_spell_hit(spell, 2, 0.0f);
    switch (hit_flags) {
    case 0:
        break;
    case 1:
    case 0x200:
        if (ui_menu_effect_check_target_flag20(spell) == 0) {
            sound_ops_a_play_se_3d(0x205, 0x3C006C, spell->pos, 2560.0f);
            spell->timer = 0x79U;
            spell->state = 2;
            spell->active_flag = 0;
        } else {
            spell->timer = 1U;
        }
        return;
    default:
        spell->timer = 1U;
        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    frame_phase = (f32)(game_frame_counter & 0x3FU);
    rot_vec[1] = 0.0f;
    rot_vec[2] = 0.0f;
    rot_vec[0] = 3.1415927410125732f - ((frame_phase * 6.2831854820251465f) * 0.015625f);
    effect_spawn_particle(0x1C, 0xA, spell->pos, rot_vec, scale.vec, color.vec);

    rot_vec[0] = 0.0f;
    menu_spell_get_palette_color(color.vec, 0, 1.0f);
    effect_spawn_particle(0x22, 9, spell->pos, rot_vec, scale.vec, color.vec);
    effect_spawn_particle(0x22, 9, spell->pos, rot_vec, scale.vec, color.vec);
}

void ring_wave_spell_burst_state(RingWaveSparkSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingWaveSparkVec4 scale;
    RingWaveSparkVec4 color;
    f32 probe_radius;
    f32 ring_progress;
    f32 fade_scale;
    f32 start_cut;
    f32 spark_scale;

    ring_progress = ((f32)(spell->timer % 10U) * 0.025f) - 1.0f;
    scale = wind_spell_unit_vec;
    color = ring_wave_tint_color_vec4;

    if (spell->timer == 0x78U) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    fade_scale = 1.0f;
    if (spell->timer < 0x1FU) {
        fade_scale = (f32)spell->timer / 30.0f;
    }

    if (spell->timer >= 0x5AU) {
        start_cut = 1.0f - ((2.0f * (f32)(0x78U - spell->timer)) / 30.0f);
    } else {
        start_cut = -1.0f;
    }

    if ((ui_menu_effect_probe_max_b(spell, &probe_radius) != 0) ||
        (effect_w33_c_follow_target_center(spell) != 0)) {
        spell->timer = 1U;
        return;
    }

    while (ring_progress < 1.0f) {
        if (ring_progress < start_cut) {
            ring_progress += 0.25f;
        } else {
            f32 ring_width = ui_menu_effect_sin_acos_b(ring_progress);
            f32 ring_scale = probe_radius * ring_width;

            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl = 0;
            vel_rot[0] = 1.5707963705062866f;
            vel_rot[1] = 0.0f;
            vel_rot[2] = 0.0f;
            scale.vec[0] = ring_scale;
            scale.vec[1] = ring_scale;
            scale.vec[2] = ring_scale;
            Vector_Copy(spawn_pos, spell->pos);
            spawn_pos[1] -= (ring_progress * probe_radius) * 25.0f;
            ring_progress += 0.25f;
            Vector_Scale(color.vec, color.vec, fade_scale);
            effect_spawn_particle(0x17, 0xA, spawn_pos, vel_rot, scale.vec, color.vec);
        }
    }

    rand();
    effect_particle_params.life = 0x1E;
    effect_particle_params.fade = 0xA;
    effect_particle_extra.param_00 = probe_radius * (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) + 1.0f);
    effect_particle_extra.param_04 = -0.03f;
    effect_particle_extra.param_08 = 0.04908738657832146f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.3f);
    menu_spell_get_palette_color(color.vec, 4, 0.0f);

    spark_scale = probe_radius * 1.5f;
    scale.vec[0] = spark_scale;
    scale.vec[1] = spark_scale;
    scale.vec[2] = spark_scale;
    vel_rot[0] = 1.5707963705062866f - (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 3.1415927410125732f);
    vel_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 6.2831854820251465f);
    vel_rot[2] = 0.0f;
    effect_spawn_particle(0x56, 0x14, spell->pos, vel_rot, scale.vec, color.vec);
}

void ring_spark_spell_charge_state(RingWaveSparkSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->max_timer = 0x8D;
        spell->timer = 0x8DU;
        sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    }
}

void ring_spark_spell_active_state(RingWaveSparkSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingWaveSparkVec4 scale;
    RingWaveSparkVec4 color;
    s32 hit_flags;
    f32 pitch_angle;
    f32 yaw_angle;
    f32 offset_dist;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 horiz_dist;
    f32 spark_scale;
    f32 aura_alpha;
    s32 i;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (spell->timer >= 0x19U) {
        hit_flags = effect_check_spell_hit(spell, 0x80, 1.0f);
        switch (hit_flags) {
        case 0:
            break;
        case 1:
        case 0x200:
            spell->timer = 0x3DU;
            spell->state = 2;
            spell->active_flag = 0;
            return;
        case 0x100:
            spell->timer = 2U;
            spell->state = 3;
            spell->active_flag = 0;
            return;
        default:
            return;
        }
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    if (spell->timer < 0x20U) {
        f32 fade_scale = (f32)spell->timer * 0.03125f;

        scale.vec[0] = fade_scale;
        scale.vec[1] = fade_scale;
        scale.vec[2] = fade_scale;
    }
    effect_spawn_particle(0x27, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    for (i = 0; i < 4; i++) {
        pitch_angle = (spell->rot[0] + 0.19634954631328583f) -
                      (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 0.3926991f);
        yaw_angle = (spell->rot[1] + 0.19634954631328583f) -
                    (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 0.3926991f);
        offset_dist = (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 32.0f) + 80.0f;
        pitch_idx = (s32)((-pitch_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        yaw_idx = (s32)(((yaw_angle + 3.1415927410125732f) * 4096.0f) / 6.2831854820251465f) & 0xFFF;

        Vector_Copy(spawn_pos, spell->pos);
        horiz_dist = offset_dist * sin_cos_table[pitch_idx + 0x400];
        spawn_pos[0] -= horiz_dist * sin_cos_table[yaw_idx];
        spawn_pos[1] -= offset_dist * sin_cos_table[pitch_idx];
        spawn_pos[2] -= horiz_dist * sin_cos_table[yaw_idx + 0x400];

        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        if (spell->timer < 0x20U) {
            spark_scale = (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 0.16f) *
                          ((f32)spell->timer * 0.03125f);
        } else {
            spark_scale = ((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 0.16f;
        }
        scale.vec[0] = spark_scale;
        scale.vec[1] = spark_scale;
        scale.vec[2] = spark_scale;
        effect_spawn_particle(0x11, 0xA, spawn_pos, spell->rot, scale.vec, color.vec);
    }

    if ((game_frame_counter & 1U) == 0U) {
        effect_particle_params.life = 0x20;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl = 0;
        aura_alpha = (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 16.0f) + 32.0f;
        color.vec[0] = 16.0f;
        color.vec[1] = 16.0f;
        color.vec[2] = 16.0f;
        scale.vec[0] = 3.0f;
        effect_particle_extra.color[0] = aura_alpha;
        effect_particle_extra.color[1] = aura_alpha;
        effect_particle_extra.color[2] = aura_alpha;
        scale.vec[1] = (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 4.0f) + 4.0f;

        pitch_angle = (spell->rot[0] + 0.3926991f) -
                      (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 0.7853982f);
        yaw_angle = ((spell->rot[1] + 0.3926991f) -
                     (((f32)(rand() & 0xFFFF) * RING_WAVE_RAND_UNIT_SCALE) * 0.7853982f)) +
                    3.1415927410125732f;
        pitch_idx = (s32)((-pitch_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        yaw_idx = (s32)((yaw_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;

        Vector_Copy(spawn_pos, spell->pos);
        horiz_dist = sin_cos_table[pitch_idx + 0x400] * 48.0f;
        spawn_pos[0] += horiz_dist * sin_cos_table[yaw_idx];
        spawn_pos[1] += sin_cos_table[pitch_idx] * 48.0f;
        spawn_pos[2] += horiz_dist * sin_cos_table[yaw_idx + 0x400];
        effect_spawn_particle(0xC, 0x10, spawn_pos, spell->rot, scale.vec, color.vec);
    }
}
