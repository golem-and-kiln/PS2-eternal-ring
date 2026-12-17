/* Map stalker voice allocation helper. */
#include "map/map_ops.h"

// match: caller passes bone pos and unused float to entity_alloc_voice
extern u8 entity_alloc_voice(MapEntityCtrl *ctrl, s32 index, s32 param_a, f32 *bone_pos, f32 volume);

void map_stalker_alloc_voice(MapEntityCtrl *ctrl) {
    entity_alloc_voice(ctrl, 4, 0x7F, ctrl->actor->model->bones[13].mat[3], 1500.0f);
}
