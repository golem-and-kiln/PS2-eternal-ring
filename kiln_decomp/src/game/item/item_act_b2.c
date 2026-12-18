/* Stat delta color index helper. */
#include "common.h"
#include "item/item_act_b.h"

s32 item_act_b_get_stat_color(s32 value) {
    return (value > 0) ? 0 : ((value == 0) ? 1 : 2);
}
