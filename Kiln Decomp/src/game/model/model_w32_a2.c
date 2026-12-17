/* Model creature footstep SFX trigger and sub-handler setter (0x00139C28 - 0x00139CA8). */
#include "common.h"
#include "model/model_w32_a.h"

extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);

void model_w32_a_play_step_sfx_on_frames(ModelW32ACtrl *ctrl, s32 frame_a, s32 frame_b) {
    u16 state = ctrl->actor->skeleton->bone3_state;

    if (state == frame_a) {
        entity_play_sfx_channel_default(ctrl, 4);
    }
    if (state == frame_b) {
        entity_play_sfx_channel_default(ctrl, 5);
    }
}

void model_w32_a_set_sub_handler(ModelW32ACtrl *ctrl, void *sub_handler) {
    ctrl->sub_handler = sub_handler;
    ctrl->sub_timer = 0;
    ctrl->sub_state = 0;
}
