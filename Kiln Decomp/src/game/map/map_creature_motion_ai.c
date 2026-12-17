/* Map creature yaw-alignment, flyer setup/FX, guardian strafe/aim, and wing SFX handlers. */
#include "common.h"
#include "map/map_creature_motion_ai.h"
#include <math.h>

extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern s32 entity_act_c_blend_channels(void *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern void entity_actor_move_strafe(void *actor, f32 strafe_speed, f32 forward_speed);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_ctrl_abs_yaw_diff_to_target(void *ctrl);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_lerp_actor_yaw(void *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
extern f32 entity_calc_anchor_strafe_sign(void *ctrl, s32 clamp_mode);
extern void entity_w31_a_bone_offset_to_local(f32 *out_vec, void *actor, s32 bone_idx, f32 *in_vec);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern f32 entity_w36_h_anchor_side_sign(void *ctrl);
extern void *entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, void *ctrl, f32 *target_pos);
extern void map_guardian_action_idle(void *ctrl);
extern s32 map_guardian_check_transitions(void *ctrl);
extern void map_stalker_alloc_voice(void *ctrl);
extern void map_w30_c_cleanup_voice(void *ctrl);
extern void map_w30_c_enter_state_a(void *ctrl);
extern void map_w30_c_fall_and_deactivate(void *ctrl);
extern void map_w30_c_flyer_idle_setup(void *ctrl, void *actor);
extern void map_w30_c_nop_init(void);
extern void map_w31_b_nop_init(void);
extern void map_w31_i_set_cb_a(void *ctrl, void *callback);
extern void map_w31_i_set_cb_b(void *ctrl, void *callback);
extern void map_w31_i_set_cb_c(void *ctrl, void *callback);
extern void map_w31_i_step_move_speed(void *ctrl);
extern void map_w31_i_update_flyer(void *ctrl, void *actor);
extern s32 map_w35_i_set_anim_mode(void *ctrl, s8 anim_mode, s32 blend, f32 blend_speed);
extern s32 map_w35_i_set_track_mode(void *ctrl, s8 track_mode);
extern void map_w41_h_flyer_hover(void *ctrl);
extern void map_w44_a_flyer_pitch_step(void *ctrl, void *actor);
extern void map_w45_c_flyer_yaw_step(void *ctrl, void *actor);
extern void map_w48_e_flyer_evade_check(void *ctrl, void *collider, void *hit_info);
extern void map_w49_d_lurker_spit(void *ctrl, void *actor);
extern s32 mapobj_flyer_check_aggro(void *ctrl);
extern s32 mapobj_flyer_check_slot_aggro(void *ctrl, void *actor);
extern void mapobj_flyer_on_hit(void *ctrl);
extern void mapobj_flyer_set_goal_pos(void *ctrl, f32 pos_x, f32 pos_y, f32 pos_z);
extern void mapobj_flyer_update(void *ctrl, void *actor);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void map_lurker_action_ready_spit(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 blend_speed;
    f32 angle;
    f32 wrapped;
    f32 delta;

    ctrl->turn_step += 1;
    if (ctrl->step_state == 0) {
        map_stalker_alloc_voice(ctrl);
        ctrl->turn_step = 0;
        ctrl->step_state = 1;
    }
    if (entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, NULL, NULL, NULL, NULL) != NULL) {
        return;
    }

    blend_speed = 0.25f;
    entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->turn_step, 0xA, blend_speed, 1);
    switch (ctrl->step_state) {
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0xA, blend_speed, 1);
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) >= 0.08726647f) {
            ctrl->step_state = 2;
            ctrl->target_yaw = actor->rot[1];
            ctrl->step_timer = 0;
            ctrl->turn_alt_step = 0;
        } else {
            entity_w31_d_turn_toward_target(ctrl, 50.0f);
            if (ctrl->turn_step >= 0x79) {
                entity_w31_d_queue_step_handler(ctrl, map_w49_d_lurker_spit);
            }
        }
        break;
    case 2:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 6, 0.2f, 0) != 0) {
            angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
            wrapped = angle - ((s32)(angle / 6.2831854820251465f) * 6.2831854820251465f);
            delta = entity_act_h_wrap_angle_diff(wrapped - 3.1415927410125732f, ctrl->target_yaw);
            ctrl->turn_alt_step += 1;
            if (entity_lerp_actor_yaw(ctrl, ctrl->turn_alt_step, 0x14, ctrl->target_yaw, delta) != 0) {
                ctrl->step_state = 1;
                ctrl->step_timer = 0;
            }
        }
        break;
    }
}

void map_guardian_action_face_target(MapGuardianFaceCtrl *ctrl, MapGuardianFaceActor *actor) {
    f32 angle;
    f32 wrapped;
    f32 delta;

    switch (ctrl->step_state) {
    case 0:
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 0.1745329350233078f) {
            entity_w31_d_turn_toward_target(ctrl, 15.0f);
            ctrl->step_state = 2;
        } else {
            ctrl->turn_flag = 0;
            if (entity_act_c_blend_channels(ctrl, 3, 0xF, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
                ctrl->step_state = 1;
                ctrl->target_yaw = actor->rot[1];
                ctrl->step_timer = 0;
            }
        }
        break;
    case 1:
        angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
        wrapped = angle - ((s32)(angle / 6.2831854820251465f) * 6.2831854820251465f);
        delta = entity_act_h_wrap_angle_diff(wrapped - 3.1415927410125732f, ctrl->target_yaw);
        if (entity_lerp_actor_yaw(ctrl, ctrl->step_timer, 0x1E, ctrl->target_yaw, delta) != 0) {
            ctrl->step_state = 2;
        }
        break;
    }
    if ((ctrl->step_state == 2) && (map_guardian_check_transitions(ctrl) == 0)) {
        entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
    }
}

void mapobj_ranged_attack_action(MapObjCtrl *ctrl, MapObjActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x28, 0.2f, 0) != 0) {
            if (actor->model->bones[17].state_id == 1) {
                entity_play_sfx_channel_default(ctrl, 3);
                mapobj_spawn_bone17_fx(ctrl);
            } else if (entity_act_c_is_anim_finished(actor, 0, 0xA) != 0) {
                ctrl->step_timer = 0;
                ctrl->wait_limit = (s16)entity_rand_range(0x3C, 0xB4);
                ctrl->step_state += 1;
            }
        }
        break;
    case 1:
        mapobj_blend_idle_anim(ctrl, ctrl->step_timer);
        if ((mapobj_register_callbacks(ctrl) == 0) && (ctrl->wait_limit < ctrl->step_timer)) {
            entity_w31_d_queue_step_handler(ctrl, mapobj_ranged_attack_action);
        }
        break;
    }
}

void map_flyer_init(MapFlyerSetupCtrl *ctrl) {
    MapFlyerSetupActor *actor;

    ctrl->pitch_speed = 0.0f;
    ctrl->yaw_speed = 0.0f;
    ctrl->move_speed = 0.0f;
    ctrl->effect = NULL;

    ctrl->actor->model->bones[5].visible = 1;
    ctrl->actor->model->bones[3].visible = 1;
    ctrl->actor->model->bones[4].visible = 1;
    ctrl->actor->model->bones[2].visible = 1;

    ctrl->on_hit_b = map_w30_c_enter_state_a;
    ctrl->on_update = map_w31_i_update_flyer;
    ctrl->on_extra = map_w30_c_nop_init;
    ctrl->wake_range_sq = 1000000.0f;
    ctrl->on_voice_free = map_w30_c_cleanup_voice;
    ctrl->on_die = map_w30_c_fall_and_deactivate;
    ctrl->state_flags |= 8;
    ctrl->on_hit_a = map_w30_c_enter_state_a;
    entity_w44_e_set_forward_velocity(ctrl, 0.0f);

    actor = ctrl->actor;
    if (actor->height_limit == 0.0f) {
        actor->height_limit = 100.0f;
    }
    if (ctrl->actor->cull_dist == 0.0f) {
        ctrl->actor->cull_dist = 1500.0f;
    }

    entity_w31_d_queue_step_handler(ctrl, map_w31_b_nop_init);
    map_w31_i_set_cb_b(ctrl, map_w44_a_flyer_pitch_step);
    map_w31_i_set_cb_a(ctrl, map_w45_c_flyer_yaw_step);
    map_w31_i_set_cb_c(ctrl, map_w31_i_step_move_speed);
}

void map_flyer_update_aura_fx(MapFlyerAuraCtrl *ctrl, MapFlyerAuraActor *actor) {
    MapFlyerFxHandle *fx_handle;

    entity_w31_a_update_actor_matrices(actor);
    fx_handle = ctrl->effect;
    if (fx_handle == NULL) {
        fx_handle = entity_spawn_effect_simple(0x6C, actor->pos, actor->rot);
        if (fx_handle == NULL) {
            return;
        }
        ctrl->effect = fx_handle;
    }
    Vector_Copy(fx_handle->pos_ref->pos, actor->pos);
}

void mapobj_flyer_init(MapDrakeInitCtrl *ctrl) {
    ctrl->descend_flag = 0;
    ctrl->motion_timer_a = 0;
    ctrl->motion_timer_b = 0;
    ctrl->action_timer = 0;
    ctrl->roll_angle = 0.0f;
    ctrl->track_active = -1;
    ctrl->aim_active = -1;
    mapobj_flyer_set_goal_pos(ctrl, ctrl->spawn_pos[0], ctrl->spawn_pos[1], ctrl->spawn_pos[2]);

    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xE, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1A, 0x1E, 2);

    ctrl->on_hit_b = mapobj_flyer_on_hit;
    ctrl->on_update = mapobj_flyer_update;
    ctrl->on_aggro_a = mapobj_flyer_check_aggro;
    ctrl->on_aggro_b = mapobj_flyer_check_slot_aggro;
    ctrl->on_evade = map_w48_e_flyer_evade_check;
    ctrl->wake_range_sq = 1000000.0f;
    ctrl->state_flags |= 8;
    ctrl->on_hit_a = mapobj_flyer_on_hit;

    if (ctrl->entity_id == 0x26) {
        entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
    } else {
        entity_w31_d_queue_step_handler(ctrl, map_w30_c_flyer_idle_setup);
    }
}

s32 map_zone_c_guardian_strafe_and_aim(MapZoneGuardianCtrl *ctrl, s32 aim_flag) {
    f32 strafe_sign;
    f32 target_forward = 0.0f;
    f32 target_pitch = 0.0f;
    s8 anim_mode = 0xD;
    s32 target_band = 4;
    MapZoneGuardianActor *actor;
    f32 aim_delta[4];
    f32 local_dir[4];
    f32 pitch;
    f32 min_pitch;
    f32 max_pitch;

    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, ctrl->actor->pos) != 0) {
        strafe_sign = entity_w36_h_anchor_side_sign(ctrl);
    } else {
        strafe_sign = entity_calc_anchor_strafe_sign(ctrl, 0);
        target_band = entity_ctrl_get_target_band(ctrl);
        switch (target_band) {
        case 0:
        case 1:
            anim_mode = 0xD;
            target_pitch = (map_zone_c_guardian_pitch_close_deg * 3.1415927410125732f) / 180.0f;
            target_forward = -map_zone_c_guardian_forward_accel;
            break;
        case 2:
            anim_mode = 0;
            target_forward = 0.0f;
            target_pitch = (map_zone_c_guardian_pitch_mid_deg * 3.1415927410125732f) / 180.0f;
            break;
        case 3:
        case 4:
            anim_mode = 1;
            target_pitch = (map_zone_c_guardian_pitch_far_deg * 3.1415927410125732f) / 180.0f;
            target_forward = map_zone_c_guardian_forward_accel;
            break;
        }
    }

    entity_act_h_add_clamped_f32(&ctrl->strafe_vel, strafe_sign * map_zone_c_guardian_strafe_accel, map_zone_c_guardian_strafe_limit);
    if (target_forward == 0.0f) {
        ctrl->forward_vel *= map_zone_c_guardian_forward_decay;
    } else {
        entity_act_h_add_clamped_f32(&ctrl->forward_vel, target_forward, map_zone_c_guardian_forward_limit);
    }

    entity_actor_move_strafe(ctrl->actor, ctrl->strafe_vel, ctrl->forward_vel);
    actor = ctrl->actor;
    actor->pos[1] += ((ctrl->spawn_pos[1] + actor->height_limit) - actor->pos[1]) * 0.1f;

    map_w35_i_set_track_mode(ctrl, anim_mode);
    map_w35_i_set_anim_mode(ctrl, 0, 0x14, 0.1f);
    entity_act_h_ease_angle_toward(&ctrl->head_pitch, target_pitch, 20.0f);

    if (aim_flag != 0) {
        Vector_Subtract(aim_delta, ctrl->target_pos, ctrl->actor->model->bones[3].mat[3]);
        aim_delta[1] += 100.0f;
        entity_w31_a_bone_offset_to_local(local_dir, ctrl->actor, 2, aim_delta);
        pitch = atan2f(local_dir[1], local_dir[2]);
        while (pitch > 3.1415927410125732f) {
            pitch -= 6.2831854820251465f;
        }
        while (pitch < -3.1415927410125732f) {
            pitch += 6.2831854820251465f;
        }
        max_pitch = (map_zone_c_guardian_aim_max_deg * 3.1415927410125732f) / 180.0f;
        if (pitch > max_pitch) {
            pitch = max_pitch;
        }
        min_pitch = (map_zone_c_guardian_aim_min_deg * 3.1415927410125732f) / 180.0f;
        if (pitch < min_pitch) {
            pitch = min_pitch;
        }
        ctrl->aim_pitch = pitch;
    }

    return target_band;
}

void map_winged_play_flap_sfx(MapWingedSfxCtrl *ctrl, MapWingedSfxActor *actor) {
    MapWingedSfxModel *model;
    MapWingedSfxActor *ctrl_actor;
    u16 frame_timer;
    u8 anim_phase;
    u32 i;

    if ((actor->anim_flags & 2) == 0) {
        return;
    }

    model = actor->model;
    anim_phase = model->bones[40].anim_phase;
    frame_timer = model->bones[40].frame_timer;
    switch (anim_phase) {
    case 0:
        if (frame_timer == (s32)map_winged_flap_sfx_frame_a) {
            ctrl_actor = ctrl->actor;
            sound_ops_a_play_se_3d(ctrl_actor->cfg->sfx_ids[18], 0x7F, ctrl_actor->model->bones[20].mat[3], map_winged_flap_sfx_range);
        }
        break;
    case 9:
        if (frame_timer == (s32)map_winged_flap_sfx_frame_b) {
            ctrl_actor = ctrl->actor;
            sound_ops_a_play_se_3d(ctrl_actor->cfg->sfx_ids[20], 0x7F, ctrl_actor->model->bones[20].mat[3], map_winged_flap_sfx_range);
        }
        break;
    case 11:
        for (i = 0; i < 4U; i++) {
            if (frame_timer == (s32)map_winged_flap_sfx_frames[i]) {
                ctrl_actor = ctrl->actor;
                sound_ops_a_play_se_3d(ctrl_actor->cfg->sfx_ids[18], 0x7F, ctrl_actor->model->bones[20].mat[3], map_winged_flap_sfx_range);
                break;
            }
        }
        break;
    }
}
