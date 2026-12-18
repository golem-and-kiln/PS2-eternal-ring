/* Player burst rays, pillar spell states, barrier spell, and target barrage handlers. */
#include "common.h"
#include "player/player_barrier_pillar_spells.h"
#include <stdlib.h>

void player_spell_emit_burst_beams(void) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerBarrierSpellVec4 scale;
    PlayerBarrierSpellVec4 color;
    f32 scale_xz;
    f32 scale_y;
    s32 loop_idx;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;

    for (loop_idx = 15; loop_idx >= 0; loop_idx -= 1) {
        effect_particle_params.param_08 = 0x20;
        effect_particle_params.param_0C = 8;

        scale_xz = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 1.75) + 0.25);
        scale.vec[0] = scale_xz;
        scale_y = (f32)((f64)scale_xz * 0.5);
        scale.vec[1] = scale_y;

        effect_particle_params.param_18 = 1;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_10 = (s32)(scale_xz * 18.0f);

        spawn_pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        spawn_pos[1] = (f32)(((rand() % 64) + 0x8E0) * 16);
        spawn_pos[2] = 1.67772e+07f;
        spawn_pos[3] = 0.0f;

        effect_particle_extra.param_08 = 0.249999f;
        effect_particle_extra.param_0C = 0.999999f;
        effect_particle_params.tag.raw = 0x6007C8059D30B140ULL;
        effect_particle_extra.param_00 = 0.0f;
        effect_particle_extra.param_04 = 0.5f;

        menu_spell_get_palette_color(color.vec, 5, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 0.5f);
        effect_spawn_particle(0x69, 0x35, spawn_pos, spawn_rot, scale.vec, color.vec);
    }
}

void player_pillar_spell_charge(PlayerBarrierSpellSlot *spell) {
    s32 elapsed = (s32)(0xB4U - spell->timer);

    ring_cast_e_emit_ring_wave(spell, elapsed);
    ring_pillar_vfx_emit_aura_column(spell, elapsed, 1.0f);
    player_emit_pillar_rising_sparks(spell, elapsed);

    if (spell->timer == 0xB4U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x210, 0x3C006C, spell->pos, 2560.0f);
    }
    if (spell->timer == 1U) {
        spell->state = 1;
        spell->timer = 0x141U;
        spell->active_flag = 0;
    }
}

void player_pillar_spell_active(PlayerBarrierSpellSlot *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerBarrierSpellVec4 scale;
    PlayerBarrierSpellVec4 color;
    f32 yaw;
    f32 radius;
    s32 table_idx;
    s32 hit_flags;

    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;

    ring_cast_e_emit_ring_wave(spell, 0xB4);
    ring_pillar_vfx_emit_aura_column(spell, 0xB4, 1.0f);
    player_emit_pillar_rising_sparks(spell, 0xB4);

    if (spell->effect_slot != NULL && (spell->effect_slot->actor->flags & 1) != 0) {
        gfx_update_model_anim(spell->effect_slot->actor);
    }

    if (spell->timer == 1U) {
        spell->timer = 0x50U;
        spell->state = 2;
        spell->active_flag = 0;
        return;
    }

    if ((spell->timer % 15U) == 0) {
        yaw = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f) - 3.1415927410125732f;
        table_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        radius = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 250.0f) + 50.0f;

        effect_particle_params.tag.words.life = 0x78;
        effect_particle_params.tag.words.fade = 0xF;
        effect_particle_params.ctrl |= 0x00100000U;
        effect_particle_extra.param_00 = 25.0f;
        effect_particle_extra.param_04 = 1.0f;
        effect_particle_extra.param_08 = 0.0f;

        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.75f);
        menu_spell_get_palette_color(color.vec, 4, 0.75f);

        spawn_rot[0] = 1.5707963705062866f;
        spawn_rot[1] = yaw;
        spawn_rot[2] = 0.0f;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] += radius * sin_cos_table[table_idx];
        spawn_pos[2] += radius * sin_cos_table[table_idx + 0x400];

        spell->effect_slot = effect_spawn_particle(0x77, 0x15, spawn_pos, spawn_rot, scale.vec, color.vec);
        sound_ops_a_play_se_3d(0x211, 0x48006C, spell->pos, 2560.0f);
        player_w33_d_emit_ring_burst(spawn_pos);
        player_w33_d_noop();
        player_emit_pillar_ground_dust(spawn_pos);
        Vector_Copy(effect_last_spawn_pos, spell->pos);

        hit_flags = effect_check_spell_hit(spell, 4, 0.1428571492433548f);
        if (hit_flags != 0 && (hit_flags & 0x201) != 0) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
        menu_spell_clear_extra(spell);
    }
}

void player_pillar_spell_fade(PlayerBarrierSpellSlot *spell) {
    PlayerBarrierSpellVec4 flash_color = effect_color_255_128_vec4;
    f32 flash_alpha;

    if (spell->timer == 0x28U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
    if (spell->timer >= 0x29U) {
        ring_pillar_vfx_emit_aura_column(spell, (s32)(((0x50U - spell->timer) * 15U) + 0xB4U),
                                      (f32)(spell->timer - 0x28U) / 40.0f);
    }

    if (spell->timer >= 0x3CU) {
        flash_alpha = (f32)(0x50U - spell->timer) / 20.0f;
    } else if (spell->timer < 0x1AU) {
        flash_alpha = (f32)spell->timer / 25.0f;
    } else {
        flash_alpha = 1.0f;
    }

    effect_w33_c_spawn_camera_flash(flash_color.vec, flash_alpha * player_w33_d_calc_cam_dist_atten(spell, 3072.0f));
}

void player_barrier_spell_init(PlayerBarrierSpellSlot *spell) {
    PlayerBarrierSpellSlot *matching_slot;

    player_render_work.aura_timer_a = 0x258;
    effect_w29_b_set_spell_faction(spell, 0);
    sound_ops_a_play_se_simple(0x206, 0x320050);

    matching_slot = menu_spell_find_matching_slot(spell);
    if (matching_slot != NULL) {
        printf("barrier redo!!\n");
        *spell = *matching_slot;
        player_render_work.aura_timer_a = 0x23A;
        spell->timer = 2U;
        matching_slot->active = 0;
        return;
    }

    effect_w45_a_offset_pos_by_rot(spell, 0.0f);
    spell->timer = 2U;
    spell->pos[1] = player_render_work.eye_height_offset;
    spell->state = 0;
    spell->active_flag = 0;
}

void player_barrier_spell_update(PlayerBarrierSpellSlot *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerBarrierSpellVec4 scale;
    PlayerBarrierSpellVec4 color;
    s32 aura_timer;
    f32 scale_factor;

    scale = player_barrier_scale_vec4;
    color = effect_color_128_vec4;

    aura_timer = player_render_work.aura_timer_a;
    if (aura_timer >= 0x23A) {
        scale_factor = (f32)(0x258 - aura_timer) / 30.0f;
    } else if (aura_timer < 0x1F) {
        scale_factor = (f32)aura_timer / 30.0f;
    } else {
        scale_factor = 1.0f;
    }

    Vector_Copy(spell->pos, game_camera.pos);
    effect_particle_params.tag.words.life = 1;
    spell->pos[1] = player_render_work.eye_height_offset;
    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.fade = 0;

    Vector_Scale(color.vec, color.vec, scale_factor);
    effect_spawn_particle(0x4A, 0xA, spell->pos, work_rot, scale.vec, color.vec);

    if (player_render_work.aura_timer_a > 0) {
        spell->timer = 2U;
    }
}

void player_target_barrage_update(PlayerBarrierSpellSlot *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 dist;
    f32 aura_scale;
    f32 pitch_raw;
    f32 yaw_offset;
    f32 base_yaw;
    f32 yaw;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 horizontal_dist;
    PlayerBarrierSpellSlot *spawned;

    dist = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 750.0f) + 1500.0f;
    if (player_w33_d_snap_to_target_center(spell) != 0) {
        spell->timer = 1U;
        return;
    }

    if (spell->timer < 0x5AU) {
        aura_scale = (f32)spell->timer / 90.0f;
    } else if (spell->timer < 0x14BU) {
        aura_scale = 1.0f;
    } else {
        aura_scale = (f32)(0x186U - spell->timer) / 60.0f;
    }
    player_w33_d_emit_target_aura(spell, aura_scale);

    if ((spell->timer % 10U) == 0 && spell->timer >= 0x5BU && spell->timer < 0x14BU) {
        pitch_raw = 1.5707963705062866f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.1415927410125732f);
        yaw_offset = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f;
        base_yaw = 3.1415927410125732f - yaw_offset;
        yaw = base_yaw + 3.1415927410125732f;

        pitch_idx = (s32)((pitch_raw * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        yaw_idx = (s32)((base_yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;

        horizontal_dist = dist * sin_cos_table[pitch_idx + 0x400];
        spawn_pos[0] = spell->pos[0] - (horizontal_dist * sin_cos_table[yaw_idx]);
        spawn_pos[1] = spell->pos[1] - (dist * sin_cos_table[pitch_idx]);
        spawn_pos[2] = spell->pos[2] - (horizontal_dist * sin_cos_table[yaw_idx + 0x400]);

        spawn_rot[0] = -pitch_raw;
        if (yaw > 3.1415927410125732f) {
            spawn_rot[1] = yaw - 6.2831854820251465f;
        } else if (yaw < -3.1415927410125732f) {
            spawn_rot[1] = yaw + 6.2831854820251465f;
        } else {
            spawn_rot[1] = yaw;
        }
        spawn_rot[2] = 0.0f;

        spawned = effect_w29_b_spawn_spell(0x47, spawn_pos, spawn_rot, spell->kind, spell->flags);
        spawned->meta = spell->meta;
    }
}
