/* Colossus patrol and attack selection states (0x001435C8 - 0x00143710). */
#include "common.h"
#include "collision/collision_ops.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);

extern void entity_actor_move_forward(void *actor, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_ctrl_abs_target_angle(void *ctrl, f32 *pos);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
// match: caller declares s32/void* without module-private EntityW31DStepFn typedef
extern s32 entity_w31_d_pick_step_handler(void *ctrl, s32 weight, void *handler_a, void *handler_b);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 entity_act_d_rand_percent(void);
extern void map_w37_d_colossus_melee_attack(ColossusCtrl *ctrl, ColossusActor *actor);
extern void map_w37_d_colossus_beam_attack(ColossusCtrl *ctrl, ColossusActor *actor);
extern void map_w37_d_colossus_hover_wait(ColossusCtrl *ctrl);
extern void map_w47_j_colossus_slam_attack(ColossusCtrl *ctrl, ColossusActor *actor);

void colossus_patrol_step(ColossusCtrl *ctrl, ColossusActor *actor) {
    s32 next_timer;

    switch (ctrl->step_state) {
    case 0:
        ctrl->action_timer = entity_rand_range(0x78, 0x1E0);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.3f) != 0) {
            ctrl->step_state += 1;
        }
        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        entity_actor_move_forward(actor, 4.0f);
        if (entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, NULL, NULL, colossus_hover_track, colossus_idle_sleep) != 0) {
            return;
        }
        break;
    default:
        break;
    }

    next_timer = ctrl->action_timer - 1;
    ctrl->action_timer = next_timer;
    if ((next_timer < 0) && (entity_motion_op_ba30(actor, 1) != 0)) {
        actor->state_flags &= 0xFE;
        entity_w31_d_pick_step_handler(ctrl, 0x3C, map_w47_j_colossus_slam_attack, map_w37_d_colossus_hover_wait);
    }
}

void colossus_select_attack(ColossusCtrl *ctrl, ColossusActor *actor) {
    s32 threshold;

    threshold = 0x50;
    if (entity_ctrl_abs_target_angle(ctrl, actor->pos) >= DEG_TO_RAD(15.0f)) {
        threshold = 0x28;
    }
    if (entity_act_d_rand_percent() <= threshold) {
        entity_w31_d_call_step_handler(ctrl, map_w37_d_colossus_beam_attack);
        return;
    }
    entity_w31_d_call_step_handler(ctrl, map_w37_d_colossus_melee_attack);
}
