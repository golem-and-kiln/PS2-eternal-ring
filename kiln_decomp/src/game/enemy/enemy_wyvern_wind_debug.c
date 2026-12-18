/* Wyvern neck IK update, wind zone camera push, enemy debug menu dispatch, and shockwave spawner. */
#include "common.h"
#include "enemy/enemy_wyvern_wind_debug.h"

void enemy_wyvern_update_frame(EnemyCtrl *ctrl, EnemyActor *actor) {
    f32 *tail_target;
    s32 i;

    for (i = 0; i < 6; i++) {
        Vector_Copy(enemy_wyvern_neck_targets[i], actor->model->bones[13 + i].mat[3]);
        enemy_wyvern_neck_targets[i][1] = actor->pos[1];
    }

    tail_target = enemy_wyvern_neck_targets[6];
    tail_target[0] = 0.0f;
    tail_target[1] = 0.0f;
    tail_target[2] = -90.0f;
    tail_target[3] = 0.0f;
    Vector_ApplyMatrix(tail_target, actor->model->bones[18].mat, tail_target);
    Vector_Add(tail_target, tail_target, actor->model->bones[18].mat[3]);
    tail_target[1] = actor->pos[1];

    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_w31_a_update_actor_matrices(actor);
    enemy_wyvern_aim_neck_chain(actor, enemy_wyvern_neck_targets);
    ctrl->phase_timer++;
    ctrl->action_fn(ctrl);
    entity_act_c_step_ctrl_masked(ctrl, 4);

    if (ctrl->track_target != 0) {
        enemy_w40_g_update_tail_aim(ctrl, actor);
    } else {
        actor->model->bones[40].visible = 0;
        actor->model->bones[39].visible = 0;
        entity_act_c_step_ctrl_masked(ctrl, 8);
    }

    ctrl->hit_flag = 0;
    ctrl->life_timer--;
    ctrl->speed_scale *= 0.8f;
}

void enemy_wyvern_aim_neck_chain(EnemyActor *actor, f32 (*target_points)[4]) {
    f32 bone_tip[4];
    f32 delta_pos[4];
    f32 aim_target[4];
    s32 i;

    for (i = 0; i < 7; i++) {
        s32 parent_idx = 11 + i;
        s32 bone_idx = 12 + i;

        Vector_ApplyMatrix(bone_tip, actor->model->bones[parent_idx].mat, actor->model->bones[i].local_pos);
        Vector_Add(bone_tip, bone_tip, actor->model->bones[parent_idx].mat[3]);
        Vector_Subtract(delta_pos, target_points[i], bone_tip);
        Vector_Subtract(aim_target, bone_tip, delta_pos);
        entity_aim_bone_clamped_deg(actor, bone_idx, parent_idx, aim_target, &enemy_wyvern_neck_aim_limits[i],
                                    enemy_wyvern_neck_aim_rates[i]);
        entity_w31_a_build_bone_matrix(&actor->model->bones[bone_idx], actor->model->bones[parent_idx].mat);
    }
}

void wind_zone_init(EnemyWindZoneCtrl *wind) {
    wind->status_flags |= ((u64)0x8000 << 34);
    wind->health = 0x7530;
    wind->on_update = wind_zone_think;
    wind->on_step = wind_zone_setup;
    entity_w31_d_queue_step_handler(wind, wind_zone_setup);
}

void wind_zone_active_step(EnemyWindZoneCtrl *wind) {
    f32 push_delta[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

    if (wind->step_state == 0) {
        wind->wait_limit = (s32)wind_zone_default_wait_limit;
        wind->push_strength = wind_zone_default_strength;
        wind->half_width = wind_zone_default_half_width;
        wind->range_ext_z = wind_zone_default_range_ext_z;
        wind->range_len_z = wind_zone_default_range_len_z;
        wind->step_state++;
        wind->push_vel_x = 0.0f;
        wind->push_vel_z = 0.0f;
    }

    if ((f32)wind->step_timer < wind->push_vel_z) {
        wind_zone_calc_push(push_delta, wind);
        wind->push_vel_x += push_delta[0];
        wind->push_vel_z += push_delta[2];
    }

    game_camera[0] += push_delta[0];
    game_camera[2] += push_delta[2];
    wind->push_vel_x *= wind_zone_push_damping;
    wind->push_vel_z *= wind_zone_push_damping;

    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x4000) {
        entity_w31_d_queue_step_handler(wind, wind_zone_setup);
    }
}

s32 wind_zone_calc_push(f32 *out_force, EnemyWindZoneCtrl *wind) {
    f32 local_pos[4];
    f32 half_width;
    f32 range_len;
    f64 abs_x;
    f32 z_falloff;
    f32 x_falloff;

    out_force[0] = 0.0f;
    out_force[1] = 0.0f;
    out_force[2] = 0.0f;
    out_force[3] = 0.0f;
    entity_actor_world_to_local_delta(local_pos, wind->actor, game_camera);

    half_width = wind->half_width;
    if (local_pos[2] < -half_width) {
        return 0;
    }

    range_len = wind->range_len_z;
    if ((range_len + wind->range_ext_z) < local_pos[2]) {
        return 0;
    }

    abs_x = (f64)local_pos[0];
    if (abs_x < 0.0) {
        abs_x = -abs_x;
    }
    if (abs_x >= (f64)half_width) {
        return 0;
    }

    z_falloff = 1.0f - (local_pos[2] / range_len);
    x_falloff = 1.0f - (f32)(abs_x / (f64)half_width);
    Vector_Scale(out_force, wind->actor->forward, (wind->push_strength * z_falloff) * x_falloff);
    return 1;
}

void enemy_debug_menu_main(EnemyDebugMenu *menu) {
    s32 selected;
    u32 i;

    if (menu->initialized == 0) {
        menu->selected = 0;
        menu->initialized = 1;
    }
    selected = menu->selected;
    debug_adjust_s32(pad_debug_buttons_pressed & pad_debug_buttons_held, 0x40, 0x10, &selected, 1, 0, 8, 1);
    menu->selected = selected;

    for (i = 0; i < 9U; i++) {
    }

    debug_adjust_s32(pad_debug_buttons_pressed & pad_debug_buttons_held, 0x40, 0x10, &selected, 1, 0, 8, 1);
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x2000) {
        enemy_debug_menu_set_state(menu, enemy_debug_menu_entries[selected].handler);
    }
}

void enemy_debug_menu_edit_other_params(EnemyDebugMenu *menu, EnemyDebugBoundsCtrl *ctrl, EnemyDebugOtherSpec *params) {
    f32 radius_f32;
    f32 tall_f32;

    enemy_debug_radius_scratch = (s16)params->radius;
    enemy_debug_tall_scratch = (s16)params->tall;
    enemy_debug_hp_scratch[0] = params->max_hp;
    enemy_debug_hp_scratch[1] = params->damage_hp;
    entity_debug_tune_s16(enemy_debug_other_param_fields, 4, enemy_debug_int4_fmt, 0);

    radius_f32 = (f32)enemy_debug_radius_scratch;
    tall_f32 = (f32)enemy_debug_tall_scratch;
    params->radius = radius_f32;
    ctrl->actor->radius = radius_f32;
    params->tall = tall_f32;
    ctrl->actor->tall = tall_f32;
    params->max_hp = enemy_debug_hp_scratch[0];
    params->damage_hp = enemy_debug_hp_scratch[1];

    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x4000) {
        enemy_debug_menu_set_state(menu, enemy_debug_menu_main);
    }
}

ShockwaveEffect *shockwave_spawn(s32 type, f32 *pos, f32 *dir, s32 timer, f32 strength, f32 radius) {
    s32 i;
    ShockwaveEffect *wave;

    wave = enemy_shockwave_pool;
    for (i = 0; i < 32; i++) {
        if (wave->active_id == 0) {
            break;
        }
        wave++;
    }
    if (i >= 32) {
        return NULL;
    }

    Memory_ZeroWords(wave, 0x10);
    wave->type = type;
    wave->active_id = i + 1;
    Vector_Copy(wave->pos, pos);
    Vector_Copy(wave->dir, dir);
    wave->strength = strength;
    wave->radius = radius;
    wave->timer = timer;
    shockwave_init_callbacks[wave->type](wave);
    return wave;
}
