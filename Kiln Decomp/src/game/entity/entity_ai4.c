/* Entity caster AI attack A state. */
#include "common.h"
#include "entity/entity_ai.h"

extern s32 entity_act_c_blend_channels(EntityAiCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_act_c_blend_or_play(EntityAiCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(EntityAiCtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(EntityAiCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(EntityAiCtrl *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(EntityAiCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern void enemy_w48_f_caster_decide(EntityAiCtrl *ctrl, EntityAiActor *actor);
extern void enemy_w48_f_caster_attack_b(EntityAiCtrl *ctrl, EntityAiActor *actor);
extern void enemy_w48_f_caster_spell(EntityAiCtrl *ctrl, EntityAiActor *actor);
extern s32 enemy_w48_f_caster_move(EntityAiCtrl *ctrl, EntityAiActor *actor, s32 play_intro);

void entity_caster_attack_a(EntityAiCtrl *ctrl, EntityAiActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            ctrl->anim_sub = 0;
            if (ctrl->phase != 0) {
                ctrl->step_state = 1;
            } else {
                ctrl->step_state = 2;
            }
            break;
        case 1:
            if (entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, (s16)entity_caster_attack_a_blend_frames, entity_caster_attack_a_blend_speed, 0) != 0) {
                actor->anim_flags &= ~1;
            }
            if (enemy_w48_f_caster_move(ctrl, actor, 0) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state = 2;
            }
            break;
        case 2:
            entity_w31_d_turn_toward_target(ctrl, 15.0f);
            ctrl->phase = 0;
            if (entity_act_c_blend_channels(ctrl, 3, 8, ctrl->step_timer, (s16)entity_caster_attack_a_blend_frames, 0, entity_caster_attack_a_blend_speed) != 0) {
                entity_play_sfx_channel_default(ctrl, 3);
                ctrl->step_state = 3;
            }
            break;
        case 3:
            if (ctrl->anim_sub == 0) {
                if (entity_try_apply_in_bone_state_range(ctrl, 0, 1, 0x14) != 0) {
                    ctrl->anim_sub = 1;
                }
            }
            if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
                ctrl->step_state = 4;
                ctrl->step_timer = 0;
                ctrl->wait_limit = (s32)entity_caster_attack_a_wait_ticks;
            }
            break;
        case 4:
            if (ctrl->step_timer > ctrl->wait_limit) {
                entity_w41_b_set_band_step_handler(ctrl, entity_caster_attack_a, enemy_w48_f_caster_attack_b,
                              enemy_w48_f_caster_spell, enemy_w48_f_caster_decide, entity_caster_idle);
            }
            break;
    }
}
