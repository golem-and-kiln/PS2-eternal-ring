#include "item/item_ops.h"

void Sound_ResumeStream(void) {
    SoundDriver_Remote(1, 0x3020, 1, 0);
}

void Sound_StopStream(void) {
    if (sound_stream_active != 0) {
        SoundDriver_Remote(1, 0x3050, 1);
        SoundDriver_Remote(1, 0x3030, 1);
        sound_stream_active = 0;
    }
}

void Sound_InitSePointers(void) {
    bgm_driver_state_alt = &bgm_driver_state_buf;
    se_voice_scratch_ptr = &se_voice_scratch_slot;
}

void Sound_ClearSeVoiceSlots(void) {
    u8 *slot_bytes;
    u32 i;

    slot_bytes = (u8 *)se_voice_slots;
    for (i = 0; i < 0x2000; i++) {
        *slot_bytes++ = 0;
    }
}
