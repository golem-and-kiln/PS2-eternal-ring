/* Stage slot 0xDA UV scrolling update. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include <stdint.h>

void gfx_scroll_stage_slot_14700(void) {
    GfxModelSlot *slot;

    slot = &((GfxModelSlot *)(uintptr_t)stage_model_slots)[0xDA];
    core_wave_omd_packet_uv(slot, slot->omd_packet_end, 0x80, 0.03f);
    core_wave_omd_packet_normal_y(slot, slot->omd_packet_end, 0x50, 0.8f);
}
