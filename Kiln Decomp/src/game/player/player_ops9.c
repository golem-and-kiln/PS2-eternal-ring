/* Player/unit combat alert-turn callback. */
#include "player/player_ops.h"

extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
// match: entity_ops3.c omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_act_c_step_blend_and_play(void *slot, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_abs_turn_toward_target(void *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn1, void *fn2, void *fn3, void *fn4, void *fn5);
extern void entity_w46_b_combat_wander(PlayerCtrl *ctrl, PlayerActor *actor);
extern void player_combat_approach(PlayerCtrl *ctrl, PlayerActor *actor);
extern void entity_w37_e_combat_advance(PlayerCtrl *ctrl, PlayerActor *actor);

void player_combat_alert_turn(PlayerCtrl *ctrl) {
    f32 speed = 0.1f;

    ctrl->phase = 0;
    entity_act_c_blend_or_play(ctrl, 1, 0xD, ctrl->step_timer, 0x14, speed, 1);
    entity_act_c_step_blend_and_play(ctrl, 0, 0xC, ctrl->step_timer, 0xA, 1, speed);
    if (entity_w31_d_abs_turn_toward_target(ctrl, 10.0f) <= 0.2617994f) {
        entity_w41_b_set_band_step_handler(ctrl, player_combat_approach, player_combat_approach, entity_w37_e_combat_advance,
                      entity_w37_e_combat_advance, entity_w46_b_combat_wander);
    }
}
