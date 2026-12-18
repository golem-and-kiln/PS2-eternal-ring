/* Stage model slot transform synchronization (0x00119568 - 0x00119670). */
#include <stdint.h>
#include "common.h"
#include "core/core_w44_d.h"

void core_w44_d_sync_slot_transforms(void) {
    CoreW44DModelSlot *slot;
    CoreW44DPlacementEntry *entry;
    u16 prop_count;
    u16 active_slots;
    s32 remaining;

    prop_count = stage_control->prop_count;
    active_slots = stage_control->active_slots;
    slot = (CoreW44DModelSlot *)(uintptr_t)stage_prop_model_slots;
    if (prop_count != 0) {
        remaining = prop_count;
        do {
            if (slot->model_info->entry_index != 0) {
                entry = &stage_prop_placements[slot->model_info->entry_index];
                if (entry->active != 0) {
                    Vector_Copy(entry->pos, slot->pos);
                    Vector_Copy(entry->rot, slot->rot);
                }
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }
    slot = (CoreW44DModelSlot *)(uintptr_t)stage_actor_model_slots;
    if (active_slots != 0) {
        remaining = active_slots;
        do {
            if (slot->model_info->entry_index != 0) {
                entry = &stage_actor_placements[slot->model_info->entry_index];
                if (entry->active != 0) {
                    Vector_Copy(entry->pos, slot->pos);
                    Vector_Copy(entry->rot, slot->rot);
                }
            }
            remaining--;
        } while (remaining != 0);
    }
}
