/* Spell positioning, category checks, and projectile state helpers. */
#ifndef ER_EFFECT_EFFECT_W45_A_H
#define ER_EFFECT_EFFECT_W45_A_H

#include "common.h"

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EffectW45ACamera;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    u32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 move_speed;  /* 0x30 */
    u8 pad_34[0x1C]; /* 0x34 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW45ASpell;

extern f32 sin_cos_table[];
extern EffectW45ACamera game_camera;
extern f32 player_eye_height_offset[];

void effect_w45_a_offset_pos_by_rot(EffectW45ASpell *spell, f32 distance);
void effect_w45_a_place_behind_camera(EffectW45ASpell *spell, f32 distance);
s32 effect_w45_a_is_special_spell(s32 spell_id);
void effect_w45_a_reset_spell_ground(EffectW45ASpell *spell);
void effect_w45_a_drop_spell_a(EffectW45ASpell *spell);
void effect_w45_a_drop_spell_b(EffectW45ASpell *spell);
void effect_w45_a_drop_spell_c(EffectW45ASpell *spell);

#endif
