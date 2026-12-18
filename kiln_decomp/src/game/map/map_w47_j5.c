/* Map sentry attack state handler (0x00149AB8 - 0x00149C0F). */
#include "common.h"
#include "map/map_w47_j.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern void *shockwave_spawn(s32 kind, f32 *pos, f32 *rot, s32 param, f32 scale_a, f32 scale_b);
extern void map_sentry_action_idle(void *ctrl);

void map_w47_j_sentry_action_attack(MapW47JCtrl *ctrl, MapW47JActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 8, 0, 0.1f) != 0) {
            ctrl->step_state += 1;
        } else if (actor->engage_range != 0.0f) {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
        }
        break;
    case 1:
        if (actor->model->bones[0].state_id == 0x2A) {
            entity_play_sfx_channel_default(ctrl, 2);
            shockwave_spawn(1, actor->pos, actor->rot, (s32)map_sentry_attack_fx_param, sentry_attack_shockwave_scale, map_sentry_attack_fx_scale_b);
        }
        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0x1F) {
            entity_w31_d_queue_step_handler(ctrl, map_sentry_action_idle);
        }
        break;
    }
}
