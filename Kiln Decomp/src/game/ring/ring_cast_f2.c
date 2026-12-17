/* Ring cast target placement, ground snap, and rear offset helpers (part 2: 0x0019E1D0 - 0x0019E590). */
#include "common.h"
#include "ring/ring_cast_f.h"
#include <stdlib.h>
#include <string.h>

void ring_cast_f_place_target_a(RingCastFSpell *spell, f32 *out_pos, f32 dist) {
    ActiveActorSlot *target_slot;
    ActorState *actor;
    f32 xz_dist;
    f32 zero;

    target_slot = spell->target_actor;
    if (target_slot == NULL) {
        out_pos[0] = (game_camera[0] - 1024.0f) + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2048.0f;
        out_pos[1] = game_camera[1];
        out_pos[2] = (game_camera[2] - 1024.0f) + (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2048.0f;
        ring_cast_f_snap_to_ground_a(spell, out_pos);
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
        ring_cast_f_snap_to_ground_a(spell, out_pos);
    }
    zero = 0.0f;
    spell->rot[2] = zero;
    spell->rot[0] = -HALF_PI;
    spell->rot[1] = zero;
}

void ring_cast_f_snap_to_ground_a(RingCastFSpell *spell, f32 *out_pos) {
    f32 ground_y;

    if (effect_w29_b_check_floor(out_pos, (s32 *)&ground_y) != 0) {
        out_pos[1] = player_eye_height_offset[0];
    } else {
        out_pos[1] = ground_y;
    }
    out_pos[1] += 125.0f;
    Vector_Copy(spell->pos, out_pos);
    spell->pos[1] -= 1536.0f;
}

void ring_cast_f_calc_rear_offset(RingCastFSpell *spell, f32 *out_pos) {
    sceVu0FMATRIX inv_mat;
    sceVu0FMATRIX rot_mat;
    f32 offset[4];
    s32 roll_idx;

    memset(offset, 0, sizeof(offset));
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    roll_idx = (s32)((spell->rot[2] * 4096.0f) / TWO_PI) & 0xFFF;
    offset[1] = sin_cos_table[roll_idx];
    offset[0] = sin_cos_table[roll_idx + 0x400];
    sceVu0RotMatrixY(rot_mat, identity_matrix, -spell->rot[1]);
    sceVu0RotMatrixX(rot_mat, rot_mat, spell->rot[0]);
    sceVu0RotMatrixZ(rot_mat, rot_mat, 0.0f);
    sceVu0InversMatrix(inv_mat, rot_mat);
    Vector_ApplyMatrix(offset, inv_mat, offset);
    Vector_Normalize(offset, offset);
    out_pos[0] = spell->pos[0] - offset[0] * 64.0f;
    out_pos[1] = spell->pos[1] - offset[1] * 64.0f;
    out_pos[2] = spell->pos[2] - offset[2] * 64.0f;
}
