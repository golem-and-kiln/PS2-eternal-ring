/* Spell 5, 6, and 7 initialization helpers. */
#ifndef ER_EFFECT_EFFECT_W33_B_H
#define ER_EFFECT_EFFECT_W33_B_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    s32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 move_speed;  /* 0x30 */
    s32 phase_timer; /* 0x34 */
    u8 pad_38[0x40]; /* 0x38 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW33BSpell;

extern void effect_w45_a_offset_pos_by_rot(EffectW33BSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectW33BSpell *spell);
extern void effect_w29_b_set_spell_faction(EffectW33BSpell *spell, s32 faction);

void effect_w33_b_spell_5_init(EffectW33BSpell *spell);
void effect_w33_b_spell_6_init(EffectW33BSpell *spell);
void effect_w33_b_spell_7_init(EffectW33BSpell *spell);

#endif
