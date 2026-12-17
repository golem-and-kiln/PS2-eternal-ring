/* Entity parent ID queries, angle math utilities, and mode/animation helpers (0x00131448 - 0x001316A4). */
#include "common.h"
#include <stdlib.h>
#include "entity/entity_act_d.h"
#include <math.h>

extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate); /* match: retail returns f32 step delta */
extern f64 fabs(f64 value);

u16 entity_act_d_get_parent_id(EntityActDCtrl *ctrl) {
    if (ctrl == NULL) {
        return 0;
    }
    return (ctrl->parent != NULL) ? ctrl->parent->entity_id : 0;
}

s32 entity_act_d_has_parent_id(EntityActDCtrl *ctrl, s32 target_id) {
    u16 model_id;

    if (ctrl == NULL) {
        model_id = 0;
    } else {
        model_id = (ctrl->parent != NULL) ? ctrl->parent->entity_id : 0;
    }
    return model_id == target_id;
}

s32 entity_act_d_rand_percent(void) {
    return rand() % 101;
}

f32 entity_act_d_sin_quarter_turn(s32 step, s32 total) {
    return sinf(((f32)step * HALF_PI) / (f32)total);
}

f32 entity_act_d_sin_half_turn(s32 step, s32 total) {
    return sinf(((f32)step * PI) / (f32)total);
}

f32 entity_act_d_abs_angle_diff(f32 angle_a, f32 angle_b) {
    return (f32)fabs((f64)entity_act_h_wrap_angle_diff(angle_a, angle_b));
}

f32 entity_act_d_abs_turn_step(f32 *value, f32 target, f32 rate) {
    return (f32)fabs((f64)entity_act_h_ease_angle_toward(value, target, rate));
}

f32 entity_act_d_wrap_angle_add(f32 angle, f32 delta) {
    f32 sum;

    sum = angle + delta;
    while (PI < sum) {
        sum -= TWO_PI;
    }
    while (sum < -PI) {
        sum += TWO_PI;
    }
    return sum;
}

void entity_act_d_set_mode(EntityActDCtrl *ctrl, u8 mode) {
    ctrl->mode = mode;
    ctrl->step_state = 0;
    ctrl->step_timer = 0;
}

s32 entity_act_d_is_past_anim_end(EntityActDCtrl *ctrl, s16 frame) {
    return frame >= ctrl->actor->anim_data->max_frame;
}
