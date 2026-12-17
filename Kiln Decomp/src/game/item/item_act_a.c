/* Item tier lookup helper. */
#include "common.h"
#include "item/item_act_a.h"

s32 item_act_a_get_item_tier(s32 item_id) {
    if (item_id == 0 || item_id == 0x7F) {
        return 0;
    }
    if (item_id < 0x51) {
        if ((item_id - 1) % 20 < 4) {
            return 1;
        }
        if ((item_id - 1) % 20 < 8) {
            return 2;
        }
        if ((item_id - 1) % 20 < 0xA) {
            return 3;
        }
        if ((item_id - 1) % 20 < 0x11) {
            return 4;
        }
        return 5;
    }
    if ((item_id - 1) % 10 < 3) {
        return 1;
    }
    if ((item_id - 1) % 10 < 5) {
        return 2;
    }
    if ((item_id - 1) % 10 < 6) {
        return 3;
    }
    if ((item_id - 1) % 10 <= 8) {
        return 4;
    }
    return 5;
}
