/* Map sentry idle and turn state handlers. */
#include "common.h"
#include "map/map_behav.h"

extern s32 entity_lerp_actor_yaw(MapBehavCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_ctrl_abs_yaw_diff_to_target(MapBehavCtrl *ctrl);
extern f32 entity_calc_xz_yaw(f32 *pos_a, f32 *pos_b);
extern s32 entity_w31_d_call_step_handler(MapBehavCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(MapBehavCtrl *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w47_j_sentry_action_attack(MapBehavCtrl *ctrl, MapBehavActor *actor);

void map_sentry_action_idle(MapBehavCtrl *ctrl) {
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x1E, 1, 0.15f);
    entity_w41_b_set_band_step_handler(ctrl, map_sentry_action_turn, map_sentry_action_turn, map_sentry_action_turn, map_sentry_action_turn, NULL);
}

void map_sentry_action_turn(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 angle;
    f32 wrapped;
    f32 delta;

    if (ctrl->step_state == 0) {
        if ((actor->move_speed == 0.0f) || (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 0.08726647f)) {
            entity_w31_d_call_step_handler(ctrl, map_w47_j_sentry_action_attack);
            return;
        }
        ctrl->turn_step = 0;
        ctrl->target_yaw = actor->rot[1];
        ctrl->step_state += 1;
    }
    if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 6, 0, 0.3f) != 0) {
        angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
        wrapped = angle - ((s32)(angle / 6.2831854820251465f) * 6.2831854820251465f);
        delta = entity_act_h_wrap_angle_diff(wrapped - 3.1415927410125732f, ctrl->target_yaw);
        ctrl->turn_step += 1;
        if (entity_lerp_actor_yaw(ctrl, ctrl->turn_step, 0x28, ctrl->target_yaw, delta) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w47_j_sentry_action_attack);
        }
    }
}
