/* Flyer entity pitch adjustment step (0x0014DAC8 - 0x0014DC94). */
#include "common.h"
#include "map/map_w44_a.h"

extern s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit);
extern void map_w31_i_ease_move_speed(void *ctrl);
extern void map_w31_i_set_cb_c_if_changed(void *ctrl, MapW44AFlyerCb callback);
extern void map_w31_i_step_move_speed(void *ctrl);

void map_w44_a_flyer_pitch_step(MapW44AFlyerCtrl *ctrl, MapW44AActor *actor) {
    f32 height_diff;
    f32 min_pitch;
    f32 pitch_speed;
    f32 pitch_step;
    f32 clamped_pitch;
    f64 abs_diff;
    f64 abs_limit;

    if (ctrl->state_b == 0) {
        ctrl->state_b++;
    }
    height_diff = actor->pos[1] - ctrl->base_y;
    abs_diff = (f64)height_diff;
    if (abs_diff < 0.0) {
        abs_diff = -abs_diff;
    }
    abs_limit = (f64)actor->height_limit;
    if (abs_limit < 0.0) {
        abs_limit = -abs_limit;
    }
    if (abs_diff > abs_limit) {
        pitch_step = (map_flyer_pitch_step_deg * PI) / 180.0f;
        if (!(height_diff < 0.0f)) {
            pitch_step = -pitch_step;
        }
        entity_act_h_add_clamped_f32(&ctrl->pitch_speed, pitch_step, (map_flyer_max_pitch_speed_deg * PI) / 180.0f);
        map_w31_i_set_cb_c_if_changed(ctrl, map_w31_i_ease_move_speed);
        return;
    }

    min_pitch = (map_flyer_turn_min_deg * PI) / 180.0f;
    pitch_speed = ctrl->pitch_speed * map_flyer_turn_damping;
    ctrl->pitch_speed = pitch_speed;
    if (pitch_speed >= min_pitch) {
        clamped_pitch = pitch_speed;
    } else if (pitch_speed <= -min_pitch) {
        clamped_pitch = pitch_speed;
    } else {
        clamped_pitch = (pitch_speed < 0.0f) ? -min_pitch : min_pitch;
    }
    ctrl->pitch_speed = clamped_pitch;
    map_w31_i_set_cb_c_if_changed(ctrl, map_w31_i_step_move_speed);
}
