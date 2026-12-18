/* Map zone C guardian wake and idle state handlers (0x00150A30 - 0x00150BFF). */
#include "common.h"
#include "map/map_zone_c.h"

extern s32 entity_act_c_blend_or_play(MapZoneCCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(MapZoneCActor *actor, s32 channel, s32 anim_id);
extern s32 entity_act_d_rand_percent(void);
extern s32 entity_w31_d_queue_step_handler(MapZoneCCtrl *ctrl, void *handler);
extern void map_w47_a_guardian_attack_a(MapZoneCCtrl *ctrl, MapZoneCActor *actor);
extern s32 map_zone_c_guardian_strafe_and_aim(MapZoneCCtrl *ctrl, s32 flag);
extern void map_w35_i_set_eye_visible(MapZoneCCtrl *ctrl, s32 state);
extern s32 map_w35_i_is_eye_visible(MapZoneCCtrl *ctrl);

void map_zone_c_guardian_wake(MapZoneCCtrl *ctrl, MapZoneCActor *actor) {
    f32 blend_speed;

    map_zone_c_guardian_strafe_and_aim(ctrl, 0);
    if (ctrl->step_state == 0) {
        blend_speed = 0.1f;
        ctrl->active_flag = 0;
        entity_act_c_blend_or_play(ctrl, 3, 0xE, ctrl->step_timer, 0x14, blend_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 0x14, blend_speed, 0) != 0) {
            map_w35_i_set_eye_visible(ctrl, 1);
            if (entity_act_c_is_anim_finished(actor, 0, 0xE) != 0) {
                entity_w31_d_queue_step_handler(ctrl, map_zone_c_guardian_idle);
            }
        }
    }
}

void map_zone_c_guardian_idle(MapZoneCCtrl *ctrl) {
    s32 target_band;

    target_band = map_zone_c_guardian_strafe_and_aim(ctrl, 0);
    if (ctrl->step_state == 0) {
        if (map_w35_i_is_eye_visible(ctrl) == 0) {
            entity_w31_d_queue_step_handler(ctrl, map_zone_c_guardian_wake);
            return;
        }
        ctrl->active_flag = 1;
        ctrl->step_state += 1;
    }
    entity_act_c_blend_or_play(ctrl, 0, 0xF, ctrl->step_timer, 0x3E7, 0.08f, 0);
    if ((target_band < 3) && (ctrl->attack_cooldown == 0) &&
        ((target_band == 0) || (entity_act_d_rand_percent() < 0x14))) {
        entity_w31_d_queue_step_handler(ctrl, map_zone_c_guardian_attack_b);
    } else {
        entity_w31_d_queue_step_handler(ctrl, map_w47_a_guardian_attack_a);
    }
}
