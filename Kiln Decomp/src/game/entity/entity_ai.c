/* Entity arena clamping helper. */
#include "common.h"
#include "entity/entity_ai.h"
#include "math/vec_math.h"

void entity_clamp_arena_pos(EntityAiActor *actor) {
    f32 dist;
    f32 min_y;

    if (current_stage_id == 0x17) {
        dist = Vec_DistanceXZ(actor->pos, stage_17_arena_center_pos);
        if (1750.0f < dist) {
            actor->pos[0] = ((actor->pos[0] - stage_17_arena_center_pos[0]) * 1750.0f) / dist;
            actor->pos[2] = ((actor->pos[2] - stage_17_arena_center_pos[2]) * 1750.0f) / dist;
        }
        min_y = 0.0f;
        if (dist < 1500.0f) {
            min_y = -50.0f;
        }
        if (dist < 750.0f) {
            min_y -= 50.0f;
        }
        if (min_y < actor->pos[1]) {
            actor->pos[1] = min_y;
        }
    }
}
