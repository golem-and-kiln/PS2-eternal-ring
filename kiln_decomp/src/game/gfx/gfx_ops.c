/* Stage model visibility group enables. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include <stdint.h>

void gfx_enable_stage_model_groups(void) {
    GfxModelSlot *slot;
    s32 count;

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[1];
    count = 0x15;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0x18];
    count = 0xD;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0x27];
    count = 0x21;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0x4A];
    count = 0x22;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0x6E];
    count = 0x25;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0x95];
    count = 9;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0xA0];
    count = 9;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0xAB];
    count = 0x15;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0xC2];
    count = 0x1A;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0xDE];
    count = 0x1A;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0xFA];
    count = 6;
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);
}

void gfx_enable_stage_model_range(void) {
    GfxModelSlot *slot;
    s32 count;

    count = 0x20;
    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[7];
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);
}
