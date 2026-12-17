/* Debug parameter tuning and adjustment helpers. */
#include "entity/entity_ops.h"

void debug_tune_f32_default(TunerF32Field *entries, s32 count) {
    entity_debug_tune_f32(entries, count, entity_tuner_f32_fmt, 0);
}

s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, s32 wrap, f32 step, f32 min_val, f32 max_val) {
    f32 initial;
    f32 current;
    s32 delta;
    s32 sign;

    if (target == NULL) {
        return 0;
    }
    current = *target;
    initial = current;
    if (buttons & inc_mask) {
        current += step;
    }
    if (buttons & dec_mask) {
        current -= step;
    }
    if (current < min_val) {
        current = (wrap != 0) ? max_val : min_val;
    }
    if (max_val < current) {
        current = (wrap != 0) ? min_val : max_val;
    }
    *target = current;
    delta = (s32)(current - initial);
    if (delta != 0) {
        sign = (delta <= -1) ? -1 : 1;
    } else {
        sign = 0;
    }
    return sign;
}

s32 debug_adjust_s32(u16 buttons, u16 inc_mask, u16 dec_mask, s32 *target, s32 step, s32 min_val, s32 max_val, s32 wrap) {
    s32 initial;
    s32 current;
    s32 delta;
    s32 sign;

    if (target == NULL) {
        return 0;
    }
    current = *target;
    initial = current;
    if (buttons & inc_mask) {
        current += step;
    }
    if (buttons & dec_mask) {
        current -= step;
    }
    if (current < min_val) {
        current = (wrap != 0) ? max_val : min_val;
    }
    if (max_val < current) {
        current = (wrap != 0) ? min_val : max_val;
    }
    *target = current;
    delta = current - initial;
    if (delta != 0) {
        sign = (delta <= -1) ? -1 : 1;
    } else {
        sign = 0;
    }
    return sign;
}
