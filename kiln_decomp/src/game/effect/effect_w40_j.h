/* Spell projectile kind initialization (0x0018A488). */
#ifndef ER_EFFECT_EFFECT_W40_J_H
#define ER_EFFECT_EFFECT_W40_J_H

#include "common.h"

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    u32 timer;        /* 0x04 */
    u8 pad_08[0x08];  /* 0x08 */
    u32 max_timer;    /* 0x10 */
    s32 sub_timer;    /* 0x14 */
    u8 pad_18[0x60];  /* 0x18 */
    s8 active_flag;   /* 0x78 */
    u8 pad_79[0x27];  /* 0x79 */
} __attribute__((aligned(8))) EffectW40JSpell;

extern void effect_w45_a_offset_pos_by_rot(EffectW40JSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectW40JSpell *spell);

void effect_w40_j_spell_init(EffectW40JSpell *spell);

#endif
