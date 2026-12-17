/* Actor model visibility flag synchronization (0x001BAD68 - 0x001BADC4). */
#include "common.h"
#include "ui/ui_w29_g.h"
#include <stdint.h>

s32 ui_w29_g_sync_actor_model_flag(UiW29GActorSlot *slot) {
    f32 unused_vec[4];
    UiW29GActor *actor;

    (void)unused_vec;
    actor = slot->actor;
    if (actor->model_index == 0xFFFF) {
        actor->flags &= 0xFFDF;
        return 0;
    }
    if (((UiW29GModelSlot *)(uintptr_t)(u32)stage_model_slots)[actor->model_index].flags & 0x20) {
        actor->flags |= 0x20;
        return 1;
    }
    actor->flags &= 0xFFDF;
    return 0;
}
