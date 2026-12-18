/* Entity patrol AI initialization. */
#include "common.h"
#include "entity/entity_ai.h"

extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 param1, s32 param2, s32 param3);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_w41_b_has_entity_id(EntityAiCtrl *ctrl, s32 entity_id);
extern s32 entity_act_d_has_parent_id(EntityAiCtrl *ctrl, s32 entity_id);
extern void enemy_act_c_init(EntityAiCtrl *ctrl);
extern void enemy_act_c_on_hit(EntityAiCtrl *ctrl);
extern void enemy_act_c_on_state_change(EntityAiCtrl *ctrl);
extern void enemy_act_c_update_linked(EntityAiCtrl *ctrl, EntityAiActor *actor);

void entity_patrol_init(EntityAiCtrl *ctrl) {
    EntityAiActor *actor;

    ctrl->track_target = 0;
    ctrl->sub_action = NULL;
    if (entity_act_d_has_parent_id(ctrl, ctrl->entity_id) != 0) {
        ctrl->linked_entity = ctrl->parent;
    } else if (entity_w41_b_has_entity_id(ctrl->child, ctrl->entity_id) != 0) {
        ctrl->linked_entity = ctrl->child;
    } else {
        ctrl->linked_entity = NULL;
    }
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 3, 0xE, 2);
    actor = ctrl->actor;
    ctrl->on_update = enemy_act_c_update_linked;
    ctrl->on_hit_b = ctrl->on_hit_a = enemy_act_c_on_hit;
    ctrl->on_alt_hit = enemy_act_c_on_state_change;
    if (actor->clip_dist == 0.0f) {
        actor->clip_dist = 2000.0f;
    }
    entity_w31_d_queue_step_handler(ctrl, enemy_act_c_init);
}
