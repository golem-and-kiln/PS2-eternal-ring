/* Entity fixed-slot SFX and voice allocation helpers. */
#include "entity/entity_ops.h"

extern void Sound_StopOrFadeSeSlot(s32 voice_id, s32 stop_flag);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
// match: wrapper omits trailing pos/volume parameters passed implicitly by caller
extern s32 sound_ops_a_play_se_3d_loop(s32 sfx_id, s32 param_a, s32 param_b);

s32 entity_play_sfx_1c4(EntitySlot *slot) {
    return sound_ops_a_play_se_3d(slot->actor->data->sfx_ids[0x10],
                         (slot->sfx_params[0][1] << 0x10) | slot->sfx_params[0][0],
                         slot->actor->position, 2500.0f);
}

s32 entity_play_sfx_1c6(EntitySlot *slot) {
    return sound_ops_a_play_se_3d(slot->actor->data->sfx_ids[0x11],
                         (slot->sfx_params[1][1] << 0x10) | slot->sfx_params[1][0],
                         slot->actor->position, 2500.0f);
}

u8 entity_alloc_voice(EntitySlot *slot, s32 index, s32 param_a, s32 param_b) {
    if (slot->voice_id >= 0x50U) {
        slot->voice_id = sound_ops_a_play_se_3d_loop(slot->actor->data->sfx_ids[index + 0x10], param_a, param_b);
    }
    return slot->voice_id;
}

void entity_free_voice(EntitySlot *slot, s32 stop_flag) {
    if (slot->voice_id < 0x50U) {
        Sound_StopOrFadeSeSlot(slot->voice_id, stop_flag != 0);
        slot->voice_id = 0x50U;
    }
}
