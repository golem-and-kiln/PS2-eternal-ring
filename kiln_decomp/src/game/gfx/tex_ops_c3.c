/* Stage model slot active callback dispatcher. */
#include "common.h"
#include "gfx/tex_ops_c.h"
#include <stdint.h>

void tex_ops_c_nop(void) {
}

void tex_ops_c_run_active_callbacks(void) {
    s8 unused_buf[0x40];
    TexOpsCModelSlot *slot;
    u16 slot_count;
    u16 prop_count;
    u16 active_slots;
    s32 remaining;
    u16 flags;

    (void)unused_buf;
    slot = (TexOpsCModelSlot *)(uintptr_t)stage_model_slots;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    active_slots = stage_control->active_slots;

    if (slot_count != 0) {
        remaining = slot_count;
        do {
            flags = slot->flags;
            if (flags & 1) {
            } else if (flags & 0x20) {
            } else if (slot->flags2 & 8) {
                model_slot_callbacks[(s32)slot->callback_id](slot);
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }

    slot = (TexOpsCModelSlot *)(uintptr_t)stage_prop_model_slots;
    if (prop_count != 0) {
        remaining = prop_count;
        do {
            flags = slot->flags;
            if (flags & 1) {
            } else if (flags & 0x20) {
            } else if (slot->flags2 & 8) {
                model_slot_callbacks[(s32)slot->callback_id](slot);
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }

    slot = (TexOpsCModelSlot *)(uintptr_t)stage_actor_model_slots;
    if (active_slots != 0) {
        remaining = active_slots;
        do {
            flags = slot->flags;
            if (flags & 1) {
            } else if (flags & 0x20) {
            } else if (slot->flags2 & 8) {
                model_slot_callbacks[(s32)slot->callback_id](slot);
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }
}
