#include "item/item_ops.h"

void Sound_StepAndPollBgm(void) {
    item_update_bgm_sequence();
    SoundDriver_Remote(1, 0x81020, sound_bgm_poll_reply_buf);
    item_update_se_voices();
    SoundDriver_FlushCommands();
    bgm_driver_state->bgm_counter++;
}
