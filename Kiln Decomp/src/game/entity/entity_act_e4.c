/* Entity debug camera and menu entry callbacks (0x00132890 - 0x00132934). */
#include "common.h"
#include "entity/entity_act_e.h"

s32 entity_act_e_debug_enter_cam(EntityActECtrl *ctrl) {
    if (!entity_sync_matching_entities(ctrl)) {
        return 0;
    }
    entity_w31_d_queue_step_handler(ctrl, entity_debug_camera_place_step);
    return 1;
}

s32 entity_act_e_debug_enter_menu(EntityActECtrl *ctrl, EntityActEHitInfo *hit) {
    if (((hit->flags >> 8) & 3) == 2) {
        return 0;
    }
    if (!entity_sync_matching_entities(ctrl)) {
        return 0;
    }
    entity_w31_d_queue_step_handler(ctrl, entity_debug_menu_step);
    return 1;
}
