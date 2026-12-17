/* Model bipedal creature movement, attack, and sub-controller action states (0x00138BE0 - 0x00139650). */
#include "common.h"
#include "model/model_w28_f.h"

extern void Vector_Copy(f32 *dst, f32 *src);

extern s32 entity_act_c_blend_or_play(ModelW28FCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 slot);
extern s32 entity_act_c_try_play_anim(ModelW28FCtrl *ctrl, s32 channel, s32 anim_id, s32 loop, f32 blend_speed);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_ctrl_abs_yaw_diff_to_target(ModelW28FCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(ModelW28FCtrl *ctrl, f32 delta_y);
extern s32 entity_motion_op_b540(void *ctrl, s32 anim_id, s32 flags);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelW28FCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_set_velocity_toward(ModelW28FCtrl *ctrl, f32 *target_pos, f32 speed);
extern s32 effect_burst_run(ModelW28FCtrl *ctrl, void *target);
extern s32 effect_push_step_primary(ModelW28FCtrl *ctrl, s32 anim_base);

// match: caller passes s32 args and ignores return value to match original codegen
extern void entity_w30_e_spawn_aimed_spell_at_offset(ModelW28FCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 offset_y, f32 offset_xz);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern f32 entity_w31_a_calc_bone_aim_yaw_wrapped(ModelW28FActor *actor, s32 bone_idx, f32 *target_pos);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(ModelW28FCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void entity_w44_e_set_forward_velocity(ModelW28FCtrl *ctrl, f32 param);
// match: entity_w31_d_move_forward_xz_velocity returns f32 in retail, affecting caller register allocation
extern f32 entity_w31_d_move_forward_xz_velocity(ModelW28FCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_scale_xz_velocity_and_move(ModelW28FCtrl *ctrl, f32 dist);
extern f32 entity_w31_d_turn_toward_target(ModelW28FCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ModelW28FCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(ModelW28FCtrl *ctrl, void *handler);
extern void model_w41_d_idle_or_approach(ModelW28FCtrl *ctrl);
extern void model_w41_d_patrol(ModelW28FCtrl *ctrl, ModelW28FActor *target);
extern void model_w32_a_reset_turn(ModelW28FCtrl *ctrl);
extern s32 model_w32_a_step_turn_cycle(ModelW28FCtrl *ctrl, ModelW28FActor *target);
extern void model_w32_a_aim_head(ModelW28FCtrl *ctrl, ModelW28FActor *target);
extern void model_w32_a_aim_jaw(ModelW28FCtrl *ctrl, ModelW28FActor *target);
// match: caller uses s32 return without module-private ModelW43HStepFn typedef
extern s32 model_w43_h_queue_band_step_handler(ModelW28FCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void model_w32_a_play_step_sfx_on_frames(ModelW28FCtrl *ctrl, s32 frame_a, s32 frame_b);
extern void model_w32_a_set_sub_handler(ModelW28FCtrl *ctrl, void *sub_handler);

void model_w28_f_walk_approach(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    ctrl->active_flag = 1;
    switch (ctrl->step_state) {
    case 0:
        if (model_w28_f_step_idle_anim(ctrl, ctrl->step_timer) != 0) {
            model_w28_f_reset_walk(ctrl);
            ctrl->step_state += 1;
        }
        return;
    case 1:
        if (model_w28_f_step_walk_cycle(ctrl, target) != 0) {
            if (model_w43_h_queue_band_step_handler(ctrl, model_w28_f_melee_attack, model_w28_f_turn_to_target, model_w41_d_patrol, NULL, model_w41_d_idle_or_approach) == 0) {
                if (ctrl->aggro_flag != 0) {
                    entity_w31_d_queue_step_handler(ctrl, model_w28_f_turn_to_target);
                }
            }
        }
        break;
    }
}

void model_w28_f_turn_to_target(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    switch (ctrl->step_state) {
    case 0:
        model_w32_a_reset_turn(ctrl);
        ctrl->step_state += 1;
        /* fall through */
    case 1:
        if (model_w32_a_step_turn_cycle(ctrl, target) != 0) {
            model_w43_h_queue_band_step_handler(ctrl, model_w28_f_leap_attack, NULL, NULL, NULL, model_w41_d_idle_or_approach);
        }
        break;
    }
}

void model_w28_f_melee_attack(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->attack_timer = 0;
        ctrl->step_state += 1;
        ctrl->hit_flag = 0;
    }
    if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x14, 0, 0.15f) != 0) {
        ctrl->stance_flag = 1;
        if (target->skeleton->bone3_state == 1) {
            entity_play_sfx_channel_default(ctrl, 2);
        }
        if (ctrl->hit_flag == 0) {
            if (entity_try_apply_in_bone_state_range(ctrl, 0, 0, 0x1E) != 0) {
                ctrl->hit_flag = 1;
            }
        }
        if (entity_motion_op_ba30(target, 8) != 0) {
            ctrl->attack_timer += 1;
            if (ctrl->attack_timer >= 0x14) {
                ctrl->aggro_flag = 0;
                entity_w31_d_queue_step_handler(ctrl, model_w41_d_patrol);
            }
        }
    } else {
        model_w28_f_face_target(ctrl, target, 10.0f);
    }
}

void model_w28_f_leap_attack(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) >= 1.5707963705062866f) {
            entity_w31_d_call_step_handler(ctrl, model_w28_f_turn_to_target);
            return;
        }
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->hit_flag = 0;
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        entity_motion_op_b540(target, 9, 0);
        entity_set_velocity_toward(ctrl, ctrl->target_pos, model_w28_f_leap_speed);
        ctrl->ctrl_flags |= 8;
        ctrl->step_state += 1;
        ctrl->step_height = model_leap_attack_gravity;
        ctrl->push_vec[1] = -model_w28_f_leap_init_vel_y;
        /* fall through */
    case 1:
        entity_w31_d_scale_xz_velocity_and_move(ctrl, model_leap_attack_xz_drag);
        ctrl->push_vec[1] += ctrl->step_height;
        if ((ctrl->hit_flag == 0) && (entity_try_apply_in_bone_state_range(ctrl, 1, 0x17, 0x2D) != 0)) {
            ctrl->hit_flag = 1;
        }
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->push_vec[1]) != 0) {
            ctrl->push_vec[1] = 0.0f;
            ctrl->ctrl_flags &= 0xF7;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (entity_motion_op_b890(ctrl, 0xC, ctrl->step_timer, 0x3C, 0, 0.25f) != 0) {
            ctrl->aggro_flag = 0;
            entity_w31_d_queue_step_handler(ctrl, model_w41_d_patrol);
        }
        break;
    }
    model_w32_a_play_step_sfx_on_frames(ctrl, 0x2C, 0x37);
}

void model_w28_f_on_damage(ModelW28FCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->aim_head_flag = 0;
        ctrl->aim_sub_flag = 0;
        model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_damage_idle);
    }
    if (effect_push_step_primary(ctrl, 3) != 0) {
        model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_watch_target);
        model_w43_h_queue_band_step_handler(ctrl, model_w28_f_melee_attack, model_w28_f_turn_to_target, model_w28_f_turn_to_target, model_w28_f_turn_to_target, model_w41_d_idle_or_approach);
    }
}

void model_w28_f_on_alert(ModelW28FCtrl *ctrl) {
    ctrl->aggro_flag = 1;
}

void model_w28_f_on_death(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->aim_head_flag = 0;
        ctrl->aim_sub_flag = 0;
        model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_nop);
    }
    effect_burst_run(ctrl, target);
}

void model_w28_f_sub_nop(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    (void)ctrl;
    (void)target;
}

void model_w28_f_sub_blend_idle(ModelW28FCtrl *ctrl) {
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->sub_timer, 0x14, 0.1f, 1);
}

void model_w28_f_sub_watch_target(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    f32 raw_angle;
    f64 abs_yaw;

    entity_act_c_try_play_anim(ctrl, 1, 0, 0, 0.2f);
    ctrl->aim_sub_flag = 1;
    if (ctrl->sub_state == 0) {
        ctrl->sub_cooldown = entity_rand_range(0x3C, 0xB4);
        ctrl->sub_state += 1;
    }
    ctrl->sub_cooldown -= 1;
    if ((ctrl->sub_cooldown < 0) && (ctrl->active_flag != 0)) {
        raw_angle = entity_w31_a_calc_bone_aim_yaw_wrapped(target, 0x11, ctrl->target_pos) + 6.2831854820251465f;
        raw_angle -= (f32)(s32)(raw_angle / 6.2831854820251465f) * 6.2831854820251465f;
        abs_yaw = (f64)(raw_angle - 3.1415927410125732f);
        if (abs_yaw < 0.0) {
            abs_yaw = -abs_yaw;
        }
        if (abs_yaw <= (f64)((20.0f * PI) / 180.0f)) {
            model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_roar_attack);
        }
    }
}

void model_w28_f_sub_roar_attack(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    s32 sub_state = ctrl->sub_state;
    s32 sub_timer = ctrl->sub_timer;
    ModelW28FSkeleton *skel;
    u16 bone_state;

    switch (sub_state) {
    case 0:
        if (ctrl->active_flag == 0) {
            model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_watch_target);
            return;
        }
        if (entity_act_c_blend_or_play(ctrl, 1, 0xB, sub_timer, 0x14, 0.1f, 0) != 0) {
            sub_timer = 0;
            sub_state = 1;
        }
        break;
    case 1:
        skel = target->skeleton;
        bone_state = skel->sub_bone_state;
        if (bone_state == 0x28) {
            entity_play_sfx_channel_default(ctrl, 3);
        } else if (bone_state == 0x2D) {
            entity_w30_e_spawn_aimed_spell_at_offset(ctrl, 0x84, 2, skel->mouth_pos, 0.0f, entity_act_h_rand_signed_range_f32(0.0f, 100.0f));
        } else if (entity_act_c_is_anim_finished(target, 1, 0xB) != 0) {
            sub_timer = 0;
            sub_state = 2;
        }
        break;
    case 2:
        if (sub_timer >= 0x1E) {
            model_w32_a_set_sub_handler(ctrl, model_w28_f_sub_watch_target);
            return;
        }
        break;
    }
    ctrl->sub_state = sub_state;
    ctrl->sub_timer = sub_timer;
}

void model_w28_f_sub_damage_idle(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    (void)target;
    if (ctrl->sub_state == 0) {
        ctrl->sub_state = 1;
        ctrl->aim_sub_flag = 0;
        ctrl->ctrl_flags &= 0xF7;
    }
    entity_act_c_try_play_anim(ctrl, 1, 3, 0, 0.3f);
}

void model_w28_f_on_update(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    f32 saved_neck[4];
    f32 saved_jaw[4];

    ctrl->sub_timer += 1;
    ctrl->sub_handler(ctrl, target);
    Vector_Copy(saved_neck, target->skeleton->neck_pos);
    Vector_Copy(saved_jaw, target->skeleton->jaw_pos);
    target->skeleton->eye_flag = ctrl->aim_head_flag != 0;
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_w31_a_update_actor_matrices(target);
    if (ctrl->aim_head_flag != 0) {
        model_w32_a_aim_head(ctrl, target);
    }
    if (ctrl->aim_sub_flag != 0) {
        Vector_Copy(target->skeleton->jaw_pos, saved_jaw);
        model_w32_a_aim_jaw(ctrl, target);
    }
    ctrl->active_flag = 0;
}

f32 model_w28_f_face_target(ModelW28FCtrl *ctrl, ModelW28FActor *target, f32 rate) {
    f32 yaw = entity_calc_xz_yaw(target->pos, ctrl->target_pos) + 6.2831854820251465f;

    yaw -= (f32)(s32)(yaw / 6.2831854820251465f) * 6.2831854820251465f;
    yaw -= 3.1415927410125732f;
    entity_act_h_ease_angle_toward(&target->rot[1], yaw + ((model_face_target_yaw_offset_deg * 3.1415927410125732f) / 180.0f), rate);
    return yaw;
}

s32 model_w28_f_step_idle_anim(ModelW28FCtrl *ctrl, s32 timer) {
    return entity_motion_op_b890(ctrl, (ctrl->stance_flag != 0) ? 0xA : 0, timer, 0x14, 1, 0.2f);
}

void model_w28_f_reset_walk(ModelW28FCtrl *ctrl) {
    ctrl->walk_state = 0;
    ctrl->walk_timer = 0;
}

s32 model_w28_f_step_walk_cycle(ModelW28FCtrl *ctrl, ModelW28FActor *target) {
    s32 cycle_done = 0;
    s32 walk_state = ctrl->walk_state;
    s32 anim_id = (ctrl->stance_flag != 0) ? 0xF : 1;
    s32 walk_timer = ctrl->walk_timer + 1;

    switch (walk_state) {
    case 0:
        entity_w44_e_set_forward_velocity(ctrl, model_w28_f_walk_forward_speed);
        walk_state = 1;
        /* fall through */
    case 1:
        model_w28_f_face_target(ctrl, target, 20.0f);
        entity_w31_d_move_forward_xz_velocity(ctrl, model_walk_cycle_accel, model_w28_f_walk_max_speed);
        if (entity_motion_op_b890(ctrl, anim_id, walk_timer, (s16)model_walk_blend_frames, 0, model_walk_anim_speed) != 0) {
            if (target->skeleton->bone3_state == 0x1E) {
                walk_state = 2;
            }
        }
        break;
    case 2:
        model_w28_f_face_target(ctrl, target, 50.0f);
        entity_w31_d_scale_xz_velocity_and_move(ctrl, model_walk_stop_drag);
        if (entity_motion_op_ba30(target, anim_id) != 0) {
            entity_play_sfx_channel_default(ctrl, 4);
            walk_state = 0;
            entity_play_sfx_channel_default(ctrl, 5);
            walk_timer = 0;
            cycle_done = 1;
            ctrl->stance_flag ^= 1;
        }
        break;
    }
    ctrl->walk_state = walk_state;
    ctrl->walk_timer = walk_timer;
    return cycle_done;
}
