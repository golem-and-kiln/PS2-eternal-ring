/* Map zone C parent queries and beam initialization (0x00150240 - 0x0015034F). */
#include "common.h"
#include "map/map_zone_c.h"

extern s32 entity_act_d_has_parent_id(MapZoneCCtrl *ctrl, s32 target_id);
extern void entity_act_c_set_bone_channel_mask_range(MapZoneCActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 effect_beam_on_trigger_a(MapZoneCCtrl *ctrl);
extern s32 effect_beam_on_trigger_b(MapZoneCCtrl *ctrl);
extern void effect_free_voice_cb(MapZoneCCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(MapZoneCCtrl *ctrl, void *handler);
extern void effect_beam_idle_wait(MapZoneCCtrl *ctrl);
extern void map_w47_a_guardian_aim_update(MapZoneCCtrl *ctrl, MapZoneCActor *actor);

s8 map_zone_c_get_parent_track_target(MapZoneCCtrl *ctrl) {
    if (entity_act_d_has_parent_id(ctrl, 0x11) == 0) {
        return 0;
    }
    return ctrl->parent->track_target;
}

s32 map_zone_c_is_parent_dead(MapZoneCCtrl *ctrl) {
    if (entity_act_d_has_parent_id(ctrl, 0x11) == 0) {
        return 0;
    }
    return ctrl->parent->health < 1;
}

void map_zone_c_beam_init(MapZoneCCtrl *ctrl) {
    ctrl->track_target = 0;
    ctrl->move_speed = 0.0f;
    ctrl->on_cleanup = map_w47_a_guardian_aim_update;
    ctrl->on_trigger_a = effect_beam_on_trigger_a;
    ctrl->on_trigger_b = effect_beam_on_trigger_b;
    ctrl->on_voice_free = effect_free_voice_cb;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 4, 9, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xB, 4);
    entity_w31_d_queue_step_handler(ctrl, effect_beam_idle_wait);
}
