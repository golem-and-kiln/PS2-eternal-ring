/* Guardian entity initialization handler (0x00145120 - 0x00145207). */
#include "common.h"
#include "map/map_w46_g.h"

extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_guardian_update_step(void *ctrl, void *actor);
extern void guardian_entity_step(void *ctrl);
extern s32 map_w35_j_can_react_a(void *ctrl);
extern s32 map_w35_j_can_react_b(void *ctrl);
extern void map_w35_j_check_target_in_sight(void *ctrl, void *hit);
extern void map_zone_b_on_die(void *ctrl, void *target);
extern void map_zone_b_on_hit(void *ctrl);

void map_w46_g_guardian_init(MapW46GCtrl *ctrl) {
    MapW46GActor *actor;

    ctrl->active_flag = 0;
    ctrl->move_flag = 0;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 2, 8, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1C, 0x20, 2);
    actor = ctrl->actor;
    ctrl->sight_range_sq = map_guardian_sight_range * map_guardian_sight_range;
    ctrl->on_post_step = map_guardian_update_step;
    ctrl->on_hit_b = ctrl->on_hit_a = map_zone_b_on_hit;
    ctrl->on_die = map_zone_b_on_die;
    ctrl->can_react_a = map_w35_j_can_react_a;
    ctrl->can_react_b = map_w35_j_can_react_b;
    ctrl->check_sight = map_w35_j_check_target_in_sight;
    if (actor->sight_range == 0.0f) {
        actor->sight_range = 1500.0f;
    }
    ctrl->channel_mask_a = 0x3A;
    ctrl->channel_mask_b = 0x3A;
    ctrl->channel_mask_c = 0x3A;
    ctrl->channel_mask_d = 0x3A;
    entity_w31_d_queue_step_handler(ctrl, guardian_entity_step);
}
