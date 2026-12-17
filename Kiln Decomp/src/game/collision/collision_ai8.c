/* Guardian entity step and state transition callbacks (0x00145208 - 0x00145253). */
#include "common.h"
#include "collision/collision_ai.h"

extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern void map_w35_j_leap_attack(void *ctrl, void *actor);
extern void map_guardian_leap_step(void *ctrl, void *body);
extern s32 map_zone_b_play_idle_motion(GuardianEntityCtrl *ctrl);
extern s32 map_zone_b_dispatch_enter_a(GuardianEntityCtrl *ctrl);

void guardian_entity_step(GuardianEntityCtrl *ctrl) {
    ctrl->mode_flag = 0;
    map_zone_b_play_idle_motion(ctrl);
    map_zone_b_dispatch_enter_a(ctrl);
}

void guardian_entity_enter_a(void *ctrl) {
    entity_w31_d_call_step_handler(ctrl, map_guardian_leap_step);
}

void guardian_entity_enter_b(void *ctrl) {
    entity_w31_d_call_step_handler(ctrl, map_w35_j_leap_attack);
}
