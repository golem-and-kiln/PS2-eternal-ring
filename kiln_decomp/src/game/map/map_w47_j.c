/* Colossus slam attack state handler (0x00143D88 - 0x00143EB3). */
#include "common.h"
#include "map/map_w47_j.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern void *entity_spawn_actor_spell(void *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern void collision_colossus_turn_alert_step(MapW47JCtrl *ctrl, MapW47JActor *actor);

void map_w47_j_colossus_slam_attack(MapW47JCtrl *ctrl, MapW47JActor *actor) {
    MapW47JModel *model;
    s32 state_id;

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x1E, 0, 0.08f) != 0) {
            model = actor->model;
            state_id = model->bones[0].state_id;
            if (state_id == 0x28) {
                entity_play_sfx_channel_default(ctrl, 3);
            } else if (state_id >= 0x29) {
                entity_spawn_actor_spell(ctrl, 0x8E, 1, model->bones[10].mat[3], actor->rot);
                ctrl->wait_timer = 0;
                ctrl->step_state += 1;
            }
        }
        break;
    case 1:
        if (entity_motion_op_ba30(actor, 0xA) != 0) {
            ctrl->wait_timer += 1;
            if ((s16)ctrl->wait_timer >= 0x1F) {
                entity_w31_d_queue_step_handler(ctrl, collision_colossus_turn_alert_step);
            }
        }
        break;
    }
}
