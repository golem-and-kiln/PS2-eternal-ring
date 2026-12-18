/* Map zone B head aiming, enter-a dispatch, init_b, and idle_b state (0x001463F0 - 0x00146597). */
#include "common.h"
#include "map/map_zone_b.h"

extern void entity_aim_bone_clamped_deg(MapZoneBActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapZoneBCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void guardian_entity_enter_a(void *ctrl);

extern void entity_w31_a_update_actor_matrices(MapZoneBActor *actor);
extern s32 entity_w31_d_queue_step_handler(MapZoneBCtrl *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapZoneBCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(MapZoneBCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern void map_w30_f_patrol_step(void *ctrl, void *actor);
extern void map_w46_f_patrol_swoop(MapZoneBCtrl *ctrl, MapZoneBActor *actor);
extern void map_zone_b_action_pursue_b(MapZoneBCtrl *ctrl, MapZoneBActor *actor);
extern void map_zone_b_cleanup_b(void *ctrl, void *actor);
extern void map_w31_c_recover_push(MapZoneBCtrl *ctrl);
extern void map_w31_c_on_wake(MapZoneBCtrl *ctrl);

void map_zone_b_aim_head_bones(MapZoneBCtrl *ctrl, MapZoneBActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 9, 2, ctrl->target_pos, map_zone_b_head_aim_limits, map_zone_b_neck_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0xB, 0xA, ctrl->target_pos, map_zone_b_head_aim_limits_b, guardian_head_aim_rate_b);
    entity_w31_a_update_actor_matrices(actor);
}

s32 map_zone_b_dispatch_enter_a(MapZoneBCtrl *ctrl) {
    return entity_w41_b_change_band_step_handler(ctrl, guardian_entity_enter_a, map_w30_f_patrol_step, map_w30_f_patrol_step, map_w30_f_patrol_step, map_w30_f_patrol_step);
}

void map_zone_b_init_b(MapZoneBCtrl *ctrl) {
    ctrl->on_cleanup = map_zone_b_cleanup_b;
    ctrl->on_hit_b = ctrl->on_hit_a = map_w31_c_recover_push;
    ctrl->on_extra = map_w31_c_on_wake;
    entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_idle_b);
}

void map_zone_b_action_idle_b(MapZoneBCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0x1E, 0x96);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x1E, 1, 0.08f);
    if (entity_w41_b_set_band_step_handler(ctrl, map_zone_b_action_swoop_b, map_zone_b_action_swoop_b, map_zone_b_action_pursue_b, map_zone_b_action_attack_b, NULL) != 0) {
        return;
    }
    if (--ctrl->wait_timer < 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w46_f_patrol_swoop);
    }
}
