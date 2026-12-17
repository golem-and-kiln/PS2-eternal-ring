/* Sentinel beacon alert timer and shrink deactivation step handlers (0x00144F90 - 0x001450F7). */
#include "common.h"
#include "map/map_w46_g.h"

extern f32 entity_act_d_sin_quarter_turn(s32 step, s32 total);
extern void entity_act_e_deactivate(void *ctrl);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void hover_entity_on_alert_rise(void *ctrl, void *actor);
extern void map_w38_g_hover_guard_drop_step(void *ctrl, void *actor);
extern void sentinel_beacon_idle(void);
extern s32 sentinel_beacon_linked_active(void *ctrl);

void map_w46_g_beacon_alert_step(MapW46GCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        if ((sentinel_beacon_linked_active(ctrl) != 0) &&
            (entity_w31_d_get_step_handler(ctrl) != (void *)map_w38_g_hover_guard_drop_step)) {
            entity_w31_d_queue_step_handler(ctrl->linked, hover_entity_on_alert_rise);
        }
        ctrl->wait_timer = 0x3C;
        ctrl->step_state += 1;
    }
    if (--ctrl->wait_timer < 0) {
        entity_w31_d_queue_step_handler(ctrl, sentinel_beacon_idle);
    }
}

void map_w46_g_beacon_shrink_step(MapW46GCtrl *ctrl, MapW46GActor *actor) {
    MapW46GScaleData *scale_ref;
    f32 scale;

    if (ctrl->step_state == 0) {
        if (sentinel_beacon_linked_active(ctrl) != 0) {
            entity_w31_d_queue_step_handler(ctrl->linked, ctrl->linked->on_death);
        }
        ctrl->step_state += 1;
    }
    scale = 1.0f - entity_act_d_sin_quarter_turn(ctrl->step_timer, 0xB4);
    scale_ref = actor->scale_ref;
    actor->scale[0] = scale_ref->scale[0] * scale;
    actor->scale[1] = scale_ref->scale[1] * scale;
    actor->scale[2] = scale_ref->scale[2] * scale;
    if (scale <= 0.01f) {
        entity_act_e_deactivate(ctrl);
    }
}
