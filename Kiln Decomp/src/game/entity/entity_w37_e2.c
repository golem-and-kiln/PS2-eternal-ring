/* Entity push recovery step handler (0x00135158 - 0x001352B4). */
#include "common.h"
#include "entity/entity_w37_e.h"

extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller passes 0 (NULL) as s32 for optional f32 * out-vector
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, void *ctrl, f32 *pos);
extern f32 model_combat_apply_push(void *ctrl, void *target, f32 scale);
extern void player_combat_alert_turn(void *ctrl);
extern void entity_w46_b_combat_face_target(EntityW37ECtrl *ctrl, EntityW37EActor *actor);

void entity_w37_e_recover_push(EntityW37ECtrl *ctrl, EntityW37EActor *actor) {
    f32 push_len;

    if (ctrl->step_state == 0) {
        ctrl->step_state++;
    }
    ctrl->phase = 0;
    entity_w31_d_turn_toward_target(ctrl, 40.0f);
    push_len = model_combat_apply_push(ctrl, actor, 0.95f);
    if (2.5f < push_len) {
        entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 0x3C, 0.05f, 0);
        entity_act_c_blend_or_play(ctrl, 1, 0xE, ctrl->step_timer, 0x1E, 0.2f, 0);
        ctrl->step_timer = 0;
    } else {
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        if (push_len <= 0.2f) {
            if ((entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->target_pos) != 0) &&
                (entity_w47_d_clamp_pos_radius(0, ctrl, actor->pos) != 0)) {
                entity_w31_d_queue_step_handler(ctrl, entity_w46_b_combat_face_target);
            } else {
                entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
            }
        }
    }
}
