/* Sentinel beam attack state handler (0x00138370 - 0x00138540). */
#include "common.h"
#include "model/model_w46_i.h"

extern s32 entity_motion_op_b540(ModelW46IActor *actor, s32 anim_id, s32 flags);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelW46ICtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelW46IActor *actor, s32 anim_id);
extern f32 entity_w31_d_turn_toward_target(ModelW46ICtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ModelW46ICtrl *ctrl, void *handler);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_spawn_actor_spell(ModelW46ICtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(ModelW46ICtrl *ctrl, s32 channel);
extern void model_behav_sentinel_idle(ModelW46ICtrl *ctrl, ModelW46IActor *target);
extern void model_behav_calc_beam_origin(f32 *out_pos, ModelW46IActor *actor);
extern f32 model_behav_get_beam_alpha(ModelW46ICtrl *ctrl);

void model_w46_i_sentinel_beam(ModelW46ICtrl *ctrl, ModelW46IActor *target) {
    f32 beam_pos[4];
    f32 beam_rot[4];
    f32 alpha;

    switch (ctrl->step_state) {
    case 0:
        ctrl->sub_phase = 1;
        entity_play_sfx_channel_default(ctrl, 1);
        ctrl->step_state += 1;
        /* fall through */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 0x11, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
            model_behav_calc_beam_origin(beam_pos, target);
            beam_rot[0] = 0.0f;
            beam_rot[1] = target->rot[1];
            beam_rot[2] = 0.0f;
            ctrl->beam = entity_spawn_actor_spell(ctrl, 0x82, 1, beam_pos, beam_rot);
            ctrl->step_state += 1;
        }
        return;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        alpha = model_behav_get_beam_alpha(ctrl) + 0.01666666753590107f;
        if (alpha >= 0.99f) {
            alpha = 0.99f;
            entity_motion_op_b540(target, 0x12, 0);
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        model_w46_i_sentinel_set_beam_alpha(ctrl, alpha);
        ctrl->wait_timer = entity_rand_range(0xA, 0x1E);
        break;
    case 3:
        if (ctrl->step_timer == 0x1E) {
            model_w46_i_sentinel_set_beam_alpha(ctrl, 1.0f);
            entity_play_sfx_channel_default(ctrl, 0);
        }
        if (entity_motion_op_ba30(ctrl->actor, 0x12) != 0) {
            ctrl->sub_phase = 0;
            ctrl->turn_side = 0;
            entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        }
        break;
    }
}
