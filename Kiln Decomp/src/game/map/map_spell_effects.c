/* Map orb hover burst attack and healing/cure spell effect updates and particle emitters. */
#include "common.h"
#include "map/map_spell_effects.h"
#include <stdlib.h>

void map_orb_hover_burst_step(MapOrbHoverCtrl *ctrl, MapOrbHoverActor *actor) {
    sceVu0FMATRIX rot_mat;
    f32 offset[4];
    f32 spawn_pos[4];
    f32 spawn_rot[4];
    f32 angle;
    f32 dist;

    effect_orb_steer_hover(ctrl, actor);
    switch (ctrl->step_state) {
        case 0:
            ctrl->action_timer = entity_rand_range((s32)map_orb_burst_count_min, (s32)map_orb_burst_count_max);
            ctrl->orbit_angle = 0.0f;
            ctrl->step_state++;
            /* fallthrough */
        case 1:
            ctrl->wait_limit = entity_rand_range((s32)map_orb_burst_delay_min, (s32)map_orb_burst_delay_max);
            ctrl->step_timer = 0;
            ctrl->step_state++;
            /* fallthrough */
        case 2:
            if (ctrl->wait_limit < ctrl->step_timer) {
                angle = entity_act_d_wrap_angle_add(
                    ctrl->orbit_angle,
                    entity_act_h_rand_signed_range_f32(0.01745329238474369f, 0.3490658700466156f));
                dist = entity_act_h_rand_signed_range_f32(map_orb_burst_radius_min, map_orb_burst_radius_max);
                sceVu0RotMatrixY(rot_mat, actor->model, angle);
                offset[0] = 0.0f;
                offset[1] = 0.0f;
                offset[2] = -dist;
                offset[3] = 0.0f;
                Vector_ApplyMatrix(spawn_pos, rot_mat, offset);
                Vector_Add(spawn_pos, actor->pos, spawn_pos);
                spawn_rot[0] = 0.0f;
                spawn_rot[1] = angle;
                spawn_rot[2] = 0.0f;
                spawn_rot[3] = 0.0f;
                entity_spawn_actor_spell(ctrl, 0xAA, 1, spawn_pos, spawn_rot);
                ctrl->orbit_angle = angle + entity_act_h_rand_signed_range_f32(0.5235988f, 3.1415927410125732f);
                ctrl->action_timer--;
                if (ctrl->action_timer > 0) {
                    ctrl->step_state = 1;
                } else {
                    effect_orb_choose_mode(ctrl);
                }
            }
            break;
    }
}

void map_heal_spell_update(MapSpellEffect *spell) {
    MapSpellVec4 color;

    color = map_spell_default_color;
    if ((u32)(spell->timer - 0x20U) < 0x11U) {
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 24.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x30U - spell->timer) * 0.0625f);
    }
    if (spell->timer < 0x20U) {
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 24.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer * 0.03125f);
    }
    if (spell->timer == 0x30U) {
        player_add_hp((libdev_calc_base_element_damage(&sound_player_base_stats, spell->kind) * 16) / 10);
    }
}

void map_heal_spawn_particles(void) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    MapSpellVec4 scale;
    MapSpellVec4 color;
    f32 rand_scale;
    s32 i;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;
    for (i = 0; i < 16; i++) {
        effect_particle_params.param_08 = 0x3C;
        effect_particle_params.param_0C = 0x14;
        rand_scale = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.25 + map_heal_particle_scale_min);
        scale.vec[0] = rand_scale;
        scale.vec[1] = (f32)((f64)rand_scale * 0.75);
        effect_particle_params.param_18 = 1;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_10 = (s32)(rand_scale * 64.0f);
        pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        pos[1] = (f32)(((rand() % 64) + 0x8E0) * 16);
        pos[2] = 1.67772e+07f;
        pos[3] = 0.0f;
        effect_particle_extra.param_08 = 0.749999f;
        effect_particle_extra.param_0C = 0.999999f;
        effect_particle_params.hdr.raw = 0x6007C8059D30B140ULL;
        effect_particle_extra.param_00 = 0.5f;
        effect_particle_extra.param_04 = 0.5f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
    }
}

void map_orb_spell_spawn_step(MapSpellEffect *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.hdr.words.low = 2;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        spell->state = 1;
        spell->max_timer = 0x8D;
        spell->timer = 0x8DU;
        sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    }
}

void map_spell_projectile_update(MapSpellEffect *spell) {
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    switch (effect_check_spell_hit(spell, 2, 0.0f)) {
        case 1:
        case 0x100:
        case 0x200:
            sound_ops_a_play_se_3d(0x200, 0x48006C, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x201, 0x48006C, spell->pos, 2560.0f);
            spell->timer = 0x3DU;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        case 0:
            ring_shield_emit_green_gyro_rings(spell);
            ring_cast_e_emit_core_glow(spell);
            break;
    }
}

void map_spell_burst_trail_update(MapSpellEffect *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    MapSpellVec4 scale;
    MapSpellVec4 color;
    MapSpellVec4 *palette_color;
    s32 hit_result;
    s32 color_idx;
    f32 zero;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3CU) {
        effect_w29_b_set_spell_faction(spell, 0);
    }
    if ((game_frame_counter % 60U) == 0U) {
        menu_spell_clear_extra(spell);
    }
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    hit_result = effect_check_spell_hit(spell, 4, 0.0f);
    if (hit_result != 0 && (hit_result & 0x201) != 0) {
        sound_ops_a_play_se_3d(0x207, 0x48006C, spell->pos, 2560.0f);
    }
    if ((spell->timer & 3U) == 0U) {
        color_idx = rand() % 6;
        effect_particle_extra.param_10 = 0.0f;
        zero = effect_particle_extra.param_10;
        effect_particle_params.hdr.life_fade.life = 0x1E;
        effect_particle_params.hdr.life_fade.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[2] = 128.0f;
        color.vec[2] = zero;
        color.vec[1] = zero;
        color.vec[0] = zero;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        spawn_pos[1] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        spawn_pos[2] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        scale.vec[0] = zero;
        palette_color = &map_spell_trail_palette[color_idx];
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f) + 2.0f;
        effect_particle_extra.color[2] = palette_color->vec[2];
        effect_particle_extra.color[0] = palette_color->vec[0];
        effect_particle_extra.color[1] = palette_color->vec[1];
        effect_spawn_particle(0xC, 0x10, spawn_pos, spell->rot, scale.vec, color.vec);
    }
}

void map_cure_spell_update(MapSpellEffect *spell) {
    if (spell->timer == 0x6EU) {
        map_cure_spawn_cast_particles();
    }
    if (spell->timer == 0x50U) {
        map_cure_b_spawn_burst_particles();
        sound_ops_a_play_se_simple(0x213, 0x3C006C);
        sound_ops_a_play_se_simple(0x214, 0x3C006C);
    }
    if (spell->timer < 0x50U) {
        map_cure_b_update_flash(spell);
    }
    if (spell->timer == 0x3CU) {
        player_status_timer_a[0] = 0;
    }
}

void map_cure_spawn_cast_particles(void) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    MapSpellVec4 scale;
    MapSpellVec4 color;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;
    effect_particle_params.param_08 = 0x1C;
    effect_particle_params.param_0C = 2;
    scale.vec[0] = 0.25f;
    effect_particle_params.param_10 = -4;
    effect_particle_params.param_18 = 0;
    effect_particle_extra.param_00 = 0.5f;
    effect_particle_extra.param_04 = 0.5f;
    effect_particle_extra.param_08 = 0.749999f;
    effect_particle_extra.param_0C = 0.999999f;
    scale.vec[1] = 0.25f;
    effect_particle_params.hdr.raw = 0x6007C8059D30B140ULL;
    effect_particle_params.param_14 = 0;
    pos[0] = 32768.0f;
    pos[1] = 30976.0f;
    pos[2] = 1.67772e+07f;
    pos[3] = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
}
