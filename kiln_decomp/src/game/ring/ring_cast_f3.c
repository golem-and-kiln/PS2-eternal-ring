/* Ring cast secondary target placement helper (part 3: 0x0019E870 - 0x0019EA50). */
#include "common.h"
#include "ring/ring_cast_f.h"
#include <stdlib.h>

void ring_cast_f_place_target_b(RingCastFSpell *spell, f32 *out_pos, f32 dist) {
    ActiveActorSlot *target_slot;
    ActorState *actor;
    f32 xz_dist;
    f32 zero;

    target_slot = spell->target_actor;
    if (target_slot == NULL) {
        out_pos[0] = (game_camera[0] - 1024.0f) + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2048.0f;
        out_pos[1] = game_camera[1];
        out_pos[2] = (game_camera[2] - 1024.0f) + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2048.0f;
        ring_cast_e_snap_ground_pos(spell, out_pos);
    } else if (dist < 1024.0f) {
        Vector_Copy(out_pos, target_slot->actor->position);
        Vector_Copy(spell->pos, target_slot->actor->position);
        out_pos[1] += 125.0f;
        spell->pos[1] = (spell->pos[1] + 125.0f) - 1536.0f;
    } else {
        xz_dist = Vec_DistanceXZ(target_slot->actor->position, game_camera);
        actor = target_slot->actor;
        out_pos[0] = game_camera[0] + ((actor->position[0] - game_camera[0]) * 1024.0f) / xz_dist;
        out_pos[1] = actor->position[1];
        out_pos[2] = game_camera[2] + ((actor->position[2] - game_camera[2]) * 1024.0f) / xz_dist;
        ring_cast_e_snap_ground_pos(spell, out_pos);
    }
    zero = 0.0f;
    spell->rot[2] = zero;
    spell->rot[0] = -HALF_PI;
    spell->rot[1] = zero;
}
