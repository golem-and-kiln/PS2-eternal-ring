/* Player homing flight, sky barrage strike, healing ring, and nova burst spell handlers. */
#include "common.h"
#include "player/player_sky_heal_spells.h"
#include <math.h>
#include <stdlib.h>

void player_homing_proj_fly(PlayerSkyHealSpell *spell) {
    PlayerSkyHealVec4 scale;
    PlayerSkyHealVec4 color;

    scale = player_homing_trail_scale_vec4;
    color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    switch (effect_check_spell_hit(spell, 2, 0.0416666679084301f)) {
        case 1:
        case 0x200:
            player_emit_homing_burst_ring(spell);
            player_emit_homing_impact_sparks(spell);
            sound_ops_a_play_se_3d(5, 0x3A0080, spell->pos, 2560.0f);
            break;
        case 0x100:
            player_emit_homing_ground_sparks(spell);
            spell->timer = 1U;
            break;
        case 0:
            if (spell->timer == 1U) {
                player_w35_b_emit_scatter_spark(spell);
            } else {
                effect_particle_params.ctrl = 0;
                effect_particle_params.tag.words.life = 1;
                effect_particle_params.tag.words.fade = 0;
                effect_particle_params.ctrl |= 0x00100000U;
                scale.vec[0] = 0.3f;
                scale.vec[1] = 0.3f;
                scale.vec[2] = 0.3f;
                menu_spell_get_palette_color(color.vec, 4, 1.0f);
                effect_spawn_particle(0x74, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
            }
            break;
    }
}

void player_sky_barrage_init(PlayerSkyHealSpell *spell) {
    f32 target_dist;
    ActiveActorSlot *target_actor;

    if (menu_spell_find_matching_slot(spell) == NULL) {
        target_actor = effect_find_nearest_target(&target_dist);
        if (target_actor != NULL && !(target_dist > 2048.0f)) {
            spell->target = target_actor;
            if (ring_cast_d_init_target_ground_pos(spell) == 0) {
                spell->rot[1] = 0.0f;
                spell->sub_timer = 0;
                spell->state = 0;
                spell->active_flag = 1;
                spell->rot[0] = -1.5707963705062866f;
                spell->start_y = spell->pos[1];
                spell->timer = 0x3CU;
                effect_w29_b_max_actor_mark(target_actor, 0x118);
                return;
            }
        }
    }
    spell->state = 4;
    spell->timer = 0x40U;
}

void player_sky_barrage_drop(PlayerSkyHealSpell *spell) {
    f32 beam_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 ground_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSkyHealVec4 scale;
    PlayerSkyHealVec4 color;

    scale = map_sky_burst_scale_vec4;
    color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    effect_check_spell_hit(spell, 2, 1.0f);

    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.life = 1;
    effect_particle_params.tag.words.fade = 0;
    effect_particle_params.ctrl |= 0x00100000U;
    effect_spawn_particle(0x75, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    player_emit_sky_charge_sparks(spell->pos);
    Vector_Copy(beam_pos, spell->pos);
    beam_pos[1] = spell->start_y;
    ring_pillar_vfx_emit_sky_beam(beam_pos, 0x3CU, 1.0f);

    Vector_Copy(ground_pos, spell->pos);
    ring_cast_d_snap_pos_to_ground(ground_pos);
    if (ground_pos[1] < spell->pos[1]) {
        ring_pillar_vfx_spawn_impact_burst(ground_pos);
        ring_cast_d_spawn_ripple_rings(ground_pos);
        ring_cast_d_spawn_shockwave_rings(ground_pos);
        ring_pillar_vfx_spawn_radial_sparks(ground_pos);
        sound_ops_a_play_se_3d(0x20D, 0x3C0080, spell->pos, 5120.0f);
        spell->timer = 0x5AU;
        spell->active_slot = spell->target;
        spell->state = 2;
        spell->pos[1] = ground_pos[1] + 100.0f;
        return;
    }
    spell->timer = 2U;
}

void player_sky_barrage_impact(PlayerSkyHealSpell *spell) {
    f32 beam_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 top_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 bottom_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSkyHealVec4 scale;
    PlayerSkyHealVec4 color;
    u32 start_timer;

    start_timer = spell->timer;
    scale = map_sky_burst_scale_vec4;
    color = effect_color_128_vec4;

    if (spell->timer == 0x3CU || spell->timer == 0x1EU) {
        Vector_Copy(top_pos, spell->pos);
        Vector_Copy(bottom_pos, spell->pos);
        bottom_pos[1] -= 550.0f;
        player_w40_d_emit_beam_hit(spell, top_pos, bottom_pos);
        player_w40_d_emit_beam_hit(spell, bottom_pos, top_pos);
    }

    effect_particle_params.tag.words.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.fade = 0;
    effect_particle_params.ctrl |= 0x00100000U;
    effect_spawn_particle(0x75, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    Vector_Copy(beam_pos, spell->pos);
    beam_pos[1] = spell->start_y;
    ring_pillar_vfx_emit_sky_beam(beam_pos, (spell->timer < 0x3CU) ? start_timer : 0x3CU, 1.0f);

    if (spell->timer == 1U) {
        spell->timer = 0x5DU;
        spell->state = 3;
        spell->active_flag = 1;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
}

void player_heal_ring_update(PlayerSkyHealSpell *spell) {
    PlayerSkyHealVec4 color;

    color = map_spell_default_color;

    if ((u32)(spell->timer - 0x2CU) < 0x11U) {
        color.vec[2] = 0.0f;
        color.vec[0] = 24.0f;
        color.vec[1] = 24.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x3CU - spell->timer) * 0.0625f);
    }
    if (spell->timer < 0x2CU) {
        color.vec[2] = 0.0f;
        color.vec[0] = 24.0f;
        color.vec[1] = 24.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer / 44.0f);
    }
    if (spell->timer == 0x3CU) {
        player_add_hp((libdev_calc_base_element_damage(sound_player_base_stats.resist_table, spell->kind_data.element_powers) * 32) / 10);
    }
}

void player_heal_ring_spawn_particles(void) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSkyHealVec4 scale;
    PlayerSkyHealVec4 color;
    f32 rand_scale;
    s32 i;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;

    for (i = 0x1F; i >= 0; i -= 1) {
        effect_particle_params.param_08 = 0x3C;
        effect_particle_params.param_0C = 0x14;
        rand_scale = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.75) + 0.25);
        scale.vec[0] = rand_scale;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_18 = 0;
        effect_particle_params.param_10 = (s32)(rand_scale * 20.0f);

        spawn_pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        spawn_pos[1] = (f32)(((rand() % 32) + 0x8E0) * 16);
        spawn_pos[2] = 1.67772e+07f;
        spawn_pos[3] = 0.0f;

        effect_particle_extra.param_00 = 0.25f;
        effect_particle_extra.param_08 = 0.499999f;
        effect_particle_params.tag.raw = 0x6007C8059D30B140ULL;
        effect_particle_extra.param_0C = 0.999999f;
        effect_particle_extra.param_04 = 0.5f;

        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0x69, 0x35, spawn_pos, spawn_vel, scale.vec, color.vec);
    }
}

void player_nova_burst_update(PlayerSkyHealSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSkyHealVec4 scale;
    PlayerSkyHealVec4 color;
    PlayerSkyHealSpell *child_spell;
    f32 fade_color;
    f32 fade_ratio;
    f32 orb_scale;
    f32 pulse_angle;
    f32 pulse_sin;
    f32 glow_scale;
    f32 spark_scale;
    f32 spark_speed;
    s32 child_idx;
    s32 spark_idx;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    if (spell->timer == 0xC8U) {
        effect_particle_params.tag.words.life = 5;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->kind_data.kind, 0);
    }
    if (spell->timer >= 0xB9U) {
        return;
    }
    if (spell->timer == 0xB8U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x210, 0x22006C, spell->pos, 2560.0f);
    }

    if (spell->timer >= 0x41U) {
        effect_spell_state_funcs[0](spell);
    } else if (spell->timer == 0x40U) {
        for (child_idx = 0x1F; child_idx >= 0; child_idx -= 1) {
            work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927410125732f) + -1.5707963705062866f;
            work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) + -3.1415927410125732f;
            child_spell = effect_w29_b_spawn_spell(0x54, spell->pos, work_rot, spell->kind_data.kind, spell->flags);
            child_spell->meta = spell_def_table + 0xB40;
        }
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1FB, 0x350080, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x1FB, 0x390080, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x1FB, 0x3C0080, spell->pos, 2560.0f);
    } else {
        fade_color = 2.0f * (f32)spell->timer;
        color.vec[0] = fade_color;
        color.vec[1] = fade_color;
        color.vec[2] = fade_color;
    }

    fade_ratio = (spell->timer < 0x41U) ? ((f32)spell->timer * 0.015625f) : 1.0f;

    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.life = 1;
    effect_particle_params.tag.words.fade = 0;
    effect_particle_params.ctrl |= 0x00040000U;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);

    orb_scale = (f32)((f64)fade_ratio * player_nova_orb_scale_dp);
    scale.vec[0] = orb_scale;
    scale.vec[1] = orb_scale;
    scale.vec[2] = orb_scale;
    work_rot[2] = (f32)(player_nova_spin_half_dp - (((f64)(f32)(game_frame_counter & 7) * 0.125) * player_nova_spin_period_dp));
    effect_spawn_particle(0x8B, 0xA, spell->pos, work_rot, scale.vec, color.vec);

    pulse_angle = (f32)(player_nova_pulse_half_dp - (((f64)(f32)(game_frame_counter & 0x1F) * 0.03125) * player_nova_pulse_period_dp));
    work_rot[2] = pulse_angle;
    pulse_sin = sinf(pulse_angle);
    work_rot[2] = 0.0f;

    effect_particle_params.tag.words.life = 1;
    effect_particle_params.tag.words.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    glow_scale = fade_ratio * 4.0f * ((pulse_sin * 0.4f) + 1.0f);
    scale.vec[0] = glow_scale;
    scale.vec[1] = glow_scale;
    scale.vec[2] = glow_scale;
    menu_spell_get_palette_color(color.vec, 5, 0.75f);
    effect_spawn_particle(0x22, 9, spell->pos, work_rot, scale.vec, color.vec);

    effect_particle_params.tag.words.life = 0x14;
    effect_particle_params.tag.words.fade = 0xA;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(color.vec, 4, 0.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);

    spark_idx = 0;
    do {
        spark_idx -= 1;
        spark_scale = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.25f) + 0.1f;
        scale.vec[0] = spark_scale;
        scale.vec[1] = spark_scale;
        scale.vec[2] = spark_scale;
        spark_speed = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f) + 2.0f;
        effect_particle_extra.param_00 = spark_speed;
        effect_particle_extra.param_04 = (spark_speed * -0.25f) / (f32)effect_particle_params.tag.words.life;
        work_rot[2] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) + -3.1415927410125732f;
        menu_spell_get_palette_color(color.vec, 5, 1.0f);
        effect_spawn_particle(0x25, 0xC, spell->pos, work_rot, scale.vec, color.vec);
    } while (spark_idx >= 0);

    if ((u32)(spell->timer - 0x40U) < 0x11U) {
        color.vec[1] = 0.0f;
        color.vec[0] = 128.0f;
        color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x50U - spell->timer) * 0.03125f);
    }
    if (spell->timer < 0x40U) {
        color.vec[1] = 0.0f;
        color.vec[0] = 128.0f;
        color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer * 0.0078125f);
    }
}
