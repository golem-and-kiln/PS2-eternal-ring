/* Bound spell emitter states, particle bursts, and ground-following wave spell movement. */
#include "common.h"
#include "ui/ui_emitter_and_ground_spells.h"
#include <stdlib.h>

void ui_emitter_a_spell_init(UiEmitterSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->timer = 0xAU;
    spell->sub_timer = 0;
    spell->state = 0;
}

void ui_emitter_a_charge_update(UiEmitterSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 5;
        effect_w29_b_spawn_spell(0xC, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1FB, 0x34007F, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
    }
}

void ui_emitter_a_impact_update(UiEmitterSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiEmitterVec4 work_scale;
    UiEmitterVec4 work_color;
    f32 angle;
    s32 i;

    work_scale = wind_spell_unit_vec;
    work_color = wind_spell_gray_color;

    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl.bytes[2] |= 4;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);

    work_scale.vec[0] = 0.0f;
    work_scale.vec[1] = 7.2f;
    effect_spawn_particle(0x9E, 0x10, spell->pos, work_vel, work_scale.vec, work_color.vec);

    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.life = 0x14;
    effect_particle_params.ctrl.bytes[2] |= 4;
    effect_particle_params.fade = 5;
    effect_particle_extra.param_00 = 15.0f;

    work_vel[0] = 0.0f;
    work_vel[1] = 0.0f;
    work_vel[3] = 1.0f;
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 1.0f;
    work_scale.vec[3] = 1.0f;

    menu_spell_get_palette_color(work_color.vec, 4, 1.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.0f);

    for (i = 0; i < 0x18; i++) {
        angle = (((f32)i / 24.0f) * 6.2831854820251465f) - 1.5707963705062866f;
        if (angle > 3.1415927410125732f) {
            angle -= 6.2831854820251465f;
        } else if (angle < -3.1415927410125732f) {
            angle += 6.2831854820251465f;
        }
        work_vel[2] = angle;
        effect_spawn_particle(0x25, 0xC, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}

void ui_emitter_b_charge_update(UiEmitterSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 2;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
        sound_ops_a_play_se_3d(0x1777, 0x50006C, spell->pos, 2560.0f);
    }
}

void ui_emitter_b_fly_update(UiEmitterSpell *spell) {
    UiEmitterVec4 work_scale;
    UiEmitterVec4 work_color;
    f32 fade_scale;

    work_scale = ui_emitter_double_scale_vec4;
    work_color = wind_spell_gray_color;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (effect_check_spell_hit(spell, 2, 0.3f) != 0) {
        ui_spawn_ring_burst_sparks(spell);
    }

    fade_scale = 1.0f;
    if (spell->timer >= 0xABU) {
        fade_scale = (f32)(0xC8U - spell->timer) / 30.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    Vector_Scale(work_scale.vec, work_scale.vec, fade_scale);
    menu_spell_get_palette_color(work_color.vec, 2, 1.0f);
    effect_spawn_particle(0x17, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);
}

void ui_ground_wave_spell_update(UiEmitterSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    UiEmitterVec4 work_scale;
    UiEmitterVec4 work_color;
    f32 radius_scale;
    s32 floor_state;
    s32 life;
    u32 frame;
    s32 sin_idx;
    s32 table_idx;

    work_scale = wind_spell_unit_vec;
    work_color = wind_spell_gray_color;
    radius_scale = 1.0f;

    effect_w33_c_find_spell_target(spell);
    if ((spell->timer & 0x1FU) == 0U) {
        menu_spell_clear_extra(spell);
    }

    if (spell->timer == 0x258U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F9, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    floor_state = ui_ground_wave_step_floor(spell);
    spell->active_slot = floor_state;
    if (floor_state == -1) {
        spell->timer = 1U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 1);
        return;
    }

    if ((u32)(spell->timer - 0x79U) < 0x1C1U) {
        effect_check_spell_hit(spell, 4, 1.0f);
    }

    frame = game_frame_counter;
    if ((frame & 3U) == 0U) {
        life = (spell->timer < 0xF0U) ? (s32)((spell->timer >> 1) + 1U) : 0x78;
        sin_idx = (s32)(frame & 0x7FU);
        table_idx = sin_idx << 5;
        radius_scale = ((f32)life / 10.0f) + 1.0f;

        effect_particle_extra.param_00 = (work_scale.vec[0] * 0.5f) * 20.0f;
        effect_particle_extra.param_04 = spell->pos[0] - (sin_cos_table[table_idx] * 64.0f);
        effect_particle_extra.param_08 = spell->pos[2] - (sin_cos_table[table_idx + 0x400] * 64.0f);
        effect_particle_extra.param_0C = 0.2617994f;
        effect_particle_extra.param_10 = -8.0f;
        effect_particle_extra.color[0] = ui_ground_wave_color_bias_r;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.life = life;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = 0;
        effect_particle_params.param_10 = 0;
        effect_particle_params.param_14 = 0x1770;
        effect_particle_params.ctrl.raw = 0;

        work_rot[0] = 0.0f;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        effect_spawn_particle(0x39, 0x2A, spell->pos, work_rot, work_scale.vec, work_color.vec);

        effect_particle_extra.param_00 = 24.0f;
        effect_particle_extra.param_04 = spell->pos[0] - (sin_cos_table[table_idx] * 64.0f);
        effect_particle_extra.param_08 = spell->pos[2] - (sin_cos_table[table_idx + 0x400] * 64.0f);
        effect_particle_extra.param_0C = 0.2617994f;
        effect_particle_extra.param_10 = -8.0f;
        effect_particle_extra.color[0] = ui_ground_wave_color_bias_r;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_params.life = life;
        effect_particle_params.param_08 = 0;
        effect_particle_params.param_0C = 0x1E;
        effect_particle_params.ctrl.raw = 0;
        effect_particle_params.ctrl.bytes[3] |= 1;

        work_scale.vec[0] = 2.0f;
        work_scale.vec[1] = 2.0f;
        work_scale.vec[2] = 2.0f;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        work_rot[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
        menu_spell_get_palette_color(work_color.vec, 2, 1.0f);
        effect_spawn_particle(0x58, 0x29, spell->pos, work_rot, work_scale.vec, work_color.vec);
    }

    if (spell->active_slot != 0) {
        frame = game_frame_counter;
        sin_idx = (s32)(frame & 0x7FU);
        table_idx = sin_idx << 5;
        if ((frame & 7U) == 0U) {
            effect_particle_params.life = 0x18;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl.raw = 0;
            effect_particle_extra.param_04 = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.color[0] = 96.0f;
            effect_particle_extra.color[1] = 96.0f;
            effect_particle_extra.color[2] = 96.0f;

            work_rot[0] = 0.0f;
            work_rot[1] = 0.0f;
            work_rot[2] = 0.0f;
            work_scale.vec[0] = 1.0f;
            work_scale.vec[1] = radius_scale;
            work_color.vec[0] = 96.0f;
            work_color.vec[1] = 96.0f;
            work_color.vec[2] = 96.0f;

            Vector_Copy(work_pos, spell->pos);
            work_pos[0] = spell->pos[0] - (sin_cos_table[table_idx] * 64.0f);
            work_pos[1] -= 5.0f;
            work_pos[2] = spell->pos[2] - (sin_cos_table[table_idx + 0x400] * 64.0f);
            effect_spawn_particle(0x29, 0x12, work_pos, work_rot, work_scale.vec, work_color.vec);
        }

        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0xF;
        effect_particle_params.param_08 = (s32)spell->pos[1];
        effect_particle_params.ctrl.raw = 0;
        effect_particle_extra.param_00 = 10.0f;
        effect_particle_extra.param_04 = -0.3333333432674408f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_10 = 25.0f;
        effect_particle_extra.color[0] = 96.0f;
        effect_particle_extra.color[1] = 96.0f;
        effect_particle_extra.color[2] = 80.0f;

        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 4.0f;
        work_color.vec[0] = 96.0f;
        work_color.vec[1] = 96.0f;
        work_color.vec[2] = 80.0f;

        work_rot[0] = 0.0f;
        work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) - 3.1415927410125732f;
        work_rot[2] = 0.0f;

        work_pos[0] = spell->pos[0] - (sin_cos_table[table_idx] * 64.0f);
        work_pos[1] = spell->pos[1];
        work_pos[2] = spell->pos[2] - (sin_cos_table[table_idx + 0x400] * 64.0f);
        effect_spawn_particle(0xC, 0x2C, work_pos, work_rot, work_scale.vec, work_color.vec);
    }
}

s32 ui_ground_wave_step_floor(UiEmitterSpell *spell) {
    f32 check_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 floor_y;
    f32 cur_y;
    f32 height_diff;
    f32 pitch_cos;
    s32 pitch_idx;
    s32 yaw_idx;
    s32 has_floor;

    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;

    Vector_Copy(check_pos, spell->pos);
    if (spell->active_slot == 1) {
        check_pos[1] -= 150.0f;
    }

    has_floor = effect_w29_b_check_floor(check_pos, &floor_y);
    pitch_cos = sin_cos_table[pitch_idx + 0x400];
    spell->pos[0] -= (spell->meta->speed * pitch_cos) * sin_cos_table[yaw_idx];
    if (spell->active_slot != 1) {
        spell->pos[1] -= spell->meta->speed * sin_cos_table[pitch_idx];
    }
    cur_y = spell->pos[1];
    spell->pos[2] -= (spell->meta->speed * pitch_cos) * sin_cos_table[yaw_idx + 0x400];

    if (has_floor == 0) {
        if (floor_y <= cur_y) {
            spell->pos[1] = floor_y;
            return 1;
        }
        return 0;
    }

    if (cur_y >= 5120.0f) {
        return -1;
    }
    height_diff = floor_y - cur_y;
    if (height_diff < 0.0f) {
        return 0;
    }
    if (height_diff <= 50.0f) {
        return 1;
    }
    return -1;
}
