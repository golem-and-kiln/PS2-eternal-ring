/* Map lurker step-turn state handler. */
#include "common.h"
#include "map/map_behav.h"

extern s32 entity_lerp_actor_yaw(MapBehavCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);

// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(MapBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_calc_xz_yaw(f32 *pos_a, f32 *pos_b);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_lurker_action_watch(MapBehavCtrl *ctrl, MapBehavActor *actor);
extern void map_lurker_action_strafe(MapBehavCtrl *ctrl, MapBehavActor *actor);
extern void map_lurker_action_ready_spit(MapBehavCtrl *ctrl, MapBehavActor *actor);

void map_lurker_action_step(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 speed;
    f32 angle;
    f32 wrapped;
    f32 delta;

    if (ctrl->step_state == 0) {
        ctrl->step_state += 1;
        ctrl->target_yaw = actor->rot[1];
        ctrl->turn_step = 0;
    }
    if (entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_lurker_action_strafe, NULL, NULL, NULL) != 0) {
        return;
    }
    speed = 0.2f;
    entity_act_c_blend_or_play(ctrl, 1, 0xE, ctrl->step_timer, 6, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 6, speed, 0) != 0) {
        angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
        wrapped = angle - ((s32)(angle / 6.2831854820251465f) * 6.2831854820251465f);
        delta = entity_act_h_wrap_angle_diff(wrapped - 3.1415927410125732f, ctrl->target_yaw);
        ctrl->turn_step += 1;
        if (entity_lerp_actor_yaw(ctrl, ctrl->turn_step, 0x14, ctrl->target_yaw, delta) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_lurker_action_strafe, map_lurker_action_ready_spit, map_lurker_action_watch, map_lurker_action_idle);
        }
    }
}
