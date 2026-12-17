/* Acceleration frame count and float sign helpers. */
#include "common.h"
#include "save/save_ui_a.h"

s32 save_ui_a_calc_accel_frames(f32 step, f32 target_dist) {
    s32 count = 0;
    s32 sum = count;

    while (((step * (f32)sum) * 0.5f) < target_dist) {
        count += 1;
        sum = (count * count) + count;
    }
    return count - 1;
}

s32 save_ui_a_signf(f32 value) {
    s32 sign = -1;

    if (!(value < 0.0f)) {
        sign = 0;
        if (value > 0.0f) {
            sign = 1;
        }
    }
    return sign;
}
