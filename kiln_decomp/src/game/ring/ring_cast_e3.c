/* Ring target detonation and orbit follow helper B. */
#include "common.h"
#include "ring/ring_cast_e.h"
#include <string.h>

void ring_cast_e_detonate_target(RingCastESpell *spell) {
    f32 rot[4];
    RingCastETargetSpell *target;
    f32 angle;

    target = spell->target;
    memset(rot, 0, sizeof(rot));
    rot[0] = -spell->rot[0];
    rot[3] = 1.0f;
    angle = spell->rot[1] + PI;
    rot[1] = angle;
    if (angle > PI) {
        angle -= TWO_PI;
    } else {
        angle -= (angle < -PI) ? -TWO_PI : 0.0f;
    }
    rot[1] = angle;
    effect_w29_b_spawn_spell(0x42, spell->pos, target->rot, spell->kind, 0);
    target->active = 0;
    sound_ops_a_play_se_3d(0x209, 0x3C006C, spell->pos, 2560.0f);
    player_add_mp(target->meta->mp_cost);
}

void ring_cast_e_orbit_follow_b(RingCastESpell *spell, s32 mode) {
    f32 target_pos[4];
    f32 center_pos[4];
    RingCastETarget *target;
    RingCastEOwner *owner;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 horiz;

    memset(target_pos, 0, sizeof(target_pos));
    target_pos[3] = 1.0f;
    memset(center_pos, 0, sizeof(center_pos));
    target = spell->target;
    center_pos[3] = 1.0f;
    switch ((spell->flags & 0x300) >> 8) {
    case 1:
        Vector_Copy(center_pos, game_camera);
        if (mode == 1) {
            Vector_Copy(spell->rot, &game_camera[4]);
        } else {
            item_calc_aim_angles(center_pos, target->pos, &spell->rot[0], &spell->rot[1]);
        }
        break;
    case 2:
        owner = spell->owner;
        if (owner == NULL) {
            return;
        }
        Vector_Copy(center_pos, owner->actor->position);
        if (mode == 1) {
            Vector_Copy(spell->rot, spell->owner->actor->rot);
        } else {
            item_calc_aim_angles(center_pos, target->pos, &spell->rot[0], &spell->rot[1]);
        }
        break;
    }
    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    horiz = sin_cos_table[pitch_idx + 0x400] * 256.0f;
    target_pos[0] = center_pos[0] - horiz * sin_cos_table[yaw_idx];
    target_pos[1] = center_pos[1] - sin_cos_table[pitch_idx] * 256.0f;
    target_pos[2] = center_pos[2] - horiz * sin_cos_table[yaw_idx + 0x400];
    spell->pos[0] += (target_pos[0] - spell->pos[0]) * 0.5;
    spell->pos[1] += (target_pos[1] - spell->pos[1]) * 0.5;
    spell->pos[2] += (target_pos[2] - spell->pos[2]) * 0.5;
}
