/* Enemy flyer ranged spit attack state (0x001486F0 - 0x0014889B). */
#include "common.h"
#include "map/map_w38_h.h"

extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller declares s32 return matching retail callsite; model_behav3.c uses void
extern s32 entity_w44_e_spawn_aimed_bone_spell(void *ctrl, s32 effect_id, s32 param_a, s32 param_b);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern void map_w43_a_flyer_hover(MapW38HFlyerCtrl *ctrl, MapW38HFlyerActor *target);

void map_w38_h_flyer_spit_attack(MapW38HFlyerCtrl *ctrl, MapW38HFlyerActor *target) {
    f32 recoil_dir[4];

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if ((entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->step_timer, 0x14, 0.25f, 0) != 0) &&
            (entity_act_c_is_anim_finished(target, 1, 0xA) != 0)) {
            entity_play_sfx_channel_default(ctrl, 4);
            ctrl->action_timer = entity_rand_range(4, 6);
            ctrl->sub_timer = 0;
            ctrl->step_timer = -1;
            ctrl->step_state += 1;
        }
        break;
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 40.0f);
        if (--ctrl->sub_timer <= 0) {
            recoil_dir[0] = -target->forward[0];
            recoil_dir[1] = 1.0f;
            recoil_dir[2] = -target->forward[2];
            recoil_dir[3] = 0.0f;
            entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x96, 1, 3);
            if (--ctrl->action_timer <= 0) {
                ctrl->step_timer = 0;
                ctrl->step_state += 1;
            } else {
                ctrl->sub_timer = entity_rand_range(4, 7);
            }
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0x14) {
            entity_w31_d_queue_step_handler(ctrl, map_w43_a_flyer_hover);
            ctrl->move_timer = entity_rand_range(0x5A, 0x96);
        }
        break;
    }
}
