/* Map flyer entity movement, callback dispatch, and wing animation (0x0014DDD8 - 0x0014E114). */
#include "common.h"
#include "map/map_w31_i.h"

extern f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta);
extern void entity_act_h_ease_f32_clamped(f32 *value, f32 target, f32 rate_up, f32 rate_down);
extern void entity_actor_move_forward(MapW31IActor *actor, f32 speed);
// match: retail callers pass extra pos and volume args ignored by entity_alloc_voice
extern u8 entity_alloc_voice(MapW31ICtrl *ctrl, s32 index, s32 param_a, f32 *pos, f32 volume);
extern f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_w31_d_get_step_handler(MapW31ICtrl *ctrl);
extern void map_flyer_update_aura_fx(MapW31ICtrl *ctrl, MapW31IActor *actor);

void map_w31_i_step_move_speed(MapW31ICtrl *ctrl) {
    s32 next_timer;

    switch (ctrl->move_state) {
    case 0:
        ctrl->move_timer = entity_rand_range(0x1E, 0xB4);
        ctrl->move_state = entity_rand_range(1, 3);
        break;
    case 1:
        break;
    case 2:
        entity_act_h_ease_f32_clamped(&ctrl->move_speed, map_flyer_cruise_move_speed, 0.01f, mapobj_flyer_speed_ease_max_step[0]);
        break;
    case 3:
        entity_act_h_ease_f32_clamped(&ctrl->move_speed, map_w31_i_target_speed_fast, 0.01f, mapobj_flyer_speed_ease_max_step[0]);
        break;
    }

    next_timer = ctrl->move_timer - 1;
    ctrl->move_timer = next_timer;
    if (next_timer < 0) {
        ctrl->move_state = 0;
    }
}

void map_w31_i_ease_move_speed(MapW31ICtrl *ctrl) {
    entity_act_h_ease_f32_clamped(&ctrl->move_speed, map_flyer_cruise_move_speed, 0.01f, map_w31_i_flyer_ease_max_step[0]);
}

void map_w31_i_set_cb_b(MapW31ICtrl *ctrl, MapW31ICallbackFn callback) {
    ctrl->cb_b = callback;
    ctrl->timer_b = 0;
    ctrl->state_b = 0;
}

void map_w31_i_set_cb_a(MapW31ICtrl *ctrl, MapW31ICallbackFn callback) {
    ctrl->cb_a = callback;
    ctrl->timer_a = 0;
    ctrl->state_a = 0;
}

void map_w31_i_set_cb_c(MapW31ICtrl *ctrl, MapW31ICallbackFn callback) {
    ctrl->cb_c = callback;
    ctrl->timer_c = 0;
    ctrl->move_state = 0;
}

void map_w31_i_set_cb_c_if_changed(MapW31ICtrl *ctrl, MapW31ICallbackFn callback) {
    if (ctrl->cb_c != callback) {
        map_w31_i_set_cb_c(ctrl, callback);
    }
}

void map_w31_i_update_flyer(MapW31ICtrl *ctrl, MapW31IActor *actor) {
    f32 pitch;
    f64 abs_pitch;

    ctrl->timer_b += 1;
    ctrl->cb_b(ctrl, actor);
    ctrl->timer_a += 1;
    ctrl->cb_a(ctrl, actor);
    ctrl->timer_c += 1;
    ctrl->cb_c(ctrl, actor);
    map_w31_i_update_wings(actor);

    pitch = entity_act_d_wrap_angle_add(actor->rot[0], ctrl->pitch_speed);
    actor->rot[0] = pitch;
    abs_pitch = (f64)pitch;
    if (abs_pitch < 0.0) {
        abs_pitch = -abs_pitch;
    }
    if (abs_pitch > (f64)((40.0f * PI) / 180.0f)) {
        actor->rot[0] = (actor->rot[0] < ((-40.0f * PI) / 180.0f))
            ? ((-40.0f * PI) / 180.0f)
            : ((actor->rot[0] > ((40.0f * PI) / 180.0f)) ? ((40.0f * PI) / 180.0f) : actor->rot[0]);
        ctrl->pitch_speed *= 0.5f;
    }

    actor->rot[1] = entity_act_d_wrap_angle_add(actor->rot[1], ctrl->yaw_speed);
    entity_actor_move_forward(actor, ctrl->move_speed);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_die) {
        map_flyer_update_aura_fx(ctrl, actor);
        entity_alloc_voice(ctrl, 2, 0x7F, ctrl->actor->pos, 1200.0f);
    }
}

void map_w31_i_update_wings(MapW31IActor *actor) {
    MapW31IModel *model;
    f32 neg_angle;

    if (map_w31_i_wing_last_frame != game_frame_counter) {
        mapobj_flyer_wing_flap_angle = entity_ping_pong_deg(&map_w31_i_wing_ping_pong_deg, &map_flyer_wing_ping_pong_dir, 0x14, -0x32, 0x28);
        map_w31_i_wing_last_frame = game_frame_counter;
    }
    neg_angle = -mapobj_flyer_wing_flap_angle;
    model = actor->model;
    model->bones[4].rot[1] = mapobj_flyer_wing_flap_angle;
    model->bones[5].rot[1] = mapobj_flyer_wing_flap_angle;
    model->bones[3].rot[1] = neg_angle;
    model->bones[2].rot[1] = neg_angle;
}
