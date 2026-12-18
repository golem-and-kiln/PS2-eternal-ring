/* Boss attached part idle, update, and hit callbacks (part 3: 0x00140918 - 0x00140A1F). */
#include "common.h"
#include "collision/collision_act_c.h"

extern s32 entity_act_d_is_past_anim_end(void *ctrl, s16 frame);
extern void entity_act_e_deactivate(void *ctrl);
extern void player_behav_copy_parent_bone(void *ctrl, void *target);

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void collision_boss_sync_part_status(CollisionActCCtrl *ctrl_a, CollisionActCCtrl *ctrl_b);

void collision_act_c_part_idle(void) {
}

void collision_act_c_part_update(CollisionActCCtrl *ctrl, CollisionActCActor *actor) {
    ctrl->life_timer = 0x7530;
    player_behav_copy_parent_bone(ctrl, actor);
    if ((ctrl->parent != NULL) && (ctrl->parent->status_flags.raw & 0xC00000)) {
        entity_act_e_deactivate(ctrl);
    }
    collision_boss_sync_part_status(ctrl, ctrl->parent);
}

void collision_act_c_part_on_hit(CollisionActCCtrl *ctrl) {
    CollisionActCCtrl *parent;

    entity_w31_d_queue_step_handler(ctrl, collision_act_c_part_idle);
    parent = ctrl->parent;
    if (!(parent->status_flags.bytes.state_flags & 0x40)) {
        if (entity_act_d_is_past_anim_end(parent, ctrl->hit_damage) != 0) {
            if (ctrl->hit_active != 0) {
                if (parent->on_damage != NULL) {
                    entity_w31_d_queue_step_handler(parent, parent->on_damage);
                }
            } else if (parent->on_die != NULL) {
                entity_w31_d_queue_step_handler(parent, parent->on_die);
            }
        }
        parent->hit_damage += ctrl->hit_damage;
    }
}
