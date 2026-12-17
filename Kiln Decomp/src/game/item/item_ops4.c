#include "item/item_ops.h"

void Sound_BeginBgmFadeOut(void) {
    if (bgm_driver_state->current_slot != -1) {
        bgm_driver_state->fade_step = 1;
    }
    item_apply_bgm_fade_volume();
}
