#include "common.h"
#include "sound/sound_ops_a.h"

void sound_ops_a_set_se_pos(s32 slot_index, f32 pos_x, f32 pos_y, f32 pos_z, f32 range) {
    SoundOpsASeVoiceSlot *slot;

    if (slot_index >= 0x3F) {
        sound_se_slot_overflow[0] = 1;
        return;
    }
    slot = &se_voice_slots[slot_index];
    if (slot->active != 0 && slot->state == 2) {
        slot->local_pos[0] = pos_x;
        slot->local_pos[1] = pos_y;
        slot->local_pos[2] = pos_z;
        slot->range = range;
    }
}
