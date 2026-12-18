/* Model arena boundary effect helper. */
#include "common.h"
#include "model/model_behav.h"
#include "entity/entity_ctrl.h"

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);

void model_behav_arena_effect(ModelBehavCtrl *ctrl, f32 *pos) {
    s32 inside = (Vec_DistanceXZ(arena_center_pos, pos) <= 1750.0f);

    if (inside != 0) {
        entity_spawn_effect_simple(0x16, pos, model_behav_arena_fx_zero_rot);
        entity_play_sfx_channel_default(ctrl, 7);
    } else {
        entity_play_sfx_channel_default(ctrl, 6);
    }
}
