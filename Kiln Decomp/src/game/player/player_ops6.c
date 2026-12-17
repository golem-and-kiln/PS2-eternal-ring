/* Player/unit debug movement mode entry callback. */
#include "player/player_ops.h"

extern s32 entity_motion_op_b540(PlayerCtrl *ctrl, s32 anim_id, s32 flags);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void player_debug_move_step(PlayerCtrl *ctrl, PlayerActor *actor);

void player_enter_debug_move(PlayerCtrl *ctrl) {
    ctrl->action_flags.raw |= (u64)0x8000 << 34;
    ctrl->status_flags |= 2;
    entity_motion_op_b540((PlayerCtrl *)ctrl->actor, 0, 1);
    entity_w31_d_queue_step_handler(ctrl, player_debug_move_step);
}
