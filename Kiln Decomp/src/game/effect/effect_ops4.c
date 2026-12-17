/* Effect beam recovery state callback. */
#include "effect/effect_ops.h"

extern s32 entity_act_c_blend_channels(EffectController *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void effect_beam_idle_wait(EffectController *ctrl);

void effect_beam_recover(EffectController *ctrl) {
    ctrl->track_target = 0;
    if (entity_act_c_blend_channels(ctrl, 7, 0, ctrl->step_timer, 0x78, 1, 0.1f) != 0) {
        entity_w31_d_queue_step_handler(ctrl, effect_beam_idle_wait);
    }
}
