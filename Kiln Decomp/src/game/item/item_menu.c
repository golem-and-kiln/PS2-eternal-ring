/* Spell projectile 3D, ground-following, and ballistic movement helpers. */
#include "common.h"
#include "item/item_menu.h"

extern s32 core_find_stage_floor_y(f32 *pos, f32 *out_y);
extern s32 item_steer_spell_to_target(MenuSpellSlot *spell);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);

s32 menu_spell_move_3d(MenuSpellSlot *spell) {
    s32 yaw_idx;
    s32 pitch_idx;

    yaw_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    pitch_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] -= spell->meta->speed * sin_cos_table[yaw_idx + 0x400] * sin_cos_table[pitch_idx];
    spell->pos[1] -= spell->meta->speed * sin_cos_table[yaw_idx];
    spell->pos[2] -= spell->meta->speed * sin_cos_table[yaw_idx + 0x400] * sin_cos_table[pitch_idx + 0x400];
    if (spell->flags.parts.high & 1) {
        item_steer_spell_to_target(spell);
        return 0;
    }
    return 0;
}

s32 menu_spell_move_ground(MenuSpellSlot *spell) {
    f32 out_y;
    s32 angle_idx;

    angle_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] -= spell->meta->speed * sin_cos_table[angle_idx];
    spell->pos[2] -= spell->meta->speed * sin_cos_table[angle_idx + 0x400];
    spell->pos[1] -= 50.0f;
    if (core_find_stage_floor_y(spell->pos, &out_y) == 2) {
        return 1;
    }
    spell->pos[1] = out_y;
    if (spell->flags.parts.high & 1) {
        item_steer_spell_to_target(spell);
    }
    return 0;
}

s32 menu_spell_move_gravity(MenuSpellSlot *spell) {
    f32 out_y;
    s32 angle_idx;
    s32 hit;

    angle_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spell->pos[0] -= spell->move_speed * sin_cos_table[angle_idx];
    spell->pos[2] -= spell->move_speed * sin_cos_table[angle_idx + 0x400];
    hit = effect_w29_b_check_floor(spell->pos, (s32 *)&out_y);
    spell->vel_y += spell->gravity * 0.294f;
    spell->pos[1] += spell->vel_y;
    if (out_y <= spell->pos[1] && hit == 0) {
        spell->pos[1] = out_y;
        return 2;
    }
    if (hit != 0 && spell->pos[1] >= 5120.0f) {
        return 1;
    }
    return 0;
}

void menu_spell_noop_a(void) {
}
