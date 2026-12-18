/* Boss part entity initialization (0x00140868 - 0x00140917). */
#include "common.h"
#include "collision/collision_w46_c.h"

extern s32 entity_act_d_has_parent_id(void *ctrl, s32 entity_id);
extern void entity_act_e_deactivate(void *ctrl);
extern void player_behav_copy_parent_bone(void *ctrl, void *target);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 player_behav_check_owner_hit(void *ctrl, void *hit);
extern void collision_act_b_boss_sync_parts(void *ctrl, u16 flags);
extern void collision_act_c_part_idle(void);
extern void collision_act_c_part_update(void *ctrl, void *actor);
extern void collision_act_c_part_on_hit(void *ctrl);
extern void player_boss_part_deactivate(void *ctrl);

void collision_w46_c_init_boss_part(CollisionW46CCtrl *ctrl) {
    if (entity_act_d_has_parent_id(ctrl, 0x13) == 0) {
        entity_act_e_deactivate(ctrl);
        return;
    }
    ctrl->state_flags |= 4;
    ctrl->on_spawn = collision_act_c_part_update;
    ctrl->on_sync = collision_act_b_boss_sync_parts;
    ctrl->on_die = ctrl->on_damage = collision_act_c_part_on_hit;
    ctrl->on_step = player_boss_part_deactivate;
    ctrl->on_hit_check = player_behav_check_owner_hit;
    ctrl->life_timer = 0x7530;
    player_behav_copy_parent_bone(ctrl, ctrl->actor);
    entity_w31_d_queue_step_handler(ctrl, collision_act_c_part_idle);
}
