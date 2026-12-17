/* Map lurker melee attack state handler. */
#include "common.h"
#include "map/map_behav.h"

// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(MapBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(MapBehavActor *actor, s32 channel, s32 anim_id);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(MapBehavCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(MapBehavCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapBehavCtrl *ctrl, void *handler);
extern void map_lurker_action_strafe(MapBehavCtrl *ctrl, MapBehavActor *actor);

void map_lurker_action_attack(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 speed;

    if (ctrl->step_state == 0) {
        ctrl->sub_state = 0;
        ctrl->step_state += 1;
        ctrl->hit_flag = 0;
    }
    speed = 0.15f;
    entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 0x10, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x10, speed, 0) != 0) {
        if ((ctrl->hit_flag == 0) && (entity_try_apply_in_bone_state_range(ctrl, 0, 1, 0x14) != 0)) {
            ctrl->hit_flag = 1;
        }
        if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_lurker_action_strafe);
            return;
        }
        if (actor->model->bones[0].state_id == 1) {
            entity_play_sfx_channel_default(ctrl, 3);
            return;
        }
        return;
    }
    entity_w31_d_turn_toward_target(ctrl, 10.0f);
}
