/* Effect voice callback, arena range check, and origin setter. */
#include "effect/effect_ops.h"
#include "entity/entity_ops.h"
#include "math/vec_math.h"

void effect_free_voice_cb(EffectController *ctrl) {
    entity_free_voice((EntitySlot *)ctrl, 0);
}

s32 effect_is_within_arena(f32 *pos) {
    return Vec_DistanceXZ(arena_center_pos, pos) <= 1750.0f;
}

void effect_set_origin(EffectController *ctrl, f32 *vec) {
    ctrl->origin[0] = vec[0];
    ctrl->origin[1] = vec[1];
    ctrl->origin[2] = vec[2];
}
