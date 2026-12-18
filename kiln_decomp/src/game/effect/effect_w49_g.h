/* Pillar spell initialization helper. */
#ifndef ER_EFFECT_EFFECT_W49_G_H
#define ER_EFFECT_EFFECT_W49_G_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x2C]; /* 0x1C */
    s32 extra_a;     /* 0x48 */
    s32 extra_b;     /* 0x4C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW49GSpell;

extern void effect_w45_a_offset_pos_by_rot(EffectW49GSpell *spell, f32 distance);

void effect_w49_g_pillar_init(EffectW49GSpell *spell);

#endif
