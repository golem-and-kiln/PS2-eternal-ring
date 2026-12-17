#include "item/item_ops.h"

void Sound_ForceFadeAllSeVoices(void) {
    SeVoiceSlot *slot;
    s32 i;

    slot = se_voice_slots;
    for (i = 0x3E; i >= 0; i--) {
        if (slot->active != 0 && slot->state != 0x64) {
            slot->state = 0x64;
            slot->timer = 0;
        }
        slot++;
    }
}

void Sound_StopAllSeVoices(void) {
    SeVoiceSlot *slot;
    s32 i;

    slot = se_voice_slots;
    for (i = 0x3E; i >= 0; i--) {
        SoundDriver_NoteOff(slot->note_key);
        slot->active = 0;
        slot->playing = 0;
        slot++;
    }
}
