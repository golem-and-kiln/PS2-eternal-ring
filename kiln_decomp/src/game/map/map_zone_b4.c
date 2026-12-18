/* Map zone B attack B state handler (0x00146888 - 0x001469B7). */
#include "common.h"
#include "map/map_zone_b.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapZoneBCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(MapZoneBActor *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);

extern void *entity_spawn_actor_spell(MapZoneBCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern f32 entity_w31_d_turn_toward_target(MapZoneBCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(MapZoneBCtrl *ctrl, void *handler);

void map_zone_b_action_attack_b(MapZoneBCtrl *ctrl, MapZoneBActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        ctrl->action_timer = entity_rand_range(0x1E, 0x96);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, (s16)ctrl->action_timer, 0, 0.15f) != 0) {
            if (actor->model->bones[0].state_id == 7) {
                entity_play_sfx_channel_default(ctrl, 3);
                entity_spawn_actor_spell(ctrl, 0x91, 1, actor->model->bones[6].mat[3], actor->rot);
                ctrl->step_state += 1;
            }
        }
        break;
    case 2:
        if (entity_motion_op_ba30(actor, 0xB) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_idle_b);
        }
        break;
    }
}
