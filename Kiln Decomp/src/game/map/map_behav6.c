/* Map sentry callbacks and map lurker init, idle, and alert states. */
#include "common.h"
#include "map/map_behav.h"

extern void entity_set_part_flag(MapBehavActor *actor, s32 index, s8 flag);
extern s32 effect_burst_run(MapBehavCtrl *ctrl, void *target);
extern s32 effect_sfx_motion_primary(MapBehavCtrl *ctrl, s32 mode);

extern void entity_act_c_set_bone_channel_mask_range(MapBehavActor *actor, s32 param1, s32 param2, s32 param3);
extern void entity_act_c_step_ctrl(MapBehavCtrl *ctrl, MapBehavActor *actor);
// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(MapBehavCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(MapBehavActor *actor, s32 channel, s32 anim_id);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(MapBehavCtrl *ctrl, s32 channel);
extern f32 entity_w31_d_turn_toward_target(MapBehavCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapBehavCtrl *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_lurker_action_watch(MapBehavCtrl *ctrl, MapBehavActor *actor);
extern void map_lurker_action_strafe(MapBehavCtrl *ctrl, MapBehavActor *actor);

void map_sentry_cleanup(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
}

void map_sentry_on_hit(MapBehavCtrl *ctrl) {
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_sentry_action_idle);
    }
}

void map_sentry_on_die(MapBehavCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        ctrl->state_flags &= ~1;
    }
    effect_burst_run(ctrl, target);
}

void map_lurker_init(MapBehavCtrl *ctrl) {
    ctrl->on_cleanup = map_lurker_cleanup;
    ctrl->on_hit_b = ctrl->on_hit_a = map_lurker_on_hit;
    ctrl->on_extra = map_lurker_on_extra;
    ctrl->on_die = map_lurker_on_die;
    entity_set_part_flag(ctrl->actor, 0xD, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xC, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 6, 9, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xE, 0x11, 2);
    if (ctrl->actor->voice_range == 0.0f) {
        ctrl->actor->voice_range = 1000.0f;
    }
    entity_w31_d_queue_step_handler(ctrl, map_lurker_action_idle);
}

void map_lurker_action_idle(MapBehavCtrl *ctrl) {
    f32 speed;

    speed = 0.2f;
    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_lurker_action_alert, map_lurker_action_alert, map_lurker_action_alert, NULL);
}

void map_lurker_action_alert(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    f32 speed;

    if (ctrl->step_state == 0) {
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->step_state += 1;
    }
    speed = 0.1f;
    entity_act_c_blend_or_play(ctrl, 1, 0xC, ctrl->step_timer, 0xA, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 0xC, ctrl->step_timer, 0xA, speed, 0) != 0) {
        if (entity_act_c_is_anim_finished(actor, 0, 0xC) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_lurker_action_strafe, map_lurker_action_watch, map_lurker_action_watch, map_lurker_action_step);
        }
        if (actor->model->bones[0].state_id >= 0xA) {
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
        }
    }
}
