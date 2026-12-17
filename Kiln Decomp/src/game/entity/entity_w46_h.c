/* Masked value range step helpers (0x0012F688 - 0x0012F7E0). */
#include "common.h"
#include "entity/entity_w46_h.h"

s32 entity_w46_h_step_s16_range(u16 flags, u16 inc_mask, u16 dec_mask, s16 *value, s16 step, s16 min_val, s16 max_val, s32 wrap) {
    s16 cur;
    s16 orig;
    s32 delta;
    s32 result;

    if (value == NULL) {
        return 0;
    }
    cur = *value;
    orig = cur;
    if (flags & inc_mask) {
        cur += step;
    }
    if (flags & dec_mask) {
        cur -= step;
    }
    if (cur < min_val) {
        if (wrap != 0) {
            cur = max_val;
        } else {
            cur = min_val;
        }
    }
    if (cur > max_val) {
        if (wrap != 0) {
            cur = min_val;
        } else {
            cur = max_val;
        }
    }
    *value = cur;
    delta = cur - orig;
    if (delta != 0) {
        result = (delta <= -1) ? -1 : 1;
    } else {
        result = 0;
    }
    return result;
}

s32 entity_w46_h_step_u8_range(u16 flags, u16 inc_mask, u16 dec_mask, u8 *value, u8 step, u8 min_val, u8 max_val, s32 wrap) {
    u8 cur;
    u8 orig;
    s32 delta;
    s32 result;

    if (value == NULL) {
        return 0;
    }
    cur = *value;
    orig = cur;
    if (flags & inc_mask) {
        cur += step;
    }
    if (flags & dec_mask) {
        cur -= step;
    }
    if (cur < min_val) {
        if (wrap != 0) {
            cur = max_val;
        } else {
            cur = min_val;
        }
    }
    if (cur > max_val) {
        if (wrap != 0) {
            cur = min_val;
        } else {
            cur = max_val;
        }
    }
    *value = cur;
    delta = cur - orig;
    if (delta != 0) {
        result = (delta <= -1) ? -1 : 1;
    } else {
        result = 0;
    }
    return result;
}
