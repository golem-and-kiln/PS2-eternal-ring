/* Ring burst spell state handlers, floor ripple particle spawner, and homing/lobbed projectile updates. */
#include "common.h"
#include "ring/ring_projectile_and_burst_spells.h"
#include <stdlib.h>

#define RING_BURST_PI 3.1415927410125732f
#define RING_BURST_TWO_PI 6.2831854820251465f
#define RING_BURST_HALF_PI 1.5707963705062866f
#define RING_BURST_RAND_UNIT_SCALE (1.0f / 65536.0f)

void ring_spawn_floor_reflect_particle(RingBurstSpell *spell) {
    RingBurstVec4 scale;
    RingBurstVec4 color;
    f32 floor_y;
    f32 rot_y;

    scale = ring_floor_ripple_scale_vec4;
    color = wind_spell_gray_color;

    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x20;
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl.raw = 0U;

    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.param_0C = (s32)((f32)(s32)floor_y - 25.0f);
    } else {
        effect_particle_params.param_0C = 0xF423F;
    }

    effect_particle_extra.color[0] = 2.0f;
    effect_particle_extra.param_00 = 4.0f;
    effect_particle_extra.param_10 = 0.0f;
    effect_particle_extra.color[2] = 2.0f;
    effect_particle_extra.color[1] = 2.0f;

    rot_y = spell->rot[1] + RING_BURST_PI;
    spell->rot[0] = -spell->rot[0];
    if (rot_y > RING_BURST_PI) {
        rot_y -= RING_BURST_TWO_PI;
    } else if (rot_y < -RING_BURST_PI) {
        rot_y -= -RING_BURST_TWO_PI;
    }
    spell->rot[1] = rot_y;

    effect_spawn_particle(0x5E, 0x21, spell->pos, spell->rot, scale.vec, color.vec);
}

void ring_burst_spell_charge_state(RingBurstSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 2;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0x65;
        spell->timer = 0x65U;
    }
}

void ring_burst_spell_fly_state(RingBurstSpell *spell) {
    f32 work_vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBurstVec4 scale;
    RingBurstVec4 color;
    s32 hit_flags;
    f32 frame_phase;

    scale = ring_bolt_trail_scale_vec4;
    color = ring_burst_cyan_tint_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    hit_flags = effect_check_spell_hit(spell, 2, 0.0f);
    switch (hit_flags) {
    case 0x200:
        effect_w29_b_max_actor_rank(spell->target, 0x258);
        /* fallthrough */
    case 1:
        sound_ops_a_play_se_3d(0x205, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x3DU;
        spell->state = 2;
        spell->active_flag = 0;
        return;
    case 0:
        break;
    case 0x100:
    default:
        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.fade = 0;

    frame_phase = (f32)(game_frame_counter & 0x3FU);
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_vel[0] = RING_BURST_PI - ((frame_phase * RING_BURST_TWO_PI) * 0.015625f);
    effect_spawn_particle(0x1C, 0xA, spell->pos, work_vel, scale.vec, color.vec);

    work_vel[0] = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    effect_spawn_particle(0x22, 9, spell->pos, work_vel, scale.vec, color.vec);
    effect_spawn_particle(0x22, 9, spell->pos, work_vel, scale.vec, color.vec);
}

void ring_burst_spell_detonate_state(RingBurstSpell *spell) {
    f32 work_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 work_vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingBurstVec4 scale;
    RingBurstVec4 color;
    f32 probe_radius;
    f32 ring_progress;
    f32 fade_scale;
    f32 start_cut;
    f32 ring_width;
    f32 ring_scale;

    ring_progress = ((f32)(spell->timer % 10U) * 0.025f) - 1.0f;

    scale = wind_spell_unit_vec;
    color = ring_burst_cyan_tint_vec4;

    if (spell->timer == 0x3CU) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    fade_scale = 1.0f;
    if (spell->timer < 0xBU) {
        fade_scale = (f32)spell->timer / 10.0f;
    }

    if (spell->timer >= 0x32U) {
        start_cut = 1.0f - ((2.0f * (f32)(0x3CU - spell->timer)) / 10.0f);
    } else {
        start_cut = -1.0f;
    }

    if (spell->timer == 0x3CU) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F9, 0x410050, spell->pos, 2560.0f);
    } else if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }

    if ((ui_menu_effect_probe_max_c(spell, &probe_radius) != 0) ||
        (effect_w33_c_follow_target_center(spell) != 0)) {
        spell->timer = 1U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
        return;
    }

    while (ring_progress < 1.0f) {
        if (ring_progress < start_cut) {
            ring_progress += 0.25f;
        } else {
            ring_width = ui_menu_effect_sin_acos_c(ring_progress);
            ring_scale = probe_radius * ring_width;

            effect_particle_params.life = 1;
            effect_particle_params.fade = 0;
            effect_particle_params.ctrl.raw = 0U;

            work_vel[0] = RING_BURST_HALF_PI;
            work_vel[1] = 0.0f;
            work_vel[2] = 0.0f;
            scale.vec[0] = ring_scale;
            scale.vec[1] = ring_scale;
            scale.vec[2] = ring_scale;

            Vector_Copy(work_pos, spell->pos);
            work_pos[1] -= (ring_progress * probe_radius) * 25.0f;
            ring_progress += 0.25f;

            Vector_Scale(color.vec, color.vec, fade_scale);
            effect_spawn_particle(0x17, 0xA, work_pos, work_vel, scale.vec, color.vec);
        }
    }

    if ((spell->timer & 3U) == 0U) {
        s32 spark_life_scale;

        effect_particle_extra.param_00 = 0.0f;
        effect_particle_extra.param_04 = spell->pos[0];
        effect_particle_params.ctrl.bytes[3] |= 1U;

        spark_life_scale = (s32)(probe_radius * 500.0f);
        effect_particle_params.life = 0x1E;
        effect_particle_params.param_0C = 0x1E;
        effect_particle_params.param_14 = spark_life_scale;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_10 = spark_life_scale;

        effect_particle_extra.param_08 = spell->pos[2];
        effect_particle_extra.param_0C = 0.3926991f;
        effect_particle_extra.param_10 = probe_radius * -3.0f;
        effect_particle_extra.color[0] = ring_burst_neg_zero_bias;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        work_vel[0] = 0.0f;
        work_vel[1] = ((f32)(rand() & 0xFFFF) * RING_BURST_RAND_UNIT_SCALE) * RING_BURST_TWO_PI;
        Vector_Copy(work_pos, spell->pos);
        work_pos[1] += (ring_progress * probe_radius) * 25.0f;
        menu_spell_get_palette_color(color.vec, 4, 0.75f);
        effect_spawn_particle(0x39, 0x2A, work_pos, work_vel, scale.vec, color.vec);
    }
}

void ring_bolt_spell_update(RingBurstSpell *spell) {
    RingBurstVec4 scale;
    RingBurstVec4 color;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        sound_ops_a_play_se_3d(0x1772, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 1U;
        return;
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.bytes[2] |= 0x10U;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_spawn_particle(0x8D, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void ring_lob_spell_init(RingBurstSpell *spell) {
    spell->vel[0] = 25.0f;
    spell->active_flag = 1;
    spell->orb_size = 1.0f;
    spell->timer = 0x12CU;
    spell->vel[1] = 0.0f;
}

void ring_lob_spell_update(RingBurstSpell *spell) {
    RingBurstVec4 scale;
    RingBurstVec4 color;
    s32 move_result;

    scale = ring_lob_trail_scale_vec4;
    color = ring_lob_trail_color_vec4;

    if (spell->timer == 0x12CU) {
        ring_w33_a_set_launch_vel(spell);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    move_result = effect_spell_gravity_move_funcs[0](spell);
    if (move_result == 2) {
        sound_ops_a_play_se_3d(0x1773, 0x500040, spell->pos, 2560.0f);
        spell->timer = 1U;
        return;
    }

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        sound_ops_a_play_se_3d(0x1773, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 1U;
        return;
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.bytes[2] |= 0x10U;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_spawn_particle(0x8E, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void ring_arc_orb_spell_init(RingBurstSpell *spell) {
    spell->orb_size = 0.16f;
    spell->active_flag = 1;
    spell->orb_alpha = 1.0f;
    spell->timer = 0x78U;
    spell->vel[1] = 0.0f;
}
