/* Player/unit behavior parent owner hit check and bone copy helpers. */
#include "common.h"
#include "player/player_behav.h"

extern void Vector_Copy(void *dst, void *src);

s32 player_behav_check_owner_hit(PlayerBehavCtrl *ctrl, PlayerBehavHitInfo *hit) {
    return hit->owner != ctrl->parent;
}

void player_behav_copy_parent_bone(PlayerBehavCtrl *ctrl, PlayerBehavActor *target) {
    Vector_Copy(target->pos, ctrl->parent->actor->model->bones[21].mat[3]);
}
