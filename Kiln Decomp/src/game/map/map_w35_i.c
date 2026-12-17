/* Map zone C guardian death handler and animation mode helpers (0x00151200 - 0x0015132C). */
#include "common.h"
#include "map/map_w35_i.h"

extern s32 effect_burst_run(MapW35ICtrl *ctrl, void *target);
extern s32 entity_act_c_blend_or_play(MapW35ICtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern void entity_act_e_deactivate(MapW35ICtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(MapW35ICtrl *ctrl, f32 delta_y);
extern s32 entity_play_sfx_1c6(MapW35ICtrl *ctrl);

void map_w35_i_guardian_die(MapW35ICtrl *ctrl, MapW35IActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->vel[1] = 0.0f;
        ctrl->rise_accel = 0.2f;
        entity_play_sfx_1c6(ctrl);
        ctrl->active_flag = 0;
        ctrl->step_state += 1;
    }
    effect_burst_run(ctrl, actor);
    ctrl->vel[1] += ctrl->rise_accel;
    ctrl->state_flags |= 8;
    if (entity_ctrl_apply_vertical_step(ctrl, ctrl->vel[1]) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}

s32 map_w35_i_set_anim_mode(MapW35ICtrl *ctrl, s8 anim_mode, s32 blend, f32 blend_speed) {
    if (ctrl->anim_mode != anim_mode) {
        ctrl->anim_mode = anim_mode;
        ctrl->mode = 0;
    }
    return entity_act_c_blend_or_play(ctrl, 2, (u8)anim_mode, ctrl->mode, (s16)blend, blend_speed, 1);
}

s32 map_w35_i_set_track_mode(MapW35ICtrl *ctrl, s8 track_mode) {
    if (ctrl->track_target != track_mode) {
        ctrl->track_target = track_mode;
        ctrl->mode_timer = 0;
    }
    return entity_act_c_blend_or_play(ctrl, 1, (u8)track_mode, ctrl->mode_timer, 0x78, 0.06f, 1);
}
