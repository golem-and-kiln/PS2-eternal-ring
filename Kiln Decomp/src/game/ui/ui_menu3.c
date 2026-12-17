/* Ring spell target flag 0x80, bone aim, and rotation step helpers (part 3: 0x001B8FC8 - 0x001B9268). */
#include "common.h"
#include "ui/ui_menu.h"

u64 ui_menu_effect_check_target_flag80(UiMenuSpell *spell) {
    UiMenuTargetSlot *target;
    u64 flag_val;

    target = spell->target;
    if (target == NULL) {
        return 1;
    }
    flag_val = target->actor->info->flags.low_byte;
    return flag_val >> 7;
}

f32 ui_menu_effect_sin_acos_c(f32 value) {
    f32 angle;

    if (value < -1.0f || value > 1.0f) {
        return 0.0f;
    }
    angle = acosf(value);
    return sin_cos_table[(s32)((angle * 4096.0f) / TWO_PI) & 0xFFF];
}

s32 ui_menu_effect_probe_max_c(void *probe_pos, f32 *out_max) {
    f32 pair[2];

    if (effect_w29_b_get_target_bounds(probe_pos, &pair[0], &pair[1], 0.06f) != 0) {
        return -1;
    }
    *out_max = (pair[1] < pair[0]) ? pair[0] : pair[1];
    return 0;
}

void ui_menu_effect_aim_player_bones(UiMenuSpell *spell) {
    f32 left_hand[4];
    f32 right_hand[4];
    f32 aim_target[4];
    f32 pitch;

    gfx_find_nth_bone_marker_pos(stage_actor_model_slots + 0x2280, 0x22, left_hand, 0);
    gfx_find_nth_bone_marker_pos(stage_actor_model_slots + 0x2280, 0x27, right_hand, 0);
    gfx_find_nth_bone_marker_pos(stage_actor_model_slots + 0x2280, 3, aim_target, 0);
    Vector_Scale(left_hand, left_hand, 0.5f);
    Vector_Scale(right_hand, right_hand, 0.5f);
    Vector_Add(left_hand, left_hand, right_hand);
    Vector_Subtract(aim_target, aim_target, left_hand);

    pitch = atan2f(-aim_target[1], sqrtf((aim_target[0] * aim_target[0]) + (aim_target[2] * aim_target[2]))) - HALF_PI;
    spell->rot[0] = pitch;
    pitch -= (pitch > PI) ? TWO_PI : ((pitch < -PI) ? -TWO_PI : 0.0f);
    spell->rot[0] = pitch;
    spell->rot[1] = atan2f(-aim_target[0], -aim_target[2]);
    spell->rot[2] = 0.0f;
    spell->rot[3] = 1.0f;
    Vector_Copy(spell->pos, left_hand);
}

void ui_menu_effect_step_back_by_rot(f32 *pos, f32 *rot) {
    f32 yaw_step;
    f32 pitch_step;
    s32 yaw_idx;
    s32 pitch_idx;

    yaw_step = (rot[1] * 4096.0f) / TWO_PI;
    pitch_step = (rot[0] * 4096.0f) / TWO_PI;
    yaw_idx = (s32)yaw_step & 0xFFF;
    pitch_idx = (s32)pitch_step & 0xFFF;
    pos[0] -= sin_cos_table[yaw_idx] * 38.4f * sin_cos_table[pitch_idx + 0x400];
    pos[1] -= sin_cos_table[pitch_idx] * 38.4f;
    pos[2] -= sin_cos_table[yaw_idx + 0x400] * 38.4f * sin_cos_table[pitch_idx + 0x400];
}
