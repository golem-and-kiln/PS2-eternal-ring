/* Map zone C guardian initialization (0x00150878 - 0x00150987). */
#include "common.h"
#include "map/map_w47_a.h"

extern void map_w35_i_set_eye_visible(MapW47ACtrl *ctrl, s32 visible);
extern void entity_act_c_set_bone_channel_mask_range(MapW47AActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern void entity_set_part_flag(MapW47AActor *actor, s32 index, s8 flag);
extern s32 entity_w31_d_queue_step_handler(MapW47ACtrl *ctrl, void *handler);

extern void map_zone_c_guardian_update(MapW47ACtrl *ctrl, MapW47AActor *actor);
extern void map_zone_c_guardian_on_hit(MapW47ACtrl *ctrl);
extern void effect_guardian_spawn(MapW47ACtrl *ctrl);

void map_w47_a_guardian_init(MapW47ACtrl *ctrl) {
    map_w35_i_set_eye_visible(ctrl, 0);
    ctrl->active_flag = 0;
    ctrl->attack_cooldown = 0;
    ctrl->mode_timer = 0;
    ctrl->mode = 0;
    ctrl->origin_x = 0.0f;
    ctrl->origin_y = 0.0f;
    ctrl->aim_pitch = 0.0f;
    ctrl->move_speed = 0.0f;
    ctrl->track_target = -1;
    ctrl->anim_mode = -1;
    ctrl->on_update = map_zone_c_guardian_update;
    ctrl->on_hit_a = map_zone_c_guardian_on_hit;
    ctrl->on_hit_b = map_zone_c_guardian_on_hit;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1A, 0x21, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0, 1, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 8, 0xA, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xC, 0xE, 4);
    entity_set_part_flag(ctrl->actor, 5, 8);
    ctrl->actor->bones[7].skip_anim = 1;
    ctrl->actor->bones[11].skip_anim = 1;
    ctrl->actor->bones[3].skip_anim = 1;
    ctrl->state_flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, effect_guardian_spawn);
}
