/* Enemy linked action callbacks: lunge, hit/state hooks, and linked helpers (0x00155820 - 0x00155B9F). */
#include "common.h"
#include "enemy/enemy_act_c.h"

void enemy_act_c_lunge(EnemyActCCtrl *ctrl, EnemyActCActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->wait_limit = 0;
        ctrl->step_state++;
        ctrl->anim_sub = 0;
    }
    if (entity_act_c_blend_channels(ctrl, 3, 8, ctrl->step_timer, 0x10, 0, 0.15f) != 0) {
        if (ctrl->anim_sub == 0) {
            if (entity_try_apply_in_bone_state_range(ctrl, 0, 1, 0x14) != 0) {
                ctrl->anim_sub = 1;
            }
        }
        if (entity_motion_op_ba30(actor, 8) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_act_c_idle_turn);
        } else if (actor->model->bones[0].state_id == 5) {
            entity_play_sfx_channel_default(ctrl, 2);
        }
    } else {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
    }
}

void enemy_act_c_on_hit(EnemyActCCtrl *ctrl) {
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_idle_turn);
    }
}

void enemy_act_c_on_state_change(EnemyActCCtrl *ctrl) {
    void *handler = entity_w31_d_get_step_handler(ctrl);

    if (handler == enemy_act_c_init) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_wait_step);
    } else if (handler == enemy_linked_patrol_step) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_idle_turn);
    }
}

void enemy_act_c_update_linked(EnemyActCCtrl *ctrl, void *actor) {
    (void)actor;
    if (ctrl->linked_ctrl != NULL && (ctrl->flags & 0x80)) {
        ctrl->linked_ctrl = NULL;
    }
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void enemy_act_c_aim_head(EnemyActCCtrl *ctrl, EnemyActCActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_rad(actor, 4, 3, ctrl->target_pos, enemy_linked_head_aim_limits, enemy_act_c_head_aim_rate);
}

s32 enemy_act_c_check_linked_los(EnemyActCCtrl *ctrl) {
    EnemyActCCtrl *linked = ctrl->linked_ctrl;
    void *handler;

    if (linked == NULL) {
        return 1;
    }
    handler = enemy_act_c_get_linked_handler(ctrl);
    if (handler == enemy_linked_patrol_step) {
        return 1;
    }
    if (handler == enemy_act_c_lunge) {
        return 0;
    }
    if (Vec_DistanceXZ(linked->actor->pos, ctrl->target_pos) < 300.0f) {
        return 0;
    }
    if (entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->actor->pos) != 0) {
        if (entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->target_pos) != 0) {
            return 1;
        }
    }
    return 0;
}

s32 enemy_act_c_has_linked_track(EnemyActCCtrl *ctrl) {
    if (ctrl->linked_ctrl == NULL) {
        return 0;
    }
    return ctrl->linked_ctrl->track_target;
}

void *enemy_act_c_get_linked_handler(EnemyActCCtrl *ctrl) {
    if (ctrl->linked_ctrl == NULL) {
        return NULL;
    }
    return entity_w31_d_get_step_handler(ctrl->linked_ctrl);
}
