/* Wing voice allocation helper (0x0013E818 - 0x0013E837). */
#include "common.h"
#include "collision/collision_act_a.h"

// match: entity_ops.h omits trailing f32 volume parameter passed implicitly in $f12
extern u8 entity_alloc_voice(void *slot, s32 index, s32 param_a, f32 *pos, f32 volume);

void collision_act_a_alloc_voice(CollisionActACtrl *ctrl) {
    entity_alloc_voice(ctrl, 2, 0x73, ctrl->actor->pos, 1000.0f);
}
