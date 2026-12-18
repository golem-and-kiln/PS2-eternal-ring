/* Enemy stalker death step handler (0x00148DB8 - 0x00148EE3). */
#include "common.h"
#include "map/map_w46_a.h"

extern void entity_act_e_deactivate(MapW46ACtrl *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(MapW46ACtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(MapW46AActor *actor, s32 anim_id);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(MapW46ACtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(MapW46ACtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);

void map_w46_a_stalker_die_step(MapW46ACtrl *ctrl, MapW46AActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
            entity_play_sfx_channel_default(ctrl, 3);
            ctrl->anim_sub = 0;
            ctrl->step_state += 1;
        }
        break;
    case 1:
        if ((ctrl->anim_sub == 0) && (entity_try_apply_in_bone_state_range(ctrl, 0, 1, 0x1E) != 0)) {
            ctrl->anim_sub = 1;
        }
        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->wait_limit = 0x1E;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        ctrl->wait_limit -= 1;
        if (ctrl->wait_limit < 0) {
            entity_act_e_deactivate(ctrl);
        }
        break;
    }
}
