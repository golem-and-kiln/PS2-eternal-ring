/* Script-driven guard entity peer lookup, initialization, and patrol (part 3: 0x0013B5B0 - 0x0013B840). */
#include "common.h"
#include "script/script_behav.h"
#include "math/vu0.h"
#include <math.h>

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ScriptBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);

extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern f32 entity_ctrl_dist_xz_to_target(ScriptBehavCtrl *ctrl);
extern s32 entity_ctrl_get_target_band(ScriptBehavCtrl *ctrl);
extern f32 entity_w31_d_turn_toward_target(ScriptBehavCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_abs_turn_toward_target(ScriptBehavCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ScriptBehavCtrl *ctrl, void *handler);
// match: caller declares s32/void* without module-private EntityW31DStepFn typedef
extern s32 entity_w31_d_pick_step_handler(ScriptBehavCtrl *ctrl, s32 weight, void *handler_a, void *handler_b);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(ScriptBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void script_behav_guard_throw_shield(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);

ScriptBehavCtrl *script_behav_find_front_peer(ScriptBehavCtrl *ctrl, ScriptBehavCtrl *node, f32 *best_dist) {
    ScriptBehavCtrl *best_node;
    f32 diff[4];
    f32 dist;
    f32 chosen_dist = 0.0f;

    if (node == NULL) {
        return NULL;
    }
    best_node = NULL;
    if (node->child != NULL) {
        best_node = script_behav_find_front_peer(ctrl, node->child, best_dist);
    }
    if (node->sibling != NULL) {
        best_node = script_behav_find_front_peer(ctrl, node->sibling, best_dist);
    }
    if (node->health > 0 && ctrl != node && node->entity_id == ctrl->entity_id) {
        Vector_Subtract(diff, node->actor->pos, ctrl->actor->pos);
        dist = sqrtf(diff[0] * diff[0] + diff[2] * diff[2]);
        if (dist < *best_dist) {
            if (0.0f < diff[0] * ctrl->actor->forward[0] + diff[2] * ctrl->actor->forward[2]) {
                // match: retail stores uninitialized $f20 into *best_dist
                *best_dist = chosen_dist;
                best_node = node;
            }
        }
    }
    return best_node;
}

void script_behav_init_action_timer(ScriptBehavCtrl *ctrl) {
    if (ctrl->action_timer == 0) {
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->action_timer = entity_rand_range(0xB4, 0x12C);
    }
}

void script_behav_init_guard(ScriptBehavCtrl *ctrl) {
    ScriptBehavActor *actor;

    ctrl->move_speed = 1.0f;
    actor = ctrl->actor;
    ctrl->on_update = script_behav_guard_update;
    ctrl->on_hit_a = script_behav_guard_on_hit;
    ctrl->on_hit_b = script_behav_guard_on_hit;
    ctrl->on_damage = script_behav_guard_on_damage;
    if (actor->clip_dist == 0.0f) {
        actor->clip_dist = 3000.0f;
    }
    ctrl->state_flag = (s8)script_guard_init_state_timer;
    script_behav_set_shield_flag(ctrl, 0);
    entity_w31_d_queue_step_handler(ctrl, script_behav_guard_idle_enter);
}

void script_behav_guard_idle_enter(ScriptBehavCtrl *ctrl) {
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, script_behav_guard_alert, script_behav_guard_alert, script_behav_guard_throw_shield, NULL);
}

void script_behav_guard_patrol(ScriptBehavCtrl *ctrl) {
    f32 cur_dist;

    script_behav_guard_reset_anim(ctrl);
    if (entity_w31_d_abs_turn_toward_target(ctrl, 15.0f) <= 1.2217305898666382f) {
        if (entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, script_behav_guard_alert, NULL, NULL, script_behav_guard_idle_enter) != 0) {
            return;
        }
    }
    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    if (ctrl->step_state == 0) {
        ctrl->count_14 = 0;
        ctrl->count_18 = 0;
        ctrl->countdown = entity_rand_range(1, 0x14);
        ctrl->prev_dist = entity_ctrl_dist_xz_to_target(ctrl);
        ctrl->step_state++;
    } else {
        cur_dist = entity_ctrl_dist_xz_to_target(ctrl);
        if (cur_dist == ctrl->prev_dist) {
            ctrl->timer_10++;
        } else if (cur_dist < ctrl->prev_dist) {
            ctrl->count_14++;
        } else {
            ctrl->count_18++;
        }
        ctrl->prev_dist = cur_dist;
        if (--ctrl->countdown <= 0) {
            if (entity_ctrl_get_target_band(ctrl) < 3) {
                if (ctrl->count_14 > ctrl->count_18) {
                    entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
                } else {
                    entity_w31_d_pick_step_handler(ctrl, 0x46, script_behav_guard_alert, NULL);
                    entity_w31_d_pick_step_handler(ctrl, 0x1E, script_behav_guard_throw_shield, NULL);
                }
            } else if (ctrl->count_14 > ctrl->count_18) {
                entity_w31_d_queue_step_handler(ctrl, script_behav_guard_throw_shield);
            } else if (ctrl->count_18 > ctrl->timer_10) {
                if (entity_w31_d_pick_step_handler(ctrl, 0xA, script_behav_guard_throw_shield, NULL) == 0) {
                    entity_w31_d_pick_step_handler(ctrl, 2, script_behav_guard_turn_wait, NULL);
                }
            } else {
                entity_w31_d_pick_step_handler(ctrl, 0xA, script_behav_guard_throw_shield, NULL);
            }
        }
    }
}
