/* Enemy ambush state handler (0x001474C8 - 0x001475DB). */
#include "common.h"
#include "map/map_w31_c.h"

extern s32 entity_w30_e_is_target_visible(void *ctrl);
extern void enemy_set_orbit_dir(void *ctrl, f32 dir);
extern void enemy_leap_slam(void *ctrl);
extern void enemy_leap_pursue(void *ctrl, void *target);

extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
// match: caller declares s32/void* without module-private EntityW31DStepFn typedef
extern s32 entity_w31_d_pick_step_handler(void *ctrl, s32 weight, void *handler_a, void *handler_b);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w43_f_ambush_wait(void *ctrl);
extern void map_w46_f_leap_approach(void *ctrl, void *target);
extern f32 map_w46_a_strafe_orbit_step(void *ctrl, f32 param);

void map_w31_c_state_ambush(MapW31CCtrl *ctrl) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_w30_e_is_target_visible(ctrl) == 0) {
            entity_w31_d_pick_step_handler(ctrl, 0x1E, map_w43_f_ambush_wait, NULL);
            return;
        }
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        enemy_set_orbit_dir(ctrl, 0.0f);
        ctrl->step_state += 1;
        break;
    case 1:
        map_w46_a_strafe_orbit_step(ctrl, 0.0f);
        if (entity_w41_b_set_band_step_handler(ctrl, enemy_leap_pursue, NULL, map_w46_f_leap_approach, NULL, NULL) == 0) {
            if ((ctrl->step_timer >= 0x15) && (entity_w30_e_is_target_visible(ctrl) == 0)) {
                entity_w31_d_pick_step_handler(ctrl, 0x46, map_w43_f_ambush_wait, enemy_leap_slam);
            }
        }
        break;
    }
}
