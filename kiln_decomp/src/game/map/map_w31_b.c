/* Winged map object vertical flight states and bone visibility helpers (0x0014D5F0 - 0x0014D930). */
#include "common.h"
#include "map/map_w31_b.h"

extern s32 entity_act_c_blend_or_play(MapW31BCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(MapW31BActor *actor, s32 channel, s32 anim_id);
extern void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
extern void entity_actor_move_forward(MapW31BActor *actor, f32 speed);
extern s32 entity_play_actor_anim(MapW31BActor *actor, s32 channel, s32 anim_id, s32 loop);
extern f32 entity_w31_d_turn_toward_target(MapW31BCtrl *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(MapW31BCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern void map_w49_e_winged_hover(MapW31BCtrl *ctrl, MapW31BActor *actor);
extern void map_w48_e_wing_strafe_shoot(MapW31BCtrl *ctrl);
extern void map_w44_a_wing_strafe_step(void *ctrl, void *actor);

void map_w31_b_idle_step(MapW31BCtrl *ctrl) {
    if (ctrl->sub_state == 0) {
        entity_w31_d_turn_toward_target(ctrl, map_w31_b_winged_turn_rate);
        entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->phase_timer, 0x14, 0.2f, 1);
    }
}

void map_w31_b_move_forward_step(MapW31BCtrl *ctrl, MapW31BActor *actor) {
    entity_w31_d_turn_toward_target(ctrl, map_w31_b_winged_turn_rate);
    entity_actor_move_forward(actor, map_wing_forward_speed);
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->phase_timer, 0x14, 0.2f, 1);
}

void map_w31_b_rise_step(MapW31BCtrl *ctrl, MapW31BActor *actor) {
    s8 sub_state;
    s32 phase_timer;

    sub_state = ctrl->sub_state;
    phase_timer = ctrl->phase_timer;
    switch (sub_state) {
    case 0:
        if (entity_act_c_blend_or_play(ctrl, 1, 0xD, phase_timer, 8, 0.35f, 1) != 0) {
            ctrl->step_timer = 0;
            sub_state = 1;
        }
        break;
    case 1:
        entity_act_h_ease_f32_clamped(&actor->pos[1], ctrl->target_pos[1] - map_w31_b_rise_height_offset, 0.1f, map_w31_b_rise_max_step);
        if ((ctrl->step_timer >= 0x1F) && (entity_act_c_is_anim_finished(actor, 1, 0xD) != 0)) {
            entity_play_actor_anim(actor, 1, 0, 1);
        }
        break;
    }
    ctrl->sub_state = sub_state;
    ctrl->phase_timer = phase_timer;
}

void map_w31_b_descend_step(MapW31BCtrl *ctrl, MapW31BActor *actor) {
    s8 sub_state;
    s32 phase_timer;

    sub_state = ctrl->sub_state;
    phase_timer = ctrl->phase_timer;
    switch (sub_state) {
    case 0:
        ctrl->velocity[1] = 0.0f;
        sub_state = 1;
        /* fallthrough */
    case 1:
        entity_act_h_ease_f32_clamped(&actor->pos[1], ctrl->target_pos[1] - map_w31_b_descend_height_offset, 0.1f, map_wing_descend_max_step);
        entity_act_c_blend_or_play(ctrl, 1, 0xE, phase_timer, 0x1E, 0.08f, 0);
        if (map_w31_b_get_target_height_diff(ctrl) > (-map_w31_b_descend_height_offset - 100.0f)) {
            map_w31_b_set_action_if_changed(ctrl, (MapW31BActionFn)(void *)map_w44_a_wing_strafe_step);
            return;
        }
        break;
    }
    ctrl->sub_state = sub_state;
    ctrl->phase_timer = phase_timer;
}

s32 map_w31_b_select_action(MapW31BCtrl *ctrl) {
    ctrl->track_target = 1;
    return entity_w41_b_change_band_step_handler(ctrl, map_w49_e_winged_hover, map_w49_e_winged_hover, map_w48_e_wing_strafe_shoot, map_w48_e_wing_strafe_shoot, map_w48_e_wing_strafe_shoot);
}

void map_w31_b_set_wing_bones_visible(MapW31BActor *actor, s32 visible) {
    actor->model->bones[7].visible = visible;
    actor->model->bones[6].visible = visible;
}

void map_w31_b_set_action(MapW31BCtrl *ctrl, MapW31BActionFn action_fn) {
    ctrl->wing_action_fn = action_fn;
    ctrl->phase_timer = 0;
    ctrl->sub_state = 0;
}

void map_w31_b_set_action_if_changed(MapW31BCtrl *ctrl, MapW31BActionFn action_fn) {
    if (ctrl->wing_action_fn != action_fn) {
        map_w31_b_set_action(ctrl, action_fn);
    }
}

f32 map_w31_b_get_target_height_diff(MapW31BCtrl *ctrl) {
    return ctrl->target_pos[1] - ctrl->actor->pos[1];
}
