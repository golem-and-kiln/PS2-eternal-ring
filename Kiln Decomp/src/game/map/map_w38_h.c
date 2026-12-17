/* Enemy flyer takeoff state (0x00148470 - 0x001485A3). */
#include "common.h"
#include "map/map_w38_h.h"

extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_w43_a_flyer_hover(MapW38HFlyerCtrl *ctrl, MapW38HFlyerActor *target);

void map_w38_h_flyer_takeoff(MapW38HFlyerCtrl *ctrl, MapW38HFlyerActor *target) {
    f32 blend_speed;

    switch (ctrl->step_state) {
    case 0:
        blend_speed = 0.2f;
        entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 0x14, blend_speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x14, blend_speed, 0) != 0) {
            ctrl->velocity[0] = 0.0f;
            ctrl->velocity[1] = -map_flyer_takeoff_init_vel_y;
            ctrl->gravity = map_flyer_takeoff_gravity;
            ctrl->velocity[2] = 0.0f;
            ctrl->velocity[3] = 0.0f;
            ctrl->step_state += 1;
        }
        break;
    case 1:
        if (ctrl->velocity[1] < 0.0f) {
            Vector_Add(target->pos, target->pos, ctrl->velocity);
            ctrl->velocity[1] += ctrl->gravity;
        }
        if (entity_act_c_is_anim_finished(target, 0, 8) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w43_a_flyer_hover);
        }
        break;
    }
}
