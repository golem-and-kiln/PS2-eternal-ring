/* Entity combat advance step handler (0x00134DB0 - 0x00134F6C). */
#include "common.h"
#include "entity/entity_w37_e.h"

extern s32 entity_act_c_try_play_anim(void *ctrl, s32 channel, s32 anim_id, s32 loop, f32 blend_speed);
// match: retail caller passes speed before flags and trailing f32 in $f12
extern s32 entity_act_c_step_blend_and_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern f32 entity_w31_d_abs_turn_toward_target(void *ctrl, f32 turn_rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 model_combat_can_attack(void *ctrl, void *target);
extern void player_combat_approach(EntityW37ECtrl *ctrl, EntityW37EActor *actor);
extern void entity_w46_b_combat_attack_step(EntityW37ECtrl *ctrl, EntityW37EActor *actor);

void entity_w37_e_combat_advance(EntityW37ECtrl *ctrl, EntityW37EActor *actor) {
    f32 blend_speed;

    switch (ctrl->step_state) {
    case 0:
        entity_act_c_try_play_anim(ctrl, 0, 0xC, 1, 0.5f);
        entity_act_c_step_blend_and_play(ctrl, 1, 0, ctrl->step_timer, 0xF, 0.1f, 1);
        if (entity_w31_d_abs_turn_toward_target(ctrl, 5.0f) <= 0.08726647f) {
            ctrl->phase = 1;
            ctrl->step_state++;
            ctrl->velocity[0] = 0.0f;
            ctrl->velocity[1] = 0.0f;
            ctrl->velocity[2] = 0.0f;
            ctrl->velocity[3] = 0.0f;
            ctrl->step_timer = 0;
        } else {
            ctrl->phase = 0;
        }
        entity_w41_b_set_band_step_handler(ctrl, player_combat_approach, player_combat_approach,
                      NULL, NULL, entity_w37_e_recover_push);
        break;
    case 1:
        blend_speed = 0.25f;
        entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0xA, blend_speed, 1);
        entity_act_c_step_blend_and_play(ctrl, 1, 1, ctrl->step_timer, 0xA, blend_speed, 1);
        if (model_combat_can_attack(ctrl, actor) == 0) {
            entity_w31_d_queue_step_handler(ctrl, entity_w37_e_recover_push);
        } else {
            entity_w41_b_set_band_step_handler(ctrl, entity_w46_b_combat_attack_step, entity_w46_b_combat_attack_step, entity_w46_b_combat_attack_step,
                          NULL, entity_w37_e_recover_push);
        }
        break;
    }
}
