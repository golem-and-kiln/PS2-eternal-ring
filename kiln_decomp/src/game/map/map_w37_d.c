/* Colossus melee attack, core beam attack, and hover wait states (0x00143790 - 0x00143CFB). */
#include "common.h"
#include "map/map_w37_d.h"

extern f64 fabs(f64 value);

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(void *ctrl);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller declares s32/void* without module-private EntityW31DStepFn typedef
extern s32 entity_w31_d_pick_step_handler(void *ctrl, s32 weight, void *handler_a, void *handler_b);

extern void *entity_spawn_actor_spell(void *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(void *ctrl, s32 slot, s32 start_frame, s32 end_frame);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

extern void colossus_idle_sleep(MapW37DCtrl *ctrl);
extern void colossus_patrol_step(MapW37DCtrl *ctrl, MapW37DActor *actor);
extern void colossus_select_attack(MapW37DCtrl *ctrl, MapW37DActor *actor);
extern void colossus_hover_track(MapW37DCtrl *ctrl);
extern void colossus_set_core_visible(MapW37DActor *actor, s32 hidden);
extern void colossus_aim_core_bone(MapW37DActor *actor, f32 yaw);

extern void collision_colossus_turn_alert_step(MapW37DCtrl *ctrl, MapW37DActor *actor);
extern void map_w47_j_colossus_slam_attack(MapW37DCtrl *ctrl, MapW37DActor *actor);

void map_w37_d_colossus_melee_attack(MapW37DCtrl *ctrl, MapW37DActor *actor) {
    s16 step_state;
    s32 bone_state;

    step_state = ctrl->step_state;
    bone_state = actor->model->bones[0].state_id;
    switch (step_state) {
    case 0:
        ctrl->step_state = 1;
        ctrl->wait_timer = 0;
        ctrl->hit_flag = 0;
        /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 4.0f);
        if ((entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x10, 0, 0.15f) != 0) &&
            (bone_state >= 0x28)) {
            ctrl->step_state = 2;
        }
        break;
    case 2:
        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->wait_timer += 1;
            if ((s16)ctrl->wait_timer >= 0x15) {
                ctrl->step_timer = 0;
                ctrl->step_state = 3;
            }
        } else {
            if (ctrl->hit_flag == 0) {
                if (entity_try_apply_in_bone_state_range(ctrl, 0, 0x2E, 0x3E7) != 0) {
                    ctrl->hit_flag = 1;
                }
            }
            if (bone_state == 0x32) {
                entity_play_sfx_channel_default(ctrl, 3);
            }
            if (bone_state == 0x3C) {
                entity_play_sfx_channel_default(ctrl, 2);
            }
        }
        break;
    case 3:
        if (entity_motion_op_b890(ctrl, 0xE, ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
            if (entity_motion_op_ba30(actor, 0xE) != 0) {
                entity_w31_d_queue_step_handler(ctrl, collision_colossus_turn_alert_step);
            }
        }
        break;
    }
}

void map_w37_d_colossus_beam_attack(MapW37DCtrl *ctrl, MapW37DActor *actor) {
    f32 yaw_diff;
    f32 max_yaw;
    f32 clamped_yaw;
    s32 next_timer;

    switch (ctrl->step_state) {
    case 0:
        entity_play_sfx_channel_default(ctrl, 4);
        ctrl->step_state = 1;
        /* fallthrough */
    case 1:
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x32, 0, 0.08f) != 0) {
            if (entity_motion_op_ba30(actor, 9) != 0) {
                ctrl->wait_timer = 0;
                ctrl->shot_timer = -1;
                ctrl->aim_yaw = actor->rot[1];
                colossus_set_core_visible(actor, 0);
                ctrl->step_state = 2;
            }
        } else {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
        }
        break;
    case 2:
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        max_yaw = (colossus_beam_aim_max_yaw_deg * PI) / 180.0f;
        clamped_yaw = -max_yaw;
        if (!(yaw_diff < clamped_yaw)) {
            clamped_yaw = yaw_diff;
            if (max_yaw < yaw_diff) {
                clamped_yaw = max_yaw;
            }
        }
        entity_act_h_ease_angle_toward(&ctrl->aim_yaw, actor->rot[1] + clamped_yaw, 20.0f);
        colossus_aim_core_bone(actor, ctrl->aim_yaw);
        if ((fabs((f64)yaw_diff) <= (f64)((colossus_beam_aim_max_yaw_deg * PI) / 180.0f)) &&
            (ctrl->shot_timer < 0xB5) &&
            (entity_ctrl_get_target_band(ctrl) < 2)) {
            break;
        }
        ctrl->action_timer = entity_rand_range(0x14, 0x3C);
        ctrl->step_state = 3;
        break;
    case 3:
        next_timer = ctrl->action_timer - 1;
        ctrl->action_timer = next_timer;
        if (next_timer < 0) {
            colossus_set_core_visible(actor, 1);
            entity_w31_d_queue_step_handler(ctrl, collision_colossus_turn_alert_step);
        }
        break;
    }

    if ((u32)((u16)ctrl->step_state - 2) < 2U) {
        ctrl->shot_timer += 1;
        if ((ctrl->shot_timer & 0xF) == 0) {
            f32 beam_rot[4];

            beam_rot[0] = 0.0f;
            beam_rot[1] = ctrl->aim_yaw;
            beam_rot[2] = 0.0f;
            beam_rot[3] = 0.0f;
            entity_spawn_actor_spell(ctrl, 0x8D, 1, actor->model->bones[14].mat[3], beam_rot);
        }
    }
}

void map_w37_d_colossus_hover_wait(MapW37DCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0x1E, 0xB4);
        ctrl->step_state += 1;
    }
    if ((entity_motion_op_b890(ctrl, 0xC, ctrl->step_timer, 0xA, 1, 0.3f) != 0) &&
        (ctrl->step_timer >= 0x3D)) {
        entity_w31_d_queue_step_handler(ctrl, map_w47_j_colossus_slam_attack);
    }
    if (entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, NULL, NULL, colossus_hover_track, colossus_idle_sleep) != 0) {
        return;
    }
    ctrl->wait_timer -= 1;
    if ((s16)ctrl->wait_timer < 0) {
        entity_w31_d_pick_step_handler(ctrl, 0x50, colossus_patrol_step, map_w47_j_colossus_slam_attack);
    }
}
