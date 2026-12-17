#include "item/item_ops.h"
#include <eekernel.h>
#include <libgraph.h>

void Sound_InitAudioSystem(void) {
    SoundDriver_Init();
    SoundDriver_Remote(1, 0x100, 0xA, 0x800);
    Sound_InitSePointers();
    Sound_ClearSeVoiceSlots();
    bgm_driver_state_buf.current_slot = -1;
    bgm_driver_state = &bgm_driver_state_buf;
    bgm_driver_state->reverb_slot = SoundDriver_AddReverb(4, 0x2700, 0x2700, 0x28, 0x28, 0x2700, 0x2700);
    SoundDriver_ApplyReverb(bgm_driver_state->reverb_slot);
    SoundDriver_EnableOutput();
    FlushCache(0);
    sceGsSyncV(0);
    voice_adx_searched = 0;
}
