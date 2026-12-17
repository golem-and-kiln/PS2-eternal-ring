#include "common.h"
#include "libdev/libdev_ops.h"

void craft_clear_preview(void) {
    u32 *words = (u32 *)&craft_preview_result;
    u32 idx;

    for (idx = 0; idx < 12; idx++) {
        *words++ = 0;
    }
}
