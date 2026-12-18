/* Beam spell initialization and no-op callbacks. */
#ifndef ER_EFFECT_EFFECT_W35_C_H
#define ER_EFFECT_EFFECT_W35_C_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    s32 damage;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW35CSpell;

extern void effect_w45_a_offset_pos_by_rot(EffectW35CSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectW35CSpell *spell);

void effect_w35_c_beam_init(EffectW35CSpell *spell);
void effect_w35_c_beam_noop_a(void);
void effect_w35_c_beam_noop_b(void);

#endif
