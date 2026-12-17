/* Burst spell initialization helper. */
#ifndef ER_EFFECT_EFFECT_W35_F_H
#define ER_EFFECT_EFFECT_W35_F_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    u32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x5C]; /* 0x1C */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW35FSpell;

extern void effect_w45_a_offset_pos_by_rot(EffectW35FSpell *spell, f32 radius);

void effect_w35_f_burst_spell_init(EffectW35FSpell *spell);

#endif
