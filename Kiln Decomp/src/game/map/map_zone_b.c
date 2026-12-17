/* Map zone B hit/die callbacks, idle motion, and jump parameter setup (0x00145EF8 - 0x00145FE7). */
#include "common.h"
#include "map/map_zone_b.h"

extern s32 effect_burst_run(MapZoneBCtrl *ctrl, void *target);
extern s32 effect_push_and_step_motion(MapZoneBCtrl *ctrl, s32 anim_base, s32 part_mask);

extern s32 entity_act_c_blend_channels(MapZoneBCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapZoneBCtrl *ctrl, void *handler);
extern void map_w30_f_patrol_step(void *ctrl, void *actor);

void map_zone_b_on_hit(MapZoneBCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->active_flag = 0;
    }
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        ctrl->active_flag = 1;
        entity_w31_d_queue_step_handler(ctrl, map_w30_f_patrol_step);
    }
}

void map_zone_b_on_die(MapZoneBCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        ctrl->active_flag = 0;
    }
    effect_burst_run(ctrl, target);
}

s32 map_zone_b_play_idle_motion(MapZoneBCtrl *ctrl) {
    return entity_act_c_blend_channels(ctrl, 3, 0, ctrl->step_timer, 0x28, 1, 0.25f);
}

void map_zone_b_set_jump_params(MapZoneBCtrl *ctrl, f32 speed, f32 min_dist, s32 use_alt) {
    ctrl->min_dist = min_dist;
    ctrl->mode = 0;
    ctrl->mode_timer = 0;
    ctrl->move_speed = speed;
    if (speed > 0.0f) {
        ctrl->anim_b = 0xD;
        ctrl->anim_a = (use_alt != 0) ? 0xA : 0xD;
    } else {
        ctrl->anim_b = 0xC;
        ctrl->anim_a = (use_alt != 0) ? 0xB : 0xC;
    }
}
