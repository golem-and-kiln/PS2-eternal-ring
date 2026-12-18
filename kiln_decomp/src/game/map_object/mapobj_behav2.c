/* Aerial flyer aggro checks (0x0014EDF8 - 0x0014EEF0). */
#include "common.h"
#include "map_object/mapobj_behav.h"

extern s32 Actor_SelectBestSlot(MapObjBehavActor *actor);

extern s32 entity_w31_d_queue_step_handler(MapObjBehavCtrl *ctrl, void *handler);
extern void map_w41_h_flyer_takeoff(void *ctrl, void *actor);

s32 mapobj_flyer_check_aggro(MapObjBehavCtrl *ctrl) {
    if (mapobj_flyer_is_idle_state(ctrl) != 0) {
        if (mapobj_flyer_get_variant_idx(ctrl) == 6) {
            mapobj_flyer_start_death(ctrl);
        } else {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_takeoff);
        }
        return 2;
    }
    return mapobj_flyer_get_alert_level(ctrl);
}

s32 mapobj_flyer_check_slot_aggro(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor) {
    if (mapobj_flyer_is_idle_state(ctrl) != 0) {
        if (mapobj_flyer_get_variant_idx(ctrl) == Actor_SelectBestSlot(actor)) {
            mapobj_flyer_start_death(ctrl);
        } else {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_takeoff);
        }
        return 2;
    }
    return mapobj_flyer_get_alert_level(ctrl);
}
