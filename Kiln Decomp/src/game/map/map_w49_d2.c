/* Map stalker controller initialization (0x0014A968 - 0x0014AA14). */
#include "common.h"
#include "map/map_w49_d.h"

extern void entity_act_c_set_bone_channel_mask_range(MapW49DActor *actor, s32 start_bone, s32 end_bone, s32 mask);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_stalker_action_init(MapW49DCtrl *ctrl, MapW49DActor *actor);
extern void map_stalker_cleanup(MapW49DCtrl *ctrl);
extern void map_stalker_on_die(MapW49DCtrl *ctrl, s32 param);
extern void map_stalker_on_hit(MapW49DCtrl *ctrl);
extern void map_stalker_set_phase(MapW49DCtrl *ctrl, s8 phase);

void map_w49_d_stalker_init(MapW49DCtrl *ctrl) {
    map_stalker_set_phase(ctrl, 0);
    ctrl->alt_flag = 0;
    ctrl->swim_step = 0;
    ctrl->swim_timer = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = map_stalker_on_hit;
    ctrl->on_die = map_stalker_on_die;
    ctrl->on_cleanup = map_stalker_cleanup;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 3, 0xC, 2);
    if (ctrl->actor->voice_range == 0.0f) {
        ctrl->actor->voice_range = 500.0f;
    }
    ctrl->move_slot = 0x50;
    entity_w31_d_queue_step_handler(ctrl, map_stalker_action_init);
}
