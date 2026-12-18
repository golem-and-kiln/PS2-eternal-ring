/* Entity masked range steppers, position clamp check, and spell spawner wrappers. */
#ifndef ER_ENTITY_ENTITY_W46_H_H
#define ER_ENTITY_ENTITY_W46_H_H

#include "common.h"

typedef struct {
    u8 pad_00[0x150]; /* 0x000 */
} EntityW46HCtrl;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    u8 pad_18[0x18]; /* 0x18 */
    f32 move_speed;  /* 0x30 */
} EntityW46HSpell;

extern s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, EntityW46HCtrl *ctrl, f32 *target_pos);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, EntityW46HCtrl *ctrl, f32 *pos);
extern EntityW46HSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);

s32 entity_w46_h_step_s16_range(u16 flags, u16 inc_mask, u16 dec_mask, s16 *value, s16 step, s16 min_val, s16 max_val, s32 wrap);
s32 entity_w46_h_step_u8_range(u16 flags, u16 inc_mask, u16 dec_mask, u8 *value, u8 step, u8 min_val, u8 max_val, s32 wrap);
s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, EntityW46HCtrl *ctrl, f32 *target_pos);
EntityW46HSpell *entity_w46_h_spawn_spell_params(f32 *pos, s32 max_timer, s32 sub_timer, f32 move_speed);

#endif
