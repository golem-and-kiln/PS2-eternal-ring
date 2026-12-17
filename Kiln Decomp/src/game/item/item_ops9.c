#include "item/item_ops.h"

s32 Sound_ScaleSeVolume(s32 volume) {
    s32 scaled;
    s32 is_full;

    is_full = (volume == 0x80);
    scaled = (volume * game_work_state.pad00[0x1D]) / 32;
    if (game_work_state.pad_mode_locked != 0 && !is_full) {
        scaled /= 2;
    }
    if (scaled >= 0x80) {
        scaled = 0x7F;
    }
    if (scaled < 0) {
        scaled = 0;
    }
    return scaled;
}

void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade) {
    SeVoiceSlot *slot;

    if (slot_index >= 0x3F) {
        return;
    }
    slot = &se_voice_slots[slot_index];
    if (slot->active == 0) {
        return;
    }
    if (fade == 0) {
        slot->active = 0;
        slot->timer = 0;
        slot->playing = 0;
        SoundDriver_NoteOff(slot->note_key);
    } else {
        slot->timer = 0;
        slot->state = 0x64;
    }
}
