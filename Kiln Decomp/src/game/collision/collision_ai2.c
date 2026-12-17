/* Hover entity update, voice free, hit, alert rise, and death callbacks (0x00144930 - 0x00144B27). */
#include "common.h"
#include "collision/collision_ai.h"

extern s32 effect_burst_run(void *ctrl, void *target);
extern s32 effect_motion_mask_primary(void *ctrl, s32 anim_base);
extern s32 effect_sfx_motion_primary(void *ctrl, s32 anim_base);
// match: entity_ops.h omits trailing f32 volume parameter passed implicitly in $f12
extern u8 entity_alloc_voice(void *slot, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(void *slot, s32 stop_flag);

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void map_hover_guard_orbit_step(HoverEntityCtrl *ctrl, HoverActor *actor);
extern void collision_hover_sync_trail_fx(HoverEntityCtrl *ctrl, HoverActor *actor);

void hover_entity_update(HoverEntityCtrl *ctrl, HoverActor *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
    actor->rot[0] = ctrl->pitch;
    actor->model->bones[1].euler[2] = ctrl->roll;
    if ((ctrl->active != 0) && (entity_w31_d_get_step_handler(ctrl) != ctrl->on_death)) {
        entity_alloc_voice(ctrl, 4, 0x7F, ctrl->actor->pos, 2000.0f);
        collision_hover_sync_trail_fx(ctrl, actor);
    }
}

void hover_entity_free_voice(HoverEntityCtrl *ctrl) {
    entity_free_voice(ctrl, 1);
}

void hover_entity_on_hit(HoverEntityCtrl *ctrl, HoverActor *actor) {
    ctrl->push_vel[1] += 0.1f;
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_hover_guard_orbit_step);
    }
    ctrl->move_speed *= 0.999f;
    hover_entity_apply_velocity(ctrl, actor);
}

void hover_entity_on_alert_rise(HoverEntityCtrl *ctrl, HoverActor *actor) {
    f32 next_vel;

    if (ctrl->step_state == 0) {
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->rise_vel = 0.0f;
    }
    if (effect_motion_mask_primary(ctrl, 8) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_hover_guard_orbit_step);
    }
    ctrl->move_speed *= 0.999f;
    hover_entity_apply_velocity(ctrl, actor);
    next_vel = ctrl->rise_vel + 0.2f;
    ctrl->rise_vel = next_vel;
    actor->pos[1] += next_vel;
}

void hover_entity_on_death(HoverEntityCtrl *ctrl, HoverActor *actor) {
    if (ctrl->step_state == 0) {
        hover_entity_release_trail_fx(ctrl);
    }
    effect_burst_run(ctrl, actor);
}
